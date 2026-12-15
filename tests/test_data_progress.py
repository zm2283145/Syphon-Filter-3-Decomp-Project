import sys
import json
import math
import re
import struct
import tempfile
import unittest
from unittest.mock import patch
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import data_progress
import bytematch
import level_scripts
import matching
import match_data
import match_shared
import match_sdk
import psyq_lib
import particle_storage
import sdk_tags


class DataProgressTests(unittest.TestCase):
    def test_opaque_link_requires_file_backed_readonly_data_and_both_anchors(self):
        size = match_data.CAMERA_END - match_data.CAMERA_START
        section = dict(name=".rdata", type=1, address=match_data.CAMERA_START,
                       flags=2, size=size, data=bytes(size))
        symbols = [dict(name=name, value=value, section=1) for name, value in
                   (("jtbl_8010C1B8", 0x8010C1B8), ("opaque_8010C260", 0x8010C260),
                    ("D_8010C2F0", 0x8010C2F0))]
        linked = dict(sections=[dict(flags=0), section], symbols=symbols)
        with patch.object(match_data, "CAMERA_SHA256", match_data.sha(section["data"])):
            match_data.verify_camera_link(linked)
            for change in (dict(flags=3), dict(flags=6), dict(type=8), dict(size=size-1),
                           dict(address=0x8010C1BC), dict(data=bytes(168) + b"x" + bytes(size-169))):
                with patch.dict(section, change), self.assertRaises(ValueError):
                    match_data.verify_camera_link(linked)
            for symbol in symbols:
                with patch.dict(symbol, value=symbol["value"] + 4), self.assertRaises(ValueError):
                    match_data.verify_camera_link(linked)

    def test_main_data_units_and_alignment_tile_the_sections(self):
        scope = data_progress.main_data_scope()
        units = data_progress.main_data_units()
        start = int(scope["sections"][0]["start"], 16)
        end = int(scope["sections"][-1]["end"], 16)
        spans = [(u["address"], u["address"] + u["size"]) for u in units]
        spans.extend(data_progress.alignment_gaps(scope))
        spans.sort()
        self.assertEqual(spans[0][0], start)
        self.assertTrue(all(a[1] == b[0] for a, b in zip(spans, spans[1:])))
        self.assertEqual(spans[-1][1], end)
        self.assertEqual(sum(u["size"] for u in units), 93384 - 136)
        self.assertEqual([(u["address"], u["size"]) for u in units if not u["recovered"]], [])
        self.assertEqual([(u["address"], u["size"]) for u in units
                          if "main_data_accepted_opaque" in u["categories"]], [(0x8010C260, 144)])
        self.assertTrue(all(u["kind"] == "data" and "main_data" in u["categories"]
                            for u in units))

    def test_accepted_opaque_storage_is_limited_to_the_exact_zero_span(self):
        def rejects(name, change):
            objects = data_progress.data_objects()
            objects["objects"] = [dict(r, **change) if r["name"] == name else r
                                  for r in objects["objects"]]
            with tempfile.TemporaryDirectory() as directory:
                path = Path(directory) / "objects.json"
                path.write_text(json.dumps(objects))
                with patch.object(data_progress, "DATA_OBJECTS", path), self.assertRaises(ValueError):
                    data_progress.data_objects()
        for change in ({"accepted_opaque": 1}, {"address": "0x8010C264"}, {"size": 140},
                       {"target_sha256": "0" * 64}, {"name": "D_8010C260"}):
            with self.subTest(change=change):
                rejects("opaque_8010C260", change)
        rejects("D_8010C2F0", {"accepted_opaque": True})

    def test_alignment_requires_exact_gap_and_anchored_zero_fingerprint(self):
        for change in ({"end": "0x8010C178"}, {"alignment": "CAMERAObjDispatch"},
                       {"sha256": "0" * 64}):
            scope = data_progress.main_data_scope()
            next(r for r in scope["excluded"] if r.get("alignment") == "iGameCameraSetMode").update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                data_progress.alignment_gaps(scope)
        objects = data_progress.data_objects()
        next(r for r in objects["objects"] if r["name"] == "jtbl_8010C134")["size"] += 4
        with patch.object(data_progress, "data_objects", return_value=objects):
            with self.assertRaisesRegex(ValueError, "complete gap"):
                data_progress.main_data_units()

    def test_switch_fill_cannot_hide_a_relocation_or_nonzero_word(self):
        table = bytearray(24)
        section = {"name": ".rel.rodata",
                   "data": b"".join(struct.pack("<II", i, 2) for i in range(0, 20, 4))}
        match_shared.verify_switch_alignment("iAddTargetCursor", table, [section])
        table[20] = 1
        with self.assertRaises(ValueError):
            match_shared.verify_switch_alignment("iAddTargetCursor", table, [section])
        table[20] = 0
        section["data"] += struct.pack("<II", 20, 2)
        with self.assertRaises(ValueError):
            match_shared.verify_switch_alignment("iAddTargetCursor", table, [section])

    def test_sdk_switch_exclusion_requires_original_labels_and_unowned_fill(self):
        obj = psyq_lib.Obj()
        section = psyq_lib.Section(1, ".rdata", 0, 8)
        obj.sections = {1: section, 2: psyq_lib.Section(2, ".text", 0, 4)}
        module = psyq_lib.Module("PADENTRY", [], obj)
        section.data = bytearray(32)
        image = bytearray(0x800 + 0x8010E808 - match_sdk.LOAD + 32)
        for i in range(0, 20, 4):
            struct.pack_into("<I", section.data, i, 100 + i)
            section.patches.append((i, 16, (("op", 44), ("const", 100 + i), ("secbase", 2))))
            struct.pack_into("<I", image, len(image) - 32 + i, 0x800F85AC + 100 + i)
        match_sdk.verify_data_alignment(module, image)
        obj.locals.append(("other", 1, 20))
        with self.assertRaisesRegex(ValueError, "Invalid SDK alignment"):
            match_sdk.verify_data_alignment(module, image)
        obj.locals.clear()
        image[-32] ^= 1
        with self.assertRaisesRegex(ValueError, "placement differs"):
            match_sdk.verify_data_alignment(module, image)
        section.patches.pop()
        with self.assertRaisesRegex(ValueError, "relocations"):
            match_sdk.verify_data_alignment(module, image)

    def test_sdk_range_and_categories(self):
        start, end = data_progress.sdk_range()
        self.assertEqual((start, end), (0x800F2980, 0x8010B510))
        self.assertEqual(data_progress.main_code_categories(start - 4), ["main_code"])
        rows = data_progress.main_code_exclusions()
        self.assertEqual([(a, b) for a, b, _ in rows], [
            (0x800112FC, 0x8001132C),
            (0x8001CD9C, 0x8001CDA0),
            (0x8001D7A0, 0x8001D7A4),
            (0x8001D7A4, 0x8001D7A8),
            (0x8001D7A8, 0x8001D7B0),
            (0x800784F4, 0x80078554),
            (0x8009BDEC, 0x8009BDF0),
            (0x8009BF68, 0x8009BF70),
            (0x800C1184, 0x800C1304),
            (0x800C6168, 0x800F2980),
            (0x800F6F5C, 0x800F6F60),
            (0x800F760C, 0x800F7610),
            (0x800F8FE0, 0x800F8FE4),
            (0x800F9008, 0x800F9014),
            (0x800FB1BC, 0x800FB1C8),
            (0x80101E44, 0x80101E50),
            (0x80103AC8, 0x80103AD4),
            (0x80103CAC, 0x80103CB4),
            (0x80103FAC, 0x80103FB4),
            (0x8010730C, 0x80107314),
            (0x80109798, 0x801097A0),
            (0x80109F2C, 0x80109F38),
        ])
        self.assertEqual(data_progress.main_code_total(0x80010000, 0x8010B510),
                         1029392 - 182296 - 48 - 16 - 96 - 384 - 16 - 24 - 80)
        self.assertEqual(data_progress.sdk_code_total(), end - start - 24 - 80)
        self.assertEqual(data_progress.main_code_categories(start),
                         ["main_code", "sdk_library"])

    def test_sdk_alignment_rejects_missing_return_nonzero_fill_or_entry(self):
        gap = dict(start="0x80010010", end="0x80010018", size=8,
                   sdk_alignment=["first", "next"], sha256=data_progress.sha256(bytes(8)))
        owners = [dict(name="first", address="0x80010000", size=16),
                  dict(name="next", address="0x80010018", size=8)]
        data_progress.verify_sdk_boundaries([gap], owners)
        owners[0]["size"] += 4
        with self.assertRaises(ValueError):
            data_progress.verify_sdk_boundaries([gap], owners)
        raw = bytearray(36)
        struct.pack_into("<II", raw, 8, 0x03E00008, 0x27BD0028)
        bytematch.verify_sdk_alignment(raw, 0x80010000, 0x80010020, [gap])
        for site, word in ((8, 0), (16, 1), (32, 0x80010014), (0, 0x10000003), (0, 0x0C004005)):
            changed = raw.copy()
            struct.pack_into("<I", changed, site, word)
            with self.subTest(site=site, word=word), self.assertRaises(ValueError):
                bytematch.verify_sdk_alignment(changed, 0x80010000, 0x80010020, [gap])

    def test_initialized_table_and_runtime_code_slot_have_distinct_data_scope(self):
        units = data_progress.extra_data_units()
        embedded = [u for u in units if "main_text_data" in u["categories"]]
        self.assertEqual([(u["address"], u["size"], u["symbol"], u["recovered"])
                          for u in embedded], [
            (0x800C1184, 384, "_nrm_dat", True),
            (0x8001D7A0, 4, "gFlashIntensity", True),
            (0x8001D7A4, 4, "gAmbientLight", True),
        ])
        self.assertFalse(any(0x8001D7A8 <= u.get("address", 0) < 0x8001D7B0 for u in units))
        self.assertFalse(any(u.get("address") == 0x800784F4 for u in units))

    def test_embedded_display_words_match_their_recovered_users(self):
        root = Path(__file__).resolve().parents[1]
        rows = json.loads((root / "config/shared_functions.json").read_text(encoding="utf-8"))["functions"]
        data = {u["symbol"]: u for u in data_progress.embedded_data_units()}
        for name, value in (("gFlashIntensity", 110), ("gAmbientLight", 0x0F0F0F)):
            with self.subTest(symbol=name):
                addresses = {int(r["linker_symbols"][name], 16) for r in rows
                             if name in r.get("linker_symbols", {})}
                self.assertEqual(addresses, {data[name]["address"]})
                self.assertEqual(data[name]["target_sha256"], data_progress.sha256(struct.pack("<I", value)))

    def test_normalization_table_obeys_exact_reciprocal_square_root_formula(self):
        root = Path(__file__).resolve().parents[1]
        source = (root / "src/data/nrm_dat.c").read_text()
        values = [int(value) for value in re.findall(r"\d+", source.split("{", 1)[1])]
        expected = [math.isqrt((1 << 30) // n) for n in range(64, 256)]
        self.assertEqual(values, expected)
        exclusion = next(row for row in json.loads(
            data_progress.MAIN_CODE_EXCLUSIONS.read_text())["ranges"]
            if row.get("data_symbol") == "_nrm_dat")
        self.assertEqual(data_progress.sha256(struct.pack("<192H", *values)), exclusion["sha256"])

    def test_embedded_data_requires_complete_named_exclusion_identity(self):
        row = next(row for row in data_progress.data_objects()["objects"] if row["name"] == "_nrm_dat")
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "objects.json"
            for key, value in ((None, None), ("name", "unknown"), ("address", "0x800C1188"),
                               ("size", 380), ("target_sha256", "0" * 64), ("section", "unknown")):
                changed = dict(row)
                if key:
                    changed[key] = value
                path.write_text(json.dumps(dict(schema_version=1, version="SCUS_946.40_MAIN", objects=[changed])))
                with self.subTest(key=key), patch.object(data_progress, "DATA_OBJECTS", path):
                    if key is None:
                        self.assertEqual(data_progress.data_objects()["objects"], [row])
                    else:
                        with self.assertRaises(ValueError):
                            data_progress.data_objects()
            scope = json.loads(data_progress.MAIN_CODE_EXCLUSIONS.read_text())
            scope["ranges"].append(next(r for r in scope["ranges"] if r.get("data_symbol") == "_nrm_dat"))
            exclusions = Path(directory) / "exclusions.json"
            exclusions.write_text(json.dumps(scope))
            with patch.object(data_progress, "MAIN_CODE_EXCLUSIONS", exclusions):
                with self.assertRaisesRegex(ValueError, "Duplicate named"):
                    data_progress.data_objects()

    def test_embedded_exclusion_alone_grants_no_data_credit(self):
        with patch.object(data_progress, "data_objects", return_value={"objects": []}):
            units = data_progress.embedded_data_units()
        self.assertEqual([u["symbol"] for u in units], ["_nrm_dat", "gFlashIntensity", "gAmbientLight"])
        for unit in units:
            self.assertFalse(unit["recovered"])
            self.assertNotIn("target_sha256", unit)

    def test_partial_main_code_exclusions_reject_recovered_rows(self):
        config = {"code_start": "0x8009BDF0", "code_end_exclusive": "0x8009BF68",
                  "code_sha256": "0" * 64}
        # The recovered LOS helper covers [BDF0,BF68). Try clipping either end
        # and putting a single excluded word entirely inside the helper.
        for low, high in [(0x8009BDEC, 0x8009BDF4), (0x8009BF64, 0x8009BF6C),
                          (0x8009BF00, 0x8009BF04)]:
            with self.subTest(low=low), patch.object(
                    matching, "main_code_exclusions", return_value=[(low, high, "")]):
                with self.assertRaisesRegex(ValueError, "intersects a main-code exclusion"):
                    matching.core_matches(config)

    def test_particle_allocation_requires_exact_storage_and_owner(self):
        config = {"code_start": "0x800784A4", "code_end_exclusive": "0x80078564",
                  "code_sha256": "0" * 64}
        row, = matching.core_matches(config)
        self.assertEqual(particle_storage.code_size(row), 80 + 16)
        self.assertEqual(data_progress.main_asm_routines()[0x800784A4], 96)
        low, high, digest = particle_storage.SLOT
        for spans in ([], [(low, high, "0" * 64)], [(low + 4, high, digest)],
                      [particle_storage.SLOT, (high, high + 4, digest)]):
            with self.subTest(spans=spans), patch.object(matching, "main_code_exclusions", return_value=spans):
                with self.assertRaisesRegex(ValueError, "runtime slot"):
                    matching.core_matches(config)
        for changes in ({"source_path": "src/asm/other.s"}, {"size": 188},
                        {"target_sha256": "0" * 64}, {"hand_written_assembly": False}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                particle_storage.code_size(dict(row, **changes))

    def test_sdk_metadata_requires_exact_tag_and_export(self):
        rows = json.loads(data_progress.MAIN_CODE_EXCLUSIONS.read_text())["ranges"]
        tags = [r for r in rows if "sdk_tag" in r]
        functions = json.loads(matching.SDK_MANIFEST.read_text())["functions"]
        units = sdk_tags.units(tags, functions)
        self.assertEqual(sum(u["size"] for u in units), 24)
        self.assertTrue(all(u["kind"] == "data" and "main_data_sdk" in u["categories"] for u in units))
        for changes in ({"sha256": "0" * 64}, {"start": "0x80103CA8"},
                        {"data_symbol": "alias"}, {"sdk_tag": tags[1]["sdk_tag"]}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                sdk_tags.units([dict(tags[0], **changes), *tags[1:]], functions)
        with self.assertRaises(ValueError):
            sdk_tags.units(tags, [f for f in functions if f["symbol"] != "puts"])

    def test_particle_projection_rejects_storage_or_return_changes(self):
        allocation = b"a" * 80 + bytes(96) + b"b" * 16
        with patch.object(particle_storage, "DIGEST", data_progress.sha256(allocation)):
            self.assertEqual(particle_storage.code_view(allocation), b"a" * 80 + b"b" * 16)
            for offset in (72, 80, 175, 176, 191):
                changed = bytearray(allocation)
                changed[offset] ^= 1
                with self.subTest(offset=offset), self.assertRaises(ValueError):
                    particle_storage.code_view(changed)
            with self.assertRaises(ValueError):
                particle_storage.verify_link({"symbols": []}, allocation)

    def test_level_script_units(self):
        units = level_scripts.script_units()
        self.assertEqual(len(units), 19)
        self.assertEqual(sum(u["size"] for u in units), 145916)
        self.assertTrue(all(u["categories"] == ["level_script"] for u in units))


if __name__ == "__main__":
    unittest.main()
