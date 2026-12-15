"""Give ambiguous legacy external names a module-specific owner."""
from dataclasses import replace
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf


ROWS = {
    **{a: ("gWeaponInfo", "D_80132B7C", 0x80132B7C)
       for a in (0x8003B488, 0x8003FD00, 0x8004B64C, 0x8004F2F8, 0x80066E58)},
    0x800AC694: ("gWeaponInfo", "itemRow9", 0x80132CB4),
    0x8008B910: ("gUseMsgs", "useMessageRow6", 0x8013C0D8),
    0x800ACA10: ("gStringTable", "contactStrings", 0x8013C338),
    0x800C5CD4: ("mPersistentText", "D_801220B8", 0x801220B8),
}


def relocations(elf, rename=None):
    rename = rename or {}
    return [(s["name"], p, t & 255, rename.get(n, n)) for s in elf["sections"] if s["type"] == 9
            for p, t in struct.iter_unpack("<II", s["data"]) for n in [elf["symbols"][t >> 8]["name"]]]


def rename_imports(obj, elf, names, directory):
    path = directory / f"role_{obj.start:X}.o"
    changes = [arg for old, new in names.items() for arg in ("--redefine-sym", f"{old}={new}")]
    linux_run(["mipsel-linux-gnu-objcopy", *changes,
               obj.path.relative_to(ROOT).as_posix(), path.relative_to(ROOT).as_posix()])
    final = read_elf(path)
    def payload(e):
        return {s["name"]: s["data"] for s in e["sections"] if s["flags"] & 2}
    refs = {names.get(n, n): a for n, a in obj.imports.items()}
    if (len(refs) != len(obj.imports) or final["type"] != 1 or payload(elf) != payload(final)
            or relocations(elf, names) != relocations(final)):
        raise ValueError(f"Changed section content or relocation at {obj.start:#x}")
    return replace(obj, imports=refs, path=path)


def qualify(objects, directory, *, init=False, title=False, placements=None, storage_shift=0, init_shift=0,
            object_table=0x80121BFC):
    directory.mkdir(exist_ok=True, parents=True)
    by_start = {o.start: o for o in objects}
    # MAIN exports Sf3InitObjectTableRole as the AFRICA1 string. The
    # identically spelled external in BEAM is the 76-byte object table.
    rows = {
        0x801653C0: ("Sf3InitObjectTableRole", "InitGlobal_80121BFC", object_table),
        # INIT resets a word, not MAIN's byte at 0x8012229C.
        0x8015EE9C: ("gStallLoaded", "D_801223C4", 0x801223C4),
    } if init else ROWS
    if title:
        # Only the shared query reader uses TITLE2's mask spelling. In
        # TITLE the same name also denotes the memory card filename format.
        rows = {0x80152408: ("D_80150E38", "D_80150B50", 0x80150B50),
                0x801564B4: ("iTitleSetMode", "iTitlePushMode", 0x80151AF4)}
    for start, (old, new, address) in rows.items():
        if placements is not None:
            start = placements[start]
        elif init:
            start += init_shift
        if old != "Sf3InitObjectTableRole":
            address += storage_shift
        obj = by_start[start]
        elf = read_elf(obj.path)
        refs = [(p, t) for sec, p, t, n in relocations(elf) if n == old and sec == ".rel.text"]
        if (obj.imports.get(old) != address or new in obj.imports or not refs or elf["type"] != 1
                or any(s["section"] for s in elf["symbols"] if s["name"] == old)):
            raise ValueError(f"Invalid external role for {start:#x}")
        code, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
        if title and old == "iTitleSetMode":
            if (obj.exports.get("iTitleCheat") != start or refs != [(0x7C, 4)]
                    or struct.unpack_from("<I", code, 0x7C)[0] != 0x0C000000
                    or obj.imports.get("gCheatAvailableFlag") != 0x801223A4 + storage_shift
                    or [(p, k) for sec, p, k, n in relocations(elf)
                        if sec == ".rel.text" and n == "gCheatAvailableFlag"] != [(0x48, 5), (0x4C, 6)]
                    or struct.unpack_from("<II", code, 0x48) != (0x3C020000, 0x90420000)):
                raise ValueError("Incorrect TITLE cheat dispatch")
        elif title:
            if (obj.exports.get("iQuery") != start or refs != [(0x1C, 5), (0x20, 6)]
                    or struct.unpack_from("<II", code, 0x1C) != (0x3C040000, 0x24840000)):
                raise ValueError("Incorrect TITLE query mask")
        elif old == "gStallLoaded":
            if (obj.exports.get("iLevelLoadDatFileInit") != 0x8015F200 + init_shift
                    or refs != [(0x5F8, 5), (0x5FC, 6)]
                    or struct.unpack_from("<II", code, 0x5F8) != (0x3C010000, 0xAC200000)):
                raise ValueError("Invalid INIT common string count reset")
        elif init:
            if (obj.exports.get("BEAMObjInit") != start or refs != [(96, 5), (100, 6)]
                    or obj.imports.get("Sf3InitLookupObjectRole") != 0x80161B70 + init_shift
                    or any(struct.unpack_from("<H", code, p)[0] for p, _ in refs)):
                raise ValueError("Invalid BEAM object table reference")
        elif old == "mPersistentText":
            if refs != [(0xA0, 7)]:
                raise ValueError("Incorrect scenery radius access")
        else:
            if [t for _, t in refs] != [5, 6] * (len(refs) // 2):
                raise ValueError(f"Unexpected role relocations: {start:#x}")
            bound = {"gUseMsgs": 0x8013C318, "gStringTable": 0x8013C3B8, "gWeaponInfo": 0x80133110}[old]
            for p, kind in refs:
                value, = struct.unpack_from("<H", code, p)
                if (kind == 5 and value) or (kind == 6 and address + value >= bound + storage_shift):
                    raise ValueError("Invalid field addend")
        by_start[start] = rename_imports(obj, elf, {old: new}, directory)
    return [by_start[o.start] for o in objects]
