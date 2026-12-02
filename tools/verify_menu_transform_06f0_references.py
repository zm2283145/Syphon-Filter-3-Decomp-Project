#!/usr/bin/env python3
"""Check reference-build occurrences of one retail-matched MENU transform.

These checks corroborate identity; only the retail manifest receives progress
credit. The game files remain outside the repository.
"""

import argparse
import hashlib
from pathlib import Path


BODY_SHA256 = "7ea0d9509ea54869fbd8defd45dcc0f9766d2c54405428f6f9120d1b32c7d5bc"
BODY_SIZE = 100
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


def sha(data):
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    for build, files in FILES.items():
        for name, (offset, full_sha) in files.items():
            path = args.analysis_root / build / "extracted/BIN" / name
            data = path.read_bytes()
            body = data[offset:offset + BODY_SIZE]
            if (sha(data) != full_sha or sha(body) != BODY_SHA256
                    or data.find(body) != offset
                    or data.find(body, offset + 1) != -1):
                raise ValueError(f"Reference body differs: {path} +0x{offset:X}")
            print(f"{build} {name} +0x{offset:X}: exact complete body")
    print("Verified 10 occurrences in 5 builds; only 2 retail placements are tracked.")


if __name__ == "__main__":
    main()
