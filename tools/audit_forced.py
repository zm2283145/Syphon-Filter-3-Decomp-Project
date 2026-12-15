"""Audit and total the forced-match and original-inline-asm rows (owner decisions 2026-12-13).

Forced: a routine that reproduces retail only with a compiler-steering construct (extra
register binding, empty asm barrier, shaping local, volatile, alias, offset arithmetic,
dummy argument) may be credited as a last resort. Its manifest row must carry
"forced_match": [one description per construct] and its source must carry a "FORCED:"
comment.

C with original inline asm: C cannot move $sp, so the original must have switched to
the scratchpad stack with asm. A row may carry
    "original_inline_asm": "scratchpad_stack_switch",
    "original_inline_asm_ranges": [["0xSTART", "0xEND"], ...]
when its asm is the switch alone (lui $at/$sp,0x1F80; sw $sp,n($at); ori $sp,$sp,n;
lw $sp,n($sp)); it is totalled as its own category. The whole call sequence inside asm
("original_inline_asm": "scratch_call": switch + argument moves/constant loads into
$a0-$a3 + jal + nop + restore) is NOT original inline asm: such a row must also be forced
(forced_match naming the construct "scratch_call_asm") and is totalled as forced. Ranges are
half-open in the row's own address space (MAIN address, or overlay file offset) and must
lie inside the routine. "debug_break" (same ground: C cannot emit a lone break) is a
single break instruction per range, as where the prototype build called an assert. When the retail image is present (../../analysis/retail/extracted,
local only) every word in a range is decoded and must belong to the declared form.
This tool prints the totals reported separately from clean C. It
does not change any credit.
"""
import json
import struct
import sys
from pathlib import Path

import source_units

ROOT = Path(__file__).resolve().parents[1]
RETAIL = ROOT / "../../analysis/retail/extracted"
KINDS = ("scratchpad_stack_switch", "debug_break", "scratch_call")


def manifests():
    yield ROOT / "config/shared_functions.json", "MAIN"
    for path in sorted((ROOT / "config").glob("overlay_*.json")):
        yield path, "OVERLAY"
    yield ROOT / "config/bnr_module_scope.json", "OVERLAY"  # OBJ_*.BNR rows under modules[].functions
    yield ROOT / "config/inherited_scen.json", "OVERLAY"


def rows(data):
    if isinstance(data, dict):
        for value in data.values():
            if isinstance(value, list):
                for item in value:
                    if isinstance(item, dict) and "name" in item:
                        yield item
                        for function in item.get("functions", []) if isinstance(item.get("functions"), list) else []:
                            if isinstance(function, dict) and "name" in function:
                                yield function


def switch_word(w):
    if w in (0x3C011F80, 0x3C1D1F80):  # lui $at,0x1F80 / lui $sp,0x1F80
        return True
    top = w & 0xFFFF0000
    return top in (0xAC3D0000, 0x37BD0000, 0x8FBD0000)  # sw $sp,n($at) / ori $sp,$sp,n / lw $sp,n($sp)


def call_word(w):
    if w == 0 or w >> 26 == 3:  # nop / jal
        return True
    op, rs, rt, rd = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    if op == 0 and (w & 0x3F) in (0x21, 0x25) and rt == 0 and 4 <= rd <= 7 and (w >> 6) & 31 == 0:
        return True  # move $aN, reg (addu/or)
    return op in (0x09, 0x0D, 0x0F) and 4 <= rt <= 7  # addiu/ori/lui into $aN


def parse_ranges(value):
    out = []
    if not isinstance(value, list) or not value:
        return None
    for item in value:
        if isinstance(item, str) and "-" in item:
            item = item.split("-", 1)
        if not (isinstance(item, (list, tuple)) and len(item) == 2):
            return None
        try:
            start, end = (int(str(x), 16) for x in item)
        except ValueError:
            return None
        if start >= end or start % 4 or end % 4:
            return None
        out.append((start, end))
    return out


