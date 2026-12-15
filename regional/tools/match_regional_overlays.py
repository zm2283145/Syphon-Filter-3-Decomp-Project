"""Rebuild published SF3 standalone-overlay C in each regional build's BIN/*.OVL.

Same rule as match_regional.py: the tracked C, compiled exactly as for the US
match, must link byte-for-byte at the regional file offset. The regional
overlay link base is decoded from local J/JAL sites (must agree within a file);
external symbol values from relocation sites. Results: regional/overlays/<V>.json.

  --discover --analysis-root D:/.../analysis   local (needs the OVL files)
  --verify                                     CI (ROM-free)
"""
import argparse
import json
import os
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import source_units  # noqa: E402
sys.path.insert(0, str(ROOT / "regional/tools"))
import match_regional as mr  # noqa: E402
from bootstrap_matching import bootstrap, linux_run  # noqa: E402
from elf32 import function_bytes  # noqa: E402

MANIFESTS = ["overlay_functions", "overlay_menu2_peers", "overlay_menu_pending", "overlay_ovla_menu2",
             "overlay_ovla_title", "overlay_ovlb", "overlay_title2_peers", "overlay_title_peers",
             "overlay_init_functions", "overlay_sdk_functions", "shared_functions"]
ROUNDS = [f"overlay_retail_round{i}" for i in range(2, 23)]
OUT = mr.REGIONAL / "overlays"
BUILD = mr.BUILD / "ovl"


def retail_rows(manifest, credits):
    """Use only published US placements, not prototype profiles or embedded copies."""
    functions = manifest["functions"] if "functions" in manifest else [manifest["function"]]
    by_name = {r["name"]: r for r in functions}
    profiles = [p for p in manifest.get("profiles", []) if p["build"] == "retail"]
    for credit in credits:
        row = by_name[credit["name"]]
        if row["size"] != credit["size"]:
            raise ValueError(f"US overlay extent differs: {credit['name']}")
        if profiles:
            profile, = profiles
            if "placements" in profile:
                placement, = (p for p in profile["placements"] if p.get("name") == row["name"]
                              or ("name" not in p and p["file"] == credit["file"]))
            else:
                placement = profile
            address = placement.get("inferred_link_address") or placement.get("embedded_address")
            if "first_embedded_address" in profile:
                delta = int(credit["file_offset"], 16) - int(profile["first_file_offset"], 16)
                address = hex(int(profile["first_embedded_address"], 16) + delta)
            symbols = placement.get("linker_symbols", placement.get("callees", {}))
            if "interface_force_off" in profile:
                address = profile["embedded_title_address"]
                symbols = {"InterfaceForceOff": profile["interface_force_off"]}
            elif "first_callee" in profile:
                symbols = {"sf3_title_screen_done_role": profile["first_callee"],
                           "sf3_title_push_mode_role": profile["second_callee"]}
            elif "callee" in profile:
                role = {"iModifyMpBool": "sf3_text_set_string_intensity_role",
                        "PathSetupEX": "sf3_i_path_setup_ex_role",
                        "PathSetupEX_NoMoveInfo": "sf3_i_path_setup_ex_role",
                        "EGSAnimHMDLink": "sf3_egs_anim_create_hmd_cache_role"}[row["name"]]
                symbols = {role: profile["callee"]}
            elif "select_object_role" in placement:
                symbols = {"Sf3InitSelectObjectRole": placement["select_object_role"]}
            elif isinstance(symbols, list):
                roles = ["Sf3InitGetPathRole"]
                if row["name"] == "iPathSetupEX":
                    roles.append("Sf3InitPathInitializeRole")
                symbols = dict(zip(roles, symbols, strict=True))
        else:
            placement, = (p for p in row["placements"]
                          if p["build"] == "retail" and p["file"] == credit["file"])
            address, symbols = placement["nominal_link_anchor"], {}
        yield dict(row, target_file=credit["file"], target_file_offset=credit["file_offset"],
                   address=address, linker_symbols=symbols)


