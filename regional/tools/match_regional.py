"""Rebuild published SF3 C and assembly for the other retail builds (main executable).

Every distinct regional build is its own ByteMatch version. A routine earns
credit only when its tracked source, compiled or assembled with the US
toolchain, links byte-for-byte at that build's address.
Regional linker symbol values are decoded from the regional executable at the
object's relocation sites and must agree across every site; they are recorded
in regional/functions/<VERSION>.json so CI can rebuild without game data.

  --discover --analysis-root D:/.../analysis   local: locate + verify (needs EXEs)
  --verify                                     CI: rebuild recorded matches (ROM-free)
"""
import argparse
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import source_units  # noqa: E402
from bootstrap_matching import bootstrap, linux_run  # noqa: E402
from elf32 import function_bytes, read_elf  # noqa: E402
from match_shared import MANIFEST, linker_script, run_checked  # noqa: E402

REGIONAL = ROOT / "regional"
VERSIONS = REGIONAL / "versions.json"
FUNCTIONS = REGIONAL / "functions"
SOURCES = REGIONAL / "sources.json"
BUILD = ROOT / "local/build/regional"
US_MAIN = (0x80010000, 0x8010B510)
R_26, R_HI16, R_LO16, R_GPREL16 = 4, 5, 6, 7


def stem_of(group):
    """Separate regional object names from their shared counterparts."""
    source, stem = source_units.key(group)
    if source.startswith("regional/src/"):
        return "regional_" + source.split("/")[2] + "_" + stem
    return stem


def sha(data):
    return hashlib.sha256(data).hexdigest()


def sext16(value):
    value &= 0xFFFF
    return value - 0x10000 if value & 0x8000 else value


def load_versions():
    config = json.loads(VERSIONS.read_text())
    ids = [v["version"] for v in config["versions"]]
    if len(ids) != len(set(ids)):
        raise ValueError("Duplicate regional version")
    return config


def assembly_addresses(source):
    """Give LUI and signed low PS1 RAM operands a common linker symbol.

    Use only the US assembly here. The reference link still has to reproduce
    the US body before the regional matcher can bind any different address.
    """
    import re

    # The two subdivision callers use a numeric JAL to this named helper.
    helper = "iegsDisplay_80021588"
    source, calls = re.subn(r"(?m)^(\s*jal\s+)0x80021588\b", rf"\g<1>{helper}", source)
    lines = source.splitlines(keepends=True)
    symbols = {helper: "0x80021588"} if calls else {}
    for i, line in enumerate(lines[:-1]):
        high = re.fullmatch(r"\s*lui\s+(\$\w+),\s*(0x80[01][0-9a-fA-F])\s*", line.partition("#")[0])
        if not high:
            continue
        reg = re.escape(high[1])
        j = i + 1
        # Indexed reads, e.g. GTEMath_VectorNormal, add the index between halves.
        if re.fullmatch(rf"\s*addu\s+{reg},\s*{reg},\s*\$\w+\s*", lines[j]) and j + 1 < len(lines):
            j += 1
        low = re.fullmatch(
            rf"\s*(?:(?:addiu|addi)\s+\$\w+,\s*{reg},\s*(-?\d+)"
            rf"|(?:l[bhwu]+|s[bhw]|[ls]wc2)\s+\$\w+,\s*(-?\d+)\({reg}\))\s*", lines[j].partition("#")[0])
        if not low:
            continue
        field = 1 if low[1] else 2
        address = (int(high[2], 16) << 16) + int(low[field])
        if not 0x80010000 <= address < 0x80200000:
            continue
        word = address & ~3
        name = f"ram_{word:08X}"
        symbols[name] = f"0x{word:08X}"
        if word != address:
            name += f"+{address - word}"
        lines[i] = line[:high.start(2)] + f"%hi({name})" + line[high.end(2):]
        tail = lines[j]
        lines[j] = tail[:low.start(field)] + f"%lo({name})" + tail[low.end(field):]
    return "".join(lines), symbols


