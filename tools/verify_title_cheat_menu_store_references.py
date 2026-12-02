#!/usr/bin/env python3
"""Pin complete SF3 TITLE cheat and MENU store bodies across five builds."""

import argparse
import hashlib
import struct
from pathlib import Path


# Build, file, file SHA-256, function offset, complete body SHA-256.
ROWS = (
    ("retail", "TITLE.OVL", "3f4f177aa5ac49b280a1347798e7c6e58be56d845356920f05736cb41fe1c2c4", 0x5B64, "59220f948f4d2f6600f1bb25d0f4ea863b483b66ad8b323fc227611793f8299b"),
    ("retail", "MENU.OVL", "59c51285dd19a05aa4c69b41f9f7bceb6c90128726be2dac40437fdb2b4c8f97", 0x6A30, "963aae97ba5066aa43fc1ea4c4755382479cf1d65611ec878581fcc197c6e8f6"),
    ("retail", "MENU2.OVL", "c3415698e5ff16808f728dd360cf342e1a1ea4b6f5776cbc226ec627ccc76292", 0x6620, "e8df842519ec6164a7f8030673b12d317e8ad91be7150975d219e6837e935885"),
    ("august", "TITLE.OVL", "0930050ea0c5654953a534a9c0288385df827d7c6d5c44e0f03275ec0854e5f3", 0x5C2C, "d590978a654a6933992c11fdd737b90f255b7b672531ddd1a0d06c7d182be9d5"),
    ("august", "MENU.OVL", "480bdb247ebc48b96f0f080e35bfc157df76c791ed4c6217188898fe1b11f467", 0x6B50, "8874a9ef8f5e8eb22c3b32e6c4abbe21f28429cb66e37da5bbbfa22e5d56387a"),
    ("august", "MENU2.OVL", "76e4e2c62b1adee996fbee2d3f248e4b4894a2325ab4ec1a10d838b2b420a1cd", 0x6740, "e93b4cfa2371fe4afd222050eedce3a243e340687c07f19ff8edd43f3a9d30b3"),
    ("october", "TITLE.OVL", "5a3e6695adbe5a0c360563da5d6a34537b32d163e22b9309ecc8b664d294db48", 0x5B64, "5a75aa24a1073e88db8fc8f71c4fe2c7d20eb34339f662fa8be0915ed762852f"),
    ("october", "MENU.OVL", "7585016d452ab31d965368b5472b313757c82ca82e602a7cfaf82916838c10fc", 0x6A30, "621f418ed4ad9091d937d807e5b801f306df8fb85d750d749e02317e32405f05"),
    ("october", "MENU2.OVL", "b1866543d642ffb3f8c171e45fcea769a0a2d2bd427792137ffbc51700573829", 0x6620, "7f392420c664f3aba5be38e678ec792c21b0d41671a1afd31951906b80cb3155"),
    ("demo_ntsc", "TITLE.OVL", "ede15cf7bafe1c66f64fe4fac4c8fe7401d61b4521d397727cfa416ab36b2e8d", 0x29E8, "86e765d4d2a409c1846a40161dfe89ce1bc369309652e8d4d0652dfa12fd755a"),
    ("demo_ntsc", "MENU.OVL", "6d05574d7b8d2d62b28aa706930a1662c7fd874f375657a9d4725408abf60d9e", 0x66A8, "39f0ac514b1bf357a56f06c35ba87b3fd932e3c992b322c1f2233701c5a2a97b"),
    ("demo_ntsc", "MENU2.OVL", "a8302b9b54d01d4c28e440ac5166df4fd7f63e454587251712a694096b5062b2", 0x636C, "7ef7cd8a7c1fca4d0c9f0905ddee180ea4c6ed62937a47fe7e088c04ebfae332"),
    ("demo_pal_s", "TITLE.OVL", "096c323bc31b655529e0b42e9b92a7bb331ff454da3d1588a82e6051b0178af6", 0x2954, "79d88f751226b39754ea86ae4de8c591d09036c81a6f3066448e52df51246212"),
    ("demo_pal_s", "MENU.OVL", "db2101cc1aaa9a3d5738f57c8ba599078341eee15d425b37d8ea71794fbb9b29", 0x6584, "ed49a4dab019b254ebdb2afff44125aa0b6634ac4aed019ffff6de665face764"),
    ("demo_pal_s", "MENU2.OVL", "85a2de9edf425ede8aa5a0cbb61e3a72db58dbff7aeb5c2aa1184f3f6e9e3343", 0x6248, "76084dda451e983c119ce203c03370d98c98ebc6cbf178f608010e63ef488155"),
)
VARIABLE_WORDS = {
    "TITLE.OVL": {6, 10, 14, 16, 19, 24, 28, 29, 31},
    "MENU.OVL": {3, 5, 6, 7, 10},
    "MENU2.OVL": {3, 5, 6, 7, 10},
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def verify(root):
    reference = {}
    for build, name, file_hash, offset, body_hash in ROWS:
        data = (root / build / "extracted/BIN" / name).read_bytes()
        size = 148 if name == "TITLE.OVL" else 64
        body = data[offset:offset + size]
        if sha(data) != file_hash or len(body) != size or sha(body) != body_hash:
            raise ValueError(f"{build} {name}+0x{offset:X} identity changed")
        words = struct.unpack(f"<{size // 4}I", body)
        key = "TITLE" if name == "TITLE.OVL" else "MENU"
        if key not in reference:
            reference[key] = words
        elif any(words[i] != reference[key][i] for i in range(len(words))
                 if i not in VARIABLE_WORDS[name]):
            raise ValueError(f"{build} {name}+0x{offset:X} fixed instructions changed")
        if name == "TITLE.OVL" and words[26] != 0x34420006:
            raise ValueError(f"{build} cheat-mask constant changed")
        print(f"{build} {name}+0x{offset:X}: {size} bytes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    verify(args.analysis_root)


if __name__ == "__main__":
    main()
