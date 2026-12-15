"""Generate / verify per-build ByteMatch reports for the SF3 regional retail builds.

  --generate --analysis-root DIR --disc-root DIR [--version V]   local, needs game files and
      compiled ELFs under local/build/regional
  --build-bnr [--version V]                                rebuild both regional proof bases
  --verify [--version V]                                    CI, ROM-free

Categories per version: main_code (native code after verified exclusions, see
regional/versions.json), overlay_code (standalone BIN/*.OVL and unique FOG level
overlay code ranges mapped from the US scopes, plus authenticated object modules),
level_overlay_code, bnr_code, and one overlay_<name> category per file. Unrecovered code
stays in the denominator as target-only units. C and assembly are rebuilt in CI.
Original SDK objects are linked against authenticated inputs during generation.
Data categories cover MAIN, scripts, and mapped overlay data. Overlay
coordinates are file offsets, as in the US report.
"""
import argparse
import hashlib
import json
import os
import shutil
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import source_units  # noqa: E402
from bootstrap_matching import bootstrap, linux_run  # noqa: E402
from elf32 import function_bytes, write_text_elf  # noqa: E402
from bnr_inventory import OUTPUT as BNR_INVENTORY, report_payloads  # noqa: E402
from match_bnr_modules import (BNR_SCOPE, bnr_modules, build_worker, direct_call, init_calls, local_call_targets,
                               module_data_offsets, owned_body, verify_body, verify_class_descriptor,
                               verify_dispatch_entry, verify_index_sources, verify_indexed_s7, verify_init_chain, word,
                               verify_module_byte_accesses, verify_module_word_references,
                               verify_main_direct_access, verify_main_reference, verify_parts_callback,
                               verify_parts_consumer, verify_relative_entry, verify_timer_entry)  # noqa: E402
from match_shared import load_manifest  # noqa: E402
from match_sdk import load_manifest as sdk_manifest  # noqa: E402

REGIONAL = ROOT / "regional"
VERSIONS = REGIONAL / "versions.json"
PROGRESS = REGIONAL / "progress"
SCOPES = REGIONAL / "overlay_scopes.json"
BNR_MATCHES = REGIONAL / "bnr_matches.json"
BUILD = ROOT / "local/build/regional"
UNRECOVERED = "src/unrecovered/README.md"
PARTS_CONSUMER = "ObjectHierarchialPartsProcessing"
WORD_OWNERS = {"gGobjArray": "SysPostMessage", "gameObjectsInfo": "SysPostMessage",
               "mWaterSndData": "ObjectInitData", "gExploDir": "ObjectExplosion"}
BSS_OWNERS = {"gExeTick": "GameSysIsTime", "gPlayerInfo": "EGSDisplaySplitScreen",
              "sf_level_index_8012E2C4": "iPlayerRequestAction90",
              "sf3ObjParaMainWord8012243C": "NPCDeactivate",
              "gNotKilledByMovingObject": "ObjectInitData", "gLevelAlerted": "LevelCheckParametersForDeath",
              "gSneakFailObjID": "LevelCheckParametersForDeath",
              "gameObjectsModelInfo": "ObjectIDGetPosition", "D_80122400": "PlayerLandCASAnimCB",
              "D_80122578": "PlayerLandCASAnimCB",
              "mSndBankList": "SysStopSound",
              "gPlayer2Info": "iTargetProbLos", "particleInitFlag": "ParticlePoolAllocate",
              "gCameraArray": "EGSDisplayFogSort", "sf3SnowParticleGroup": "ParticleUpdate",
              "sf3SnowActive": "PlayerLandCASAnimCB"}
BSS_ALIASES = {"sf3SnowParticleGroup": "D_80122554", "sf3SnowActive": "D_80122578",
               "sf3ObjParaMainWord8012243C": "gParachuteSystemGobjID"}
# Keys identify storage, not gameplay names. In particular PARA's list is
# not the MAIN counter list despite a shared spelling in one US source.
PEER_BSS = {
    "OBJ_VEH.BNR": ("SF3ObjVehDestroyContact", "SF3ObjVehPostNearby", {"0x801223DC": "byte"}),
    "OBJ_LDET.BNR": ("SF3ObjLdetDispatch", "SF3ObjLdetTrigger",
                     {"0x801223BC": "word", "0x801223C8": "halfword", "0x801223F8": "byte"}),
    "OBJ_PARA.BNR": ("SF3ObjParaClearMainWords", "SF3ObjParaStop",
                     {"0x801223CC": "address", "0x80122394": "address"}),
}
FIXED_HELPERS = ("EGSMathFIXMul", "EGSMathFIXDiv")
PHYSICS_CALLERS = {
    "GTEMath_VectorNormal": "EGSDisplayRegisterDamage",
    "ratan2": "EGSGeometryINT_VectorGetAngleFromXZPlane",
    "memset": "iEGSDisplaySortScreenWashOut",
    "RotMatrixYXZ": "EGSFrameRotateYXZ",
    "ApplyMatrixLV": "EGSDisplayRegisterHMDDamage",
    "SquareRoot12": "EGSMath_VectorModulus",
    "OuterProduct12": "EGSDisplayRegisterDamage",
}
PHYSICS_TABLES = {
    "GTEMath_VectorNormal": ("_nrm_dat", (228,)),
    "ratan2": ("ratan_tbl", (188, 324)),
    "SquareRoot12": ("SQRT", (100,)),
    "RotMatrixYXZ": ("rcossin_tbl", (40, 80, 144, 184, 280, 332)),
}
PATH_DATA = ("mChuteStateFrames", "gObjPathScaleVector", "gExploShakeVector")
PATH_CALLS = {80: "LevelGetPathInfo", 100: "EGSAnimGetFrame", 124: "EGSFrameGetPosition",
              224: "EGSGeometryINT_GetDistancePointToPoint", 500: "PathSetPositionToPoint",
              560: "PathSetPositionToPoint", 584: "EGSFrameGetPosition",
              608: "EGSGeometryINT_GetDistancePointToPoint", 760: "GTEMath_VectorNormal",
              800: "EGSMathFIXMul", 844: "EGSMathFIXMul", 888: "EGSMathFIXMul",
              968: "EGSFrameSetOrientation", 976: "GameSysRequestMove"}
COLLISION_PAIR = ("CobjRemoveBulletCollisionBoxGobj", "CobjRemoveWindowGobj")
SHATTER = "ParticleGlassPaneWallShatter"
BOUNDED_HELPERS = {
    SHATTER: dict(caller="ParticleGlassPaneWall", call_offset=268,
                  preceding="particleMakeMask", following="ParticleGlassPaneWall"),
    "DamageGOBJ": dict(caller="PlayerKnifeTaserCAS", call_offset=160,
                       preceding="DamageShowObjectBulletHole", following="DamageDestroyImmediately"),
    "ObjectSetLightState": dict(caller="ObjectBlinkingLightUpdateForShow", call_offset=84,
                                preceding="ObjectGlassForceShatter", following="ObjectSetSectorLighting"),
}


import regional_data
import regional_sdk
import pal_movie
import pal_bnr
import pal_alignment
import inherited_scen
from pal_scope import exclusions


def sha(data):
    return hashlib.sha256(data).hexdigest()


