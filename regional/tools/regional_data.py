from pathlib import Path
import hashlib
import json
import struct

from bootstrap_matching import ROOT
from inspect_psx_disc import Disc
import level_scripts
from level_script_asm import assemble, disassemble
from bnr_inventory import file_sha256

REGIONAL = ROOT / "regional"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def retail_scripts(disc_root, build):
    image, = [p for p in (disc_root / build).iterdir() if p.suffix.lower() == ".bin"]
    original = json.loads((REGIONAL / "disc_inventory.json").read_text())["builds"][build]
    if file_sha256(image) != original["disc_image_sha256"]:
        raise ValueError(f"{build}: incorrect disc image")
    disc = Disc(image)
    try:
        files = {r["path"]: r for r in disc.inventory() if r["path"].startswith("FOG/")}
        for ref in level_scripts.scope()["scripts"]:
            fog = files[ref["fog"]]
            header = disc.read(fog["lba"], 2048)
            if struct.unpack_from("<I", header)[0] != 0x80000001:
                raise ValueError(f"Invalid FOG header in {ref['fog']}")
            label, start, count = struct.unpack_from("<20sII", header, 16 + 14 * 28)
            name = label.split(b"\0", 1)[0].decode("ascii")
            if name != ref["name"] or not count or (start + count) * 2048 > fog["size"]:
                raise ValueError(f"Unexpected script record in {ref['fog']}")
            raw = disc.read(fog["lba"] + start, count * 2048)
            records, _, size = level_scripts.parse(raw)
            if size > len(raw) or any(b != 0xCD for b in raw[size:]):
                raise ValueError(f"Invalid script extent for {name}")
            yield dict(name=name, fog=ref["fog"], start_sector=start, sector_count=count,
                       records=records, size=size, sha256=sha(raw[:size])), raw[:size]
    finally:
        disc.f.close()


def script_rows(version):
    path = REGIONAL / "scripts" / version["build"] / "scope.json"
    rows = json.loads(path.read_text())
    result = []
    for row, ref in zip(rows, level_scripts.scope()["scripts"], strict=True):
        name = ref["name"]
        if row["name"] != name or row["fog"] != ref["fog"]:
            raise ValueError("Script tied to the wrong level")
        source = level_scripts.script_source(name)
        if row["sha256"] != ref["sha256"]:
            source = path.parent / source.name
        result.append(dict(name="level_script/" + name, size=row["size"], target_sha256=row["sha256"],
                           source_path=source.relative_to(ROOT).as_posix(), categories=["level_script"],
                           symbol="Script_" + name.replace(".", "_")))
    return result


def rebuild_scripts(version, disc_root=None):
    rows = script_rows(version)
    if disc_root is not None:
        target = list(retail_scripts(disc_root, version["build"]))
        scope = REGIONAL / "scripts" / version["build"] / "scope.json"
        if [record for record, _ in target] != json.loads(scope.read_text()):
            raise ValueError("Script placements differ from the authenticated retail image")
    for i, row in enumerate(rows):
        text = (ROOT / row["source_path"]).read_text(encoding="latin-1")
        block = assemble(text)
        if len(block) != row["size"] or sha(block) != row["target_sha256"]:
            raise ValueError(f"Reassembled script differs at {row['name']}")
        if disc_root is not None:
            raw = target[i][1]
            if block != raw:
                raise ValueError(f"Retail mismatch at {row['name']}")
            yield row, block, raw
        else:
            yield row, block, None

def definitions(b, scopes):
    import regional_sdk
    import pal_main
    import pal_overlay_data
    return (pal_main.plan(b)[2] + regional_sdk.tag_rows(b) + script_rows(b)
            + [unit for _, unit in pal_overlay_data.layout(b, scopes)])


def rebuild(b, scopes, raw=None, disc_root=None, directory=None, payloads=None):
    import pal_main
    import regional_sdk
    yield from pal_main.rebuild(b, raw)
    yield from regional_sdk.rebuild_tags(b, raw)
    yield from rebuild_scripts(b, disc_root)
    import pal_overlay_data
    yield from pal_overlay_data.rebuild(b, scopes, directory, payloads)


def add_data(out, units, b, scopes, raw, disc_root, directory, payloads):
    from elf32 import write_data_elf
    for index, (row, block, target) in enumerate(rebuild(b, scopes, raw, disc_root, directory, payloads)):
        name = f"data_{index}"
        write_data_elf(out / (name + ".target.elf"), target, row["symbol"])
        unit = {"name": row["name"], "target_path": name + ".target.elf",
                "metadata": {"source_path": row["source_path"],
                             "progress_categories": row["categories"], "complete": False}}
        if block is not None:
            write_data_elf(out / (name + ".base.elf"), block, row["symbol"])
            unit["base_path"] = name + ".base.elf"
        units.append(unit)


def verify_unit(unit, row):
    measures = unit["measures"]
    if (unit["metadata"].get("source_path") != row["source_path"]
            or unit["metadata"].get("progress_categories") != row["categories"]
            or int(measures["total_data"]) != row["size"]
            or int(measures.get("matched_data", 0)) != (row["size"] if row.get("recovered", True) else 0)
            or int(measures.get("total_code", 0))):
        raise ValueError(f"Unexpected regional data unit: {row['name']}")
