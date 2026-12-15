"""Verify MAIN library placements using the same local PsyQ objects as US."""

import json
import os
from pathlib import Path

from bootstrap_matching import ROOT
import match_sdk as sdk
from match_overlay_sdk import original_object, verify_object, sha
from sdk_tags import library_dir

HERE = ROOT / "regional" / "sdk"
LOAD = 0x80010000


def sdk_address(b, a):
    """Counter imports move before the video functions in the PAL link."""
    shift = int(b["code_end_exclusive"], 16) - 0x8010B630
    if a < 0x800F8FE4:
        return a + 0xE8 + shift
    if a < 0x80107F10:
        return a + 0x224 + shift
    if a == 0x80107F10:
        return a - 0xEE44 + shift
    if a < 0x80108014:
        return a - 0xEE0C + shift
    return a + 0x120 + shift


def data_address(b, a):
    if a >= 0x801221D8:
        return a + int(b["startup_bss"]["start"], 16) - 0x801221D8
    if a >= 0x8011AA6C:
        return a + int(b["runtime_gp"], 16) - 0x80121938 + (32 if 0x8011FC0C <= a < 0x80120CF0 else 0)
    return a + int(b["code_end_exclusive"], 16) - 0x8010B510 - (80 if b["build"] != "pal-e" else 0)


def place_module(b, module):
    for mapping in module["text_placements"]:
        offset = int(mapping["target_file_offset"], 16)
        mapping["target_file_offset"] = hex(sdk_address(b, LOAD + offset) - LOAD)
    for mapping in module["section_bindings"].values():
        offset = int(mapping["target_file_offset"], 16)
        mapping["target_file_offset"] = hex(data_address(b, LOAD + offset) - LOAD)


def rows(b, retail=None):
    manifest = sdk.load_manifest()
    result = []
    for original in manifest["functions"]:
        row = dict(original, address=hex(sdk_address(b, int(original["address"], 16))))
        if "source_path" in row:
            row["linker_symbols"] = {
                name: hex((data_address if int(v, 16) >= 0x8010B510 else sdk_address)(b, int(v, 16)))
                for name, v in row["linker_symbols"].items()}
        else:
            row["source_path"] = "regional/sdk/" + b["version"] + ".json"
        result.append(row)
    # PAL uses GetRCnt between the two other COUNTER exports for frame pacing.
    setter, = [r for r in result if r["symbol"] == "SetRCnt"]
    start, = [r for r in result if r["symbol"] == "StartRCnt"]
    address = int(setter["address"], 16) + setter["size"]
    if address + 56 != int(start["address"], 16):
        raise ValueError("Unexpected PAL counter layout")
    result.append(dict(name="GetRCnt", symbol="GetRCnt", library="LIBAPI.LIB", module="COUNTER",
                       address=hex(address), size=56, source_path=setter["source_path"]))
    pins = HERE / (b["version"] + ".json")
    if retail is None:
        records = json.loads(pins.read_text())
        if records["executable_sha256"] != b["executable_sha256"]:
            raise ValueError("Incorrect PAL SDK build")
        for record, row in zip(records["functions"], result, strict=True):
            row["target_sha256"] = record["target_sha256"]
            if record != row:
                raise ValueError("SDK placement differs from regional plan")
    else:
        for row in result:
            offset = int(row["address"], 16) - LOAD + 2048
            row["target_sha256"] = sha(retail[offset:offset + row["size"]])
    return result


def verify(b, retail=None, *, record=False):
    plan = rows(b, retail if record else None)
    sources = [row for row in plan if row["source_path"].endswith(".c")]
    compiled = sdk.rebuild_sources({"functions": sources}, ROOT / "local/build/regional" / b["version"] / "sdk")
    if retail is None:
        return compiled
    if sha(retail) != b["executable_sha256"]:
        raise ValueError("Wrong retail image for PAL SDK")
    lib = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "sdk/4.4/lib"))
    table = sdk.library_routines(lib)
    addresses = {r["symbol"]: int(r["address"], 16) for r in plan}
    data = json.loads((ROOT / "config/data_objects.json").read_text())["objects"]
    symbols = {r["name"]: data_address(b, int(r["address"], 16)) for r in data}
    private = {}
    for module in sdk.load_manifest()["private_modules"]:
        key = module["module"]
        obj = original_object(module, library_dir() if key == "BIOS" else lib)
        place_module(b, module)
        bindings = {}
        for name in obj.xrefs.values():
            alias = module.get("data_aliases", {}).get(name, name)
            if name in addresses:
                bindings[name] = hex(addresses[name])
            elif alias in symbols:
                bindings[name] = hex(symbols[alias])
        module["external_bindings"] = bindings
        private[key] = verify_object(module, obj, retail[2048:])
    for row in plan:
        name, size = row["name"], row["size"]
        if "object_text_offset" in row:
            start = int(row["object_text_offset"], 16)
            compiled[name] = private[row["module"]][start:start + size]
        elif name not in compiled:
            key = row["library"], row["module"], row["symbol"]
            compiled[name] = sdk.link(row, table[key], retail, addresses)
        start = int(row["address"], 16) - LOAD + 2048
        if compiled[name] != retail[start:start + size] or sha(compiled[name]) != row["target_sha256"]:
            raise ValueError(f"SDK mismatch at {name}")
    if record:
        HERE.mkdir(exist_ok=True)
        (HERE / (b["version"] + ".json")).write_text(json.dumps({
            "executable_sha256": b["executable_sha256"], "functions": plan}, indent=2) + "\n")
    return compiled


def tags(b):
    import sdk_tags
    return {symbol: (sdk_address(b, address), *details)
            for symbol, (address, *details) in sdk_tags.TAGS.items()}


def tag_rows(b):
    addresses = {row["symbol"]: row for row in rows(b)}
    result = []
    for symbol, (address, library, module, _, digest) in tags(b).items():
        owner = addresses[symbol]
        if (int(owner["address"], 16), owner["library"], owner["module"]) != (address + 8, library, module):
            raise ValueError(f"Invalid regional SDK signature at {symbol}")
        result.append(dict(name=f"main_data/sdk/{module}", symbol=f"tag_{module}", sdk_tag=symbol,
                           address=address, size=8, target_sha256=digest, source_path="tools/sdk_tags.py",
                           categories=["main_data", "main_data_sdk"]))
    return result


def rebuild_tags(b, image):
    import sdk_tags
    blocks = sdk_tags.verify(image, rows(b), tags=tags(b)) if image is not None else {}
    for row in tag_rows(b):
        block = blocks.get(row["sdk_tag"])
        yield row, block, block
