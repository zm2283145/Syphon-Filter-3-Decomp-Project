"""Stage a verified objdiff report for ByteMatch when a PS1 matching build exists.

The initial SF3 repository has no matching build or report. In that state CI
completes successfully without an artifact. Prototype code similarities never
count toward this tracker.
"""

import argparse
import hashlib
import json
import os
import shutil
import struct
from pathlib import Path, PurePosixPath

from data_progress import (MAIN_CODE_EXCLUSIONS, main_code_exclusions, main_code_total,
                           main_unit_keys)
from data_progress import (MAIN_DATA_SCOPE, SDK_RANGES, extra_data_units,
                           main_code_categories, sdk_code_total, verify_main_data)
from level_scripts import SCOPE as LEVEL_SCRIPT_SCOPE
from overlay_progress import (CODE_SCOPE, DATA_SCOPE, category_definitions,
                              category_totals, expected_overlay_units,
                              overlay_categories, verify_overlay_inputs)


ROOT = Path(__file__).resolve().parents[1]
CONFIG_PATH = ROOT / "config/bytematch.json"


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def source_digest():
    digest = hashlib.sha256()
    paths = []
    for folder in ("src", "include", "config", "tools"):
        directory = ROOT / folder
        if directory.exists():
            paths.extend(
                path for path in directory.rglob("*")
                if path.is_file()
                and "progress" not in path.relative_to(ROOT).parts
                and "__pycache__" not in path.parts
                and path.suffix != ".pyc"
            )
    for path in sorted(paths):
        relative = path.relative_to(ROOT).as_posix()
        data = path.read_bytes().replace(b"\r\n", b"\n")
        digest.update(relative.encode() + b"\0" + bytes.fromhex(sha256(data)))
    return digest.hexdigest()


def scope(config):
    start, end, expected_hash = (
        config.get("code_start"), config.get("code_end_exclusive"),
        config.get("code_sha256")
    )
    if not (start and end and expected_hash):
        raise ValueError("Retail main-code range and hash are not established yet")
    start, end = int(start, 16), int(end, 16)
    if start < 0x80010000 or end <= start or (start | end) & 3:
        raise ValueError("Invalid four-byte-aligned code range")
    return start, end, expected_hash


def verify_sdk_alignment(raw, load, code_end, ranges):
    from match_overlay_sdk import direct_control

    gaps = set()
    for row in ranges:
        if "sdk_alignment" not in row:
            continue
        start, end = int(row["start"], 16), int(row["end"], 16)
        offset = start - load
        if (offset < 8 or raw[offset-8:offset-4] != struct.pack("<I", 0x03E00008)
                or raw[offset:offset + end - start] != bytes(end - start)):
            raise ValueError(f"Invalid SDK return or fill at {start:#x}")
        gaps.update(range(start, end))
    if not gaps:
        return
    excluded = iter(sorted((int(r["start"], 16), int(r["end"], 16)) for r in ranges))
    low, high = next(excluded)
    for offset in range(0, len(raw) - 3, 4):
        pc = load + offset
        word, = struct.unpack_from("<I", raw, offset)
        if word in gaps:
            raise ValueError(f"Pointer into SDK alignment at {pc:#x}")
        while pc >= high:
            low, high = next(excluded, (code_end, 0x100000000))
        if pc >= code_end or low <= pc < high:
            continue
        _, target = direct_control(word, pc, lambda addr, w: ((addr + 4) & 0xF0000000)
                                   | ((w & 0x03FFFFFF) << 2))
        if target in gaps:
            raise ValueError(f"Control enters SDK alignment at {pc:#x}")


