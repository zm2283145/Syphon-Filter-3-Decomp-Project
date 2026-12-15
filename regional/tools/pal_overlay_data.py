"""Rebuild PAL overlay data, including the repeated level and BNR placements."""

import json
from pathlib import Path

from bootstrap_matching import ROOT
from match_overlay_data import compile_object
from regional_data import sha

HERE = ROOT / "regional"


def layout(version, scopes):
    files = {s["file"]: s for s in scopes}
    ledger = json.loads((HERE / "overlays" / (version["version"] + ".json")).read_text())
    bases = {}
    for f in ledger["functions"]:
        base = int(f["link_address"], 16) - int(f["file_offset"], 16)
        if bases.setdefault(f["file"], base) != base:
            raise ValueError("Ambiguous overlay load address")
    us = json.loads((ROOT / "config/overlay_data_objects.json").read_text())
    pins = json.loads((HERE / "overlay_data.json").read_text())[version["version"]]
    for record in us["objects"]:
        row = dict(record)
        name = row["name"]
        file = row["file"].replace("FOG/", "LEVEL/")
        scope = files[file]
        start = int(row["file_offset"], 16)
        end = int(scope["code_end"], 16)
        if name in ("MenuData_08D60", "Title2Data_0BD68"):
            start = end
        if start < end and start + row["size"] > int(scope["code_start"], 16):
            raise ValueError(f"Code overlap at {name}")
        if file.startswith("BIN/"):
            row["target_sha256"] = pins[name]["sha256"]
            row["external_symbols"] = pins[name]["external_symbols"]
            address = bases[file] + start
            symbols = {}
            for symbol, old in row["symbols"].items():
                value = int(old, 16)
                if name == "Title2Rdata_00008":
                    if value == 0x80151198:
                        value += 28
                    elif 0x801511A0 <= value < 0x801511BC:
                        value -= 8
                symbols[symbol] = hex(value + address - int(row["address"], 16))
            row.update(address=hex(address), symbols=symbols)
            if name == "MenuData_08D60":
                language = "english" if version["build"] == "pal-e" else "localized"
                row["source_path"] = f"regional/src/overlay/menu_{language}.c"
            if name in ("TitleData_06498", "Title2Data_0BD68"):
                row["source_path"] = "regional/src/overlay/" + Path(row["source_path"]).name
            if name in ("TitleRdata_00008", "Title2Rdata_00008"):
                serial = version["executable"].split("_")[1].replace(".", "")
                row["source_path"] = f"regional/src/overlay/{Path(file).stem.lower()}_{serial}.c"
        row.update(file=file, file_offset=hex(start))
        yield row, dict(name="overlay_data/" + name, size=row["size"], target_sha256=row["target_sha256"],
                        source_path=row["source_path"], symbol=name, categories=["overlay_data", scope["category"]])


def rebuild(version, scopes, directory=None, payloads=None):
    by_file = {s["file"]: s for s in scopes}
    for row, unit in layout(version, scopes):
        block = compile_object(row)[row["name"]]
        if sha(block) != unit["target_sha256"]:
            raise ValueError(f"Rebuilt overlay data differs at {row['name']}")
        raw = None
        if directory is not None:
            file = row["file"]
            scope = by_file[file]
            data = (payloads[scope["module"], scope["file_sha256"]] if "module" in scope
                    else (directory / file).read_bytes())
            if sha(data) != scope["file_sha256"]:
                raise ValueError(f"Overlay fingerprint differs at {file}")
            start = int(row["file_offset"], 16)
            raw = data[start:start + row["size"]]
            if block != raw:
                raise ValueError(f"Retail overlay data differs at {row['name']}")
        yield unit, block, raw
