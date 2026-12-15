"""ARENA1-only player views, callback chain and guarded reverse calls from MAIN."""
import struct

from elf32 import read_elf


CUE = "SF3FOG_Arena1PlayPlayerCue"
CLAIM = "SF3FOG_Arena1ClaimResult"
DEATH = "MultiPlayerDoDeath"
DONE = "SF3FOG_Arena1Done"
DAMAGE = "MultiPlayerDamageRadius"
CLEAR = "SF3FOG_Arena1ClearInteraction"
IMPORTS = {DAMAGE: DAMAGE, CUE: CUE, "sub_801515F4": CLAIM}
ENTRIES = {
    CUE: 0x801509BC, DONE: 0x80150D84, CLEAR: 0x80150F68,
    DEATH: 0x80151128, CLAIM: 0x801515F4, DAMAGE: 0x80151680,
}
VIEWS = {
    "arenaPlayer": "gPlayerInfo", "arenaPlayer2": "gPlayer2Info",
    "sf3_fog_arena1_actor_0": "gPlayerInfo", "sf3_fog_arena1_actor_1": "gPlayer2Info",
    "arenaMultiplayer": "gMultiPlayerFlag", "arenaSelection": "gGameOptionFlags",
    "sf3_fog_arena1_interfaces": "gInterface", "arenaCuesPlayed": "D_80151AD8",
    "arena_result_owner": "D_80151ADC", "arenaScoreFormat": "D_80150978",
    "sf3_fog_arena1_done_entry": DONE, "arena_result_done": DEATH,
}
# The compiler factors (side * stride + offset) with side in {-1, 0, 1}.
# The second-player arm adds two strides to the biased base. Neither -1
# expression allocates or credits storage before the real player records.
STRIDE = 0x594
FIELDS = {
    "gPlayerInfo": {"arenaPlayerHotboxes": 0x3D8, "arenaOtherHotboxes": 0x3D8 - STRIDE,
                    "arenaPlayerText": 0x488, "arenaOtherText": 0x488 - STRIDE},
    "gMpGameInfo": {"arenaWinLimit": 0x89},
    "D_801519FC": {"arenaCueGroups": 4},
}


def relocations(obj):
    elf = read_elf(obj.path)
    text, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    refs = [(pos, info & 255, elf["symbols"][info >> 8]["name"])
            for s in elf["sections"] if s["name"] == ".rel.text"
            for pos, info in struct.iter_unpack("<II", s["data"])]
    return text, refs


def check_main(main, *, placements=None, entries=ENTRIES):
    # Caller, entry, gMultiPlayerFlag load, branch, JAL, a0 setup, delay slot.
    calls = {
        CUE: (("PLAYERObjDispatch", 0x8003B488, 0x138, 0x1040002B, 0x170, 0x168, 0x02402021, 0x2405000A),
              ("iPlayerShoot", 0x8003FD00, 0x4A4, 0x1040002F, 0x538, 0x530, 0x02202021, 0x00002821),
              ("PickupObjectTake", 0x800AEC48, 0x558, 0x10400003, 0x56C, 0x568, 0x02602021, 0x24050008)),
        "sub_801515F4": (("PLAYERObjDispatch", 0x8003B488, 0x808, 0x14400005, 0x82C, 0x830, 0x02402021, 0x02402021),),
    }
    flag = "gMultiPlayerFlag"
    flag_address = placements[flag] if placements is not None else 0x80122374
    for role, rows in calls.items():
        users = [o for o in main if role in o.imports]
        if len(users) != len(rows):
            raise ValueError(f"Unexpected MAIN users of {role}")
        for name, start, guard, branch, call, setup, actor, delay in rows:
            if placements is not None:
                start = placements[name]
            obj, = [o for o in users if o.exports.get(name) == start]
            text, refs = relocations(obj)
            if (obj.start != start or obj.imports.get(flag) != flag_address
                    or obj.imports[role] != entries[IMPORTS[role]]
                    or (guard, 5, flag) not in refs or (guard + 4, 6, flag) not in refs
                    or [r for r in refs if r[2] == role] != [(call, 4, role)]
                    or struct.unpack_from("<4I", text, guard) != (0x3C020000, 0x90420000, 0, branch)
                    or struct.unpack_from("<I", text, setup)[0] != actor
                    or struct.unpack_from("<2I", text, call) != (0x0C000000, delay)
                    or role == "sub_801515F4" and struct.unpack_from("<I", text, call + 8)[0] != 0x304200FF):
                raise ValueError(f"Invalid ARENA1 guard, arguments or call in {name}")


