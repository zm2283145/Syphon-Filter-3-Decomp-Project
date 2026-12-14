import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from combined_link import Object, closed
from link_bnr import providers_for


class NativeBnrLinkTests(unittest.TestCase):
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


if __name__ == "__main__":
    unittest.main()
