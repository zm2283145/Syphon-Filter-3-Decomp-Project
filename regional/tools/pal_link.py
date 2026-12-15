"""Jointly link PAL native objects against each release's own extracted files."""

import argparse
from collections import defaultdict
from dataclasses import replace
import json
import os
from pathlib import Path
import struct

import match_regional as mr
import match_regional_overlays as overlays
import report_regional as report
import combined_link as joint
import arena1_bindings as arena
from data_progress import sdk_range
import level_entry_link as levels
import link_bnr
import match_overlay_data
import pal_main
import pal_overlay_data
import pal_scope
import regional_sdk
import source_units


def images(version, root):
    directory = root / version["build"] / "extracted"
    raw = (directory / version["executable"]).read_bytes()
    if mr.sha(raw) != version["executable_sha256"]:
        raise ValueError("Executable hash mismatch")
    base = int(version["load_address"], 16) - 2048
    report.verify_startup_bss(version, lambda a, size: raw[a-base:a-base+size])
    skips = report.exclusions(version, raw)
    result = {"MAIN": (base, raw)}
    rows = report.overlay_ledger(version)["functions"]
    for scope in report.overlay_scope(version):
        file = scope["file"]
        image = (directory / file).read_bytes()
        if mr.sha(image) != scope["file_sha256"]:
            raise ValueError(f"Overlay hash mismatch: {file}")
        start, = {int(r["link_address"], 16) - int(r["file_offset"], 16)
                  for r in rows if r["file"] == file}
        if file in ("LEVEL/GENERIC.OVL", "LEVEL/AFRICA1.OVL"):
            # Neither leaf references its own bank. INIT's relocated callback
            # slots below establish the load base instead of the isolated link.
            start = int(version["startup_bss"]["end"], 16) + 0xA000
        result[file] = start, image
    return result, skips


def main_views(objects, runtime=None):
    """US address labels survive in the source, but not at their original addresses."""
    original = {r["name"]: int(r["address"], 16) for r in pal_main.data_objects()["objects"]}
    uses = defaultdict(set)
    owners = {}
    exported = set()
    for obj in objects:
        exported.update(obj.exports)
        for name, address in obj.imports.items():
            uses[name].add(address)
        for unit in obj.units:
            symbol = unit.get("function") or unit["symbol"]
            old = unit.get("us_address") or original.get(symbol)
            if old and obj.exports.get(symbol) == unit["address"]:
                owners[unit["address"]] = symbol, old, unit["kind"]
    aliases = dict(joint.ALIASES)
    for symbol, (address, _) in (runtime or {}).items():
        label = f"ram_{joint.RUNTIME[symbol][0]:08X}"
        if uses.get(label) == {address} and label not in exported and label not in runtime:
            aliases.setdefault(label, symbol)
    for name, symbol in (("palExtendedGlyphs", "palAccentCoords"), ("mButtonCoords", "palAtlasParams")):
        if symbol in exported:
            aliases[name] = symbol
    for name, addresses in uses.items():
        if len(addresses) != 1 or name in exported or name in aliases or name in joint.RUNTIME:
            continue
        address, = addresses
        if address not in owners:
            continue
        symbol, old, kind = owners[address]
        if kind == "data" and (symbol == f"D_{old:08X}" or name in (f"D_{old:08X}", f"ram_{old:08X}")):
            aliases[name] = symbol
        elif kind == "code" and name in (f"func_{old:08X}", f"sf_func_{old:08X}"):
            aliases[name] = symbol
    return aliases


def boundaries(version, files):
    cache = int(version["startup_bss"]["end"], 16)
    bases = {Path(f).stem: base for f, (base, _) in files.items()}
    sizes = {Path(f).stem: len(data) for f, (_, data) in files.items()}
    title = bases["TITLE"]
    heap = bases["INIT"]
    if (any(bases[n] != cache or cache + sizes[n] > title for n in ("MENU", "MENU2", "MOVIE"))
            or title != bases["TITLE2"] or title - cache != 0xA000
            or sizes["TITLE"] > sizes["TITLE2"] or title + sizes["TITLE2"] != heap):
        raise ValueError("Invalid PAL overlay load boundaries")
    return {
        "sf3_stream_texture_cache_base": (cache, f"{version['startup_bss']['start']} + 0x24778"),
        "sf3_stall_selected_texture_cache": (cache, "sf3_stream_texture_cache_base"),
        "D_8014E950": (cache + 0x8000, "sf3_stream_texture_cache_base + 0x8000"),
        "_SN_OVL_title_org": (title, "sf3_stream_texture_cache_base + 0xA000"),
        "sf_sys_alt_title_org_80150950": (title, "_SN_OVL_title_org"),
        "sf3_texture_cache_stream_size": (title - cache, "_SN_OVL_title_org - sf3_stream_texture_cache_base"),
        "sf_sys_title_overlay_end_80159188": (title + sizes["TITLE"], f"_SN_OVL_title_org + {sizes['TITLE']:#x}"),
        "sf3_heap_origin": (heap, f"_SN_OVL_title_org + {sizes['TITLE2']:#x}"),
        "gINTRFACEHog": (heap + sizes["INIT"], f"sf3_heap_origin + {sizes['INIT']:#x}"),
        "sf3_init_overlay_size": (sizes["INIT"], "gINTRFACEHog - sf3_heap_origin"),
    }


def texture_boundaries(base, raw, hud):
    # The last block offset, not the executable's sector padding, ends each HOG.
    cursor = hud - base
    result = {}
    for count, names, data, first, pad, owner, following in (
            (97, 0x19C, 0x5D8, b"AMGA.TIM", 4, "gINTRFACEHog", "D_8018B338"),
            (118, 0x1F0, 0x750, b"90SIDE.TIM", 0, "D_8018B338", "sf_hog_base_801AB4A0"),
            (8, 0x38, 0x8C, b"BEEPSX.VB", 0, "sf_hog_base_801AB4A0", None)):
        if (cursor < 0 or cursor + data > len(raw)
                or struct.unpack_from("<4I", raw, cursor + 4) != (count, 20, names, data)):
            raise ValueError(f"Invalid PAL archive header: {owner}")
        offsets = struct.unpack_from(f"<{count + 1}I", raw, cursor + 20)
        entries = raw[cursor + names:cursor + data].rstrip(b"\0").split(b"\0")
        length = data + offsets[-1] + pad
        end = cursor + length
        if (len(entries) != count or entries[0] != first or offsets[0]
                or any(a >= b for a, b in zip(offsets, offsets[1:]))
                or end > len(raw) or any(raw[end-pad:end])):
            raise ValueError(f"Invalid PAL archive extent: {owner}")
        if following:
            result[following] = base + end, f"{owner} + {length:#x}"
        cursor = end
    if len(raw) - cursor >= 2048 or any(raw[cursor:]):
        raise ValueError("Invalid PAL XLOAD padding")
    return result


def main_layout(version, skips, objects):
    start, end = (int(version["startup_bss"][k], 16) for k in ("start", "end"))
    if end - start != 0x80146950 - 0x801221D8:
        raise ValueError("Unexpected PAL startup storage extent")
    runtime = {}
    original = sorted(int(row["start"], 16) for row in json.loads(pal_scope.RANGES.read_text())["ranges"])
    placements = dict(zip(original, skips, strict=True))
    for name, (address, size) in joint.RUNTIME.items():
        if name in joint.TEXT_STORAGE:
            # The same five excluded text slots move independently of BSS.
            address, stop = placements[address]
            if stop - address != size:
                raise ValueError(f"Invalid text storage: {name}")
        else:
            address += start - 0x801221D8
            if not start <= address < address + size <= end:
                raise ValueError(f"Invalid startup storage: {name}")
        runtime[name] = address, size
    fields = {**joint.RUNTIME_FIELDS, "GsDISPENV": {"sf3_GsDISPENV_screen": 8, "sf3_GsDISPENV_screen_h": 14}}
    return runtime, fields, main_views(objects, runtime)


