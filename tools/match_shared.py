"""Compile the first shared SF3 routines as MIPS-I and verify exact retail bytes.

The tracked manifest contains only addresses, sizes, and hashes. Game inputs
and linked objects stay in ignored local paths. CI can rebuild without a disc.
"""

import argparse
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

import source_units

from bootstrap_matching import ROOT, bootstrap, linux_run
from elf32 import function_bytes, read_elf
from data_progress import SWITCH_WORDS
import particle_storage

MANIFEST = ROOT / "config/shared_functions.json"
# Hand-written assembly sources (src/asm/*.s): GNU as for the R3000, as in SF1.
ASM_FLAGS = ["-march=r3000", "-mabi=32", "-EL", "-no-pad-sections"]
BUILD = ROOT / "local/build/shared"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def load_manifest():
    manifest = json.loads(MANIFEST.read_text())
    if manifest["version"] != "SCUS_946.40_MAIN":
        raise ValueError("Unexpected matching version")
    # A prototype-map name may appear at two addresses; (name, address) is the key.
    pairs = [(item["name"], int(item["address"], 16)) for item in manifest["functions"]]
    if len(pairs) != len(set(pairs)) or not pairs:
        raise ValueError("Duplicate or empty function list")
    stems = [stem.lower() for _, stem in {source_units.key(item) for item in manifest["functions"]}]
    if len(stems) != len(set(stems)):
        raise ValueError("Source file names must differ by more than letter case")
    for item in manifest["functions"]:
        address = int(item["address"], 16)
        if address % 4 or item["size"] <= 0 or item["size"] % 4:
            raise ValueError(f"Invalid code slot: {item['name']}")
        if not (ROOT / item["source_path"]).is_file():
            raise ValueError(f"Missing source: {item['source_path']}")
        if item["source_path"].endswith(".s"):
            validate_asm_item(item)
    return manifest


def validate_asm_item(item):
    """A hand-written assembly routine: one file under src/asm/, no compiler settings,
    the routine defined globally, and the evidence that the original was assembly."""
    path = item["source_path"]
    if not re.fullmatch(r"src/asm/[a-z0-9_]+\.s", path):
        raise ValueError(f"Assembly sources live directly under src/asm/: {path}")
    if any(key in item for key in ("compiler", "compiler_extra_flags", "assembler_flags")):
        raise ValueError(f"Assembly routines take no compiler settings: {item['name']}")
    if item.get("hand_written_assembly") is not True or len(
            str(item.get("hand_written_evidence", "")).strip()) < 40:
        raise ValueError(f"Missing hand-written assembly evidence: {item['name']}")
    text = (ROOT / path).read_text(encoding="utf-8")
    if not re.search(r"^\s*\.globl\s+" + re.escape(item["name"]) + r"\s*$", text, re.M):
        raise ValueError(f"Assembly source does not define {item['name']}")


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
        if rdata_address(item) is not None:
            # The table length is not stored; accept the first word-multiple prefix
            # (up to 4 KiB) of the retail .rdata whose hash equals the fingerprint.
            table = 2048 + rdata_address(item) - load
            if not any(sha(data[table:table + n]) == item["rdata_sha256"]
                       for n in range(4, 4097, 4)):
                raise ValueError(f"Retail .rdata fingerprint mismatch: {item['name']}")


def run_checked(args, **kwargs):
    subprocess.run(args, cwd=ROOT, check=True, **kwargs)


