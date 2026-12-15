"""Rebuild and verify two adjacent SF3 INIT PathSetupEX wrappers."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
import source_units
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round6.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def destination(body: bytes) -> int:
    instruction = int.from_bytes(body[12:16], "little")
    assert instruction >> 26 == 0x03
    return 0x80000000 | ((instruction & 0x03FFFFFF) << 2)


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND6"
    assert manifest["compiler"] == "gcc-2.7.2-psx"
    functions = manifest["functions"]
    assert [f["name"] for f in functions] == ["PathSetupEX", "PathSetupEX_NoMoveInfo"]
    assert [f["size"] for f in functions] == [36, 36]
    assert len({source_units.key(f) for f in functions}) == 1
    assert (ROOT / functions[0]["source_path"]).is_file()
    assert [p["build"] for p in manifest["profiles"]] == [
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"]
    assert manifest["profiles"][0]["report_units"] == [
        "INIT.OVL:PathSetupEX", "INIT.OVL:PathSetupEX_NoMoveInfo"]
    return manifest


def verify_originals(manifest: dict, analysis_root: Path) -> None:
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        assert profile["file"] == "BIN/INIT.OVL"
        overlay = (extracted / profile["file"]).read_bytes()
        offset = int(profile["first_file_offset"], 0)
        first, second = overlay[offset:offset + 36], overlay[offset + 36:offset + 72]
        assert digest(overlay) == profile["file_sha256"]
        assert len(first) == len(second) == 36
        assert digest(first) == profile["first_body_sha256"]
        assert digest(second) == profile["second_body_sha256"]
        assert destination(first) == destination(second) == int(profile["callee"], 0)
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
        print(f"{profile['build']} INIT.OVL+{offset:#x}: both PathSetupEX wrappers exact")


def build_worker(manifest: dict) -> None:
    for profile in manifest["profiles"]:
        base = int(profile["first_embedded_address"], 0)
        items = []
        for index, function in enumerate(manifest["functions"]):
            field = "first_body_sha256" if index == 0 else "second_body_sha256"
            items.append(dict(name=function["name"], source_path=function["source_path"],
                              address=f"0x{base + index * 36:08X}", size=36,
                              target_sha256=profile[field],
                              linker_symbols={"sf3_i_path_setup_ex_role": profile["callee"]}))
        match_shared.BUILD = ROOT / "local/build/overlay_retail_round6" / profile["build"]
        match_shared.compile_worker(dict(manifest, functions=items))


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
        linux_run(["python3", "tools/match_retail_overlays_round6.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail overlay round 6: 72 exact INIT bytes.")


if __name__ == "__main__":
    main()
