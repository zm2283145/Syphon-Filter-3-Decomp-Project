"""Check the two CAS pointer tables across their original compilation boundaries."""
from dataclasses import replace
import hashlib
import json
import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf, write_data_elf
from main_roles import relocations

# The first three entries in each tracked table finish the preceding list.
FIELDS = {"gCASFuncList": {"gCASDepCallbacks": 12},
          "gCASAnimCBList": {"gCASAnimCallbackList": 12}}
FLASH = {"sf_taser_flash_80132FA4": 29 * 36 + 32}


def _rename(obj, directory, changes):
    """Change only the spelling of undefined symbols in this one input."""
    old = read_elf(obj.path)
    names = {n: v for n, v in changes.items() if n != v}
    if not names:
        return obj
    if (not names.keys() <= obj.imports.keys()
            or set(names.values()) & (obj.imports.keys() - names.keys())
            or any(s["section"] for s in old["symbols"] if s["name"] in names)):
        raise ValueError("CAS role collision")
    directory.mkdir(exist_ok=True, parents=True)
    path = directory / f"cas_{obj.start:X}.o"
    args = [part for k, v in names.items() for part in ("--redefine-sym", f"{k}={v}")]
    linux_run(["mipsel-linux-gnu-objcopy", *args, obj.path.relative_to(ROOT).as_posix(),
               path.relative_to(ROOT).as_posix()])
    new = read_elf(path)
    def body(elf):
        return {s["name"]: s["data"] for s in elf["sections"] if s["flags"] & 2}
    if (new["type"] != 1 or body(old) != body(new)
            or relocations(old, names) != relocations(new)):
        raise ValueError("CAS section or relocation changed")
    refs = {names.get(k, k): v for k, v in obj.imports.items()}
    if len(refs) != len(obj.imports):
        raise ValueError("Ambiguous CAS import")
    return replace(obj, path=path, imports=refs)


def _check(obj, roles, words):
    elf = read_elf(obj.path)
    code, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
    rel = relocations(elf)
    if obj.section != ".text" or elf["type"] != 1:
        raise ValueError("Unexpected CAS reader")
    for name, (addr, sites) in roles.items():
        if (obj.imports.get(name) != addr or [(p, t) for sec, p, t, n in rel if n == name] != sites
                or any(sec != ".rel.text" for sec, p, t, n in rel if n == name)):
            raise ValueError(f"Unexpected references for {name}")
    if any(struct.unpack_from("<I", code, p)[0] != word for p, word in words.items()):
        raise ValueError(f"Changed CAS reader {obj.start:#x}")


def _slots(obj, size, offsets):
    elf = read_elf(obj.path)
    raw, = [s["data"] for s in elf["sections"] if s["name"] == ".data"]
    refs = relocations(elf)
    if (obj.section != ".data" or obj.size != size or elf["type"] != 1
            or [(s, p, t) for s, p, t, n in refs] != [(".rel.data", p, 2) for p in offsets]
            or any(struct.unpack_from("<I", raw, p)[0] or n not in obj.imports for _, p, _, n in refs)):
        raise ValueError(f"Incorrect CAS table layout at {obj.start:#x}")
    return raw, [n for _, _, _, n in refs]


