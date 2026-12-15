"""Partition the retail MAIN executable's initialized data for ByteMatch.

The scope covers .rdata, .data and .sdata (config/main_data_scope.json).
Every scoped byte is in exactly one report unit: either an exact
source-reconstructed data object (config/data_objects.json) or a
target-only gap. Only objects whose compiled bytes equal retail receive
matched data credit; code totals are not affected.
"""

import hashlib
import json
from pathlib import Path

import particle_storage
import sdk_tags

ROOT = Path(__file__).resolve().parents[1]
MAIN_DATA_SCOPE = ROOT / "config/main_data_scope.json"
DATA_OBJECTS = ROOT / "config/data_objects.json"
SDK_RANGES = ROOT / "config/sdk_ranges.json"
MAIN_CODE_EXCLUSIONS = ROOT / "config/main_code_exclusions.json"
SECTION_CATEGORY = {"rdata": "main_rdata", "data": "main_idata", "sdata": "main_sdata"}

# Number of relocated words before the first eight-byte alignment boundary.
SWITCH_WORDS = {
    "iGameCameraSetMode": 15, "PLAYERObjDispatch": 45, "PlayerEdgeGrabCASAnimCB": 69,
    "PlayerUseCAS": 17, "iSniperUpdateMode": 9, "iAddTargetCursor": 5,
    "iPlaceTargetCursor": 5, "InterfaceUpdate": 15, "iAnimateMenu": 25,
    "sf_func_8008022C": 9,
}

# PsyQ 4.4 member -> (archive, native section base, length, unowned [start,end) offsets).
# Keep the word-rounded allocations of existing data objects intact.
SDK_DATA_ALIGNMENT = {
    "GS_123": ("LIBGS", 0x8010E3A8, 144, ((140, 144),)),
    "SPRINTF": ("LIBC", 0x8010E438, 224, ((220, 224),)),
    "INTR": ("LIBETC", 0x8010E798, 112, ((108, 112),)),
    "PADENTRY": ("LIBPAD", 0x8010E808, 32, ((20, 32),)),
    "CDREAD": ("LIBCD", 0x8010E858, 80, ((68, 80),)),
    "ISO9660": ("LIBCD", 0x8010E8A8, 496, ((492, 496),)),
    "TYPE": ("LIBCD", 0x8010EB30, 32, ((24, 32),)),
    "INTR_DMA": ("LIBETC", 0x8010EBA0, 48, ((44, 48),)),
    "BIOS": ("LIBCD", 0x8010EBD0, 608, ((428, 432), (596, 608))),
    "S_SVA": ("LIBSPU", 0x8010EE70, 64, ((28, 32), (60, 64))),
    "SPU": ("LIBSPU", 0x8010EEB0, 80, ((72, 80),)),
    "RATAN": ("LIBGTE", 0x80119D5C, 2064, ((2052, 2064),)),
}


def sha256(data):
    return hashlib.sha256(data).hexdigest()


# The only user-accepted opaque object (docs/DATA.md#opaque-us-read-only-span):
# unreferenced zero bytes whose declarations, and whether any are padding, are unknown.
ACCEPTED_OPAQUE = ("opaque_8010C260", "rdata", 0x8010C260, 144, sha256(bytes(144)))


def main_data_scope():
    scope = json.loads(MAIN_DATA_SCOPE.read_text(encoding="utf-8"))
    if scope["schema_version"] != 1 or scope["version"] != "SCUS_946.40_MAIN":
        raise ValueError("Unexpected main data scope")
    sections = scope["sections"]
    if [row["id"] for row in sections] != list(SECTION_CATEGORY):
        raise ValueError("Main data scope needs rdata, data, sdata in order")
    previous = None
    for row in sections:
        start, end = int(row["start"], 16), int(row["end"], 16)
        if end <= start or (start | end) & 3 or (previous is not None and start != previous):
            raise ValueError("Main data sections must be contiguous and word aligned")
        previous = end
    return scope


