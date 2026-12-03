#!/usr/bin/env python3
"""Rebuild SF3 retail overlay C ported by agent ovl-b (INIT, MENU, MOVIE, TITLE2).

Each row names its retail overlay file, file offset and SHA-256. The address is
the inferred runtime link address (overlay base plus file offset). Rows are
built per overlay file so a duplicated routine can keep one name per file.
"""

import argparse
import json
import os
from collections import defaultdict
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_ovlb.json"
BUILD = ROOT / "local/build/overlay_ovlb"
BASES = {"BIN/INIT.OVL": 0x8015E978, "BIN/MENU.OVL": 0x80146950,
         "BIN/MOVIE.OVL": 0x80146950, "BIN/TITLE2.OVL": 0x80150950}


def build_root(target_file):
    return BUILD / Path(target_file).stem.upper()


def load_manifest(path=MANIFEST):
    manifest = json.loads(path.read_text(encoding="utf-8"))
    if manifest["version"] != "SCUS_946.40_MAIN":
        raise ValueError("Unexpected ovl-b overlay manifest")
    seen = set()
    for row in manifest["functions"]:
        key = (row["target_file"], row["name"])
        if key in seen or row["target_file"] not in BASES:
            raise ValueError(f"Duplicate or foreign overlay row: {key}")
        seen.add(key)
        if int(row["address"], 16) != BASES[row["target_file"]] + int(row["target_file_offset"], 16):
            raise ValueError(f"Link address differs from overlay base: {row['name']}")
        if not (ROOT / row["source_path"]).is_file():
            raise ValueError(f"Missing source: {row['source_path']}")
    return manifest


def verify_original(manifest, analysis_root):
    folder = analysis_root / "retail/extracted"
    for row in manifest["functions"]:
        data = (folder / row["target_file"]).read_bytes()
        offset = int(row["target_file_offset"], 16)
        body = data[offset:offset + row["size"]]
        if (match_shared.sha(data) != row["target_file_sha256"]
                or match_shared.sha(body) != row["target_sha256"]):
            raise ValueError(f"Retail overlay differs: {row['name']}")
    print(f"Retail fingerprints checked for {len(manifest['functions'])} functions.")


def build_worker(manifest, only=None):
    groups = defaultdict(list)
    for row in manifest["functions"]:
        if only is None or row["name"] in only:
            groups[row["target_file"]].append(row)
    for target_file, rows in groups.items():
        match_shared.BUILD = build_root(target_file)
        match_shared.compile_worker(dict(manifest, functions=rows))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--analysis-root", type=Path)
    parser.add_argument("--only", nargs="*", help=argparse.SUPPRESS)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    parser.add_argument("--manifest", type=Path, default=MANIFEST, help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = load_manifest(ROOT / args.manifest)
    if args.manifest != MANIFEST:
        global BUILD
        BUILD = ROOT / "local/build/overlay_ovlb_wip"
    if args.analysis_root:
        verify_original(manifest, args.analysis_root)
    only = set(args.only) if args.only else None
    if args.worker:
        build_worker(manifest, only)
        return
    bootstrap()
    extra = ["--only", *sorted(only)] if only else []
    if args.manifest != MANIFEST:
        extra += ["--manifest", args.manifest.as_posix()]
    if os.name == "nt":
        linux_run(["python3", "tools/match_overlays_ovlb.py", "--worker", *extra])
    else:
        build_worker(manifest, only)
    print("SF3 retail ovl-b overlay C verified against pinned fingerprints.")


if __name__ == "__main__":
    main()
