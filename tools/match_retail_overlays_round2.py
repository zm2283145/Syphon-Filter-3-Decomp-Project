"""Build and verify retail INIT/MENU/MENU2 overlay functions from authored C."""

import argparse
import hashlib
import json
import os
from pathlib import Path

import match_shared
from bootstrap_matching import ROOT, bootstrap, linux_run


MANIFEST = ROOT / "config/overlay_retail_round2.json"


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_manifest() -> dict:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    assert manifest["version"] == "SCUS_946.40_OVERLAY_ROUND2"
    rows = manifest["functions"]
    assert [row["name"] for row in rows] == [
        "EFFECTS4ObjInit", "VIRTUALObjInit", "iMenuSetupTextPointers"]
    assert [row["size"] for row in rows] == [20, 20, 96]
    assert all((ROOT / row["source_path"]).is_file() for row in rows)
    units = [p["report_unit"] for row in rows for p in row["placements"]
             if p["build"] == "retail"]
    assert len(units) == len(set(units)) == 4
    assert {p["build"] for row in rows for p in row["placements"]} == {
        "retail", "august", "october", "demo_ntsc", "demo_pal_s"}
    return manifest


def verify_originals(manifest: dict, analysis_root: Path) -> None:
    files = {}
    for row in manifest["functions"]:
        body = None
        for placement in row["placements"]:
            key = (placement["build"], placement["file"])
            if key not in files:
                files[key] = (analysis_root / key[0] / "extracted" / key[1]).read_bytes()
            contents = files[key]
            offset = int(placement["file_offset"], 0)
            assert digest(contents) == placement["file_sha256"], key
            segment = contents[offset:offset + row["size"]]
            assert len(segment) == row["size"]
            assert digest(segment) == row["target_sha256"], (key, row["name"])
            assert contents.count(segment) == 1, (key, row["name"])
            if body is None:
                body = segment
            else:
                assert body == segment
            print(f"{key[0]} {key[1]}+{offset:#x}: {row['name']} exact")
        # Every occurrence among the six files has an explicit placement.
        for build in ("retail", "august", "october", "demo_ntsc", "demo_pal_s"):
            actual = set()
            for path in sorted((analysis_root / build / "extracted/BIN").glob("*.OVL")):
                contents = path.read_bytes()
                at = contents.find(body)
                while at >= 0:
                    if at % 4 == 0:
                        actual.add((path.name, at))
                    at = contents.find(body, at + 1)
            expected = {(Path(p["file"]).name, int(p["file_offset"], 0))
                        for p in row["placements"] if p["build"] == build}
            assert actual == expected, (build, row["name"], actual, expected)


def build_worker(manifest: dict) -> None:
    match_shared.BUILD = ROOT / "local/build/overlay_retail_round2"
    match_shared.compile_worker(manifest)
    menu = next(row for row in manifest["functions"]
                if row["name"] == "iMenuSetupTextPointers")
    menu2 = next(p for p in menu["placements"]
                 if p["build"] == "retail" and p["file"] == "BIN/MENU2.OVL")
    second = dict(manifest, functions=[dict(menu, address=menu2["nominal_link_anchor"])])
    match_shared.BUILD = ROOT / "local/build/overlay_retail_round2_menu2"
    match_shared.compile_worker(second)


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
        linux_run(["python3", "tools/match_retail_overlays_round2.py", "--worker"])
    else:
        build_worker(manifest)
    print("Retail overlay round 2: 232 exact bytes at four file occurrences.")


if __name__ == "__main__":
    main()
