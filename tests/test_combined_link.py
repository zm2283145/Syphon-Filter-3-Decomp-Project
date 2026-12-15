import hashlib
import json
import struct
import sys
import tempfile
from pathlib import Path
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from combined_link import (Object, Table, check_overlay_runtime, check_sdk_storage, closed, complete_tables, title_storage,
                           cdread_offset, check_text_storage, controller_import, gpu_field, gpu_offset,
                           export_data_fields, init_imports, load_boundaries, main_views, movie_card_inputs, referenced_symbols,
                           movie_card_members, sdk_object, sdk_payload, share_vector, switch_table, translate_patches,
                           playback_imports, check_playback_exports, verify_completion)
from elf32 import read_elf, write_text_elf
from psyq_lib import parse_obj


def obj(address, name, imports):
    return Object(Path(name), ".text", address, 8, [], {name: address}, imports)


class CombinedLinkTests(unittest.TestCase):
    def test_title_playback_rejects_swapped_movie_status_fields(self):
        from title_card_start import playback

        with self.assertRaisesRegex(ValueError, "playback provider"):
            playback([], {"MovieResync": 0x801478A8, "D_8014AF10": 0x8014AF14,
                          "D_8014AF14": 0x8014AF10})

    def test_display_packets_require_both_the_slot_and_the_selected_initializer(self):
        from title_card_start import check_packet_owner

        for bank, other in (("TITLE", 0x80152DA8), ("TITLE2", 0x80151D80)):
            with self.assertRaisesRegex(ValueError, "packet producer"):
                check_packet_owner(bank, {"mData": 0x8015E5F0, "iTitleStart": other})
        with self.assertRaisesRegex(ValueError, "packet producer"):
            check_packet_owner("TITLE", {"iTitleStart": 0x80151D80})

    def test_title_animation_cannot_use_another_banks_entry(self):
        from combined_link import title_animation_import

        caller = obj(0x800626C0, "iAnimateTitle", {"AnimateTitleMode": 0x80151294})
        provider = obj(0x80151294, "TitleFunction_00944", {})
        provider.units = [dict(file="BIN/TITLE.OVL", function="TitleFunction_00944", address=provider.start)]
        with self.assertRaisesRegex(ValueError, "Incorrect title animation provider"):
            title_animation_import([caller], "TITLE", [provider], {})
        provider.units[0]["file"] = "BIN/TITLE2.OVL"
        with self.assertRaisesRegex(ValueError, "Incorrect title animation provider"):
            title_animation_import([caller], "TITLE", [provider], provider.exports)

    def test_main_loop_rejects_other_banks_menu_execute(self):
        from combined_link import loop_imports
        caller = obj(0x80029FB8, "MainLoop", {"sf_func_8014F07C": 0x8014F07C})
        provider = obj(0x8014F07C, "MenuExecute", {})
        provider.units = [dict(file="BIN/MENU.OVL", function="MenuExecute", address=provider.start)]
        with patch("message_link.require"):
            with self.assertRaisesRegex(ValueError, "Wrong MENU2 entry"):
                loop_imports([caller], "MENU2", [provider], provider.exports)
            provider.units[0]["file"] = "BIN/MENU2.OVL"
            with self.assertRaisesRegex(ValueError, "Missing MENU2 state entry"):
                loop_imports([caller], "MENU2", [provider], {"MenuExecute": 0x8014F51C})

    def test_pal_menu_loop_uses_entry_shift_not_data_shift(self):
        from combined_link import loop_imports
        caller = obj(0x8002A074, "MainLoop", {"sf_func_8014F51C": 0x8014F680})
        provider = obj(0x8014F680, "MenuExecute", {})
        provider.units = [dict(file="BIN/MENU.OVL", function="MenuExecute", address=provider.start)]
        with patch("message_link.require") as require:
            edges = loop_imports([caller], "MENU", [provider], provider.exports,
                                 pal_cache=0x80146A78, loop_start=caller.start)
            require.assert_called_once_with(caller, "sf_func_8014F51C", provider.start, [(0x48C, 4)])
            self.assertEqual(edges, caller.imports)
            with self.assertRaisesRegex(ValueError, "Missing MENU state entry"):
                loop_imports([caller], "MENU", [provider], {"MenuExecute": provider.start + 12},
                             pal_cache=0x80146A78, loop_start=caller.start)

    def test_startup_rejects_destructor_count_in_constructor_loop(self):
        from combined_link import startup_object
        row = dict(symbol="__main", library="LIBSN.LIB", module="SNMAIN", size=112)
        expr = (("op", 50), ("const", 4), (("op", 46), ("secstart", 11569), ("secend", 11569)))
        with self.assertRaisesRegex(ValueError, "section expression"):
            startup_object(row, (bytes(112), [(48, 82, expr)], {}, {}))

    def test_title_query_mask_cannot_bind_the_filename(self):
        import main_roles
        from standalone_link_bindings import ALIASES

        self.assertNotIn("D_80150E38", ALIASES["TITLE"])
        query = obj(0x80152408, "iQuery", {"D_80150E38": 0x80150B50})
        code = bytes(28) + struct.pack("<II", 0x3C040000, 0x24840000)
        elf = {"type": 1, "symbols": [], "sections": [{"name": ".text", "data": code}]}
        refs = [(".rel.text", p, k, "D_80150E38") for p, k in ((28, 5), (32, 6))]
        with tempfile.TemporaryDirectory() as folder, patch.object(main_roles, "read_elf", return_value=elf), \
                patch.object(main_roles, "relocations", return_value=refs):
            with patch.dict(query.imports, {"D_80150E38": 0x80150E38}), self.assertRaisesRegex(ValueError, "external role"):
                main_roles.qualify([query], Path(folder), title=True)
            refs.pop()
            with self.assertRaisesRegex(ValueError, "query mask"):
                main_roles.qualify([query], Path(folder), title=True)

    def test_title2_callback_must_be_a_real_function_entry(self):
        from title_leave import mode_callbacks
        owner = obj(0x8015C6B8, "data", {"title2_07DAC": 0x801586FC})
        owner.exports["D_8015CCE4"] = 0x8015CCE4
        callback = obj(0x801586FC, "iLeaveQuery", {})
        callback.units = [dict(function="iLeaveQuery", address=callback.start)]
        self.assertEqual(mode_callbacks([owner, callback]), {"title2_07DAC": "iLeaveQuery"})
        with patch.dict(owner.imports, {"title2_07DAC": callback.start + 4}), self.assertRaises(ValueError):
            mode_callbacks([owner, callback])
        callback.exports.clear()
        with self.assertRaises(ValueError):
            mode_callbacks([owner, callback])

    def test_title_chooser_requires_full_directory_and_mode_rows(self):
        from standalone_link_bindings import title_fields
        runtime = title_storage({"sf_sys_title_overlay_end_80159188": 0x80159188,
                                 "sf3_heap_origin": 0x8015E978})
        fields = title_fields(runtime)
        self.assertEqual(fields["D_80158F30"]["D_80159160"], 14 * 40)
        with self.assertRaisesRegex(ValueError, "TITLE array"):
            title_fields({**runtime, "D_80158F30": (0x80158F30, 14 * 40)})
        modes = {"D_80157434": 0x80157434, "D_801574B4": 0x801574B4, "D_80157574": 0x80157574}
        owner = [{"object": "TitleData_06498"}]
        with self.assertRaisesRegex(ValueError, "mode descriptors"):
            export_data_fields(owner, {**modes, "D_801574B4": 0x801574B8})
        export_data_fields(owner, modes)
        self.assertEqual(modes["D_8015744C"], 0x8015744C)

    def test_title_queries_require_their_own_state_and_text(self):
        from standalone_link_bindings import ALIASES, query_text_fields

        storage = {"D_8015E708": (0x8015E708, 156 * 4)}
        for bank, kind, prompt in (("TITLE", 0x80157374, "titleWindow"),
                                   ("TITLE2", 0x8015CC24, "title2QueryText")):
            fields = query_text_fields(bank, storage)["D_8015E708"]
            extra = {"D_8015E71C": 20, "D_8015E724": 28, "D_8015E728": 32, "D_8015E730": 40,
                     "D_8015E840": 312, "D_8015E85C": 340, "D_8015E884": 380,
                     "D_8015E8B0": 424, "D_8015E8F0": 488,
                     "D_8015E8F4": 492, "D_8015E8F8": 496, "D_8015E908": 512,
                     "D_8015E90C": 516, "D_8015E96C": 612, "D_8015E970": 616}
            extra.update({"D_8015E8EC": 484, "D_8015E914": 524})
            if bank == "TITLE2":
                for address, offset in ((0x8015E718, 16), (0x8015E868, 352), (0x8015E95C, 596)):
                    self.assertEqual(fields[f"D_{address:08X}"], offset)
                self.assertTrue(all(int(n[2:], 16) == 0x8015E708 + off < 0x8015E978
                                    for n, off in fields.items() if n.startswith("D_")))
                extra.update({"D_8015E734": 44, "D_8015E738": 48, "D_8015E7A4": 156,
                              "D_8015E7D4": 204, "D_8015E7E8": 224, "D_8015E800": 248,
                              "D_8015E804": 252, "D_8015E968": 608})
            self.assertGreaterEqual(fields.items(), {**extra, "D_8015E8B8": 432, "D_8015E8D8": 464, "D_8015E8DC": 468,
                                      "D_8015E8E0": 472, "D_8015E974": 620,
                                      "D_8015E72C": 36, "mStrings": 108,
                                      prompt + "_8015E8E8": 480, "D_8015E910": 520,
                                      prompt + "_8015E91C": 532,
                                      prompt + "_8015E920": 536}.items())
            with self.assertRaises(ValueError):
                query_text_fields(bank, {"D_8015E708": (0x8015E708, 134 * 4)})
            caller = obj(0x80152000, "reply", {"mQueryType": kind, "mQueryCallback": kind + 4})
            slots = {f"D_{addr:08X}": addr for addr in (kind, kind + 4)}
            self.assertEqual(closed([caller], slots, ALIASES[bank]), [caller])
            other = "TITLE" if bank == "TITLE2" else "TITLE2"
            self.assertFalse(closed([caller], slots, ALIASES[other]))
            for key in slots:
                with patch.dict(slots, {key: slots[key] + 4}):
                    self.assertFalse(closed([caller], slots, ALIASES[bank]))

    def test_level_inputs_reject_cross_bank_and_swapped_counts(self):
        from combined_link import check_level_inputs, RUNTIME

        models = {"gLevelGameObjCount": 0x801222B4, "gameObjectsModelInfo": 0x801222EC}
        joy = obj(0x80050D48, "JoystickProcess", {"D_801223D4": 0x801223D4, "D_801223EC": 0x801223EC})
        init = [obj(0x8015EE9C, "LevelLoadWorldBin", {**models, "gLevelUniqueGameObjCount_801222B0": 0x801222B0}),
                obj(0x80162070, "InitFunction_036F8", {**models, "D_801222B0": 0x801222B0}),
                obj(0x8015F200, "iLevelLoadDatFileInit", {"gBriefings": 0x80122318, "mLevelBriefings_8012B4C0": 0x8012B4C0}),
                obj(0x8015F864, "iLevFileBriefing", {"mLevelBriefings": 0x8012B4C0})]
        check_level_inputs([joy], init, None)
        with self.assertRaisesRegex(ValueError, "MainLoop"):
            check_level_inputs([joy], init, bytes(0x20000))
        for user in init:
            with self.assertRaises(ValueError):
                check_level_inputs([joy, user], [o for o in init if o != user], None)
        for user in [joy, *init]:
            for name, address in user.imports.items():
                with patch.dict(user.imports, {name: address + 4}), self.assertRaises(ValueError):
                    check_level_inputs([joy], init, None)
        with patch.dict(RUNTIME, {"mLevelBriefings": (0x8012B4C0, 24)}), self.assertRaises(ValueError):
            check_level_inputs([joy], init, None)

    def test_display_lights_require_both_owners_and_matching_storage(self):
        from combined_link import RUNTIME, check_display_lights

        refs = {"D_801221FC": 0x801221FC, "D_80122230": 0x80122230,
                "D_80122238": 0x80122238, "D_80124050": 0x80124050}
        pair = [obj(0x800142F4, "EGSDisplaySort", refs.copy()),
                obj(0x80011508, "SortGs", refs.copy())]
        check_display_lights(pair)
        for owner in pair:
            with self.assertRaises(ValueError):
                check_display_lights([owner])
            for slot, address in refs.items():
                with patch.dict(owner.imports, {slot: address + 4}), self.assertRaises(ValueError):
                    check_display_lights(pair)
        with patch.dict(RUNTIME, {"D_80122238": (0x80122238, 4)}), self.assertRaises(ValueError):
            check_display_lights(pair)

    def test_fog_records_reject_incomplete_writer(self):
        from combined_link import check_fog_records

        with self.assertRaisesRegex(ValueError, "Invalid fog record producer"):
            check_fog_records(bytes(0xFC50))

    def test_title2_border_fields_require_two_complete_packet_arrays(self):
        from standalone_link_bindings import RUNTIME, title2_fields

        runtime = RUNTIME["TITLE2"]
        fields = title2_fields(runtime)
        self.assertEqual(len(fields), 8)
        self.assertEqual(fields["D_8015D730"], 0x8015D228 + 26 * 48 + 40)
        self.assertEqual(fields["D_8015D974"], 0x8015D738 + 11 * 48 + 44)
        for invalid in ({"D_8015D228": (0x8015D228, 26 * 48)},
                        {"D_8015D738": (0x8015D73C, 27 * 48)},
                        {"D_8015D974": (0x8015D974, 4)}):
            with self.assertRaisesRegex(ValueError, "Invalid TITLE2"):
                title2_fields({**runtime, **invalid})

    def test_runtime_slot_rejects_nonzero_retail_contents(self):
        image = bytearray(0x90000)
        check_text_storage(image)
        image[0x8001CD9C - 0x8000F800] = 1
        with self.assertRaisesRegex(ValueError, "gSortInfo"):
            check_text_storage(image)

    def test_iso_directory_end_only_at_comparison(self):
        def translate(offset, delta):
            expr = (("op", 44), ("const", delta), ("secbase", 61446))
            patches = [(offset, 82, expr), (offset + 4, 84, expr)]
            return translate_patches("CdSearchFile", "LIBCD.LIB", "ISO9660",
                                     (bytes(2416), patches, {}, {}), (61442, 0), {"IsoDirectoryStorage"}, set())

        self.assertEqual(translate(2156, 9216)[1][-1], (2160, 6, "IsoDirectoryStorage"))
        with self.assertRaises(ValueError):
            translate(2152, 9216)
        with self.assertRaises(ValueError):
            translate(2156, 9220)

    def test_private_cas_rejects_missing_input_instead_of_using_replay(self):
        import cas_link
        with tempfile.TemporaryDirectory() as folder:
            with self.assertRaisesRegex(ValueError, "animation archive"):
                cas_link.private_inputs(b"", Path(folder))
            objects, interface = cas_link.private_inputs(None, Path(folder))
            self.assertFalse(objects)
            self.assertFalse(list(Path(folder).iterdir()))
            self.assertEqual(interface["gXAScenes1"] - interface["casRetailActions"], 149 * 48)
            self.assertEqual(interface["casRetailAnimations"] - interface["gXATrash"], 144 + 5 * 4)

    def test_loader_boundaries_reject_displaced_or_truncated_overlays(self):
        path = Path(__file__).resolve().parents[1] / "config" / "overlay_data_objects.json"
        layout = json.loads(path.read_text())
        with self.assertRaisesRegex(ValueError, "texture archive"):
            load_boundaries(layout, None, b"")
        with self.assertRaisesRegex(ValueError, "extent"):
            load_boundaries(layout, {"BIN/INIT.OVL": b""})
        layout["files"]["BIN/TITLE2.OVL"]["load_address"] = "0x80150954"
        with self.assertRaisesRegex(ValueError, "boundaries"):
            load_boundaries(layout, None)

    def test_init_fields_require_complete_backing_arrays(self):
        from combined_link import OVERLAY_RUNTIME, init_runtime_symbols

        with patch.dict(OVERLAY_RUNTIME["INIT"], {"D_8016FA38": (0x8016FA38, 119)}):
            with self.assertRaisesRegex(ValueError, "progress line"):
                init_runtime_symbols()
        with self.assertRaisesRegex(ValueError, "frame table"):
            export_data_fields([{"object": "InitData_100F0"}],
                               {"D_8016EB78": 0x8016EB78, "D_8016EC18": 0x8016EC14})

    def test_title_sprite_names_require_ordered_zero_addend_relocations(self):
        from title_card_start import check_switch
        targets = (0x80150DD8, 0x80150DE0, 0x80150DEC, 0x80150DF8, 0x80150E04, 0x80150E10)
        data = struct.pack("<6I", *targets)
        row = dict(function="iLoadTitleSprites", rdata_address="80150E20",
                   rdata_sha256=hashlib.sha256(data).hexdigest())
        raw = bytearray(24)
        source = dict(sections=[dict(name=".rodata", data=raw)],
                      symbols=[dict(section=0, name=f"D_{a:08X}") for a in targets])
        linked = dict(sections=[dict(name=".rdata", address=0x80150E20, data=data)])
        entries = [(4 * i, i << 8 | 2) for i in range(6)]
        self.assertEqual(check_switch(row, source, linked, entries), 24)
        moved = struct.pack("<6I", *(a + 0x128 for a in targets))
        self.assertEqual(check_switch(row, source, None, entries, regional=(0x128, moved)), 24)
        with self.assertRaisesRegex(ValueError, "sprite name"):
            check_switch(row, source, None, entries, regional=(0x128, data))
        raw[0] = 8
        with self.assertRaisesRegex(ValueError, "sprite name"):
            check_switch(row, source, linked, entries)
        raw[0] = 0
        source["symbols"].reverse()
        with self.assertRaisesRegex(ValueError, "sprite name"):
            check_switch(row, source, linked, entries)

    def test_card_switch_rejects_foreign_target_and_does_not_credit_parent(self):
        from title_card_start import check_switch

        raw = bytes(32)
        data = struct.pack("<8I", *([0x801536E8] * 8))
        row = {"function": "TitleFunction_02D98", "address": 0x801536E8, "size": 384,
               "rdata_address": "0x80150DB0", "rdata_sha256": hashlib.sha256(data).hexdigest()}
        source = {"sections": [{"name": ".text"}, {"name": ".rodata", "data": raw}],
                  "symbols": [{"type": 3, "section": 0}]}
        linked = {"sections": [{"name": ".rdata", "address": 0x80150DB0, "data": data}]}
        entries = [(i, 2) for i in range(0, 32, 4)]
        size = check_switch(row, source, linked, entries)
        table = Table(0x80150DB0, size, None, row["rdata_sha256"])
        self.assertEqual(list(complete_tables([table], {table.start: {"data": data}})), [])
        source["sections"][1]["data"] = struct.pack("<I", 384) + raw[4:]
        with self.assertRaisesRegex(ValueError, "switch target"):
            check_switch(row, source, linked, entries)

    def test_title2_grouped_switch_targets_only_the_second_function(self):
        from title_card_start import check_switch
        entries = [(i, 2) for i in range(0, 24, 4)]
        for offset in (272, 276, 684, 688):
            raw = struct.pack("<6I", *([offset] * 6))
            data = struct.pack("<6I", *([0x8015B3E0 + offset] * 6))
            row = dict(function="iModifyMpMain", address=0x8015B3E0, size=276,
                       rdata_address="801512B0", rdata_sha256=hashlib.sha256(data).hexdigest())
            source = dict(sections=[dict(name=".text"), dict(name=".rodata", data=raw)],
                          symbols=[dict(type=3, section=0)])
            linked = dict(sections=[dict(name=".rdata", address=0x801512B0, data=data)])
            if 276 <= offset < 688:
                self.assertEqual(check_switch(row, source, linked, entries), 24)
            else:
                with self.assertRaisesRegex(ValueError, "switch target"):
                    check_switch(row, source, linked, entries)

    def test_normalization_shared_entry_requires_original_export(self):
        defs = {1: ("VectorNormalSS", 61442, 208)}
        patch = (16, 74, (("op", 44), ("const", 256), ("secbase", 61442)))

        def translate():
            return translate_patches("VectorNormal", "LIBGTE.LIB", "MSC02",
                                     (bytes(48), [patch], {}, defs), (61442, 160), set(), {"VectorNormalSS"})

        code, relocs = translate()
        self.assertEqual(relocs, [(16, 4, "VectorNormalSS")])
        self.assertEqual(struct.unpack_from("<I", code, 16)[0], 48 // 4)
        defs[1] = ("VectorNormalSS", 61442, 212)
        with self.assertRaises(ValueError):
            translate()

    def test_graph_init_shared_entry_follows_second_export(self):
        defs = {18: ("GsInitGraph2", 61442, 400)}
        patch = (0, 74, (("op", 44), ("const", 504), ("secbase", 61442)))

        def translate():
            return translate_patches("GsInitGraph", "LIBGS.LIB", "GS_001",
                                     (bytes(400), [patch], {}, defs), (61442, 0), set(), {"GsInitGraph2"})

        code, relocs = translate()
        self.assertEqual(relocs, [(0, 4, "GsInitGraph2")])
        self.assertEqual(struct.unpack_from("<I", code)[0], 104 // 4)
        defs[18] = ("GsInitGraph2", 61442, 404)
        with self.assertRaises(ValueError):
            translate()

    def test_gpu_cross_export_targets_exclude_removed_code(self):
        self.assertEqual(gpu_offset(996), 0x800F4100 - 0x800F3E8C)
        self.assertEqual(gpu_offset(12040), 0x800F6570 - 0x800F3E8C)
        for off in (372, 736, 1424, 10952, 11996, 12080):
            with self.assertRaises(ValueError):
                gpu_offset(off)

    def test_gpu_queue_requires_named_bss_not_anonymous_scratch(self):
        defs = {87: ("_que", 61446, None)}
        self.assertEqual(gpu_field(("sym", 87), 12, defs), ("_que", 12))
        self.assertEqual(gpu_field(("secbase", 61446), 72, defs), ("GpuScratch", 72))
        with self.assertRaises(ValueError):
            gpu_field(("sym", 87), 12, {87: ("_que", 61443, 0)})
        with self.assertRaises(ValueError):
            gpu_field(("secbase", 61443), 6, defs)

    def test_cdread_moves_local_jumps_but_rejects_removed_exports(self):
        for offset in (1376, 1788, 2464):
            with self.assertRaises(ValueError):
                cdread_offset(offset)
        patches = [(0, 74, (("op", 44), ("const", offset), ("secbase", 61442)))
                   for offset in (888, 1916)]
        for patch, destination in zip(patches, (888, 1500)):
            code, relocs = translate_patches("prefix", "LIBCD.LIB", "CDREAD",
                                             (bytes(2048), [patch], {}, {}), (61442, 0), set(), set())
            self.assertEqual(struct.unpack_from("<I", code)[0], destination // 4)
            self.assertEqual(relocs, [(0, 4, "prefix")])

    def test_interrupt_wrapper_requires_callback_pointer_not_register(self):
        row = dict(symbol="InterruptCallback", library="LIBETC.LIB", module="INTR", size=8)
        defs = {1: ("InterruptCallback", 61442, 48)}

        def wrapper(offset):
            expr = (("op", 44), ("const", offset), ("secbase", 61443))
            return sdk_object(row, (bytes(8), [(0, 82, expr), (4, 84, expr)], {}, defs))

        self.assertEqual(wrapper(4320)[1], [(0, 5, "D_8011FB4C"), (4, 6, "D_8011FB4C")])
        with self.assertRaises(ValueError):
            wrapper(4324)

    def test_bios_calls_rebase_at_prefix_and_moved_exports(self):
        defs = {1: ("CD_flush", 61442, 3896)}
        patches = [(0, 74, ("secbase", 61442)), (4, 74, (("op", 44), ("const", 3896), ("secbase", 61442)))]
        routine = bytes(8), patches, {}, defs

        def translate():
            return translate_patches("CD_ready", "LIBCD.LIB", "BIOS", routine, (61442, 2012),
                                     set(), {"BIOS_text_0000", "CD_flush"})

        self.assertEqual(translate(), (bytes(8), [(0, 4, "BIOS_text_0000"), (4, 4, "CD_flush")]))
        defs[1] = ("CD_flush", 61442, 3904)
        with self.assertRaises(ValueError):
            translate()

    def test_title_tail_fits_between_title_file_and_init(self):
        bounds = {"sf_sys_title_overlay_end_80159188": 0x80159188, "sf3_heap_origin": 0x8015E978}
        self.assertIn("mData", title_storage(bounds))
        for field, value in (("sf_sys_title_overlay_end_80159188", 0x8015E5C1), ("sf3_heap_origin", 0x8015E5F3)):
            with self.assertRaises(ValueError):
                title_storage({**bounds, field: value})

    def test_menu_selection_needs_both_halves_in_the_same_bank(self):
        from standalone_link_bindings import check_selection

        halves = [Object(Path("selection"), ".data", addr, 2, [], {f"D_{addr:08X}": addr}, {})
                  for addr in (0x8014F6C0, 0x8014F6C2, 0x8014F1EA)]
        check_selection("MENU", halves[:2])
        with self.assertRaises(ValueError):
            check_selection("MENU", halves[::2])
        halves[1].size = 1
        with self.assertRaises(ValueError):
            check_selection("MENU", halves[:2])

    def test_map_dispatch_requires_marker_and_section_relocations(self):
        from overlay_literals import map_references

        owner = obj(0x80146958, "D_80146990", {"transform": 0x80146E9C})
        owner.exports["D_80146990"] = 0x80146990
        data = struct.pack("<I", 5) + bytes(300)
        with self.assertRaises(ValueError):
            map_references(owner, data, [(4, 2, "D_80146990"), (8, 2, "transform")])
        with self.assertRaisesRegex(ValueError, "addend"):
            map_references(owner, data[:4] + struct.pack("<I", 4) + data[8:], [])

    def test_menu2_last_entry_skips_second_handle_but_needs_sixth(self):
        from combined_link import OVERLAY_RUNTIME
        from menu_bindings import views
        storage = OVERLAY_RUNTIME["MENU2"]
        self.assertEqual(views("MENU2", storage)["D_8014F758"]["D_8014F76C"], 20)
        with self.assertRaisesRegex(ValueError, "menu text"):
            views("MENU2", {**storage, "D_8014F758": (0x8014F758, 20)})

    def test_menu2_links_start_inside_seven_byte_timer_object(self):
        owner = [{"object": "Menu2Data_08888"}]
        exports = {f"D_{a:08X}": a for a in (0x8014F46C, 0x8014F473, 0x8014F480, 0x8014F498,
                                             0x8014F640, 0x8014F654)}
        with self.assertRaisesRegex(ValueError, "menu data extent"):
            export_data_fields(owner, {**exports, "unexpected": 0x8014F470})
        export_data_fields(owner, exports)
        self.assertEqual(exports["D_8014F470"], 0x8014F470)

    def test_menu_runtime_cannot_extend_into_data_or_past_its_image(self):
        base = 0x80146950
        for target, cursor, start in (("MENU", 0x8014FBB0, 0x8014FF60), ("MENU2", 0x8014F6A8, 0x8014FA50)):
            image = bytes(start - base + 120 * 4)
            sections = [{"end": hex(cursor - base - 2)}]
            check_overlay_runtime(target, base, sections, image)
            for bad in (image[:-4], image + bytes(4), image[:-1] + b"\x01"):
                with self.assertRaises(ValueError):
                    check_overlay_runtime(target, base, sections, bad)
            with self.assertRaises(ValueError):
                check_overlay_runtime(target, base, [{"end": hex(cursor - base + 1)}], image)

    def test_split_pad_export_uses_target_relative_jump(self):
        row = dict(symbol="_padSendAtLoadInfo", library="LIBPAD.LIB", module="PADCMD", size=4)
        defs = {1: ("_padSendAtLoadInfo", 61442, 28), 2: ("_padCmdParaMode", 61442, 2900)}

        def convert(offset):
            expr = (("op", 44), ("const", offset), ("secbase", 61442))
            return sdk_object(row, (bytes(4), [(0, 74, expr)], {}, defs))

        code, relocs = convert(2932)
        self.assertEqual(relocs, [(0, 4, "_padCmdParaMode")])
        self.assertEqual(struct.unpack("<I", code), (8,))
        for offset in (2896, 2933, 3072):
            with self.assertRaises(ValueError):
                convert(offset)

    def test_movie_reverse_import_requires_exact_controller_and_final_export(self):
        movie = {"MemCardInit": 0x80148210}
        controller = obj(0x80021FF4, "EGSDeviceControllerInit", movie)
        self.assertEqual(controller_import([controller], dict(movie, InitCARD=0x80149928)), movie)
        for callers, exports in (([controller], {}), ([controller], {"MemCardInit": 0x80148214}),
                                 ([controller, obj(8, "other", movie)], movie)):
            with self.assertRaises(ValueError):
                controller_import(callers, exports)

    def test_playback_requires_movie_text_and_exact_main_calls(self):
        stop = obj(0x8002C930, "SysStopMovie", {"MovieClose": 0x80147CE0})
        start = obj(0x8002CC50, "iSysStartMovie", {
            "MovieOpen": 0x80147660, "MovieSetDoubleDecodeBuffers": 0x8014762C,
            "MovieSetStreamBufferNumSectors": 0x80147650})
        draw = obj(0x800152AC, "EGSDisplayDraw", {"MoviePlayNextFrame": 0x80147960})
        main = [start, stop, draw]
        expected = {**stop.imports, **start.imports, **draw.imports}
        movie = [obj(address, name, {}) for name, address in expected.items()]
        for owner in movie:
            owner.units = [{"file": "BIN/MOVIE.OVL", "function": owner.path.name, "address": owner.start}]

        sites = {"MovieClose": 0x98, "MovieOpen": 0xEC, "MovieSetDoubleDecodeBuffers": 0x30,
                 "MovieSetStreamBufferNumSectors": 0x28, "MoviePlayNextFrame": 0xF0}

        def calls(path):
            names = list(next(o.imports for o in main if o.path == path))
            data = b"".join(struct.pack("<II", sites[name], (i << 8) | 4) for i, name in enumerate(names))
            return {"symbols": [{"name": name} for name in names],
                    "sections": [{"name": ".rel.text", "type": 9, "data": data}]}

        with patch("combined_link.read_elf", side_effect=calls):
            self.assertEqual(playback_imports(main, movie), expected)
            shifted = {name: address + 0x128 for name, address in expected.items()}
            moved = [obj(o.start + 0xD0, o.path.name, {n: shifted[n] for n in o.imports}) for o in main]
            providers = [obj(address, name, {}) for name, address in shifted.items()]
            for o in providers:
                o.units = [dict(file="BIN/MOVIE.OVL", function=o.path.name, address=o.start)]
            placements = {o.path.name: o.start for o in moved}
            self.assertEqual(playback_imports(moved, providers, callers=placements, movie_base=0x80146A78),
                             shifted)
            with self.assertRaisesRegex(ValueError, "MovieClose"):
                playback_imports(moved, providers, callers=placements)
            with self.assertRaisesRegex(ValueError, "MoviePlayNextFrame"):
                playback_imports(main, movie[:-1])
            for callers, owners in (([start, obj(stop.start, "other", stop.imports)], movie),
                                    ([start, stop], movie[1:]), ([start, stop], movie + movie[:1])):
                with self.assertRaisesRegex(ValueError, "MovieClose"):
                    playback_imports(callers, owners)
            movie[0].units[0]["file"] = "BIN/MENU.OVL"
            with self.assertRaisesRegex(ValueError, "MovieClose"):
                playback_imports([start, stop], movie)
            movie[0].units[0]["file"] = "BIN/MOVIE.OVL"
            for name in ("MovieOpen", "MoviePlayNextFrame"):
                sites[name] += 4
                with self.assertRaisesRegex(ValueError, "relocation"):
                    playback_imports(main, movie)
                sites[name] -= 4

        check_playback_exports(expected, expected)
        for exports in (start.imports, dict(expected, MovieOpen=0x80147664)):
            with self.assertRaisesRegex(ValueError, "final MOVIE"):
                check_playback_exports(expected, exports)

    def test_movie_patch_replay_requires_resident_providers_and_full_prefix(self):
        from matching import expected_overlay_units
        units = expected_overlay_units()
        providers = {"_bu_init": 0x80105BE0, "FlushCache": 0x8010B500, "EnterCriticalSection": 0x80103FEC}
        _, local, replay, wrappers = movie_card_members(units, 0x80146950, False, providers)
        self.assertEqual(local["MemCardInit"], 0x80148210)
        self.assertEqual(set(wrappers), {"InitCARD", "StartCARD"})
        self.assertNotIn("MovieCardPatchText", local)
        prefix, = [name for name in replay if name.endswith("private_text_prefix")]
        with self.assertRaises(ValueError):
            movie_card_members([u for u in units if u["name"] != prefix], 0x80146950, False, providers)
        with self.assertRaises(ValueError):
            movie_card_members(units, 0x80146950, False, dict(providers, FlushCache=0x8010B504))

    def test_movie_card_replay_requires_unique_local_members(self):
        from matching import expected_overlay_units
        units = [u for u in expected_overlay_units() if u["name"].startswith("overlay/MOVIE/sdk_MOVIE_LIBCARD_")]
        start = next(u for u in units if u["function"].endswith("_StartCARD2"))
        other = [u for u in units if u != start]
        _, interface, replay = movie_card_inputs(units, 0x80146950, False)
        self.assertIn(start["name"], replay)
        caller = obj(8, "StartCARD", {"StartCARD2": 0x8014AEB0})
        self.assertEqual(closed([caller], interface), [caller])
        for bad in (units + [start], other + [dict(start, file="BIN/MENU.OVL")],
                    other + [dict(start, offset=start["offset"] + 4)]):
            with self.assertRaises(ValueError):
                movie_card_inputs(bad, 0x80146950, False)

    def test_sprite_pointer_requires_complete_descriptor_owner(self):
        owner = obj(16, "gMultiTextures", {"sprites": 80})
        row = dict(kind="data", symbol="gMultiTextures", address=16, size=36)
        export_data_fields([row], owner.exports)
        caller = obj(8, "caller", {"gHwayTexture_8011468C": 36})
        self.assertEqual(closed([owner, caller], {}), [])
        self.assertEqual(closed([owner, caller], {"sprites": 80}), [caller, owner])
        for bad in (dict(row, size=23), dict(row, address=20)):
            with self.assertRaises(ValueError):
                export_data_fields([bad], {"gMultiTextures": 16})

    def test_sdk_signature_preserves_export_and_moves_all_relocations(self):
        from combined_link import write_sdk_member, sdk_tags
        from main_roles import relocations

        prefix = b"test tag"
        body = bytes(24)
        info = (0x80100000, "mock", "member", None, hashlib.sha256(prefix).hexdigest())
        with tempfile.TemporaryDirectory() as tmp, patch.dict(sdk_tags.TAGS, {"example": info}):
            path = Path(tmp) / "member.o"
            for wrong in (b"", prefix[:-1], bytes(8)):
                with self.assertRaises(ValueError):
                    write_sdk_member(path, "example", body, [], [], wrong)
            with self.assertRaises(ValueError):
                write_sdk_member(path, "unknown", body, [], [], prefix)
            write_sdk_member(path, "example", body, [(0, 5, "data"), (4, 6, "data"),
                                                    (8, 4, "call")], [("label", 16)], prefix)
            elf = read_elf(path)
            text, = [s for s in elf["sections"] if s["name"] == ".text"]
            self.assertEqual(text["data"], prefix + body)
            symbols = {s["name"]: (s["value"], s["size"]) for s in elf["symbols"]}
            self.assertEqual(symbols["example"], (8, 24))
            self.assertEqual(symbols["label"], (24, 0))
            self.assertEqual(relocations(elf), [(".rel.text", 8, 5, "data"),
                                                (".rel.text", 12, 6, "data"),
                                                (".rel.text", 16, 4, "call")])

    def test_sdk_signatures_reject_detached_or_duplicate_prefixes(self):
        from combined_link import sdk_signatures, sdk_tags, match_sdk
        from data_progress import extra_data_units

        tags = [r for r in extra_data_units() if "sdk_tag" in r]
        rows = [r for r in match_sdk.load_manifest()["functions"] if r.get("symbol") in sdk_tags.TAGS]
        self.assertEqual(set(sdk_signatures(tags, rows)), set(sdk_tags.TAGS))
        for bad in (tags[:-1], tags + tags[:1]):
            with self.assertRaises(ValueError):
                sdk_signatures(bad, rows)
        for item in tags:
            for changes in ({"size": 12}, {"recovered": False}, {"address": item["address"] + 4}):
                with patch.dict(item, changes), self.assertRaises(ValueError):
                    sdk_signatures(tags, rows)

    def test_sdk_switch_labels_are_not_functions_or_extra_imports(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "switch.o"
            write_text_elf(path, bytes(12), 0, "fn", relocatable=True,
                           labels=[("case", 8)], relocations=[(0, 4, "case"), (4, 4, "other")])
            elf = read_elf(path)
            label, = [s for s in elf["symbols"] if s["name"] == "case"]
            self.assertEqual((label["section"], label["type"], label["value"], label["size"]),
                             (1, 0, 8, 0))
            self.assertEqual([elf["symbols"][i]["name"] for i in sorted(referenced_symbols(elf))],
                             ["case", "other"])
            for bad in (("fn", 4), ("case", 2), ("case", 12)):
                with self.assertRaises(ValueError):
                    write_text_elf(path, bytes(12), 0, "fn", relocatable=True, labels=[bad])

    def test_libgs_requires_original_bss_declarations(self):
        records = bytearray(b"LNK\x02")
        records.extend(struct.pack("<BHHBB", 16, 7, 0, 4, 4) + b".bss")
        for i, name in enumerate((b"GsIDMATRIX", b"GsIDMATRIX2", b"GsWSMATRIX"), 1):
            records.extend(struct.pack("<BHHIB", 48, i, 7, 32, len(name)) + name)
        obj = parse_obj(records + b"\0")
        names = ("GsIDMATRIX", "GsIDMATRIX2", "GsWSMATRIX")
        check_sdk_storage(obj, names)
        obj.uninitialized_sizes[2] = 16
        with self.assertRaises(ValueError):
            check_sdk_storage(obj, names)
        obj.uninitialized_sizes[2] = 32
        obj.sections[7].name = ".data"
        with self.assertRaises(ValueError):
            check_sdk_storage(obj, names)

    def test_inline_declaration_is_not_a_relocation(self):
        elf = dict(sections=[dict(type=9, data=struct.pack("<II", 0, 2 << 8 | 5)),
                             dict(type=4, data=struct.pack("<IIi", 4, 3 << 8 | 2, -8)),
                             dict(type=1, data=struct.pack("<II", 8, 1 << 8 | 4))])
        self.assertEqual(referenced_symbols(elf), {2, 3})

    def test_native_data_view_requires_unique_use_and_exact_exported_unit(self):
        caller = obj(8, "caller", {"view": 16, "inside": 20})
        owner = obj(16, "D_00000010", {"storage": 32})
        owner.units = [dict(kind="data", symbol="D_00000010", address=16)]
        group = [caller, owner]
        aliases = main_views(group)
        self.assertEqual(aliases, {"view": "D_00000010"})
        self.assertEqual(closed(group, {}, aliases), [])
        self.assertEqual(main_views(group + [obj(24, "other", {"view": 32})]), {})
        owner.units[0]["kind"] = "code"
        owner.units[0]["name"] = "core/D_00000010"
        self.assertEqual(main_views(group), {})
        owner.units[0]["kind"] = "data"
        owner.exports.clear()
        self.assertEqual(main_views(group), {})

    def test_function_views_require_the_exact_exported_entry_and_closed_owner(self):
        caller = obj(8, "caller", {"func_00000010": 16})
        owner = obj(16, "handler", {"storage": 32})
        owner.units = [dict(kind="code", name="core/handler", address=16)]
        group = [caller, owner]
        views = main_views(group)
        self.assertEqual(views, {"func_00000010": "handler"})
        self.assertEqual(closed(group, {}, views), [])
        self.assertEqual(closed(group, {"storage": 32}, views), group)
        owner.units[0].update(name="core/handler_00000010", function="handler")
        self.assertEqual(main_views(group), views)
        owner.units[0]["function"] = "Handler"
        self.assertEqual(main_views(group), {})
        owner.units[0]["function"] = "handler"
        self.assertEqual(main_views(group + [obj(24, "other", {"func_00000010": 20})]), {})
        owner.units[0]["sdk"] = True
        self.assertEqual(main_views(group), {})
        owner.units[0]["sdk"] = False
        caller.imports = {"func_00000014": 20, "sf_func_00000014": 16, "D_00000010": 16}
        self.assertEqual(main_views(group), {})

    def test_address_import_must_identify_the_exact_named_data_export(self):
        owner = obj(16, "seq", {})
        owner.units = [dict(kind="data", symbol="seq", address=16)]
        caller = obj(8, "caller", {"D_00000010": 16, "other": 16, "D_00000014": 16})
        self.assertEqual(main_views([owner, caller]), {"D_00000010": "seq"})
        owner.exports["seq"] = 20
        self.assertEqual(main_views([owner, caller]), {})

    def test_menu_switches_exclude_the_middle_word_and_verify_both_tables(self):
        start = 0x8010D370
        first, last = b"a" * 100, b"b" * 100
        left, right = [dict(name=name, size=100, address=start + offset,
                            target_sha256=hashlib.sha256(data).hexdigest())
                       for name, data, offset in (("left", first, 0), ("right", last, 104))]

        def completed(payload):
            table = Table(start, len(payload), left, hashlib.sha256(payload).hexdigest(), right)
            return list(complete_tables([table], {start: dict(data=payload)}))

        self.assertEqual(completed(first + bytes(4) + last), ["left", "right"])
        for wrong in (first + b"fill" + last, first + bytes(4) + first, last + bytes(4) + last):
            with self.assertRaises(ValueError):
                completed(wrong)

    def test_switch_only_counts_contiguous_relocations_and_complete_owners(self):
        owner = dict(name="table", address=32, size=12, recovered=True, section="rdata",
                     target_sha256=hashlib.sha256(b"abcdefghijkl").hexdigest())
        payload = b"abcdefgh" + bytes(8)
        row = dict(name="fn", rdata_address="20", rdata_sha256=hashlib.sha256(payload).hexdigest())
        linked = dict(sections=[dict(name=".rdata", address=32, data=payload)])
        rel = dict(name=".rel.rodata", data=struct.pack("<4I", 0, 2, 4, 2))
        raw = dict(name=".rodata", size=16, data=bytes(16))
        elf = dict(sections=[dict(name=".text"), raw, rel], symbols=[dict(section=0, type=3)])
        first = switch_table(elf, row, [owner], linked)
        self.assertEqual(first.size, 8)
        sections = {32: dict(data=payload[:8]), 40: dict(data=b"ijkl")}
        last = Table(40, 4, owner, hashlib.sha256(b"ijkl").hexdigest())
        self.assertEqual(list(complete_tables([first], sections)), [])
        self.assertEqual(list(complete_tables([first, first, last], sections)), [])
        self.assertEqual(list(complete_tables([last, first], sections)), ["table"])
        owner["target_sha256"] = "wrong"
        with self.assertRaises(ValueError):
            list(complete_tables([first, last], sections))
        raw["data"] = bytes(15) + b"x"
        self.assertIsNone(switch_table(elf, row, [owner], linked))
        raw["data"] = bytes(16)
        for offset, kind in ((8, 2), (4, 4)):
            rel["data"] = struct.pack("<4I", 0, 2, offset, kind)
            self.assertIsNone(switch_table(elf, row, [owner], linked))

    def test_vector_pool_requires_exactly_one_local_hi_lo_pair(self):
        rel = dict(name=".rel.text")
        elf = dict(sections=[dict(name=".rodata"), dict(name=".symtab", link=2, data=bytes(16)),
                             dict(name=".strtab", data=b"\0"), rel], symbols=[dict(section=0, type=3)])
        for kinds in ((5,), (6, 5), (5, 6, 6), (5, 6)):
            data = bytearray(200)
            struct.pack_into("<I", data, 136, 160)
            rel["data"] = b"".join(struct.pack("<II", 4*i, k) for i, k in enumerate(kinds))
            if kinds != (5, 6):
                with self.assertRaises(ValueError):
                    share_vector(data, 0, elf, 32)
            else:
                share_vector(data, 0, elf, 32)
                self.assertEqual(struct.unpack_from("<I4xI", data, 164), (261, 262))

    def test_math_relocations_use_original_expressions_not_placeholder_fields(self):
        row = dict(symbol="rcos", library="LIBGTE.LIB", size=12)
        expr = (("op", 46), ("const", 2048), ("sym", 4))
        patches = [(0, 82, expr), (4, 84, expr),
                   (8, 74, (("op", 44), ("const", 8), ("secbase", 3)))]
        routine = (bytes([255]) * 12, patches, {4: "rsin_tbl"}, {1: ("rcos", 3, 0)})
        body, relocs = sdk_object(row, routine)
        self.assertEqual(struct.unpack("<III", body), (0xFFFF0000, 0xFFFFF800, 0xFC000002))
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "math.o"
            write_text_elf(path, body, 0, "rcos", relocatable=True, relocations=relocs)
            elf = read_elf(path)
            section, = [s for s in elf["sections"] if s["name"] == ".rel.text"]
            self.assertEqual([(offset, info & 255, elf["symbols"][info >> 8]["name"])
                              for offset, info in struct.iter_unpack("<II", section["data"])],
                             [(0, 5, "rsin_tbl"), (4, 6, "rsin_tbl"), (8, 4, "rcos")])
        patches[1] = (4, 84, ("sym", 4))
        with self.assertRaises(ValueError):
            sdk_object(row, routine)

    def test_matrix_stack_diagnostics_share_a_single_data_owner(self):
        row = dict(symbol="PopMatrix", library="LIBGTE.LIB", size=36)
        patches = []
        for i, offset in enumerate((0, 12, 16, 705)):
            expr = (("op", 44), ("const", offset), ("secbase", 61443))
            patches.extend([(8*i, 82, expr), (8*i + 4, 84, expr)])
        patches.append((32, 74, ("sym", 2)))
        routine = (bytes(36), patches, {2: "printf"}, {1: ("PopMatrix", 61442, 164)})
        code, relocs = sdk_object(row, routine)
        self.assertEqual(relocs[6:8], [(24, 5, "D_8011A80C"), (28, 6, "D_8011A80C")])
        self.assertEqual(struct.unpack_from("<II", code, 24), (0, 49))
        patches[7] = (28, 84, (("op", 44), ("const", 656), ("secbase", 61443)))
        with self.assertRaises(ValueError):
            sdk_object(row, routine)

    def test_sdk_member_can_reference_its_own_declared_bss(self):
        row = dict(symbol="Gssub_make_matrix", library="LIBGS.LIB", module="GS_123", size=16)
        defs = {1: ("Gssub_make_matrix", 61442, 0), 4: ("GsIDMATRIX", 61446, None)}
        patches = [(0, 82, ("sym", 4)), (4, 84, ("sym", 4)),
                   (8, 82, ("secbase", 61441)), (12, 84, ("secbase", 61441))]
        routine = (bytes(16), patches, {}, defs)
        _, relocs = sdk_object(row, routine)
        self.assertEqual([r[2] for r in relocs], ["GsIDMATRIX"] * 2 + ["jtbl_8010E3A8"] * 2)
        for bad in (("GsIDMATRIX", 61443, 0), ("GsIDMATRIX2", 61446, None)):
            defs[4] = bad
            with self.assertRaises(ValueError):
                sdk_object(row, routine)

    def test_sdk_jump_uses_member_relative_offset_or_declared_callee(self):
        row = dict(symbol="GsSetProjection", size=8)
        patches = [(0, 74, ("sym", 3)), (4, 74, (("op", 44), ("const", 32), ("secbase", 1)))]
        routine = (bytes(8), patches, {3: "SetGeomScreen"}, {1: ("GsSetProjection", 1, 28)})
        self.assertEqual(sdk_object(row, routine), (struct.pack("<II", 0, 1),
                         [(0, 4, "SetGeomScreen"), (4, 4, "GsSetProjection")]))
        for target in (("sym", 7), (("op", 44), ("const", 36), ("secbase", 1))):
            patches[1] = (4, 74, target)
            with self.assertRaises(ValueError):
                sdk_object(row, routine)

    def test_spu_section_addends_select_real_export_and_pair_by_symbol(self):
        row = dict(symbol="_spu_FsetRXX", library="LIBSPU.LIB", size=16)
        defs = {1: ("_spu_FsetRXX", 1, 128), 2: ("_spu_RXX", 2, 0),
                3: ("_spu_mem_mode_plus", 2, 40)}
        field = (("op", 44), ("const", 40), ("secbase", 2))
        patches = [(0, 82, ("secbase", 2)), (4, 84, ("secbase", 2)),
                   (8, 82, field), (12, 84, field)]
        routine = (bytes(16), patches, {}, defs)
        body, relocs = sdk_object(row, routine)
        self.assertEqual(body, bytes(16))
        self.assertEqual([r[2] for r in relocs], ["_spu_RXX"] * 2 + ["_spu_mem_mode_plus"] * 2)
        patches[1], patches[3] = (4, 84, field), (12, 84, ("secbase", 2))
        with self.assertRaises(ValueError):
            sdk_object(row, routine)

    def test_cd_bios_register_fields_require_the_original_section_export(self):
        row = dict(symbol="CD_vol", library="LIBCD.LIB", size=8)
        defs = {1: ("CD_vol", 61442, 0), 2: ("CD_intstr", 61443, 172)}
        field = (("op", 44), ("const", 716), ("secbase", 61443))
        routine = (bytes(8), [(0, 82, field), (4, 84, field)], {}, defs)
        self.assertEqual(sdk_object(row, routine), (struct.pack("<II", 0, 544),
                         [(0, 5, "CD_intstr"), (4, 6, "CD_intstr")]))
        defs[2] = ("CD_intstr", 61443, 176)
        with self.assertRaises(ValueError):
            sdk_object(row, routine)

    def test_pitch_tables_rebase_both_pairs_into_shared_data_owner(self):
        row = dict(symbol="_spu_note2pitch", library="LIBSPU.LIB", size=16)
        base = ("secbase", 61443)
        field = (("op", 44), ("const", 24), base)
        patches = [(0, 82, base), (4, 84, base), (8, 82, field), (12, 84, field)]
        routine = (bytes(16), patches, {}, {1: ("_spu_note2pitch", 61442, 0)})
        body, relocs = sdk_object(row, routine)
        self.assertEqual(struct.unpack("<4I", body), (0, 16, 0, 40))
        self.assertEqual([r[2] for r in relocs], ["_spu_isCalled"] * 4)
        bad = (("op", 44), ("const", 28), base)
        patches[2:] = [(8, 82, bad), (12, 84, bad)]
        with self.assertRaises(ValueError):
            sdk_object(row, routine)

    def test_init_cycle_requires_both_images_and_prunes_dependent_reverse_edges(self):
        main = [obj(8, "sysTable", {"InitFunction_0A790": 32}),
                obj(16, "SysPostMessage", {"sysTable": 8})]
        init = [obj(32, "InitFunction_0A790", {"SysPostMessage": 16}),
                obj(40, "AckVram", {"sysTable": 8})]
        self.assertEqual(init_imports(main, init, {}, {}),
                         {"InitFunction_0A790": 32, "sf3_stream_ack_identity": 40})
        init[0].imports["missing"] = 48
        self.assertEqual(init_imports(main, init, {}, {}), {})
        self.assertEqual(init_imports(main, init, {"missing": 52}, {}), {})
        self.assertEqual(init_imports(main, [obj(32, "other", {})], {}, {}), {})

    def test_regional_init_cycle_uses_its_own_gp_and_storage(self):
        main = [obj(8, "SysPostMessage", {"InitFunction_0A790": 32, "_gp": 64})]
        init = [obj(32, "InitFunction_0A790", {"SysPostMessage": 8, "CameraGlobal0": 48, "_gp": 64})]
        for gp, address in ((64, 48), (68, 48), (64, 52)):
            edges = init_imports(main, init, {}, {}, gp=gp, init_storage={"CameraGlobal0": address})
            self.assertEqual(edges, {"InitFunction_0A790": 32} if (gp, address) == (64, 48) else {})

    def test_boulder_cycle_needs_selected_bank_and_both_init_exports(self):
        main = [obj(8, "gDispatchFunctions", {"D_80150998": 0x80150998}),
                obj(16, "SysPostMessage", {"gDispatchFunctions": 8})]
        init = [obj(32, "LevelCreateGOBJ", {}), obj(40, "PathSetupEX", {})]
        mission = [obj(0x80150998, "SF3FOG_Africa2BoulderDispatch",
                       {"SysPostMessage": 16, "LevelCreateGOBJ": 32, "PathSetupEX": 40})]
        self.assertEqual(init_imports(main, init, {}, {}, mission), {"D_80150998": 0x80150998})
        self.assertEqual(init_imports(main, init[:1], {}, {}, mission), {})
        self.assertEqual(init_imports(main, init, {}, {}, [obj(0x80150998, "other", {})]), {})
        mission[0].imports["DamageGOBJDestroy"] = 48
        self.assertEqual(init_imports(main, init, {}, {}, mission), {})

    def test_arena_damage_must_close_in_its_own_bank(self):
        main = [obj(8, "DamageExplosion", {"MultiPlayerDamageRadius": 0x80151680}),
                obj(16, "DamageGOBJ", {"DamageExplosion": 8})]
        arena = [obj(0x80151680, "MultiPlayerDamageRadius", {"DamageGOBJ": 16})]
        self.assertEqual(init_imports(main, [], {}, {}, arena1=arena), {"MultiPlayerDamageRadius": 0x80151680})
        self.assertEqual(init_imports(main, [], {}, {}, africa2=arena), {})
        arena[0].imports["LevelCreateGOBJ"] = 32
        self.assertEqual(init_imports(main, [obj(32, "LevelCreateGOBJ", {})], {}, {}, arena1=arena), {})

    def test_alias_requires_the_underlying_linked_provider(self):
        group = [obj(8, "caller", {"view": 16}), obj(16, "storage", {"other": 32})]
        aliases = {"view": "storage"}
        self.assertEqual(closed(group, {}, aliases), [])
        self.assertEqual(closed(group, {"other": 32}, aliases), group)
        self.assertEqual(closed(group, {"other": 32}, {"view": "other"}), [group[1]])

    def test_only_unpatched_original_sdk_export_with_declared_tail(self):
        body = b"test"
        row = dict(name="example", symbol="example", size=4, unowned_alignment_pad={"bytes": 4},
                   target_sha256=hashlib.sha256(body).hexdigest())
        defs = {1: ("example", 1, 0)}
        raw = body + bytes(4)
        self.assertEqual(sdk_payload(row, (raw, [], {}, defs)), body)
        for payload, patches, exports in ((raw, [(0, 74, ("sym", 1))], defs),
                                          (raw, [], {}), (body, [], defs),
                                          (body * 2, [], defs), (bytes(8), [], defs)):
            with self.assertRaises(ValueError):
                sdk_payload(row, (payload, patches, {}, exports))

    def test_dependency_must_be_present_at_the_right_address(self):
        group = [obj(8, "a", {"b": 16}), obj(16, "b", {"a": 8, "main": 32})]
        self.assertEqual(closed(group, {}), [])
        self.assertEqual(closed(group, {"main": 36}), [])
        self.assertEqual(closed(group, {"main": 32}), group)
        with self.assertRaises(ValueError):
            closed(group, {"a": 8})

    def test_linked_unit_must_be_whole_and_counted_in_its_category(self):
        values = dict(total_code="8", matched_code="8", complete_code="8",
                      complete_code_percent=100, complete_units=1)
        unit = dict(name="a", metadata=dict(complete=True, progress_categories=["main"]),
                    measures=values.copy())
        category = dict(id="main", measures=values.copy())
        report = dict(units=[unit], categories=[category], measures=values.copy())
        verify_completion(report, {"a"})
        with self.assertRaises(ValueError):
            verify_completion(report, set())
        for row in (report, category, unit):
            for key, bad in (("complete_code", "4"), ("complete_units", 0),
                             ("complete_code_percent", 50), ("matched_code", "0")):
                row["measures"][key] = bad
                with self.assertRaises(ValueError):
                    verify_completion(report, {"a"})
                row["measures"][key] = values[key]
