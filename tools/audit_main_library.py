"""Audit: no PsyQ library routine is credited as game C or game assembly.

CI mode (no SDK needed) checks every config/shared_functions.json row against
config/sdk_functions.json (routines credited in SDK scope) and config/sdk_ranges.json
(PsyQ placement from the SF2 prototype SYPHON.MAP). A row fails when it
  * overlaps a routine credited in SDK scope,
  * has the address or the name of a routine the map assigns to a PsyQ library
    (any library except the 989snd sound driver, which is decompiled as game code), or
  * lies inside a PsyQ library run without an ALLOWED entry that records the evidence.

Local mode (--lib DIR, default SF_PSYQ_LIB) also scans the retail bytes of every MAIN
row and every overlay credit (config/overlay_code_scope.json) against the PsyQ 4.4
library objects, relocation fields masked as in tools/match_sdk.py. A body equal to
the start of a library routine of the same name fails; a full-body match of 64 bytes
or more with a routine of another name fails unless ALLOWED. Shorter other-name
matches are generic wrapper shapes (for example jal + jr ra) and are not identity.
Library routines belong in SDK scope (config/sdk_functions.json, tools/match_sdk.py).
"""
import argparse
import json
import os
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from match_overlay_sdk import all_function_rows, load_manifest as overlay_sdk_manifest  # noqa: E402

GAME_LIBRARIES = {"989SND"}
MIN_OTHER_NAME = 64
ALLOWED = {
    "snd_GetDopplerPitchMod": "989snd routine (SF2 SYPHON.MAP name); the sdk_ranges LIBGPU run of BreakDraw "
                              "ends at 0x800FB54C although BreakDraw (148 bytes, sdk_functions.json) ends at "
                              "0x800FB514; no PsyQ 4.4 match.",
    "snd_CDPosToLong": "989snd routine: the SF2 SYPHON.MAP names it snd_CDPosToLong inside the 989SND run; its body "
                       "equals LIBCD CdPosToInt, a copy inside the sound driver, not the library routine.",
}


def load(name):
    return json.loads((ROOT / "config" / name).read_text(encoding="utf-8"))


def ci_errors(rows, sdk_rows, ranges):
    errors = []
    sdk = [(int(r["address"], 16), int(r["address"], 16) + r["size"], r["name"]) for r in sdk_rows]
    psyq = {}
    for f in ranges["functions"]:
        if f["library"] not in GAME_LIBRARIES:
            psyq[f["name"]] = f
    psyq_addresses = {int(f["address"], 16): n for n, f in psyq.items()}
    runs = [(int(r["start"], 16), int(r["end"], 16), r["library"]) for r in ranges["runs"]
            if r["library"] not in GAME_LIBRARIES]
    for row in rows:
        a = int(row["address"], 16)
        e = a + row["size"]
        name = row["name"]
        for s, t, n in sdk:
            if a < t and s < e:
                errors.append(f"{name} {row['address']}: overlaps SDK-scope routine {n}")
        if name in psyq or a in psyq_addresses:
            errors.append(f"{name} {row['address']}: PsyQ library routine "
                          f"{psyq_addresses.get(a, name)} credited as game code")
        elif name not in ALLOWED:
            for s, t, lib in runs:
                if a < t and s < e:
                    errors.append(f"{name} {row['address']}: inside the {lib} run "
                                  f"0x{s:08X}-0x{t:08X} without recorded evidence")
    return errors


def overlay_sdk_errors(credits, sdk_rows):
    errors = []
    for credit in credits:
        start = int(credit["file_offset"], 16)
        end = start + credit["size"]
        for sdk in sdk_rows:
            sdk_start = int(sdk["target_file_offset"], 16)
            if (credit["file"] == sdk["target_file"]
                    and start < sdk_start + sdk["size"] and sdk_start < end):
                errors.append(f"{credit['file']} {credit['name']}: overlaps SDK-scope {sdk['name']}")
    return errors


