import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import data_progress
import level_scripts


class DataProgressTests(unittest.TestCase):
    def test_main_data_units_tile_the_sections(self):
        scope = data_progress.main_data_scope()
        units = data_progress.main_data_units()
        start = int(scope["sections"][0]["start"], 16)
        end = int(scope["sections"][-1]["end"], 16)
        self.assertEqual(units[0]["address"], start)
        self.assertTrue(all(a["address"] + a["size"] == b["address"]
                            for a, b in zip(units, units[1:])))
        self.assertEqual(units[-1]["address"] + units[-1]["size"], end)
        self.assertEqual(sum(u["size"] for u in units), 93384)
        self.assertTrue(all(u["kind"] == "data" and "main_data" in u["categories"]
                            for u in units))

    def test_sdk_range_and_categories(self):
        start, end = data_progress.sdk_range()
        self.assertEqual((start, end), (0x800F2980, 0x8010B510))
        self.assertEqual(data_progress.main_code_categories(start - 4), ["main_code"])
        rows = data_progress.main_code_exclusions()
        self.assertEqual([(hex(a), hex(b)) for a, b, _ in rows], [("0x800112fc", "0x8001132c"), ("0x800c6168", "0x800f2980")])
        self.assertEqual(data_progress.main_code_total(0x80010000, 0x8010B510),
                         1029392 - 182296 - 48)
        self.assertEqual(data_progress.main_code_categories(start),
                         ["main_code", "sdk_library"])

    def test_level_script_units(self):
        units = level_scripts.script_units()
        self.assertEqual(len(units), 19)
        self.assertEqual(sum(u["size"] for u in units), 145916)
        self.assertTrue(all(u["categories"] == ["level_script"] for u in units))


if __name__ == "__main__":
    unittest.main()
