"""Rebuild position-independent BNR C and optionally verify the packed US originals."""

import argparse
import json
import os
import struct
import sys
from pathlib import Path

import match_sdk
import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run
from bytematch import CONFIG_PATH, sha256, verify_target
from data_progress import data_objects, main_data_scope
from elf32 import function_bytes
from overlay_progress import (
    BNR_SCOPE, LEVEL_FUNCTIONS, LEVEL_SCOPE, bnr_modules, bnr_overlay_units,
    expected_overlay_units, scopes,
)
from verify_level_overlays import Disc, check, file_sha256, records_from_fog


BUILD = ROOT / "local/build/bnr_modules"
LINK_BASES = (0x80150000, 0x80170000)
MAIN_CODE = {"start": "0x80010000", "end": "0x8010B510"}


def word(data, offset):
    if type(offset) is not int or offset < 0 or offset & 3 or offset + 4 > len(data):
        raise ValueError(f"Invalid BNR instruction offset: {offset!r}")
    return struct.unpack_from("<I", data, offset)[0]


def branch_target(instruction, offset):
    displacement = (instruction & 0x7FFF) - (instruction & 0x8000)
    return offset + 4 + 4 * displacement


def word_in_sections(address, sections):
    return not address & 3 and any(int(section["start"], 16) <= address <= int(section["end"], 16) - 4
                                   for section in sections)


def verify_direct_reference(body, sites, address, opcode):
    upper_site, lower_site = sites
    upper, lower = (word(body, site) for site in sites)
    register = (upper >> 16) & 31
    if (lower_site != upper_site + 4 or upper >> 26 != 15 or (upper >> 21) & 31
            or not register or lower >> 26 != opcode or ((lower >> 21) & 31) != register
            or ((lower >> 16) & 31) != register):
        raise ValueError("Invalid BNR MAIN direct word reference")
    low = (lower & 0x7FFF) - (lower & 0x8000)
    check(((upper & 0xFFFF) << 16) + low, address, "BNR MAIN word address")


def verify_direct_word_reference(body, sites, address, sections, opcode):
    if not word_in_sections(address, sections):
        raise ValueError(f"BNR MAIN word address outside declared section: {address:#x}")
    verify_direct_reference(body, sites, address, opcode)


def written_register(instruction):
    """General register an instruction may write (conservative; 0 when none)."""
    opcode = instruction >> 26
    if opcode == 0:
        return (instruction >> 11) & 31
    if opcode in (1, 3):
        return 31 if opcode == 3 or (instruction >> 20) & 1 else 0
    if opcode in (2, 4, 5, 6, 7) or 0x28 <= opcode <= 0x2E or opcode in (0x32, 0x3A):
        return 0
    return (instruction >> 16) & 31


def verify_indirect_word_call(body, load_site, call_site, load_sites):
    """jalr through the register a declared main_word_loads site just loaded (lw r,%lo(SYM)(r) ... jalr r)."""
    if load_site not in load_sites or call_site & 3 or not load_site < call_site <= load_site + 64:
        raise ValueError("Invalid BNR indirect call site")
    register = (word(body, load_site) >> 16) & 31
    check(word(body, call_site), 0x0000F809 | (register << 21), "BNR indirect call through loaded word")
    for offset in range(load_site + 4, call_site, 4):
        instruction = word(body, offset)
        if (instruction >> 26 in (2, 3) or (instruction >> 26 == 0 and instruction & 63 in (8, 9))
                or written_register(instruction) == register):
            raise ValueError("BNR indirect call register redefined")
    for offset in range(0, len(body), 4):
        instruction = word(body, offset)
        if (instruction >> 26 in (1, 4, 5, 6, 7) and not load_site <= offset < call_site
                and load_site < branch_target(instruction, offset) <= call_site):
            raise ValueError("Branch into BNR indirect call sequence")
    word(body, call_site + 4)
    return call_site


def verify_indexed_word_load(body, sites, address, sections):
    shift_site, upper_site, add_site, load_site = sites
    shift, upper, add, load = (word(body, site) for site in sites)
    index = (shift >> 11) & 31
    base = (upper >> 16) & 31
    if (shift_site >= upper_site or add_site != upper_site + 4 or load_site != add_site + 4
            or shift >> 21 or (shift & 0x7FF) != 0x80 or not index
            or upper >> 26 != 15 or (upper >> 21) & 31 or not base or base == index
            or add >> 26 or (add & 0x7FF) != 0x21 or ((add >> 11) & 31) != base
            or {(add >> 21) & 31, (add >> 16) & 31} != {base, index}
            or load >> 26 != 0x23 or ((load >> 21) & 31) != base
            or not word_in_sections(address, sections)):
        raise ValueError("Invalid BNR MAIN indexed word load")
    low = (load & 0x7FFF) - (load & 0x8000)
    check(((upper & 0xFFFF) << 16) + low, address, "BNR MAIN indexed word load address")


MAIN_ACCESS_SHAPES = {"load_sbyte": (0x20, 1), "load_byte": (0x24, 1), "load_halfword": (0x21, 2),
                      "load_uhalfword": (0x25, 2), "load_word": (0x23, 4),
                      "store_byte": (0x28, 1), "store_halfword": (0x29, 2), "store_word": (0x2B, 4)}


def main_addend(value):
    """Byte offset of a referenced field or element from its bound MAIN symbol."""
    if type(value) is not int or not 0 <= value < 0x8000:
        raise ValueError(f"Invalid BNR MAIN reference addend: {value!r}")
    return value


def verify_main_indexed_access(body, sites, address, section, kind):
    """lui base,%hi(SYM+N); addu base,base,index; op r,%lo(SYM+N)(base): a field of an indexed MAIN array."""
    if kind not in MAIN_ACCESS_SHAPES:
        raise ValueError(f"Unknown BNR MAIN access: {kind!r}")
    opcode, width = MAIN_ACCESS_SHAPES[kind]
    upper_site, add_site, access_site = sites
    upper, add, access = (word(body, site) for site in sites)
    base = (upper >> 16) & 31
    sources = {(add >> 21) & 31, (add >> 16) & 31}
    if (add_site != upper_site + 4 or access_site != add_site + 4 or address & (width - 1)
            or not int(section["start"], 16) <= address <= int(section["end"], 16) - width
            or upper >> 26 != 15 or (upper >> 21) & 31 or not base
            or add >> 26 or (add & 0x7FF) != 0x21 or ((add >> 11) & 31) != base
            or base not in sources or len(sources) != 2 or 0 in sources
            or access >> 26 != opcode or ((access >> 21) & 31) != base):
        raise ValueError(f"Invalid BNR MAIN indexed {kind}")
    low = (access & 0x7FFF) - (access & 0x8000)
    check(((upper & 0xFFFF) << 16) + low, address, "BNR MAIN indexed access address")


def verify_main_direct_access(body, sites, address, section, kind):
    shapes = {"load_sbyte": (0x20, 1), "load_byte": (0x24, 1), "load_halfword": (0x21, 2),
              "load_uhalfword": (0x25, 2), "load_word": (0x23, 4),
              "store_byte": (0x28, 1), "store_halfword": (0x29, 2), "store_word": (0x2B, 4)}
    if kind not in shapes:
        raise ValueError(f"Unknown BNR MAIN access: {kind!r}")
    opcode, width = shapes[kind]
    upper_site, access_site = sites
    upper, access = (word(body, site) for site in sites)
    base = (upper >> 16) & 31
    if (access_site != upper_site + 4 or address & (width - 1)
            or not int(section["start"], 16) <= address <= int(section["end"], 16) - width
            or upper >> 26 != 15 or (upper >> 21) & 31 or not base
            or access >> 26 != opcode or ((access >> 21) & 31) != base
            or (kind == "load_word" and ((access >> 16) & 31) != base)):
        raise ValueError(f"Invalid BNR MAIN {kind}")
    low = (access & 0x7FFF) - (access & 0x8000)
    check(((upper & 0xFFFF) << 16) + low, address, "BNR MAIN access address")


def initialized_record(symbol, evidence):
    """Size and access list of a "main_initialized_field_accesses" entry."""
    if (type(evidence) is not dict or set(evidence) != {"size", "accesses"}
            or type(evidence["size"]) is not int or not 0 < evidence["size"] <= 0x8000
            or not isinstance(evidence["accesses"], list) or not evidence["accesses"]):
        raise ValueError(f"Invalid BNR initialized MAIN record: {symbol}")
    for entry in evidence["accesses"]:
        if (not isinstance(entry, list) or len(entry) != 4 or type(entry[3]) is not int
                or not 0 <= entry[3] < evidence["size"]):
            raise ValueError(f"Invalid BNR initialized MAIN field access: {symbol}")
    return evidence["size"], evidence["accesses"]


