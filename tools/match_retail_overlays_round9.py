"""Rebuild and verify SF3 INIT animation and sprite texture functions."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round9.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def destination(body: bytes, index: int, opcode: int = 0x03) -> int:
    instruction = int.from_bytes(body[index * 4:index * 4 + 4], "little")
    assert instruction >> 26 == opcode
    return 0x80000000 | ((instruction & 0x03FFFFFF) << 2)


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND9"
    assert manifest["compiler"] == "gcc-2.7.2-psx"
    functions = manifest["functions"]
    assert [f["name"] for f in functions] == [
        "EGSAnimCreateMasterAnim", "SpriteInitTextureRam"]
    assert [f["size"] for f in functions] == [120, 96]
    assert [f["jal_word_indices"] for f in functions] == [[12, 19], [4, 12]]
    for function in functions:
        assert (ROOT / function["source_path"]).is_file()
    assert [p["build"] for p in manifest["profiles"]] == [
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"]
    for profile in manifest["profiles"]:
        assert [p["name"] for p in profile["placements"]] == [
            f["name"] for f in functions]
    return manifest


def verify_originals(manifest: dict, analysis_root: Path) -> None:
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        assert profile["file"] == "BIN/INIT.OVL"
        overlay = (extracted / profile["file"]).read_bytes()
        assert digest(overlay) == profile["file_sha256"]
        exe = (extracted / profile["executable"]).read_bytes()
        assert exe.startswith(b"PS-X EXE") and exe.count(overlay) == 1
        load = int.from_bytes(exe[0x18:0x1C], "little")
        for function, placement in zip(manifest["functions"], profile["placements"]):
            offset = int(placement["file_offset"], 0)
            size = function["size"]
            body = overlay[offset:offset + size]
            assert len(body) == size and digest(body) == placement["body_sha256"]
            embedded = load + exe.find(overlay) - 2048 + offset
            assert embedded == int(placement["embedded_address"], 0)
            for role, word in zip(function["callee_roles"], function["jal_word_indices"]):
                assert destination(body, word) == int(placement["callees"][role], 0)
            if "internal_jump_word_index" in function:
                assert destination(body, function["internal_jump_word_index"], 0x02) == (
                    int(placement["inferred_link_address"], 0)
                    + int(function["internal_jump_target_offset"], 0))
            hits = set()
            for path in sorted((extracted / "BIN").glob("*.OVL")):
                data = path.read_bytes()
                at = data.find(body)
                while at >= 0:
                    if at % 4 == 0:
                        hits.add((path.name, at))
                    at = data.find(body, at + 1)
            assert hits == {("INIT.OVL", offset)}, (profile["build"], function["name"], hits)
            print(f"{profile['build']} INIT.OVL+{offset:#x}: {function['name']} exact")


def build_worker(manifest: dict) -> None:
    for profile in manifest["profiles"]:
        for function, placement in zip(manifest["functions"], profile["placements"]):
            item = dict(name=function["name"], source_path=function["source_path"],
                        address=placement.get("inferred_link_address",
                                              placement["embedded_address"]),
                        size=function["size"],
                        target_sha256=placement["body_sha256"],
                        linker_symbols=placement["callees"])
            match_shared.BUILD = (ROOT / "local/build/overlay_retail_round9"
                                  / profile["build"] / function["name"])
            match_shared.compile_worker(dict(manifest, functions=[item]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path,
                        help="Verify all five supplied SF3 INIT files and executable copies")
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
        linux_run(["python3", "tools/match_retail_overlays_round9.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail overlay round 9: 216 exact INIT bytes.")


if __name__ == "__main__":
    main()
