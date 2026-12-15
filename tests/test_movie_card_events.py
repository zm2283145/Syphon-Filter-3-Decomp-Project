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
                      for row in self.manifest["functions"] if row["module_id"] in events.STORAGE]

    def test_public_inventory_requires_complete_providers(self):
        objects, providers, names = events.inputs(self.units, self.base, None, {})
        self.assertEqual(objects, [])
        self.assertEqual(len(names), 24)
        self.assertEqual(providers["MemCardStart"], 0x80148240)
        self.assertEqual(providers["PrivateVSyncCallback"], 0x80149820)
        self.assertNotIn("MemCardAccept", providers)
        for symbol in ("MemCardStart", "PrivateVSyncCallback", "UserFuncInit", "_card_start"):
            row, = [u for u in self.units if u["name"].endswith("_" + symbol)]
            with self.subTest(symbol=symbol), patch.dict(row, offset=row["offset"] + 4):
                with self.assertRaises(ValueError):
                    events.inputs(self.units, self.base, None, {})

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


if __name__ == "__main__":
    unittest.main()
