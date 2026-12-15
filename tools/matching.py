"""Generate and verify the retail main-code objdiff report.

The target-only units cover the entire main .text range. Direct JAL targets
give provisional function boundaries inside those units. These are leads, not
confirmed symbols; the byte denominator does not depend on their accuracy.
"""
import argparse
import json
import struct
import subprocess
import sys
from pathlib import Path

import source_units

from bootstrap_matching import ROOT, bootstrap
from bytematch import CONFIG_PATH, prepare, scope, sha256, verify_target
from data_progress import main_code_exclusions, main_code_total, main_unit_keys, sdk_code_total
import particle_storage
import sdk_tags
import contextual_stubs
import combined_link
import match_sdk
import match_overlay_sdk
from match_sdk import MANIFEST as SDK_MANIFEST
from data_progress import (data_objects, extra_data_units, main_code_categories, sdk_range,
                           verify_main_data)
from level_scripts import load_local as load_level_scripts
from level_script_asm import assemble as assemble_level_script
from elf32 import function_bytes, write_data_elf, write_text_elf
from match_data import BUILD as DATA_BUILD, linked_data, object_bytes
from match_shared import BUILD, MANIFEST
from overlay_progress import (category_definitions, category_totals,
                              expected_overlay_units, overlay_categories,
                              verify_overlay_inputs)

PROGRESS = ROOT / "config/progress/SCUS_946.40_MAIN"
OUTPUT = ROOT / "local/build/objdiff"
OVERLAY_BUILDS = {"shared_functions": BUILD,
                  "overlay_functions": ROOT / "local/build/overlays",
                  "overlay_init_functions": ROOT / "local/build/overlay_init",
                  "overlay_retail_round2": ROOT / "local/build/overlay_retail_round2",
                  "overlay_menu_pending": ROOT / "local/build/menu_pending",
                  "overlay_retail_round3": ROOT / "local/build/overlay_retail_round3/retail",
                  "overlay_retail_round4": ROOT / "local/build/overlay_retail_round4/retail",
                  "overlay_retail_round5": ROOT / "local/build/overlay_retail_round5/retail",
                  "overlay_retail_round6": ROOT / "local/build/overlay_retail_round6/retail",
                  "overlay_retail_round7": ROOT / "local/build/overlay_retail_round7/retail",
                  "overlay_retail_round8": ROOT / "local/build/overlay_retail_round8/retail",
                  "overlay_retail_round9": ROOT / "local/build/overlay_retail_round9/retail",
                  "overlay_retail_round10": ROOT / "local/build/overlay_retail_round10/retail",
                  "overlay_retail_round11": ROOT / "local/build/overlay_retail_round11/retail",
                  "overlay_retail_round12": ROOT / "local/build/overlay_retail_round12/retail",
                  "overlay_retail_round13": ROOT / "local/build/overlay_retail_round13/retail",
                  "overlay_retail_round14": ROOT / "local/build/overlay_retail_round14/retail",
                  "overlay_retail_round15": ROOT / "local/build/overlay_retail_round15/retail",
                  "overlay_retail_round16": ROOT / "local/build/overlay_retail_round16/retail",
                  "overlay_retail_round17": ROOT / "local/build/overlay_retail_round17/retail",
                  "overlay_retail_round18": ROOT / "local/build/overlay_retail_round18/retail",
                  "overlay_retail_round19": ROOT / "local/build/overlay_retail_round19/retail",
                  "overlay_retail_round20": ROOT / "local/build/overlay_retail_round20/retail",
                  "overlay_retail_round21": ROOT / "local/build/overlay_retail_round21/retail",
                  "overlay_retail_round22": ROOT / "local/build/overlay_retail_round22/retail",
                  "overlay_title_peers": ROOT / "local/build/title_peers",
                  "overlay_title2_peers": ROOT / "local/build/title2_peers",
                  "overlay_menu2_peers": ROOT / "local/build/menu2_peers",
                  "overlay_ovla_menu2": ROOT / "local/build/ovla_menu2",
                  "overlay_ovla_title": ROOT / "local/build/ovla_title"}
OVLB_BUILD = ROOT / "local/build/overlay_ovlb"
OVERLAY_DATA_BUILD = ROOT / "local/build/overlay_data"


