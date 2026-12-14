"""The SENATE2 copy matches SF2 on disc; its absolute addresses are not SF3 links."""

from hashlib import sha256
import json
from pathlib import Path
import struct

from elf32 import function_bytes, read_elf

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "config/inherited_scen.json"
# Canonical projection of the five SF2 2f5565d0 builds, including sources and bindings.
PIN = "f8495e1fe9dc238c14ff2daed4058469dcc23a1fd6e96bc2078587b2b3d9bfe1"
PLACEMENT = dict(fog_path="FOG/SENATE2.FOG", fog_lba=26041, dlf_record_sector=411,
                 dlf_chunk_offset=114756, offset_in_dlf=132044)


def rows(module):
    if module["id"] != "OBJ_SCEN":
        if "inherited_code" in module:
            raise ValueError("Only OBJ_SCEN has an inherited on-disc proof")
        return []
    proof = json.loads(MANIFEST.read_bytes())
    if sha256(json.dumps(proof, sort_keys=True).encode()).hexdigest() != PIN:
        raise ValueError("Inherited SF2 SCEN source or bindings changed")
    if (module.get("inherited_code") != "sf2_on_disc_runtime_unconfirmed"
            or set(module) != {"id", "inherited_code", "category_id", "name", "file", "input",
                               "file_size", "file_sha256", "code", "tail_nonzero", "placements"}
            or module["file"] != "BNR/OBJ_SCEN.BNR" or module["input"] != "local/bnr/OBJ_SCEN.BNR"
            or module["placements"] != [PLACEMENT] or module["file_size"] != 5160
            or module["file_sha256"] != proof["file_sha256"]
            or module["code"] != {"start": "0x0", "end": "0xBD8", "sha256": proof["code_sha256"]}):
        raise ValueError("Invalid inherited SCEN identity or runtime claim")
    cursor = 0
    for row in proof["functions"]:
        source = (ROOT / row["source_path"]).read_bytes().replace(b"\r\n", b"\n")
        if (sha256(source).hexdigest() != row["source_sha256"] or row["file_offset"] != cursor
                or row["incoming_sha256"] != proof["code_sha256"]):
            raise ValueError("Invalid inherited SCEN source or extent")
        cursor += row["size"]
    if cursor != 3032:
        raise ValueError("Incomplete inherited SCEN code")
    return proof["functions"]


def rebase(row, base):
    symbols = {}
    for name, value in row["linker_symbols"].items():
        address = int(value, 16)
        if name == "_gp" or name.startswith("OBJ_SCEN_"):
            relative = 0 if name == "_gp" else int(name.rsplit("_", 1)[1], 16)
            if address != 0x80180000 + relative or relative >= 5160:
                raise ValueError(f"Invalid SF2 module binding: {name}")
            address = base + relative
        elif value != "0x" + name.rsplit("_", 1)[1]:
            raise ValueError(f"Invalid SF2 external binding: {name}")
        symbols[name] = f"0x{address:08X}"
    result = dict(row, address=f"0x{base + row['file_offset']:08X}", linker_symbols=symbols)
    if "unowned_alignment_pad" in row:
        result["unowned_alignment_pad"] = {"bytes": row["unowned_alignment_pad"]["bytes"]}
    return result


def linked_body(row, output):
    """Check each relocatable instruction against the documented SF2 binding."""
    folder = output / Path(row["source_path"]).stem
    body = function_bytes(folder / "module.elf", row["name"])
    obj = read_elf(folder / "module.o")
    text, = [s["data"] for s in obj["sections"] if s["name"] == ".text"]
    rel, = [s["data"] for s in obj["sections"] if s["name"] == ".rel.text"]
    bindings = row["linker_symbols"]
    base = int(bindings["_gp"], 16)
    used, sites = set(), set()
    for off, info in struct.iter_unpack("<II", rel):
        symbol = obj["symbols"][info >> 8]["name"]
        kind = info & 255
        if off in sites or off % 4 or off + 4 > len(body) or symbol not in bindings:
            raise ValueError("Invalid inherited relocation site")
        sites.add(off)
        used.add(symbol)
        address = int(bindings[symbol], 16)
        raw, = struct.unpack_from("<I", text, off)
        if symbol.startswith("OBJ_SCEN_D_") and kind == 7:
            value = address - base + (raw & 0xffff)
            if not 3032 <= value < 5160:
                raise ValueError("SCEN module data reference out of bounds")
        elif symbol.startswith("OBJ_SCEN_") and kind == 10 and raw == 0x0411ffff:
            value = (address - int(row["address"], 16) - off - 4) // 4
        elif not symbol.startswith("OBJ_SCEN_") and kind == 4 and raw == 0x0c000000:
            value = (address >> 2) & 0x03ffffff
        elif not symbol.startswith("OBJ_SCEN_") and kind in (5, 6) and not raw & 0xffff:
            value = (address + 0x8000) >> 16 if kind == 5 else address
        else:
            raise ValueError(f"Unsupported inherited relocation: {symbol}, {kind}")
        mask = 0x03ffffff if kind == 4 else 0xffff
        if struct.unpack_from("<I", body, off)[0] != (raw & ~mask) | (value & mask):
            raise ValueError(f"Wrong inherited relocation: {symbol}")
    if used != set(bindings) - {"_gp"}:
        raise ValueError("Unused inherited binding")
    return body


def verify_code(module, code):
    if len(code) != 3032 or sha256(code).hexdigest() != module["code"]["sha256"]:
        raise ValueError("Incomplete inherited SCEN code or changed relocation")
    for row in rows(module):
        start = row["file_offset"]
        body = code[start:start + row["size"]]
        if sha256(body).hexdigest() != row["target_sha256"]:
            raise ValueError("Inherited SCEN symbol differs")
        for left, right in row.get("original_inline_asm_ranges", []):
            if code[int(left, 16):int(right, 16)] != struct.pack("<I", 13):
                raise ValueError("Inherited SCEN assertion differs")


def verify_payload(module, payload):
    if len(payload) != 5160 or sha256(payload).hexdigest() != module["file_sha256"]:
        raise ValueError("Inherited SCEN payload differs from SF2")
    verify_code(module, payload[:3032])