def us_groups():
    """Published US MAIN matches grouped by compiler input (contiguous groups)."""
    manifest = json.loads(MANIFEST.read_text())
    groups = defaultdict(list)
    for item in manifest["functions"]:
        address = int(item["address"], 16)
        if US_MAIN[0] <= address < US_MAIN[1]:
            groups[source_units.key(item)].append(item)
    result = []
    for (source, _), items in sorted(groups.items()):
        items.sort(key=lambda item: int(item["address"], 16))
        result.append(dict(source_path=source, items=items,
                           compiler=items[0].get("compiler", manifest["compiler"]),
                           assembler_flags=items[0].get("assembler_flags", []),
                           extra_flags=items[0].get("compiler_extra_flags", []),
                           linker_symbols=items[0].get("linker_symbols", {}),
                           rdata_address=items[0].get("rdata_address"),
                           absolute_symbols=items[0].get("absolute_symbols"),
                           us_address=int(items[0]["address"], 16),
                           size=int(items[-1]["address"], 16) + items[-1]["size"]
                           - int(items[0]["address"], 16)))
    for group in result:
        if group["source_path"].endswith(".s"):
            source = (ROOT / group["source_path"]).read_text()
            group["assembly"], symbols = assembly_addresses(source)
            group["linker_symbols"] = {**group["linker_symbols"], **symbols}
    # Region-specific C (a routine whose regional code differs from the US routine).
    regional = json.loads(SOURCES.read_text())["functions"] if SOURCES.exists() else []
    assigned = set()
    for entry in regional:
        # A localized source can serve multiple layouts, but only one per version.
        for version in entry["versions"]:
            key = (source_units.key(entry), version)
            if key in assigned:
                raise ValueError(f"Overlapping MAIN source variants: {key}")
            assigned.add(key)
        if not entry["source_path"].startswith("regional/src/"):
            raise ValueError("Region-specific C lives under regional/src/")
        result.append(dict(source_path=entry["source_path"],
                           items=[dict(name=entry["name"], address=entry["reference_address"],
                                       size=entry["size"])],
                           compiler=entry.get("compiler", manifest["compiler"]),
                           assembler_flags=entry.get("assembler_flags", []),
                           extra_flags=entry.get("compiler_extra_flags", []),
                           linker_symbols=entry["reference_linker_symbols"],
                           rdata_address=entry.get("rdata_address"),
                           us_address=int(entry["reference_address"], 16), size=entry["size"],
                           versions=entry["versions"], reference_build=entry["reference_build"],
                           us_counterpart=entry.get("us_counterpart_address")))
        if entry.get("defines"):
            result[-1]["defines"] = entry["defines"]
        if entry.get("rdata_sha256"):
            result[-1]["items"][0]["rdata_sha256"] = entry["rdata_sha256"]
        if "code_parts" in entry:
            # ParticleUpdateGlass contains an excluded runtime slot. Link and
            # compare the entire group but credit only the two named code spans.
            base = int(entry["reference_address"], 16)
            result[-1]["items"] = [dict(part, address=hex(base + part["offset"]))
                                   for part in entry["code_parts"]]
    return manifest, result


# ---------------------------------------------------------------- compile/link
def compile_object(manifest, group):
    stem = stem_of(group)
    defines = group.get("defines", {})
    if defines:
        stem += "_" + sha(json.dumps(defines, sort_keys=True).encode())[:10]
    folder = BUILD / "obj" / stem
    folder.mkdir(parents=True, exist_ok=True)
    pp, asm, obj = (folder / f"module.{suffix}" for suffix in ("i", "s", "o"))
    stamp = folder / "stamp.txt"
    key = hashlib.sha256(json.dumps([group["source_path"], group["compiler"], group["assembler_flags"],
                                     group["extra_flags"], sorted(defines.items()),
                                     manifest["compiler_flags"], manifest["assembler_version"],
                                     input_digest(group) + group.get("assembly", "")]).encode()).hexdigest()
    if stamp.exists() and obj.exists() and asm.exists() and stamp.read_text() == key:
        return obj, asm.read_text()

    def rel(path):
        return path.relative_to(ROOT).as_posix()
    if group["source_path"].endswith(".s"):
        from match_shared import ASM_FLAGS
        source = ROOT / group["source_path"]
        asm.write_text(group.get("assembly", source.read_text()))
        run_checked(["mipsel-linux-gnu-as", *ASM_FLAGS, "-o", rel(obj), rel(asm)])
        stamp.write_text(key)
        return obj, asm.read_text()
    run_checked(["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat",
                 *[f"-D{k}={v}" for k, v in sorted(defines.items())],
                 "-Iinclude", *source_units.cpp_input(group, folder), "-o", rel(pp)])
    run_checked([f"local/toolchain/{group['compiler']}/cc1", *manifest["compiler_flags"],
                 *group["extra_flags"], rel(pp), "-o", rel(asm)])
    with asm.open("rb") as stream:
        run_checked(["python3", "tools/maspsx_adapter.py",
                     f"--aspsx-version={manifest['assembler_version']}", "--run-assembler",
                     *group["assembler_flags"], "-o", rel(obj)], stdin=stream)
    stamp.write_text(key)
    return obj, asm.read_text()