def digest(version):
    """Binds a report to the regional inputs that define it (not to unrelated US work)."""
    h = hashlib.sha256()
    paths = [ROOT / "tools/source_units.py", VERSIONS, REGIONAL / "functions" / f"{version}.json",
             REGIONAL / "tools/match_regional.py", REGIONAL / "tools/report_regional.py",
             BNR_INVENTORY, REGIONAL / "disc_inventory.json", REGIONAL / "tools/bnr_inventory.py"]
    for extra in (REGIONAL / "sources.json", SCOPES, REGIONAL / "overlays" / f"{version}.json",
                  REGIONAL / "tools/match_regional_overlays.py", REGIONAL / "tools/overlay_scopes.py"):
        if extra.exists():
            paths.append(extra)
    info, = select([version])
    paths.extend(REGIONAL / "tools" / name for name in (
        "regional_data.py", "regional_sdk.py", "pal_main.py", "pal_scope.py"))
    paths.extend((REGIONAL / "tools/pal_overlay_data.py", REGIONAL / "overlay_data.json",
                  REGIONAL / "src/overlay/title_rdata_00008.c", REGIONAL / "src/overlay/title2_rdata_00008.c",
                  ROOT / "config/overlay_data_objects.json", ROOT / "tools/match_overlay_data.py"))
    paths.extend((REGIONAL / "tools/pal_alignment.py", ROOT / "tools/overlay_alignment.py",
                  REGIONAL / "overlay_sources.json", REGIONAL / "src/retail/menu_map_initializer.inc"))
    paths.extend(sorted({ROOT / r["source_path"] for r in overlay_ledger(info)["functions"]
                         if r["source_path"].startswith("regional/src/")}))
    paths.extend((REGIONAL / "tools/pal_bnr.py", pal_bnr.PINS, ROOT / "tools/inherited_scen.py",
                  ROOT / "config/inherited_scen.json"))
    paths.extend((REGIONAL / "tools/pal_movie.py", REGIONAL / "movie_sdk.json",
                  ROOT / "tools/sdk_tags.py", ROOT / "tools/match_overlay_sdk.py",
                  ROOT / "config/overlay_sdk_functions.json"))
    paths.extend((REGIONAL / "main_scope.json", REGIONAL / "sdk" / f"{version}.json",
                  REGIONAL / "scripts" / info["build"] / "scope.json",
                  REGIONAL / "main_data" / f"{version}.json"))
    paths.extend(ROOT / "tools" / name for name in (
        "match_data.py", "match_sdk.py", "level_script_asm.py", "level_scripts.py", "data_progress.py"))
    paths.extend(ROOT / "config" / name for name in (
        "sdk_functions.json", "main_code_exclusions.json", "main_data_scope.json",
        "level_script_scope.json", "data_objects.json"))
    paths.extend(sorted({ROOT / row["source_path"] for row in regional_data.definitions(info, report_scopes(info)[0])}))
    rows = regional_bnr_rows(info, report_scopes(info)[0])
    if rows:
        paths.extend([BNR_MATCHES, BNR_SCOPE, ROOT / "tools/match_bnr_modules.py"])
        shared = bnr_reference_rows()
        h.update(json.dumps(shared, sort_keys=True).encode())
        paths.extend(sorted({ROOT / row["source_path"] for row in rows}))
        paths.extend(ROOT / shared[name]["source_path"] for name in COLLISION_PAIR)
        h.update(json.dumps(rows, sort_keys=True).encode())
    for path in paths:
        h.update(path.relative_to(ROOT).as_posix().encode() + b"\0"
                 + bytes.fromhex(sha(path.read_bytes().replace(b"\r\n", b"\n"))))
    return h.hexdigest()


def select(selected):
    config = json.loads(VERSIONS.read_text())
    return [v for v in config["versions"] if not selected or v["version"] in selected]


def ledger_for(version):
    return json.loads((REGIONAL / "functions" / f"{version['version']}.json").read_text())


def overlay_ledger(version):
    path = REGIONAL / "overlays" / f"{version['version']}.json"
    return json.loads(path.read_text()) if path.exists() else {"functions": []}


def overlay_scope(version):
    if not SCOPES.exists():
        return []
    return json.loads(SCOPES.read_text())["versions"].get(version["version"], [])


def bnr_scopes(version, inventory):
    scopes, unknown, seen = [], [], set()
    for name, variants in sorted(inventory["modules"].items()):
        selected = [(digest, row) for digest, row in sorted(variants.items())
                    if version["build"] in row["placements"]]
        for digest, row in selected:
            if digest in seen:
                continue
            seen.add(digest)
            suffix = f"_{digest}" if len(selected) > 1 else ""
            if row["scope"] == "unknown":
                unknown.append({"file": name, "file_sha256": digest, "size": row["size"]})
                continue
            end = row["code_end"]
            if row["scope"] != "last_jr_ra_plus_delay" or not (8 <= end <= row["size"]) or end % 4:
                raise ValueError(f"{name}: invalid BNR code scope")
            scopes.append({"file": f"BNR/{name}{suffix}", "module": name, "file_sha256": digest,
                           "code_start": "0x0", "code_end": hex(end), "code_sha256": row["code_sha256"],
                           "category": f"overlay_{Path(name).stem.lower()}{suffix}"})
    return scopes, unknown


def report_scopes(version):
    scopes, unknown = bnr_scopes(version, json.loads(BNR_INVENTORY.read_bytes()))
    return overlay_scope(version) + scopes, unknown


def bnr_reference_rows():
    names = {*WORD_OWNERS.values(), *FIXED_HELPERS, "EGSMathFIX_VectorScaleToLength", PARTS_CONSUMER}
    names.update(BOUNDED_HELPERS)
    names.update(proof["caller"] for proof in BOUNDED_HELPERS.values())
    names.update(BSS_OWNERS.values())
    names.update((*COLLISION_PAIR, "NPCDeactivate", "CobjInit", "iCobjRemove"))
    names.update(("PathHandleEx", "GTEMath_VectorNormal"))
    names.add("iSysDisplayWindows")
    names.update(PHYSICS_CALLERS.values())
    shared = {r["name"]: r for r in load_manifest()["functions"] if r["name"] in names}
    objects = json.loads((ROOT / "config/data_objects.json").read_bytes())["objects"]
    shared.update({x["name"]: x for x in objects if x["name"] in PATH_DATA})
    tables = {name for name, _ in PHYSICS_TABLES.values()}
    shared.update({x["name"]: x for x in objects if x["name"] in tables})
    shared[SHATTER] = json.loads(BNR_SCOPE.read_bytes())["main_references"][SHATTER]
    init = json.loads((ROOT / "config/overlay_ovlb.json").read_bytes())
    shared["SNEAKFAILObjInit"], = [x for x in init["functions"] if x["name"] == "SNEAKFAILObjInit"]
    sdk = sdk_manifest()["functions"]
    for symbol in ("rand", *PHYSICS_CALLERS):
        if symbol == "GTEMath_VectorNormal":
            continue
        shared[symbol], = [r for r in sdk if r["symbol"] == symbol]
    return shared


