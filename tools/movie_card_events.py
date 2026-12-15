"""MOVIE-only memory card startup, event delivery and synchronization."""
import os
from pathlib import Path
import struct

from bootstrap_matching import ROOT
from elf32 import write_text_elf
import match_overlay_sdk as sdk
import movie_card_tables as tables


# These three original SDK BSS allocations follow gMovieDrawArea and its strip.
# They are separate from file-backed initializers and add no tracked data.
STORAGE = {
    "MOVIE_LIBMCRD_EVENTS": ("movieCardEvents", 0x8014BF40, 144),
    "MOVIE_LIBMCRD_USERFUNC": ("movieCardUsers", 0x8014BFD0, 80),
    "MOVIE_LIBMCRD_BIOS": ("movieCardBios", 0x8014C020, 64),
}
RUNTIME = {name: (start, size) for name, start, size in STORAGE.values()}
MODULES = {*STORAGE, "MOVIE_LIBCARD_CARD"}
PRIVATE = {"PrivateVSyncCallback", "PrivateCardPath", "PrivateCardError", "ReadDataCallback",
           "WriteDataCallback", "ReadFileCallback", "WriteFileCallback"}


def _records(manifest, units, base):
    records = []
    for row in manifest["functions"]:
        module = row["module_id"]
        if module not in MODULES:
            continue
        name = row["symbol"]
        if name == ".text":
            name = row["name"].removeprefix("MOVIE_LIBMCRD_EVENTS_")
            if name not in PRIVATE:
                raise ValueError("Unexpected private MOVIE callback")
        unit, = [u for u in units if u.get("function") == row["name"] and u["file"] == "BIN/MOVIE.OVL"]
        address = base + unit["offset"]
        if (not unit["sdk"] or not unit["recovered"] or unit["size"] != row["size"]
                or unit["target_sha256"] != row["target_sha256"] or name == ".text"
                or int(row["address"], 16) != address):
            raise ValueError(f"Inconsistent MOVIE event span: {name}")
        records.append((name, row, dict(unit, address=address)))
    if (len(records) != 38 or len({name for name, _, _ in records}) != 38
            or sum(u["size"] for _, _, u in records) != 5384):
        raise ValueError("Incomplete MOVIE memory card event inventory")
    return records


def _member(module, manifest, image, base, *, shift=0):
    root = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    obj = sdk.original_object(module, root)
    overlay = sdk.overlay_export_addresses(manifest)
    if module["id"] == "MOVIE_LIBCARD_CARD":
        if (module["library"] != "LIBCARD.LIB" or module["module"] != "CARD"
                or sdk.sha(image) != module["target_file_sha256"] or len(obj.sections[61442].data) != 64):
            raise ValueError("Unexpected MOVIE card-clear member")
        sdk.verify_object(module, obj, image, overlay)
        return obj, overlay, {}
    binding = module["section_bindings"][".bss"]
    bss = obj.sections[binding["object_section"]]
    _, start, size = STORAGE[module["id"]]
    if (module["library"] != "LIBMCRD.LIB" or module["target_file"] != "BIN/MOVIE.OVL"
            or sdk.sha(image) != module["target_file_sha256"] or int(module["base_address"], 16) != base
            or bss.name != ".bss" or bss.bss != size or bss.data or bss.patches
            or base + int(binding["target_file_offset"], 16) != start + shift or binding["size"] != size):
        raise ValueError("Unexpected MOVIE memory card event member")
    # Recheck the full retained placements, including unlinked neighbors.
    callbacks = {}
    for row in manifest["functions"]:
        if row["module_id"] == module["id"] and row.get("span_kind") == "export_with_successor_callback":
            off = sdk.verify_export_callback(row, obj, module, image, overlay)
            callbacks[off + row["size"]] = int(row["address"], 16) + row["size"]
    sdk.verify_object(module, obj, image, overlay, callbacks)
    return obj, overlay, callbacks


