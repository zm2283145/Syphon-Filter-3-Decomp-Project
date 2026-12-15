"""Check the US INIT object links and pickup indices used by the retail constructors."""
import json
import struct
import sys

import match_bnr_modules as bnr
from verify_level_overlays import SCOPE, check, sha256

CONFIG = SCOPE.parent

LEVEL = "FOG/AFGHAN3.FOG"
INIT_BASE = 0x8015E978
TANK = {
    # id: (model, class, mode, link, model stem)
    26: (11, 96, 1, 28, "TANKBASE"),
    27: (12, 35, 0, -1, "TANKGUN"),
    28: (13, 35, 0, 27, "TANKTURT"),
}


def config(name):
    return json.loads((CONFIG / (name + ".json")).read_text(encoding="utf-8"))


def word(buf, off):
    return struct.unpack_from("<I", buf, off)[0]


def cstring(buf, off):
    if not 0 <= off < len(buf):
        raise ValueError("String offset outside data")
    return buf[off:buf.index(b"\0", off)].decode("ascii")


def verify_init(init, native):
    scope = config("overlay_code_scope")
    rows = {r["name"]: r for r in scope["credited_exact_c"] if r["file"] == "BIN/INIT.OVL"}
    for name, start in {
        "PICKUPObjInit": 0x89C4, "InitFunction_08534": 0x8534, "InitFunction_05CAC": 0x5CAC,
        "LevelLoadWorldBin": 0x524, "LevelCreateGOBJ": 0x31F8, "InitFunction_036F8": 0x36F8,
        "AllocateGOBJ": 0x3D18, "InitFunction_0479C": 0x479C,
        "FinishSettingUpGameObjects": 0x5738, "LevelSpecificInit": 0x5894,
        "GENObjInit": 0x7248, "VEHICLEObjInit": 0x96BC, "iFinishGobjInit": 0x9924,
    }.items():
        row = rows[name]
        check(int(row["file_offset"], 16), start, name + " file offset")
        check(sha256(init[start:start + row["size"]]), row["target_sha256"], name + " body")

    def ins(offset, *expected):
        actual = struct.unpack_from("<%dI" % len(expected), init, offset)
        check(actual, expected, "INIT +%04X" % offset)

    for pc, name in {
        0x4DEC: "LevelLoadWorldBin", 0x508C: "AllocateGOBJ", 0x5094: "LevelSpecificInit",
        0x509C: "InitFunction_036F8", 0x5124: "LevelSpecificInit", 0x5A14: "FinishSettingUpGameObjects",
        0x57E4: "iFinishGobjInit", 0x7268: "LevelCreateGOBJ", 0x96D8: "LevelCreateGOBJ",
    }.items():
        ins(pc, bnr.direct_call(INIT_BASE + int(rows[name]["file_offset"], 16)))

    main = {int(r["address"], 16): r for r in config("shared_functions")["functions"]}
    for address, name in {
        0x800AF538: "PICKUPObjDispatch", 0x800AE0F4: "PickupSetDataIDs",
        0x8002B608: "SysPostMessage", 0x8002E070: "LevelGameObjectIsInvisibleClass",
        0x8002DA48: "GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX",
        0x80099D14: "CobjAddBulletCollisionBoxGobj", 0x80099DC4: "CobjAddCollisionBoxGobj",
    }.items():
        row = main[address]
        check(row["name"], name, "MAIN callee")
        check(sha256(native(address, row["size"])), row["target_sha256"], name + " body")

    dispatch = main[0x800AF538]
    check(struct.unpack("<3I", native(0x8010F0F0 + 4*71, 12)),
          (int(dispatch["address"], 16),) * 3, "pickup classes")
    check(word(native(0x800AFA9C, 4), 0), bnr.direct_call(INIT_BASE + 0x89C4), "pickup constructor")

    # Relocate the path at +44, leaving the link at +48. The allocator uses the
    # model class halfword's low byte, not the pre-load object byte at +42.
    ins(0x6F4, 0x8C62002C)
    ins(0x704, 0xAC62002C)
    ins(0x3DE0, 0x94420000, 0x02002021, bnr.direct_call(0x8002E070), 0xA0A2002A)
    ins(0x3E40, 0xAC530034, 0xAC730000)
    for kind in (35, 96):
        # The invisible-class switch subtracts six. Both entries return zero.
        check(word(native(0x8010BE6C + (kind - 6)*4, 4), 0), 0x8002E0CC, "visible class")
    check(word(native(0x8002E0CC, 4), 0), 0x1021, "visible result")

    # Dispatch pass two covers classes other than 108. SysPostMessage receives
    # type 2, priority 5, sender FFFE, and the current object as receiver.
    ins(0x3C70, 0x2410006C, 0x00131400, 0x00023C03)
    ins(0x3C9C, 0x9042002A, 0, 0x1050000A, 0x26620001, 0x24040002, 0x24050005, 0x3406FFFE)
    ins(0x3CC4, bnr.direct_call(0x8002B608))
    ins(0x726C, 0xA2000026)  # GEN type byte reset on LevelCreateGOBJ call
    ins(0x7290, 0x24020023)
    ins(0x96EC, 0x24020007, 0xA2020026)  # vehicle type 7

    # On level 11 VEHICLEObjInit jumps over the ordinary zero store at +98D0.
    ins(0x9894, 0x3C038013, 0x8463E2C4, 0x2402000B, 0x1062000C, 0)
    ins(0x98D0, 0xAC600030)
    check(bnr.branch_target(word(init, 0x98A0), 0x98A0), 0x98D4, "preserved vehicle link")

    # Clear the optional per-object callback during mode 8. The level handler
    # is called through the table verified below, before the object finish pass.
    ins(0x5098, 0x24040008)
    ins(0x58E4, 0x3C018012, 0xAC2022A8)
    ins(0x59E4, 0x3C028013, 0x8442E2C4, 0, 0x00021080, 0x3C018016, 0x00220821, 0x8C22E9C0)
    ins(0x5A0C, 0x0040F809)
    ins(0x57BC, 0x8C6322A8)
    ins(0x57C4, 0x9051002A, 0x8453004A)

    # kind 96, mode 1, level 11. A second link of -1 skips the s5 load.
    ins(0x99E0, 0x24020060)
    ins(0x99F4, 0x16820063)
    ins(0x9A24, 0x8603004A, 0x24020001, 0x14620055, 0x2402000B,
        0x3C038013, 0x8463E2C4, 0, 0x14620050, 0, 0x8E110030)
    ins(0x9A5C, 0x8C530000)
    ins(0x9AA4, 0x8E110030, 0x2402FFFF, 0x12220010)
    ins(0x9AC0, 0xA4312044, 0x00431021, 0x8C550000)
    ins(0x9AF0, 0x02A02021)
    ins(0x9B20, 0xAC400030, 0x96620002, 0x3C018012, 0xA4222042)
    for site, callee in ((0x9A80, 0x8002DA48), (0x9AD8, 0x8002DA48),
                         (0x9B30, 0x80099D14), (0x9B48, 0x80099DC4),
                         (0x9B5C, 0x80099D14), (0x9B74, 0x80099DC4)):
        ins(site, bnr.direct_call(callee))
    return rows


