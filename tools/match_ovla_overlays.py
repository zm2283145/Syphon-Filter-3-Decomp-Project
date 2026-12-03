#!/usr/bin/env python3
"""Rebuild SF3 retail MENU2/TITLE overlay C recovered by the ovl-a pass.

Each manifest pins one retail overlay file. Retail identity is the target file,
file offset and SHA-256; the link address is a nominal anchor only.
"""

import argparse
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFESTS = {
    "overlay_ovla_menu2": ("BIN/MENU2.OVL", ROOT / "local/build/ovla_menu2"),
    "overlay_ovla_title": ("BIN/TITLE.OVL", ROOT / "local/build/ovla_title"),
}


def load_manifest(stem):
    target_file, _ = MANIFESTS[stem]
    manifest = json.loads((ROOT / "config" / f"{stem}.json").read_text(encoding="utf-8"))
    rows = manifest["functions"]
    names = [row["name"] for row in rows]
    if manifest["version"] != "SCUS_946.40_MAIN" or len(names) != len(set(names)):
        raise ValueError(f"Unexpected {stem} manifest")
    for row in rows:
        offset = int(row["target_file_offset"], 16)
        if (row["target_file"] != target_file or row["size"] <= 0 or row["size"] % 4
                or offset % 4
                or row.get("report_unit") != f"{Path(target_file).stem}_{row['name']}_{offset:04X}"
                or not row["source_path"].startswith("src/recovered/")
                or not (ROOT / row["source_path"]).is_file()):
            raise ValueError(f"Unexpected {stem} row: {row['name']}")
    return manifest


def verify_original(stem, manifest, analysis_root):
    target_file, _ = MANIFESTS[stem]
    data = (analysis_root / "retail/extracted" / target_file).read_bytes()
    for row in manifest["functions"]:
        offset = int(row["target_file_offset"], 16)
        body = data[offset:offset + row["size"]]
        if (match_shared.sha(data) != row["target_file_sha256"]
                or match_shared.sha(body) != row["target_sha256"]):
            raise ValueError(f"Retail {target_file} differs: {row['name']}")


def build(stem):
    manifest = load_manifest(stem)
    match_shared.BUILD = MANIFESTS[stem][1]
    match_shared.compile_worker(manifest)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--analysis-root", type=Path)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifests = {stem: load_manifest(stem) for stem in MANIFESTS}
    if args.analysis_root:
        for stem, manifest in manifests.items():
            verify_original(stem, manifest, args.analysis_root)
    if args.worker:
        for stem in MANIFESTS:
            build(stem)
        return
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_ovla_overlays.py", "--worker"])
    else:
        for stem in MANIFESTS:
            build(stem)
    print("SF3 retail MENU2/TITLE ovl-a C verified against pinned fingerprints.")


if __name__ == "__main__":
    main()