def check(objects, runtime, *, entries=ENTRIES, file="FOG/ARENA1.OVL", setter_address=0x800592A4,
          bss_shift=0):
    """Require real source exports, even before resolving cyclic dependencies."""
    by_name = {}
    for name, address in entries.items():
        obj, = [o for o in objects if name in o.exports]
        unit, = obj.units
        if (obj.section != ".text" or obj.start != address or obj.exports[name] != address
                or unit["file"] != file or unit.get("function") != name):
            raise ValueError(f"Unexpected ARENA1 entry for {name}")
        by_name[name] = obj
    # The callback is argument 2 in InterfaceSetDoneCallback(interface, callback).
    # Claim -> DoDeath -> Done, and Done re-installs itself on the other interface.
    for caller, callback, offset in ((CLAIM, "arena_result_done", 0x50),
                                     (DEATH, DONE, 0x284), (DONE, "sf3_fog_arena1_done_entry", 0x58)):
        obj = by_name[caller]
        text, refs = relocations(obj)
        setter = "InterfaceSetDoneCallback"
        if (obj.imports.get(callback) != entries[VIEWS.get(callback, callback)]
                or obj.imports.get(setter) != setter_address
                or [r for r in refs if r[2] in (callback, setter)] !=
                [(offset, 5, callback), (offset + 4, 6, callback), (offset + 8, 4, setter)]
                or struct.unpack_from("<3I", text, offset) != (0x3C050000, 0x24A50000, 0x0C000000)):
            raise ValueError(f"Changed ARENA1 callback registration in {caller}")
    player = 0x8012D79C + bss_shift
    if (runtime["gPlayerInfo"] != (player, STRIDE) or runtime["gPlayer2Info"] != (player + STRIDE, STRIDE)
            or runtime["gMpGameInfo"] != (0x8012D6AC + bss_shift, 0xC4)):
        raise ValueError("Incorrect player or option storage extent")
    text, refs = relocations(by_name[CLEAR])
    if (struct.unpack_from("<I", text, 0x70)[0] != 0x26520000 + 2 * STRIDE
            or struct.unpack_from("<I", text, 0x144)[0] != 0x24840000 + 2 * STRIDE):
        raise ValueError("Unexpected second player bias")
    for symbol, sites in (("arenaOtherHotboxes", (0x5C, 0x74)), ("arenaPlayerHotboxes", (0x84,)),
                          ("arenaOtherText", (0x130, 0x148)), ("arenaPlayerText", (0x158,))):
        if [(i, k) for i, k, n in refs if n == symbol] != [r for i in sites for r in ((i, 5), (i + 4, 6))]:
            raise ValueError(f"Incorrect player field references for {symbol}")
    # The cue array is 27 pairs starting one word into a dependency-free
    # compiled owner. A disabled entry never reaches remainder or bit shifts.
    data, = [o for o in objects if "D_801519FC" in o.exports]
    if (data.section != ".data" or data.imports or data.start != entries[CUE] - 0x6C + 0x10AC
            or data.exports["D_801519FC"] != data.start or data.exports["D_80151AD8"] != data.start + 4 + 27 * 8
            or data.exports["D_80151ADC"] != data.start + 0xE0):
        raise ValueError("Invalid ARENA1 cue owner")
    payload, = [s["data"] for s in read_elf(data.path)["sections"] if s["name"] == ".data"]
    for first, count in struct.iter_unpack("<ii", payload[4:0xDC]):
        if (first, count) != (-1, 0) and not (first >= 0 and 2 <= count <= 16):
            raise ValueError("Invalid ARENA1 cue group")


def fields(objects, resident):
    # D_801519FC is checked above as an independent compiled data leaf.
    data, = [o for o in objects if "D_801519FC" in o.exports]
    owners = {**resident, **data.exports}
    return {name: owners[owner] + delta for owner, views in FIELDS.items()
            for name, delta in views.items() if owner in owners}


def imports(symbols, callers=None, *, entries=ENTRIES):
    return {role: symbols[owner] for role, owner in IMPORTS.items()
            if symbols.get(owner) == entries[owner]
            and (callers is None or any(role in o.imports for o in callers))}


def verify_final(reverse, exports, *, entries=ENTRIES):
    for role in reverse.keys() & IMPORTS.keys():
        owner = IMPORTS[role]
        if exports.get(owner) != reverse[role] or reverse[role] != entries[owner]:
            raise ValueError(f"Unresolved MAIN import from final ARENA1 link: {role}")
    if CLAIM in exports and any(exports.get(n) != entries[n] for n in (DEATH, DONE, CLEAR, CUE)):
        raise ValueError("Incomplete ARENA1 death callback chain")
