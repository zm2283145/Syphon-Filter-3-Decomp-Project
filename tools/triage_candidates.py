"""Rank uncredited relocation-shaped landmarks, never certify C matches."""

import argparse
import hashlib
import json
import struct
from pathlib import Path

from compare_mapped_code import read_exe, read_map

POLICY_VERSION = 1
PROFILES = ("retail", "august", "october", "demo_ntsc", "demo_pal_s")


def shape(data):
    if len(data) % 4:
        raise ValueError("Instruction data must be word-aligned")
    result = bytearray()
    for (word,) in struct.iter_unpack("<I", data):
        opcode = word >> 26
        if opcode in (2, 3):
            word &= 0xfc000000
        elif opcode == 15 or ((word >> 21) & 31 == 28
                              and (opcode >= 32 or opcode == 9)):
            word &= 0xffff0000
        result.extend(struct.pack("<I", word))
    return bytes(result)


def jump_target(word, pc):
    return ((pc + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)


def landmarks(snippet, source_address, target, target_address, excluded=(),
              target_shape=None):
    normalized = shape(target) if target_shape is None else target_shape
    pattern = shape(snippet)
    own_jumps = [
        (i * 4, jump_target(word, source_address + i * 4) - source_address)
        for i, (word,) in enumerate(struct.iter_unpack("<I", snippet))
        if word >> 26 == 2 and source_address <= jump_target(
            word, source_address + i * 4) < source_address + len(snippet)
    ]
    found = []
    cursor = 0
    while True:
        offset = normalized.find(pattern, cursor)
        if offset < 0:
            return found
        cursor = offset + 1
        address = target_address + offset
        if offset % 4 or any(address < end and start < address + len(snippet)
                             for start, end in excluded):
            continue
        if any(jump_target(struct.unpack_from("<I", target, offset + off)[0],
                           address + off) != address + relative
               for off, relative in own_jumps):
            continue
        found.append(address)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--map", required=True, type=Path)
    parser.add_argument("--source-exe", required=True, type=Path)
    parser.add_argument("--target", action="append", required=True,
                        metavar="PROFILE=EXE")
    parser.add_argument("--names", nargs="+")
    parser.add_argument("--manifest", type=Path,
                        default=Path("config/shared_functions.json"))
    parser.add_argument("--out", required=True, type=Path)
    args = parser.parse_args()
    names, ends = read_map(args.map)
    selected = set(args.names) if args.names else set(names)
    if selected - names.keys():
        raise ValueError(f"Unknown mapped names: {sorted(selected - names.keys())}")
    functions = json.loads(args.manifest.read_text())["functions"]
    source, source_load = read_exe(args.source_exe)
    targets = {}
    for spec in args.target:
        profile, separator, path = spec.partition("=")
        if not separator or profile not in PROFILES or profile in targets:
            raise ValueError(f"Expected a distinct supported PROFILE=EXE: {spec}")
        payload, load = read_exe(Path(path))
        address_key = "address" if profile == "retail" else f"sf3_{profile}_address"
        hash_key = "target_sha256" if profile == "retail" else f"sf3_{profile}_sha256"
        excluded = [(int(f[address_key], 16), int(f[address_key], 16) + f["size"])
                    for f in functions if f.get(address_key) and f.get(hash_key)]
        targets[profile] = {
            "path": path, "payload": payload, "load": load,
            "shape": shape(payload), "excluded": excluded,
        }
    candidates = []
    for name in sorted(selected):
        address = names[name]
        size = ends[address] - address
        offset = address - source_load
        if not (32 <= size <= 2048 and size % 4 == 0
                and 0 <= offset <= len(source) - size):
            continue
        snippet = source[offset:offset + size]
        if len(set(struct.iter_unpack("<I", snippet))) < 5:
            continue
        hits = {}
        for profile, target in targets.items():
            found = landmarks(snippet, address, target["payload"], target["load"],
                              target["excluded"], target["shape"])
            if found:
                hits[profile] = [f"0x{a:08X}" for a in found]
        if hits:
            candidates.append({
                "name": name, "bytes": size,
                "source_address": f"0x{address:08X}",
                "source_sha256": hashlib.sha256(snippet).hexdigest(),
                "landmarks": hits,
            })
    candidates.sort(key=lambda c: (-len(c["landmarks"]), -c["bytes"], c["name"]))
    result = {
        "policy_version": POLICY_VERSION,
        "scope": "Uncredited landmarks only; not function identity or C certification.",
        "masks": "J/JAL targets, LUI immediates, GP memory/address immediates. "
                 "Own J26 relative targets remain checked. Masked constants/data "
                 "and every ABI/callee/boundary still require independent proof.",
        "identity": {
            "map_sha256": hashlib.sha256(args.map.read_bytes()).hexdigest(),
            "manifest_sha256": hashlib.sha256(args.manifest.read_bytes()).hexdigest(),
            "source_load": f"0x{source_load:08X}",
            "source_payload_sha256": hashlib.sha256(source).hexdigest(),
            "targets": {
                p: {"path": t["path"], "load": f"0x{t['load']:08X}",
                    "payload_sha256": hashlib.sha256(t["payload"]).hexdigest()}
                for p, t in targets.items()
            },
        },
        "candidates": candidates,
    }
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(result, indent=2) + "\n", encoding="ascii")
    print(f"{len(candidates)} uncredited candidates; no C matches certified.")
    for candidate in candidates[:20]:
        print(candidate["name"], candidate["bytes"], candidate["landmarks"])


if __name__ == "__main__":
    main()