def regional_bindings(providers, shared, init=()):
    """Use an independent matched MAIN caller to relocate each uncredited reference."""
    by_name = {p["name"]: p for p in providers}
    bindings = {}
    owners = dict.fromkeys(FIXED_HELPERS, "EGSMathFIX_VectorScaleToLength")
    owners.update({symbol: proof["caller"] for symbol, proof in BOUNDED_HELPERS.items()})
    owners["rand"] = "iSysDisplayWindows"
    owners.update(PHYSICS_CALLERS)
    owners[COLLISION_PAIR[0]] = "NPCDeactivate"
    owners["gCobjDummySector_Gobj"] = "CobjInit"
    for symbol, owner in {**WORD_OWNERS, **BSS_OWNERS, **owners}.items():
        us, pal = shared[owner], by_name[owner]
        label = BSS_ALIASES.get(symbol, symbol)
        old = us["linker_symbols"][label]
        address = pal["group_linker_symbols"][label]
        evidence = {p["group_linker_symbols"][label] for p in providers
                    if label in p.get("group_linker_symbols", {})}
        if (pal["us_address"] != us["address"] or pal["source_path"] != us["source_path"]
                or evidence != {address}
                or symbol in FIXED_HELPERS and not old == address == shared[symbol]["address"]
                or (symbol in BOUNDED_HELPERS or symbol in PHYSICS_CALLERS or symbol == "rand")
                and old != shared[symbol]["address"]):
            raise ValueError(f"Inconsistent BNR reference: {symbol}")
        bindings[symbol, old] = address
    # Both wrappers have the same relocation-masked shape. Require the owned
    # caller, both boundaries and independent full C links, not a scan order.
    bullet, window = COLLISION_PAIR
    before = by_name["CobjRemoveCollisionBoxGobj"]
    start = int(before["address"], 16) + before["size"]
    second = start + shared[bullet]["size"]
    if (int(bindings[bullet, shared[bullet]["address"]], 16) != start
            or second + shared[window]["size"] != int(by_name["CobjInit"]["address"], 16)
            or by_name["iCobjRemove"]["us_address"] != shared["iCobjRemove"]["address"]):
        raise ValueError("Inconsistent regional collision wrapper boundaries")
    bindings[window, shared[window]["address"]] = f"0x{second:08X}"
    before = by_name["PathObjectIsAtClosestPoint"]
    start = int(before["address"], 16) + before["size"]
    if start + shared["PathHandleEx"]["size"] != int(by_name["PlayerCASInit"]["address"], 16):
        raise ValueError("Invalid regional PathHandleEx boundaries")
    bindings["PathHandleEx", shared["PathHandleEx"]["address"]] = f"0x{start:08X}"
    anchor = shared["ObjectExplosion"]["linker_symbols"]["gExploDir"]
    address = int(bindings["gExploDir", anchor], 16)
    for name in reversed(PATH_DATA):
        item = shared[name]
        address -= item["size"]
        if int(item["address"], 16) + item["size"] != int(anchor, 16):
            raise ValueError("Noncontiguous path data evidence")
        anchor = item["address"]
        bindings[name, anchor] = f"0x{address:08X}"
    vector = shared["gObjPathScaleVector"]["address"]
    bindings["pathContext", vector] = bindings["gObjPathScaleVector", vector]
    frames = shared["mChuteStateFrames"]["address"]
    bindings["sf3ObjParaModeTable", frames] = bindings["mChuteStateFrames", frames]
    if init:
        owner = shared["SNEAKFAILObjInit"]
        pal, = [x for x in init if x["name"] == owner["name"] and x["file"] == owner["target_file"]
                and x["source_path"] == owner["source_path"] and x["us_file_offset"] == owner["target_file_offset"]]
        label = "InitGlobal_801222F0"
        bindings["InitGlobal_8011F5A0", owner["linker_symbols"][label]] = pal["group_linker_symbols"][label]
    return bindings


def peer_bss_bindings(module, functions, addresses):
    if not addresses:
        return {}
    writer, reader, expected = PEER_BSS[module]
    if (set(addresses) != set(expected) or len({int(a, 16) for a in addresses.values()}) != len(expected)
            or writer not in functions or reader not in functions):
        raise ValueError(f"Incomplete BNR storage pair: {module}")
    result = {}
    for name in (writer, reader):
        row = functions[name]
        symbols = {}
        for original, kind in expected.items():
            symbol, = [s for s, a in row["linker_symbols"].items() if a == original]
            if kind == "address":
                field = "main_bss_word_stores" if name == writer else "main_bss_word_addresses"
                valid = bool(row.get(field, {}).get(symbol))
            else:
                access = ("store_" if name == writer else "load_") + kind
                valid = any(op == access for op, _, _ in row["main_bss_direct_accesses"].get(symbol, []))
            if not valid:
                raise ValueError(f"Missing BNR storage witness: {name} {symbol}")
            symbols[symbol] = addresses[original]
        result[name] = symbols
    if module == "OBJ_PARA.BNR" and "SF3ObjParaResetMotion" in functions:
        row = functions["SF3ObjParaResetMotion"]
        label = "gCounterCallbackList"
        if row["linker_symbols"][label] != "0x80122394" or label not in row["main_bss_word_addresses"]:
            raise ValueError("Invalid PARA reset list")
        result[row["name"]] = {label: addresses["0x80122394"]}
    return result


def bnr_match_rows(scopes, allowlist, modules, providers=(), bindings=None, init=()):
    """Require independent MAIN bindings and credited local peers for every call."""
    main = {}
    for provider in providers:
        key = (provider["name"], provider["us_address"])
        if key in main:
            raise ValueError(f"Ambiguous regional MAIN provider: {key}")
        main[key] = provider["address"]
    by_name = {m["name"]: m for m in modules}
    init_targets = {}
    for item in init:
        if item["file"] == "BIN/INIT.OVL":
            key = item["name"], f"0x{0x8015E978 + int(item['us_file_offset'], 16):08X}"
            if key in init_targets:
                raise ValueError(f"Ambiguous regional INIT target: {key}")
            init_targets[key] = item["link_address"]
    rows = []
    for scope in scopes:
        module = scope.get("module")
        proof = allowlist.get(module)
        if not proof or scope["file_sha256"] not in proof["payloads"]:
            continue
        native = by_name[module]
        linked = proof.get("linked_sha256", {}).get(scope["file_sha256"], {})
        incoming = proof.get("parts_incoming_sha256", {}).get(scope["file_sha256"], {})
        timers = proof.get("timer_routes", {}).get(scope["file_sha256"], {})
        references = proof.get("main_reference_sha256", {}).get(scope["file_sha256"], {})
        names = [*proof["functions"], *linked]
        functions = {r["name"]: r for r in native["functions"] if r["name"] in names}
        peers = peer_bss_bindings(module, functions, proof.get("peer_bss", {}).get(scope["file_sha256"]))
        end = 0
        for row in sorted((functions[name] for name in names),
                          key=lambda r: r["file_offset"]):
            start = row["file_offset"]
            stop = start + row["size"]
            parts = bool(row.get("parts_callback"))
            timer = bool(row.get("timer_registrar"))
            dispatch = {c["symbol"] for c in init_calls(row)}
            storage = peers.get(row["name"], {})
            words = (set(row.get("main_word_loads", {})) | set(row.get("main_word_addresses", {}))
                     | set(row.get("main_indexed_word_loads", {})))
            bss = (set(row.get("main_bss_direct_accesses", {})) | set(row.get("main_bss_word_addresses", {}))
                   | set(row.get("main_bss_indexed_word_loads", {})) | set(row.get("main_bss_word_stores", {})))
            calls = set(row.get("call_sites", {}))
            if (start < end or start % 4 or row["size"] <= 0 or row["size"] % 4
                    or stop > int(scope["code_end"], 16)
                    or sum((parts, timer, bool(dispatch), bool(row.get("relative_entry_chain")))) != 1
                    or dispatch and (start != 0 or not native.get("dispatch_kinds"))
                    or parts != (row["name"] in incoming) or timer != (row["name"] in timers)
                    or not words.issubset({*WORD_OWNERS, "pathContext", "sf3ObjParaModeTable"})
                    or not (bss - storage.keys()).issubset({*BSS_OWNERS, "InitGlobal_8011F5A0"})
                    or "timer_data" in row and (not timer or row["timer_data"] != "null")
                    or (words | bss) & calls or set(row.get("linker_symbols", {})) != calls | words | bss | dispatch
                    or bool(parts or timer or dispatch or words or bss or calls or row.get("local_call_sites")) != (row["name"] in linked)
                    or any(value for key, value in row.items()
                           if key.startswith(("main_", "module_", "init_call", "timer_"))
                           and key not in ("main_word_loads", "main_word_addresses", "main_indexed_word_loads",
                                           "main_bss_direct_accesses", "main_bss_word_addresses",
                                           "main_bss_indexed_word_loads", "main_bss_word_stores",
                                           "timer_registrar", "timer_data", "init_call"))):
                raise ValueError(f"Unsupported regional BNR proof: {module} {row['name']}")
            if row["name"] in linked:
                if parts:
                    row = dict(row, incoming_sha256=incoming[row["name"]])
                if timer:
                    route = timers[row["name"]]
                    registrar, = [r for r in native["functions"] if r["name"] == row["timer_registrar"]]
                    data = set(registrar.get("main_word_loads", {})) | set(registrar.get("main_bss_direct_accesses", {}))
                    if (not registrar.get("relative_entry_chain")
                            or set(registrar["linker_symbols"]) != set(registrar["call_sites"]) | data
                            or registrar["file_offset"] + registrar["size"] > int(scope["code_end"], 16)):
                        raise ValueError(f"Unsupported regional timer registrar: {registrar['name']}")
                    # The registrar is evidence for entry, not a matched unit.
                    addresses = {n: (bindings if n in data else main)[n, a]
                                 for n, a in registrar["linker_symbols"].items()}
                    evidence = dict(registrar, linker_symbols=addresses, target_sha256=route["registrar_sha256"])
                    row = dict(row, incoming_sha256=route["incoming_sha256"], registrar=evidence)
                symbols = {}
                for symbol, us_address in row["linker_symbols"].items():
                    if symbol in storage:
                        symbols[symbol] = storage[symbol]
                        continue
                    if symbol in dispatch:
                        if (symbol, us_address) not in init_targets:
                            raise ValueError(f"Unverified regional INIT provider: {symbol} at {us_address}")
                        symbols[symbol] = init_targets[symbol, us_address]
                        continue
                    external = (symbol in words or symbol in bss or symbol in ("rand", "PathHandleEx")
                                or symbol in FIXED_HELPERS or symbol in BOUNDED_HELPERS or symbol in COLLISION_PAIR)
                    table = (bindings or {}) if external else main
                    if (symbol, us_address) not in table:
                        raise ValueError(f"Unverified regional MAIN provider: {symbol} at {us_address}")
                    symbols[symbol] = table[symbol, us_address]
                targets = local_call_targets(row, functions, int(scope["code_end"], 16))
                bounded = {}
                for symbol in calls.intersection({*BOUNDED_HELPERS, *COLLISION_PAIR, "PathHandleEx"}):
                    if symbol not in references:
                        raise ValueError(f"Missing regional BNR provider fingerprint: {symbol}")
                    bounded[symbol] = references[symbol]
                row = dict(row, linker_symbols=symbols, local_targets=targets,
                           target_sha256=linked[row["name"]], bounded_helpers=bounded)
            rows.append(dict(row, file=scope["file"], module_id=native["id"]))
            end = stop
    return rows


