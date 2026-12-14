"""Build closed, fixed-address US links from the original relocatable build outputs."""
from collections import defaultdict
from dataclasses import dataclass
import hashlib
import json
import os
from pathlib import Path
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf, write_text_elf
import match_data
import match_overlay_data
import match_sdk
import match_shared

BUILD = ROOT / "local/build/combined"
GP = 0x80121938
# Startup clears [0x801221D8,0x80146950). Only allocate supported views.
# The two player records have stride 0x594 (cas_process, collision_gobj2_hot_boxes).
RUNTIME = {
    "gLevelGameObjCount": (0x801222B4, 4),
    "gExeTick": (0x80122354, 4),
    "gMultiPlayerFlag": (0x80122374, 1),
    "gSystemTick": (0x801223B8, 4),
    "mCASDelayGobjID": (0x80122440, 2),
    "mCASDelayTime": (0x80122444, 4),
    "mCASDelayStartTime": (0x80122448, 4),
    "particleGroupPool": (0x8012255C, 4),
    "numGroups": (0x80122570, 2),
    "ssLevelScript": (0x80122764, 4),
    "ssCurrentScript": (0x8012277C, 4),
    "gPlayerInfo": (0x8012D79C, 0x594),
    "gPlayer2Info": (0x8012DD30, 0x594),
    "mStringCache": (0x8013B878, 64 * 28),
}
ALIASES = {
    "gGobjArray": "InitGlobal_80121C00",
    "gameObjectsInfo": "InitGlobal_80121BFC",
    "gameObjectsInfoAbs": "InitGlobal_80121BFC",
    "gameObjectsInfoNear": "InitGlobal_80121BFC",
    "gGobjArrayFar": "InitGlobal_80121C00",
    "gSystemTick_far": "gSystemTick",
    "gSystemTickAbs": "gSystemTick",
    "gMultiPlayerFlag_far": "gMultiPlayerFlag",
    "gMultiPlayerFlagFar": "gMultiPlayerFlag",
    "gPlayerInfoFar": "gPlayerInfo",
    "sf_gPlayer2Info": "gPlayer2Info",
    "gOtherPlayerInfo": "gPlayer2Info",
    "gPlayer2InfoFar": "gPlayer2Info",
}


@dataclass
class Object:
    path: Path
    section: str
    start: int
    size: int
    units: list
    exports: dict
    imports: dict


def candidate(path, units):
    """The isolated link supplies constraints, never bytes or definitions."""
    obj = read_elf(path)
    sections = [s for s in obj["sections"] if s["flags"] & 2 and s["size"]
                and s["name"] not in (".reginfo", ".MIPS.abiflags")]
    if len(sections) != 1 or obj["type"] != 1:
        return None
    section, = sections
    index = obj["sections"].index(section)
    ordered = sorted(units, key=lambda u: u["address"])
    start = cursor = ordered[0]["address"]
    for unit in ordered:
        if (unit["address"] != cursor or section["type"] != 1
                or bool(section["flags"] & 4) != (unit["kind"] == "code")):
            return None
        cursor += unit["size"]
    size = cursor - start
    if not size <= section["size"] < size + 16 or any(section["data"][size:]):
        return None
    for rel in obj["sections"]:
        if rel["name"] == ".rel" + section["name"]:
            if any(offset >= size for offset, _ in struct.iter_unpack("<II", rel["data"])):
                raise ValueError(f"Relocation in discarded tail: {path}")
    linked = read_elf(path.with_suffix(".elf"))
    values = {s["name"]: s["value"] for s in linked["symbols"] if s["binding"]}
    exports, imports = {}, {}
    for symbol in obj["symbols"]:
        if not symbol["binding"]:
            continue
        name = symbol["name"]
        if symbol["section"] == index and symbol["value"] < size:
            exports[name] = start + symbol["value"]
        elif not symbol["section"] and name in values:
            imports[name] = values[name]
        else:
            return None
    return Object(path, section["name"], start, size, ordered, exports, imports)


