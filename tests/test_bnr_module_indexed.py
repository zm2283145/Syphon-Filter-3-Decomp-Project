"""BNR module-base adapter flags and the indexed-reference row field.

The adapter tests need the bootstrapped local maspsx checkout and skip without it
(CI runs the unit tests before any toolchain exists)."""
import struct
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match_bnr_modules  # noqa: E402

HAVE_MASPSX = (ROOT / "local/toolchain/maspsx/maspsx.py").is_file()


def adapter(source, *flags):
    result = subprocess.run([sys.executable, str(ROOT / "tools/maspsx_adapter.py"), "--aspsx-version=2.79", *flags],
                            input=source.encode("ascii"), capture_output=True, check=True)
    return [line.split("#", 1)[0].strip() for line in result.stdout.decode("ascii").splitlines()
            if line.split("#", 1)[0].strip() and not line.startswith(".set")]


@unittest.skipUnless(HAVE_MASPSX, "local maspsx toolchain not bootstrapped")
class AdapterFlagTest(unittest.TestCase):
    INDEXED = "\t.text\n\tsw\t$2,D_A($4)\n\tlh\t$6,D_B+2($7)\n\taddu\t$2,$6,$6\n"

    def test_module_indexed_references(self):
        out = adapter(self.INDEXED, "--module-indexed-references=D_A,D_B")
        self.assertEqual(out[out.index("addu\t$at,$23,$4"):out.index("addu\t$at,$23,$4") + 3],
                         ["addu\t$at,$23,$4", "sw\t$2,%gp_rel(D_A)($at)", "nop"])
        self.assertEqual(out[out.index("addu\t$at,$23,$7"):out.index("addu\t$at,$23,$7") + 3],
                         ["addu\t$at,$23,$7", "lh\t$6,%gp_rel(D_B+2)($at)", "nop"])
        self.assertNotIn("lui\t$at,%hi(D_B+2)", out)

    def test_module_indexed_references_default_unchanged(self):
        out = adapter(self.INDEXED)
        self.assertIn("lui\t$at,%hi(D_B+2)", out)
        self.assertFalse(any("%gp_rel" in line for line in out))

    def test_gp_store_load_hazard(self):
        source = "\t.extern\tsmall, 4\n\t.text\n\tlh\t$2,2($17)\n\tsw\t$2,small\n\tj\t$31\n"
        plain = adapter(source)
        flagged = adapter(source, "--gp-store-load-hazard")
        at = plain.index("lh\t$2,2($17)")
        self.assertEqual(plain[at + 1], "sw\t$2,small")
        self.assertEqual(flagged[at + 1:at + 3], ["nop", "sw\t$2,small"])


class IndexedRowFieldTest(unittest.TestCase):
    MODULE = {"indexed_s7": [{"base": "0x2780", "words": 4, "loads": ["0x540"], "stores": ["0x7F4"]},
                             {"base": "0x27E0", "words": 4, "loads": ["0x5FC"], "stores": ["0x790"]},
                             {"base": "0x2840", "halfwords": 1, "loads": ["0xF58"], "stores": ["0x2F0"]}]}

    def row(self, **changes):
        row = {"name": "f", "linker_symbols": {},
               "module_word_references": {
                   "D_1B80": {"offset": 0x1B80, "size": 3072, "sites": {"address": [8]}},
                   "D_27E0": {"offset": 0x27E0, "size": 4, "sites": {"load": [16]}},
                   "D_2850": {"offset": 0x2850, "size": 4, "sites": {"load": [24]}}},
               "module_indexed_references": {"D_2780": 0x2780, "D_27E0": 0x27E0, "D_2840": 0x2840}}
        row.update(changes)
        return row

    def offsets(self, row):
        return match_bnr_modules.module_data_offsets(row, 0x1B5C, 10408, {}, self.MODULE)

    def test_fnpc_layout_accepted(self):
        offsets = self.offsets(self.row())
        self.assertEqual(offsets["D_2780"], 0x2780)
        self.assertEqual(offsets["D_1B80"], 0x1B80)

    def test_indexed_offset_must_be_an_evidenced_group(self):
        with self.assertRaises(ValueError):
            self.offsets(self.row(module_indexed_references={"D_2790": 0x2790}))

    def test_address_extent_may_not_overlap(self):
        row = self.row()
        row["module_word_references"]["D_1B80"]["size"] = 3076
        with self.assertRaises(ValueError):
            self.offsets(row)

    def test_width_rule(self):
        for size, sites in ((8, {"load": [8]}), (6, {"address": [8]}), (4, {"address": [8]})):
            row = self.row()
            row["module_word_references"]["D_1B80"] = {"offset": 0x1B80, "size": size, "sites": sites}
            with self.assertRaises(ValueError, msg=(size, sites)):
                self.offsets(row)


