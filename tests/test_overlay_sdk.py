"""Metadata and operand checks require neither retail images nor SDK archives."""

import copy
import hashlib
from pathlib import Path
import struct
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import match_overlay_sdk as sdk


class OverlaySdkManifestTests(unittest.TestCase):
    def setUp(self):
        self.manifest = sdk.load_manifest()

    def test_source_data_bindings_are_checked(self):
        # match-ovl r22: SDK C data symbols bind inside a registered module section or to a
        # declared private object outside every binding and outside the overlay code.
        for name, symbol, change in (
                ("MemCardAcceptCallback", "mcNew", {"offset": 4096}),
                ("MemCardAcceptCallback", "mcNew", {"section": ".text"}),
                ("_card_create2", "cardFrame", {"address": "0x8014BF40"}),
                ("_card_create2", "cardFrame", {"address": "0x8015694C"}),
                ("_card_create2", "cardFrame", {"private": ".text"})):
            manifest = copy.deepcopy(self.manifest)
            row = next(r for r in manifest["source_functions"] if r["name"] == name)
            row["data_bindings"][symbol].update(change)
            if "address" in change:
                row["linker_symbols"][symbol] = change["address"]
            with self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)
        manifest = copy.deepcopy(self.manifest)
        row = next(r for r in manifest["source_functions"] if r["name"] == "MemCardAcceptCallback")
        row["linker_symbols"]["mcNew"] = "0x8014BF5C"
        with self.assertRaises(ValueError):
            sdk.validate_manifest(manifest)

    def test_rebuilt_sdk_sources_require_disclosures(self):
        for name, field in (("MemCardGetDirentry", "register_pinned"),
                            ("_card_create2", "register_pinned_note"),
                            ("_patch_card_info", "hand_written_evidence"),
                            ("_patch_card_info", "hand_written_assembly")):
            with self.subTest(name=name, field=field):
                manifest = copy.deepcopy(self.manifest)
                row = next(r for r in manifest["source_functions"] if r["name"] == name)
                del row[field]
                with self.assertRaises(ValueError):
                    sdk.validate_manifest(manifest)

    def test_published_spans_cover_all_retained_bytes(self):
        self.assertEqual(sum(row["size"] for row in self.manifest["functions"]), 7240)
        self.assertEqual(sum(row["size"] for row in sdk.all_function_rows(self.manifest)), 12664)
        self.assertEqual(self.manifest["modules"][0]["expected_relocations"], 90)

    def test_rebuilt_sdk_exports_bind_by_name_and_file(self):
        for change in ("missing", "address", "private", "module", "overlap", "pad"):
            manifest = copy.deepcopy(self.manifest)
            start = next(row for row in manifest["source_functions"] if row["symbol"] == "StartCARD")
            if change == "missing":
                manifest["source_functions"].remove(start)
            elif change == "address":
                start["linker_symbols"]["StartCARD2"] = "0x8014AEB4"
            elif change == "private":
                init = next(row for row in manifest["source_functions"] if row["symbol"] == "InitCARD")
                init["linker_symbols"]["_patch_card_info"] = "0x80146C94"
            elif change == "module":
                start["module_id"] = manifest["modules"][0]["id"]
            elif change == "overlap":
                start.update(address="0x80148210", target_file_offset="0x18C0")
            else:
                start["unowned_alignment_pad"]["bytes"] = 16
            with self.subTest(change=change), self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)

    def test_create_file_requires_verified_path_and_reference_only_callee(self):
        for symbol in ("mcPath", "_card_create2"):
            manifest = copy.deepcopy(self.manifest)
            create = next(r for r in manifest["source_functions"] if r["symbol"] == "MemCardCreateFile")
            create["linker_symbols"][symbol] = create["linker_symbols"]["mcError"]
            with self.subTest(symbol=symbol), self.assertRaisesRegex(ValueError, "differs from its provider"):
                sdk.validate_manifest(manifest)

    def test_verified_literal_prefix_bounds_relocation_targets(self):
        module = next(m for m in self.manifest["modules"] if m["module"] == "LIBMCRD")
        binding = module["section_bindings"][".rdata"]
        sid = binding["object_section"]
        obj = SimpleNamespace(sections={sid: SimpleNamespace(name=".rdata")})
        self.assertEqual(sdk.section_address(module, obj, sid, 39), 0x80146950 + 0x80 + 39)
        with self.assertRaises(ValueError):
            sdk.section_address(module, obj, sid, 40)
        for start, end in ((252, 450), (644, 650)):
            for address in (start, end - 1):
                self.assertEqual(sdk.section_address(module, obj, sid, address), 0x801469D0 + address)
            for address in (start - 1, end):
                with self.assertRaises(ValueError):
                    sdk.section_address(module, obj, sid, address)
        for table in binding["jump_tables"]:
            self.assertEqual(sdk.section_address(module, obj, sid, table["offset"]),
                             0x801469D0 + table["offset"])
            with self.assertRaises(ValueError):
                sdk.section_address(module, obj, sid, table["offset"] + 4)
        for size in (0, 39, binding["size"]):
            binding["verified_size"] = size
            with self.subTest(size=size), self.assertRaises(ValueError):
                sdk.validate_manifest(self.manifest)

    def test_successor_callback_registration_requires_retained_named_api(self):
        for key, value in (("hi", "0x0"), ("lo", "0x24"), ("call", "0x234"), ("api", "printf")):
            manifest = copy.deepcopy(self.manifest)
            row = next(r for r in manifest["functions"] if r["symbol"] == "MemCardExist")
            row["callback_registration"][key] = value
            with self.subTest(key=key), self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)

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

    def test_zero_relocation_count_is_explicit_and_nonnegative(self):
        sdk.validate_manifest(self.manifest)
        for count in (True, -1):
            manifest = copy.deepcopy(self.manifest)
            manifest["modules"][-1]["expected_relocations"] = count
            with self.subTest(count=count), self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)

    def test_overlay_binding_requires_named_export_in_same_file(self):
        for change in ("module", "symbol", "address", "file", "private"):
            manifest = copy.deepcopy(self.manifest)
            caller = next(m for m in manifest["modules"] if m["id"] == "MOVIE_LIBCARD_CARD")
            binding = caller["overlay_external_bindings"]["_new_card"]
            target = next(r for r in manifest["functions"] if r["module_id"] == binding["module_id"])
            if change == "module":
                binding["module_id"] = "MissingModule"
            elif change == "symbol":
                binding["symbol"] = "_card_write"
            elif change == "address":
                binding["address"] = "0x8014AC64"
            elif change == "file":
                target["target_file"] = "BIN/MENU.OVL"
            else:
                target["span_kind"] = "object_text_span"
            with self.subTest(change=change), self.assertRaises(ValueError):
                sdk.overlay_export_addresses(manifest)

    def test_overlay_export_address_is_checked_against_placement(self):
        manifest = copy.deepcopy(self.manifest)
        target = next(r for r in manifest["functions"] if r["module_id"] == "MOVIE_LIBCARD_A80")
        target["address"] = "0x8014AC64"
        with self.assertRaisesRegex(ValueError, "address differs"):
            sdk.validate_manifest(manifest)

    def test_unreferenced_views_are_source_only_and_disjoint(self):
        for change in ("address", "id", "duplicate", "name", "size"):
            manifest = copy.deepcopy(self.manifest)
            module = next(m for m in manifest["modules"] if m["id"] == "MOVIE_LIBMCRD_EVENTS")
            module["unreferenced_sections"] = {".data": {"object_section": 61443, "size": 32}}
            del module["section_bindings"][".data"]
            view = module["unreferenced_sections"][".data"]
            if change == "address":
                view["target_file_offset"] = "0x80"
            elif change == "id":
                view["object_section"] = 61446
            elif change == "duplicate":
                module["section_bindings"][".data"] = dict(
                    view, target_file_offset="0x80", verification="exact", target_sha256="0" * 64)
            elif change == "name":
                module["unreferenced_sections"][".text"] = module["unreferenced_sections"].pop(".data")
            else:
                view["size"] = -1
            with self.subTest(change=change), self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)

    def test_card_callbacks_require_adjacent_owner_and_disjoint_tables(self):
        for change in ("owner", "table", "word", "ingress"):
            manifest = copy.deepcopy(self.manifest)
            module = next(m for m in manifest["modules"] if m["module"] == "LIBMCRD")
            if change == "owner":
                next(r for r in manifest["functions"] if r["symbol"] == "MemCardReadData")["span_kind"] = "export"
            elif change == "table":
                module["section_bindings"][".rdata"]["jump_tables"][0]["offset"] = 420
            elif change == "word":
                module["section_bindings"][".data"]["bound_offsets"].append(32)
            else:
                leaf = next(r for r in manifest["functions"] if r.get("span_kind") == "called_private_leaf")
                leaf["native_call"] = leaf["target_file_offset"]
            with self.subTest(change=change), self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)

    def test_private_callback_manifest_requires_retained_registration_context(self):
        for change in ("missing_caller", "caller_fragment", "hi", "end", "slot", "api"):
            manifest = copy.deepcopy(self.manifest)
            private = next(row for row in manifest["functions"]
                           if row.get("span_kind") == "referenced_private_function")
            evidence = private["private_function_evidence"]
            caller = next(row for row in manifest["functions"]
                          if row["module_id"] == private["module_id"]
                          and row["symbol"] == evidence["caller_symbol"])
            if change == "missing_caller":
                evidence["caller_symbol"] = "MissingCaller"
            elif change == "caller_fragment":
                caller["symbol"], caller["span_kind"] = ".text", "object_text_span"
            elif change == "hi":
                evidence["entry_hi_relocation"] = "0x60"
            elif change == "end":
                evidence["next_entry"] = "0x1B40"
            elif change == "slot":
                evidence["callback_slot"] = 6
            else:
                evidence["callback_api"] = "UnknownCallbackApi"
            with self.subTest(change=change), self.assertRaises(ValueError):
                sdk.validate_manifest(manifest)


