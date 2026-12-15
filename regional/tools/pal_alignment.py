"""PAL overlay alignment with independently verified US boundaries and regional owners."""

from pathlib import Path
import struct

from overlay_alignment import GAPS
import pal_overlay_data


def ranges(b, scopes, rows):
    # PAL MENU consumes the US end gap with code. Never apply the US MENU exception.
    data = {(r["file"], int(r["file_offset"], 16)): r["name"]
            for r, _ in pal_overlay_data.layout(b, scopes)}
    result = {}
    for scope in scopes:
        file = scope["file"]
        name = Path(file).stem
        if name not in ("MOVIE", "TITLE", "INIT"):
            continue
        members = [r for r in rows if r["file"] == file]
        result[file] = []
        for start, end, delay, before, after in GAPS[name]:
            left, = [r for r in members if int(r["file_offset"], 16) + r["size"] == start]
            right = ([r["name"] for r in members if int(r["file_offset"], 16) == end]
                     if end < int(scope["code_end"], 16) else [data.get((file, end))])
            if (left["name"] != before or right != [after]
                    or any(int(r["file_offset"], 16) < end and
                           int(r["file_offset"], 16) + r["size"] > start for r in members)):
                raise ValueError(f"Invalid alignment owners in {file} at {start:#x}")
            result[file].append((start, end))
    return result


def verify(scope, image, rows):
    file = scope["file"]
    name = Path(file).stem
    if name not in ("MOVIE", "TITLE", "INIT"):
        return
    base, = {int(r["link_address"], 16) - int(r["file_offset"], 16)
             for r in rows if r["file"] == file and "link_address" in r}
    low, high = int(scope["code_start"], 16), int(scope["code_end"], 16)
    gap_words = set()
    for start, end, delay, _, _ in GAPS[name]:
        alignment = 16 if name == "MOVIE" else 8
        if (not low + 8 <= start < end <= high or (start + alignment - 1) & -alignment != end
                or image[start - 8:start] != struct.pack("<II", 0x03E00008, delay)
                or image[start:end] != bytes(end - start)):
            raise ValueError(f"Invalid retail alignment in {file} at {start:#x}")
        gap_words.update(range(base + start, base + end))
    for offset in range(0, len(image) - 3, 4):
        target, = struct.unpack_from("<I", image, offset)
        if low <= offset < high:
            op = target >> 26
            if op in (2, 3):
                target = (base & 0xF0000000) | ((target & 0x3FFFFFF) << 2)
            elif op in (1, 4, 5, 6, 7) or (16 <= op <= 19 and (target >> 21) & 31 == 8):
                displacement, = struct.unpack_from("<h", image, offset)
                target = base + offset + 4 + displacement * 4
        if target in gap_words:
            raise ValueError(f"Reference into regional alignment at {file} + {offset:#x}")