def overlay_build_root(item):
    if item["manifest"] == "level_overlay_functions":
        return ROOT / "local/build/level_overlays" / Path(item["file"]).stem
    if item["manifest"] == "bnr_module_scope":
        return ROOT / "local/build/bnr_modules" / Path(item["file"]).stem
    if (item["manifest"] == "overlay_retail_round2"
            and item["file"] == "BIN/MENU2.OVL"
            and item["function"] == "iMenuSetupTextPointers"):
        return ROOT / "local/build/overlay_retail_round2_menu2"
    if (item["manifest"] == "overlay_retail_round3"
            and item["file"] == "BIN/TITLE2.OVL"):
        return ROOT / "local/build/overlay_retail_round3/retail_title2_anchor"
    if item["manifest"] in {"overlay_retail_round7", "overlay_retail_round8",
                            "overlay_retail_round9", "overlay_retail_round18",
                            "overlay_retail_round19", "overlay_retail_round20",
                            "overlay_retail_round21", "overlay_retail_round22"}:
        return ROOT / "local/build" / item["manifest"] / "retail" / item["function"]
    if item["manifest"] == "overlay_ovlb":
        return OVLB_BUILD / Path(item["file"]).stem.upper()
    return OVERLAY_BUILDS[item["manifest"]]


def core_matches(config):
    start, end, _ = scope(config)
    manifest = json.loads(MANIFEST.read_text())
    sdk = [dict(item, source_path=item.get("source_path", "config/sdk_functions.json"), sdk=True)
           for item in json.loads(SDK_MANIFEST.read_text())["functions"]]
    matches = sorted(
        (item for item in manifest["functions"] + sdk
         if start <= int(item["address"], 16) < end),
        key=lambda item: int(item["address"], 16),
    )
    exclusions = main_code_exclusions()
    previous = start
    for item in matches:
        address = int(item["address"], 16)
        if address < previous or address + item["size"] > end:
            raise ValueError("Overlapping or out-of-scope recovered function")
        overlaps = [span for span in exclusions
                    if address < span[1] and span[0] < address + item["size"]]
        if item["name"] == particle_storage.OWNER and "sdk" not in item:
            particle_storage.code_size(item)
            if overlaps != [particle_storage.SLOT]:
                raise ValueError("Invalid particle runtime slot exclusion")
        elif overlaps:
            raise ValueError(f"Recovered function intersects a main-code exclusion: {item['name']}")
        previous = address + item["size"]
    return matches


