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
from data_progress import main_data_scope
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


def verify_bss_direct_access(body, sites, address, bss, kind):
    shapes = {"load_sbyte": (0x20, 1), "load_byte": (0x24, 1), "load_halfword": (0x21, 2), "load_word": (0x23, 4),
              "store_byte": (0x28, 1), "store_halfword": (0x29, 2), "store_word": (0x2B, 4)}
    if kind not in shapes:
        raise ValueError(f"Unknown BNR MAIN BSS access: {kind!r}")
    opcode, width = shapes[kind]
    upper_site, access_site = sites
    upper, access = (word(body, site) for site in sites)
    base = (upper >> 16) & 31
    if (access_site != upper_site + 4 or address & (width - 1)
            or not int(bss["start"], 16) <= address <= int(bss["end"], 16) - width
            or upper >> 26 != 15 or (upper >> 21) & 31 or not base
            or access >> 26 != opcode or ((access >> 21) & 31) != base
            or (kind == "load_word" and ((access >> 16) & 31) != base)):
        raise ValueError(f"Invalid BNR MAIN BSS {kind}")
    low = (access & 0x7FFF) - (access & 0x8000)
    check(((upper & 0xFFFF) << 16) + low, address, "BNR MAIN BSS access address")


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
    return (primary, alternate) if alternate else (primary,)


