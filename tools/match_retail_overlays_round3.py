"""Build and verify the SF3 TITLE/TITLE2 iLeaveLevel overlay function."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round3.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND3"
    assert manifest["compiler"] == "gcc-2.7.2-psx"
    function = manifest["function"]
    assert function["name"] == "iLeaveLevel" and function["size"] == 36
    assert (ROOT / function["source_path"]).is_file()
    assert {p["build"] for p in manifest["profiles"]} == {
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"}
    for profile in manifest["profiles"]:
        assert [p["file"] for p in profile["placements"]] == [
            "BIN/TITLE.OVL", "BIN/TITLE2.OVL"]
        assert len({p["body_sha256"] for p in profile["placements"]}) == 1
    retail = next(p for p in manifest["profiles"] if p["build"] == "retail")
    assert {p["report_unit"] for p in retail["placements"]} == {
        "TITLE.OVL:iLeaveLevel", "TITLE2.OVL:iLeaveLevel"}
    return manifest


def verify_originals(manifest: dict, analysis_root: Path) -> None:
    size = manifest["function"]["size"]
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        body = None
        expected = set()
        for placement in profile["placements"]:
            contents = (extracted / placement["file"]).read_bytes()
            offset = int(placement["file_offset"], 0)
            segment = contents[offset:offset + size]
            assert digest(contents) == placement["file_sha256"]
            assert len(segment) == size and digest(segment) == placement["body_sha256"]
            assert contents.count(segment) == 1
            target = ((int.from_bytes(segment[12:16], "little") & 0x03FFFFFF) << 2) | 0x80000000
            assert target == int(profile["interface_force_off"], 0)
            if body is None:
                body = segment
            else:
                assert body == segment
            expected.add((Path(placement["file"]).name, offset))
            print(f"{profile['build']} {placement['file']}+{offset:#x}: iLeaveLevel exact")
        hits = set()
        for path in sorted((extracted / "BIN").glob("*.OVL")):
            contents = path.read_bytes()
            offset = contents.find(body)
            while offset >= 0:
                if offset % 4 == 0:
                    hits.add((path.name, offset))
                offset = contents.find(body, offset + 1)
        assert hits == expected, (profile["build"], hits, expected)
        exe = (extracted / profile["executable"]).read_bytes()
        title = (extracted / "BIN/TITLE.OVL").read_bytes()
        assert exe.startswith(b"PS-X EXE") and exe.count(title) == 1
        load = int.from_bytes(exe[0x18:0x1C], "little")
        embedded = load + exe.find(title) - 2048 + int(profile["placements"][0]["file_offset"], 0)
        assert embedded == int(profile["embedded_title_address"], 0)


def build_worker(manifest: dict) -> None:
    function = manifest["function"]
    for profile in manifest["profiles"]:
        item = dict(name=function["name"], source_path=function["source_path"],
                    address=profile["embedded_title_address"], size=function["size"],
                    target_sha256=profile["placements"][0]["body_sha256"],
                    linker_symbols={"InterfaceForceOff": profile["interface_force_off"]})
        m = dict(manifest, functions=[item])
        match_shared.BUILD = ROOT / "local/build/overlay_retail_round3" / profile["build"]
        match_shared.compile_worker(m)
    retail = next(p for p in manifest["profiles"] if p["build"] == "retail")
    item = dict(name=function["name"], source_path=function["source_path"],
                address="0x80160134", size=function["size"],
                target_sha256=retail["placements"][1]["body_sha256"],
                linker_symbols={"InterfaceForceOff": retail["interface_force_off"]})
    match_shared.BUILD = ROOT / "local/build/overlay_retail_round3/retail_title2_anchor"
    match_shared.compile_worker(dict(manifest, functions=[item]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("--analysis-root", type=Path,
                        help="Verify all five supplied SF3 extracted overlay sets")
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
        linux_run(["python3", "tools/match_retail_overlays_round3.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail overlay round 3: 72 exact bytes at two file occurrences.")


if __name__ == "__main__":
    main()
