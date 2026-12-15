"""Partition verified retail overlay files for the ByteMatch code/data report.

Offsets are file offsets. They do not assert a runtime overlay load address.
"""

import hashlib
import json
from pathlib import Path

import data_progress
import inherited_scen
import overlay_alignment
from match_overlay_sdk import all_function_rows, load_manifest as overlay_sdk_manifest


ROOT = Path(__file__).resolve().parents[1]
CODE_SCOPE = ROOT / "config/overlay_code_scope.json"
DATA_SCOPE = ROOT / "config/overlay_data_scope.json"
DATA_OBJECTS = ROOT / "config/overlay_data_objects.json"
LEVEL_SCOPE = ROOT / "config/level_overlay_scope.json"
LEVEL_FUNCTIONS = ROOT / "config/level_overlay_functions.json"
BNR_SCOPE = ROOT / "config/bnr_module_scope.json"


def level_modules():
    scope = json.loads(LEVEL_SCOPE.read_text(encoding="utf-8"))
    modules = scope["modules"]
    if len(modules) != 5 or {row["name"] for row in modules} != {
            "GENERIC.OVL", "AFRICA1.OVL", "AFRICA2.OVL", "JUNGLE3.OVL", "ARENA1.OVL"}:
        raise ValueError("Unexpected retail level overlay scope")
    return modules


def bnr_modules():
    """Unique DLF.RFF object-behaviour modules (OBJ_*.BNR); code-only scope, no data credit."""
    if not BNR_SCOPE.exists():
        return []
    scope = json.loads(BNR_SCOPE.read_text(encoding="utf-8"))
    if scope.get("schema_version") != 1:
        raise ValueError("Unsupported BNR module scope")
    modules = scope["modules"]
    if len({row["id"] for row in modules}) != len(modules):
        raise ValueError("Duplicate BNR module")
    for row in modules:
        start, end = int(row["code"]["start"], 16), int(row["code"]["end"], 16)
        if (row["file"] != f"BNR/{row['id']}.BNR" or row["name"] != f"{row['id']}.BNR"
                or row["category_id"] != f"overlay_{row['id'].lower()}"
                or not row["id"].startswith("OBJ_")
                or start != 0 or end <= start or end > row["file_size"] or end & 3):
            raise ValueError(f"Invalid BNR module scope: {row.get('name')}")
    return modules


def bnr_overlay_units():
    """Partition BNR code at recovered function boundaries using only file offsets."""
    units = []
    for module in bnr_modules():
        start, end = int(module["code"]["start"], 16), int(module["code"]["end"], 16)
        common = dict(file=module["file"], kind="code", category="overlay_code")
        inherited = inherited_scen.rows(module)
        functions = inherited or module.get("functions", [])
        if inherited:
            common["inherited"] = True
        cursor = start

        def gap(stop):
            if cursor < stop:
                unit = dict(common, name=f"overlay/{module['id']}/unrecovered_{cursor:05X}_{stop:05X}",
                            offset=cursor, size=stop - cursor, recovered=False,
                            symbols=[(f"Unknown_{module['id']}_{cursor:05X}", 0, stop - cursor)])
                if cursor == start and stop == end:
                    unit["target_sha256"] = module["code"]["sha256"]
                units.append(unit)

        names = set()
        for row in functions:
            offset, size, name = row["file_offset"], row["size"], row["name"]
            if (type(offset) is not int or type(size) is not int or offset < cursor
                    or size <= 0 or (offset | size) & 3 or offset + size > end
                    or not name.isidentifier() or name in names):
                raise ValueError(f"Invalid BNR function extent or name: {module['name']}:{name}")
            source = ROOT / row["source_path"]
            if (not row["source_path"].startswith("src/bnr/") or ".." in source.parts
                    or source.suffix != ".c" or not source.is_file()
                    or not source.resolve().is_relative_to((ROOT / "src/bnr").resolve())):
                raise ValueError(f"Invalid BNR C source: {name}")
            for key in ("target_sha256", "incoming_sha256"):
                digest = row[key]
                if len(digest) != 64 or any(c not in "0123456789abcdef" for c in digest):
                    raise ValueError(f"Invalid BNR {key}: {name}")
            gap(offset)
            units.append(dict(common, name=f"overlay/{module['id']}/{name}",
                              offset=offset, size=size, recovered=True,
                              manifest="bnr_module_scope", function=name, source_path=row["source_path"],
                              target_sha256=row["target_sha256"], symbols=[(name, 0, size)]))
            cursor = offset + size
            names.add(name)
        gap(end)
    return units


