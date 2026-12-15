"""Verify the accessed leave fields of the two different title-mode tables."""
from dataclasses import replace
import hashlib
import struct

from elf32 import read_elf, write_data_elf
from title_card_start import _caller, _relocs


# Each entry is the original C relocation and its expected US link constraint.
# The owning function must resolve in this title bank or the MAIN link.
CALLBACKS = {
    "TITLE": {1: ("title_055E8", 0x80155F38), 6: ("SysStopMovie", 0x8002C930),
              9: ("iLeaveLevel", 0x80155F40), 12: ("SysStopMovie", 0x8002C930)},
    "TITLE2": {1: ("title2_07DAC", 0x801586FC), 8: ("Title2LeaveMp_7DB4", 0x80158704),
               9: ("iLeaveLevel", 0x80158870), 13: ("title2_07F44", 0x80158894),
               15: ("title2_07E3C", 0x8015878C)},
}
TABLE = "mTitleModeTable"
# First descriptor, field addend used by the compiled caller, static row count.
LAYOUT = {"TITLE": (0x80157434, 16, 16), "TITLE2": (0x8015CCE4, 0, 17)}


def _text(elf):
    section, = [s for s in elf["sections"] if s["name"] == ".text"]
    return section["data"]


def _check_lookup(bank, objects, base, addend):
    obj, = [o for o in objects if TABLE in o.imports]
    setter, off, mode = {"TITLE": (0x80151A08, 0x14, 0x8015741C),
                         "TITLE2": (0x8015296C, 0x20, 0x8015CCCC)}[bank]
    elf = read_elf(obj.path)
    lookup = struct.unpack_from("<9I", _text(elf), off)
    if (obj.exports.get("iTitleSetMode") != setter or obj.start != setter
            or obj.imports[TABLE] != base or obj.imports.get("mTitleMode") != mode
            or [(pos, k) for pos, k, name in _relocs(elf) if name == TABLE] != [(off + 4, 5), (off + 12, 6)]
            or lookup[:6] != (0x21140, 0x3C010000, 0x00220821, 0x8C220000 | addend, 0, 0x10400003)
            or lookup[7:] != (0x0040F809, 0)):
        raise ValueError(f"Unexpected {bank} leave lookup")
    return mode


def _check_start(objects, runtime, address):
    # The first word of the packet buffer is read for the startup mode.
    # It is cleared in iTitleStart before TitleSaveScreen pushes mode zero.
    _, start = _caller(objects, "iTitleStart", 0x80151D80, (
        ("D_80157650", address, 5, 0x2C0), ("EGSMiscMemset", 0x800266A8, 4, 0x2D8)))
    _, save = _caller(objects, "TitleSaveScreen", 0x80156D78, (
        ("mTitleMode", 0x8015741C, 5, 4), ("iTitleStart", 0x80151D80, 4, 0x24),
        ("iTitlePushMode", 0x80151AF4, 4, 0x2C)))
    if (runtime.get("D_80157650") != (address, 2400)
            or struct.unpack_from("<7I", _text(start), 0x2C0) != (
                0x3C040000, 0x24840000, 0x2821, 0x3C100000, 0x8E100000, 0x24060960, 0x0C000000)
            or struct.unpack_from("<I", _text(save), 12)[0] != 0x24020010
            or struct.unpack_from("<6I", _text(save), 0x1C) != (
                0x14620005, 0, 0x0C000000, 0, 0x0C000000, 0x2021)):
        raise ValueError("Invalid TITLE mode-16 packet initialization")


def prepare(bank, objects, inputs, runtime):
    """Use the complete owner when available, otherwise retain only accessed fields."""
    from combined_link import BUILD, Object

    start, addend, count = LAYOUT[bank]
    first = start + 28
    base = first - addend
    mode = _check_lookup(bank, objects, base, addend)
    owner, = [o for o in objects if o.exports.get(f"D_{start:08X}") == start]
    unit, = owner.units
    elf = read_elf(owner.path)
    raw, = [s for s in elf["sections"] if s["name"] == ".data"]
    linked = read_elf(owner.path.with_suffix(".elf"))
    data, = [s["data"][:owner.size] for s in linked["sections"] if s["name"] == ".data"
             and s["address"] == owner.start]
    if (elf["type"] != 1 or raw["flags"] != 3 or owner.section != ".data"
            or unit["file"] != f"BIN/{bank}.OVL" or unit["size"] != owner.size
            or hashlib.sha256(data).hexdigest() != unit["target_sha256"]
            or struct.unpack_from("<I", data, mode - owner.start)[0] != 16
            or [s["name"] for s in elf["sections"] if s["type"] in (4, 9)] != [".rel.data"]):
        raise ValueError(f"Invalid {bank} mode data owner")
    if bank == "TITLE":
        if owner.start + owner.size != first + count * 32:
            raise ValueError("Unexpected TITLE mode-16 boundary")
        _check_start(objects, runtime, first + count * 32)
    rel = _relocs(elf, ".rel.data")
    leaves = []
    for i in range(count):
        addr = first + 32 * i
        pos = addr - owner.start
        value = raw["data"][pos:pos + 4]
        name, target = CALLBACKS[bank].get(i, (None, 0))
        entries = [(p - pos, k, n) for p, k, n in rel if pos - 3 <= p < pos + 4]
        if (value != bytes(4) or pos + 4 > owner.size
                or entries != ([(0, 2, name)] if name else [])
                or struct.unpack_from("<I", data, pos)[0] != target
                or name and owner.imports.get(name) != target):
            raise ValueError(f"Incorrect {bank} leave relocation for mode {i}")
        if owner in inputs:
            continue
        symbol = f"sf3_leave_{i:02d}"
        path = BUILD / "sdk" / f"{bank.lower()}_{symbol}.o"
        write_data_elf(path, value, symbol, relocations=[(p, n) for p, _, n in entries])
        if _relocs(read_elf(path), ".rel.data") != entries:
            raise ValueError("Changed title callback relocation")
        leaves.append(Object(path, ".data", addr, 4, [], {symbol: addr}, {name: target} if name else {}))

    if owner in inputs:
        whole = replace(owner, exports={**owner.exports, TABLE: base})
        return [whole if o is owner else o for o in inputs]

    # The single base relocation represents every indexed load. Require the
    # entire column in the same fixed point, including both calls to SysStopMovie.
    head = leaves[0]
    head.exports[TABLE] = base
    head.imports.update({n: a for o in leaves[1:] for n, a in o.exports.items()})
    if bank == "TITLE":
        head.imports["D_80157650"] = first + count * 32
        head.imports["iTitleStart"] = 0x80151D80
    return inputs + leaves


def complete(group):
    """Keep a partial owner only when all of its leave fields can link."""
    if any(TABLE in o.exports for o in group):
        return group
    return [o for o in group if not any(name.startswith("sf3_leave_") for name in o.exports)]


def assignment(bank, definitions):
    """Preserve the compiler's HI/LO addend and use the retained field as anchor."""
    start, addend, _ = LAYOUT[bank]
    if definitions[TABLE] != start + 28 - addend:
        raise ValueError("Incorrect title mode descriptor base")
    if "sf3_leave_00" in definitions:
        if any(definitions.get(f"sf3_leave_{i:02d}") != start + 28 + i * 32
               for i in range(LAYOUT[bank][2])):
            raise ValueError("Incomplete title mode column")
        return f"{TABLE} = sf3_leave_00 - {addend};"
    name = f"D_{start:08X}"
    if definitions.get(name) != start:
        raise ValueError("Missing title mode data anchor")
    return f"{TABLE} = {name} + {28 - addend};"
