"""Rebuild and verify SF3 INIT.OVL's complete DOORObjInit function."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round14.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def jump_destination(body: bytes, word_index: int, opcode: int) -> int:
    instruction = int.from_bytes(body[word_index * 4:word_index * 4 + 4], "little")
    assert instruction >> 26 == opcode
    return 0x80000000 | ((instruction & 0x03FFFFFF) << 2)


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND14"
    assert manifest["compiler"] == "gcc-2.7.2-psx"
    function = manifest["function"]
    assert function["name"] == "DOORObjInit" and function["size"] == 332
    assert (ROOT / function["source_path"]).is_file()
    assert [p["build"] for p in manifest["profiles"]] == [
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"]
    retail = manifest["profiles"][0]
    assert retail["report_unit"] == "INIT.OVL:DOORObjInit"
    return manifest


def verify_originals(manifest: dict, analysis_root: Path) -> None:
    size = manifest["function"]["size"]
    round9 = json.loads((ROOT / "config/overlay_retail_round9.json").read_text(encoding="utf-8"))
    for profile in manifest["profiles"]:
        extracted = analysis_root / profile["build"] / "extracted"
        overlay = (extracted / profile["file"]).read_bytes()
        offset = int(profile["file_offset"], 0)
        body = overlay[offset:offset + size]
        assert profile["file"] == "BIN/INIT.OVL"
        assert digest(overlay) == profile["file_sha256"]
        assert len(body) == size and digest(body) == profile["body_sha256"]
        for role, word in zip(("sf3_level_create_gobj_role",
                               "sf3_path_setup_ex_role",
                               "sf3_path_set_position_to_point_role",
                               "sf3_is_wide_door_role"),
                              manifest["function"]["jal_word_indices"]):
            assert jump_destination(body, word, 0x03) == int(profile["callees"][role], 0)
        assert jump_destination(body, manifest["function"]["internal_jump_word_index"],
                                0x02) == (int(profile["inferred_link_address"], 0)
                                          + int(manifest["function"]["internal_jump_target_offset"], 0))
        assert jump_destination(body, manifest["function"]["second_internal_jump_word_index"],
                                0x02) == int(profile["second_internal_jump_target"], 0)
        assert int(profile["second_internal_jump_target"], 0) == (
            int(profile["inferred_link_address"], 0)
            + int(manifest["function"]["second_internal_jump_target_offset"], 0))
        anim_profile = next(p for p in round9["profiles"] if p["build"] == profile["build"])
        anim = anim_profile["placements"][0]
        assert int(profile["inferred_link_address"], 0) - offset == (
            int(anim["inferred_link_address"], 0) - int(anim["file_offset"], 0))
        hits = set()
        for path in sorted((extracted / "BIN").glob("*.OVL")):
            data = path.read_bytes()
            at = data.find(body)
            while at >= 0:
                if at % 4 == 0:
                    hits.add((path.name, at))
                at = data.find(body, at + 1)
        assert hits == {("INIT.OVL", offset)}, (profile["build"], hits)
        exe = (extracted / profile["executable"]).read_bytes()
        assert exe.startswith(b"PS-X EXE") and exe.count(overlay) == 1
        load = int.from_bytes(exe[0x18:0x1C], "little")
        embedded = load + exe.find(overlay) - 2048 + offset
        assert embedded == int(profile["embedded_address"], 0)
        print(f"{profile['build']} INIT.OVL+{offset:#x}: DOORObjInit exact")


def build_worker(manifest: dict) -> None:
    function = manifest["function"]
    for profile in manifest["profiles"]:
        item = dict(name=function["name"], source_path=function["source_path"],
                    address=profile["inferred_link_address"], size=function["size"],
                    target_sha256=profile["body_sha256"],
                    linker_symbols=profile["callees"])
        match_shared.BUILD = ROOT / "local/build/overlay_retail_round14" / profile["build"]
        match_shared.compile_worker(dict(manifest, functions=[item]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path,
                        help="Verify supplied retail, prototype, and demo INIT files")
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
        linux_run(["python3", "tools/match_retail_overlays_round14.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail overlay round 14: 332 exact INIT bytes.")


if __name__ == "__main__":
    main()
