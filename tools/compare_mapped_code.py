"""Find exact named core-code intervals from a Psy-Q map in a PS-X EXE.

The target need not have a map. Results are candidate landmarks, not verified
function identities. Only exact, full-interval byte matches are reported.
"""

import argparse
import collections
import json
import re
import struct
from pathlib import Path


SYMBOL = re.compile(r"^\s*([0-9A-F]{8})\s+(\S+)\s*$", re.MULTILINE)
SECTION = re.compile(
    r"^\s*([0-9A-F]{8})\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s+"
    r"([0-9A-F]{8})\s+(\S+)\s+(\S+)\s*$", re.MULTILINE
)


def read_map(path):
    text = path.read_text(encoding="ascii")
    alpha, address_order = text.split("Address  Names in address order", 1)
    first = [(int(a, 16), n) for a, n in SYMBOL.findall(alpha)]
    second = [(int(a, 16), n) for a, n in SYMBOL.findall(address_order)]
    if collections.Counter(first) != collections.Counter(second):
        raise ValueError("Map symbol listings disagree")
    sections = [(int(a, 16), int(b, 16), group, section)
                for a, b, _length, _obj, group, section in SECTION.findall(alpha)]
    start, stop, _, _ = next(s for s in sections if s[2:] == ("text", ".text"))
    by_name = collections.defaultdict(set)
    for address, name in first:
        if start <= address <= stop and not name.startswith("_"):
            by_name[name].add(address)
    unique = {name: next(iter(addresses)) for name, addresses in by_name.items()
              if len(addresses) == 1}
    boundaries = sorted({address for address, _ in first if start <= address <= stop})
    ends = {address: boundaries[i + 1] if i + 1 < len(boundaries) else stop + 1
            for i, address in enumerate(boundaries)}
    return unique, ends


def read_exe(path):
    data = path.read_bytes()
    if not data.startswith(b"PS-X EXE"):
        raise ValueError(f"Not a PS-X EXE: {path}")
    load, size = struct.unpack_from("<II", data, 0x18)
    if len(data) < 2048 + size:
        raise ValueError(f"Truncated executable: {path}")
    return data[2048:2048 + size], load


def compare(map_path, source_path, target_path):
    names, ends = read_map(map_path)
    source, source_load = read_exe(source_path)
    target, target_load = read_exe(target_path)
    eligible = 0
    matches = []
    for name, address in sorted(names.items()):
        length = ends[address] - address
        offset = address - source_load
        if not (32 <= length <= 2048 and length % 4 == 0
                and 0 <= offset <= len(source) - length):
            continue
        snippet = source[offset:offset + length]
        if len({snippet[i:i + 4] for i in range(0, length, 4)}) < 5:
            continue
        eligible += 1
        target_offset = target.find(snippet)
        if target_offset >= 0 and target_offset % 4 == 0:
            matches.append(dict(name=name, bytes=length,
                                source_address=f"0x{address:08X}",
                                target_address=f"0x{target_load + target_offset:08X}"))
    return dict(eligible_named_intervals=eligible, exact_matches=len(matches),
                matches=matches)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--map", required=True, type=Path)
    parser.add_argument("--source-exe", required=True, type=Path)
    parser.add_argument("--target-exe", required=True, type=Path)
    parser.add_argument("--out", type=Path)
    args = parser.parse_args()
    result = compare(args.map, args.source_exe, args.target_exe)
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({key: value for key, value in result.items()
                      if key != "matches"}, indent=2))
    print("Example matches:", ", ".join(item["name"] for item in result["matches"][:20]))


if __name__ == "__main__":
    main()
