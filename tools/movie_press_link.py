"""Rebuild the retained MOVIE decoder spans from the original PsyQ object."""

import hashlib
import os
import struct
from pathlib import Path

from bootstrap_matching import ROOT
from elf32 import write_text_elf
from match_overlay_sdk import (KEEP, load_manifest, original_export, original_object,
                               resolve_expression, target_offset, verify_object)


def _units(manifest, module, overlays, base):
    """Partition each retained member range into exact tracked SDK spans."""
    rows = [r for r in manifest["functions"] if r["module_id"] == module["id"]]
    groups = {}
    for span in module["text_placements"]:
        low, high = int(span["object_start"], 16), int(span["object_end"], 16)
        cursor = low
        group = []
        for row in sorted(rows, key=lambda r: int(r["object_text_offset"], 16)):
            offset = int(row["object_text_offset"], 16)
            if not low <= offset < high:
                continue
            unit, = [u for u in overlays if u["file"] == "BIN/MOVIE.OVL" and u.get("function") == row["name"]]
            size = unit["size"]
            if (offset != cursor or not unit["sdk"] or not unit["recovered"]
                    or unit["target_sha256"] != row["target_sha256"] or size != row["size"]
                    or unit["offset"] != target_offset(module, offset, size)
                    or int(row["address"], 16) != base + unit["offset"]):
                raise ValueError("Incorrect MOVIE decoder SDK export span")
            group.append((row, dict(unit, address=base + unit["offset"])))
            cursor += size
        if cursor != high or low in groups:
            raise ValueError("Incomplete MOVIE decoder span")
        groups[low] = group
    units = [unit for group in groups.values() for _, unit in group]
    if (len(rows) != 5 or len({u["name"] for u in units}) != 5 or len(units) != 5
            or len(groups) != 3 or sum(u["size"] for u in units) != 1232):
        raise ValueError("Unexpected MOVIE decoder inventory")
    return groups


