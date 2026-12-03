"""Generate / verify per-build ByteMatch reports for the SF3 regional retail builds.

  --generate --analysis-root D:/.../analysis [--version V]   local, needs the EXEs and
      compiled ELFs under local/build/regional (from match_regional.py)
  --verify [--version V]                                    CI, ROM-free

Each version reports one category, main_code: the whole main-executable code
range of that build (see regional/versions.json). Unrecovered code stays in the
denominator as target-only units; only routines in regional/functions/<V>.json
(rebuilt from tracked C by match_regional.py) count as matched.
"""
import argparse
import hashlib
import json
import os
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from bootstrap_matching import bootstrap  # noqa: E402
from elf32 import function_bytes, write_text_elf  # noqa: E402

REGIONAL = ROOT / "regional"
VERSIONS = REGIONAL / "versions.json"
PROGRESS = REGIONAL / "progress"
BUILD = ROOT / "local/build/regional"
CATEGORIES = [{"id": "main_code", "name": "Main executable code"}]
UNRECOVERED = "src/unrecovered/README.md"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def digest(version):
    """Binds a report to the regional inputs that define it (not to unrelated US work)."""
    h = hashlib.sha256()
    paths = [VERSIONS, REGIONAL / "functions" / f"{version}.json",
             REGIONAL / "tools/match_regional.py", REGIONAL / "tools/report_regional.py"]
    if (REGIONAL / "sources.json").exists():
        paths.append(REGIONAL / "sources.json")
    for path in paths:
        h.update(path.relative_to(ROOT).as_posix().encode() + b"\0"
                 + bytes.fromhex(sha(path.read_bytes().replace(b"\r\n", b"\n"))))
    return h.hexdigest()


def select(selected):
    config = json.loads(VERSIONS.read_text())
    return [v for v in config["versions"] if not selected or v["version"] in selected]


def ledger_for(version):
    return json.loads((REGIONAL / "functions" / f"{version['version']}.json").read_text())


def summary(version, report, ledger):
    start = int(version["code_start"], 16)
    end = int(version["code_end_exclusive"], 16)
    matched = {f"core/{row['name']}": row for row in ledger["functions"]}
    m = report["measures"]
    if (int(m["total_code"]) != end - start
            or int(m.get("matched_code", 0)) != ledger["verified_bytes"]
            or m.get("matched_functions", 0) != ledger["verified_functions"]
            or int(m.get("total_data", 0)) != 0):
        raise ValueError(f"{version['version']}: report totals differ from the regional ledger/scope")
    seen, unknown = set(), 0
    for unit in report["units"]:
        name, meta = unit["name"], unit.get("metadata", {})
        if meta.get("progress_categories") != ["main_code"]:
            raise ValueError(f"Bad category: {name}")
        if name in matched:
            row = matched[name]
            if (name in seen or int(unit["measures"]["total_code"]) != row["size"]
                    or int(unit["measures"].get("matched_code", 0)) != row["size"]
                    or meta.get("source_path") != row["source_path"]
                    or [f["name"] for f in unit["functions"]] != [row["name"]]):
                raise ValueError(f"Invalid matched unit: {name}")
            seen.add(name)
        elif name.startswith("core/unrecovered_"):
            if (meta.get("source_path") != UNRECOVERED
                    or unit["measures"].get("matched_code") not in (None, "0")):
                raise ValueError(f"Invalid target-only unit: {name}")
            unknown += int(unit["measures"]["total_code"])
        else:
            raise ValueError(f"Unexpected unit: {name}")
    if seen != set(matched) or unknown + ledger["verified_bytes"] != end - start:
        raise ValueError(f"{version['version']}: units do not cover the code scope exactly")
    if [c.get("id") for c in report.get("categories", [])] != ["main_code"]:
        raise ValueError("Unexpected categories")

    def metadata_only(value):
        if isinstance(value, dict):
            for key, child in value.items():
                if key.lower() in {"instructions", "raw_bytes", "binary", "source_code", "base64"}:
                    raise ValueError("Report must contain metadata only")
                metadata_only(child)
        elif isinstance(value, list):
            for child in value:
                metadata_only(child)
    metadata_only(report)
    return {"version": version["version"], "main_code_bytes": end - start,
            "main_matched_bytes": ledger["verified_bytes"],
            "matched_functions": ledger["verified_functions"],
            "provisional_functions": m["total_functions"], "unit_count": len(report["units"])}