def validate_external_alignment(symbol, address, assembly):
    if address % 4 == 0:
        return
    if symbol == "_gp":
        raise ValueError(f"Invalid external PS1 address: {symbol}")
    lines = [line.split("#", 1)[0].strip() for line in assembly.splitlines()]
    declaration = re.compile(
        rf"\.extern\s+{re.escape(symbol)}\s*(?:,\s*(0[xX][0-9a-fA-F]+|[0-9]+))?\s*")
    sizes = [match[1] for line in lines if (match := declaration.fullmatch(line))]
    def declared(size):
        return int(size, 16 if size.lower().startswith("0x") else 10)
    # One-byte objects, or two-byte objects on a halfword boundary, relax the
    # legacy word alignment. Every direct access is still checked below.
    if not sizes or any(size is None or declared(size) not in (1, 2)
                        or address % declared(size) for size in sizes):
        raise ValueError(f"Invalid external PS1 address: {symbol}")
    # Only compiler-declared one-byte objects relax the legacy word alignment.
    # Check direct accesses too: a cast must not allow an unaligned wider load.
    widths = dict(lb=1, lbu=1, sb=1, lwl=1, lwr=1, swl=1, swr=1, la=1,
                  lh=2, lhu=2, sh=2, lw=4, sw=4,
                  lwc0=4, lwc1=4, lwc2=4, lwc3=4,
                  swc0=4, swc1=4, swc2=4, swc3=4)
    reference = re.compile(rf"(?<![A-Za-z_0-9.$]){re.escape(symbol)}(?![A-Za-z_0-9.$])")
    operand_pattern = re.compile(
        rf"{re.escape(symbol)}([+-](?:0[xX][0-9a-fA-F]+|[0-9]+))?")
    for line in lines:
        if not line or line.startswith(".") or not reference.search(line):
            continue
        pieces = line.split(None, 1)
        opcode = pieces[0]
        operand = pieces[1].rsplit(",", 1)[-1].strip() if len(pieces) == 2 else ""
        match = operand_pattern.fullmatch(operand)
        if opcode not in widths or match is None:
            raise ValueError(f"Unsupported unaligned external use: {symbol}: {line}")
        offset = int(match[1], 16 if "0x" in match[1].lower() else 10) if match[1] else 0
        if (not 0x80010000 <= address + offset < 0x80200000
                or (address + offset) % widths[opcode]):
            raise ValueError(f"Unaligned or out-of-range external access: {symbol}: {line}")


ABSOLUTE_SYMBOL_OPCODES = {"la", "li", "lui", "addiu", "ori"}


def validate_absolute_symbols(absolute_symbols, symbols, function_names, assembly):
    """Rows may declare link-time constants (e.g. a buffer size the original program
    took from a linker-defined symbol, reached with lui/addiu). They are plain values,
    never PS1 addresses: each must be explicitly listed per ledger row, lie below
    0x80000000, and may only be used to materialise the value (no memory access)."""
    if not isinstance(absolute_symbols, dict):
        raise ValueError("Absolute symbols must map names to constant values")
    lines = [line.split("#", 1)[0].strip() for line in assembly.splitlines()]
    assignments = []
    for symbol, value in absolute_symbols.items():
        if (not isinstance(symbol, str)
                or not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", symbol)
                or symbol in function_names or symbol in symbols or symbol == "_gp"):
            raise ValueError(f"Invalid absolute linker symbol: {symbol}")
        if (not isinstance(value, str)
                or not re.fullmatch(r"0x[0-9a-fA-F]{8}", value)
                or int(value, 16) >= 0x80000000):
            raise ValueError(f"Invalid absolute symbol value: {symbol}")
        reference = re.compile(rf"(?<![A-Za-z_0-9.$]){re.escape(symbol)}(?![A-Za-z_0-9.$])")
        for line in lines:
            if not line or line.startswith(".") or not reference.search(line):
                continue
            if line.split(None, 1)[0] not in ABSOLUTE_SYMBOL_OPCODES:
                raise ValueError(f"Absolute symbol used as memory: {symbol}: {line}")
        assignments.append(f"{symbol} = {value};\n")
    return "".join(assignments)


def validate_absolute_evidence(item):
    """Link-time constants are narrow and evidenced: each absolute symbol of a row must be a
    non-zero, word-aligned value below 0x00200000 (a size or limit, never RAM or code) and carry
    a recorded identity argument in absolute_symbols_evidence (for example the retail lui/addiu
    %hi/%lo split, which a C literal never produces, plus what the value measures)."""
    absolute = item.get("absolute_symbols") or {}
    evidence = item.get("absolute_symbols_evidence") or {}
    if set(evidence) - set(absolute):
        raise ValueError(f"Evidence for an undeclared absolute symbol: {item['name']}")
    for symbol, value in absolute.items():
        number = int(value, 16) if isinstance(value, str) and re.fullmatch(r"0x[0-9a-fA-F]{8}", value) else -1
        if not 0 < number < 0x00200000 or number % 4:
            raise ValueError(f"Absolute symbol outside the link-constant range: {item['name']} {symbol}")
        text = evidence.get(symbol)
        if not isinstance(text, str) or len(text.strip()) < 40:
            raise ValueError(f"Absolute symbol without identity evidence: {item['name']} {symbol}")