def sdk_payload(row, routine):
    raw, patches, _, definitions = routine
    size = row["size"]
    tail = row.get("unowned_alignment_pad", {}).get("bytes", 0)
    if (patches or row["symbol"] not in {name for name, _, _ in definitions.values()}
            or len(raw) != size + tail or any(raw[size:])
            or hashlib.sha256(raw[:size]).hexdigest() != row["target_sha256"]):
        raise ValueError(f"Not a relocation-free SDK export: {row['name']}")
    return raw[:size]


MATH_TABLES = {
    "SquareRoot0": "SQRT", "SquareRoot12": "SQRT",
    "rcos": "rsin_tbl", "sin_1": "rsin_tbl", "rsin": "sin_1",
    "RotMatrix": "rcossin_tbl", "RotMatrixYXZ": "rcossin_tbl",
    "ratan2": "ratan_tbl",
}


def math_object(row, routine):
    """Translate original LIBGTE patch expressions to MIPS REL, never from retail operands."""
    raw, patches, refs, defs = routine
    name = row["symbol"]
    if row["library"] != "LIBGTE.LIB" or len(raw) != row["size"]:
        raise ValueError(f"Unexpected LIBGTE extent: {name}")
    text, = [(sec, off) for n, sec, off in defs.values() if n == name]
    table = MATH_TABLES[name]
    code = bytearray(raw)
    relocations = []
    pending = None
    for offset, kind, expr in patches:
        addend = 0
        if expr[0] in (("op", 44), ("op", 46)) and expr[1][0] == "const":
            addend = expr[1][1] * (1 if expr[0][1] == 44 else -1)
            expr = expr[2]
        if kind == 0x4A and expr == ("secbase", text[0]):
            addend -= text[1]
            symbol = name
            if name == "rsin" and addend == len(raw) and (table, text[0], len(raw)) in defs.values():
                symbol, addend = table, 0
            if not 0 <= addend < len(raw) or addend % 4:
                raise ValueError(f"Jump outside {name}")
            field = addend >> 2
        elif kind in (0x52, 0x54) and (
                expr[0] == "sym" and refs[expr[1]] == table
                or expr[0] == "secbase" and (table, expr[1], 0) in defs.values()):
            symbol = table
            if kind == 0x52:
                if pending is not None:
                    raise ValueError("Unpaired LIBGTE high relocation")
                pending = addend
                field = ((addend + 0x8000) >> 16) & 0xFFFF
            else:
                if pending != addend:
                    raise ValueError("Inconsistent LIBGTE low relocation")
                pending = None
                field = addend & 0xFFFF
        else:
            raise ValueError(f"Unsupported {name} relocation at {offset:#x}")
        word, = struct.unpack_from("<I", raw, offset)
        struct.pack_into("<I", code, offset, (word & match_sdk.KEEP[kind]) | field)
        relocations.append((offset, {0x4A: 4, 0x52: 5, 0x54: 6}[kind], symbol))
    if pending is not None or {r[2] for r in relocations} - {name} != {table}:
        raise ValueError(f"Invalid LIBGTE references: {name}")
    return code, relocations


