"""Verify the state-4 title bank and its single MOVIE memory-card import."""
from dataclasses import replace
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf

PACKET_SLOT = 0x8015E5F0


def check_packet_owner(bank, exports):
    start = {"TITLE": 0x80151D80, "TITLE2": 0x80152DA8}[bank]
    if exports.get("mData") != PACKET_SLOT or exports.get("iTitleStart") != start:
        raise ValueError(f"Missing {bank} display packet producer")


def _relocs(elf, section=".rel.text"):
    return [(pos, info & 255, elf["symbols"][info >> 8]["name"])
            for sec in elf["sections"] if sec["name"] == section
            for pos, info in struct.iter_unpack("<II", sec["data"])]


def _caller(objects, name, address, sites):
    obj, = [o for o in objects if name in o.exports]
    if obj.section != ".text" or obj.exports[name] != address:
        raise ValueError(f"Unexpected title caller {name}")
    elf = read_elf(obj.path)
    rel = _relocs(elf)
    for symbol, target, kind, offset in sites:
        if obj.imports.get(symbol) != target or rel.count((offset, kind, symbol)) != 1:
            raise ValueError(f"{name}: missing title reference to {symbol}")
        if kind == 5 and rel.count((offset + 4, 6, symbol)) != 1:
            raise ValueError(f"{name}: missing title reference low half for {symbol}")
    return obj, elf


def check_state(main, original):
    """US state 4 selects a title bank then loads or retains the MOVIE cache."""
    sort, elf = _caller(main, "iEGSDisplaySort", 0x80013154, (
        ("displayMode", 0x80121B88, 5, 0x160), ("screenIndex", 0x8012195E, 7, 0x178),
        ("irPacketBase", PACKET_SLOT, 5, 0x184)))
    code, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    if ([o for o in main if "irPacketBase" in o.imports] != [sort]
            or struct.unpack_from("<5I", code, 0x15C) != (0x24020004, 0x3C030000, 0x8C630000, 0, 0x1462000E)
            or struct.unpack_from("<2I", code, 0x170) != (0x3C040001, 0x3484D124)
            or struct.unpack_from("<3I", code, 0x184) != (0x3C020000, 0x8C420000, 0x00031A40)):
        raise ValueError("Incorrect state-4 display packet access")
    _, state = _caller(main, "iSysStartState", 0x8002C3F8, (
        ("sf_sys_alt_flag_80121B78", 0x80121B78, 7, 0x1FC),
        ("sf_sys_title_overlay_name_8010BDC0", 0x8010BDC0, 5, 0x200),
        ("sf_sys_title_overlay_alt_name_8010BDB4", 0x8010BDB4, 5, 0x210),
        ("_SN_OVL_title_org", 0x80150950, 5, 0x218),
        ("SysLoadOverlay", 0x8002BE6C, 4, 0x220),
        ("sf_sys_movie_overlay_name_8010BD60", 0x8010BD60, 5, 0x228),
        ("SysLoadTextureCacheOverlay", 0x8002BCE8, 4, 0x230)))
    table, = [s["data"] for s in state["sections"] if s["name"] == ".rodata"]
    if ((16, 2, "") not in _relocs(state, ".rel.rodata") or struct.unpack_from("<I", table, 16)[0] != 0x1B8):
        raise ValueError("Unexpected state-4 title switch entry")
    _caller(main, "SysLoadTextureCacheOverlay", 0x8002BCE8, (
        ("strcmp", 0x800FB018, 4, 0x3C), ("sf3_hog_store_cd_footer", 0x80121B78, 7, 0x4C),
        ("sf3_stream_texture_cache_base", 0x80146950, 5, 0x50),
        ("sf3_stall_selected_texture_cache", 0x80146950, 5, 0x60),
        ("SysLoadOverlay", 0x8002BE6C, 4, 0x68), ("strcpy", 0x800FB028, 4, 0x74)))
    _caller(main, "SysStatePush", 0x8002C6EC, (("iSysStartState", 0x8002C3F8, 4, 0x24),))
    _caller(main, "SysSaveScreen", 0x8002C764, (
        ("SysStatePush", 0x8002C6EC, 4, 0x14), ("sf3_hog_store_cd_footer", 0x80121B78, 7, 0x1C),
        ("sf3_save_screen_selected", 0x80159FD0, 4, 0x2C),
        ("sf3_save_screen_default", 0x80156D78, 4, 0x3C)))
    if original is None:
        return
    for addr, name in ((0x8010BDB4, b"TITLE2.OVL"), (0x8010BDC0, b"TITLE.OVL"), (0x8010BD60, b"MOVIE.OVL")):
        if not original.startswith(name + b"\0", addr - 0x8000F800):
            raise ValueError("Unexpected title or movie bank name")
    for addr, word in ((0x8010BDDC, 0x8002C5B0), (0x8002C5B0, 0x10A00047),
                       (0x8002C600, 0x10400003), (0x8002C61C, 0x24060004), (0x8002C62C, 0x00002821),
                       (0x8002BD2C, 0x1040000D), (0x8002C714, 0x24050001), (0x8002C77C, 0x24040004),
                       (0x8002C788, 0x10400005), (0x8002C794, 0x02002021), (0x8002C7A4, 0x02002021)):
        if struct.unpack_from("<I", original, addr - 0x8000F800)[0] != word:
            raise ValueError("Unexpected state-4 loader or save-screen branch")


