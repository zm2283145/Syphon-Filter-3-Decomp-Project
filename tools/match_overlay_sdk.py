"""Verify pinned PsyQ object spans placed in retail overlays.

--verify validates authored metadata without game or SDK inputs. Local verification
resolves every retained relocation from pinned original objects. Data bindings
describe addresses only, except explicitly verified read-only sections.
"""

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import struct

from bootstrap_matching import ROOT
from match_sdk import KEEP
from psyq_lib import parse_lib


MANIFEST = ROOT / "config/overlay_sdk_functions.json"
BASES = {"BIN/MOVIE.OVL": 0x80146950}
SECTION_STATES = {".rdata": "exact", ".data": "binding_only", ".sdata": "binding_only",
                  ".sbss": "binding_only", ".bss": "binding_only"}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def number(value):
    if not isinstance(value, str) or not re.fullmatch(r"0x[0-9A-Fa-f]+", value):
        raise ValueError(f"Invalid hexadecimal value: {value!r}")
    return int(value, 16)


def fingerprint(value):
    if not isinstance(value, str) or not re.fullmatch(r"[0-9a-f]{64}", value):
        raise ValueError("Invalid SHA-256 fingerprint")


def positive(value):
    if type(value) is not int or value <= 0 or value % 4:
        raise ValueError("SDK extents must be positive word multiples")
    return value


def nonoverlapping(intervals):
    previous = 0
    for start, end in sorted(intervals):
        if start < previous or end <= start or (start | end) & 3:
            raise ValueError("Invalid or overlapping SDK placement")
        previous = end


