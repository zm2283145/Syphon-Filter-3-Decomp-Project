#!/usr/bin/env python3
"""Verify six complete TITLE restart bodies, crediting only two retail placements."""

import argparse
import hashlib
import struct
from pathlib import Path


REFERENCES = {
    ("retail", "TITLE.OVL"): (0x1A1C, "3f4f177aa5ac49b280a1347798e7c6e58be56d845356920f05736cb41fe1c2c4",
                              "b2fa72f4fcebcb50a0b99581732a8da5df489c2d5cc8a86e3b1893e3d9e69201"),
    ("retail", "TITLE2.OVL"): (0x29BC, "e26d0786c2f67950faf0de9055738e155776e2f03697b958023974ac230d0efe",
                               "d5ef959f6415cb731f0cfd8f5ae6cc050e920ddbca651ce82098a039cb49db05"),
    ("august", "TITLE.OVL"): (0x1AE4, "0930050ea0c5654953a534a9c0288385df827d7c6d5c44e0f03275ec0854e5f3",
                              "4ff3d6de917b55001267e28a34a525aa7526cb2b7096001659fdd54c67a99e93"),
    ("august", "TITLE2.OVL"): (0x2A74, "54039fe78383e11e518553fc1e19f1bef6ec29176acc92e33b7c30f90f24b03f",
                               "8a1958e89d0b85ac3ff4f58cbf0dcdc5f8e97607079986d6c0263e243fbbfc26"),
    ("october", "TITLE.OVL"): (0x1A1C, "5a3e6695adbe5a0c360563da5d6a34537b32d163e22b9309ecc8b664d294db48",
                               "5982f17cab2983b9741efb9f2031ab55976a1064eb5dfba879d72e6b16f81f61"),
    ("october", "TITLE2.OVL"): (0x29BC, "ccbbba17f4092f550720be1c5440c89e7c792a4881061d2fb0ca72f8abded657",
                                "4837aa6bfcd3adabd7dbbded29d0c92a33784656c054b405f7dd5b0064150b14"),
}
RELOCATION_WORDS = {3, 8, 9, 10, 25, 27, 29, 30, 31, 32}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def verify(root):
    retail = None
    for (build, name), (offset, file_hash, body_hash) in REFERENCES.items():
        data = (root / build / "extracted/BIN" / name).read_bytes()
        body = data[offset:offset + 156]
        if sha(data) != file_hash or len(body) != 156 or sha(body) != body_hash:
            raise ValueError(f"{build} {name} identity or body changed")
        words = struct.unpack("<39I", body)
        if retail is None:
            retail = words
        elif any(words[i] != retail[i] for i in range(39) if i not in RELOCATION_WORDS):
            raise ValueError(f"{build} {name} control-flow shape changed")
        flush = 0x80000000 + ((words[3] & 0x03FFFFFF) << 2)
        pop = 0x80000000 + ((words[25] & 0x03FFFFFF) << 2)
        print(f"{build} {name}+0x{offset:X}: 156 bytes; flush 0x{flush:X}, pop 0x{pop:X}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    verify(args.analysis_root)


if __name__ == "__main__":
    main()