def groups():
    result = []
    shared = json.loads((ROOT / "config/shared_functions.json").read_text())
    scope = json.loads((ROOT / "config/overlay_code_scope.json").read_text())
    us_rows = {}
    for name in MANIFESTS + ROUNDS:
        manifest = json.loads((ROOT / "config" / f"{name}.json").read_text())
        if name == "overlay_sdk_functions":
            # Only SDK C uses the shared compiler recipe; archive objects are not PAL C.
            rows = manifest["source_functions"]
            manifest = shared
        elif name == "overlay_init_functions":
            rows = [dict(r, target_file=manifest["file"]) for r in manifest["functions"]]
        elif name == "shared_functions":
            by_name = {r["name"]: r for r in shared["functions"]}
            rows = [dict(by_name[r["name"]], target_file=r["file"], target_file_offset=r["file_offset"])
                    for r in scope["credited_exact_c"] if r["source_manifest"] == "shared_functions.json"]
        elif name in ROUNDS:
            rows = retail_rows(manifest, [r for r in scope["credited_exact_c"]
                                          if r["source_manifest"] == name + ".json"])
        else:
            rows = manifest["functions"]
        grouped = defaultdict(list)
        for row in rows:
            us_rows[(name, row["target_file"], row["name"])] = (manifest, row)
            grouped[(row["target_file"], source_units.key(row))].append(row)
        for (target_file, (source, _)), rows in sorted(grouped.items()):
            rows.sort(key=lambda r: int(r["target_file_offset"], 16))
            start = int(rows[0]["target_file_offset"], 16)
            cursor = start
            ok = True
            for r in rows:
                if int(r["target_file_offset"], 16) != cursor:
                    ok = False
                cursor += r["size"]
            if not ok:
                continue
            result.append(dict(manifest=name, manifest_data=manifest, target_file=target_file,
                               source_path=source,
                               items=[dict(name=r["name"], address=r["address"], size=r["size"]) for r in rows],
                               compiler=rows[0].get("compiler", manifest["compiler"]),
                               assembler_flags=rows[0].get("assembler_flags", []),
                               extra_flags=rows[0].get("compiler_extra_flags", []),
                               linker_symbols=rows[0].get("linker_symbols", {}),
                               absolute_symbols=rows[0].get("absolute_symbols"),
                               rdata_address=rows[0].get("rdata_address"),
                               rdata_sha256=rows[0].get("rdata_sha256"),
                               us_address=int(rows[0]["address"], 16), us_offset=start,
                               size=cursor - start))
    # FOG entry-10 level overlays (compiled with the shared MAIN settings, like match_level_overlays.py).
    level = json.loads((ROOT / "config/level_overlay_functions.json").read_text())
    base = int(level["runtime_load_address"], 16)
    for row in level["functions"]:
        address = base + row["file_offset"]
        result.append(dict(manifest="level_overlay_functions", manifest_data=shared,
                           target_file="LEVEL/" + row["module"], source_path=row["source_path"],
                           items=[dict(name=row["name"], address=f"0x{address:08X}", size=row["size"])],
                           compiler=row.get("compiler", shared["compiler"]),
                           assembler_flags=row.get("assembler_flags", []),
                           extra_flags=row.get("compiler_extra_flags", []),
                           linker_symbols=row.get("linker_symbols", {}),
                           us_address=address, us_offset=row["file_offset"], size=row["size"]))
    # Region-specific overlay C: a US manifest row rebuilt from a regional source with
    # per-version preprocessor values (regional/overlay_sources.json).
    path = mr.REGIONAL / "overlay_sources.json"
    variants = json.loads(path.read_text())["functions"] if path.exists() else []
    for entry in variants:
        if not entry["source_path"].startswith("regional/src/"):
            raise ValueError("Region-specific C lives under regional/src/")
        manifest, row = us_rows[(entry["manifest"], entry["file"], entry["name"])]
        # Separating a member turns callbacks in the same US object into externals.
        symbols = dict(row.get("linker_symbols", {}))
        for peer in manifest["functions"]:
            if (source_units.key(peer) == source_units.key(row) and peer["name"] != row["name"]
                    and peer["target_file"] == entry["file"]):
                symbols[peer["name"]] = peer["address"]
        # Some PAL menu settings have a separate third audio channel.
        # Its temporary reference address is only used to build a search template.
        # The final address is decoded and checked at every regional relocation.
        symbols.update(entry.get("reference_symbols", {}))
        for variant in entry["variants"]:
            size = variant.get("size", row["size"])
            result.append(dict(manifest=entry["manifest"], manifest_data=manifest, target_file=entry["file"],
                               source_path=entry["source_path"], defines=variant["defines"],
                               versions=variant["versions"],
                               items=[dict(name=row["name"], address=row["address"], size=size)],
                               compiler=row.get("compiler", manifest["compiler"]),
                               assembler_flags=row.get("assembler_flags", []),
                               extra_flags=row.get("compiler_extra_flags", []),
                               linker_symbols=symbols,
                               absolute_symbols=row.get("absolute_symbols"),
                               rdata_address=row.get("rdata_address"),
                               us_table_sha256=row.get("rdata_sha256"),
                               us_address=int(row["address"], 16),
                               us_offset=int(row["target_file_offset"], 16), size=size))
    return result