def data_objects():
    manifest = json.loads(DATA_OBJECTS.read_text(encoding="utf-8"))
    if manifest["schema_version"] != 1 or manifest["version"] != "SCUS_946.40_MAIN":
        raise ValueError("Unexpected data object manifest")
    names = [row["name"] for row in manifest["objects"]]
    if len(names) != len(set(names)):
        raise ValueError("Duplicate data object name")
    embedded_rows = [row for row in
                     json.loads(MAIN_CODE_EXCLUSIONS.read_text(encoding="utf-8"))["ranges"]
                     if "data_symbol" in row]
    embedded = {row["data_symbol"]: row for row in embedded_rows}
    if len(embedded) != len(embedded_rows):
        raise ValueError("Duplicate named embedded data exclusion")
    for row in manifest["objects"]:
        source = Path(row["source_path"])
        if (not row["source_path"].startswith("src/data/") or ".." in source.parts
                or source.suffix not in (".c", ".s") or not (ROOT / source).is_file()):
            raise ValueError(f"Invalid data source path: {row['name']}")
        if (type(row["size"]) is not int or row["size"] <= 0
                or len(row["target_sha256"]) != 64):
            raise ValueError(f"Invalid data object: {row['name']}")
        if row["section"] == "text":
            exclusion = embedded.get(row["name"])
            if (exclusion is None or int(row["address"], 16) != int(exclusion["start"], 16)
                    or row["size"] != exclusion["size"]
                    or int(exclusion["end"], 16) - int(exclusion["start"], 16) != row["size"]
                    or row["target_sha256"] != exclusion["sha256"]):
                raise ValueError("Embedded data object must cover its complete named exclusion")
        elif row["section"] not in SECTION_CATEGORY:
            raise ValueError(f"Unknown initialized data section: {row['section']}")
        if "accepted_opaque" in row and (
                row["accepted_opaque"] is not True
                or (row["name"], row["section"], int(row["address"], 16), row["size"],
                    row["target_sha256"]) != ACCEPTED_OPAQUE):
            raise ValueError(f"Unaccepted opaque data object: {row['name']}")
    return manifest


def alignment_gaps(scope):
    """Only independently placed, complete alignment gaps may leave the report."""
    functions = json.loads((ROOT / "config/shared_functions.json").read_text(encoding="utf-8"))
    bases = {r["name"]: int(r["rdata_address"], 16) for r in functions["functions"]
             if r["name"] in SWITCH_WORDS and "rdata_address" in r}
    expected = {(name, bases[name] + 4 * count, 4) for name, count in SWITCH_WORDS.items()
                if name in bases}
    if len(expected) != len(SWITCH_WORDS):
        raise ValueError("Missing switch alignment owner")
    for name, (_, base, _, spans) in SDK_DATA_ALIGNMENT.items():
        expected.update((name, base + start, end - start) for start, end in spans)
    gaps = set()
    for row in scope["excluded"]:
        if "alignment" not in row:
            continue
        start, end = int(row["start"], 16), int(row["end"], 16)
        key = row["alignment"], start, end - start
        if key not in expected or row["sha256"] != sha256(bytes(end - start)):
            raise ValueError("Invalid MAIN data alignment")
        expected.remove(key)
        gaps.add((start, end))
    if expected:
        raise ValueError("Missing MAIN data alignment")
    return gaps


def main_data_units():
    scope = main_data_scope()
    padding = alignment_gaps(scope)
    objects = data_objects()["objects"]
    units = []
    for section in scope["sections"]:
        start, end = int(section["start"], 16), int(section["end"], 16)
        categories = ["main_data", SECTION_CATEGORY[section["id"]]]
        rows = sorted((row for row in objects if row["section"] == section["id"]),
                      key=lambda row: int(row["address"], 16))
        cursor = start

        def gap(stop):
            nonlocal cursor
            if (cursor, stop) in padding:
                padding.remove((cursor, stop))
                cursor = stop
                return
            if stop > cursor:
                units.append({"name": f"main_data/{section['id']}/unrecovered_{cursor:08X}",
                              "section": section["id"], "address": cursor,
                              "size": stop - cursor, "kind": "data",
                              "categories": categories, "recovered": False,
                              "source_path": "src/unrecovered/README.md",
                              "symbol": f"D_{cursor:08X}"})
                cursor = stop

        for row in rows:
            address = int(row["address"], 16)
            if address < cursor or address + row["size"] > end:
                raise ValueError(f"Overlapping or out-of-section data object: {row['name']}")
            gap(address)
            unit = {"name": f"main_data/{section['id']}/{row['name']}",
                    "section": section["id"], "address": address,
                    "size": row["size"], "kind": "data",
                    "categories": categories, "recovered": True,
                    "source_path": row["source_path"], "symbol": row["name"],
                    "target_sha256": row["target_sha256"]}
            if row.get("accepted_opaque"):
                unit["categories"] = categories + ["main_data_accepted_opaque"]
                unit["accepted_opaque"] = True
            units.append(unit)
            cursor = address + row["size"]
        gap(end)
    if padding:
        raise ValueError("MAIN data alignment must span a complete gap between objects")
    return units


