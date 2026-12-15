"""Strict same-module links for native US BNRs, separate from MAIN and INIT."""

import struct
from collections import defaultdict
from pathlib import Path

import source_units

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
    # ParticleInit clears the flags. The resident particle update and
    # object messages consume the same group, wind vector and object ID.
    "OBJ_SNOW": {"sf3SnowActive": "D_80122578", "sf3SnowParticleGroup": "D_80122554",
                 "sf3SnowPrimary": "D_8012257C", "sf3SnowEnabled": "D_8012258C",
                 "snowObjectID": "D_80122400", "particleWindX": "particleWind",
                 "particleWindY": "D_80136924", "particleWindZ": "D_80136928"},
    # The full 1376-byte MAIN fingerprint in bnr_module_scope matches this provider.
    "OBJ_GEN": {"func_80083DA8": "NPCTakeShot"},
    "OBJ_TGT": {"pathContext": "gObjPathScaleVector"},
    "OBJ_VEH": {"sf3VehiclePathData": "gObjPathScaleVector"},
}


def gp_references(path):
    elf = read_elf(path)
    return {elf["symbols"][info >> 8]["name"]
            for section in elf["sections"] if section["type"] == 9
            for _, info in struct.iter_unpack("<II", section["data"]) if info & 255 == 7}


# Owner symbol, module-relative start and byte extent in the compiled data object.
LOCAL_FIELDS = {
    "OBJ_PARA": ("D_00002A78", 0x2A78, 72, {"paraDrift": (0x2A98, 16), "paraZero": (0x2AA8, 16),
                                             "paraUp": (0x2AB8, 16)}),
    "OBJ_GEN": ("D_00000714", 0x714, 44, {"linkedObject": (0x738, 4), "linkIndex": (0x73C, 4)}),
    "OBJ_INTR": ("D_000014B0", 0x14B0, 24, {"OBJ_INTR_D_14B0": (0x14B0, 24)}),
    "OBJ_SNOW": ("D_00000DDC", 0xDDC, 64, {"snowInitialWind": (0xE00, 16)}),
}


def module_fields(module, obj, base):
    """Keep interior references dependent on the real linked data declaration."""
    owner, start, size, fields = LOCAL_FIELDS[module["id"]]
    refs = {k: (v["offset"], v["size"]) for row in module["functions"]
            for k, v in row.get("module_word_references", {}).items()}
    if (obj.section != ".data" or obj.exports.get(owner) != base + start
            or obj.start > base + start or obj.start + obj.size != base + start + size):
        raise ValueError("Incorrect BNR data owner")
    for name, (offset, width) in fields.items():
        # The last vector continues into the two checked zero words
        # immediately following the initialized declaration.
        extra = 8 if module["id"] == "OBJ_PARA" and name == "paraUp" else 0
        if (not start <= offset < start + size or offset + width > start + size + extra
                or name in obj.exports
                or refs.get(name) != (offset, width)):
            raise ValueError("Invalid BNR data field")
    return {name: (owner, offset - start) for name, (offset, _) in fields.items()}


def para_storage(module, base, payload):
    physics, = [r for r in module["functions"] if r["name"] == "SF3ObjParaUpdatePhysics"]
    words = physics["module_word_references"]
    if (module["file_size"] != 0x2AD8 or LOCAL_FIELDS["OBJ_PARA"][1:3] != (0x2A78, 72)
            or words["paraUp"] != {"offset": 0x2AB8, "size": 16, "sites": {"address": [2316]}}
            or words["previousSteering"] != {"offset": 0x2AC8, "size": 4,
                                             "sites": {"load": [3180, 3212], "store": [3364]}}
            or payload is not None and (len(payload) != 0x2AD8 or any(payload[0x2AC0:]))):
        raise ValueError("Invalid parachute vector tail or steering word")
    if payload is not None:
        start = physics["file_offset"]
        match_bnr_modules.verify_module_word_references(physics, payload[start:start + physics["size"]])
    return {"paraUpZeroTail": (base + 0x2AC0, 8), "previousSteering": (base + 0x2AC8, 4)}