def regional_bnr_rows(version, scopes):
    providers = ledger_for(version)["functions"]
    shared = bnr_reference_rows()
    init = overlay_rows_in_scope(version)
    bindings = regional_bindings(providers, shared, init)
    rows = bnr_match_rows(scopes, json.loads(BNR_MATCHES.read_bytes()), bnr_modules(),
                          providers, bindings, init)
    existing = [dict(row, version=version["version"]) for row in rows]
    return pal_bnr.complete(version, scopes, providers, init, existing)


def word_sections(rows):
    addresses = {address for row in rows for symbol, address in row["linker_symbols"].items()
                 if any(symbol in row.get(field, {}) for field in
                        ("main_word_loads", "main_word_addresses", "main_indexed_word_loads"))}
    sections = [{"start": a, "end": hex(int(a, 16) + 4)} for a in sorted(addresses)]
    for row in rows:
        for name, entry in row.get("main_initialized_field_accesses", {}).items():
            address = row["linker_symbols"][name]
            sections.append(dict(start=address, end=hex(int(address, 16) + entry["size"])))
    return sections


def verify_startup_bss(version, native):
    start, stop = (int(version["startup_bss"][key], 16) for key in ("start", "end"))
    if start >= stop or (start | stop) & 3 or start < int(version["code_end_exclusive"], 16):
        raise ValueError("Invalid regional BSS bounds")
    # The entry loop loads the two bounds, then clears one word per iteration.
    expected = (0x3C020000 | ((start + 0x8000) >> 16), 0x24420000 | (start & 0xFFFF),
                0x3C030000 | ((stop + 0x8000) >> 16), 0x24630000 | (stop & 0xFFFF),
                0xAC400000, 0x24420004, 0x0043082B, 0x1420FFFC, 0)
    if native(int(version["entry"], 16), 36) != struct.pack("<9I", *expected):
        raise ValueError("Regional startup BSS clear loop differs")


def verify_physics_calls(version, native, providers, row, body, shared, bindings):
    """Verify native callees without counting the unmatched PARA caller."""
    for symbol, sites in row["call_sites"].items():
        old = row["linker_symbols"][symbol]
        if symbol in PHYSICS_CALLERS:
            address = bindings[symbol, old]
            owner = dict(shared[symbol], address=address)
            if symbol in PHYSICS_TABLES:
                owner["target_sha256"] = version["physics_provider_sha256"][symbol]
            target, routine = owned_body(native, owner)
            _, caller = owned_body(native, providers[PHYSICS_CALLERS[symbol]])
            if not any(word(caller, i) == direct_call(target) for i in range(0, len(caller), 4)):
                raise ValueError(f"Missing independent physics call: {symbol}")
            if symbol in PHYSICS_TABLES:
                name, loads = PHYSICS_TABLES[symbol]
                addresses = {((word(routine, i - 8) & 0xFFFF) << 16) + struct.unpack_from("<h", routine, i)[0]
                             for i in loads}
                if len(addresses) != 1:
                    raise ValueError(f"Inconsistent SDK table addresses: {name}")
                owned_body(native, dict(shared[name], address=hex(addresses.pop())))
        elif symbol == "EGSMathFIXMul":
            target = int(bindings[symbol, old], 16)
        else:
            if providers[symbol]["us_address"] != old:
                raise ValueError(f"Wrong PARA provider: {symbol}")
            target, _ = owned_body(native, providers[symbol])
        if any(word(body, site) != direct_call(target) for site in sites):
            raise ValueError(f"Wrong PARA call: {symbol}")


def verify_module_layouts(version, native, table, payloads, modules, providers, init_owner):
    """Check native S7 evidence without admitting any new source rows."""
    for scope in report_scopes(version)[0]:
        if "module" not in scope:
            continue
        module = modules[Path(scope["module"]).stem]
        payload = payloads[scope["module"], scope["file_sha256"]]
        end = int(scope["code_end"], 16)
        if "indexed_s7" in module:
            stub = word(native(table, 1024), module["dispatch_kinds"][0] * 4)
            verify_class_descriptor(dict(module, class_name_address=hex(stub + 24)),
                                    module["descriptor_sha256"], native, table)
            verify_indexed_s7(dict(module, code=dict(end=scope["code_end"])), payload)
            verify_index_sources(module, payload, native, providers, init_owner)
        functions = {x["name"]: x for x in module.get("functions", [])}
        for row in functions.values():
            if not module_data_offsets(row, end, len(payload), functions, module):
                continue
            start = row["file_offset"]
            if start + row["size"] > end:
                raise ValueError(f"Regional module reference outside code: {row['name']}")
            body = payload[start:start + row["size"]]
            verify_module_byte_accesses(row, body)
            verify_module_word_references(row, body)
            if row.get("relative_entry_chain"):
                verify_relative_entry(row, payload, end)


