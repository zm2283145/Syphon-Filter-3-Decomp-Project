import json
import struct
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

    def test_section_jump_and_call_to_named_member_agree(self):
        relocs = [dict(offset=0, type=mr.R_26, section=".text", symbol=None, symbol_value=0),
                  dict(offset=4, type=mr.R_26, section=".text", symbol=None, symbol_value=0x278)]
        obj = struct.pack("<II", 0x08000013, 0x0C000000)
        target = struct.pack("<III", 0, 0x08040013, 0x0C04009E)
        self.assertEqual(mro.local_bases(relocs, obj, target, 4), {0x100000})

    def test_retail_source_groups_cover_physical_c_placements_only(self):
        scope = json.loads((ROOT / "config/overlay_code_scope.json").read_text())
        sdk = json.loads((ROOT / "config/overlay_sdk_functions.json").read_text())
        groups = mro.groups()
        self.assertEqual(len(groups), len({mro.gkey(g) for g in groups}))
        placements = {(g["target_file"], item["name"], g["us_offset"] + rel, item["size"])
                      for g in groups if not g.get("defines") for item, rel in mro.member_offsets(g)}
        for r in scope["credited_exact_c"]:
            self.assertIn((r["file"], r["name"], int(r["file_offset"], 16), r["size"]), placements)
        self.assertEqual({i["name"] for g in groups if g["manifest"] == "overlay_sdk_functions"
                          for i in g["items"]}, {r["name"] for r in sdk["source_functions"]})

    def test_only_fingerprinted_table_extent_can_omit_gnu_padding(self):
        data = struct.pack("<III", 0x80150000, 0x80150010, 0)
        digest = mr.sha(data)
        self.assertEqual(mro.table_extent(data + bytes(4), digest), len(data))
        for suffix in (bytes(16), b"\x01\0\0\0"):
            with self.assertRaises(ValueError):
                mro.table_extent(data + suffix, digest)

    def test_isolated_menu_members_bind_callbacks_from_their_own_us_overlay(self):
        groups = mro.groups()
        for name, callback in (("iSetupWeapon", "iWeaponLoader"), ("iMenuAllocate", "iMenuTextFinallyHere")):
            for file in ("BIN/MENU.OVL", "BIN/MENU2.OVL"):
                owner, = (g for g in groups if g["target_file"] == file and not g.get("defines")
                          and name in {i["name"] for i in g["items"]})
                peer, = (i for i in owner["items"] if i["name"] == callback)
                variants = [g for g in groups if g["target_file"] == file and g.get("defines")
                            and g["items"][0]["name"] == name]
                self.assertTrue(variants)
                for variant in variants:
                    self.assertEqual(variant["linker_symbols"][callback], peer["address"])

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
