"""Map the US initialized sections to their PAL placements."""

from pathlib import Path
from collections import defaultdict
import json
import hashlib
import struct
import subprocess

from bootstrap_matching import ROOT
from data_progress import data_objects, main_data_scope, alignment_gaps
from match_data import data_linker_script, DATA_SECTIONS
from elf32 import read_elf

HERE = ROOT / "regional"
OUTPUT = ROOT / "local/build/regional-data"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def address(b, a):
    gp = int(b["runtime_gp"], 16) - 0x80121938
    code = int(b["code_end_exclusive"], 16) - 0x8010B510
    localized = b["build"] != "pal-e"
    if a < 0x8010B510:
        return a + (0x38 if a < 0x80020000 else code - 0x38 - 4 * (b["build"] == "pal-g"))
    if a < 0x80117D78:
        return a + code - 80 * (localized and a >= 0x8010DF90)
    if 0x8011FC0C <= a < 0x80120CF0:
        return a + gp + 32
    if a >= 0x80121B08:
        return a + gp + 4 + 4 * (a >= 0x80121B40) - 28 * (localized and a >= 0x80121FF4)
    return a + gp


def definitions(b):
    lang = b["build"][-1]
    local = lang != "e"
    variants = {"_ramsize": "ram_size", "hr1_etc": "split_screen",
                "cd_read_dma_mode": "cd_read", "sdata_80121A44": "vertical_rect",
                "sdata_80121AAC": "gp_globals", "sdata_80121E7C": "labels_" + lang,
                "sdata_80121EC0": "text_localized" if local else "text_en",
                "data_8011FC70": "startup_" + ("fis" if lang in "fis" else lang)}
    if lang == "g":
        variants["peek_etc"] = "german_peek"
    if local:
        variants["mcapitallettercoords_etc"] = "letter_coords"
    for item in data_objects()["objects"]:
        if item.get("accepted_opaque"):
            # The US acceptance is not evidence for PAL; plan() keeps this span target-only.
            continue
        name = item["name"]
        a = int(item["address"], 16)
        src = item["source_path"]
        key = Path(src).stem
        if key in variants:
            src = "regional/src/data/" + variants[key] + ".c"
        size = {"CD_read_dma_mode": 272, "_ramsize": 4}.get(name, item["size"])
        if name == "peek" and lang == "g":
            size -= 4
        if local and 0x8010D9F0 <= a < 0x8010DF90:
            if name == "mMiniLetterCoords":
                yield dict(name="palAccentCoords", size=92, address=hex(address(b, a)),
                           source_path="regional/src/data/accent_coords.c", section="rdata")
                yield dict(name="palAtlasParams", size=52, address=hex(address(b, a) + 92),
                           source_path="regional/src/data/accent_coords.c", section="rdata")
            if name == "jtbl_8010DA98":
                yield dict(name="palTextDispatch", size=1216, address=hex(address(b, a) - 24),
                           source_path="regional/src/data/text_dispatch.c", section="rdata")
            continue
        if local and 0x80121FD0 <= a < 0x80121FF4:
            if a >= 0x80121FD8:
                continue
            name = "palInvertedExclamation" if a == 0x80121FD0 else "palInvertedQuestion"
        if a in (0x80121B08, 0x80121B40):
            label = "palGpBeforeIdentity" if a == 0x80121B08 else "palGpAfterStreaming"
            yield dict(name=label, size=4, address=hex(address(b, a) - 4), source_path=src, section="sdata")
        yield dict(name=name, size=size, address=hex(address(b, a)), source_path=src,
                   section=item["section"])


def layout(b, pins):
    groups = defaultdict(list)
    for row in definitions(b):
        groups[row["source_path"]].append(row)
    for rows in groups.values():
        rows.sort(key=lambda r: int(r["address"], 16))
    return groups

def code_rows(b):
    return json.loads((HERE / "functions" / (b["version"] + ".json")).read_text())["functions"]


