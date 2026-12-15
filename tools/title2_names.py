"""Retain TITLE2's two player-name tables and their original R_MIPS_32 entries."""
import struct

from elf32 import read_elf, write_data_elf


TABLES = (
    ("D_8015C6BC", 27, 0x80150978, 0x80150A40, 6),
    ("D_8015C728", 12, 0x80150A40, 0x80150AA8, 8),
)


def check_strings(exports, first, end, limit, base, payload):
    """Both tables list consecutive, individually padded names in reverse order."""
    ordered = sorted(((addr, symbol) for symbol, addr in exports.items()
                      if first <= addr < end), reverse=True)
    for address, symbol in ordered:
        data = payload[address - base:end - base]
        length = data.find(b"\0")
        if (address < base or address % 4 or len(data) != end - address
                or not 0 < length <= limit or any(data[length:])):
            raise ValueError(f"Invalid TITLE2 name at {symbol}")
        end = address
    if end != first:
        raise ValueError("Missing TITLE2 name")
    return ordered


def check_refs(symbol, count, expected, refs, words):
    if (len(expected) != count or len(words) != count * 4 or any(words)
            or sorted(refs) != [(i * 4, 2, name) for i, (_, name) in enumerate(expected)]):
        raise ValueError(f"Wrong TITLE2 name relocation in {symbol}")


def extract(objects, inputs):
    from combined_link import BUILD, Object

    owner, = [o for o in objects if "D_8015C6BC" in o.exports]
    strings, = [o for o in objects if "D_80150978" in o.exports]
    if owner in inputs:
        return inputs
    elf = read_elf(owner.path)
    raw, = [s["data"] for s in elf["sections"] if s["name"] == ".data"]
    rel, = [s["data"] for s in elf["sections"] if s["name"] == ".rel.data"]
    names, = [s["data"] for s in read_elf(strings.path)["sections"] if s["name"] == ".rodata"]
    leaves = []
    for symbol, count, first, end, limit in TABLES:
        start = owner.exports[symbol]
        pos = start - owner.start
        size = count * 4
        if (not 0 <= pos <= owner.size - size
                or any(start < addr < start + size for addr in owner.exports.values())):
            raise ValueError("Invalid TITLE2 pointer table extent")
        refs = [(off - pos, info & 255, elf["symbols"][info >> 8]["name"])
                for off, info in struct.iter_unpack("<II", rel) if pos - 3 <= off < pos + size]
        expected = check_strings(strings.exports, first, end, limit, strings.start, names)
        words = raw[pos:pos + size]
        check_refs(symbol, count, expected, refs, words)
        path = BUILD / "sdk" / (symbol + ".o")
        write_data_elf(path, words, symbol, relocations=[(off, name) for off, _, name in refs])
        leaves.append(Object(path, ".data", start, size, [], {symbol: start},
                             {name: addr for addr, name in expected}))
    return inputs + leaves
