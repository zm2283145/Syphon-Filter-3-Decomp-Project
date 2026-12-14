"""Build closed, fixed-address US links from the original relocatable build outputs."""
from collections import defaultdict
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf
import match_data
import match_overlay_data
import match_sdk
import match_shared

BUILD = ROOT / "local/build/combined"
GP = 0x80121938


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


def closed(objects, resident):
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
    group = closed(objects, resident)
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
    lines.append("/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .gnu.attributes) }\n}")
    script.write_text("\n".join(lines) + "\n", encoding="ascii")
    command = ["mipsel-linux-gnu-ld", "-T", script.relative_to(ROOT).as_posix(),
               "-o", output.relative_to(ROOT).as_posix()]
    linux_run(command)
    result = read_elf(output)
    sections = {s["address"]: s for s in result["sections"] if s["flags"] & 2 and s["size"]}
    if set(sections) != {obj.start for obj in group}:
        raise ValueError(f"Unexpected sections in {target}")
    symbols = {s["name"]: s["value"] for s in result["symbols"] if s["binding"]}
    exports, names = {}, set()
    for obj in group:
        part = sections[obj.start]
        if (part["size"] != obj.size or part["type"] != 1
                or any(symbols.get(k) != v for k, v in obj.exports.items())):
            raise ValueError(f"Invalid combined placement: {obj.path}")
        exports.update({name: symbols[name] for name in obj.exports})
        for unit in obj.units:
            offset = unit["address"] - obj.start
            pos = unit["address"] - base
            payload = part["data"][offset:offset + unit["size"]]
            if (hashlib.sha256(payload).hexdigest() != unit["target_sha256"]
                    or image is not None and payload != image[pos:pos + unit["size"]]):
                raise ValueError(f"Combined link mismatch: {unit['name']}")
            names.add(unit["name"])
    print(f"{target}: linked {len(group)}/{len(objects)} candidates, {len(names)} units")
    return names, exports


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

    names, resident = link("MAIN", inputs("MAIN"), {}, original, 0x80010000 - 2048)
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
