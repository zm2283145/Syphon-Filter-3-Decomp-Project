import sys
import json
import math
import re
import struct
import tempfile
import unittest
from unittest.mock import patch
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import data_progress
import level_scripts
import matching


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
        self.assertEqual([(a, b) for a, b, _ in rows], [
            (0x800112FC, 0x8001132C),
            (0x8001CD9C, 0x8001CDA0),
            (0x800784F4, 0x80078554),
            (0x8009BDEC, 0x8009BDF0),
            (0x8009BF68, 0x8009BF70),
            (0x800C1184, 0x800C1304),
            (0x800C6168, 0x800F2980),
        ])
        self.assertEqual(data_progress.main_code_total(0x80010000, 0x8010B510),
                         1029392 - 182296 - 48 - 16 - 96 - 384)
        self.assertEqual(data_progress.main_code_categories(start),
                         ["main_code", "sdk_library"])

    def test_initialized_table_and_runtime_code_slot_have_distinct_data_scope(self):
        units = data_progress.extra_data_units()
        embedded = [u for u in units if "main_text_data" in u["categories"]]
        self.assertEqual([(u["address"], u["size"], u["symbol"], u["recovered"])
                          for u in embedded], [(0x800C1184, 384, "_nrm_dat", True)])
        self.assertFalse(any(u.get("address") == 0x800784F4 for u in units))

    def test_normalization_table_obeys_exact_reciprocal_square_root_formula(self):
        root = Path(__file__).resolve().parents[1]
        source = (root / "src/data/nrm_dat.c").read_text()
        values = [int(value) for value in re.findall(r"\d+", source.split("{", 1)[1])]
        expected = [math.isqrt((1 << 30) // n) for n in range(64, 256)]
        self.assertEqual(values, expected)
        exclusion = next(row for row in json.loads(
            data_progress.MAIN_CODE_EXCLUSIONS.read_text())["ranges"]
            if row.get("data_symbol") == "_nrm_dat")
        self.assertEqual(data_progress.sha256(struct.pack("<192H", *values)), exclusion["sha256"])

    def test_embedded_data_requires_complete_named_exclusion_identity(self):
        row = next(row for row in data_progress.data_objects()["objects"] if row["name"] == "_nrm_dat")
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "objects.json"
            for key, value in ((None, None), ("name", "unknown"), ("address", "0x800C1188"),
                               ("size", 380), ("target_sha256", "0" * 64), ("section", "unknown")):
                changed = dict(row)
                if key:
                    changed[key] = value
                path.write_text(json.dumps(dict(schema_version=1, version="SCUS_946.40_MAIN", objects=[changed])))
                with self.subTest(key=key), patch.object(data_progress, "DATA_OBJECTS", path):
                    if key is None:
                        self.assertEqual(data_progress.data_objects()["objects"], [row])
                    else:
                        with self.assertRaises(ValueError):
                            data_progress.data_objects()
            scope = json.loads(data_progress.MAIN_CODE_EXCLUSIONS.read_text())
            scope["ranges"].append(next(r for r in scope["ranges"] if r.get("data_symbol") == "_nrm_dat"))
            exclusions = Path(directory) / "exclusions.json"
            exclusions.write_text(json.dumps(scope))
            with patch.object(data_progress, "MAIN_CODE_EXCLUSIONS", exclusions):
                with self.assertRaisesRegex(ValueError, "Duplicate named"):
                    data_progress.data_objects()

    def test_embedded_exclusion_alone_grants_no_data_credit(self):
        with patch.object(data_progress, "data_objects", return_value={"objects": []}):
            units = data_progress.embedded_data_units()
        self.assertEqual(len(units), 1)
        self.assertFalse(units[0]["recovered"])
        self.assertNotIn("target_sha256", units[0])

    def test_partial_main_code_exclusions_reject_recovered_rows(self):
        config = {"code_start": "0x8009BDF0", "code_end_exclusive": "0x8009BF68",
                  "code_sha256": "0" * 64}
        # The recovered LOS helper covers [BDF0,BF68). Try clipping either end
        # and putting a single excluded word entirely inside the helper.
        for low, high in [(0x8009BDEC, 0x8009BDF4), (0x8009BF64, 0x8009BF6C),
                          (0x8009BF00, 0x8009BF04)]:
            with self.subTest(low=low), patch.object(
                    matching, "main_code_exclusions", return_value=[(low, high, "")]):
                with self.assertRaisesRegex(ValueError, "intersects a main-code exclusion"):
                    matching.core_matches(config)

    def test_level_script_units(self):
        units = level_scripts.script_units()
        self.assertEqual(len(units), 19)
        self.assertEqual(sum(u["size"] for u in units), 145916)
        self.assertTrue(all(u["categories"] == ["level_script"] for u in units))


if __name__ == "__main__":
    unittest.main()