def gkey(g):
    return (g["manifest"], g["target_file"], source_units.key(g),
            json.dumps(g.get("defines", {}), sort_keys=True))


def folder(kind, version, group):
    name = group["manifest"] + "_" + mr.stem_of(group)
    if group.get("defines"):
        name += "_" + mr.sha(json.dumps(group["defines"], sort_keys=True).encode())[:10]
    return BUILD / kind / version / Path(group["target_file"]).stem / name


def constants_of(group):
    """Names of the group's link-time constants (absolute_symbols of its first row)."""
    return set(group.get("absolute_symbols") or {})


def split_constants(group, symbols):
    """Move decoded link-time constants out of the address symbols; None if the group has none."""
    names = constants_of(group)
    if not names:
        return None
    return {k: symbols.pop(k, group["absolute_symbols"][k]) for k in sorted(names)}


def us_rdata(group):
    """US address of the group's own .rdata (switch jump tables), or None."""
    return int(group["rdata_address"], 16) if group.get("rdata_address") else None


def regional_rdata(group, relocs, obj_text, region, base, address):
    """(rdata address, reason): the regional address of the routine's own .rdata decoded from its
    local HI16/LO16 sites (same rule as match_regional.py); (None, None) without a jump table."""
    if us_rdata(group) is None:
        return None, None
    return mr.decode_rdata(relocs, obj_text, lambda a: struct.unpack_from("<I", region, a - base)[0], address)


def linked_table(elf):
    table, = (s["data"] for s in mr.read_elf(elf)["sections"]
              if s["name"] in (".rdata", ".rodata") and s["size"])
    return table


def table_extent(table, fingerprint):
    """Only the US manifest fingerprint can delimit a table before GNU section padding."""
    for size in range(len(table), max(0, len(table) - 16), -4):
        if not any(table[size:]) and mr.sha(table[:size]) == fingerprint:
            return size
    raise ValueError("US overlay table fingerprint mismatch")


def rdata_matches(elf, region, base, rdata, size):
    """Check every owned byte; neither the table nor GNU alignment earns code credit."""
    table = linked_table(elf)
    off = rdata - base
    return (0 <= off and size <= len(table) and not any(table[size:])
            and region[off:off + size] == table[:size])


