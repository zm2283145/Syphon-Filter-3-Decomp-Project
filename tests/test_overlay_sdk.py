"""Metadata and operand checks require neither retail images nor SDK archives."""

import copy
import hashlib
from pathlib import Path
import struct
import sys
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import match_overlay_sdk as sdk


class OverlaySdkManifestTests(unittest.TestCase):
    def setUp(self):
        self.manifest = sdk.load_manifest()

    def test_published_spans_cover_all_retained_bytes(self):
        self.assertEqual(sum(row["size"] for row in self.manifest["functions"]), 1968)
        self.assertEqual(self.manifest["modules"][0]["expected_relocations"], 90)

    def test_rejects_malformed_placements(self):
        for key, value in (("object_start", "0x2"), ("object_end", "0x0"),
                           ("target_file_offset", "0x0")):
            manifest = copy.deepcopy(self.manifest)
            manifest["modules"][0]["text_placements"][0][key] = value
            with self.subTest(key=key), self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)

    def test_rejects_overlapping_object_and_target_placements(self):
        for key, value in (("object_start", "0x0"), ("target_file_offset", "0x13F0")):
            manifest = copy.deepcopy(self.manifest)
            manifest["modules"][0]["text_placements"][1][key] = value
            with self.subTest(key=key), self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)

    def test_rejects_overlapping_units(self):
        manifest = copy.deepcopy(self.manifest)
        duplicate = dict(manifest["functions"][0], name="DuplicateSdkUnit")
        manifest["functions"].append(duplicate)
        with self.assertRaises(ValueError):
            sdk.validate_manifest(manifest)

    def test_rejects_uncovered_placement(self):
        manifest = copy.deepcopy(self.manifest)
        manifest["functions"].pop()
        with self.assertRaises(ValueError):
            sdk.validate_manifest(manifest)

    def test_rejects_wrong_external_binding(self):
        manifest = copy.deepcopy(self.manifest)
        manifest["modules"][0]["external_bindings"]["DMACallback"] = "0x800F79F4"
        with self.assertRaises(ValueError):
            sdk.validate_manifest(manifest)

    def test_data_binding_does_not_grant_data_credit(self):
        manifest = copy.deepcopy(self.manifest)
        manifest["modules"][0]["section_bindings"][".data"]["verification"] = "exact"
        with self.assertRaises(ValueError):
            sdk.validate_manifest(manifest)

    def test_empty_sections_can_be_absent_or_explicitly_zero(self):
        manifest = copy.deepcopy(self.manifest)
        module = next(row for row in manifest["modules"] if row["id"] == "MOVIE_LIBCARD_PATCH")
        self.assertEqual(set(module["section_bindings"]), {".bss"})
        sdk.validate_manifest(manifest)
        module["section_bindings"][".rdata"] = {
            "object_section": 61441, "target_file_offset": "0x0", "size": 0,
            "verification": "exact", "target_sha256": hashlib.sha256(b"").hexdigest(),
        }
        sdk.validate_manifest(manifest)

    def test_bss_cannot_grant_data_credit(self):
        manifest = copy.deepcopy(self.manifest)
        module = next(row for row in manifest["modules"] if row["id"] == "MOVIE_LIBCARD_PATCH")
        module["section_bindings"][".bss"]["verification"] = "exact"
        with self.assertRaises(ValueError):
            sdk.validate_manifest(manifest)


