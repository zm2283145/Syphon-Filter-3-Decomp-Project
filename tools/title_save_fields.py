"""Prove the two title selection rectangles and the default save-screen fields."""
import struct
from elf32 import read_elf

# Cold TITLE save enters from mode 16. The path clears the depth, then pushes
# three descriptor pairs. This is a witnessed storage extent only. It says
# nothing about maximum depth on other paths.
TAIL = {"mNewMenu": (0x8015E580, 4), "mTitleModeStack": (0x8015E590, 3 * 4)}
VIEWS = {"mContinueToNextLevel": "D_80157418", "mTitleMode": "D_8015741C"}


def _check(obj, symbols, pairs, words):
    elf = read_elf(obj.path)
    raw, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    rel = [(p, t & 255, elf["symbols"][t >> 8]["name"]) for s in elf["sections"]
           if s["name"] == ".rel.text" for p, t in struct.iter_unpack("<II", s["data"])]
    if (obj.section != ".text" or elf["type"] != 1
            or any(obj.imports.get(n) != a for n, a in symbols.items())
            or any([(p, t) for p, t, name in rel if name == n] != sites for n, sites in pairs.items())
            or any(struct.unpack_from("<I", raw, p)[0] != w for p, w in words.items())):
        raise ValueError(f"Incorrect title state references at {obj.start:#x}")


def _check_default(objects, runtime, shift=0, tail_shift=0):
    if any(runtime.get(n) != (a + tail_shift, size) for n, (a, size) in TAIL.items()):
        raise ValueError("Incorrect TITLE stack or menu state storage")
    start, = [o for o in objects if "iTitleStart" in o.exports]
    save, = [o for o in objects if "TitleSaveScreen" in o.exports]
    push, = [o for o in objects if "iTitlePushMode" in o.exports]
    if (save.start != 0x80156D78 + shift or push.start != 0x80151AF4 + shift
            or start.exports["iTitleStart"] != 0x80151D80 + shift):
        raise ValueError("Unexpected TITLE save or startup provider")
    _check(start, {"mTitleModeDepth": 0x80157420 + shift},
           {"mTitleModeDepth": [(0xC0, 5), (0xC4, 6)]}, {0xC4: 0xAC200000})
    _check(save, {"mContinueToNextLevel": 0x80157418 + shift, "iTitlePushMode": push.start},
           {"mContinueToNextLevel": [(0x14, 5), (0x18, 6)],
            "iTitlePushMode": [(0x2C, 4), (0x34, 4), (0x3C, 4)]},
           {0x18: 0xAC240000, 0x30: 0x00002021, 0x38: 0x24040002, 0x40: 0x24040005})
    _check(push, {"mTitleMode": 0x8015741C + shift, "mTitleModeDepth": 0x80157420 + shift,
                  "mTitleModeStack": 0x8015E590 + tail_shift, "mCurItem": 0x80157424 + shift,
                  "iTitleSetMode": 0x80151A08 + shift},
           {"mTitleModeStack": [(0x2C, 5), (0x34, 6), (0x4C, 5), (0x54, 6)],
            "mTitleModeDepth": [(0x1C, 5), (0x20, 6), (0x44, 5), (0x48, 6)],
            "iTitleSetMode": [(0x58, 4)]},
           {0x10: 0x24020003, 0x14: 0x10620010, 0x28: 0x00022080,
            0x30: 0x00240821, 0x34: 0xA4230002, 0x40: 0x24420001, 0x48: 0xAC220000,
            0x50: 0x00240821, 0x54: 0xA4230000})


def corners(bank, objects, runtime, *, shift=0, tail_shift=0):
    """Four word stores per corner clear bytes 16 through 31 of two 32-byte records."""
    if bank == "TITLE":
        _check_default(objects, runtime, shift, tail_shift)
    base, site, entry = {
        "TITLE": (0x80158EF0, 0x74, 0x80151A08),
    }[bank]
    setter, = [o for o in objects if "iTitleSetMode" in o.exports]
    if setter.start != entry + shift or runtime.get("mTitleSelectionCorners") != (base + shift, 64):
        raise ValueError(f"Missing {bank} selection rectangle storage")
    fields = {f"D_{base+delta:08X}": delta for delta in (16, 48)}
    for name, delta in fields.items():
        start = site + delta - 16
        pairs = [(start + i*8 + shift, kind) for i in range(4) for shift, kind in ((0, 5), (4, 6))]
        words = {start + i*8 + 4: 0xAC200000 | (12 - 4*i) for i in range(4)}
        _check(setter, {name: base + shift + delta}, {name: pairs}, words)
    if bank == "TITLE":
        _check(setter, {"mNewMenu": TAIL["mNewMenu"][0] + tail_shift}, {"mNewMenu": [(0x4C, 5), (0x50, 6)]},
               {0x48: 0x24020001, 0x50: 0xAC220000})
    return {"mTitleSelectionCorners": fields}
