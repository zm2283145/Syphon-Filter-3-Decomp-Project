"""Credit Sony PsyQ library routines inside main .text from the original library objects.

config/sdk_functions.json lists each routine (library, module, symbol, retail address,
size, retail SHA-256). Locally, with the PsyQ Runtime Library 4.4 LIB files supplied
outside the repository (SF_PSYQ_LIB, default ../../sdk/4.4/lib), every routine's
.text is read from its LIB object with tools/psyq_lib.py and placed at its address:
non-relocated bytes must equal retail, relocated words must keep their instruction
bits, and calls to other listed routines must reach their retail addresses. Linked
bytes come from the retail image only at relocation fields. SDK-scoped C reconstructions use the shared compiler and linker. CI (--verify)
validates the manifest and rebuilds these sources against their pinned hashes. Nothing from the SDK is committed.
"""

import argparse
import hashlib
import json
import os
import re
from pathlib import Path
import struct

from bootstrap_matching import ROOT, bootstrap, linux_run
from data_progress import SDK_DATA_ALIGNMENT
from elf32 import function_bytes, write_text_elf
from match_shared import compile_worker
import psyq_lib
from main_sdk_private import link_private_modules, validate_private_modules

MANIFEST = ROOT / "config/sdk_functions.json"
BUILD = ROOT / "local/build/sdk_functions"
LOAD = 0x80010000
KEEP = {0x4A: 0xFC000000, 0x52: 0xFFFF0000, 0x54: 0xFFFF0000, 0x64: 0xFFFF0000, 0x10: 0}


def load_manifest():
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    config = json.loads((ROOT / "config/bytematch.json").read_text(encoding="utf-8"))
    if (manifest["version"] != config["version"]
            or manifest["target_executable_sha256"] != config["target_executable_sha256"]):
        raise ValueError("SDK manifest does not target the configured retail executable")
    from audit_main_library import GAME_LIBRARIES

    sdk_map = json.loads((ROOT / "config/sdk_ranges.json").read_text(encoding="utf-8"))
    ranges = [(int(row["start"], 16), int(row["end"], 16)) for row in sdk_map["runs"]]
    mapped = {(v["name"], int(v["address"], 16)): v["library"] for v in sdk_map["functions"]}
    credited = {row["address"] for row in json.loads(
        (ROOT / "config/shared_functions.json").read_text(encoding="utf-8"))["functions"]}
    source_paths = {}
    names, cursor = set(), 0
    for row in manifest["functions"]:
        address, size = int(row["address"], 16), row["size"]
        pad = row.get("unowned_alignment_pad", {}).get("bytes", 0)
        if (type(pad) is not int or pad not in (0, 4, 8, 12)
                or row["name"] in names or address < cursor or size <= 0 or (address | size) & 3
                or not any(low <= address and address + size <= high for low, high in ranges)
                or len(row["target_sha256"]) != 64 or row["address"] in credited):
            raise ValueError(f"Invalid SDK routine entry: {row['name']}")
        if "source_path" in row:
            source = row["source_path"]
            library = mapped.get((row["name"], address))
            if (not re.fullmatch(r"src/sdk/[A-Za-z0-9_]+\.c", source)
                    or not (ROOT / source).is_file() or source_paths.get(source.lower(), source) != source
                    or "object_text_offset" in row or "module" in row
                    or row["symbol"] != row["name"]
                    or not library or library in GAME_LIBRARIES or row["library"] != library + ".LIB"
                    or not row.get("source_provenance")):
                raise ValueError(f"Invalid SDK C source or ownership: {row['name']}")
            source_paths[source.lower()] = source
        names.add(row["name"])
        cursor = address + size
    validate_private_modules(manifest)
    return manifest

