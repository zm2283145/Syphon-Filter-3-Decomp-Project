import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import verify_alignment_pad as pad  # noqa: E402


class AlignmentPadTests(unittest.TestCase):
    def test_pad_after(self):
        self.assertEqual(pad.pad_after("src/recovered/x.c", 236), 4)
        self.assertEqual(pad.pad_after("src/recovered/x.c", 240), 0)
        self.assertEqual(pad.pad_after("src/recovered/x.c", 228), 12)
        self.assertEqual(pad.pad_after("src/asm/x.s", 236), 0)

    def test_pad_inside_retail_lease_needs_no_flag(self):
        image = bytes(236) + bytes(4) + b"\x01" * 16
        self.assertEqual(pad.classify(image, 0, 236, "a.c", None), ("retail", 4, None))
        kind, _, error = pad.classify(image, 0, 236, "a.c", {"bytes": 4})
        self.assertEqual(kind, "retail")
        self.assertIsNotNone(error)

    def test_pad_past_retail_lease_needs_exact_flag(self):
        image = bytes(236) + b"\x27\xbd\xff\xe8" + bytes(16)
        kind, size, error = pad.classify(image, 0, 236, "a.c", None)
        self.assertEqual((kind, size), ("unowned", 4))
        self.assertIn(pad.FLAG, error)
        self.assertEqual(pad.classify(image, 0, 236, "a.c", {"bytes": 4}), ("unowned", 4, None))
        self.assertIsNotNone(pad.classify(image, 0, 236, "a.c", {"bytes": 8})[2])

    def test_no_pad(self):
        image = b"\x01" * 64
        self.assertEqual(pad.classify(image, 0, 32, "a.c", None), ("none", 0, None))
        self.assertIsNotNone(pad.classify(image, 0, 32, "a.c", {"bytes": 4})[2])


if __name__ == "__main__":
    unittest.main()