class ReferencedPrivateSdkTests(unittest.TestCase):
    def setUp(self):
        self.text = SimpleNamespace(name=".text", data=bytearray(0x70), patches=[])
        self.obj = SimpleNamespace(sections={1: self.text}, xrefs={7: "VSyncCallbacks"},
                                   xdefs={1: ("Start", 1, 0), 2: ("NextCaller", 1, 0x20)})
        words = {0: 0x3C050000, 4: 0x24A50040, 8: 0x0C000000, 12: 0x24040007,
                 16: 0x03E00008, 0x20: 0x0C000000, 0x28: 0x03E00008,
                 0x38: 0x03E00008, 0x3C: 0x00601021,
                 0x40: 0x27BDFFE8, 0x44: 0xAFBF0010, 0x48: 0x10400003,
                 0x50: 0x24030001, 0x58: 0x8FBF0010, 0x5C: 0x27BD0018,
                 0x60: 0x03E00008, 0x68: 0x03E00008}
        for offset, value in words.items():
            struct.pack_into("<I", self.text.data, offset, value)
        expression = (("op", 0x2C), ("const", 0x40), ("secbase", 1))
        self.text.patches = [(0, 0x52, expression), (4, 0x54, expression),
                             (8, 0x4A, ("sym", 7)),
                             (0x20, 0x4A, (("op", 0x2C), ("const", 0x68), ("secbase", 1)))]
        self.module = dict(id="TEST", target_file="BIN/MOVIE.OVL", base_address="0x80146950",
                           text_placements=[dict(object_start="0x0", object_end="0x20", target_file_offset="0x10"),
                                            dict(object_start="0x40", object_end="0x68", target_file_offset="0x50")],
                           expected_relocations=3, section_bindings={},
                           external_bindings={"VSyncCallbacks": "0x800F7A54"})
        caller = dict(module_id="TEST", symbol="Start", object_text_offset="0x0", size=32)
        self.row = dict(module_id="TEST", symbol=".text", span_kind="referenced_private_function",
                        object_text_offset="0x40", target_file_offset="0x50", size=40,
                        private_function_evidence=dict(
                            caller_symbol="Start", callback_api="VSyncCallbacks", callback_slot=7,
                            entry_hi_relocation="0x0", entry_lo_relocation="0x4", registration_relocation="0x8",
                            previous_return="0x38", own_return="0x60", next_entry="0x68",
                            next_entry_caller_symbol="NextCaller", next_entry_relocation="0x20"))
        self.manifest = dict(functions=[caller, self.row])
        self.image = bytearray(0x90)
        self.image[0x10:0x80] = self.text.data
        struct.pack_into("<I", self.image, 0x10, 0x3C058014)
        struct.pack_into("<I", self.image, 0x14, 0x24A569A0)
        struct.pack_into("<I", self.image, 0x18, 0x0C000000 | ((0x800F7A54 >> 2) & 0x03FFFFFF))
        struct.pack_into("<I", self.image, 0x30, 0x0C000000 | ((0x801469C8 >> 2) & 0x03FFFFFF))

    def verify(self):
        sdk.verify_object(self.module, self.obj, self.image)
        with patch.object(sdk, "native_code_bounds", return_value=(0x10, 0x80)):
            return sdk.verify_source_span(self.row, self.obj, self.module, self.image, self.manifest)

    def replace_instruction(self, offset, value):
        struct.pack_into("<I", self.text.data, offset, value)
        struct.pack_into("<I", self.image, offset + 0x10, value)

    def test_complete_registered_private_callback_and_original_immutable(self):
        original = bytes(self.text.data)
        self.assertEqual(self.verify(), 0x40)
        self.assertEqual(bytes(self.text.data), original)
        with self.assertRaisesRegex(ValueError, "requires original-object"):
            sdk.verify_source_span(self.row, self.obj)

    def test_requires_original_hi_lo_kind_expression_symbol_and_complete_caller(self):
        for change in ("hi", "lo", "kind", "expression", "unknown", "symbol", "caller", "missing", "clippedcaller"):
            with self.subTest(change=change):
                self.setUp()
                if change in ("hi", "lo"):
                    self.row["private_function_evidence"]["entry_" + change + "_relocation"] = "0x10"
                elif change in ("kind", "expression", "unknown"):
                    off, kind, expr = self.text.patches[0]
                    if change == "kind": kind = 0x54
                    elif change == "unknown": expr = (("op", 0x2E), expr[1], expr[2])
                    else: expr = (("op", 0x2C), ("const", 0x44), ("secbase", 1))
                    self.text.patches[0] = off, kind, expr
                elif change == "symbol":
                    self.obj.xrefs[7] = "UnrelatedApi"
                elif change == "caller":
                    self.row["private_function_evidence"]["caller_symbol"] = "NextCaller"
                elif change == "missing":
                    self.manifest["functions"].pop(0)
                else:
                    self.manifest["functions"][0]["size"] = 28
                with self.assertRaises((ValueError, KeyError)):
                    self.verify()

    def test_api_slot_and_native_registration_operand_are_proven(self):
        for change in ("api", "slot", "native_slot", "native_entry"):
            with self.subTest(change=change):
                self.setUp()
                if change in ("api", "slot"):
                    self.row["private_function_evidence"]["callback_" + change] = "Wrong" if change == "api" else 6
                elif change == "native_slot":
                    self.replace_instruction(12, 0x24040006)
                else:
                    struct.pack_into("<I", self.image, 0x14, 0x24A569A4)
                with self.assertRaises(ValueError): self.verify()

    def test_rejects_clipped_extended_or_interior_private_spans(self):
        for start, size in ((0x40, 36), (0x40, 44), (0x44, 36)):
            with self.subTest(start=start, size=size):
                self.setUp()
                self.row["object_text_offset"], self.row["size"] = hex(start), size
                with self.assertRaises(ValueError): self.verify()

    def test_requires_previous_and_next_original_native_boundaries(self):
        for change in ("previous", "native_previous_delay", "next_expression", "next_kind", "next_caller", "native_next"):
            with self.subTest(change=change):
                self.setUp()
                if change == "previous": self.replace_instruction(0x38, 0)
                elif change == "native_previous_delay": struct.pack_into("<I", self.image, 0x4C, 0)
                elif change == "native_next": struct.pack_into("<I", self.image, 0x78, 0)
                elif change == "next_caller": self.row["private_function_evidence"]["next_entry_caller_symbol"] = "Start"
                else:
                    off, kind, expr = self.text.patches[-1]
                    self.text.patches[-1] = off, 0x52 if change == "next_kind" else kind, (
                        (("op", 0x2C), ("const", 0x6C), ("secbase", 1)) if change == "next_expression" else expr)
                with self.assertRaises(ValueError): self.verify()

    def test_rejects_unreachable_escaping_and_unsupported_control(self):
        for word in (0x10000003, 0x10400020, 0x08000000, 0x42000010, 0x00400008):
            with self.subTest(word=word):
                self.setUp()
                self.replace_instruction(0x48, word)
                with self.assertRaises(ValueError): self.verify()

    def test_original_and_native_outside_interior_targets_reject(self):
        for side in ("original", "native"):
            for kind in ("branch", "jump", "call"):
                with self.subTest(side=side, kind=kind):
                    self.setUp()
                    if side == "original":
                        if kind == "branch": self.replace_instruction(0x30, 0x10000005)
                        else:
                            struct.pack_into("<I", self.text.data, 0x30, 0x08000000 if kind == "jump" else 0x0C000000)
                            self.text.patches.append((0x30, 0x4A, (("op", 0x2C), ("const", 0x48), ("secbase", 1))))
                    else:
                        value = (0x10000005 if kind == "branch" else
                                 (0x08000000 if kind == "jump" else 0x0C000000) | ((0x801469A8 >> 2) & 0x03FFFFFF))
                        struct.pack_into("<I", self.image, 0x40, value)
                    with self.assertRaises(ValueError): self.verify()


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

    def test_actual_zero_relocations_and_nonzero_mismatch(self):
        self.module["expected_relocations"] = 0
        with self.assertRaisesRegex(ValueError, "relocation count differs"):
            sdk.verify_object(self.module, self.obj, self.image)
        self.obj.sections[1].patches = []
        struct.pack_into("<I", self.image, 0, 0x0C000000)
        sdk.verify_object(self.module, self.obj, self.image)
        self.module["expected_relocations"] = 1
        with self.assertRaisesRegex(ValueError, "relocation count differs"):
            sdk.verify_object(self.module, self.obj, self.image)

    def test_overlay_call_uses_registered_export_address_and_original_xref(self):
        self.obj.xrefs[7] = "_new_card"
        self.obj.sections[1].patches = [(0, 0x4A, ("sym", 7))]
        self.module["overlay_external_bindings"] = {
            "_new_card": {"module_id": "CARD_API", "symbol": "_new_card"}
        }
        exports = {("CARD_API", "_new_card"): 0x8014AC60}
        struct.pack_into("<I", self.image, 0, 0x0C000000 | ((0x8014AC60 >> 2) & 0x03FFFFFF))
        sdk.verify_object(self.module, self.obj, self.image, exports)
        exports[("CARD_API", "_new_card")] += 4
        with self.assertRaisesRegex(ValueError, "relocation operand differs"):
            sdk.verify_object(self.module, self.obj, self.image, exports)
        self.obj.xrefs[7] = "DifferentOriginalXref"
        with self.assertRaisesRegex(ValueError, "original object external symbol"):
            sdk.verify_object(self.module, self.obj, self.image, exports)

    def test_linking_preserves_original_object_words_and_relocations(self):
        data = bytes(self.obj.sections[1].data)
        patches = copy.deepcopy(self.obj.sections[1].patches)
        linked = sdk.verify_object(self.module, self.obj, self.image)
        self.assertEqual(bytes(self.obj.sections[1].data), data)
        self.assertEqual(self.obj.sections[1].patches, patches)
        self.assertEqual(linked[:4], self.image[:4])

    def mark_rdata_unreferenced(self):
        self.module["section_bindings"].pop(".rdata")
        self.module["unreferenced_sections"] = {".rdata": {"object_section": 2, "size": 4}}

    def test_unreferenced_section_is_not_a_native_data_claim(self):
        self.mark_rdata_unreferenced()
        self.image[8:12] = b"DIFF"
        sdk.verify_object(self.module, self.obj, self.image)

    def test_unreferenced_section_original_id_name_and_full_size(self):
        for change in ("id", "name", "size", "zero"):
            with self.subTest(change=change):
                self.setUp()
                self.mark_rdata_unreferenced()
                view = self.module["unreferenced_sections"][".rdata"]
                if change == "id":
                    view["object_section"] = 99
                elif change == "name":
                    view["object_section"] = 3
                else:
                    view["size"] = 0 if change == "zero" else 8
                with self.assertRaises(ValueError):
                    sdk.verify_object(self.module, self.obj, self.image)

    def test_direct_nested_and_xdef_references_cannot_omit_section(self):
        self.mark_rdata_unreferenced()
        self.obj.xdefs[11] = ("ReadOnlyWord", 2, 0)
        for expression in (
                ("secbase", 2),
                (("op", 0x2C), ("const", 0), ("secbase", 2)),
                (("op", 0x2C), ("const", 0),
                 (("op", 0x2C), ("const", 0), ("secbase", 2))),
                ("sym", 11)):
            self.obj.sections[1].patches = [(0, 0x4A, expression)]
            with self.subTest(expression=expression), self.assertRaisesRegex(ValueError, "unreferenced section"):
                sdk.verify_object(self.module, self.obj, self.image)

    def test_unknown_or_hidden_expression_terms_fail_closed(self):
        self.mark_rdata_unreferenced()
        for expression in (
                ("bank", 2),
                (("op", 0x22), ("const", 0), ("secbase", 2)),
                ("const", 0, ("secbase", 2)),
                (("op", 0x2C), ("const", 1), ("unknown", 2))):
            self.obj.sections[1].patches = [(0, 0x4A, expression)]
            with self.subTest(expression=expression), self.assertRaises(ValueError):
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


