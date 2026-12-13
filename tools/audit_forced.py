"""Audit and total the forced-match rows (owner decision 2026-12-13).

A routine that reproduces retail only with a compiler-steering construct (extra register
binding, empty asm barrier, shaping local, volatile, alias, offset arithmetic, dummy
argument) may be credited as a last resort. Its manifest row must carry
"forced_match": [one description per construct] and its source must carry a
"FORCED:" comment. This tool checks both and prints the forced totals that are
reported separately from clean C. It does not change any credit.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def manifests():
    yield ROOT / "config/shared_functions.json", "MAIN"
    for path in sorted((ROOT / "config").glob("overlay_*.json")):
        yield path, "OVERLAY"


def rows(data):
    if isinstance(data, dict):
        for value in data.values():
            if isinstance(value, list):
                for item in value:
                    if isinstance(item, dict) and "name" in item:
                        yield item


def audit():
    errors, totals, seen = [], {"MAIN": [0, 0], "OVERLAY": [0, 0]}, set()
    for path, scope in manifests():
        for row in rows(json.loads(path.read_text(encoding="utf-8"))):
            if "forced_match" not in row:
                continue
            where = f"{path.name}:{row['name']}"
            forced = row["forced_match"]
            if not (isinstance(forced, list) and forced and all(isinstance(x, str) and x for x in forced)):
                errors.append(f"{where}: forced_match must be a non-empty list of strings")
            source = row.get("source_path") or row.get("source")
            if not source or "FORCED" not in (ROOT / source).read_text(encoding="utf-8", errors="replace"):
                errors.append(f"{where}: source lacks a FORCED comment")
            key = (row["name"], row.get("address") or row.get("file_offset"), row.get("file"))
            if key in seen:
                continue
            seen.add(key)
            totals[scope][0] += 1
            totals[scope][1] += int(row.get("size", 0))
    return errors, totals


def main():
    errors, totals = audit()
    for message in errors:
        print(f"ERROR {message}")
    for scope, (count, size) in totals.items():
        print(f"forced {scope} C: {count} routines, {size} bytes")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
