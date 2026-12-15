"""Relocate the US MOVIE library plan to the PAL overlay loading address."""

import json
import os
from pathlib import Path

from bootstrap_matching import ROOT
import match_overlay_sdk as sdk
from regional_sdk import sdk_address

FILE = "BIN/MOVIE.OVL"
PINS = ROOT / "regional/movie_sdk.json"


def layout(b):
    plan = sdk.load_manifest()
    base = int(b["startup_bss"]["end"], 16)
    for m in plan["modules"]:
        if m["target_file"] != FILE:
            raise ValueError("Unexpected MOVIE module")
        m["base_address"] = hex(base)
        m["external_bindings"] = {
            name: hex(sdk_address(b, int(value, 16))) for name, value in m["external_bindings"].items()}
    for row in sdk.all_function_rows(plan):
        row["address"] = hex(base + int(row["target_file_offset"], 16))
    return plan


def link(b, image):
    plan = layout(b)
    exports = sdk.overlay_export_addresses(plan)
    lib = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "sdk/4.4/lib"))
    result = {}
    for module in plan["modules"]:
        obj = sdk.original_object(module, lib)
        members = [r for r in plan["functions"] if r["module_id"] == module["id"]]
        callbacks = {}
        for row in members:
            if row.get("span_kind") == "export_with_successor_callback":
                start = sdk.verify_export_callback(row, obj, module, image, exports)
                callbacks[start + row["size"]] = int(row["address"], 16) + row["size"]
        text = sdk.verify_object(module, obj, image, exports, callbacks)
        for row in members:
            offset = sdk.verify_source_span(row, obj, module, image, plan)
            body = text[offset:offset + row["size"]]
            start = int(row["target_file_offset"], 16)
            if len(body) != row["size"] or image[start:start + len(body)] != body:
                raise ValueError(f"Regional SDK mismatch at {row['name']}")
            for label, relative, size in pieces(row):
                result[label] = body[relative:relative + size]
    return result


def pieces(row):
    """Keep the independently built 24-byte C routine inside LIBPRESS credited once."""
    name = row["name"]
    if name != "MOVIE_LIBPRESS_DecDCToutCallback_export_span":
        yield name, 0, row["size"]
        return
    start = int(row["target_file_offset"], 16)
    yield name + "_before_getter", 0, 0x1824 - start
    yield name + "_after_getter", 0x183C - start, start + row["size"] - 0x183C


def rows(b, scopes):
    scope, = [s for s in scopes if s["file"] == FILE]
    pins = json.loads(PINS.read_text())[b["version"]]
    plan = layout(b)
    if (pins["file_sha256"] != scope["file_sha256"]
            or set(pins["functions"]) != {n for r in plan["functions"] for n, _, _ in pieces(r)}):
        raise ValueError("Unexpected regional MOVIE library manifest")
    return [dict(file=FILE, file_offset=hex(int(r["target_file_offset"], 16) + off), name=n, size=size,
                 target_sha256=pins["functions"][n], source_path="regional/movie_sdk.json")
            for r in plan["functions"] for n, off, size in pieces(r)]
