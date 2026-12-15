"""Represent the US fallback and second-player list calculations as signed player offsets."""
from dataclasses import replace
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf


# List field in each player record. A miss selects field - stride, a second
# player match adds two strides. No third player or HMD subobject is defined.
STRIDE = 0x594
PLAYER = "gPlayerInfo"
CALLERS = {
    # The door and elevator IDs share the same signed player selection.
    "sf_elevator_door_info_npc": dict.fromkeys((0x800AF260, 0x800AF31C), 0x560),
    "gPlayerCameraArray": {0x800AE7A0: 0, 0x800AEC48: 0x43C},
    "gSharedPickups": {0x800AE358: 0x43C},
    "sf_use_item_list_npc": dict.fromkeys((0x800ACC20, 0x800ACCD8, 0x800ACDAC, 0x800ACED4, 0x800ACFA8), 0x3B4),
    "sf_use_string_list_npc": dict.fromkeys((0x800AD104, 0x800AD698, 0x800ADB30, 0x800ADC74, 0x800ADDE8), 0x3D8),
}


def _refs(elf, aliases=None):
    aliases = aliases or {}
    return [(s["name"], p, t & 255, aliases.get(n, n)) for s in elf["sections"] if s["type"] == 9
            for p, t in struct.iter_unpack("<II", s["data"]) for n in [elf["symbols"][t >> 8]["name"]]]


def _rewrite(obj, old, field, player, directory, caller):
    elf = read_elf(obj.path)
    if elf["type"] != 1 or obj.section != ".text" or obj.imports.get(PLAYER) != player:
        raise ValueError("Unexpected pickup code or player reference")
    indices = {}
    for name in (old, PLAYER):
        indices[name], = [i for i, s in enumerate(elf["symbols"]) if s["name"] == name and not s["section"]]
    refs = [(sec, p, k, n) for sec, p, k, n in _refs(elf) if n in indices]
    first, second, a, b, primary = [p for _, p, k, _ in refs if k == 5]
    sites = ((first, PLAYER), (second, PLAYER), (a, old), (b, old), (primary, PLAYER))
    if (refs != [(".rel.text", p+i, k, n) for p, n in sites for i, k in ((0, 5), (4, 6))]
            or a != second + 16 or b != a + 24):
        raise ValueError("Unexpected player selection relocations")
    code, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    def word(p):
        return struct.unpack_from("<I", code, p)[0]
    reg = (word(a) >> 16) & 31
    add = 0x24000000 | (reg << 16) | (reg << 21)
    bias = player - STRIDE + field - obj.imports[old]
    if (bias != (0x3538 + field if old == "gPlayerCameraArray" else 0)
            or word(first + 4) not in (0x8C420000, 0x8C840000) or word(second + 4) != 0x8C420594
            or word(second + 12) != 0x84420002
            or not reg or any(word(p) != 0x3C000000 | reg << 16 for p in (a, b, primary))
            or any(word(p + 4) != add | bias for p in (a, b))
            or word(a + 20) != add | (2 * STRIDE) or word(primary + 4) != add | field):
        raise ValueError(f"Unexpected list address arithmetic at {obj.start:#x}")

    if old == "sf_elevator_door_info_npc":
        # Pair the setter's halfword stores with the stop check's two reads.
        accesses = {0x800AF260: ((0x74, 0xA4650000), (0x7C, 0xA4660002)),
                    0x800AF31C: ((0x78, 0x84620000), (0x8C, 0x84670002))}
        if (reg != 3 or field != 0x560 or field + 4 > STRIDE
                or any(word(p) != value for p, value in accesses[caller])):
            raise ValueError("Unexpected elevator ID pair")

    # Use the TU's existing gPlayerInfo symbol and signed LO16 addends. Both
    # HI16 addends remain zero. Preserve the independent per-game source links.
    data = bytearray(obj.path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    def offset(name):
        index, = [i for i, s in enumerate(elf["sections"]) if s["name"] == name]
        return struct.unpack_from("<I", data, shoff + index * 40 + 16)[0]
    rel = offset(".rel.text")
    text = offset(".text")
    rels, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.text"]
    for i, (pos, info) in enumerate(struct.iter_unpack("<II", rels)):
        if info >> 8 == indices[old]:
            struct.pack_into("<I", data, rel + i*8 + 4, (indices[PLAYER] << 8) | (info & 255))
            if info & 255 == 6:
                struct.pack_into("<h", data, text + pos, field - STRIDE)
    path = directory / f"list_{obj.start:X}.o"
    path.write_bytes(data)
    linux_run(["mipsel-linux-gnu-objcopy", "--strip-symbol", old, path.relative_to(ROOT).as_posix()])
    final = read_elf(path)
    newcode, = [s["data"] for s in final["sections"] if s["name"] == ".text"]
    if (final["type"] != 1 or newcode != data[text:text+len(code)]
            or any(s["name"] == old for s in final["symbols"])
            or _refs(final) != _refs(elf, {old: PLAYER})):
        raise ValueError("Unexpected normalized player relocation")
    return replace(obj, path=path, imports={n: addr for n, addr in obj.imports.items() if n != old})


def qualify(objects, runtime, directory, *, placements=None):
    player, size = runtime[PLAYER]
    if size != STRIDE or runtime["gPlayer2Info"] != (player + STRIDE, STRIDE):
        raise ValueError("Unexpected player stride")
    updated = {}
    directory.mkdir(exist_ok=True, parents=True)
    for old, rows in CALLERS.items():
        uses = [o for o in objects if old in o.imports]
        callers = {placements[n] if placements is not None else n: n for n in rows}
        if {o.start for o in uses} != callers.keys() or len(uses) != len(rows):
            raise ValueError(f"Unexpected set of list callers for {old}")
        for obj in uses:
            caller = callers[obj.start]
            updated[obj.start] = _rewrite(obj, old, rows[caller], player, directory, caller)
    return [updated.get(o.start, o) for o in objects]
