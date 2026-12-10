import copy
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from verify_overlay_scope import verify_empty_callback


class EmptyCallbackIdentityTests(unittest.TestCase):
    def setUp(self):
        self.image = bytearray(96)
        struct.pack_into("<4I", self.image, 24, 0x03E00008, 0, 0x03E00008, 0)
        struct.pack_into("<I", self.image, 48, 0x03E00008)
        struct.pack_into("<I", self.image, 64, 0x80146950 + 32)
        self.scope = dict(file="BIN/MENU.OVL", code_start="0x8", code_end="0x40")
        self.function = dict(target_file="BIN/MENU.OVL", target_file_offset="0x20", size=8,
                             native_entry_evidence=dict(
                                 preceding_jr_ra="0x18", preceding_delay_slot="0x1C",
                                 own_jr_ra="0x20", own_delay_slot="0x24",
                                 table_pointer_file_offsets=["0x40"], direct_calls=[],
                                 code_scan_no_branches_or_jumps_into_body=True,
                                 return_value="ignored by void callback dispatcher"))

    def verify(self):
        verify_empty_callback(self.image, self.scope, self.function)

    def test_independent_table_callback_can_repeat_return_bytes(self):
        self.verify()

    def test_requires_complete_prior_and_own_returns(self):
        for offset in (24, 28, 32, 36):
            image = self.image[:]
            struct.pack_into("<I", image, offset, 1)
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                verify_empty_callback(image, self.scope, self.function)

    def test_requires_native_table_pointer_outside_code(self):
        for pointers in ([], ["0x40", "0x40"], ["0x40", "64"], ["0x18"], ["0x41"], ["0x60"]):
            function = copy.deepcopy(self.function)
            function["native_entry_evidence"]["table_pointer_file_offsets"] = pointers
            with self.subTest(pointers=pointers), self.assertRaises(ValueError):
                verify_empty_callback(self.image, self.scope, function)
        struct.pack_into("<I", self.image, 64, 0x80146950 + 36)
        with self.assertRaises(ValueError):
            self.verify()

    def test_rejects_branch_and_jump_into_either_instruction(self):
        for target in (32, 36):
            for word in (0x10000000 | ((target - 12) // 4),
                         0x08000000 | (((0x80146950 + target) >> 2) & 0x03FFFFFF),
                         0x45000000 | ((target - 12) // 4)):
                image = self.image[:]
                struct.pack_into("<I", image, 8, word)
                with self.subTest(target=target, word=word), self.assertRaises(ValueError):
                    verify_empty_callback(image, self.scope, self.function)

    def test_accepts_only_declared_entry_calls(self):
        struct.pack_into("<I", self.image, 8, 0x0C000000 | (((0x80146950 + 32) >> 2) & 0x03FFFFFF))
        with self.assertRaises(ValueError):
            self.verify()
        self.function["native_entry_evidence"]["direct_calls"] = ["0x8"]
        self.verify()
        struct.pack_into("<I", self.image, 8, 0x0C000000 | (((0x80146950 + 36) >> 2) & 0x03FFFFFF))
        with self.assertRaises(ValueError):
            self.verify()

    def test_rejects_wrong_size_and_file(self):
        for key, value in (("size", 16), ("target_file", "BIN/TITLE.OVL")):
            function = dict(self.function, **{key: value})
            with self.subTest(key=key), self.assertRaises(ValueError):
                verify_empty_callback(self.image, self.scope, function)


if __name__ == "__main__":
    unittest.main()