def qualify(bank, objects, movie_card):
    """Keep the two iSetupNamer uses distinct from the real TITLE2 stack depth."""
    from combined_link import BUILD

    address, call, depth, index, current, setup = {
        "TITLE": (0x80151D80, 0x1A8, "mTitleModeDepth", 0xC0, 0x80157424, 0x80155430),
        "TITLE2": (0x80152DA8, 0xF0, "mTitleModeStackDepth", 0x30, 0x8015CCD4, 0x80155F04),
    }[bank]
    if movie_card.get("MemCardStart") != 0x80148240:
        raise ValueError("Missing linked MOVIE MemCardStart")
    alloc, store = (0xC8, 0xD4) if bank == "TITLE" else (0x40, 0x5C)
    start, elf = _caller(objects, "iTitleStart", address, (
        ("EGSDisplayPacketAreaMalloc", 0x80015CC0, 4, alloc), ("mData", PACKET_SLOT, 5, store),
        ("TitleCallee_80148240", movie_card["MemCardStart"], 4, call), (depth, current - 4, 5, index)))
    sites = [(o.start, pos, kind) for o in objects if "TitleCallee_80148240" in o.imports
             for pos, kind, n in _relocs(read_elf(o.path)) if n == "TitleCallee_80148240"]
    text, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    # TITLE2 prefixes the same 0x1D524-byte area with 0x29810 bytes.
    high, low, adjust = ((0xBC, 0x3C040001), 0x3484D524, (0x00402021,)) if bank == "TITLE" else (
        (0x28, 0x3C040004), 0x34846D34, (0x3C040002, 0x34849810, 0x00442021))
    if (struct.unpack_from("<I", text, high[0])[0] != high[1]
            or struct.unpack_from("<II", text, alloc) != (0x0C000000, low)
            or struct.unpack_from("<II", text, store) != (0x3C010000, 0xAC240000)
            or struct.unpack_from(f"<{len(adjust)}I", text, alloc + 8) != adjust):
        raise ValueError(f"Incorrect {bank} packet allocation")
    # Both callers load only the title assets between entry and card startup.
    # The SDK export takes no arguments. Its result is ignored on both paths.
    prefix = [n for pos, kind, n in _relocs(elf)
              if kind == 4 and address - start.start <= pos < call]
    expected = ["InitStreamRequests", "InterfaceForceOff", "EGSDisplayPacketAreaMalloc",
                "iTitleInit", "EGSFileOpen", "EGSHogOpen_Common", "EGSHogGetBlockByName",
                "iSetupTextPointers"]
    if (sites != [(start.start, call, 4)] or prefix != expected
            or struct.unpack_from("<II", text, call) != (0x0C000000, 0)):
        raise ValueError(f"Unexpected {bank} memory card call")

    # The shared old source uses the name of the depth for a different word.
    # Its actual store resets the current item. Rename only this undefined
    # symbol, verifying unchanged instructions and all relocation identities.
    old, new = "mTitleModeStackDepth", "mCurItem"
    namer, before = _caller(objects, "iSetupNamer", setup, ((old, current, 5, 0x38),))
    path = BUILD / "sdk" / f"{bank.lower()}_namer.o"
    path.parent.mkdir(parents=True, exist_ok=True)
    linux_run(["mipsel-linux-gnu-objcopy", "--redefine-sym", f"{old}={new}",
               namer.path.relative_to(ROOT).as_posix(), path.relative_to(ROOT).as_posix()])
    after = read_elf(path)
    original = [s["data"] for s in before["sections"] if s["name"] == ".text"]
    relocs = [(pos, kind, new if name == old else name) for pos, kind, name in _relocs(before)]
    if (new in namer.imports or after["type"] != 1 or _relocs(after) != relocs
            or original != [s["data"] for s in after["sections"] if s["name"] == ".text"]):
        raise ValueError("Unexpected iSetupNamer selection relocation")
    imports = dict(namer.imports)
    imports[new] = imports.pop(old)
    return [replace(o, path=path, imports=imports) if o is namer else o for o in objects]
