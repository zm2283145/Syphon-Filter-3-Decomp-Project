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
    "OBJ_FNPC": {"gWeaponInfo": "gWeaponInfoFlags"},
    "OBJ_INTR": {"gWeaponInfo": "gWeaponInfoFlags"},
    "OBJ_LSPT": {"pathContext": "gObjPathScaleVector"},
    "OBJ_PARA": {"sf3ObjParaModeTable": "mChuteStateFrames"},
    "OBJ_PATH": {"gPathData_80116D20": "gObjPathScaleVector"},
    "OBJ_SNOW": {"sf3SnowActive": "D_80122578", "sf3SnowParticleGroup": "D_80122554"},
    "OBJ_TGT": {"pathContext": "gObjPathScaleVector"},
    "OBJ_VEH": {"sf3VehiclePathData": "gObjPathScaleVector"},
}


def gp_references(path):
    elf = read_elf(path)
    return {elf["symbols"][info >> 8]["name"]
            for section in elf["sections"] if section["type"] == 9
            for _, info in struct.iter_unpack("<II", section["data"]) if info & 255 == 7}


def module_objects(module, units, build, base, index, *, module_gp=False):
    code = {row["name"]: row for row in module["functions"]}
    end = int(module["code"]["end"], 16)
    text_build = build / "bnr_modules" / module["id"]
    if index:
        text_build /= "relocated"
    grouped = defaultdict(list)
    calls = defaultdict(dict)
    module_data = defaultdict(dict)
    for unit in units:
        offset, size = unit["offset"], unit["size"]
        if unit["kind"] == "code":
            row = code[unit["function"]]
            path = text_build / Path(row["source_path"]).stem / "module.o"
            local = match_bnr_modules.local_call_targets(row, code, end)
            for name, value in local.items():
                calls[path][name] = base + value
            offsets = match_bnr_modules.module_data_offsets(row, end, module["file_size"], code, module)
            for name, value in offsets.items():
                module_data[path][name] = base + value
            if not 0 <= offset < offset + size <= end:
                raise ValueError(f"{unit['name']}: text outside the native code interval")
        else:
            path = build / "overlay_data" / unit["object"] / (unit["object"] + ".o")
            if not end <= offset < offset + size <= module["file_size"]:
                raise ValueError(f"{unit['name']}: data outside the native tail")
        grouped[path].append(dict(unit, address=base + offset))
    result = []
    for path, parts in grouped.items():
        gp_symbols = gp_references(path)
        if gp_symbols and (not module_gp or not gp_symbols <= module_data[path].keys()):
            continue
        obj = combined_link.candidate(path, parts)
        if obj is None or obj.table or obj.pool:
            raise ValueError(f"{path}: unsupported native object shape")
        for unit in parts:
            if unit["kind"] == "code" and obj.exports.get(unit["function"]) != unit["address"]:
                raise ValueError(f"{unit['name']}: bad native function export")
        for symbol, value in (calls[path] | module_data[path]).items():
            if obj.imports.get(symbol, obj.exports.get(symbol)) != value:
                raise ValueError(f"{path}: wrong same-module relocation for {symbol}")
        result.append(obj)
    return result


def door_actors(module, main):
    """Only OBJ_DORP's multiplayer-gated stop check consumes these actor pointers."""
    if module["id"] != "OBJ_DORP":
        return {}
    state, = [row for row in module["functions"] if row["name"] == "SF3ObjDorpLinkedState"]
    refs = state["main_bss_direct_accesses"]
    if (refs.get("DoorPrimaryActor") != [["load_word", 692, 696]]
            or refs.get("gMultiPlayerFlag") != [["load_byte", 720, 724]]
            or refs.get("DoorSecondActor") != [["load_word", 740, 744]]
            or state["call_sites"].get("ElevatorDoorStopCheck") != [772]):
        raise ValueError("Unexpected OBJ_DORP player selection")
    if (main.get("ElevatorDoorStopCheck") != 0x800AF31C
            or "gPlayerInfo" not in main or main.get("gPlayer2Info") != main["gPlayerInfo"] + 0x594):
        return {}
    return {"DoorPrimaryActor": "gPlayerInfo", "DoorSecondActor": "gPlayer2Info"}


def providers_for(objects, module, main, init):
    """Keep INIT calls in their proved domain, not in MAIN or another overlay."""
    init_names = {site["symbol"] for row in module["functions"]
                  for site in match_bnr_modules.init_calls(row)}
    local_export_names = ({row["name"] for row in module["functions"]}
                          | {name for obj in objects for name in obj.exports})
    for row in module["functions"]:
        for field in ("module_byte_loads", "module_byte_stores", "module_word_references",
                      "module_indexed_references", "module_callback_addresses"):
            local_export_names.update(row.get(field, {}))
    external = {name for obj in objects for name in obj.imports} - local_export_names - {"_gp"}
    aliases = MAIN_ALIASES.get(module["id"], {}) | door_actors(module, main)
    providers = {name: init[name] for name in external & init_names & init.keys()}
    for name in external - init_names:
        owner = aliases.get(name, name)
        if owner in main:
            providers[name] = main[owner]
    return providers


def snow_storage(module, base, payload):
    sites = {(row["name"], field): row[field]["snowWindEnabled"]
             for row in module["functions"] for field in ("module_byte_loads", "module_byte_stores")
             if "snowWindEnabled" in row.get(field, {})}
    if (sites != {("SF3ObjSnowDispatch", "module_byte_stores"): {"offset": 0xE28, "sites": [0x1AC]},
                  ("SF3ObjSnowUpdateGroup", "module_byte_loads"): {"offset": 0xE28, "sites": [0x308]}}
            or not int(module["code"]["end"], 16) <= 0xE28 < module["file_size"]
            or payload is not None and payload[0xE28:0xE29] != b"\0"):
        raise ValueError("Incorrect OBJ_SNOW wind flag")
    return {"snowWindEnabled": (base + 0xE28, 1)}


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
            snow = name == "OBJ_SNOW"
            objects = module_objects(module, owned, build, base, index, module_gp=snow)
            resident = providers_for(objects, module, main, init)
            options = {"gp": base, "module_storage": snow_storage(module, base, payload)} if snow else {}
            sections, _ = combined_link.link(f"BNR_{name}_{base:X}", objects, resident, payload, base, **options)
            results.append(sections)
        first, second = results
        if first != second:
            raise ValueError(f"{file}: link closure changed between nominal bases")
        linked.update(first)
    return linked