def verify_dispatch_runtime(version, native, providers, init, rows, payloads):
    """Bound the two uncredited runtime links between exact regional owners."""
    def bounded(name, before, after, size):
        start, body = owned_body(native, providers[before])
        end, _ = owned_body(native, providers[after])
        address = start + len(body)
        if end - address != size:
            raise ValueError(f"Invalid regional {name} extent")
        return dict(name=name, address=hex(address), size=size, target_sha256=version["bnr_runtime"][name])

    state = bounded("SysInit", "SysScriptEvent", "sf_func_8002B138", 652)
    if word(native(0x8002A1F0, 4), 0) != direct_call(int(state["address"], 16)):
        raise ValueError("Regional SysInit incoming call differs")
    relocation = bounded("dispatcher", "SYSRelocInit", "iSysDisplayWindows", 192)
    address, dispatcher = owned_body(native, relocation)
    if word(dispatcher, 68) != 0x2785024C or native(int(version["runtime_gp"], 16) + 0x24C, 7) != b"%s.BNR\0":
        raise ValueError("Regional BNR filename argument differs")
    change = providers["SysChangeLevel"]
    loader, _ = owned_body(native, providers["SysLoadOverlay"])
    if loader != int(change["linker_symbols"]["SysLoadOverlay"], 16):
        raise ValueError("Regional INIT loader differs")
    base = int(change["linker_symbols"]["sf3_heap_origin"], 16)
    table = int(providers["SysPostMessage"]["linker_symbols"]["gDispatchFunctions"], 16)
    sections = [{"start": version["code_end_exclusive"], "end": version["startup_bss"]["start"]}]
    owners = [x for x in overlay_rows_in_scope(version) if x["file"] == "BIN/INIT.OVL"]

    def init_owner(name):
        owner, = [x for x in owners if x["name"] == name]
        offset = int(owner["file_offset"], 16)
        body = init[offset:offset + owner["size"]]
        if base + offset != int(owner["link_address"], 16) or sha(body) != owner["target_sha256"]:
            raise ValueError(f"Regional INIT owner differs: {name}")
        return base + offset, body

    verify_init_chain(native, dict(providers, SysInit=state), dispatcher, base, init_owner,
                      change, sections, table, address)
    for row in rows:
        if "InitGlobal_8011F5A0" in row["linker_symbols"]:
            _, body = init_owner("SNEAKFAILObjInit")
            flag = int(row["linker_symbols"]["InitGlobal_8011F5A0"], 16)
            verify_main_direct_access(body, (96, 100), flag, version["startup_bss"], "store_byte")
    modules = {m["id"]: m for m in bnr_modules()}
    verify_module_layouts(version, native, table, payloads, modules, providers, init_owner)
    for row in rows:
        if row.get("inherited") or (row["file_offset"] and not init_calls(row)):
            continue
        module = modules[row["module_id"]]
        kind = module["dispatch_kinds"][0]
        stub = word(native(table, 1024), kind * 4)
        label = module["id"].encode("ascii") + b"\0"
        if native(stub + 24, len(label)) != label:
            raise ValueError("Regional BNR class name differs")
        payload, = [data for (name, digest), data in payloads.items() if name == module["name"]]
        verify_dispatch_entry(dict(module, class_name_address=hex(stub + 24)), row,
                              native, init_owner, payload, table)


def verify_path_reference(native, shared, providers, bindings, rows):
    callers = [row for row in rows if "PathHandleEx" in row["call_sites"]]
    witnesses = [r for r in callers if "PathHandleEx" in r.get("bounded_helpers", {})]
    if {row["module_id"] for row in witnesses} != {"OBJ_ELEV", "OBJ_TGT"}:
        raise ValueError("PathHandleEx requires both independent module callers")
    for name in PATH_DATA:
        item = shared[name]
        owned_body(native, dict(item, address=bindings[name, item["address"]]))
    helper = shared["PathHandleEx"]
    address = bindings["PathHandleEx", helper["address"]]
    if any(int(r["linker_symbols"]["PathHandleEx"], 16) != int(address, 16) for r in callers):
        raise ValueError("Inconsistent regional PathHandleEx binding")
    fingerprint, = {row["bounded_helpers"]["PathHandleEx"] for row in witnesses}
    _, body = owned_body(native, dict(helper, address=address, target_sha256=fingerprint))
    calls = {}
    for site, symbol in PATH_CALLS.items():
        old = helper["linker_symbols"][symbol]
        if symbol in ("EGSMathFIXMul", "GTEMath_VectorNormal"):
            target = bindings[symbol, old]
        else:
            if providers[symbol]["us_address"] != old:
                raise ValueError(f"Wrong PathHandleEx provider: {symbol}")
            target = providers[symbol]["address"]
        calls[site] = direct_call(int(target, 16))
    if calls != {i: word(body, i) for i in range(0, len(body), 4) if word(body, i) >> 26 == 3}:
        raise ValueError("Regional PathHandleEx calls differ")


def verify_bnr_references(version, ledger, raw, rows, init, payloads):
    load = int(version["load_address"], 16)
    end = int(version["code_end_exclusive"], 16)

    def native(address, size):
        offset = 2048 + address - load
        if offset < 2048 or offset + size > len(raw):
            raise ValueError("BNR reference outside regional executable")
        return raw[offset:offset + size]

    if struct.unpack_from("<I", raw, 16)[0] != int(version["entry"], 16):
        raise ValueError("Regional executable entry differs")
    verify_startup_bss(version, native)
    # SCEN has its own inherited on-disc proof and no established SF3 runtime.
    rows = [r for r in rows if not r.get("inherited")]
    pal_bnr.verify_initialized(version, rows, native)
    shared = bnr_reference_rows()
    for name in FIXED_HELPERS:
        owned_body(native, shared[name])
    providers = {p["name"]: dict(p, linker_symbols=p.get("group_linker_symbols", {}))
                 for p in ledger["functions"]}
    bindings = regional_bindings(ledger["functions"], shared)
    verify_path_reference(native, shared, providers, bindings, rows)
    para, = [m for m in bnr_modules() if m["id"] == "OBJ_PARA"]
    physics, = [x for x in para["functions"] if x["name"] == "SF3ObjParaUpdatePhysics"]
    payload, = [data for (name, digest), data in payloads.items() if name == para["name"]]
    start = physics["file_offset"]
    verify_physics_calls(version, native, providers, physics, payload[start:start + physics["size"]], shared, bindings)
    if any(init_calls(row) or "InitGlobal_8011F5A0" in row["linker_symbols"] for row in rows):
        scope, = [s for s in overlay_scope(version) if s["file"] == "BIN/INIT.OVL"]
        if init is None or sha(init) != scope["file_sha256"]:
            raise ValueError("Missing authenticated regional INIT")
        verify_dispatch_runtime(version, native, providers, init, rows, payloads)
    _, caller = owned_body(native, providers["NPCDeactivate"])
    bullet = providers["NPCDeactivate"]["linker_symbols"][COLLISION_PAIR[0]]
    if word(caller, 500) != direct_call(int(bullet, 16)):
        raise ValueError("Invalid regional collision wrapper caller")
    for row in [*rows, *(r["registrar"] for r in rows if "registrar" in r)]:
        if "rand" in row["call_sites"]:
            owned_body(native, dict(shared["rand"], address=row["linker_symbols"]["rand"]))
        for symbol, fingerprint in row.get("bounded_helpers", {}).items():
            if symbol == "PathHandleEx":
                continue
            if symbol in COLLISION_PAIR:
                owned_body(native, dict(shared[symbol], address=row["linker_symbols"][symbol],
                                        target_sha256=fingerprint))
                continue
            proof = dict(BOUNDED_HELPERS[symbol], address=row["linker_symbols"][symbol],
                         size=shared[symbol]["size"], target_sha256=fingerprint)
            verify_main_reference(symbol, proof, providers, native)
        for field in ("main_word_loads", "main_word_addresses", "main_indexed_word_loads"):
            for symbol, evidence in row.get(field, {}).items():
                address = int(row["linker_symbols"][symbol], 16)
                if (not end <= address <= int(version["startup_bss"]["start"], 16) - 4
                        or sha(native(address, 4)) != evidence["first_word_sha256"]):
                    raise ValueError(f"Invalid regional BNR MAIN word: {symbol}")
    consumer, = [p for p in ledger["functions"] if p["name"] == PARTS_CONSUMER
                 and p["us_address"] == shared[PARTS_CONSUMER]["address"]]
    return verify_parts_consumer(native, consumer)


