import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import verify_init_objects as objects


class InitObjectTests(unittest.TestCase):
    def world(self, kind=71, index=0):
        # One model and one placement. AllocateGOBJ fills the class byte
        # from the model even when the on-disc placement has a zero there.
        data = bytearray(168)
        struct.pack_into("<10I", data, 0, 0x990318, 0, 1, 1, 0, 0, 0, 52, 72, 148)
        struct.pack_into("<H2xI", data, 52, kind, 148)
        data[148:153] = b"TEST\0"
        data[72 + 36] = index
        return data

    def records(self, world):
        return objects.world_records(struct.pack("<4I", 16 + len(world), 0, 0, 16) + world)

    def test_pickup_id_is_low_six_bits(self):
        data = self.world(index=0x40 | 39)
        self.assertEqual(objects.pickup_indices(data, self.records(data)), [39])
        data[72 + 36] = 40
        with self.assertRaisesRegex(ValueError, "40-entry"):
            objects.pickup_indices(data, self.records(data))

    def test_reject_unknown_model_before_reading_its_class(self):
        data = self.world()
        struct.pack_into("<I", data, 72, 1)
        with self.assertRaisesRegex(ValueError, "model index"):
            self.records(data)

    def test_second_link_must_exist_before_collision_setup(self):
        entries = [(0, 0, 0, -1, "") for _ in range(52)]
        for i, (model, kind, mode, link, name) in objects.TANK.items():
            entries[i] = (model, kind, mode, link, name + ".TMD")
        entries[28] = (*entries[28][:3], -1, entries[28][4])
        with self.assertRaisesRegex(ValueError, "incoming links"):
            objects.verify_tank(b"", entries, b"")
