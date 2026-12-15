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

    def test_main_coverage_uses_disjoint_intervals_in_every_build(self):
        sizes = {"pal-e": 846720, "pal-f": 846156, "pal-g": 845740, "pal-i": 846156, "pal-s": 846156}
        for version in report.select(None):
            with self.subTest(build=version["build"]):
                rows = report.ledger_for(version)["functions"] + report.regional_sdk.rows(version)
                spans = [(int(r["address"], 16), int(r["address"], 16) + r["size"]) for r in rows]
                cursor = int(version["code_start"], 16)
                for start, end in sorted(spans + exclusions(version)):
                    self.assertEqual(cursor, start)
                    self.assertGreater(end, start)
                    cursor = end
                self.assertEqual(cursor, int(version["code_end_exclusive"], 16))
                self.assertEqual(sum(end - start for start, end in spans), sizes[version["build"]])

    def test_main_and_overlays_use_the_same_localized_layout(self):
        for version in report.select(None):
            with self.subTest(build=version["build"]):
                main = {r["name"]: r for r in report.ledger_for(version)["functions"]}
                if version["build"] == "pal-g":
                    self.assertNotIn("sf_shadow_set_color", main)
                    self.assertEqual(main["NPCDoAction"]["size"], 384)
                else:
                    self.assertEqual(main["sf_shadow_set_color"]["size"], 72)
                    self.assertEqual(main["NPCDoAction"]["size"], 728)
                if version["build"] == "pal-e":
                    continue
                overlay = {(r["file"], r["name"]): r for r in report.overlay_rows_in_scope(version)}
                init = overlay["BIN/INIT.OVL", "InterfaceCreate"]["defines"]
                menu = overlay["BIN/MENU.OVL", "iMenuAllocate"]["defines"]
                for row in main.values():
                    settings = row.get("defines", {})
                    if "PAL_HUD_GLYPHS" in settings:
                        self.assertEqual(settings["PAL_HUD_GLYPHS"], init["PAL_HUD_GLYPHS"])
                self.assertEqual(main["iAnimateMenu"]["defines"]["PAL_MENU_SHIFT"],
                                 menu["SF3_PAL_MENU_DELTA_B"])
                self.assertEqual(main["iTextGetCharUVCoords"]["size"], 388)
                self.assertEqual(main["iTextConvertCharToSprite"]["size"], 136)

    def test_ambiguous_body_requires_an_authenticated_anchor(self):
        payload = b"12341234"
        exe = {"payload": payload, "load": 0x80010000}
        version = {"executable_sha256": "expected"}
        row = dict(location_evidence="anchored_function_alignment", us_address="0x80010010",
                   address="0x80010004", size=4, target_sha256=match_regional.sha(payload[4:]))
        ledger = dict(version, functions=[row])
        anchors = match_regional.saved_anchors
        self.assertEqual(anchors(version, ledger, exe), {"0x80010010": "0x80010004"})
        self.assertFalse(anchors(version, dict(ledger, executable_sha256="other"), exe))
        self.assertFalse(anchors(version, ledger, dict(exe, payload=b"12341235")))
        row["location_evidence"] = "unique_relocation_masked_occurrence"
        self.assertFalse(anchors(version, ledger, exe))

    def test_named_calls_to_and_from_localized_main_match_their_owners(self):
        for version in report.select(None):
            with self.subTest(build=version["build"]):
                rows = report.ledger_for(version)["functions"]
                by_name = {r["name"]: r for r in rows}
                local = {r["name"] for r in rows if r["source_path"].startswith("regional/src/pal_lang/")}
                for row in rows:
                    for name, address in row.get("group_linker_symbols", {}).items():
                        if name in by_name and (row["name"] in local or name in local):
                            self.assertEqual(address, by_name[name]["address"], (row["name"], name))

    def test_scanline_wait_uses_the_regional_counter_export(self):
        for version in report.select(None):
            rows = report.ledger_for(version)["functions"] + report.regional_sdk.rows(version)
            by_name = {r["name"]: r for r in rows}
            wait = by_name["palWaitForScanlines"]
            self.assertIsNone(wait["us_address"])
            self.assertFalse(wait["bytes_identical_to_us"])
            self.assertEqual(int(wait["group_linker_symbols"]["GetRCnt"], 16),
                             int(by_name["GetRCnt"]["address"], 16))
            self.assertEqual(by_name["ParticleUpdateGlass"]["size"], 80)
            self.assertEqual(by_name["ParticleUpdateGlassReturn"]["size"], 16)
