"""Build and verify SF3 TITLE.OVL's 40-byte iTitleMovieDone wrapper."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round4.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND4"
    assert manifest["compiler"] == "gcc-2.7.2-cdk"
    row = manifest["function"]
    assert row["name"] == "iTitleMovieDone" and row["size"] == 40
    assert (ROOT / row["source_path"]).is_file()
    assert [p["build"] for p in manifest["profiles"]] == ["retail", "august", "october"]
    retail = manifest["profiles"][0]
    assert retail["report_unit"] == "TITLE.OVL:iTitleMovieDone"
    return manifest


def verify_originals(manifest: dict, analysis_root: Path) -> None:
    size = manifest["function"]["size"]
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        contents = (extracted / profile["file"]).read_bytes()
        offset = int(profile["file_offset"], 0)
        body = contents[offset:offset + size]
        assert digest(contents) == profile["file_sha256"]
        assert len(body) == size and digest(body) == profile["body_sha256"]
        assert contents.count(body) == 1
        for field, word in (("first_callee", 2), ("second_callee", 4)):
            target = ((int.from_bytes(body[word * 4:word * 4 + 4], "little") & 0x03FFFFFF) << 2) | 0x80000000
            assert target == int(profile[field], 0), (profile["build"], field)
        hits = set()
        for path in sorted((extracted / "BIN").glob("*.OVL")):
            data = path.read_bytes()
            at = data.find(body)
            while at >= 0:
                if at % 4 == 0:
                    hits.add((path.name, at))
                at = data.find(body, at + 1)
        assert hits == {("TITLE.OVL", offset)}, (profile["build"], hits)
        exe = (extracted / profile["executable"]).read_bytes()
        assert exe.startswith(b"PS-X EXE") and exe.count(contents) == 1
        load = int.from_bytes(exe[0x18:0x1C], "little")
        embedded = load + exe.find(contents) - 2048 + offset
        assert embedded == int(profile["embedded_address"], 0)
        print(f"{profile['build']} {profile['file']}+{offset:#x}: iTitleMovieDone exact")


def build_worker(manifest: dict) -> None:
    function = manifest["function"]
    for profile in manifest["profiles"]:
        item = dict(name=function["name"], source_path=function["source_path"],
                    address=profile["embedded_address"], size=function["size"],
                    target_sha256=profile["body_sha256"],
                    linker_symbols={
                        "sf3_title_screen_done_role": profile["first_callee"],
                        "sf3_title_push_mode_role": profile["second_callee"]})
        match_shared.BUILD = ROOT / "local/build/overlay_retail_round4" / profile["build"]
        match_shared.compile_worker(dict(manifest, functions=[item]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--analysis-root", type=Path,
                        help="Verify supplied retail, August, and October TITLE files")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = load_manifest()
    if args.analysis_root:
        verify_originals(manifest, args.analysis_root)
    if args.worker:
        build_worker(manifest)
        return
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_retail_overlays_round4.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail overlay round 4: 40 exact TITLE bytes.")


if __name__ == "__main__":
    main()