def level_functions():
    manifest = json.loads(LEVEL_FUNCTIONS.read_text(encoding="utf-8"))
    modules = {row["name"]: row for row in level_modules()}
    if manifest["schema_version"] != 1 or manifest["version"] != "SCUS_946.40_LEVEL_OVERLAYS":
        raise ValueError("Unexpected level C manifest")
    evidence = manifest["runtime_evidence"]
    scope = json.loads(LEVEL_SCOPE.read_text(encoding="utf-8"))
    config = json.loads((ROOT / "config/bytematch.json").read_text(encoding="utf-8"))
    init = next(row for row in scopes()[0]["overlays"] if row["name"] == "INIT")
    if (evidence["retail_image_sha256"] != scope["image_sha256"]
            or evidence["retail_executable_sha256"] != config["target_executable_sha256"]
            or evidence["init_file_sha256"] != init["sha256"]):
        raise ValueError("Level runtime proof fingerprints differ from retail inputs")
    base = int(manifest["runtime_load_address"], 16)
    if base != 0x80150950:
        raise ValueError("Invalid level runtime base")
    main_data = data_progress.main_data_scope()
    bss_start = main_data["sections"][-1]["end"]
    bss = next(row for row in main_data["excluded"] if row["start"] == bss_start)
    init_code_start = int(init["code_start"], 16)
    identities = set()
    intervals = {name: [] for name in modules}
    for row in manifest["functions"]:
        module = modules.get(row["module"])
        if module is None or row["sector_sha256"] != module["sector_sha256"]:
            raise ValueError("Level C module fingerprint differs")
        offset, size = row["file_offset"], row["size"]
        if (type(offset) is not int or type(size) is not int or size <= 0
                or (offset | size) & 3 or offset < module["code_start"]
                or offset + size > module["code_end"]
                or base + module["sector_count"] * 2048 > 0x80200000):
            raise ValueError("Level C exceeds its code scope")
        identity = (row["module"], row["name"])
        if identity in identities:
            raise ValueError("Duplicate level C module/function")
        identities.add(identity)
        intervals[row["module"]].append((offset, offset + size))
        source = Path(row["source_path"])
        if (not row["source_path"].startswith("src/missions/")
                or ".." in source.parts or source.suffix != ".c"
                or not (ROOT / source).resolve().is_relative_to(ROOT.resolve())
                or not (ROOT / source).is_file()):
            raise ValueError("Invalid level C source path")
        div_site = row.get("expanded_div_offset")
        if div_site is not None and (type(div_site) is not int or div_site < 0 or div_site & 3
                                     or div_site + 44 > size):
            raise ValueError("Invalid native signed divide sequence offset")
        if "expanded_div_result" in row and (div_site is None or row["expanded_div_result"] not in ("quotient", "remainder")):
            raise ValueError("Invalid native signed divide result")
        flags = ["--expand-div"] if div_site is not None else []
        if row["compiler"] not in {"gcc-2.7.2-cdk", "gcc-2.7.2-psx"} or row["assembler_flags"] != flags:
            raise ValueError("Level C must preserve its qualified compiler profile")
        if (len(row["target_sha256"]) != 64
                or any(c not in "0123456789abcdef" for c in row["target_sha256"])):
            raise ValueError("Invalid level function fingerprint")
        if (offset == module["code_start"] and offset + size == module["code_end"]
                and row["target_sha256"] != module["code_sha256"]):
            raise ValueError("Whole level C fingerprint differs from its scope")
        writes = row.get("minimum_write_bytes", {})
        reads = row.get("minimum_read_bytes", {})
        data_addresses = row.get("data_address_views", {})
        bss_writes = row.get("main_bss_writes", [])
        bss_addresses = row.get("main_bss_address_views", [])
        if (not isinstance(bss_writes, list) or not all(isinstance(name, str) for name in bss_writes)
                or not set(bss_writes) <= writes.keys()):
            raise ValueError("MAIN BSS bindings must be declared native writes")
        if (not isinstance(bss_addresses, list) or not all(isinstance(name, str) for name in bss_addresses)
                or not set(bss_addresses) <= data_addresses.keys()):
            raise ValueError("MAIN BSS address bindings must be declared native address views")
        if "init_entry_word_offset" in row:
            site = row["init_entry_word_offset"]
            if type(site) is not int or site < 0 or site & 3 or site + 4 > init_code_start:
                raise ValueError("Invalid level entry pointer location in INIT data")
        references = row.get("function_references", {})
        binding_names = writes.keys() | reads.keys() | references.keys() | data_addresses.keys()
        if (len(binding_names) != len(writes) + len(reads) + len(references) + len(data_addresses)
                or row["linker_symbols"].keys() != binding_names
                or row["symbol_sites"].keys() != row["linker_symbols"].keys()):
            raise ValueError("Level symbol binding evidence is incomplete")
        for name, address in row["linker_symbols"].items():
            absolute = int(address, 16)
            sites = row["symbol_sites"][name]
            if name in references:
                reference = references[name]
                size = reference["size"]
                binding = reference.get("binding", "call")
                if binding not in ("call", "address") or (binding == "address" and "module" not in reference):
                    raise ValueError("Invalid native level function binding")
                if "module" in reference:
                    start = reference.get("file_offset")
                    if reference["module"] == "INIT.OVL" and binding == "call":
                        target_base = int(evidence["init_load_address"], 16)
                        code_start = target_base + init_code_start
                        code_end = target_base + int(init["code_end"], 16)
                    elif reference["module"] == row["module"]:
                        target_base = base
                        code_start = base + module["code_start"]
                        code_end = base + module["code_end"]
                    else:
                        raise ValueError("Invalid level callee module")
                    if type(start) is not int or start & 3 or absolute != target_base + start:
                        raise ValueError("Invalid level callee file offset")
                else:
                    if "file_offset" in reference:
                        raise ValueError("Level callee file offset requires a module identity")
                    code_start = int(config["code_start"], 16)
                    code_end = int(config["code_end_exclusive"], 16)
                if (reference["address"] != address or type(size) is not int
                        or size <= 0 or size & 3 or absolute & 3
                        or absolute < code_start or absolute + size > code_end
                        or len(reference["sha256"]) != 64
                        or any(c not in "0123456789abcdef" for c in reference["sha256"])
                        or len(sites) != (2 if binding == "address" else 1)
                        or any(type(i) is not int or i < 0 or i & 3 or i + 4 > row["size"] for i in sites)
                        or (binding == "address" and sites[1] != sites[0] + 4)):
                    raise ValueError("Invalid native level function reference")
                continue
            if name in data_addresses:
                width = data_addresses[name]
                if type(width) is not int or width not in (4, 8, 16):
                    raise ValueError("Invalid level data-address view width")
                in_module_prefix = (base + module["header_end"] <= absolute
                                    and absolute + width <= base + module["code_start"])
                in_module_tail = (base + module["code_end"] <= absolute
                                  and absolute + width <= base + module["meaningful_end"])
                in_main_initialized = any(int(section["start"], 16) <= absolute
                                          and absolute + width <= int(section["end"], 16)
                                          for section in main_data["sections"])
                valid_region = (int(bss["start"], 16) <= absolute
                                and absolute + width <= int(bss["end"], 16)) if name in bss_addresses else (
                                    in_module_prefix or in_module_tail or in_main_initialized)
                if (absolute & 3 or not valid_region
                        or len(sites) != 2 or any(type(i) is not int or i < 0
                                                  or i & 3 or i + 4 > row["size"] for i in sites)
                        or sites[1] != sites[0] + 4):
                    raise ValueError("Invalid level data-address binding")
                continue
            width = (writes if name in writes else reads)[name]
            if type(width) is not int or width not in (1, 2, 4):
                raise ValueError("Invalid level minimum access width")
            relative = absolute - base
            in_module_data = (0 <= relative and relative + width <= module["meaningful_end"]
                              and not (relative < module["code_end"]
                                       and relative + width > module["code_start"]))
            in_main_noncode = (name in reads
                               and int(config["code_end_exclusive"], 16) <= absolute
                               and absolute + width <= base)
            if name in bss_writes:
                valid_region = int(bss["start"], 16) <= absolute and absolute + width <= int(bss["end"], 16)
            else:
                valid_region = in_module_data or in_main_noncode
            indexed_read = name in reads and len(sites) == 3
            if ((len(sites) != 2 and not indexed_read)
                    or any(type(i) is not int or i < 0 or i & 3 or i + 4 > row["size"] for i in sites)
                    or (indexed_read and sites != [sites[0], sites[0] + 4, sites[0] + 8])
                    or absolute % width or not valid_region):
                raise ValueError("Invalid level data binding or minimum write view")
    for ranges in intervals.values():
        ranges.sort()
        if any(first[1] > second[0] for first, second in zip(ranges, ranges[1:])):
            raise ValueError("Overlapping level C function extents")
    return manifest