def _reference(module, obj, expression, overlay, callbacks, records, resident, *, shift=0):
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
    label = target - shift
    if section == ".text":
        if target in callbacks.values() and label in (0x80148358, 0x801486DC):
            name = "MemCardExistCallback" if label == 0x80148358 else "MemCardAcceptCallback"
            return name, target, 0
        name, _, owner = next_record(records, module["id"], target)
        return name, owner["address"], target - owner["address"]
    if section == ".bss":
        name, base, size = STORAGE[module["id"]]
        base += shift
        if base <= target <= base + size - 4:
            return name, base, target - base
    if module["id"] == "MOVIE_LIBMCRD_USERFUNC":
        if section == ".rdata" and label == 0x80146C60:
            return "D_80146C60", target, 0
        if section == ".data" and label == 0x8014BF00:
            return "D_8014BF00", target, 0
    if module["id"] == "MOVIE_LIBMCRD_EVENTS":
        if section == ".rdata" and label in (0x80146B98, 0x80146BF8):
            return "D_80146B94", 0x80146B94 + shift, label - 0x80146B94
        if ((section == ".rdata" and label in (0x801469D0, 0x80146ACC, 0x80146AF4, 0x80146B18,
                                               0x80146B44, 0x80146B74, 0x80146C54))
                or (section == ".data" and label in (0x8014BED8, 0x8014BEDC, 0x8014BEE0, 0x8014BEE4))):
            return f"D_{label:08X}", target, 0
    raise ValueError(f"Unowned MOVIE card storage at {target:#x}")


def next_record(records, module, address):
    entry, = [r for r in records if r[1]["module_id"] == module and
              r[2]["address"] <= address < r[2]["address"] + r[2]["size"]]
    return entry


def inputs(units, base, image, resident, objects, *, manifest=None, output_dir=None, callback=None):
    """Private links use original PsyQ relocations. Public replay follows the SDK ledger."""
    from combined_link import BUILD, Object

    shift = 0
    if manifest is None:
        manifest = sdk.load_manifest()
        output_dir = BUILD / "sdk"
    elif image is None or output_dir is None or callback is None:
        raise ValueError("Regional events require private MOVIE inputs")
    else:
        shift = base - 0x80146950
    records = _records(manifest, units, base)
    required = {name: u["address"] for name, _, u in records}
    accept, switches = tables.prepare(manifest, objects, units, shift=shift, callback=callback, output_dir=output_dir)
    required.update({n: a for targets in switches.values() for n, a in targets})
    if image is None:
        return [accept], required, {u["name"] for _, _, u in records}
    members = {m["id"]: (m, *_member(m, manifest, image, base, shift=shift))
               for m in manifest["modules"] if m["id"] in MODULES}
    objects = [accept]
    for name, row, unit in records:
        module, obj, overlay, callbacks = members[row["module_id"]]
        first = sdk.verify_source_span(row, obj, module, image, manifest)
        size = unit["size"]
        if sdk.target_offset(module, first, size) != unit["offset"]:
            raise ValueError(f"Unexpected card text placement: {name}")
        text = obj.sections[61442]
        code = bytearray(text.data[first:first + size])
        targets = switches.get(name, [])
        if targets:
            table, = [t for t in module["section_bindings"][".rdata"]["jump_tables"]
                      if int(t["callback"], 16) == first]
            _, entries = sdk.verify_callback_switch(obj, module, image, text, table)
            if [unit["address"] + off - first for off in entries] != [addr for _, addr in targets]:
                raise ValueError(f"MOVIE SDK and C tables disagree for {name}")
        imports, relocs, pending = {}, [], None
        for site, kind, expr in text.patches:
            if not first <= site < first + size:
                continue
            symbol, origin, delta = _reference(module, obj, expr, overlay, callbacks, records, resident, shift=shift)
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
        path = output_dir / f"movie_card_{name}.o"
        address = unit["address"]
        labels = [(n, v - address) for n, v in sorted(set(targets))]
        write_text_elf(path, code, 0, function=name, labels=labels, relocatable=True, relocations=relocs)
        objects.append(Object(path, ".text", address, size, [unit], {name: address, **dict(targets)}, imports))
    return objects, required, set()
