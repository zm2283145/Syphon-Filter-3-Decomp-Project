#!/usr/bin/env python3
"""Rebuild one independently located SF3 retail MENU overlay function."""

import argparse
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_menu_pending.json"
BUILD = ROOT / "local/build/menu_pending"


def load_manifest():
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    expected = {
        "MenuSetPendingStateIfActive": ("0x51AC", 36, "src/recovered/menu_pending_state.c"),
        "MenuFunction_01BCC": ("0x1E28", 40, "src/recovered/menu_peer_1bcc.c"),
        "MenuFunction_01D20": ("0x1F44", 52, "src/recovered/menu_peer_1d20.c"),
        "MenuFunction_00EEC": ("0x1148", 64, "src/recovered/menu_peer_0eec.c"),
        "MenuFunction_01634": ("0x1890", 48, "src/recovered/menu_peer_1634.c"),
        "MenuFunction_01494": ("0x16F0", 64, "src/recovered/menu_peer_1494.c"),
        "MenuFunction_021D4": ("0x23F8", 64, "src/recovered/menu_peer_21d4.c"),
        "MenuFunction_01BF4": ("0x1E50", 64, "src/recovered/menu_peer_1bf4.c"),
        "MenuFunction_00458": ("0x478", 72, "src/recovered/menu_peer_0458.c"),
        "MenuFunction_03A6C": ("0x3DD4", 72, "src/recovered/menu_peer_3a6c.c"),
        "MenuFunction_06F4C": ("0x7100", 44, "src/recovered/menu_peer_6f4c.c"),
        "MenuFunction_04014": ("0x4368", 68, "src/recovered/menu_peer_4014.c"),
        "MenuFunction_030C8": ("0x346C", 80, "src/recovered/menu_peer_30c8.c"),
        "MenuFunction_014D4": ("0x1730", 92, "src/recovered/menu_peer_14d4.c"),
        "MenuFunction_01F44": ("0x2168", 96, "src/recovered/menu_peer_1f44.c"),
        "MenuFunction_00980": ("0xCA8", 96, "src/recovered/menu_peer_0980.c"),
        "MenuTransform_0954": ("0x954", 96, "src/recovered/menu_transform_0954.c"),
        "MenuTransform_09B4": ("0x9B4", 96, "src/recovered/menu_transform_09b4.c"),
        "MenuTransform_0628": ("0x628", 100, "src/recovered/menu_transform_0628.c"),
        "MenuTransform_068C": ("0x68C", 100, "src/recovered/menu_transform_068c.c"),
        "MenuTransform_07C0": ("0x7C0", 100, "src/recovered/menu_transform_07c0.c"),
        "MenuTransform_06F0": ("0x6F0", 100, "src/recovered/menu_transform_06f0.c"),
        "MenuTransform_0A14": ("0xA14", 96, "src/recovered/menu_transform_0a14.c"),
        "MenuTransform_0C44": ("0xC44", 100, "src/recovered/menu_transform_0c44.c"),
        "MenuFunction_00B80": ("0x4E8", 100, "src/recovered/menu_peer_0b80.c"),
        "iMenuSelectSlider": ("0x1B8C", 164, "src/recovered/menu_slider_select.c"),
        "iMenuDeleteSlider": ("0x1CB4", 144, "src/recovered/menu_slider_delete.c"),
        "MenuStoreAndBeginMode": ("0x6A30", 64, "src/recovered/menu_store_and_start.c"),
        "Menu_iExecuteQuery": ("0x2370", 136, "src/recovered/menu_execute_query.c"),
        "MenuFunction_00F2C": ("0x1188", 96, "src/recovered/menu_parse_entries.c"),
        "iMenuChangeSlider": ("0x1C30", 132, "src/recovered/menu_change_slider.c"),
        "MenuFunction_03FB0": ("0x4304", 100, "src/recovered/menu_compare_candidates.c"),
        "MenuFunction_05004": ("0x51D0", 148, "src/recovered/menu_name_extension.c"),
    }
    if (manifest["version"] != "SCUS_946.40_MAIN"
            or len(manifest["functions"]) != len(expected)
            or {row["name"] for row in manifest["functions"]} != set(expected)):
        raise ValueError("Unexpected menu function set")
    for row in manifest["functions"]:
        if (row["target_file"] != "BIN/MENU.OVL"
                or (row["target_file_offset"], row["size"], row["source_path"]) != expected[row["name"]]
                or not (ROOT / row["source_path"]).is_file()):
            raise ValueError("Unexpected menu overlay function")
    return manifest


