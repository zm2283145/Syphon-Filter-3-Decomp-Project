import sys
from pathlib import Path
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from combined_link import Object, closed, verify_completion


def obj(address, name, imports):
    return Object(Path(name), ".text", address, 8, [], {name: address}, imports)


class CombinedLinkTests(unittest.TestCase):
    def test_dependency_must_be_present_at_the_right_address(self):
        group = [obj(8, "a", {"b": 16}), obj(16, "b", {"a": 8, "main": 32})]
        self.assertEqual(closed(group, {}), [])
        self.assertEqual(closed(group, {"main": 36}), [])
        self.assertEqual(closed(group, {"main": 32}), group)
        with self.assertRaises(ValueError):
            closed(group, {"a": 8})

    def test_linked_unit_must_be_whole_and_counted_in_its_category(self):
        values = dict(total_code="8", matched_code="8", complete_code="8",
                      complete_code_percent=100, complete_units=1)
        unit = dict(name="a", metadata=dict(complete=True, progress_categories=["main"]),
                    measures=values.copy())
        category = dict(id="main", measures=values.copy())
        report = dict(units=[unit], categories=[category], measures=values.copy())
        verify_completion(report, {"a"})
        with self.assertRaises(ValueError):
            verify_completion(report, set())
        for row in (report, category, unit):
            for key, bad in (("complete_code", "4"), ("complete_units", 0),
                             ("complete_code_percent", 50), ("matched_code", "0")):
                row["measures"][key] = bad
                with self.assertRaises(ValueError):
                    verify_completion(report, {"a"})
                row["measures"][key] = values[key]