def title_sprite_symbols(group, us, region, base, rdata):
    """The six TIM names are referenced only by the source's .rodata pointer table."""
    names = ("D_80150DD8", "D_80150DE0", "D_80150DEC", "D_80150DF8", "D_80150E04", "D_80150E10")
    us_base = group["us_address"] - group["us_offset"]
    start = rdata - base
    if not 0 <= start <= len(region) - 4 * len(names):
        return None
    result = {}
    for i, name in enumerate(names):
        original = int(group["linker_symbols"][name], 16)
        if struct.unpack_from("<I", us, us_rdata(group) - us_base + i * 4)[0] != original:
            raise ValueError(f"US TITLE sprite table differs: {name}")
        target = struct.unpack_from("<I", region, start + i * 4)[0]
        off = original - us_base
        end = us.find(b"\0", off, us_rdata(group) - us_base)
        if target - base != off or end <= off or region[off:end + 1] != us[off:end + 1]:
            return None
        result[name] = f"0x{target:08X}"
    return result


def member_relocs(relocs, start, size):
    """Relocation sites inside one member [start, start + size) of a grouped object."""
    return [r for r in relocs if start <= r["offset"] < start + size]


def member_mask(relocs, start, size):
    """Relocation mask of one member, indexed from the member's first word."""
    shifted = [dict(r, offset=r["offset"] - start) for r in member_relocs(relocs, start, size)]
    return mr.mask_for(shifted, size)


def member_offsets(group):
    """(item, offset inside the group's .text) for every member of a group."""
    out, o = [], 0
    for item in group["items"]:
        out.append((item, o))
        o += item["size"]
    return out


def member_folder(kind, version, group, name):
    return folder(kind, version, group) / ("member_" + name)


def credit_members(g, compiled_entry, us, region, base, version, claimed, rows, missing, target_file, why):
    """A grouped source whose group as a whole does not match in a region (one member changed
    there): link the whole group so that each member lands at its own regional address, decode
    that member's external symbols from its own relocation sites, and credit the member only if
    its own bytes equal the regional bytes. Nothing of a changed member is credited."""
    obj, asm, relocs, obj_text, us_code = compiled_entry
    for item, rel in member_offsets(g):
        name, size = item["name"], item["size"]
        piece_us = us_code[rel:rel + size]
        cands = mr.find_candidates(pseudo(region, 0), piece_us, member_mask(relocs, rel, size), 0, len(region))
        if len(cands) != 1:
            missing.append(dict(file=target_file, names=[name], group_member=True,
                                reason=f"member_{why}; " + ("member_changed_in_region" if not cands
                                                            else f"member_ambiguous_{len(cands)}")))
            continue
        off = cands[0]
        group_address = base + off - rel
        symbols, reason = mr.decode_symbols(member_relocs(relocs, rel, size), obj_text,
                                            lambda a: struct.unpack_from("<I", region, a - base)[0],
                                            group_address, None, constants_of(g))
        if symbols is None:
            missing.append(dict(file=target_file, names=[name], group_member=True, reason=f"member_{reason}"))
            continue
        # externals referenced only by the other members keep their US values; they do not
        # reach this member's bytes, which alone are compared and credited
        absolute = dict(g.get("absolute_symbols") or {})
        absolute.update(split_constants(g, symbols) or {})
        rdata = None
        uses_table = False
        if us_rdata(g) is not None:
            mine = member_relocs(relocs, rel, size)
            uses_table = any(r.get("section") in (".rdata", ".rodata") for r in mine)
            if uses_table:
                rdata, why_rdata = mr.decode_rdata(mine, obj_text,
                                                   lambda a: struct.unpack_from("<I", region, a - base)[0],
                                                   group_address)
                if rdata is None:
                    missing.append(dict(file=target_file, names=[name], group_member=True,
                                        reason=f"member_{why_rdata}"))
                    continue
            else:
                # the table belongs to another member; it never reaches this member's bytes
                rdata = us_rdata(g)
        full = {k: v for k, v in g["linker_symbols"].items() if k != "_gp"}
        full.update(symbols)
        if "_gp" in g["linker_symbols"]:
            full["_gp"] = version["runtime_gp"]
        try:
            elf, code = mr.link(obj, asm, g, group_address, full, member_folder("rg", version["version"], g, name),
                                rdata, absolute or None)
        except (subprocess.CalledProcessError, ValueError) as error:
            missing.append(dict(file=target_file, names=[name], group_member=True, reason=f"member_link_failed: {error}"))
            continue
        piece = code[rel:rel + size]
        if piece != region[off:off + size] or function_bytes(elf, name) != piece:
            missing.append(dict(file=target_file, names=[name], group_member=True,
                                reason="member_nonmatching_after_regional_link"))
            continue
        if uses_table and not rdata_matches(elf, region, base, rdata, g["table_size"]):
            missing.append(dict(file=target_file, names=[name], group_member=True,
                                reason="member_regional_rdata_differs"))
            continue
        if not mr.boundary_ok(pseudo(us, 0), pseudo(region, 0), g["us_offset"] + rel, off, size):
            missing.append(dict(file=target_file, names=[name], group_member=True,
                                reason="member_boundary_differs_from_US"))
            continue
        if any(off < e and s < off + size for s, e in claimed):
            missing.append(dict(file=target_file, names=[name], group_member=True, reason="duplicate_us_range"))
            continue
        claimed.append((off, off + size))
        row = dict(file=target_file, name=name, source_path=g["source_path"], manifest=g["manifest"],
                   us_file_offset=f"0x{g['us_offset'] + rel:X}", file_offset=f"0x{off:X}",
                   link_address=f"0x{base + off:08X}", size=size, target_sha256=mr.sha(piece),
                   group_member=True, group_offset=rel, group_linker_symbols=dict(sorted(full.items())))
        if absolute:
            row["absolute_symbols"] = absolute
        if rdata is not None:
            row["rdata_address"] = f"0x{rdata:08X}"
        if g.get("defines"):
            row["defines"] = g["defines"]
            row["regional_variant"] = True
        rows.append(row)


