"""US ParticleUpdateGlass: verify the complete symbol before projecting code."""
from hashlib import sha256

OWNER = "ParticleUpdateGlass"
START = 0x800784A4
SLOT = (0x800784F4, 0x80078554, sha256(bytes(96)).hexdigest())
DIGEST = "d007abbb1985b7a6698b277f73e774fd9ef38f27e07d5d6dc1bc7474fc95c35a"


def code_size(row):
    if row["name"] != OWNER:
        return row["size"]
    if (int(row["address"], 16) != START or row["size"] != 192
            or row["target_sha256"] != DIGEST or row.get("hand_written_assembly") is not True
            or row["source_path"] != "src/asm/particle_update_glass.s"):
        raise ValueError("Invalid US particle allocation")
    return 96


def code_view(allocation):
    if allocation[80:176] != bytes(96) or sha256(allocation).hexdigest() != DIGEST:
        raise ValueError("Particle allocation differs from US retail")
    return allocation[:80] + allocation[176:]


def verify_link(elf, allocation):
    # The slot is an object inside the function, not a second callable symbol.
    for name, kind, address, size in ((OWNER, 2, START, 192),
                                      ("ParticleTransformWorldToScreen", 1, SLOT[0], 96)):
        symbols = [s for s in elf["symbols"] if s["name"] == name]
        if len(symbols) != 1:
            raise ValueError(f"Expected one linked {name}")
        symbol = symbols[0]
        if ((symbol["type"], symbol["value"], symbol["size"]) != (kind, address, size)
                or not 0 < symbol["section"] < len(elf["sections"])):
            raise ValueError(f"Invalid particle symbol: {name}")
        section = elf["sections"][symbol["section"]]
        if (section["name"] != ".text" or section["address"] != START
                or section["data"] != allocation):
            raise ValueError("Invalid particle text placement")
    code_view(allocation)