def verify_providers(dlf, sector, native, rows):
    modules = {m["name"]: m for m in config("bnr_module_scope")["modules"]}
    for kind, name, target in ((96, "OBJ_VEH.BNR", "VEHICLEObjInit"), (35, "OBJ_GEN.BNR", "GENObjInit")):
        module = modules[name]
        placement, = [p for p in module["placements"] if p["fog_path"] == LEVEL]
        check(placement["dlf_record_sector"], sector, name + " sector")
        offset = placement["offset_in_dlf"]
        data = dlf[offset:offset + module["file_size"]]
        check(sha256(data), module["file_sha256"], name + " packed body")
        row = module["functions"][0]
        check(row["file_offset"], 0, name + " dispatch offset")
        body = data[:row["size"]]
        check(sha256(body), row["target_sha256"], name + " dispatch body")
        kinds = bnr.verify_class_descriptor(module, row["incoming_sha256"], native, 0x8010F0F0)
        if kind not in kinds:
            raise ValueError(f"{name} is not the provider of class {kind}")
        bnr.verify_init_guard(row, body)
        call = row["init_call"]
        check(call["symbol"], target, "message 2 constructor")
        address = INIT_BASE + int(rows[target]["file_offset"], 16)
        check(word(body, call["site"]), bnr.direct_call(address), "packed constructor call")