def pseudo(data, load):
    return dict(payload=data, load=load)


def local_bases(relocs, obj_text, region, offset):
    """Group link addresses implied by local J/JAL sites at a regional file offset."""
    out = set()
    for r in relocs:
        if r["section"] == ".text" and r["type"] == mr.R_26:
            ow = struct.unpack_from("<I", obj_text, r["offset"])[0]
            rw = struct.unpack_from("<I", region, offset + r["offset"])[0]
            # A call to another function in the group adds its ELF symbol offset.
            local = r["symbol_value"] + ((ow & 0x03FFFFFF) << 2)
            out.add((((rw & 0x03FFFFFF) << 2) - local) & 0x0FFFFFFF)
    return out


def discover(analysis, selected):
    config = mr.load_versions()
    gs = groups()
    compiled = {}
    for version in config["versions"]:
        if selected and version["version"] not in selected:
            continue
        rows, missing = [], []
        by_file = defaultdict(list)
        for g in gs:
            if "versions" in g and version["version"] not in g["versions"]:
                continue
            by_file[g["target_file"]].append(g)
        for target_file, fgroups in sorted(by_file.items()):
            us = (analysis / "retail/extracted" / target_file).read_bytes()
            region = (analysis / version["build"] / "extracted" / target_file).read_bytes()
            located = []
            for g in fgroups:
                key = gkey(g)
                if key not in compiled:
                    obj, asm = mr.compile_object(g["manifest_data"], g)
                    try:
                        relocs, obj_text = mr.relocations(obj, allow_rdata=us_rdata(g) is not None)
                    except ValueError:
                        # e.g. a switch jump table in .rodata; not relocatable by this tool
                        compiled[key] = None
                    else:
                        us_symbols = g["linker_symbols"]
                        if "defines" in g:
                            # A PAL variant may contain just one member of a larger US source.
                            externals = {s["name"] for s in mr.read_elf(obj)["symbols"] if s["section"] == 0}
                            us_symbols = {k: v for k, v in us_symbols.items() if k in externals or k == "_gp"}
                        try:
                            us_elf, us_code = mr.link(obj, asm, g, g["us_address"], us_symbols,
                                                      folder("us", "SCUS_946.40_MAIN", g), us_rdata(g),
                                                      g.get("absolute_symbols"))
                        except (subprocess.CalledProcessError, ValueError):
                            us_code = None
                        if us_code is not None and us_rdata(g) is not None:
                            table = linked_table(us_elf)
                            if g.get("us_table_sha256"):
                                # The targets inside the PAL table move. Verify the original
                                # extent against its US owner before comparing the PAL link.
                                start = us_rdata(g) - g["us_address"] + g["us_offset"]
                                size, = [n for n in range(len(table), max(0, len(table) - 16), -4)
                                         if mr.sha(us[start:start + n]) == g["us_table_sha256"]]
                                g["table_size"] = size
                            else:
                                g["table_size"] = (table_extent(table, g["rdata_sha256"])
                                                   if g.get("rdata_sha256") else len(table))
                        compiled[key] = (obj, asm, relocs, obj_text, us_code)
                if compiled[key] is None:
                    missing.append(dict(file=target_file, names=[i["name"] for i in g["items"]],
                                        reason="non_text_relocations"))
                    continue
                obj, asm, relocs, obj_text, us_code = compiled[key]
                if us_code is None or ("defines" not in g and us_code != us[g["us_offset"]:g["us_offset"] + g["size"]]):
                    missing.append(dict(file=target_file, names=[i["name"] for i in g["items"]],
                                        reason="us_rebuild_differs_in_regional_tool"))
                    continue
                cands = mr.find_candidates(pseudo(region, 0), us_code, mr.mask_for(relocs, g["size"]),
                                           0, len(region))
                located.append([g, cands])
            # displacement of uniquely located groups resolves repeats
            deltas = sorted((g["us_offset"], c[0] - g["us_offset"]) for g, c in located if len(c) == 1)
            for entry in located:
                g, cands = entry
                if len(cands) > 1 and deltas:
                    below = [d for o, d in deltas if o < g["us_offset"]]
                    above = [d for o, d in deltas if o > g["us_offset"]]
                    if below and above and below[-1] == above[0] and g["us_offset"] + below[-1] in cands:
                        entry[1] = [g["us_offset"] + below[-1]]
            bases = set()
            for g, cands in located:
                if len(cands) == 1:
                    obj, asm, relocs, obj_text, us_code = compiled[gkey(g)]
                    for b in local_bases(relocs, obj_text, region, cands[0]):
                        bases.add((b | 0x80000000) - cands[0])
            us_base = fgroups[0]["us_address"] - fgroups[0]["us_offset"]
            if len(bases) > 1:
                raise ValueError(f"{version['version']} {target_file}: inconsistent overlay bases {sorted(map(hex, bases))}")
            base = bases.pop() if len(bases) == 1 else us_base
            claimed = []
            split = []
            for g, cands in located:
                obj, asm, relocs, obj_text, us_code = compiled[gkey(g)]
                names = [i["name"] for i in g["items"]]
                if len(cands) != 1:
                    if not cands and len(g["items"]) > 1:
                        split.append((g, "changed_in_region"))
                        continue
                    missing.append(dict(file=target_file, names=names,
                                        reason="changed_in_region" if not cands else f"ambiguous_{len(cands)}"))
                    continue
                off = cands[0]
                address = base + off
                exe = pseudo(region, base)
                symbols, reason = mr.decode_symbols(relocs, obj_text,
                                                    lambda a: struct.unpack_from("<I", region, a - base)[0],
                                                    address, None, constants_of(g))
                if symbols is None:
                    missing.append(dict(file=target_file, names=names, reason=reason))
                    continue
                absolute = split_constants(g, symbols)
                rdata, reason = regional_rdata(g, relocs, obj_text, region, base, address)
                if us_rdata(g) is not None and rdata is None:
                    missing.append(dict(file=target_file, names=names, reason=reason))
                    continue
                if target_file == "BIN/TITLE.OVL" and names == ["iLoadTitleSprites"]:
                    literals = title_sprite_symbols(g, us, region, base, rdata)
                    if literals is None:
                        missing.append(dict(file=target_file, names=names, reason="regional_sprite_names_differ"))
                        continue
                    symbols.update(literals)
                for k, v in g["linker_symbols"].items():
                    if k == "_gp":
                        symbols["_gp"] = version["runtime_gp"]
                try:
                    elf, code = mr.link(obj, asm, g, address, symbols, folder("rg", version["version"], g),
                                        rdata, absolute)
                except (subprocess.CalledProcessError, ValueError) as error:
                    missing.append(dict(file=target_file, names=names, reason=f"link_failed: {error}"))
                    continue
                if code == region[off:off + g["size"]] and rdata is not None \
                        and not rdata_matches(elf, region, base, rdata, g["table_size"]):
                    missing.append(dict(file=target_file, names=names, reason="regional_rdata_differs"))
                    continue
                if code != region[off:off + g["size"]]:
                    if len(g["items"]) > 1:
                        split.append((g, "nonmatching_after_regional_link"))
                        continue
                    missing.append(dict(file=target_file, names=names, reason="nonmatching_after_regional_link"))
                    continue
                if not mr.boundary_ok(pseudo(us, 0), pseudo(region, 0), g["us_offset"], off, g["size"]):
                    if len(g["items"]) > 1:
                        split.append((g, "boundary_differs_from_US"))
                        continue
                    missing.append(dict(file=target_file, names=names, reason="boundary_differs_from_US"))
                    continue
                if any(off < e and s < off + g["size"] for s, e in claimed):
                    # another US manifest row already covers these bytes; never count them twice
                    missing.append(dict(file=target_file, names=names, reason="duplicate_us_range"))
                    continue
                claimed.append((off, off + g["size"]))
                o = 0
                first = len(rows)
                for item in g["items"]:
                    piece = code[o:o + item["size"]]
                    rows.append(dict(file=target_file, name=item["name"], source_path=g["source_path"],
                                     manifest=g["manifest"], us_file_offset=f"0x{g['us_offset'] + o:X}",
                                     file_offset=f"0x{off + o:X}", link_address=f"0x{address + o:08X}",
                                     size=item["size"], target_sha256=mr.sha(piece)))
                    o += item["size"]
                rows[first]["group_linker_symbols"] = dict(sorted(symbols.items()))
                if absolute:
                    rows[first]["absolute_symbols"] = absolute
                if rdata is not None:
                    rows[first]["rdata_address"] = f"0x{rdata:08X}"
                if g.get("defines"):
                    rows[first]["defines"] = g["defines"]
                    rows[first]["regional_variant"] = True
            # groups that fail as a whole: credit the members that are unchanged in the region
            for g, why in split:
                credit_members(g, compiled[gkey(g)], us, region, base, version, claimed, rows, missing,
                               target_file, why)
        rows.sort(key=lambda r: (r["file"], int(r["file_offset"], 16)))
        out = dict(version=version["version"], manifests=MANIFESTS + ROUNDS,
                   verified_functions=len(rows), verified_bytes=sum(r["size"] for r in rows),
                   functions=rows, not_verified=missing)
        OUT.mkdir(parents=True, exist_ok=True)
        (OUT / f"{version['version']}.json").write_bytes((json.dumps(out, indent=1) + "\n").encode())
        print(f"{version['version']}: {len(rows)} overlay functions / {out['verified_bytes']} bytes verified;"
              f" {len(missing)} groups not verified", flush=True)


