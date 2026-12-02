"""Rebuild and verify two SF3 INIT overlay path routines."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round19.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def j_target(word: int) -> int:
    return 0x80000000 | ((word & 0x03FFFFFF) << 2)


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND19"
    assert [(f["name"], f["size"]) for f in manifest["functions"]] == [
        ("iObjHasPath", 72), ("iPathSetupEX", 212)]
    assert [p["build"] for p in manifest["profiles"]] == [
        "retail", "october", "demo_pal_s"]
    assert [v["build"] for v in manifest["unmatched_variants"]] == [
        "august", "demo_ntsc"]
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
        exe_load = int.from_bytes(exe[0x18:0x1C], "little")
        embedded_base = exe_load + exe.find(overlay) - 2048
        wrapper_offset = int(profile["wrapper_file_offset"], 0)
        wrapper_call = int.from_bytes(overlay[wrapper_offset+0xC:wrapper_offset+0x10], "little")
        assert wrapper_call >> 26 == 3
        path_link = j_target(wrapper_call)
        assert path_link == int(profile["wrapper_callee"], 0)
        assert [p["name"] for p in profile["placements"]] == [
            f["name"] for f in manifest["functions"]]
        for function, placement in zip(manifest["functions"], profile["placements"]):
            offset, size = int(placement["file_offset"], 0), function["size"]
            body = overlay[offset:offset+size]
            assert len(body) == size and digest(body) == placement["body_sha256"]
            assert embedded_base + offset == int(placement["embedded_address"], 0)
            assert path_link + offset - (wrapper_offset - 212) == int(
                placement["inferred_link_address"], 0)
            if function["name"] == "iPathSetupEX":
                assert offset + size == wrapper_offset
                assert path_link == int(placement["inferred_link_address"], 0)
            calls = []
            for field in function["jal_offsets"]:
                at = int(field, 0)
                word = int.from_bytes(body[at:at+4], "little")
                assert word >> 26 == 3
                calls.append(f"0x{j_target(word):08X}")
            assert calls == placement["callees"]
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
    retail = manifest["profiles"][0]
    retail_data = (analysis_root / "retail/extracted/BIN/INIT.OVL").read_bytes()
    for variant in manifest["unmatched_variants"]:
        overlay = (analysis_root / variant["build"] / "extracted/BIN/INIT.OVL").read_bytes()
        assert digest(overlay) == variant["file_sha256"]
        for function, placement in zip(manifest["functions"], retail["placements"]):
            size = function["size"]
            offset = int(placement["file_offset"], 0)
            reference = bytearray(retail_data[offset:offset+size])
            for field in function["jal_offsets"]:
                at = int(field, 0)
                reference[at:at+4] = b"\0" * 4
            seed = bytes(reference[:8])
            at = overlay.find(seed)
            while at >= 0:
                if at % 4 == 0 and at + size <= len(overlay):
                    candidate = bytearray(overlay[at:at+size])
                    for field in function["jal_offsets"]:
                        j = int(field, 0)
                        candidate[j:j+4] = b"\0" * 4
                    assert candidate != reference, (variant["build"], function["name"], at)
                at = overlay.find(seed, at + 1)
            print(f"{variant['build']} INIT.OVL: no strict JAL-masked {function['name']} body")


def verify_sf2_peer(manifest: dict, sf2_bin: Path, sf3_bin: Path) -> None:
    sf2 = (sf2_bin / "INIT.OVL").read_bytes()
    sf3 = (sf3_bin / "INIT.OVL").read_bytes()
    assert digest(sf2) == manifest["sf2_retail_init_sha256"]
    retail = manifest["profiles"][0]
    assert digest(sf3) == retail["file_sha256"]
    for function, placement in zip(manifest["functions"], retail["placements"]):
        size = function["size"]
        sf2_offset = int(function["sf2_retail_file_offset"], 0)
        sf3_offset = int(placement["file_offset"], 0)
        sf2_body = sf2[sf2_offset:sf2_offset+size]
        sf3_body = sf3[sf3_offset:sf3_offset+size]
        assert len(sf2_body) == len(sf3_body) == size
        assert digest(sf2_body) == function["sf2_retail_body_sha256"]
        assert digest(sf3_body) == placement["body_sha256"]
        differing = [i for i in range(0, size, 4)
                     if sf2_body[i:i+4] != sf3_body[i:i+4]]
        expected = [int(x, 0) for x in function["jal_offsets"]]
        assert differing == expected, (function["name"], differing)
        for at in differing:
            assert (int.from_bytes(sf2_body[at:at+4], "little") >> 26 ==
                    int.from_bytes(sf3_body[at:at+4], "little") >> 26 == 3)
        print(f"SF2 retail vs SF3 retail: {function['name']} differs only at JAL words {differing}")


def build_worker(manifest: dict) -> None:
    for profile in manifest["profiles"]:
        for function, placement in zip(manifest["functions"], profile["placements"]):
            name = function["name"]
            symbols = {"Sf3InitGetPathRole": placement["callees"][0]}
            if name == "iPathSetupEX":
                symbols["Sf3InitPathInitializeRole"] = placement["callees"][1]
            item = dict(name=name, source_path=function["source_path"],
                        address=placement["inferred_link_address"],
                        size=function["size"], target_sha256=placement["body_sha256"],
                        linker_symbols=symbols)
            match_shared.BUILD = ROOT / "local/build/overlay_retail_round19" / profile["build"] / name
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
        linux_run(["python3", "tools/match_retail_overlays_round19.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail INIT round 19: 284 exact C bytes.")


if __name__ == "__main__":
    main()
