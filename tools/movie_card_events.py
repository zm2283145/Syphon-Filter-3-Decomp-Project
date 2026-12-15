"""MOVIE-only memory card startup, event delivery and synchronization."""
import os
from pathlib import Path
import struct

from bootstrap_matching import ROOT
from elf32 import write_text_elf
import match_overlay_sdk as sdk


# These three original SDK BSS allocations follow gMovieDrawArea and its strip.
# They are separate from file-backed initializers and add no tracked data.
STORAGE = {
    "MOVIE_LIBMCRD_EVENTS": ("movieCardEvents", 0x8014BF40, 144),
    "MOVIE_LIBMCRD_USERFUNC": ("movieCardUsers", 0x8014BFD0, 80),
    "MOVIE_LIBMCRD_BIOS": ("movieCardBios", 0x8014C020, 64),
}
RUNTIME = {name: (start, size) for name, start, size in STORAGE.values()}
EVENTS = {"MemCardStart", "MemCardStop", "MemCardCallback", "MemCardSync", "PrivateVSyncCallback"}


def _records(manifest, units, base):
    records = []
    for row in manifest["functions"]:
        module = row["module_id"]
        if module not in STORAGE:
            continue
        name = row["symbol"]
        if name == ".text" and row["name"] == "MOVIE_LIBMCRD_EVENTS_PrivateVSyncCallback":
            name = "PrivateVSyncCallback"
        if module == "MOVIE_LIBMCRD_EVENTS" and name not in EVENTS:
            continue
        unit, = [u for u in units if u.get("function") == row["name"] and u["file"] == "BIN/MOVIE.OVL"]
        address = base + unit["offset"]
        if (not unit["sdk"] or not unit["recovered"] or unit["size"] != row["size"]
                or unit["target_sha256"] != row["target_sha256"] or name == ".text"
                or int(row["address"], 16) != address):
            raise ValueError(f"Inconsistent MOVIE event span: {name}")
        records.append((name, row, dict(unit, address=address)))
    if (len(records) != 24 or len({name for name, _, _ in records}) != 24
            or sum(u["size"] for _, _, u in records) != 2556):
        raise ValueError("Incomplete MOVIE memory card event inventory")
    return records


def _member(module, manifest, image, base):
    root = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    obj = sdk.original_object(module, root)
    binding = module["section_bindings"][".bss"]
    bss = obj.sections[binding["object_section"]]
    _, start, size = STORAGE[module["id"]]
    if (module["library"] != "LIBMCRD.LIB" or module["target_file"] != "BIN/MOVIE.OVL"
            or sdk.sha(image) != module["target_file_sha256"] or int(module["base_address"], 16) != base
            or bss.name != ".bss" or bss.bss != size or bss.data or bss.patches
            or base + int(binding["target_file_offset"], 16) != start or binding["size"] != size):
        raise ValueError("Unexpected MOVIE memory card event member")
    # Recheck the full retained placements, including unlinked neighbors.
    overlay = sdk.overlay_export_addresses(manifest)
    callbacks = {}
    for row in manifest["functions"]:
        if row["module_id"] == module["id"] and row.get("span_kind") == "export_with_successor_callback":
            off = sdk.verify_export_callback(row, obj, module, image, overlay)
            callbacks[off + row["size"]] = int(row["address"], 16) + row["size"]
    sdk.verify_object(module, obj, image, overlay, callbacks)
    return obj, overlay, callbacks


def _reference(module, obj, expression, overlay, callbacks, records, resident):
    target = sdk.resolve_expression(expression, module, obj, overlay, callbacks)
    term = expression[-1] if expression[0] == ("op", 44) else expression
    if term[0] == "sym":
        name = obj.xrefs[term[1]]
        providers = {n: u["address"] for n, _, u in records}
        if providers.get(name, resident.get(name)) != target:
            raise ValueError(f"Missing MOVIE card provider: {name}")
        return name, target, 0
    if term[0] != "secbase":
        raise ValueError("Unsupported card relocation expression")
    section = obj.sections[term[1]].name
    if section == ".text":
        name, _, owner = next_record(records, module["id"], target)
        return name, owner["address"], target - owner["address"]
    if section == ".bss":
        name, base, size = STORAGE[module["id"]]
        if base <= target <= base + size - 4:
            return name, base, target - base
    if module["id"] == "MOVIE_LIBMCRD_USERFUNC":
        if section == ".rdata" and target == 0x80146C60:
            return "D_80146C60", target, 0
        if section == ".data" and target == 0x8014BF00:
            return "D_8014BF00", target, 0
    raise ValueError("Unowned MOVIE card storage")


def next_record(records, module, address):
    entry, = [r for r in records if r[1]["module_id"] == module and
              r[2]["address"] <= address < r[2]["address"] + r[2]["size"]]
    return entry


def inputs(units, base, image, resident):
    """Private links use original PsyQ relocations. Public replay follows the SDK ledger."""
    from combined_link import BUILD, Object

    manifest = sdk.load_manifest()
    records = _records(manifest, units, base)
    required = {name: u["address"] for name, _, u in records}
    if image is None:
        return [], required, {u["name"] for _, _, u in records}
    members = {m["id"]: (m, *_member(m, manifest, image, base))
               for m in manifest["modules"] if m["id"] in STORAGE}
    objects = []
    for name, row, unit in records:
        module, obj, overlay, callbacks = members[row["module_id"]]
        first = sdk.verify_source_span(row, obj, module, image, manifest)
        size = unit["size"]
        if sdk.target_offset(module, first, size) != unit["offset"]:
            raise ValueError(f"Unexpected card text placement: {name}")
        text = obj.sections[61442]
        code = bytearray(text.data[first:first + size])
        imports, relocs, pending = {}, [], None
        for site, kind, expr in text.patches:
            if not first <= site < first + size:
                continue
            symbol, origin, delta = _reference(module, obj, expr, overlay, callbacks, records, resident)
            if symbol != name:
                imports[symbol] = origin
            if kind == 0x4A and delta % 4 == 0:
                reloc, value = 4, delta >> 2
            elif kind == 0x52 and pending is None:
                pending = symbol, delta
                reloc, value = 5, (delta + 0x8000) >> 16
            elif kind == 0x54 and pending == (symbol, delta):
                pending = None
                reloc, value = 6, delta & 0xFFFF
            else:
                raise ValueError(f"Unexpected MOVIE relocation in {name}")
            offset = site - first
            word, = struct.unpack_from("<I", code, offset)
            struct.pack_into("<I", code, offset, (word & sdk.KEEP[kind]) | value)
            relocs.append((offset, reloc, symbol))
        if pending is not None:
            raise ValueError(f"Unpaired MOVIE relocation in {name}")
        path = BUILD / "sdk" / f"movie_card_{name}.o"
        write_text_elf(path, code, 0, function=name, relocatable=True, relocations=relocs)
        address = unit["address"]
        objects.append(Object(path, ".text", address, size, [unit], {name: address}, imports))
    return objects, required, set()
