#!/usr/bin/env python3
"""Check SF3 build correspondence for the retail TITLE operation queue.

Only retail TITLE and TITLE2 code receives progress credit. Other files are
reference evidence, with strict shape checks rather than decomp claims.
"""

import argparse
import hashlib
import struct
from pathlib import Path

from verify_title_save_references import FILES


BLOCK_SIZE = 384
BLOCKS = {
    ("retail", "TITLE.OVL"): (0x189C, "8c8186697bc421e4412d32643568e66bcbf8942cc101726701e28ed8932dcce1", set()),
    ("retail", "TITLE2.OVL"): (0x283C, "85f474e08f3397f46716523dcefd308e13c4b115c89ed8579a0bba63d9a68dad",
                                {0x9C, 0xF0, 0xF4, 0xF8, 0xFC, 0x16C}),
    ("october", "TITLE.OVL"): (0x189C, "3ecdeaa686b6ec529c3cd2153c5cf6ef90e94e63e5ef324a12c5a6121b89428a",
                               {0x4, 0x74, 0x9C, 0xE8, 0xF4, 0xFC, 0x124, 0x16C}),
    ("october", "TITLE2.OVL"): (0x283C, "d1c8853c35786189e04d615ece39929781c1a9ad54be576bd9789113cf62cb8e",
                                {0x4, 0x74, 0x9C, 0xE8, 0xF0, 0xF4, 0xF8, 0xFC, 0x124, 0x16C}),
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    retail = (args.analysis_root / "retail/extracted/BIN/TITLE.OVL").read_bytes()[0x189C:0x1A1C]
    push_words = struct.unpack("<27I", retail[:108])
    for build, files in FILES.items():
        for name, (full_sha, _, _) in files.items():
            path = args.analysis_root / build / "extracted/BIN" / name
            data = path.read_bytes()
            if sha(data) != full_sha:
                raise ValueError(f"Reference file differs: {path}")
            expected = BLOCKS.get((build, name))
            if expected is None:
                # A related function may exist, but the complete retail push
                # body shape does not survive with just its global relocated.
                hits = []
                for offset in range(0, len(data) - 108 + 1, 4):
                    words = struct.unpack_from("<27I", data, offset)
                    if all(words[i] == push_words[i] for i in range(27) if i != 1):
                        hits.append(offset)
                if hits:
                    raise ValueError(f"Unexpected strict push body: {path} {hits}")
                print(f"{build} {name}: no strict retail push body")
                continue
            offset, block_sha, expected_differences = expected
            block = data[offset:offset + BLOCK_SIZE]
            differences = {i for i in range(0, BLOCK_SIZE, 4)
                           if block[i:i + 4] != retail[i:i + 4]}
            if (len(block) != BLOCK_SIZE or sha(block) != block_sha
                    or differences != expected_differences):
                raise ValueError(f"Reference block differs: {path} +0x{offset:X}")
            print(f"{build} {name} +0x{offset:X}: 384-byte block verified")
    print("Verified 4 full blocks; only 2 retail blocks receive progress credit.")


if __name__ == "__main__":
    main()