def verify_data_alignment(module, image):
    """Relocate just the original member's data. Text origins apply only to switch labels."""
    _, base, size, spans = SDK_DATA_ALIGNMENT[module.name]
    section_name = ".data" if module.name == "RATAN" else ".rdata"
    section, = (s for s in module.obj.sections.values() if s.name == section_name)
    text, = (s for s in module.obj.sections.values() if s.name == ".text")
    data = bytearray(section.data)
    symbols = list(module.obj.xdefs.values()) + module.obj.locals
    for start, end in spans:
        if (len(data) != size or any(data[start:end])
                or any(sid == section.id and off is not None and start <= off < end
                       for _, sid, off in symbols)):
            raise ValueError(f"Invalid SDK alignment in {module.name}")
    switches = {
        "GS_123": (0x800F2980, range(0, 140, 4)),
        "SPRINTF": (0x800F3170, range(40, 220, 4)),
        "PADENTRY": (0x800F85AC, range(0, 20, 4)),
        "BIOS": (0x80105BF8, range(432, 452, 4)),
        "S_SVA": (0x801089C0, [*range(0, 28, 4), *range(32, 60, 4)]),
    }
    origin, offsets = switches.get(module.name, (0, ()))
    verify_sdk_switch(module, image, section, text, base, origin, offsets)


def verify_sdk_switch(module, image, section, text, base, origin, offsets):
    data = bytearray(section.data)
    size = len(data)
    if [i for i, _, _ in section.patches] != list(offsets):
        raise ValueError(f"Unexpected SDK data relocations in {module.name}")
    for i, kind, expr in section.patches:
        label, = struct.unpack_from("<I", data, i)
        if kind != 16 or expr != (("op", 44), ("const", label), ("secbase", text.id)):
            raise ValueError(f"Unexpected SDK switch target in {module.name}")
        struct.pack_into("<I", data, i, origin + label)
    offset = 0x800 + base - LOAD
    if image[offset:offset + size] != data or image.count(data) != 1:
        raise ValueError(f"SDK data placement differs for {module.name}")


def library_routines(lib_dir, image=None):
    table = {}
    pending = set(SDK_DATA_ALIGNMENT) if image is not None else set()
    for path in sorted(Path(lib_dir).glob("*.[Ll][Ii][Bb]")):
        for module in psyq_lib.parse_lib(path.read_bytes()):
            if module.name in pending and path.stem.upper() == SDK_DATA_ALIGNMENT[module.name][0]:
                verify_data_alignment(module, image)
                pending.remove(module.name)
            for sid, section in module.obj.sections.items():
                if section.name != ".text":
                    continue
                symbols = [(off, name) for name, sec, off in
                           list(module.obj.xdefs.values()) + module.obj.locals
                           if sec == sid and off is not None and off < len(section.data)]
                starts = sorted({off for off, _ in symbols} | {0})
                for off, name in symbols:
                    end = next((s for s in starts if s > off), len(section.data))
                    table[(path.name, module.name, name)] = (
                        bytes(section.data[off:end]),
                        [(o - off, t, e) for o, t, e in section.patches if off <= o < end],
                        module.obj.xrefs, module.obj.xdefs)
    if pending:
        raise ValueError(f"Missing SDK data alignment members: {sorted(pending)}")
    return table


def link(row, routine, image, addresses):
    data, patches, xrefs, xdefs = routine
    address, size = int(row["address"], 16), row["size"]
    retail = image[0x800 + address - LOAD:0x800 + address - LOAD + size]
    pad = row.get("unowned_alignment_pad", {}).get("bytes", 0)
    if len(data) != size + pad:
        raise ValueError("library routine size differs")
    if pad:
        end = 0x800 + address - LOAD + size
        if (size < 8 or struct.unpack_from("<I", data, size - 8)[0] != 0x03E00008
                or data[size:] != bytes(pad) or image[end:end + pad] != bytes(pad)
                or any(offset < 0 or offset + 4 > size for offset, _, _ in patches)):
            raise ValueError("SDK alignment must follow the return and contain only unrelocated zero fill")
        data = data[:size]
    out, patched = bytearray(data), set()
    for offset, kind, expr in patches:
        keep = KEEP.get(kind)
        if keep is None:
            raise ValueError(f"unsupported relocation type {kind:#x}")
        lib_word = struct.unpack_from("<I", data, offset)[0]
        ret_word = struct.unpack_from("<I", retail, offset)[0]
        if (lib_word ^ ret_word) & keep:
            raise ValueError(f"instruction bits differ at +{offset:#x}")
        if kind == 0x4A and expr[0] == "sym":
            name = xrefs.get(expr[1]) or (xdefs.get(expr[1]) or (None,))[0]
            if name in addresses and (((ret_word & 0x3FFFFFF) << 2) | 0x80000000) != addresses[name]:
                raise ValueError(f"call to {name} does not reach its retail address")
        out[offset:offset + 4] = retail[offset:offset + 4]
        patched.update(range(offset, offset + 4))
    if any(out[i] != retail[i] for i in range(size) if i not in patched):
        raise ValueError("non-relocated bytes differ from retail")
    return bytes(out)