def qualify(objects, runtime, directory, *, placements=None):
    by = {o.start: o for o in objects}

    def at(address):
        return address if placements is None else placements[address]

    def reader(address, roles, words):
        _check(by[at(address)], {n: (at(a), sites) for n, (a, sites) in roles.items()}, words)

    if (runtime.get("gWeaponInfo") != (at(0x80132B70), 40 * 36)
            or runtime.get("gCASActionList") != (at(0x8012F480), 149 * 4)
            or runtime.get("D_80122314") != (at(0x80122314), 1)):
        raise ValueError("Unexpected CAS runtime owners")
    functions = {}
    for obj in objects:
        for row in obj.units:
            if row["kind"] != "code" or row.get("sdk"):
                continue
            name = row["name"].removeprefix("core/")
            if obj.exports.get(name) == row["address"]:
                functions.setdefault(row["address"], []).append(name)

    def target(addr):
        name, = functions[addr]
        return name

    # Two indexed callers share the function list; one used its old storage name.
    reader(0x80044610, {"gCASDepCallbacks": (0x80115EE4, [(0xD4, 5), (0xDC, 6)])},
           {0xBC: 0x86420004, 0xC8: 0x00021080, 0xD8: 0x00220821, 0xDC: 0x8C220000, 0xE4: 0x0040F809})
    reader(0x800447B4, {"gCASFuncList": (0x80115EE4, [(0x1F8, 5), (0x1FC, 6), (0x300, 5), (0x304, 6)]),
                            "gCASActionDataList": (0x8012F480, [(0x90, 5), (0x98, 6)])},
           {0x84: 0x00151080, 0x98: 0x8C310000, 0x1F4: 0x00021080, 0x200: 0x00481021,
            0x20C: 0x8C420000, 0x214: 0x0040F809, 0x314: 0x00031080, 0x318: 0x00481021,
            0x31C: 0x8C420000, 0x324: 0x0040F809})
    reader(0x80042EB4, {"gCASAnimCallbackList": (0x80115F40, [(0xBC, 5), (0xC4, 6)])},
           {0xB8: 0x00031080, 0xC4: 0x8C350000, 0xDC: 0x001410C0, 0xE0: 0x00551021,
            0xE8: 0x8C420004, 0xF0: 0x0040F809})
    reader(0x80043E98, {"casAnimEventList": (0x80115F40, [(0x560, 5), (0x568, 6)])},
           {0x55C: 0x00031080, 0x568: 0x8C230000, 0x570: 0x90630000})
    reader(0x8003F010, {"sf_taser_flash_80132FA4": (0x80132FA4, [(0x50, 5), (0x54, 6)])},
           {0x50: 0x3C060000, 0x54: 0x8CC60000, 0x58: 0x0C000000, 0x5C: 0x24050003})
    reader(0x8002F160, {
        "sf3_level_contact_message_byte": (0x80122314, [(0x10, 7), (0x20, 7)]),
        "sf3_level_contact_delayed_entry": (0x8002F118, [(0x24, 5), (0x28, 6)]),
        "sf3_level_replace_contact_message_view": (0x800ACAC8, [(8, 4)]),
        "sf3_level_contact_queue_view": (0x8002D0A8, [(0x2C, 4)])},
        {0x10: 0x93820000, 0x18: 0x10400006, 0x1C: 0x24050028, 0x20: 0xA3800000,
         0x24: 0x3C040000, 0x28: 0x24840000, 0x30: 0x00003021})
    reader(0x8003D224, {"PlayerFootCASAnimCB": (0x8003CB8C, [(0x58, 4)])}, {0x58: 0x0C000000})

    action, anim, tail = [by[at(p)] for p in (0x80115ED8, 0x80115F34, 0x80115FC8)]
    _, a = _slots(action, 92, range(0, 92, 4))
    _, b = _slots(anim, 148, range(0, 148, 4))
    _, c = _slots(tail, 20, range(0, 20, 4))
    if (action.exports.get("gCASDepCallbacks") != action.start + 12
            or anim.exports.get("gCASAnimCallbackList") != anim.start + 12
            or tail.imports[c[-1]] != at(0x8010CA28)):
        raise ValueError("Incorrect CAS table boundaries")
    lists = by[at(0x80110A54)]
    frames = []
    for unit in lists.units:
        p = unit["address"] - lists.start
        if unit["size"] < 16 or unit["size"] % 8:
            raise ValueError("Incorrect CAS frame range")
        frames.extend(range(p + 4, p + unit["size"] - 8, 8))
    raw, names = _slots(lists, 1640, frames)
    if (len(lists.units) != 38 or len(frames) != 167
            or any(struct.unpack_from("<iI", raw, u["address"] - lists.start + u["size"] - 8) != (-1, 0)
                   for u in lists.units)
            or [p for p, n in zip(frames, names) if n == "PlayerFootCASAnimCB"] != list(range(0x7C, 0xBD, 8))
            or lists.imports["PlayerFootCASAnimCB"] != at(0x8003D224)
            or lists.imports["func_8003CB8C"] != at(0x8003CB8C)):
        raise ValueError("Incorrect CAS frame callbacks")
    owners = {u["address"]: u["symbol"] for u in lists.units}
    pointers = [o.imports[n] for o, fields in ((anim, b[3:]), (tail, c[:4])) for n in fields]
    if len(pointers) != 38 or set(pointers) != owners.keys():
        raise ValueError("Incomplete CAS frame pointer table")
    # Resolve every pointer to a real translation-unit export. No global rename
    # of PlayerFootCASAnimCB: the jump-up preparation callback calls that function.
    for obj, funcs, arrays in ((action, a[3:], []), (anim, b[:3], b[3:]), (lists, names, [])):
        changes = {n: target(obj.imports[n]) for n in funcs}
        changes.update({n: owners[obj.imports[n]] for n in arrays})
        by[obj.start] = _rename(obj, directory, changes)
    for start, changes in {
            0x800447B4: {"gCASFuncList": "gCASDepCallbacks", "gCASActionDataList": "gCASActionList"},
            0x80043E98: {"casAnimEventList": "gCASAnimCallbackList"},
            0x8002F160: {"sf3_level_contact_message_byte": "D_80122314",
                         "sf3_level_contact_delayed_entry": target(at(0x8002F118)),
                         "sf3_level_replace_contact_message_view": target(at(0x800ACAC8))}}.items():
        by[at(start)] = _rename(by[at(start)], directory, changes)
    return [by[obj.start] for obj in objects]


