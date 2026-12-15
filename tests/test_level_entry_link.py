import sys
from pathlib import Path
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import level_entry_link as entries


class LevelEntries(unittest.TestCase):
    def test_wrong_bank_at_same_address(self):
        required = {"GENERIC": ("noop", 0x80150978), "AFRICA1": ("gate", 0x80150978)}
        exports = {"GENERIC": {"noop": 0x80150978}, "AFRICA1": {"gate": 0x80150978}}
        self.assertEqual(entries.imports(required, exports), dict(required.values()))
        exports["AFRICA1"] = dict(exports["GENERIC"])
        self.assertFalse(entries.imports(required, exports))
        exports["AFRICA1"] = {"gate": 0x80150980}
        self.assertFalse(entries.imports(required, exports))

    def test_every_relocation_binds_selected_bank(self):
        expected = ["noop", "noop", "install", "gate", "clear"] + ["noop"] * 14 + ["reset"] * 20
        rel = [(72 + 4 * i, 2, name, 0) for i, name in enumerate(expected)]
        entries.check_slots(expected, rel)
        for wrong in [(84, 2, "noop", 0), (84, 2, "gate", 8), (84, 4, "gate", 0), rel[4]]:
            with self.assertRaises(ValueError):
                entries.check_slots(expected, rel[:3] + [wrong] + rel[4:])
        with self.assertRaises(ValueError):
            entries.check_slots(expected, rel[:-1])
