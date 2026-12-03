"""Compile reconstructed MAIN data objects and verify exact retail bytes.

config/data_objects.json lists data objects (address, size, hash) with the
C or assembly source that reproduces them. Each source file is compiled with
the project compiler, linked at its first object's address with all of its
.rdata/.data/.sdata in one output section, and every listed object must equal
retail. Game bytes stay in ignored local paths.
"""

import argparse
import hashlib
import json
import os
import subprocess
from collections import defaultdict
from pathlib import Path

from bootstrap_matching import ROOT, bootstrap, linux_run
from data_progress import data_objects, verify_main_data
from elf32 import read_elf
from match_shared import MANIFEST as CODE_MANIFEST

BUILD = ROOT / "local/build/data"
DATA_SECTIONS = (".rdata", ".rodata", ".data", ".sdata")


def sha(data):
    return hashlib.sha256(data).hexdigest()


def run_checked(args, **kwargs):
    subprocess.run(args, cwd=ROOT, check=True, **kwargs)


def data_linker_script(address, symbols):
    lines = [f"{name} = {value};\n" for name, value in symbols.items()]
    # One output section per input kind at the object address. SUBALIGN(1) keeps an
    # empty, 16-byte aligned input section from inserting fill; ld drops empty outputs.
    return ("".join(lines) + "SECTIONS { "
            + " ".join(f"{name} 0x{address:08X} : SUBALIGN(1) {{ *({name}) }}" for name in DATA_SECTIONS)
            + " /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment)"
            " *(.gnu.attributes) } }\n")


def compile_worker(manifest):
    code = json.loads(CODE_MANIFEST.read_text())
    grouped = defaultdict(list)
    for item in manifest["objects"]:
        grouped[item["source_path"]].append(item)
    BUILD.mkdir(parents=True, exist_ok=True)
    results = []
    for source_path, items in grouped.items():
        items.sort(key=lambda item: int(item["address"], 16))
        base = int(items[0]["address"], 16)
        cursor = base
        for item in items:
            if int(item["address"], 16) != cursor:
                raise ValueError(f"Noncontiguous data objects in {source_path}")
            cursor += item["size"]
        symbols = items[0].get("linker_symbols", {})
        if any(item.get("linker_symbols", {}) != symbols for item in items):
            raise ValueError(f"Mixed linker symbols in {source_path}")
        folder = BUILD / Path(source_path).stem
        folder.mkdir(parents=True, exist_ok=True)
        pp, asm, obj, elf, script = [folder / f"module.{suffix}"
                                     for suffix in ("i", "s", "o", "elf", "ld")]
        if source_path.endswith(".c"):
            run_checked(["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc",
                         "-Itools/ps1_compat", "-Iinclude", source_path,
                         "-o", pp.relative_to(ROOT).as_posix()])
            run_checked([f"local/toolchain/{code['compiler']}/cc1", *code["compiler_flags"],
                         pp.relative_to(ROOT).as_posix(), "-o", asm.relative_to(ROOT).as_posix()])
        else:
            asm.write_bytes((ROOT / source_path).read_bytes())
        with asm.open("rb") as stream:
            run_checked(["python3", "tools/maspsx_adapter.py",
                         f"--aspsx-version={code['assembler_version']}", "--run-assembler",
                         "-o", obj.relative_to(ROOT).as_posix()], stdin=stream)
        script.write_text(data_linker_script(base, symbols), encoding="ascii")
        run_checked(["mipsel-linux-gnu-ld", "-T", script.relative_to(ROOT).as_posix(),
                     "-o", elf.relative_to(ROOT).as_posix(), obj.relative_to(ROOT).as_posix()])
        linked = read_elf(elf)
        allocated = [s for s in linked["sections"] if s["flags"] & 2 and s["size"]]
        if len(allocated) != 1 or allocated[0]["name"] not in DATA_SECTIONS:
            raise ValueError(f"Unexpected allocated sections in {source_path}")
        section = allocated[0]
        # GNU as rounds each section up to its 16-byte alignment; that zero tail is
        # an artifact of assembling one file alone and is not part of any object.
        extent = cursor - base
        if (section["address"] != base or not extent <= section["size"] < extent + 16
                or any(section["data"][extent:])
                or section["size"] % 16 and section["size"] != extent):
            raise ValueError(f"Data extent differs from manifest in {source_path}: "
                             f"0x{section['size']:X} != 0x{cursor - base:X}")
        for item in items:
            address = int(item["address"], 16)
            found = [s for s in linked["symbols"] if s["name"] == item["name"]]
            payload = section["data"][address - base:address - base + item["size"]]
            exact = (len(found) == 1 and found[0]["value"] == address
                     and found[0]["size"] <= item["size"]
                     and sha(payload) == item["target_sha256"])
            results.append(dict(name=item["name"], address=item["address"],
                                bytes=len(payload), compiled_sha256=sha(payload),
                                source_path=source_path, exact=exact))
            print(f"{item['name']}: {len(payload)} bytes, {'EXACT' if exact else 'NONMATCHING'}",
                  flush=True)
    report = dict(version=manifest["version"],
                  matched_bytes=sum(r["bytes"] for r in results if r["exact"]),
                  objects=results)
    (BUILD / "build.json").write_text(json.dumps(report, indent=2) + "\n")
    if not all(r["exact"] for r in results):
        raise ValueError("One or more data objects did not match retail data")
    print(f"Verified {len(results)} data objects, {report['matched_bytes']} exact bytes.",
          flush=True)


def object_bytes(name):
    """Bytes of a verified compiled data object from the local build."""
    manifest = data_objects()
    item = next(row for row in manifest["objects"] if row["name"] == name)
    linked = read_elf(BUILD / Path(item["source_path"]).stem / "module.elf")
    section = next(s for s in linked["sections"]
                   if s["name"] in DATA_SECTIONS and s["flags"] & 2 and s["size"])
    offset = int(item["address"], 16) - section["address"]
    return section["data"][offset:offset + item["size"]]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true",
                        help="Rebuild against committed retail fingerprints")
    parser.add_argument("--target-exe", type=Path,
                        help="Also check the fingerprints against a local retail EXE")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = data_objects()
    if args.worker:
        compile_worker(manifest)
        return
    if args.target_exe:
        verify_main_data(args.target_exe.read_bytes())
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_data.py", "--worker"])
    else:
        compile_worker(manifest)
    print("SF3 data build verified against committed retail fingerprints.")


if __name__ == "__main__":
    main()