def level_overlay_units():
    manifest = level_functions()
    units = []
    for module in level_modules():
        start, end = module["code_start"], module["code_end"]
        if (start % 4 or end % 4 or start < module["header_end"]
                or end > module["meaningful_end"] or end <= start):
            raise ValueError(f"Invalid level overlay code interval: {module['name']}")
        name = Path(module["name"]).stem
        cursor = start

        def gap(stop):
            nonlocal cursor
            if stop > cursor:
                item = {
                    "name": f"overlay/{name}/unrecovered_{cursor:05X}_{stop:05X}",
                    "file": "FOG/" + module["name"], "offset": cursor, "size": stop - cursor,
                    "kind": "code", "category": "overlay_code", "recovered": False,
                    "symbols": [(f"Unknown_{name}_{cursor:05X}", 0, stop - cursor)],
                }
                if cursor == start and stop == end:
                    item["target_sha256"] = module["code_sha256"]
                units.append(item)
                cursor = stop

        for row in sorted((r for r in manifest["functions"] if r["module"] == module["name"]),
                          key=lambda r: r["file_offset"]):
            gap(row["file_offset"])
            units.append({
                "name": f"overlay/{name}/{row['name']}", "file": "FOG/" + module["name"],
                "offset": row["file_offset"], "size": row["size"],
                "target_sha256": row["target_sha256"], "source_path": row["source_path"],
                "manifest": "level_overlay_functions", "function": row["name"],
                "kind": "code", "category": "overlay_code", "recovered": True,
                "symbols": [(row["name"], 0, row["size"])],
            })
            cursor = row["file_offset"] + row["size"]
        gap(end)
    return units