_INCLUDE_DIGEST = None


def input_digest(group):
    """Local object cache key: the source plus every header/compat file."""
    global _INCLUDE_DIGEST
    if _INCLUDE_DIGEST is None:
        h = hashlib.sha256()
        for folder in ("include", "tools/ps1_compat"):
            for path in sorted((ROOT / folder).rglob("*")):
                if path.is_file():
                    h.update(path.relative_to(ROOT).as_posix().encode() + path.read_bytes())
        _INCLUDE_DIGEST = h.hexdigest()
    path = ROOT / group["source_path"]
    data = source_units.contents(group)
    # The two PAL map initializers share C through a source-local include.
    # Track quoted .inc files outside the global header directories too.
    dependencies = re.findall(rb'^\s*#\s*include\s*"([^"]+\.inc)"', data, re.MULTILINE)
    local = "".join(sha((path.parent / name.decode()).read_bytes()) for name in dependencies)
    return sha(data) + local + _INCLUDE_DIGEST


def link(obj, asm, group, address, symbols, folder, rdata_address=None, absolute_symbols=None):
    """Link at a PS1 address; a routine's own .rdata (switch jump tables) is placed at
    rdata_address when given, and absolute_symbols are the row's link-time constants."""
    folder.mkdir(parents=True, exist_ok=True)
    script, elf = folder / "module.ld", folder / "module.elf"
    names = {item["name"] for item in group["items"]}
    script.write_text(linker_script(address, names, symbols, asm, rdata_address=rdata_address,
                                    absolute_symbols=absolute_symbols), encoding="ascii")
    run_checked(["mipsel-linux-gnu-ld", "-T", script.relative_to(ROOT).as_posix(),
                 "-e", group["items"][0]["name"], "-o", elf.relative_to(ROOT).as_posix(),
                 obj.relative_to(ROOT).as_posix()], stderr=subprocess.DEVNULL)
    linked = read_elf(elf)
    text = [s for s in linked["sections"] if s["name"] == ".text"]
    allowed = {".text", ".rdata", ".rodata"} if rdata_address is not None else {".text"}
    if (len(text) != 1 or any(s["size"] and s["flags"] & 2 and s["name"] not in allowed
                              for s in linked["sections"])):
        raise ValueError(f"Unexpected sections: {group['source_path']}")
    code = text[0]["data"]
    if len(code) < group["size"] or any(code[group["size"]:]):
        raise ValueError(f"Unexpected code extent: {group['source_path']}")
    return elf, code[:group["size"]]


def relocations(obj, allow_rdata=False):
    """Relocation sites of the single .text section of an object (symbol None = local;
    section names the local target section). With allow_rdata the relocations of the
    routine's own .rdata/.rodata (switch jump tables) are accepted: the linker resolves
    them and the regional tool compares the linked table with the regional bytes."""
    data = Path(obj).read_bytes()
    elf = read_elf(obj)
    sections = elf["sections"]
    text_index = [i for i, s in enumerate(sections) if s["name"] == ".text"]
    if len(text_index) != 1:
        raise ValueError("Expected one .text")
    text_index = text_index[0]
    header = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)
    shoff, shsize = header[5], header[10]
    out = []
    for i, section in enumerate(sections):
        if section["type"] != 9:
            continue
        info = struct.unpack_from("<10I", data, shoff + i * shsize)[7]
        if info != text_index:
            if section["size"] and sections[info]["flags"] & 2:
                if allow_rdata and sections[info]["name"] in (".rdata", ".rodata"):
                    continue
                raise ValueError("Relocations in allocated non-text section")
            continue
        symtab = sections[section["link"]]
        strings = sections[symtab["link"]]["data"]
        for offset in range(0, section["size"], 8):
            r_offset, r_info = struct.unpack_from("<II", section["data"], offset)
            name_off, value, _size, _info, _other, shndx = struct.unpack_from(
                "<IIIBBH", symtab["data"], (r_info >> 8) * 16)
            name = strings[name_off:strings.find(b"\0", name_off)].decode()
            out.append(dict(offset=r_offset, type=r_info & 0xFF,
                            symbol=name if shndx == 0 else None, symbol_value=value,
                            section=sections[shndx]["name"] if 0 < shndx < len(sections) else None))
    return out, sections[text_index]["data"]


