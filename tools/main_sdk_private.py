"""Identify unnamed MAIN routines inside pinned PsyQ archive members."""
import re
import struct

import sdk_tags

CD_BIOS = ("LIBCD.LIB", "BIOS")


def module_key(row):
    return row["library"], row["module"]


def validate_private_modules(manifest):
    modules = {module_key(m): m for m in manifest.get("private_modules", [])}
    if len(modules) != len(manifest.get("private_modules", [])):
        raise ValueError("Duplicate private SDK member")
    grouped = {key: [] for key in modules}
    for row in manifest["functions"]:
        if "object_text_offset" not in row:
            continue
        key = module_key(row)
        if key not in modules:
            raise ValueError("Private SDK row has no pinned member")
        offset = int(row["object_text_offset"], 16)
        if offset < 0 or offset % 4 or row["symbol"] != f"{row['module']}.text+{offset:#x}":
            raise ValueError("Invalid private SDK object offset")
        grouped[key].append(row)
    for key, module in modules.items():
        if (not grouped[key] or not re.fullmatch(r"[A-Z0-9_]+\.LIB", module["library"])
                or not re.fullmatch(r"[A-Z0-9_]+", module["module"])
                or any(not re.fullmatch(r"[a-f0-9]{64}", module[k])
                       for k in ("object_sha256", "archive_sha256"))):
            raise ValueError("Empty or unpinned private SDK member")
        ends = []
        if key == CD_BIOS:
            placement = {"object_start": "0x0", "object_end": "0x1104", "target_file_offset": "0xf5bf0"}
            table = {"offset": 432, "count": 5, "callback": "0x0", "end": "0x564"}
            if (module["text_placements"] != [placement]
                    or module.get("entry_callers") != ["CD_sync", "CD_ready", "CD_cw"]
                    or module["section_bindings"][".rdata"].get("jump_tables") != [table]
                    or module["expected_relocations"] != 350
                    or [(r["object_text_offset"], r["size"]) for r in grouped[key]] != [("0x0", 1380)]):
                raise ValueError("Invalid retained LIBCD BIOS prefix or callers")
        for p in module["text_placements"]:
            low, high = int(p["object_start"], 16), int(p["object_end"], 16)
            target = int(p["target_file_offset"], 16)
            if (min(low, target) < 0 or low >= high or (low | high | target) & 3
                    or any(low < e and b < high or target < t + e - b and t < target + high - low
                           for b, e, t in ends)):
                raise ValueError("Invalid or overlapping private SDK text placement")
            ends.append((low, high, target))
        for row in grouped[key]:
            low = int(row["object_text_offset"], 16)
            size = row["size"] + row.get("unowned_alignment_pad", {}).get("bytes", 0)
            if not any(b <= low and low + size <= e and
                       int(row["address"], 16) == int(module["base_address"], 16) + t + low - b
                       for b, e, t in ends):
                raise ValueError("Private SDK row lies outside its original or retail placement")
    return modules, grouped


def verify_cd_bios(module, obj, image, data, *, code_range=None):
    import match_overlay_sdk as sdk
    from data_progress import sdk_range

    bindings = module["section_bindings"]
    section = obj.sections[bindings[".data"]["object_section"]]
    base = sdk.number(module["base_address"])
    offset = sdk.number(bindings[".data"]["target_file_offset"])
    for name, sid, start in obj.xdefs.values():
        if sid == section.id and name in data and (
                sdk.number(data[name]["address"]) != base + offset + start):
            raise ValueError(f"LIBCD data export differs: {name}")
    bss = sdk.number(data["CD_intstr"]["linker_symbols"]["D_80146210"])
    if sdk.section_address(module, obj, bindings[".bss"]["object_section"], 0) != bss:
        raise ValueError("LIBCD BSS differs from the CD_intstr pointer")
    linked = bytearray(section.data)
    for site, kind, expr in section.patches:
        if kind != 0x10 or site & 3:
            raise ValueError("Invalid LIBCD data relocation")
        struct.pack_into("<I", linked, site, sdk.resolve_expression(expr, module, obj))
    if linked != image[offset:offset + len(linked)]:
        raise ValueError("Relocated LIBCD data differs")

    text = next(s for s in obj.sections.values() if s.name == ".text")
    table, = bindings[".rdata"]["jump_tables"]
    owner = data["jtbl_8010ED80"]
    if (sdk.number(owner["address"]) != base + sdk.number(bindings[".rdata"]["target_file_offset"])
            + table["offset"] or owner["size"] != 4 * table["count"]):
        raise ValueError("LIBCD switch differs from the registered table")
    switch = sdk.verify_callback_switch(obj, module, image, text, table)
    low, high = sdk_range() if code_range is None else code_range
    sdk.verify_paired_cfg(obj, text, module, image, 0, 1380, sdk.target_offset(module, 0),
                          low - base, high - base, signed=True, switch=switch)