def level_overlay_data_units():
    """File-backed non-code bytes of each unique FOG module (header and post-code
    bytes before the 0xCD sector padding), split into the source-built objects of
    config/overlay_data_objects.json and gaps."""
    units = []
    for module in level_modules():
        name = Path(module["name"]).stem
        allowed, fallback = [], []
        for left, right in ((0, module["code_start"]),
                            (module["code_end"], module["meaningful_end"])):
            if right > left:
                allowed.append((left, right))
                fallback.append({
                    "name": f"overlay/{name}/data_{left:05X}_{right:05X}",
                    "file": "FOG/" + module["name"], "offset": left, "size": right - left,
                    "kind": "data", "category": "overlay_data", "recovered": False,
                    "symbols": []})
        units.extend(partition_data("FOG/" + module["name"], name, module["sector_sha256"],
                                    allowed, fallback))
    return units


def bnr_data_units():
    """Initialized data after the code of the BNR modules with a nonzero tail, as listed
    in config/overlay_data_objects.json (up to the last nonzero word)."""
    units = []
    for module in bnr_modules():
        if module["file"] not in overlay_data_objects()["files"]:
            continue
        end = int(module["code"]["end"], 16)
        units.extend(partition_data(module["file"], module["id"], module["file_sha256"],
                                    [(end, module["file_size"])], []))
    return units


def overlay_categories(item):
    """Aggregate and file-specific ByteMatch categories for one overlay unit."""
    categories = [item["category"], "overlays"]
    if item["file"].startswith("FOG/"):
        categories.append("level_overlay_code" if item["kind"] == "code"
                          else "level_overlay_data")
    if item["file"].startswith("BNR/") and item["kind"] == "code":
        categories.append("bnr_module_code")
        if item.get("inherited"):
            categories.append("bnr_inherited_code")
    categories.append("overlay_" + Path(item["file"]).stem.lower())
    if item.get("sdk"):
        categories.append("sdk_library")
    return categories


def category_definitions():
    code, _ = scopes()
    categories = [
        {"id": "main_code", "name": "Main executable code"},
        {"id": "overlays", "name": "Supported overlays"},
        {"id": "overlay_code", "name": "Overlay code"},
        {"id": "overlay_data", "name": "Overlay data"},
        {"id": "level_overlay_code", "name": "FOG level overlay code"},
        {"id": "level_overlay_data", "name": "FOG level overlay data"},
    ]
    if bnr_modules():
        categories.append({"id": "bnr_module_code",
                           "name": "DLF.RFF object modules (OBJ_*.BNR) code"})
        categories.append({"id": "bnr_inherited_code",
                           "name": "Inherited SF2 code on disc (SF3 runtime unconfirmed)"})
    categories.extend({"id": "overlay_" + row["name"].lower(),
                       "name": row["name"] + ".OVL"}
                      for row in code["overlays"])
    categories.extend({"id": "overlay_" + Path(row["name"]).stem.lower(),
                       "name": row["name"] + " (FOG)"}
                      for row in level_modules())
    categories.extend({"id": row["category_id"], "name": row["name"] + " (DLF.RFF)"}
                      for row in bnr_modules())
    categories.extend(data_progress.category_definitions())
    return categories


def category_totals(overlay, main_total, main_matched, main_data=(), sdk=(0, 0)):
    """Per category: [total code, matched code, total data, matched data]."""
    totals = {row["id"]: [0, 0, 0, 0] for row in category_definitions()}
    totals["main_code"] = [main_total, main_matched, 0, 0]
    totals["sdk_library"] = [sdk[0], sdk[1], 0, 0]
    if "main_asm" in totals:
        # Every listed assembly routine is a verified exact MAIN placement.
        asm_bytes = sum(data_progress.main_asm_routines().values())
        totals["main_asm"] = [asm_bytes, asm_bytes, 0, 0]
    rows = [(item, overlay_categories(item)) for item in overlay]
    rows += [(item, item["categories"]) for item in main_data]
    for item, categories in rows:
        for category in categories:
            values = totals[category]
            if item["kind"] == "code":
                values[0] += item["size"]
                if item["recovered"]:
                    values[1] += item["size"]
            else:
                values[2] += item["size"]
                if item["recovered"]:
                    values[3] += item["size"]
    return totals
