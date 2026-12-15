"""Rebuild and verify SF3 INIT's adjacent object bounding-box functions."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
import source_units
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round17.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND17"
    assert manifest["compiler"] == "gcc-2.7.2-cdk"
    functions = manifest["functions"]
    assert [f["name"] for f in functions] == [
        "ObjectMakeMinimumBox", "ObjectMakeMaximumBox"]
    assert [f["size"] for f in functions] == [188, 188]
    assert len({source_units.key(f) for f in functions}) == 1
    assert (ROOT / functions[0]["source_path"]).is_file()
    assert [p["build"] for p in manifest["profiles"]] == [
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"]
    assert manifest["profiles"][0]["report_units"] == [
        "INIT.OVL:ObjectMakeMinimumBox", "INIT.OVL:ObjectMakeMaximumBox"]
    assert [p["name"] for p in manifest["shared_peers"]] == [
        "sf1_nov1998", "sf2_dec1999", "sf2_retail"]
    return manifest


def verify_sf3(manifest: dict, analysis_root: Path) -> None:
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        assert profile["file"] == "BIN/INIT.OVL"
        overlay = (extracted / profile["file"]).read_bytes()
        offset = int(profile["first_file_offset"], 0)
        first, second = overlay[offset:offset + 188], overlay[offset + 188:offset + 376]
        assert digest(overlay) == profile["file_sha256"]
        assert len(first) == len(second) == 188
        assert digest(first) == profile["first_body_sha256"]
        assert digest(second) == profile["second_body_sha256"]
        pair = first + second
        hits = set()
        for path in sorted((extracted / "BIN").glob("*.OVL")):
            data = path.read_bytes()
            at = data.find(pair)
            while at >= 0:
                if at % 4 == 0:
                    hits.add((path.name, at))
                at = data.find(pair, at + 1)
        assert hits == {("INIT.OVL", offset)}, (profile["build"], hits)
        exe = (extracted / profile["executable"]).read_bytes()
        assert exe.startswith(b"PS-X EXE") and exe.count(overlay) == 1
        load = int.from_bytes(exe[0x18:0x1C], "little")
        embedded = load + exe.find(overlay) - 2048 + offset
        assert embedded == int(profile["first_embedded_address"], 0)
        print(f"{profile['build']} INIT.OVL+{offset:#x}: both object bounds exact")


def verify_peer(manifest: dict, name: str, bin_dir: Path) -> None:
    peer = next(p for p in manifest["shared_peers"] if p["name"] == name)
    contents = (bin_dir / "INIT.OVL").read_bytes()
    offset = int(peer["first_file_offset"], 0)
    first, second = contents[offset:offset + 188], contents[offset + 188:offset + 376]
    assert digest(contents) == peer["file_sha256"]
    assert len(first) == len(second) == 188
    assert digest(first) == peer["first_body_sha256"]
    assert digest(second) == peer["second_body_sha256"]
    retail = manifest["profiles"][0]
    assert digest(first) == retail["first_body_sha256"]
    assert digest(second) == retail["second_body_sha256"]
    assert contents.count(first + second) == 1
    print(f"{name} INIT.OVL+{offset:#x}: same 376 native bytes")


def build_worker(manifest: dict) -> None:
    for profile in manifest["profiles"]:
        base = int(profile["first_embedded_address"], 0)
        items = []
        for index, function in enumerate(manifest["functions"]):
            field = "first_body_sha256" if index == 0 else "second_body_sha256"
            items.append(dict(name=function["name"], source_path=function["source_path"],
                              address=f"0x{base + index * 188:08X}", size=188,
                              target_sha256=profile[field]))
        match_shared.BUILD = ROOT / "local/build/overlay_retail_round17" / profile["build"]
        match_shared.compile_worker(dict(manifest, functions=items))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path,
                        help="Verify all five supplied SF3 INIT files and executable copies")
    parser.add_argument("--sf1-nov-bin", type=Path)
    parser.add_argument("--sf2-dec-bin", type=Path)
    parser.add_argument("--sf2-retail-bin", type=Path)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = load_manifest()
    if args.analysis_root:
        verify_sf3(manifest, args.analysis_root)
    for name, path in (("sf1_nov1998", args.sf1_nov_bin),
                       ("sf2_dec1999", args.sf2_dec_bin),
                       ("sf2_retail", args.sf2_retail_bin)):
        if path:
            verify_peer(manifest, name, path)
    if args.worker:
        build_worker(manifest)
        return
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_retail_overlays_round17.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail overlay round 17: 376 exact INIT bytes.")


if __name__ == "__main__":
    main()