class Library:
    def __init__(self, lib_dir):
        import match_sdk
        self.keep = match_sdk.KEEP
        self.routines = []
        for (lib, module, name), (data, patches, _, _) in match_sdk.library_routines(lib_dir).items():
            n = len(data) // 4
            if n < 2:
                continue
            mask = [0xFFFFFFFF] * n
            for off, kind, _ in patches:
                if off % 4 == 0 and off // 4 < n:
                    mask[off // 4] = self.keep.get(kind, 0)
            self.routines.append((f"{lib}/{module}/{name}", name, struct.unpack_from(f"<{n}I", data), mask))
        self.index = {}
        for ri, (_, _, words, mask) in enumerate(self.routines):
            for i, (w, m) in enumerate(zip(words, mask)):
                if m == 0xFFFFFFFF and w not in (0, 0x03E00008):
                    self.index.setdefault(w, []).append((ri, i))
        self.by_name = {}
        for ri, r in enumerate(self.routines):
            self.by_name.setdefault(r[1], []).append(ri)

    @staticmethod
    def _equal(words, lw, lm, start):
        return (start >= 0 and start + len(words) <= len(lw)
                and all(((lw[start + j] ^ w) & lm[start + j]) == 0 for j, w in enumerate(words)))

    def same_name(self, name, body):
        words = struct.unpack_from(f"<{len(body) // 4}I", body)
        return [self.routines[ri][0] for ri in self.by_name.get(name, [])
                if self._equal(words, self.routines[ri][2], self.routines[ri][3], 0)]

    def other_name(self, name, body):
        words = struct.unpack_from(f"<{len(body) // 4}I", body)
        hits = set()
        for k, w in enumerate(words):
            for ri, i in self.index.get(w, []):
                label, lname, lw, lm = self.routines[ri]
                if lname != name and self._equal(words, lw, lm, i - k):
                    hits.add(f"{label}+0x{(i - k) * 4:X}")
        return sorted(hits)


def local_errors(lib_dir, analysis):
    library = Library(lib_dir)
    extracted = Path(analysis) / "retail/extracted"
    image = (extracted / "SCUS_946.40").read_bytes()
    items = []
    for row in load("shared_functions.json")["functions"]:
        a = int(row["address"], 16)
        if 0x80010000 <= a < 0x80010000 + len(image) - 0x800:
            o = 0x800 + a - 0x80010000
            items.append(("MAIN", row["name"], row["address"], image[o:o + row["size"]]))
    files = {}
    for credit in load("overlay_code_scope.json")["credited_exact_c"]:
        data = files.setdefault(credit["file"], (extracted / credit["file"]).read_bytes())
        o = int(credit["file_offset"], 16)
        items.append((credit["file"], credit["name"], credit["file_offset"], data[o:o + credit["size"]]))
    errors = []
    for where, name, at, body in items:
        if len(body) < 8:
            continue
        same = library.same_name(name, body)
        if same:
            errors.append(f"{where} {name} {at}: equals library routine {same[0]}")
        if len(body) >= MIN_OTHER_NAME and name not in ALLOWED:
            other = library.other_name(name, body)
            if other:
                errors.append(f"{where} {name} {at}: {len(body)}-byte body equals library code {other[0]}")
    return errors, len(items)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--lib", default=os.environ.get("SF_PSYQ_LIB"),
                        help="PsyQ 4.4 lib directory (local byte scan); omit for the CI checks only")
    parser.add_argument("--analysis-root", default=str(ROOT / "../../analysis"))
    args = parser.parse_args()
    errors = ci_errors(load("shared_functions.json")["functions"], load("sdk_functions.json")["functions"],
                       load("sdk_ranges.json"))
    errors += overlay_sdk_errors(load("overlay_code_scope.json")["credited_exact_c"],
                                 all_function_rows(overlay_sdk_manifest()))
    scanned = 0
    if args.lib and Path(args.lib).is_dir() and (Path(args.analysis_root) / "retail/extracted").is_dir():
        more, scanned = local_errors(args.lib, args.analysis_root)
        errors += more
    for e in errors:
        print("LIBRARY AS GAME CODE:", e)
    print(json.dumps({"library_audit_errors": len(errors), "byte_scanned_rows": scanned}))
    if errors:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
