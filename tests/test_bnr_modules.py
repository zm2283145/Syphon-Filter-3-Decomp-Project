import hashlib
import json
from unittest.mock import patch
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import overlay_progress as progress  # noqa: E402
import inherited_scen  # noqa: E402
from match_bnr_modules import (  # noqa: E402
    local_call_targets, module_byte_offsets, module_data_offsets, verify_body, verify_main_direct_access,
    verify_dispatch_route, verify_init_guard, verify_init_reference, verify_main_reference, verify_module_byte_accesses, verify_module_word_references,
    verify_indexed_s7, verify_parts_callback, verify_timer_entry,
)


class BnrModuleScopeTests(unittest.TestCase):
    def test_inherited_proof_is_specific_to_senate2(self):
        module = next(m for m in progress.bnr_modules() if m["id"] == "OBJ_SCEN")
        for change in (dict(id="OBJ_FIRE"), dict(placements=[]), dict(file_sha256="0"*64),
                       dict(functions=[]), dict(dispatch_kinds=[113])):
            with self.subTest(change=change), self.assertRaises(ValueError):
                inherited_scen.rows(dict(module, **change))
        with self.assertRaisesRegex(ValueError, "payload"):
            inherited_scen.verify_payload(module, bytes(5160))
        with self.assertRaisesRegex(ValueError, "relocation"):
            inherited_scen.verify_code(module, bytes(3032))
        with patch.object(inherited_scen, "ROOT") as root, self.assertRaisesRegex(ValueError, "source"):
            (root / "src").read_bytes.return_value = b"changed C"
            inherited_scen.rows(module)
        proof = json.loads(inherited_scen.MANIFEST.read_bytes())
        proof["functions"][0]["linker_symbols"]["sf_func_800265F4"] = "0x800C583C"
        with patch.object(inherited_scen, "MANIFEST") as manifest, self.assertRaisesRegex(ValueError, "bindings"):
            manifest.read_bytes.return_value = json.dumps(proof).encode()
            inherited_scen.rows(module)

    def test_only_scen_code_is_inherited(self):
        inherited = [u for u in progress.bnr_overlay_units() + progress.bnr_data_units()
                     if "bnr_inherited_code" in progress.overlay_categories(u)]
        self.assertEqual({(u["file"], u["kind"]) for u in inherited}, {("BNR/OBJ_SCEN.BNR", "code")})
        self.assertEqual(sum(u["size"] for u in inherited), 3032)

    def test_indexed_s7_requires_paired_access_and_in_file_displacement(self):
        group = dict(base="0x10", halfwords=1, loads=["0x0"], stores=["0x8"])
        module = dict(code=dict(end="0x10"), indexed_s7=[group])
        words = [0x02E20821, 0x84230010, 0x02E40821, 0xA4230010, 0]
        verify_indexed_s7(module, struct.pack("<5I", *words))
        for index, value in ((0, 0x02C20821), (1, 0x84430010), (3, 0x84230010), (3, 0xA4230012)):
            changed = words.copy()
            changed[index] = value
            with self.subTest(index=index, value=value), self.assertRaises(ValueError):
                verify_indexed_s7(module, struct.pack("<5I", *changed))
        with self.assertRaisesRegex(ValueError, "storage evidence"):
            verify_indexed_s7(module, struct.pack("<4I", *words[:4]))

    def test_initialized_main_access_checks_width_and_load_direction(self):
        section = {"start": "0x80122046", "end": "0x8012204A"}
        operands = struct.pack("<II", 0x3C028012, 0x90422048)
        verify_main_direct_access(operands, [0, 4], 0x80122048, section, "load_byte")
        for address, kind in ((0x80122049, "load_byte"), (0x80122048, "store_byte"),
                              (0x80122047, "store_halfword"), (0x8012204A, "load_byte")):
            with self.subTest(address=address, kind=kind), self.assertRaises(ValueError):
                verify_main_direct_access(operands, [0, 4], address, section, kind)

    def test_scope_is_code_only_and_exactly_partitioned(self):
        modules = progress.bnr_modules()
        self.assertEqual(len(modules), 26)
        units = progress.bnr_overlay_units()
        self.assertEqual(len(units), 128)
        self.assertEqual(sum(unit["size"] for unit in units), 73008)
        recovered = [unit for unit in units if unit["recovered"]]
        self.assertEqual([(u["file"], u["offset"], u["size"]) for u in recovered],
                         [("BNR/OBJ_BEAM.BNR", 0, 316), ("BNR/OBJ_BEAM.BNR", 0x13C, 136),
                          ("BNR/OBJ_DOOR.BNR", 0, 1948),
                          ("BNR/OBJ_DOOR.BNR", 0x79C, 504), ("BNR/OBJ_DOOR.BNR", 0x994, 264),
                          ("BNR/OBJ_DOOR.BNR", 0xA9C, 172), ("BNR/OBJ_DOOR.BNR", 0xB48, 176),
                          ("BNR/OBJ_DORP.BNR", 0, 2244),
                          ("BNR/OBJ_DORP.BNR", 0x8C4, 884), ("BNR/OBJ_DORP.BNR", 0xC38, 176),
                          ("BNR/OBJ_DORP.BNR", 0xCE8, 216), ("BNR/OBJ_EFX.BNR", 0, 488)] +
                         [("BNR/OBJ_ELEV.BNR", 0, 1480), ("BNR/OBJ_ELEV.BNR", 0x5C8, 384),
                          ("BNR/OBJ_ELEV.BNR", 0x748, 88), ("BNR/OBJ_ELEV.BNR", 0x7A0, 88),
                          ("BNR/OBJ_ELEV.BNR", 0x7F8, 116), ("BNR/OBJ_ELEV.BNR", 0x86C, 160),
                          ("BNR/OBJ_ELEV.BNR", 0x90C, 132), ("BNR/OBJ_ELEV.BNR", 0x990, 124)] +
                         [("BNR/OBJ_FIRE.BNR", 0, 576), ("BNR/OBJ_FNPC.BNR", 0, 7004),
                          ("BNR/OBJ_GEN.BNR", 0, 1812),
                          ("BNR/OBJ_GLSS.BNR", 0, 1204), ("BNR/OBJ_GLSS.BNR", 0x4B4, 128),
                          ("BNR/OBJ_GLSS.BNR", 0x534, 392),
                          ("BNR/OBJ_GLSS.BNR", 0x6BC, 240), ("BNR/OBJ_GLSS.BNR", 0x7AC, 152),
                          ("BNR/OBJ_GLSS.BNR", 0x844, 140), ("BNR/OBJ_INTR.BNR", 0, 5132),
                          ("BNR/OBJ_INTR.BNR", 0x140C, 128),
                          ("BNR/OBJ_LDET.BNR", 0, 500), ("BNR/OBJ_LDET.BNR", 0x1F4, 268),
                          ("BNR/OBJ_LIR.BNR", 0, 408), ("BNR/OBJ_LIR.BNR", 0x198, 152)] +
                         [("BNR/OBJ_LIT.BNR", 0, 2000), ("BNR/OBJ_LIT.BNR", 0x7D0, 40), ("BNR/OBJ_LIT.BNR", 0x7F8, 32),
                          ("BNR/OBJ_LIT.BNR", 0x818, 396), ("BNR/OBJ_LIT.BNR", 0x9A4, 240),
                          ("BNR/OBJ_LIT.BNR", 0xA94, 104), ("BNR/OBJ_LSPT.BNR", 0, 1284),
                          ("BNR/OBJ_NVIS.BNR", 0, 320)] +
                         [("BNR/OBJ_PARA.BNR", start, size) for start, size in
                          ((0, 444), (0x1BC, 24), (0x1D4, 136), (0x25C, 76), (0x2A8, 44), (0x2D4, 380),
                           (0x450, 360), (0x5B8, 776), (0x8C0, 4320), (0x19A0, 500), (0x1B94, 1048), (0x1FAC, 156), (0x2048, 204),
                           (0x2114, 172), (0x21C0, 468), (0x2394, 156),
                           (0x2430, 92), (0x248C, 184), (0x2544, 412), (0x26E0, 336),
                           (0x2830, 284), (0x294C, 200), (0x2A14, 48),
                           (0x2A44, 20), (0x2A58, 32))] +
                         [("BNR/OBJ_PART.BNR", 0, 364), ("BNR/OBJ_PATH.BNR", 0, 1156),
                          ("BNR/OBJ_ROT.BNR", 0, 2004),
                          ("BNR/OBJ_SCEN.BNR", 0, 912), ("BNR/OBJ_SCEN.BNR", 0x390, 464),
                          ("BNR/OBJ_SCEN.BNR", 0x560, 64), ("BNR/OBJ_SCEN.BNR", 0x5A0, 32),
                          ("BNR/OBJ_SCEN.BNR", 0x5C0, 1560), ("BNR/OBJ_SND.BNR", 0, 548),
                          ("BNR/OBJ_SNKF.BNR", 0, 452), ("BNR/OBJ_SNKF.BNR", 0x1C4, 44),
                          ("BNR/OBJ_SNKF.BNR", 0x1F0, 192), ("BNR/OBJ_SNKF.BNR", 0x2B0, 316),
                          ("BNR/OBJ_SNKF.BNR", 0x3EC, 160),
                          ("BNR/OBJ_SNOW.BNR", 0, 776), ("BNR/OBJ_SNOW.BNR", 0x308, 696), ("BNR/OBJ_SNOW.BNR", 0x5C0, 180), ("BNR/OBJ_SNOW.BNR", 0x674, 216),
                          ("BNR/OBJ_SNOW.BNR", 0x74C, 64), ("BNR/OBJ_SNOW.BNR", 0x78C, 1616)] +
                         [("BNR/OBJ_SWIT.BNR", 0, 2504)] +
                         [("BNR/OBJ_TGT.BNR", 0, 1508), ("BNR/OBJ_TGT.BNR", 0x5E4, 108),
                          ("BNR/OBJ_TGT.BNR", 0x650, 208),
                          ("BNR/OBJ_TGT.BNR", 0x720, 304),
                          ("BNR/OBJ_TGT.BNR", 0x850, 964), ("BNR/OBJ_TGT.BNR", 0xC14, 220),
                          ("BNR/OBJ_TGT.BNR", 0xCF0, 112),
                          ("BNR/OBJ_TGT.BNR", 0xD60, 84)] +
                         [("BNR/OBJ_VEH.BNR", start, size) for start, size in
                          ((0, 2728), (0xAA8, 476), (0xC84, 84), (0xCD8, 176), (0xD88, 108), (0xDF4, 20), (0xE08, 32), (0xE28, 180), (0xEDC, 160),
                           (0xF7C, 1100), (0x13C8, 72), (0x1410, 108), (0x147C, 372), (0x15F0, 184),
                           (0x16A8, 80), (0x16F8, 2852),
                           (0x221C, 68), (0x2260, 68), (0x22A4, 500), (0x2498, 64),
                           (0x24D8, 180), (0x258C, 104), (0x25F4, 104),
                           (0x265C, 176), (0x270C, 128), (0x278C, 316), (0x28C8, 92),
                           (0x2924, 128), (0x29A4, 200), (0x2A6C, 368), (0x2BDC, 332))])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_PARA.BNR"],
                         [(0, 0x1BC), (0x1BC, 0x1D4), (0x1D4, 0x25C), (0x25C, 0x2A8),
                          (0x2A8, 0x2D4), (0x2D4, 0x450), (0x450, 0x5B8),
                          (0x5B8, 0x8C0), (0x8C0, 0x19A0), (0x19A0, 0x1B94), (0x1B94, 0x1FAC), (0x1FAC, 0x2048),
                          (0x2048, 0x2114), (0x2114, 0x21C0),
                          (0x21C0, 0x2394), (0x2394, 0x2430), (0x2430, 0x248C),
                          (0x248C, 0x2544), (0x2544, 0x26E0), (0x26E0, 0x2830),
                          (0x2830, 0x294C), (0x294C, 0x2A14),
                          (0x2A14, 0x2A44), (0x2A44, 0x2A58),
                          (0x2A58, 0x2A78)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_VEH.BNR"],
                         [(0, 0xAA8), (0xAA8, 0xC84), (0xC84, 0xCD8), (0xCD8, 0xD88), (0xD88, 0xDF4),
                          (0xDF4, 0xE08), (0xE08, 0xE28), (0xE28, 0xEDC), (0xEDC, 0xF7C),
                          (0xF7C, 0x13C8), (0x13C8, 0x1410),
                          (0x1410, 0x147C), (0x147C, 0x15F0), (0x15F0, 0x16A8),
                          (0x16A8, 0x16F8), (0x16F8, 0x221C),
                          (0x221C, 0x2260), (0x2260, 0x22A4), (0x22A4, 0x2498), (0x2498, 0x24D8),
                          (0x24D8, 0x258C),
                          (0x258C, 0x25F4), (0x25F4, 0x265C),
                          (0x265C, 0x270C), (0x270C, 0x278C), (0x278C, 0x28C8),
                          (0x28C8, 0x2924), (0x2924, 0x29A4),
                          (0x29A4, 0x2A6C), (0x2A6C, 0x2BDC), (0x2BDC, 0x2D28)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_ELEV.BNR"],
                         [(0, 0x5C8), (0x5C8, 0x748), (0x748, 0x7A0), (0x7A0, 0x7F8), (0x7F8, 0x86C), (0x86C, 0x90C),
                          (0x90C, 0x990), (0x990, 0xA0C)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_INTR.BNR"],
                         [(0, 0x140C), (0x140C, 0x148C)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_GLSS.BNR"],
                         [(0, 0x4B4), (0x4B4, 0x534), (0x534, 0x6BC), (0x6BC, 0x7AC), (0x7AC, 0x844), (0x844, 0x8D0)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_BEAM.BNR"],
                         [(0, 0x13C), (0x13C, 0x1C4)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_LIT.BNR"],
                         [(0, 0x7D0), (0x7D0, 0x7F8), (0x7F8, 0x818), (0x818, 0x9A4),
                          (0x9A4, 0xA94), (0xA94, 0xAFC)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_DORP.BNR"],
                         [(0, 0x8C4), (0x8C4, 0xC38), (0xC38, 0xCE8), (0xCE8, 0xDC0)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_DOOR.BNR"],
                         [(0, 0x79C), (0x79C, 0x994), (0x994, 0xA9C), (0xA9C, 0xB48), (0xB48, 0xBF8)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_TGT.BNR"],
                         [(0, 0x5E4), (0x5E4, 0x650), (0x650, 0x720), (0x720, 0x850), (0x850, 0xC14),
                          (0xC14, 0xCF0), (0xCF0, 0xD60), (0xD60, 0xDB4)])
        self.assertEqual([(u["offset"], u["offset"] + u["size"]) for u in units
                          if u["file"] == "BNR/OBJ_SNOW.BNR"],
                         [(0, 0x308), (0x308, 0x5C0), (0x5C0, 0x674), (0x674, 0x74C),
                          (0x74C, 0x78C), (0x78C, 0xDDC)])
        self.assertTrue(all(unit["kind"] == "code" for unit in units))

    def test_module_store_requires_sb_and_the_declared_offset(self):
        row = dict(linker_symbols={}, module_byte_stores={"wind": {"offset": 36, "sites": [4]}})
        self.assertEqual(module_byte_offsets(row, 32, 40), {"wind": 36})
        verify_module_byte_accesses(row, struct.pack("<2I", 0, 0xA2E20024))
        for upper, access in ((0, 0x92E20024), (0, 0xA2E20025), (1, 0xA2E20024), (0, 0xA2C20024)):
            with self.subTest(upper=upper, access=access), self.assertRaises(ValueError):
                verify_module_byte_accesses(row, struct.pack("<2I", upper, access))
        row["module_byte_loads"] = {"wind": {"offset": 37, "sites": [12]}}
        with self.assertRaises(ValueError):
            module_byte_offsets(row, 32, 40)

    def test_module_byte_offsets_require_local_data(self):
        row = dict(linker_symbols={}, module_byte_loads={"wind": {"offset": 36, "sites": [4]}})
        self.assertEqual(module_byte_offsets(row, 32, 40), {"wind": 36})
        for offset in (31, 40, 0x8000):
            row["module_byte_loads"]["wind"]["offset"] = offset
            with self.assertRaises(ValueError):
                module_byte_offsets(row, 32, 40 if offset < 0x8000 else 0x9000)
        row["module_byte_loads"]["wind"]["offset"] = 36
        for name in ("wind", "_gp"):
            row["linker_symbols"] = {name: "0x80010100"}
            with self.assertRaises(ValueError):
                module_byte_offsets(row, 32, 40)

    def test_module_byte_load_requires_s7_and_relocation_slot(self):
        row = dict(module_byte_loads={"wind": {"offset": 36, "sites": [4]}})
        load = (0x24 << 26) | (23 << 21) | (2 << 16) | 36
        body = struct.pack("<II", 0, load)
        verify_module_byte_accesses(row, body)
        for words in ((1, load), (0, load + 1), (0, load ^ (1 << 21)),
                      (0, load ^ (1 << 26)), (0, load, 0, load)):
            with self.assertRaises(ValueError):
                verify_module_byte_accesses(row, struct.pack("<" + "I" * len(words), *words))
        row["module_byte_loads"]["wind"]["sites"] = [4, 4]
        with self.assertRaises(ValueError):
            verify_module_byte_accesses(row, body)

    def test_module_word_views_require_native_shape_extent_and_all_sites(self):
        entries = {"vector": {"offset": 64, "size": 16, "sites": {"address": [0]}},
                   "turn": {"offset": 80, "size": 4, "sites": {"load": [12], "store": [20]}}}
        row = dict(linker_symbols={}, module_word_references=entries)
        words = (0x02E02021, 0x24840040, 0, 0x8EE20050, 0, 0xAEE20050)
        def verify(values):
            verify_module_word_references(row, struct.pack(f"<{len(values)}I", *values))
        verify(words)
        self.assertEqual(module_data_offsets(row, 64, 84), {"vector": 64, "turn": 80})
        for index, value in ((0, 0x02C02021), (1, 0x24850040), (1, 0x24840044),
                             (2, 1), (3, 0x8EC20050), (4, 1), (5, 0x8EE20050)):
            with self.subTest(index=index, value=value), self.assertRaises(ValueError):
                verify(words[:index] + (value,) + words[index+1:])
        with self.assertRaises(ValueError):
            verify(words + (0, 0x8EE20050))
        for offset in (60, 66, 72):
            entries["vector"]["offset"] = offset
            with self.assertRaises(ValueError):
                module_data_offsets(row, 64, 84)
        entries["vector"]["offset"] = 64
        row["linker_symbols"] = {"_gp": "0x80150000"}
        with self.assertRaises(ValueError):
            module_data_offsets(row, 64, 84)

    def test_native_init_reference_requires_main_call_full_body_and_both_owned_bounds(self):
        target = 0x80160004
        callee = bytes(16)
        call = struct.pack("<II", 0x0C000000 | (target & 0x0FFFFFFF) >> 2, 0)
        proof = dict(address=hex(target), size=16, preceding="before", following="after",
                     caller="main", call_offset=0, target_sha256=hashlib.sha256(callee).hexdigest())
        shared = {"main": dict(name="main", address="0x80010100", size=8,
                               linker_symbols={"create": hex(target)}, target_sha256=hashlib.sha256(call).hexdigest())}
        def init_owner(name):
            return {"before": (target - 4, bytes(4)), "after": (target + 16, bytes(4))}[name]
        def verify(info, init=callee, caller=call):
            return verify_init_reference("create", info, lambda address, size: init[:size], init_owner,
                                         shared, lambda address, size: caller[:size])
        self.assertEqual(verify(proof), (target, callee))
        for change in (dict(preceding="after"), dict(following="before"), dict(call_offset=4), dict(size=12)):
            with self.assertRaises(ValueError):
                verify(dict(proof, **change))
        with self.assertRaises(ValueError):
            verify(proof, init=bytes([1]) + bytes(15))
        with self.assertRaises(ValueError):
            verify(proof, caller=bytes(8))

    def test_matching_kind_tail_call_requires_preserved_message_and_unique_entry(self):
        words = [0, 0x00802821, 0x8CA20008, 0x9042002A, 0x2403006C, 0x10430006,
                 0x24020009, 0, 0, 0, 0x04010005, 0, 0x04110005, 0x00A02021, 0, 0,
                 0x03E00008, 0, 0x03E00008, 0]
        row = dict(file_offset=72, size=8, dispatch_route=dict(kind=108, site=48, kind_branch=20))
        def verify(value, kinds):
            verify_dispatch_route(row, struct.pack("<20I", *value), 80, kinds)
        verify(words, [100, 108])
        with self.assertRaises(ValueError):
            verify(words, [100])
        for index, other in ((1, 0), (2, 0x8CA50008), (3, 0x90420029), (4, 0x24030064),
                             (5, 0x14430006), (7, 0x04010004), (10, 0), (12, 0x04110004), (13, 0)):
            broken = words.copy()
            broken[index] = other
            with self.subTest(index=index), self.assertRaises(ValueError):
                verify(broken, [100, 108])

    def test_main_reference_requires_an_independent_call_and_both_bounds(self):
        callee = bytes(16)
        caller = struct.pack("<II", 0x0C004001, 0)
        proof = dict(address="0x80010004", size=len(callee), preceding="before",
                     following="after", caller="after", call_offset=0,
                     target_sha256=hashlib.sha256(callee).hexdigest())
        shared = {
            "before": dict(address="0x80010000", size=4),
            "after": dict(name="after", address="0x80010014", size=len(caller),
                          linker_symbols={"helper": proof["address"]},
                          target_sha256=hashlib.sha256(caller).hexdigest()),
        }

        def native(address, size):
            return {0x80010004: callee, 0x80010014: caller}[address][:size]

        verify_main_reference("helper", proof, shared, native)
        for change in (dict(address="0x80010000"), dict(size=12), dict(call_offset=4),
                       dict(target_sha256="0" * 64)):
            with self.subTest(change=change), self.assertRaises(ValueError):
                verify_main_reference("helper", dict(proof, **change), shared, native)

    def test_timer_null_data_with_ticks_in_branch_delay_slot(self):
        body = [0x14400006, 0x24050003, 0, 0, 0, 0, 0, 0x02E02021,
                0x24840040, 0x0C00B42A, 0x00003021]
        words = [0x04110003, 0, 0, 0, *body, 0, 0x03E00008, 0]
        payload = struct.pack(f"<{len(words)}I", *words)
        registrar = dict(name="registrar", file_offset=16, size=44, relative_entry_chain=[[0, 16]],
                         incoming_sha256=hashlib.sha256(payload[:8]).hexdigest(),
                         call_sites={"SysExeTickQueueTimer": [36]},
                         linker_symbols={"SysExeTickQueueTimer": "0x8002D0A8"})
        callback = dict(name="callback", file_offset=64, timer_registrar="registrar",
                        timer_data="null", incoming_sha256=hashlib.sha256(payload[16:60]).hexdigest())
        verify_timer_entry(callback, registrar, payload, len(payload))
        for index, replacement in ((4, 0x14400007), (5, 0x24050004), (12, 0x24840044),
                                   (14, 0x02003021)):
            with self.subTest(index=index):
                bad = words.copy()
                bad[index] = replacement
                modified = struct.pack(f"<{len(bad)}I", *bad)
                metadata = dict(callback, incoming_sha256=hashlib.sha256(modified[16:60]).hexdigest())
                with self.assertRaises(ValueError):
                    verify_timer_entry(metadata, registrar, modified, len(modified))

    def test_signed_bss_byte_rejects_an_unsigned_load(self):
        bounds = {"start": "0x801221D8", "end": "0x80146950"}
        verify_main_direct_access(struct.pack("<II", 0x3C048012, 0x808422F0),
                                 (0, 4), 0x801222F0, bounds, "load_sbyte")
        with self.assertRaises(ValueError):
            verify_main_direct_access(struct.pack("<II", 0x3C048012, 0x908422F0),
                                     (0, 4), 0x801222F0, bounds, "load_sbyte")

    def test_local_call_requires_a_known_in_scope_callee_and_exact_bal(self):
        callee = {"file_offset": 0, "size": 16, "target_sha256": "verified"}
        caller = {"name": "caller", "file_offset": 32, "size": 16,
                  "call_sites": {}, "linker_symbols": {}, "local_call_sites": {"callee": [0]}}
        targets = local_call_targets(caller, {"callee": callee}, 64)
        for rows, limit in (({}, 64), ({"callee": callee}, 12)):
            with self.assertRaises(ValueError):
                local_call_targets(caller, rows, limit)
        for instruction, valid in ((0x0411FFF7, True), (0x0411FFF8, False), (0x0401FFF7, False)):
            with self.subTest(instruction=instruction):
                body = struct.pack("<4I", instruction, 0, 0x03E00008, 0)
                row = dict(caller, target_sha256=hashlib.sha256(body).hexdigest())
                if valid:
                    verify_body(row, body, targets)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body, targets)

    def test_part_callback_requires_the_bound_register_body_and_consumer(self):
        body = struct.pack("<8I", 0x02E03821, 0x24E70018, 0x0C011A21, 0, 0, 0, 0, 0)
        row = {"name": "callback", "file_offset": 24,
               "parts_callback": {"register": 7, "setup": 0, "call": 8},
               "incoming_sha256": hashlib.sha256(body[:16]).hexdigest()}
        verify_parts_callback(row, body, len(body), 0x80046884)
        for index, replacement in ((0, 0x02E03021), (1, 0x24E70014), (2, 0x0C011A22), (3, 1)):
            with self.subTest(index=index):
                changed = bytearray(body)
                struct.pack_into("<I", changed, 4 * index, replacement)
                with self.assertRaises(ValueError):
                    verify_parts_callback(row, changed, len(body), 0x80046884)

    def test_relative_body_rejects_nonlocal_or_unbound_transfers(self):
        target = 0x8002B608
        jal = 0x0C000000 | ((target & 0x0FFFFFFF) >> 2)
        for instruction, sites, rejected in ((jal, [0], False), (jal, [4], True),
                                             (0x08000800, [0], True), (0x10000003, [4], True)):
            body = struct.pack("<IIII", instruction, 0, 0x03E00008, 0)
            row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                       call_sites={"call": sites}, linker_symbols={"call": hex(target)})
            with self.subTest(instruction=instruction, sites=sites):
                if rejected:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)
                else:
                    verify_body(row, body)

    def test_bss_word_store_requires_matching_register_address_and_scope(self):
        for upper, store, address, valid in (
            (0x3C018012, 0xAC2023CC, "0x801223CC", True),
            (0x3C018012, 0xAC2023CC, "0x80122394", False),
            (0x3C028012, 0xAC2023CC, "0x801223CC", False),
            (0x3C018012, 0xAC201F00, "0x80121F00", False),
        ):
            with self.subTest(address=address, upper=upper, store=store):
                body = struct.pack("<IIII", upper, store, 0x03E00008, 0)
                row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                           call_sites={}, linker_symbols={"word": address},
                           main_bss_word_stores={"word": [0, 4]})
                if valid:
                    verify_body(row, body)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_indexed_word_load_requires_word_stride_and_initialized_base(self):
        for shift, upper, load, address, valid in (
            (0x00052880, 0x3C018011, 0x8C226D10, "0x80116D10", True),
            (0x00052840, 0x3C018011, 0x8C226D10, "0x80116D10", False),
            (0x00052880, 0x3C018012, 0x8C2223CC, "0x801223CC", False),
        ):
            with self.subTest(address=address, shift=shift):
                body = struct.pack("<6I", shift, upper, 0x00250821, load, 0x03E00008, 0)
                row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                           call_sites={}, linker_symbols={"table": address},
                           main_indexed_word_loads={"table": {"sites": [0, 4, 8, 12]}})
                if valid:
                    verify_body(row, body)
                    with self.assertRaisesRegex(ValueError, "indexed word load"):
                        verify_body(row, body, word_sections=[{"start": "0x80116D20", "end": "0x80116D24"}])
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_bss_direct_accesses_check_opcode_width_scope_and_distinct_sites(self):
        group = [["load_word", 0, 4], ["store_word", 16, 20]]
        for kind, store, active, duplicate, valid in (
            ("load_byte", 0x90202579, "0x80122579", False, True),
            ("load_byte", 0x80202579, "0x80122579", False, False),
            ("store_byte", 0xA0202579, "0x80122579", False, True),
            ("store_halfword", 0xA4202578, "0x80122578", False, True),
            ("store_halfword", 0xA4202579, "0x80122579", False, False),
            ("load_halfword", 0x84202578, "0x80122578", False, True),
            ("load_halfword", 0x94202578, "0x80122578", False, False),
            ("load_halfword", 0x84202579, "0x80122579", False, False),
            ("store_word", 0xA0202578, "0x80122578", False, False),
            ("store_byte", 0xA0202579, "0x80122578", False, False),
            ("store_byte", 0xA0201F00, "0x80121F00", False, False),
            ("store_byte", 0xA0202579, "0x80122579", True, False),
        ):
            with self.subTest(kind=kind, store=store, active=active, duplicate=duplicate):
                body = struct.pack("<8I", 0x3C048012, 0x8C842554, 0x3C018012, store,
                                   0x3C018012, 0xAC202554, 0x03E00008, 0)
                accesses = {"group": group + [group[0]] if duplicate else group,
                            "active": [[kind, 8, 12]]}
                row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                           call_sites={}, linker_symbols={"group": "0x80122554", "active": active},
                           main_bss_direct_accesses=accesses)
                if valid:
                    verify_body(row, body)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_initialized_word_address_requires_matching_register_and_signed_immediate(self):
        for upper, lower, address, valid in (
            (0x3C048011, 0x24846CD0, "0x80116CD0", True),
            (0x3C048011, 0x2484EE00, "0x8010EE00", True),
            (0x3C048011, 0x24856CD0, "0x80116CD0", False),
            (0x3C048011, 0x3484EE00, "0x8010EE00", False),
            (0x3C048012, 0x248423CC, "0x801223CC", False),
        ):
            with self.subTest(address=address, lower=lower):
                body = struct.pack("<4I", upper, lower, 0x03E00008, 0)
                row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                           call_sites={}, linker_symbols={"data": address},
                           main_word_addresses={"data": {"sites": [0, 4]}})
                if valid:
                    verify_body(row, body)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_initialized_word_load_requires_native_load_register_and_data_scope(self):
        for lower, address, valid in (
            (0x8C631BFC, "0x80121BFC", True),
            (0x24631BFC, "0x80121BFC", False),
            (0x8C831BFC, "0x80121BFC", False),
            (0x8C632354, "0x80122354", False),
        ):
            with self.subTest(address=address, lower=lower):
                body = struct.pack("<4I", 0x3C038012, lower, 0x03E00008, 0)
                row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                           call_sites={}, linker_symbols={"pointer": address},
                           main_word_loads={"pointer": {"sites": [0, 4]}})
                if valid:
                    verify_body(row, body)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_repeated_initialized_word_load_checks_each_site(self):
        body = struct.pack("<6I", 0x3C038012, 0x8C631BFC, 0x3C028012, 0x8C421BFC, 0x03E00008, 0)
        row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                   call_sites={}, linker_symbols={"pointer": "0x80121BFC"})
        for sites, valid in (([[8, 12]], True), ([[0, 4]], False), ([[8, 4]], False)):
            with self.subTest(sites=sites):
                row["main_word_loads"] = {"pointer": {"sites": [0, 4], "additional_sites": sites}}
                if valid:
                    verify_body(row, body)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_bss_word_address_requires_materialization_inside_main_bss(self):
        for address, lower, valid in ((0x80122394, 0x24842394, True),
                                      (0x80122394, 0x8C842394, False),
                                      (0x80121BFC, 0x24841BFC, False)):
            with self.subTest(address=address, lower=lower):
                body = struct.pack("<4I", 0x3C048012, lower, 0x03E00008, 0)
                row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                           call_sites={}, linker_symbols={"pointer": hex(address)},
                           main_bss_word_addresses={"pointer": [0, 4]})
                if valid:
                    verify_body(row, body)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_init_dispatch_requires_message_guard_and_owned_code_address_shape(self):
        words = [0x3C04800B, 0x2484DFA0, 0x14830003, 0x24020002, 0x04010005, 0,
                 0x14820003, 0, 0x0C059EB0, 0, 0x03E00008, 0]
        for index, replacement, valid in (
            (None, None, True),
            (1, 0x8C84DFA0, False),
            (2, 0x14830001, False),
            (3, 0x24020005, False),
            (6, 0x14820002, False),
            (8, 0x0C059EB1, False),
        ):
            with self.subTest(index=index):
                variant = words.copy()
                if index is not None:
                    variant[index] = replacement
                body = struct.pack("<12I", *variant)
                row = dict(size=len(body), file_offset=0, target_sha256=hashlib.sha256(body).hexdigest(),
                           call_sites={}, linker_symbols={"callback": "0x800ADFA0", "init": "0x80167AC0"},
                           main_code_addresses={"callback": [0, 4]},
                           init_call={"symbol": "init", "site": 32, "guard": 24, "message": 12})
                if valid:
                    verify_body(row, body)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_bss_symbol_can_bind_a_value_load_and_its_address(self):
        body = struct.pack("<6I", 0x3C048012, 0x8C842394, 0x3C048012, 0x24842394, 0x03E00008, 0)
        row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                   call_sites={}, linker_symbols={"head": "0x80122394"},
                   main_bss_direct_accesses={"head": [["load_word", 0, 4]]},
                   main_bss_word_addresses={"head": [8, 12]})
        verify_body(row, body)
        with self.assertRaises(ValueError):
            verify_body(dict(row, main_bss_word_addresses={"head": [0, 4]}), body)
        with self.assertRaisesRegex(ValueError, "more than one reference type"):
            verify_body(dict(row, main_code_addresses={"head": [8, 12]}), body)

    def test_callback_addresses_must_resolve_to_owned_local_entries(self):
        row = dict(linker_symbols={}, module_callback_addresses={"cb": {"offset": 32, "sites": [0]}})
        cb = dict(file_offset=32, size=12, target_sha256="a" * 64)
        self.assertEqual(module_data_offsets(row, 64, 80, {"cb": cb}), {"cb": 32})
        for candidate in ({}, {"cb": dict(cb, file_offset=36)}, {"cb": dict(cb, size=36)},
                          {"cb": dict(cb, target_sha256=None)}):
            with self.assertRaisesRegex(ValueError, "callback address"):
                module_data_offsets(row, 64, 80, candidate)
        verify_module_word_references(row, struct.pack("<2I", 0x02E03021, 0x24C60020))
        with self.assertRaises(ValueError):
            verify_module_word_references(row, struct.pack("<2I", 0x02E03021, 0x24C60024))

    def test_delegated_dispatch_requires_the_kind_message_and_call(self):
        words = [0, 0, 0x00808821, 0x24030084, 0x9053002A, 0x8452004A, 0x16630005,
                 0x24020009, 0x04110003, 0x02202021, 0, 0, 0x03E00008, 0]
        row = dict(file_offset=48, size=8, dispatch_route={"kind": 132, "site": 32})

        def verify(values, kinds):
            verify_dispatch_route(row, struct.pack("<14I", *values), 56, kinds)

        verify(words, [132])
        with self.assertRaises(ValueError):
            verify(words, [95])
        for index in range(2, 10):
            with self.subTest(index=index), self.assertRaises(ValueError):
                verify([*words[:index], words[index] ^ 1, *words[index + 1:]], [132])

    def test_repeated_bss_addresses_must_be_distinct_and_bound(self):
        body = struct.pack("<6I", 0x3C048012, 0x24843660, 0x3C048012, 0x24843660, 0x03E00008, 0)
        row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                   call_sites={}, linker_symbols={"camera": "0x80123660"})
        verify_body(dict(row, main_bss_word_addresses={"camera": [[0, 4], [8, 12]]}), body)
        for sites in ([], [[0, 4], [0, 4]], [[0, 4], [8, 16]]):
            with self.subTest(sites=sites), self.assertRaises(ValueError):
                verify_body(dict(row, main_bss_word_addresses={"camera": sites}), body)

    def test_repeated_code_addresses_require_distinct_matching_sites(self):
        body = struct.pack("<6I", 0x3C048007, 0x2484CFB0, 0x3C118007, 0x2631CFB0, 0x03E00008, 0)
        row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                   call_sites={}, linker_symbols={"callback": "0x8006CFB0"})
        verify_body(dict(row, main_code_addresses={"callback": [[0, 4], [8, 12]]}), body)
        for sites in ([], [[0, 4], [0, 4]], [[0, 4], [8, 16]]):
            with self.subTest(sites=sites), self.assertRaises(ValueError):
                verify_body(dict(row, main_code_addresses={"callback": sites}), body)

    def test_init_guard_requires_each_taken_entry_to_set_message_two(self):
        words = [0x14830005, 0x24020002, 0x1C800003, 0x24020002, 0x04010005, 0,
                 0x14820003, 0, 0x0C059EB0, 0, 0x03E00008, 0]
        row = {"file_offset": 0, "init_call": {"site": 32, "guard": 24, "message": 4,
                                             "additional_messages": [12]}}
        self.assertEqual(verify_init_guard(row, struct.pack("<12I", *words)), 32)
        for index, value in ((3, 0x24020005), (4, 0), (4, 0x04010001)):
            with self.subTest(index=index, value=value), self.assertRaises(ValueError):
                variant = [*words[:index], value, *words[index + 1:]]
                verify_init_guard(row, struct.pack("<12I", *variant))
        del row["init_call"]["additional_messages"]
        with self.assertRaisesRegex(ValueError, "Unverified branch"):
            verify_init_guard(row, struct.pack("<12I", *words))

    def test_alternate_init_guard_requires_exclusive_arms_and_no_external_entry(self):
        words = [0x24020002, 0x14820009, 0x2402003E, 0x14A20005, 0,
                 0x0C059996, 0, 0x04010003, 0, 0x0C059A13, 0, 0x03E00008, 0]
        row = {"file_offset": 0, "init_call": {"site": 20, "guard": 4, "message": 0,
                                             "alternate": {"site": 36}}}
        self.assertEqual(verify_init_guard(row, struct.pack("<13I", *words)), 20)
        for index, value in ((1, 0x14820007), (3, 0x14A20004), (7, 0),
                             (12, 0x0401FFFC)):
            with self.subTest(index=index, value=value), self.assertRaises(ValueError):
                variant = [*words[:index], value, *words[index + 1:]]
                verify_init_guard(row, struct.pack("<13I", *variant))

    def test_bss_indexed_load_excludes_initialized_and_overlay_regions(self):
        for upper, load, address, valid in (
            (0x3C018014, 0x8C248878, "0x80138878", True),
            (0x3C018011, 0x8C246CD0, "0x80116CD0", False),
            (0x3C018015, 0x8C246950, "0x80156950", False),
        ):
            with self.subTest(address=address):
                body = struct.pack("<6I", 0x00021080, upper, 0x00220821, load, 0x03E00008, 0)
                row = dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(),
                           call_sites={}, linker_symbols={"banks": address},
                           main_bss_indexed_word_loads={"banks": [0, 4, 8, 12]})
                if valid:
                    verify_body(row, body)
                else:
                    with self.assertRaises(ValueError):
                        verify_body(row, body)

    def test_timer_entry_requires_reachable_registration_and_live_callback_argument(self):
        words = [0x04110003, 0, 0, 0, 0x02E02021, 0x24840030, 0x24050004,
                 0x0C00B42A, 0x02003021, 0, 0, 0, 0x03E00008, 0]
        payload = struct.pack("<14I", *words)
        registrar = dict(name="registrar", file_offset=16, size=20,
                         relative_entry_chain=[[0, 16]],
                         incoming_sha256=hashlib.sha256(payload[:8]).hexdigest(),
                         call_sites={"SysExeTickQueueTimer": [12]},
                         linker_symbols={"SysExeTickQueueTimer": "0x8002D0A8"})
        callback = dict(name="callback", file_offset=48, timer_registrar="registrar",
                        incoming_sha256=hashlib.sha256(payload[16:36]).hexdigest())
        verify_timer_entry(callback, registrar, payload, len(payload))
        for index, replacement in ((0, 0x04110004), (4, 0x02C02021), (5, 0x24840034),
                                   (6, 0x24050005), (7, 0x0C00B42B), (8, 0x02002021)):
            with self.subTest(index=index):
                bad = words.copy()
                bad[index] = replacement
                with self.assertRaises(ValueError):
                    verify_timer_entry(callback, registrar, struct.pack("<14I", *bad), len(payload))
        with self.assertRaises(ValueError):
            verify_timer_entry(callback, None, payload, len(payload))

    def test_units_are_reported_in_their_categories(self):
        ids = [row["id"] for row in progress.category_definitions()]
        self.assertEqual(len(ids), len(set(ids)))
        self.assertIn("bnr_module_code", ids)
        for unit in progress.bnr_overlay_units():
            categories = progress.overlay_categories(unit)
            self.assertIn("bnr_module_code", categories)
            self.assertTrue(set(categories) <= set(ids))

    def test_existing_overlay_units_are_unchanged(self):
        units = progress.expected_overlay_units()
        self.assertEqual(len({unit["name"] for unit in units}), len(units))
        other = [unit for unit in units if not unit["file"].startswith("BNR/")]
        self.assertFalse(any("bnr_module_code" in progress.overlay_categories(unit)
                             for unit in other))


if __name__ == "__main__":
    unittest.main()
