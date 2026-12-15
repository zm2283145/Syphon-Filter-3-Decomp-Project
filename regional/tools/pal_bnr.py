"""Rebind complete packed modules using the verified PAL MAIN and INIT layouts."""

import json
from pathlib import Path

import inherited_scen
import match_bnr_modules as bm
import match_sdk
from bootstrap_matching import ROOT
import pal_main
import regional_sdk

PINS = ROOT / "regional/bnr_functions.json"


def providers(version, main, init):
    addresses = {int(x["us_address"], 16): int(x["address"], 16) for x in main if x["us_address"]}
    addresses.update({0x8015E978 + int(x["us_file_offset"], 16): int(x["link_address"], 16)
                      for x in init if x["file"] == "BIN/INIT.OVL"})
    # These two localization-dependent bodies have independent, exact MAIN callers.
    # Binding the calls confers no credit on the callees themselves.
    for symbol, original in (("InterfaceSetMode", 0x80062D10), ("InterfaceMessage", 0x80063870)):
        calls = [int(x["group_linker_symbols"][symbol], 16)
                 for x in main if symbol in x.get("group_linker_symbols", {})]
        if len(calls) < 2 or len(set(calls)) != 1 or addresses.setdefault(original, calls[0]) != calls[0]:
            raise ValueError(f"Inconsistent MAIN calls to {symbol}")
    sdk = {x["name"]: x for x in regional_sdk.rows(version)}
    for row in match_sdk.load_manifest()["functions"]:
        addresses[int(row["address"], 16)] = int(sdk[row["name"]]["address"], 16)
    return addresses


def relocate(version, addresses, value):
    original = int(value, 16)
    if 0x8010B510 <= original < 0x801221D8:
        return pal_main.address(version, original)
    if 0x801221D8 <= original < 0x80146950:
        return original - 0x801221D8 + int(version["startup_bss"]["start"], 16)
    return addresses[original]


def complete(version, scopes, main, init, existing):
    """Preserve every prior proof and check all new ranges against the US partition."""
    old = {(r["module_id"], r["name"]): r for r in existing}
    bindings = providers(version, main, init)
    records = json.loads(PINS.read_text())
    modules = {m["name"]: m for m in bm.bnr_modules()}
    result = []
    for scope in scopes:
        if "module" not in scope:
            continue
        m = modules[scope["module"]]
        digest = scope["file_sha256"]
        inherited = inherited_scen.rows(m)
        if inherited and digest != m["file_sha256"]:
            raise ValueError("Inherited SCEN differs from its verified on-disc image")
        functions = inherited or m["functions"]
        pins = records[digest]
        local = {x["name"]: x for x in functions}
        end = int(scope["code_end"], 16)
        if (pins["module"] != m["name"] or set(pins["functions"]) != set(local)
                or end != int(m["code"]["end"], 16) or int(scope["code_start"], 16)):
            raise ValueError(f"Invalid regional BNR scope: {m['name']}")
        cursor = 0
        for src in functions:
            name = src["name"]
            if src["file_offset"] != cursor or src["size"] <= 0:
                raise ValueError(f"Non-contiguous BNR ownership: {name}")
            cursor += src["size"]
            target = pins["functions"][name]
            row = dict(src, file=scope["file"], module_id=m["id"], version=version["version"])
            if inherited:
                if target != src["target_sha256"]:
                    raise ValueError(f"SCEN fingerprint mismatch: {name}")
                row["inherited"] = True
            else:
                symbols = {k: f"0x{relocate(version, bindings, v):08X}"
                           for k, v in src["linker_symbols"].items()}
                prior = old.pop((m["id"], name), None)
                if prior:
                    if (prior["target_sha256"] != target or
                            {s: int(v, 16) for s, v in prior["linker_symbols"].items()}
                            != {s: int(v, 16) for s, v in symbols.items()}):
                        raise ValueError(f"Regional BNR changed an existing match: {name}")
                    row = prior
                else:
                    row.update(linker_symbols=symbols, target_sha256=target,
                               local_targets=bm.local_call_targets(src, local, end))
            result.append(row)
        if cursor != end:
            raise ValueError(f"Unaccounted BNR bytes in {m['name']}")
    if old:
        raise ValueError("Lost prior regional matches")
    return result


def verify_initialized(version, rows, native):
    pins, groups, _ = pal_main.plan(version)
    owners = [dict(row, target_sha256=pins["targets"][row["name"]])
              for group in groups.values() for row in group if row["section"] in ("data", "sdata")]
    for row in rows:
        for name, evidence in row.get("main_initialized_field_accesses", {}).items():
            size, _ = bm.initialized_record(name, evidence)
            bm.verify_initialized_record_owners(name, int(row["linker_symbols"][name], 16), size, owners, native)
        for name, entries in row.get("main_initialized_accesses", {}).items():
            address = int(row["linker_symbols"][name], 16)
            owner, = [r for r in owners if int(r["address"], 16) == address]
            widths = {"load_byte": 1, "store_byte": 1, "store_halfword": 2}
            if (owner["section"] != "sdata" or any(widths[k] != owner["size"] for k, _, _ in entries)
                    or bm.sha256(native(address, owner["size"])) != owner["target_sha256"]):
                raise ValueError(f"Unexpected BNR data owner for {name}")