def verify_main_data(raw):
    """Check the scoped sections against the retail PS-X EXE bytes."""
    load = int.from_bytes(raw[0x18:0x1C], "little")
    size = int.from_bytes(raw[0x1C:0x20], "little")
    scope = main_data_scope()
    for row in scope["sections"] + scope["excluded"]:
        start, end = int(row["start"], 16), int(row["end"], 16)
        if start < load or end > load + size:
            raise ValueError("Main data range outside the PS-X payload")
        if sha256(raw[2048 + start - load:2048 + end - load]) != row["sha256"]:
            raise ValueError(f"Main data fingerprint changed at {row['start']}")
    for unit in main_data_units() + embedded_data_units():
        payload = raw[2048 + unit["address"] - load:2048 + unit["address"] + unit["size"] - load]
        if unit["recovered"] and sha256(payload) != unit["target_sha256"]:
            raise ValueError(f"Retail data fingerprint mismatch: {unit['name']}")
    return load


def sdk_range():
    """[start, end) of the Sony SDK library code at the end of MAIN .text."""
    data = json.loads(SDK_RANGES.read_text(encoding="utf-8"))
    start, end = int(data["start"], 16), int(data["end_exclusive"], 16)
    runs = data["runs"]
    if (data["schema_version"] != 1 or not runs or int(runs[0]["start"], 16) != start
            or int(runs[-1]["end"], 16) != end
            or any(a["end"] != b["start"] for a, b in zip(runs, runs[1:]))):
        raise ValueError("SDK runs must tile the SDK range")
    return start, end


def main_code_exclusions():
    """Sorted [(start, end, sha256)] of non-code ranges left out of the main_code denominator."""
    data = json.loads(MAIN_CODE_EXCLUSIONS.read_text(encoding="utf-8"))
    rows = sorted((int(r["start"], 16), int(r["end"], 16), r["sha256"]) for r in data["ranges"])
    if data["schema_version"] != 1 or any(
            s >= e or (s | e) & 3 or e - s != r["size"] for (s, e, _), r in zip(
                rows, sorted(data["ranges"], key=lambda r: int(r["start"], 16)))):
        raise ValueError("Invalid main-code exclusion ranges")
    if any(a[1] > b[0] for a, b in zip(rows, rows[1:])):
        raise ValueError("Overlapping main-code exclusion ranges")
    functions = json.loads((ROOT / "config/sdk_functions.json").read_text(encoding="utf-8"))["functions"]
    verify_sdk_boundaries(data["ranges"], functions)
    return rows


def verify_sdk_boundaries(ranges, functions):
    owners = {r["name"]: r for r in functions}
    for row in ranges:
        if "sdk_alignment" not in row:
            continue
        before, after = (owners.get(name) for name in row["sdk_alignment"])
        size = row["size"]
        if (not before or not after or size not in (4, 8, 12)
                or row["sha256"] != hashlib.sha256(bytes(size)).hexdigest()
                or int(row["end"], 16) - int(row["start"], 16) != size
                or int(before["address"], 16) + before["size"] != int(row["start"], 16)
                or int(after["address"], 16) != int(row["end"], 16)
                or "sdk_tag" in row or "data_symbol" in row):
            raise ValueError("Invalid SDK alignment boundary")


def main_code_total(start, end):
    """Bytes of [start, end) counted as main code (excluded non-code ranges removed)."""
    total = end - start
    for low, high, _ in main_code_exclusions():
        if not start <= low < high <= end:
            raise ValueError("Main-code exclusion outside the code range")
        total -= high - low
    return total


