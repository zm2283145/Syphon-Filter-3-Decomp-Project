"""Rebuild and verify SF3 INIT lens flare and sprite interface code."""

import argparse
import hashlib
import json
import os
import re
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round22.json"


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
        signed_low = lower & 0xFFFF
        if signed_low >= 0x8000:
            signed_low -= 0x10000
        address = ((upper & 0xFFFF) << 16) + signed_low
    assert 0x80010000 <= address < 0x80200000
    return f"0x{address:08X}"


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND22"
    assert [(f["name"], f["size"]) for f in manifest["functions"]] == [
        ("EGSLensFlareInitSystem", 116), ("SpriteSetupInterface", 168)]
    assert [p["build"] for p in manifest["profiles"]] == [
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"]
    for function in manifest["functions"]:
        assert (ROOT / function["source_path"]).is_file()
    return manifest


def verify_inputs(manifest: dict, analysis_root: Path) -> None:
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        assert profile["file"] == "BIN/INIT.OVL"
        overlay = (extracted / profile["file"]).read_bytes()
        exe = (extracted / profile["executable"]).read_bytes()
        assert digest(overlay) == profile["file_sha256"]
        assert exe.startswith(b"PS-X EXE") and exe.count(overlay) == 1
        embedded_base = (int.from_bytes(exe[0x18:0x1C], "little")
                         + exe.find(overlay) - 2048)
        assert [p["name"] for p in profile["placements"]] == [
            f["name"] for f in manifest["functions"]]
        for function, placement in zip(manifest["functions"], profile["placements"]):
            offset, size = int(placement["file_offset"], 0), function["size"]
            body = overlay[offset:offset+size]
            assert len(body) == size and digest(body) == placement["body_sha256"]
            assert embedded_base + offset == int(placement["embedded_address"], 0)
            symbols = {name: symbol_address(body, site)
                       for name, site in function["symbol_sites"].items()}
            assert symbols == placement["linker_symbols"]
            if function["name"] == "SpriteSetupInterface":
                assert word(body, 0x78) == 0x2A020053
                if profile["build"] == "retail":
                    base = int(symbols["SpriteInitTextureRam"], 0) - 0xD7EC
                    assert base == 0x8015E978
                    assert int(symbols["SpriteCreateMap"], 0) - 0xD84C == base
                    assert int(symbols["InterfaceHealthMeterTexture"], 0) - 0xD74C == base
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


def verify_sf2_peer(manifest: dict, sf2_bin: Path, sf2_map: Path,
                    sf3_bin: Path) -> None:
    sf2 = (sf2_bin / "INIT.OVL").read_bytes()
    sf3 = (sf3_bin / "INIT.OVL").read_bytes()
    assert digest(sf2) == manifest["sf2_retail_init_sha256"]
    retail = manifest["profiles"][0]
    assert digest(sf3) == retail["file_sha256"]
    map_text = sf2_map.read_text(errors="replace")
    symbols = {}
    for match in re.finditer(r"^\s*([0-9A-F]{8})\s+([^\s]+)\s*$", map_text, re.M):
        address = int(match[1], 16)
        if 0x8015AEE8 <= address < 0x8016A738:
            symbols.setdefault(address, set()).add(match[2])
    mapped_addresses = sorted(symbols)
    for function, placement in zip(manifest["functions"], retail["placements"]):
        name, size = function["name"], function["size"]
        map_address = int(function["sf2_dec_map_address"], 0)
        assert name in symbols[map_address]
        assert next(a for a in mapped_addresses if a > map_address) - map_address == size
        sf2_offset = int(function["sf2_retail_file_offset"], 0)
        sf3_offset = int(placement["file_offset"], 0)
        first, second = sf2[sf2_offset:sf2_offset+size], sf3[sf3_offset:sf3_offset+size]
        assert len(first) == len(second) == size
        assert digest(first) == function["sf2_retail_body_sha256"]
        assert digest(second) == placement["body_sha256"]
        for at in range(0, size, 4):
            a, b = word(first, at), word(second, at)
            assert a == b or a >> 16 == b >> 16 or (a >> 26 == b >> 26 and a >> 26 in (2, 3)), (name, at)
        if name == "SpriteSetupInterface":
            assert word(first, 0x78) == 0x2A020043
            assert word(second, 0x78) == 0x2A020053
        print(f"SF2 retail/MAP vs SF3 retail: {name} {size} aligned instruction bytes")


def build_worker(manifest: dict) -> None:
    for profile in manifest["profiles"]:
        for function, placement in zip(manifest["functions"], profile["placements"]):
            item = dict(name=function["name"], source_path=function["source_path"],
                        address=placement["embedded_address"], size=function["size"],
                        target_sha256=placement["body_sha256"],
                        linker_symbols=placement["linker_symbols"])
            match_shared.BUILD = (ROOT / "local/build/overlay_retail_round22"
                                  / profile["build"] / function["name"])
            match_shared.compile_worker(dict(manifest, functions=[item]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path)
    parser.add_argument("--sf2-retail-bin", type=Path)
    parser.add_argument("--sf2-dec-map", type=Path)
    parser.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args()
    manifest = load_manifest()
    if args.analysis_root:
        verify_inputs(manifest, args.analysis_root)
    if args.sf2_retail_bin or args.sf2_dec_map:
        assert args.analysis_root and args.sf2_retail_bin and args.sf2_dec_map
        verify_sf2_peer(manifest, args.sf2_retail_bin, args.sf2_dec_map,
                        args.analysis_root / "retail/extracted/BIN")
    if args.worker:
        build_worker(manifest)
        return
    bootstrap()
    if os.name == "nt":
        linux_run(["python3", "tools/match_retail_overlays_round22.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail INIT round 22: 284 exact C bytes.")


if __name__ == "__main__":
    main()
