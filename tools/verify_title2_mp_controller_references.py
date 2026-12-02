#!/usr/bin/env python3
"""Pin nonretail references for the matched SF3 retail TITLE2 controller body."""

import argparse
import hashlib
import struct
from pathlib import Path


REFERENCES = {
    "retail": (0xAF0C, "e26d0786c2f67950faf0de9055738e155776e2f03697b958023974ac230d0efe",
               "128fa7179f1c67ed484125ed793be6f44eafde97404110e552a23ad402696f6c"),
    "august": (0xAFE4, "54039fe78383e11e518553fc1e19f1bef6ec29176acc92e33b7c30f90f24b03f",
               "f6faacd1faea7daf1a69a6c0f271e8d0607d8fd99bef51f879641e6b1c5442a9"),
    "october": (0xAEEC, "ccbbba17f4092f550720be1c5440c89e7c792a4881061d2fb0ca72f8abded657",
                "f9d1d60595a0c19d43018b2f21594af2c887e2264cf41885fee20dce2990d1fa"),
    "demo_ntsc": (0x7D2C, "0bb8d96b60a13f4a29fff4f240a7ea9fc28f1bda56b5d975480b6b93e488dcb6",
                   "41c3f86b2d41a1577d17346864997d8e21b31c2c4859a48fbcd7f0b850c5e32b"),
    "demo_pal_s": (0x7C98, "71ad07bb906ef4b238a45090d7b6a397ce309d9094613bc5ca3b87c3b9b45a0a",
                    "6c051a54925d5993119121dbfcea058f3caa1472c6a623864c5b574934e6a955"),
}
RELOCATION_WORDS = {3, 5, 12}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def verify(root):
    retail = None
    for build, (offset, file_hash, body_hash) in REFERENCES.items():
        data = (root / build / "extracted/BIN/TITLE2.OVL").read_bytes()
        body = data[offset:offset + 72]
        if sha(data) != file_hash or len(body) != 72 or sha(body) != body_hash:
            raise ValueError(f"{build} TITLE2 identity or body changed")
        words = struct.unpack("<18I", body)
        if retail is None:
            retail = words
        elif any(words[i] != retail[i] for i in range(18) if i not in RELOCATION_WORDS):
            raise ValueError(f"{build} TITLE2 control-flow shape changed")
        global_addr = ((words[3] & 0xFFFF) << 16) + struct.unpack("<h", body[5 * 4:5 * 4 + 2])[0]
        callee = 0x80000000 + ((words[12] & 0x03FFFFFF) << 2)
        print(f"{build}: TITLE2+0x{offset:X}, 72 bytes; current-item 0x{global_addr:X}, callee 0x{callee:X}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    verify(args.analysis_root)


if __name__ == "__main__":
    main()
