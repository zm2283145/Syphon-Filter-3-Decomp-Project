import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import arena1_bindings
from combined_link import Object, init_imports
from elf32 import write_data_elf
import message_link
import title2_names
import title_leave


def code(name, start, **imports):
    return Object(Path(name), ".text", start, 8, [], {name: start}, imports)


class MessageLinkTests(unittest.TestCase):
    def test_table_requires_init_and_its_actual_message_callback(self):
        main = [code("sysTable", 8, InitFunction_0A790=32),
                code("SysPostMessage", 16, sysTable=8, gDispatchFunctions=24),
                code("gDispatchFunctions", 24, InitFunction_0B6E4=48)]
        init = [code("InitFunction_0A790", 32, SysPostMessage=16),
                code("InitFunction_0B6E4", 48, SysPostMessage=16, levelEntry=64)]
        # Losing a bank dependency must remove both reverse edges, including
        # the one that has no direct call to the selected bank.
        self.assertEqual(init_imports(main, init, {}, {}, level_entries={"levelEntry": 64}),
                         {"InitFunction_0A790": 32, "InitFunction_0B6E4": 48})
        for bad in ({}, {"levelEntry": 68}):
            self.assertEqual(init_imports(main, init, {}, {}, level_entries=bad), {})
        self.assertEqual(init_imports(main, init[:1], {}, {}, africa2=init[1:]), {})

    def test_reject_cross_bank_or_non_code_entry(self):
        obj = code("Title2Function_09680", 0x80159FD0)
        row = dict(file="BIN/TITLE2.OVL", address=obj.start, function="Title2Function_09680")
        obj.units = [row]

        def lookup():
            return message_link.entry([obj], "Title2Function_09680", obj.start, "TITLE2")

        self.assertIs(lookup(), obj)
        for bad in (dict(file="BIN/TITLE.OVL"), dict(address=obj.start + 4), dict(function="TitleSaveScreen")):
            obj.units = [{**row, **bad}]
            with self.assertRaises(ValueError):
                lookup()
        obj.units = [row]
        obj.section = ".data"
        with self.assertRaises(ValueError):
            lookup()

    def test_required_providers_must_survive_final_link(self):
        resident = message_link.RESIDENT
        init = {"InitFunction_0A790": 0x80169290, **{n: a for _, _, n, a in message_link.CALLS.values()}}
        message_link.verify_final(resident, init)
        moved = {key: value + 0x108 for key, value in init.items()}
        placements = {key: value + 0xE8 for key, value in resident.items()}
        message_link.verify_final(placements, moved, placements=placements, init_shift=0x108)
        with self.assertRaisesRegex(ValueError, "INIT message"):
            message_link.verify_final(placements, init, placements=placements, init_shift=0x108)
        for image in (resident, init):
            for key in image:
                bad = {**image, key: image[key] + 4}
                with self.subTest(key=key), self.assertRaises(ValueError):
                    if image is resident:
                        message_link.verify_final(bad, init)
                    else:
                        message_link.verify_final(resident, bad)

    def test_relocated_word_retains_correct_symbol_and_position(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "table.o"
            target = "InitFunction_0A790"
            obj = Object(path, ".data", 8, 48, [], {"sysTable": 8}, {target: 64})
            write_data_elf(path, bytes(48), "sysTable", relocations=[(40, target)])
            message_link.require(obj, target, 64, [(40, 2)])
            for refs in ([], [(36, target)], [(40, "other")], [(40, target), (44, target)]):
                write_data_elf(path, bytes(48), "sysTable", relocations=refs)
                with self.assertRaises(ValueError):
                    message_link.require(obj, target, 64, [(40, 2)])
            for refs in ([(-4, target)], [(4, target), (4, target)], [(2, target)], [(48, target)],
                         [(4, "sysTable")], [(0, "")]):
                with self.assertRaises(ValueError):
                    write_data_elf(path, bytes(48), "sysTable", relocations=refs)

    def test_name_tables_reject_swaps_bias_and_unterminated_strings(self):
        exports = {"one": 16, "two": 20}
        raw = b"abc\0xyz\0"
        names = title2_names.check_strings(exports, 16, 24, 3, 16, raw)
        self.assertEqual(names, [(20, "two"), (16, "one")])
        refs = [(0, 2, "two"), (4, 2, "one")]
        title2_names.check_refs("names", 2, names, refs, bytes(8))
        for bad in (refs[:-1], [(0, 2, "one"), (4, 2, "two")], [(0, 4, "two"), refs[1]]):
            with self.assertRaises(ValueError):
                title2_names.check_refs("names", 2, names, bad, bytes(8))
        with self.assertRaises(ValueError):
            title2_names.check_refs("names", 2, names, refs, struct.pack("<II", 1, 0))
        for payload in (raw[:-1], b"abc\0xyz!", b"a\0c\0xyz\0"):
            with self.assertRaises(ValueError):
                title2_names.check_strings(exports, 16, 24, 3, 16, payload)

    def test_leave_column_requires_whole_owner_in_the_selected_bank(self):
        for bank, (start, addend, _) in title_leave.LAYOUT.items():
            column = {f"D_{start:08X}": start}
            column[title_leave.TABLE] = start + 28 - addend
            self.assertIn(f"D_{start:08X}", title_leave.assignment(bank, column))
            with self.assertRaises(ValueError):
                title_leave.assignment(bank, {title_leave.TABLE: column[title_leave.TABLE], "sf3_leave_00": start + 28})
            for key in column:
                with self.assertRaises(ValueError):
                    title_leave.assignment(bank, {**column, key: column[key] + 4})

    def test_arena_claim_requires_the_full_recursive_callback_group(self):
        arena = arena1_bindings
        exports = dict(arena.ENTRIES)
        reverse = arena.imports(exports)
        arena.verify_final(reverse, exports)
        for key in exports:
            with self.subTest(key=key), self.assertRaises(ValueError):
                arena.verify_final(reverse, {**exports, key: exports[key] + 4})


class EdgeWorkspaceTests(unittest.TestCase):
    def test_edge_and_floor_workspaces_are_distinct(self):
        from combined_link import RUNTIME, DATA_FIELDS

        previous = 0x80140958
        for owner, extent in (("D_80140958", 48), ("D_80140988", 32), ("negatedList", 1600),
                              ("D_8013C7E8", 336), ("D_8013C938", 32), ("D_8013C958", 84)):
            self.assertEqual(RUNTIME[owner], (previous, extent))
            previous += extent
        self.assertEqual(DATA_FIELDS["mEdgeDetectionInfo"]["mEdgeConstrainInfo"] + 16, 5428)