class OverlaySdkOperandTests(unittest.TestCase):
    def setUp(self):
        self.module = {
            "base_address": "0x80146950",
            "text_placements": [
                {"object_start": "0x0", "object_end": "0x4", "target_file_offset": "0x0"},
                {"object_start": "0x8", "object_end": "0xC", "target_file_offset": "0x4"},
            ],
            "expected_relocations": 1,
            "external_bindings": {"ResetCallback": "0x800F7990"},
            "section_bindings": {
                ".rdata": {
                    "object_section": 2, "target_file_offset": "0x8", "size": 4,
                    "verification": "exact", "target_sha256": hashlib.sha256(b"abcd").hexdigest(),
                },
                ".data": {
                    "object_section": 3, "target_file_offset": "0xC", "size": 4,
                    "verification": "binding_only",
                },
            },
        }
        expression = (("op", 0x2C), ("const", 8), ("secbase", 1))
        self.obj = SimpleNamespace(
            sections={
                1: SimpleNamespace(name=".text", data=struct.pack("<3I", 0x0C000000, 0, 0x03E00008),
                                   patches=[(0, 0x4A, expression)]),
                2: SimpleNamespace(name=".rdata", data=b"abcd", patches=[]),
                3: SimpleNamespace(name=".data", data=b"wxyz", patches=[]),
            }, xrefs={7: "ResetCallback"}, xdefs={},
        )
        call = 0x0C000000 | ((0x80146954 >> 2) & 0x03FFFFFF)
        self.image = bytearray(struct.pack("<2I", call, 0x03E00008) + b"abcd" + b"DIFF")

    def test_internal_call_uses_piecewise_mapping(self):
        original = bytes(self.obj.sections[1].data)
        linked = sdk.verify_object(self.module, self.obj, self.image)
        self.assertEqual(linked[:4], self.image[:4])
        self.assertEqual(linked[8:12], self.image[4:8])
        self.assertEqual(linked[4:8], original[4:8])
        self.assertEqual(bytes(self.obj.sections[1].data), original)
        expression = (("op", 0x2C), ("const", 8), ("secbase", 1))
        self.assertEqual(sdk.resolve_expression(expression, self.module, self.obj), 0x80146954)
        with self.assertRaises(ValueError):
            sdk.section_address(self.module, self.obj, 1, 4)

    def test_wrong_call_operand_fails_even_when_masked_shape_matches(self):
        word = struct.unpack_from("<I", self.image)[0]
        struct.pack_into("<I", self.image, 0, word + 1)
        with self.assertRaisesRegex(ValueError, "relocation operand differs"):
            sdk.verify_object(self.module, self.obj, self.image)

    def test_nonrelocated_instruction_bits_are_checked(self):
        struct.pack_into("<I", self.image, 4, 0x00400008)
        with self.assertRaisesRegex(ValueError, "non-relocated bits differ"):
            sdk.verify_object(self.module, self.obj, self.image)

    def test_wrong_section_id_fails(self):
        self.module["section_bindings"][".data"]["object_section"] = 2
        with self.assertRaises(ValueError):
            sdk.section_address(self.module, self.obj, 3, 0)

    def test_wrong_external_target_fails_relocated_operands(self):
        self.obj.sections[1].patches = [(0, 0x4A, ("sym", 7))]
        call = 0x0C000000 | ((0x800F7990 >> 2) & 0x03FFFFFF)
        struct.pack_into("<I", self.image, 0, call)
        sdk.verify_object(self.module, self.obj, self.image)
        self.module["external_bindings"]["ResetCallback"] = "0x800F7994"
        with self.assertRaisesRegex(ValueError, "relocation operand differs"):
            sdk.verify_object(self.module, self.obj, self.image)

    def test_rdata_bytes_are_checked(self):
        self.image[8] ^= 1
        with self.assertRaisesRegex(ValueError, "read-only section differs"):
            sdk.verify_object(self.module, self.obj, self.image)

    def test_changed_relocation_count_fails(self):
        self.module["expected_relocations"] = 2
        with self.assertRaisesRegex(ValueError, "relocation count differs"):
            sdk.verify_object(self.module, self.obj, self.image)

    def test_nonempty_bss_requires_binding_and_checks_original_extent(self):
        self.obj.sections[4] = SimpleNamespace(name=".bss", data=b"", bss=16, patches=[])
        with self.assertRaisesRegex(ValueError, "explicit binding"):
            sdk.verify_object(self.module, self.obj, self.image)
        self.module["section_bindings"][".bss"] = {
            "object_section": 4, "target_file_offset": "0x10", "size": 16,
            "verification": "binding_only",
        }
        self.image.extend(b"arbitrary bytes!")
        sdk.verify_object(self.module, self.obj, self.image)
        self.assertEqual(sdk.section_address(self.module, self.obj, 4, 12), 0x8014696C)
        self.module["section_bindings"][".bss"]["size"] = 12
        with self.assertRaisesRegex(ValueError, "bound section differs"):
            sdk.verify_object(self.module, self.obj, self.image)

    def test_zero_original_sections_require_no_binding(self):
        self.obj.sections[4] = SimpleNamespace(name=".bss", data=b"", bss=0, patches=[])
        sdk.verify_object(self.module, self.obj, self.image)

    def test_private_prefix_is_complete_and_named_by_section(self):
        self.obj.xdefs[1] = ("ExportAfterPrefix", 1, 8)
        row = {"symbol": ".text", "span_kind": "object_text_span",
               "object_text_offset": "0x0", "size": 8}
        self.assertEqual(sdk.verify_source_span(row, self.obj), 0)
        row["size"] = 4
        with self.assertRaisesRegex(ValueError, "complete section or private prefix"):
            sdk.verify_source_span(row, self.obj)

    def test_hi16_carry_and_lo16_operands(self):
        self.module["base_address"] = "0x80148000"
        self.module["text_placements"] = [
            {"object_start": "0x0", "object_end": "0xC", "target_file_offset": "0x0"}
        ]
        self.module["expected_relocations"] = 2
        self.module["section_bindings"][".rdata"]["target_file_offset"] = "0xC"
        self.module["section_bindings"][".data"]["target_file_offset"] = "0x10"
        self.obj.sections[1].data = struct.pack("<3I", 0x3C020000, 0x8C420000, 0x03E00008)
        self.obj.sections[1].patches = [(0, 0x52, ("secbase", 3)), (4, 0x54, ("secbase", 3))]
        image = bytearray(struct.pack("<3I", 0x3C028015, 0x8C428010, 0x03E00008) + b"abcdDIFF")
        sdk.verify_object(self.module, self.obj, image)
        struct.pack_into("<I", image, 0, 0x3C028014)
        with self.assertRaisesRegex(ValueError, "relocation operand differs"):
            sdk.verify_object(self.module, self.obj, image)
        struct.pack_into("<I", image, 0, 0x3C028015)
        self.module["section_bindings"][".data"]["target_file_offset"] = "0x14"
        with self.assertRaisesRegex(ValueError, "relocation operand differs"):
            sdk.verify_object(self.module, self.obj, image)