class OverlaySdkOriginalObjectTests(unittest.TestCase):
    def test_archive_and_member_fingerprints_are_independent(self):
        def archive(raw):
            header = b"MEMBER  " + bytes(4) + struct.pack("<II", 20, 20 + len(raw))
            return b"LIB\x01" + header + raw

        raw = b"original test object"
        source = archive(raw)
        obj = SimpleNamespace()
        module = {"library": "TEST.LIB", "module": "MEMBER",
                  "archive_sha256": sdk.sha(source), "object_sha256": sdk.sha(raw)}
        parsed = [SimpleNamespace(name="MEMBER", obj=obj)]
        with tempfile.TemporaryDirectory() as directory, patch.object(sdk, "parse_lib", return_value=parsed):
            path = Path(directory) / "TEST.LIB"
            path.write_bytes(source)
            self.assertIs(sdk.original_object(module, Path(directory)), obj)
            changed = archive(b"modified test object")
            path.write_bytes(changed)
            with self.assertRaisesRegex(ValueError, "archive fingerprint"):
                sdk.original_object(module, Path(directory))
            module["archive_sha256"] = sdk.sha(changed)
            with self.assertRaisesRegex(ValueError, "original SDK member"):
                sdk.original_object(module, Path(directory))

    def test_link_all_requires_target_original_export_before_success(self):
        base = 0x80146950
        call = 0x0C000000 | (((base + 4) >> 2) & 0x03FFFFFF)
        image = struct.pack("<2I", call, 0x03E00008)
        modules = []
        functions = []
        for module_id, symbol, offset, relocations in (
                ("CALLER", "Caller", 0, 1), ("TARGET", "TargetPublic", 4, 0)):
            modules.append({
                "id": module_id, "target_file": "BIN/MOVIE.OVL", "target_file_sha256": sdk.sha(image),
                "base_address": hex(base), "text_placements": [
                    {"object_start": "0x0", "object_end": "0x4", "target_file_offset": hex(offset)}],
                "expected_relocations": relocations, "external_bindings": {}, "section_bindings": {},
            })
            functions.append({
                "name": symbol, "module_id": module_id, "symbol": symbol,
                "target_file": "BIN/MOVIE.OVL", "object_text_offset": "0x0", "size": 4,
                "target_file_offset": hex(offset), "address": hex(base + offset),
                "target_sha256": sdk.sha(image[offset:offset + 4]),
            })
        modules[0]["overlay_external_bindings"] = {
            "TargetPublic": {"module_id": "TARGET", "symbol": "TargetPublic"}
        }
        caller = SimpleNamespace(
            sections={1: SimpleNamespace(name=".text", data=struct.pack("<I", 0x0C000000),
                                         patches=[(0, 0x4A, ("sym", 7))])},
            xrefs={7: "TargetPublic"}, xdefs={1: ("Caller", 1, 0)})
        target = SimpleNamespace(
            sections={1: SimpleNamespace(name=".text", data=image[4:], patches=[])},
            xrefs={}, xdefs={1: ("DifferentOriginalExport", 1, 0)})
        manifest = {"modules": modules, "functions": functions}
        with tempfile.TemporaryDirectory() as directory:
            folder = Path(directory)
            (folder / "BIN").mkdir()
            (folder / "BIN/MOVIE.OVL").write_bytes(image)
            with (patch.object(sdk, "load_manifest", return_value=manifest),
                  patch.object(sdk, "original_object", side_effect=[caller, target])):
                with self.assertRaisesRegex(ValueError, "export was not found uniquely"):
                    sdk.link_all(folder)
            target.xdefs[1] = ("TargetPublic", 1, 0)
            with (patch.object(sdk, "load_manifest", return_value=manifest),
                  patch.object(sdk, "original_object", side_effect=[caller, target])):
                self.assertEqual(sdk.link_all(folder), {"Caller": image[:4], "TargetPublic": image[4:]})