def inputs(objects, base, image, resident, overlays, *, manifest=None, output_dir=None, split=None):
    """Supply the three retained LIBPRESS ranges and their five SDK units."""
    from combined_link import BUILD, Object

    if manifest is None:
        manifest = load_manifest()
    elif image is None or output_dir is None:
        raise ValueError("Regional decoder requires private inputs and a separate output directory")
    module, = [row for row in manifest["modules"] if row["id"] == "MOVIE_LIBPRESS"]
    if base != int(module["base_address"], 16):
        raise ValueError("Incorrect MOVIE decoder base")
    if any(resident.get(n) != int(a, 16) for n, a in module["external_bindings"].items()):
        raise ValueError("Missing MOVIE decoder resident dependency")
    required = {row["symbol"]: int(row["address"], 16)
                for row in manifest["functions"] if row["module_id"] == module["id"]}
    data_start = base + int(module["section_bindings"][".data"]["target_file_offset"], 16)
    data, = [obj for obj in objects if obj.section == ".data"
             and obj.start <= data_start
             and data_start + module["section_bindings"][".data"]["size"] <= obj.start + obj.size]
    groups = _units(manifest, module, overlays, base)
    if image is None:
        return [], required, data, {u["name"] for group in groups.values() for _, u in group}

    root = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    original = original_object(module, root)
    linked = verify_object(module, original, image)
    for group in groups.values():
        for row, unit in group:
            sid, first, end = original_export(original, row["symbol"])
            if (sid != 61442 or first != int(row["object_text_offset"], 16)
                    or end != first + unit["size"]
                    or hashlib.sha256(linked[first:end]).hexdigest() != unit["target_sha256"]):
                raise ValueError("Decoder export differs from the retained original object")
    text_id, text = next((sid, section) for sid, section in original.sections.items()
                         if section.name == ".text")
    spans = [(int(row["object_start"], 16), int(row["object_end"], 16),
              base + int(row["target_file_offset"], 16)) for row in module["text_placements"]]
    calls = {int(address, 16): name for name, address in module["external_bindings"].items()}
    rodata = module["section_bindings"][".rdata"]
    ro_start = base + int(rodata["target_file_offset"], 16)
    ro_name = "D_80146980"
    pool, = [o for o in objects if o.section == ".rodata" and o.exports.get(ro_name) == ro_start]
    pools = [pool]
    if split:
        pools = sorted((o for o in objects if o.section == ".rodata"
                        and ro_start <= o.start < ro_start + rodata["size"]), key=lambda o: o.start)
        cursor = ro_start
        for obj in pools:
            if obj.start != cursor or obj.imports or len(obj.exports) != 1:
                raise ValueError("Invalid decoder literal partition")
            cursor += obj.size
        if cursor != ro_start + rodata["size"]:
            raise ValueError("Incomplete decoder literal partition")
    elif ro_start + rodata["size"] > pool.start + pool.size:
        raise ValueError("Missing MOVIE decoder literal owner")
    data_names = {addr: name for name, addr in data.exports.items()}
    folder = output_dir or BUILD / "sdk"
    folder.mkdir(parents=True, exist_ok=True)
    result = []

    labels = {}
    patches = []
    for offset, kind, expression in text.patches:
        if not any(low <= offset < high for low, high, _ in spans):
            continue
        address = resolve_expression(expression, module, original)
        if kind == 0x4A and not (expression[0] == "sym" and expression[1] in original.xrefs):
            labels[address] = f"MoviePressText_{address:08X}"
        patches.append((offset, kind, address))

    if split:
        before, getter, after = split
        low, high, start = spans.pop()
        (row, unit), = groups.pop(low)
        first = low + before["size"]
        last = first + getter.size
        if (unit["address"] != start or before["address"] != start or getter.start != start + before["size"]
                or getter.exports.get("movieGetPointedWordGuess") != getter.start or getter.size != 24
                or after["address"] != getter.start + getter.size or last + after["size"] != high
                or any(getter.start <= addr < after["address"] for addr in labels)):
            raise ValueError("Incorrect MOVIE getter partition")
        spans.extend(((low, first, start), (last, high, after["address"])))
        groups[low] = [(row, before)]
        groups[last] = [(None, after)]

    for low, high, start in spans:
        code = bytearray(text.data[low:high])
        exports = {name: start + offset - low for name, section, offset in original.xdefs.values()
                   if section == text_id and low <= offset < high}
        exports.update((name, address) for address, name in labels.items()
                       if start <= address < start + high - low)
        relocations, imports = [], {}
        pending = None
        for offset, kind, address in patches:
            if not low <= offset < high:
                continue
            addend = 0
            if kind == 0x4A:
                name = calls.get(address) or labels[address]
                reloc, field = 4, 0
            else:
                if ro_start <= address < ro_start + rodata["size"]:
                    owner, = [o for o in pools if o.start <= address < o.start + o.size]
                    name = ro_name
                    if split:
                        name, = [n for n, a in owner.exports.items() if a == owner.start]
                    addend = address - owner.exports[name]
                else:
                    name = data_names[address]
                if kind == 0x52 and pending is None:
                    pending = name, addend
                    reloc, field = 5, ((addend + 0x8000) >> 16) & 0xFFFF
                elif kind == 0x54 and pending == (name, addend):
                    pending = None
                    reloc, field = 6, addend & 0xFFFF
                else:
                    raise ValueError("Unpaired MOVIE decoder data relocation")
            if name not in exports:
                imports[name] = address - addend
            offset -= low
            word, = struct.unpack_from("<I", code, offset)
            struct.pack_into("<I", code, offset, (word & KEEP[kind]) | field)
            relocations.append((offset, reloc, name))
        if pending is not None:
            raise ValueError("Unpaired MOVIE decoder high relocation")
        path = folder / f"movie_press_{start:08X}.o"
        functions = [(row["symbol"], unit["address"] - start, unit["size"]) for row, unit in groups[low] if row]
        if any(exports.get(n) != start + off for n, off, _ in functions):
            raise ValueError("Missing retained LIBPRESS export")
        local = [(n, addr - start) for n, addr in exports.items() if n not in required]
        write_text_elf(path, code, 0, functions=functions, labels=local,
                       relocatable=True, relocations=relocations)
        units = [u for _, u in groups[low]]
        result.append(Object(path, ".text", start, high - low, units, exports, imports))
    return result, required, data, set()
