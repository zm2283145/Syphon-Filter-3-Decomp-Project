#!/usr/bin/env python3
"""Check reference-build occurrences of retail-matched MENU code.

These checks corroborate identity; only the retail manifest receives progress
credit. The game files remain outside the repository.
"""

import argparse
import hashlib
from pathlib import Path


BODY_SHA256 = "7ea0d9509ea54869fbd8defd45dcc0f9766d2c54405428f6f9120d1b32c7d5bc"
BODY_SIZE = 100
SECOND_SHA256 = "de41ca143d1a7c869752ae45a0c501eb129e82c1e9199181427b349b6ee1075d"
SECOND_SIZE = 96
THIRD_SHA256 = "39cdc3c19e0545952362bca5d9a8cd60cc092337345d95c3d1b6829e3cc89e4f"
THIRD_SIZE = 100
FILES = {
    "retail": {
        "MENU.OVL": (0x6F0, "59c51285dd19a05aa4c69b41f9f7bceb6c90128726be2dac40437fdb2b4c8f97"),
        "MENU2.OVL": (0x6A8, "c3415698e5ff16808f728dd360cf342e1a1ea4b6f5776cbc226ec627ccc76292"),
    },
    "august": {
        "MENU.OVL": (0x70C, "480bdb247ebc48b96f0f080e35bfc157df76c791ed4c6217188898fe1b11f467"),
        "MENU2.OVL": (0x6C4, "76e4e2c62b1adee996fbee2d3f248e4b4894a2325ab4ec1a10d838b2b420a1cd"),
    },
    "october": {
        "MENU.OVL": (0x6F0, "7585016d452ab31d965368b5472b313757c82ca82e602a7cfaf82916838c10fc"),
        "MENU2.OVL": (0x6A8, "b1866543d642ffb3f8c171e45fcea769a0a2d2bd427792137ffbc51700573829"),
    },
    "demo_ntsc": {
        "MENU.OVL": (0x6E0, "6d05574d7b8d2d62b28aa706930a1662c7fd874f375657a9d4725408abf60d9e"),
        "MENU2.OVL": (0x6C0, "a8302b9b54d01d4c28e440ac5166df4fd7f63e454587251712a694096b5062b2"),
    },
    "demo_pal_s": {
        "MENU.OVL": (0x6C0, "db2101cc1aaa9a3d5738f57c8ba599078341eee15d425b37d8ea71794fbb9b29"),
        "MENU2.OVL": (0x6A0, "85a2de9edf425ede8aa5a0cbb61e3a72db58dbff7aeb5c2aa1184f3f6e9e3343"),
    },
}
SECOND_OFFSETS = {
    "retail": {"MENU.OVL": 0xA14, "MENU2.OVL": 0x9CC},
    "august": {"MENU.OVL": 0xA30, "MENU2.OVL": 0x9E8},
    "october": {"MENU.OVL": 0xA14, "MENU2.OVL": 0x9CC},
    "demo_ntsc": {"MENU.OVL": 0xA04, "MENU2.OVL": 0x9E4},
    "demo_pal_s": {"MENU.OVL": 0x9E4, "MENU2.OVL": 0x9C4},
}
THIRD_OFFSETS = {
    "retail": {"MENU.OVL": 0xC44, "MENU2.OVL": 0xBFC},
    "august": {"MENU.OVL": 0xC60, "MENU2.OVL": 0xC18},
    "october": {"MENU.OVL": 0xC44, "MENU2.OVL": 0xBFC},
    "demo_ntsc": {"MENU.OVL": 0xC34, "MENU2.OVL": 0xC14},
    "demo_pal_s": {"MENU.OVL": 0xC14, "MENU2.OVL": 0xBF4},
}
STATE_BODY_SIZE = 100
STATE_BODY = {
    "retail": (0x4E8, 0x4A0, "378f2a49a79ecbc10143094c5d0bf85a909a55596a518d9d6a5b3db38be57d9d"),
    "august": (0x504, 0x4BC, "34e1324a9e3f6a7e014dad80cfc06d6847f41726768478dd8089831193222941"),
    "october": (0x4E8, 0x4A0, "74fabc7526d2d8175c6e46c16e99024df0596792e8063817475a214afbac3ed3"),
    "demo_ntsc": (0x4D8, 0x4B8, "cae8812730d496116c5dadbbaac9d37f9b020f43ed055f7e5f7e9d507755ee49"),
    "demo_pal_s": (0x4B8, 0x498, "52f0e9a2ea7d3d50e3671e1b5972fb0e9b2f929a148f5812575336026a56b8eb"),
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    state_retail = (args.analysis_root / "retail/extracted/BIN/MENU.OVL").read_bytes()[0x4E8:0x54C]
    for build, files in FILES.items():
        for name, (offset, full_sha) in files.items():
            path = args.analysis_root / build / "extracted/BIN" / name
            data = path.read_bytes()
            body = data[offset:offset + BODY_SIZE]
            if (sha(data) != full_sha or sha(body) != BODY_SHA256
                    or data.find(body) != offset
                    or data.find(body, offset + 1) != -1):
                raise ValueError(f"Reference body differs: {path} +0x{offset:X}")
            second_offset = SECOND_OFFSETS[build][name]
            second = data[second_offset:second_offset + SECOND_SIZE]
            if (sha(second) != SECOND_SHA256
                    or data.find(second) != second_offset
                    or data.find(second, second_offset + 1) != -1):
                raise ValueError(f"Reference body differs: {path} +0x{second_offset:X}")
            third_offset = THIRD_OFFSETS[build][name]
            third = data[third_offset:third_offset + THIRD_SIZE]
            if (sha(third) != THIRD_SHA256
                    or data.find(third) != third_offset
                    or data.find(third, third_offset + 1) != -1):
                raise ValueError(f"Reference body differs: {path} +0x{third_offset:X}")
            menu_offset, menu2_offset, state_sha = STATE_BODY[build]
            state_offset = menu_offset if name == "MENU.OVL" else menu2_offset
            state = data[state_offset:state_offset + STATE_BODY_SIZE]
            if (sha(state) != state_sha
                    or state[:4] + state[8:] != state_retail[:4] + state_retail[8:]
                    or data.find(state) != state_offset
                    or data.find(state, state_offset + 1) != -1):
                raise ValueError(f"Reference body differs: {path} +0x{state_offset:X}")
            print(f"{build} {name}: 0x{offset:X}, 0x{second_offset:X}, "
                  f"0x{third_offset:X}, 0x{state_offset:X} verified")
    print("Verified 40 occurrences in 5 builds; only 8 retail placements are tracked.")


if __name__ == "__main__":
    main()