def overlay_layout(scope, original, base, image):
    bank = Path(scope["file"]).stem
    aliases = joint.INIT_ALIASES if bank == "INIT" else joint.LEVEL_ALIASES.get(bank, {})
    if bank not in joint.OVERLAY_RUNTIME:
        return {}, {}, aliases
    storage = joint.OVERLAY_RUNTIME[bank]
    # MENU grows by 0x48 and TITLE2 shrinks by 0x20 before the data tail.
    delta = int(scope["code_end"], 16) - int(scope["us_code_end"], 16)
    shift = base - int(original["load_address"], 16) + delta
    cursor = base + max(int(s["end"], 16) for s in original["sections"]) + delta
    runtime = {}
    for name, (address, size) in sorted(storage.items(), key=lambda pair: pair[1]):
        address += shift
        end = address + size
        if (size <= 0 or address < cursor or end > base + len(image)
                or any(image[address-base:end-base])):
            raise ValueError(f"Invalid PAL {bank} storage: {name}")
        runtime[name] = address, size
        cursor = end
    fields = {}
    bindings = joint.standalone_link_bindings
    if bank in ("MENU", "MENU2"):
        if cursor != base + len(image):
            raise ValueError(f"Invalid PAL {bank} string table extent")
        fields = bindings.menu_fields(bank, storage)
    elif bank == "INIT":
        fields = joint.INIT_FIELDS
    elif bank == "MOVIE":
        fields = {"movieCardEvents": joint.movie_card_tables.FIELDS}
        aliases = {**aliases, "moviePointer_8014B074": "D_8014B074"}
    elif bank == "TITLE2":
        fields = {**bindings.TITLE2_FIELDS, **bindings.title_fields(storage, bank),
                  **bindings.query_text_fields(bank, storage)}
    return runtime, fields, aliases


def rodata(obj, address, units, owners, image, base, pools):
    sections = obj["sections"]
    raw, = [s["data"] for s in sections if s["name"] == ".rodata"]
    reloc = next((s for s in sections if s["name"] == ".rel.rodata"), None)
    offset = address - base
    if not reloc:
        if units[0].get("function") == "CollisionDetectorInitParams":
            if (units[0]["file"] != "BIN/INIT.OVL" or offset != 0x2E8 or raw != bytes(16)
                    or image[offset:offset+16] != raw):
                raise ValueError("Incorrect INIT collision vector")
            view = "D_8015EC60", 0, 16
            pools[address] = view
            units[0]["rdata_sha256"] = mr.sha(raw)
            return None, (address, *view)
        pairs = {"iSndRegisterXA": ("D_8010D724", "D_8010D734", 12),
                 "iEdgeValidate": ("D_8010E20C", "D_8010E21C", 16)}
        if units[0].get("function") in pairs:
            first, second, tail = pairs[units[0]["function"]]
            for name, pos, size in ((first, 0, 16), (second, 16, tail)):
                owner, = [u for u in owners if u["symbol"] == name]
                if (owner["address"] != address + pos or owner["size"] != size
                        or owner["target_sha256"] != mr.sha(raw[pos:pos+size])):
                    raise ValueError(f"Incorrect PAL pooled declaration: {name}")
            if len(raw) != 16 + tail or image[offset:offset+len(raw)] != raw:
                raise ValueError(f"Incorrect PAL pooled constants: {first}")
            view = first, 0, len(raw)
            pools[address] = view
            units[0]["rdata_sha256"] = mr.sha(raw)
            return None, (address, *view)
        # Only share a whole local constant within one independently rebuilt owner.
        parts = [u for u in owners if u["address"] <= address
                 and address + len(raw) <= u["address"] + u["size"]]
        if len(parts) != 1 or raw != image[offset:offset + len(raw)]:
            return None, None
        owner, = parts
        view = owner["symbol"], address - owner["address"], len(raw)
        if pools.setdefault(address, view) != view:
            raise ValueError("Conflicting regional constant views")
        units[0]["rdata_sha256"] = mr.sha(raw)
        return None, (address, *view)

    # MainLoop and ssModelOp share the preceding path literal with a separate
    # data declaration. Retain its addend but emit only the switch here.
    entries = list(struct.iter_unpack("<II", reloc["data"]))
    path = None
    mixed = {"MainLoop": ("D_8010B7D4", 2608, b"\\COMMON\\%s.DEM;1" + bytes(8), 14),
             "ssModelOp": ("D_8010E170", 952, b"\\%s\\NPC.HOG;1\0\0\0", 7)}
    function = units[0].get("function")
    bank = Path(units[0].get("file", "")).stem
    if bank in joint.standalone_rodata.TABLES:
        if function == "iModifyMpMain" and [(u["function"], u["size"]) for u in units] != [
                ("iModifyMpMain", 276), ("iModifyMpOptions", 412)]:
            raise ValueError("Incorrect regional multiplayer switch")
        shift = base - (0x80146950 if bank.startswith("MENU") else 0x80150950)
        size = joint.title_card_start.check_switch(units[0], obj, None, entries,
                                                   regional=(shift, image[offset:offset+len(raw)]))
        return joint.Table(address, size, None, mr.sha(image[offset:offset+size])), None
    if function == "iAnimateMenu":
        return joint.menu_switches(obj, units[0], owners, None, entries,
                                   regional=(address, image[offset:offset+204])), None
    if function in mixed:
        symbol, extent, literal, count = mixed[function]
        prefix = len(literal)
        path, = [u for u in owners if u["symbol"] == symbol]
        if (len(units) != 1 or units[0]["size"] != extent or len(entries) != count
                or path["address"] != address or path["size"] != prefix
                or path["target_sha256"] != mr.sha(literal) or raw[:prefix] != literal
                or image[offset:offset+prefix] != literal):
            raise ValueError(f"Incorrect PAL switch prefix for {function}")
        entries = [(site - prefix, info) for site, info in entries]
        raw = raw[prefix:]
        address += prefix
        offset += prefix
    size = len(entries) * 4
    if not size or not size <= len(raw) < size + 16 or any(raw[size:]):
        return None, None
    text_size = sum(u["size"] for u in units)
    target = image[offset:offset + size]
    for i, (site, info) in enumerate(entries):
        symbol = obj["symbols"][info >> 8]
        if (site != 4 * i or info & 255 != 2 or symbol["type"] != 3
                or sections[symbol["section"]]["name"] != ".text"):
            return None, None
        delta, = struct.unpack_from("<I", raw, site)
        if (delta % 4 or delta >= text_size or len(target) != size
                or struct.unpack_from("<I", target, site)[0] != units[0]["address"] + delta):
            raise ValueError(f"Invalid regional switch entry: {units[0]['name']}")
    owner = next((u for u in owners if u["address"] <= address
                  and address + size <= u["address"] + u["size"]), None)
    if owners and not owner:
        return None, None
    if path and (owner["address"] != address or owner["size"] != size or owner["target_sha256"] != mr.sha(target)):
        raise ValueError(f"Incorrect PAL switch owner for {function}")
    return joint.Table(address, size, owner, mr.sha(target), path_owner=path), None


def glass_input(path, units, constraints, skips):
    # The assembler owns the entire allocation. Only the head and return are code.
    head, tail = units
    slot = head["address"] + 80
    if (head["size"] != 80 or tail["function"] != "ParticleUpdateGlassReturn"
            or tail["address"] != slot + 96 or tail["size"] != 16 or (slot, slot + 96) not in skips):
        raise ValueError("Invalid PAL particle code spans")
    elf = joint.read_elf(path)
    symbol, = [s for s in elf["symbols"] if s["name"] == "ParticleTransformWorldToScreen"]
    section = elf["sections"][symbol["section"]]
    if ((symbol["type"], symbol["value"], symbol["size"]) != (1, 80, 96)
            or section["name"] != ".text" or section["data"][80:176] != bytes(96)):
        raise ValueError("Invalid PAL particle storage")
    obj = joint.candidate(path, [dict(head, size=192)], constraints=constraints)
    if not obj or obj.exports.get(symbol["name"]) != slot:
        raise ValueError("Missing PAL particle slot export")
    return replace(obj, units=units)


PREFIX_MEMBERS = {("BIN/MENU2.OVL", "iMenuJoystickHandle"): (2780, 80),
                  ("BIN/TITLE2.OVL", "Title2Function_059F4"): (164, 0)}


