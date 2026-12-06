import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "regional/tools"))

import match_regional as mr  # noqa: E402
import match_regional_overlays as mro  # noqa: E402


class RegionalOverlayMemberTests(unittest.TestCase):
    """A grouped overlay source is credited per member in a region where another member changed."""

    group = dict(items=[dict(name="a", address="0x80150000", size=16),
                        dict(name="b", address="0x80150010", size=8),
                        dict(name="c", address="0x80150018", size=12)])
    relocs = [dict(offset=4, type=mr.R_26, symbol="f"),
              dict(offset=16, type=mr.R_HI16, symbol="g"),
              dict(offset=20, type=mr.R_LO16, symbol="g"),
              dict(offset=28, type=mr.R_26, symbol=None)]

    def test_member_offsets(self):
        self.assertEqual([(i["name"], o) for i, o in mro.member_offsets(self.group)],
                         [("a", 0), ("b", 16), ("c", 24)])

    def test_member_relocs_stay_inside_the_member(self):
        self.assertEqual([r["offset"] for r in mro.member_relocs(self.relocs, 16, 8)], [16, 20])
        self.assertEqual([r["offset"] for r in mro.member_relocs(self.relocs, 0, 16)], [4])
        self.assertEqual([r["offset"] for r in mro.member_relocs(self.relocs, 24, 12)], [28])

    def test_member_mask_is_member_relative(self):
        self.assertEqual(mro.member_mask(self.relocs, 16, 8), [0xFFFF0000, 0xFFFF0000])
        self.assertEqual(mro.member_mask(self.relocs, 24, 12), [0xFFFFFFFF, 0xFC000000, 0xFFFFFFFF])
        self.assertEqual(mro.member_mask(self.relocs, 0, 16), [0xFFFFFFFF, 0xFC000000, 0xFFFFFFFF, 0xFFFFFFFF])


if __name__ == "__main__":
    unittest.main()