def verify_collision_links(version, rows):
    from match_regional import compile_object, link, us_groups

    shared = bnr_reference_rows()
    providers = {p["name"]: p for p in ledger_for(version)["functions"]}
    bindings = regional_bindings(list(providers.values()), shared)
    manifest, groups = us_groups()
    for name in COLLISION_PAIR:
        owner = shared[name]
        group, = [g for g in groups if source_units.key(g) == source_units.key(owner)]
        sector = "gCobjDummySector_Gobj"
        symbols = {"iCobjRemove": providers["iCobjRemove"]["address"],
                   sector: bindings[sector, owner["linker_symbols"][sector]]}
        address = int(bindings[name, owner["address"]], 16)
        obj, asm = compile_object(manifest, group)
        _, body = link(obj, asm, group, address, symbols, BUILD / version["version"] / "references" / name)
        hashes = {r["bounded_helpers"][name] for r in rows if name in r.get("bounded_helpers", {})}
        if hashes != {sha(body)}:
            raise ValueError(f"Regional collision provider differs: {name}")


def build_bnr(version):
    if os.name == "nt":
        linux_run(["python3", "regional/tools/report_regional.py", "--build-bnr",
                   "--version", version["version"]])
        return
    grouped = defaultdict(list)
    rows = regional_bnr_rows(version, report_scopes(version)[0])
    verify_collision_links(version, rows)
    for row in rows:
        grouped[row["module_id"]].append(row)
    modules = [m if inherited_scen.rows(m) else dict(m, functions=grouped[m["id"]])
               for m in bnr_modules() if m["id"] in grouped]
    build_worker(modules, BUILD / version["version"] / "bnr", word_sections(rows), version["startup_bss"])


def rebuilt_bnr(row, bss):
    root = BUILD / row["version"] / "bnr" / row["module_id"]
    stem = source_units.stem(row)
    path = Path(stem) / "module.elf"
    native = function_bytes(root / path, row["name"])
    relocated = function_bytes(root / "relocated" / path, row["name"])
    if native != relocated:
        raise ValueError(f"Regional BNR changes with link base: {row['name']}")
    if row.get("inherited"):
        if sha(native) != row["target_sha256"]:
            raise ValueError(f"Inherited SCEN mismatch at {row['name']}")
    else:
        verify_body(row, native, row.get("local_targets", {}), word_sections([row]), bss)
    return native


def file_categories(row):
    cats = ["overlay_code"]
    if row["file"].startswith("LEVEL/"):
        cats.append("level_overlay_code")
    if "module" in row:
        cats.append("bnr_code")
    return cats + [row["category"]]


def category_definitions(scopes, version):
    label = version["label"].split(" (")[0]
    cats = [{"id": "main_code", "name": f"Main executable code ({label})"},
            {"id": "main_sdk", "name": "MAIN PsyQ library"},
            {"id": "main_data", "name": f"Main executable data ({label})"},
            {"id": "main_data_sdk", "name": "MAIN SDK signatures"},
            {"id": "main_rdata", "name": "MAIN read-only data"},
            {"id": "main_idata", "name": "MAIN initialized data"},
            {"id": "main_sdata", "name": "MAIN small data"},
            {"id": "main_embedded", "name": "MAIN embedded data"},
            {"id": "level_script", "name": f"Level scripts ({label})"}]
    if scopes:
        cats.append({"id": "overlay_data", "name": f"Overlay data ({label})"})
        cats.append({"id": "overlay_code", "name": f"Overlay code ({label})"})
        if any(s["file"].startswith("LEVEL/") for s in scopes):
            cats.append({"id": "level_overlay_code", "name": "FOG level overlay code"})
        if any("module" in s for s in scopes):
            cats.append({"id": "bnr_code", "name": "FOG object module code"})
        cats += [{"id": s["category"], "name": Path(s["file"]).name} for s in scopes]
    return cats


def overlay_rows_in_scope(version):
    """Credited overlay rows: verified rows lying wholly inside a mapped code scope."""
    scopes = {s["file"]: s for s in overlay_scope(version)}
    rows = []
    for row in overlay_ledger(version)["functions"]:
        s = scopes.get(row["file"])
        off = int(row["file_offset"], 16)
        if s and int(s["code_start"], 16) <= off and off + row["size"] <= int(s["code_end"], 16):
            rows.append(row)
    if pal_movie.FILE in scopes:
        rows.extend(pal_movie.rows(version, scopes.values()))
    return rows


def unit_name(file, name):
    return f"{Path(file).name}:{name}"