def linker_script(address, function_names, symbols, assembly="", rdata_address=None,
                  absolute_symbols=None):
    if (type(address) is not int or not 0x80010000 <= address < 0x80200000
            or address % 4):
        raise ValueError("Invalid PS1 code address")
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
                or not 0x80010000 <= int(value, 16) < 0x80200000):
            raise ValueError(f"Invalid external PS1 address: {symbol}")
        validate_external_alignment(symbol, int(value, 16), assembly)
        assignments.append(f"{symbol} = {value};\n")
    rdata = ""
    if rdata_address is not None:
        # Switch jump tables (the routine's own read-only data) are placed at their
        # retail .rdata address so the lui/lw table references match exactly.
        if (type(rdata_address) is not int or not 0x80010000 <= rdata_address < 0x80200000
                or rdata_address % 4):
            raise ValueError("Invalid PS1 .rdata address")
        rdata = f".rdata 0x{rdata_address:08X} : SUBALIGN(4) {{ *(.rdata) *(.rodata) }} "
    if absolute_symbols is not None:
        assignments.append(validate_absolute_symbols(absolute_symbols, symbols,
                                                     function_names, assembly))
    return ("".join(assignments)
            + f"SECTIONS {{ .text 0x{address:08X} : SUBALIGN(4) {{ *(.text) }} " + rdata
            + "/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) "
            "*(.comment) *(.gnu.attributes) } }\n")


def rdata_address(item):
    """Optional retail address of the routine's own .rdata (switch jump tables).
    Rows that set it also carry rdata_sha256, the fingerprint of the retail table bytes
    (table bytes stay credited to the data category, not to the routine)."""
    value = item.get("rdata_address")
    if value is None:
        return None
    if not isinstance(value, str) or not re.fullmatch(r"0x[0-9a-fA-F]{8}", value):
        raise ValueError(f"Invalid rdata_address: {item['name']}")
    if not re.fullmatch(r"[0-9a-f]{64}", item.get("rdata_sha256", "")):
        raise ValueError(f"rdata_address needs rdata_sha256: {item['name']}")
    return int(value, 16)


def rdata_matches(table, fingerprint):
    """GNU as pads a MIPS section to a 16-byte multiple; the retail table may be
    followed directly by the next unit's data. Accept the compiled .rdata when it
    equals the fingerprint as is, or after dropping up to 12 trailing zero bytes
    of that padding (word steps)."""
    for cut in range(0, 13, 4):
        if cut > len(table) - 4:
            break
        if cut and any(table[len(table) - cut:]):
            break
        if sha(table[:len(table) - cut]) == fingerprint:
            return True
    return False


def verify_switch_alignment(name, table, sections):
    """Prove that the excluded word is assembler fill, not a relocated case."""
    words = SWITCH_WORDS[name]
    stop = 4 * words
    offsets = list(range(0, stop, 4))
    if name == "iAnimateMenu":
        offsets.extend(range(stop + 4, 2 * stop + 4, 4))
    relocs = [(offset, info & 255) for section in sections if section["name"] == ".rel.rodata"
              for offset, info in struct.iter_unpack("<II", section["data"])]
    if (relocs != [(offset, 2) for offset in offsets]
            or len(table) != offsets[-1] + 8 or table[stop:stop + 4] != bytes(4)):
        raise ValueError(f"Unexpected switch alignment: {name}")


