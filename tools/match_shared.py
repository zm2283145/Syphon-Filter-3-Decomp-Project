"""Compile the first shared SF3 routines as MIPS-I and verify exact retail bytes.

The tracked manifest contains only addresses, sizes, and hashes. Game inputs
and linked objects stay in ignored local paths. CI can rebuild without a disc.
"""

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

from bootstrap_matching import ROOT, bootstrap, linux_run
from elf32 import function_bytes, read_elf

MANIFEST = ROOT / "config/shared_functions.json"
BUILD = ROOT / "local/build/shared"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def load_manifest():
    manifest = json.loads(MANIFEST.read_text())
    if manifest["version"] != "SCUS_946.40_MAIN":
        raise ValueError("Unexpected matching version")
    names = [item["name"] for item in manifest["functions"]]
    if len(names) != len(set(names)) or not names:
        raise ValueError("Duplicate or empty function list")
    for item in manifest["functions"]:
        address = int(item["address"], 16)
        if address % 4 or item["size"] <= 0 or item["size"] % 4:
            raise ValueError(f"Invalid code slot: {item['name']}")
        if not (ROOT / item["source_path"]).is_file():
            raise ValueError(f"Missing source: {item['source_path']}")
    return manifest


def verify_original(path, manifest):
    data = path.read_bytes()
    if data[:8] != b"PS-X EXE" or sha(data) != manifest["target_executable_sha256"]:
        raise ValueError("Supply the configured USA retail executable")
    load = int.from_bytes(data[0x18:0x1c], "little")
    payload_size = int.from_bytes(data[0x1c:0x20], "little")
    for item in manifest["functions"]:
        address, size = int(item["address"], 16), item["size"]
        offset = 2048 + address - load
        if offset < 2048 or offset + size > 2048 + payload_size:
            raise ValueError(f"Code slot outside retail executable: {item['name']}")
        if sha(data[offset:offset + size]) != item["target_sha256"]:
            raise ValueError(f"Retail fingerprint mismatch: {item['name']}")


def run_checked(args, **kwargs):
    subprocess.run(args, cwd=ROOT, check=True, **kwargs)


def linker_script(address, function_names, symbols):
    if not isinstance(symbols, dict):
        raise ValueError("Linker symbols must map names to PS1 addresses")
    assignments = []
    for symbol, value in symbols.items():
        if (not isinstance(symbol, str)
                or not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", symbol)
                or symbol in function_names):
            raise ValueError(f"Invalid external linker symbol: {symbol}")
        if (not isinstance(value, str)
                or not re.fullmatch(r"0x[0-9a-fA-F]{8}", value)
                or not 0x80010000 <= int(value, 16) < 0x80200000
                or int(value, 16) % 4):
            raise ValueError(f"Invalid external PS1 address: {symbol}")
        assignments.append(f"{symbol} = {value};\n")
    return ("".join(assignments)
            + f"SECTIONS {{ .text 0x{address:08X} : SUBALIGN(4) {{ *(.text) }} "
            "/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) "
            "*(.comment) *(.gnu.attributes) } }\n")


def compile_worker(manifest):
    grouped = defaultdict(list)
    for item in manifest["functions"]:
        grouped[item["source_path"]].append(item)
    BUILD.mkdir(parents=True, exist_ok=True)
    results = []
    for source_path, items in grouped.items():
        items.sort(key=lambda item: int(item["address"], 16))
        base = int(items[0]["address"], 16)
        cursor = base
        for item in items:
            if int(item["address"], 16) != cursor:
                raise ValueError(f"Noncontiguous functions in {source_path}")
            cursor += item["size"]
        stem = Path(source_path).stem
        compiler = items[0].get("compiler", manifest["compiler"])
        assembler_flags = items[0].get("assembler_flags", [])
        linker_symbols = items[0].get("linker_symbols", {})
        if any(item.get("compiler", manifest["compiler"]) != compiler
               or item.get("assembler_flags", []) != assembler_flags
               or item.get("linker_symbols", {}) != linker_symbols for item in items):
            raise ValueError(f"Mixed compiler/linker settings in {source_path}")
        script_content = linker_script(base, {item["name"] for item in items},
                                       linker_symbols)
        folder = BUILD / stem
        folder.mkdir(parents=True, exist_ok=True)
        pp, asm, obj, elf, script = [folder / f"module.{suffix}"
                                     for suffix in ("i", "s", "o", "elf", "ld")]
        run_checked(["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc",
                     "-Itools/ps1_compat", "-Iinclude", source_path,
                     "-o", pp.relative_to(ROOT).as_posix()])
        run_checked([f"local/toolchain/{compiler}/cc1",
                     *manifest["compiler_flags"], pp.relative_to(ROOT).as_posix(),
                     "-o", asm.relative_to(ROOT).as_posix()])
        with asm.open("rb") as input_file:
            run_checked(["python3", "tools/maspsx_adapter.py",
                         f"--aspsx-version={manifest['assembler_version']}",
                         "--run-assembler", *assembler_flags,
                         "-o", obj.relative_to(ROOT).as_posix()],
                        stdin=input_file)
        script.write_text(script_content, encoding="ascii")
        run_checked(["mipsel-linux-gnu-ld", "-T", script.relative_to(ROOT).as_posix(),
                     "-e", items[0]["name"], "-o", elf.relative_to(ROOT).as_posix(),
                     obj.relative_to(ROOT).as_posix()])
        linked = read_elf(elf)
        code_sections = [section for section in linked["sections"]
                         if section["name"] == ".text"]
        if (len(code_sections) != 1 or len(code_sections[0]["data"]) < cursor - base
                or any(code_sections[0]["data"][cursor - base:])):
            raise ValueError(f"Unexpected code extent: {source_path}")
        if any(s["size"] and s["flags"] & 2 and s["name"] != ".text"
               for s in linked["sections"]):
            raise ValueError(f"Unexpected allocated data in {source_path}")
        actual_names = {s["name"] for s in linked["symbols"] if s["type"] == 2}
        if actual_names != {item["name"] for item in items}:
            raise ValueError(f"Unexpected function symbols in {source_path}")
        for item in items:
            name = item["name"]
            symbols = [s for s in linked["symbols"] if s["name"] == name and s["type"] == 2]
            code = function_bytes(elf, name)
            exact = (len(symbols) == 1 and symbols[0]["value"] == int(item["address"], 16)
                     and len(code) == item["size"] and sha(code) == item["target_sha256"])
            result = dict(name=name, address=item["address"], bytes=len(code),
                          compiled_sha256=sha(code), exact=exact)
            results.append(result)
            print(f"{name}: {len(code)} bytes, {'EXACT' if exact else 'NONMATCHING'}", flush=True)
    report = dict(version=manifest["version"], matched_bytes=sum(r["bytes"] for r in results if r["exact"]),
                  functions=results)
    (BUILD / "build.json").write_text(json.dumps(report, indent=2) + "\n")
    if not all(r["exact"] for r in results):
        raise ValueError("One or more SF3 functions did not match retail code")
    print(f"Verified {len(results)} functions, {report['matched_bytes']} exact bytes.", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true", help="Rebuild against committed SF3 fingerprints")
    parser.add_argument("--target-exe", type=Path, help="Also verify fingerprints against a local retail EXE")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = load_manifest()
    if args.worker:
        compile_worker(manifest)
        return
    if args.target_exe:
        verify_original(args.target_exe, manifest)
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_shared.py", "--worker"])
    else:
        compile_worker(manifest)
    print("SF3 shared-code build verified against committed retail fingerprints.")


if __name__ == "__main__":
    main()
