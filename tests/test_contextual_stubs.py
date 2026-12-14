import hashlib
import json
from pathlib import Path
import struct
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import contextual_stubs as stubs
import match_shared


class ContextualStubTests(unittest.TestCase):
    def test_exception_is_closed(self):
        rows = json.loads(match_shared.MANIFEST.read_text())["functions"]
        code = {int(row["address"], 16): row for row in rows}
        stubs.check_scope(code)
        address = 0x8002D5C8
        for changes in ({address: dict(code[address], size=12)},
                        {address: dict(code[address], name="Other")},
                        {address: None}, {0x80010004: code[address]}):
            with self.assertRaises(ValueError):
                stubs.check_scope({**code, **changes})

    def test_context_must_be_unique_at_the_right_offset(self):
        window = bytes(range(40))
        address = 0x80010010
        image = bytes(2048) + window
        with patch.dict(stubs.STUBS, {address: ("test", hashlib.sha256(window).hexdigest(), ())}):
            stubs.check_window(address, window, image)
            for context, raw in ((window, image + window), (window, b"x" + image),
                                 (window[::-1], image), (window[16:24], image)):
                with self.assertRaises(ValueError):
                    stubs.check_window(address, context, raw)

    def test_jal_and_pointer_are_not_interchangeable(self):
        address = 0x80042088
        for pointer, word in ((False, 0x0C010822), (True, address)):
            payload = struct.pack("<I", word)
            stubs.check_ingress(address, 0x8002E6C8, payload, pointer)
            for other, kind in ((payload, not pointer), (b"", pointer),
                                (struct.pack("<I", word + 1), pointer)):
                with self.assertRaises(ValueError):
                    stubs.check_ingress(address, 0x8002E6C8, other, kind)
