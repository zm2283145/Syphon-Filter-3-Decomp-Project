"""Rebuild and verify three complete SF3 INIT overlay functions."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round18.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def j_target(word: int) -> int:
    return 0x80000000 | ((word & 0x03FFFFFF) << 2)


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND18"
    assert [(f["name"], f["size"]) for f in manifest["functions"]] == [
        ("InitFunction_0B68C", 88),
        ("CollisionDetectorAddToList", 92),
        ("InitFunction_0AFCC", 80),
    ]
    assert [p["build"] for p in manifest["profiles"]] == [
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"]
    for f in manifest["functions"]:
        assert (ROOT / f["source_path"]).is_file()
    return manifest


def verify_inputs(manifest: dict, analysis_root: Path) -> None:
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        assert profile["file"] == "BIN/INIT.OVL"
        overlay = (extracted / profile["file"]).read_bytes()
        exe = (extracted / profile["executable"]).read_bytes()
        assert digest(overlay) == profile["file_sha256"]
        assert exe.startswith(b"PS-X EXE") and exe.count(overlay) == 1
        exe_load = int.from_bytes(exe[0x18:0x1C], "little")
        embedded_base = exe_load + exe.find(overlay) - 2048
        assert [p["name"] for p in profile["placements"]] == [
            f["name"] for f in manifest["functions"]]
        for function, placement in zip(manifest["functions"], profile["placements"]):
            offset = int(placement["file_offset"], 0)
            size = function["size"]
            body = overlay[offset:offset + size]
            assert len(body) == size and digest(body) == placement["body_sha256"]
            assert embedded_base + offset == int(placement["embedded_address"], 0)
            if function["name"] == "CollisionDetectorAddToList":
                word = int.from_bytes(body[0x44:0x48], "little")
                assert word >> 26 == 2
                assert j_target(word) - 0x50 == int(placement["inferred_link_address"], 0)
            elif function["name"] == "InitFunction_0AFCC":
                jump = int.from_bytes(body[0x30:0x34], "little")
                call = int.from_bytes(body[0x10:0x14], "little")
                assert jump >> 26 == 2 and call >> 26 == 3
                assert j_target(jump) - 0x3C == int(placement["inferred_link_address"], 0)
                assert j_target(call) == int(placement["select_object_role"], 0)
            hits = []
            for path in sorted((extracted / "BIN").glob("*.OVL")):
                contents = path.read_bytes()
                at = contents.find(body)
                while at >= 0:
                    if at % 4 == 0:
                        hits.append((path.name, at))
                    at = contents.find(body, at + 1)
            assert hits == [("INIT.OVL", offset)], (profile["build"], function["name"], hits)
            print(f"{profile['build']} INIT.OVL+{offset:#x}: {function['name']} {size} bytes")


def verify_sf2_peer(manifest: dict, sf2_bin: Path, sf3_retail_bin: Path) -> None:
    sf2 = (sf2_bin / "INIT.OVL").read_bytes()
    sf3 = (sf3_retail_bin / "INIT.OVL").read_bytes()
    retail = manifest["profiles"][0]
    assert digest(sf2) == manifest["sf2_retail_init_sha256"]
    assert digest(sf3) == retail["file_sha256"]
    for function, placement in zip(manifest["functions"], retail["placements"]):
        size = function["size"]
        sf2_offset = int(function["sf2_retail_file_offset"], 0)
        sf3_offset = int(placement["file_offset"], 0)
        sf2_body = sf2[sf2_offset:sf2_offset + size]
        sf3_body = sf3[sf3_offset:sf3_offset + size]
        assert len(sf2_body) == len(sf3_body) == size
        assert digest(sf2_body) == function["sf2_retail_body_sha256"]
        assert digest(sf3_body) == placement["body_sha256"]
        differing = [i for i in range(0, size, 4)
                     if sf2_body[i:i+4] != sf3_body[i:i+4]]
        expected = {"InitFunction_0B68C": [],
                    "CollisionDetectorAddToList": [0x44],
                    "InitFunction_0AFCC": [0x10, 0x30]}[function["name"]]
        assert differing == expected, (function["name"], differing)
        for at in differing:
            left = int.from_bytes(sf2_body[at:at+4], "little")
            right = int.from_bytes(sf3_body[at:at+4], "little")
            assert left >> 26 == right >> 26 and left >> 26 in (2, 3)
        print(f"SF2 retail vs SF3 retail: {function['name']} differs only at J26 words {differing}")


def build_worker(manifest: dict) -> None:
    for profile in manifest["profiles"]:
        for function, placement in zip(manifest["functions"], profile["placements"]):
            name = function["name"]
            address = (placement["inferred_link_address"] if
                       "inferred_link_address" in placement else placement["embedded_address"])
            item = dict(name=name, source_path=function["source_path"],
                        address=address, size=function["size"],
                        target_sha256=placement["body_sha256"],
                        compiler=function["compiler"])
            if name == "InitFunction_0AFCC":
                item["linker_symbols"] = {
                    "Sf3InitSelectObjectRole": placement["select_object_role"]}
            match_shared.BUILD = ROOT / "local/build/overlay_retail_round18" / profile["build"] / name
            match_shared.compile_worker(dict(manifest, functions=[item]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path,
                        help="Verify native bytes in all five supplied SF3 builds")
    parser.add_argument("--sf2-retail-bin", type=Path,
                        help="Compare pinned SF2 retail INIT to SF3 retail INIT")
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = load_manifest()
    if args.analysis_root:
        verify_inputs(manifest, args.analysis_root)
    if args.sf2_retail_bin:
        assert args.analysis_root, "--sf2-retail-bin requires --analysis-root"
        verify_sf2_peer(manifest, args.sf2_retail_bin,
                        args.analysis_root / "retail/extracted/BIN")
    if args.worker:
        build_worker(manifest)
        return
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_retail_overlays_round18.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail INIT round 18: 260 exact C bytes in each supplied SF3 build.")


if __name__ == "__main__":
    main()
