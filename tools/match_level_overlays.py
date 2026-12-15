"""Rebuild retail FOG level C; actual input checks require both image and EXE."""

import argparse
import hashlib
import json
import os
import struct
from pathlib import Path

import data_progress
import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run
from overlay_progress import level_functions, level_modules
from verify_level_overlays import verify as verify_level_inputs


def digest(data):
    return hashlib.sha256(data).hexdigest()


def verify_function_bindings(row, body):
    if len(body) != row["size"] or digest(body) != row["target_sha256"]:
        raise ValueError("Original complete level function fingerprint changed")
    if row.get("expanded_div_offset") is not None:
        words = struct.unpack_from("<11I", body, row["expanded_div_offset"])
        dividend, divisor = (words[0] >> 21) & 31, (words[0] >> 16) & 31
        # ASPSX signed division includes both zero and INT_MIN / -1 checks.
        guards = (0x14000002 | divisor << 21, 0, 0x0007000D, 0x2401FFFF,
                  0x14010004 | divisor << 21, 0x3C018000,
                  0x14010002 | dividend << 21, 0, 0x0006000D)
        result_op = 0x12 if row.get("expanded_div_result") == "quotient" else 0x10
        if words[0] & 0xFC00FFFF != 0x1A or words[1:10] != guards or words[10] & ~0xF800 != result_op:
            raise ValueError("Native signed divide expansion changed")
    for name, sites in row["symbol_sites"].items():
        reference = row.get("function_references", {}).get(name)
        if reference is not None and reference.get("binding", "call") == "call":
            instruction = int.from_bytes(body[sites[0]:sites[0] + 4], "little")
            target = int(row["linker_symbols"][name], 16)
            if instruction != 0x0C000000 | ((target & 0x0FFFFFFF) >> 2):
                raise ValueError("Native level direct-call binding changed")
            continue
        upper = int.from_bytes(body[sites[0]:sites[0] + 4], "little")
        store = int.from_bytes(body[sites[-1]:sites[-1] + 4], "little")
        if len(sites) == 3:
            add = int.from_bytes(body[sites[1]:sites[1] + 4], "little")
            base, index = (upper >> 16) & 31, (add >> 16) & 31
            if (not base or not index or index == base
                    or add != (base << 21 | index << 16 | base << 11 | 0x21)):
                raise ValueError("Native indexed read requires addu base, base, index")
        low = store & 0xFFFF
        low = low - 0x10000 if low & 0x8000 else low
        address = ((upper & 0xFFFF) << 16) + low
        if reference is not None or name in row.get("data_address_views", {}):
            register = (upper >> 16) & 31
            if (upper >> 26 != 15 or (upper >> 21) & 31 or not register or store >> 26 != 9
                    or (store >> 21) & 31 != register or (store >> 16) & 31 != register
                    or address != int(row["linker_symbols"][name], 16)):
                raise ValueError("Native level address binding changed")
            continue
        writes = row.get("minimum_write_bytes", {})
        reads = row.get("minimum_read_bytes", {})
        widths = {40: 1, 41: 2, 43: 4} if name in writes else {32: 1, 36: 1, 33: 2, 37: 2, 35: 4}
        minimum = (writes if name in writes else reads)[name]
        if (upper >> 26 != 15 or (upper >> 21) & 31
                or (upper >> 16) & 31 != (store >> 21) & 31
                or widths.get(store >> 26) != minimum
                or address != int(row["linker_symbols"][name], 16)):
            raise ValueError("Native level data-store binding changed")


def verify_function_references(row, module_payload, native, init=b""):
    for reference in row.get("function_references", {}).values():
        if "module" in reference:
            if reference["module"] == "INIT.OVL":
                payload = init
            elif reference["module"] == row["module"]:
                payload = module_payload
            else:
                raise ValueError("Level callee belongs to a different module image")
            start = reference["file_offset"]
            code = payload[start:start + reference["size"]]
        else:
            code = native(int(reference["address"], 16), reference["size"])
        if len(code) != reference["size"] or digest(code) != reference["sha256"]:
            raise ValueError("Whole native level callee reference changed")


def verify_init_entry(row, init, base):
    offset = row.get("init_entry_word_offset")
    if offset is not None and (offset + 4 > len(init)
                               or struct.unpack_from("<I", init, offset)[0] != base + row["file_offset"]):
        raise ValueError("INIT level entry pointer changed")


