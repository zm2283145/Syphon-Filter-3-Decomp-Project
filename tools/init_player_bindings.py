"""Resolve the two scaled attachment stores and the player-specific pointer in INIT."""
from dataclasses import replace
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf

# 0x8012240C is filled by the one- or two-player LoadHogFile loop in
# InitFunction_0479C. 0x80122424 holds an object, unlike the unrelated
# byte gInEOLState in SysCopyMsgQueue and InitFunction_0479C.
RUNTIME = {
    "D_8012240C": (0x8012240C, 2 * 4),
    "playerAuxObject": (0x80122424, 4),
    "gNPCGrenadeFrame": (0x8012E34C, 3 * 4),
}
ROLES = {
    "D_8012E2CC": ("gNPCGrenadeGobj", 0x8012E2CC, -4),
    "D_8012E348": ("gNPCGrenadeFrame", 0x8012E348, -4),
    "gMpInfo": ("gMpGameInfo", 0x8012D668, -68),
    "gInEOLState": ("playerAuxObject", 0x80122424, 0),
}


def _relocations(elf, names=None):
    names = names or {}
    return [(s["name"], p, t & 255, names.get(n, n)) for s in elf["sections"] if s["type"] == 9
            for p, t in struct.iter_unpack("<II", s["data"]) for n in [elf["symbols"][t >> 8]["name"]]]


def _text(elf):
    section, = [s for s in elf["sections"] if s["name"] == ".text"]
    return section["data"]


def check_fields(obj, elf, runtime, *, init_shift=0, storage_shift=0):
    if (obj.start != 0x8016A05C + init_shift or obj.size != 2004 or elf["type"] != 1 or
            obj.exports.get("InitFunction_0B6E4") != obj.start):
        raise ValueError("Wrong INIT player owner")
    owners = {**RUNTIME, "gNPCGrenadeGobj": (0x8012E2D0, 3 * 4),
              "levelHmdBlocks": (0x8012D3C8, 185 * 4), "gMpGameInfo": (0x8012D6AC, 0xC4),
              "gInEOLState": (0x801222FC, 1), "gPlayerRadioFlag": (0x80122420, 1)}
    if any(runtime.get(n) != (a + storage_shift, size) for n, (a, size) in owners.items()):
        raise ValueError("Changed MAIN player storage")
    # The TUs used biased addresses. No storage is allocated at those expressions.
    for old, (new, address, delta) in ROLES.items():
        address += storage_shift
        if (obj.imports.get(old) != address or new in obj.imports
                or runtime[new][0] + delta != address
                or [s["section"] for s in elf["symbols"] if s["name"] == old] != [0]):
            raise ValueError(f"Incorrect player role {old}")
    pairs = {
        "D_8012E2CC": [(0x67C, 0x684)], "D_8012E348": [(0x688, 0x690)],
        "gMpInfo": [(0x1F8, 0x1FC), (0x210, 0x214), (0x3C8, 0x3CC)],
        "gInEOLState": [(0x6E4, 0x6E8), (0x6F4, 0x6F8), (0x718, 0x71C)],
        "D_8012240C": [(0xB8, 0xC0), (0x16C, 0x174)],
        "D_801173F0": [(0x3A0, 0x3A4)], "D_80122420": [(0x770, 0x774)],
    }
    rel = _relocations(elf)
    for n, sites in pairs.items():
        if [(s, p, k) for s, p, k, name in rel if name == n] != [
                (".rel.text", p, k) for hi, lo in sites for p, k in ((hi, 5), (lo, 6))]:
            raise ValueError(f"Incorrect player field references for {n}")
    for name, sites in (("EGSDisplayFixupMPC", (0x12C, 0x1A4)), ("InitFunction_0DEC0", (0x7A4,))):
        if [(s, p, k) for s, p, k, n in rel if n == name] != [(".rel.text", p, 4) for p in sites]:
            raise ValueError(f"Incorrect player call to {name}")
    # Choose one or four objects. Index zero is a player attachment and skips
    # the array stores. Indices 1..3 become the three slots with link = i-1.
    # The two option records have stride 68. The fallback pointer starts
    # 68 bytes earlier in the existing final 17 HMD words.
    words = {
        0x84: 0x0002982B, 0xB4: 0x00131080, 0xC0: 0x8C240000, 0x168: 0x00131080, 0x174: 0x8C240000,
        0x1E8: 0x12420009, 0x1F4: 0x8C420594, 0x1F8: 0x3C030000, 0x1FC: 0x24630000,
        0x200: 0x16420005, 0x20C: 0x24630088, 0x210: 0x3C030000, 0x214: 0x24630044,
        0x218: 0xAC830564, 0x3A4: 0x8CC60000, 0x3BC: 0x00131100, 0x3C0: 0x00531021,
        0x3C4: 0x00021080, 0x3C8: 0x3C030000, 0x3CC: 0x24630044, 0x3D0: 0x00438021,
        0x580: 0x16420002, 0x584: 0x24130001, 0x588: 0x24130004, 0x590: 0x00008821,
        0x650: 0x16200008, 0x66C: 0x080001A8, 0x670: 0x26310001, 0x678: 0x00111080,
        0x67C: 0x3C010000, 0x680: 0x00220821, 0x684: 0xAC300000,
        0x688: 0x3C010000, 0x68C: 0x00220821, 0x690: 0xAC230000,
        0x694: 0x2622FFFF, 0x698: 0xA2020025, 0x69C: 0x26310001, 0x6A0: 0x0233102A,
        0x6A4: 0x1440FFBB, 0x6E8: 0xAC220000, 0x6F8: 0x8C630000, 0x71C: 0x8C420000,
        0x774: 0xA0200000,
    }
    code = _text(elf)
    if any(struct.unpack_from("<I", code, p)[0] != w for p, w in words.items()):
        raise ValueError("Changed INIT player field arithmetic")


