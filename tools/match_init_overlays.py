"""Build two INIT.OVL functions against pinned code and optional disc inputs."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_init_functions.json"
BUILD = ROOT / "local/build/overlay_init"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_INIT_OVL"
    assert manifest["file"] == "BIN/INIT.OVL"
    functions = manifest["functions"]
    assert [row["name"] for row in functions] == ["iLevelDatGetShort", "iLevelDatGetLong"]
    assert [row["size"] for row in functions] == [60, 60]
    assert int(functions[1]["address"], 0) == int(functions[0]["address"], 0) + 60
    assert int(functions[1]["target_file_offset"], 0) == int(functions[0]["target_file_offset"], 0) + 60
    assert all((ROOT / row["source_path"]).is_file() for row in functions)
    assert len(manifest["profiles"]) == 5
    return manifest


def verify_originals(manifest: dict, analysis_root: Path) -> None:
    functions = manifest["functions"]
    expected_names = {"retail", "august", "october", "demo_ntsc", "demo_pal_s"}
    assert {p["build"] for p in manifest["profiles"]} == expected_names
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        contents = (extracted / manifest["file"]).read_bytes()
        assert digest(contents) == profile["file_sha256"], profile["build"]
        exe = (extracted / profile["executable"]).read_bytes()
        assert exe.startswith(b"PS-X EXE")
        assert exe.count(contents) == 1, profile["build"]
        embedded_offset = exe.find(contents)
        load = int.from_bytes(exe[0x18:0x1C], "little")
        for row, kind in zip(functions, ("short", "long")):
            offset = int(profile[f"{kind}_file_offset"], 0)
            anchor = int(profile[f"{kind}_embedded_exe_address"], 0)
            body = contents[offset:offset + row["size"]]
            assert len(body) == row["size"]
            assert digest(body) == row["target_sha256"], (profile["build"], row["name"])
            assert contents.count(body) == 1, (profile["build"], row["name"])
            assert anchor == load + embedded_offset - 2048 + offset
            print(f"{profile['build']}: {row['name']} exact at +{offset:#x}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path,
                        help="Verify all five supplied SF3 extracted INIT overlays")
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
        linux_run(["python3", "tools/match_init_overlays.py", "--worker"])
    else:
        match_shared.compile_worker(manifest)
    print("INIT overlay C verified against pinned 120-byte fingerprint.")


if __name__ == "__main__":
    main()