def mask_for(relocs, size):
    mask = [0xFFFFFFFF] * (size // 4)
    for r in relocs:
        if r["offset"] // 4 < len(mask):
            mask[r["offset"] // 4] &= 0xFC000000 if r["type"] == R_26 else 0xFFFF0000
    return mask


def decode_rdata(relocs, obj_text, region_word, address):
    """Regional address of the routine's own .rdata from its local HI16/LO16 sites; None if absent,
    (None, reason) style errors are reported as the string reason."""
    values, last_hi = set(), None
    for r in relocs:
        if r["symbol"] is not None or r.get("section") not in (".rdata", ".rodata"):
            continue
        ow = struct.unpack_from("<I", obj_text, r["offset"])[0]
        rw = region_word(address + r["offset"])
        if r["type"] == R_HI16:
            last_hi = (ow, rw)
        elif r["type"] == R_LO16:
            if last_hi is None:
                return None, "rdata LO16 without HI16"
            addend = ((last_hi[0] & 0xFFFF) << 16) + sext16(ow)
            values.add((((last_hi[1] & 0xFFFF) << 16) + sext16(rw) - addend) & 0xFFFFFFFF)
    if len(values) != 1:
        return None, "no consistent regional .rdata address"
    value = values.pop()
    if not 0x80010000 <= value < 0x80200000 or value % 4:
        return None, "out-of-range regional .rdata address"
    return value, None


def decode_symbols(relocs, obj_text, region_word, address, gp, constants=()):
    """Regional external symbol values from relocation sites; (None, reason) if inconsistent."""
    values = defaultdict(set)
    last_hi = {}
    for r in relocs:
        sym = r["symbol"]
        if sym is None:
            continue
        o = r["offset"]
        ow = struct.unpack_from("<I", obj_text, o)[0]
        rw = region_word(address + o)
        if r["type"] == R_26:
            target = ((address + o + 4) & 0xF0000000) | ((rw & 0x03FFFFFF) << 2)
            values[sym].add((target - ((ow & 0x03FFFFFF) << 2)) & 0xFFFFFFFF)
        elif r["type"] == R_HI16:
            last_hi[sym] = (ow, rw)
        elif r["type"] == R_LO16:
            if sym not in last_hi:
                return None, f"LO16 without HI16 for {sym}"
            hi_o, hi_r = last_hi[sym]
            addend = ((hi_o & 0xFFFF) << 16) + sext16(ow)
            value = ((hi_r & 0xFFFF) << 16) + sext16(rw)
            values[sym].add((value - addend) & 0xFFFFFFFF)
        elif r["type"] == R_GPREL16:
            if gp is None:
                return None, "GP-relative reference without regional GP"
            values[sym].add((sext16(rw) + gp - sext16(ow)) & 0xFFFFFFFF)
        else:
            return None, f"unsupported relocation type {r['type']}"
    result = {}
    for sym, vals in values.items():
        if len(vals) != 1:
            return None, f"inconsistent regional value for {sym}"
        value = vals.pop()
        if sym in constants:
            if value >= 0x80000000:
                return None, f"out-of-range regional constant for {sym}"
        elif not 0x80010000 <= value < 0x80200000:
            return None, f"out-of-range regional value for {sym}"
        result[sym] = f"0x{value:08X}"
    return result, None


# ---------------------------------------------------------------- regional exe
def read_exe(path):
    raw = Path(path).read_bytes()
    if raw[:8] != b"PS-X EXE":
        raise ValueError("Not a PS-X EXE")
    pc, _gp0, load, size = struct.unpack_from("<IIII", raw, 0x10)
    payload = raw[2048:2048 + size]
    gp = None
    for k in range(0, 0x200, 4):
        a = pc - load + k
        w1, w2 = struct.unpack_from("<II", payload, a)
        if w1 >> 16 == 0x3C1C and w2 >> 16 == 0x279C:
            gp = ((w1 & 0xFFFF) << 16) + sext16(w2)
            break
    return dict(raw=raw, payload=payload, load=load, entry=pc, gp=gp, sha256=sha(raw))


def coarse(data):
    out = []
    for w in struct.unpack("<%dI" % (len(data) // 4), data):
        op = w >> 26
        if op in (2, 3):
            w &= 0xFC000000
        elif op in (8, 9, 10, 11, 12, 13, 14, 15) or 0x20 <= op <= 0x3A:
            w &= 0xFFFF0000
        out.append(w)
    return struct.pack("<%dI" % len(out), *out)


def find_candidates(exe, code, mask, lo, hi):
    payload = exe["payload"]
    words = struct.unpack("<%dI" % (len(code) // 4), code)
    best, run_start = (0, 0), None
    for i, m in enumerate(list(mask) + [0]):
        if m == 0xFFFFFFFF and run_start is None:
            run_start = i
        elif m != 0xFFFFFFFF and run_start is not None:
            if i - run_start > best[1] - best[0]:
                best = (run_start, i)
            run_start = None
    lo_off, hi_off = lo - exe["load"], hi - exe["load"]
    hits = []
    if best[1] > best[0]:
        needle = code[best[0] * 4:best[1] * 4]
        pos = lo_off
        while True:
            pos = payload.find(needle, pos, hi_off)
            if pos < 0:
                break
            if pos % 4 == 0:
                start = pos - best[0] * 4
                if lo_off <= start and start + len(code) <= hi_off:
                    hits.append(start)
            pos += 1
    else:
        hits = list(range(lo_off, hi_off - len(code) + 1, 4))
    out = []
    for start in hits:
        region = struct.unpack_from("<%dI" % len(words), payload, start)
        if all((a ^ b) & m == 0 for a, b, m in zip(words, region, mask)):
            out.append(exe["load"] + start)
    return sorted(set(out))


def boundary_ok(us_exe, exe, us_address, address, size):
    """Neighbouring words agree (relocation-masked): the routine ends where the US one does."""
    def window(e, a, n):
        o = a - e["load"]
        return coarse(e["payload"][o:o + n]) if 0 <= o and o + n <= len(e["payload"]) else None
    if (window(us_exe, us_address + size, 8) == window(exe, address + size, 8)
            and window(us_exe, us_address - 8, 8) == window(exe, address - 8, 8)):
        return True
    # Structural fallback when a neighbour itself changed in the region: the routine
    # ends with JR RA + delay slot (rebuilt bytes are identical, so every branch stays
    # inside it) and the word two before its entry is the previous routine's JR RA.
    def word(a):
        return struct.unpack_from("<I", exe["payload"], a - exe["load"])[0]
    return word(address + size - 8) == 0x03E00008 and word(address - 8) == 0x03E00008


# ---------------------------------------------------------------- discover
def source_sha(group):
    return sha(source_units.contents(group))


def saved_anchors(version, ledger, exe):
    """Reuse established placements only for a second copy of a matching body."""
    if ledger.get("executable_sha256") != version["executable_sha256"]:
        return {}
    anchors = {}
    for row in ledger["functions"]:
        if row.get("location_evidence") != "anchored_function_alignment" or not row.get("us_address"):
            continue
        offset = int(row["address"], 16) - exe["load"]
        if offset >= 0 and sha(exe["payload"][offset:offset + row["size"]]) == row["target_sha256"]:
            anchors[row["us_address"]] = row["address"]
    return anchors


def discover(analysis, selected, incremental=False):
    manifest, groups = us_groups()
    config = load_versions()
    us_exe = read_exe(analysis / "retail/extracted/SCUS_946.40")
    if us_exe["sha256"] != manifest["target_executable_sha256"]:
        raise ValueError("Unexpected US retail executable")
    hints_path = BUILD / "hints.json"
    hints = json.loads(hints_path.read_text()) if hints_path.exists() else {}
    objects = {}
    for version in config["versions"]:
        if selected and version["version"] not in selected:
            continue
        exe = read_exe(analysis / version["build"] / "extracted" / version["executable"])
        if exe["sha256"] != version["executable_sha256"]:
            raise ValueError(f"Executable hash mismatch: {version['version']}")
        lo, hi = int(version["code_start"], 16), int(version["code_end_exclusive"], 16)

        def word(a, exe=exe):
            return struct.unpack_from("<I", exe["payload"], a - exe["load"])[0]
        ledger_path = FUNCTIONS / f"{version['version']}.json"
        ledger = json.loads(ledger_path.read_text()) if ledger_path.exists() else {}
        vhints = hints.get(version["build"])
        if vhints is None:
            vhints = saved_anchors(version, ledger, exe)
        anchors = sorted((int(a, 16), int(b, 16)) for a, b in vhints.items())
        anchor_keys = [a for a, _ in anchors]
        rows, missing = [], []
        previous_rows = defaultdict(list)
        if incremental and ledger.get("executable_sha256") == exe["sha256"]:
            for row in ledger["functions"]:
                previous_rows[source_units.key(row)].append(row)
        for group in groups:
            source = group["source_path"]
            if "versions" in group and version["version"] not in group["versions"]:
                continue
            if "reference_build" in group and any(
                    item["name"] == group["items"][0]["name"] for item in rows):
                # A shared group can grow to cover a formerly standalone PAL variant.
                continue
            old = previous_rows.get(source_units.key(group))
            if (old and "assembly" not in group and "reference_build" not in group
                    and [r["name"] for r in old] == [i["name"] for i in group["items"]]
                    and [r["us_address"] for r in old] == [
                        group.get("us_counterpart") or i["address"] for i in group["items"]][:len(old)]
                    and old[0].get("source_sha256", source_sha(group)) == source_sha(group)):
                old[0]["source_sha256"] = source_sha(group)
                rows.extend(old)
                continue
            ref_exe = us_exe
            if "reference_build" in group:
                ref_version = next(v for v in config["versions"] if v["build"] == group["reference_build"])
                ref_exe = read_exe(analysis / ref_version["build"] / "extracted" / ref_version["executable"])
            if (version["version"], source_units.key(group)) not in objects:
                obj, asm = compile_object(manifest, group)
                try:
                    relocs, obj_text = relocations(obj, allow_rdata=group.get("rdata_address") is not None)
                except ValueError:
                    # e.g. a switch jump table in .rodata; not relocatable by this tool
                    for item in group["items"]:
                        missing.append(dict(name=item["name"], us_address=item["address"], size=item["size"],
                                            source_path=source, reason="non_text_relocations"))
                    continue
                try:
                    _, us_code = link(obj, asm, group, group["us_address"], group["linker_symbols"],
                                      BUILD / "reference" / version["version"] / stem_of(group),
                                      int(group["rdata_address"], 16) if group.get("rdata_address") else None,
                                      group.get("absolute_symbols"))
                except (subprocess.CalledProcessError, ValueError):
                    us_code = None  # e.g. data sections this tool cannot place
                us_target = ref_exe["payload"][group["us_address"] - ref_exe["load"]:
                                               group["us_address"] - ref_exe["load"] + group["size"]]
                objects[(version["version"], source_units.key(group))] = (obj, asm, relocs, obj_text, us_code,
                                                         us_code == us_target)
            obj, asm, relocs, obj_text, us_code, us_ok = objects[(version["version"], source_units.key(group))]
            if not us_ok:
                print(f"WARNING: US rebuild differs, skipped: {source}", flush=True)
                for item in group["items"]:
                    missing.append(dict(name=item["name"], us_address=item["address"], size=item["size"],
                                        source_path=source, reason="us_rebuild_differs_in_regional_tool"))
                continue
            mask = mask_for(relocs, group["size"])
            cands = find_candidates(exe, us_code, mask, lo, hi)
            hint = None if "reference_build" in group else vhints.get(f"0x{group['us_address']:08X}")
            how = "unique_relocation_masked_occurrence"
            if len(cands) > 1 and hint and int(hint, 16) in cands:
                cands, how = [int(hint, 16)], "anchored_function_alignment"
            elif len(cands) > 1 and "reference_build" not in group and anchors:
                # Same displacement as the nearest preceding and following aligned US spans.
                import bisect
                k = bisect.bisect_right(anchor_keys, group["us_address"]) - 1
                if 0 <= k and k + 1 < len(anchors):
                    d0 = anchors[k][1] - anchors[k][0]
                    d1 = anchors[k + 1][1] - anchors[k + 1][0]
                    guess = group["us_address"] + d0
                    if d0 == d1 and guess in cands:
                        cands, how = [guess], "anchored_function_alignment"
            reason = None
            if not cands:
                reason = "changed_in_region"
            elif len(cands) > 1:
                reason = f"ambiguous_{len(cands)}_occurrences"
            else:
                address = cands[0]
                constants = set(group.get("absolute_symbols") or {})
                symbols, reason = decode_symbols(relocs, obj_text, word, address, exe["gp"], constants)
                rdata, absolute = None, None
                if symbols is not None and group.get("rdata_address"):
                    rdata, reason = decode_rdata(relocs, obj_text, word, address)
                    if rdata is None:
                        symbols = None
                if symbols is not None and constants:
                    absolute = {k: symbols.pop(k, group["absolute_symbols"][k]) for k in sorted(constants)}
                if symbols is not None:
                    if "_gp" in group["linker_symbols"]:
                        symbols["_gp"] = f"0x{exe['gp']:08X}"
                    folder = BUILD / version["version"] / stem_of(group)
                    try:
                        elf, code = link(obj, asm, group, address, symbols, folder, rdata, absolute)
                    except (subprocess.CalledProcessError, ValueError) as error:
                        code, reason = None, f"link_failed: {error}"
                    if code is not None and rdata is not None:
                        # the jump table itself is data (not credited); it must still equal the
                        # regional bytes so the rebuilt routine is the regional one
                        table = next(s["data"] for s in read_elf(elf)["sections"]
                                     if s["name"] in (".rdata", ".rodata") and s["size"])
                        extent = len(table)
                        fingerprint = group["items"][0].get("rdata_sha256")
                        if fingerprint:
                            from match_regional_overlays import table_extent, linked_table
                            reference = BUILD / "reference" / version["version"] / stem_of(group) / "module.elf"
                            extent = table_extent(linked_table(reference), fingerprint)
                        offset = rdata - exe["load"]
                        if (extent > len(table) or any(table[extent:])
                                or table[:extent] != exe["payload"][offset:offset + extent]):
                            code, reason = None, "regional_rdata_differs"
                    if code is not None:
                        target = exe["payload"][address - exe["load"]:
                                                address - exe["load"] + len(code)]
                        if code != target:
                            reason = "nonmatching_after_regional_link"
                        elif not boundary_ok(ref_exe, exe, group["us_address"], address, group["size"]):
                            reason = "boundary_differs_from_US"
                        else:
                            offset = 0
                            first = len(rows)
                            for item in group["items"]:
                                offset = item.get("offset", offset)
                                piece = code[offset:offset + item["size"]]
                                rows.append(dict(name=item["name"], source_path=source,
                                                 us_address=item["address"],
                                                 address=f"0x{address + offset:08X}",
                                                 size=item["size"], target_sha256=sha(piece),
                                                 bytes_identical_to_us=piece == us_code[offset:offset + item["size"]]))
                                offset += item["size"]
                            if "reference_build" in group:
                                for row in rows[first:]:
                                    row["regional_variant"] = True
                                    counterpart = group["us_counterpart"]
                                    offset = int(row["address"], 16) - address
                                    row["us_address"] = None
                                    row["bytes_identical_to_us"] = False
                                    if counterpart:
                                        original = int(counterpart, 16) + offset
                                        row["us_address"] = f"0x{original:08X}"
                                        pos = original - us_exe["load"]
                                        row["bytes_identical_to_us"] = (
                                            sha(us_exe["payload"][pos:pos + row["size"]]) == row["target_sha256"])
                            if group.get("defines"):
                                rows[first]["defines"] = group["defines"]
                            rows[first]["source_sha256"] = source_sha(group)
                            rows[first]["group_linker_symbols"] = dict(sorted(symbols.items()))
                            if rdata is not None:
                                rows[first]["rdata_address"] = f"0x{rdata:08X}"
                            if absolute:
                                rows[first]["absolute_symbols"] = absolute
                            rows[first]["location_evidence"] = how
                            continue
            for item in group["items"]:
                missing.append(dict(name=item["name"], us_address=item["address"], size=item["size"],
                                    source_path=source, reason=reason))
        rows.sort(key=lambda r: int(r["address"], 16))
        missing.sort(key=lambda r: int(r["us_address"], 16))
        previous = lo
        for row in rows:
            if int(row["address"], 16) < previous:
                raise ValueError(f"Overlapping regional placement: {row['name']}")
            previous = int(row["address"], 16) + row["size"]
        out = dict(version=version["version"], executable_sha256=version["executable_sha256"],
                   runtime_gp=f"0x{exe['gp']:08X}" if exe["gp"] else None,
                   us_manifest_functions=sum(len(g["items"]) for g in groups),
                   verified_functions=len(rows), verified_bytes=sum(r["size"] for r in rows),
                   functions=rows, not_verified=missing)
        FUNCTIONS.mkdir(parents=True, exist_ok=True)
        (FUNCTIONS / f"{version['version']}.json").write_bytes(
            (json.dumps(out, indent=1) + "\n").encode("utf-8"))
        print(f"{version['version']}: {len(rows)} functions / {out['verified_bytes']} bytes verified;"
              f" {len(missing)} not verified", flush=True)


# ---------------------------------------------------------------- CI verify
def verify(selected):
    manifest, groups = us_groups()
    config = load_versions()
    objects = {}
    for version in config["versions"]:
        if selected and version["version"] not in selected:
            continue
        ledger = json.loads((FUNCTIONS / f"{version['version']}.json").read_text())
        if ledger["executable_sha256"] != version["executable_sha256"]:
            raise ValueError("Ledger/version executable mismatch")
        rows = defaultdict(list)
        for row in ledger["functions"]:
            rows[source_units.key(row)].append(row)
        by_source = {source_units.key(g): g for g in groups
                     if "versions" not in g or version["version"] in g["versions"]}
        results = []
        for source, items in rows.items():
            group = by_source.get(source)
            if group is None or [i["name"] for i in group["items"]] != [r["name"] for r in items]:
                raise ValueError(f"Regional rows differ from the US manifest group: {source}")
            if items[0].get("defines", {}) != group.get("defines", {}):
                raise ValueError(f"Regional layout changed for {source}")
            if "source_sha256" in items[0] and items[0]["source_sha256"] != source_sha(group):
                raise ValueError(f"Regional source changed for {source}")
            key = (source, tuple(sorted(group.get("defines", {}).items())), group["compiler"],
                   tuple(group["assembler_flags"]), tuple(group["extra_flags"]))
            if key not in objects:
                objects[key] = compile_object(manifest, group)
            obj, asm = objects[key]
            address = int(items[0]["address"], 16)
            elf, code = link(obj, asm, group, address, items[0]["group_linker_symbols"],
                             BUILD / version["version"] / stem_of(group),
                             int(items[0]["rdata_address"], 16) if items[0].get("rdata_address") else None,
                             items[0].get("absolute_symbols"))
            offset = 0
            for row, member in zip(items, group["items"], strict=True):
                start = member.get("offset", offset)
                if start < offset or any(code[offset:start]) or row["size"] != member["size"]:
                    raise ValueError("Unexpected code partition or runtime storage")
                offset = start
                piece = code[offset:offset + row["size"]]
                if (int(row["address"], 16) != address + offset or sha(piece) != row["target_sha256"]
                        or function_bytes(elf, row["name"]) != piece):
                    raise ValueError(f"{version['version']}: {row['name']} does not rebuild exactly")
                results.append(dict(name=row["name"], address=row["address"], bytes=row["size"],
                                    compiled_sha256=sha(piece), exact=True,
                                    elf=elf.relative_to(ROOT).as_posix()))
                offset += row["size"]
        if (sum(r["bytes"] for r in results) != ledger["verified_bytes"]
                or len(results) != ledger["verified_functions"]):
            raise ValueError("Ledger totals differ")
        out = BUILD / version["version"]
        out.mkdir(parents=True, exist_ok=True)
        (out / "build.json").write_text(json.dumps(results, indent=1) + "\n")
        print(f"{version['version']}: rebuilt {len(results)} functions /"
              f" {ledger['verified_bytes']} bytes exactly", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--discover", action="store_true")
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--analysis-root", type=str)
    parser.add_argument("--version", action="append")
    parser.add_argument("--incremental", action="store_true",
                        help="keep ledger rows whose source and US group are unchanged")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    if args.discover == args.verify:
        parser.error("choose exactly one of --discover or --verify")
    if not args.worker:
        bootstrap()
    if args.worker or os.name != "nt":
        if args.discover:
            discover(Path(args.analysis_root), args.version, args.incremental)
        else:
            verify(args.version)
        return
    forward = ["python3", "regional/tools/match_regional.py", "--worker"]
    if args.discover:
        root = args.analysis_root
        forward += ["--discover", "--analysis-root",
                    "/mnt/" + root[0].lower() + root[2:].replace("\\", "/")]
    else:
        forward += ["--verify"]
    if args.incremental:
        forward += ["--incremental"]
    for version in args.version or []:
        forward += ["--version", version]
    linux_run(forward)


if __name__ == "__main__":
    main()