class OverlaySdkTrackingTests(unittest.TestCase):
    def test_alignment_requires_exact_return_fill_and_no_entry(self):
        import overlay_alignment as alignment

        row = dict(name="MOVIE", code_start="0x340", code_end="0x4580")
        raw = bytearray(0x4600)
        for start, _, delay, *_ in alignment.GAPS["MOVIE"]:
            struct.pack_into("<II", raw, start - 8, 0x03E00008, delay)
        self.assertEqual(alignment.verify(row, raw), 28)
        for site, word in ((0x13E4, 0), (0x13E8, 0), (0x430C, 1),
                           (0x4580, 0x8014AC58), (0x340, 0x0C000000 | (0x14AEA4 >> 2)),
                           (0x13C0, 0x1000000A)):
            changed = raw.copy()
            struct.pack_into("<I", changed, site, word)
            with self.subTest(site=site), self.assertRaises(ValueError):
                alignment.verify(row, changed)

    def test_alignment_cannot_hide_a_claim_or_changed_boundary(self):
        import overlay_progress as progress

        code, data = progress.scopes()
        owner = next(r for r in code["credited_exact_c"] if r["name"] == "MovieClose")
        for size in (88, 96):
            owner["size"] = size
            with patch.object(progress, "scopes", return_value=(code, data)), \
                    self.subTest(size=size), self.assertRaises(ValueError):
                progress.expected_overlay_units()

    def test_sdk_spans_occupy_one_code_partition(self):
        import overlay_progress as progress

        units = progress.expected_overlay_units()
        sdk_units = [row for row in units if row.get("sdk")]
        manifest = sdk.load_manifest()
        names = {row["name"] for row in sdk.all_function_rows(manifest)}
        sources = {row["name"]: row["source_path"] for row in manifest["source_functions"]}
        self.assertEqual({row["function"]: row["source_path"] for row in sdk_units
                          if row["function"] in sources}, sources)
        self.assertEqual({row["function"] for row in sdk_units}, names)
        self.assertTrue(all("sdk_library" in progress.overlay_categories(row) for row in sdk_units))
        self.assertFalse(any(row.get("function") == "movieGetPointedWordGuess" for row in units))
        movie = next(row for row in progress.scopes()[0]["overlays"] if row["name"] == "MOVIE")
        cursor = int(movie["code_start"], 16)
        gaps = {0x13EC: 0x13F0, 0x4304: 0x4310, 0x4554: 0x4560}
        for row in sorted((row for row in units if row["file"] == movie["file"]
                           and row["kind"] == "code"), key=lambda row: row["offset"]):
            cursor = gaps.pop(cursor, cursor)
            self.assertEqual(row["offset"], cursor)
            cursor += row["size"]
        self.assertFalse(gaps)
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
            patch.object(bytematch, "sdk_code_total", return_value=100),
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
