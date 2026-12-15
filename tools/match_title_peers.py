#!/usr/bin/env python3
"""Rebuild independently located SF3 retail TITLE overlay C."""

import argparse
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_title_peers.json"
BUILD = ROOT / "local/build/title_peers"


def load_manifest():
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    expected = {
        "iInitializeSave": ("0x4E68", 44, "src/overlays/title_title2.c"),
        "iStartFirstLevel": ("0x385C", 44, "src/overlays/title.c"),
        "iExecuteLevel": ("0x3FE8", 64, "src/overlays/title_title2.c"),
        "iCardWaitForCompletion": ("0x27F0", 72, "src/overlays/title_title2.c"),
        "iInitializeChooser": ("0x4F0C", 20, "src/overlays/title.c"),
        "TitlePopModeWrapper_3EA0": ("0x3EA0", 32, "src/overlays/title.c"),
        "iUpdateIntro": ("0x531C", 44, "src/overlays/title.c"),
        "iUpdateDemo": ("0x5564", 44, "src/overlays/title.c"),
        "iSaveGameComplete": ("0x25E0", 56, "src/overlays/title.c"),
        "iOperationPush": ("0x189C", 108, "src/overlays/title_title2.c"),
        "iOperationPop": ("0x1908", 120, "src/overlays/title_title2.c"),
        "iOperationFlush": ("0x1980", 60, "src/overlays/title_title2.c"),
        "iOperationNext": ("0x19BC", 96, "src/overlays/title_title2.c"),
        "iTitleRestart": ("0x1A1C", 156, "src/overlays/title_title2.c"),
        "iTitleCheat": ("0x5B64", 148, "src/overlays/title.c"),
        "iSetupNamer": ("0x4AE0", 72, "src/overlays/title_title2.c"),
        "iCardWriteFile": ("0x28F8", 92, "src/overlays/title_title2.c"),
        "TitleSaveScreen": ("0x6428", 108, "src/overlays/title.c"),
        "iTitleInit": ("0x1314", 136, "src/overlays/title_title2.c"),
        "iRemoveWindows": ("0x1018", 160, "src/overlays/title_title2.c"),
    }
    rows = manifest["functions"]
    if (manifest["version"] != "SCUS_946.40_MAIN" or len(rows) != len(expected)
            or {row["name"] for row in rows} != set(expected)):
        raise ValueError("Unexpected TITLE function manifest")
    for row in rows:
        if (row["target_file"] != "BIN/TITLE.OVL"
                or (row["target_file_offset"], row["size"], row["source_path"]) != expected[row["name"]]
                or not (ROOT / row["source_path"]).is_file()):
            raise ValueError("Unexpected TITLE function source or target")
    return manifest


def verify_original(manifest, analysis_root):
    path = analysis_root / "retail/extracted/BIN/TITLE.OVL"
    data = path.read_bytes()
    overlays = [(p.name, p.read_bytes()) for p in
                sorted((analysis_root / "retail/extracted/BIN").glob("*.OVL"))]
    for row in manifest["functions"]:
        offset = int(row["target_file_offset"], 0)
        needle = data[offset:offset + row["size"]]
        if (match_shared.sha(data) != row["target_file_sha256"]
                or match_shared.sha(needle) != row["target_sha256"]):
            raise ValueError(f"Retail TITLE differs: {row['name']}")
        hits = []
        for name, blob in overlays:
            at = blob.find(needle)
            while at >= 0:
                hits.append((name, at))
                at = blob.find(needle, at + 1)
        expected_hits = [("TITLE.OVL", offset)]
        if row["name"] == "iOperationPush":
            expected_hits.append(("TITLE2.OVL", 0x283C))
        if row["name"] == "iTitleInit":
            expected_hits.append(("TITLE2.OVL", 0x233C))
        if row["name"] == "iRemoveWindows":
            expected_hits.append(("TITLE2.OVL", 0x1F7C))
        if hits != expected_hits:
            raise ValueError(f"TITLE native body is not unique: {row['name']} {hits}")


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
        linux_run(["python3", "tools/match_title_peers.py", "--worker"])
    else:
        match_shared.compile_worker(manifest)
    print("SF3 retail TITLE C verified against pinned fingerprints.")


if __name__ == "__main__":
    main()