def verify_target(path, config):
    raw = path.read_bytes()
    if not raw.startswith(b"PS-X EXE") or sha256(raw) != config["target_executable_sha256"]:
        raise ValueError("Target is not the configured NTSC-U retail executable")
    load, payload_size = struct.unpack_from("<II", raw, 0x18)
    start, end, expected_hash = scope(config)
    if start < load or end > load + payload_size or len(raw) < 2048 + payload_size:
        raise ValueError("Configured code range lies outside the PS-X payload")
    code = raw[2048 + start - load:2048 + end - load]
    if sha256(code) != expected_hash:
        raise ValueError("Configured main-code hash does not match retail target")
    for low, high, digest in main_code_exclusions():
        if sha256(raw[2048 + low - load:2048 + high - load]) != digest:
            raise ValueError(f"Main-code exclusion fingerprint changed at 0x{low:08X}")
    verify_sdk_alignment(raw[2048:], load, end, json.loads(MAIN_CODE_EXCLUSIONS.read_text())["ranges"])
    verify_main_data(raw)
    return main_code_total(start, end)


def validate_report(report, expected_total):
    if not isinstance(report, dict) or not isinstance(report.get("version"), int):
        raise ValueError("Expected a versioned objdiff JSON report")
    measures = report.get("measures", {})
    total = int(measures.get("total_code", -1))
    matched = int(measures.get("matched_code", -1))
    overlay = expected_overlay_units()
    overlay_code = sum(unit["size"] for unit in overlay if unit["kind"] == "code")
    overlay_data = sum(unit["size"] for unit in overlay if unit["kind"] == "data")
    overlay_matched = sum(unit["size"] for unit in overlay
                          if unit["recovered"] and unit["kind"] == "code")
    overlay_data_matched = sum(unit["size"] for unit in overlay
                               if unit["recovered"] and unit["kind"] == "data")
    main_data = extra_data_units()
    function_address = {key: address for (_, address), key in main_unit_keys().items()}
    main_data_by_name = {unit["name"]: unit for unit in main_data}
    main_data_total = sum(unit["size"] for unit in main_data)
    main_data_matched = sum(unit["size"] for unit in main_data if unit["recovered"])
    if (total != expected_total + overlay_code or not 0 <= matched <= total
            or int(measures.get("total_data", 0)) != overlay_data + main_data_total
            or int(measures.get("matched_data", 0)) != main_data_matched + overlay_data_matched):
        raise ValueError("Objdiff code totals do not match the configured retail scope")
    units = report.get("units")
    if not isinstance(units, list) or not units:
        raise ValueError("Objdiff report has no units")
    by_name = {unit["name"]: unit for unit in units}
    if len(by_name) != len(units):
        raise ValueError("Duplicate objdiff unit names")
    for unit in units:
        if not isinstance(unit, dict) or not unit.get("name"):
            raise ValueError("Every objdiff unit needs a name")
        source = unit.get("metadata", {}).get("source_path")
        if not isinstance(source, str) or not source:
            raise ValueError("Every unit needs metadata.source_path")
        relative = PurePosixPath(source.replace("\\", "/"))
        candidate = ROOT.joinpath(*relative.parts)
        if (relative.is_absolute() or ".." in relative.parts
                or not candidate.resolve().is_relative_to(ROOT.resolve())
                or not candidate.exists()):
            raise ValueError("Unit source_path must exist inside this repository")
        if unit["name"].startswith("core/unrecovered_"):
            categories_for_unit = main_code_categories(int(unit["name"].rsplit("_", 1)[1], 16))
        elif unit["name"].startswith("core/"):
            categories_for_unit = main_code_categories(function_address[unit["name"][5:]])
        elif unit["name"] in main_data_by_name:
            categories_for_unit = main_data_by_name[unit["name"]]["categories"]
        elif unit["name"] in {item["name"] for item in overlay}:
            categories_for_unit = overlay_categories(next(
                item for item in overlay if item["name"] == unit["name"]))
        else:
            raise ValueError(f"Unexpected report unit: {unit['name']}")
        if unit["metadata"].get("progress_categories") != categories_for_unit:
            raise ValueError(f"Incorrect report category: {unit['name']}")
    for item in main_data:
        unit = by_name.get(item["name"])
        if (unit is None
                or int(unit.get("measures", {}).get("total_data", -1)) != item["size"]
                or int(unit["measures"].get("matched_data", 0)) !=
                (item["size"] if item["recovered"] else 0)):
            raise ValueError(f"Missing or incorrect main data unit: {item['name']}")
    for item in overlay:
        unit = by_name.get(item["name"])
        if unit is None:
            raise ValueError(f"Missing overlay unit: {item['name']}")
        key = "total_code" if item["kind"] == "code" else "total_data"
        matched_key = "matched_code" if item["kind"] == "code" else "matched_data"
        if (int(unit.get("measures", {}).get(key, -1)) != item["size"]
                or int(unit["measures"].get(matched_key, 0)) !=
                (item["size"] if item["recovered"] else 0)):
            raise ValueError(f"Incorrect overlay unit measures: {item['name']}")
    categories = report.get("categories", [])
    if [category.get("id") for category in categories] != [
            category["id"] for category in category_definitions()]:
        raise ValueError("Missing ByteMatch categories")
    sdk_matched = sum(int(unit.get("measures", {}).get("matched_code", 0)) for unit in units
                      if "sdk_library" in unit["metadata"]["progress_categories"]
                      and "main_code" in unit["metadata"]["progress_categories"])
    targets = category_totals(overlay, expected_total, matched - overlay_matched, main_data,
                              (sdk_code_total(), sdk_matched))
    for category in categories:
        expected_code, expected_match, expected_data, expected_data_match = \
            targets[category["id"]]
        values = category.get("measures", {})
        if (int(values.get("total_code", 0)) != expected_code
                or int(values.get("matched_code", 0)) != expected_match
                or int(values.get("total_data", 0)) != expected_data
                or int(values.get("matched_data", 0)) != expected_data_match):
            raise ValueError(f"Incorrect ByteMatch category: {category['id']}")

    def metadata_only(value):
        if isinstance(value, dict):
            for key, child in value.items():
                if key.lower() in {"instructions", "raw_bytes", "binary", "source_code", "base64"}:
                    raise ValueError("Report must contain metadata, not game code or binaries")
                metadata_only(child)
        elif isinstance(value, list):
            for child in value:
                metadata_only(child)

    metadata_only(report)