MANIFESTS = (ROOT / "config/shared_functions.json",
             ROOT / "config/overlay_functions.json",
             ROOT / "config/overlay_init_functions.json",
             ROOT / "config/overlay_retail_round2.json",
             ROOT / "config/overlay_menu_pending.json",
             ROOT / "config/overlay_retail_round3.json",
             ROOT / "config/overlay_retail_round4.json",
             ROOT / "config/overlay_retail_round5.json",
             ROOT / "config/overlay_retail_round6.json",
             ROOT / "config/overlay_retail_round7.json",
             ROOT / "config/overlay_retail_round8.json",
             ROOT / "config/overlay_retail_round9.json",
             ROOT / "config/overlay_retail_round10.json",
             ROOT / "config/overlay_retail_round11.json",
             ROOT / "config/overlay_retail_round12.json",
             ROOT / "config/overlay_retail_round13.json",
             ROOT / "config/overlay_retail_round14.json",
             ROOT / "config/overlay_retail_round15.json",
             ROOT / "config/overlay_retail_round16.json",
             ROOT / "config/overlay_retail_round17.json",
             ROOT / "config/overlay_retail_round18.json",
             ROOT / "config/overlay_retail_round19.json",
             ROOT / "config/overlay_retail_round20.json",
             ROOT / "config/overlay_retail_round21.json",
             ROOT / "config/overlay_retail_round22.json",
             ROOT / "config/overlay_title_peers.json",
             ROOT / "config/overlay_title2_peers.json",
             ROOT / "config/overlay_menu2_peers.json",
             ROOT / "config/overlay_ovla_menu2.json",
             ROOT / "config/overlay_ovla_title.json",
             ROOT / "config/overlay_ovlb.json")


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def scopes():
    return (json.loads(CODE_SCOPE.read_text(encoding="utf-8")),
            json.loads(DATA_SCOPE.read_text(encoding="utf-8")))