def compile_worker(manifest, build_dir=None):
    if build_dir is None:
        build_dir = BUILD
    grouped = defaultdict(list)
    for item in manifest["functions"]:
        grouped[source_units.key(item)].append(item)
    build_dir.mkdir(parents=True, exist_ok=True)
    tool_fingerprint = None
    if os.environ.get("SF_MATCH_CACHE"):
        tools = Path(__file__).resolve().parent
        tool_fingerprint = sha(b"".join(path.read_bytes() for path in (
            tools / "match_shared.py", tools / "maspsx_adapter.py",
            tools.parent / "config/matching_toolchain.json") if path.is_file()))

    def build_one(key, items):
        source_path, stem = key
        results = []
        items.sort(key=lambda item: int(item["address"], 16))
        base = int(items[0]["address"], 16)
        cursor = base
        for item in items:
            if int(item["address"], 16) != cursor:
                raise ValueError(f"Noncontiguous functions in {source_path}")
            cursor += item["size"]
        compiler = items[0].get("compiler", manifest["compiler"])
        assembler_flags = items[0].get("assembler_flags", [])
        linker_symbols = items[0].get("linker_symbols", {})
        absolute = items[0].get("absolute_symbols", {})
        for item in items:
            validate_absolute_evidence(item)
        rdata = rdata_address(items[0])
        if any(rdata_address(item) is not None for item in items[1:]):
            raise ValueError(f"rdata_address only on the first function of {source_path}")
        extra_flags = items[0].get("compiler_extra_flags", [])
        if any(item.get("compiler", manifest["compiler"]) != compiler
               or item.get("compiler_extra_flags", []) != extra_flags
               or item.get("assembler_flags", []) != assembler_flags
               or item.get("linker_symbols", {}) != linker_symbols
               or item.get("absolute_symbols", {}) != absolute for item in items):
            raise ValueError(f"Mixed compiler/linker settings in {source_path}")
        folder = build_dir / stem
        folder.mkdir(parents=True, exist_ok=True)
        pp, asm, obj, elf, script = [folder / f"module.{suffix}"
                                     for suffix in ("i", "s", "o", "elf", "ld")]
        if source_path.endswith(".s"):
            # Hand-written assembly routine (user decision 2026-12-03): GNU as with the
            # source's own .set noreorder, then the same link and checks as compiled C.
            run_checked(["mipsel-linux-gnu-as", *ASM_FLAGS,
                         "-o", obj.relative_to(ROOT).as_posix(), source_path])
            script.write_text(linker_script(base, {item["name"] for item in items},
                                            linker_symbols, (ROOT / source_path).read_text(),
                                            absolute_symbols=absolute),
                              encoding="ascii")
            run_checked(["mipsel-linux-gnu-ld", "-T", script.relative_to(ROOT).as_posix(),
                         "-e", items[0]["name"], "-o", elf.relative_to(ROOT).as_posix(),
                         obj.relative_to(ROOT).as_posix()])
        else:
            run_checked(["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc",
                         "-Itools/ps1_compat", "-Iinclude", *source_units.cpp_input(items[0], folder),
                         "-o", pp.relative_to(ROOT).as_posix()])
            cache = None
            if tool_fingerprint is not None and pp.is_file():
                # Opt-in compile cache (SF_MATCH_CACHE=1): keyed by the preprocessed
                # source, every compiler/assembler/linker input and the tool bytes.
                # The linked code is still checked against the fingerprints below.
                cache = ROOT / "local/build/compile_cache" / sha(json.dumps([
                    pp.read_text(encoding="utf-8", errors="surrogateescape"), compiler,
                    manifest["compiler_flags"], extra_flags, assembler_flags,
                    manifest["assembler_version"], linker_symbols, absolute, base,
                    sorted(item["name"] for item in items), tool_fingerprint]
                    + ([items[0]["rdata_address"]] if rdata is not None else [])).encode(
                        "utf-8", "surrogateescape"))
            suffixes = ("s", "o", "elf")
            if cache is not None and all((cache / f"module.{x}").is_file() for x in suffixes):
                for x in suffixes:
                    shutil.copyfile(cache / f"module.{x}", folder / f"module.{x}")
                script.write_text(linker_script(base, {item["name"] for item in items},
                                                linker_symbols, asm.read_text(), rdata,
                                               absolute_symbols=absolute),
                                  encoding="ascii")
            else:
                run_checked([f"local/toolchain/{compiler}/cc1",
                             *manifest["compiler_flags"], *extra_flags, pp.relative_to(ROOT).as_posix(),
                             "-o", asm.relative_to(ROOT).as_posix()])
                script_content = linker_script(base, {item["name"] for item in items},
                                               linker_symbols, asm.read_text(), rdata,
                                               absolute_symbols=absolute)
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
                if cache is not None:
                    tmp = cache.with_name(cache.name + f".tmp{os.getpid()}_{id(items)}")
                    tmp.mkdir(parents=True, exist_ok=True)
                    for x in suffixes:
                        shutil.copyfile(folder / f"module.{x}", tmp / f"module.{x}")
                    try:
                        tmp.rename(cache)
                    except OSError:
                        shutil.rmtree(tmp, ignore_errors=True)
        linked = read_elf(elf)
        code_sections = [section for section in linked["sections"]
                         if section["name"] == ".text"]
        if (len(code_sections) != 1 or len(code_sections[0]["data"]) < cursor - base
                or any(code_sections[0]["data"][cursor - base:])):
            raise ValueError(f"Unexpected code extent: {source_path}")
        # Zero alignment fill past the last function (the assembler pads .text to 16
        # bytes). When it runs past the retail lease the source's last row must declare
        # it as "unowned_alignment_pad" (user rule 2026-12-06; the lease itself is checked
        # against the retail images by tools/verify_alignment_pad.py). A declared pad
        # must equal the linked overrun exactly; credit stays the routine's own size.
        overrun = len(code_sections[0]["data"]) - (cursor - base)
        pad_flag = items[-1].get("unowned_alignment_pad")
        if (any("unowned_alignment_pad" in item for item in items[:-1])
                or (pad_flag is not None and (pad_flag != {"bytes": overrun} or overrun <= 0))):
            raise ValueError(f"unowned_alignment_pad does not match the linked .text: {source_path}")
        if any(s["size"] and s["flags"] & 2 and s["name"] != ".text"
               and not (rdata is not None and s["name"] == ".rdata")
               for s in linked["sections"]):
            raise ValueError(f"Unexpected allocated data in {source_path}")
        actual_names = {s["name"] for s in linked["symbols"] if s["type"] == 2}
        if actual_names != {item["name"] for item in items}:
            raise ValueError(f"Unexpected function symbols in {source_path}")
        for item in items:
            name = item["name"]
            symbols = [s for s in linked["symbols"] if s["name"] == name and s["type"] == 2]
            code = function_bytes(elf, name)
            if name == particle_storage.OWNER:
                particle_storage.verify_link(linked, code)
            exact = (len(symbols) == 1 and symbols[0]["value"] == int(item["address"], 16)
                     and len(code) == item["size"] and sha(code) == item["target_sha256"])
            if rdata is not None and item is items[0]:
                # The jump tables must also come out byte-exact at their retail address.
                tables = [s["data"] for s in linked["sections"] if s["name"] == ".rdata"]
                exact = exact and len(tables) == 1 and rdata_matches(tables[0], item["rdata_sha256"])
                if exact and name in SWITCH_WORDS and manifest.get("version") == "SCUS_946.40_MAIN":
                    verify_switch_alignment(name, tables[0], read_elf(obj)["sections"])
            result = dict(name=name, address=item["address"], bytes=len(code),
                          compiled_sha256=sha(code), exact=exact)
            if name == particle_storage.OWNER:
                result["code_bytes"] = particle_storage.code_size(item)
            results.append(result)
            print(f"{name}: {len(code)} bytes, {'EXACT' if exact else 'NONMATCHING'}", flush=True)
        return results

    # Optional parallel rebuild (SF_MATCH_JOBS, default 1); result order is unchanged.
    jobs = max(1, int(os.environ.get("SF_MATCH_JOBS", "1") or "1"))
    groups = list(grouped.items())
    if jobs > 1:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            chunks = list(pool.map(lambda group: build_one(*group), groups))
    else:
        chunks = [build_one(*group) for group in groups]
    results = [result for chunk in chunks for result in chunk]
    matched = sum(r.get("code_bytes", r["bytes"]) for r in results if r["exact"])
    report = dict(version=manifest["version"], matched_bytes=matched,
                  functions=results)
    (build_dir / "build.json").write_text(json.dumps(report, indent=2) + "\n")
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
