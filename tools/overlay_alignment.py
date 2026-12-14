"""US standalone file gaps, not compiler-generated padding lengths."""

import struct


# File offsets, delay instruction, preceding function and next SDK export/data object.
GAPS = {
    "INIT": [(0x100EC, 0x100F0, 0, "SysInitMenuSoundBank", "InitData_100F0")],
    "MENU": [(0x8D5C, 0x8D60, 0, "MenuExecute", "MenuData_08D60")],
    "MOVIE": [
        (0x13EC, 0x13F0, 0x27BD0018, "MovieClose", "MOVIE_LIBPRESS_DecDCTReset"),
        (0x4304, 0x4310, 0x27BD0048, "_card_create2", "MOVIE_LIBCARD_A80__new_card"),
        (0x4554, 0x4560, 0, "MOVIE_LIBCARD_PATCH__copy_memcard_patch",
         "MOVIE_LIBCARD_A75_StartCARD2"),
    ],
    "TITLE": [(0x6494, 0x6498, 0, "TitleSaveScreen", "TitleData_06498")],
}

# Native pointer biases; MENU and MOVIE occupy the same address space at different times.
BASE = {"INIT": 0x8015E978, "MENU": 0x80146950, "MOVIE": 0x80146950, "TITLE": 0x80150950}


def exclude(units):
    """Remove only whole unrecovered gaps between the two verified owners."""
    omitted = set()
    for name, gaps in GAPS.items():
        rows = [r for r in units if r["file"] == f"BIN/{name}.OVL"]
        for start, end, _, before, after in gaps:
            left, = [r for r in rows if r["offset"] + r["size"] == start]
            right, = [r for r in rows if r["offset"] == end]
            gap, = [r for r in rows if r["offset"] < end and r["offset"] + r["size"] > start]
            if (gap["recovered"] or gap["kind"] != "code" or gap["offset"] != start
                    or gap["size"] != end - start or not left["recovered"] or not right["recovered"]
                    or left.get("function") != before
                    or right.get("function" if right.get("sdk") else "object") != after):
                raise ValueError(f"Invalid alignment owners: {name}+{start:#x}")
            omitted.add(gap["name"])
    return [r for r in units if r["name"] not in omitted]


def verify(row, raw):
    name = row["name"]
    gaps = GAPS.get(name, ())
    if not gaps:
        return 0
    base = BASE[name]
    low, high = int(row["code_start"], 16), int(row["code_end"], 16)
    for start, end, delay, _, _ in gaps:
        alignment = 16 if name == "MOVIE" else 8
        if (not low + 8 <= start < end <= high or (start + alignment - 1) & -alignment != end
                or (end == high) != (name != "MOVIE")
                or raw[start-8:start] != struct.pack("<II", 0x03E00008, delay)
                or raw[start:end] != bytes(end - start)):
            raise ValueError(f"Invalid retail alignment: {name}+{start:#x}")
    for offset in range(0, len(raw) - 3, 4):
        word, = struct.unpack_from("<I", raw, offset)
        target = word
        if low <= offset < high:
            op = word >> 26
            if op in (2, 3):
                target = (base & 0xF0000000) | ((word & 0x3FFFFFF) << 2)
            elif (op in (1, 4, 5, 6, 7)
                  or (16 <= op <= 19 and (word >> 21) & 31 == 8)):
                displacement, = struct.unpack_from("<h", raw, offset)
                target = base + offset + 4 + displacement * 4
        if any(start <= target - base < end for start, end, *_ in gaps):
            raise ValueError(f"Reference into alignment: {name}+{offset:#x}")
    return sum(end - start for start, end, *_ in gaps)