def verify_init_callbacks(manifest, init, base, banks):
    evidence = manifest["runtime_evidence"]
    table = evidence["init_callback_table_offset"]
    functions = {row["name"]: row for row in manifest["functions"]}
    seen = set()
    if table < 0 or table + 4 * len(banks) > len(init):
        raise ValueError("INIT level callback table is out of bounds")
    for name, slots in evidence["init_callback_slots"].items():
        row = functions.get(name)
        if row is None:
            raise ValueError(f"Unknown INIT level callback {name}")
        for slot in slots:
            if type(slot) is not int or not 0 <= slot < len(banks) or slot in seen:
                raise ValueError(f"Invalid or duplicate INIT level callback slot {slot}")
            pointer, = struct.unpack_from("<I", init, table + slot * 4)
            if banks[slot] != row["module"] or pointer != base + row["file_offset"]:
                raise ValueError(f"INIT level callback slot {slot} does not select {name} in {banks[slot]}")
            seen.add(slot)
    if len(seen) != len(banks):
        raise ValueError("INIT level callback slots do not cover the level banks")


def verify_africa2_dispatch_class(path, module, entries, fog):
    """Class 112 is a MAIN table slot, but its owner is only the AFRICA2 image."""
    record, sector, count = entries[2]
    dlf = fog[sector * 2048:(sector + count) * 2048]
    perm_hog, _, _, world_start = struct.unpack_from("<4I", dlf)
    if record != "DLF.RFF" or not 0 < world_start < perm_hog <= len(dlf):
        raise ValueError(f"{path}: invalid DLF world extent")
    world = dlf[world_start:perm_hog]
    _, _, object_count, model_count, _, _, _, model_start, object_start, *_ = struct.unpack_from("<12I", world)
    if not 0x30 <= model_start <= model_start + 20 * model_count == object_start <= len(world) - 76 * object_count:
        raise ValueError(f"{path}: invalid SF3 model or object tables")
    boulders = {}
    for index in range(model_count):
        row = model_start + 20 * index
        if struct.unpack_from("<H", world, row)[0] == 112:
            name, = struct.unpack_from("<I", world, row + 4)
            boulders[index] = world[name:world.index(b"\0", name)]
    if module != "AFRICA2.OVL":
        if boulders:
            raise ValueError(f"{path}: competing owner of MAIN dispatch class 112")
        return
    expected = [b"BOULD.TMD", b"BOULDB.TMD", b"BOULDC.TMD"]
    models_in_use = {struct.unpack_from("<I", world, object_start + 76 * index)[0]
                     for index in range(object_count)}
    if sorted(boulders.values()) != sorted(expected) or not boulders.keys() <= models_in_use:
        raise ValueError(f"{path}: class 112 does not select all three packed AFRICA2 boulders")


