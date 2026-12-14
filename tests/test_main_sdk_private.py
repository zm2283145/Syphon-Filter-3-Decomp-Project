from pathlib import Path
import json
import struct
import sys
import unittest
from copy import deepcopy
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import main_sdk_private as private
import match_overlay_sdk as overlay


class MainSdkPrivateTests(unittest.TestCase):
    def test_cd_bios_stops_before_initintr_and_requires_switch_and_callers(self):
        raw = json.loads((ROOT / "config/sdk_functions.json").read_text())
        for case in ("initintr", "caller", "switch", "relocations"):
            manifest = deepcopy(raw)
            module = next(m for m in manifest["private_modules"] if m["module"] == "BIOS")
            if case == "initintr":
                module["text_placements"][0]["object_end"] = "0x1150"
            elif case == "caller":
                module["entry_callers"].pop()
            elif case == "switch":
                module["section_bindings"][".rdata"]["jump_tables"][0]["count"] -= 1
            else:
                module["expected_relocations"] -= 1
            with self.subTest(case=case), self.assertRaises(ValueError):
                private.validate_private_modules(manifest)

    def test_private_rows_require_pinned_nonoverlapping_placements(self):
        raw = json.loads((ROOT / "config/sdk_functions.json").read_text())
        modules, grouped = private.validate_private_modules(raw)
        self.assertTrue(modules and all(grouped.values()))
        for case in ("range", "digest", "symbol", "library"):
            m = deepcopy(raw)
            member = m["private_modules"][0]
            if case == "range":
                member["text_placements"].append(member["text_placements"][0])
            elif case == "digest":
                member["object_sha256"] = "x" * 64
            elif case == "library":
                member["library"] = "../LIBCD.LIB"
            else:
                next(r for r in m["functions"] if "object_text_offset" in r)["symbol"] = "invented_export"
            with self.subTest(case=case), self.assertRaises(ValueError):
                private.validate_private_modules(m)

    def test_signed_branch_cfg_preserves_complete_body(self):
        # A valid blez skips one instruction and reaches the same return.
        def check(branch, permit):
            body = struct.pack("<5I", branch, 0, 0x24020001, 0x03e00008, 0)
            overlay.verify_private_cfg(body, 0, len(body), lambda offset, word: None,
                                       signed_branches=permit)
        check(0x18800002, True)
        for branch, permit in [(0x18800002, False), (0x18000002, True),
                               (0x18810002, True), (0x18800004, True)]:
            with self.subTest(branch=branch, permit=permit), self.assertRaises(ValueError):
                check(branch, permit)
