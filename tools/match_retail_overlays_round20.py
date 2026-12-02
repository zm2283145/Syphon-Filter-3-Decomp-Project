"""Rebuild and verify SF3 retail camera, beam, and NPC INIT functions."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round20.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def word(data: bytes, at: int) -> int:
    return int.from_bytes(data[at:at+4], "little")


def symbol_address(body: bytes, site: list) -> str:
    kind, *offsets = site
    if kind == "jal":
        instruction = word(body, offsets[0])
        assert instruction >> 26 == 3
        address = 0x80000000 | ((instruction & 0x03FFFFFF) << 2)
    else:
        assert kind == "addr" and len(offsets) == 2
        upper, lower = word(body, offsets[0]), word(body, offsets[1])
        assert upper >> 26 == 15 and lower >> 26 in (9, 35, 41, 43)
        signed_low = (lower & 0xFFFF)
        if signed_low >= 0x8000:
            signed_low -= 0x10000
        address = ((upper & 0xFFFF) << 16) + signed_low
    assert 0x80010000 <= address < 0x80200000
    return f"0x{address:08X}"


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND20"
    assert [(f["name"], f["size"]) for f in manifest["functions"]] == [
        ("SYSCameraInit", 116), ("BEAMObjInit", 144), ("NPCDispatchInit", 148)]
    assert [p["build"] for p in manifest["profiles"]] == [
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"]
    for function in manifest["functions"]:
        assert (ROOT / function["source_path"]).is_file()
    return manifest


def verify_inputs(manifest: dict, analysis_root: Path) -> None:
    by_name = {f["name"]: f for f in manifest["functions"]}
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        assert profile["file"] == "BIN/INIT.OVL"
        overlay = (extracted / profile["file"]).read_bytes()
        exe = (extracted / profile["executable"]).read_bytes()
        assert digest(overlay) == profile["file_sha256"]
        assert exe.startswith(b"PS-X EXE") and exe.count(overlay) == 1
        embedded_base = (int.from_bytes(exe[0x18:0x1C], "little")
                         + exe.find(overlay) - 2048)
        expected_names = (["SYSCameraInit", "BEAMObjInit"] if profile["build"]
                          in ("august", "demo_ntsc") else list(by_name))
        assert [p["name"] for p in profile["placements"]] == expected_names
        for placement in profile["placements"]:
            function = by_name[placement["name"]]
            offset, size = int(placement["file_offset"], 0), function["size"]
            body = overlay[offset:offset+size]
            assert len(body) == size and digest(body) == placement["body_sha256"]
            assert embedded_base + offset == int(placement["embedded_address"], 0)
            symbols = {name: symbol_address(body, site)
                       for name, site in function["symbol_sites"].items()}
            assert symbols == placement["linker_symbols"]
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


def verify_sf2_peer(manifest: dict, sf2_bin: Path, sf3_bin: Path) -> None:
    sf2 = (sf2_bin / "INIT.OVL").read_bytes()
    sf3 = (sf3_bin / "INIT.OVL").read_bytes()
    assert digest(sf2) == manifest["sf2_retail_init_sha256"]
    retail = manifest["profiles"][0]
    assert digest(sf3) == retail["file_sha256"]
    allowed = {"SYSCameraInit": [0x08, 0x18, 0x20, 0x28, 0x2C, 0x38, 0x40, 0x4C, 0x54, 0x60],
               "BEAMObjInit": [0x18, 0x64],
               "NPCDispatchInit": [0x28, 0x2C, 0x34, 0x44, 0x58, 0x6C]}
    for function, placement in zip(manifest["functions"], retail["placements"]):
        name, size = function["name"], function["size"]
        sf2_at = int(function["sf2_retail_file_offset"], 0)
        sf3_at = int(placement["file_offset"], 0)
        first, second = sf2[sf2_at:sf2_at+size], sf3[sf3_at:sf3_at+size]
        assert len(first) == len(second) == size
        assert digest(first) == function["sf2_retail_body_sha256"]
        assert digest(second) == placement["body_sha256"]
        differing = [i for i in range(0, size, 4) if first[i:i+4] != second[i:i+4]]
        assert differing == allowed[name], (name, differing)
        for at in differing:
            a, b = word(first, at), word(second, at)
            assert (a >> 16 == b >> 16 or
                    (a >> 26 == b >> 26 == 3)), (name, at)
        print(f"SF2 retail vs SF3 retail: {name} differs only in {len(differing)} address words")


def build_worker(manifest: dict) -> None:
    by_name = {f["name"]: f for f in manifest["functions"]}
    for profile in manifest["profiles"]:
        for placement in profile["placements"]:
            function = by_name[placement["name"]]
            item = dict(name=function["name"], source_path=function["source_path"],
                        address=placement["embedded_address"], size=function["size"],
                        target_sha256=placement["body_sha256"],
                        linker_symbols=placement["linker_symbols"])
            match_shared.BUILD = (ROOT / "local/build/overlay_retail_round20"
                                  / profile["build"] / function["name"])
            match_shared.compile_worker(dict(manifest, functions=[item]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path)
    parser.add_argument("--sf2-retail-bin", type=Path)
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
        linux_run(["python3", "tools/match_retail_overlays_round20.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail INIT round 20: 408 exact C bytes.")


if __name__ == "__main__":
    main()
