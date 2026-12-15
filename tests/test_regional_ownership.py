"""Checks for regional code ownership, data layouts and script identity."""

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "regional/tools"))
sys.path.insert(0, str(ROOT / "tools"))

import match_regional
import pal_main
import regional_data
import report_regional as report
from pal_scope import exclusions


class RegionalOwnershipTests(unittest.TestCase):
    def test_relocations_keep_byte_addends_and_ignore_non_ram_accesses(self):
        text = ("lui $at, 0x8012\nsb $t0, 6915($at)\n"
                "lui $t0, 0x1f80\nlw $t1, 16($t0)\n"
                "lui $sp, 0x8012\nlw $t0, 100($at)\n")
        asm, bindings = match_regional.assembly_addresses(text)
        self.assertEqual(bindings, {"ram_80121B00": "0x80121B00"})
        self.assertIn("sb $t0, %lo(ram_80121B00+3)($at)", asm)
        self.assertTrue(asm.endswith(text[text.index("lui $t0"):]))

    def test_every_main_data_owner_is_unique(self):
        for version in report.select(None):
            with self.subTest(build=version["build"]):
                _, _, rows = pal_main.plan(version)
                gaps = [r for r in rows if not r["recovered"]]
                self.assertEqual([(r["symbol"], r["size"]) for r in gaps],
                                 [("unrecovered_camera_range", 144)])
                ranges = exclusions(version)
                for row in rows:
                    if "main_embedded" in row["categories"]:
                        self.assertIn((row["address"], row["address"] + row["size"]), ranges)
                self.assertEqual(len(rows), len({r["name"] for r in rows}))

    def test_movie_library_and_c_owners_do_not_overlap(self):
        for version in report.select(None):
            with self.subTest(build=version["build"]):
                rows = report.overlay_rows_in_scope(version)
                spans = sorted((int(r["file_offset"], 16), r["size"], r["name"])
                               for r in rows if r["file"] == "BIN/MOVIE.OVL")
                self.assertIn((0x1824, 24, "movieGetPointedWordGuess"), spans)
                for (start, size, _), (next_start, _, _) in zip(spans, spans[1:]):
                    self.assertLessEqual(start + size, next_start)

    def test_each_build_assembles_its_own_scripts(self):
        hashes = set()
        for version in report.select(None):
            with self.subTest(build=version["build"]):
                scripts = list(regional_data.rebuild_scripts(version))
                self.assertEqual(len(scripts), 19)
                self.assertEqual(len({r["name"] for r, _, _ in scripts}), 19)
                hashes.add(tuple(r["target_sha256"] for r, _, _ in scripts))
        self.assertEqual(len(hashes), 5)