def world_records(dlf):
    end, start = word(dlf, 0), word(dlf, 12)
    if not 0 < start < end <= len(dlf):
        raise ValueError("Bad DLF world extents")
    world = dlf[start:end]
    version, _, objects, models, _, _, _, model, obj, stop = struct.unpack_from("<10I", world)
    check(version, 0x990318, "world format")
    if not (0x30 <= model < obj == model + 20*models and obj + 76*objects <= stop <= len(world)):
        raise ValueError("Invalid model or object table")
    entries = []
    for i in range(objects):
        pos = obj + 76*i
        idx = word(world, pos)
        if idx >= models:
            raise ValueError("Invalid model index")
        info = model + 20*idx
        kind = world[info]
        mode, = struct.unpack_from("<h", world, pos + 74)
        link, = struct.unpack_from("<i", world, pos + 48)
        entries.append((idx, kind, mode, link, cstring(world, word(world, info + 4))))
    return entries


def verify_tank(dlf, objects, init):
    check(len(objects), 52, "AFGHAN3 placement count")
    incoming = [(i, obj[3]) for i, obj in enumerate(objects) if obj[3] in TANK]
    check(incoming, [(26, 28), (28, 27)], "other incoming links to chain")
    for i, (index, kind, mode, link, name) in TANK.items():
        check(objects[i], (index, kind, mode, link, name + ".TMD"), f"object {i}")
    # INIT tries the three extensions in this order. Confirm real EMD payloads,
    # rather than accepting the loader's missing-model fallback.
    extensions = [cstring(init, off) for off in (0x1EC, 0x1F4, 0x1FC)]
    check(extensions, [".GMD", ".HMD", ".EMD"], "model lookup order")
    archive = dlf[word(dlf, 0):word(dlf, 4)]
    sys.path.insert(0, str(CONFIG.parent / "docs/formats/tools"))
    try:
        from hog import parse
    finally:
        sys.path.pop(0)
    _, entries = parse(archive)
    for _, _, _, _, name in TANK.values():
        matches = [(label, start, size) for label, start, size in entries
                   if label in [name + ext for ext in extensions]]
        if len(matches) != 1:
            raise ValueError(f"Missing or ambiguous model for {name}")
        label, start, size = matches[0]
        check(label, name + ".EMD", "actual packed model")
        if not 0 <= start < start + size <= len(archive):
            raise ValueError("Bad model block extent")


def pickup_indices(world, objects):
    """Kind 0x47 selects a model name from the 40-entry table initialized by WeaponInit."""
    offset = word(world, 32)
    ids = [world[offset + i * 76 + 36] & 63
           for i, (_, kind, _, _, _) in enumerate(objects) if kind == 0x47]
    if any(index >= 40 for index in ids):
        raise ValueError("Pickup model outside the 40-entry table")
    return ids


def placement_checks(init, native, paths):
    """Return checks for the authenticated per-FOG pass and the complete set."""
    rows = verify_init(init, native)
    check(paths[11], LEVEL, "level 11")
    check(word(init, 0x48 + 4*11), 0x80150978, "level 11 callback")
    seen = {}
    candidates = []
    pickups = []

    def observe(path, module, records, fog):
        name, sector, count = records[2]
        check(name, "DLF.RFF", "DLF entry")
        dlf = fog[sector*2048:(sector+count)*2048]
        objects = world_records(dlf)
        world = dlf[word(dlf, 12):word(dlf, 0)]
        # Compare the standalone and preloaded world tables used by both load paths.
        name, start, count = records[9]
        check(name, path.split("/")[-1][:-4] + ".BIN", "standalone world")
        standalone = fog[start*2048:(start+count)*2048]
        first, end = word(world, 28), word(world, 32) + len(objects) * 76
        if world[:52] != standalone[:52] or world[first:end] != standalone[first:end]:
            raise ValueError(f"{path}: world object tables differ")
        pickups.extend(pickup_indices(world, objects))
        if path in seen:
            raise ValueError("Duplicate placement")
        seen[path] = len(objects)
        for index, (_, kind, mode, link, _) in enumerate(objects):
            if (kind, mode) == (96, 1):
                candidates.append((path, index, link))
        if path == LEVEL:
            check(module, "GENERIC.OVL", "AFGHAN3 module")
            _, start, _ = next(r for r in records if r[0] == module)
            check(struct.unpack_from("<2I", fog, start*2048 + 0x28), (0x03E00008, 0), "level callback")
            verify_providers(dlf, sector, native, rows)
            verify_tank(dlf, objects, init)

    def finish():
        check(set(seen), set(paths), "coverage")
        check(sum(seen.values()), 6826, "object count")
        check((len(pickups), max(pickups, default=-1)), (55, 32), "pickup models")
        check(sorted(candidates), [(LEVEL, 26, 28), ("FOG/SENATE.FOG", 69, -1),
                                   ("FOG/SENATE.FOG", 70, -1)], "whole-disc class 96 mode 1")

    return observe, finish