def verify_init_guard(row, body):
    init_call = row["init_call"]
    site, guard, message = (init_call[key] for key in ("site", "guard", "message"))
    branch, load = word(body, guard), word(body, message)
    test_register = (load >> 16) & 31
    inputs = {(branch >> 21) & 31, (branch >> 16) & 31}
    if (row["file_offset"] != 0 or not message < guard < site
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
    word(body, site + 4)
    return site


def module_byte_offsets(row, code_end, file_size):
    offsets = {}
    if row.get("module_byte_loads") and ("_gp" in row["linker_symbols"]
            or "_gp" in row.get("local_call_sites", {})):
        raise ValueError("BNR module byte loads require the module base as _gp")
    for symbol, entry in row.get("module_byte_loads", {}).items():
        offset = entry["offset"]
        if (not code_end <= offset < min(file_size, 0x8000)
                or symbol == "_gp" or symbol in row["linker_symbols"]
                or symbol in row.get("local_call_sites", {})):
            raise ValueError(f"Invalid BNR module byte: {symbol}")
        offsets[symbol] = offset
    return offsets


def verify_module_byte_loads(row, body):
    loads = row.get("module_byte_loads", {})
    if not loads:
        return
    expected = {}
    for symbol, entry in loads.items():
        if not entry["sites"]:
            raise ValueError(f"Missing BNR module byte site: {symbol}")
        for site in entry["sites"]:
            if (type(site) is not int or site in expected or site < 4 or site & 3
                    or word(body, site - 4) != 0):
                raise ValueError(f"Invalid BNR module byte relocation: {symbol}")
            expected[site] = entry["offset"]
    # LBU with S7 as base. The destination is checked by the whole-body hash.
    actual = {i: word(body, i) & 0xFFFF for i in range(0, len(body), 4)
              if word(body, i) >> 21 == ((0x24 << 5) | 23)}
    check(actual, expected, "BNR module byte loads")


def verify_body(row, body, local_targets=None):
    """Verify branches and explicitly bound code and data references."""
    check(len(body), row["size"], "BNR body length")
    check(sha256(body), row["target_sha256"], "BNR body SHA256")
    verify_module_byte_loads(row, body)
    stores = row.get("main_bss_word_stores", {})
    indexed = row.get("main_indexed_word_loads", {})
    addresses = row.get("main_word_addresses", {})
    loads = row.get("main_word_loads", {})
    bss_indexed = row.get("main_bss_indexed_word_loads", {})
    bss_direct = row.get("main_bss_direct_accesses", {})
    bss_addresses = row.get("main_bss_word_addresses", {})
    code_addresses = row.get("main_code_addresses", {})
    guarded_calls = init_calls(row)
    references = (row["call_sites"], stores, indexed, addresses, loads, bss_indexed, bss_direct,
                  bss_addresses, code_addresses, {call["symbol"] for call in guarded_calls})
    bindings = set().union(*references)
    check(bindings, set(row["linker_symbols"]), "BNR named symbol bindings")
    bss_value_and_address = set(bss_direct) & set(bss_addresses)
    if len(bindings) + len(bss_value_and_address) != sum(map(len, references)):
        raise ValueError("BNR symbol cannot bind more than one reference type")
    if stores or indexed or addresses or loads or bss_indexed or bss_direct or bss_addresses:
        scope = main_data_scope()
    if stores or bss_indexed or bss_direct or bss_addresses:
        start = scope["sections"][-1]["end"]
        bss = next(section for section in scope["excluded"] if section["start"] == start)
    if stores or bss_direct:
        accesses = {symbol: [["store_word", *sites]] for symbol, sites in stores.items()}
        accesses.update(bss_direct)
        used_sites = set()
        for symbol, entries in accesses.items():
            if not entries:
                raise ValueError(f"Missing BNR MAIN BSS access sites: {symbol}")
            address = int(row["linker_symbols"][symbol], 16)
            for kind, upper_site, access_site in entries:
                if access_site in used_sites:
                    raise ValueError(f"Duplicate BNR MAIN BSS access site: {access_site:#x}")
                verify_bss_direct_access(body, (upper_site, access_site), address, bss, kind)
                used_sites.add(access_site)
    for symbol, evidence in indexed.items():
        verify_indexed_word_load(body, evidence["sites"], int(row["linker_symbols"][symbol], 16),
                                 scope["sections"])
    for symbol, sites in bss_indexed.items():
        verify_indexed_word_load(body, sites, int(row["linker_symbols"][symbol], 16), (bss,))
    for symbol, sites in bss_addresses.items():
        verify_direct_word_reference(body, sites, int(row["linker_symbols"][symbol], 16),
                                     (bss,), 0x09)
    for entries, opcode in ((addresses, 0x09), (loads, 0x23)):
        for symbol, evidence in entries.items():
            sites = (evidence["sites"], *evidence.get("additional_sites", []))
            if len(set(map(tuple, sites))) != len(sites):
                raise ValueError(f"Duplicate BNR MAIN word reference sites: {symbol}")
            for site in sites:
                verify_direct_word_reference(body, site, int(row["linker_symbols"][symbol], 16),
                                             scope["sections"], opcode)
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


def verify_init_runtime(disc, inventory, native, shared, dispatcher):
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
    symbols = change_owner["linker_symbols"]
    _, change = owned_body(native, change_owner)
    init_name = int(symbols["sf3_change_overlay_name"], 16)
    loader = int(symbols["SysLoadOverlay"], 16)
    check(int(symbols["sf3_heap_origin"], 16), init_base, "BNR INIT load base")
    verify_direct_word_reference(change, (0xF4, 0xF8), init_name, main_data_scope()["sections"], 0x09)
    verify_direct_reference(change, (0xFC, 0x100), init_base, 0x09)
    check((word(change, 0x104), word(change, 0x108)), (direct_call(loader), 0x00003021),
          "BNR MAIN INIT load call")
    check(native(init_name, 9), b"INIT.OVL\0", "BNR MAIN INIT filename")
    entry = next(row for row in runtime["native_references"] if int(row["address"], 16) == loader)
    check(sha256(native(loader, entry["size"])), entry["sha256"], "BNR MAIN INIT loader SHA256")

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
          (0x24020005, 0x9047002A, 0x00071080, 0x3C018011, 0x8C23F0F0, 0x0060F809),
          "BNR MAIN priority-5 object dispatch")
    check(tuple(word(dispatcher, off) for off in (0x50, 0x80, 0x88, 0x98)),
          (0x26E60008, 0x8EE20000, 0x0040B821, 0x0040F809), "BNR relocation class and S7 entry")
    check(struct.unpack("<4I", native(0x80010000, 16)),
          (0x3C088003, 0x2508AA18, 0x01000008, 0), "BNR MAIN relocation trampoline")
    return init_owner


