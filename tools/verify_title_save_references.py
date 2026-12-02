#!/usr/bin/env python3
"""Check SF3 build correspondence for one retail TITLE C match.

Only the retail body receives progress credit. Other builds are reference
evidence and are never treated as decomp targets by this script.
"""

import argparse
import hashlib
import struct
from pathlib import Path


FILES = {
    "retail": {
        "TITLE.OVL": ("3f4f177aa5ac49b280a1347798e7c6e58be56d845356920f05736cb41fe1c2c4", 0x25E0,
                      "98fce63c88df31b8746c287b9b0466ec041d0567d95d9691d05296b25cf8fc1b"),
        "TITLE2.OVL": ("e26d0786c2f67950faf0de9055738e155776e2f03697b958023974ac230d0efe", None, None),
    },
    "august": {
        "TITLE.OVL": ("0930050ea0c5654953a534a9c0288385df827d7c6d5c44e0f03275ec0854e5f3", 0x26B0,
                      "8b4084630eb4dab5976d0a2e782066bf2f04cecd3ed381b5cad4e4c776ba4a80"),
        "TITLE2.OVL": ("54039fe78383e11e518553fc1e19f1bef6ec29176acc92e33b7c30f90f24b03f", None, None),
    },
    "october": {
        "TITLE.OVL": ("5a3e6695adbe5a0c360563da5d6a34537b32d163e22b9309ecc8b664d294db48", 0x25E0,
                      "fce57d2f526582503b15186d607f5c0cb62c609023fa1a9c289feb5b190b2feb"),
        "TITLE2.OVL": ("ccbbba17f4092f550720be1c5440c89e7c792a4881061d2fb0ca72f8abded657", None, None),
    },
    "demo_ntsc": {
        "TITLE.OVL": ("ede15cf7bafe1c66f64fe4fac4c8fe7401d61b4521d397727cfa416ab36b2e8d", None, None),
        "TITLE2.OVL": ("0bb8d96b60a13f4a29fff4f240a7ea9fc28f1bda56b5d975480b6b93e488dcb6", None, None),
    },
    "demo_pal_s": {
        "TITLE.OVL": ("096c323bc31b655529e0b42e9b92a7bb331ff454da3d1588a82e6051b0178af6", None, None),
        "TITLE2.OVL": ("71ad07bb906ef4b238a45090d7b6a397ce309d9094613bc5ca3b87c3b9b45a0a", None, None),
    },
}
BODY_SIZE = 56
JAL_INDICES = {2, 6, 8}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    retail = (args.analysis_root / "retail/extracted/BIN/TITLE.OVL").read_bytes()[0x25E0:0x2618]
    signature = struct.unpack("<14I", retail)
    for build, files in FILES.items():
        for name, (full_sha, expected_offset, body_sha) in files.items():
            path = args.analysis_root / build / "extracted/BIN" / name
            data = path.read_bytes()
            if sha(data) != full_sha:
                raise ValueError(f"Reference file differs: {path}")
            hits = []
            for offset in range(0, len(data) - BODY_SIZE + 1, 4):
                words = struct.unpack_from("<14I", data, offset)
                if all(words[i] == signature[i] for i in range(14) if i not in JAL_INDICES):
                    hits.append(offset)
            if hits != ([] if expected_offset is None else [expected_offset]):
                raise ValueError(f"Unexpected complete-body shape: {path} {hits}")
            if expected_offset is not None and sha(data[expected_offset:expected_offset + BODY_SIZE]) != body_sha:
                raise ValueError(f"Reference body differs: {path} +0x{expected_offset:X}")
            print(f"{build} {name}: {f'+0x{expected_offset:X}' if hits else 'no matching body'}")
    print("Verified 3 TITLE counterparts; only the retail placement is tracked.")


if __name__ == "__main__":
    main()
