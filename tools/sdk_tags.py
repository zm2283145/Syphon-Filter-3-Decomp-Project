"""Verify the non-relocated PsyQ 4.5 signatures separately from SDK code."""
from hashlib import sha256
import os
from pathlib import Path


# FoxdieTeam/psyq_sdk c2ef6aec5823c6ca3a2ceef4ee370495e92fa4d2, psyq_4.5/lib.
TAGS = {
    "puts": (0x80103CAC, "LIBC.LIB", "A63",
             "456a7aa16e6f686ac4efb39531522cc9f99e323bc5ba9ff2e6f5a4d903c2eba2",
             "78158a20c3c5d9d0c59d63f044fe043c552b974d1cd9f7f4d86d2039e14feca0"),
    "_96_remove": (0x80103FAC, "LIBAPI.LIB", "C114",
                   "efc557a4cc234fe07f01798f61a2511f556614a1ea56039b4fa225b46c8df33d",
                   "ba6895de8d2cd7bb4a55485aa1d7f7a75af84046597371e928d5864f23051421"),
    "InitGeom": (0x80109798, "LIBGTE.LIB", "MSC00",
                 "2bfe86a7170d832c75403406b394ac0a75fd0ecf19e0e0d70b1e0b2e68ae1300",
                 "66afad3cf899e5fa76eb7c37530762b33788e8759d7baab1e5e3540e627c490c"),
}


def units(ranges, functions):
    rows = [r for r in ranges if "sdk_tag" in r]
    if len(rows) != len(TAGS) or {r["sdk_tag"] for r in rows} != set(TAGS):
        raise ValueError("Missing or duplicate SDK signature")
    result = []
    for row in rows:
        symbol = row["sdk_tag"]
        address, library, module, _, digest = TAGS[symbol]
        exports = [r for r in functions if int(r["address"], 16) == address + 8]
        if (len(exports) != 1 or (exports[0]["library"], exports[0].get("module"),
                                 exports[0]["symbol"]) != (library, module, symbol)
                or (int(row["start"], 16), int(row["end"], 16), row["size"], row["sha256"])
                != (address, address + 8, 8, digest) or "data_symbol" in row):
            raise ValueError(f"Invalid SDK signature placement: {symbol}")
        result.append(dict(name=f"main_data/sdk/{module}", symbol=f"tag_{module}",
                           sdk_tag=symbol, address=address, size=8, kind="data",
                           target_sha256=digest, recovered=True, source_path="tools/sdk_tags.py",
                           categories=["main_data", "main_data_sdk"]))
    return result


def library_dir():
    return Path(os.environ.get("SF_PSYQ45_LIB", "local/inputs/psyq45/LIB"))


def verify(image, functions, *, tags=TAGS, routines=None):
    import match_sdk
    import psyq_lib

    root = library_dir()
    addresses = {r["symbol"]: int(r["address"], 16) for r in functions}
    result = {}
    for symbol, (address, library, module, archive_hash, digest) in tags.items():
        raw = (root / library).read_bytes()
        if sha256(raw).hexdigest() != archive_hash:
            raise ValueError(f"Wrong PsyQ 4.5 archive: {library}")
        obj, = [m.obj for m in psyq_lib.parse_lib(raw) if m.name == module]
        (name, sid, offset), = obj.xdefs.values()
        section = obj.sections[sid]
        row, = [r for r in functions if int(r["address"], 16) == address + 8]
        tag = bytes(section.data[:8])
        if ((name, offset, section.name) != (symbol, 8, ".text")
                or (row["library"], row["module"], row["symbol"]) != (library, module, symbol)
                or len(section.data) != row["size"] + 8 or sha256(tag).hexdigest() != digest
                or any(o < 8 for o, _, _ in section.patches)):
            raise ValueError(f"Unexpected PsyQ signature or export: {module}")
        routine = (bytes(section.data[8:]), [(o - 8, k, e) for o, k, e in section.patches],
                   obj.xrefs, obj.xdefs)
        if routines is not None and routine != routines[library, module, symbol]:
            raise ValueError(f"Changed SDK body or relocation inventory: {module}")
        body = match_sdk.link(row, routine, image, addresses)
        start = address - match_sdk.LOAD + 2048
        if (sha256(body).hexdigest() != row["target_sha256"]
                or tag + body != image[start:start + len(section.data)]):
            raise ValueError(f"PsyQ 4.5 module differs from retail: {module}")
        result[symbol] = tag
    return result
