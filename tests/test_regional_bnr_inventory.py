import hashlib
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional/tools"))
from bnr_inventory import JR_RA, bounds, describe
from report_regional import (bnr_match_rows, bnr_reference_rows, bnr_scopes, file_categories,
                             ledger_for, peer_bss_bindings, regional_bindings, select, verify_physics_calls,
                             verify_startup_bss)


class RegionalBnrInventoryTests(unittest.TestCase):
    def test_startup_bss_requires_the_native_clear_loop_and_both_bounds(self):
        version = dict(entry="0x80010000", code_end_exclusive="0x80100000",
                       startup_bss=dict(start="0x8012F000", end="0x80141000"))
        loop = struct.pack("<9I", 0x3C028013, 0x2442F000, 0x3C038014, 0x24631000,
                           0xAC400000, 0x24420004, 0x0043082B, 0x1420FFFC, 0)
        verify_startup_bss(version, lambda address, size: loop)
        for index in (1, 3, 4, 7):
            changed = bytearray(loop)
            changed[index * 4] ^= 4
            with self.subTest(index=index), self.assertRaisesRegex(ValueError, "clear loop"):
                verify_startup_bss(version, lambda address, size: changed)

    def test_hashes_separate_the_final_delay_slot_from_the_tail(self):
        body = struct.pack("<4I", JR_RA, 0, JR_RA, 0x24020001)
        first = describe(body + b"\0\0", bounds(body + b"\0\0"))
        second = describe(body + b"\0\1", bounds(body + b"\0\1"))
        self.assertEqual(first["code_end"], len(body))
        self.assertEqual(first["code_sha256"], second["code_sha256"])
        self.assertNotEqual(first["tail_sha256"], second["tail_sha256"])
        self.assertFalse(first["tail_nonzero"])
        self.assertTrue(second["tail_nonzero"])

    def test_truncated_last_return_leaves_scope_unknown(self):
        body = struct.pack("<3I", JR_RA, 0, JR_RA)
        result = describe(body, bounds(body))
        self.assertEqual(result["scope"], "unknown")
        self.assertNotIn("code_sha256", result)

    def test_selects_region_and_counts_identical_payload_only_once(self):
        body = struct.pack("<2I", JR_RA, 0)
        known = dict(describe(body, len(body)), placements={"pal-f": 3, "pal-i": 1})
        unknown = dict(describe(b"not bounded", None), placements={"pal-f": 1})
        inventory = {"modules": {
            "OBJ_A.BNR": {"shared_hash": known},
            "OBJ_B.BNR": {"shared_hash": known},
            "OBJ_C.BNR": {"unknown_hash": unknown},
        }}
        scopes, unmapped = bnr_scopes({"build": "pal-f"}, inventory)
        self.assertEqual([(row["file"], row["code_start"], row["code_end"]) for row in scopes],
                         [("BNR/OBJ_A.BNR", "0x0", "0x8")])
        self.assertEqual(file_categories(scopes[0]), ["overlay_code", "bnr_code", "overlay_obj_a"])
        self.assertEqual([row["file"] for row in unmapped], ["OBJ_C.BNR"])
        self.assertEqual(bnr_scopes({"build": "pal-g"}, inventory), ([], []))

    def test_conflicting_main_word_and_unmoved_helper_evidence_is_rejected(self):
        providers = ledger_for(select([])[0])["functions"]
        shared = bnr_reference_rows()
        for symbol in ("gGobjArray", "EGSMathFIXMul", "gCobjDummySector_Gobj", "CobjRemoveBulletCollisionBoxGobj",
                       "RotMatrixYXZ"):
            conflict = {"group_linker_symbols": {symbol: "0x80000000"}, "name": "Other"}
            with self.subTest(symbol=symbol), self.assertRaisesRegex(ValueError, "Inconsistent BNR reference"):
                regional_bindings([*providers, conflict], shared)

    def test_physics_requires_independent_caller_and_all_packed_sites(self):
        call = struct.pack("<I", 0x0C004000)
        wrong = struct.pack("<I", 0x0C004001)
        routine = bytes(16)
        owner = "iEGSDisplaySortScreenWashOut"
        shared = {"memset": dict(name="memset", size=16, target_sha256=hashlib.sha256(routine).hexdigest())}
        row = dict(call_sites={"memset": [0, 4]}, linker_symbols={"memset": "0x800F6F00"})
        bindings = {("memset", "0x800F6F00"): "0x80010000"}

        def verify(caller, packed):
            providers = {owner: dict(name=owner, address="0x80020000", size=4,
                                     target_sha256=hashlib.sha256(caller).hexdigest())}
            memory = {0x80010000: routine, 0x80020000: caller}
            verify_physics_calls({}, lambda a, size: memory[a][:size], providers, row, packed, shared, bindings)

        verify(call, call + call)
        with self.assertRaisesRegex(ValueError, "independent physics call"):
            verify(wrong, call + call)
        with self.assertRaisesRegex(ValueError, "Wrong PARA call"):
            verify(call, call + wrong)

    def test_collision_pair_requires_exact_second_boundary(self):
        providers = ledger_for(select([])[0])["functions"]
        shifted = [dict(p, address=hex(int(p["address"], 16) + 4)) if p["name"] == "CobjInit" else p
                   for p in providers]
        with self.assertRaisesRegex(ValueError, "collision wrapper boundaries"):
            regional_bindings(shifted, bnr_reference_rows())

    def test_path_vector_requires_contiguous_anchored_data(self):
        providers = ledger_for(select([])[0])["functions"]
        shared = bnr_reference_rows()
        shared["gExploShakeVector"]["size"] -= 4
        with self.assertRaisesRegex(ValueError, "Noncontiguous path data"):
            regional_bindings(providers, shared)

    def test_unlinked_proofs_only_accept_address_independent_bodies(self):
        scope = {"module": "OBJ_A.BNR", "file": "BNR/OBJ_A.BNR",
                 "file_sha256": "verified", "code_end": "0x18"}
        proof = {"OBJ_A.BNR": {"payloads": ["verified"], "functions": ["Leaf"]}}
        leaf = {"name": "Leaf", "file_offset": 8, "size": 8, "relative_entry_chain": [[0, 8]]}
        module = {"id": "OBJ_A", "name": "OBJ_A.BNR", "functions": [leaf]}
        self.assertEqual(bnr_match_rows([dict(scope, file_sha256="changed")], proof, [module]), [])
        self.assertEqual(bnr_match_rows([scope], proof, [module]),
                         [dict(leaf, file="BNR/OBJ_A.BNR", module_id="OBJ_A")])
        for mutation in ({"size": 20}, {"linker_symbols": {"Global": "0x80120000"}},
                         {"relative_entry_chain": []}):
            with self.subTest(mutation=mutation), self.assertRaisesRegex(ValueError, "regional BNR proof"):
                bnr_match_rows([scope], proof, [dict(module, functions=[dict(leaf, **mutation)])])

    def test_linked_body_requires_both_regional_main_and_local_owners(self):
        scope = dict(module="OBJ_A.BNR", file="BNR/OBJ_A.BNR", file_sha256="packed", code_end="0x40")
        leaf = dict(name="Leaf", file_offset=8, size=8, relative_entry_chain=[[0, 8]], target_sha256="leaf")
        caller = dict(name="Caller", file_offset=16, size=24, relative_entry_chain=[[4, 16]],
                      linker_symbols={"Play": "0x80010000"}, call_sites={"Play": [0]},
                      local_call_sites={"Leaf": [8]}, target_sha256="retail")
        module = dict(id="OBJ_A", name=scope["module"], functions=[leaf, caller])
        proof = dict(payloads=["packed"], functions=["Leaf"], linked_sha256={"packed": {"Caller": "pal"}})
        provider = dict(name="Play", us_address="0x80010000", address="0x80010100")

        def bind(entries, providers):
            return bnr_match_rows([scope], {scope["module"]: entries}, [module], providers)

        _, linked = bind(proof, [provider])
        self.assertEqual(linked["linker_symbols"], {"Play": "0x80010100"})
        self.assertEqual(linked["target_sha256"], "pal")
        self.assertEqual(linked["local_targets"], {"Leaf": 8})
        self.assertEqual(caller["linker_symbols"]["Play"], "0x80010000")
        for providers in ([], [dict(provider, us_address="0x80010004")], [provider, provider]):
            with self.assertRaisesRegex(ValueError, "regional MAIN provider"):
                bind(proof, providers)
        with self.assertRaisesRegex(ValueError, "same-module callee"):
            bind(dict(proof, functions=[]), [provider])
        unbound = bind(dict(proof, linked_sha256={"other": {"Caller": "pal"}}), [])
        self.assertEqual([row["name"] for row in unbound], ["Leaf"])
        caller.pop("relative_entry_chain")
        caller["parts_callback"] = {"register": 7, "setup": 0, "call": 8}
        with self.assertRaisesRegex(ValueError, "regional BNR proof"):
            bind(proof, [provider])
        parts = dict(proof, parts_incoming_sha256={"packed": {"Caller": "setup"}})
        self.assertEqual(bind(parts, [provider])[1]["incoming_sha256"], "setup")

    def test_bounded_provider_requires_the_selected_payload_fingerprint(self):
        scope = dict(module="OBJ_A.BNR", file="BNR/OBJ_A.BNR", file_sha256="packed", code_end="0x40")
        caller = dict(name="Caller", file_offset=16, size=24, relative_entry_chain=[[4, 16]],
                      linker_symbols={"DamageGOBJ": "0x8008DC04"}, call_sites={"DamageGOBJ": [0]})
        module = dict(id="OBJ_A", name=scope["module"], functions=[caller])
        entry = dict(payloads=["packed"], functions=[], linked_sha256={"packed": {"Caller": "pal"}},
                     main_reference_sha256={"other": {"DamageGOBJ": "unrelated"}})
        bindings = {("DamageGOBJ", "0x8008DC04"): "0x8008DCEC"}
        with self.assertRaisesRegex(ValueError, "provider fingerprint"):
            bnr_match_rows([scope], {scope["module"]: entry}, [module], bindings=bindings)

    def test_storage_requires_distinct_addresses_and_complementary_sites(self):
        words = {"0x801223CC": "0x801224F4", "0x80122394": "0x801224BC"}
        writer = dict(linker_symbols={"a": "0x801223CC", "b": "0x80122394"},
                      main_bss_word_stores={"a": [0, 4], "b": [8, 12]})
        reader = dict(linker_symbols={"a": "0x801223CC", "alias": "0x80122394"},
                      main_bss_word_addresses={"a": [16, 20], "alias": [60, 64]})
        pair = {"SF3ObjParaClearMainWords": writer, "SF3ObjParaStop": reader}
        bound = peer_bss_bindings("OBJ_PARA.BNR", pair, words)
        self.assertEqual(bound["SF3ObjParaStop"]["alias"], bound["SF3ObjParaClearMainWords"]["b"])
        with self.assertRaisesRegex(ValueError, "Incomplete BNR storage"):
            peer_bss_bindings("OBJ_PARA.BNR", pair, dict.fromkeys(words, "0x801224F4"))
        del reader["main_bss_word_addresses"]["alias"]
        with self.assertRaisesRegex(ValueError, "storage witness"):
            peer_bss_bindings("OBJ_PARA.BNR", pair, words)

    def test_dispatch_requires_the_named_init_owner_at_its_original_offset(self):
        scope = dict(module="OBJ_A.BNR", file="BNR/OBJ_A.BNR", file_sha256="packed", code_end="0x80")
        entry = dict(payloads=["packed"], functions=[], linked_sha256={"packed": {"Dispatch": "pal"}})
        row = dict(name="Dispatch", file_offset=0, size=112, init_call=dict(symbol="Create"),
                   linker_symbols={"Create": "0x8015ED78"}, call_sites={})
        module = dict(id="OBJ_A", name=scope["module"], dispatch_kinds=[1], functions=[row])
        owner = dict(file="BIN/INIT.OVL", name="Create", us_file_offset="0x404", link_address="0x8015EE80")

        def bind():
            return bnr_match_rows([scope], {scope["module"]: entry}, [module], init=[owner])

        with self.assertRaisesRegex(ValueError, "INIT provider"):
            bind()
        owner["us_file_offset"] = "0x400"
        linked, = bind()
        self.assertEqual(linked["linker_symbols"]["Create"], owner["link_address"])
        module["dispatch_kinds"] = []
        with self.assertRaisesRegex(ValueError, "regional BNR proof"):
            bind()

    def test_timer_registrar_must_be_owned_but_does_not_earn_credit(self):
        scope = dict(module="OBJ_A.BNR", file="BNR/OBJ_A.BNR", file_sha256="packed", code_end="0x80")
        registrar = dict(name="Queue", file_offset=8, size=64, relative_entry_chain=[[0, 8]],
                         linker_symbols={"SysExeTickQueueTimer": "0x80010000"},
                         call_sites={"SysExeTickQueueTimer": [32]})
        callback = dict(name="Callback", file_offset=72, size=24, timer_registrar="Queue",
                        linker_symbols={}, call_sites={})
        module = dict(id="OBJ_A", name=scope["module"], functions=[registrar, callback])
        entry = dict(payloads=["packed"], functions=[], linked_sha256={"packed": {"Callback": "pal"}})
        provider = dict(name="SysExeTickQueueTimer", us_address="0x80010000", address="0x80010100")

        def bind():
            return bnr_match_rows([scope], {scope["module"]: entry}, [module], [provider])

        with self.assertRaisesRegex(ValueError, "regional BNR proof"):
            bind()
        entry["timer_routes"] = {"packed": {"Callback": dict(registrar_sha256="body", incoming_sha256="setup")}}
        row, = bind()
        self.assertEqual(row["name"], "Callback")
        self.assertEqual(row["registrar"]["linker_symbols"]["SysExeTickQueueTimer"], "0x80010100")
        callback["timer_data"] = "unknown"
        with self.assertRaisesRegex(ValueError, "regional BNR proof"):
            bind()
        callback["timer_data"] = "null"
        registrar["relative_entry_chain"] = []
        with self.assertRaisesRegex(ValueError, "timer registrar"):
            bind()


if __name__ == "__main__":
    unittest.main()