def summary(version, report, ledger):
    start = int(version["code_start"], 16)
    end = int(version["code_end_exclusive"], 16)
    scopes, bnr_unknown = report_scopes(version)
    brows = regional_bnr_rows(version, scopes)
    orows = [*overlay_rows_in_scope(version), *brows]
    skips = pal_alignment.ranges(version, scopes, orows)

    def code_size(s):
        alignment = sum(z - a for a, z in skips.get(s["file"], ()))
        return int(s["code_end"], 16) - int(s["code_start"], 16) - alignment

    ovl_total = sum(map(code_size, scopes))
    bnr_total = sum(int(s["code_end"], 16) for s in scopes if "module" in s)
    ovl_matched = sum(r["size"] for r in orows)
    sdk_rows = regional_sdk.rows(version)
    main_size = end - start - sum(z - a for a, z in exclusions(version))
    main_matched = ledger["verified_bytes"] + sum(row["size"] for row in sdk_rows)
    matched = {f"core/{row['name']}": row for row in ledger["functions"] + sdk_rows}
    sdk_names = {f"core/{row['name']}" for row in sdk_rows}
    data = {row["name"]: row for row in regional_data.definitions(version, scopes)}
    total_data = sum(row["size"] for row in data.values())
    recovered = sum(row["size"] for row in data.values() if row.get("recovered", True))
    accounted = set()
    omatched = {unit_name(r["file"], r["name"]): r for r in orows}
    scope_by_file = {s["file"]: s for s in scopes}
    m = report["measures"]
    if (int(m["total_code"]) != main_size + ovl_total
            or int(m.get("matched_code", 0)) != main_matched + ovl_matched
            or m.get("matched_functions", 0) != len(matched) + len(orows)
            or int(m.get("total_data", 0)) != total_data
            or int(m.get("matched_data", 0)) != recovered):
        raise ValueError(f"{version['version']}: report totals differ from the regional ledgers/scope")
    seen, oseen, unknown = set(), set(), 0
    ounknown = defaultdict(int)
    for unit in report["units"]:
        name, meta = unit["name"], unit.get("metadata", {})
        if name in data:
            if name in accounted:
                raise ValueError("Duplicate data unit")
            regional_data.verify_unit(unit, data[name])
            accounted.add(name)
            continue
        if name.startswith("core/"):
            if meta.get("progress_categories") != (["main_code", "main_sdk"] if name in sdk_names else ["main_code"]):
                raise ValueError(f"Bad category: {name}")
            if name in matched:
                row = matched[name]
                if (name in seen or int(unit["measures"]["total_code"]) != row["size"]
                        or int(unit["measures"].get("matched_code", 0)) != row["size"]
                        or meta.get("source_path") != row["source_path"]
                        or [f["name"] for f in unit["functions"]] != [row["name"]]):
                    raise ValueError(f"Invalid matched unit: {name}")
                seen.add(name)
            elif name.startswith("core/unrecovered_"):
                if (meta.get("source_path") != UNRECOVERED
                        or unit["measures"].get("matched_code") not in (None, "0")):
                    raise ValueError(f"Invalid target-only unit: {name}")
                unknown += int(unit["measures"]["total_code"])
            else:
                raise ValueError(f"Unexpected unit: {name}")
            continue
        file = next((f for f in scope_by_file if name.startswith(Path(f).name + ":")), None)
        if file is None or meta.get("progress_categories") != file_categories(scope_by_file[file]):
            raise ValueError(f"Unexpected or miscategorised unit: {name}")
        if name in omatched:
            row = omatched[name]
            if (name in oseen or int(unit["measures"]["total_code"]) != row["size"]
                    or int(unit["measures"].get("matched_code", 0)) != row["size"]
                    or meta.get("source_path") != row["source_path"]
                    or [f["name"] for f in unit["functions"]] != [row["name"]]):
                raise ValueError(f"Invalid matched overlay unit: {name}")
            oseen.add(name)
        elif ":unrecovered_" in name:
            if (meta.get("source_path") != UNRECOVERED
                    or unit["measures"].get("matched_code") not in (None, "0")):
                raise ValueError(f"Invalid target-only overlay unit: {name}")
            ounknown[file] += int(unit["measures"]["total_code"])
        else:
            raise ValueError(f"Unexpected overlay unit: {name}")
    if accounted != set(data):
        raise ValueError("Missing data units")
    if seen != set(matched) or unknown + main_matched != main_size:
        raise ValueError(f"{version['version']}: units do not cover the main code scope exactly")
    if oseen != set(omatched):
        raise ValueError(f"{version['version']}: overlay matches missing from the report")
    for file, s in scope_by_file.items():
        credited = sum(r["size"] for r in orows if r["file"] == file)
        if ounknown[file] + credited != code_size(s):
            raise ValueError(f"{version['version']}: units do not cover {file} exactly")
    categories = report.get("categories", [])
    if [c.get("id") for c in categories] != [c["id"] for c in category_definitions(scopes, version)]:
        raise ValueError("Unexpected categories")
    if bnr_total:
        bnr = next(c["measures"] for c in categories if c["id"] == "bnr_code")
        if (int(bnr["total_code"]) != bnr_total
                or int(bnr.get("matched_code", 0)) != sum(r["size"] for r in brows)):
            raise ValueError(f"{version['version']}: BNR scope or matched bytes differ from proof")

    def metadata_only(value):
        if isinstance(value, dict):
            for key, child in value.items():
                if key.lower() in {"instructions", "raw_bytes", "binary", "source_code", "base64"}:
                    raise ValueError("Report must contain metadata only")
                metadata_only(child)
        elif isinstance(value, list):
            for child in value:
                metadata_only(child)
    metadata_only(report)
    result = {"version": version["version"], "main_code_bytes": main_size,
              "main_matched_bytes": main_matched, "data_bytes": total_data, "data_matched_bytes": recovered,
              "matched_functions": len(matched),
              "provisional_functions": m["total_functions"], "unit_count": len(report["units"])}
    if scopes:
        result.update(overlay_code_bytes=ovl_total, overlay_matched_bytes=ovl_matched,
                      overlay_matched_functions=len(orows))
    result.update(bnr_code_bytes=bnr_total, bnr_matched_bytes=sum(r["size"] for r in brows),
                  bnr_unknown_scope=bnr_unknown)
    return result


