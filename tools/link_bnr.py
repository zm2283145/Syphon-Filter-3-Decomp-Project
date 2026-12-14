"""Strict same-module links for native US BNRs, separate from MAIN and INIT."""

import struct
from collections import defaultdict
from pathlib import Path

import combined_link
import match_bnr_modules
from elf32 import read_elf
from overlay_progress import bnr_data_units, bnr_modules, bnr_overlay_units


MAIN_ALIASES = {
    "OBJ_ELEV": {"pathContext": "gObjPathScaleVector"},
    "OBJ_LSPT": {"pathContext": "gObjPathScaleVector"},
    "OBJ_PARA": {"sf3ObjParaModeTable": "mChuteStateFrames"},
    "OBJ_PATH": {"gPathData_80116D20": "gObjPathScaleVector"},
    "OBJ_SNOW": {"sf3SnowActive": "D_80122578", "sf3SnowParticleGroup": "D_80122554"},
    "OBJ_TGT": {"pathContext": "gObjPathScaleVector"},
    "OBJ_VEH": {"sf3VehiclePathData": "gObjPathScaleVector"},
}


def has_gp_relocations(path):
    return any(info & 255 == 7
               for section in read_elf(path)["sections"] if section["type"] == 9
               for _, info in struct.iter_unpack("<II", section["data"]))


def module_objects(module, units, build, base, index):
    code = {row["name"]: row for row in module["functions"]}
    end = int(module["code"]["end"], 16)
    text_build = build / "bnr_modules" / module["id"]
    if index:
        text_build /= "relocated"
    grouped = defaultdict(list)
    calls = defaultdict(dict)
    for unit in units:
        offset, size = unit["offset"], unit["size"]
        if unit["kind"] == "code":
            row = code[unit["function"]]
            path = text_build / Path(row["source_path"]).stem / "module.o"
            local = match_bnr_modules.local_call_targets(row, code, end)
            for name, value in local.items():
                calls[path][name] = base + value
            if not 0 <= offset < offset + size <= end:
                raise ValueError(f"{unit['name']}: text outside the native code interval")
        else:
            path = build / "overlay_data" / unit["object"] / (unit["object"] + ".o")
            if not end <= offset < offset + size <= module["file_size"]:
                raise ValueError(f"{unit['name']}: data outside the native tail")
        grouped[path].append(dict(unit, address=base + offset))
    result = []
    for path, parts in grouped.items():
        # A module-S7 relocation cannot be placed in the resident GP domain.
        if has_gp_relocations(path):
            continue
        obj = combined_link.candidate(path, parts)
        if obj is None or obj.table or obj.pool:
            raise ValueError(f"{path}: unsupported native object shape")
        for unit in parts:
            if unit["kind"] == "code" and obj.exports.get(unit["function"]) != unit["address"]:
                raise ValueError(f"{unit['name']}: bad native function export")
        if any(obj.imports.get(symbol, obj.exports.get(symbol)) != value for symbol, value in calls[path].items()):
            raise ValueError(f"{path}: wrong same-module call relocation")
        result.append(obj)
    return result


def providers_for(objects, module, main, init):
    """Keep INIT calls in their proved domain, not in MAIN or another overlay."""
    init_names = {site["symbol"] for row in module["functions"]
                  for site in match_bnr_modules.init_calls(row)}
    local_export_names = ({row["name"] for row in module["functions"]}
                          | {name for obj in objects for name in obj.exports})
    external = {name for obj in objects for name in obj.imports} - local_export_names - {"_gp"}
    aliases = MAIN_ALIASES.get(module["id"], {})
    providers = {name: init[name] for name in external & init_names & init.keys()}
    for name in external - init_names:
        owner = aliases.get(name, name)
        if owner in main:
            providers[name] = main[owner]
    return providers


def link_modules(images, build, main, init):
    """Return unique unit names linked at both proof bases.

    MAIN and INIT are export maps from their already verified combined links;
    their sections and repeated retail placements do not become BNR units.
    """
    modules = [module for module in bnr_modules() if module.get("functions") and not module.get("inherited_code")]
    units = bnr_overlay_units() + bnr_data_units()
    linked = set()
    for module in modules:
        name, file = module["id"], module["file"]
        payload = images[file] if images is not None else None
        if payload is not None and (len(payload) != module["file_size"]
                                    or match_bnr_modules.sha256(payload) != module["file_sha256"]):
            raise ValueError(f"{file}: canonical payload differs from the verified placements")
        owned = [u for u in units if u["file"] == file and u["recovered"]]
        results = []
        for index, base in enumerate(match_bnr_modules.LINK_BASES):
            objects = module_objects(module, owned, build, base, index)
            resident = providers_for(objects, module, main, init)
            sections, _ = combined_link.link(f"BNR_{name}_{base:X}", objects, resident, payload, base)
            results.append(sections)
        first, second = results
        if first != second:
            raise ValueError(f"{file}: link closure changed between nominal bases")
        linked.update(first)
    return linked
