"""Audit compiler alignment padding against the retail leases (local; needs retail images).

The assembler pads each compiled .text section to a 16-byte multiple with zero bytes.
When a source's functions do not end on a 16-byte boundary, the linked .text runs
`(-total) % 16` bytes past the last function.  If the retail image has zero bytes there
too, the padding is part of the retail allocation (whole-allocation exact).  Otherwise
the padding overlaps the start of the next retail routine: such rows are accepted only
under the user's unowned-alignment-pad rule (2026-12-06) and must carry
`"unowned_alignment_pad": {"bytes": N}` on the last function of the source.  Credit
always covers only the routine's own size; the pad bytes stay owned by what follows.

  python tools/verify_alignment_pad.py [--extracted DIR] [--list]
"""
import argparse
import json
import sys
from collections import defaultdict
from pathlib import Path

import source_units

ROOT = Path(__file__).resolve().parents[1]
FLAG = "unowned_alignment_pad"
MAIN_FILE_BASE = 0x80010000 - 0x800


def load(name):
    return json.loads((ROOT / "config" / name).read_text(encoding="utf-8"))


def rows_with_source(obj, out):
    if isinstance(obj, dict):
        if "name" in obj and "source_path" in obj and "size" in obj:
            out.append(obj)
        for value in obj.values():
            rows_with_source(value, out)
    elif isinstance(obj, list):
        for value in obj:
            rows_with_source(value, out)
    return out


def pad_after(source_path, total):
    if source_path.endswith(".s"):
        return 0  # hand-written assembly is assembled with -no-pad-sections
    return -total % 16


def classify(contents, start, end, source_path, flag):
    """Classify the compiled .text pad after the functions at [start, end) of an image.

    Returns (kind, pad, error): kind is "none" (no pad), "retail" (the retail image has
    zero fill there too, so the pad is inside the retail lease) or "unowned" (the pad
    overlaps the next retail routine and needs the flag)."""
    pad = pad_after(source_path, end - start)
    if pad and any(contents[end:end + pad]):
        if flag != {"bytes": pad}:
            return "unowned", pad, (f".text pad of {pad} bytes runs past the retail lease; "
                                    f"needs \"{FLAG}\": {{\"bytes\": {pad}}}")
        return "unowned", pad, None
    if flag is not None:
        return ("retail" if pad else "none"), pad, f"{FLAG} set but no pad runs past the retail lease"
    return ("retail" if pad else "none"), pad, None


def groups():
    """Yield (label, image path, [(file_offset, size, row)], source_path)."""
    shared = load("shared_functions.json")
    by_source = defaultdict(list)
    for row in shared["functions"]:
        by_source[source_units.key(row)].append((int(row["address"], 16) - MAIN_FILE_BASE, row["size"], row))
    for (source, _), items in by_source.items():
        yield "shared_functions.json", "SCUS_946.40", items, source
    code = load("overlay_code_scope.json")
    manifests = {}
    by_key = defaultdict(list)
    for credit in code["credited_exact_c"]:
        name = credit["source_manifest"]
        if name == "shared_functions.json":
            continue
        if name not in manifests:
            manifests[name] = rows_with_source(load(name), [])
        offset = int(credit["file_offset"], 16)
        candidates = [r for r in manifests[name] if r["name"] == credit["name"]]
        exact = [r for r in candidates if "target_file_offset" in r
                 and int(str(r["target_file_offset"]), 16) == offset]
        if exact:
            candidates = exact
        sources = {source_units.key(r) for r in candidates}
        if len(sources) != 1:
            raise SystemExit(f"cannot resolve the source of {name} {credit['name']}: {sorted(sources)}")
        row = candidates[0]
        by_key[(name, credit["file"], source_units.key(row))].append((offset, credit["size"], row))
    for (name, image, unit), items in by_key.items():
        # Uncredited rows that share the source (for example an 8-byte stub) are part
        # of the same linked .text, so they count toward its extent.
        have = {offset for offset, _, _ in items}
        for row in manifests[name]:
            if (source_units.key(row) == unit and "target_file_offset" in row
                    and row.get("target_file", image) == image):
                offset = int(str(row["target_file_offset"]), 16)
                if offset not in have:
                    items.append((offset, row["size"], row))
                    have.add(offset)
        yield name, image, items, unit[0]


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--extracted", type=Path,
                        default=Path(r"D:\Claude\SF3\analysis\retail\extracted"))
    parser.add_argument("--list", action="store_true", help="print every padded source")
    parser.add_argument("--suggest", type=Path, help="write the rows that need the flag as JSON")
    args = parser.parse_args()
    return run(args.extracted, args.list, args.suggest)


def run(extracted, list_all=False, suggest=None):
    """Check every credited US placement; return 0 when all pads are accounted for."""
    images, errors, flagged, retail_pad, need = {}, [], 0, 0, []
    for label, image, items, source in groups():
        if image not in images:
            images[image] = (Path(extracted) / image).read_bytes()
        contents = images[image]
        items.sort(key=lambda item: item[0])
        start = items[0][0]
        cursor = start
        for offset, size, _ in items:
            if offset != cursor:
                errors.append(f"{label} {source}: noncontiguous credited functions")
            cursor = offset + size
        last = items[-1][2]
        for _, _, row in items[:-1]:
            if FLAG in row:
                errors.append(f"{label} {row['name']}: {FLAG} must sit on the last function of {source}")
        kind, pad, error = classify(contents, start, cursor, source, last.get(FLAG))
        if error:
            errors.append(f"{label} {last['name']} ({source}): {error}")
        if kind == "unowned":
            need.append(dict(manifest=label, name=last["name"], image=image,
                             file_offset=hex(items[-1][0]), bytes=pad, source_path=source))
            flagged += not error
        elif kind == "retail":
            retail_pad += 1
        overruns = kind == "unowned"
        if list_all and pad:
            print(f"{'UNOWNED' if overruns else 'retail '} {pad:2d} {label} {image} "
                  f"0x{items[-1][0]:X} {last['name']} {source}")
    if suggest:
        Path(suggest).write_text(json.dumps(need, indent=1) + "\n", encoding="utf-8")
    print(f"padded sources: {flagged} flagged unowned alignment pads, {retail_pad} pads inside the retail lease")
    for error in errors:
        print("ERROR", error)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())