def para_lists(module, main, bss_shift=0):
    """Resolve the two local names for each resident list only inside OBJ_PARA."""
    if module["id"] != "OBJ_PARA":
        return {}
    rows = {r["name"]: r for r in module["functions"]}
    clear = rows["SF3ObjParaClearMainWords"]["main_bss_word_stores"]
    reset = rows["SF3ObjParaResetMotion"]
    attach = rows["SF3ObjParaAttachActor"]
    stop = rows["SF3ObjParaStop"]
    visible = rows["SF3ObjParaCheckVisibility"]["main_bss_direct_accesses"]
    if (clear != {"sf3ObjParaMainWord801223CC": [0, 4], "sf3ObjParaMainWord80122394": [8, 12]}
            or reset["main_bss_word_addresses"]["gCounterCallbackList"] != [92, 96]
            or reset["call_sites"]["EGSListAdd"] != [108]
            or attach["main_bss_word_addresses"] != {"D_8011F644": [228, 232], "D_8011F67C": [248, 252]}
            or stop["main_bss_word_addresses"] != {
                "sf3ObjParaMainWord801223CC": [16, 20], "gCounterCallbackList": [60, 64]}
            or stop["call_sites"]["EGSListRemove"] != [52] or stop["call_sites"]["EGSListAdd"] != [68]
            or visible["ParaPrimaryActor"] != [["load_word", 48, 52]]
            or visible["ParaSecondActor"] != [["load_word", 68, 72]]):
        raise ValueError("Unexpected parachute list or actor references")
    if main.get("gCounterCallbackList") in {0x80122394 + bss_shift, 0x801223CC + bss_shift}:
        raise ValueError("Parachute list conflicts with resident timer callbacks")
    return {"sf3ObjParaMainWord80122394": "paraAvailable", "D_8011F644": "paraAvailable",
            "gCounterCallbackList": "paraAvailable", "sf3ObjParaMainWord801223CC": "paraActive",
            "D_8011F67C": "paraActive", "ParaPrimaryActor": "gPlayerInfo", "ParaSecondActor": "gPlayer2Info"}


def tail_storage(module, base, payload):
    """Reserve only the zero storage evidenced by the module's own access sites."""
    name = module["id"]
    row, = [r for r in module["functions"] if r["file_offset"] == 0]
    if name == "OBJ_GEN":
        start, length = 0x740, 0x750
        fields = {"steadyTicks": (0x748, 4)}
    elif name == "OBJ_INTR":
        start, length = 0x14C8, 0x1530
        fields = {"OBJ_INTR_D_14C8": (0x14C8, 64), "OBJ_INTR_D_1528": (0x1528, 4)}
    else:
        raise ValueError("Unsupported BNR tail")
    refs = row["module_word_references"]
    if (start != sum(LOCAL_FIELDS[name][1:3]) or length != module["file_size"]
            or any((refs[k]["offset"], refs[k]["size"]) != spec for k, spec in fields.items())
            or payload is not None and (len(payload) != length or any(payload[start:]))):
        raise ValueError("Invalid BNR zero storage")
    if name == "OBJ_INTR":
        # The second indexed list proves halfword access, not a capacity.
        if (row["module_indexed_references"] != {"OBJ_INTR_D_14C8": 0x14C8, "OBJ_INTR_D_1508": 0x1508}
                or match_bnr_modules.module_indexed_extents(module) != {0x14C8: 0x14CA, 0x1508: 0x150A}):
            raise ValueError("Invalid indexed BNR storage")
        fields["OBJ_INTR_D_1508"] = (0x1508, 2)
        if payload is not None:
            match_bnr_modules.verify_indexed_s7(module, payload)
    if payload is not None:
        match_bnr_modules.verify_module_word_references(row, payload[:row["size"]])
    return {k: (base + offset, size) for k, (offset, size) in fields.items()}


def module_objects(module, units, build, base, index, *, module_gp=False, text_root=None):
    code = {row["name"]: row for row in module["functions"]}
    end = int(module["code"]["end"], 16)
    text_build = (text_root or build / "bnr_modules") / module["id"]
    if index:
        text_build /= "relocated"
    grouped = defaultdict(list)
    calls = defaultdict(dict)
    module_data = defaultdict(dict)
    for unit in units:
        offset, size = unit["offset"], unit["size"]
        if unit["kind"] == "code":
            row = code[unit["function"]]
            path = text_build / source_units.stem(row) / "module.o"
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
        if module["id"] in LOCAL_FIELDS and parts[0]["kind"] == "data":
            obj.module_fields = module_fields(module, obj, base)
            for field, (owner, delta) in obj.module_fields.items():
                obj.exports[field] = obj.exports[owner] + delta
        for unit in parts:
            if unit["kind"] == "code" and obj.exports.get(unit["function"]) != unit["address"]:
                raise ValueError(f"{unit['name']}: bad native function export")
        for symbol, value in (calls[path] | module_data[path]).items():
            if obj.imports.get(symbol, obj.exports.get(symbol)) != value:
                raise ValueError(f"{path}: wrong same-module relocation for {symbol}")
        result.append(obj)
    return result


