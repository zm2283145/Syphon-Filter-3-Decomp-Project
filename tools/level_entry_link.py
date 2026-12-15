"""INIT level callbacks require five distinct bank-local function providers."""
import json
from pathlib import Path
import struct

from bootstrap_matching import ROOT
from elf32 import read_elf


BANKS = ("GENERIC", "JUNGLE3", "AFRICA1", "AFRICA2", "ARENA1")


def check_slots(expected, relocations):
    # Several modules have the same load address and first function offset.
    # Byte comparison alone cannot catch interchanging those callbacks.
    if len(expected) != 39 or sorted(relocations) != [
            (0x48 + 4 * i, 2, name, 0) for i, name in enumerate(expected)]:
        raise ValueError("INIT callback table must relocate each slot to its selected level entry")


def candidates(init, missions, *, level_base=0x80150950, init_base=0x8015E978, prefix="FOG/"):
    manifest = json.loads((ROOT / "config/level_overlay_functions.json").read_text())
    rows = {r["name"]: r for r in manifest["functions"]}
    entries = {}
    expected = [None] * 39
    for name, slots in manifest["runtime_evidence"]["init_callback_slots"].items():
        row = rows[name]
        bank = Path(row["module"]).stem
        obj, = [o for o in missions[bank] if name in o.exports]
        unit, = obj.units
        if (bank in entries or obj.section != ".text" or obj.start != obj.exports[name]
                or obj.start != level_base + row["file_offset"]
                or unit["file"] != prefix + row["module"] or unit["function"] != name):
            raise ValueError(f"Wrong level entry provider for {name}")
        entries[bank] = (name, obj.start)
        for index in slots:
            if not 0 <= index < len(expected) or expected[index] is not None:
                raise ValueError("Invalid or duplicate INIT callback slot")
            expected[index] = name
    owner, = [o for o in init if "D_8015E9C0" in o.exports]
    if (entries.keys() != set(BANKS) or None in expected or owner.section != ".rodata"
            or owner.start != init_base or owner.exports["D_8015E9C0"] != owner.start + 0x48
            or owner.imports != dict(entries.values())):
        raise ValueError("Incomplete INIT level callback providers")
    elf = read_elf(owner.path)
    data, = [s["data"] for s in elf["sections"] if s["name"] == ".rodata"]
    rel, = [s for s in elf["sections"] if s["name"] == ".rel.rodata"]
    check_slots(expected, [(pos, info & 255, elf["symbols"][info >> 8]["name"],
                            struct.unpack_from("<I", data, pos)[0])
                           for pos, info in struct.iter_unpack("<II", rel["data"])])
    return entries


def imports(entries, exports):
    """The table is indivisible. Only a complete set can satisfy INIT."""
    if all(exports[bank].get(name) == address for bank, (name, address) in entries.items()):
        return dict(entries.values())
    return {}
