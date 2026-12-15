"""Closed US MAIN exception to fd1f9e08. No standalone identity is claimed."""

import hashlib
import struct
from pathlib import Path

import source_units

from elf32 import function_bytes


# Address -> name, SHA-256 of [entry-16, entry+24), native pointer/JAL sites.
STUBS = {
    0x8002D5C8: ("GameSysFrameInit", "6a35bcd12afa75811b5950fdefe91d0685c9753f160c91bcda3deaf0cde29e9d",
                 (("gameSysTable", 0x8010F37C),)),
    0x800336F8: ("iGameCameraModeInit", "fa3f03ad76af7dc79681cf791bc0d4875548a2d072894fb35001e271505ec32d",
                 (("mGameCameraModeDefinition", 0x80110884),)),
    0x80042088: ("PlayerFailMission", "75e0397ac6fe03a28679ddb3f040cc58c053d17db1addce1987510d5603b7f10",
                 (("LevelMissionFailed", 0x8002E6C8),)),
    0x80089C4C: ("NPCDamagedByPC", "8e88ab1901efb0cbd0effd104f47191b38bbd8a1dfd7b482ce1469492e9ec886",
                 (("WeaponTaser", 0x8006709C), ("DamageGobjCAS2", 0x8008BBD4))),
    0x80089E74: ("NPCFlashlightToggle", "b27628e6eabb60449e473bc1a2eff37a8d2006ad653f34e2395cfd96fde993d5",
                 (("ssNpcFlashlight", 0x800B5810),)),
    0x800B2F4C: ("ssXAIsDone", "4e283f8dbe91d0ee9e4ba449e6e35572162bc7925c10825bf035192bb8e7c129",
                 (("ssCondArray", 0x80117DD8),)),
    0x800B3B4C: ("ssNpcRadarBlink", "456aadd74238ad78d75b1a88af0dbf2ec988e097eaef3924e61cd691d93d6f1c",
                 (("ssCmdArray", 0x80118108),)),
    0x800B5634: ("ssDo", "81a5407d06990f69b01578667b84fe32d9d6ea07e98c6fc5c65b0f5d92c87a98",
                 (("ssCmdArray", 0x80118090),)),
    0x800B5AF0: ("BuildOpcodeDictionaries", "ce22aa649dc3b1d75d6ea72ee773485249d2f4f35be9a3841c151c9ace026065",
                 (("ScriptInit", 0x8016B3E4),)),
}


def check_window(address, window, original=None):
    if len(window) != 40 or hashlib.sha256(window).hexdigest() != STUBS[address][1]:
        raise ValueError(f"Changed stub context at {address:#x}")
    if original is not None:
        offset = address - 0x80010000 + 2048 - 16
        if original.find(window) != offset or original.find(window, offset + 1) != -1:
            raise ValueError(f"Nonunique or displaced stub context at {address:#x}")


def check_ingress(address, site, payload, pointer):
    expected = address if pointer else 0x0C000000 | ((address >> 2) & 0x03FFFFFF)
    if payload != struct.pack("<I", expected):
        raise ValueError(f"Invalid stub ingress at {site:#x} for {address:#x}")


def check_scope(code):
    for address, (name, _, _) in STUBS.items():
        row = code.get(address)
        if not row or row["name"] != name or row["size"] != 8 or not row["source_path"].endswith(".c"):
            raise ValueError(f"Invalid contextual stub: {name}")
    hashes = {code[address]["target_sha256"] for address in STUBS}
    if any(row["target_sha256"] in hashes for addr, row in code.items() if addr not in STUBS):
        raise ValueError("Unapproved copy of a contextual stub")


def verify(matches, data, init, build, init_build, object_bytes, original=None, init_image=None):
    """Rebuild contexts from adjacent function symbols, never from assembler tails."""
    code = {int(row["address"], 16): row for row in matches if not row.get("sdk")}
    ends = {start + row["size"]: row for start, row in code.items()}
    tables = {row["symbol"]: row for row in data if row["recovered"] and "address" in row}

    def linked(row):
        body = function_bytes(build / source_units.stem(row) / "module.elf", row["name"])
        if len(body) != row["size"]:
            raise ValueError(f"Incorrect linked extent: {row['name']}")
        return body

    check_scope(code)
    if (init["function"] != "ScriptInit" or init["file"] != "BIN/INIT.OVL"
            or init["offset"] != 0xC9D0):
        raise ValueError("Invalid INIT ScriptInit location")
    for address, (_, _, sites) in STUBS.items():
        window = linked(ends[address])[-16:] + linked(code[address]) + linked(code[address + 8])[:16]
        check_window(address, window, original)
        for owner, site in sites:
            pointer = 0x8010EF00 <= site < 0x80121938
            if owner == "ScriptInit":
                payload = function_bytes(init_build / source_units.stem(init) / "module.elf", owner)
                offset = 0xCA6C - init["offset"]
                if original is not None:
                    check_ingress(address, site, init_image[0xCA6C:0xCA70], False)
            else:
                if pointer:
                    payload = object_bytes(owner)
                    offset = site - tables[owner]["address"]
                else:
                    caller = next(item for start, item in code.items()
                                  if start <= site < start + item["size"] and item["name"] == owner)
                    payload = linked(caller)
                    offset = site - int(caller["address"], 16)
                if original is not None:
                    pos = site - 0x80010000 + 2048
                    check_ingress(address, site, original[pos:pos + 4], pointer)
            if not 0 <= offset <= len(payload) - 4:
                raise ValueError(f"Stub ingress outside {owner}")
            check_ingress(address, site, payload[offset:offset + 4], pointer)
