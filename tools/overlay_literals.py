"""Bank-local data leaves that can link before their parent tables."""

import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf, write_data_elf


def map_markers():
    """The nonempty rows point to consecutive four-byte marker records."""
    cursor = 0x80146990
    for count in (5, 7, 0, 6, 6, 7, 10, 0, 3, 4, 9, 2, 11, 3, 6, 7, 0, 4, 0):
        yield cursor, count
        cursor += 4 * count
    if cursor != 0x80146AF8:
        raise ValueError("Invalid marker array end")


def map_references(owner, payload, refs, *, shift=0):
    """Validate each map's marker span and preserve both function pointer columns."""
    imports = {}
    expected = []
    for i, (address, count) in enumerate(map_markers()):
        pos = i * 16
        if struct.unpack_from("<4I", payload, pos) != (count, 0, 0, 0):
            raise ValueError("Unexpected map record or relocation addend")
        if not count:
            continue
        marker = f"D_{address:08X}"
        if owner.exports.get(marker) != address + shift:
            raise ValueError("Missing map marker export")
        imports[marker] = address + shift
        expected.append((pos + 4, 2, marker))
        for offset in ([8, 12] if i in (0, 4, 5, 6, 13, 15, 17) else [8]):
            name, = [n for p, k, n in refs if p == pos + offset and k == 2]
            imports[name] = owner.imports[name]
            expected.append((pos + offset, 2, name))
    if sorted(refs) != expected:
        raise ValueError("Unexpected map dispatch relocations")
    return imports


LEAVES = {
    "INIT": (("D_8016EB60", 4, True), ("D_8016EC20", 16, True),
             ("D_8015EB0C", 16, False), ("D_8015EB1C", 16, False),
             ("D_8015EB2C", 16, False), ("D_8015EB3C", 8, False), ("D_8015EB44", 24, False),
             ("D_8015EB5C", 8, False), ("D_8015EB64", 8, False), ("D_8015EB6C", 8, False),
             ("D_8015EB74", 8, False), ("D_8015EC18", 12, False), ("D_8015EC40", 20, False),
             ("D_8015ECA0", 12, False), ("D_8015ECAC", 12, False),
             ("D_8015ECB8", 12, False), ("D_8015ECC4", 8, False),
             ("D_8015EC60", 16, False), ("D_8015EDC0", 8, False), ("D_8015EDB0", 16, False),
             ("D_8015EDC8", 16, False), ("D_8015EDD8", 16, False),
             ("D_8015EE0C", 20, False), ("D_8015EE20", 20, False)),
    "MOVIE": (("D_80146978", 8, False), ("D_80146C60", 28, False)),
}


def independent_leaves(target, objects, linked, *, output_dir=None, extra=()):
    """Relink compiled data leaves without claiming their full data unit."""
    from combined_link import BUILD, Object

    removed, leaves = set(), []
    for symbol, extent, writable in (*LEAVES.get(target, ()), *extra):
        owner, = [obj for obj in objects if symbol in obj.exports]
        if owner in linked:
            continue
        address = owner.exports[symbol]
        offset = address - owner.start
        elf = read_elf(owner.path)
        section, = [s for s in elf["sections"] if s["name"] == owner.section]
        if (section["type"] != 1 or section["flags"] != (3 if writable else 2)
                or not 0 <= offset <= owner.size - extent
                or any(address < other < address + extent for other in owner.exports.values())):
            raise ValueError(f"{target}: invalid data leaf extent for {symbol}")
        for reloc in elf["sections"]:
            if reloc["name"] not in (".rel" + owner.section, ".rela" + owner.section):
                continue
            layout = "<IIi" if reloc["type"] == 4 else "<II"
            for pos, *_ in struct.iter_unpack(layout, reloc["data"]):
                if offset - 3 <= pos < offset + extent:
                    raise ValueError(f"{target}: relocation overlaps data leaf {symbol}")
        payload = section["data"][offset:offset + extent]
        folder = output_dir or BUILD / "sdk"
        folder.mkdir(parents=True, exist_ok=True)
        output = folder / f"{target.lower()}_{symbol}.o"
        write_data_elf(output, payload, symbol)
        if not writable:
            linux_run(["mipsel-linux-gnu-objcopy", "--rename-section",
                       ".data=.rodata,alloc,load,readonly,data,contents",
                       output.relative_to(ROOT).as_posix()])
        leaves.append(Object(output, ".data" if writable else ".rodata", address, extent, [],
                             {symbol: address}, {}))
        removed.add(owner.start)
    return [obj for obj in objects if obj.start not in removed] + leaves if leaves else objects