def expected_overlay_units():
    code, data = scopes()
    manifests = {}
    for manifest in MANIFESTS:
        content = json.loads(manifest.read_text(encoding="utf-8"))
        manifests[manifest.stem] = content
    credits = code["credited_exact_c"] + [
        dict(row, file=row["target_file"], file_offset=row["target_file_offset"], sdk=True)
        for row in all_function_rows(overlay_sdk_manifest())]
    if len({(row["file"], row["name"]) for row in credits}) != len(credits):
        raise ValueError("Duplicate credited overlay file/function pair")
    data_files = {row["file"]: row for row in data["overlays"]}
    if len(data_files) != len(data["overlays"]):
        raise ValueError("Duplicate overlay data file")
    units = []
    names = set()
    for overlay in code["overlays"]:
        filename = overlay["file"]
        name = Path(filename).stem.upper()
        if filename != f"BIN/{name}.OVL" or name in names:
            raise ValueError("Invalid or duplicate overlay file")
        names.add(name)
        if filename not in data_files or data_files[filename]["sha256"] != overlay["sha256"]:
            raise ValueError("Overlay code/data scope fingerprints differ")
        start, end = int(overlay["code_start"], 16), int(overlay["code_end"], 16)
        if start < 0 or end <= start or end > overlay["size"] or (start | end) & 3:
            raise ValueError(f"Invalid {name} code range")
        cursor = start
        rows = sorted((row for row in credits if row["file"] == filename),
                      key=lambda row: int(row["file_offset"], 16))

        def gap(stop):
            nonlocal cursor
            if stop > cursor:
                unit_name = f"overlay/{name}/unrecovered_{cursor:05X}_{stop:05X}"
                units.append({"name": unit_name, "file": filename,
                              "offset": cursor, "size": stop - cursor,
                              "kind": "code", "category": "overlay_code",
                              "recovered": False,
                              "symbols": [(f"Unknown_{name}_{cursor:05X}", 0, stop - cursor)]})
                cursor = stop

        for credit in rows:
            offset, size = int(credit["file_offset"], 16), credit["size"]
            if offset < cursor or offset + size > end or size <= 0 or size & 3:
                raise ValueError(f"Credited function exceeds {name} code range")
            gap(offset)
            if credit.get("sdk"):
                units.append({
                    "name": f"overlay/{name}/sdk_{credit['name']}",
                    "file": filename, "offset": offset, "size": size,
                    "target_sha256": credit["target_sha256"],
                    "source_path": credit.get("source_path", "config/overlay_sdk_functions.json"),
                    "manifest": "overlay_sdk_functions", "function": credit["name"],
                    "kind": "code", "category": "overlay_code", "recovered": True,
                    "sdk": True, "symbols": [(credit["name"], 0, size)]})
                cursor = offset + size
                continue
            manifest_name = credit.get("source_manifest", "").removesuffix(".json")
            manifest = manifests.get(manifest_name)
            rows = manifest.get("functions", []) if manifest else []
            if manifest_name in {"overlay_retail_round3", "overlay_retail_round4",
                                 "overlay_retail_round5", "overlay_retail_round10",
                                 "overlay_retail_round11", "overlay_retail_round12",
                                 "overlay_retail_round13", "overlay_retail_round14",
                                 "overlay_retail_round15", "overlay_retail_round16"}:
                rows = [manifest["function"]]
            if manifest_name == "overlay_ovlb":
                rows = [row for row in rows if row["target_file"] == filename]
            found = [row for row in rows if row["name"] == credit["name"]]
            if len(found) != 1 or found[0]["size"] != size:
                raise ValueError(f"Invalid credited overlay function: {credit['name']}")
            original = found[0]
            if (manifest_name not in {"overlay_retail_round3", "overlay_retail_round4",
                                      "overlay_retail_round5", "overlay_retail_round6",
                                      "overlay_retail_round7", "overlay_retail_round8",
                                      "overlay_retail_round9", "overlay_retail_round10",
                                      "overlay_retail_round11", "overlay_retail_round12",
                                      "overlay_retail_round13", "overlay_retail_round14",
                                      "overlay_retail_round15", "overlay_retail_round16",
                                      "overlay_retail_round17", "overlay_retail_round18",
                                      "overlay_retail_round19", "overlay_retail_round20",
                                      "overlay_retail_round21", "overlay_retail_round22"}
                    and original["target_sha256"] != credit["target_sha256"]):
                raise ValueError(f"Overlay function fingerprint differs: {credit['name']}")
            if credit.get("source_manifest") != f"{manifest_name}.json":
                raise ValueError("Credited overlay source manifest differs")
            if manifest_name in {"overlay_functions", "overlay_menu_pending",
                                 "overlay_title_peers", "overlay_title2_peers",
                                 "overlay_menu2_peers", "overlay_ovla_menu2",
                                 "overlay_ovla_title", "overlay_ovlb"} and (
                    original.get("target_file") != filename
                    or int(original.get("target_file_offset", "-1"), 16) != offset
                    or original.get("target_file_sha256") != overlay["sha256"]):
                raise ValueError("Overlay C manifest differs from retail file scope")
            if manifest_name == "overlay_init_functions" and (
                    manifests[manifest_name]["file"] != filename
                    or int(original["target_file_offset"], 16) != offset
                    or next(profile["file_sha256"] for profile in
                            manifests[manifest_name]["profiles"]
                            if profile["build"] == "retail") != overlay["sha256"]):
                raise ValueError("INIT C manifest differs from retail file scope")
            if manifest_name == "overlay_retail_round2":
                placements = [placement for placement in original["placements"]
                              if placement["build"] == "retail"
                              and placement["file"] == filename
                              and int(placement["file_offset"], 16) == offset]
                if (len(placements) != 1
                        or placements[0]["file_sha256"] != overlay["sha256"]
                        or placements[0]["report_unit"] != credit.get("report_unit")):
                    raise ValueError("Retail placement differs from credited overlay unit")
            if manifest_name == "overlay_retail_round3":
                placements = [place for profile in manifest["profiles"]
                              if profile["build"] == "retail"
                              for place in profile["placements"]
                              if place["file"] == filename
                              and int(place["file_offset"], 16) == offset]
                if (len(placements) != 1
                        or placements[0]["file_sha256"] != overlay["sha256"]
                        or placements[0]["body_sha256"] != credit["target_sha256"]
                        or placements[0]["report_unit"] != credit.get("report_unit")):
                    raise ValueError("TITLE placement differs from credited overlay unit")
            if manifest_name in {"overlay_retail_round4", "overlay_retail_round5",
                                 "overlay_retail_round10", "overlay_retail_round11",
                                 "overlay_retail_round12", "overlay_retail_round13",
                                 "overlay_retail_round14", "overlay_retail_round15",
                                 "overlay_retail_round16"}:
                placements = [place for place in manifest["profiles"]
                              if place["build"] == "retail"
                              and place["file"] == filename
                              and int(place["file_offset"], 16) == offset]
                if (len(placements) != 1
                        or placements[0]["file_sha256"] != overlay["sha256"]
                        or placements[0]["body_sha256"] != credit["target_sha256"]
                        or placements[0]["report_unit"] != credit.get("report_unit")):
                    raise ValueError("TITLE movie placement differs from credited overlay unit")
            if manifest_name in {"overlay_retail_round6", "overlay_retail_round17"}:
                profile = next(p for p in manifest["profiles"] if p["build"] == "retail")
                index = next(i for i, row in enumerate(manifest["functions"])
                             if row["name"] == credit["name"])
                if (profile["file"] != filename
                        or profile["file_sha256"] != overlay["sha256"]
                        or int(profile["first_file_offset"], 16) + index * size != offset
                        or profile[("first", "second")[index] + "_body_sha256"]
                        != credit["target_sha256"]
                        or profile["report_units"][index] != credit.get("report_unit")):
                    raise ValueError("INIT path placement differs from credited overlay unit")
            if manifest_name in {"overlay_retail_round7", "overlay_retail_round8",
                                 "overlay_retail_round9", "overlay_retail_round18",
                                 "overlay_retail_round19", "overlay_retail_round20",
                                 "overlay_retail_round21", "overlay_retail_round22"}:
                profile = next(p for p in manifest["profiles"] if p["build"] == "retail")
                placements = [place for place in profile["placements"]
                              if place["name"] == credit["name"]]
                if (len(placements) != 1 or profile["file"] != filename
                        or profile["file_sha256"] != overlay["sha256"]
                        or int(placements[0]["file_offset"], 16) != offset
                        or placements[0]["body_sha256"] != credit["target_sha256"]
                        or placements[0]["report_unit"] != credit.get("report_unit")):
                    raise ValueError("INIT utility placement differs from credited overlay unit")
            units.append({"name": credit.get(
                              "report_unit", f"overlay/{name}/{credit['name']}"),
                          "file": filename, "offset": offset, "size": size,
                          "target_sha256": credit["target_sha256"],
                          "source_path": original["source_path"],
                          "manifest": manifest_name,
                          "function": credit["name"],
                          **({key: original[key] for key in ("rdata_address", "rdata_sha256")}
                             if (manifest_name == "overlay_ovlb" and filename == "BIN/INIT.OVL"
                                 and credit["name"] == "CollisionDetectorInitParams")
                             or (filename in ("BIN/MENU.OVL", "BIN/MENU2.OVL") and credit["name"] in (
                                 "iMenuSetController", "iMenuDoController", "iMenuJoystickHandle",
                                 "iMenuGenericStart", "iExecuteMain", "iExecuteOption")
                                 and "rdata_address" in original)
                             or (filename in ("BIN/TITLE.OVL", "BIN/TITLE2.OVL") and credit["name"] in (
                                 "TitleFunction_026E4", "Title2Function_036B8", "iCardCheckError",
                                 "TitleFunction_02D98", "Title2Function_03D3C",
                                 "iLoadTitleSprites", "TitleFunction_056AC", "Title2Function_01C0C",
                                 "Title2Function_08104", "iModifyMpMain")) else {}),
                          "kind": "code", "category": "overlay_code",
                          "recovered": True,
                          "symbols": [(credit["name"], 0, size)]})
            cursor = offset + size
        gap(end)
        if cursor != end:
            raise ValueError(f"Incomplete {name} code partition")
        data_row = data_files[filename]
        if data_row["size"] != overlay["size"] or len(data_row["ranges"]) != 2:
            raise ValueError(f"Invalid {name} data scope")
        prefix, suffix = data_row["ranges"]
        if (int(prefix["start"], 16) != 0
                or int(prefix["end"], 16) != start
                or int(suffix["start"], 16) != end):
            raise ValueError(f"Code/data partition differs for {name}")
        for part in (prefix, suffix):
            left, right = int(part["start"], 16), int(part["end"], 16)
            if left < 0 or right <= left or right > overlay["size"]:
                raise ValueError(f"Invalid {name} data interval")
        units.extend(overlay_data_units(filename, name, overlay, prefix, suffix))
    if names != {"INIT", "MENU", "MENU2", "MOVIE", "TITLE", "TITLE2"}:
        raise ValueError("Expected six retail SF3 overlays")
    if len({unit["name"] for unit in units}) != len(units):
        raise ValueError("Duplicate overlay report unit")
    if len(credits) != sum(unit["recovered"] and unit["kind"] == "code" for unit in units):
        raise ValueError("Credited overlay function has no file")
    return (overlay_alignment.exclude(units) + level_overlay_units() + level_overlay_data_units()
            + bnr_overlay_units() + bnr_data_units())