def verify_initialized_record_owners(symbol, address, size, owners, native):
    """The record must be exactly covered by contiguous initialized MAIN data owners whose bytes match retail."""
    cursor, section = address, None
    for owner in sorted(owners, key=lambda owner: int(owner["address"], 16)):
        start = int(owner["address"], 16)
        if start + owner["size"] <= address or start >= address + size:
            continue
        if start != cursor or (section is not None and owner["section"] != section):
            raise ValueError(f"BNR initialized MAIN record not covered by contiguous owners: {symbol}")
        section = owner["section"]
        check(sha256(native(start, owner["size"])), owner["target_sha256"],
              "BNR initialized MAIN record owner SHA256")
        cursor = start + owner["size"]
    if cursor != address + size or section not in ("data", "sdata"):
        raise ValueError(f"BNR initialized MAIN record not covered by contiguous owners: {symbol}")


def local_call_targets(row, by_name, code_end):
    targets = {}
    for symbol in row.get("local_call_sites", {}):
        callee = by_name.get(symbol)
        if (callee is None or callee is row or symbol in row["linker_symbols"]
                or not callee.get("target_sha256")):
            raise ValueError(f"Invalid BNR same-module callee: {symbol}")
        start = callee["file_offset"]
        if start & 3 or not 0 <= start < start + callee["size"] <= code_end:
            raise ValueError(f"BNR local callee outside module code: {symbol}")
        targets[symbol] = start
    return targets


def direct_call(address):
    return 0x0C000000 | ((address & 0x0FFFFFFF) >> 2)


def init_calls(row):
    primary = row.get("init_call")
    if not primary:
        return ()
    alternate = primary.get("alternate")
    extra = tuple({"symbol": primary["symbol"], "site": site} for site in primary.get("additional_sites", []))
    return ((primary, alternate) if alternate else (primary,)) + extra


def verify_init_guard(row, body):
    init_call = row["init_call"]
    site, guard, message = (init_call[key] for key in ("site", "guard", "message"))
    branch, load = word(body, guard), word(body, message)
    test_register = (load >> 16) & 31
    inputs = {(branch >> 21) & 31, (branch >> 16) & 31}
    if ((row["file_offset"] != 0) != ("dispatch_route" in row)
            or not message < guard < site
            or any(key in row for key in ("timer_registrar", "parts_callback", "relative_entry_chain"))
            or load != (0x24000002 | (test_register << 16)) or not test_register
            or branch >> 26 != 5 or len(inputs) != 2 or 0 in inputs or test_register not in inputs
            or branch_target(branch, guard) <= site + 4):
        raise ValueError("Invalid BNR message-2 INIT guard")
    messages = (message, *init_call.get("additional_messages", []))
    if len(set(messages)) != len(messages):
        raise ValueError("Duplicate BNR INIT guard setup")
    entries = set()
    for setup in messages:
        if not 0 <= setup < guard or word(body, setup) != load:
            raise ValueError("Invalid BNR INIT guard setup")
        if setup == guard - 4:
            continue
        entry = word(body, setup - 4)
        if entry >> 26 not in (4, 5, 6, 7) or branch_target(entry, setup - 4) != guard:
            raise ValueError("Invalid BNR INIT guard entry")
        entries.add(setup - 4)
    branches = {offset: branch_target(word(body, offset), offset)
                for offset in range(0, len(body), 4)
                if word(body, offset) >> 26 in (1, 4, 5, 6, 7)}
    if entries != {offset for offset, target in branches.items() if target == guard}:
        raise ValueError("Unverified branch into BNR INIT guard")
    if guard - 4 not in messages and (
        word(body, guard - 8) >> 16 not in (0x0401, 0x1000)
        or branches[guard - 8] <= site + 4
        or guard - 4 in branches.values()
    ):
        raise ValueError("Unverified fallthrough into BNR INIT guard")
    if "alternate" in init_call:
        alternate = init_call["alternate"]["site"]
        end = alternate + 8
        selector, bypass = guard + 8, site + 8
        if (site != selector + 8 or alternate != bypass + 8
                or branches[guard] != end or not end < len(body)
                or word(body, selector) >> 26 != 5
                or ((word(body, selector) >> 21) ^ (word(body, selector) >> 16)) & 31 == 0
                or word(body, bypass) >> 16 not in (0x0401, 0x1000)
                or branches.get(bypass) != end
                or {offset: target for offset, target in branches.items() if guard < target < end}
                != {selector: alternate}):
            raise ValueError("Unverified alternate BNR INIT call")
    additional = init_call.get("additional_sites", [])
    if additional:
        # Further calls of the same INIT routine inside the guarded message-2 body
        # (OBJ_FNPC creates its linked second object in the same handler).
        end = branch_target(branch, guard)
        if (len(set(additional)) != len(additional) or site in additional
                or not all(type(extra) is int and not extra & 3 and guard < extra and extra + 4 < end
                           for extra in additional)):
            raise ValueError("Invalid additional BNR INIT call site")
        for extra in additional:
            word(body, extra + 4)
    word(body, site + 4)
    return site


def module_byte_offsets(row, code_end, file_size):
    offsets = {}
    entries = [*row.get("module_byte_loads", {}).items(), *row.get("module_byte_stores", {}).items()]
    if entries and ("_gp" in row["linker_symbols"] or "_gp" in row.get("local_call_sites", {})):
        raise ValueError("BNR module bytes require the module base as _gp")
    for symbol, entry in entries:
        offset = entry["offset"]
        if (type(offset) is not int or not code_end <= offset < min(file_size, 0x8000)
                or symbol == "_gp" or symbol in row["linker_symbols"]
                or symbol in row.get("local_call_sites", {}) or offsets.get(symbol, offset) != offset):
            raise ValueError(f"Invalid BNR module byte: {symbol}")
        offsets[symbol] = offset
    return offsets


def module_indexed_extents(module):
    """Byte extents of the module's retail-verified indexed S7 groups (verify_indexed_s7)."""
    extents = {}
    for group in (module or {}).get("indexed_s7", []):
        base = int(group["base"], 16)
        extents[base] = base + (4 * group["words"] if "words" in group else 2 * group["halfwords"])
    return extents


def check_module_data_overlap(row, offsets, words, extents):
    """Declared module data of one row may not overlap, except entries naming the same symbol.

    Word references are byte extents [offset, offset + size); the size of an object whose address
    is formed (address sites) is not proven by the code bytes, only bounded by this rule, the
    module data interval and the indexed S7 groups the module evidence declares."""
    spans = [(symbol, offset, offset + 1) for symbol, offset in offsets.items() if symbol not in words]
    spans += [(symbol, entry["offset"], entry["offset"] + entry["size"]) for symbol, entry in words.items()]
    indexed = {offset: symbol for symbol, offset in row.get("module_indexed_references", {}).items()}
    spans += [(indexed.get(base, f"indexed_s7@0x{base:X}"), base, end) for base, end in extents.items()]
    spans.sort(key=lambda span: span[1])
    for (a, _, a_end), (b, b_start, _) in zip(spans, spans[1:]):
        if b_start < a_end and a != b:
            raise ValueError(f"Overlapping BNR module data: {a}, {b}")


def module_data_offsets(row, code_end, file_size, by_name=None, module=None):
    offsets = module_byte_offsets(row, code_end, file_size)
    words = row.get("module_word_references", {})
    callbacks = row.get("module_callback_addresses", {})
    indexed = row.get("module_indexed_references", {})
    if indexed:
        extents = module_indexed_extents(module)
        if "_gp" in row["linker_symbols"] or "_gp" in row.get("local_call_sites", {}):
            raise ValueError("BNR indexed module references require the module base as _gp")
        for symbol, offset in indexed.items():
            if (type(offset) is not int or offset not in extents or symbol == "_gp"
                    or symbol in offsets or symbol in row["linker_symbols"]
                    or symbol in row.get("local_call_sites", {})
                    or (symbol in words and words[symbol]["offset"] != offset)):
                raise ValueError(f"Invalid BNR indexed module reference: {symbol}")
        offsets.update(indexed)
    if not words and not callbacks:
        if indexed:
            check_module_data_overlap(row, offsets, {}, module_indexed_extents(module))
        return offsets
    reserved = {"_gp", *(set(offsets) - set(indexed)), *row["linker_symbols"], *row.get("local_call_sites", {})}
    if "_gp" in row["linker_symbols"] or "_gp" in row.get("local_call_sites", {}):
        raise ValueError("BNR module word references require the module base as _gp")
    for symbol, entry in words.items():
        offset, width, sites = entry["offset"], entry["size"], entry["sites"]
        if (symbol in reserved or type(offset) is not int or offset & 3
                or type(width) is not int or width < 4 or width & 3
                or not code_end <= offset < 0x8000 or offset + width > min(file_size, 0x8000)
                or not sites or not set(sites) <= ({"load", "store"} if width == 4 else {"address"})
                or not all(isinstance(values, list) and values for values in sites.values())):
            raise ValueError(f"Invalid BNR module word reference: {symbol}")
        offsets[symbol] = offset
    check_module_data_overlap(row, offsets, words, module_indexed_extents(module) if indexed else {})
    for symbol, entry in callbacks.items():
        offset = entry["offset"]
        owner = (by_name or {}).get(symbol)
        if (symbol in reserved or symbol in words or type(offset) is not int or offset & 3
                or owner is None or owner is row or not owner.get("target_sha256")
                or owner["file_offset"] != offset or not 0 <= offset < 0x8000
                or not offset < offset + owner["size"] <= code_end
                or not isinstance(entry["sites"], list) or not entry["sites"]):
            raise ValueError(f"Invalid BNR callback address: {symbol}")
        offsets[symbol] = offset
    return offsets