def summary(config, report, original=None, init_image=None, linked=None):
    start, end, _ = scope(config)
    main_total = main_code_total(start, end)
    matches = core_matches(config)
    keys = main_unit_keys()
    expected = {f"core/{keys[(item['name'], int(item['address'], 16))]}": item
                for item in matches}
    overlay = expected_overlay_units()
    overlay_by_name = {item["name"]: item for item in overlay}
    overlay_code = sum(item["size"] for item in overlay if item["kind"] == "code")
    overlay_data = sum(item["size"] for item in overlay if item["kind"] == "data")
    overlay_matched = sum(item["size"] for item in overlay
                          if item["recovered"] and item["kind"] == "code")
    overlay_data_matched = sum(item["size"] for item in overlay
                               if item["recovered"] and item["kind"] == "data")
    build = json.loads((BUILD / "build.json").read_text())
    compiled = {(item["name"], int(item["address"], 16)): item for item in build["functions"]}
    for item in matches:
        if item.get("sdk"):  # linked from the PsyQ objects and checked in generate()
            continue
        result = compiled[(item["name"], int(item["address"], 16))]
        if (not result["exact"] or result["bytes"] != item["size"]
                or result.get("code_bytes", result["bytes"]) != particle_storage.code_size(item)
                or result["compiled_sha256"] != item["target_sha256"]):
            raise ValueError(f"Invalid compiled match: {item['name']}")
    overlay_builds = {}
    overlay_data_build = None
    for item in overlay:
        if not item["recovered"] or item["manifest"] == "shared_functions":
            continue
        if item.get("sdk"):
            continue
        if item["manifest"] == "overlay_data":
            if overlay_data_build is None:
                overlay_data_build = {row["name"]: row for row in json.loads(
                    (OVERLAY_DATA_BUILD / "build.json").read_text())["objects"]}
            result = overlay_data_build.get(item["object"])
            if not result or not result["exact"] or result["size"] != item["size"]:
                raise ValueError(f"Invalid compiled overlay data: {item['name']}")
            continue
        build_root = overlay_build_root(item)
        if build_root not in overlay_builds:
            overlay_builds[build_root] = {row["name"]: row for row in json.loads(
                (build_root / "build.json").read_text())["functions"]}
        result = overlay_builds[build_root][item["function"]]
        if (not result["exact"] or result["bytes"] != item["size"]
                or result["compiled_sha256"] != item["target_sha256"]):
            raise ValueError(f"Invalid compiled overlay match: {item['name']}")
    main_data = extra_data_units()
    if linked is None:
        linked = combined_link.build(matches, keys, main_data, overlay, overlay_build_root)
    combined_link.verify_completion(report, linked)
    init = overlay_by_name["overlay/INIT/ScriptInit"]
    contextual_stubs.verify(matches, main_data, init, BUILD, overlay_build_root(init),
                            object_bytes, original, init_image)
    main_data_by_name = {item["name"]: item for item in main_data}
    main_data_total = sum(item["size"] for item in main_data)
    main_data_matched = sum(item["size"] for item in main_data if item["recovered"])
    data_build = {}
    if any(item["recovered"] for item in main_data):
        data_build = {row["name"]: row for row in json.loads(
            (DATA_BUILD / "build.json").read_text())["objects"]}
    for item in main_data:
        if item["recovered"] and "file" not in item and "sdk_tag" not in item:
            result = data_build[item["symbol"]]
            if (not result["exact"] or result["bytes"] != item["size"]
                    or result["compiled_sha256"] != item["target_sha256"]):
                raise ValueError(f"Invalid compiled data match: {item['name']}")
    matched_bytes = sum(map(particle_storage.code_size, matches))
    measures = report["measures"]
    if (int(measures["total_code"]) != main_total + overlay_code
            or int(measures["matched_code"]) != matched_bytes + overlay_matched
            or int(measures.get("total_data", 0)) != overlay_data + main_data_total
            or int(measures.get("matched_data", 0)) != main_data_matched + overlay_data_matched
            or measures["matched_functions"] != len(matches) + sum(
                item["recovered"] and item["kind"] == "code" for item in overlay)):
        raise ValueError("Objdiff totals differ from the rebuilt code/data matches")
    observed = set()
    unknown_bytes = 0
    overlay_observed = set()
    data_observed = set()
    for unit in report["units"]:
        name = unit["name"]
        if name in main_data_by_name:
            item = main_data_by_name[name]
            if (name in data_observed
                    or unit["metadata"].get("progress_categories") != item["categories"]
                    or unit["metadata"].get("source_path") != item["source_path"]
                    or int(unit["measures"].get("total_data", -1)) != item["size"]
                    or int(unit["measures"].get("matched_data", 0)) !=
                    (item["size"] if item["recovered"] else 0)
                    or int(unit["measures"].get("total_code", 0)) != 0):
                raise ValueError(f"Invalid main data unit: {name}")
            data_observed.add(name)
        elif name in expected:
            item = expected[name]
            size = particle_storage.code_size(item)
            if (name in observed or int(unit["measures"]["total_code"]) != size
                    or int(unit["measures"]["matched_code"]) != size
                    or unit["metadata"]["source_path"] != item["source_path"]
                    or unit["metadata"].get("progress_categories")
                    != main_code_categories(int(item["address"], 16))
                    or len(unit["functions"]) != 1
                    or unit["functions"][0]["name"] != item["name"]):
                raise ValueError(f"Invalid recovered objdiff unit: {name}")
            observed.add(name)
        elif name.startswith("core/unrecovered_"):
            if (unit["metadata"]["source_path"] != "src/unrecovered/README.md"
                    or unit["metadata"].get("progress_categories")
                    != main_code_categories(int(name.rsplit("_", 1)[1], 16))):
                raise ValueError(f"Invalid target-only unit: {name}")
            unknown_bytes += int(unit["measures"]["total_code"])
            if unit["measures"].get("matched_code") not in (None, "0"):
                raise ValueError(f"Unrecovered code counted as matched: {name}")
        elif name in overlay_by_name:
            item = overlay_by_name[name]
            if name in overlay_observed or unit["metadata"].get(
                    "progress_categories") != overlay_categories(item):
                raise ValueError(f"Invalid overlay category: {name}")
            total_field = "total_code" if item["kind"] == "code" else "total_data"
            matched_field = "matched_code" if item["kind"] == "code" else "matched_data"
            if (int(unit["measures"].get(total_field, -1)) != item["size"]
                    or int(unit["measures"].get(matched_field, 0)) !=
                    (item["size"] if item["recovered"] else 0)
                    or len(unit.get("functions", [])) != len(item["symbols"])):
                raise ValueError(f"Invalid overlay report unit: {name}")
            if item["recovered"]:
                if (unit["metadata"].get("source_path") != item["source_path"]
                        or (item["kind"] == "code"
                            and unit["functions"][0]["name"] != item["function"])):
                    raise ValueError(f"Invalid credited overlay function: {name}")
            elif unit["metadata"].get("source_path") != "src/unrecovered/README.md":
                raise ValueError(f"Invalid target-only overlay unit: {name}")
            overlay_observed.add(name)
        else:
            raise ValueError(f"Unexpected report unit: {name}")
    if (observed != set(expected) or unknown_bytes + matched_bytes != main_total
            or overlay_observed != set(overlay_by_name)
            or data_observed != set(main_data_by_name)):
        raise ValueError("Objdiff units do not cover the complete code/data scope")
    categories = report.get("categories", [])
    if [item.get("id") for item in categories] != [
            item["id"] for item in category_definitions()]:
        raise ValueError("ByteMatch category list differs from the configured scope")
    sdk_start, sdk_end = sdk_range()
    sdk_matched = sum(item["size"] for item in matches
                      if sdk_start <= int(item["address"], 16) < sdk_end)
    targets = category_totals(overlay, main_total, matched_bytes, main_data,
                              (sdk_code_total(), sdk_matched))
    for category in categories:
        code_bytes, exact_bytes, data_bytes, data_matched = targets[category["id"]]
        values = category["measures"]
        if (int(values.get("total_code", 0)) != code_bytes
                or int(values.get("matched_code", 0)) != exact_bytes
                or int(values.get("total_data", 0)) != data_bytes
                or int(values.get("matched_data", 0)) != data_matched):
            raise ValueError(f"Incorrect ByteMatch category: {category['id']}")
    return {"version": config["version"], "code_bytes": main_total + overlay_code,
            "complete_code": int(measures["complete_code"]),
            "complete_data": int(measures["complete_data"]),
            "complete_units": measures["complete_units"],
            "matched_bytes": matched_bytes + overlay_matched,
            "main_code_bytes": main_total, "main_matched_bytes": matched_bytes,
            "overlay_code_bytes": overlay_code, "overlay_matched_bytes": overlay_matched,
            "overlay_data_bytes": overlay_data,
            "overlay_data_matched_bytes": overlay_data_matched,
            "data_bytes": main_data_total, "data_matched_bytes": main_data_matched,
            "sdk_code_bytes": targets["sdk_library"][0],
            "sdk_matched_bytes": targets["sdk_library"][1],
            "matched_functions": len(matches) + sum(item["recovered"] and item["kind"] == "code"
                                                    for item in overlay),
            "provisional_functions": measures["total_functions"],
            "unit_count": len(report["units"])}