def door_actors(module, main, stop_address=0x800AF31C):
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
    if (main.get("ElevatorDoorStopCheck") != stop_address
            or "gPlayerInfo" not in main or main.get("gPlayer2Info") != main["gPlayerInfo"] + 0x594):
        return {}
    return {"DoorPrimaryActor": "gPlayerInfo", "DoorSecondActor": "gPlayer2Info"}


def vehicle_sound(module, sound_address=0x80116C90):
    """The dispatcher's four block start/stop calls use the resident engine sound block."""
    if module["id"] != "OBJ_VEH":
        return {}
    row, = [r for r in module["functions"] if r["name"] == "SF3ObjVehDispatch"]
    uses = row["main_word_addresses"]["mVehicleSndData"]
    if ([uses["sites"], *uses["additional_sites"]] !=
            [[916, 920], [1336, 1340], [1872, 1876], [2020, 2024]]
            or int(row["linker_symbols"]["mVehicleSndData"], 16) != sound_address):
        raise ValueError("Unexpected vehicle sound block references")
    return {"mVehicleSndData": "mVehicleEngineSndData"}


def fnpc_storage(module, base, payload):
    """Six slots, two vector arrays, heights and a pair of alternating lights."""
    row, = module["functions"]
    words = row["module_word_references"]
    indexed = row["module_indexed_references"]
    sizes = {0x1B80: 6 * 512, 0x2780: 6 * 16, 0x27E0: 6 * 16, 0x2840: 6 * 2, 0x2850: 88}
    if (module["id"] != "OBJ_FNPC" or row["name"] != "SF3ObjFnpcDispatch"
            or row["file_offset"] or row["size"] != 0x1B5C or module["file_size"] != 0x28A8
            or module["tail_nonzero"]
            or {k: (v["offset"], v["size"]) for k, v in words.items()} != {
                f"OBJ_FNPC_D_{i:X}": (i, sizes[i]) for i in (0x1B80, 0x27E0, 0x2850)}
            or indexed != {f"OBJ_FNPC_D_{i:X}": i for i in (0x2780, 0x27E0, 0x2840)}):
        raise ValueError("Invalid FNPC storage layout")
    if payload is not None:
        if len(payload) != module["file_size"] or any(payload[row["size"]:]):
            raise ValueError("Expected zero-filled FNPC storage")
        match_bnr_modules.verify_indexed_s7(module, payload)
        match_bnr_modules.verify_module_word_references(row, payload[:row["size"]])
    return {f"OBJ_FNPC_D_{i:X}": (base + i, size) for i, size in sizes.items()}


