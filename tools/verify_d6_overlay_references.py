#!/usr/bin/env python3
"""Pin nonretail references for four SF3 retail overlay functions from SF2 leads."""

import argparse
import hashlib
import struct
from pathlib import Path


FILE_HASHES = {
    "retail": {
        "TITLE.OVL": "3f4f177aa5ac49b280a1347798e7c6e58be56d845356920f05736cb41fe1c2c4",
        "TITLE2.OVL": "e26d0786c2f67950faf0de9055738e155776e2f03697b958023974ac230d0efe",
        "MENU.OVL": "59c51285dd19a05aa4c69b41f9f7bceb6c90128726be2dac40437fdb2b4c8f97",
        "MENU2.OVL": "c3415698e5ff16808f728dd360cf342e1a1ea4b6f5776cbc226ec627ccc76292",
    },
    "august": {
        "TITLE.OVL": "0930050ea0c5654953a534a9c0288385df827d7c6d5c44e0f03275ec0854e5f3",
        "TITLE2.OVL": "54039fe78383e11e518553fc1e19f1bef6ec29176acc92e33b7c30f90f24b03f",
        "MENU.OVL": "480bdb247ebc48b96f0f080e35bfc157df76c791ed4c6217188898fe1b11f467",
        "MENU2.OVL": "76e4e2c62b1adee996fbee2d3f248e4b4894a2325ab4ec1a10d838b2b420a1cd",
    },
    "october": {
        "TITLE.OVL": "5a3e6695adbe5a0c360563da5d6a34537b32d163e22b9309ecc8b664d294db48",
        "TITLE2.OVL": "ccbbba17f4092f550720be1c5440c89e7c792a4881061d2fb0ca72f8abded657",
        "MENU.OVL": "7585016d452ab31d965368b5472b313757c82ca82e602a7cfaf82916838c10fc",
        "MENU2.OVL": "b1866543d642ffb3f8c171e45fcea769a0a2d2bd427792137ffbc51700573829",
    },
    "demo_ntsc": {
        "MENU.OVL": "6d05574d7b8d2d62b28aa706930a1662c7fd874f375657a9d4725408abf60d9e",
        "MENU2.OVL": "a8302b9b54d01d4c28e440ac5166df4fd7f63e454587251712a694096b5062b2",
    },
    "demo_pal_s": {
        "MENU.OVL": "db2101cc1aaa9a3d5738f57c8ba599078341eee15d425b37d8ea71794fbb9b29",
        "MENU2.OVL": "85a2de9edf425ede8aa5a0cbb61e3a72db58dbff7aeb5c2aa1184f3f6e9e3343",
    },
}

# Complete physical bodies, retail reference first. Only the listed word indices
# may differ between builds; all fixed instructions and branch fields must agree.
FUNCTIONS = {
    "iSetupNamer": (72, {2, 4, 14, 15}, (
        ("retail", "TITLE.OVL", 0x4AE0), ("retail", "TITLE2.OVL", 0x55B4),
        ("august", "TITLE.OVL", 0x4B80), ("august", "TITLE2.OVL", 0x568C),
        ("october", "TITLE.OVL", 0x4AE0), ("october", "TITLE2.OVL", 0x55B4),
    )),
    "iCardWriteFile": (92, {3, 5, 7, 9, 12, 13, 14, 15, 17}, (
        ("retail", "TITLE.OVL", 0x28F8), ("retail", "TITLE2.OVL", 0x38CC),
        ("august", "TITLE.OVL", 0x29C8), ("august", "TITLE2.OVL", 0x39A4),
        ("october", "TITLE.OVL", 0x28F8), ("october", "TITLE2.OVL", 0x38CC),
    )),
    "TitleSaveScreen": (108, {1, 2, 5, 6, 9, 11, 13, 15, 18, 21}, (
        ("retail", "TITLE.OVL", 0x6428),
        ("august", "TITLE.OVL", 0x64E4),
        ("october", "TITLE.OVL", 0x6428),
    )),
    "Menu_iExecuteQuery": (136, {3, 5, 8, 15, 18, 22, 25}, (
        ("retail", "MENU.OVL", 0x2370), ("retail", "MENU2.OVL", 0x22D8),
        ("august", "MENU.OVL", 0x238C), ("august", "MENU2.OVL", 0x22F4),
        ("october", "MENU.OVL", 0x2370), ("october", "MENU2.OVL", 0x22D8),
        ("demo_ntsc", "MENU.OVL", 0x228C), ("demo_ntsc", "MENU2.OVL", 0x223C),
        ("demo_pal_s", "MENU.OVL", 0x226C), ("demo_pal_s", "MENU2.OVL", 0x221C),
    )),
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def verify(root):
    for function, (size, variable_words, placements) in FUNCTIONS.items():
        reference = None
        for build, name, offset in placements:
            data = (root / build / "extracted/BIN" / name).read_bytes()
            body = data[offset:offset + size]
            if sha(data) != FILE_HASHES[build][name] or len(body) != size:
                raise ValueError(f"{build} {name} file or body changed")
            words = struct.unpack(f"<{size // 4}I", body)
            if reference is None:
                reference = words
            elif any(words[i] != reference[i] for i in range(len(words))
                     if i not in variable_words):
                raise ValueError(f"{function} fixed body changed: {build} {name}+0x{offset:X}")
            print(f"{function}: {build} {name}+0x{offset:X}, {size} bytes, {sha(body)}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    verify(args.analysis_root)


if __name__ == "__main__":
    main()
