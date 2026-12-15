import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional/tools"))
import pal_link as pal


class RegionalLink(unittest.TestCase):
    def test_storage_follows_each_build_not_gp_or_us(self):
        for version in pal.report.select(None):
            with self.subTest(version=version["version"]):
                skips = pal.report.exclusions(version)
                runtime, fields, _ = pal.main_layout(version, skips, [])
                symbols = pal.joint.runtime_symbols(runtime, fields)
                uses = {k: int(a, 16) for row in pal.report.ledger_for(version)["functions"]
                        for k, a in row.get("group_linker_symbols", {}).items()}
                for name in (*pal.joint.TEXT_STORAGE, "gPointSourceHMD", "gDisplayInterruptPool"):
                    self.assertEqual(symbols[name], uses[name])
                with self.assertRaisesRegex(ValueError, "startup storage"):
                    pal.main_layout(dict(version, startup_bss=dict(version["startup_bss"], end="0x80146950")),
                                    skips, [])

    def test_counter_relocation_moves_only_later_fields(self):
        for pal_counter, expected in ((False, 140), (True, 172)):
            patches = [(0, 0x52, ("secbase", 61443)), (4, 0x54, ("secbase", 61443))]
            code, relocs = pal.joint.translate_patches(
                "SetVideoMode", "LIBETC.LIB", "VMODE", (bytes(8), patches, {}, {}),
                (61442, 0), {"CD_read_dma_mode"}, set(), pal_counter=pal_counter)
            self.assertEqual(int.from_bytes(code[4:], "little"), expected)
            self.assertEqual(relocs, [(0, 5, "CD_read_dma_mode"), (4, 6, "CD_read_dma_mode")])

    def test_rejects_inherited_script_and_unmatched_credit(self):
        linked = {"core/f": dict(kind="code", size=16), "main_data/data/d": dict(kind="data", size=4)}
        units = [dict(name="core/f", measures=dict(matched_code="16")),
                 dict(name="main_data/data/d", measures=dict(matched_data="4"))]
        self.assertEqual(pal.measure(linked, units), dict(functions=1, code=16, data=4))
        for name, kind in (("OBJ_SCEN.BNR:f", "code"), ("level_script/test", "data"), ("core/g", "code")):
            claimed = {**linked, name: dict(kind=kind, size=4)}
            extra = dict(name=name, measures={"matched_" + kind: 0 if name == "core/g" else 4})
            with self.assertRaisesRegex(ValueError, "Invalid regional joint credit"):
                pal.measure(claimed, units + [extra])
