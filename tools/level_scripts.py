"""Level script (.SS) files of the SF3 retail FOG containers.

Each FOG/<LEVEL>.FOG holds <LEVEL>.SS in record 14. The .SS file is script
bytecode interpreted by MAIN (ssBlockExecute, see docs/LEVEL_SCRIPTS.md).
This module extracts the files from a local disc image into the ignored
local/level_scripts folder, verifies them against config/level_script_scope.json
and partitions them into ByteMatch data units (category level_script).
No game bytes are stored in the repository.

Usage: python tools/level_scripts.py IMAGE.bin   (extract + verify)
"""

import argparse
import hashlib
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCOPE = ROOT / "config/level_script_scope.json"
LOCAL = ROOT / "local/level_scripts"


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def scope():
    data = json.loads(SCOPE.read_text(encoding="utf-8"))
    if data["schema_version"] != 1 or len(data["scripts"]) != 19:
        raise ValueError("Unexpected level script scope")
    return data


SOURCES = ROOT / "src/scripts"


def script_source(name):
    """Disassembled source of a .SS file (src/scripts/<LEVEL>.ss), if tracked."""
    return SOURCES / (Path(name).stem + ".ss")


def script_units():
    units = []
    for row in scope()["scripts"]:
        source = script_source(row["name"])
        recovered = source.exists()
        units.append({"name": f"level_script/{row['name']}", "file": row["name"],
                      "offset": 0, "size": row["size"], "kind": "data",
                      "categories": ["level_script"], "recovered": recovered,
                      "source_path": (source.relative_to(ROOT).as_posix() if recovered
                                      else "src/unrecovered/README.md"),
                      "symbol": "Script_" + row["name"].replace(".", "_"),
                      "target_sha256": row["sha256"]})
    return units


def parse(data):
    """Return (record count, record offsets, meaningful size) of a .SS file."""
    count = struct.unpack_from("<I", data)[0]
    offsets = struct.unpack_from(f"<{count}I", data, 4)
    if count < 1 or offsets[0] != 4 + 4 * count or list(offsets) != sorted(offsets):
        raise ValueError("Unexpected .SS header")
    last = offsets[-1]
    size = last + struct.unpack_from("<I", data, last + 32)[0] + 4
    return count, offsets, size


def load_local():
    files = {}
    for row in scope()["scripts"]:
        raw = (LOCAL / row["name"]).read_bytes()
        if sha256(raw[:row["size"]]) != row["sha256"] or len(raw) < row["size"]:
            raise ValueError(f"Level script fingerprint changed: {row['name']}")
        files[row["name"]] = raw
    return files


def extract(image, write_scope=False):
    import sys
    sys.path.insert(0, str(ROOT / "tools"))
    from inspect_psx_disc import Disc
    disc = Disc(Path(image))
    rows = []
    LOCAL.mkdir(parents=True, exist_ok=True)
    for entry in sorted(disc.inventory(), key=lambda r: r["path"]):
        if not entry["path"].startswith("FOG/"):
            continue
        fog = disc.read(entry["lba"], entry["size"])
        if struct.unpack_from("<I", fog)[0] != 0x80000001:
            continue
        raw = fog[16 + 14 * 28:16 + 15 * 28]
        name = raw[:20].split(b"\0", 1)[0].decode("ascii")
        start, count = struct.unpack_from("<II", raw, 20)
        data = fog[start * 2048:(start + count) * 2048]
        records, _, size = parse(data)
        if not name.endswith(".SS") or any(b != 0xCD for b in data[size:]):
            raise ValueError(f"Unexpected .SS layout in {entry['path']}")
        (LOCAL / name).write_bytes(data)
        rows.append({"name": name, "fog": entry["path"], "fog_record": 14,
                     "start_sector": start, "sector_count": count,
                     "records": records, "size": size, "sha256": sha256(data[:size])})
    if write_scope:
        SCOPE.write_bytes((json.dumps({
            "schema_version": 1,
            "target": "SF3 USA retail FOG level script files (record 14 of each FOG)",
            "scope": "Script bytecode from offset 0 to the end of the last script record; the 0xCD sector fill after it is excluded.",
            "scripts": rows}, indent=2) + "\n").encode())
    else:
        expected = {row["name"]: row for row in scope()["scripts"]}
        for row in rows:
            if expected.get(row["name"]) != row:
                raise ValueError(f"Level script differs from scope: {row['name']}")
    print(f"Extracted {len(rows)} level scripts, {sum(r['size'] for r in rows)} bytes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image")
    parser.add_argument("--write-scope", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    extract(args.image, args.write_scope)


if __name__ == "__main__":
    main()
