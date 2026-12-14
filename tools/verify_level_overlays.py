"""Verify and optionally extract SF3 retail level overlays from a raw/cooked disc.

No game bytes are stored in the repository. Extracted files belong under local/.
Usage: python tools/verify_level_overlays.py IMAGE.bin [--out local/level_overlays]
"""

import argparse
import hashlib
import json
import struct
from pathlib import Path

from inspect_psx_disc import Disc


SCOPE = Path(__file__).resolve().parents[1] / "config" / "level_overlay_scope.json"


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def file_sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as source:
        for block in iter(lambda: source.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def check(actual, expected, label):
    if actual != expected:
        raise ValueError(f"{label}: expected {expected!r}, got {actual!r}")


def records_from_fog(data, scope):
    marker, declared_sectors, reserved1, reserved2 = struct.unpack_from("<IIII", data)
    check(marker, scope["fog_header_marker"], "FOG marker")
    check((reserved1, reserved2), (0, 0), "FOG reserved words")
    entries = []
    for index in range(scope["fog_entry_count"]):
        offset = scope["fog_entry_offset"] + index * scope["fog_entry_stride"]
        raw = data[offset:offset + scope["fog_entry_stride"]]
        check(len(raw), scope["fog_entry_stride"], f"FOG record {index} length")
        name = raw[:20].split(b"\0", 1)[0].decode("ascii")
        start, count = struct.unpack_from("<II", raw, 20)
        # Some declared slots (for example VRAM1.HOG) are intentionally empty.
        if not name or (count and start < 1) or (not count and start != 0):
            raise ValueError(f"Invalid FOG record {index}: {name}, {start}, {count}")
        entries.append((name, start, count))
    check(max(start + count for _, start, count in entries), declared_sectors,
          "FOG declared logical sectors")
    if declared_sectors * scope["sector_user_bytes"] > len(data):
        raise ValueError("FOG logical extent exceeds ISO file")
    if any(byte != 0xCD for byte in data[declared_sectors * scope["sector_user_bytes"]:]):
        raise ValueError("FOG ISO trailer is not 0xCD fill")
    return declared_sectors, entries


def verify(image, out=None, check_placement=None):
    scope = json.loads(SCOPE.read_text(encoding="utf-8"))
    check(file_sha256(image), scope["image_sha256"], "retail image SHA256")
    disc = Disc(image)
    inventory = {row["path"]: row for row in disc.inventory()}
    modules = {module["name"]: module for module in scope["modules"]}
    check(len(modules), 5, "unique module count")
    check(len(scope["placements"]), 39, "FOG and FOG2 placement count")
    seen = set()
    for placement in scope["placements"]:
        path = placement["fog_path"]
        row = inventory[path]
        check((row["lba"], row["size"]),
              (placement["fog_lba"], placement["fog_size"]), path + " ISO extent")
        fog = disc.read(row["lba"], row["size"])
        check(len(fog), row["size"], path + " read length")
        check(sha256(fog), placement["fog_sha256"], path + " SHA256")
        declared, entries = records_from_fog(fog, scope)
        check(declared, placement["declared_sectors"], path + " declared sectors")
        name, start, count = entries[scope["overlay_entry_index"]]
        check((name, start, count),
              (placement["name"], placement["start_sector"], placement["sector_count"]),
              path + " overlay record")
        check(row["lba"] + start, placement["raw_lba"], path + " raw LBA")
        module = modules[name]
        payload = fog[start * 2048:(start + count) * 2048]
        check(len(payload), count * 2048, path + " payload length")
        check(count, module["sector_count"], name + " sector count")
        check(sha256(payload), placement["sector_sha256"], path + " sector SHA256")
        check(sha256(payload), module["sector_sha256"], name + " canonical sector SHA256")
        end = module["meaningful_end"]
        check(sha256(payload[:end]), module["meaningful_sha256"], name + " meaningful SHA256")
        if any(byte != 0xCD for byte in payload[end:]):
            raise ValueError(f"{path}: overlay sector padding is not 0xCD fill")
        code_start, code_end = module["code_start"], module["code_end"]
        if not 0x28 <= code_start < code_end <= end:
            raise ValueError(f"{name}: invalid conservative code interval")
        check(sha256(payload[code_start:code_end]), module["code_sha256"], name + " code SHA256")
        check(sha256(payload[:code_start]), module["pre_code_sha256"], name + " pre-code SHA256")
        check(sha256(payload[code_end:end]), module["post_code_sha256"], name + " post-code SHA256")
        check(sha256(payload[module["header_start"]:module["header_end"]]),
              module["header_sha256"], name + " header SHA256")
        check(struct.unpack_from("<I", payload)[0], module["first_word"], name + " first word")
        check(payload[code_end - 8:code_end], b"\x08\x00\xe0\x03\0\0\0\0",
              name + " final JR RA / NOP")
        if check_placement is not None:
            check_placement(path, name, entries, fog)
        seen.add(name)
        if out:
            out.mkdir(parents=True, exist_ok=True)
            # One canonical copy of GENERIC; all 16 placements must still verify.
            target = out / name
            if target.exists():
                check(sha256(target.read_bytes()), module["sector_sha256"],
                      str(target) + " existing extraction SHA256")
            else:
                target.write_bytes(payload)
    check(seen, set(modules), "verified unique modules")
    total_code = sum(module["code_end"] - module["code_start"] for module in modules.values())
    print(f"Verified {len(scope['placements'])} retail placements, "
          f"{len(modules)} unique level overlays, {total_code} scoped code bytes")
    if out:
        print(f"Extracted canonical sector payloads to {out}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path, help="SF3 NTSC-U retail BIN or ISO image")
    parser.add_argument("--out", type=Path, help="Optional local extraction directory")
    args = parser.parse_args()
    verify(args.image, args.out)


if __name__ == "__main__":
    main()
