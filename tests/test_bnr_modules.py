import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import overlay_progress as progress  # noqa: E402


class BnrModuleScopeTests(unittest.TestCase):
    def test_scope_is_code_only_and_uncredited(self):
        modules = progress.bnr_modules()
        self.assertEqual(len(modules), 26)
        units = progress.bnr_overlay_units()
        self.assertEqual(len(units), 26)
        self.assertEqual(sum(unit["size"] for unit in units), 73008)
        self.assertFalse(any(unit["recovered"] for unit in units))
        self.assertTrue(all(unit["kind"] == "code" for unit in units))

    def test_units_are_reported_in_their_categories(self):
        ids = [row["id"] for row in progress.category_definitions()]
        self.assertEqual(len(ids), len(set(ids)))
        self.assertIn("bnr_module_code", ids)
        for unit in progress.bnr_overlay_units():
            categories = progress.overlay_categories(unit)
            self.assertIn("bnr_module_code", categories)
            self.assertTrue(set(categories) <= set(ids))

    def test_existing_overlay_units_are_unchanged(self):
        units = progress.expected_overlay_units()
        self.assertEqual(len({unit["name"] for unit in units}), len(units))
        other = [unit for unit in units if not unit["file"].startswith("BNR/")]
        self.assertFalse(any("bnr_module_code" in progress.overlay_categories(unit)
                             for unit in other))


if __name__ == "__main__":
    unittest.main()
