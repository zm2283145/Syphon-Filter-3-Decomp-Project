"""Verify source-only retail overlay scope metadata against supplied disc files.

The file offsets are deliberate: embedded executable addresses do not prove
where an overlay executes after the loader copies it into RAM.
"""

import argparse
import hashlib
import json
import struct
from pathlib import Path

import overlay_alignment
from overlay_progress import expected_overlay_units


ROOT = Path(__file__).resolve().parents[1]


def read_json(name: str) -> dict:
    return json.loads((ROOT / "config" / name).read_text(encoding="utf-8"))


def digest(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def number(value: str) -> int:
    return int(value, 0)


def verify_empty_callback(contents: bytes, scope: dict, function: dict) -> None:
    """Prove a repeated return is an independent table entry, not an epilogue.

    Biases describe absolute pointers stored in these original files; they do
    not assert where a loader later executes the overlay. Ordinary repeated
    bodies still require the existing exhaustive placement check. This proves
    entry identity only. The C signature and dispatcher return-use contract
    require separate native source review; metadata strings cannot prove ABI.
    """
    biases = {"BIN/TITLE.OVL": 0x80150950, "BIN/TITLE2.OVL": 0x80150950,
              "BIN/MENU.OVL": 0x80146950, "BIN/MENU2.OVL": 0x80146950}
    evidence = function.get("native_entry_evidence", {})
    start = number(function["target_file_offset"])
    low, high = number(scope["code_start"]), number(scope["code_end"])
    bias = biases.get(scope["file"])
    if (bias is None or function["target_file"] != scope["file"]
            or function["size"] != 8 or start % 4 or not low + 8 <= start <= high - 8
            or contents[start - 8:start + 8] != struct.pack("<4I", 0x03E00008, 0, 0x03E00008, 0)):
        raise ValueError("Empty callback lacks complete independent return boundaries")
    for key, expected in (("preceding_jr_ra", start - 8), ("preceding_delay_slot", start - 4),
                          ("own_jr_ra", start), ("own_delay_slot", start + 4)):
        if number(evidence.get(key, "-1")) != expected:
            raise ValueError("Empty callback boundary certificate differs")
    pointers = [number(value) for value in evidence.get("table_pointer_file_offsets", [])]
    if not pointers or len(set(pointers)) != len(pointers):
        raise ValueError("Empty callback lacks distinct table references")
    for offset in pointers:
        if (offset % 4 or not high <= offset <= len(contents) - 4
                or struct.unpack_from("<I", contents, offset)[0] != bias + start):
            raise ValueError("Empty callback table pointer differs")
    calls = []
    for offset in range(low, high, 4):
        word = struct.unpack_from("<I", contents, offset)[0]
        opcode = word >> 26
        if opcode in (2, 3):
            target = (((bias + offset + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)) - bias
            if start <= target < start + 8:
                if opcode != 3 or target != start:
                    raise ValueError("Empty callback shares a jump target or has an interior call")
                calls.append(offset)
        elif (opcode in (1, 4, 5, 6, 7, 20, 21, 22, 23)
              or opcode in (16, 17, 18, 19) and (word >> 21) & 31 == 8):
            displacement = (word & 0xFFFF) - (0x10000 if word & 0x8000 else 0)
            target = offset + 4 + displacement * 4
            if start <= target < start + 8:
                raise ValueError("Empty callback shares a branch target")
    if (evidence.get("code_scan_no_branches_or_jumps_into_body") is not True
            or sorted(number(value) for value in evidence.get("direct_calls", [])) != calls):
        raise ValueError("Empty callback control-flow certificate differs")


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
        padding = overlay_alignment.verify(row, contents)
        print(f"{name}: code {end-start-padding:,} bytes; alignment {padding} bytes; file-backed non-code "
              f"{start + number(suffix['end']) - end:,} bytes")

    assert not data_by_file, sorted(data_by_file)
    expected_overlay_units()  # Check both owners of every excluded gap, including SDK exports.
    for credit in code["credited_exact_c"]:
        function = None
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
        if function is not None and function.get("native_entry_evidence"):
            verify_empty_callback(contents, row, function)
        else:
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