def generate(config, target):
    verify_target(target, config)
    overlay_binaries = verify_overlay_inputs(target)
    start, end, _ = scope(config)
    raw = target.read_bytes()
    load = struct.unpack_from("<I", raw, 0x18)[0]
    code = raw[2048 + start - load:2048 + end - load]
    matches = core_matches(config)
    sdk_linked = match_sdk.link_all(target)
    tags = sdk_tags.verify(raw, match_sdk.load_manifest()["functions"])
    overlay_sdk_linked = match_overlay_sdk.link_all(target.parent)
    call_targets = set()
    for offset in range(0, len(code), 4):
        word = struct.unpack_from("<I", code, offset)[0]
        if word >> 26 == 3:
            pc = start + offset
            address = ((pc + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)
            if start <= address < end:
                call_targets.add(address)
    OUTPUT.mkdir(parents=True, exist_ok=True)
    units = []
    cursor = start

    sdk_start, _ = sdk_range()
    exclusions = main_code_exclusions()

    def gap(stop):
        nonlocal cursor
        for low, high, _ in exclusions:
            if cursor <= low < stop:
                gap(low)
                if high > stop:
                    raise ValueError("Recovered function inside a main-code exclusion")
                cursor = high
        if cursor < sdk_start < stop:
            gap(sdk_start)
        if stop == cursor:
            return
        boundaries = sorted({cursor, *(address for address in call_targets
                                        if cursor < address < stop)})
        entries = [(f"sub_{address:08X}", address - cursor,
                    (boundaries[i + 1] if i + 1 < len(boundaries) else stop) - address)
                   for i, address in enumerate(boundaries)]
        name = f"unrecovered_{cursor:08X}"
        file = f"target_{name}.elf"
        write_text_elf(OUTPUT / file, code[cursor - start:stop - start], cursor,
                       functions=entries)
        units.append({"name": f"core/{name}", "target_path": file,
                      "metadata": {"source_path": "src/unrecovered/README.md",
                                   "progress_categories": main_code_categories(cursor),
                                   "complete": False}})
        cursor = stop

    keys = main_unit_keys()
    for item in matches:
        address = int(item["address"], 16)
        key = keys[(item["name"], address)]
        gap(address)
        size = item["size"]
        target_bytes = code[address - start:address + size - start]
        if item.get("sdk"):
            compiled = sdk_linked[item["name"]]
        else:
            compiled = function_bytes(BUILD / source_units.stem(item) / "module.elf",
                                      item["name"])
        if (sha256(target_bytes) != item["target_sha256"]
                or compiled != target_bytes):
            raise ValueError(f"Retail mismatch: {item['name']}")
        if item["name"] == particle_storage.OWNER:
            compiled = particle_storage.code_view(compiled)
            target_bytes = particle_storage.code_view(target_bytes)
        target_name = f"target_{key}.elf"
        base_name = f"base_{key}.elf"
        write_text_elf(OUTPUT / target_name, target_bytes, address, function=item["name"])
        write_text_elf(OUTPUT / base_name, compiled, address, function=item["name"])
        units.append({"name": f"core/{key}", "target_path": target_name,
                      "base_path": base_name,
                      "metadata": {"source_path": item["source_path"],
                                   "progress_categories": main_code_categories(address),
                                   "complete": False}})
        cursor = address + size
    gap(end)
    verify_main_data(raw)
    data_by_symbol = {row["name"]: row for row in data_objects()["objects"]}
    scripts = load_level_scripts()
    for item in extra_data_units():
        if "address" in item:
            payload = raw[2048 + item["address"] - load:
                          2048 + item["address"] + item["size"] - load]
        else:
            payload = scripts[item["file"]][item["offset"]:item["offset"] + item["size"]]
        slug = item["name"].replace("/", "_")
        target_name = f"target_{slug}.elf"
        write_data_elf(OUTPUT / target_name, payload, item["symbol"])
        row = {"name": item["name"], "target_path": target_name,
               "metadata": {"source_path": item["source_path"],
                            "progress_categories": item["categories"], "complete": False}}
        if item["recovered"]:
            if "sdk_tag" in item:
                compiled = tags[item["sdk_tag"]]
            elif "file" in item:
                compiled = assemble_level_script(
                    (ROOT / item["source_path"]).read_text(encoding="latin-1"))
            else:
                compiled = linked_data(data_by_symbol[item["symbol"]])
            if compiled != payload or sha256(payload) != item["target_sha256"]:
                raise ValueError(f"Retail data mismatch: {item['name']}")
            base_name = f"base_{slug}.elf"
            write_data_elf(OUTPUT / base_name, compiled, item["symbol"])
            row["base_path"] = base_name
        units.append(row)
    for item in expected_overlay_units():
        payload = overlay_binaries[item["file"]][item["offset"]:
                                                 item["offset"] + item["size"]]
        slug = item["name"].replace("/", "_").replace(":", "_")
        target_name = f"target_{slug}.elf"
        base_name = f"base_{slug}.elf"
        metadata = {"source_path": item.get("source_path", "src/unrecovered/README.md"),
                    "progress_categories": overlay_categories(item), "complete": False}
        if item["kind"] == "data":
            write_data_elf(OUTPUT / target_name, payload)
        else:
            write_text_elf(OUTPUT / target_name, payload, item["offset"],
                           functions=item["symbols"])
        row = {"name": item["name"], "target_path": target_name,
               "metadata": metadata}
        if item["recovered"] and item["kind"] == "data":
            compiled = (OVERLAY_DATA_BUILD / f"{item['object']}.bin").read_bytes()
            if compiled != payload or sha256(payload) != item["target_sha256"]:
                raise ValueError(f"Retail overlay data mismatch: {item['name']}")
            write_data_elf(OUTPUT / base_name, compiled)
            row["base_path"] = base_name
        elif item["recovered"]:
            if item.get("sdk"):
                compiled = overlay_sdk_linked[item["function"]]
            else:
                build_root = overlay_build_root(item)
                compiled = function_bytes(build_root / source_units.stem(item) / "module.elf",
                                          item["function"])
            if (compiled != payload or sha256(payload) != item["target_sha256"]):
                raise ValueError(f"Retail overlay mismatch: {item['name']}")
            write_text_elf(OUTPUT / base_name, compiled, item["offset"],
                           function=item["function"])
            row["base_path"] = base_name
        units.append(row)
    linked = combined_link.build(matches, keys, extra_data_units(), expected_overlay_units(),
                                 overlay_build_root, raw, overlay_binaries)
    for unit in units:
        unit["metadata"]["complete"] = unit["name"] in linked
    (OUTPUT / "objdiff.json").write_text(
        json.dumps({"build_target": False, "build_base": False,
                    "progress_categories": category_definitions(),
                    "units": units}, indent=2) + "\n"
    )
    objdiff = bootstrap()
    report_path = OUTPUT / "report.json"
    subprocess.run([str(objdiff), "report", "generate", "-p", str(OUTPUT),
                    "-o", str(report_path), "-f", "json-pretty"], check=True)
    report = json.loads(report_path.read_text())
    # objdiff omits zero-valued data matches for target-only .data sections.
    data_rows = [report] + [row for row in report.get("categories", [])
                            if int(row.get("measures", {}).get("total_data", 0))] + [
        row for row in report["units"] if row.get("metadata", {}).get(
            "progress_categories", [None])[0] in ("overlay_data", "main_data", "level_script")]
    for row in data_rows:
        values = row["measures"]
        if int(values.get("total_data", 0)) and "matched_data" not in values:
            values["matched_data"] = "0"
            values["matched_data_percent"] = 0.0
    report_path.write_bytes((json.dumps(report, indent=2) + "\n").encode())
    result = summary(config, report, raw, overlay_binaries["BIN/INIT.OVL"], linked)
    PROGRESS.mkdir(parents=True, exist_ok=True)
    (PROGRESS / "build.json").write_bytes(
        (json.dumps(result, indent=2) + "\n").encode("utf-8"))
    subprocess.run([sys.executable, str(ROOT / "tools/bytematch.py"),
                    "--stage-report", str(report_path), "--target-exe", str(target)],
                   check=True)
    print(f"Staged {result['matched_bytes']} / {result['code_bytes']} code bytes"
          f" across {result['matched_functions']} exact function placements;"
          f" {result['overlay_data_bytes']} scoped overlay data bytes;"
          f" {result['data_matched_bytes']} / {result['data_bytes']} main data + level script bytes")


def verify(config):
    if prepare(config) is None:
        raise ValueError("No staged report")
    report = json.loads((PROGRESS / "report.json").read_text())
    result = summary(config, report)
    if result != json.loads((PROGRESS / "build.json").read_text()):
        raise ValueError("Committed build summary differs from rebuilt report")
    print(f"Verified ByteMatch report: {result['matched_bytes']} exact code bytes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--target-exe", type=Path)
    parser.add_argument("--verify", action="store_true")
    args = parser.parse_args()
    config = json.loads(CONFIG_PATH.read_text())
    if args.target_exe:
        generate(config, args.target_exe)
    elif args.verify:
        verify(config)
    else:
        parser.error("Provide --target-exe to generate or --verify for CI")


if __name__ == "__main__":
    main()