def retail_words(row, start, end, cache):
    if "address" in row:
        image = cache.setdefault("SCUS_946.40", _read(RETAIL / "SCUS_946.40"))
        if image is None:
            return None
        lo = 0x800 + start - 0x80010000
    elif "file" in row and "file_offset" in row:
        image = cache.setdefault(row["file"], _read(RETAIL / row["file"]))
        if image is None:
            return None
        lo = start
    else:
        return None
    return struct.unpack_from(f"<{(end - start) // 4}I", image, lo)


def _read(path):
    return path.read_bytes() if path.is_file() else None


def check_inline(row, where, errors, cache):
    kind = row["original_inline_asm"]
    if kind not in KINDS:
        errors.append(f"{where}: original_inline_asm must be one of {KINDS}")
        return
    ranges = parse_ranges(row.get("original_inline_asm_ranges"))
    if ranges is None:
        errors.append(f"{where}: original_inline_asm_ranges must be a non-empty list of [start, end) hex pairs")
        return
    if kind == "scratch_call" and not any("scratch_call_asm" in str(x) for x in row.get("forced_match") or []):
        errors.append(f"{where}: scratch_call asm is forced C: forced_match must name scratch_call_asm")
    origin = row.get("address", row.get("file_offset"))
    size = int(row.get("size", 0))
    if origin is not None:
        lo = origin if type(origin) is int else int(origin, 16)
        for start, end in ranges:
            if start < lo or end > lo + size:
                errors.append(f"{where}: inline asm range 0x{start:X}-0x{end:X} outside the routine")
    source = row.get("source_path") or row.get("source")
    if not source or "__asm__" not in source_units.contents(dict(row, source_path=source)).decode("utf-8", errors="replace"):
        errors.append(f"{where}: original_inline_asm row but the source has no __asm__")
    for start, end in ranges:
        words = retail_words(row, start, end, cache)
        if words is None:
            continue  # retail image not present (CI): structural checks only
        has_jal = any(w >> 26 == 3 for w in words)
        for i, w in enumerate(words):
            if kind == "debug_break":
                ok = len(words) == 1 and w & 0xFC00003F == 0x0D
            else:
                ok = switch_word(w) or (kind == "scratch_call" and call_word(w))
            if not ok:
                errors.append(f"{where}: retail word 0x{w:08X} at 0x{start + 4 * i:X} is not part of the {kind} macro")
        if kind == "scratchpad_stack_switch" and has_jal:
            errors.append(f"{where}: jal inside a switch-only range (use scratch_call)")


def audit():
    errors, seen, cache = [], set(), {}
    totals = {"MAIN": [0, 0], "OVERLAY": [0, 0]}
    inline = {"MAIN": [0, 0], "OVERLAY": [0, 0]}
    for path, scope in manifests():
        for row in rows(json.loads(path.read_text(encoding="utf-8"))):
            forced_row, inline_row = "forced_match" in row, "original_inline_asm" in row
            if not (forced_row or inline_row):
                continue
            where = f"{path.name}:{row['name']}"
            if forced_row:
                forced = row["forced_match"]
                if not (isinstance(forced, list) and forced and all(isinstance(x, str) and x for x in forced)):
                    errors.append(f"{where}: forced_match must be a non-empty list of strings")
                source = row.get("source_path") or row.get("source")
                if not source or "FORCED" not in source_units.contents(dict(row, source_path=source)).decode("utf-8", errors="replace"):
                    errors.append(f"{where}: source lacks a FORCED comment")
            if inline_row:
                check_inline(row, where, errors, cache)
            key = (row["name"], row.get("address") or row.get("file_offset"), row.get("file"))
            if key in seen:
                continue
            seen.add(key)
            bucket = totals if forced_row else inline  # a forced row stays forced even with original asm
            bucket[scope][0] += 1
            bucket[scope][1] += int(row.get("size", 0))
    return errors, totals, inline


def main():
    errors, totals, inline = audit()
    for message in errors:
        print(f"ERROR {message}")
    for scope, (count, size) in totals.items():
        print(f"forced {scope} C: {count} routines, {size} bytes")
    for scope, (count, size) in inline.items():
        print(f"original inline asm {scope} C: {count} routines, {size} bytes")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())