def verify_original(manifest, analysis_root):
    path = analysis_root / "retail/extracted/BIN/MENU.OVL"
    data = path.read_bytes()
    if any(match_shared.sha(data) != row["target_file_sha256"] for row in manifest["functions"]):
        raise ValueError(f"Retail MENU overlay differs: {path}")
    overlays = [(p.name, p.read_bytes()) for p in
                sorted((analysis_root / "retail/extracted/BIN").glob("*.OVL"))]
    for row in manifest["functions"]:
        offset = int(row["target_file_offset"], 0)
        needle = data[offset:offset + row["size"]]
        if match_shared.sha(needle) != row["target_sha256"]:
            raise ValueError(f"Retail MENU function differs: {row['name']}")
        hits = []
        for name, blob in overlays:
            at = blob.find(needle)
            while at >= 0:
                hits.append((name, at))
                at = blob.find(needle, at + 1)
        expected_hits = [("MENU.OVL", offset)]
        if row["name"] == "MenuFunction_00458":
            expected_hits.append(("MENU2.OVL", 0x430))
        if row["name"] == "MenuFunction_03A6C":
            expected_hits.append(("MENU2.OVL", 0x3D14))
        if row["name"] == "MenuFunction_01F44":
            expected_hits.append(("MENU2.OVL", 0x20D0))
        if row["name"] == "MenuFunction_00980":
            expected_hits.append(("MENU2.OVL", 0xC60))
        if row["name"] == "MenuTransform_0954":
            expected_hits.append(("MENU2.OVL", 0x90C))
        if row["name"] == "MenuTransform_09B4":
            expected_hits.append(("MENU2.OVL", 0x96C))
        if row["name"] == "MenuTransform_0628":
            expected_hits.append(("MENU2.OVL", 0x5E0))
        if row["name"] == "MenuTransform_068C":
            expected_hits.append(("MENU2.OVL", 0x644))
        if row["name"] == "MenuTransform_07C0":
            expected_hits.append(("MENU2.OVL", 0x778))
        if row["name"] == "MenuTransform_06F0":
            expected_hits.append(("MENU2.OVL", 0x6A8))
        if row["name"] == "MenuTransform_0A14":
            expected_hits.append(("MENU2.OVL", 0x9CC))
        if row["name"] == "MenuTransform_0C44":
            expected_hits.append(("MENU2.OVL", 0xBFC))
        if row["name"] == "MenuFunction_00B80":
            expected_hits.append(("MENU2.OVL", 0x4A0))
        if row["name"] == "iMenuDeleteSlider":
            expected_hits.append(("MENU2.OVL", 0x1C54))
        if row["name"] == "MenuFunction_00F2C":
            expected_hits.append(("MENU2.OVL", 0x1168))
        if row["name"] == "iMenuChangeSlider":
            expected_hits.append(("MENU2.OVL", 0x1BD0))
        if hits != expected_hits:
            raise ValueError(f"MENU function identity is ambiguous: {row['name']} {hits}")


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
        linux_run(["python3", "tools/match_menu_pending.py", "--worker"])
    else:
        match_shared.compile_worker(manifest)
    print("SF3 retail MENU C verified against pinned fingerprint.")


if __name__ == "__main__":
    main()
