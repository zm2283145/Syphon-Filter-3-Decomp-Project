"""Check the native US message path, including calls back into INIT."""
import struct

from elf32 import read_elf

# (MAIN caller, offset of its JAL, INIT callee, actual INIT entry).
CALLS = {
    # SysChangeLevel loads INIT.OVL before either call.
    "sf3_change_init_sound": ("SysChangeLevel", 0x154, "SysInitSound", 0x8016E60C),
    "sf3_change_clear_heap": ("SysChangeLevel", 0x170, "ClearHeapBelow", 0x80162FCC),
    "PathSetupEX_NoMoveInfo": ("CAMERAObjDispatch", 0x9B0, "PathSetupEX_NoMoveInfo", 0x8016946C),
    "InitFunction_0B6E4": ("PLAYERObjDispatch", 0x9C, "InitFunction_0B6E4", 0x8016A05C),
    "LevelCreateGOBJ": ("RELOC_OBJ_SCEN", 0xE8, "LevelCreateGOBJ", 0x80161B70),
    "PathSetupEX": ("RELOC_OBJ_SCEN", 0x100, "PathSetupEX", 0x80169448),
    "func_8016733C": ("PICKUPObjDispatch", 0x564, "PICKUPObjInit", 0x8016733C),
    "ssModelOpOverlayInit": ("ssModelOp", 0x5C, "ModelStreamInit", 0x8016D1D0),
}
RESIDENT = {
    "SysPostMessage": 0x8002B608, "sysTable": 0x8010F33C, "gameSysTable": 0x8010F354,
    "gDispatchFunctions": 0x8010F0F0, "SysSaveScreen": 0x8002C764,
    "RELOC_OBJ_SCEN": 0x800C583C, "GameSysTableHook": 0x8002D2BC,
}


def require(obj, symbol, target, sites):
    elf = read_elf(obj.path)
    refs = [(section["name"], off, info & 255) for section in elf["sections"] if section["type"] == 9
            for off, info in struct.iter_unpack("<II", section["data"])
            if elf["symbols"][info >> 8]["name"] == symbol]
    if obj.imports.get(symbol) != target or refs != [(".rel" + obj.section, off, kind) for off, kind in sites]:
        raise ValueError(f"Incorrect message dependency {symbol} at {obj.start:#x}")


def entry(objects, name, target, bank):
    obj, = [o for o in objects if name in o.exports]
    if (obj.section != ".text" or obj.exports[name] != target
            or not any(u.get("file") == f"BIN/{bank}.OVL" and u.get("function") == name
                       and u["address"] == target for u in obj.units)):
        raise ValueError(f"Wrong {bank} entry for {name}")
    return obj


def check(main, init, *, placements=RESIDENT, init_shift=0):
    for symbol, (caller, offset, owner, address) in CALLS.items():
        address += init_shift
        obj, = [o for o in main if symbol in o.imports]
        if obj.exports.get(caller) != obj.start or obj.section != ".text":
            raise ValueError(f"Incorrect INIT call from {caller}")
        require(obj, symbol, address, [(offset, 4)])
        entry(init, owner, address, "INIT")

    def resident(name):
        obj, = [o for o in main if name in o.exports]
        if obj.exports[name] != placements[name]:
            raise ValueError(f"Misplaced message provider {name}")
        return obj

    post = resident("SysPostMessage")
    require(post, "sysTable", placements["sysTable"],
            [(p, k) for hi in (0xA4, 0xC4, 0x154) for p, k in ((hi, 5), (hi + 8, 6))])
    require(post, "gDispatchFunctions", placements["gDispatchFunctions"], [(0x1D8, 5), (0x1E0, 6)])
    require(resident("GameSysTableHook"), "gameSysTable", placements["gameSysTable"], [(0, 5), (4, 6)])
    table = resident("sysTable")
    if table is not resident("gameSysTable") or table.section != ".data" or table.start != placements["sysTable"]:
        raise ValueError("Missing system callback table owner")
    require(table, "InitFunction_0A790", 0x80169290 + init_shift, [(0x28, 2)])
    callback = entry(init, "InitFunction_0A790", 0x80169290 + init_shift, "INIT")
    require(callback, "SysPostMessage", placements["SysPostMessage"], [(0xCC, 4)])


def verify_final(exports, init, *, placements=RESIDENT, init_shift=0):
    if any(exports.get(n) != placements[n] for n in RESIDENT):
        raise ValueError("MAIN message dispatch incomplete")
    if (init.get("InitFunction_0A790") != 0x80169290 + init_shift
            or any(init.get(n) != a + init_shift for _, _, n, a in CALLS.values())):
        raise ValueError("INIT message dispatch incomplete")