class OverlaySdkTrackingTests(unittest.TestCase):
    def test_sdk_spans_occupy_one_code_partition(self):
        import overlay_progress as progress

        units = progress.expected_overlay_units()
        sdk_units = [row for row in units if row.get("sdk")]
        names = {row["name"] for row in sdk.load_manifest()["functions"]}
        self.assertEqual({row["function"] for row in sdk_units}, names)
        self.assertTrue(all("sdk_library" in progress.overlay_categories(row) for row in sdk_units))
        self.assertFalse(any(row.get("function") == "movieGetPointedWordGuess" for row in units))
        movie = next(row for row in progress.scopes()[0]["overlays"] if row["name"] == "MOVIE")
        cursor = int(movie["code_start"], 16)
        for row in sorted((row for row in units if row["file"] == movie["file"]
                           and row["kind"] == "code"), key=lambda row: row["offset"]):
            self.assertEqual(row["offset"], cursor)
            cursor += row["size"]
        self.assertEqual(cursor, int(movie["code_end"], 16))

    def test_report_validator_counts_overlay_sdk_bytes_once(self):
        import bytematch
        import overlay_progress as progress

        definitions = [dict(id=name) for name in (
            "main_code", "overlays", "overlay_code", "sdk_library", "overlay_movie")]
        overlay = dict(name="overlay/MOVIE/sdk_fixture", file="BIN/MOVIE.OVL",
                       kind="code", category="overlay_code", sdk=True, recovered=True, size=4)
        units = [
            dict(name="core/SDK_MAIN", metadata=dict(source_path="src/unrecovered/README.md",
                 progress_categories=["main_code", "sdk_library"]),
                 measures=dict(total_code="100", matched_code="100")),
            dict(name=overlay["name"], metadata=dict(source_path="config/overlay_sdk_functions.json",
                 progress_categories=progress.overlay_categories(overlay)),
                 measures=dict(total_code="4", matched_code="4")),
        ]
        with (
            patch.object(bytematch, "expected_overlay_units", return_value=[overlay]),
            patch.object(bytematch, "extra_data_units", return_value=[]),
            patch.object(bytematch, "main_unit_keys", return_value={
                ("SDK_MAIN", 0x80010000): "SDK_MAIN"}),
            patch.object(bytematch, "main_code_categories", return_value=["main_code", "sdk_library"]),
            patch.object(bytematch, "sdk_range", return_value=(0, 100)),
            patch.object(bytematch, "category_definitions", return_value=definitions),
            patch.object(progress, "category_definitions", return_value=definitions),
        ):
            totals = progress.category_totals([overlay], 100, 100, sdk=(100, 100))
            categories = []
            for definition in definitions:
                code, matched, data, data_matched = totals[definition["id"]]
                categories.append(dict(id=definition["id"], measures=dict(
                    total_code=str(code), matched_code=str(matched),
                    total_data=str(data), matched_data=str(data_matched))))
            report = dict(version=1, measures=dict(total_code="104", matched_code="104"),
                          units=units, categories=categories)
            bytematch.validate_report(report, 100)
            self.assertEqual(totals["sdk_library"], [104, 104, 0, 0])


if __name__ == "__main__":
    unittest.main()
