import sys
from pathlib import Path
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import movie_card_events as events


class MovieCardEventsTests(unittest.TestCase):
    def setUp(self):
        self.base = 0x80146950
        self.manifest = events.sdk.load_manifest()
        self.units = [dict(name=row["name"], function=row["name"], file=row["target_file"],
                           offset=int(row["address"], 16) - self.base, size=row["size"],
                           target_sha256=row["target_sha256"], sdk=True, recovered=True)
                      for row in self.manifest["functions"] if row["module_id"] in events.MODULES]

    def test_public_inventory_requires_complete_providers(self):
        records = events._records(self.manifest, self.units, self.base)
        providers = {n: u["address"] for n, _, u in records}
        names = {u["name"] for _, _, u in records}
        self.assertEqual(len(names), 38)
        self.assertEqual(providers["MemCardStart"], 0x80148240)
        self.assertEqual(providers["PrivateVSyncCallback"], 0x80149820)
        self.assertEqual(providers["MemCardAccept"], 0x80148674)
        for symbol in ("MemCardStart", "PrivateVSyncCallback", "UserFuncInit", "_card_start"):
            row, = [u for u in self.units if u["name"].endswith("_" + symbol)]
            with self.subTest(symbol=symbol), patch.dict(row, offset=row["offset"] + 4):
                with self.assertRaises(ValueError):
                    events._records(self.manifest, self.units, self.base)

    def test_dispatch_owner_must_cover_all_three_tables(self):
        owner = SimpleNamespace(path=None, start=0x80146958, imports={})
        elf = {"sections": [{"name": ".rel.rodata", "data": b""}]}
        with patch.object(events.tables, "read_elf", return_value=elf):
            with self.assertRaisesRegex(ValueError, "Wrong MOVIE switch"):
                events.tables._switches(owner)

    def test_event_storage_cannot_shrink(self):
        with self.assertRaisesRegex(ValueError, "event fields"):
            events.tables.fields({"movieCardEvents": (0x8014BF40, 128)})

    def test_resident_providers_must_match_name_and_value(self):
        obj = SimpleNamespace(xrefs={8: "VSyncCallbacks"})
        with patch.object(events.sdk, "resolve_expression", return_value=0x800F7A54):
            for resident in ({"VSync": 0x800F7A54}, {"VSyncCallbacks": 0x800F7A58}):
                with self.assertRaisesRegex(ValueError, "Missing MOVIE card provider"):
                    events._reference({}, obj, ("sym", 8), {}, {}, [], resident)

    def test_events_storage_cannot_extend_into_userfunc(self):
        obj = SimpleNamespace(sections={61446: SimpleNamespace(name=".bss")})
        module = {"id": "MOVIE_LIBMCRD_EVENTS"}
        with patch.object(events.sdk, "resolve_expression", return_value=0x8014BFD0):
            with self.assertRaisesRegex(ValueError, "Unowned MOVIE card storage"):
                events._reference(module, obj, ("secbase", 61446), {}, {}, [], {})

    def test_regional_switch_keeps_source_label_and_relocates_owner(self):
        obj = SimpleNamespace(sections={61441: SimpleNamespace(name=".rdata")})
        module = {"id": "MOVIE_LIBMCRD_EVENTS"}
        shift = -0x318
        args = (module, obj, ("secbase", 61441), {}, {}, [], {})
        with patch.object(events.sdk, "resolve_expression", return_value=0x80146BF8 + shift):
            self.assertEqual(events._reference(*args, shift=shift), ("D_80146B94", 0x80146B94 + shift, 100))
            with self.assertRaisesRegex(ValueError, "Unowned"):
                events._reference(*args)


if __name__ == "__main__":
    unittest.main()