def verify_module_word_references(row, body):
    words = row.get("module_word_references", {})
    callbacks = row.get("module_callback_addresses", {})
    if not words and not callbacks:
        return
    expected = {}
    entries = list(words.values())
    entries.extend({"offset": entry["offset"], "sites": {"address": entry["sites"]}}
                   for entry in callbacks.values())
    for entry in entries:
        for kind, sites in entry["sites"].items():
            for site in sites:
                if type(site) is not int or site & 3 or not 0 <= site < len(body) or site in expected:
                    raise ValueError("Invalid BNR module word reference site")
                expected[site] = (kind, entry["offset"])
    actual = {}
    for site in range(0, len(body), 4):
        instruction = word(body, site)
        if (instruction >> 21) & 31 != 23:
            continue
        opcode = instruction >> 26
        if opcode in (0x23, 0x2B):
            if site < 4 or word(body, site - 4) != 0:
                raise ValueError("BNR S7-relative word access lacks its relocation slot")
            actual[site] = ("load" if opcode == 0x23 else "store", instruction & 0xFFFF)
        elif instruction & ~0xF800 == 0x02E00021:
            register = (instruction >> 11) & 31
            add = word(body, site + 4)
            if register in (0, 23) or add >> 16 != (0x2400 | register << 5 | register):
                raise ValueError("Invalid BNR S7-relative address construction")
            actual[site] = ("address", add & 0xFFFF)
    check(actual, expected, "BNR module word references")


def verify_module_byte_accesses(row, body):
    """Check S7-relative byte loads and stores, including the reserved upper slot."""
    expected = {}
    for field, opcode in (("module_byte_loads", 0x24), ("module_byte_stores", 0x28)):
        for symbol, entry in row.get(field, {}).items():
            if not entry["sites"]:
                raise ValueError(f"Missing BNR module byte site: {symbol}")
            for site in entry["sites"]:
                if (type(site) is not int or site in expected or site < 4 or site & 3
                        or word(body, site - 4) != 0):
                    raise ValueError(f"Invalid BNR module byte relocation: {symbol}")
                expected[site] = (opcode, entry["offset"])
    if expected:
        actual = {i: (word(body, i) >> 26, word(body, i) & 0xFFFF) for i in range(0, len(body), 4)
                  if word(body, i) >> 21 in ((0x24 << 5) | 23, (0x28 << 5) | 23)}
        check(actual, expected, "BNR module byte accesses")


def verify_body(row, body, local_targets=None, word_sections=None, bss=None):
    """Verify branches and explicitly bound code and data references."""
    check(len(body), row["size"], "BNR body length")
    check(sha256(body), row["target_sha256"], "BNR body SHA256")
    verify_module_byte_accesses(row, body)
    verify_module_word_references(row, body)
    stores = row.get("main_bss_word_stores", {})
    indexed = row.get("main_indexed_word_loads", {})
    addresses = row.get("main_word_addresses", {})
    loads = row.get("main_word_loads", {})
    bss_indexed = row.get("main_bss_indexed_word_loads", {})
    bss_direct = row.get("main_bss_direct_accesses", {})
    bss_addresses = row.get("main_bss_word_addresses", {})
    bss_indexed_fields = row.get("main_bss_indexed_accesses", {})
    code_addresses = row.get("main_code_addresses", {})
    guarded_calls = init_calls(row)
    initialized = row.get("main_initialized_accesses", {})
    initialized_fields = row.get("main_initialized_field_accesses", {})
    references = (row["call_sites"], initialized, stores, indexed, addresses, loads, bss_indexed, bss_direct,
                  bss_addresses, bss_indexed_fields, code_addresses, {call["symbol"] for call in guarded_calls},
                  initialized_fields)
    bindings = set().union(*references)
    check(bindings, set(row["linker_symbols"]), "BNR named symbol bindings")
    bss_value_and_address = set(bss_direct) & set(bss_addresses)
    if len(bindings) + len(bss_value_and_address) != sum(map(len, references)):
        raise ValueError("BNR symbol cannot bind more than one reference type")
    if (initialized or stores or indexed or addresses or loads or bss_indexed or bss_direct or bss_addresses
            or bss_indexed_fields or initialized_fields):
        scope = main_data_scope()
    if bss is None and (stores or bss_indexed or bss_direct or bss_addresses or bss_indexed_fields):
        start = scope["sections"][-1]["end"]
        bss = next(section for section in scope["excluded"] if section["start"] == start)
    used_sites = set()
    if stores or bss_direct or initialized:
        accesses = {symbol: [["store_word", *sites]] for symbol, sites in stores.items()}
        accesses.update(bss_direct)
        accesses.update(initialized)
        for symbol, entries in accesses.items():
            if not entries:
                raise ValueError(f"Missing BNR MAIN access sites: {symbol}")
            address = int(row["linker_symbols"][symbol], 16)
            if symbol in initialized:
                # The native owner and every referenced byte are checked against the MAIN object ledger.
                section = next((s for s in scope["sections"] if s["id"] == "sdata"), None)
                if section is None:
                    raise ValueError("Missing MAIN sdata section")
            else:
                section = bss
            for kind, upper_site, access_site in entries:
                if access_site in used_sites:
                    raise ValueError(f"Duplicate BNR MAIN access site: {access_site:#x}")
                verify_main_direct_access(body, (upper_site, access_site), address, section, kind)
                used_sites.add(access_site)
    for symbol, evidence in initialized_fields.items():
        # lui r,%hi(SYM+N); op x,%lo(SYM+N)(r): a field at byte N of an initialized MAIN record of
        # "size" bytes (OBJ_INTR's player action records). The extent and owners are checked natively.
        size, entries = initialized_record(symbol, evidence)
        address = int(row["linker_symbols"][symbol], 16)
        sections = scope["sections"] if word_sections is None else word_sections
        stored = any(entry[0].startswith("store_") for entry in entries)
        if not any(int(s["start"], 16) <= address and address + size <= int(s["end"], 16)
                   and not (stored and s.get("id") == "rdata") for s in sections):
            raise ValueError(f"BNR initialized MAIN record outside writable initialized data: {symbol}")
        extent = {"start": hex(address), "end": hex(address + size)}
        for kind, upper_site, access_site, addend in entries:
            if access_site in used_sites:
                raise ValueError(f"Duplicate BNR MAIN access site: {access_site:#x}")
            verify_main_direct_access(body, (upper_site, access_site), address + addend, extent, kind)
            used_sites.add(access_site)
    for symbol, evidence in indexed.items():
        verify_indexed_word_load(body, evidence["sites"], int(row["linker_symbols"][symbol], 16),
                                 scope["sections"] if word_sections is None else word_sections)
    for symbol, sites in bss_indexed.items():
        verify_indexed_word_load(body, sites, int(row["linker_symbols"][symbol], 16), (bss,))
    for symbol, evidence in bss_addresses.items():
        if not evidence:
            raise ValueError(f"Missing BNR MAIN BSS address sites: {symbol}")
        sites = evidence if isinstance(evidence[0], list) else [evidence]
        if len(set(map(tuple, sites))) != len(sites):
            raise ValueError(f"Duplicate BNR MAIN BSS address sites: {symbol}")
        for site in sites:
            # [upper, lower] forms SYM; [upper, lower, N] forms SYM+N (an element or field address).
            addend = main_addend(site[2]) if len(site) == 3 else 0
            verify_direct_word_reference(body, site[:2], int(row["linker_symbols"][symbol], 16) + addend,
                                         (bss,), 0x09)
    used_indexed = set()
    for symbol, entries in bss_indexed_fields.items():
        if not entries:
            raise ValueError(f"Missing BNR MAIN BSS indexed access sites: {symbol}")
        for kind, upper_site, add_site, access_site, addend in entries:
            if access_site in used_indexed:
                raise ValueError(f"Duplicate BNR MAIN indexed access site: {access_site:#x}")
            verify_main_indexed_access(body, (upper_site, add_site, access_site),
                                       int(row["linker_symbols"][symbol], 16) + main_addend(addend), bss, kind)
            used_indexed.add(access_site)
    indirect_calls = set()
    for entries, opcode in ((addresses, 0x09), (loads, 0x23)):
        for symbol, evidence in entries.items():
            sites = (evidence["sites"], *evidence.get("additional_sites", []))
            if len(set(map(tuple, sites))) != len(sites):
                raise ValueError(f"Duplicate BNR MAIN word reference sites: {symbol}")
            for site in sites:
                verify_direct_word_reference(body, site, int(row["linker_symbols"][symbol], 16),
                                             scope["sections"] if word_sections is None else word_sections, opcode)
            if opcode == 0x23:
                # "indirect_calls": [[load, call], ...] - jalr through the word just loaded (OBJ_INTR calls the
                # gObjectInteractionCallback hook this way).
                for load_site, call_site in evidence.get("indirect_calls", []):
                    if call_site in indirect_calls:
                        raise ValueError(f"Duplicate BNR indirect call site: {call_site:#x}")
                    indirect_calls.add(verify_indirect_word_call(body, load_site, call_site,
                                                                 {site[1] for site in sites}))
            elif "indirect_calls" in evidence:
                raise ValueError("BNR indirect calls need a word load")
    for symbol, evidence in code_addresses.items():
        if not evidence:
            raise ValueError(f"Missing BNR MAIN code address sites: {symbol}")
        sites = evidence if isinstance(evidence[0], list) else [evidence]
        if len(set(map(tuple, sites))) != len(sites):
            raise ValueError(f"Duplicate BNR MAIN code address sites: {symbol}")
        for site in sites:
            verify_direct_word_reference(body, site, int(row["linker_symbols"][symbol], 16),
                                         (MAIN_CODE,), 0x09)
    calls = {}
    for symbol, sites in row["call_sites"].items():
        address = int(row["linker_symbols"][symbol], 16)
        if not sites or not word_in_sections(address, (MAIN_CODE,)):
            raise ValueError(f"Invalid BNR engine reference: {symbol}")
        for site in sites:
            if site in calls:
                raise ValueError(f"Duplicate BNR call site: {site:#x}")
            calls[site] = address
    if guarded_calls:
        verify_init_guard(row, body)
    for call in guarded_calls:
        site = call["site"]
        address = int(row["linker_symbols"][call["symbol"]], 16)
        if site in calls or address & 3 or not 0x8015E978 <= address < 0x80200000:
            raise ValueError("Invalid BNR INIT call binding")
        calls[site] = address
    local_sites = row.get("local_call_sites", {})
    local_targets = local_targets or {}
    check(set(local_sites), set(local_targets), "BNR named local call bindings")
    local_calls = {}
    for symbol, sites in local_sites.items():
        if not sites:
            raise ValueError(f"Missing BNR local call sites: {symbol}")
        for site in sites:
            word(body, site + 4)
            if site in calls or site in local_calls:
                raise ValueError(f"Duplicate BNR call site: {site:#x}")
            local_calls[site] = local_targets[symbol]
    for offset in range(0, len(body), 4):
        instruction = word(body, offset)
        opcode = instruction >> 26
        if offset in calls:
            check(instruction, direct_call(calls.pop(offset)), "BNR direct call")
        elif offset in local_calls:
            check(instruction >> 16, 0x0411, "BNR local call opcode")
            check(branch_target(instruction, row["file_offset"] + offset),
                  local_calls.pop(offset), "BNR local call target")
        elif offset in indirect_calls:
            pass
        elif opcode in (2, 3) or (opcode == 0 and instruction & 63 in (8, 9)
                                  and instruction != 0x03E00008):
            raise ValueError(f"Unsupported BNR code transfer at {offset:#x}")
        elif opcode in (1, 4, 5, 6, 7) and not 0 <= branch_target(instruction, offset) < len(body):
            raise ValueError(f"BNR branch crosses function boundary at {offset:#x}")
    check(calls, {}, "unverified BNR call sites")
    check(local_calls, {}, "unverified BNR local call sites")


