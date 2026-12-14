"""Rebuild the retained MOVIE decoder spans from the original PsyQ object."""

import os
import struct
from pathlib import Path

from bootstrap_matching import ROOT, linux_run
from elf32 import write_data_elf, write_text_elf
from match_overlay_sdk import KEEP, load_manifest, original_object, resolve_expression, verify_object


def inputs(objects, base, image, resident):
    """Supply MOVIE-only decoder definitions without crediting its SDK providers."""
    from combined_link import BUILD, Object

    manifest = load_manifest()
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
    if image is None:
        return [], required, data

    root = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    original = original_object(module, root)
    verify_object(module, original, image)
    text_id, text = next((sid, section) for sid, section in original.sections.items()
                         if section.name == ".text")
    spans = [(int(row["object_start"], 16), int(row["object_end"], 16),
              base + int(row["target_file_offset"], 16)) for row in module["text_placements"]]
    calls = {int(address, 16): name for name, address in module["external_bindings"].items()}
    rodata = module["section_bindings"][".rdata"]
    ro_start = base + int(rodata["target_file_offset"], 16)
    ro_name = "MoviePressRdata"
    data_names = {addr: name for name, addr in data.exports.items()}

    folder = BUILD / "sdk"
    folder.mkdir(parents=True, exist_ok=True)
    temp = folder / "movie_press_data.o"
    pool = folder / "movie_press_rodata.o"
    write_data_elf(temp, bytes(original.sections[rodata["object_section"]].data), ro_name)
    linux_run(["mipsel-linux-gnu-objcopy", "--rename-section",
               ".data=.rodata,alloc,load,readonly,data,contents",
               temp.relative_to(ROOT).as_posix(), pool.relative_to(ROOT).as_posix()])
    result = [Object(pool, ".rodata", ro_start, rodata["size"], [], {ro_name: ro_start}, {})]

    labels = {}
    patches = []
    for offset, kind, expression in text.patches:
        if not any(low <= offset < high for low, high, _ in spans):
            continue
        address = resolve_expression(expression, module, original)
        if kind == 0x4A and not (expression[0] == "sym" and expression[1] in original.xrefs):
            labels[address] = f"MoviePressText_{address:08X}"
        patches.append((offset, kind, address))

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
                    name, addend = ro_name, address - ro_start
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
        write_text_elf(path, code, 0, labels=[(n, address - start) for n, address in exports.items()],
                       relocatable=True, relocations=relocations)
        result.append(Object(path, ".text", start, high - low, [], exports, imports))
    return result, required, data