def validate_manifest(manifest):
    config = json.loads((ROOT / "config/bytematch.json").read_text())
    scope = json.loads((ROOT / "config/overlay_code_scope.json").read_text())
    sdk = json.loads((ROOT / "config/sdk_functions.json").read_text())
    files = {row["file"]: row for row in scope["overlays"]}
    externals = {row["symbol"]: number(row["address"]) for row in sdk["functions"]}
    if type(manifest["schema_version"]) is not int or manifest["schema_version"] != 1:
        raise ValueError("Unsupported overlay SDK manifest schema")
    if manifest["version"] != config["version"]:
        raise ValueError("Overlay SDK version differs from retail configuration")
    modules = {}
    placements = {}
    for module in manifest["modules"]:
        module_id = module["id"]
        if module_id in modules or not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", module_id):
            raise ValueError("Duplicate or invalid SDK module id")
        modules[module_id] = module
        if (not re.fullmatch(r"[A-Za-z_0-9]+\.LIB", module["library"])
                or not re.fullmatch(r"[A-Za-z_0-9]+", module["module"])):
            raise ValueError("Invalid SDK archive or member name")
        for key in ("archive_sha256", "object_sha256", "target_file_sha256"):
            fingerprint(module[key])
        target = files[module["target_file"]]
        if (module["target_file_sha256"] != target["sha256"]
                or number(module["base_address"]) != BASES[module["target_file"]]):
            raise ValueError("SDK module binding differs from retail overlay")
        source_intervals, target_intervals = [], []
        if not module["text_placements"]:
            raise ValueError("Missing SDK text placements")
        for placement in module["text_placements"]:
            low, high = number(placement["object_start"]), number(placement["object_end"])
            offset = number(placement["target_file_offset"])
            if not number(target["code_start"]) <= offset < offset + high - low <= number(target["code_end"]):
                raise ValueError("SDK text lies outside scoped overlay code")
            source_intervals.append((low, high))
            target_intervals.append((offset, offset + high - low))
        nonoverlapping(source_intervals)
        nonoverlapping(target_intervals)
        placements.setdefault(module["target_file"], []).extend(target_intervals)
        if (type(module["expected_relocations"]) is not int
                or module["expected_relocations"] < 0):
            raise ValueError("Invalid retained relocation count")
        section_ids, section_intervals = set(), []
        for name, binding in module["section_bindings"].items():
            if name not in SECTION_STATES:
                raise ValueError("Unsupported SDK section binding")
            section_id = binding["object_section"]
            if type(section_id) is not int or not 0 <= section_id <= 0xFFFF or section_id in section_ids:
                raise ValueError("Duplicate or invalid bound section id")
            section_ids.add(section_id)
            offset = number(binding["target_file_offset"])
            size = binding["size"]
            if type(size) is not int or size < 0 or size % 4:
                raise ValueError("SDK bound sections require nonnegative word extents")
            if offset % 4 or offset + size > target["size"]:
                raise ValueError("SDK section binding exceeds overlay file")
            if size:
                section_intervals.append((offset, offset + size))
            if any(offset < end and start < offset + size for start, end in target_intervals):
                raise ValueError("SDK data binding overlaps retained text")
            if binding["verification"] != SECTION_STATES[name]:
                raise ValueError("SDK data binding grants unsupported data credit")
            if name == ".rdata":
                fingerprint(binding["target_sha256"])
        for name, view in module.get("unreferenced_sections", {}).items():
            if (name not in SECTION_STATES or name in module["section_bindings"]
                    or set(view) != {"object_section", "size"}):
                raise ValueError("Invalid source-only unreferenced SDK section")
            section_id, size = view["object_section"], view["size"]
            if (type(section_id) is not int or not 0 <= section_id <= 0xFFFF or section_id in section_ids
                    or type(size) is not int or size < 0 or size % 4):
                raise ValueError("Invalid or duplicate unreferenced SDK section extent")
            section_ids.add(section_id)
        nonoverlapping(section_intervals)
        for name, address in module["external_bindings"].items():
            if name not in externals or number(address) != externals[name]:
                raise ValueError(f"External SDK binding differs: {name}")
    if not modules:
        raise ValueError("Missing SDK modules")
    for intervals in placements.values():
        nonoverlapping(intervals)
    names, row_intervals, covered = set(), {}, {key: [] for key in modules}
    for row in manifest["functions"]:
        if row["name"] in names or not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", row["name"]):
            raise ValueError("Duplicate or invalid SDK unit name")
        names.add(row["name"])
        module = modules[row["module_id"]]
        if any(row[key] != module[key] for key in ("library", "module", "target_file")):
            raise ValueError("SDK unit differs from its module")
        span_kind = row.get("span_kind", "export")
        if span_kind not in ("export", "object_text_span"):
            raise ValueError("Unsupported SDK span kind")
        valid_symbol = (row["symbol"] == ".text" if span_kind == "object_text_span"
                        else re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", row["symbol"]))
        if not valid_symbol:
            raise ValueError("Invalid SDK symbol")
        size = positive(row["size"])
        start, offset = number(row["object_text_offset"]), number(row["target_file_offset"])
        if (start | offset) & 3 or number(row["address"]) != number(module["base_address"]) + offset:
            raise ValueError("SDK unit address differs from placement")
        if target_offset(module, start, size) != offset:
            raise ValueError("SDK unit is outside a complete retained placement")
        fingerprint(row["target_sha256"])
        row_intervals.setdefault(row["target_file"], []).append((offset, offset + size))
        covered[row["module_id"]].append((start, start + size))
    for intervals in row_intervals.values():
        nonoverlapping(intervals)
    for module_id, intervals in covered.items():
        module = modules[module_id]
        for placement in module["text_placements"]:
            low, high = number(placement["object_start"]), number(placement["object_end"])
            cursor = low
            for start, end in sorted(intervals):
                if low <= start < high:
                    if start != cursor:
                        raise ValueError("SDK export spans leave an unverified gap")
                    cursor = end
            if cursor != high:
                raise ValueError("SDK placement is not covered by export spans")
    overlay_export_addresses(manifest)
    return manifest


def overlay_export_addresses(manifest):
    modules = {module["id"]: module for module in manifest["modules"]}
    exports = {}
    for row in manifest["functions"]:
        if row.get("span_kind", "export") == "export":
            key = (row["module_id"], row["symbol"])
            if key in exports:
                raise ValueError("Overlay SDK export is not unique")
            exports[key] = row
    for module in manifest["modules"]:
        for name, binding in module.get("overlay_external_bindings", {}).items():
            if (set(binding) != {"module_id", "symbol"} or binding["symbol"] != name
                    or name in module["external_bindings"]):
                raise ValueError("Invalid cross-overlay SDK export binding")
            key = (binding["module_id"], binding["symbol"])
            target = exports.get(key)
            target_module = modules.get(binding["module_id"])
            if target is None or target_module is None:
                raise ValueError("Cross-overlay SDK binding lacks a registered export")
            if (target_module["target_file"] != module["target_file"]
                    or target["target_file"] != module["target_file"]):
                raise ValueError("SDK export binding crosses overlay files")
    return {key: number(row["address"]) for key, row in exports.items()}


def load_manifest(path=None):
    try:
        return validate_manifest(json.loads(Path(path or MANIFEST).read_text(encoding="utf-8")))
    except (KeyError, TypeError) as error:
        raise ValueError(f"Malformed overlay SDK manifest: {error}") from error


def target_offset(module, offset, size=1):
    for placement in module["text_placements"]:
        low, high = number(placement["object_start"]), number(placement["object_end"])
        if low <= offset and offset + size <= high:
            return number(placement["target_file_offset"]) + offset - low
    raise ValueError(f"Unretained SDK text offset: {offset:#x}")


def section_address(module, obj, section_id, offset):
    section = obj.sections[section_id]
    if section.name in module.get("unreferenced_sections", {}):
        raise ValueError("Retained SDK relocation references an unreferenced section")
    if section.name == ".text":
        return number(module["base_address"]) + target_offset(module, offset)
    binding = module["section_bindings"][section.name]
    if binding["object_section"] != section_id or not 0 <= offset < binding["size"]:
        raise ValueError("SDK relocation exceeds its bound section")
    return number(module["base_address"]) + number(binding["target_file_offset"]) + offset


def verify_expression_sections(expression, module, obj):
    if not isinstance(expression, tuple) or len(expression) < 2:
        raise ValueError("Malformed SDK relocation expression")
    kind = expression[0]
    if kind == ("op", 0x2C):
        if len(expression) != 3:
            raise ValueError("Malformed SDK addition expression")
        verify_expression_sections(expression[1], module, obj)
        verify_expression_sections(expression[2], module, obj)
        return
    if len(expression) != 2 or type(expression[1]) is not int:
        raise ValueError("Malformed SDK relocation term")
    if kind == "const":
        return
    if kind == "sym":
        symbol = expression[1]
        if symbol in obj.xrefs:
            return
        if symbol not in obj.xdefs:
            raise ValueError("Unknown SDK relocation symbol")
        section_id = obj.xdefs[symbol][1]
    elif kind == "secbase":
        section_id = expression[1]
    else:
        raise ValueError(f"Unsupported SDK relocation expression: {expression!r}")
    if section_id not in obj.sections:
        raise ValueError("Unknown SDK relocation section")
    if obj.sections[section_id].name in module.get("unreferenced_sections", {}):
        raise ValueError("Retained SDK relocation references an unreferenced section")


def resolve_expression(expression, module, obj, overlay_exports=None):
    kind = expression[0]
    if kind == "const":
        return expression[1]
    if kind == "sym":
        symbol_id = expression[1]
        if symbol_id in obj.xrefs:
            name = obj.xrefs[symbol_id]
            binding = module.get("overlay_external_bindings", {}).get(name)
            if binding is not None:
                if overlay_exports is None:
                    raise ValueError("Missing registered overlay SDK export context")
                return overlay_exports[(binding["module_id"], binding["symbol"])]
            return number(module["external_bindings"][name])
        name, section, offset = obj.xdefs[symbol_id]
        return section_address(module, obj, section, offset)
    if kind == "secbase":
        return section_address(module, obj, expression[1], 0)
    if kind == ("op", 0x2C):
        left, right = expression[1:]
        if left[0] == "const" and right[0] == "secbase":
            return section_address(module, obj, right[1], left[1])
        return (resolve_expression(left, module, obj, overlay_exports)
                + resolve_expression(right, module, obj, overlay_exports))
    raise ValueError(f"Unsupported SDK relocation expression: {expression!r}")


def verify_object(module, obj, image, overlay_exports=None):
    if any(name not in obj.xrefs.values() for name in module.get("overlay_external_bindings", {})):
        raise ValueError("Overlay SDK binding lacks an original object external symbol")
    text = next(section for section in obj.sections.values() if section.name == ".text")
    linked_text = bytearray(text.data)
    patch_offsets = set()
    for offset, kind, expression in text.patches:
        if offset % 4 or offset in patch_offsets or kind not in (0x4A, 0x52, 0x54):
            raise ValueError("Unsupported or duplicate SDK relocation")
        patch_offsets.add(offset)
    checked = 0
    for placement in module["text_placements"]:
        low, high = number(placement["object_start"]), number(placement["object_end"])
        if high > len(text.data):
            raise ValueError("SDK text placement exceeds original object")
        masks = {offset: KEEP[kind] for offset, kind, _ in text.patches if low <= offset < high}
        for offset in range(low, high, 4):
            original = struct.unpack_from("<I", text.data, offset)[0]
            actual = struct.unpack_from("<I", image, target_offset(module, offset, 4))[0]
            if (original ^ actual) & masks.get(offset, 0xFFFFFFFF):
                raise ValueError(f"SDK non-relocated bits differ at {offset:#x}")
        for offset, kind, expression in text.patches:
            if not low <= offset < high:
                continue
            verify_expression_sections(expression, module, obj)
            actual = struct.unpack_from("<I", image, target_offset(module, offset, 4))[0]
            value = resolve_expression(expression, module, obj, overlay_exports)
            if kind == 0x4A:
                if value % 4 or not 0x80010000 <= value < 0x80200000:
                    raise ValueError("SDK jump target is outside PS1 code")
                expected = (value >> 2) & 0x03FFFFFF
            elif kind == 0x52:
                expected = ((value + 0x8000) >> 16) & 0xFFFF
            else:
                expected = value & 0xFFFF
            if actual & (~KEEP[kind] & 0xFFFFFFFF) != expected:
                raise ValueError(f"SDK relocation operand differs at {offset:#x}")
            original = struct.unpack_from("<I", text.data, offset)[0]
            struct.pack_into("<I", linked_text, offset, (original & KEEP[kind]) | expected)
            checked += 1
    if checked != module["expected_relocations"]:
        raise ValueError("Retained SDK relocation count differs")
    bindings = module["section_bindings"]
    unreferenced = module.get("unreferenced_sections", {})
    for section in obj.sections.values():
        if (section.name != ".text" and len(section.data) + getattr(section, "bss", 0)
                and section.name not in bindings and section.name not in unreferenced):
            raise ValueError("Original SDK section lacks an explicit binding")
    for name, view in unreferenced.items():
        section = obj.sections.get(view["object_section"])
        if (section is None or section.name != name
                or len(section.data) + getattr(section, "bss", 0) != view["size"]):
            raise ValueError("Unreferenced SDK section differs from original object")
    for name, binding in bindings.items():
        section = obj.sections[binding["object_section"]]
        size = len(section.data) + getattr(section, "bss", 0)
        if section.name != name or size != binding["size"]:
            raise ValueError("SDK bound section differs from original object")
        if binding["verification"] == "exact":
            offset = number(binding["target_file_offset"])
            actual = image[offset:offset + binding["size"]]
            if actual != bytes(section.data) or sha(actual) != binding["target_sha256"]:
                raise ValueError("SDK read-only section differs")
    return bytes(linked_text)


def original_object(module, lib_dir):
    archive = (lib_dir / module["library"]).read_bytes()
    if sha(archive) != module["archive_sha256"]:
        raise ValueError("SDK archive fingerprint differs")
    position, matches = 4, []
    for parsed in parse_lib(archive):
        header, size = struct.unpack_from("<II", archive, position + 12)
        raw = archive[position + header:position + size]
        if parsed.name == module["module"] and sha(raw) == module["object_sha256"]:
            matches.append(parsed.obj)
        position += size
    if len(matches) != 1:
        raise ValueError("Pinned original SDK member was not found uniquely")
    return matches[0]


def link_all(extracted_root):
    manifest = load_manifest()
    overlay_exports = overlay_export_addresses(manifest)
    lib_dir = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    result = {}
    for module in manifest["modules"]:
        image = (Path(extracted_root) / module["target_file"]).read_bytes()
        if sha(image) != module["target_file_sha256"]:
            raise ValueError("Original retail overlay fingerprint differs")
        obj = original_object(module, lib_dir)
        linked_text = verify_object(module, obj, image, overlay_exports)
        for row in manifest["functions"]:
            if row["module_id"] != module["id"]:
                continue
            offset = verify_source_span(row, obj)
            data = linked_text[offset:offset + row["size"]]
            if sha(data) != row["target_sha256"]:
                raise ValueError(f"SDK retail span differs: {row['name']}")
            result[row["name"]] = data
    return result


def verify_source_span(row, obj):
    offset = number(row["object_text_offset"])
    if row.get("span_kind") == "object_text_span":
        section_id, section = next((sid, sec) for sid, sec in obj.sections.items()
                                   if sec.name == ".text")
        starts = [value for _, sid, value in obj.xdefs.values()
                  if sid == section_id and value is not None]
        prefix_end = min(starts, default=len(section.data))
        if row["symbol"] != ".text" or offset != 0 or row["size"] not in (prefix_end, len(section.data)):
            raise ValueError("SDK text span is not a complete section or private prefix")
        return offset
    exports = [(name, section, value) for name, section, value in obj.xdefs.values()
               if name == row["symbol"]]
    if len(exports) != 1:
        raise ValueError("SDK export was not found uniquely")
    name, section_id, start = exports[0]
    section = obj.sections[section_id]
    starts = [value for _, sid, value in obj.xdefs.values()
              if sid == section_id and value is not None and value > start]
    end = min(starts, default=len(section.data))
    if section.name != ".text" or start != offset or end - start != row["size"]:
        raise ValueError("SDK export span differs from original object")
    return offset


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--verify", action="store_true")
    group.add_argument("--analysis-root", type=Path, default=ROOT / "../../analysis")
    args = parser.parse_args()
    manifest = load_manifest()
    if args.verify:
        print(f"Validated {len(manifest['functions'])} overlay SDK spans without local inputs.")
    else:
        linked = link_all(args.analysis_root / "retail/extracted")
        print(f"Verified {len(linked)} original-object SDK spans, {sum(map(len, linked.values()))} bytes.")


if __name__ == "__main__":
    main()
