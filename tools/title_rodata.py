"""Reassemble TITLE's two read-only units without duplicating compiler tables."""
import hashlib
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf, write_data_elf
from title_card_start import _relocs


TABLES = {
    "TitleRdata_00008": (0x80150BE8, 0x80150D70, 0x80150DB0, 0x80150E20),
    "TitleRdata_00538": (0x80150E88,),
}


def _literal(owner, raw, start, end):
    from combined_link import BUILD, Object

    offset = start - owner.start
    size = end - start
    exports = {k: v for k, v in owner.exports.items() if start <= v < end}
    first = next((k for k, a in exports.items() if a == start), f"title_literal_{start:X}")
    exports[first] = start
    path = BUILD / "sdk" / f"title_literal_{start:X}.o"
    write_data_elf(path, raw[offset:offset + size], first)
    args = ["mipsel-linux-gnu-objcopy", "--rename-section", ".data=.rodata,alloc,load,readonly,data,contents"]
    for name, address in exports.items():
        if name != first:
            args.extend(["--add-symbol", f"{name}=.rodata:{address - start},global,object"])
    linux_run([*args, path.relative_to(ROOT).as_posix()])
    return Object(path, ".rodata", start, size, [], exports, {})


def prepare(objects):
    """Compare the aggregate's named targets to the compiler's section-relative cases."""
    from combined_link import Table

    result = list(objects)
    fragments = []
    for key, starts in TABLES.items():
        owner, = [o for o in objects if any(u.get("object") == key for u in o.units)]
        unit, = owner.units
        result.remove(owner)
        elf = read_elf(owner.path)
        raw, = [s["data"] for s in elf["sections"] if s["name"] == ".rodata"]
        expected = []
        cursor = owner.start
        spans = []
        for start in starts:
            code, = [o for o in objects if o.table and o.table.start == start]
            table = code.table
            if not cursor <= start <= owner.start + owner.size - table.size:
                raise ValueError("Overlapping or displaced TITLE table")
            compiled = read_elf(code.path)
            payload, = [s["data"] for s in compiled["sections"] if s["name"] == ".rodata"]
            for pos, kind, name in _relocs(compiled, ".rel.rodata"):
                if not name:
                    target = code.start + struct.unpack_from("<I", payload, pos)[0]
                    name = f"title_{target - 0x80150950:05X}"
                    if owner.imports.get(name) != target:
                        raise ValueError("TITLE case label differs from compiler target")
                expected.append((start + pos - owner.start, kind, name))
            if cursor < start:
                spans.append((cursor, start))
            table.owner = unit
            cursor = start + table.size
        if (_relocs(elf, ".rel.rodata") != expected
                or any(raw[pos:pos + 4] != bytes(4) for pos, _, _ in expected)):
            raise ValueError("Incorrect TITLE aggregate relocations")
        if cursor < owner.start + owner.size:
            spans.append((cursor, owner.start + owner.size))
        for start, end in spans:
            result.append(_literal(owner, raw, start, end))
            digest = hashlib.sha256(raw[start - owner.start:end - owner.start]).hexdigest()
            fragments.append(Table(start, end - start, unit, digest))
    return result, fragments