def generate(version, analysis):
    ledger = ledger_for(version)
    raw = (analysis / version["build"] / "extracted" / version["executable"]).read_bytes()
    if sha(raw) != version["executable_sha256"]:
        raise ValueError("Executable hash mismatch")
    load = struct.unpack_from("<I", raw, 0x18)[0]
    start, end = int(version["code_start"], 16), int(version["code_end_exclusive"], 16)
    code = raw[2048 + start - load:2048 + end - load]
    if sha(code) != version["code_sha256"]:
        raise ValueError("Code range hash mismatch")
    built = {row["name"]: row for row in json.loads(
        (BUILD / version["version"] / "build.json").read_text())}
    calls = set()
    for off in range(0, len(code), 4):
        w = struct.unpack_from("<I", code, off)[0]
        if w >> 26 == 3:
            t = ((start + off + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if start <= t < end:
                calls.add(t)
    out = BUILD / "objdiff" / version["version"]
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    units, cursor = [], start

    def gap(stop):
        nonlocal cursor
        if stop == cursor:
            return
        bounds = sorted({cursor, *(a for a in calls if cursor < a < stop)})
        entries = [(f"sub_{a:08X}", a - cursor,
                    (bounds[i + 1] if i + 1 < len(bounds) else stop) - a)
                   for i, a in enumerate(bounds)]
        name = f"unrecovered_{cursor:08X}"
        write_text_elf(out / f"target_{name}.elf", code[cursor - start:stop - start], cursor,
                       functions=entries)
        units.append({"name": f"core/{name}", "target_path": f"target_{name}.elf",
                      "metadata": {"source_path": UNRECOVERED, "progress_categories": ["main_code"],
                                   "complete": False}})
        cursor = stop

    for row in ledger["functions"]:
        address = int(row["address"], 16)
        gap(address)
        target = code[address - start:address - start + row["size"]]
        compiled = function_bytes(ROOT / built[row["name"]]["elf"], row["name"])
        if compiled != target or sha(target) != row["target_sha256"]:
            raise ValueError(f"Regional mismatch: {row['name']}")
        write_text_elf(out / f"target_{row['name']}.elf", target, address, function=row["name"])
        write_text_elf(out / f"base_{row['name']}.elf", compiled, address, function=row["name"])
        units.append({"name": f"core/{row['name']}", "target_path": f"target_{row['name']}.elf",
                      "base_path": f"base_{row['name']}.elf",
                      "metadata": {"source_path": row["source_path"],
                                   "progress_categories": ["main_code"], "complete": False}})
        cursor = address + row["size"]
    gap(end)
    (out / "objdiff.json").write_text(json.dumps({"build_target": False, "build_base": False,
                                                  "progress_categories": CATEGORIES,
                                                  "units": units}, indent=2) + "\n")
    objdiff = bootstrap()
    report_path = out / "report.json"
    subprocess.run([str(objdiff), "report", "generate", "-p", str(out), "-o", str(report_path),
                    "-f", "json-pretty"], check=True)
    report_raw = report_path.read_bytes().replace(b"\r\n", b"\n")
    result = summary(version, json.loads(report_raw), ledger)
    folder = PROGRESS / version["version"]
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "report.json").write_bytes(report_raw)
    (folder / "build.json").write_bytes((json.dumps(result, indent=2) + "\n").encode())
    provenance = {"report_sha256": sha(report_raw),
                  "regional_digest": digest(version["version"]),
                  "executable_sha256": version["executable_sha256"],
                  "code_start": version["code_start"],
                  "code_end_exclusive": version["code_end_exclusive"],
                  "code_sha256": version["code_sha256"]}
    (folder / "provenance.json").write_bytes((json.dumps(provenance, indent=2) + "\n").encode())
    print(f"{version['version']}: staged {result['main_matched_bytes']} / {result['main_code_bytes']}"
          f" bytes, {result['matched_functions']} functions", flush=True)


def verify(version):
    folder = PROGRESS / version["version"]
    raw = (folder / "report.json").read_bytes().replace(b"\r\n", b"\n")
    provenance = json.loads((folder / "provenance.json").read_text())
    if provenance != {"report_sha256": sha(raw), "regional_digest": digest(version["version"]),
                      "executable_sha256": version["executable_sha256"],
                      "code_start": version["code_start"],
                      "code_end_exclusive": version["code_end_exclusive"],
                      "code_sha256": version["code_sha256"]}:
        raise ValueError(f"{version['version']}: regional report provenance is stale")
    ledger = ledger_for(version)
    result = summary(version, json.loads(raw), ledger)
    if result != json.loads((folder / "build.json").read_text()):
        raise ValueError(f"{version['version']}: build summary differs")
    # The code must have been rebuilt from source by match_regional.py --verify in this run.
    built = json.loads((BUILD / version["version"] / "build.json").read_text())
    if sorted((r["name"], r["compiled_sha256"]) for r in built) != sorted(
            (r["name"], r["target_sha256"]) for r in ledger["functions"]):
        raise ValueError(f"{version['version']}: rebuilt code differs from the ledger")
    output = ROOT / "local/build/bytematch" / version["version"]
    output.mkdir(parents=True, exist_ok=True)
    (output / "report.json").write_bytes(raw)
    print(f"{version['version']}: verified report, {result['main_matched_bytes']} /"
          f" {result['main_code_bytes']} exact bytes", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--generate", action="store_true")
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--analysis-root", type=Path)
    parser.add_argument("--version", action="append")
    args = parser.parse_args()
    if args.generate == args.verify:
        parser.error("choose exactly one of --generate or --verify")
    for version in select(args.version):
        if args.generate:
            generate(version, args.analysis_root)
        else:
            verify(version)
    if args.verify and os.environ.get("GITHUB_OUTPUT"):
        with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as stream:
            stream.write("ready=true\n")


if __name__ == "__main__":
    main()
