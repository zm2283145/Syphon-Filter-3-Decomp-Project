"""Record a complete private PAL link and replay its inventory after report verification."""
import argparse
import json
import subprocess
import sys

import report_regional as report
import pal_overlay_data
from bytematch import source_digest
from module_view import module_report
from native_views import native, project


def ledger(version):
    scopes, _ = report.report_scopes(version)
    rows = {}
    addresses = {}

    def add(name, file, kind, row, placement):
        if name in rows:
            raise ValueError(f"Duplicate placement: {name}")
        entry = dict(file=file, kind=kind, size=row["size"], sha256=row["target_sha256"])
        if file.startswith("BNR/"):
            entry["offset"] = hex(int(str(placement["file_offset"]), 0))
        elif not name.startswith("level_script/"):
            if file.startswith("LEVEL/"):
                # INIT loads missions at the regional TITLE base, not the isolated US base.
                address = int(version["startup_bss"]["end"], 16) + 0xA000 + int(placement["file_offset"], 16)
            elif file == "BIN/MOVIE.OVL" and "link_address" not in placement:
                address = int(version["startup_bss"]["end"], 16) + int(placement["file_offset"], 16)
            else:
                address = int(str(placement.get("link_address", placement.get("address"))), 0)
            entry["address"] = hex(address)
            if kind == "code":
                addresses[name] = address
        rows[name] = entry

    for row in report.ledger_for(version)["functions"] + report.regional_sdk.rows(version):
        add("core/" + row["name"], "MAIN", "code", row, row)
    for row in report.overlay_rows_in_scope(version) + report.regional_bnr_rows(version, scopes):
        name = report.unit_name(row["file"], row["name"])
        add(name, row["file"], "code", row, row)
    placements = {u["name"]: r for r, u in pal_overlay_data.layout(version, scopes)}
    for row in report.regional_data.definitions(version, scopes):
        placement = placements.get(row["name"], row)
        add(row["name"], placement.get("file", "MAIN"), "data", row, placement)
    return rows, addresses


def check_joint(proof, version, expected):
    if proof["version"] != version or set(proof["units"]) != set(expected):
        raise ValueError(f"{version}: joint inventory differs from eligible scope")
    totals = dict(code=0, functions=0, data=0)
    for name, row in proof["units"].items():
        if row != expected[name]:
            raise ValueError(f"{version}: wrong linked placement: {name}")
        totals[row["kind"]] += row["size"]
        totals["functions"] += row["kind"] == "code"
    if totals != proof["totals"]:
        raise ValueError(f"{version}: inconsistent joint totals")
    return proof["units"]


def linked_retail(retail, inventory):
    units = []
    for unit in retail["units"]:
        if unit["name"] not in inventory:
            units.append(unit)
            continue
        row = inventory[unit["name"]]
        kind, size = row["kind"], row["size"]
        m = dict(unit["measures"])
        if (int(m.get("total_" + kind, 0)) != size or int(m.get("matched_" + kind, 0)) != size
                or int(m.get("total_code", 0)) + int(m.get("total_data", 0)) != size):
            raise ValueError(f"Unmatched joint unit: {unit['name']}")
        m["complete_" + kind] = str(size)
        m["complete_" + kind + "_percent"] = 100.0
        m["complete_units"] = 1
        units.append(dict(unit, measures=m, metadata=dict(unit["metadata"], complete=True)))
    return project(retail, units)


def stage(version, analysis_root=None, disc_root=None):
    key = version["version"]
    folder = report.PROGRESS / key
    raw = (folder / "report.json").read_bytes().replace(b"\r\n", b"\n")
    retail = json.loads(raw)
    rows, addresses = ledger(version)
    eligible = native(retail, version["build"])
    if len(rows) != len(retail["units"]) or set(rows) != {u["name"] for u in retail["units"]}:
        raise ValueError(f"{key}: incomplete retail ledger")
    inventory = {u["name"]: rows[u["name"]] for u in eligible["units"]}
    linker = report.REGIONAL / "tools/pal_link.py"
    if analysis_root:
        subprocess.run([sys.executable, str(linker), "--version", key, "--analysis-root", analysis_root,
                        "--disc-root", disc_root], check=True)
        proof = json.loads((report.BUILD / key / "joint.json").read_bytes())
        inventory = check_joint(proof, key, inventory)
    # CI has the matching inputs, not the private SDK or discs. Bind the exact
    # audited set to the verified source, linker and release, not a percentage.
    evidence = dict(version=key, report_sha256=report.sha(raw), regional_digest=report.digest(key),
                    source_digest=source_digest(),
                    linker_sha256=report.sha(linker.read_bytes().replace(b"\r\n", b"\n")),
                    inventory_sha256=report.sha(json.dumps(inventory, sort_keys=True).encode()))
    pin = folder / "joint-proof.json"
    if not analysis_root and json.loads(pin.read_bytes()) != evidence:
        raise ValueError(f"{key}: missing or stale joint proof")
    full = linked_retail(retail, inventory)
    detail = native(full, version["build"])
    modules = module_report(detail, addresses=addresses)
    if analysis_root:
        pin.write_bytes((json.dumps(evidence, indent=2) + "\n").encode())
    output = report.ROOT / "local/build/bytematch" / key
    for view, result in (("retail", full), ("native", detail), ("modules", modules)):
        path = output / view
        path.mkdir(parents=True, exist_ok=True)
        (path / "report.json").write_bytes((json.dumps(result, indent=2, ensure_ascii=False) + "\n").encode())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", required=True)
    parser.add_argument("--analysis-root", help="Rebuild and record private joint proof with --disc-root")
    parser.add_argument("--disc-root")
    args = parser.parse_args()
    if bool(args.analysis_root) != bool(args.disc_root):
        parser.error("Private verification requires both --analysis-root and --disc-root")
    release, = report.select([args.version])
    stage(release, args.analysis_root, args.disc_root)
