"""Reassemble menu and title read-only units without duplicating compiler tables."""
import hashlib
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf, write_data_elf
from overlay_literals import map_references
from title_card_start import _relocs


TABLES = {"TITLE": {
    "TitleRdata_00008": (0x80150BE8, 0x80150D70, 0x80150DB0, 0x80150E20),
    "TitleRdata_00538": (0x80150E88,),
}, "TITLE2": {
    "Title2Rdata_00008": (0x80150E88, 0x80150F00, 0x80151088, 0x801510C8, 0x80151260, 0x801512B0),
}, "MENU": {
    "MenuRdata_00008": (0x80146C38, 0x80146C58, 0x80146C88, 0x80146CC8, 0x80146D30, 0x80146DA8),
}, "MENU2": {
    "Menu2Rdata_00008": (0x80146C40, 0x80146C80, 0x80146CE8, 0x80146D60),
}}

# TITLE2 stores these pointers in the data object, not in a code object's switch.
VECTORS = {
    0x8015112C: (0x801510F0, 0x801510F8, 0x80151104, 0x80151110, 0x80151120),
    0x80151284: (0x8015C790, 0x801511CC, 0x8010F608),
    0x80151298: (0x8015C798, 0x801511CC, 0x8015C6BC),
}


def _literal(owner, raw, start, end, refs, output=None):
    from combined_link import BUILD, Object

    offset = start - owner.start
    size = end - start
    exports = {k: v for k, v in owner.exports.items() if start <= v < end}
    first = next((k for k, a in exports.items() if a == start), f"ovl_literal_{start:X}")
    exports[first] = start
    path = (output or BUILD / "sdk") / f"ovl_literal_{start:X}.o"
    write_data_elf(path, raw[offset:offset + size], first, relocations=refs)
    args = ["mipsel-linux-gnu-objcopy", "--rename-section", ".data=.rodata,alloc,load,readonly,data,contents"]
    for name, address in exports.items():
        if name != first:
            args.extend(["--add-symbol", f"{name}=.rodata:{address - start},global,object"])
    linux_run([*args, path.relative_to(ROOT).as_posix()])
    if _relocs(read_elf(path), ".rel.rodata") != [(p, 2, n) for p, n in refs]:
        raise ValueError("Changed overlay literal relocations")
    imports = {n: owner.exports[n] if n in owner.exports else owner.imports[n] for _, n in refs}
    return Object(path, ".rodata", start, size, [], exports, imports)


def prepare(bank, objects, *, regional_base=None, placements=None, output=None):
    """Compare the aggregate's named targets to the compiler's section-relative cases."""
    from combined_link import Table

    result = list(objects)
    fragments = []
    base = 0x80146950 if bank.startswith("MENU") else 0x80150950
    shift = 0 if regional_base is None else regional_base - base
    for key, starts in TABLES[bank].items():
        field = "object" if regional_base is None else "symbol"
        owner, = [o for o in objects if any(u.get(field) == key for u in o.units)]
        unit, = owner.units
        result.remove(owner)
        elf = read_elf(owner.path)
        raw, = [s["data"] for s in elf["sections"] if s["name"] == ".rodata"]
        labels = {pos: name for pos, kind, name in _relocs(elf, ".rel.rodata") if kind == 2}
        vectors = []
        cuts = []
        if bank.startswith("MENU"):
            pos = 0x80146AF8 + shift - owner.start
            vectors = [(p, k, n) for p, k, n in _relocs(elf, ".rel.rodata") if pos <= p < pos + 304]
            map_references(owner, raw[pos:pos + 304], [(p - pos, k, n) for p, k, n in vectors], shift=shift)
            cuts = [0x80146AF8 + shift, 0x80146C28 + shift]
        if bank == "TITLE2":
            cuts = [0x8015112C + shift]
            for address, targets in VECTORS.items():
                for i, target in enumerate(targets):
                    name = f"D_{target:08X}"
                    expected_target = target if regional_base is None else placements[name]
                    if owner.exports.get(name, owner.imports.get(name)) != expected_target:
                        raise ValueError("Incorrect TITLE2 vector target")
                    vectors.append((address + shift + 4 * i - owner.start, 2, name))
        expected = list(vectors)
        cursor = owner.start
        spans = []
        for start in starts:
            start += shift
            code, = [o for o in objects if o.table and o.table.start == start]
            table = code.table
            if not cursor <= start <= owner.start + owner.size - table.size:
                raise ValueError(f"Overlapping or displaced {bank} table")
            compiled = read_elf(code.path)
            payload, = [s["data"] for s in compiled["sections"] if s["name"] == ".rodata"]
            for pos, kind, name in _relocs(compiled, ".rel.rodata"):
                if not name:
                    target = code.start + struct.unpack_from("<I", payload, pos)[0]
                    name = f"{bank.lower()}_{target - base:05X}"
                    if regional_base is not None:
                        # The PAL declaration keeps US labels even when a case moved.
                        name = labels.get(start + pos - owner.start, "")
                        if not name.startswith(bank.lower() + "_"):
                            raise ValueError(f"Incorrect {bank} case label")
                    if owner.imports.get(name) != target:
                        raise ValueError(f"{bank} case label differs from compiler target")
                expected.append((start + pos - owner.start, kind, name))
            if cursor < start:
                spans.append((cursor, start))
            table.owner = unit
            cursor = start + table.size
        if (_relocs(elf, ".rel.rodata") != sorted(expected)
                or any(raw[pos:pos + 4] != bytes(4) for pos, _, _ in expected)):
            raise ValueError(f"Incorrect {bank} aggregate relocations")
        if cursor < owner.start + owner.size:
            spans.append((cursor, owner.start + owner.size))
        for lo, hi in spans:
            # Separate pointer vectors from the local objects they reference.
            boundaries = [lo, *(p for p in cuts if lo < p < hi), hi]
            for start, end in zip(boundaries, boundaries[1:]):
                refs = [(owner.start + p - start, n) for p, _, n in vectors if start <= owner.start + p < end]
                literal = _literal(owner, raw, start, end, refs, output)
                result.append(literal)
                payload = bytearray(raw[start - owner.start:end - owner.start])
                for pos, name in refs:
                    struct.pack_into("<I", payload, pos, literal.imports[name])
                digest = hashlib.sha256(payload).hexdigest()
                fragments.append(Table(start, end - start, unit, digest))
    return result, fragments
