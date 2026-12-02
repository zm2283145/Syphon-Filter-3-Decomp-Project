#!/usr/bin/env python3
"""Rebuild two separate SF3 retail MENU2 overlay targets."""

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
    }
    rows = manifest["functions"]
    if (manifest["version"] != "SCUS_946.40_MAIN" or len(rows) != 2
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
    peers = {"MenuFunction_00458": 0x478, "MenuFunction_03A6C": 0x3DD4}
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
        if hits != [("MENU.OVL", peers[row["name"]]), ("MENU2.OVL", offset)]:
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
