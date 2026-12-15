"""Project a validated native objdiff v2 report onto source files."""

from collections import Counter, defaultdict
import json

from overlay_progress import DATA_OBJECTS, ROOT, expected_overlay_units


def module_measures(units):
    def total(key):
        return sum(int(u["measures"].get(key, 0)) for u in units)

    out = {"total_units": 1, "complete_units": int(all(u["metadata"]["complete"] for u in units))}
    for kind in ("code", "data", "functions"):
        size = total("total_" + kind)
        encode = int if kind == "functions" else str
        out["total_" + kind] = encode(size)
        prefixes = ("matched",) if kind == "functions" else ("matched", "complete")
        for prefix in prefixes:
            key = prefix + "_" + kind
            count = total(key)
            out[key] = encode(count)
            out[key + "_percent"] = 100 * count / size if size else 100.0
    code = int(out["total_code"])
    out["fuzzy_match_percent"] = (sum(int(u["measures"].get("total_code", 0))
                                      * u["measures"].get("fuzzy_match_percent", 0) for u in units)
                                  / code if code else 100.0)
    return out


def module_functions(units, overlays, layout, addresses):
    # ByteMatch selects a function by name and virtual address. Shared bank
    # sources can contain the same function twice, each at object offset zero.
    names = Counter(f["name"] for u in units for f in u.get("functions", []))
    result = []
    for unit in units:
        for f in unit.get("functions", []):
            if names[f["name"]] > 1:
                if addresses is not None:
                    if len(unit["functions"]) != 1:
                        raise ValueError("Ambiguous regional function placement")
                    address = addresses[unit["name"]]
                else:
                    row = overlays[unit["name"]]
                    offset, = [start for name, start, size in row["symbols"]
                               if name == f["name"] and size == int(f["size"])]
                    address = int(layout[row["file"]]["load_address"], 16) + row["offset"] + offset
                f = dict(f, metadata=dict(f.get("metadata", {}), virtual_address=str(address)))
            result.append(f)
    if len({(f["name"], f.get("metadata", {}).get("virtual_address")) for f in result}) != len(result):
        raise ValueError("Indistinguishable module functions")
    return result


def module_report(native, *, addresses=None):
    groups = defaultdict(list)
    for unit in native["units"]:
        path = unit["metadata"].get("source_path", "")
        # SDK manifests and tool paths are evidence, not shared game source.
        source = (path.startswith(("src/", "regional/src/")) and path.endswith((".c", ".s"))
                  and ".." not in path.split("/") and (ROOT / path).is_file())
        groups[path if source else unit["name"]].append(unit)

    # A category can only tag an entire objdiff unit. Keep bank-specific
    # filters in the detailed view when one file contributes to both banks.
    split = set()
    for members in groups.values():
        tags = [set(u["metadata"]["progress_categories"]) for u in members]
        split.update(set.union(*tags) - set.intersection(*tags))

    layout = json.loads(DATA_OBJECTS.read_bytes())["files"] if addresses is None else {}
    overlays = {r["name"]: r for r in expected_overlay_units()} if addresses is None else {}
    modules = []
    for name, members in groups.items():
        first = members[0]["metadata"]
        tags = [t for t in first["progress_categories"] if t not in split]
        measures = module_measures(members)
        modules.append(dict(name=name, measures=measures,
                            metadata=dict(first, progress_categories=tags, complete=bool(measures["complete_units"])),
                            sections=[s for u in members for s in u.get("sections", [])],
                            functions=module_functions(members, overlays, layout, addresses)))

    def recount(original, rows):
        for key in ("total_code", "matched_code", "complete_code", "total_data", "matched_data",
                    "complete_data", "total_functions", "matched_functions"):
            if sum(int(u["measures"][key]) for u in rows) != int(original.get(key, 0)):
                raise ValueError(f"Module grouping changed {key}")
        return dict(original, total_units=len(rows), complete_units=sum(u["metadata"]["complete"] for u in rows))

    categories = []
    for category in native["categories"]:
        if category["id"] not in split:
            rows = [u for u in modules if category["id"] in u["metadata"]["progress_categories"]]
            categories.append(dict(category, measures=recount(category["measures"], rows)))
    return dict(native, units=modules, measures=recount(native["measures"], modules), categories=categories)