def verify_relative_entry(row, payload, code_end):
    chain = row.get("relative_entry_chain")
    if not chain or chain[-1][1] != row["file_offset"]:
        raise ValueError(f"Missing BNR relative incoming call: {row['name']}")
    for site, dest in chain:
        instruction = word(payload[:code_end], site)
        if not (instruction >> 26 in (1, 4, 5, 6, 7) and 0 <= dest < code_end):
            raise ValueError("Invalid BNR relative route")
        check(branch_target(instruction, site), dest, "BNR route branch")
    incoming = chain[-1][0]
    check(sha256(payload[incoming:incoming + 8]), row["incoming_sha256"],
          "BNR relative incoming call SHA256")


def verify_timer_entry(row, registrar, payload, code_end):
    start = row["file_offset"]
    if ("relative_entry_chain" in row or registrar is None or "timer_registrar" in registrar
            or not 0 <= start < min(code_end, 0x8000) or start & 3):
        raise ValueError(f"Invalid BNR timer registrar: {row['name']}")
    verify_relative_entry(registrar, payload, code_end)
    sites = registrar["call_sites"].get("SysExeTickQueueTimer")
    if not sites or len(sites) != 1:
        raise ValueError(f"Missing unique BNR timer call: {registrar['name']}")
    offset = registrar["file_offset"]
    body = payload[offset:offset + registrar["size"]]
    call = sites[0]
    timer = int(registrar["linker_symbols"]["SysExeTickQueueTimer"], 16)
    if row.get("timer_data") == "null":
        entry = call - 36
        branch, ticks = word(body, entry), word(body, entry + 4)
        setup = call - 8
        delay = 0x00003021
        if (branch >> 16 != 0x1440 or branch_target(branch, entry) != setup
                or ticks != 0x24050003):
            raise ValueError(f"Invalid BNR delayed timer setup: {row['name']}")
    elif "timer_data" not in row:
        entry = setup = call - 12
        delay = 0x02003021
        if word(body, call - 4) >> 16 != 0x2405:
            raise ValueError(f"Invalid BNR timer tick setup: {row['name']}")
    else:
        raise ValueError(f"Unsupported BNR timer data: {row['name']}")
    if (word(body, setup) != 0x02E02021 or word(body, setup + 4) != (0x24840000 | start)
            or word(body, call) != direct_call(timer) or word(body, call + 4) != delay):
        raise ValueError(f"Invalid BNR S7-relative timer callback: {row['name']}")
    check(sha256(body[entry:call + 8]), row["incoming_sha256"],
          "BNR timer incoming call SHA256")


def verify_parts_callback(row, payload, code_end, consumer):
    start = row["file_offset"]
    evidence = row["parts_callback"]
    register, setup, call = (evidence[key] for key in ("register", "setup", "call"))
    if ("relative_entry_chain" in row or "timer_registrar" in row
            or not 0 <= start < min(code_end, 0x8000) or not 0 <= setup < call <= code_end - 8
            or (start | setup | call) & 3
            or (register, call - setup) not in ((6, 16), (7, 8), (7, 12))):
        raise ValueError(f"Invalid BNR part callback route: {row['name']}")
    check(word(payload, setup), 0x02E00021 | (register << 11), "BNR part callback S7 base")
    check(word(payload, setup + 4), 0x24000000 | (register << 21) | (register << 16) | start,
          "BNR part callback offset")
    check(word(payload, call), 0x0C000000 | ((consumer & 0x0FFFFFFF) >> 2),
          "BNR part callback consumer call")
    check(sha256(payload[setup:call + 8]), row["incoming_sha256"],
          "BNR part callback setup and call SHA256")


def owned_body(native, row):
    address = int(row["address"], 16)
    body = native(address, row["size"])
    check(sha256(body), row["target_sha256"], f"BNR owned reference {row['name']} SHA256")
    return address, body


def verify_parts_consumer(native, consumer):
    address, body = owned_body(native, consumer)
    # A2 is carried in S8 and A3 in S5 to the indirect calls.
    check(tuple(word(body, site) for site in (32, 40, 220, 240, 316)),
          (0x00C0F021, 0x00E0A821, 0x03C0F809, 0x02A0F809, 0x02A0F809),
          "BNR MAIN part callback calls")
    return address


