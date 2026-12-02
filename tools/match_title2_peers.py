#!/usr/bin/env python3
"""Rebuild distinct SF3 retail TITLE2 overlay C targets."""

import argparse
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_title2_peers.json"
BUILD = ROOT / "local/build/title2_peers"


def load_manifest():
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    expected = {
        "iInitializeSave": ("0x76D0", 44, "src/recovered/title_initialize_save.c"),
        "iExecuteLevel": ("0x4C0C", 64, "src/recovered/title_execute_level.c"),
        "iCardWaitForCompletion": ("0x37C4", 72, "src/recovered/title_card_wait.c"),
        "iSetupMpPlayer": ("0xB0FC", 72, "src/recovered/title2_setup_mp_player.c"),
        "Title2PopModeWrapper_4AC4": ("0x4AC4", 32, "src/recovered/title2_pop_wrapper_4ac4.c"),
        "Title2PopModeWrapper_4D10": ("0x4D10", 32, "src/recovered/title2_pop_wrapper_4d10.c"),
        "iOperationPush": ("0x283C", 108, "src/recovered/title_operation_queue.c"),
        "iOperationPop": ("0x28A8", 120, "src/recovered/title_operation_queue.c"),
        "iOperationFlush": ("0x2920", 60, "src/recovered/title_operation_queue.c"),
        "iOperationNext": ("0x295C", 96, "src/recovered/title_operation_queue.c"),
        "iModifyMpController": ("0xAF0C", 72, "src/recovered/title2_modify_mp_controller.c"),
        "iTitleRestart": ("0x29BC", 156, "src/recovered/title_restart.c"),
        "iSetupNamer": ("0x55B4", 72, "src/recovered/title_setup_namer.c"),
        "iCardWriteFile": ("0x38CC", 92, "src/recovered/title_card_write_file.c"),
        "iTitleInit": ("0x233C", 136, "src/recovered/title_init_data.c"),
        "iRemoveWindows": ("0x1F7C", 160, "src/recovered/title_remove_windows.c"),
    }
    rows = manifest["functions"]
    if (manifest["version"] != "SCUS_946.40_MAIN" or len(rows) != len(expected)
            or {row["name"] for row in rows} != set(expected)):
        raise ValueError("Unexpected TITLE2 function manifest")
    for row in rows:
        if (row["target_file"] != "BIN/TITLE2.OVL"
                or (row["target_file_offset"], row["size"], row["source_path"]) != expected[row["name"]]
                or not (ROOT / row["source_path"]).is_file()):
            raise ValueError("Unexpected TITLE2 function source or target")
    return manifest


def verify_original(manifest, analysis_root):
    path = analysis_root / "retail/extracted/BIN/TITLE2.OVL"
    data = path.read_bytes()
    overlays = [(p.name, p.read_bytes()) for p in
                sorted((analysis_root / "retail/extracted/BIN").glob("*.OVL"))]
    for row in manifest["functions"]:
        offset = int(row["target_file_offset"], 0)
        needle = data[offset:offset + row["size"]]
        if (match_shared.sha(data) != row["target_file_sha256"]
                or match_shared.sha(needle) != row["target_sha256"]):
            raise ValueError(f"Retail TITLE2 differs: {row['name']}")
        hits = []
        for name, blob in overlays:
            at = blob.find(needle)
            while at >= 0:
                hits.append((name, at))
                at = blob.find(needle, at + 1)
        expected_hits = [("TITLE2.OVL", 0x4AC4), ("TITLE2.OVL", 0x4D10)] \
            if row["name"].startswith("Title2PopModeWrapper_") else [("TITLE2.OVL", offset)]
        if row["name"] == "iOperationPush":
            expected_hits = [("TITLE.OVL", 0x189C), ("TITLE2.OVL", 0x283C)]
        if row["name"] == "iTitleInit":
            expected_hits = [("TITLE.OVL", 0x1314), ("TITLE2.OVL", 0x233C)]
        if row["name"] == "iRemoveWindows":
            expected_hits = [("TITLE.OVL", 0x1018), ("TITLE2.OVL", 0x1F7C)]
        if hits != expected_hits:
            raise ValueError(f"TITLE2 native body is not unique: {row['name']} {hits}")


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
        linux_run(["python3", "tools/match_title2_peers.py", "--worker"])
    else:
        match_shared.compile_worker(manifest)
    print("SF3 retail TITLE2 C verified against pinned fingerprints.")


if __name__ == "__main__":
    main()
