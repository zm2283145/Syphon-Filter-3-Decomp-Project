#!/usr/bin/env python3
"""Build independently fingerprinted SF3 overlay C using the pinned toolchain."""

import argparse
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_functions.json"
BUILD = ROOT / "local/build/overlays"


def load_manifest():
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    expected = {
        "DecDCTBufSize": ("0x1424", 12, "src/recovered/movie_overlay.c"),
        "MovieSetStreamBufferNumSectors": ("0xD00", 16, "src/recovered/movie_stream_buffer.c"),
        "MovieResync": ("0xF58", 32, "src/recovered/movie_resync.c"),
        "DecDCTout": ("0x14AC", 32, "src/recovered/movie_dct_output.c"),
        "DecDCToutCallback": ("0x14CC", 36, "src/recovered/movie_dct_output.c"),
        "MovieClose": ("0x1390", 92, "src/recovered/movie_close.c"),
        "DecDCTin": ("0x1430", 124, "src/recovered/movie_dct_input.c"),
        "MovieRewind": ("0xF78", 152, "src/recovered/movie_rewind.c"),
        "funcEvSpIOE": ("0x31C0", 20, "src/recovered/movie_event_callbacks.c"),
        "funcEvSpError": ("0x31D4", 20, "src/recovered/movie_event_callbacks.c"),
        "funcEvSpTimeout": ("0x31E8", 20, "src/recovered/movie_event_callbacks.c"),
        "funcEvSpNewcard": ("0x31FC", 20, "src/recovered/movie_event_callbacks.c"),
        "funcEvSpIOEx": ("0x3210", 20, "src/recovered/movie_event_callbacks.c"),
        "funcEvSpErrorx": ("0x3224", 20, "src/recovered/movie_event_callbacks.c"),
        "funcEvSpTimeoutx": ("0x3238", 20, "src/recovered/movie_event_callbacks.c"),
        "funcEvSpNewcardx": ("0x324C", 20, "src/recovered/movie_event_callbacks.c"),
        "UserFuncComplete": ("0x31A8", 16, "src/recovered/movie_user_complete.c"),
        "MemCardInit": ("0x18C0", 48, "src/recovered/movie_memcard_init.c"),
        "MemCardEventStatusPrimary": ("0x37A8", 60, "src/recovered/movie_event_status.c"),
        "MemCardEventStatusSecondary": ("0x37E4", 60, "src/recovered/movie_event_status.c"),
        "MovieSetDoubleDecodeBuffers": ("0xCDC", 36, "src/recovered/movie_double_decode_buffers.c"),
        "MoviePause": ("0x131C", 116, "src/recovered/movie_pause.c"),
        "MemCardStop": ("0x1960", 64, "src/recovered/movie_memcard_stop.c"),
    }
    if (manifest["version"] != "SCUS_946.40_MAIN"
            or len(manifest["functions"]) != len(expected)
            or {row["name"] for row in manifest["functions"]} != set(expected)):
        raise ValueError("Unexpected overlay function names")
    names = set()
    for row in manifest["functions"]:
        if (row["name"] in names or row["scope"] != f"{Path(row['target_file']).stem.lower()}_overlay"
                or (row["target_file_offset"], row["size"], row["source_path"]) != expected[row["name"]]
                or not row["address_role"].startswith(("nominal_link_anchor_only",
                                                      "runtime_mapping_inferred_from",
                                                      "inferred_runtime_address_from_internal_J26"))
                or row["size"] <= 0 or row["size"] & 3
                or not (ROOT / row["source_path"]).is_file()):
            raise ValueError(f"Invalid overlay function: {row['name']}")
        names.add(row["name"])
    data = manifest["retail_movie_data"]
    start, end = int(data["start"], 0), int(data["end"], 0)
    if (start != 0x4580 or end != 0x55C0 or data["bss_zero_suffix_size"] != 0x430
            or data["file_size"] != 23024):
        raise ValueError("Retail MOVIE identity or data partition differs")
    return manifest


def verify_originals(manifest, analysis_root):
    files = {}
    for row in manifest["functions"]:
        path = analysis_root / "retail" / "extracted" / row["target_file"]
        data = files.setdefault(row["target_file"], path.read_bytes())
        offset = int(row["target_file_offset"], 0)
        if (match_shared.sha(data) != row["target_file_sha256"]
                or match_shared.sha(data[offset:offset + row["size"]]) != row["target_sha256"]):
            raise ValueError(f"Original retail overlay differs: {path}")
        needle = data[offset:offset + row["size"]]
        hits = []
        for overlay in sorted((analysis_root / "retail/extracted/BIN").glob("*.OVL")):
            blob = overlay.read_bytes()
            at = blob.find(needle)
            while at >= 0:
                hits.append((overlay.name, at))
                at = blob.find(needle, at + 1)
        if hits != [(path.name, offset)]:
            raise ValueError(f"Retail overlay body is not unique: {row['name']}: {hits}")
    path = analysis_root / "retail" / "extracted" / "BIN/MOVIE.OVL"
    data = files.get("BIN/MOVIE.OVL", path.read_bytes())
    section = manifest["retail_movie_data"]
    start, end = int(section["start"], 0), int(section["end"], 0)
    if (len(data) != section["file_size"] or match_shared.sha(data) != section["file_sha256"]
            or match_shared.sha(data[start:end]) != section["sha256"]
            or data[end:] != bytes(section["bss_zero_suffix_size"])):
        raise ValueError(f"Original retail MOVIE overlay differs: {path}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true", help="verify the pinned source build")
    parser.add_argument("--analysis-root", type=Path, help="also verify physical retail MOVIE.OVL")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = load_manifest()
    if args.analysis_root:
        verify_originals(manifest, args.analysis_root)
    match_shared.BUILD = BUILD
    if args.worker:
        match_shared.compile_worker(manifest)
        return
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_overlays.py", "--worker"])
    else:
        match_shared.compile_worker(manifest)
    print("SF3 overlay C verified against pinned fingerprints.")


if __name__ == "__main__":
    main()
