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
    if manifest["version"] != "SCUS_946.40_MAIN" or len(manifest["functions"]) != 1:
        raise ValueError("Unexpected menu overlay manifest")
    row = manifest["functions"][0]
    if (row["name"] != "MenuSetPendingStateIfActive"
            or row["target_file"] != "BIN/MENU.OVL"
            or row["target_file_offset"] != "0x51AC" or row["size"] != 36
            or row["source_path"] != "src/recovered/menu_pending_state.c"
            or not (ROOT / row["source_path"]).is_file()):
        raise ValueError("Unexpected menu overlay function")
    return manifest


def verify_original(manifest, analysis_root):
    row = manifest["functions"][0]
    path = analysis_root / "retail/extracted" / row["target_file"]
    data = path.read_bytes()
    offset = int(row["target_file_offset"], 0)
    if (match_shared.sha(data) != row["target_file_sha256"]
            or match_shared.sha(data[offset:offset + row["size"]]) != row["target_sha256"]):
        raise ValueError(f"Retail MENU overlay differs: {path}")
    needle = data[offset:offset + row["size"]]
    hits = []
    for overlay in sorted((analysis_root / "retail/extracted/BIN").glob("*.OVL")):
        blob = overlay.read_bytes()
        at = blob.find(needle)
        while at >= 0:
            hits.append((overlay.name, at))
            at = blob.find(needle, at + 1)
    if hits != [("MENU.OVL", offset)]:
        raise ValueError(f"MENU function identity is ambiguous: {hits}")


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