def native_report(report):
    """Keep every native unit, including unlinked ones, after full report validation."""
    from level_scripts import script_units

    scripts = {row["name"]: row["size"] for row in script_units()}
    units = []
    for unit in report["units"]:
        tags = unit["metadata"]["progress_categories"]
        if "level_script" not in tags:
            units.append(unit)
            continue
        if (tags != ["level_script"] or unit["metadata"].get("complete")
                or int(unit["measures"].get("total_code", 0))
                or scripts.pop(unit["name"], None) != int(unit["measures"]["total_data"])):
            raise ValueError(f"Invalid interpreted unit: {unit['name']}")
    if scripts:
        raise ValueError("Incomplete script inventory")

    def data_bytes(field):
        return sum(int(u["measures"].get(field, 0)) for u in units)

    measures = dict(report["measures"])
    total = data_bytes("total_data")
    matched = data_bytes("matched_data")
    linked = sum(int(u["measures"].get("total_data", 0))
                 for u in units if u["metadata"].get("complete"))
    if (not total or linked != int(measures["complete_data"])
            or data_bytes("total_code") != int(measures["total_code"])
            or sum(bool(u["metadata"].get("complete")) for u in units) != measures["complete_units"]):
        raise ValueError("Native report would change link credit or code scope")
    measures.update(total_units=len(units), total_data=str(total), matched_data=str(matched),
                    matched_data_percent=100 * matched / total, complete_data_percent=100 * linked / total)
    categories = [c for c in report["categories"] if c["id"] != "level_script"]
    return dict(report, measures=measures, units=units, categories=categories)