def verify_originals(manifest, image, target):
    from verify_init_objects import placement_checks

    evidence = manifest["runtime_evidence"]
    exe = target.read_bytes()
    init = (target.parent / "BIN/INIT.OVL").read_bytes()
    if digest(exe) != evidence["retail_executable_sha256"] or digest(init) != evidence["init_file_sha256"]:
        raise ValueError("Level loader executable or INIT fingerprint changed")

    def native(address, size):
        offset = address - int.from_bytes(exe[0x18:0x1C], "little") + 2048
        return exe[offset:offset + size]

    def word(address):
        return int.from_bytes(native(address, 4), "little")

    def string(data, offset):
        return data[offset:data.index(b"\0", offset, offset + 256)].decode("ascii")

    shared = match_shared.load_manifest()
    caller = next(row for row in shared["functions"] if row["name"] == evidence["canonical_caller"])
    if digest(native(int(caller["address"], 16), caller["size"])) != evidence["canonical_caller_sha256"]:
        raise ValueError("Canonical level caller changed")
    init_base = int(evidence["init_load_address"], 16)
    base = int(manifest["runtime_load_address"], 16)
    symbols = caller["linker_symbols"]
    if (int(symbols["sf3_heap_origin"], 16) != init_base
            or string(exe, int(symbols["sf3_change_overlay_name"], 16)
                      - int.from_bytes(exe[0x18:0x1C], "little") + 2048) != "INIT.OVL"):
        raise ValueError("Canonical caller no longer binds INIT at its load base")
    for reference in evidence["native_references"]:
        if digest(native(int(reference["address"], 16), reference["size"])) != reference["sha256"]:
            raise ValueError("Native level load/copy reference changed")
    loader = int(symbols["SysLoadOverlay"], 16)
    for offset in evidence["init_loader_call_offsets"]:
        instruction, delay = struct.unpack_from("<II", init, offset)
        preceding = struct.unpack_from("<9I", init, offset - 36)
        if (instruction != 0x0C000000 | ((loader & 0x0FFFFFFF) >> 2)
                or delay != 0x24060001
                or 0x3C058015 not in preceding or 0x24A50950 not in preceding):
            raise ValueError("INIT level-loader call arguments changed")
    if base != 0x80150950 or string(init, evidence["init_name_format_offset"]) != "%s.OVL":
        raise ValueError("Level load base or filename format changed")
    scope = json.loads((ROOT / "config/level_overlay_scope.json").read_text())
    placements = {row["fog_path"]: row for row in scope["placements"]}
    banks = []
    paths = []
    for index in range(39):
        pointer = struct.unpack_from("<I", init, evidence["init_level_name_table_offset"] + index * 4)[0]
        module = string(init, pointer - init_base) + ".OVL"
        level_pointer = word(int(symbols["sf3_level_names"], 16) + index * 4)
        name = string(exe, level_pointer - int.from_bytes(exe[0x18:0x1C], "little") + 2048)
        directory = "FOG" if index < 19 else "FOG2"
        path = f"{directory}/{name}.FOG"
        if placements.get(path, {}).get("name") != module:
            raise ValueError(f"{path}: level name no longer selects the verified FOG module")
        banks.append(module)
        paths.append(path)

    observe, finish = placement_checks(init, native, paths)

    def verify_objects(path, module, entries, fog):
        verify_africa2_dispatch_class(path, module, entries, fog)
        observe(path, module, entries, fog)

    verify_level_inputs(image, ROOT / "local/level_overlays", verify_objects)
    finish()
    verify_init_callbacks(manifest, init, base, banks)
    dispatch = next(obj for obj in data_progress.data_objects()["objects"]
                    if obj["name"] == "gDispatchFunctions")
    dispatch_words = native(int(dispatch["address"], 16), dispatch["size"])
    if digest(dispatch_words) != dispatch["target_sha256"]:
        raise ValueError("Native MAIN object dispatch table changed")
    for row in manifest["functions"]:
        data = (ROOT / "local/level_overlays" / row["module"]).read_bytes()
        verify_init_entry(row, init, base)
        if "main_dispatch_class" in row:
            index = row["main_dispatch_class"]
            if (type(index) is not int or not 0 <= index < len(dispatch_words) // 4
                    or struct.unpack_from("<I", dispatch_words, index * 4)[0] != base + row["file_offset"]):
                raise ValueError("MAIN object class dispatch entry changed")
        verify_function_references(row, data, native, init)
        body = data[row["file_offset"]:row["file_offset"] + row["size"]]
        verify_function_bindings(row, body)
    print("Actual image, 39 FOG/FOG2 callback selections, runtime load chain and complete C bodies verified.")


def build_worker(manifest):
    for module in level_modules():
        rows = [row for row in manifest["functions"] if row["module"] == module["name"]]
        if not rows:
            continue
        functions = [dict(row, address=f"0x{int(manifest['runtime_load_address'], 16) + row['file_offset']:08X}")
                     for row in rows]
        match_shared.BUILD = ROOT / "local/build/level_overlays" / Path(module["name"]).stem
        match_shared.compile_worker(dict(match_shared.load_manifest(),
                                         version=manifest["version"], functions=functions))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path)
    parser.add_argument("--target-exe", type=Path)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    if bool(args.image) != bool(args.target_exe):
        parser.error("--image and --target-exe must be supplied together")
    manifest = level_functions()
    if args.image:
        verify_originals(manifest, args.image, args.target_exe)
    if args.worker:
        build_worker(manifest)
        return
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_level_overlays.py", "--worker"])
    else:
        build_worker(manifest)


if __name__ == "__main__":
    main()
