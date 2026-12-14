"""Verify pinned PsyQ object spans placed in retail overlays.

--verify validates metadata and rebuilds SDK C without game or SDK inputs. Local verification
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
from match_sdk import KEEP, compile_sources, rebuild_sources
from match_shared import validate_asm_item
from psyq_lib import parse_lib
from elf32 import read_elf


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


def literal_ranges(binding):
    yield 0, binding.get("verified_size", binding["size"]), binding["target_sha256"]
    for item in binding.get("literal_ranges", []):
        yield item["offset"], item["size"], item["sha256"]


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
            if "bound_offsets" in binding:
                words = binding["bound_offsets"]
                if (name != ".data" or not words or any(type(i) is not int or i & 3 or not 0 <= i < size
                                                        for i in words) or len(set(words)) != len(words)):
                    raise ValueError("Invalid SDK data word bindings")
            if binding["verification"] == "exact_prefix":
                extent = positive(binding["verified_size"])
                if name != ".rdata" or extent >= size:
                    raise ValueError("Invalid verified prefix for SDK section")
                for literal in binding.get("literal_ranges", []):
                    start = positive(literal["offset"])
                    if type(literal["size"]) is not int or literal["size"] <= 0:
                        raise ValueError("Invalid SDK literal length")
                    end = start + literal["size"]
                    fingerprint(literal["sha256"])
                    if start < extent or end > size or offset + end > target["size"]:
                        raise ValueError("Invalid SDK literal range")
                    section_intervals.append((offset + start, offset + ((end + 3) & ~3)))
                    if any(offset + start < high and low < offset + end for low, high in target_intervals):
                        raise ValueError("SDK literal overlaps retained text")
                for table in binding.get("jump_tables", []):
                    start = positive(table["offset"])
                    if type(table["count"]) is not int or not 0 < table["count"] <= 0x7FFF:
                        raise ValueError("Invalid SDK callback table count")
                    end = start + 4 * table["count"]
                    if (end > size or offset + end > number(target["code_start"])
                            or not any(r["module_id"] == module_id and r.get("span_kind") == "registered_successor"
                                       and number(r["object_text_offset"]) == number(table["callback"])
                                       and number(table["callback"]) + r["size"] == number(table["end"])
                                       for r in manifest["functions"])):
                        raise ValueError("Invalid SDK callback table extent")
                    section_intervals.append((offset + start, offset + end))
            else:
                if any(k in binding for k in ("verified_size", "literal_ranges", "jump_tables")):
                    raise ValueError("Only an exact prefix may narrow an SDK section")
                extent = size
            if offset % 4 or offset + extent > target["size"]:
                raise ValueError("SDK section binding exceeds overlay file")
            if extent:
                section_intervals.append((offset, offset + extent))
            if any(offset < end and start < offset + extent for start, end in target_intervals):
                raise ValueError("SDK data binding overlaps retained text")
            if (binding["verification"] != SECTION_STATES[name] and
                    not (name == ".rdata" and binding["verification"] == "exact_prefix")):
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
        if span_kind not in ("export", "object_text_span", "referenced_private_function",
                             "export_with_successor_callback", "called_private_leaf", "export_before_private_leaf",
                             "registered_successor"):
            raise ValueError("Unsupported SDK span kind")
        valid_symbol = (row["symbol"] == ".text" if span_kind in ("object_text_span", "referenced_private_function",
                                                                 "called_private_leaf", "registered_successor")
                        else re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", row["symbol"]))
        if not valid_symbol:
            raise ValueError("Invalid SDK symbol")
        if span_kind == "export_with_successor_callback":
            ev = row["callback_registration"]
            start = number(row["object_text_offset"])
            hi, lo, call = (number(ev[k]) for k in ("hi", "lo", "call"))
            if (set(ev) != {"api", "hi", "lo", "call"} or ev["api"] != "UserFuncOpen"
                    or ev["api"] not in module.get("overlay_external_bindings", {})
                    or (hi | lo | call) & 3 or lo != hi + 4
                    or not start <= hi < lo < call < start + row["size"] - 8):
                raise ValueError("Invalid SDK callback registration evidence")
        if span_kind == "referenced_private_function":
            private_function_evidence(row)
        size = positive(row["size"])
        start, offset = number(row["object_text_offset"]), number(row["target_file_offset"])
        if span_kind == "registered_successor":
            callback_owner(row, manifest)
        if span_kind == "called_private_leaf":
            for key, entry in (("object_call", start), ("native_call", offset)):
                call = number(row[key])
                if call & 3 or not 0 <= call < entry - 4:
                    raise ValueError("Invalid SDK leaf call site")
        if span_kind == "export_before_private_leaf" and not any(
                other["module_id"] == row["module_id"] and other.get("span_kind") == "called_private_leaf"
                and number(other["object_text_offset"]) == start + size
                and number(other["target_file_offset"]) == offset + size for other in manifest["functions"]):
            raise ValueError("SDK export lacks its adjacent private leaf")
        if (start | offset) & 3 or number(row["address"]) != number(module["base_address"]) + offset:
            raise ValueError("SDK unit address differs from placement")
        if target_offset(module, start, size) != offset:
            raise ValueError("SDK unit is outside a complete retained placement")
        fingerprint(row["target_sha256"])
        row_intervals.setdefault(row["target_file"], []).append((offset, offset + size))
        covered[row["module_id"]].append((start, start + size))
    exports = overlay_export_addresses(manifest)
    file_by_id = {ident: value["target_file"] for ident, value in modules.items()}
    file_by_id.update({r["module_id"]: r["target_file"] for r in manifest.get("source_functions", [])})
    for row in manifest.get("source_functions", []):
        name, path = row["name"], row["source_path"]
        file, offset, size = row["target_file"], number(row["target_file_offset"]), positive(row["size"])
        target = files[file]
        pad = row.get("unowned_alignment_pad", {}).get("bytes", 0)
        if path.endswith(".s") or "hand_written_assembly" in row:
            validate_asm_item(row)
        elif not re.fullmatch(r"src/sdk/[A-Za-z_0-9]+\.c", path):
            raise ValueError("Invalid SDK C source path")
        if row["module_id"] in ("MOVIE_LIBMCRD_C", "MOVIE_LIBCARD_C"):
            note = row.get("register_pinned_note")
            if row.get("register_pinned") is not True or not isinstance(note, str) or not note.strip():
                raise ValueError("Missing SDK register-pinning disclosure")
        if (type(pad) is not int or pad not in (0, 4, 8, 12)
                or name in names or not re.fullmatch(r"[A-Za-z_]\w*", name) or row["symbol"] != name
                or not (ROOT / path).is_file()
                or not re.fullmatch(r"LIB[A-Z0-9_]+\.LIB", row["library"]) or not row["source_provenance"]
                or offset % 4 or number(row["address"]) != BASES[file] + offset
                or not number(target["code_start"]) <= offset < offset + size <= number(target["code_end"])):
            raise ValueError("Invalid SDK C overlay ownership or extent")
        fingerprint(row["target_sha256"])
        names.add(name)
        row_intervals.setdefault(file, []).append((offset, offset + size))
        providers = dict(externals)
        providers.update({symbol: addr for (ident, symbol), addr in exports.items()
                          if file_by_id[ident] == file})
        if row["module_id"] in ("MOVIE_LIBMCRD_SOURCE", "MOVIE_LIBMCRD_C"):
            owner = modules["MOVIE_LIBMCRD_EVENTS"]
            sections = owner["section_bindings"]
            leaves = {r["name"]: number(r["address"]) for r in manifest["functions"]
                      if r["module_id"] == owner["id"] and r.get("span_kind") == "called_private_leaf"}
            if (owner["target_file"] != file or owner["library"] != row["library"]
                    or "MOVIE_LIBMCRD_EVENTS_PrivateCardError" not in leaves
                    or "MOVIE_LIBMCRD_EVENTS_PrivateCardPath" not in leaves
                    or not any(a <= 420 and 450 <= a + n for a, n, _ in literal_ranges(sections[".rdata"]))
                    or sections[".bss"]["size"] < 68):
                raise ValueError("Missing LIBMCRD state or busy string")
            providers.update(mcState=BASES[file] + number(sections[".bss"]["target_file_offset"]) + 48,
                             mcBusy=BASES[file] + number(sections[".rdata"]["target_file_offset"]) + 420,
                             mcPath=leaves["MOVIE_LIBMCRD_EVENTS_PrivateCardPath"],
                             mcError=leaves["MOVIE_LIBMCRD_EVENTS_PrivateCardError"])
        for binding, reference in row.get("reference_only", {}).items():
            start = number(reference["target_file_offset"])
            length = positive(reference["size"])
            if (binding in providers or binding not in row["linker_symbols"] or start % 4 or length < 8
                    or not number(target["code_start"]) <= start < start + length <= number(target["code_end"])):
                raise ValueError("Invalid reference-only SDK call target")
            fingerprint(reference["target_sha256"])
            providers[binding] = BASES[file] + start
        for binding, reference in row.get("data_bindings", {}).items():
            providers[binding] = data_binding_address(binding, reference, row, modules, providers, file, target)
        if any(providers.get(k) != number(v) for k, v in row["linker_symbols"].items()):
            raise ValueError("SDK C linker symbol differs from its provider")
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
    for row in manifest["functions"]:
        if row.get("span_kind") != "referenced_private_function":
            continue
        evidence = private_function_evidence(row)
        callers = [candidate for candidate in manifest["functions"]
                   if candidate["module_id"] == row["module_id"]
                   and candidate.get("span_kind", "export") == "export"
                   and candidate["symbol"] == evidence["caller_symbol"]]
        hi, lo, call = (number(evidence[key]) for key in (
            "entry_hi_relocation", "entry_lo_relocation", "registration_relocation"))
        start = number(row["object_text_offset"])
        if (len(callers) != 1 or row["size"] < 24
                or lo != hi + 4 or call != lo + 4
                or number(evidence["previous_return"]) != start - 8
                or number(evidence["own_return"]) != start + row["size"] - 8
                or number(evidence["next_entry"]) != start + row["size"]
                or not number(callers[0]["object_text_offset"]) <= hi < call + 8
                <= number(callers[0]["object_text_offset"]) + callers[0]["size"]
                or evidence["callback_api"] not in modules[row["module_id"]]["external_bindings"]):
            raise ValueError("Private SDK callback lacks a complete retained registration context")
    return manifest


def data_binding_address(binding, reference, row, modules, providers, file, target):
    """Address of an SDK C data symbol: a byte inside a registered module's section binding of the
    same overlay file, or a declared private object of the reconstructed (non-4.4) source object
    that lies outside every registered section binding and outside the overlay code."""
    if binding in providers or binding not in row["linker_symbols"] or not isinstance(reference, dict):
        raise ValueError("Invalid SDK C data binding")
    base = BASES[file]
    bound = [(base + number(b["target_file_offset"]), b["size"]) for m in modules.values()
             if m["target_file"] == file for b in m.get("section_bindings", {}).values()]
    if set(reference) == {"module_id", "section", "offset"}:
        module = modules.get(reference["module_id"])
        offset = reference["offset"]
        if (module is None or module["target_file"] != file or type(offset) is not int
                or reference["section"] not in module.get("section_bindings", {})):
            raise ValueError("Invalid SDK C module data binding")
        section = module["section_bindings"][reference["section"]]
        if not 0 <= offset < section["size"]:
            raise ValueError("SDK C data binding exceeds its module section")
        return base + number(section["target_file_offset"]) + offset
    if set(reference) == {"private", "address", "size"}:
        address, size = number(reference["address"]), reference["size"]
        if (reference["private"] not in (".bss", ".data", ".rdata") or type(size) is not int or size <= 0
                or any(start < address + size and address < start + length for start, length in bound)
                or base + number(target["code_start"]) < address + size
                and address < base + number(target["code_end"])
                or not base <= address < address + size <= base + 0x10000):
            raise ValueError("Invalid private SDK C data object")
        return address
    raise ValueError("Malformed SDK C data binding")


def callback_owner(row, manifest):
    owners = [r for r in manifest["functions"] if r["module_id"] == row["module_id"]
              and r.get("span_kind") == "export_with_successor_callback"
              and number(r["object_text_offset"]) + r["size"] == number(row["object_text_offset"])
              and number(r["target_file_offset"]) + r["size"] == number(row["target_file_offset"])]
    if len(owners) != 1:
        raise ValueError("SDK callback lacks a unique adjacent registering export")
    return owners[0]


def overlay_export_addresses(manifest):
    modules = {module["id"]: module for module in manifest["modules"]}
    exports = {}
    for row in manifest["functions"]:
        if row.get("span_kind", "export") in ("export", "export_with_successor_callback", "export_before_private_leaf"):
            key = (row["module_id"], row["symbol"])
            if key in exports:
                raise ValueError("Overlay SDK export is not unique")
            exports[key] = row
    for row in manifest.get("source_functions", []):
        ident = row["module_id"]
        key = ident, row["symbol"]
        if (not re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", ident) or ident in modules or key in exports
                or any(other_id == ident and other["target_file"] != row["target_file"]
                       for (other_id, _), other in exports.items())):
            raise ValueError("Invalid or overlapping SDK source export")
        exports[key] = row
    for module in manifest["modules"]:
        for name, binding in module.get("overlay_external_bindings", {}).items():
            if (set(binding) != {"module_id", "symbol"} or binding["symbol"] != name
                    or name in module["external_bindings"]):
                raise ValueError("Invalid cross-overlay SDK export binding")
            key = (binding["module_id"], binding["symbol"])
            target = exports.get(key)
            target_module = modules.get(binding["module_id"])
            if target is None or (target_module is None and "source_path" not in target):
                raise ValueError("Cross-overlay SDK binding lacks a registered export")
            if ((target_module is not None and target_module["target_file"] != module["target_file"])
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


def section_address(module, obj, section_id, offset, callback_entries=None):
    section = obj.sections[section_id]
    if section.name in module.get("unreferenced_sections", {}):
        raise ValueError("Retained SDK relocation references an unreferenced section")
    if section.name == ".text":
        if callback_entries and offset in callback_entries:
            return callback_entries[offset]
        return number(module["base_address"]) + target_offset(module, offset)
    binding = module["section_bindings"][section.name]
    valid = 0 <= offset < binding["size"]
    if section.name == ".rdata":
        valid = (any(start <= offset < start + size for start, size, _ in literal_ranges(binding))
                 or any(t["offset"] == offset for t in binding.get("jump_tables", [])))
    if "bound_offsets" in binding:
        valid = offset in binding["bound_offsets"]
    if binding["object_section"] != section_id or not valid:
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


def resolve_expression(expression, module, obj, overlay_exports=None, callback_entries=None):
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
        return section_address(module, obj, section, offset, callback_entries)
    if kind == "secbase":
        return section_address(module, obj, expression[1], 0, callback_entries)
    if kind == ("op", 0x2C):
        left, right = expression[1:]
        if left[0] == "const" and right[0] == "secbase":
            return section_address(module, obj, right[1], left[1], callback_entries)
        return (resolve_expression(left, module, obj, overlay_exports, callback_entries)
                + resolve_expression(right, module, obj, overlay_exports, callback_entries))
    raise ValueError(f"Unsupported SDK relocation expression: {expression!r}")


def verify_object(module, obj, image, overlay_exports=None, callback_entries=None):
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
            value = resolve_expression(expression, module, obj, overlay_exports, callback_entries)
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
        if binding["verification"] in ("exact", "exact_prefix"):
            for start, extent, digest in literal_ranges(binding):
                if any(off < start + extent and start < off + 4 for off, _, _ in section.patches):
                    raise ValueError("Literal SDK section proof contains a relocation")
                offset = number(binding["target_file_offset"]) + start
                actual = image[offset:offset + extent]
                if actual != bytes(section.data[start:start + extent]) or sha(actual) != digest:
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


def all_function_rows(manifest):
    return manifest["functions"] + manifest.get("source_functions", [])


def source_manifest(manifest):
    return {"functions": manifest.get("source_functions", [])}


def rebuild_overlay_sources(manifest):
    return rebuild_sources(source_manifest(manifest), ROOT / "local/build/overlay_sdk_source",
                           "tools/match_overlay_sdk.py")


def compiled_rdata(row):
    elf = read_elf(ROOT / "local/build/overlay_sdk_source" / Path(row["source_path"]).stem / "module.elf")
    return b"".join(section["data"] for section in elf["sections"] if section["name"] in (".rdata", ".rodata"))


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
        callbacks = {}
        for row in manifest["functions"]:
            if row["module_id"] == module["id"] and row.get("span_kind") == "export_with_successor_callback":
                start = verify_export_callback(row, obj, module, image, overlay_exports)
                callbacks[start + row["size"]] = number(row["address"]) + row["size"]
        linked_text = verify_object(module, obj, image, overlay_exports, callbacks)
        for row in manifest["functions"]:
            if row["module_id"] != module["id"]:
                continue
            offset = verify_source_span(row, obj, module, image, manifest)
            data = linked_text[offset:offset + row["size"]]
            if sha(data) != row["target_sha256"]:
                raise ValueError(f"SDK retail span differs: {row['name']}")
            result[row["name"]] = data
    compiled = rebuild_overlay_sources(manifest)
    for row in manifest.get("source_functions", []):
        filename = row["target_file"]
        module = next(m for m in manifest["modules"] if m["target_file"] == filename)
        image = (Path(extracted_root) / filename).read_bytes()
        if sha(image) != module["target_file_sha256"]:
            raise ValueError("Retail SDK C overlay fingerprint differs")
        offset = number(row["target_file_offset"])
        if compiled[row["name"]] != image[offset:offset + row["size"]]:
            raise ValueError("Compiled SDK C differs from its retail overlay")
        switch = None
        if "rdata_address" in row:
            # Only the 51 destinations belong to the table, not the linker's final fill.
            table = compiled_rdata(row)
            start = number(row["rdata_address"]) - BASES[filename]
            size = 51 * 4
            if (row["name"] != "MemCardAcceptCallback" or not 0 <= start <= offset - size
                    or not 0 <= len(table) - size < 16 or any(table[size:])
                    or sha(table[:size]) != row["rdata_sha256"]
                    or image[start:start + size] != table[:size]):
                raise ValueError("Compiled SDK C jump table differs from its retail overlay")
            switch = (offset + 0x38, [word - BASES[filename] for word, in struct.iter_unpack("<I", table[:size])])
        if row["module_id"] in ("MOVIE_LIBMCRD_C", "MOVIE_LIBCARD_C", "MOVIE_LIBCARD_ASM"):
            verify_private_cfg(image, offset, offset + row["size"],
                               lambda pc, word: 0x80000000 + ((word & 0x03FFFFFF) << 2) - BASES[filename],
                               signed_branches=True, switch=switch)
        if row["module_id"] == "MOVIE_LIBMCRD_SOURCE":
            owner = next(m for m in manifest["modules"] if m["id"] == "MOVIE_LIBMCRD_EVENTS")
            obj = original_object(owner, lib_dir)
            sid, start, end = original_export(obj, row["symbol"])
            text = obj.sections[sid]
            if row["symbol"] == "MemCardCreateFile":
                successor = (row["module_id"], "MemCardFormat")
                witness = (("op", 0x2C), ("const", 0x1B3C), ("secbase", sid))
                if (not any(r["module_id"] == owner["id"] and r.get("symbol") == "MemCardSync"
                            and number(r["target_file_offset"]) + r["size"] == offset
                            for r in manifest["functions"])
                        or (0x1574, 0x4A, witness) not in text.patches
                        or struct.unpack_from("<I", image, offset + 0x68)[0]
                        != 0x0C000000 | ((number(row["linker_symbols"]["mcPath"]) >> 2) & 0x03FFFFFF)):
                    raise ValueError("Missing MemCardSync boundary or CreateFile path call")
            elif row["symbol"] == "MemCardFormat":
                successor = (owner["id"], "MemCardUnformat")
                witness = ("sym", next((k for k, v in obj.xrefs.items() if v == "_card_format"), None))
            else:
                raise ValueError("Unknown LIBMCRD C export")
            if (not any(start <= site < end and kind == 0x4A and expr == witness
                        for site, kind, expr in text.patches)
                    or struct.unpack_from("<I", image, offset - 8)[0] != 0x03E00008
                    or offset + row["size"] != overlay_exports[successor] - BASES[filename]):
                raise ValueError("Missing LIBMCRD export witness or neighboring boundary")
            verify_private_cfg(image, offset, offset + row["size"],
                               lambda pc, word: 0x80000000 + ((word & 0x03FFFFFF) << 2) - BASES[filename])
        for target in row.get("reference_only", {}).values():
            pc = number(target["target_file_offset"])
            size = target["size"]
            if (sha(image[pc:pc + size]) != target["target_sha256"]
                    or struct.unpack_from("<I", image, pc + size - 8)[0] != 0x03E00008):
                raise ValueError("Reference-only SDK callee differs from retail")
        result[row["name"]] = compiled[row["name"]]
    return result


def private_function_evidence(row):
    evidence = row.get("private_function_evidence", {})
    names = {"caller_symbol", "callback_api", "next_entry_caller_symbol"}
    offsets = {"entry_hi_relocation", "entry_lo_relocation", "registration_relocation",
               "previous_return", "own_return", "next_entry", "next_entry_relocation"}
    if (set(evidence) != names | offsets | {"callback_slot"}
            or any(not isinstance(evidence[name], str) or not re.fullmatch(
                r"[A-Za-z_][A-Za-z_0-9]*", evidence[name]) for name in names)
            or evidence["callback_api"] != "VSyncCallbacks"
            or type(evidence["callback_slot"]) is not int or evidence["callback_slot"] != 7):
        raise ValueError("Invalid private SDK callback evidence")
    for key in offsets:
        if number(evidence[key]) % 4:
            raise ValueError("Unaligned private SDK callback evidence")
    return evidence


def original_export(obj, name):
    found = [(sid, off) for symbol, sid, off in obj.xdefs.values() if symbol == name]
    if len(found) != 1:
        raise ValueError("Private callback witness lacks an original named export")
    sid, start = found[0]
    if start is None or obj.sections[sid].name != ".text":
        raise ValueError("Private callback witness is not original text")
    end = min((off for _, section, off in obj.xdefs.values()
               if section == sid and off is not None and off > start),
              default=len(obj.sections[sid].data))
    return sid, start, end


def native_code_bounds(target_file):
    scope = json.loads((ROOT / "config/overlay_code_scope.json").read_text())
    row = next(row for row in scope["overlays"] if row["file"] == target_file)
    return number(row["code_start"]), number(row["code_end"])


def source_direct_target(obj, section, offset, word):
    """Resolve original section-relative direct targets without borrowing ROM operands."""
    patches = [(kind, expr) for off, kind, expr in section.patches if off == offset]
    if not patches:
        return (word & 0x03FFFFFF) << 2
    if len(patches) != 1 or patches[0][0] != 0x4A:
        raise ValueError("Ambiguous original SDK direct relocation")

    def term(expr):
        if not isinstance(expr, tuple) or len(expr) < 2:
            raise ValueError("Malformed original SDK target expression")
        if expr[0] == ("op", 0x2C) and len(expr) == 3:
            left, right = term(expr[1]), term(expr[2])
            return None if left is None or right is None else left + right
        if len(expr) != 2 or type(expr[1]) is not int:
            raise ValueError("Malformed original SDK target term")
        if expr[0] == "const":
            return expr[1]
        if expr[0] == "secbase":
            if expr[1] not in obj.sections:
                raise ValueError("Unknown original SDK target section")
            return 0 if obj.sections[expr[1]] is section else None
        if expr[0] == "sym":
            if expr[1] in obj.xrefs:
                return None
            if expr[1] in obj.xdefs:
                _, sid, value = obj.xdefs[expr[1]]
                return value if obj.sections[sid] is section else None
        raise ValueError("Unsupported original SDK target expression")
    return term(patches[0][1])


def direct_control(word, offset, jump_target):
    opcode = word >> 26
    if opcode in (2, 3):
        return ("jump" if opcode == 2 else "call"), jump_target(offset, word)
    if opcode in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (
            opcode in (16, 17, 18, 19) and (word >> 21) & 31 == 8):
        displacement = (word & 0xFFFF) - (0x10000 if word & 0x8000 else 0)
        return "branch", offset + 4 + displacement * 4
    return None, None


def verify_private_cfg(data, start, end, jump_target, *, signed_branches=False, switch=None):
    """Accept complete ordinary leaf/calling CFGs, including every real delay slot."""
    def word(offset):
        return struct.unpack_from("<I", data, offset)[0]

    def simple(value):
        opcode, function = value >> 26, value & 63
        return (opcode in (8, 9, 10, 11, 12, 13, 14, 15, 32, 33, 34, 35, 36, 37,
                           38, 40, 41, 42, 43, 46)
                or opcode == 0 and function in (0, 2, 3, 4, 6, 7, 16, 18, 24, 25,
                                                26, 27, 32, 33, 34, 35, 36, 37, 38,
                                                39, 42, 43))

    controls, delays = {}, set()
    for offset in range(start, end, 4):
        value = word(offset)
        kind, target = direct_control(value, offset, jump_target)
        opcode = value >> 26
        rt = (value >> 16) & 31
        signed = ((value >> 21) & 31) != 0 and (
            (opcode == 1 and rt in (0, 1)) or (opcode in (6, 7) and rt == 0))
        if kind == "branch" and opcode not in (4, 5) and not (signed_branches and signed):
            raise ValueError("Unsupported private SDK conditional control")
        if value >> 26 == 0 and value & 63 in (8, 9):
            if value == 0x03E00008 and offset == end - 8:
                kind = "return"
            elif switch and offset == switch[0] and value == 0x00400008:
                kind = "switch"
            elif value & 63 == 9 and (value >> 11) & 31 == 31 and not value & 0x7C0:
                kind = "call"
            else:
                raise ValueError("Unsupported private SDK indirect control")
        if kind:
            if offset + 4 >= end or not simple(word(offset + 4)):
                raise ValueError("Private SDK control has an invalid delay slot")
            controls[offset] = kind, target
            delays.add(offset + 4)
        elif not simple(value):
            raise ValueError("Unsupported private SDK instruction")
    for offset, (kind, target) in controls.items():
        if kind in ("branch", "jump") and (target is None or not start <= target < end
                                            or target in delays):
            raise ValueError("Private SDK routine escapes its complete extent")
        if kind == "call" and target is not None and start <= target < end:
            raise ValueError("Private SDK routine contains an interior direct call")
    pending, reached = [start], set()
    while pending:
        offset = pending.pop()
        if offset in reached:
            continue
        if not start <= offset < end or offset in delays:
            raise ValueError("Private SDK CFG leaves its complete extent")
        reached.add(offset)
        if offset not in controls:
            pending.append(offset + 4)
            continue
        kind, target = controls[offset]
        reached.add(offset + 4)
        if kind == "return":
            continue
        if kind == "switch":
            pending.extend(switch[1])
            continue
        same_registers = ((word(offset) >> 21) & 31) == ((word(offset) >> 16) & 31)
        always = kind == "branch" and same_registers and word(offset) >> 26 == 4
        never = kind == "branch" and same_registers and word(offset) >> 26 == 5
        if kind in ("branch", "jump") and not never:
            pending.append(target)
        if kind != "jump" and not always:
            pending.append(offset + 8)
    if len(reached) * 4 != end - start:
        raise ValueError("Private SDK span contains unreachable instructions or padding")


def verify_referenced_private_function(row, obj, module, image, manifest):
    evidence = private_function_evidence(row)
    start, end = number(row["object_text_offset"]), number(row["object_text_offset"]) + row["size"]
    sid, caller_start, caller_end = original_export(obj, evidence["caller_symbol"])
    text = obj.sections[sid]
    callers = [r for r in manifest["functions"] if r["module_id"] == module["id"]
               and r.get("span_kind", "export") == "export" and r["symbol"] == evidence["caller_symbol"]]
    if len(callers) != 1 or verify_source_span(callers[0], obj) != caller_start:
        raise ValueError("Private callback lacks a retained complete original caller")
    if (start < 8 or end + 4 > len(text.data) or row["symbol"] != ".text"
            or any(section == sid and offset is not None and start <= offset < end
                   for _, section, offset in obj.xdefs.values())
            or number(evidence["previous_return"]) != start - 8
            or number(evidence["own_return"]) != end - 8
            or number(evidence["next_entry"]) != end):
        raise ValueError("Private SDK extent or boundary evidence differs")

    def word(offset):
        return struct.unpack_from("<I", text.data, offset)[0]

    def patch_at(offset, kind, expression):
        if [(k, expr) for off, k, expr in text.patches if off == offset] != [(kind, expression)]:
            raise ValueError("Original private SDK relocation witness differs")

    hi, lo, call = (number(evidence[key]) for key in (
        "entry_hi_relocation", "entry_lo_relocation", "registration_relocation"))
    entry_expression = (("op", 0x2C), ("const", start), ("secbase", sid))
    if (not caller_start <= hi < call + 8 <= caller_end or lo != hi + 4 or call != lo + 4
            or word(hi) & 0xFFFF0000 != 0x3C050000
            or word(lo) & 0xFFFF0000 != 0x24A50000 or word(call) >> 26 != 3
            or word(call + 4) != 0x24040007
            or any(off == call + 4 for off, _, _ in text.patches)):
        raise ValueError("Private SDK callback registration context differs")
    patch_at(hi, 0x52, entry_expression)
    patch_at(lo, 0x54, entry_expression)
    api = [key for key, name in obj.xrefs.items() if name == evidence["callback_api"]]
    if len(api) != 1 or evidence["callback_api"] not in module["external_bindings"]:
        raise ValueError("Private SDK callback API lacks a canonical binding")
    patch_at(call, 0x4A, ("sym", api[0]))
    next_sid, next_caller_start, next_caller_end = original_export(obj, evidence["next_entry_caller_symbol"])
    witness = number(evidence["next_entry_relocation"])
    if next_sid != sid or not next_caller_start <= witness < next_caller_end or word(witness) >> 26 != 3:
        raise ValueError("Private SDK next entry lacks an original call witness")
    patch_at(witness, 0x4A, (("op", 0x2C), ("const", end), ("secbase", sid)))
    frame = -(word(start) & 0xFFFF) + 0x10000
    if (word(start) & 0xFFFF0000 != 0x27BD0000 or not 16 <= frame <= 0x7FFF or frame % 8
            or word(start + 4) != 0xAFBF0000 | (frame - 8)
            or word(end - 16) != 0x8FBF0000 | (frame - 8)
            or word(end - 12) != 0x27BD0000 | frame
            or word(start - 8) != 0x03E00008
            or word(end - 8) != 0x03E00008 or word(end - 4) != 0):
        raise ValueError("Private SDK routine lacks complete native-style boundaries")
    offset = number(row["target_file_offset"])
    low, high = native_code_bounds(module["target_file"])
    if not low + 8 <= offset < offset + row["size"] + 4 <= high:
        raise ValueError("Private SDK boundary lies outside native code")
    if (any(start - 8 <= off < start for off, _, _ in text.patches)
            or image[offset - 8:offset] != bytes(text.data[start - 8:start])
            or image[offset + row["size"]:offset + row["size"] + 4] != bytes(text.data[end:end + 4])):
        raise ValueError("Private SDK neighboring native boundaries differ")
    verify_paired_cfg(obj, text, module, image, start, end, offset, low, high)
    return start


def verify_paired_cfg(obj, text, module, image, start, end, offset, low, high, *, signed=False, switch=None):
    source_target = lambda pc, value: source_direct_target(obj, text, pc, value)
    base = number(module["base_address"])
    native_target = lambda pc, value: (((base + pc + 4) & 0xF0000000) | ((value & 0x03FFFFFF) << 2)) - base
    native_end = offset + end - start
    native_switch = None
    if switch:
        slide = offset - start
        native_switch = switch[0] + slide, [target + slide for target in switch[1]]
    verify_private_cfg(text.data, start, end, source_target, signed_branches=signed, switch=switch)
    verify_private_cfg(image, offset, native_end, native_target, signed_branches=signed, switch=native_switch)
    for data, scan_start, scan_end, left, right, target in (
            (text.data, 0, len(text.data), start, end, source_target),
            (image, low, high, offset, native_end, native_target)):
        for pc in range(scan_start, scan_end, 4):
            if left <= pc < right:
                continue
            kind, address = direct_control(struct.unpack_from("<I", data, pc)[0], pc, target)
            if address is not None and left <= address < right and (kind != "call" or address != left):
                raise ValueError("Outside SDK control enters a private routine interior")


def verify_card_tail(row, obj, module, image):
    text = next(section for section in obj.sections.values() if section.name == ".text")
    start = number(row["object_text_offset"])
    end = start + row["size"]
    offset = number(row["target_file_offset"])
    low, high = native_code_bounds(module["target_file"])
    if (not 8 <= start < end <= len(text.data) or not low + 8 <= offset < offset + row["size"] <= high
            or any(struct.unpack_from("<I", data, entry - 8)[0] != 0x03E00008
                   for data, entry in ((text.data, start), (image, offset)))
            or any(sid == text.id and value is not None and start < value < end
                   for _, sid, value in obj.xdefs.values())):
        raise ValueError("Invalid card routine boundaries")
    if row["span_kind"] == "called_private_leaf":
        site, native = number(row["object_call"]), number(row["native_call"])
        expected = (("op", 0x2C), ("const", start), ("secbase", text.id))
        if (any(sid == text.id and value == start for _, sid, value in obj.xdefs.values())
                or not low <= native < high - 4
                or [(k, e) for off, k, e in text.patches if off == site] != [(0x4A, expected)]
                or struct.unpack_from("<I", text.data, site)[0] >> 26 != 3
                or struct.unpack_from("<I", image, native)[0] != 0x0C000000 | ((number(row["address"]) >> 2) & 0x03FFFFFF)):
            raise ValueError("Missing private card leaf call witness")
    elif original_export(obj, row["symbol"])[:2] != (text.id, start):
        raise ValueError("Card export entry differs")
    verify_paired_cfg(obj, text, module, image, start, end, offset, low, high, signed=True)
    return start


def verify_export_callback(row, obj, module, image, exports):
    """Prove a named export ends at its separately bounded callback."""
    sid, start, export_end = original_export(obj, row["symbol"])
    size, base = row["size"], number(module["base_address"])
    end, pc = start + size, number(row["target_file_offset"])
    text = obj.sections[sid]
    ev = row["callback_registration"]
    hi, lo, call = (number(ev[k]) for k in ("hi", "lo", "call"))
    if (start != number(row["object_text_offset"]) or not (lo == hi + 4 and start <= hi < lo < call < end - 4)
            or end + 4 > export_end or pc + size + 4 > len(image)):
        raise ValueError("Invalid SDK registration or export bounds")
    relocs = {off: (kind, expr) for off, kind, expr in text.patches}
    expr = (("op", 0x2C), ("const", end), ("secbase", sid))
    if relocs.get(hi) != (0x52, expr) or relocs.get(lo) != (0x54, expr):
        raise ValueError("SDK export does not materialize its successor callback")
    kind, dest = relocs.get(call, (None, ()))
    binding = module["overlay_external_bindings"].get(ev["api"])
    if (kind != 0x4A or dest[:1] != ("sym",) or obj.xrefs.get(dest[1]) != ev["api"]
            or binding is None or (binding["module_id"], ev["api"]) not in exports):
        raise ValueError("SDK export does not call its registered callback API")

    def word(data, off):
        return struct.unpack_from("<I", data, off)[0]

    target = base + pc + size
    for data, at, slide in ((text.data, start, 0), (image, pc, pc - start)):
        if (word(data, hi + slide) >> 16 != 0x3C04 or word(data, lo + slide) >> 16 != 0x2484
                or word(data, call + slide) >> 26 != 3
                or word(data, at + size - 8) != 0x03E00008
                or word(data, at + size) >> 16 != 0x27BD or not word(data, at + size) & 0x8000):
            raise ValueError("Invalid SDK registration or following callback entry")
        # Only stores or immediate writes to other registers may intervene
        # between materializing a0 and passing it to the registration API.
        for off in range(lo + 4, call + 8, 4):
            if off == call:
                continue
            ins = word(data, off + slide)
            op, rt = ins >> 26, (ins >> 16) & 31
            if op not in (40, 41, 43) and not (op == 9 and rt != 4):
                raise ValueError("SDK registration does not preserve the callback argument")
    if ((word(image, hi + pc - start) & 0xFFFF) != (target + 0x8000) >> 16
            or (word(image, lo + pc - start) & 0xFFFF) != target & 0xFFFF
            or (word(image, call + pc - start) & 0x03FFFFFF) << 2
            != exports[(binding["module_id"], ev["api"])] & 0x0FFFFFFF):
        raise ValueError("Retail SDK registration binds a different callback or API")
    verify_private_cfg(text.data, start, end, lambda off, w: source_direct_target(obj, text, off, w),
                       signed_branches=True)
    verify_private_cfg(image, pc, pc + size,
                       lambda off, w: (((base + off + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)) - base,
                       signed_branches=True)
    return start


def verify_callback_switch(obj, module, image, text, table):
    binding = module["section_bindings"][".rdata"]
    section = obj.sections[binding["object_section"]]
    start, end = number(table["callback"]), number(table["end"])
    index, count = table["offset"], table["count"]
    expression = (("op", 0x2C), ("const", index), ("secbase", section.id))
    sites = [(off, kind) for off, kind, expr in text.patches if start <= off < end and expr == expression]
    if len(sites) != 2 or sites[0][1] != 0x52 or sites[1] != (sites[0][0] + 8, 0x54):
        raise ValueError("Unbound SDK switch lookup")
    hi = sites[0][0]
    if not start + 12 <= hi < end - 16:
        raise ValueError("SDK switch lookup outside callback")
    bound, branch, shift, upper, add, load, delay, jump = struct.unpack_from("<8I", text.data, hi - 12)
    if (bound != 0x2C620000 | count or branch >> 16 != 0x1040
            or shift != 0x00031080 or upper >> 16 != 0x3C01 or add != 0x00220821
            or load >> 16 != 0x8C22 or delay or jump != 0x00400008):
        raise ValueError("Invalid SDK switch bounds or lookup")
    entries = sorted((off, kind, expr) for off, kind, expr in section.patches
                     if index <= off < index + count * 4)
    if len(entries) != count:
        raise ValueError("Incomplete SDK switch table")
    targets = []
    for i, (off, kind, expr) in enumerate(entries):
        if (off != index + 4 * i or kind != 0x10 or len(expr) != 3 or expr[0] != ("op", 0x2C)
                or expr[1][0] != "const" or expr[2] != ("secbase", text.id)
                or not start <= expr[1][1] < end or expr[1][1] & 3):
            raise ValueError("Invalid SDK switch destination")
        address = resolve_expression(expr, module, obj)
        if struct.unpack_from("<I", image, number(binding["target_file_offset"]) + off)[0] != address:
            raise ValueError("Retail SDK switch destination differs")
        targets.append(expr[1][1])
    return hi + 16, targets


def verify_source_span(row, obj, module=None, image=None, manifest=None):
    offset = number(row["object_text_offset"])
    if row.get("span_kind") == "registered_successor":
        owner = callback_owner(row, manifest)
        sid, _, end = original_export(obj, owner["symbol"])
        if offset + row["size"] != end:
            raise ValueError("SDK callback does not reach the next named export")
        text = obj.sections[sid]
        tables = module["section_bindings"][".rdata"].get("jump_tables", [])
        switches = [verify_callback_switch(obj, module, image, text, t) for t in tables
                    if number(t["callback"]) == offset]
        if len(switches) > 1:
            raise ValueError("Ambiguous SDK callback switch")
        verify_paired_cfg(obj, text, module, image, offset, end, number(row["target_file_offset"]),
                          *native_code_bounds(module["target_file"]), signed=True,
                          switch=switches[0] if switches else None)
        return offset
    if row.get("span_kind") in ("called_private_leaf", "export_before_private_leaf"):
        return verify_card_tail(row, obj, module, image)
    if row.get("span_kind") == "export_with_successor_callback":
        return verify_export_callback(row, obj, module, image, overlay_export_addresses(manifest))
    if row.get("span_kind") == "referenced_private_function":
        if module is None or image is None or manifest is None:
            raise ValueError("Private SDK proof requires original-object and native context")
        return verify_referenced_private_function(row, obj, module, image, manifest)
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
    group.add_argument("--source-worker", action="store_true", help=argparse.SUPPRESS)
    group.add_argument("--analysis-root", type=Path, default=ROOT / "../../analysis")
    args = parser.parse_args()
    manifest = load_manifest()
    if args.source_worker:
        compile_sources(source_manifest(manifest), ROOT / "local/build/overlay_sdk_source")
        return
    if args.verify:
        rebuild_overlay_sources(manifest)
        print(f"Validated {len(manifest['functions'])} original-object spans and rebuilt "
              f"{len(manifest.get('source_functions', []))} overlay SDK C routines.")
    else:
        linked = link_all(args.analysis_root / "retail/extracted")
        print(f"Verified {len(linked)} overlay SDK routines, {sum(map(len, linked.values()))} bytes.")


if __name__ == "__main__":
    main()