def plan(b):
    """Check every label, gap and section boundary before reporting any data."""
    pins = json.loads((HERE / "main_data" / (b["version"] + ".json")).read_text())
    groups = layout(b, pins)
    defs = [row for group in groups.values() for row in group]
    if {r["name"] for r in defs} != set(pins["targets"]) or len(defs) != len(pins["targets"]):
        raise ValueError("Missing or duplicate PAL data owner")
    scope = main_data_scope()
    padding = {(address(b, a), address(b, z)) for a, z in alignment_gaps(scope)}
    units = []
    for sec in scope["sections"]:
        section = sec["id"]
        rows = [r for r in defs if r["section"] == section]
        if section == "rdata":
            rows.append(dict(name="unrecovered_camera_range", size=144,
                             address=hex(address(b, 0x8010C260)), source_path="src/unrecovered/README.md"))
        cursor = address(b, int(sec["start"], 16))
        for row in sorted(rows, key=lambda r: int(r["address"], 16)):
            start = int(row["address"], 16)
            if (cursor, start) in padding:
                padding.remove((cursor, start))
            elif start != cursor:
                raise ValueError(f"Gap or overlap at {cursor:#x}, next {start:#x} {row['name']}")
            units.append(report_row(row, pins, section))
            cursor = start + row["size"]
        stop = address(b, int(sec["end"], 16))
        if (cursor, stop) in padding:
            padding.remove((cursor, stop))
        elif cursor != stop:
            raise ValueError(f"Unexpected {section} end at {cursor:#x}")
    if padding:
        raise ValueError("Unaccounted MAIN alignment")
    for row in defs:
        if row["section"] == "text":
            units.append(report_row(row, pins, "embedded"))
    return pins, groups, units


def report_row(row, pins, section):
    kind = {"data": "main_idata", "sdata": "main_sdata", "rdata": "main_rdata",
            "embedded": "main_embedded"}[section]
    symbol = row["name"]
    target = pins["targets"].get(symbol, sha(bytes(144)))
    return dict(name=f"main_data/{section}/{symbol}", size=row["size"], symbol=symbol,
                address=int(row["address"], 16), target_sha256=target, source_path=row["source_path"],
                categories=["main_data", kind], recovered=symbol != "unrecovered_camera_range")


def compile_group(version, source, rows, symbols, settings):
    """Compile the US data owner or its PAL variant and check the whole linked section."""
    work = OUTPUT / version / Path(source).stem
    work.mkdir(parents=True, exist_ok=True)
    pp, asm, obj, script, elf = [work / ("module." + ext) for ext in ("i", "s", "o", "ld", "elf")]
    def run(cmd, **kw):
        subprocess.run(cmd, check=True, cwd=ROOT, **kw)
    run(["cpp", "-P", "-DSF_PS1_MATCHING", "-nostdinc", "-Itools/ps1_compat", "-Iinclude",
         source, "-o", pp])
    run([f"local/toolchain/{settings['compiler']}/cc1", *settings["compiler_flags"], pp, "-o", asm])
    with asm.open("rb") as stream:
        run(["python3", "tools/maspsx_adapter.py", "--aspsx-version=" + settings["assembler_version"],
             "--run-assembler", "-o", obj.relative_to(ROOT)], stdin=stream)
    base = int(rows[0]["address"], 16)
    script.write_text(data_linker_script(base, symbols), encoding="ascii")
    run(["mipsel-linux-gnu-ld", "-T", script, "-o", elf, obj])
    linked = read_elf(elf)
    section, = [s for s in linked["sections"] if s["flags"] & 2 and s["size"]]
    size = sum(r["size"] for r in rows)
    if (section["address"] != base or section["name"] not in DATA_SECTIONS
            or section["size"] not in {size, (size + 15) & ~15} or any(section["data"][size:])):
        raise ValueError(f"Unexpected allocation in {source}")
    result = {}
    cursor = 0
    for row in rows:
        label, = [s for s in linked["symbols"] if s["name"] == row["name"]]
        if (label["value"] != base + cursor or label["size"] > row["size"]
                or int(row["address"], 16) != base + cursor):
            raise ValueError(f"Unexpected placement for {row['name']}")
        result[row["name"]] = section["data"][cursor:cursor + row["size"]]
        cursor += row["size"]
    return result


def rebuild(b, image=None):
    from concurrent.futures import ThreadPoolExecutor

    pins, groups, units = plan(b)
    settings = json.loads((ROOT / "config/shared_functions.json").read_text())
    def one(item):
        src, group = item
        return compile_group(b["version"], src, group, pins["symbols"].get(src, {}), settings)
    with ThreadPoolExecutor(max_workers=4) as pool:
        blocks = {n: data for result in pool.map(one, groups.items()) for n, data in result.items()}
    for row in units:
        block = blocks[row["symbol"]] if row["recovered"] else None
        if block is not None and (len(block) != row["size"] or sha(block) != row["target_sha256"]):
            raise ValueError(f"Rebuilt data differs at {row['name']}")
        raw = None
        if image is not None:
            offset = row["address"] - 0x80010000 + 2048
            raw = image[offset:offset + row["size"]]
            if sha(raw) != row["target_sha256"] or block is not None and block != raw:
                raise ValueError(f"Retail data differs at {row['name']}")
        yield row, block, raw
