import contextlib
import copy
import hashlib
import io
import json
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import match_level_overlays as matcher
import overlay_progress as progress


class LevelOverlayTests(unittest.TestCase):
    def test_africa2_class_requires_live_boulder_models_and_exclusive_owner(self):
        world = bytearray(0x190)
        struct.pack_into("<12I", world, 0, 0, 0, 3, 3, 0, 0, 0, 0x30, 0x6C, 0, 0, 0)
        for index, name in enumerate((b"BOULD.TMD", b"BOULDB.TMD", b"BOULDC.TMD")):
            offset = 0x160 + 16 * index
            struct.pack_into("<HHI", world, 0x30 + 20 * index, 112, 0, offset)
            struct.pack_into("<I", world, 0x6C + 76 * index, index)
            world[offset:offset + len(name)] = name
        dlf = struct.pack("<4I", len(world) + 16, 0, 0, 16) + world
        entries = [None, None, ("DLF.RFF", 1, 1)]
        fog = bytes(2048) + dlf.ljust(2048, b"\0")
        matcher.verify_africa2_dispatch_class("FOG/AFRICA2.FOG", "AFRICA2.OVL", entries, fog)
        with self.assertRaisesRegex(ValueError, "competing owner"):
            matcher.verify_africa2_dispatch_class("FOG/JUNGLE3.FOG", "JUNGLE3.OVL", entries, fog)
        without_use = bytearray(fog)
        struct.pack_into("<I", without_use, 2048 + 16 + 0x6C, 1)
        with self.assertRaisesRegex(ValueError, "all three packed AFRICA2 boulders"):
            matcher.verify_africa2_dispatch_class("FOG/AFRICA2.FOG", "AFRICA2.OVL", entries, without_use)

    def test_partitions_unique_modules_without_data_or_copy_credit(self):
        units = progress.level_overlay_units()
        self.assertEqual(sum(row["size"] for row in units), 9748)
        self.assertEqual(sum(row["size"] for row in units if row["recovered"]), 9748)
        self.assertEqual(sum(row["recovered"] for row in units), 23)
        self.assertEqual(sum(row["size"] for row in units if row["file"] == "FOG/GENERIC.OVL"), 8)
        self.assertEqual(progress.category_totals(units, 0, 0)["level_overlay_code"],
                         [9748, 9748, 0, 0])
        for module in progress.level_modules():
            ranges = [(row["offset"], row["offset"] + row["size"])
                      for row in units if row["file"] == "FOG/" + module["name"]]
            self.assertEqual(ranges[0][0], module["code_start"])
            self.assertEqual(ranges[-1][1], module["code_end"])
            self.assertTrue(all(a[1] == b[0] for a, b in zip(ranges, ranges[1:])))

    def test_same_virtual_entry_compiles_in_separate_module_images(self):
        manifest = progress.level_functions()
        with patch("match_shared.BUILD", matcher.match_shared.BUILD), \
                patch("match_shared.compile_worker") as compile_worker:
            matcher.build_worker(manifest)
        compiled = [call.args[0]["functions"] for call in compile_worker.call_args_list]
        self.assertEqual(len(compiled), 5)
        self.assertEqual([len(rows) for rows in compiled], [1, 1, 4, 7, 10])
        self.assertEqual([[row["address"] for row in rows] for rows in compiled],
                         [["0x80150978"], ["0x80150978"], ["0x80150978", "0x801510C4", "0x80150F54", "0x80150998"],
                          ["0x80150D08", "0x80151454", "0x8015156C", "0x80151600", "0x801516EC", "0x80150990", "0x80150D30"],
                          ["0x80150980", "0x80150D84", "0x80150E68", "0x80150EDC", "0x801515F4", "0x80150F68", "0x801509BC", "0x80150BCC", "0x80151680", "0x80151128"]])
        self.assertNotEqual(compiled[0][0]["module"], compiled[1][0]["module"])

    def test_level_call_can_select_authenticated_init_code(self):
        row = next(row for row in progress.level_functions()["functions"]
                   if row["name"] == "SF3FOG_Africa2BoulderDispatch")
        reference = row["function_references"]["PathSetupEX"]
        self.assertEqual((reference["module"], reference["file_offset"]), ("INIT.OVL", 0xAAD0))
        code = bytes(36)
        sample = dict(row, function_references={"PathSetupEX": dict(reference,
                            file_offset=4, sha256=matcher.digest(code))})
        matcher.verify_function_references(sample, b"", None, bytes(4) + code)
        with self.assertRaises(ValueError):
            matcher.verify_function_references(sample, bytes(4) + code, None, b"")

    def test_rejects_wrong_module_extent_fingerprint_and_source(self):
        original = progress.level_functions()
        for field, value in (("module", "MISSING.OVL"), ("size", True),
                             ("file_offset", 41), ("size", 12),
                             ("sector_sha256", "0" * 64),
                             ("target_sha256", "0" * 64),
                             ("source_path", "src/recovered/../../outside.c")):
            manifest = copy.deepcopy(original)
            manifest["functions"][0][field] = value
            with self.subTest(field=field), \
                    patch("overlay_progress.LEVEL_FUNCTIONS") as path:
                path.read_text.return_value = json.dumps(manifest)
                with self.assertRaises(ValueError):
                    progress.level_functions()

    def test_rejects_overlap_and_invalid_write_binding(self):
        original = progress.level_functions()
        variants = []
        overlap = copy.deepcopy(original)
        row = dict(overlap["functions"][1], name="overlap", file_offset=44)
        overlap["functions"].append(row)
        variants.append(overlap)
        for field, value in (("minimum_write_bytes", {"sf3_fog_africa2_word_a": True,
                                                      "sf3_fog_africa2_word_b": 4,
                                                      "sf3_fog_africa2_byte": 1}),
                             ("symbol_sites", {}),
                             ("linker_symbols", {"sf3_fog_africa2_word_a": "0x80150978",
                                                  "sf3_fog_africa2_word_b": "0x801511B0",
                                                  "sf3_fog_africa2_byte": "0x801511B4"})):
            manifest = copy.deepcopy(original)
            manifest["functions"][1][field] = value
            variants.append(manifest)
        for manifest in variants:
            with patch("overlay_progress.LEVEL_FUNCTIONS") as path:
                path.read_text.return_value = json.dumps(manifest)
                with self.assertRaises(ValueError):
                    progress.level_functions()

    def test_native_binding_uses_signed_low_and_real_store_width(self):
        body = struct.pack("<II", 0x3C018016, 0xAC2091AC)
        row = {"size": 8, "target_sha256": hashlib.sha256(body).hexdigest(),
               "symbol_sites": {"word": [0, 4]}, "minimum_write_bytes": {"word": 4},
               "linker_symbols": {"word": "0x801591AC"}}
        matcher.verify_function_bindings(row, body)
        bad_address = dict(row, linker_symbols={"word": "0x801691AC"})
        with self.assertRaises(ValueError):
            matcher.verify_function_bindings(bad_address, body)
        for upper, store in ((0x3C028016, 0xAC2091AC),
                             (0x3C218016, 0xAC2091AC),
                             (0x3C018016, 0xA42091AC)):
            changed = struct.pack("<II", upper, store)
            changed_row = dict(row, target_sha256=hashlib.sha256(changed).hexdigest())
            with self.assertRaises(ValueError):
                matcher.verify_function_bindings(changed_row, changed)

    def test_native_indexed_read_needs_the_same_base_and_width(self):
        row = {"size": 12, "symbol_sites": {"table": [0, 4, 8]},
               "minimum_read_bytes": {"table": 4}, "linker_symbols": {"table": "0x80109234"}}
        # lui t0,0x8011 / addu t0,t0,t1 / lw a0,-0x6DCC(t0)
        words = [0x3C088011, 0x01094021, 0x8D049234]
        def verify(instructions):
            body = struct.pack("<3I", *instructions)
            matcher.verify_function_bindings(dict(row, target_sha256=matcher.digest(body)), body)
        verify(words)
        for index, other in ((1, 0x01094023), (1, 0x01294021), (1, 0x01094821),
                             (2, 0x8D249234), (2, 0x91049234)):
            with self.subTest(index=index, word=other), self.assertRaises(ValueError):
                verify(words[:index] + [other] + words[index + 1:])

    def test_expanded_division_checks_guards_and_result_register(self):
        row = {"size": 44, "expanded_div_offset": 0, "symbol_sites": {}}
        # Synthetic signed remainder of a0 by a1, returning the result in t0.
        words = [0x0085001A, 0x14A00002, 0, 0x0007000D, 0x2401FFFF, 0x14A10004,
                 0x3C018000, 0x14810002, 0, 0x0006000D, 0x00004010]
        def verify(instructions):
            body = struct.pack("<11I", *instructions)
            matcher.verify_function_bindings(dict(row, target_sha256=matcher.digest(body)), body)
        verify(words)
        for index, other in ((0, 0x0085001B), (1, 0x14800002), (3, 0),
                             (7, 0x14A10002), (9, 0), (10, 0x00004012)):
            with self.subTest(index=index, word=other), self.assertRaises(ValueError):
                verify(words[:index] + [other] + words[index + 1:])

        row["expanded_div_result"] = "quotient"
        verify(words[:-1] + [0x00004012])
        with self.assertRaises(ValueError):
            verify(words)

    def test_main_bss_write_requires_opt_in_and_stays_out_of_other_regions(self):
        symbol = "sf3_fog_object_event_hook"
        for address, bss_writes in (("0x801222A8", []), ("0x8008B8E4", [symbol]),
                                    ("0x801221D4", [symbol]), ("0x80146950", [symbol])):
            manifest = progress.level_functions()
            row = next(r for r in manifest["functions"] if r["name"] == "SF3FOG_Jungle3Install")
            row["linker_symbols"][symbol] = address
            row["main_bss_writes"] = bss_writes
            with self.subTest(address=address), patch("overlay_progress.LEVEL_FUNCTIONS") as path:
                path.read_text.return_value = json.dumps(manifest)
                with self.assertRaises(ValueError):
                    progress.level_functions()

    def test_init_entry_must_point_to_function_start(self):
        row = {"file_offset": 0xD9C, "init_entry_word_offset": 4}
        base = 0x80150950
        data = bytes(4) + struct.pack("<I", base + row["file_offset"])
        matcher.verify_init_entry(row, data, base)
        for bad in (data[:-1], data[:4] + struct.pack("<I", base + row["file_offset"] + 4)):
            with self.assertRaises(ValueError):
                matcher.verify_init_entry(row, bad, base)

    def test_init_callback_ownership_depends_on_selected_bank_not_address(self):
        base = 0x80150950
        init = bytes(4) + struct.pack("<II", base + 40, base + 40)
        banks = ["GENERIC.OVL", "AFRICA2.OVL"]
        slots = {"generic": [0], "africa": [1]}
        manifest = {
            "runtime_evidence": {"init_callback_table_offset": 4, "init_callback_slots": slots},
            "functions": [
                {"name": "generic", "module": banks[0], "file_offset": 40},
                {"name": "africa", "module": banks[1], "file_offset": 40},
            ],
        }
        matcher.verify_init_callbacks(manifest, init, base, banks)
        with self.assertRaisesRegex(ValueError, "slot 0"):
            matcher.verify_init_callbacks(manifest, init, base, banks[::-1])
        slots["africa"] = []
        with self.assertRaisesRegex(ValueError, "cover"):
            matcher.verify_init_callbacks(manifest, init, base, banks)

    def test_data_address_view_cannot_claim_code_bss_or_padding(self):
        symbol = "sf3_fog_africa2_smoke_direction"
        for address in ("0x80037684", "0x801222A8", "0x801510C4", "0x801511B8"):
            manifest = progress.level_functions()
            row = next(r for r in manifest["functions"] if r["name"] == "SF3FOG_Africa2Smoke")
            row["linker_symbols"][symbol] = address
            with self.subTest(address=address), patch("overlay_progress.LEVEL_FUNCTIONS") as path:
                path.read_text.return_value = json.dumps(manifest)
                with self.assertRaises(ValueError):
                    progress.level_functions()

    def test_explicit_main_bss_address_views_stay_in_main_bss(self):
        symbol = "arenaOtherText"
        for address, views in (("0x8012D690", []), ("0x801221D4", [symbol]),
                               ("0x80146950", [symbol]), ("0x8012D690", ["arenaPlayer"])):
            manifest = progress.level_functions()
            row = next(r for r in manifest["functions"] if r["name"] == "SF3FOG_Arena1ClearInteraction")
            row["linker_symbols"][symbol] = address
            row["main_bss_address_views"] = views
            with self.subTest(address=address, views=views), patch("overlay_progress.LEVEL_FUNCTIONS") as path:
                path.read_text.return_value = json.dumps(manifest)
                with self.assertRaises(ValueError):
                    progress.level_functions()

    def test_prefix_address_views_exclude_the_header_and_code(self):
        symbol = "jungleInitialRecord"
        for address in ("0x80150974", "0x80150984", "0x80150990"):
            manifest = progress.level_functions()
            row = next(r for r in manifest["functions"] if r["name"] == "SF3FOG_Jungle3FirstHook")
            row["linker_symbols"][symbol] = address
            with self.subTest(address=address), patch("overlay_progress.LEVEL_FUNCTIONS") as path:
                path.read_text.return_value = json.dumps(manifest)
                with self.assertRaises(ValueError):
                    progress.level_functions()

    def test_native_data_address_requires_address_materialization_not_store(self):
        row = {"size": 8, "symbol_sites": {"state": [0, 4]}, "data_address_views": {"state": 4},
               "linker_symbols": {"state": "0x80151168"}}
        body = struct.pack("<II", 0x3C048015, 0x24841168)
        matcher.verify_function_bindings(dict(row, target_sha256=hashlib.sha256(body).hexdigest()), body)
        changed = struct.pack("<II", 0x3C048015, 0xAC841168)
        with self.assertRaises(ValueError):
            matcher.verify_function_bindings(
                dict(row, target_sha256=hashlib.sha256(changed).hexdigest()), changed)

    def test_original_validation_requires_paired_inputs_before_building(self):
        for argument in ("--image", "--target-exe"):
            with patch("sys.argv", ["match_level_overlays.py", argument, "missing"]), \
                    patch("match_level_overlays.bootstrap") as bootstrap, \
                    contextlib.redirect_stderr(io.StringIO()):
                with self.assertRaises(SystemExit) as exit:
                    matcher.main()
                self.assertEqual(exit.exception.code, 2)
                bootstrap.assert_not_called()

    def test_native_read_and_call_bindings_do_not_accept_store_or_jump(self):
        body = struct.pack("<III", 0x3C018012, 0x8C22236C, 0x0C010F71)
        row = {"size": 12, "target_sha256": hashlib.sha256(body).hexdigest(),
               "symbol_sites": {"gate": [0, 4], "callee": [8]},
               "minimum_read_bytes": {"gate": 4},
               "linker_symbols": {"gate": "0x8012236C", "callee": "0x80043DC4"},
               "function_references": {"callee": {"address": "0x80043DC4",
                                                  "size": 212, "sha256": "0" * 64}}}
        matcher.verify_function_bindings(row, body)
        for load, call in ((0xAC22236C, 0x0C010F71), (0x8C22236C, 0x08010F71)):
            changed = struct.pack("<III", 0x3C018012, load, call)
            with self.assertRaises(ValueError):
                matcher.verify_function_bindings(
                    dict(row, target_sha256=hashlib.sha256(changed).hexdigest()), changed)

    def test_same_module_callee_requires_scoped_identity_offset_and_fingerprint(self):
        original = progress.level_functions()
        name = "sf3_fog_jungle3_vector_call"
        for field, value in (("module", "AFRICA2.OVL"), ("file_offset", True),
                             ("file_offset", 996), ("size", 0x1000),
                             ("sha256", "invalid"), ("address", "0x80043DC4")):
            manifest = copy.deepcopy(original)
            row = next(r for r in manifest["functions"] if name in r.get("function_references", {}))
            row["function_references"][name][field] = value
            with self.subTest(field=field), patch("overlay_progress.LEVEL_FUNCTIONS") as path:
                path.read_text.return_value = json.dumps(manifest)
                with self.assertRaises(ValueError):
                    progress.level_functions()

    def test_same_module_callee_verifies_entire_payload_not_main_image(self):
        code = struct.pack("<II", 0x03E00008, 0)
        reference = {"module": "JUNGLE3.OVL", "file_offset": 4,
                     "address": "0x80150954", "size": len(code),
                     "sha256": hashlib.sha256(code).hexdigest()}
        row = {"module": "JUNGLE3.OVL", "function_references": {"callee": reference}}
        native = Mock(side_effect=AssertionError("Must not read main image"))
        matcher.verify_function_references(row, bytes(4) + code, native)
        for payload in (bytes(4) + code[:-4], bytes(4) + code[:-1] + b"\x01"):
            with self.assertRaises(ValueError):
                matcher.verify_function_references(row, payload, native)
        cross_module = dict(row, module="AFRICA2.OVL")
        with self.assertRaises(ValueError):
            matcher.verify_function_references(cross_module, bytes(4) + code, native)
        native.assert_not_called()

    def test_function_address_requires_a_consecutive_same_module_binding(self):
        name = "sf3_fog_jungle3_first_hook"
        for field, value in (("binding", "call"), ("module", "AFRICA2.OVL"),
                             ("file_offset", 68), ("sites", [76, 84])):
            manifest = progress.level_functions()
            row = next(r for r in manifest["functions"] if r["name"] == "SF3FOG_Jungle3ObjectEvent")
            if field == "sites":
                row["symbol_sites"][name] = value
            else:
                row["function_references"][name][field] = value
            with self.subTest(field=field), patch("overlay_progress.LEVEL_FUNCTIONS") as path:
                path.read_text.return_value = json.dumps(manifest)
                with self.assertRaises(ValueError):
                    progress.level_functions()

    def test_native_function_address_checks_signed_pair_and_destination_register(self):
        binding = {"binding": "address"}
        row = {"size": 8, "symbol_sites": {"hook": [0, 4]},
               "function_references": {"hook": binding},
               "linker_symbols": {"hook": "0x80158990"}}
        body = struct.pack("<II", 0x3C058016, 0x24A58990)
        matcher.verify_function_bindings(dict(row, target_sha256=hashlib.sha256(body).hexdigest()), body)
        for low_word in (0x24A78990, 0x34A58990, 0x24A58994):
            body = struct.pack("<II", 0x3C058016, low_word)
            with self.subTest(low_word=low_word), self.assertRaises(ValueError):
                matcher.verify_function_bindings(
                    dict(row, target_sha256=hashlib.sha256(body).hexdigest()), body)

    def test_raw_provenance_bytes_survive_autocrlf_checkout(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)

            def git(*args):
                subprocess.run(["git", *args], cwd=root, check=True,
                               stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)

            git("init", "--quiet")
            git("config", "core.autocrlf", "true")
            (root / ".gitattributes").write_bytes((progress.ROOT / ".gitattributes").read_bytes())
            paths = ("config/overlay_code_scope.json", "config/overlay_data_scope.json",
                     "config/level_overlay_scope.json",
                     "config/level_overlay_functions.json",
                     "config/progress/SCUS_946.40_MAIN/report.json",
                     "config/progress/SCUS_946.40_MAIN/provenance.json",
                     "config/progress/SCUS_946.40_MAIN/build.json")
            for name in paths:
                file = root / name
                file.parent.mkdir(parents=True, exist_ok=True)
                file.write_bytes(b'{\n  "raw_hash_input": true\n}\n')
            git("add", ".")
            for name in paths:
                (root / name).unlink()
            git("checkout-index", "--all", "--force")
            self.assertTrue(all((root / name).read_bytes() ==
                                b'{\n  "raw_hash_input": true\n}\n' for name in paths))


if __name__ == "__main__":
    unittest.main()
