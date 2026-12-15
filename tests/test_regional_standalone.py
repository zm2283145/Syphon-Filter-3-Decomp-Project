import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional/tools"))
import report_regional as report
import pal_alignment


class StandaloneOverlays(unittest.TestCase):
    def test_every_overlay_byte_has_one_owner_or_verified_alignment(self):
        for version in report.select(None):
            with self.subTest(build=version["build"]):
                scopes, _ = report.report_scopes(version)
                rows = report.overlay_rows_in_scope(version)
                gaps = pal_alignment.ranges(version, scopes, rows)
                self.assertNotIn("BIN/MENU.OVL", gaps)
                self.assertEqual(sum(z - a for pairs in gaps.values() for a, z in pairs), 36)
                self.assertEqual(sum(r["size"] for r in rows), 230640)
                for scope in report.overlay_scope(version):
                    file = scope["file"]
                    intervals = list(gaps.get(file, []))
                    for r in rows:
                        if r["file"] == file:
                            start = int(r["file_offset"], 16)
                            intervals.append((start, start + r["size"]))
                    cursor = int(scope["code_start"], 16)
                    for start, end in sorted(intervals):
                        self.assertEqual(start, cursor, file)
                        self.assertGreater(end, start)
                        cursor = end
                    self.assertEqual(cursor, int(scope["code_end"], 16), file)

    def test_both_boundary_owners_are_required(self):
        version = report.select(None)[0]
        scopes, _ = report.report_scopes(version)
        rows = report.overlay_rows_in_scope(version)
        next(r for r in rows if r["name"] == "TitleSaveScreen")["name"] = "unknown"
        with self.assertRaisesRegex(ValueError, "alignment owners"):
            pal_alignment.ranges(version, scopes, rows)

    def test_referenced_or_nonzero_gap_fails(self):
        version = report.select(None)[0]
        scope = next(s for s in report.overlay_scope(version) if s["file"] == "BIN/TITLE.OVL")
        rows = report.overlay_rows_in_scope(version)
        owner = next(r for r in rows if r["name"] == "TitleSaveScreen")
        base = int(owner["link_address"], 16) - int(owner["file_offset"], 16)
        gap = 0x6494
        image = bytearray(gap + 12)
        struct.pack_into("<I", image, gap - 8, 0x03E00008)
        pal_alignment.verify(scope, image, rows)
        for offset, word in ((gap, 1), (gap - 8, 0), (gap + 4, base + gap),
                             (gap - 16, 0x10000003), (gap - 16, 0x0C000000 | ((base + gap) >> 2 & 0x3FFFFFF))):
            with self.subTest(offset=offset, word=word):
                damaged = image.copy()
                struct.pack_into("<I", damaged, offset, word)
                with self.assertRaises(ValueError):
                    pal_alignment.verify(scope, damaged, rows)
