"""Verify the state-4 title banks and their resident MOVIE card services."""
from dataclasses import replace
import hashlib
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf

PACKET_SLOT = 0x8015E5F0

SERVICES = {
    "MemCardStart": 0x80148240, "MemCardStop": 0x801482B0, "MemCardExist": 0x801482F0,
    "MemCardAccept": 0x80148674, "MemCardReadFile": 0x80148D6C, "MemCardWriteFile": 0x80148FC4,
    "MemCardGetDirentry": 0x8014921C, "MemCardSync": 0x8014948C,
    "MemCardCreateFile": 0x801495A8, "MemCardFormat": 0x801496A4,
}


def services(exports, *, shift=0):
    if any(exports.get(name) != address + shift for name, address in SERVICES.items()):
        raise ValueError("Incomplete MOVIE card services")
    return {name: exports[name] for name in SERVICES}


def check_switch(row, obj, linked, entries, *, regional=None):
    """Keep compiler table relocations; the two error switches have a zero word between them."""
    offsets = {
        "TitleFunction_026E4": range(0, 364, 4), "Title2Function_036B8": range(0, 364, 4),
        "iCardCheckError": (*range(0, 28, 4), *range(32, 60, 4)),
        "TitleFunction_02D98": range(0, 32, 4), "Title2Function_03D3C": range(0, 32, 4),
        "TitleFunction_056AC": range(0, 36, 4), "iLoadTitleSprites": range(0, 24, 4),
        "Title2Function_01C0C": range(0, 48, 4), "Title2Function_08104": range(0, 36, 4),
        "iModifyMpMain": range(0, 24, 4),
        "iExecuteMain": range(0, 28, 4), "iExecuteOption": range(0, 40, 4),
        "iMenuSetController": range(0, 60, 4), "iMenuDoController": range(0, 60, 4),
        "iMenuJoystickHandle": (*range(0, 52, 4), *range(56, 76, 4)),
        "iMenuGenericStart": range(0, 32, 4),
    }[row["function"]]
    size = offsets[-1] + 4
    raw, = [s["data"] for s in obj["sections"] if s["name"] == ".rodata"]
    shift = 0
    if regional is None:
        final, = [s for s in linked["sections"] if s["name"] == ".rdata"]
        data = final["data"]
        if (final["address"] != int(row["rdata_address"], 16) or len(raw) != len(data)
                or hashlib.sha256(data[:size]).hexdigest() != row["rdata_sha256"]):
            raise ValueError("Incorrect card switch layout")
    else:
        shift, payload = regional
        data = payload[:size]
    if ([pos for pos, _ in entries] != list(offsets)
            or len(data) < size or not size <= len(raw) < size + 16 or any(raw[size:] + data[size:])
            or (row["function"] == "iCardCheckError" and any(raw[28:32] + data[28:32]))
            or (row["function"] == "iMenuJoystickHandle" and any(raw[52:56] + data[52:56]))):
        raise ValueError("Incorrect card switch layout")
    for pos, info in entries:
        symbol = obj["symbols"][info >> 8]
        delta, = struct.unpack_from("<I", raw, pos)
        if row["function"] == "iLoadTitleSprites":
            target = (0x80150DD8, 0x80150DE0, 0x80150DEC, 0x80150DF8, 0x80150E04, 0x80150E10)[pos // 4]
            if (info & 255 != 2 or symbol["section"] or symbol["name"] != f"D_{target:08X}"
                    or delta or struct.unpack_from("<I", data, pos)[0] != target + shift):
                raise ValueError("Invalid title sprite name pointer")
            continue
        # The second function in this shared object emits the switch.
        lo, hi = (276, 688) if row["function"] == "iModifyMpMain" else (0, row["size"])
        if (info & 255 != 2 or symbol["type"] != 3 or obj["sections"][symbol["section"]]["name"] != ".text"
                or delta % 4 or not lo <= delta < hi
                or struct.unpack_from("<I", data, pos)[0] != row["address"] + delta):
            raise ValueError("Invalid card switch target")
    return size


def check_pointers(bank, objects):
    """Check the original query, movie and multiplayer settings pointers."""
    name = {"TITLE": "D_80156DE8", "TITLE2": "D_8015C6B8"}[bank]
    owner, = [o for o in objects if name in o.exports]
    elf = read_elf(owner.path)
    raw, = [s["data"] for s in elf["sections"] if s["name"] == ".data"]
    pointers = {name: ("D_8015E8B8",)}
    if bank == "TITLE":
        pointers.update({"D_80156EEC": ("D_80156E5C", "D_80156E74"),
                         "D_80156EF4": ("D_80156E8C",), "D_80156EF8": ("D_80156EBC",)})
    else:
        pointers.update({
            "D_8015C758": ("D_80150AD0", "D_80150AC4", "D_80150ABC", "D_80150AB4", "D_80150AA8"),
            "D_8015C770": ("D_8013C42C",), "D_8015C774": ("D_8013C404",),
            "D_8015C778": ("D_8015E738",), "D_8015C77C": ("D_8015E7A4",),
            "D_8015C780": ("D_8015E7E8",), "D_8015C784": ("D_8015E7D4",),
        })
    for symbol, targets in pointers.items():
        address = owner.exports[symbol]
        offset = address - owner.start
        size = 4 * len(targets)
        refs = [(p - offset, k, n) for p, k, n in _relocs(elf, ".rel.data") if offset - 3 <= p < offset + size]
        imports = {t: int(t[2:], 16) for t in targets}
        if (address != int(symbol[2:], 16) or refs != [(4 * i, 2, t) for i, t in enumerate(targets)]
                or any(owner.exports.get(t, owner.imports.get(t)) != a for t, a in imports.items())
                or not 0 <= offset <= owner.size - size or raw[offset:offset + size] != bytes(size)):
            raise ValueError(f"Invalid title pointer: {symbol}")


def playback(objects, exports, *, shift=0):
    """State 4 keeps MOVIE below TITLE; TITLE2 does not use these three exports."""
    required = {"MovieResync": 0x801478A8, "D_8014AF10": 0x8014AF10, "D_8014AF14": 0x8014AF14}
    required = {n: a + shift for n, a in required.items()}
    if any(exports.get(n) != a for n, a in required.items()):
        raise ValueError("Missing resident title playback provider")
    for name, address, flag, pos, frame in (
        ("TitleFunction_03BBC", 0x8015450C, "movieOpenFlag", 0x3C, None),
        ("iInitializeTitle", 0x8015554C, "gMovieOpenFlag", 0x19C, None),
        ("iUpdateTitle", 0x80155A10, "gMovieOpenFlag", 0x44, 0x12C),
        ("iUpdateIntro", 0x80155C6C, "movieOpenFlag", 0, None),
        ("iUpdateNewGame", 0x80155CA0, "gMovieOpenFlag", 0, 0x7C),
        ("iUpdateDemo", 0x80155EB4, "movieOpenFlag", 0, None),
    ):
        sites = [(flag, required["D_8014AF10"], 5, pos)]
        if frame is not None:
            sites.append(("gMovieFrameNumber", required["D_8014AF14"], 5, frame))
        _, elf = _caller(objects, name, address + shift, sites)
        raw, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
        if (struct.unpack_from("<I", raw, pos + 4)[0] != 0x90420000
                or frame is not None and struct.unpack_from("<I", raw, frame + 4)[0] != 0x8C420000):
            raise ValueError(f"Incorrect MOVIE status load: {name}")
    _, poll = _caller(objects, "TitleFunction_0316C", 0x80153ABC + shift,
                      (("func_801478A8", required["MovieResync"], 4, 0x2B8),))
    raw, = [s["data"] for s in poll["sections"] if s["name"] == ".text"]
    if struct.unpack_from("<I", raw, 0x2B8)[0] != 0x0C000000:
        raise ValueError("Incorrect title resync call")
    return {name: exports[name] for name in required}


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


def qualify(bank, objects, movie_card, *, shift=0, tail_shift=0, allocator=0x80015CC0, output_dir=None):
    """Keep the two iSetupNamer uses distinct from the real TITLE2 stack depth."""
    from combined_link import BUILD

    address, call, depth, index, current, setup = {
        "TITLE": (0x80151D80, 0x1A8, "mTitleModeDepth", 0xC0, 0x80157424, 0x80155430),
        "TITLE2": (0x80152DA8, 0xF0, "mTitleModeStackDepth", 0x30, 0x8015CCD4, 0x80155F04),
    }[bank]
    address += shift
    current += shift if bank == "TITLE" else tail_shift
    setup += shift
    services(movie_card, shift=shift)
    for obj in objects:
        for name, target in obj.imports.items():
            if target - shift not in SERVICES.values():
                continue
            elf = read_elf(obj.path)
            text, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
            refs = [(p, k) for p, k, n in _relocs(elf) if n == name]
            if (not refs or any(k != 4 or struct.unpack_from("<I", text, p)[0] != 0x0C000000
                                for p, k in refs)):
                raise ValueError(f"Unexpected {bank} card service reference: {name}")
    alloc, store = (0xC8, 0xD4) if bank == "TITLE" else (0x40, 0x5C)
    start, elf = _caller(objects, "iTitleStart", address, (
        ("EGSDisplayPacketAreaMalloc", allocator, 4, alloc), ("mData", PACKET_SLOT + tail_shift, 5, store),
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
    path = (output_dir or BUILD / "sdk") / f"{bank.lower()}_namer.o"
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
