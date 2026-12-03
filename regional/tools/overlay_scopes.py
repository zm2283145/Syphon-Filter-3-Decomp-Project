"""Derive each regional build's overlay code scopes from the US scopes (local, needs the files).

The US code range of every standalone BIN/*.OVL (config/overlay_code_scope.json)
and of every unique FOG level overlay (config/level_overlay_scope.json) is mapped
into the regional file by a relocation-masked word alignment: the first and last
US code words must each fall inside an aligned run. Files whose boundaries do not
map are left out. Output: regional/overlay_scopes.json (offsets + SHA-256 only).

  python regional/tools/overlay_scopes.py --analysis-root D:/Claude/SF3/analysis
"""
import argparse
import difflib
import hashlib
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "regional/overlay_scopes.json"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def masked_words(data):
    """J/JAL targets, LUI 0x80xx hi16 and the lo16 users of those registers, gp-relative imm."""
    words = struct.unpack("<%dI" % (len(data) // 4), data[:len(data) // 4 * 4])
    out, hi = [], set()
    for w in words:
        op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        v = w
        if op in (2, 3):
            v = w & 0xFC000000
        elif op == 15:
            if 0x8000 <= (w & 0xFFFF) <= 0x8020:
                v = w & 0xFFFF0000
                hi.add(rt)
            else:
                hi.discard(rt)
        elif (op in (8, 9, 13) or 0x20 <= op <= 0x3A) and (rs in hi or rs == 28):
            v = w & 0xFFFF0000
            if op in (8, 9, 13) and rt != rs:
                hi.discard(rt)
            elif 0x20 <= op <= 0x27:
                hi.discard(rt)
        elif op == 0:
            rd = (w >> 11) & 31
            if (w & 63) in (0x20, 0x21) and (rs in hi or rt in hi):
                hi.add(rd)
            else:
                hi.discard(rd)
        elif op in (10, 11, 12, 14) or 0x20 <= op <= 0x27:
            hi.discard(rt)
        out.append(v)
    return out


def map_range(us, region, start, end):
    a, b = masked_words(us), masked_words(region)
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    first, last = start // 4, end // 4 - 1
    rs = re = None
    for i, j, n in sm.get_matching_blocks():
        if i <= first < i + n:
            rs = (j + first - i) * 4
        if i <= last < i + n:
            re = (j + last - i + 1) * 4
    return rs, re


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    versions = json.loads((ROOT / "regional/versions.json").read_text())["versions"]
    code = json.loads((ROOT / "config/overlay_code_scope.json").read_text())["overlays"]
    level = json.loads((ROOT / "config/level_overlay_scope.json").read_text())["modules"]
    us_files = [(o["file"], int(o["code_start"], 16), int(o["code_end"], 16), "overlay_" + o["name"].lower())
                for o in code]
    us_files += [("LEVEL/" + m["name"], m["code_start"], m["code_end"],
                  "overlay_" + Path(m["name"]).stem.lower()) for m in level]
    out = {"method": "US code range mapped by relocation-masked word alignment; first and last US code words "
                     "must fall inside aligned runs. LEVEL/* are FOG entry-10 payloads (sector-rounded).",
           "versions": {}}
    for v in versions:
        rows = []
        for name, start, end, category in us_files:
            us = (args.analysis_root / "retail/extracted" / name).read_bytes()
            region = (args.analysis_root / v["build"] / "extracted" / name).read_bytes()
            rs, re = map_range(us, region, start, end)
            if rs is None or re is None or re <= rs:
                print(f"{v['version']} {name}: boundaries not mapped; excluded")
                continue
            rows.append(dict(file=name, category=category, file_sha256=sha(region),
                             code_start=f"0x{rs:X}", code_end=f"0x{re:X}", code_sha256=sha(region[rs:re]),
                             us_code_start=f"0x{start:X}", us_code_end=f"0x{end:X}"))
            print(f"{v['version']} {name}: US 0x{start:X}-0x{end:X} -> 0x{rs:X}-0x{re:X} ({re - rs} bytes)", flush=True)
        out["versions"][v["version"]] = rows
    OUT.write_bytes((json.dumps(out, indent=1) + "\n").encode())


if __name__ == "__main__":
    main()
