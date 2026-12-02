#!/usr/bin/env python3
"""Rebuild separately pinned SF3 retail MENU2 overlay targets."""

import argparse
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_menu2_peers.json"
BUILD = ROOT / "local/build/menu2_peers"


def load_manifest():
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    expected = {
        "MenuFunction_00458": ("0x430", 72, "src/recovered/menu_peer_0458.c"),
        "MenuFunction_03A6C": ("0x3D14", 72, "src/recovered/menu_peer_3a6c.c"),
        "MenuFunction_00EEC": ("0x1128", 64, "src/recovered/menu_peer_0eec.c"),
        "MenuFunction_06F4C": ("0x6CF0", 44, "src/recovered/menu_peer_6f4c.c"),
        "MenuFunction_01BCC": ("0x1E00", 40, "src/recovered/menu_peer_1bcc.c"),
        "MenuFunction_01D20": ("0x1ED8", 52, "src/recovered/menu_peer_1d20.c"),
        "MenuFunction_01634": ("0x1830", 48, "src/recovered/menu_peer_1634.c"),
        "MenuFunction_021D4": ("0x2360", 64, "src/recovered/menu_peer_21d4.c"),
        "MenuFunction_01BF4": ("0x1E28", 64, "src/recovered/menu_peer_1bf4.c"),
        "MenuFunction_04014": ("0x42A8", 68, "src/recovered/menu_peer_4014.c"),
        "MenuFunction_030C8": ("0x33D4", 80, "src/recovered/menu_peer_30c8.c"),
        "MenuFunction_014D4": ("0x16D0", 92, "src/recovered/menu_peer_14d4.c"),
        "MenuFunction_01F44": ("0x20D0", 96, "src/recovered/menu_peer_1f44.c"),
        "MenuFunction_00980": ("0xC60", 96, "src/recovered/menu_peer_0980.c"),
        "MenuTransform_0954": ("0x90C", 96, "src/recovered/menu_transform_0954.c"),
        "MenuTransform_09B4": ("0x96C", 96, "src/recovered/menu_transform_09b4.c"),
        "MenuTransform_0628": ("0x5E0", 100, "src/recovered/menu_transform_0628.c"),
        "MenuTransform_068C": ("0x644", 100, "src/recovered/menu_transform_068c.c"),
        "MenuTransform_07C0": ("0x778", 100, "src/recovered/menu_transform_07c0.c"),
        "MenuTransform_06F0": ("0x6A8", 100, "src/recovered/menu_transform_06f0.c"),
        "MenuTransform_0A14": ("0x9CC", 96, "src/recovered/menu_transform_0a14.c"),
        "MenuTransform_0C44": ("0xBFC", 100, "src/recovered/menu_transform_0c44.c"),
        "MenuFunction_00B80": ("0x4A0", 100, "src/recovered/menu_peer_0b80.c"),
        "iMenuSelectSlider": ("0x1B2C", 164, "src/recovered/menu_slider_select.c"),
        "iMenuDeleteSlider": ("0x1C54", 144, "src/recovered/menu_slider_delete.c"),
        "MenuStoreAndBeginMode": ("0x6620", 64, "src/recovered/menu_store_and_start.c"),
        "Menu_iExecuteQuery": ("0x22D8", 136, "src/recovered/menu_execute_query.c"),
        "MenuFunction_00F2C": ("0x1168", 96, "src/recovered/menu_parse_entries.c"),
        "iMenuChangeSlider": ("0x1BD0", 132, "src/recovered/menu_change_slider.c"),
        "MenuFunction_03FB0": ("0x4244", 100, "src/recovered/menu_compare_candidates.c"),
        "MenuFunction_05004": ("0x4E34", 148, "src/recovered/menu_name_extension.c"),
    }
    rows = manifest["functions"]
    if (manifest["version"] != "SCUS_946.40_MAIN" or len(rows) != len(expected)
            or {row["name"] for row in rows} != set(expected)):
        raise ValueError("Unexpected MENU2 function manifest")
    for row in rows:
        if (row["target_file"] != "BIN/MENU2.OVL"
                or (row["target_file_offset"], row["size"], row["source_path"]) != expected[row["name"]]
                or row.get("report_unit") != f"MENU2_{row['name']}_{int(row['target_file_offset'], 0):04X}"
                or not (ROOT / row["source_path"]).is_file()):
            raise ValueError("Unexpected MENU2 function source or target")
    return manifest


def verify_original(manifest, analysis_root):
    path = analysis_root / "retail/extracted/BIN/MENU2.OVL"
    data = path.read_bytes()
    overlays = [(p.name, p.read_bytes()) for p in
                sorted((analysis_root / "retail/extracted/BIN").glob("*.OVL"))]
    peers = {"MenuFunction_00458": 0x478, "MenuFunction_03A6C": 0x3DD4,
             "MenuFunction_01F44": 0x2168, "MenuFunction_00980": 0xCA8,
             "MenuTransform_0954": 0x954, "MenuTransform_09B4": 0x9B4,
             "MenuTransform_0628": 0x628, "MenuTransform_068C": 0x68C,
             "MenuTransform_07C0": 0x7C0, "MenuTransform_06F0": 0x6F0,
             "MenuTransform_0A14": 0xA14, "MenuTransform_0C44": 0xC44,
             "MenuFunction_00B80": 0x4E8, "iMenuDeleteSlider": 0x1CB4,
             "MenuFunction_00F2C": 0x1188, "iMenuChangeSlider": 0x1C30}
    for row in manifest["functions"]:
        offset = int(row["target_file_offset"], 0)
        needle = data[offset:offset + row["size"]]
        if (match_shared.sha(data) != row["target_file_sha256"]
                or match_shared.sha(needle) != row["target_sha256"]):
            raise ValueError(f"Retail MENU2 differs: {row['name']}")
        hits = []
        for name, blob in overlays:
            at = blob.find(needle)
            while at >= 0:
                hits.append((name, at))
                at = blob.find(needle, at + 1)
        expected_hits = [("MENU2.OVL", offset)]
        if row["name"] in peers:
            expected_hits.insert(0, ("MENU.OVL", peers[row["name"]]))
        if hits != expected_hits:
            raise ValueError(f"MENU2 counterpart differs: {row['name']} {hits}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--analysis-root", type=Path)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = load_manifest()
    if args.analysis_root:
        verify_original(manifest, args.analysis_root)
    match_shared.BUILD = BUILD
    if args.worker:
        match_shared.compile_worker(manifest)
        return
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_menu2_peers.py", "--worker"])
    else:
        match_shared.compile_worker(manifest)
    print("SF3 retail MENU2 C verified against pinned fingerprints.")


if __name__ == "__main__":
    main()