def sdk_code_total():
    start, end = sdk_range()
    return end - start - sum(high - low for low, high, _ in main_code_exclusions()
                             if start <= low and high <= end)


def main_asm_routines():
    """Address -> size of every MAIN routine matched as hand-written assembly (src/asm/*.s)."""
    global _MAIN_ASM
    if _MAIN_ASM is None:
        rows = json.loads((ROOT / "config/shared_functions.json").read_text(
            encoding="utf-8"))["functions"]
        _MAIN_ASM = {int(row["address"], 16): particle_storage.code_size(row) for row in rows
                     if row["source_path"].endswith(".s")}
    return _MAIN_ASM


_MAIN_ASM = None


def main_code_categories(address):
    start, end = sdk_range()
    categories = ["main_code", "sdk_library"] if start <= address < end else ["main_code"]
    # Hand-written assembly is also shown on its own, apart from C-matched code.
    if address in main_asm_routines():
        categories.append("main_asm")
    return categories


def embedded_data_units():
    """Initialized tables in text; credit only complete, verified data objects."""
    scope = json.loads(MAIN_CODE_EXCLUSIONS.read_text(encoding="utf-8"))
    objects = {row["name"]: row for row in data_objects()["objects"] if row["section"] == "text"}
    result = []
    for row in scope["ranges"]:
        if "data_symbol" not in row:
            continue
        source = objects.get(row["data_symbol"])
        unit = {"name": f"main_data/text/{row['data_symbol']}",
                "symbol": row["data_symbol"], "kind": "data", "recovered": source is not None,
                "address": int(row["start"], 16), "size": row["size"],
                "source_path": source["source_path"] if source else "src/unrecovered/README.md",
                "categories": ["main_data", "main_text_data"]}
        if source:
            unit["target_sha256"] = source["target_sha256"]
        result.append(unit)
    return result


def extra_data_units():
    """Main executable data units followed by level script units."""
    import level_scripts
    ranges = json.loads(MAIN_CODE_EXCLUSIONS.read_text(encoding="utf-8"))["ranges"]
    functions = json.loads((ROOT / "config/sdk_functions.json").read_text(encoding="utf-8"))["functions"]
    return (main_data_units() + embedded_data_units() + sdk_tags.units(ranges, functions)
            + level_scripts.script_units())


def category_definitions():
    return [{"id": "main_data", "name": "Main executable data"},
            {"id": "main_text_data", "name": "Initialized data embedded in MAIN text"},
            {"id": "main_data_sdk", "name": "PsyQ library signatures"},
            {"id": "main_rdata", "name": "Main read-only data (.rdata)"},
            {"id": "main_idata", "name": "Main initialized data (.data)"},
            {"id": "main_sdata", "name": "Main small data (.sdata)"},
            {"id": "main_data_accepted_opaque",
             "name": "Main data accepted as opaque storage (semantics unknown)"},
            {"id": "sdk_library", "name": "Sony SDK library code (PsyQ, 989snd)"},
            {"id": "level_script", "name": "Level scripts (FOG .SS bytecode)"}] + (
                [{"id": "main_asm", "name": "Main code matched as hand-written assembly"}]
                if main_asm_routines() else [])


def main_unit_keys():
    """objdiff unit key of every credited MAIN routine, keyed by (name, address).

    Routine names come from the prototype maps, and SF3 has two kinds of clash:
    one name at two addresses, and names that differ only by letter case (their
    report files collide on case-insensitive file systems). A clashing name gets
    its address appended (Name_8001ABCD); every other name is used as it is.
    """
    from collections import Counter
    rows = [row for manifest in ("shared_functions.json", "sdk_functions.json")
            for row in json.loads((ROOT / "config" / manifest).read_text(
                encoding="utf-8"))["functions"]]
    counts = Counter(row["name"].lower() for row in rows)
    keys = {}
    for row in rows:
        address = int(row["address"], 16)
        if (row["name"], address) in keys:
            raise ValueError(f"Duplicate MAIN routine: {row['name']}")
        keys[(row["name"], address)] = (row["name"] if counts[row["name"].lower()] == 1
                                        else f"{row['name']}_{address:08X}")
    if len({key.lower() for key in keys.values()}) != len(keys):
        raise ValueError("Ambiguous MAIN routine unit names")
    return keys