def verify(selected):
    config = mr.load_versions()
    index = {gkey(g): g for g in groups()}
    compiled = {}
    for version in config["versions"]:
        if selected and version["version"] not in selected:
            continue
        path = OUT / f"{version['version']}.json"
        if not path.exists():
            continue
        ledger = json.loads(path.read_text())
        grouped = defaultdict(list)
        members = []
        for row in ledger["functions"]:
            (members if row.get("group_member") else grouped[None]).append(row)
        regrouped = defaultdict(list)
        current = None
        for row in grouped.pop(None, []):
            if "group_linker_symbols" in row:
                current = (row["manifest"], row["file"], source_units.key(row),
                           json.dumps(row.get("defines", {}), sort_keys=True))
            regrouped[current].append(row)
        grouped = regrouped
        results = []
        for key, rows in grouped.items():
            g = index.get(key)
            if g is None or [i["name"] for i in g["items"]] != [r["name"] for r in rows]:
                raise ValueError(f"Overlay rows differ from the US manifest group: {key}")
            ck = key
            if ck not in compiled:
                compiled[ck] = mr.compile_object(g["manifest_data"], g)
            obj, asm = compiled[ck]
            address = int(rows[0]["link_address"], 16)
            elf, code = mr.link(obj, asm, g, address, rows[0]["group_linker_symbols"],
                                folder("rg", version["version"], g),
                                int(rows[0]["rdata_address"], 16) if rows[0].get("rdata_address") else None,
                                rows[0].get("absolute_symbols"))
            o = 0
            for r in rows:
                piece = code[o:o + r["size"]]
                if mr.sha(piece) != r["target_sha256"] or function_bytes(elf, r["name"]) != piece:
                    raise ValueError(f"{version['version']}: {r['file']} {r['name']} does not rebuild exactly")
                results.append(dict(file=r["file"], name=r["name"], file_offset=r["file_offset"],
                                    bytes=r["size"], compiled_sha256=mr.sha(piece),
                                    elf=elf.relative_to(ROOT).as_posix()))
                o += r["size"]
        for r in members:
            key = (r["manifest"], r["file"], source_units.key(r), json.dumps(r.get("defines", {}), sort_keys=True))
            g = index.get(key)
            offsets = dict((i["name"], o) for i, o in member_offsets(g)) if g else {}
            if g is None or offsets.get(r["name"]) != r["group_offset"]:
                raise ValueError(f"Overlay member row differs from the US manifest group: {key} {r['name']}")
            if key not in compiled:
                compiled[key] = mr.compile_object(g["manifest_data"], g)
            obj, asm = compiled[key]
            rel = r["group_offset"]
            elf, code = mr.link(obj, asm, g, int(r["link_address"], 16) - rel, r["group_linker_symbols"],
                                member_folder("rg", version["version"], g, r["name"]),
                                int(r["rdata_address"], 16) if r.get("rdata_address") else None,
                                r.get("absolute_symbols"))
            piece = code[rel:rel + r["size"]]
            if mr.sha(piece) != r["target_sha256"] or function_bytes(elf, r["name"]) != piece:
                raise ValueError(f"{version['version']}: {r['file']} {r['name']} does not rebuild exactly")
            results.append(dict(file=r["file"], name=r["name"], file_offset=r["file_offset"],
                                bytes=r["size"], compiled_sha256=mr.sha(piece),
                                elf=elf.relative_to(ROOT).as_posix(), group_member=True))
        if sum(r["bytes"] for r in results) != ledger["verified_bytes"]:
            raise ValueError("Overlay ledger totals differ")
        out = mr.BUILD / version["version"]
        out.mkdir(parents=True, exist_ok=True)
        (out / "overlay_build.json").write_text(json.dumps(results, indent=1) + "\n")
        print(f"{version['version']}: rebuilt {len(results)} overlay functions /"
              f" {ledger['verified_bytes']} bytes exactly", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--discover", action="store_true")
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--analysis-root", type=str)
    parser.add_argument("--version", action="append")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    if args.discover == args.verify:
        parser.error("choose exactly one of --discover or --verify")
    if not args.worker:
        bootstrap()
    if args.worker or os.name != "nt":
        if args.discover:
            discover(Path(args.analysis_root), args.version)
        else:
            verify(args.version)
        return
    forward = ["python3", "regional/tools/match_regional_overlays.py", "--worker"]
    if args.discover:
        root = args.analysis_root
        forward += ["--discover", "--analysis-root", "/mnt/" + root[0].lower() + root[2:].replace("\\", "/")]
    else:
        forward += ["--verify"]
    for version in args.version or []:
        forward += ["--version", version]
    linux_run(forward)


if __name__ == "__main__":
    main()
