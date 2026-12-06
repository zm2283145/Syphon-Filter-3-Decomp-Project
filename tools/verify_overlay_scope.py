"""Verify source-only retail overlay scope metadata against supplied disc files.

The file offsets are deliberate: embedded executable addresses do not prove
where an overlay executes after the loader copies it into RAM.
"""

import argparse
import hashlib
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def read_json(name: str) -> dict:
    return json.loads((ROOT / "config" / name).read_text(encoding="utf-8"))


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def number(value: str) -> int:
    return int(value, 0)


def verify(extracted: Path) -> None:
    code = read_json("overlay_code_scope.json")
    data = read_json("overlay_data_scope.json")
    manifests = {"shared_functions.json": read_json("shared_functions.json")}
    for name in ("overlay_functions.json", "overlay_init_functions.json",
                 "overlay_retail_round2.json", "overlay_menu_pending.json",
                 "overlay_retail_round3.json", "overlay_retail_round4.json",
                 "overlay_retail_round5.json", "overlay_title_peers.json",
                 "overlay_title2_peers.json", "overlay_retail_round6.json",
                 "overlay_menu2_peers.json", "overlay_retail_round7.json",
                 "overlay_retail_round8.json", "overlay_retail_round9.json",
                 "overlay_retail_round10.json", "overlay_retail_round11.json",
                 "overlay_retail_round12.json", "overlay_retail_round13.json",
                 "overlay_retail_round14.json", "overlay_retail_round15.json",
                 "overlay_retail_round16.json", "overlay_retail_round17.json",
                 "overlay_retail_round18.json", "overlay_retail_round19.json",
                 "overlay_retail_round20.json", "overlay_retail_round21.json",
                 "overlay_retail_round22.json", "overlay_ovla_menu2.json",
                 "overlay_ovla_title.json", "overlay_ovlb.json"):
        if (ROOT / "config" / name).is_file():
            manifests[name] = read_json(name)
    data_by_file = {row["file"]: row for row in data["overlays"]}
    assert len(data_by_file) == len(data["overlays"])
    assert len(code["overlays"]) == len(data["overlays"])

    for row in code["overlays"]:
        name = row["file"]
        source = extracted / name
        contents = source.read_bytes()
        assert len(contents) == row["size"], name
        assert digest(contents) == row["sha256"], name
        start = number(row["code_start"])
        end = number(row["code_end"])
        assert 0 <= start < end <= len(contents), name
        assert start % 4 == end % 4 == 0, name
        assert digest(contents[start:end]) == row["code_sha256"], name
        data_row = data_by_file.pop(name)
        assert data_row["sha256"] == row["sha256"], name
        assert data_row["size"] == len(contents), name
        assert len(data_row["ranges"]) == 2, name
        prefix, suffix = data_row["ranges"]
        assert number(prefix["start"]) == 0, name
        assert number(prefix["end"]) == start, name
        assert number(suffix["start"]) == end, name
        for part in (prefix, suffix):
            left = number(part["start"])
            right = number(part["end"])
            assert 0 <= left < right <= len(contents), name
            assert digest(contents[left:right]) == part["sha256"], name
            assert any(contents[left:right]), name
        last_nonzero = max(i for i, value in enumerate(contents) if value)
        assert number(suffix["end"]) >= (last_nonzero + 4) & ~3, name
        assert not any(contents[number(suffix["end"]):]), name
        print(f"{name}: code {end-start:,} bytes; file-backed non-code "
              f"{start + number(suffix['end']) - end:,} bytes")

    assert not data_by_file, sorted(data_by_file)
    for credit in code["credited_exact_c"]:
        row = next(row for row in code["overlays"] if row["file"] == credit["file"])
        contents = (extracted / credit["file"]).read_bytes()
        start = number(credit["file_offset"])
        size = credit["size"]
        assert number(row["code_start"]) <= start
        assert start + size <= number(row["code_end"])
        assert digest(contents[start:start + size]) == credit["target_sha256"]
        source_manifest = credit["source_manifest"]
        if source_manifest in manifests:
            source = manifests[source_manifest]
            if source_manifest in ("overlay_retail_round4.json",
                                   "overlay_retail_round5.json",
                                   "overlay_retail_round10.json",
                                   "overlay_retail_round11.json",
                                   "overlay_retail_round12.json",
                                   "overlay_retail_round13.json",
                                   "overlay_retail_round14.json",
                                   "overlay_retail_round15.json",
                                   "overlay_retail_round16.json"):
                function = source["function"]
                assert function["name"] == credit["name"] and function["size"] == size
                retail = next(p for p in source["profiles"] if p["build"] == "retail")
                assert retail["file"] == credit["file"]
                assert number(retail["file_offset"]) == start
                assert retail["file_sha256"] == row["sha256"]
                assert retail["body_sha256"] == credit["target_sha256"]
                assert retail["report_unit"] == credit["report_unit"]
            elif source_manifest in ("overlay_retail_round18.json",
                                     "overlay_retail_round19.json",
                                     "overlay_retail_round20.json",
                                     "overlay_retail_round21.json",
                                     "overlay_retail_round22.json"):
                function = next(f for f in source["functions"]
                                if f["name"] == credit["name"])
                assert function["size"] == size
                retail = next(p for p in source["profiles"] if p["build"] == "retail")
                assert retail["file"] == credit["file"]
                assert retail["file_sha256"] == row["sha256"]
                placement = next(p for p in retail["placements"]
                                 if p["name"] == credit["name"])
                assert number(placement["file_offset"]) == start
                assert placement["body_sha256"] == credit["target_sha256"]
                assert placement["report_unit"] == credit["report_unit"]
            elif source_manifest in ("overlay_retail_round7.json",
                                           "overlay_retail_round8.json",
                                           "overlay_retail_round9.json"):
                function = next(f for f in source["functions"]
                                if f["name"] == credit["name"])
                assert function["size"] == size
                retail = next(p for p in source["profiles"] if p["build"] == "retail")
                assert retail["file"] == credit["file"]
                assert retail["file_sha256"] == row["sha256"]
                placement = next(p for p in retail["placements"]
                                 if p["name"] == credit["name"])
                assert number(placement["file_offset"]) == start
                assert placement["body_sha256"] == credit["target_sha256"]
                assert placement["report_unit"] == credit["report_unit"]
            elif source_manifest in ("overlay_retail_round6.json",
                                           "overlay_retail_round17.json"):
                functions = source["functions"]
                index = next(i for i, f in enumerate(functions)
                             if f["name"] == credit["name"])
                assert functions[index]["size"] == size
                retail = next(p for p in source["profiles"] if p["build"] == "retail")
                assert retail["file"] == credit["file"]
                assert number(retail["first_file_offset"]) + index * size == start
                assert retail["file_sha256"] == row["sha256"]
                field = "first_body_sha256" if index == 0 else "second_body_sha256"
                assert retail[field] == credit["target_sha256"]
                assert retail["report_units"][index] == credit["report_unit"]
            elif source_manifest == "overlay_retail_round3.json":
                function = source["function"]
                assert function["name"] == credit["name"] and function["size"] == size
                retail = next(p for p in source["profiles"] if p["build"] == "retail")
                placements = [p for p in retail["placements"]
                              if p["file"] == credit["file"]
                              and number(p["file_offset"]) == start]
                assert len(placements) == 1
                assert placements[0]["body_sha256"] == credit["target_sha256"]
                assert placements[0]["file_sha256"] == row["sha256"]
                assert placements[0]["report_unit"] == credit["report_unit"]
            else:
                function = next(f for f in source["functions"]
                                if f["name"] == credit["name"]
                                and f.get("target_file", credit["file"]) == credit["file"])
                assert function["target_sha256"] == credit["target_sha256"]
                assert function["size"] == size
            if source_manifest == "overlay_retail_round2.json":
                placements = [p for p in function["placements"]
                              if p["build"] == "retail" and p["file"] == credit["file"]
                              and number(p["file_offset"]) == start]
                assert len(placements) == 1
                assert placements[0]["file_sha256"] == row["sha256"]
                assert placements[0]["report_unit"] == credit["report_unit"]
            elif source_manifest in ("overlay_functions.json", "overlay_init_functions.json",
                                     "overlay_menu_pending.json", "overlay_title_peers.json",
                                     "overlay_title2_peers.json", "overlay_menu2_peers.json",
                                     "overlay_ovla_menu2.json", "overlay_ovla_title.json",
                                     "overlay_ovlb.json"):
                assert function.get("target_file", manifests[source_manifest].get("file")) == credit["file"]
                assert number(function["target_file_offset"]) == start
                assert function.get("target_file_sha256", row["sha256"]) == row["sha256"]
        else:
            print(f"{source_manifest}: source manifest absent in this worktree")
        body = contents[start:start + size]
        actual = []
        position = contents.find(body)
        while position >= 0:
            actual.append(position)
            position = contents.find(body, position + 1)
        expected = sorted(number(item["file_offset"])
                          for item in code["credited_exact_c"]
                          if item["file"] == credit["file"]
                          and item["size"] == size
                          and item["target_sha256"] == credit["target_sha256"])
        assert actual == expected, (credit["file"], credit["name"], actual, expected)
        print(f"{credit['name']}: {size} exact bytes at {credit['file']}+{start:#x}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--extracted", type=Path,
                        default=Path(r"D:\Claude\SF3\analysis\retail\extracted"))
    args = parser.parse_args()
    verify(args.extracted)
    # Compiler alignment padding past a retail lease must be declared on the row
    # ("unowned_alignment_pad", user rule 2026-12-06).
    import verify_alignment_pad
    if verify_alignment_pad.run(args.extracted):
        raise SystemExit("undeclared or stale unowned_alignment_pad rows")


if __name__ == "__main__":
    main()