def overlay_data_objects():
    return json.loads(DATA_OBJECTS.read_text(encoding="utf-8"))


def overlay_data_units(filename, name, overlay, prefix, suffix):
    """Partition one overlay's id word, .rdata and .data (config/overlay_data_objects.json)
    into source-built objects (tools/match_overlay_data.py) and unrecovered gaps. Sections
    must lie inside the reviewed non-code ranges of config/overlay_data_scope.json."""
    allowed = [(int(part["start"], 16), int(part["end"], 16)) for part in (prefix, suffix)]
    fallback = [{"name": f"overlay/{name}/data_{int(part['start'], 16):05X}_{int(part['end'], 16):05X}",
                 "file": filename, "offset": int(part["start"], 16),
                 "size": int(part["end"], 16) - int(part["start"], 16),
                 "target_sha256": part["sha256"], "kind": "data", "category": "overlay_data",
                 "recovered": False, "symbols": []} for part in (prefix, suffix)]
    return partition_data(filename, name, overlay["sha256"], allowed, fallback)


def partition_data(filename, name, file_sha256, allowed, fallback):
    """Split the manifest sections of one file into source-built objects and gaps;
    without a manifest entry the reviewed target-only units (fallback) stay."""
    info = overlay_data_objects()["files"].get(filename)
    if info is None:
        return fallback
    if info["sha256"] != file_sha256:
        raise ValueError(f"Overlay data manifest targets another {filename}")
    rows = sorted((row for row in overlay_data_objects()["objects"] if row["file"] == filename),
                  key=lambda row: int(row["file_offset"], 16))
    units, used = [], set()

    def gap(left, right):
        units.append({"name": f"overlay/{name}/data_{left:05X}_{right:05X}", "file": filename,
                      "offset": left, "size": right - left, "kind": "data",
                      "category": "overlay_data", "recovered": False, "symbols": []})
    for section in info["sections"]:
        start, end = int(section["start"], 16), int(section["end"], 16)
        if end <= start or not any(low <= start and end <= high for low, high in allowed):
            raise ValueError(f"{name} data section lies outside the reviewed non-code ranges")
        cursor = start
        for row in rows:
            offset = int(row["file_offset"], 16)
            if not start <= offset < end:
                continue
            if offset < cursor or offset + row["size"] > end:
                raise ValueError(f"Overlapping or out-of-section overlay data: {row['name']}")
            if offset > cursor:
                gap(cursor, offset)
            units.append({"name": f"overlay/{name}/{row['name']}", "file": filename,
                          "offset": offset, "size": row["size"],
                          "target_sha256": row["target_sha256"], "kind": "data",
                          "category": "overlay_data", "recovered": True,
                          "source_path": row["source_path"], "manifest": "overlay_data",
                          "object": row["name"], "symbols": []})
            used.add(row["name"])
            cursor = offset + row["size"]
        if cursor < end:
            gap(cursor, end)
    if used != {row["name"] for row in rows}:
        raise ValueError(f"A source-built {name} data object lies outside its sections")
    return units