def prepare(config):
    version = config["version"]
    folder = ROOT / config["report_directory"] / version
    report_path = folder / "report.json"
    if not report_path.exists():
        return None
    if not config["matching_build_ready"]:
        raise ValueError("A report exists but the matching build is marked unready")
    start, end, expected_code_hash = scope(config)
    raw = report_path.read_bytes()
    provenance = json.loads((folder / "provenance.json").read_text())
    if provenance != {
        "report_sha256": sha256(raw),
        "source_digest": source_digest(),
        "target_executable_sha256": config["target_executable_sha256"],
        "code_start": f"0x{start:08X}",
        "code_end_exclusive": f"0x{end:08X}",
        "code_sha256": expected_code_hash,
        "overlay_code_scope_sha256": sha256(CODE_SCOPE.read_bytes()),
        "overlay_data_scope_sha256": sha256(DATA_SCOPE.read_bytes()),
        "main_data_scope_sha256": sha256(MAIN_DATA_SCOPE.read_bytes()),
        "sdk_ranges_sha256": sha256(SDK_RANGES.read_bytes()),
        "level_script_scope_sha256": sha256(LEVEL_SCRIPT_SCOPE.read_bytes()),
        "main_code_exclusions_sha256": sha256(MAIN_CODE_EXCLUSIONS.read_bytes()),
    }:
        raise ValueError("Staged report provenance is stale or incomplete")
    validate_report(json.loads(raw), main_code_total(start, end))
    output = ROOT / "local/build/bytematch" / version
    output.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(report_path, output / "report.json")
    return output


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ci", action="store_true")
    parser.add_argument("--stage-report", type=Path)
    parser.add_argument("--target-exe", type=Path)
    args = parser.parse_args()
    config = json.loads(CONFIG_PATH.read_text())
    if args.stage_report:
        if not args.target_exe:
            parser.error("--stage-report requires --target-exe")
        if not config["matching_build_ready"]:
            raise ValueError("First establish the retail code scope and matching build")
        expected_total = verify_target(args.target_exe, config)
        import match_sdk
        import sdk_tags
        sdk_tags.verify(args.target_exe.read_bytes(), match_sdk.load_manifest()["functions"])
        verify_overlay_inputs(args.target_exe)
        raw = args.stage_report.read_bytes()
        validate_report(json.loads(raw), expected_total)
        start, end, expected_code_hash = scope(config)
        folder = ROOT / config["report_directory"] / config["version"]
        folder.mkdir(parents=True, exist_ok=True)
        (folder / "report.json").write_bytes(raw)
        provenance = {
            "report_sha256": sha256(raw),
            "source_digest": source_digest(),
            "target_executable_sha256": config["target_executable_sha256"],
            "code_start": f"0x{start:08X}",
            "code_end_exclusive": f"0x{end:08X}",
            "code_sha256": expected_code_hash,
            "overlay_code_scope_sha256": sha256(CODE_SCOPE.read_bytes()),
            "overlay_data_scope_sha256": sha256(DATA_SCOPE.read_bytes()),
            "main_data_scope_sha256": sha256(MAIN_DATA_SCOPE.read_bytes()),
            "sdk_ranges_sha256": sha256(SDK_RANGES.read_bytes()),
            "level_script_scope_sha256": sha256(LEVEL_SCRIPT_SCOPE.read_bytes()),
            "main_code_exclusions_sha256": sha256(MAIN_CODE_EXCLUSIONS.read_bytes()),
        }
        (folder / "provenance.json").write_bytes(
            (json.dumps(provenance, indent=2) + "\n").encode("utf-8"))
    output = prepare(config)
    ready = output is not None
    message = (f"ByteMatch artifact ready: {output}" if ready else
               "ByteMatch is registered; awaiting a genuine retail objdiff report.")
    print(message)
    if args.ci:
        if ready:
            from module_view import module_report

            # Keep the complete retail report intact for the second artifact.
            native = native_report(json.loads((output / "report.json").read_bytes()))
            for view, report in (("native", native), ("modules", module_report(native))):
                folder = output / view
                folder.mkdir(exist_ok=True)
                (folder / "report.json").write_text(
                    json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        if os.environ.get("GITHUB_OUTPUT"):
            with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as stream:
                stream.write(f"ready={str(ready).lower()}\n")
        if os.environ.get("GITHUB_STEP_SUMMARY"):
            with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as stream:
                stream.write(message + "\n")


if __name__ == "__main__":
    main()
