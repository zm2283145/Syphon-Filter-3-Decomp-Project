import struct
import sys
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import cas_link as cas


class CASTables(unittest.TestCase):
    def test_readers_require_all_segments(self):
        for readers, owners in (
                ((0x80044610, 0x800447B4), (0x80115ED8, 0x80115F34)),
                ((0x80042EB4, 0x80043E98), (0x80115F34, 0x80115FC8, 0x80110A54))):
            for reader in readers:
                group = [SimpleNamespace(start=v) for v in (reader, *owners)]
                cas.check_group(group)
                for owner in owners:
                    with self.assertRaises(ValueError):
                        cas.check_group([o for o in group if o.start != owner])

    def test_callback_slot_requires_relocation_and_zero_addend(self):
        obj = SimpleNamespace(path=None, start=0, section=".data", size=8, imports={"event": 0x100})
        data = dict(name=".data", type=1, data=bytes(8))
        rel = dict(name=".rel.data", type=9, data=struct.pack("<II", 4, 258))
        elf = dict(type=1, sections=[data, rel], symbols=[{}, {"name": "event"}])
        with patch.object(cas, "read_elf", return_value=elf):
            self.assertEqual(cas._slots(obj, 8, [4])[1], ["event"])
            for offset, kind in ((0, 2), (4, 4), (4, 5)):
                rel["data"] = struct.pack("<II", offset, 256 + kind)
                with self.assertRaises(ValueError):
                    cas._slots(obj, 8, [4])
            rel["data"] = struct.pack("<II", 4, 258)
            data["data"] = struct.pack("<II", 0, 8)
            with self.assertRaises(ValueError):
                cas._slots(obj, 8, [4])

    def test_same_label_cannot_be_unconditionally_renamed(self):
        obj = SimpleNamespace(path=None, imports={"role": 0x10, "existing": 0x20})
        with patch.object(cas, "read_elf", return_value={"symbols": []}):
            with self.assertRaises(ValueError):
                cas._rename(obj, None, {"role": "existing"})