def verify_overlay_inputs(executable):
    """Verify retail overlay files and extracted canonical FOG modules."""
    code, _ = scopes()
    root = Path(executable).parent
    binaries = {}
    for row in code["overlays"]:
        raw = (root / row["file"]).read_bytes()
        if len(raw) != row["size"] or sha256(raw) != row["sha256"]:
            raise ValueError(f"Retail overlay fingerprint changed: {row['file']}")
        start, end = int(row["code_start"], 16), int(row["code_end"], 16)
        if sha256(raw[start:end]) != row["code_sha256"]:
            raise ValueError(f"Retail overlay code fingerprint changed: {row['file']}")
        overlay_alignment.verify(row, raw)
        binaries[row["file"]] = raw
    for module in level_modules():
        raw = (ROOT / "local/level_overlays" / module["name"]).read_bytes()
        if (len(raw) != module["sector_count"] * 2048
                or sha256(raw) != module["sector_sha256"]
                or sha256(raw[:module["meaningful_end"]]) != module["meaningful_sha256"]
                or sha256(raw[module["code_start"]:module["code_end"]]) != module["code_sha256"]):
            raise ValueError(f"Retail level overlay fingerprint changed: {module['name']}")
        binaries["FOG/" + module["name"]] = raw
    for module in bnr_modules():
        raw = (ROOT / module["input"]).read_bytes()
        if inherited_scen.rows(module):
            inherited_scen.verify_payload(module, raw)
        start, end = int(module["code"]["start"], 16), int(module["code"]["end"], 16)
        if (len(raw) != module["file_size"] or sha256(raw) != module["file_sha256"]
                or sha256(raw[start:end]) != module["code"]["sha256"]):
            raise ValueError(f"Retail BNR module fingerprint changed: {module['name']}")
        binaries[module["file"]] = raw
    for unit in expected_overlay_units():
        payload = binaries[unit["file"]][unit["offset"]:unit["offset"] + unit["size"]]
        if len(payload) != unit["size"]:
            raise ValueError(f"Overlay unit exceeds file: {unit['name']}")
        if "target_sha256" in unit and sha256(payload) != unit["target_sha256"]:
            raise ValueError(f"Overlay unit fingerprint changed: {unit['name']}")
    return binaries