class MainReferenceEvidenceTest(unittest.TestCase):
    """Indexed MAIN field accesses, element addresses (SYM+N) and further guarded INIT calls."""
    BSS = {"start": "0x801221D8", "end": "0x80146950"}

    @staticmethod
    def body(*words):
        return b"".join(struct.pack("<I", w) for w in words)

    def test_indexed_field_access(self):
        # lui at,0x8013; addu at,at,v0; lh v0,0x2B86(at) -> gWeaponInfo (0x80132B80) + 6
        body = self.body(0x3C018013, 0x00220821, 0x84222B86)
        match_bnr_modules.verify_main_indexed_access(body, (0, 4, 8), 0x80132B86, self.BSS, "load_halfword")
        for address, kind in ((0x80132B88, "load_halfword"), (0x80132B86, "load_word"),
                              (0x80132B86, "load_byte")):
            with self.assertRaises(ValueError, msg=(address, kind)):
                match_bnr_modules.verify_main_indexed_access(body, (0, 4, 8), address, self.BSS, kind)
        # the access must use the computed base, and the add must index it
        with self.assertRaises(ValueError):
            match_bnr_modules.verify_main_indexed_access(self.body(0x3C018013, 0x00220821, 0x84422B86),
                                                         (0, 4, 8), 0x80132B86, self.BSS, "load_halfword")
        with self.assertRaises(ValueError):
            match_bnr_modules.verify_main_indexed_access(self.body(0x3C018013, 0x00201021, 0x84222B86),
                                                         (0, 4, 8), 0x80132B86, self.BSS, "load_halfword")

    def row(self, body, **fields):
        row = {"name": "f", "file_offset": 0, "size": len(body), "target_sha256": match_bnr_modules.sha256(body),
               "call_sites": {}, "linker_symbols": {}}
        row.update(fields)
        return row

    def test_element_address_and_indexed_rows(self):
        # lui a1,0x8014; addiu a1,a1,-0x7B8C (npcList + 20); lui at,0x8013; addu at,at,v0;
        # lb a1,0x2B82(at) (gWeaponInfo + 2); jr ra; nop
        body = self.body(0x3C058014, 0x24A58474, 0x3C018013, 0x00220821, 0x80252B82, 0x03E00008, 0)
        symbols = {"npcList": "0x80138460", "gWeaponInfo": "0x80132B80"}
        good = self.row(body, linker_symbols=symbols, main_bss_word_addresses={"npcList": [[0, 4, 20]]},
                        main_bss_indexed_accesses={"gWeaponInfo": [["load_sbyte", 8, 12, 16, 2]]})
        match_bnr_modules.verify_body(good, body, bss=self.BSS)
        for addresses, fields in (([[0, 4]], [["load_sbyte", 8, 12, 16, 2]]),
                                  ([[0, 4, 20]], [["load_sbyte", 8, 12, 16, 0]]),
                                  ([[0, 4, -4]], [["load_sbyte", 8, 12, 16, 2]]),
                                  ([[0, 4, 20]], [["load_byte", 8, 12, 16, 2]])):
            row = self.row(body, linker_symbols=symbols, main_bss_word_addresses={"npcList": addresses},
                           main_bss_indexed_accesses={"gWeaponInfo": fields})
            with self.assertRaises(ValueError, msg=(addresses, fields)):
                match_bnr_modules.verify_body(row, body, bss=self.BSS)

    def test_additional_init_call_sites(self):
        # li v0,2; bne a0,v0,+28; nop; jal INIT; nop; jal INIT; nop; jr ra; nop
        body = self.body(0x24020002, 0x14820005, 0, 0x0C058000, 0, 0x0C058000, 0, 0x03E00008, 0)
        call = {"symbol": "LevelCreateGOBJ", "site": 12, "guard": 4, "message": 0}
        match_bnr_modules.verify_init_guard({"file_offset": 0, "init_call": dict(call, additional_sites=[20])}, body)
        self.assertEqual([c["site"] for c in match_bnr_modules.init_calls(
            {"init_call": dict(call, additional_sites=[20])})], [12, 20])
        for extra in ([28], [12], [20, 20], [2]):
            with self.assertRaises(ValueError, msg=extra):
                match_bnr_modules.verify_init_guard({"file_offset": 0, "init_call": dict(call, additional_sites=extra)},
                                                    body)


if __name__ == "__main__":
    unittest.main()