def compile_sources(manifest, build_dir=None):
    settings = json.loads((ROOT / "config/shared_functions.json").read_text(encoding="utf-8"))
    settings["functions"] = [r for r in manifest["functions"] if "source_path" in r]
    compile_worker(settings, BUILD / "source" if build_dir is None else build_dir)


def rebuild_sources(manifest, build_dir=None, worker_script="tools/match_sdk.py"):
    if build_dir is None:
        build_dir = BUILD / "source"
    rows = [r for r in manifest["functions"] if "source_path" in r]
    if not rows:
        return {}
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", worker_script, "--source-worker"])
    else:
        compile_sources(manifest, build_dir)
    return {r["name"]: function_bytes(build_dir / Path(r["source_path"]).stem / "module.elf",
                                      r["name"]) for r in rows}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true", help="validate ownership and rebuild SDK C without a retail disc or private SDK")
    parser.add_argument("--source-worker", action="store_true", help=argparse.SUPPRESS)
    parser.add_argument("--exe", type=Path,
                        default=ROOT / "../../analysis/retail/extracted/SCUS_946.40")
    args = parser.parse_args()
    manifest = load_manifest()
    if args.source_worker:
        compile_sources(manifest)
        return
    if args.verify:
        sources = rebuild_sources(manifest)
        print(json.dumps({"sdk_routines": len(manifest["functions"]),
                          "bytes": sum(row["size"] for row in manifest["functions"]),
                          "rebuilt_sdk_c_bytes": sum(map(len, sources.values())),
                          "verification_mode": "sdk_manifest_and_source"}))
        return
    linked = link_all(ROOT / args.exe)
    print(json.dumps({"sdk_routines": len(linked), "bytes": sum(map(len, linked.values())),
                      "verification_mode": "library_objects_and_source"}))


def link_all(exe):
    """Link every listed routine from the local LIB files; return {name: bytes}."""
    manifest = load_manifest()
    lib_dir = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    image = Path(exe).read_bytes()
    table = library_routines(lib_dir, image)
    addresses = {row["symbol"]: int(row["address"], 16) for row in manifest["functions"]}
    data_rows = json.loads((ROOT / "config/data_objects.json").read_text(encoding="utf-8"))["objects"]
    private = link_private_modules(manifest, lib_dir, image, data_rows, LOAD)
    sources = rebuild_sources(manifest)
    failures, result = [], {}
    for row in manifest["functions"]:
        try:
            if "source_path" in row:
                linked = sources[row["name"]]
                offset = 0x800 + int(row["address"], 16) - LOAD
                if image[offset:offset + row["size"]] != linked:
                    raise ValueError("rebuilt SDK C differs from retail")
            elif "object_text_offset" in row:
                linked = private[row["name"]]
            else:
                linked = link(row, table[(row["library"], row["module"], row["symbol"])], image, addresses)
            if hashlib.sha256(linked).hexdigest() != row["target_sha256"]:
                raise ValueError("linked bytes differ from retail")
        except (KeyError, ValueError) as error:
            failures.append(f"{row['name']}: {error!r}")
            continue
        directory = BUILD / row["name"]
        directory.mkdir(parents=True, exist_ok=True)
        address = int(row["address"], 16)
        write_text_elf(directory / "target.elf", linked, address, row["name"])
        write_text_elf(directory / "base.elf", linked, address, row["name"])
        result[row["name"]] = linked
    if failures:
        raise SystemExit("\n".join(failures))
    return result


if __name__ == "__main__":
    main()