def sdk_inputs(matches, keys, data, private):
    """Private links contain original LIB text. CI can replay only their symbol interface."""
    approved = json.loads((ROOT / "config/sdk_link_exports.json").read_text())["symbols"]
    rows = [r for r in matches if r.get("sdk") and "module" in r and "object_text_offset" not in r]
    if [r["symbol"] for r in rows if r["symbol"] in approved] != approved:
        raise ValueError("Invalid SDK link inventory")
    if private:
        table = match_sdk.library_routines(Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib")))
    addresses = {r["symbol"]: r["address"] for r in data if r["recovered"] and "address" in r}
    addresses.update({r["symbol"]: int(r["address"], 16) for r in rows})
    objects, interface, names = [], {}, set()
    for row in rows:
        name = row["symbol"]
        if private:
            routine = table[row["library"], row["module"], name]
            if (not routine[1]) != (name in approved):
                raise ValueError(f"Changed SDK relocation inventory: {name}")
        if name not in approved and name not in MATH_TABLES:
            continue
        start = int(row["address"], 16)
        unit = dict(row, kind="code", address=start, name="core/" + keys[row["name"], start])
        if private:
            path = BUILD / "sdk" / f"{start:X}.o"
            imports = {}
            if name in MATH_TABLES:
                payload, relocs = math_object(row, routine)
                provider = MATH_TABLES[name]
                imports[provider] = addresses[provider]
            else:
                payload, relocs = sdk_payload(row, routine), []
            write_text_elf(path, payload, 0, name, relocatable=True, relocations=relocs)
            objects.append(Object(path, ".text", start, row["size"], [unit], {name: start}, imports))
        else:
            interface[name] = start
            names.add(unit["name"])
    return objects, interface, names


def closed(objects, resident, aliases=None):
    """Drop missing/wrong providers transitively; mutually dependent groups can stay."""
    active = {obj.start: obj for obj in objects}
    if len(active) != len(objects):
        raise ValueError("Duplicate object start")
    while True:
        providers = dict(resident)
        for obj in active.values():
            for name, address in obj.exports.items():
                if name in providers:
                    raise ValueError(f"Multiple definitions: {name}")
                providers[name] = address
        providers["_gp"] = GP
        for alias, owner in (aliases or {}).items():
            if owner in providers:
                if alias in providers:
                    raise ValueError(f"Duplicate alias: {alias}")
                providers[alias] = providers[owner]
        missing = [key for key, obj in active.items()
                   if any(providers.get(k) != v for k, v in obj.imports.items())]
        if not missing:
            return sorted(active.values(), key=lambda obj: obj.start)
        for key in missing:
            del active[key]


def trimmed(obj):
    # Only change sh_size: the assembler's zero overrun is not owned by this unit.
    data = bytearray(obj.path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    sections = read_elf(obj.path)["sections"]
    index, = [i for i, s in enumerate(sections) if s["name"] == obj.section]
    struct.pack_into("<I", data, shoff + index * 40 + 20, obj.size)
    return data


def link(target, objects, resident, image, base):
    runtime = RUNTIME if target == "MAIN" else {}
    aliases = ALIASES if target == "MAIN" else {}
    definitions = {k: v[0] for k, v in runtime.items()}
    group = closed(objects, {**resident, **definitions}, aliases)
    if not group:
        return set(), {}
    folder = BUILD / target
    folder.mkdir(parents=True, exist_ok=True)
    script = folder / "combined.ld"
    output = folder / "combined.elf"
    # MIPS ld --just-symbols can rebase section-relative imports to zero.
    # Export only the symbols consumed here, from the verified MAIN link.
    used = {name for obj in group for name in obj.imports if name in resident}
    lines = [f"{name} = {resident[name]:#x};" for name in sorted(used)]
    lines.extend([f"_gp = {GP:#x};", "SECTIONS {"])
    end = 0
    for obj in group:
        if obj.start < end:
            raise ValueError("Overlapping link inputs")
        end = obj.start + obj.size
        path = folder / f"u{obj.start:X}.o"
        path.write_bytes(trimmed(obj))
        lines.append(f".u{obj.start:X} {obj.start:#x} : SUBALIGN(1) "
                     f"{{ {path.relative_to(ROOT).as_posix()}({obj.section}) }}")
        definitions.update(obj.exports)
    for name, (address, size) in runtime.items():
        lines.append(f".bss.{name} {address:#x} (NOLOAD) : {{ {name} = .; . += {size}; }}")
    for alias, owner in aliases.items():
        if owner in definitions:
            lines.append(f"{alias} = {owner};")
            definitions[alias] = definitions[owner]
    lines.append("/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .gnu.attributes) }\n}")
    script.write_text("\n".join(lines) + "\n", encoding="ascii")
    command = ["mipsel-linux-gnu-ld", "-T", script.relative_to(ROOT).as_posix(),
               "-o", output.relative_to(ROOT).as_posix()]
    linux_run(command)
    result = read_elf(output)
    sections = {s["address"]: s for s in result["sections"] if s["flags"] & 2 and s["size"]}
    for name, (address, size) in runtime.items():
        bss = sections.pop(address)
        if (bss["type"], bss["size"], bss["flags"]) != (8, size, 3):
            raise ValueError(f"Incorrect BSS allocation: {name}")
    if set(sections) != {obj.start for obj in group}:
        raise ValueError(f"Unexpected sections in {target}")
    symbols = {s["name"]: s["value"] for s in result["symbols"] if s["binding"]}
    if any(symbols.get(k) != v for k, v in definitions.items()):
        raise ValueError(f"Incorrect symbol placement in {target}")
    names = set()
    for obj in group:
        part = sections[obj.start]
        if part["size"] != obj.size or part["type"] != 1:
            raise ValueError(f"Invalid combined placement: {obj.path}")
        for unit in obj.units:
            offset = unit["address"] - obj.start
            pos = unit["address"] - base
            payload = part["data"][offset:offset + unit["size"]]
            if (hashlib.sha256(payload).hexdigest() != unit["target_sha256"]
                    or image is not None and payload != image[pos:pos + unit["size"]]):
                raise ValueError(f"Combined link mismatch: {unit['name']}")
            names.add(unit["name"])
    print(f"{target}: linked {len(group)}/{len(objects)} candidates, {len(names)} units")
    return names, {name: symbols[name] for name in definitions}


def build(matches, keys, data, overlays, overlay_root, original=None, images=None):
    layout = json.loads(match_overlay_data.MANIFEST.read_text())
    bases = {file: int(row["load_address"], 16) for file, row in layout["files"].items()
             if file.endswith(".OVL")}
    parts = {part["unit"]: row["name"] for row in layout["objects"]
             for part in match_overlay_data.parts_of(row)}
    grouped = defaultdict(lambda: defaultdict(list))
    for row in matches:
        if not row["source_path"].startswith("src/"):
            continue
        root = match_sdk.BUILD / "source" if row.get("sdk") else match_shared.BUILD
        address = int(row["address"], 16)
        path = root / Path(row["source_path"]).stem / "module.o"
        grouped["MAIN"][path].append(dict(row, address=address, kind="code",
                                         name="core/" + keys[row["name"], address]))
    for row in data:
        if row["recovered"] and "address" in row and "sdk_tag" not in row:
            path = match_data.BUILD / Path(row["source_path"]).stem / "module.o"
            grouped["MAIN"][path].append(row)
    for row in overlays:
        file = row["file"]
        if file not in bases or not row["recovered"] or not row["source_path"].startswith("src/"):
            continue
        if row["kind"] == "data":
            name = parts[row["object"]]
            path = match_overlay_data.BUILD / name / (name + ".o")
        else:
            root = ROOT / "local/build/overlay_sdk_source" if row.get("sdk") else overlay_root(row)
            path = root / Path(row["source_path"]).stem / "module.o"
        grouped[file][path].append(dict(row, address=bases[file] + row["offset"]))

    def inputs(file):
        return [obj for path, rows in grouped[file].items() if (obj := candidate(path, rows))]

    sdk, interface, replay = sdk_inputs(matches, keys, data, original is not None)
    names, resident = link("MAIN", inputs("MAIN") + sdk, interface, original, 0x80010000 - 2048)
    if not set(MATH_TABLES.values()) <= (resident.keys() | interface.keys()):
        raise ValueError("Missing linked LIBGTE provider")
    names.update(replay)
    resident.update(interface)
    for file, base in bases.items():
        image = images[file] if images is not None else None
        linked, _ = link(Path(file).stem, inputs(file), resident, image, base)
        names.update(linked)
    return names


def verify_completion(report, names):
    units = report["units"]
    if {u["name"] for u in units if u["metadata"].get("complete")} != names:
        raise ValueError("Completion flags differ from combined links")

    def check(row, members):
        values = row["measures"]
        if values.get("complete_units", 0) != len(members):
            raise ValueError("Incorrect linked unit count")
        for kind in ("code", "data"):
            size = sum(int(u["measures"].get("total_" + kind, 0)) for u in members)
            total = int(values.get("total_" + kind, 0))
            if (int(values.get("complete_" + kind, 0)) != size
                    or size > int(values.get("matched_" + kind, 0))
                    or total and abs(values.get("complete_" + kind + "_percent", 0)
                                     - 100 * size / total) > 0.0001):
                raise ValueError(f"Invalid linked {kind} measures")

    complete = [u for u in units if u["name"] in names]
    check(report, complete)
    for category in report["categories"]:
        check(category, [u for u in complete if category["id"] in u["metadata"]["progress_categories"]])
    for unit in units:
        check(unit, [unit] if unit["name"] in names else [])