def link_private_modules(manifest, lib_dir, exe, data_rows, load_address):
    import match_overlay_sdk as sdk

    modules, grouped = validate_private_modules(manifest)
    sdk_names = {r["symbol"]: int(r["address"], 16) for r in manifest["functions"]
                 if "object_text_offset" not in r}
    data = {r["name"]: r for r in data_rows}
    image = exe[0x800:]
    result = {}
    for key, original in modules.items():
        module = dict(original)
        if int(module["base_address"], 16) != load_address:
            raise ValueError("Private SDK target uses a different MAIN load address")
        obj = sdk.original_object(module, sdk_tags.library_dir() if key == CD_BIOS else lib_dir)
        text = next(s for s in obj.sections.values() if s.name == ".text")
        bindings = {}
        for name in obj.xrefs.values():
            alias = module.get("data_aliases", {}).get(name, name)
            if name in sdk_names:
                bindings[name] = hex(sdk_names[name])
            elif alias in data:
                bindings[name] = data[alias]["address"]
        module["external_bindings"] = bindings
        linked = sdk.verify_object(module, obj, image)
        if key == CD_BIOS:
            verify_cd_bios(module, obj, image, data)
        rows = grouped[key]
        starts = {int(r["object_text_offset"], 16) for r in rows}
        edges = {}
        anchors = set()
        spans = {}
        for row in rows:
            start = int(row["object_text_offset"], 16)
            end = start + row["size"]
            spans[start] = end
            if key != CD_BIOS:  # BIOS already passed both original and linked switch CFGs.
                sdk.verify_private_cfg(text.data, start, end,
                                       lambda o, w: sdk.source_direct_target(obj, text, o, w),
                                       signed_branches=True)
            pad = row.get("unowned_alignment_pad", {}).get("bytes", 0)
            if (linked[end:end + pad] != bytes(pad) or text.data[end:end + pad] != bytes(pad)
                    or any(end <= off < end + pad for off, _, _ in text.patches)):
                raise ValueError("Private SDK alignment contains code or relocations")
            result[row["name"]] = linked[start:end]

        # A named public export must be retained in full to establish a caller.
        for name in module.get("entry_callers", []):
            _, start, end = sdk.original_export(obj, name)
            target = load_address + sdk.target_offset(module, start, end - start)
            public = next(r for r in manifest["functions"] if r["symbol"] == name)
            if (module_key(public) != key or sdk_names[name] != target or public["size"] != end - start
                    or sdk.sha(linked[start:end]) != public["target_sha256"]):
                raise ValueError("Private SDK caller differs from the verified public export")
            spans[start] = end
            anchors.add(start)
        for start, end in spans.items():
            targets = set()
            hi, lo = set(), set()
            for off, kind, expr in text.patches:
                if not start <= off < end:
                    continue
                if kind == 0x4A and struct.unpack_from("<I", text.data, off)[0] >> 26 == 3:
                    targets.add(sdk.source_direct_target(obj, text, off, 0))
                elif kind in (0x52, 0x54):
                    (hi if kind == 0x52 else lo).add(sdk.resolve_expression(expr, module, obj))
            targets.update(s for s in starts if load_address + sdk.target_offset(module, s) in hi & lo)
            edges[start] = targets & starts

        # A complete exported pointer table establishes the PADIF callback entries.
        for name in module.get("entry_tables", []):
            matches = [(sid, off) for sym, sid, off in obj.xdefs.values() if sym == name]
            if len(matches) != 1 or name not in data:
                raise ValueError("Missing original or retail SDK callback table")
            sid, start = matches[0]
            sec = obj.sections[sid]
            source = bytes(sec.data)
            native = int(data[name]["address"], 16)
            if native != sdk.section_address(module, obj, sid, start):
                raise ValueError("SDK callback table has a different retail address")
            relocated = bytearray(source)
            for off, kind, expr in sec.patches:
                if (kind != 0x10 or off % 4 or not start <= off < start + data[name]["size"]
                        or expr != ("secbase", text.id) and not (
                            isinstance(expr[0], tuple) and expr[0] == ("op", 0x2C)
                            and expr[1][0] == "const" and expr[2] == ("secbase", text.id))):
                    raise ValueError("Unexpected private SDK callback table relocation")
                offset = 0 if expr[0] == "secbase" else expr[1][1]
                if offset not in starts:
                    raise ValueError("SDK callback points outside proved function entries")
                struct.pack_into("<I", relocated, off, load_address + sdk.target_offset(module, offset))
                anchors.add(offset)
            position = native - load_address - start
            if image[position:position + len(source)] != relocated:
                raise ValueError("Original SDK callback data differ from retail")
        reached = set(anchors)
        while True:
            more = {target for start in reached for target in edges.get(start, ())} - reached
            if not more:
                break
            reached.update(more)
        if not starts <= reached:
            raise ValueError("Private SDK entries lack a path from a retained export")
    return result