def qualify(objects, main, runtime, directory, *, init_shift=0, storage_shift=0, hmd_start=0x8001B10C):
    """Retain all instructions and HI/LO targets while changing the owner/addend pair."""
    obj, = [o for o in objects if "InitFunction_0B6E4" in o.exports]
    hmd, = [o for o in main if "EGSDisplayFixupMPC" in o.exports]
    asm = read_elf(hmd.path)
    entry, = [s for s in asm["symbols"] if s["name"] == "EGSDisplayFixupMPC"]
    if (hmd.start != hmd_start or hmd.size != 2184 or hmd.exports[entry["name"]] != hmd_start + 0x840
            or asm["sections"][entry["section"]]["name"] != ".text"
            or (entry["value"], entry["size"]) != (0x840, 72)
            or obj.imports.get(entry["name"]) != hmd.start + entry["value"]):
        raise ValueError("Missing EGSDisplayFixupMPC assembly entry")
    elf = read_elf(obj.path)
    check_fields(obj, elf, runtime, init_shift=init_shift, storage_shift=storage_shift)
    names = {old: new for old, (new, _, _) in ROLES.items()}
    imports = dict(obj.imports)
    for old, (new, _, delta) in ROLES.items():
        imports[new] = imports.pop(old) - delta
    directory.mkdir(exist_ok=True, parents=True)
    path = directory / "init_player.o"
    changes = [arg for old, new in names.items() for arg in ("--redefine-sym", f"{old}={new}")]
    linux_run(["mipsel-linux-gnu-objcopy", *changes, obj.path.relative_to(ROOT).as_posix(),
               path.relative_to(ROOT).as_posix()])
    renamed = read_elf(path)
    if (renamed["type"] != 1 or _text(elf) != _text(renamed)
            or _relocations(elf, names) != _relocations(renamed)):
        raise ValueError("Changed INIT player instructions or relocations")
    data = bytearray(path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    index, = [i for i, s in enumerate(renamed["sections"]) if s["name"] == ".text"]
    start, = struct.unpack_from("<I", data, shoff + 40 * index + 16)
    for _, p, kind, old in _relocations(elf):
        if old in ROLES and kind == 6:
            value, = struct.unpack_from("<h", data, start + p)
            struct.pack_into("<h", data, start + p, value + ROLES[old][2])
    path.write_bytes(data)
    return [replace(o, path=path, imports=imports) if o is obj else o for o in objects]
