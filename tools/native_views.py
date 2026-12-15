"""Project verified retail inventories without inferring eligibility from link status."""
import json
from pathlib import Path

from module_view import module_measures

ROOT = Path(__file__).resolve().parents[1]


def exclusions(build=None):
    from level_scripts import script_units

    if build is None:
        scripts = {r["name"]: r["size"] for r in script_units()}
    else:
        inventory = ROOT / "regional/scripts" / build / "scope.json"
        scripts = {"level_script/" + r["name"]: r["size"] for r in json.loads(inventory.read_bytes())}
    if len(scripts) != 19:
        raise ValueError("Incomplete script scope")
    result = {name: ("level_script", "data", size) for name, size in scripts.items()}
    scene = json.loads((ROOT / "config/inherited_scen.json").read_bytes())
    prefix = "OBJ_SCEN.BNR:" if build else "overlay/OBJ_SCEN/"
    for row in scene["functions"]:
        result[prefix + row["name"]] = ("overlay_obj_scen", "code", row["size"])
    data = "overlay_data/" if build else prefix
    result[data + "ObjScenData_00BD8"] = ("overlay_obj_scen", "data", 1584)
    if build:
        result["main_data/rdata/unrecovered_camera_range"] = ("main_rdata", "data", 144)
    return result


def aggregate(units):
    measures = module_measures(units)
    measures["total_units"] = len(units)
    measures["complete_units"] = sum(u["metadata"]["complete"] for u in units)
    return measures


def project(report, units):
    categories = []
    for category in report["categories"]:
        members = [u for u in units if category["id"] in u["metadata"]["progress_categories"]]
        if members:
            categories.append(dict(category, measures=aggregate(members)))
    return dict(report, units=units, categories=categories, measures=aggregate(units))


def native(report, build=None):
    excluded = exclusions(build)
    units = []
    seen = set()
    for unit in report["units"]:
        name = unit["name"]
        if name in seen:
            raise ValueError(f"Duplicate retail unit: {name}")
        seen.add(name)
        tags = unit["metadata"]["progress_categories"]
        if name not in excluded:
            if "level_script" in tags or "overlay_obj_scen" in tags:
                raise ValueError(f"Unexpected non-native unit: {name}")
            units.append(unit)
            continue
        tag, kind, size = excluded.pop(name)
        m = unit["measures"]
        if (tag not in tags or unit["metadata"]["complete"]
                or int(m.get("total_" + kind, 0)) != size
                or int(m.get("total_code", 0)) + int(m.get("total_data", 0)) != size
                or int(m.get("complete_code", 0)) or int(m.get("complete_data", 0))
                or (tag == "main_rdata" and int(m.get("matched_data", 0)))):
            raise ValueError(f"Invalid retail-only unit: {name}")
    if excluded:
        raise ValueError(f"Incomplete retail-only inventory: {sorted(excluded)}")
    result = project(report, units)
    for key in ("complete_units", "complete_code", "complete_data"):
        if int(result["measures"][key]) != int(report["measures"].get(key, 0)):
            raise ValueError(f"Native projection changed {key}")
    return result