def verify_init_reference(name, proof, init_native, init_owner, shared, native):
    """Authenticate a native-only INIT target between two whole owned neighbours."""
    address, size = int(proof["address"], 16), proof["size"]
    before, previous = init_owner(proof["preceding"])
    after, _ = init_owner(proof["following"])
    check((before + len(previous), after), (address, address + size), "BNR native INIT callee extent")
    caller = shared[proof["caller"]]
    check(caller["linker_symbols"][name], proof["address"], "BNR MAIN caller names INIT target")
    _, caller_body = owned_body(native, caller)
    check(word(caller_body, proof["call_offset"]), direct_call(address), "BNR native INIT reference JAL")
    body = init_native(address, size)
    check(sha256(body), proof["target_sha256"], "BNR native INIT reference SHA256")
    return address, body


def verify_init_runtime(disc, inventory, native, shared, dispatcher, references):
    runtime = json.loads(LEVEL_FUNCTIONS.read_text())["runtime_evidence"]
    init_base = int(runtime["init_load_address"], 16)
    file = inventory["BIN/INIT.OVL"]
    init = disc.read(file["lba"], file["size"])
    check(sha256(init), runtime["init_file_sha256"], "BNR packed INIT SHA256")
    code_scope, _ = scopes()
    scoped_init = next(row for row in code_scope["overlays"] if row["file"] == "BIN/INIT.OVL")
    check(scoped_init["sha256"], runtime["init_file_sha256"], "BNR INIT owner file SHA256")
    owners = [row for row in expected_overlay_units()
              if row["file"] == "BIN/INIT.OVL" and row["recovered"] and row["kind"] == "code"]

    def init_native(address, size):
        offset = address - init_base
        if not 0 <= offset < offset + size <= len(init):
            raise ValueError(f"BNR reference outside packed INIT: {address:#x}")
        return init[offset:offset + size]

    def init_owner(name):
        matches = [row for row in owners if row["function"] == name]
        if len(matches) != 1:
            raise ValueError(f"No unique exact BNR INIT owner: {name}")
        row = matches[0]
        return owned_body(init_native, dict(row, address=hex(init_base + row["offset"])))

    change_owner = shared[runtime["canonical_caller"]]
    loader = int(change_owner["linker_symbols"]["SysLoadOverlay"], 16)
    entry = next(row for row in runtime["native_references"] if int(row["address"], 16) == loader)
    check(sha256(native(loader, entry["size"])), entry["sha256"], "BNR MAIN INIT loader SHA256")
    verify_init_chain(native, shared, dispatcher, init_base, init_owner, change_owner,
                      main_data_scope()["sections"], 0x8010F0F0, 0x8002AA18)

    def init_target(name):
        if name in references:
            return verify_init_reference(name, references[name], init_native, init_owner, shared, native)
        return init_owner(name)

    return init_target


def verify_init_chain(native, shared, dispatcher, init_base, init_owner, change_owner,
                      sections, table, dispatch_address):
    symbols = change_owner["linker_symbols"]
    _, change = owned_body(native, change_owner)
    init_name = int(symbols["sf3_change_overlay_name"], 16)
    loader = int(symbols["SysLoadOverlay"], 16)
    check(int(symbols["sf3_heap_origin"], 16), init_base, "BNR INIT load base")
    verify_direct_word_reference(change, (0xF4, 0xF8), init_name, sections, 0x09)
    verify_direct_reference(change, (0xFC, 0x100), init_base, 0x09)
    check((word(change, 0x104), word(change, 0x108)), (direct_call(loader), 0x00003021),
          "BNR MAIN INIT load call")
    check(native(init_name, 9), b"INIT.OVL\0", "BNR MAIN INIT filename")

    _, state = owned_body(native, shared["SysInit"])
    root_address, root = init_owner("InitFunction_0479C")
    create_address, create = init_owner("InitFunction_036F8")
    check(word(state, 0x240), direct_call(root_address), "BNR MAIN SysInit calls INIT")
    check(word(root, 0x900), direct_call(create_address), "BNR INIT object creation call")
    post_address, post = owned_body(native, shared["SysPostMessage"])
    for offset in (0x538, 0x5CC):
        check(tuple(word(create, off) for off in range(offset - 24, offset + 8, 4)),
              (0x24040002, 0x24050005, 0x3406FFFE, 0xAFA00010,
               0xAFA00014, 0xAFA00018, direct_call(post_address), 0xAFA0001C),
              "BNR INIT synchronous object-create message")
    check(tuple(word(post, off) for off in (0x12C, 0x1C8, 0x1D0, 0x1D8, 0x1E0, 0x214)),
          (0x24020005, 0x9047002A, 0x00071080, 0x3C010000 | ((table + 0x8000) >> 16),
           0x8C230000 | (table & 0xFFFF), 0x0060F809),
          "BNR MAIN priority-5 object dispatch")
    check(tuple(word(dispatcher, off) for off in (0x50, 0x80, 0x88, 0x98)),
          (0x26E60008, 0x8EE20000, 0x0040B821, 0x0040F809), "BNR relocation class and S7 entry")
    check(struct.unpack("<4I", native(0x80010000, 16)),
          (0x3C080000 | ((dispatch_address + 0x8000) >> 16),
           0x25080000 | (dispatch_address & 0xFFFF), 0x01000008, 0), "BNR MAIN relocation trampoline")


def verify_dispatch_route(row, payload, code_end, kinds):
    """Prove the entry dispatcher selects this kind and passes its message to a local handler."""
    route = row["dispatch_route"]
    site, kind = route["site"], route["kind"]
    target = row["file_offset"]
    if (kind not in kinds or site & 3 or not 20 <= site < site + 8 < target < code_end
            or target & 3 or row["size"] + target > code_end):
        raise ValueError("Invalid BNR delegated dispatch route")
    if "kind_branch" in route:
        guard = route["kind_branch"]
        if not 12 <= guard < site - 8 or guard & 3:
            raise ValueError("Invalid BNR delegated kind branch")
        # PARA saves the message in a1 and branches directly to the tail BAL
        # for a matching kind. The preceding path bypasses the call.
        check(word(payload, 4), 0x00802821, "BNR dispatcher saves message in a1")
        for offset in range(8, guard, 4):
            instruction = word(payload, offset)
            opcode = instruction >> 26
            if opcode == 0 and instruction & 63 in (0, 0x21, 0x23):
                destination = (instruction >> 11) & 31
            elif opcode in (9, 15, 0x23, 0x24):
                destination = (instruction >> 16) & 31
            elif opcode == 0x2B:
                continue
            else:
                raise ValueError("Unexpected instruction on BNR delegated message path")
            if destination == 5:
                raise ValueError("BNR delegated message pointer overwritten")
        for offset in range(0, code_end, 4):
            instruction = word(payload, offset)
            if offset == guard or instruction >> 26 not in (1, 4, 5, 6, 7):
                continue
            destination = branch_target(instruction, offset)
            if 4 <= destination <= guard + 4 or destination in (site, site + 4):
                raise ValueError("Alternate entry into BNR matching-kind call path")
        branch, bypass = word(payload, guard), word(payload, site - 8)
        check(tuple(word(payload, guard + delta) for delta in (-8, -4, 4)),
              (0x9042002A, 0x24030000 | kind, 0x24020009), "BNR dispatcher reads and compares kind")
        if (branch >> 16 != 0x1043 or branch_target(branch, guard) != site
                or bypass >> 16 != 0x0401 or not site + 4 < branch_target(bypass, site - 8) < target
                or word(payload, site - 4) != 0 or word(payload, site + 4) != 0x00A02021):
            raise ValueError("Invalid BNR matching-kind call path")
    else:
        # VEH saves a0 in s1. Nonmatching objects branch past the BAL.
        check(word(payload, 8), 0x00808821, "BNR dispatcher message save")
        check(tuple(word(payload, site + delta) for delta in (-20, -16, -12, -8, -4, 4)),
              (0x24030000 | kind, 0x9053002A, 0x8452004A, 0x16630005, 0x24020009, 0x02202021),
              "BNR dispatcher kind and argument")
    call = word(payload, site)
    if call >> 16 != 0x0411 or branch_target(call, site) != target:
        raise ValueError("Invalid BNR delegated dispatch call")


