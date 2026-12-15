import hashlib
import json
import struct
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional/tools"))
import pal_link as pal


class RegionalLink(unittest.TestCase):
    def test_title_callback_needs_both_source_offset_and_regional_export(self):
        label = "title2_07DAC"
        address = 0x801507D8 + 0x7D8C
        owner = pal.joint.Object(None, ".data", 0, 4, [], {"D_8015CCE4": 0}, {label: address})
        entry = pal.joint.Object(None, ".text", address, 8, [dict(function="leave", address=address)],
                                 {"leave": address}, {})
        callbacks = pal.joint.title_leave.mode_callbacks
        self.assertEqual(callbacks([owner, entry], offsets={address: 0x7DAC}), {label: "leave"})
        with self.assertRaisesRegex(ValueError, "callback label"):
            callbacks([owner, entry], offsets={address: 0x7D8C})
        entry.exports["leave"] += 4
        with self.assertRaises(ValueError):
            callbacks([owner, entry], offsets={address: 0x7DAC})

    def test_menu_tables_require_both_named_owners_and_exclude_gap(self):
        def owner(symbol, address):
            return dict(name=symbol, symbol=symbol, address=address, size=100,
                        target_sha256=hashlib.sha256(bytes(100)).hexdigest())

        first = owner("jtbl_8010D370", 256)
        second = owner("jtbl_8010D3D8", 360)
        for gap in (bytes(4), b"oops"):
            payload = bytes(100) + gap + bytes(100)
            table = pal.joint.Table(256, 204, first, hashlib.sha256(payload).hexdigest(), second)
            sections = {256: {"data": payload}}
            if any(gap):
                with self.assertRaisesRegex(ValueError, "paired menu"):
                    list(pal.joint.complete_tables([table], sections, regional=True))
            else:
                self.assertEqual(list(pal.joint.complete_tables([table], sections, regional=True)),
                                 [first["name"], second["name"]])
                with self.assertRaisesRegex(ValueError, "US menu"):
                    list(pal.joint.complete_tables([table], sections))

    def test_stream_callback_rejects_stale_data_spelling_and_non_gp_reference(self):
        alias = "sf3_file_error_callback"
        owner = "D_80121B48"
        data = pal.joint.Object(None, ".sdata", 64, 12, [dict(symbol=owner, size=4, address=68)],
                                {"palGpAfterStreaming": 64, owner: 68, alias: 72}, {})
        caller = pal.joint.Object(None, ".text", 4, 16, [], {}, {alias: 72})
        elf = {"symbols": [{"name": alias, "section": 0}]}
        with patch.object(pal.joint, "read_elf", return_value=elf), \
                patch.object(pal.joint.main_roles, "relocations") as relocations:
            relocations.return_value = [(".rel.text", 0, 7, alias)]
            with self.assertRaisesRegex(ValueError, "file state"):
                list(pal.stream_roles([caller, data], None))
            caller.imports[alias] = 68
            relocations.return_value = [(".rel.text", 0, 4, alias)]
            with self.assertRaisesRegex(ValueError, "file state"):
                list(pal.stream_roles([caller, data], None))

    def test_startup_flag_follows_inserted_counter_and_precedes_heap_words(self):
        def data(name, address, size):
            unit = dict(symbol=name, kind="data", address=address, size=size)
            return pal.joint.Object(None, ".data", address, size, [unit], {name: address}, {})

        dma = data("CD_read_dma_mode", 0x1000, 272)
        dma.exports["snConstructed"] = 0x1000 + 236
        objects = [dma, data("D_8011FC70", 0x1110, 4), data("D_8011FC74", 0x1114, 28),
                   data("D_801221D4", 0x1FFC, 4)]
        version = {"startup_bss": {"start": "0x2000"}}
        objects[1] = data("D_8011FC70", 0x10F0, 4)
        with self.assertRaisesRegex(ValueError, "SNMAIN storage"):
            pal.startup_bounds(version, objects)
        objects[1] = data("D_8011FC70", 0x1110, 4)
        bounds = pal.startup_bounds(version, objects)
        self.assertEqual(dma.exports["snConstructed"], 0x110C)
        self.assertEqual(bounds["snCtors"][0], 0x2000)

    def test_relocated_boulder_requires_both_init_and_correct_mission(self):
        def obj(start, name, imports):
            return pal.joint.Object(None, ".text", start, 4, [], {name: start}, imports)

        main = [obj(8, "gDispatchFunctions", {"D_80150998": 128})]
        init = [obj(32, "LevelCreateGOBJ", {"gDispatchFunctions": 8})]
        africa = [obj(128, pal.joint.BOULDER, {"LevelCreateGOBJ": 32, "_gp": 96})]
        options = dict(gp=96, boulder=128, init_storage={})
        self.assertEqual(pal.joint.init_imports(main, init, {}, {}, africa, **options),
                         {"D_80150998": 128})
        self.assertFalse(pal.joint.init_imports(main, [], {}, {}, africa, **options))
        self.assertFalse(pal.joint.init_imports(main, init, {}, {}, arena1=africa, **options))
        self.assertFalse(pal.joint.init_imports(main, init, {}, {}, africa, gp=96))

    def test_relocated_arena_damage_requires_final_bank_export(self):
        role = pal.arena.DAMAGE
        entries = {**pal.arena.ENTRIES, role: 128}
        self.assertFalse(pal.arena.imports({role: pal.arena.ENTRIES[role]}, entries=entries))
        edges = pal.arena.imports({role: 128}, entries=entries)
        self.assertEqual(edges, {role: 128})
        with self.assertRaisesRegex(ValueError, "final ARENA1"):
            pal.arena.verify_final(edges, {role: 132}, entries=entries)

    def test_texture_archives_reject_nonzero_sector_padding(self):
        image = bytearray()
        ends = []
        for count, names, data, first, pad in ((97, 412, 1496, b"AMGA.TIM", 4),
                                               (118, 496, 1872, b"90SIDE.TIM", 0),
                                               (8, 56, 140, b"BEEPSX.VB", 0)):
            block = bytearray(data + count * 4 + pad)
            struct.pack_into("<4I", block, 4, count, 20, names, data)
            struct.pack_into(f"<{count+1}I", block, 20, *range(0, 4 * (count + 1), 4))
            labels = first + b"\0x" * (count - 1)
            block[names:names + len(labels)] = labels
            image.extend(block)
            ends.append(len(image))
        bounds = pal.texture_boundaries(0, image + bytes(8), 0)
        self.assertEqual(bounds["sf_hog_base_801AB4A0"][0], ends[1])
        with self.assertRaisesRegex(ValueError, "XLOAD padding"):
            pal.texture_boundaries(0, image + b"\1", 0)

    def test_private_archive_rejects_public_replay_and_wrong_german_extent(self):
        version, = pal.report.select(["SCES_036.99_MAIN"])
        skips = pal.report.exclusions(version)
        with self.assertRaisesRegex(ValueError, "private executable"):
            pal.private_archive(version, None, skips)
        end = pal.regional_sdk.sdk_address(version, 0x800F2980)
        with self.assertRaisesRegex(ValueError, "CAS/XA extent"):
            pal.private_archive(version, b"", [(end - 182296, end)])

    def test_level_data_rejects_relocations_against_the_nominal_base(self):
        row = dict(name="level", address="0x1008", file_offset="0x8", symbols={"entry": "0x100C"})
        elf = dict(sections=[dict(type=9, size=8)])
        obj = pal.joint.Object(None, ".data", 0x2008, 8, [], {"entry": 0x200C}, {})
        with patch.object(pal.joint, "read_elf", return_value=elf), patch.object(
                pal.joint, "candidate", return_value=obj):
            with self.assertRaisesRegex(ValueError, "level data relocation"):
                pal.level_data(None, row, {}, 0x2000)
            elf["sections"].clear()
            self.assertIs(pal.level_data(None, row, {}, 0x2000), obj)
            with self.assertRaisesRegex(ValueError, "level data exports"):
                pal.level_data(None, row, {}, 0x1000)

    def test_glass_slot_stays_in_assembly_but_out_of_credited_units(self):
        units = [dict(function="ParticleUpdateGlass", address=0x1000, size=80),
                 dict(function="ParticleUpdateGlassReturn", address=0x10B0, size=16)]
        slot = "ParticleTransformWorldToScreen"
        elf = dict(symbols=[dict(name=slot, type=1, value=80, size=96, section=1)],
                   sections=[{}, dict(name=".text", data=bytes(192))])
        obj = pal.joint.Object(None, ".text", 0x1000, 192, [], {slot: 0x1050}, {})
        with patch.object(pal.joint, "read_elf", return_value=elf), patch.object(
                pal.joint, "candidate", return_value=obj):
            linked = pal.glass_input(None, units, {}, [(0x1050, 0x10B0)])
            self.assertEqual(sum(u["size"] for u in linked.units), 96)
            with self.assertRaisesRegex(ValueError, "code spans"):
                pal.glass_input(None, units, {}, [])
            elf["symbols"][0]["type"] = 2
            with self.assertRaisesRegex(ValueError, "particle storage"):
                pal.glass_input(None, units, {}, [(0x1050, 0x10B0)])

    def test_relocated_ram_label_requires_the_pal_storage_address(self):
        name = "GsWSMATRIX"
        old, size = pal.joint.RUNTIME[name]
        runtime = {name: (old + 0x128, size)}
        label = f"ram_{old:08X}"
        caller = pal.joint.Object(None, ".text", 0, 4, [], {}, {label: old + 0x128})
        self.assertEqual(pal.main_views([caller], runtime)[label], name)
        caller.imports[label] = old
        self.assertNotIn(label, pal.main_views([caller], runtime))

    def test_localized_atlas_replaces_only_the_english_button_view(self):
        owner = pal.joint.Object(None, ".rodata", 32, 144, [],
                                 {"palAccentCoords": 32, "palAtlasParams": 124}, {})
        aliases = pal.main_views([owner])
        self.assertEqual(aliases["palExtendedGlyphs"], "palAccentCoords")
        self.assertEqual(aliases["mButtonCoords"], "palAtlasParams")
        self.assertEqual(pal.main_views([])["mButtonCoords"], "D_8010DA60")

    def test_english_timer_at_us_parachute_address_is_not_a_collision(self):
        module, = [m for m in pal.report.bnr_modules() if m["id"] == "OBJ_PARA"]
        shift = int(pal.report.select(["SCES_036.97_MAIN"])[0]["startup_bss"]["start"], 16) - 0x801221D8
        timer = pal.joint.RUNTIME["gCounterCallbackList"][0] + shift
        main = {"gCounterCallbackList": timer}
        aliases = pal.link_bnr.para_lists(module, main, shift)
        self.assertEqual(aliases["gCounterCallbackList"], "paraAvailable")
        main["gCounterCallbackList"] = pal.joint.RUNTIME["paraActive"][0] + shift
        with self.assertRaisesRegex(ValueError, "timer callbacks"):
            pal.link_bnr.para_lists(module, main, shift)

    def test_inherited_bank_is_rejected_before_linking(self):
        module, = [m for m in pal.report.bnr_modules() if m["id"] == "OBJ_SCEN"]
        with self.assertRaisesRegex(ValueError, "Inherited SCEN"):
            pal.link_bnr.link_banks({}, None, {}, {}, [module], [])

    def test_switch_checks_local_targets_and_ignores_assembler_fill(self):
        obj = {"symbols": [dict(type=3, section=0)], "sections": [
            dict(name=".text"), dict(name=".rodata", data=struct.pack("<4I", 4, 0, 0, 0)),
            dict(name=".rel.rodata", data=struct.pack("<4I", 0, 2, 4, 2))]}
        units = [dict(name="switch", address=0x1000, size=8)]
        image = struct.pack("<2I", 0x1004, 0x1000)
        owner = dict(name="data", address=0x2000, size=8, target_sha256=pal.mr.sha(image))
        table, pool = pal.rodata(obj, 0x2000, units, [owner], image, 0x2000, {})
        self.assertIsNone(pool)
        self.assertEqual(table.size, 8)
        self.assertEqual(list(pal.joint.complete_tables([table], {0x2000: {"data": image}})), ["data"])
        with self.assertRaisesRegex(ValueError, "switch entry"):
            pal.rodata(obj, 0x2000, units, [owner], image[::-1], 0x2000, {})

    def test_model_switch_keeps_path_owned_by_its_original_declaration(self):
        literal = b"\\%s\\NPC.HOG;1\0\0\0"
        target = struct.pack("<7I", *range(0x1000, 0x101C, 4))
        refs = b"".join(struct.pack("<II", off, 2) for off in range(16, 44, 4))
        obj = {"symbols": [dict(type=3, section=0)], "sections": [
            dict(name=".text"), dict(name=".rodata", data=literal + struct.pack("<7I", *range(0, 28, 4)) + bytes(4)),
            dict(name=".rel.rodata", data=refs)]}
        units = [dict(name="core/ssModelOp", function="ssModelOp", address=0x1000, size=952)]
        path = dict(symbol="D_8010E170", address=0x2000, size=16, target_sha256=pal.mr.sha(literal))
        owner = dict(symbol="jtbl_8010E180", address=0x2010, size=28, target_sha256=pal.mr.sha(target))
        table, _ = pal.rodata(obj, 0x2000, units, [path, owner], literal + target, 0x2000, {})
        self.assertIs(table.path_owner, path)
        self.assertIs(table.owner, owner)
        self.assertEqual((table.start, table.size), (0x2010, 28))
        with self.assertRaisesRegex(ValueError, "switch prefix"):
            pal.rodata(obj, 0x2000, units, [path, owner], bytes(16) + target, 0x2000, {})

    def test_pool_cannot_span_two_separate_data_owners(self):
        obj = {"sections": [dict(name=".rodata", data=bytes(16))]}
        owners = [dict(address=a, symbol=str(a), size=8) for a in (32, 40)]
        self.assertEqual(pal.rodata(obj, 32, [{}], owners, bytes(16), 32, {}), (None, None))

    def test_view_requires_a_consistent_reference_to_an_exported_owner(self):
        unit = dict(kind="data", symbol="_nrm_dat", address=0x800C126C)
        owner = pal.joint.Object(None, ".rodata", unit["address"], 384, [unit],
                                 {"_nrm_dat": unit["address"]}, {})
        caller = pal.joint.Object(None, ".text", 0, 4, [], {}, {"ram_800C1184": unit["address"]})
        self.assertEqual(pal.main_views([caller, owner])["ram_800C1184"], "_nrm_dat")
        other = pal.joint.Object(None, ".text", 4, 4, [], {}, {"ram_800C1184": unit["address"] + 4})
        self.assertNotIn("ram_800C1184", pal.main_views([caller, owner, other]))
        self.assertNotIn("ram_800C1184", pal.main_views([caller]))

    def test_heap_follows_title2_not_shorter_title(self):
        version = pal.report.select(None)[0]
        cache = int(version["startup_bss"]["end"], 16)
        files = {f"BIN/{name}.OVL": (cache, b"") for name in ("MENU", "MENU2", "MOVIE")}
        files["BIN/TITLE.OVL"] = cache + 0xA000, bytes(8)
        files["BIN/TITLE2.OVL"] = cache + 0xA000, bytes(16)
        files["BIN/INIT.OVL"] = cache + 0xA010, bytes(32)
        result = pal.boundaries(version, files)
        self.assertEqual(result["gINTRFACEHog"][0], cache + 0xA030)
        files["BIN/INIT.OVL"] = cache + 0xA008, bytes(32)
        with self.assertRaisesRegex(ValueError, "load boundaries"):
            pal.boundaries(version, files)

    def test_menu_storage_follows_code_growth_and_rejects_initialized_bytes(self):
        original = json.loads(pal.match_overlay_data.MANIFEST.read_text())["files"]["BIN/MENU.OVL"]
        for version in pal.report.select(None):
            scope, = [s for s in pal.report.overlay_scope(version) if s["file"] == "BIN/MENU.OVL"]
            base = int(version["startup_bss"]["end"], 16)
            image = bytearray(0x9838)
            runtime, fields, _ = pal.overlay_layout(scope, original, base, image)
            self.assertEqual(runtime["mMenuStringTable"], (base + len(image) - 480, 480))
            self.assertEqual(pal.joint.runtime_symbols(runtime, fields)["mCursorStep"],
                             runtime["mSelectionRect"][0] + 16)
            image[-1] = 1
            with self.assertRaisesRegex(ValueError, "mMenuStringTable"):
                pal.overlay_layout(scope, original, base, image)

    def test_storage_follows_each_build_not_gp_or_us(self):
        for version in pal.report.select(None):
            with self.subTest(version=version["version"]):
                skips = pal.report.exclusions(version)
                runtime, fields, _ = pal.main_layout(version, skips, [])
                symbols = pal.joint.runtime_symbols(runtime, fields)
                uses = {k: int(a, 16) for row in pal.report.ledger_for(version)["functions"]
                        for k, a in row.get("group_linker_symbols", {}).items()}
                for name in (*pal.joint.TEXT_STORAGE, "gPointSourceHMD", "gDisplayInterruptPool"):
                    self.assertEqual(symbols[name], uses[name])
                with self.assertRaisesRegex(ValueError, "startup storage"):
                    pal.main_layout(dict(version, startup_bss=dict(version["startup_bss"], end="0x80146950")),
                                    skips, [])

    def test_counter_relocation_moves_only_later_fields(self):
        for expr, expected in ((("sym", 1), 0), (("secbase", 61443), 188)):
            patches = [(0, 0x52, expr), (4, 0x54, expr)]
            code, _ = pal.joint.translate_patches(
                "CdRead", "LIBCD.LIB", "CDREAD", (bytes(8), patches, {1: "CD_read_dma_mode"}, {}),
                (61442, 0), {"CD_read_dma_mode"}, set(), pal_counter=True)
            self.assertEqual(int.from_bytes(code[4:], "little"), expected)
        for pal_counter, expected in ((False, 140), (True, 172)):
            patches = [(0, 0x52, ("secbase", 61443)), (4, 0x54, ("secbase", 61443))]
            code, relocs = pal.joint.translate_patches(
                "SetVideoMode", "LIBETC.LIB", "VMODE", (bytes(8), patches, {}, {}),
                (61442, 0), {"CD_read_dma_mode"}, set(), pal_counter=pal_counter)
            self.assertEqual(int.from_bytes(code[4:], "little"), expected)
            self.assertEqual(relocs, [(0, 5, "CD_read_dma_mode"), (4, 6, "CD_read_dma_mode")])

    def test_rejects_inherited_script_and_unmatched_credit(self):
        linked = {"core/f": dict(kind="code", size=16), "main_data/data/d": dict(kind="data", size=4)}
        units = [dict(name="core/f", measures=dict(matched_code="16")),
                 dict(name="main_data/data/d", measures=dict(matched_data="4"))]
        self.assertEqual(pal.measure(linked, units), dict(functions=1, code=16, data=4))
        for name, kind in (("OBJ_SCEN.BNR:f", "code"), ("level_script/test", "data"), ("core/g", "code")):
            claimed = {**linked, name: dict(kind=kind, size=4)}
            extra = dict(name=name, measures={"matched_" + kind: 0 if name == "core/g" else 4})
            with self.assertRaisesRegex(ValueError, "Invalid regional joint credit"):
                pal.measure(claimed, units + [extra])