def target_units(out, units, code, base, start, end, matches, categories, prefix, builder, skips=()):
    """Gap units (JAL-target boundaries) plus matched units over [start, end) of one code blob."""
    calls = set()
    for off in range(0, len(code), 4):
        w = struct.unpack_from("<I", code, off)[0]
        if w >> 26 == 3:
            t = ((base + start + off + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            t -= base
            if start <= t < end:
                calls.add(t)
    cursor = start

    def gap(stop):
        nonlocal cursor
        if stop == cursor:
            return
        bounds = sorted({cursor, *(a for a in calls if cursor < a < stop)})
        entries = [(f"sub_{a + base:08X}", a - cursor,
                    (bounds[i + 1] if i + 1 < len(bounds) else stop) - a) for i, a in enumerate(bounds)]
        name = f"unrecovered_{cursor + base:08X}"
        fname = f"target_{prefix}{name}.elf".replace("/", "_").replace(":", "_")
        write_text_elf(out / fname, code[cursor - start:stop - start], cursor + base, functions=entries)
        units.append({"name": f"{prefix}{name}", "target_path": fname,
                      "metadata": {"source_path": UNRECOVERED, "progress_categories": categories,
                                   "complete": False}})
        cursor = stop

    entries = list(matches) + [(a, {"skip": z}) for a, z in skips]
    for address, row in sorted(entries, key=lambda pair: pair[0]):
        if address < cursor or address >= end:
            raise ValueError(f"Overlapping code at {address:#x}")
        gap(address)
        if "skip" in row:
            cursor = row["skip"]
            continue
        if address + row["size"] > end:
            raise ValueError("Code extends past the declared scope")
        target = code[address - start:address - start + row["size"]]
        compiled = builder(row)
        if compiled != target or sha(target) != row["target_sha256"]:
            raise ValueError(f"Regional mismatch: {prefix}{row['name']}")
        # address suffix: names differing only by case (CameraUpdate/cameraUpdate) must not share a file
        stem = f"{prefix}{row['name']}_{address + base:08X}".replace("/", "_").replace(":", "_")
        tname = f"target_{stem}.elf"
        bname = f"base_{stem}.elf"
        write_text_elf(out / tname, target, address + base, function=row["name"])
        write_text_elf(out / bname, compiled, address + base, function=row["name"])
        units.append({"name": f"{prefix}{row['name']}", "target_path": tname, "base_path": bname,
                      "metadata": {"source_path": row["source_path"],
                                   "progress_categories": categories + (["main_sdk"] if row.get("pal_sdk") else []),
                                   "complete": False}})
        cursor = address + row["size"]
    gap(end)


def generate(version, analysis, disc_root):
    ledger = ledger_for(version)
    raw = (analysis / version["build"] / "extracted" / version["executable"]).read_bytes()
    if sha(raw) != version["executable_sha256"]:
        raise ValueError("Executable hash mismatch")
    load = struct.unpack_from("<I", raw, 0x18)[0]
    start, end = int(version["code_start"], 16), int(version["code_end_exclusive"], 16)
    code = raw[2048 + start - load:2048 + end - load]
    if sha(code) != version["code_sha256"]:
        raise ValueError("Code range hash mismatch")
    built = {row["name"]: row for row in json.loads(
        (BUILD / version["version"] / "build.json").read_text())}
    out = BUILD / "objdiff" / version["version"]
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    units = []
    sdk = regional_sdk.verify(version, raw)
    sdk_rows = [dict(r, pal_sdk=True) for r in regional_sdk.rows(version)]
    target_units(out, units, code, 0, start, end,
                 [(int(r["address"], 16), r) for r in ledger["functions"] + sdk_rows], ["main_code"], "core/",
                 lambda r: sdk[r["name"]] if r.get("pal_sdk") else function_bytes(
                     ROOT / built[r["name"]]["elf"], r["name"]), exclusions(version, raw))
    scopes, _ = report_scopes(version)
    if scopes:
        obuilt = {(r["file"], r["name"]): r for r in json.loads(
            (BUILD / version["version"] / "overlay_build.json").read_text())}
        orows = overlay_rows_in_scope(version)
        skips = pal_alignment.ranges(version, scopes, orows)
        brows = regional_bnr_rows(version, scopes)
        init = (analysis / version["build"] / "extracted/BIN/INIT.OVL").read_bytes()
        payloads = report_payloads(disc_root, version["build"])
        regional_data.add_data(out, units, version, scopes, raw, disc_root,
                               analysis / version["build"] / "extracted", payloads)
        consumer = verify_bnr_references(version, ledger, raw, brows, init, payloads)
        for s in scopes:
            if "module" in s:
                data = payloads[s["module"], s["file_sha256"]]
            else:
                data = (analysis / version["build"] / "extracted" / s["file"]).read_bytes()
            if sha(data) != s["file_sha256"]:
                raise ValueError(f"Overlay hash mismatch: {s['file']}")
            a, b = int(s["code_start"], 16), int(s["code_end"], 16)
            if sha(data[a:b]) != s["code_sha256"]:
                raise ValueError(f"Overlay code hash mismatch: {s['file']}")
            if "module" in s:
                rows = [(r["file_offset"], r) for r in brows if r["file"] == s["file"]]
                if s["module"] == "OBJ_SCEN.BNR":
                    module, = [m for m in bnr_modules() if m["name"] == s["module"]]
                    inherited_scen.verify_payload(module, data)
                for start, row in rows:
                    if row.get("inherited"):
                        continue
                    verify_body(row, data[start:start + row["size"]], row.get("local_targets", {}),
                                word_sections([row]), version["startup_bss"])
                    if row.get("parts_callback"):
                        verify_parts_callback(row, data, b, consumer)
                    elif row.get("timer_registrar"):
                        registrar = row["registrar"]
                        offset = registrar["file_offset"]
                        verify_body(registrar, data[offset:offset + registrar["size"]],
                                    word_sections=word_sections([registrar]), bss=version["startup_bss"])
                        verify_timer_entry(row, registrar, data, b)
                    elif start and not init_calls(row):
                        verify_relative_entry(row, data, b)
                builder = lambda r: rebuilt_bnr(r, version["startup_bss"])
            else:
                rows = sorted((int(r["file_offset"], 16), r) for r in orows if r["file"] == s["file"])
                pal_alignment.verify(s, data, orows)
                movie = pal_movie.link(version, data) if s["file"] == pal_movie.FILE else {}

                def builder(r):
                    if r["name"] in movie:
                        return movie[r["name"]]
                    return function_bytes(ROOT / obuilt[(r["file"], r["name"])]["elf"], r["name"])
            target_units(out, units, data[a:b], 0, a, b, rows, file_categories(s),
                         Path(s["file"]).name + ":", builder, skips.get(s["file"], ()))
    (out / "objdiff.json").write_text(json.dumps({"build_target": False, "build_base": False,
                                                  "progress_categories": category_definitions(scopes, version),
                                                  "units": units}, indent=2) + "\n")
    objdiff = bootstrap()
    report_path = out / "report.json"
    subprocess.run([str(objdiff), "report", "generate", "-p", str(out), "-o", str(report_path),
                    "-f", "json-pretty"], check=True)
    report_raw = report_path.read_bytes().replace(b"\r\n", b"\n")
    result = summary(version, json.loads(report_raw), ledger)
    folder = PROGRESS / version["version"]
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "report.json").write_bytes(report_raw)
    (folder / "build.json").write_bytes((json.dumps(result, indent=2) + "\n").encode())
    provenance = {"report_sha256": sha(report_raw),
                  "regional_digest": digest(version["version"]),
                  "executable_sha256": version["executable_sha256"],
                  "code_start": version["code_start"],
                  "code_end_exclusive": version["code_end_exclusive"],
                  "code_sha256": version["code_sha256"]}
    (folder / "provenance.json").write_bytes((json.dumps(provenance, indent=2) + "\n").encode())
    print(f"{version['version']}: staged main {result['main_matched_bytes']} / {result['main_code_bytes']},"
          f" overlays {result.get('overlay_matched_bytes', 0)} / {result.get('overlay_code_bytes', 0)} bytes",
          flush=True)


def verify(version):
    folder = PROGRESS / version["version"]
    raw = (folder / "report.json").read_bytes().replace(b"\r\n", b"\n")
    provenance = json.loads((folder / "provenance.json").read_text())
    if provenance != {"report_sha256": sha(raw), "regional_digest": digest(version["version"]),
                      "executable_sha256": version["executable_sha256"],
                      "code_start": version["code_start"],
                      "code_end_exclusive": version["code_end_exclusive"],
                      "code_sha256": version["code_sha256"]}:
        raise ValueError(f"{version['version']}: regional report provenance is stale")
    ledger = ledger_for(version)
    regional_sdk.verify(version)
    for _ in regional_data.rebuild(version, report_scopes(version)[0]):
        pass
    result = summary(version, json.loads(raw), ledger)
    if result != json.loads((folder / "build.json").read_text()):
        raise ValueError(f"{version['version']}: build summary differs")
    # The regional and BNR matchers must rebuild the code from source in this run.
    built = json.loads((BUILD / version["version"] / "build.json").read_text())
    if sorted((r["name"], r["compiled_sha256"]) for r in built) != sorted(
            (r["name"], r["target_sha256"]) for r in ledger["functions"]):
        raise ValueError(f"{version['version']}: rebuilt code differs from the ledger")
    orows = overlay_ledger(version)["functions"]
    if orows:
        obuilt = json.loads((BUILD / version["version"] / "overlay_build.json").read_text())
        if sorted((r["file"], r["name"], r["compiled_sha256"]) for r in obuilt) != sorted(
                (r["file"], r["name"], r["target_sha256"]) for r in orows):
            raise ValueError(f"{version['version']}: rebuilt overlay code differs from the ledger")
    for row in regional_bnr_rows(version, report_scopes(version)[0]):
        rebuilt_bnr(row, version["startup_bss"])
    output = ROOT / "local/build/bytematch" / version["version"]
    output.mkdir(parents=True, exist_ok=True)
    (output / "report.json").write_bytes(raw)
    print(f"{version['version']}: verified report, main {result['main_matched_bytes']} /"
          f" {result['main_code_bytes']}, overlays {result.get('overlay_matched_bytes', 0)} /"
          f" {result.get('overlay_code_bytes', 0)} exact bytes", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--generate", action="store_true")
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--build-bnr", action="store_true")
    parser.add_argument("--analysis-root", type=Path)
    parser.add_argument("--disc-root", type=Path)
    parser.add_argument("--version", action="append")
    args = parser.parse_args()
    if sum((args.generate, args.verify, args.build_bnr)) != 1:
        parser.error("choose exactly one of --generate, --verify or --build-bnr")
    if args.generate and not (args.analysis_root and args.disc_root):
        parser.error("--generate requires --analysis-root and --disc-root")
    if args.build_bnr:
        bootstrap()
    for version in select(args.version):
        if args.build_bnr:
            build_bnr(version)
        elif args.generate:
            generate(version, args.analysis_root, args.disc_root)
        else:
            verify(version)
    if args.verify and os.environ.get("GITHUB_OUTPUT"):
        with open(os.environ["GITHUB_OUTPUT"], "a", encoding="utf-8") as stream:
            stream.write("ready=true\n")


if __name__ == "__main__":
    main()