def effect_imports(module, main, bss_shift=0):
    """Require the paired accesses in each bank before resolving its resident state."""
    bank = module["id"]
    if bank not in {"OBJ_EFX", "OBJ_ROT", "OBJ_LDET"}:
        return {}
    accesses = {row["name"]: row["main_bss_direct_accesses"] for row in module["functions"]}
    if bank == "OBJ_EFX":
        refs = accesses["SF3ObjEfxDispatch"]["sf3_packet_area_word0"]
        if (refs != [["load_word", 256, 260], ["load_word", 288, 292], ["store_word", 304, 308],
                     ["load_word", 376, 380], ["store_word", 392, 396], ["store_word", 416, 420],
                     ["store_word", 456, 460]] or main.get("sf3_packet_area_word0") == 0x8012245C + bss_shift):
            raise ValueError("Invalid scroll effect counter")
        return {"sf3_packet_area_word0": "activeScrollEffects"}
    if bank == "OBJ_ROT":
        refs = accesses["SF3ObjRotDispatch"]
        sounds = module["functions"][0]["main_word_addresses"]
        if (refs["gRotationPitch"] != [["load_word", 284, 288], ["load_word", 328, 332],
                                       ["load_word", 504, 508], ["store_word", 364, 368],
                                       ["store_word", 1580, 1584]]
                or sounds["mVehicleSndData"]["sites"] != [308, 312]
                or sounds["gRotLoopSound"]["sites"] != [1320, 1324]):
            raise ValueError("Invalid rotating object references")
        return {"rotatingLevelIndex": "sf_level_index_8012E2C4",
                "mVehicleSndData": "mVehicleEngineSndData", "gRotLoopSound": "mFanSndData"}
    dispatch = accesses["SF3ObjLdetDispatch"]
    trigger = accesses["SF3ObjLdetTrigger"]
    for symbol, width in (("ldetThreshold", "word"), ("ldetObjectID", "halfword"), ("ldetArmed", "byte")):
        if (not dispatch[symbol] or any(op != "store_" + width for op, _, _ in dispatch[symbol])
                or trigger[symbol][0][0] != "load_" + width
                or combined_link.RUNTIME[symbol][1] != {"word": 4, "halfword": 2, "byte": 1}[width]):
            raise ValueError("Incorrect LDET access width")
    return {}


def objective_imports(module):
    """Match both signed objective loads and the indexed 36-byte record flags."""
    if module["id"] != "OBJ_SNKF":
        return {}
    rows = {r["name"]: r for r in module["functions"]}
    for name, first in (("SF3ObjSnkfFailMission", 8), ("SF3ObjSnkfRaiseAlert", 108)):
        refs = rows[name]["main_bss_direct_accesses"]
        if refs["InitGlobal_8011F5A0"] != [["load_sbyte", first, first + 4]]:
            raise ValueError("Invalid signed objective reference")
    if rows["SF3ObjSnkfFailSlot"]["main_bss_indexed_word_loads"]["D_8012F634"] != [20, 32, 36, 40]:
        raise ValueError("Invalid SNKF record flags")
    return {"InitGlobal_8011F5A0": "sneakFailObjective", "D_8012F634": "gWeaponInfoFlags"}


def providers_for(objects, module, main, init, *, stop_address=0x800AF31C, sound_address=0x80116C90, bss_shift=0):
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
    aliases = (MAIN_ALIASES.get(module["id"], {}) | door_actors(module, main, stop_address)
               | vehicle_sound(module, sound_address) | para_lists(module, main, bss_shift)
               | effect_imports(module, main, bss_shift) | objective_imports(module))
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
    return link_banks(images, build, main, init, modules, units)


def link_banks(images, build, main, init, modules, units, *, text_root=None, prefix="",
               gp=combined_link.GP, provider_addresses=None):
    linked = set()
    for module in modules:
        name, file = module["id"], module["file"]
        if module.get("inherited_code") or name == "OBJ_SCEN":
            raise ValueError("Inherited SCEN has no native link")
        payload = images[file] if images is not None else None
        if payload is not None and (len(payload) != module["file_size"]
                                    or match_bnr_modules.sha256(payload) != module["file_sha256"]):
            raise ValueError(f"{file}: canonical payload differs from the verified placements")
        owned = [u for u in units if u["file"] == file and u["recovered"]]
        results = []
        for index, base in enumerate(match_bnr_modules.LINK_BASES):
            # S7-relative relocations use this module's own proof base.
            # VEH callbacks must close against actual functions from the same bank.
            local_gp = name in LOCAL_FIELDS or name in {"OBJ_FNPC", "OBJ_VEH"}
            objects = module_objects(module, owned, build, base, index, module_gp=local_gp, text_root=text_root)
            resident = providers_for(objects, module, main, init, **(provider_addresses or {}))
            options = {"gp": base if local_gp else gp}
            storage = {"OBJ_SNOW": snow_storage, "OBJ_FNPC": fnpc_storage,
                       "OBJ_GEN": tail_storage, "OBJ_INTR": tail_storage, "OBJ_PARA": para_storage}.get(name)
            if storage:
                options["module_storage"] = storage(module, base, payload)
            sections, _ = combined_link.link(f"BNR_{prefix}{name}_{base:X}", objects, resident, payload, base, **options)
            results.append(sections)
        first, second = results
        if first != second:
            raise ValueError(f"{file}: link closure changed between nominal bases")
        linked.update(first)
    return linked
