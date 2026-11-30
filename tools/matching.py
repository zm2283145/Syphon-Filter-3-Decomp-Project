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

from bootstrap_matching import ROOT, bootstrap
from bytematch import CONFIG_PATH, prepare, scope, sha256, verify_target
from elf32 import function_bytes, write_text_elf
from match_shared import BUILD, MANIFEST

PROGRESS = ROOT / "config/progress/SCUS_946.40_MAIN"
OUTPUT = ROOT / "local/build/objdiff"


def core_matches(config):
    start, end, _ = scope(config)
    manifest = json.loads(MANIFEST.read_text())
    matches = sorted(
        (item for item in manifest["functions"]
         if start <= int(item["address"], 16) < end),
        key=lambda item: int(item["address"], 16),
    )
    previous = start
    for item in matches:
        address = int(item["address"], 16)
        if address < previous or address + item["size"] > end:
            raise ValueError("Overlapping or out-of-scope recovered function")
        previous = address + item["size"]
    return matches


def summary(config, report):
    start, end, _ = scope(config)
    matches = core_matches(config)
    expected = {f"core/{item['name']}": item for item in matches}
    build = json.loads((BUILD / "build.json").read_text())
    compiled = {item["name"]: item for item in build["functions"]}
    for item in matches:
        result = compiled[item["name"]]
        if (not result["exact"] or result["bytes"] != item["size"]
                or result["compiled_sha256"] != item["target_sha256"]):
            raise ValueError(f"Invalid compiled match: {item['name']}")
    matched_bytes = sum(item["size"] for item in matches)
    measures = report["measures"]
    if (int(measures["total_code"]) != end - start
            or int(measures["matched_code"]) != matched_bytes
            or measures["matched_functions"] != len(matches)):
        raise ValueError("Objdiff totals differ from the rebuilt main-code matches")
    observed = set()
    unknown_bytes = 0
    for unit in report["units"]:
        name = unit["name"]
        if name in expected:
            item = expected[name]
            if (name in observed or int(unit["measures"]["total_code"]) != item["size"]
                    or int(unit["measures"]["matched_code"]) != item["size"]
                    or unit["metadata"]["source_path"] != item["source_path"]
                    or len(unit["functions"]) != 1
                    or unit["functions"][0]["name"] != item["name"]):
                raise ValueError(f"Invalid recovered objdiff unit: {name}")
            observed.add(name)
        elif name.startswith("core/unrecovered_"):
            if unit["metadata"]["source_path"] != "src/unrecovered/README.md":
                raise ValueError(f"Invalid target-only unit: {name}")
            unknown_bytes += int(unit["measures"]["total_code"])
            if unit["measures"].get("matched_code") not in (None, "0"):
                raise ValueError(f"Unrecovered code counted as matched: {name}")
        else:
            raise ValueError(f"Unexpected report unit: {name}")
    if observed != set(expected) or unknown_bytes + matched_bytes != end - start:
        raise ValueError("Objdiff units do not cover the complete main-code range")
    return {"version": config["version"], "code_bytes": end - start,
            "matched_bytes": matched_bytes, "matched_functions": len(matches),
            "provisional_functions": measures["total_functions"],
            "unit_count": len(report["units"])}


def generate(config, target):
    verify_target(target, config)
    start, end, _ = scope(config)
    raw = target.read_bytes()
    load = struct.unpack_from("<I", raw, 0x18)[0]
    code = raw[2048 + start - load:2048 + end - load]
    matches = core_matches(config)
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

    def gap(stop):
        nonlocal cursor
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
                                   "complete": False}})
        cursor = stop

    for item in matches:
        address = int(item["address"], 16)
        gap(address)
        size = item["size"]
        target_bytes = code[address - start:address + size - start]
        compiled = function_bytes(BUILD / Path(item["source_path"]).stem / "module.elf",
                                  item["name"])
        if (sha256(target_bytes) != item["target_sha256"]
                or compiled != target_bytes):
            raise ValueError(f"Retail mismatch: {item['name']}")
        target_name = f"target_{item['name']}.elf"
        base_name = f"base_{item['name']}.elf"
        write_text_elf(OUTPUT / target_name, target_bytes, address, function=item["name"])
        write_text_elf(OUTPUT / base_name, compiled, address, function=item["name"])
        units.append({"name": f"core/{item['name']}", "target_path": target_name,
                      "base_path": base_name,
                      "metadata": {"source_path": item["source_path"],
                                   "complete": False}})
        cursor = address + size
    gap(end)
    (OUTPUT / "objdiff.json").write_text(
        json.dumps({"build_target": False, "build_base": False, "units": units}, indent=2) + "\n"
    )
    objdiff = bootstrap()
    report_path = OUTPUT / "report.json"
    subprocess.run([str(objdiff), "report", "generate", "-p", str(OUTPUT),
                    "-o", str(report_path), "-f", "json-pretty"], check=True)
    report = json.loads(report_path.read_text())
    result = summary(config, report)
    PROGRESS.mkdir(parents=True, exist_ok=True)
    (PROGRESS / "build.json").write_text(json.dumps(result, indent=2) + "\n")
    subprocess.run([sys.executable, str(ROOT / "tools/bytematch.py"),
                    "--stage-report", str(report_path), "--target-exe", str(target)],
                   check=True)
    print(f"Staged {result['matched_bytes']} / {result['code_bytes']} main-code bytes"
          f" across {result['matched_functions']} exact C functions")


def verify(config):
    if prepare(config) is None:
        raise ValueError("No staged report")
    report = json.loads((PROGRESS / "report.json").read_text())
    result = summary(config, report)
    if result != json.loads((PROGRESS / "build.json").read_text()):
        raise ValueError("Committed build summary differs from rebuilt report")
    print(f"Verified ByteMatch report: {result['matched_bytes']} exact main-code bytes")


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