def verify_dispatch_entry(module, row, native, init_owner):
    stub = int(module["class_name_address"], 16) - 24
    table = native(0x8010F0F0, 256 * 4)
    kinds = [i for i in range(256) if word(table, i * 4) == stub]
    check(kinds, module["dispatch_kinds"], "BNR native object kinds")
    if not kinds:
        raise ValueError(f"No native BNR dispatcher kinds: {module['id']}")
    check(struct.unpack("<4I", native(stub, 16)),
          (0x3C088001, 0x35080000, 0x01002809, 0), "BNR class relocation stub")
    check(sha256(native(stub, 16 + 8 + len(module["id"]) + 1)), row["incoming_sha256"],
          "BNR class descriptor and stub SHA256")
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
    references = bnr.get("main_references", {})
    for symbol, proof in references.items():
        verify_main_reference(symbol, proof, shared, native)
    if any("init_call" in row for module in modules for row in module.get("functions", [])):
        init_owner = verify_init_runtime(disc, inventory, native, shared, dispatcher)
    if any("parts_callback" in row for module in modules for row in module.get("functions", [])):
        consumer = shared["ObjectHierarchialPartsProcessing"]
        parts_address = int(consumer["address"], 16)
        body = native(parts_address, consumer["size"])
        check(sha256(body), consumer["target_sha256"], "BNR MAIN part callback consumer SHA256")
        # A2 is carried in S8 and A3 in S5 to the indirect calls.
        check(tuple(word(body, site) for site in (32, 40, 220, 240, 316)),
              (0x00C0F021, 0x00E0A821, 0x03C0F809, 0x02A0F809, 0x02A0F809),
              "BNR MAIN part callback calls")
    sys.path.insert(0, str(ROOT / "docs/formats/tools"))
    from hog import parse

    for module in modules:
        rows = module.get("functions", [])
        if not rows:
            continue
        by_name = {row["name"]: row for row in rows}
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
            for row in rows:
                start = row["file_offset"]
                module_byte_offsets(row, code_end, len(payload))
                verify_body(row, payload[start:start + row["size"]],
                            local_call_targets(row, by_name, code_end))
                if "timer_registrar" in row:
                    verify_timer_entry(row, by_name.get(row["timer_registrar"]), payload, code_end)
                elif "parts_callback" in row:
                    verify_parts_callback(row, payload, code_end, parts_address)
                elif "init_call" in row:
                    verify_dispatch_entry(module, row, native, init_owner)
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
                for field in ("main_indexed_word_loads", "main_word_addresses", "main_word_loads"):
                    for symbol, evidence in row.get(field, {}).items():
                        address = int(row["linker_symbols"][symbol], 16)
                        check(sha256(native(address, 4)), evidence["first_word_sha256"],
                              "BNR MAIN initialized word SHA256")
    print("Verified packed BNR module placements, MAIN dispatch, and native function references.")


def build_worker(modules):
    bnr_overlay_units()
    manifest = match_shared.load_manifest()
    for module in modules:
        rows = module.get("functions", [])
        if not rows:
            continue
        by_name = {row["name"]: row for row in rows}
        code_end = int(module["code"]["end"], 16)
        targets = {row["name"]: local_call_targets(row, by_name, code_end) for row in rows}
        primary = BUILD / module["id"]
        for index, base in reversed(list(enumerate(LINK_BASES))):
            match_shared.BUILD = primary if index == 0 else primary / "relocated"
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
                offsets = module_byte_offsets(row, code_end, module["file_size"])
                if offsets:
                    function["linker_symbols"] = dict(function["linker_symbols"], _gp=f"0x{base:08X}",
                        **{symbol: f"0x{base + offset:08X}" for symbol, offset in offsets.items()})
                    function["compiler_extra_flags"] = [*row.get("compiler_extra_flags", []), "-ffixed-$23"]
                    function["assembler_flags"] = [
                        *function.get("assembler_flags", []), "--module-byte-loads=" + ",".join(sorted(offsets))
                    ]
                functions.append(function)
            match_shared.compile_worker(dict(manifest, functions=functions))
            for row in rows:
                stem = Path(row["source_path"]).stem
                body = function_bytes(match_shared.BUILD / stem / "module.elf", row["name"])
                verify_body(row, body, targets[row["name"]])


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
