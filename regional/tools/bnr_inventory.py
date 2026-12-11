"""Replay regional packed BNR inventory without changing ByteMatch credit."""

import argparse
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "docs/formats/tools")]
from hog import parse
from inspect_psx_disc import Disc
from verify_level_overlays import check, file_sha256, records_from_fog, sha256

BUILDS = ("retail", "pal-e", "pal-f", "pal-g", "pal-i", "pal-s")
OUTPUT = ROOT / "regional/bnr_inventory.json"
JR_RA = 0x03E00008


def load(path):
    return json.loads((ROOT / path).read_bytes())


def packed_modules(image, fog_scope):
    disc = Disc(image)
    sector_bytes = fog_scope["sector_user_bytes"]
    try:
        for row in disc.inventory():
            path = row["path"]
            if not (path.startswith(("FOG/", "FOG2/")) and path.endswith(".FOG")):
                continue
            fog = disc.read(row["lba"], row["size"])
            check(len(fog), row["size"], path)
            _, entries = records_from_fog(fog, fog_scope)
            name, sector, count = entries[2]
            check(name, "DLF.RFF", path)
            dlf = fog[sector * sector_bytes:(sector + count) * sector_bytes]
            offset, size = struct.unpack_from("<II", dlf, 0x6C)
            if offset < 0x74 or offset + size > len(dlf):
                raise ValueError(f"{path}: BNR archive exceeds DLF extent")
            if size == 0:
                continue
            if size < 20:
                raise ValueError(f"{path}: truncated BNR archive header")
            hog = dlf[offset:offset + size]
            _, blocks = parse(hog)
            for name, start, size in blocks:
                if name.startswith("OBJ_") and name.endswith(".BNR"):
                    if not (0 <= start < start + size <= len(hog)):
                        raise ValueError(f"{path}: invalid extent for {name}")
                    yield name, hog[start:start + size]
    finally:
        disc.f.close()


def bounds(payload):
    """Apply the US return-plus-delay rule, not a proof of PAL code ownership."""
    for offset in range((len(payload) & ~3) - 4, -1, -4):
        if struct.unpack_from("<I", payload, offset)[0] == JR_RA:
            if offset + 8 <= len(payload):
                return offset + 8
            break
    return None


def describe(payload, end):
    result = {"size": len(payload), "scope": "unknown"}
    if end is not None:
        tail = payload[end:]
        result.update(
            scope="last_jr_ra_plus_delay",
            code_end=end,
            code_sha256=sha256(payload[:end]),
            tail_sha256=sha256(tail),
            tail_nonzero=any(tail),
        )
    return result


def verified_payloads(disc_root, build, original, fog_scope):
    images = [p for p in (disc_root / build).iterdir() if p.suffix.lower() == ".bin"]
    check(len(images), 1, f"{build} disc image count")
    image, = images
    check(file_sha256(image), original["disc_image_sha256"], f"{build} disc SHA256")
    found = {}
    payloads, counts = {}, {}
    for name, payload in packed_modules(image, fog_scope):
        digest = sha256(payload)
        found.setdefault(name, set()).add(digest)
        key = (name, digest)
        payloads.setdefault(key, payload)
        counts[key] = counts.get(key, 0) + 1
    expected = {name: set(hashes) for name, hashes in original["dlf_obj_modules"].items()}
    check(set(found), set(expected), f"{build} packed module names")
    for name, hashes in expected.items():
        check(found[name], hashes, f"{build} {name} packed hashes")
    return payloads, counts


def report_payloads(disc_root, build):
    original = load("regional/disc_inventory.json")["builds"][build]
    payloads, counts = verified_payloads(disc_root, build, original, load("config/level_overlay_scope.json"))
    expected = {(name, digest): variant["placements"][build]
                for name, versions in load("regional/bnr_inventory.json")["modules"].items()
                for digest, variant in versions.items() if build in variant["placements"]}
    check(counts, expected, f"{build} regional BNR placements")
    return payloads


def build_inventory(disc_root):
    original = load("regional/disc_inventory.json")["builds"]
    fog_scope = load("config/level_overlay_scope.json")
    us_scope = {r["name"]: r for r in load("config/bnr_module_scope.json")["modules"]}
    modules = {}
    for build in BUILDS:
        payloads, counts = verified_payloads(disc_root, build, original[build], fog_scope)
        for (name, digest), payload in payloads.items():
            versions = modules.setdefault(name, {})
            if digest not in versions:
                end = bounds(payload)
                scope = us_scope.get(name)
                us_end = int(scope["code"]["end"], 16) if scope is not None else None
                if build == "retail":
                    if scope is None:
                        raise ValueError(f"{name}: no published US scope")
                    check((digest, len(payload)), (scope["file_sha256"], scope["file_size"]), name)
                    check(end, us_end, f"{name} US code end")
                    check(sha256(payload[:end]), scope["code"]["sha256"], f"{name} US code SHA256")
                versions[digest] = {**describe(payload, end if end == us_end else None),
                                    "placements": {}}
            versions[digest]["placements"][build] = counts[name, digest]
            if build == "retail":
                check(counts[name, digest], len(us_scope[name]["placements"]),
                      f"{name} US packed placement count")
    return {"schema_version": 1, "builds": list(BUILDS), "modules": modules}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("disc_root", type=Path, help="directory with one image per retail/pal-* subdirectory")
    parser.add_argument("--generate", action="store_true", help="write the inventory instead of verifying it")
    args = parser.parse_args()
    result = build_inventory(args.disc_root)
    if args.generate:
        OUTPUT.write_bytes((json.dumps(result, indent=2, sort_keys=True) + "\n").encode())
    else:
        check(result, load("regional/bnr_inventory.json"), "regional BNR inventory")
    print(f"Verified packed BNR inventory for {len(BUILDS)} builds and {len(result['modules'])} modules.")


if __name__ == "__main__":
    main()
