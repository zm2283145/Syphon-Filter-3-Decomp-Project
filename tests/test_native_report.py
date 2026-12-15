import json
from collections import Counter
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import bytematch
from module_view import module_measures, module_report


class NativeReportTests(unittest.TestCase):
    def setUp(self):
        config = json.loads(bytematch.CONFIG_PATH.read_bytes())
        path = ROOT / config["report_directory"] / config["version"] / "report.json"
        self.report = json.loads(path.read_bytes())
        self.script = next(u for u in self.report["units"]
                           if "level_script" in u["metadata"]["progress_categories"])

    def test_only_scripts_and_inherited_module_are_separate_in_us(self):
        raw = json.dumps(self.report)
        native = bytematch.native_report(self.report)
        self.assertEqual(json.dumps(self.report), raw)
        full = self.report["measures"]
        view = native["measures"]
        self.assertEqual(view["total_units"], full["total_units"] - 25)
        self.assertEqual(int(view["total_data"]), int(full["total_data"]) - 145916 - 1584)
        self.assertEqual(int(view["total_code"]), int(full["total_code"]) - 3032)
        self.assertEqual(view["total_functions"], full["total_functions"] - 5)
        self.assertEqual(view["complete_units"], full["complete_units"])
        self.assertNotIn("level_script", {c["id"] for c in native["categories"]})
        self.assertEqual(native["units"], [u for u in self.report["units"]
                                           if not {"level_script", "overlay_obj_scen"}.intersection(
                                               u["metadata"]["progress_categories"])])

    def test_unlinked_native_data_stays_in_scope(self):
        before = bytematch.native_report(self.report)["measures"]
        unit = next(u for u in self.report["units"]
                    if u["metadata"].get("complete") and int(u["measures"].get("total_data", 0)))
        unit["metadata"]["complete"] = False
        unit["measures"]["complete_data"] = "0"
        with self.assertRaises(ValueError):
            bytematch.native_report(self.report)
        full = self.report["measures"]
        full["complete_units"] -= 1
        full["complete_data"] = str(int(full["complete_data"]) - int(unit["measures"]["total_data"]))
        after = bytematch.native_report(self.report)["measures"]
        self.assertEqual(before["total_data"], after["total_data"])
        self.assertLess(after["complete_data_percent"], before["complete_data_percent"])

    def test_pal_does_not_inherit_us_acceptance_or_link_credit(self):
        from native_views import native
        for v in json.loads((ROOT / "regional/versions.json").read_bytes())["versions"]:
            path = ROOT / "regional/progress" / v["version"] / "report.json"
            full = json.loads(path.read_bytes())
            result = native(full, v["build"])
            self.assertEqual(result["measures"]["complete_units"], 0)
            self.assertEqual(len(result["units"]), len(full["units"]) - 26)
            self.assertEqual(result["measures"]["total_functions"], full["measures"]["total_functions"] - 5)
            self.assertIn("core/RELOC_OBJ_SCEN", {u["name"] for u in result["units"]})
            opaque = next(u for u in full["units"] if u["name"].endswith("/unrecovered_camera_range"))
            opaque["measures"]["matched_data"] = "144"
            with self.assertRaisesRegex(ValueError, "retail-only"):
                native(full, v["build"])

    def test_joint_evidence_rejects_missing_or_swapped_units(self):
        sys.path.insert(0, str(ROOT / "regional/tools"))
        from native_reports import check_joint
        a = dict(file="MAIN", kind="code", size=16, sha256="a", address="0x100")
        expected = {"core/a": a, "core/b": dict(a, address="0x110")}
        proof = dict(version="test", totals=dict(code=32, functions=2, data=0),
                     units={"core/a": a})
        with self.assertRaisesRegex(ValueError, "inventory"):
            check_joint(proof, "test", expected)
        proof["units"]["core/b"] = proof["units"]["core/a"]
        with self.assertRaisesRegex(ValueError, "placement"):
            check_joint(proof, "test", expected)
        proof["units"]["core/b"] = dict(expected["core/b"])
        self.assertEqual(check_joint(proof, "test", expected), expected)

    def test_rejects_script_credit_or_missing_script(self):
        self.script["metadata"]["complete"] = True
        with self.assertRaises(ValueError):
            bytematch.native_report(self.report)
        self.report["units"].remove(self.script)
        with self.assertRaises(ValueError):
            bytematch.native_report(self.report)

    def test_module_view_keeps_every_placement_and_only_whole_file_filters(self):
        native = bytematch.native_report(self.report)
        before = json.dumps(native)
        view = module_report(native)
        self.assertEqual(json.dumps(native), before)
        self.assertLess(len(view["units"]), len(native["units"]))
        modules = {u["name"]: u for u in view["units"]}
        self.assertEqual(len(modules), view["measures"]["total_units"])
        self.assertEqual(sum(u["metadata"]["complete"] for u in modules.values()),
                         view["measures"]["complete_units"])
        for field, value in native["measures"].items():
            if not field.endswith("_units"):
                self.assertEqual(view["measures"][field], value)

        def placements(report):
            return Counter((u["metadata"]["source_path"], f["name"], f["size"])
                           for u in report["units"] for f in u.get("functions", []))

        self.assertEqual(placements(view), placements(native))
        shared = modules["src/overlays/menu_menu2.c"]
        self.assertNotIn("overlay_menu", {c["id"] for c in view["categories"]})
        self.assertIn("overlay_code", shared["metadata"]["progress_categories"])
        addresses = [int(f["metadata"]["virtual_address"]) for f in shared["functions"]
                     if f["name"] == "MenuFunction_00B80"]
        self.assertCountEqual(addresses, [0x80146950 + 0x4E8, 0x80146950 + 0x4A0])
        for u in native["units"]:
            if not u["metadata"]["source_path"].startswith("src/"):
                self.assertIn(u["name"], modules)

    def test_partial_module_preserves_byte_credit_without_completing_the_file(self):
        linked = dict(total_code="12", total_data="4", complete_code="12", complete_data="4",
                      matched_code="12", matched_data="4", fuzzy_match_percent=100)
        pending = dict(total_code="4", total_data="12", matched_code="2", matched_data="8",
                       fuzzy_match_percent=50)
        measures = module_measures([dict(metadata=dict(complete=True), measures=linked),
                                    dict(metadata=dict(complete=False), measures=pending)])
        self.assertEqual(measures["complete_units"], 0)
        self.assertEqual(measures["complete_code_percent"], 75)
        self.assertEqual(measures["complete_data_percent"], 25)
        self.assertEqual(measures["matched_code_percent"], 87.5)
        self.assertEqual(measures["matched_data_percent"], 75)
        self.assertEqual(measures["fuzzy_match_percent"], 87.5)
