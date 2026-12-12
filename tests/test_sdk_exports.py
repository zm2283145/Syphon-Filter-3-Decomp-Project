"""SDK export alignment checks using a synthetic leaf routine."""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import match_sdk


class SdkExportAlignmentTests(unittest.TestCase):
    def test_declared_alignment_is_verified_and_excluded(self):
        body = struct.pack("<II", 0x03E00008, 0x00001021)
        padded = body + bytes(4)
        row = {"address": hex(match_sdk.LOAD), "size": len(body),
               "unowned_alignment_pad": {"bytes": 4}}

        def link(obj, native, patches=()):
            return match_sdk.link(row, (obj, patches, {}, {}), bytes(0x800) + native, {})

        self.assertEqual(link(padded, padded), body)
        for obj, native, patches in (
            (body, padded, ()),
            (bytes(8) + bytes(4), padded, ()),
            (body + b"\x01\0\0\0", padded, ()),
            (padded, body + b"\x01\0\0\0", ()),
            (padded, padded, [(8, 0x10, ("sym", 0))]),
        ):
            with self.subTest(obj=obj, native=native, patches=patches):
                with self.assertRaises(ValueError):
                    link(obj, native, patches)
