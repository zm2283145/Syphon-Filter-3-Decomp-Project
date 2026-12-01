import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from triage_candidates import landmarks


def code(address, call=0x80020000, escape=False):
    jump = address + (0x80 if escape else 0x18)
    return struct.pack("<8I", 0x27bdfff8, 0xafa40000,
                       0x0c000000 | ((call >> 2) & 0x3ffffff), 0x24050004,
                       0x08000000 | ((jump >> 2) & 0x3ffffff),
                       0x00001021, 0x03e00008, 0x27bd0008)


class TriageCandidatesTests(unittest.TestCase):
    def test_relocated_calls_and_closed_own_jumps_are_landmarks(self):
        source = code(0x80010000)
        target = code(0x80030000, call=0x80040000)
        self.assertEqual(landmarks(source, 0x80010000, target, 0x80030000),
                         [0x80030000])

    def test_masked_jump_cannot_escape_its_original_relative_target(self):
        source = code(0x80010000)
        target = code(0x80030000, escape=True)
        self.assertEqual(landmarks(source, 0x80010000, target, 0x80030000), [])

    def test_partial_overlap_with_credited_function_is_excluded(self):
        source = code(0x80010000)
        target = code(0x80030000)
        self.assertEqual(landmarks(source, 0x80010000, target, 0x80030000,
                                   [(0x80030010, 0x80030014)]), [])


if __name__ == "__main__":
    unittest.main()
