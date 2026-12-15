import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from combined_link import Object, closed
from link_bnr import providers_for, snow_storage


class NativeBnrLinkTests(unittest.TestCase):
    def test_door_actors_require_the_real_player_pair_and_stop_check(self):
        from link_bnr import bnr_modules, door_actors

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_DORP"]
        main = {"gPlayerInfo": 0x8012D79C, "gPlayer2Info": 0x8012DD30,
                "ElevatorDoorStopCheck": 0x800AF31C}
        self.assertEqual(door_actors(module, main),
                         {"DoorPrimaryActor": "gPlayerInfo", "DoorSecondActor": "gPlayer2Info"})
        self.assertFalse(door_actors(dict(module, id="OBJ_DOOR"), main))
        for symbol in main:
            self.assertFalse(door_actors(module, {k: v for k, v in main.items() if k != symbol}))
        self.assertFalse(door_actors(module, dict(main, gPlayer2Info=main["gPlayerInfo"])))
        row, = [r for r in module["functions"] if r["name"] == "SF3ObjDorpLinkedState"]
        row["main_bss_direct_accesses"]["DoorSecondActor"] = [["load_word", 692, 696]]
        with self.assertRaisesRegex(ValueError, "player selection"):
            door_actors(module, main)

    def test_object_initializers_require_the_correct_bank(self):
        from link_bnr import bnr_modules

        modules = {m["id"]: m for m in bnr_modules()}
        for name, function, address in (("OBJ_BEAM", "BEAMObjInit", 0x801653C0),
                                        ("OBJ_SNKF", "SNEAKFAILObjInit", 0x801677E0)):
            module = modules[name]
            caller = Object(None, ".text", 0x80150000, 8, [], {}, {function: address})
            self.assertFalse(providers_for([caller], module, caller.imports, {}))
            self.assertEqual(providers_for([caller], module, {}, caller.imports), caller.imports)
            wrong = providers_for([caller], module, caller.imports, {function: address + 4})
            self.assertFalse(closed([caller], wrong))

    def test_objective_index_must_be_signed(self):
        from link_bnr import bnr_modules, objective_imports

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_SNKF"]
        row, = [r for r in module["functions"] if r["name"] == "SF3ObjSnkfRaiseAlert"]
        row["main_bss_direct_accesses"]["InitGlobal_8011F5A0"][0][0] = "load_byte"
        with self.assertRaisesRegex(ValueError, "signed objective"):
            objective_imports(module)

    def test_effect_counter_cannot_borrow_the_packet_area(self):
        from link_bnr import bnr_modules

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_EFX"]
        entry = Object(None, ".text", 0x80150000, 488, [], {}, {"sf3_packet_area_word0": 0x8012245C})
        main = {"sf3_packet_area_word0": 0x801219A4}
        self.assertFalse(providers_for([entry], module, main, {}))
        main["activeScrollEffects"] = 0x8012245C
        self.assertEqual(providers_for([entry], module, main, {}), entry.imports)
        self.assertEqual(main["sf3_packet_area_word0"], 0x801219A4)

    def test_ldet_rejects_widened_identifier(self):
        from link_bnr import bnr_modules, effect_imports

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_LDET"]
        self.assertEqual(effect_imports(module, {}), {})
        row, = [r for r in module["functions"] if r["name"] == "SF3ObjLdetTrigger"]
        row["main_bss_direct_accesses"]["ldetObjectID"][0][0] = "load_word"
        with self.assertRaisesRegex(ValueError, "width"):
            effect_imports(module, {})

    def test_para_lists_do_not_borrow_the_timer_head(self):
        from link_bnr import bnr_modules

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_PARA"]
        main = {"gCounterCallbackList": 0x8012226C, "paraActive": 0x801223CC}
        consumer = Object(None, ".text", 0x80150000, 4, [], {}, {"gCounterCallbackList": 0x80122394})
        self.assertEqual(providers_for([consumer], module, main, {}), {})
        main["paraAvailable"] = 0x80122394
        self.assertEqual(providers_for([consumer], module, main, {}), consumer.imports)
        self.assertEqual(main["gCounterCallbackList"], 0x8012226C)
        with self.assertRaisesRegex(ValueError, "timer callbacks"):
            providers_for([consumer], module, dict(main, gCounterCallbackList=0x80122394), {})
        row, = [r for r in module["functions"] if r["name"] == "SF3ObjParaStop"]
        row["call_sites"]["EGSListAdd"] = [52]
        with self.assertRaisesRegex(ValueError, "parachute list"):
            providers_for([consumer], module, main, {})

    def test_para_vector_requires_zero_tail_before_steering(self):
        from link_bnr import bnr_modules, para_storage

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_PARA"]
        for base in (0x80150000, 0x80170000):
            storage = para_storage(module, base, None)
            self.assertEqual(storage["paraUpZeroTail"], (base + 0x2AC0, 8))
            self.assertEqual(storage["previousSteering"], (base + 0x2AC8, 4))
        for pos in (0x2AC0, 0x2AC7, 0x2AC8):
            payload = bytearray(module["file_size"])
            payload[pos] = 1
            with self.assertRaisesRegex(ValueError, "vector tail"):
                para_storage(module, base, payload)

    def test_initialized_fields_follow_the_compiled_module_owner(self):
        from link_bnr import bnr_modules, module_fields

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_GEN"]
        for base in (0x80150000, 0x80170000):
            data = Object(None, ".data", base + 0x714, 44, [], {"D_00000714": base + 0x714}, {})
            fields = module_fields(module, data, base)
            self.assertEqual(fields["linkedObject"], ("D_00000714", 36))
            self.assertEqual(fields["linkIndex"], ("D_00000714", 40))
            with self.assertRaisesRegex(ValueError, "owner"):
                module_fields(module, data, base + 0x20000)
            data.size -= 4
            with self.assertRaisesRegex(ValueError, "owner"):
                module_fields(module, data, base)
            data.size += 4
            data.exports.clear()
            with self.assertRaisesRegex(ValueError, "owner"):
                module_fields(module, data, base)

    def test_bnr_tails_reject_nonzero_and_misplaced_fields(self):
        from link_bnr import bnr_modules, tail_storage

        for name, field, offset in (("OBJ_GEN", "steadyTicks", 0x748),
                                     ("OBJ_INTR", "OBJ_INTR_D_1528", 0x1528)):
            module, = [m for m in bnr_modules() if m["id"] == name]
            base = 0x80170000
            self.assertEqual(tail_storage(module, base, None)[field], (base + offset, 4))
            payload = bytearray(module["file_size"])
            payload[offset] = 1
            with self.assertRaisesRegex(ValueError, "zero storage"):
                tail_storage(module, base, payload)
            module["functions"][0]["module_word_references"][field]["offset"] += 4
            with self.assertRaisesRegex(ValueError, "zero storage"):
                tail_storage(module, base, None)

    def test_fnpc_storage_rejects_wrong_extent_and_nonzero_tail(self):
        from link_bnr import bnr_modules, fnpc_storage

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_FNPC"]
        for base in (0x80150000, 0x80170000):
            slots = fnpc_storage(module, base, None)
            self.assertEqual(slots["OBJ_FNPC_D_2780"], (base + 0x2780, 96))
            self.assertEqual(slots["OBJ_FNPC_D_2840"], (base + 0x2840, 12))
            start, size = slots["OBJ_FNPC_D_2850"]
            self.assertEqual(start + size, base + module["file_size"])
        payload = bytearray(module["file_size"])
        payload[-1] = 1
        with self.assertRaisesRegex(ValueError, "zero-filled"):
            fnpc_storage(module, base, payload)
        with self.assertRaisesRegex(ValueError, "layout"):
            fnpc_storage(dict(module, file_size=module["file_size"] - 4), base, None)

    def test_vehicle_callback_requires_its_own_module(self):
        from link_bnr import bnr_modules

        module, = [m for m in bnr_modules() if m["id"] == "OBJ_VEH"]
        base = 0x80150000
        name = "SF3ObjVehModeAllowed"
        entry = Object(None, ".text", base, 2728, [], {"SF3ObjVehDispatch": base},
                       {name: base + 3464, "mVehicleSndData": 0x80116C90})
        main = {name: base + 3464, "mVehicleEngineSndData": 0x80116C90}
        providers = providers_for([entry], module, main, {})
        self.assertEqual(providers, {"mVehicleSndData": 0x80116C90})
        self.assertFalse(closed([entry], providers, gp=base))
        callback = Object(None, ".text", base + 3464, 108, [], {name: base + 3464}, {})
        self.assertEqual(closed([entry, callback], providers, gp=base), [entry, callback])
        self.assertNotIn(entry, closed([entry, callback], {}, gp=base))

    def test_snow_storage_requires_both_access_sites_and_zero_byte(self):
        module = {"code": {"end": "0xDDC"}, "file_size": 0xE30, "functions": [
            {"name": "SF3ObjSnowDispatch", "module_byte_stores": {
                "snowWindEnabled": {"offset": 0xE28, "sites": [0x1AC]}}},
            {"name": "SF3ObjSnowUpdateGroup", "module_byte_loads": {
                "snowWindEnabled": {"offset": 0xE28, "sites": [0x308]}}},
        ]}
        payload = bytearray(0xE30)
        for base in (0x80150000, 0x80170000):
            self.assertEqual(snow_storage(module, base, payload), {"snowWindEnabled": (base + 0xE28, 1)})
        payload[0xE28] = 1
        with self.assertRaises(ValueError):
            snow_storage(module, base, payload)
        module["functions"].pop()
        with self.assertRaises(ValueError):
            snow_storage(module, base, None)

    def test_native_call_uses_same_module_and_init_call_uses_init(self):
        base = 0x80150000
        init_address = 0x80161000
        module = {"id": "OBJ_TEST", "functions": [
            {"name": "dispatch", "init_call": {"symbol": "init", "site": 0}},
            {"name": "callback"},
        ]}
        dispatch = Object(None, ".text", base, 16, [], {"dispatch": base},
                          {"callback": base + 16, "init": init_address})
        callback = Object(None, ".text", base + 16, 8, [], {"callback": base + 16}, {})
        main = {"callback": base + 16, "init": init_address}
        init = {"init": init_address}

        self.assertEqual(closed([dispatch], providers_for([dispatch], module, main, init)), [])
        self.assertEqual(closed([dispatch, callback],
                                providers_for([dispatch, callback], module, main, {})), [callback])
        self.assertEqual(closed([dispatch, callback],
                                providers_for([dispatch, callback], module, main, init)),
                         [dispatch, callback])

    def test_path_alias_is_module_scoped_and_requires_linked_owner(self):
        body = Object(None, ".text", 0x80150000, 16, [], {}, {"pathContext": 0x80116D20})
        owners = {"gObjPathScaleVector": 0x80116D20}
        verified = {"id": "OBJ_TGT", "functions": []}
        other = dict(verified, id="OBJ_TEST")
        self.assertEqual(closed([body], providers_for([body], verified, owners, {})), [body])
        self.assertEqual(closed([body], providers_for([body], other, owners, {})), [])
        self.assertEqual(closed([body], providers_for([body], verified, {}, {})), [])

    def test_module_gp_flag_cannot_use_an_equal_address_in_main(self):
        base = 0x80150000
        flag = base + 0xE28
        module = {"id": "OBJ_SNOW", "functions": [
            {"name": "update", "module_byte_loads": {"snowWindEnabled": {"offset": 0xE28}}},
        ]}
        update = Object(None, ".text", base, 16, [], {"update": base},
                        {"snowWindEnabled": flag})
        byte = Object(None, ".data", flag, 1, [], {"snowWindEnabled": flag}, {})
        borrowed = {"snowWindEnabled": flag}
        self.assertEqual(closed([update], providers_for([update], module, borrowed, {})), [])
        self.assertEqual(closed([update, byte], providers_for([update, byte], module, borrowed, {})),
                         [update, byte])

    def test_weapon_view_keeps_main_record_base_unmodified(self):
        body = Object(None, ".text", 0x80150000, 16, [], {}, {"gWeaponInfo": 0x80132B80})
        owners = {"gWeaponInfo": 0x80132B70, "gWeaponInfoFlags": 0x80132B80}
        for module in ("OBJ_FNPC", "OBJ_INTR", "OBJ_GEN"):
            with self.subTest(module=module):
                scope = {"id": module, "functions": []}
                resident = providers_for([body], scope, owners, {})
                self.assertEqual(closed([body], resident), [body] if module != "OBJ_GEN" else [])
        self.assertEqual(owners["gWeaponInfo"], 0x80132B70)


if __name__ == "__main__":
    unittest.main()
