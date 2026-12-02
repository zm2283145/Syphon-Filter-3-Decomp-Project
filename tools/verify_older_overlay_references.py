#!/usr/bin/env python3
"""Verify older SF2 leads against pinned SF3 overlay files across builds."""

import argparse
import hashlib
import struct
from pathlib import Path

from verify_d6_overlay_references import FILE_HASHES


DEMO_TITLE_HASHES = {
    "demo_ntsc": {
        "TITLE.OVL": "ede15cf7bafe1c66f64fe4fac4c8fe7401d61b4521d397727cfa416ab36b2e8d",
        "TITLE2.OVL": "0bb8d96b60a13f4a29fff4f240a7ea9fc28f1bda56b5d975480b6b93e488dcb6",
    },
    "demo_pal_s": {
        "TITLE.OVL": "096c323bc31b655529e0b42e9b92a7bb331ff454da3d1588a82e6051b0178af6",
        "TITLE2.OVL": "71ad07bb906ef4b238a45090d7b6a397ce309d9094613bc5ca3b87c3b9b45a0a",
    },
}


# Names and exact locations are reference evidence. Only retail manifests
# receive ByteMatch credits. Each pair lists MENU/TITLE, then MENU2/TITLE2.
FUNCTIONS = {
    "MenuFunction_00F2C": ("MENU", 96, set(), {
        "retail": (0x1188, 0x1168), "august": (0x11A4, 0x1184),
        "october": (0x1188, 0x1168), "demo_ntsc": (0x11A0, 0x1180),
        "demo_pal_s": (0x1180, 0x1160),
    }),
    "iMenuChangeSlider": ("MENU", 132, {18, 25}, {
        "retail": (0x1C30, 0x1BD0), "august": (0x1C4C, 0x1BEC),
        "october": (0x1C30, 0x1BD0), "demo_ntsc": (0x1C48, 0x1BE8),
        "demo_pal_s": (0x1C28, 0x1BC8),
    }),
    "MenuFunction_03FB0": ("MENU", 100, {3, 8}, {
        "retail": (0x4304, 0x4244), "august": (0x4320, 0x4260),
        "october": (0x4304, 0x4244), "demo_ntsc": (0x3F98, 0x3F48),
        "demo_pal_s": (0x3F78, 0x3F28),
    }),
    "MenuFunction_05004": ("MENU", 148, {9, 10, 26}, {
        "retail": (0x51D0, 0x4E34), "october": (0x51D0, 0x4E34),
        "demo_pal_s": (0x4E08, 0x4AE0),
    }),
    "iTitleInit": ("TITLE", 136, {6}, {
        "retail": (0x1314, 0x233C), "august": (0x1398, 0x23B0),
        "october": (0x1314, 0x233C),
    }),
    "iRemoveWindows": ("TITLE", 160, {10, 18, 23}, {
        "retail": (0x1018, 0x1F7C), "august": (0x1048, 0x1F9C),
        "october": (0x1018, 0x1F7C), "demo_ntsc": (0xB88, 0x1AF4),
        "demo_pal_s": (0xB70, 0x1AD4),
    }),
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def verify(root):
    for function, (stem, size, variable_words, builds) in FUNCTIONS.items():
        reference = None
        for build, offsets in builds.items():
            for index, offset in enumerate(offsets):
                name = f"{stem}{'2' if index else ''}.OVL"
                data = (root / build / "extracted/BIN" / name).read_bytes()
                body = data[offset:offset + size]
                expected_file_hash = FILE_HASHES[build].get(name) or DEMO_TITLE_HASHES[build][name]
                if sha(data) != expected_file_hash or len(body) != size:
                    raise ValueError(f"{function} reference file changed: {build} {name}")
                words = struct.unpack(f"<{size // 4}I", body)
                if reference is None:
                    reference = words
                elif any(words[i] != reference[i] for i in range(len(words))
                         if i not in variable_words):
                    raise ValueError(f"{function} fixed instructions changed: {build} {name}+0x{offset:X}")
                print(f"{function}: {build} {name}+0x{offset:X}, {size}B, {sha(body)}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    verify(args.analysis_root)


if __name__ == "__main__":
    main()
