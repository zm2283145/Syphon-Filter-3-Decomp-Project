"""Tie the three MOVIE callback switches to the compiled read-only owner."""
import struct

from bootstrap_matching import ROOT
from elf32 import read_elf, write_text_elf
import match_overlay_sdk as sdk


# The C routines use named views of the retained member's actual .bss.
# Separate SDK C scratch ranges are bounded by their manifest records.
SCRATCH = {
    "cardDirectory": (0x8014C060, 480), "cardBadSectors": (0x8014C240, 80),
    "cardSelection": (0x8014C290, 16), "cardFrame": (0x8014C2A0, 128),
}
FIELDS = {"mcState": 48, "mcRetries": 0, "mcLastResult": 4, "mcAcceptCount": 8,
          "mcAcceptRetry": 12, "mcAcceptUnknown": 16, "mcAcceptEvent": 20,
          "mcNew": 24, "mcChannel": 64, "mcCallbackBackup": 136}
VIEWS = {"mcPrevStatus": "D_8014BED0", "mcStatus": "D_8014BED4", "mcInvalid": "D_801469F8",
         "mcBusy": "D_80146B74", "mcAlreadyOpen": "D_801469D0", "cardExists": "D_80146C80",
         "mcPath": "PrivateCardPath", "mcError": "PrivateCardError"}


def fields(runtime):
    base, size = runtime["movieCardEvents"]
    if size != 144 or any(not 0 <= pos <= size - 4 or pos % 4 for pos in FIELDS.values()):
        raise ValueError("Invalid MOVIE event fields")
    return {n: base + off for n, off in FIELDS.items()}


def _switches(owner, *, shift=0):
    elf = read_elf(owner.path)
    rel, = [s for s in elf["sections"] if s["name"] == ".rel.rodata"]
    edges = {}
    for off, info in struct.iter_unpack("<II", rel["data"]):
        name = elf["symbols"][info >> 8]["name"]
        if info & 255 != 2 or off in edges or name not in owner.imports:
            raise ValueError("Invalid MOVIE dispatch table relocation")
        edges[off] = name
    switches = {}
    for key, first, count, start, size in (
            ("MemCardAcceptCallback", 0x80146A00, 51, 0x801486DC, 680),
            ("ReadFileCallback", 0x80146B98, 23, 0x80148E84, 320),
            ("WriteFileCallback", 0x80146BF8, 23, 0x801490DC, 320)):
        targets = []
        for i in range(count):
            name = edges.pop(first + shift - owner.start + i * 4, None)
            address = owner.imports.get(name, -1)
            if not start + shift <= address < start + shift + size or address % 4:
                raise ValueError(f"Wrong MOVIE switch target for {key}")
            targets.append((name, address))
        switches[key] = targets
    if edges or len(owner.imports) != 20:
        raise ValueError("Unexpected MOVIE dispatch table coverage")
    return switches


def _accept(row, callback, switches, *, shift=0, source=None, output_dir=None):
    """Keep the whole SDK C callback, sharing its 51-word table with MovieRdata."""
    from combined_link import BUILD, Object

    name = "MemCardAcceptCallback"
    address = int(row["address"], 16)
    src = source or ROOT / "local/build/overlay_sdk_source" / row["source_path"].split("/")[-1][:-2] / "module.o"
    elf = read_elf(src)
    parts = {s["name"]: s["data"] for s in elf["sections"]}
    size, text, table = row["size"], parts[".text"], parts[".rodata"]
    if (elf["type"] != 1 or size != 680 or len(text) != size + 8 or any(text[size:])
            or callback["size"] != size or callback["target_sha256"] != row["target_sha256"]
            or callback["offset"] != address - shift - 0x80146950 or not callback["sdk"] or not callback["recovered"]
            or len(table) != 208 or any(table[204:])):
        raise ValueError("Unexpected MemCardAcceptCallback source layout")
    target = b"".join(struct.pack("<I", addr) for _, addr in switches)
    if (sdk.sha(target) != row["rdata_sha256"] or int(row["rdata_address"], 16) != 0x80146A00 + shift
            or [s["value"] for s in elf["symbols"] if s["name"] == name and s["type"] == 2] != [0]):
        raise ValueError("Unverified MemCardAcceptCallback table")

    def entries(section):
        for offset, info in struct.iter_unpack("<II", parts[section]):
            symbol = elf["symbols"][info >> 8]
            local = elf["sections"][symbol["section"]]["name"] if symbol["type"] == 3 else None
            yield offset, info & 255, local or symbol["name"]

    if list(entries(".rel.rodata")) != [(i * 4, 2, ".text") for i in range(51)]:
        raise ValueError("Missing MemCardAcceptCallback text relocation")
    for i, (_, addr) in enumerate(switches):
        if struct.unpack_from("<I", table, 4 * i)[0] + address != addr:
            raise ValueError("Compiled callback and MOVIE switch table disagree")

    imports, relocs, lookup = {}, [], []
    for off, kind, ref in entries(".rel.text"):
        if ref == ".text":
            if kind != 4 or (struct.unpack_from("<I", text, off)[0] & 0x03FFFFFF) * 4 >= size:
                raise ValueError("Unverified local MemCardAcceptCallback jump")
            ref = name
        elif ref == ".rodata":
            lookup.append((off, kind))
            ref = "D_80146A00"
            imports[ref] = 0x80146A00 + shift
        else:
            imports[ref] = int(row["linker_symbols"][ref], 16)
        relocs.append((off, kind, ref))
    if lookup != [(0x28, 5), (0x30, 6)]:
        raise ValueError("Missing MemCardAcceptCallback lookup")
    labels = [(n, v - address) for n, v in sorted(set(switches))]
    path = (output_dir or BUILD / "sdk") / "movie_card_accept.o"
    write_text_elf(path, text[:size], 0, function=name, labels=labels, relocatable=True, relocations=relocs)
    return Object(path, ".text", address, size, [dict(callback, address=address)],
                  {name: address, **dict(switches)}, imports)


def prepare(manifest, objects, units, *, shift=0, callback=None, output_dir=None):
    owner, = [o for o in objects if o.section == ".rodata" and o.start == 0x80146958 + shift and o.size == 824]
    switches = _switches(owner, shift=shift)
    found = set()
    for row in manifest["source_functions"]:
        for name, spec in row.get("data_bindings", {}).items():
            if name in SCRATCH:
                if spec["private"] != ".bss" or SCRATCH[name] != (int(spec["address"], 16), spec["size"]):
                    raise ValueError("Incorrect MOVIE SDK C storage")
                found.add(name)
    if found != SCRATCH.keys():
        raise ValueError("Missing MOVIE SDK C storage")
    name = "MemCardAcceptCallback"
    row, = [r for r in manifest["source_functions"] if r["name"] == name]
    if callback is not None:
        unit, = callback.units
        if (unit["function"] != name or callback.start != int(row["address"], 16)
                or callback.table.start != 0x80146A00 + shift or callback.table.size != 204):
            raise ValueError("Wrong regional accept callback")
        row = dict(row, target_sha256=unit["target_sha256"], rdata_address=hex(callback.table.start),
                   rdata_sha256=callback.table.fingerprint,
                   linker_symbols={n: hex(a) for n, a in callback.imports.items()})
        unit = dict(unit, offset=callback.start - shift - 0x80146950, sdk=True, recovered=True)
        return _accept(row, unit, switches.pop(name), shift=shift, source=callback.path,
                       output_dir=output_dir), switches
    unit, = [r for r in units if r["file"] == "BIN/MOVIE.OVL" and r.get("function") == name]
    return _accept(row, unit, switches.pop(name)), switches