def verify_indexed_s7(module, payload):
    """Check reciprocal indexed sites, not runtime index bounds or array extents."""
    end = int(module["code"]["end"], 16)
    expected = {}
    for group in module["indexed_s7"]:
        base = int(group["base"], 16)
        width, count = (4, group["words"]) if "words" in group else (2, group["halfwords"])
        if (base < end or base % width or count <= 0 or base + width * count > min(len(payload), 0x8000)
                or not group["loads"] or not group["stores"]):
            raise ValueError("Invalid indexed S7 storage evidence")
        for operation, opcode in (("loads", 0x23 if width == 4 else 0x21),
                                  ("stores", 0x2B if width == 4 else 0x29)):
            for first in group[operation]:
                for i in range(count):
                    site = int(first, 16) + 12 * i
                    if site in expected:
                        raise ValueError("Duplicate indexed S7 site")
                    expected[site] = opcode, base + width * i
    actual = {}
    for site in range(0, end - 4, 4):
        add = word(payload, site)
        if add & 0xFFE0FFFF != 0x02E00821 or not (add >> 16) & 31:
            continue
        access = word(payload, site + 4)
        if (access >> 21) & 31 != 1:
            raise ValueError("Indexed S7 access does not use the computed base")
        actual[site] = access >> 26, access & 0xFFFF
    check(actual, expected, "BNR indexed S7 sites")


