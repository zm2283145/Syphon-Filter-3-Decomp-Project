import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional/tools"))
from bnr_inventory import JR_RA, bounds, describe
from report_regional import bnr_match_rows, bnr_scopes, file_categories


class RegionalBnrInventoryTests(unittest.TestCase):
    def test_hashes_separate_the_final_delay_slot_from_the_tail(self):
        body = struct.pack("<4I", JR_RA, 0, JR_RA, 0x24020001)
        first = describe(body + b"\0\0", bounds(body + b"\0\0"))
        second = describe(body + b"\0\1", bounds(body + b"\0\1"))
        self.assertEqual(first["code_end"], len(body))
        self.assertEqual(first["code_sha256"], second["code_sha256"])
        self.assertNotEqual(first["tail_sha256"], second["tail_sha256"])
        self.assertFalse(first["tail_nonzero"])
        self.assertTrue(second["tail_nonzero"])

    def test_truncated_last_return_leaves_scope_unknown(self):
        body = struct.pack("<3I", JR_RA, 0, JR_RA)
        result = describe(body, bounds(body))
        self.assertEqual(result["scope"], "unknown")
        self.assertNotIn("code_sha256", result)

    def test_selects_region_and_counts_identical_payload_only_once(self):
        body = struct.pack("<2I", JR_RA, 0)
        known = dict(describe(body, len(body)), placements={"pal-f": 3, "pal-i": 1})
        unknown = dict(describe(b"not bounded", None), placements={"pal-f": 1})
        inventory = {"modules": {
            "OBJ_A.BNR": {"shared_hash": known},
            "OBJ_B.BNR": {"shared_hash": known},
            "OBJ_C.BNR": {"unknown_hash": unknown},
        }}
        scopes, unmapped = bnr_scopes({"build": "pal-f"}, inventory)
        self.assertEqual([(row["file"], row["code_start"], row["code_end"]) for row in scopes],
                         [("BNR/OBJ_A.BNR", "0x0", "0x8")])
        self.assertEqual(file_categories(scopes[0]), ["overlay_code", "bnr_code", "overlay_obj_a"])
        self.assertEqual([row["file"] for row in unmapped], ["OBJ_C.BNR"])
        self.assertEqual(bnr_scopes({"build": "pal-g"}, inventory), ([], []))

    def test_only_allowlisted_address_independent_bnr_bodies_receive_credit(self):
        scope = {"module": "OBJ_A.BNR", "file": "BNR/OBJ_A.BNR",
                 "file_sha256": "verified", "code_end": "0x18"}
        proof = {"OBJ_A.BNR": {"payloads": ["verified"], "functions": ["Leaf"]}}
        leaf = {"name": "Leaf", "file_offset": 8, "size": 8, "relative_entry_chain": [[0, 8]]}
        module = {"id": "OBJ_A", "name": "OBJ_A.BNR", "functions": [leaf]}
        self.assertEqual(bnr_match_rows([dict(scope, file_sha256="changed")], proof, [module]), [])
        self.assertEqual(bnr_match_rows([scope], proof, [module]),
                         [dict(leaf, file="BNR/OBJ_A.BNR", module_id="OBJ_A")])
        for mutation in ({"size": 20}, {"linker_symbols": {"Global": "0x80120000"}},
                         {"relative_entry_chain": []}):
            with self.subTest(mutation=mutation), self.assertRaisesRegex(ValueError, "regional BNR proof"):
                bnr_match_rows([scope], proof, [dict(module, functions=[dict(leaf, **mutation)])])


if __name__ == "__main__":
    unittest.main()