def check_group(group):
    starts = {obj.start for obj in group}
    for callers, owners in (({0x80044610, 0x800447B4}, {0x80115ED8, 0x80115F34}),
                            ({0x80042EB4, 0x80043E98}, {0x80115F34, 0x80115FC8, 0x80110A54})):
        if starts & callers and not owners <= starts:
            raise ValueError("Incomplete CAS table in MAIN link")


def private_inputs(original, folder, *, span=None, first_count=37):
    """Keep the excluded HOG, CAS and XA inputs out of the report and public build."""
    from combined_link import Object

    if span is None:
        ranges = json.loads((ROOT / "config/main_code_exclusions.json").read_text())["ranges"]
        span, = [r for r in ranges if r["start"] == "0x800C6168"]
    elif original is None:
        raise ValueError("Regional archive providers require a private executable")
    start = int(span["start"], 16)
    actions = start + 0x9B4 + 0x28CB8
    scenes = actions + 149 * 48
    blocks = {"gXAScenes1": (b"1NCS", first_count), "gXAScenes2": (b"2NCS", 9), "gXATrash": (b"HSRT", 5)}
    exports = {"D_800C6168": start, "casRetailActions": actions}
    for name, (_, count) in blocks.items():
        exports[name] = scenes
        scenes += 144 + count * 4
    exports["casRetailAnimations"] = scenes
    end = scenes + 153 * 32 + 4
    if end + 28 != int(span["end"], 16) or end + 28 - start != span["size"]:
        raise ValueError("Invalid packed CAS/XA extent")
    if original is None:
        return [], exports

    raw = original[start - 0x8000F800:end + 28 - 0x8000F800]
    if (hashlib.sha256(raw).hexdigest() != span["sha256"] or any(raw[-28:])
            or struct.unpack_from("<4I", raw, 4) != (166, 20, 0x2B0, 0x9B4)
            or struct.unpack_from("<I", raw, 20 + 166 * 4)[0] != 0x28CB8):
        raise ValueError("Incorrect animation archive or packed records")
    verify_retail(original, action_base=actions, animation_base=scenes)
    folder.mkdir(parents=True, exist_ok=True)
    objects = []
    stops = [*exports.values(), end]
    for (name, address), stop in zip(exports.items(), stops[1:]):
        payload = raw[address - start:stop - start]
        if name in blocks:
            tag, count = blocks[name]
            offsets = struct.unpack_from(f"<{count}I", payload, 144)
            if payload[:4] != tag or not all(a < b for a, b in zip((0, *offsets), offsets)):
                raise ValueError(f"Invalid XA directory: {name}")
        path = folder / f"{name}.o"
        write_data_elf(path, payload, name)
        objects.append(Object(path, ".data", address, len(payload), [], {name: address}, {}))
    return objects, {}


def verify_retail(original, *, action_base=0x800EF7D4, animation_base=0x800F1640):
    """Check the indices emitted by the packed CAS inputs, without claiming them."""
    if original is None:
        return

    def main(address):
        return address - 0x8000F800

    # InitCasRetailTables reads exactly 149 actions, each 48 bytes.
    actions = [struct.unpack_from("<hhh", original, main(action_base) + i * 48)
               for i in range(149)]
    if ({i for i, _, _ in actions} != set(range(149))
            or any(not -1 <= seq <= 96 or not -1 <= fn <= 22 for _, seq, fn in actions)
            or {i: seq for i, seq, _ in actions if seq >= 94} != {120: 94, 84: 95, 148: 96}
            or {i: fn for i, _, fn in actions if fn >= 20} != {135: 20, 136: 20, 127: 21, 128: 21, 1: 22}):
        raise ValueError("Invalid CAS action or sequence boundary")
    # INIT stores the last occurrence of duplicate animation keys.
    slots = {}
    for i in range(154):
        key, event = struct.unpack_from("<hh", original, main(animation_base) + i * 32)
        if i == 153:
            if key != -1:
                raise ValueError("Missing CAS animation sentinel")
        elif not 0 <= key < 185 or not -1 <= event < 38:
            raise ValueError("Invalid CAS animation")
        else:
            slots[key] = event
    if (len(slots) != 150 or set(slots.values()) != set(range(-1, 38))
            or {k: v for k, v in slots.items() if v >= 34} != {
                119: 34, 179: 35, 66: 36, 172: 37, 174: 37, 176: 37, 178: 37}):
        raise ValueError("Incorrect CAS frame table coverage")