def verify_index_sources(module, payload, native, providers, init_owner):
    """Check the allocation path and record owners, not arbitrary later index values."""
    if module["id"] == "OBJ_FNPC":
        owners = [providers[name] for name in ("NPCListAdd", "NPCListDelete", "npcGetActive")]
        for owner in owners:
            owned_body(native, owner)
        base, = {int(owner["linker_symbols"]["npcList"], 16) for owner in owners}
        _, init = init_owner("NPCInit")
        verify_direct_reference(init, (0x10, 0x14), base + 10 * 4, 9)
        verify_direct_reference(payload, (0x12D4, 0x12D8), base + 5 * 4, 9)
        check((word(init, 4), word(init, 12), word(init, 0x10) >> 16, word(payload, 0x12D4) >> 16),
              (0x2403FFFF, 0x2411000A, 0x3C02, 0x3C05), "FNPC list reset and scan bases")
        check(struct.unpack_from("<4I", init, 0x24),
              (0xAC430000, 0x2631FFFF, 0x0621FFFD, 0x2442FFFC), "FNPC list reset loop")
        # The first free slot exits to +1270. Exhaustion leaves the sentinel intact.
        check(struct.unpack_from("<9I", payload, 0x12DC),
              (0x8CA20000, 0, 0x0440FFE2, 0, 0x24840001, 0x28820006, 0x1440FFF9,
               0x24A50004, 0x0660020B), "FNPC six-slot scan")
        check(tuple(word(payload, i) for i in (0x12CC, 0x12D0, 0x1274, 0x12B4, 0x12B8)),
              (0x2413FFFF, 0x2021, 0x809821, 0x04010011, 0xACA20000), "FNPC slot selection")
        check(struct.unpack_from("<6I", payload, 0x1298),
              (0x8C430028, 0x2404FFF0, 0x00641824, 0x3264000F, 0x00641825, 0xAC430028),
              "FNPC selected slot low nibble")
        check(tuple(word(payload, i) for i in (0x131C, 0x1324, 0x15E0, 0x167C)),
              (0x00131240, 0x24A51B80, 0x00131100, 0x00131040), "FNPC slot strides")
        return

    check(module["id"], "OBJ_INTR", "BNR indexed module")
    reset = providers["PlayerResetActionRecords"]
    owned_body(native, reset)
    address, init = init_owner("INTERACTObjInit")
    check(word(payload, 0x13B4), direct_call(address), "INTR INIT registration")
    first = int(reset["linker_symbols"]["gPlayerActionRecordA"], 16)
    check(int(reset["linker_symbols"]["gPlayerActionRecordB"], 16), first + 12, "INTR record spacing")
    records = dict(start=hex(first), end=hex(first + 24))
    for offset, read, write, count, cursor in ((0, 0xB0, 0xC8, 0x1334, 0xD94),
                                               (12, 0xFC, 0x130, 0x1384, 0xDF4)):
        record = first + offset
        for body, site, field, kind in ((init, read, 0, "load_halfword"), (init, write, 0, "store_halfword"),
                                        (payload, count, 2, "load_uhalfword"),
                                        (payload, count + 20, 2, "store_halfword"),
                                        (payload, cursor, 4, "load_halfword")):
            verify_main_direct_access(body, (site, site + 4), record + field, records, kind)
        check(tuple(word(payload, count + i) for i in (12, 16, 32)),
              (0x24430001, 0x00021400, 0x000213C3), "INTR old count as signed halfword index")

    pickup = providers["PickupInitData"]
    _, body = owned_body(native, pickup)
    setter = int(pickup["linker_symbols"]["UseSetLevSpecObjCallback"], 16)
    check(struct.unpack_from("<2I", body, 0xB4), (direct_call(setter), 0x2021), "INTR callback reset")
    routine = native(setter, 16)
    displacement = word(routine, 0) & 0xFFFF
    check(struct.unpack("<4I", routine),
          (0x8F820000 | displacement, 0xAF840000 | displacement, 0x03E00008, 0), "INTR callback setter")
    slot = int(pickup["linker_symbols"]["_gp"], 16) + struct.unpack_from("<h", routine)[0]
    check(native(slot, 4), bytes(4), "INTR initial callback")
    for call, skip in ((0x580, 0x69C), (0xA58, 0xA64)):
        verify_main_direct_access(payload, (call - 24, call - 20), slot,
                                  dict(start=hex(slot), end=hex(slot + 4)), "load_word")
        check((word(payload, call - 20) >> 16, word(payload, call - 12),
               word(payload, call - 4), word(payload, call)),
              (0x8C42, 0x10400000 | ((skip - call + 8) // 4), 0x86840002, 0x0040F809),
              "INTR guarded callback")


def verify_class_descriptor(module, fingerprint, native, table_address):
    stub = int(module["class_name_address"], 16) - 24
    table = native(table_address, 256 * 4)
    kinds = [i for i in range(256) if word(table, i * 4) == stub]
    check(kinds, module["dispatch_kinds"], "BNR native object kinds")
    if not kinds:
        raise ValueError(f"No native BNR dispatcher kinds: {module['id']}")
    check(struct.unpack("<4I", native(stub, 16)),
          (0x3C088001, 0x35080000, 0x01002809, 0), "BNR class relocation stub")
    check(sha256(native(stub, 16 + 8 + len(module["id"]) + 1)), fingerprint,
          "BNR class descriptor and stub SHA256")
    return kinds


def verify_dispatch_entry(module, row, native, init_owner, payload, table_address=0x8010F0F0):
    kinds = verify_class_descriptor(module, row["incoming_sha256"], native, table_address)
    if row["file_offset"]:
        verify_dispatch_route(row, payload, int(module["code"]["end"], 16), kinds)
    for call in init_calls(row):
        symbol = call["symbol"]
        address, _ = init_owner(symbol)
        check(address, int(row["linker_symbols"][symbol], 16), "BNR INIT callee entry")


def verify_main_reference(symbol, proof, shared, native):
    """Authenticate an uncredited MAIN callee using an owned caller and both neighbours."""
    address = int(proof["address"], 16)
    size = proof["size"]
    before = shared[proof["preceding"]]
    after = shared[proof["following"]]
    check(int(before["address"], 16) + before["size"], address, "BNR MAIN callee start")
    check(address + size, int(after["address"], 16), "BNR MAIN callee end")
    caller = shared[proof["caller"]]
    check(caller["linker_symbols"][symbol], proof["address"], "BNR MAIN caller binding")
    _, body = owned_body(native, caller)
    check(word(body, proof["call_offset"]), direct_call(address), "BNR MAIN caller JAL")
    check(sha256(native(address, size)), proof["target_sha256"], "BNR MAIN callee SHA256")


def verify_originals(modules, image, executable):
    config = json.loads(CONFIG_PATH.read_text())
    verify_target(executable, config)
    exe = executable.read_bytes()
    load = struct.unpack_from("<I", exe, 0x18)[0]

    def native(address, size):
        offset = 2048 + address - load
        return exe[offset:offset + size]

    bnr = json.loads(BNR_SCOPE.read_text())
    evidence = bnr["runtime_evidence"]
    loader = evidence["main_dispatch"]
    dispatcher = native(int(loader["address"], 16), loader["size"])
    check(sha256(dispatcher), loader["sha256"], "BNR MAIN dispatcher")
    check(native(int(evidence["filename_format"], 16), 7), b"%s.BNR\0", "BNR filename format")
    check(file_sha256(image), bnr["image_sha256"], "BNR retail image SHA256")
    fog_scope = json.loads(LEVEL_SCOPE.read_text())
    check(bnr["image_sha256"], fog_scope["image_sha256"], "BNR FOG image fingerprint")
    disc = Disc(image)
    inventory = {row["path"]: row for row in disc.inventory()}
    shared = {row["name"]: row for row in match_shared.load_manifest()["functions"]}
    sdk = {(row["symbol"], int(row["address"], 16)): row
           for row in match_sdk.load_manifest()["functions"]}
    initialized = {row["name"]: row for row in data_objects()["objects"]}
    references = bnr.get("main_references", {})
    for symbol, proof in references.items():
        verify_main_reference(symbol, proof, shared, native)
    init_owner = None
    if any("init_call" in row for module in modules for row in module.get("functions", [])):
        init_owner = verify_init_runtime(disc, inventory, native, shared, dispatcher,
                                         bnr.get("init_references", {}))
    if any("parts_callback" in row for module in modules for row in module.get("functions", [])):
        parts_address = verify_parts_consumer(native, shared["ObjectHierarchialPartsProcessing"])
    sys.path.insert(0, str(ROOT / "docs/formats/tools"))
    from hog import parse

    for module in modules:
        rows = module.get("functions", [])
        if "indexed_s7" in module:
            verify_class_descriptor(module, module["descriptor_sha256"], native, 0x8010F0F0)
        elif not rows:
            continue
        by_name = {row["name"]: row for row in rows}
        is_remnant = remnant(module)
        if not is_remnant:
            # A remnant has no SF3 class: SCUS_946.40 holds no class name, descriptor or dispatcher
            # kind for it, so only the packed placement and the byte-identical rebuild are checked.
            check(native(int(module["class_name_address"], 16), len(module["id"]) + 1),
                  module["id"].encode("ascii") + b"\0", "BNR module class name")
        if not module["placements"]:
            raise ValueError(f"No native BNR container placement: {module['name']}")
        for placement in module["placements"]:
            file = inventory[placement["fog_path"]]
            check(file["lba"], placement["fog_lba"], "BNR FOG LBA")
            fog = disc.read(file["lba"], file["size"])
            _, entries = records_from_fog(fog, fog_scope)
            name, start, count = entries[2]
            check((name, start), ("DLF.RFF", placement["dlf_record_sector"]), "BNR DLF entry")
            dlf = fog[start * 2048:(start + count) * 2048]
            start, size = struct.unpack_from("<II", dlf, 0x6C)
            check(start, placement["dlf_chunk_offset"], "DLF BNR HOG offset")
            if start + size > len(dlf):
                raise ValueError("BNR HOG exceeds DLF extent")
            _, blocks = parse(dlf[start:start + size])
            matches = [block for block in blocks if block[0] == module["name"]]
            check(len(matches), 1, "BNR named HOG block count")
            _, offset, size = matches[0]
            check((start + offset, size),
                  (placement["offset_in_dlf"], module["file_size"]), "BNR HOG block extent")
            payload = dlf[start + offset:start + offset + size]
            check(sha256(payload), module["file_sha256"], "BNR packed module SHA256")
            code_end = int(module["code"]["end"], 16)
            if "indexed_s7" in module:
                verify_indexed_s7(module, payload)
                verify_index_sources(module, payload, native, shared, init_owner)
            if is_remnant:
                bodies = {}
                for row in rows:
                    remnant_base_offsets(row, code_end, len(payload))
                    body = payload[row["file_offset"]:row["file_offset"] + row["size"]]
                    verify_remnant_body(row, body, local_call_targets(row, by_name, code_end))
                    bodies[row["name"]] = body
                verify_remnant_payload(module, bodies)
                continue
            for row in rows:
                start = row["file_offset"]
                module_data_offsets(row, code_end, len(payload), by_name, module)
                verify_body(row, payload[start:start + row["size"]],
                            local_call_targets(row, by_name, code_end))
                if "timer_registrar" in row:
                    verify_timer_entry(row, by_name.get(row["timer_registrar"]), payload, code_end)
                elif "parts_callback" in row:
                    verify_parts_callback(row, payload, code_end, parts_address)
                elif "init_call" in row or row["file_offset"] == 0:
                    verify_dispatch_entry(module, row, native, init_owner, payload)
                else:
                    verify_relative_entry(row, payload, code_end)
                for symbol in row["call_sites"]:
                    address = int(row["linker_symbols"][symbol], 16)
                    reference = shared.get(symbol) or references.get(symbol)
                    if reference is None:
                        reference = sdk[(symbol, address)]
                    check(int(reference["address"], 16), address, "BNR MAIN reference entry")
                    check(sha256(native(address, reference["size"])),
                          reference["target_sha256"], "BNR MAIN reference SHA256")
                for symbol in row.get("main_code_addresses", {}):
                    address, _ = owned_body(native, shared[symbol])
                    check(address, int(row["linker_symbols"][symbol], 16), "BNR MAIN code address")
                for symbol, sites in row.get("main_initialized_accesses", {}).items():
                    owner = initialized[symbol]
                    address = int(row["linker_symbols"][symbol], 16)
                    for kind, _, _ in sites:
                        width = {"load_byte": 1, "store_byte": 1, "store_halfword": 2}.get(kind)
                        if (width is None or owner["section"] != "sdata"
                                or int(owner["address"], 16) != address or owner["size"] != width):
                            raise ValueError(f"Invalid BNR initialized MAIN owner: {symbol}")
                    check(sha256(native(address, owner["size"])), owner["target_sha256"],
                          "BNR initialized MAIN object SHA256")
                for symbol, evidence in row.get("main_initialized_field_accesses", {}).items():
                    size, _ = initialized_record(symbol, evidence)
                    verify_initialized_record_owners(symbol, int(row["linker_symbols"][symbol], 16), size,
                                                     initialized.values(), native)
                for field in ("main_indexed_word_loads", "main_word_addresses", "main_word_loads"):
                    for symbol, evidence in row.get(field, {}).items():
                        address = int(row["linker_symbols"][symbol], 16)
                        check(sha256(native(address, 4)), evidence["first_word_sha256"],
                              "BNR MAIN initialized word SHA256")
    print("Verified packed BNR module placements, MAIN dispatch, and native function references.")


# Remnant modules: a BNR file that is byte-identical to another game's module (OBJ_SCEN.BNR is the SF2
# module unchanged; SCUS_946.40 has no OBJ_SCEN class). Its absolute references are that game's
# addresses and mean nothing in SF3: they are listed per site and checked word for word, and are
# never bound to SF3 symbols. The whole code payload must rebuild byte-identical.
REMNANTS = {"SF2 OBJ_SCEN.BNR"}
FOREIGN_LOWER = {0x09, 0x20, 0x21, 0x23, 0x24, 0x25, 0x28, 0x29, 0x2B}


def remnant(module):
    origin = module.get("remnant_of")
    if origin is None:
        return False
    if origin not in REMNANTS or module.get("remnant_payload_sha256") != module["file_sha256"]:
        raise ValueError(f"Invalid BNR remnant declaration: {module['name']}")
    return True


def remnant_base_offsets(row, code_end, file_size):
    offsets = row.get("module_base_symbols", {})
    reserved = set(row["linker_symbols"]) | set(row.get("local_call_sites", {})) | {"_gp"}
    for symbol, offset in offsets.items():
        if (symbol in reserved or type(offset) is not int
                or not code_end <= offset < min(file_size, 0x8000)):
            raise ValueError(f"Invalid BNR remnant module symbol: {symbol}")
    return offsets


def foreign_sites(row):
    """{site: (kind, address, partner)} for every declared foreign reference of a remnant row."""
    references = row.get("foreign_references", {})
    if set(references) != set(row["linker_symbols"]):
        raise ValueError("BNR remnant symbols must all be declared foreign references")
    expected = {}
    for symbol, entry in references.items():
        address = int(entry["address"], 16)
        if (set(entry) != {"address", "sites"} or int(row["linker_symbols"][symbol], 16) != address
                or not 0x80000000 <= address < 0x80200000 or not entry["sites"]):
            raise ValueError(f"Invalid BNR foreign reference: {symbol}")
        for site in entry["sites"]:
            if isinstance(site, int):
                pairs = [(site, ("call", address, None))]
            elif isinstance(site, list) and len(site) == 2 and all(type(v) is int for v in site):
                pairs = [(site[0], ("hi", address, site[1])), (site[1], ("lo", address, site[0]))]
            else:
                raise ValueError(f"Invalid BNR foreign reference site: {symbol}")
            for offset, value in pairs:
                if offset in expected or offset & 3 or offset < 0:
                    raise ValueError(f"Duplicate or invalid BNR foreign site: {offset:#x}")
                expected[offset] = value
    return expected


def verify_remnant_body(row, body, local_targets=None):
    """Body hash, every foreign site word for word, and no undeclared absolute call or MAIN-range HI16."""
    check(len(body), row["size"], "BNR body length")
    check(sha256(body), row["target_sha256"], "BNR body SHA256")
    expected = foreign_sites(row)
    local_sites = row.get("local_call_sites", {})
    local_targets = local_targets or {}
    check(set(local_sites), set(local_targets), "BNR named local call bindings")
    local_calls = {site: local_targets[symbol] for symbol, sites in local_sites.items() for site in sites}
    for offset, (kind, address, partner) in expected.items():
        instruction = word(body, offset)
        if kind == "call":
            check(instruction, direct_call(address), "BNR foreign call")
        elif kind == "hi":
            lower = word(body, partner)
            if (instruction >> 21 != 0x0F << 5 or (instruction >> 16) & 31 != (lower >> 21) & 31
                    or not offset < partner or lower >> 26 not in FOREIGN_LOWER):
                raise ValueError(f"Invalid BNR foreign address pair at {offset:#x}")
            check(((instruction & 0xFFFF) << 16) + ((lower & 0xFFFF) ^ 0x8000) - 0x8000,
                  address, "BNR foreign address")
    for offset in range(0, len(body), 4):
        instruction = word(body, offset)
        opcode = instruction >> 26
        if offset in local_calls:
            check(instruction >> 16, 0x0411, "BNR local call opcode")
            check(branch_target(instruction, row["file_offset"] + offset), local_calls[offset],
                  "BNR local call target")
        elif opcode == 3:
            if expected.get(offset, ("",))[0] != "call":
                raise ValueError(f"Undeclared BNR remnant call at {offset:#x}")
        elif opcode == 0x0F and 0x8001 <= (instruction & 0xFFFF) <= 0x801F:
            if expected.get(offset, ("",))[0] != "hi":
                raise ValueError(f"Undeclared BNR remnant absolute address at {offset:#x}")
        elif opcode == 2 or (opcode == 0 and instruction & 63 in (8, 9) and instruction != 0x03E00008):
            raise ValueError(f"Unsupported BNR code transfer at {offset:#x}")
        elif opcode in (1, 4, 5, 6, 7) and not 0 <= branch_target(instruction, offset) < len(body):
            raise ValueError(f"BNR branch crosses function boundary at {offset:#x}")


def verify_remnant_payload(module, bodies):
    """The rows tile the code payload and rebuild it byte for byte."""
    rows = sorted(module["functions"], key=lambda row: row["file_offset"])
    cursor = int(module["code"]["start"], 16)
    for row in rows:
        check(row["file_offset"], cursor, "BNR remnant row tiling")
        cursor += row["size"]
    check(cursor, int(module["code"]["end"], 16), "BNR remnant code end")
    code = b"".join(bodies[row["name"]] for row in rows)
    check(sha256(code), module["code"]["sha256"], "BNR remnant code payload SHA256")
    for row in rows:
        check(row["incoming_sha256"], module["code"]["sha256"], "BNR remnant row incoming fingerprint")


def build_remnant(module, build_root):
    manifest = match_shared.load_manifest()
    rows = module["functions"]
    by_name = {row["name"]: row for row in rows}
    code_end = int(module["code"]["end"], 16)
    targets = {row["name"]: local_call_targets(row, by_name, code_end) for row in rows}
    primary = build_root / module["id"]
    for index, base in reversed(list(enumerate(LINK_BASES))):
        output = primary if index == 0 else primary / "relocated"
        # Rows sharing one source file are built together, so they share one symbol and flag set.
        groups = {}
        for row in rows:
            offsets = remnant_base_offsets(row, code_end, module["file_size"])
            group = groups.setdefault(row["source_path"], dict(symbols={}, local={}, offsets={}, flags=[]))
            for key, values in (("symbols", row["linker_symbols"]), ("local", targets[row["name"]]),
                                ("offsets", offsets)):
                for symbol, value in values.items():
                    if group[key].get(symbol, value) != value:
                        raise ValueError(f"Conflicting BNR remnant symbol: {symbol}")
                    group[key][symbol] = value
            group["flags"] += [flag for flag in row.get("assembler_flags", []) if flag not in group["flags"]]
        functions = []
        for row in rows:
            group = groups[row["source_path"]]
            symbols = dict(group["symbols"], _gp=f"0x{base:08X}",
                           **{symbol: f"0x{base + offset:08X}" for symbol, offset in group["local"].items()},
                           **{symbol: f"0x{base + offset:08X}" for symbol, offset in group["offsets"].items()})
            flags = list(group["flags"])
            if group["local"]:
                flags.append("--pic-local-calls=" + ",".join(sorted(group["local"])))
            if group["offsets"]:
                flags.append("--module-base-symbols=" + ",".join(sorted(group["offsets"])))
            functions.append(dict(row, address=f"0x{base + row['file_offset']:08X}", compiler="gcc-2.7.2-psx",
                                  linker_symbols=symbols, assembler_flags=flags,
                                  compiler_extra_flags=[*row.get("compiler_extra_flags", []), "-ffixed-$23"]))
        match_shared.compile_worker(dict(manifest, functions=functions), build_dir=output)
        bodies = {}
        for row in rows:
            body = function_bytes(output / Path(row["source_path"]).stem / "module.elf", row["name"])
            verify_remnant_body(row, body, targets[row["name"]])
            bodies[row["name"]] = body
        verify_remnant_payload(module, bodies)


def build_worker(modules, build_root=BUILD, word_sections=None, bss=None):
    bnr_overlay_units()
    manifest = match_shared.load_manifest()
    for module in modules:
        rows = module.get("functions", [])
        if not rows:
            continue
        if remnant(module):
            build_remnant(module, build_root)
            continue
        by_name = {row["name"]: row for row in rows}
        code_end = int(module["code"]["end"], 16)
        targets = {row["name"]: local_call_targets(row, by_name, code_end) for row in rows}
        primary = build_root / module["id"]
        for index, base in reversed(list(enumerate(LINK_BASES))):
            output = primary if index == 0 else primary / "relocated"
            functions = []
            for row in rows:
                function = dict(row, address=f"0x{base + row['file_offset']:08X}",
                                compiler="gcc-2.7.2-psx")
                local = targets[row["name"]]
                if local:
                    function["linker_symbols"] = dict(row["linker_symbols"], **{
                        symbol: f"0x{base + offset:08X}" for symbol, offset in local.items()
                    })
                    function["assembler_flags"] = [
                        *row.get("assembler_flags", []), "--pic-local-calls=" + ",".join(sorted(local))
                    ]
                offsets = module_data_offsets(row, code_end, module["file_size"], by_name, module)
                if offsets:
                    function["linker_symbols"] = dict(function["linker_symbols"], _gp=f"0x{base:08X}",
                        **{symbol: f"0x{base + offset:08X}" for symbol, offset in offsets.items()})
                    function["compiler_extra_flags"] = [*row.get("compiler_extra_flags", []), "-ffixed-$23"]
                    flags = list(function.get("assembler_flags", []))
                    if row.get("module_byte_loads"):
                        flags.append("--module-byte-loads=" + ",".join(sorted(row["module_byte_loads"])))
                    if row.get("module_byte_stores"):
                        flags.append("--module-byte-stores=" + ",".join(sorted(row["module_byte_stores"])))
                    references = set(row.get("module_word_references", {})) | set(row.get("module_callback_addresses", {}))
                    if references:
                        flags.append("--module-word-references=" + ",".join(sorted(references)))
                    if row.get("module_indexed_references"):
                        flags.append("--module-indexed-references="
                                     + ",".join(sorted(row["module_indexed_references"])))
                    function["assembler_flags"] = flags
                functions.append(function)
            match_shared.compile_worker(dict(manifest, functions=functions), build_dir=output)
            for row in rows:
                stem = Path(row["source_path"]).stem
                body = function_bytes(output / stem / "module.elf", row["name"])
                verify_body(row, body, targets[row["name"]], word_sections, bss)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path)
    parser.add_argument("--target-exe", type=Path)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    if bool(args.image) != bool(args.target_exe):
        parser.error("--image and --target-exe must be supplied together")
    modules = bnr_modules()
    if args.image:
        verify_originals(modules, args.image, args.target_exe)
    if args.worker:
        build_worker(modules)
    else:
        bootstrap()
        if os.name == "nt":
            linux_run(["python3", "tools/match_bnr_modules.py", "--worker"])
        else:
            build_worker(modules)


if __name__ == "__main__":
    main()
