import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "regional/tools"))

import match_regional as mr  # noqa: E402


def words(*values):
    return struct.pack(f"<{len(values)}I", *values)


class RegionalRdataTests(unittest.TestCase):
    """Switch jump tables and link-time constants in the regional MAIN tool."""

    # lui v0,%hi(.rodata+8); addiu v0,v0,%lo(.rodata+8) in the object (addend 8)
    obj_text = words(0x3C020000, 0x24420008)
    relocs = [dict(offset=0, type=mr.R_HI16, symbol=None, section=".rodata"),
              dict(offset=4, type=mr.R_LO16, symbol=None, section=".rodata")]

    def region(self, table):
        hi = (table + 8 + 0x8000) >> 16
        lo = (table + 8) & 0xFFFF
        image = {0x80020000: 0x3C020000 | hi, 0x80020004: 0x24420000 | lo}
        return lambda a: image[a]

    def test_rdata_address_from_local_hi_lo(self):
        self.assertEqual(mr.decode_rdata(self.relocs, self.obj_text, self.region(0x8010D7A4), 0x80020000),
                         (0x8010D7A4, None))

    def test_inconsistent_or_missing_rdata_is_refused(self):
        self.assertIsNone(mr.decode_rdata([], self.obj_text, self.region(0x8010D7A4), 0x80020000)[0])
        relocs = self.relocs + [dict(offset=0, type=mr.R_HI16, symbol=None, section=".rodata"),
                                dict(offset=4, type=mr.R_LO16, symbol=None, section=".rodata")]
        image = {0x80020000: 0x3C028011, 0x80020004: 0x2442D7AC}
        self.assertEqual(mr.decode_rdata(relocs, self.obj_text, lambda a: image[a], 0x80020000)[0], 0x8010D7A4)

    def test_constants_decode_below_the_address_range(self):
        obj = words(0x3C040000, 0x24840000)
        relocs = [dict(offset=0, type=mr.R_HI16, symbol="size_const", section=None),
                  dict(offset=4, type=mr.R_LO16, symbol="size_const", section=None)]
        image = {0x80020000: 0x3C040001, 0x80020004: 0x2484A000}
        word = lambda a: image[a]  # noqa: E731
        self.assertEqual(mr.decode_symbols(relocs, obj, word, 0x80020000, None, {"size_const"}),
                         ({"size_const": "0x0000A000"}, None))
        self.assertIsNone(mr.decode_symbols(relocs, obj, word, 0x80020000, None)[0])


if __name__ == "__main__":
    unittest.main()

