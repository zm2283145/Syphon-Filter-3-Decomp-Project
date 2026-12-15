"""Verify the accessed leave fields of the two different title-mode tables."""
from dataclasses import replace
import hashlib
import struct

from elf32 import read_elf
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


def mode_callbacks(objects, bank="TITLE2", *, offsets=None):
    """Resolve offset labels only to actual entry points in this bank."""
    anchor = {"TITLE2": "D_8015CCE4", "MENU": "D_8014F984", "MENU2": "D_8014F480"}[bank]
    owner, = [o for o in objects if anchor in o.exports]
    base = 0x80150950 if bank == "TITLE2" else 0x80146950
    names = {}
    for label, address in owner.imports.items():
        if not label.startswith(bank.lower() + "_"):
            continue
        offset = address - base if offsets is None else offsets[address]
        if label != f"{bank.lower()}_{offset:05X}":
            raise ValueError(f"Invalid {bank} callback label: {label}")
        entry, = [u["function"] for o in objects if o.section == ".text" for u in o.units
                  if u["address"] == address and o.exports.get(u["function"]) == address]
        names[label] = entry
    return names


def _text(elf):
    section, = [s for s in elf["sections"] if s["name"] == ".text"]
    return section["data"]


def _check_lookup(bank, objects, base, addend, shift=0, data_shift=0):
    obj, = [o for o in objects if TABLE in o.imports]
    setter, off, mode = {"TITLE": (0x80151A08, 0x14, 0x8015741C),
                         "TITLE2": (0x8015296C, 0x20, 0x8015CCCC)}[bank]
    setter += shift
    mode += data_shift
    elf = read_elf(obj.path)
    lookup = struct.unpack_from("<9I", _text(elf), off)
    if (obj.exports.get("iTitleSetMode") != setter or obj.start != setter
            or obj.imports[TABLE] != base or obj.imports.get("mTitleMode") != mode
            or [(pos, k) for pos, k, name in _relocs(elf) if name == TABLE] != [(off + 4, 5), (off + 12, 6)]
            or lookup[:6] != (0x21140, 0x3C010000, 0x00220821, 0x8C220000 | addend, 0, 0x10400003)
            or lookup[7:] != (0x0040F809, 0)):
        raise ValueError(f"Unexpected {bank} leave lookup")
    return mode


def _check_start(objects, runtime, address, shift=0, memset=0x800266A8):
    # The first word of the packet buffer is read for the startup mode.
    # It is cleared in iTitleStart before TitleSaveScreen pushes mode zero.
    _, start = _caller(objects, "iTitleStart", 0x80151D80 + shift, (
        ("D_80157650", address, 5, 0x2C0), ("EGSMiscMemset", memset, 4, 0x2D8)))
    _, save = _caller(objects, "TitleSaveScreen", 0x80156D78 + shift, (
        ("mTitleMode", 0x8015741C + shift, 5, 4), ("iTitleStart", 0x80151D80 + shift, 4, 0x24),
        ("iTitlePushMode", 0x80151AF4 + shift, 4, 0x2C)))
    if (runtime.get("D_80157650") != (address, 2400)
            or struct.unpack_from("<7I", _text(start), 0x2C0) != (
                0x3C040000, 0x24840000, 0x2821, 0x3C100000, 0x8E100000, 0x24060960, 0x0C000000)
            or struct.unpack_from("<I", _text(save), 12)[0] != 0x24020010
            or struct.unpack_from("<6I", _text(save), 0x1C) != (
                0x14620005, 0, 0x0C000000, 0, 0x0C000000, 0x2021)):
        raise ValueError("Invalid TITLE mode-16 packet initialization")


def prepare(bank, objects, inputs, runtime, *, shift=0, data_shift=0, resident=None):
    """Check every leave relocation before exposing the original table view."""

    start, addend, count = LAYOUT[bank]
    anchor = f"D_{start:08X}"
    start += data_shift
    first = start + 28
    base = first - addend
    mode = _check_lookup(bank, objects, base, addend, shift, data_shift)
    owner, = [o for o in objects if o.exports.get(anchor) == start]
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
        _check_start(objects, runtime, first + count * 32, shift,
                     resident["EGSMiscMemset"] if resident is not None else 0x800266A8)
    rel = _relocs(elf, ".rel.data")
    for i in range(count):
        addr = first + 32 * i
        pos = addr - owner.start
        value = raw["data"][pos:pos + 4]
        name, target = CALLBACKS[bank].get(i, (None, 0))
        if name and resident is not None:
            target = resident[name] if name == "SysStopMovie" else target + data_shift
        entries = [(p - pos, k, n) for p, k, n in rel if pos - 3 <= p < pos + 4]
        if (value != bytes(4) or pos + 4 > owner.size
                or entries != ([(0, 2, name)] if name else [])
                or struct.unpack_from("<I", data, pos)[0] != target
                or name and owner.imports.get(name) != target):
            raise ValueError(f"Incorrect {bank} leave relocation for mode {i}")
    if owner not in inputs:
        raise ValueError(f"Missing {bank} mode data owner")
    whole = replace(owner, exports={**owner.exports, TABLE: base}, imports=dict(owner.imports))
    if bank == "TITLE":
        whole.imports["D_80157650"] = first + count * 32
        whole.imports["iTitleStart"] = 0x80151D80 + shift
    return [whole if o is owner else o for o in inputs]


def assignment(bank, definitions, *, shift=0):
    """Preserve the compiler's HI/LO addend and use the retained field as anchor."""
    start, addend, _ = LAYOUT[bank]
    if definitions[TABLE] != start + shift + 28 - addend:
        raise ValueError("Incorrect title mode descriptor base")
    name = f"D_{start:08X}"
    if definitions.get(name) != start + shift:
        raise ValueError("Missing title mode data anchor")
    return f"{TABLE} = {name} + {28 - addend};"