def member_input(version, group, path, assembly, rows):
    """Reassemble contiguous members around a PAL-specific replacement."""
    row = rows[0]
    start = row["group_offset"]
    size = sum(r["size"] for r in rows)
    extent, table = PREFIX_MEMBERS.get((row["file"], row["name"]), (size, 0))
    offsets = {m["name"]: off for m, off in overlays.member_offsets(group)}
    if size != extent or any(offsets[r["name"]] != r["group_offset"] for r in rows):
        raise ValueError("Unexpected PAL member extent")
    first = f"\t.ent\t{row['name']}\n"
    marker = f"\t.end\t{rows[-1]['name']}\n"
    if assembly.count(first) != 1 or assembly.count(marker) != 1:
        raise ValueError("Missing PAL group boundary")
    folder = joint.BUILD / version["build"] / Path(row["file"]).stem
    folder.mkdir(parents=True, exist_ok=True)
    source = folder / (row["name"] + ".s")
    output = source.with_suffix(".o")
    source.write_text(assembly[:assembly.index("\t.ent\t")] + assembly[assembly.index(first):assembly.index(marker) + len(marker)])
    with source.open("rb") as stream:
        mr.run_checked(["python3", "tools/maspsx_adapter.py",
                        f"--aspsx-version={group['manifest_data']['assembler_version']}", "--run-assembler",
                        *group["assembler_flags"], "-o", output.relative_to(mr.ROOT).as_posix()], stdin=stream)
    original, retained = joint.read_elf(path), joint.read_elf(output)
    raw, = [s["data"] for s in original["sections"] if s["name"] == ".text"]
    data, = [s["data"] for s in retained["sections"] if s["name"] == ".text"]
    expected = bytearray(raw[start:start+size])
    refs = []
    for sec, pos, kind, symbol in joint.main_roles.relocations(original):
        if sec == ".rel.text" and start <= pos < start + size:
            if start and not symbol:
                word, = struct.unpack_from("<I", expected, pos - start)
                if kind != 4 or not start <= (word & 0x3FFFFFF) * 4 < start + size:
                    raise ValueError("PAL member jump outside retained text")
                struct.pack_into("<I", expected, pos - start, word - start // 4)
            refs.append((sec, pos - start, kind, symbol))
        elif sec == ".rel.rodata" and table:
            refs.append((sec, pos, kind, symbol))
    if data[:size] != expected or any(data[size:]):
        raise ValueError(f"Changed {row['name']} code")
    if table:
        tables = [next(s["data"] for s in e["sections"] if s["name"] == ".rodata") for e in (original, retained)]
        if len(tables[0]) != table or tables[0] != tables[1]:
            raise ValueError("Changed PAL member switch")
    if [r for r in joint.main_roles.relocations(retained) if r[0] != ".rel.pdr"] != refs:
        raise ValueError(f"Changed {row['name']} relocations")
    constraints = {}
    group_base = int(row["link_address"], 16) - start
    local = {name: group_base + off for name, off in offsets.items()}
    for sec, pos, _, name in refs:
        if sec != ".rel.text" or not name:
            continue
        # Isolated member ledgers retain stale values for sibling references.
        caller, = [r for r in rows if r["group_offset"] <= pos + start < r["group_offset"] + r["size"]]
        address = local[name] if name in local else int(caller["group_linker_symbols"][name], 16)
        if constraints.setdefault(name, address) != address:
            raise ValueError(f"Conflicting PAL member reference: {name}")
    return output, constraints


def code_inputs(version, manifest, groups, banks, skips, files, pools):
    main = {source_units.key(g): g for g in groups
            if "versions" not in g or version["version"] in g["versions"]}
    owners = [u for u in pal_main.plan(version)[2] if u["recovered"] and "main_rdata" in u["categories"]]
    rows = report.ledger_for(version)["functions"] + report.overlay_ledger(version)["functions"]
    grouped = defaultdict(list)
    key = None
    for row in rows:
        file = row.get("file", "MAIN")
        if "group_linker_symbols" in row:
            source = file, source_units.key(row), row.get("manifest"), json.dumps(row.get("defines", {}), sort_keys=True)
            if (not row.get("group_member") or not key or key[:4] != source
                    or grouped[key][-1]["group_offset"] + grouped[key][-1]["size"] != row["group_offset"]):
                key = (*source, row.get("group_offset"))
        if key is None or key[:2] != (file, source_units.key(row)):
            raise ValueError(f"Orphan regional compiler member: {row['name']}")
        grouped[key].append(row)
    for (file, source, owner, defines, _), items in grouped.items():
        group = main[source] if file == "MAIN" else banks[owner, file, source, defines]
        member = items[0].get("group_member")
        expected = group["items"]
        if member:
            expected = [m for m, off in overlays.member_offsets(group)
                        if any(r["group_offset"] == off for r in items)]
            if any(a["group_offset"] + a["size"] != b["group_offset"] for a, b in zip(items, items[1:])):
                raise ValueError("Non-contiguous PAL compiler members")
        if ([(m["name"], m["size"]) for m in expected] != [(r["name"], r["size"]) for r in items]
                or version["version"] not in group.get("versions", [version["version"]])
                or group.get("defines", {}) != items[0].get("defines", {})):
            raise ValueError(f"Incorrect PAL compiler group: {source}")
        obj, assembly = mr.compile_object(group.get("manifest_data", manifest), group)
        units = []
        for row in items:
            address = int(row["address" if file == "MAIN" else "link_address"], 16)
            if file.startswith("LEVEL/"):
                address = files[file][0] + int(row["file_offset"], 16)
            if file == "MAIN" and any(a < address + row["size"] and address < z for a, z in skips):
                raise ValueError(f"Excluded MAIN range: {row['name']}")
            name = "core/" + row["name"] if file == "MAIN" else report.unit_name(file, row["name"])
            units.append(dict(name=name, function=row["name"], address=address, kind="code", file=file,
                              us_address=int(row["us_address"], 16) if row.get("us_address") else None,
                              size=row["size"], target_sha256=row["target_sha256"]))
        symbols = {**items[0]["group_linker_symbols"], **items[0].get("absolute_symbols", {})}
        constraints = {n: int(a, 16) for n, a in symbols.items()}
        if member:
            obj, constraints = member_input(version, group, obj, assembly, items)
        def local_data(elf):
            address = int(items[0]["rdata_address"], 16)
            base, image = files[file]
            return rodata(elf, address, units, owners if file == "MAIN" else [], image, base, pools[file])

        if file == "MAIN" and units[0]["function"] == "ParticleUpdateGlass":
            candidate = glass_input(obj, units, constraints, skips)
        else:
            candidate = joint.candidate(obj, units, constraints=constraints,
                                        regional_rodata=local_data if items[0].get("rdata_address") else None)
        if candidate:
            if any(candidate.exports.get(u["function"]) != u["address"] for u in units):
                raise ValueError(f"Incorrect regional function placement: {source}")
            yield file, candidate


def level_data(path, row, unit, base):
    # The isolated level compiler uses one nominal base. Only offsets survive.
    if row.get("external_symbols") or any(s["type"] in (4, 9) and s["size"]
                                          for s in joint.read_elf(path)["sections"]):
        raise ValueError(f"Unexpected level data relocation: {row['name']}")
    address = base + int(row["file_offset"], 16)
    obj = joint.candidate(path, [dict(unit, kind="data", address=address)], constraints={})
    expected = {name: address + int(value, 16) - int(row["address"], 16)
                for name, value in row["symbols"].items()}
    if not obj or obj.exports != expected:
        raise ValueError(f"Invalid level data exports: {row['name']}")
    return obj


def data_inputs(version, files):
    grouped = defaultdict(list)
    for row, block, _ in pal_main.rebuild(version, files["MAIN"][1]):
        if block is not None:
            grouped[row["source_path"]].append(dict(row, kind="data"))
    for source, units in grouped.items():
        path = pal_main.OUTPUT / version["version"] / Path(source).stem / "module.o"
        obj = joint.candidate(path, units)
        if obj:
            yield "MAIN", obj
    scopes, _ = report.report_scopes(version)
    for row, unit in pal_overlay_data.layout(version, scopes):
        if row["file"] not in files:
            continue
        match_overlay_data.compile_object(row)
        path = match_overlay_data.BUILD / row["name"] / (row["name"] + ".o")
        if row["file"].startswith("LEVEL/"):
            obj = level_data(path, row, unit, files[row["file"]][0])
        else:
            obj = joint.candidate(path, [dict(unit, kind="data", address=int(row["address"], 16))])
            if obj and row["name"] in ("TitleData_06498", "Title2Data_0BD68", "InitData_100F0",
                                       "MenuData_08D60", "Menu2Data_08888"):
                obj.units[0]["file"] = row["file"]
                shift = obj.start - {"TitleData_06498": 0x80156DE8, "Title2Data_0BD68": 0x8015C6B8,
                                     "MenuData_08D60": 0x8014F6B0, "Menu2Data_08888": 0x8014F1D8,
                                     "InitData_100F0": 0x8016EA68}[row["name"]]
                joint.export_data_fields([dict(obj.units[0], object=row["name"])], obj.exports, shift=shift)
        if obj:
            yield row["file"], obj


def bios_prefix(version, raw, module, addresses):
    regional_sdk.place_module(version, module)
    obj = regional_sdk.original_object(module, regional_sdk.library_dir())
    module["external_bindings"] = {name: hex(addresses[name]) for name in obj.xrefs.values()}
    regional_sdk.verify_object(module, obj, raw[2048:])
    pins, _, units = pal_main.plan(version)
    owners = {u["symbol"]: dict(u, address=hex(u["address"]),
                                linker_symbols=pins["symbols"].get(u["source_path"], {})) for u in units}
    low, _ = sdk_range()
    joint.main_sdk_private.verify_cd_bios(module, obj, raw[2048:], owners,
                                          code_range=(regional_sdk.sdk_address(version, low),
                                                      int(version["code_end_exclusive"], 16)))
    text = obj.sections[61442]
    return text.data[:1380], [p for p in text.patches if p[0] < 1380], obj.xrefs, obj.xdefs


def startup_bounds(version, objects):
    owners = {u["symbol"]: (u["address"], u["size"]) for obj in objects for u in obj.units
              if u["kind"] == "data" and obj.exports.get(u.get("symbol")) == u["address"]}
    dma, size = owners["CD_read_dma_mode"]
    clear = int(version["startup_bss"]["start"], 16)
    # PAL inserts the 32-byte COUNTER before SNMAIN's first word.
    if (size != 236 + 32 + 4 or owners["D_8011FC70"] != (dma + size, 4)
            or owners["D_8011FC74"] != (dma + size + 4, 28)
            or owners["D_801221D4"] != (clear - 4, 4)):
        raise ValueError("Incorrect PAL SNMAIN storage")
    owner, = [obj for obj in objects if "CD_read_dma_mode" in obj.exports]
    if owner.exports["snConstructed"] != dma + 236:
        raise ValueError("Unexpected SNMAIN field offset")
    owner.exports["snConstructed"] = dma + size - 4
    return {"snClearStart": (clear, "D_801221D4 + 4"),
            "snCtors": (clear, "ADDR(.ctors)"),
            "snCtorCount": (0, "SIZEOF(.ctors) / 4")}


def sdk_inputs(version, raw, runtime, objects, routines, counter, bounds):
    rows = regional_sdk.rows(version)
    manifest = joint.match_sdk.load_manifest()
    original = {r["name"]: int(r["address"], 16) for r in manifest["functions"]}
    approved = json.loads((mr.ROOT / "config/sdk_link_exports.json").read_text())["symbols"]
    tags = joint.sdk_tags.verify(raw, rows, tags=regional_sdk.tags(version), routines=routines)
    signatures = {r["sdk_tag"]: dict(r, kind="data") for r in regional_sdk.tag_rows(version)}
    addresses = {k: a for k, (a, _) in runtime.items()}
    addresses.update({k: a for obj in objects for k, a in obj.exports.items()})
    addresses.update({r["symbol"]: int(r["address"], 16) for r in rows})
    addresses.update({k: a for k, (a, _) in bounds.items()})
    addresses["_gp"] = int(version["runtime_gp"], 16)
    # PAL moved COUNTER's initialized section inside the expanded CD data owner.
    offset = addresses["CD_read_dma_mode"] + 0x8C - int(version["load_address"], 16) + 2048
    if len(counter) != 32 or raw[offset:offset+32] != counter or raw.count(counter) != 1:
        raise ValueError("Unexpected PAL COUNTER storage")
    output = joint.BUILD / version["build"] / "sdk"
    output.mkdir(parents=True, exist_ok=True)
    lib = Path(os.environ["SF_PSYQ_LIB"])
    joint.check_startup_sections(lib)
    keys = {(r["name"], int(r["address"], 16)): r["name"] for r in rows}
    pad, = [o for o in objects if "padIntFunc" in o.exports]
    joint.check_pad_data(pad.units, raw, lib, path=pad.path,
                         start_address=regional_sdk.data_address(version, 0x80121038))
    placements = {a: regional_sdk.data_address(version, a) for a in (0x8011FE08, 0x8011FB6C, 0x80121008)}
    callbacks, _, _ = joint.padif_input(rows, keys, addresses, raw, lib, output=output, placements=placements,
                                       start=regional_sdk.sdk_address(version, 0x80109908))
    if pad.imports != callbacks[0].exports:
        raise ValueError("Incorrect PAL controller callback table")
    yield from callbacks
    modules, _ = joint.main_sdk_private.validate_private_modules(manifest)
    cdread = modules["LIBCD.LIB", "CDREAD"]
    regional_sdk.place_module(version, cdread)
    gpu, _, _ = joint.gpu_input(rows, keys, addresses, raw, lib, output=output,
                                start=addresses["ResetGraph"])
    cd, _, _ = joint.cdread_input(rows, keys, addresses, raw, lib, output=output,
                                  start=addresses["CDREAD.text+0x0"], pal_module=cdread)
    yield from gpu
    yield from cd
    addresses["BIOS_text_0000"] = addresses["BIOS.text+0x0"]
    for row in rows:
        if row["source_path"].endswith(".c"):
            rebuilt = joint.match_sdk.rebuild_sources({"functions": [row]}, output)
            path = output / Path(row["source_path"]).stem / "module.o"
            unit = dict(row, name="core/" + row["name"], address=int(row["address"], 16), kind="code", sdk=True)
            obj = joint.candidate(path, [unit], constraints={n: int(v, 16) for n, v in row["linker_symbols"].items()})
            if not obj or mr.sha(rebuilt[row["name"]]) != row["target_sha256"]:
                raise ValueError(f"Incorrect regional SDK source: {row['name']}")
            yield obj
            continue
        if row["name"] == "BIOS_text_0000":
            row = dict(row, symbol=row["name"])
            routine = bios_prefix(version, raw, modules[joint.main_sdk_private.CD_BIOS], addresses)
        elif "object_text_offset" in row or "module" not in row:
            continue
        else:
            routine = routines[row["library"], row["module"], row["symbol"]]
        name = row["symbol"]
        start = int(row["address"], 16)
        if name in ("__main", "__SN_ENTRY_POINT"):
            payload, relocs = joint.startup_object(row, routine)
        elif name in approved:
            payload, relocs = joint.sdk_payload(row, routine), []
        elif name in joint.SDK_REFERENCES or name in joint.SDK_CALLS or name == "GetRCnt":
            payload, relocs = joint.sdk_object(row, routine, pal_counter=True)
        else:
            continue
        required = {symbol for _, _, symbol in relocs if symbol != name}
        if not required <= addresses.keys():
            continue
        path = output / f"{start:X}.o"
        # The source tables retain US label spellings, not US placements.
        labels = [(f"L_{original[row['name']] + offset:X}", offset) for offset in joint.SDK_LABELS.get(name, ())]
        signature = tags.get(name, b"")
        joint.write_sdk_member(path, name, payload, relocs, labels, signature)
        units = [signatures[name]] if signature else []
        units.append(dict(row, name="core/" + row["name"], address=start, kind="code", sdk=True))
        exports = {name: start, **{n: start + off for n, off in labels}}
        yield joint.Object(path, ".text", start - len(signature), len(payload) + len(signature),
                           units, exports, {n: addresses[n] for n in required})


def measure(credited, units):
    remaining = set(credited)
    totals = dict(code=0, functions=0, data=0)
    for unit in units:
        name = unit["name"]
        if name not in remaining:
            continue
        row = credited[name]
        kind = row["kind"]
        if (name.startswith(("level_script/", "OBJ_SCEN.BNR:"))
                or int(unit["measures"].get("matched_" + kind, 0)) != row["size"]):
            raise ValueError(f"Invalid regional joint credit: {name}")
        totals[kind] += row["size"]
        totals["functions"] += kind == "code"
        remaining.remove(name)
    if remaining or not all(totals.values()):
        raise ValueError(f"Missing regional joint units: {sorted(remaining)}")
    return totals


def packed_units(version, disc_root, files, resident, init):
    scopes, _ = report.report_scopes(version)
    payloads = report.report_payloads(disc_root, version["build"])
    ledger = report.ledger_for(version)
    rows = report.regional_bnr_rows(version, scopes)
    report.verify_bnr_references(version, ledger, files["MAIN"][1], rows, files["BIN/INIT.OVL"][1], payloads)
    originals = {m["name"]: m for m in report.bnr_modules()}
    modules, units, images = [], [], {}
    for scope in scopes:
        if "module" not in scope:
            continue
        module = originals[scope["module"]]
        file = scope["file"]
        payload = payloads[scope["module"], scope["file_sha256"]]
        if module.get("inherited_code"):
            report.inherited_scen.verify_payload(module, payload)
            continue
        functions = [r for r in rows if r["file"] == file]
        if (not functions or file != module["file"] or file in images
                or mr.sha(payload[:int(scope["code_end"], 16)]) != scope["code_sha256"]):
            raise ValueError(f"Unexpected packed module layout: {file}")
        modules.append(dict(module, functions=functions, file_sha256=scope["file_sha256"]))
        images[file] = payload
        for row in functions:
            units.append(dict(row, kind="code", name=report.unit_name(file, row["name"]),
                              function=row["name"], offset=row["file_offset"], recovered=True))
    for row, unit in pal_overlay_data.layout(version, scopes):
        if row["file"] in images:
            match_overlay_data.compile_object(row)
            units.append(dict(unit, file=row["file"], offset=int(row["file_offset"], 16),
                              kind="data", object=row["name"], recovered=True))
    stop, = [int(r["address"], 16) for r in ledger["functions"] if r["name"] == "ElevatorDoorStopCheck"]
    sound, = [int(r["address"], 16) for r in pal_main.definitions(version) if r["name"] == "mVehicleEngineSndData"]
    linked = link_bnr.link_banks(images, mr.ROOT / "local/build", resident, init, modules, units,
                                 text_root=mr.BUILD / version["version"] / "bnr",
                                 prefix=version["build"] + "_", gp=int(version["runtime_gp"], 16),
                                 provider_addresses=dict(stop_address=stop, sound_address=sound,
                                                         bss_shift=int(version["startup_bss"]["start"], 16) - 0x801221D8))
    for unit in units:
        if unit["name"] in linked:
            yield unit["name"], dict(file=unit["file"], offset=hex(unit["offset"]), kind=unit["kind"],
                                     size=unit["size"], sha256=unit["target_sha256"])


def private_archive(version, raw, skips):
    end = regional_sdk.sdk_address(version, 0x800F2980)
    start, = [a for a, stop in skips if stop == end]
    pins = json.loads(pal_scope.SCOPES.read_text())[version["version"]]
    span = dict(start=hex(start), end=hex(end), size=end - start, sha256=pins["archive_sha256"])
    objects, _ = joint.cas_link.private_inputs(raw, joint.BUILD / version["build"] / "private",
                                               span=span, first_count=38 if version["build"] == "pal-g" else 37)
    base = int(version["load_address"], 16) - 2048
    archive = raw[start-base:end-base]
    exports = {name: address for obj in objects for name, address in obj.exports.items()}
    for name, identity in (("gXAScenes1", b"1NCS\\SCENES1;1\0"), ("gXAScenes2", b"2NCS/SCENE2;1\0"),
                           ("gXATrash", b"HSRT/TRASH;1\0")):
        if archive.count(identity) != 1 or start + archive.index(identity) != exports[name]:
            raise ValueError(f"Incorrect PAL XA identity: {name}")
    return objects


def movie_inputs(version, objects, base, image, scopes, main, runtime):
    movie = report.pal_movie
    plan = movie.layout(version)
    output = joint.BUILD / version["build"] / "sdk"
    for module in plan["modules"]:
        module["target_file_sha256"] = scopes[movie.FILE]["file_sha256"]
    pins = {r["name"]: r for r in movie.rows(version, scopes.values())}
    units = []
    split = []
    for row in plan["functions"]:
        parts = []
        offset = int(row["target_file_offset"], 16)
        for name, delta, size in movie.pieces(row):
            pin = pins[name]
            if (int(pin["file_offset"], 16) != offset + delta or pin["size"] != size
                    or mr.sha(image[offset+delta:offset+delta+size]) != pin["target_sha256"]):
                raise ValueError(f"Incorrect PAL MOVIE SDK span: {name}")
            parts.append(dict(name=report.unit_name(movie.FILE, name), file=movie.FILE, function=name,
                              address=base + offset + delta, offset=offset + delta, size=size, kind="code",
                              sdk=True, recovered=True, target_sha256=pin["target_sha256"]))
        # The retained SDK export includes the C getter. Verify the original
        # member as a whole, then credit only its two separately pinned parts.
        row["target_sha256"] = mr.sha(image[offset:offset+row["size"]])
        if len(parts) == 2:
            split.append(parts)
        units.append(dict(parts[0], function=row["name"], size=row["size"], target_sha256=row["target_sha256"]))
    (before, after), = split
    getter, = [o for o in objects if "movieGetPointedWordGuess" in o.exports]
    resident = {n: a for obj in main for n, a in obj.exports.items()}
    press, decoder, _, _ = joint.movie_press_link.inputs(
        objects, base, image, resident, units, manifest=plan, output_dir=output, split=(before, getter, after))
    cards, _, _ = joint.movie_card_inputs(units, base, True, manifest=plan, output_dir=output)
    members, _, _, wrappers = joint.movie_card_members(
        units, base, True, resident, manifest=plan, output_dir=output, runtime=runtime)
    callback, = [o for o in objects if "MemCardAcceptCallback" in o.exports]
    objects = [o for o in objects if o is not callback]
    resident.update({n: a for obj in cards for n, a in obj.exports.items()})
    events, callbacks, _ = joint.movie_card_events.inputs(
        units, base, image, resident, objects, manifest=plan, output_dir=output, callback=callback)
    return objects + press + cards + members + events, {**decoder, **callbacks, **wrappers}


def display_views(main, image, localized):
    base, raw = image
    color, = [o for o in main if "EGSDisplayPointColor" in o.exports]
    light = color.start + 584
    if (color.size != 612 or color.exports["EGSDisplayPointColor"] != color.start
            or raw[light-base:light-base+28] != bytes(28)):
        raise ValueError("Incorrect PAL flat light owner")
    for name, site in (("EGSDisplayFindHMDBoneNormalFacing", 0x19C),
                       ("EGSDisplayFindAnimBoneVertexNearAndFacing", 0x230)):
        obj, = [o for o in main if name in o.exports]
        joint.message_link.require(obj, "ram_8001C434", light, [(site, 5), (site + 4, 6)])
        text, refs = arena.relocations(obj)
        if ((site + 8, 4, "GsSetFlatLight") not in refs or struct.unpack_from("<4I", text, site) !=
                (0x3C050000, 0x24A50000, 0x0C000000, 0x24040002)):
            raise ValueError("Incorrect PAL flat light consumer")
    result = {"ram_8001C434": (light, "EGSDisplayPointColor + 584")}
    sector, = [o for o in main if "EGSDisplaySortSector" in o.exports]
    if sector.size != 6308 or sector.exports["EGSDisplaySortSector"] != sector.start:
        raise ValueError("Incorrect PAL sector assembly extent")
    for role, delta, site in (("ram_8001EDCC", 0xD50, 0x2C), ("ram_8001E0B8", 0x3C, 0x4C)):
        joint.message_link.require(sector, role, sector.start + delta, [(site, 5), (site + 4, 6)])
        result[role] = sector.start + delta, f"EGSDisplaySortSector + {delta}"
    joint.message_link.require(sector, "ram_8001132C", 0x8001132C, [(0x44, 5), (0x48, 6)])
    saved, = [u for o in main for u in o.units if u.get("symbol") == "D_80121AFC"]
    counter, = [u for o in main for u in o.units if u.get("symbol") == "palGpBeforeIdentity"]
    if saved["size"] != 6 or counter["size"] != 4:
        raise ValueError("Incorrect PAL device state extent")
    protected, = [o for o in main if "EGSDeviceProtectedCall" in o.exports]
    wait, = [o for o in main if "palWaitForScanlines" in o.exports]
    joint.message_link.require(protected, "ram_80121B00", saved["address"] + 4,
                               [(0x130, 5), (0x134, 6), (0x13C, 5), (0x140, 6)])
    joint.message_link.require(wait, "palLastCounter", counter["address"], [(0x18, 7), (0x54, 7)])
    result["ram_80121B00"] = saved["address"] + 4, "D_80121AFC + 4"
    if localized:
        atlas, = [u for o in main for u in o.units if u.get("symbol") == "palAtlasParams"]
        camera = atlas["address"] + 36
        if atlas["size"] != 52 or raw[camera-base:camera-base+16] != bytes(16):
            raise ValueError("Incorrect PAL text camera field")
        obj, = [o for o in main if "TextInitialize" in o.exports]
        joint.message_link.require(obj, "sf3_text_camera_defaults", camera, [(0x10, 5), (0x14, 6)])
        text, _ = arena.relocations(obj)
        if (struct.unpack_from("<5I", text, 0x10) != (0x3C060000, 0x24C60000, 0x8CC20000, 0x8CC30004, 0x8CC50008)
                or struct.unpack_from("<I", text, 0x30)[0] != 0x8CC2000C):
            raise ValueError("Incorrect PAL text camera loads")
        result["sf3_text_camera_defaults"] = camera, "palAtlasParams + 36"
    return result


def mission_inputs(objects, files, runtime):
    missions = {bank: objects[f"LEVEL/{bank}.OVL"] for bank in levels.BANKS}
    base = files["BIN/TITLE.OVL"][0]
    if any(files[f"LEVEL/{bank}.OVL"][0] != base for bank in missions):
        raise ValueError("Inconsistent PAL level load addresses")
    init_base, image = files["BIN/INIT.OVL"]
    entries = levels.candidates(objects["BIN/INIT.OVL"], missions, level_base=base,
                                init_base=init_base, prefix="LEVEL/")
    # The complete INIT table must match the retail pointers before linking.
    manifest = json.loads((mr.ROOT / "config/level_overlay_functions.json").read_text())
    callbacks = dict(entries.values())
    for name, slots in manifest["runtime_evidence"]["init_callback_slots"].items():
        if any(struct.unpack_from("<I", image, 0x48 + i * 4)[0] != callbacks[name] for i in slots):
            raise ValueError(f"Incorrect PAL INIT callback: {name}")
    main = objects["MAIN"]
    placements = {u["function"]: u["address"] for obj in main for u in obj.units if u.get("function")}
    placements.update({u["symbol"]: u["address"] for obj in main for u in obj.units
                       if u.get("symbol") in joint.message_link.RESIDENT})
    joint.message_link.check(main, objects["BIN/INIT.OVL"], placements=placements, init_shift=init_base - 0x8015E978)
    placements["gMultiPlayerFlag"] = runtime["gMultiPlayerFlag"][0]
    arena_entries = {r["name"]: base + r["file_offset"] for r in manifest["functions"]
                     if r["module"] == "ARENA1.OVL" and r["name"] in arena.ENTRIES}
    joint.check_mission_imports(main, placements=placements, level_base=base)
    arena.check_main(main, placements=placements, entries=arena_entries)
    arena.check(missions["ARENA1"], runtime, entries=arena_entries, file="LEVEL/ARENA1.OVL",
                setter_address=placements["InterfaceSetDoneCallback"],
                bss_shift=runtime["gPlayerInfo"][0] - joint.RUNTIME["gPlayerInfo"][0])
    joint.jungle3_bindings.check(missions["JUNGLE3"], base=base)
    return missions, entries, arena_entries, placements


def stream_roles(main, folder):
    # The PAL data source retains US labels. The last word in this sequence
    # belongs to the PAL frame loop, not to the HOG file service.
    roles = {
        "gEndOfStreamCallback": "palGpAfterStreaming",
        "sf3_file_error_callback": "D_80121B48",
        "sf3_fog_file_pointer": "sf3_file_error_callback",
        "sf3_fog_header": "sf3_fog_file_pointer",
        "sf3_files_initialized": "sf3_fog_header",
        "sf3_hog_name_sentinel": "sf3_files_initialized",
        "palFrameVSync": "sf3_hog_name_sentinel",
    }
    data, = [o for o in main if "palGpAfterStreaming" in o.exports]
    words = {u["symbol"]: u["address"] for u in data.units if u["size"] == 4}
    for obj in main:
        changes = {n: roles[n] for n in obj.imports.keys() & roles.keys()}
        if not changes:
            yield obj
            continue
        elf = joint.read_elf(obj.path)
        refs = joint.main_roles.relocations(elf)
        for name, owner in changes.items():
            uses = [(s, k) for s, _, k, n in refs if n == name]
            if (not uses or set(uses) != {(".rel.text", 7)} or obj.imports[name] != words[owner]
                    or data.exports.get(owner) != words[owner]
                    or [s["section"] for s in elf["symbols"] if s["name"] == name] != [0]):
                raise ValueError(f"Invalid PAL file state reference: {name}")
        yield joint.main_roles.rename_imports(obj, elf, changes, folder)


def qualify_roles(objects, files, runtime, build):
    folder = joint.BUILD / build / "roles"
    shift = runtime["gPlayerInfo"][0] - joint.RUNTIME["gPlayerInfo"][0]
    placements = {u["us_address"]: u["address"] for obj in objects["MAIN"] for u in obj.units
                  if u.get("us_address") and u["address"] == obj.start}
    main = joint.main_roles.qualify(objects["MAIN"], folder, placements=placements, storage_shift=shift)
    main = joint.pickup_link.qualify(main, runtime, folder, placements=placements)
    data = {n: a for obj in main for n, a in obj.exports.items()}
    placements.update({joint.RUNTIME[n][0]: runtime[n][0] for n in ("gWeaponInfo", "gCASActionList", "D_80122314")})
    placements.update({0x80110A54: data["iCallback_80110A54"], 0x80115ED8: data["gCASFuncList"],
                       0x80115F34: data["gCASAnimCBList"], 0x80115FC8: data["D_80115FC8"],
                       0x80115EE4: data["gCASDepCallbacks"], 0x80115F40: data["gCASAnimCallbackList"],
                       0x8010CA28: data["D_8010CA28"], 0x80132FA4: runtime["gWeaponInfo"][0] + 29 * 36 + 32})
    main = joint.cas_link.qualify(main, runtime, folder, placements=placements)
    objects["MAIN"] = list(stream_roles(main, folder))
    init = "BIN/INIT.OVL"
    init_shift = files[init][0] - 0x8015E978
    # Unlike the player records, BEAM's initialized table follows the GP layout.
    table, = [obj.exports["InitGlobal_80121BFC"] for obj in main if "InitGlobal_80121BFC" in obj.exports]
    objects[init] = joint.main_roles.qualify(objects[init], folder, init=True, init_shift=init_shift,
                                             storage_shift=shift, object_table=table)
    objects[init] = joint.init_player_bindings.qualify(
        objects[init], objects["MAIN"], runtime, folder, init_shift=init_shift, storage_shift=shift,
        hmd_start=placements[0x8001B10C])


def standalone_inputs(objects, files, layouts, build):
    bindings = joint.standalone_link_bindings
    runtime, fields, _ = layouts["BIN/TITLE.OVL"]
    alternate = layouts["BIN/TITLE2.OVL"][0]
    base, image = files["BIN/TITLE.OVL"]
    cursor = base + len(image)
    for name, (_, size) in sorted(bindings.TITLE_RUNTIME_TAIL.items(), key=lambda pair: pair[1]):
        address, extent = alternate[name]
        if not (0 < size <= extent and cursor <= address and address + size <= files["BIN/INIT.OVL"][0]):
            raise ValueError("Incorrect PAL shared TITLE storage")
        runtime[name] = address, size
        cursor = address + size
    original = {**joint.OVERLAY_RUNTIME["TITLE"], **bindings.TITLE_RUNTIME_TAIL}
    fields.update(bindings.title_fields(original))
    fields.update(bindings.query_text_fields("TITLE", original))
    fragments = {}
    for bank in joint.standalone_rodata.TABLES:
        file = f"BIN/{bank}.OVL"
        output = joint.BUILD / build / bank
        output.mkdir(parents=True, exist_ok=True)
        placements = {n: a for f in ("MAIN", file) for o in objects[f] for n, a in o.exports.items()}
        objects[file], fragments[file] = joint.standalone_rodata.prepare(
            bank, objects[file], regional_base=files[file][0], placements=placements, output=output)
    return fragments


TITLE_CALLS = {
    "TITLE": (("sf3_save_screen_default", "TitleSaveScreen", 0x6428, 0x3C),
              ("AnimateTitleMode", "TitleFunction_00944", 0x944, 0x48)),
    "TITLE2": (("sf3_save_screen_selected", "Title2Function_09680", 0x9660, 0x2C),
               ("AnimateAltTitleMode", "Title2Function_017F4", 0x17F4, 0x5C)),
}


def menu_inputs(objects, layouts, version):
    for bank in ("MENU", "MENU2"):
        file = f"BIN/{bank}.OVL"
        group = objects[file]
        runtime, fields, aliases = layouts[file]
        offsets = {int(r["link_address"], 16): int(r["us_file_offset"], 16)
                   for r in report.overlay_ledger(version)["functions"] if r["file"] == file}
        callbacks = joint.title_leave.mode_callbacks(group, bank, offsets=offsets)
        layouts[file] = runtime, fields, {**aliases, **callbacks}

    # PAL stores volume channel 2 and stereo in the two halves of one word.
    group = objects["BIN/MENU.OVL"]
    word = "D_8014F6D0"
    owner, = [o for o in group if word in o.exports]
    start = owner.exports[word]
    if owner.exports.get("D_8014F6D4") != start + 4:
        raise ValueError("Incorrect PAL audio word extent")
    owner.exports.update(palSavedVolume2=start, palSavedStereo=start + 2)
    views = {"palSavedVolume2": (word, 0), "palSavedStereo": (word, 2)}
    folder = joint.BUILD / version["build"] / "roles"
    for index, obj in enumerate(group):
        if obj is owner:
            group[index] = replace(owner, module_fields=views)
        elif word in obj.imports:
            if obj.imports[word] != start + 2 or obj.imports.get("palSavedVolume2") != start:
                raise ValueError("Incorrect PAL menu audio fields")
            group[index] = joint.main_roles.rename_imports(obj, joint.read_elf(obj.path),
                                                            {word: "palSavedStereo"}, folder)


def title_inputs(objects, files, layouts, version):
    main = objects["MAIN"]
    resident = {n: a for obj in main for n, a in obj.exports.items()}
    movie = {n: a for obj in objects["BIN/MOVIE.OVL"] for n, a in obj.exports.items()}
    shift = files["BIN/MOVIE.OVL"][0] - 0x80146950
    tail = files["BIN/INIT.OVL"][0] - 0x8015E978
    folder = joint.BUILD / version["build"] / "roles"
    services = joint.title_card_start.services(movie, shift=shift)
    edges = {}
    for bank, calls in TITLE_CALLS.items():
        file = f"BIN/{bank}.OVL"
        base = files[file][0]
        if base != 0x80150950 + shift or tail != shift - 32:
            raise ValueError("Unexpected PAL title placement")
        runtime, fields, aliases = layouts[file]
        group = joint.title_card_start.qualify(
            bank, objects[file], services, shift=shift, tail_shift=tail,
            allocator=resident["EGSDisplayPacketAreaMalloc"], output_dir=folder)
        if bank == "TITLE":
            group = joint.main_roles.qualify(group, folder, title=True, storage_shift=shift,
                                             placements={a: a + shift for a in (0x80152408, 0x801564B4)})
            fields.update(joint.title_save_fields.corners(bank, group, runtime, shift=shift, tail_shift=tail))
        else:
            offsets = {int(r["link_address"], 16): int(r["us_file_offset"], 16)
                       for r in report.overlay_ledger(version)["functions"] if r["file"] == file}
            aliases = {**aliases, **joint.title_leave.mode_callbacks(group, offsets=offsets)}
            layouts[file] = runtime, fields, aliases
        objects[file] = joint.title_leave.prepare(bank, group, group, runtime, shift=shift,
                                                  data_shift=shift if bank == "TITLE" else tail, resident=resident)
        for role, owner, offset, site in calls:
            caller, = [o for o in main if role in o.imports]
            joint.message_link.entry(group, owner, base + offset, bank)
            name = "SysSaveScreen" if role.startswith("sf3_") else "iAnimateTitle"
            if name not in caller.exports:
                raise ValueError(f"Wrong PAL title entry: {role}")
            joint.message_link.require(caller, role, base + offset, [(site, 4)])
            edges[role] = base + offset
        if runtime["mData"] != (joint.title_card_start.PACKET_SLOT + tail, 4):
            raise ValueError("Incorrect shared title packet slot")
    sort, = [o for o in main if "iEGSDisplaySort" in o.exports]
    edges["irPacketBase"] = joint.title_card_start.PACKET_SLOT + tail
    joint.message_link.require(sort, "irPacketBase", edges["irPacketBase"], [(0x184, 5), (0x188, 6)])
    return edges


def bank_closure(objects, files, layouts, providers, gp, bank_edges):
    runtime, _, aliases = layouts["MAIN"]
    missions, entries, arena_entries, placements = mission_inputs(objects, files, runtime)
    init_file = "BIN/INIT.OVL"
    storage = joint.runtime_symbols(*layouts[init_file][:2])
    # All participating banks must now survive their final links. No partial
    # INIT literals or stand-ins are permitted if a reverse provider is lost.
    callbacks = dict(entries.values())
    reverse = joint.init_imports(
        objects["MAIN"], objects[init_file], providers, aliases, missions["AFRICA2"], missions["ARENA1"],
        gp=gp, init_storage=storage, level_entries=callbacks, arena_entries=arena_entries,
        playback=bank_edges, boulder=files["LEVEL/AFRICA2.OVL"][0] + 0x48)
    return {**reverse, **bank_edges}, callbacks, entries, arena_entries, placements


def build(version, root, manifest, groups, banks, routines, counter, disc_root):
    files, skips = images(version, root)
    scopes = {s["file"]: s for s in report.overlay_scope(version)}
    original = json.loads(match_overlay_data.MANIFEST.read_text())["files"]
    objects = defaultdict(list)
    pools = defaultdict(dict)
    for file, obj in code_inputs(version, manifest, groups, banks, skips, files, pools):
        objects[file].append(obj)
    for file, obj in data_inputs(version, files):
        objects[file].append(obj)
    gp = int(version["runtime_gp"], 16)
    bounds = boundaries(version, files)
    bounds.update(texture_boundaries(*files["MAIN"], bounds["gINTRFACEHog"][0]))
    layouts = {f: overlay_layout(scopes[f], original.get(f), base, image)
               for f, (base, image) in files.items() if f != "MAIN"}
    runtime, fields, aliases = layouts["MAIN"] = main_layout(version, skips, objects["MAIN"])
    aliases.update(ram_8001132C="_Patch1", palLastCounter="palGpBeforeIdentity")
    qualify_roles(objects, files, runtime, version["build"])
    bounds.update(startup_bounds(version, objects["MAIN"]))
    bounds.update(display_views(objects["MAIN"], files["MAIN"], version["build"] != "pal-e"))
    vlc, = [u for obj in objects["MAIN"] for u in obj.units if u.get("symbol") == "transformBeforeSet"]
    if vlc["size"] != 332:
        raise ValueError("Incorrect PAL VLC table extent")
    for name, offset in (("ram_80119C3C", 60), ("ram_80119D14", 276), ("ram_80119D18", 280)):
        bounds[name] = vlc["address"] + offset, f"transformBeforeSet + {offset}"
    objects["MAIN"].extend(sdk_inputs(version, files["MAIN"][1], runtime, objects["MAIN"], routines, counter, bounds))
    archive = private_archive(version, files["MAIN"][1], skips)
    objects["MAIN"].extend(archive)
    providers = joint.runtime_symbols(runtime, fields)
    providers.update({name: address for name, (address, _) in bounds.items()})
    callers = {r["name"]: int(r["address"], 16) for r in report.ledger_for(version)["functions"]}
    movie = "BIN/MOVIE.OVL"
    objects[movie], decoder = movie_inputs(version, objects[movie], *files[movie], scopes, objects["MAIN"],
                                           layouts[movie][0])
    playback = joint.playback_imports(objects["MAIN"], objects[movie], callers=callers, movie_base=files[movie][0])
    fragments = standalone_inputs(objects, files, layouts, version["build"])
    menu_inputs(objects, layouts, version)
    title = title_inputs(objects, files, layouts, version)
    cache = files[movie][0]

    def loop_edges(file, exports):
        edges = joint.loop_imports(objects["MAIN"], Path(file).stem, objects[file], exports,
                                   pal_cache=cache, loop_start=callers["MainLoop"])
        if file == movie:
            edges.update(joint.controller_import(objects["MAIN"], exports,
                                                start=callers["EGSDeviceControllerInit"], movie_base=cache))
        return edges

    loop = {}
    bank_edges = {**playback, **title}
    for file in ("BIN/TITLE.OVL", "BIN/TITLE2.OVL", "BIN/MENU.OVL", "BIN/MENU2.OVL", movie, "BIN/INIT.OVL"):
        exports = {n: a for o in objects[file] for n, a in o.exports.items()}
        exports.update(joint.runtime_symbols(*layouts[file][:2]))
        exports.update({n: exports[owner] for n, owner in layouts[file][2].items() if owner in exports})
        loop[file] = loop_edges(file, exports)
        bank_edges.update(loop[file])
    reverse, callbacks, entries, arena_entries, placements = bank_closure(
        objects, files, layouts, providers, gp, bank_edges)
    mission_exports = {}
    resident = reverse
    movie_exports = {}
    init = {}
    credited = {}
    for file, (base, image) in files.items():
        bank = Path(file).stem
        imports = resident
        if bank == "INIT":
            imports = {**resident, **callbacks}
        elif bank in ("TITLE", "TITLE2"):
            shift = files[movie][0] - 0x80146950
            services = joint.title_card_start.services(movie_exports, shift=shift)
            imports = {**resident, **services}
            if bank == "TITLE":
                imports.update(joint.title_card_start.playback(objects[file], movie_exports, shift=shift))
        elif bank == "AFRICA2":
            imports = {**resident, **{n: a for n, a in init.items() if n in joint.AFRICA2_INIT}}
        names, exports = joint.link(version["build"] + "_" + bank, objects[file], imports,
                                    image, base, bounds if file == "MAIN" else None, gp=gp,
                                    regional_layout=layouts[file], pools=pools[file],
                                    regional_fragments=fragments.get(file, ()))
        if file in loop and loop_edges(file, exports) != loop[file]:
            raise ValueError(f"Missing PAL loop provider: {file}")
        if file == "MAIN":
            resident = exports
            if not {"__main", "__SN_ENTRY_POINT", "main", "MainLoop"} <= exports.keys():
                raise ValueError("Missing PAL startup or main loop")
            if any(obj.units or exports.get(n) != obj.start for obj in archive for n in obj.exports):
                raise ValueError("Incorrect PAL private archive ownership")
        elif bank == "INIT":
            init = exports
            for role in reverse.keys() & joint.INIT_IMPORTS.keys():
                if init.get(joint.INIT_IMPORTS[role]) != reverse[role]:
                    raise ValueError(f"Unresolved PAL INIT provider: {role}")
        elif bank == "MOVIE":
            movie_exports = exports
            joint.check_playback_exports(playback, exports)
            joint.check_playback_exports(decoder, exports)
            if "movieGetPointedWordGuess" not in exports:
                raise ValueError("Missing PAL MOVIE getter")
        elif bank in entries:
            mission_exports[bank] = exports
        elif bank in TITLE_CALLS:
            if (exports.get("mData") != title["irPacketBase"] or "iTitleStart" not in exports
                    or any(exports.get(owner) != title[role] for role, owner, _, _ in TITLE_CALLS[bank])):
                raise ValueError(f"Missing PAL {bank} reverse provider")
        records = {}
        for obj in objects[file]:
            for u in obj.units:
                if u["name"] in records:
                    raise ValueError(f"Duplicate PAL object unit: {u['name']}")
                records[u["name"]] = u
        for part in [*fragments.get(file, ()), *(o.table for o in objects[file] if o.table and o.table.owner)]:
            records.setdefault(part.owner["name"], part.owner)
        for name in names:
            u = records[name]
            if name in credited:
                raise ValueError(f"Duplicate joint credit: {name}")
            credited[name] = dict(file=file, address=hex(u["address"]), kind=u["kind"],
                                  size=u["size"], sha256=u["target_sha256"])
    joint.message_link.verify_final(resident, init, placements=placements, init_shift=files["BIN/INIT.OVL"][0] - 0x8015E978)
    if levels.imports(entries, mission_exports) != callbacks or init.get("D_8015E9C0") != files["BIN/INIT.OVL"][0] + 0x48:
        raise ValueError("Unresolved PAL level callbacks")
    if "D_80150998" in reverse and mission_exports["AFRICA2"].get(joint.BOULDER) != reverse["D_80150998"]:
        raise ValueError("Unresolved PAL AFRICA2 dispatch")
    arena.verify_final(reverse, mission_exports["ARENA1"], entries=arena_entries)
    if disc_root:
        for name, unit in packed_units(version, disc_root, files, resident, init):
            if name in credited:
                raise ValueError(f"Duplicate packed credit: {name}")
            credited[name] = unit
    baseline = json.loads((report.PROGRESS / version["version"] / "report.json").read_text())
    totals = measure(credited, baseline["units"])
    expected = {u["name"] for u in baseline["units"]
                if not u["name"].startswith("level_script/")
                and u["name"] != "main_data/rdata/unrecovered_camera_range"
                and "overlay_obj_scen" not in u["metadata"]["progress_categories"]
                and (disc_root or not any(c.startswith("overlay_obj_") for c in u["metadata"]["progress_categories"]))}
    if expected != credited.keys():
        raise ValueError(f"Incorrect PAL native inventory: {sorted(expected ^ credited.keys())}")
    output = mr.BUILD / version["version"]
    output.mkdir(parents=True, exist_ok=True)
    (output / "joint.json").write_text(json.dumps(dict(version=version["version"], totals=totals,
                                                      units=credited), indent=1, sort_keys=True) + "\n")
    print(version["version"], totals, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    parser.add_argument("--disc-root", type=Path, help="Include packed modules after report_regional.py --build-bnr")
    parser.add_argument("--version", action="append")
    args = parser.parse_args()
    versions = report.select(args.version)
    if args.version and set(args.version) != {v["version"] for v in versions}:
        parser.error("Unknown PAL version")
    manifest, groups = mr.us_groups()
    banks = {overlays.gkey(g): g for g in overlays.groups()}
    lib = Path(os.environ["SF_PSYQ_LIB"])
    routines = joint.match_sdk.library_routines(lib)
    counter, = [m.obj.sections[61443].data for m in joint.psyq_lib.parse_lib((lib / "LIBAPI.LIB").read_bytes())
                if m.name == "COUNTER"]
    for version in versions:
        build(version, args.analysis_root, manifest, groups, banks, routines, counter, args.disc_root)


if __name__ == "__main__":
    main()
