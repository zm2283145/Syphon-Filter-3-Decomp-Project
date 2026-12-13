import hashlib
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from match_bnr_modules import verify_body  # noqa: E402

HOOK = "0x80122018"  # gObjectInteractionCallback (sdata word, initially NULL)
# lui v0,0x8012; lw v0,0x2018(v0); nop; beqz v0,+3; nop; lh a0,2(s4); jalr v0; nop; jr ra; nop
WORDS = [0x3C028012, 0x8C422018, 0, 0x10400003, 0, 0x86840002, 0x0040F809, 0, 0x03E00008, 0]


def row_for(words, calls):
    body = struct.pack(f"<{len(words)}I", *words)
    load = {"sites": [0, 4], "first_word_sha256": "0" * 64}
    if calls is not None:
        load["indirect_calls"] = calls
    return body, dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(), call_sites={},
                      linker_symbols={"hook": HOOK}, main_word_loads={"hook": load})


class IndirectWordCallTests(unittest.TestCase):
    def test_call_through_loaded_word_verifies(self):
        body, row = row_for(WORDS, [[4, 24]])
        verify_body(row, body)

    def test_undeclared_jalr_rejected(self):
        body, row = row_for(WORDS, None)
        with self.assertRaises(ValueError):
            verify_body(row, body)

    def test_rejections(self):
        cases = {
            "call site not jalr": (WORDS, [[4, 20]]),
            "load site not declared": (WORDS, [[0, 24]]),
            "duplicate": (WORDS, [[4, 24], [4, 24]]),
            "register redefined": (WORDS[:5] + [0x86820002] + WORDS[6:], [[4, 24]]),
            "other register": (WORDS[:6] + [0x0060F809] + WORDS[7:], [[4, 24]]),
            "branch into sequence": (WORDS[:8] + [0x1000FFFC, 0], [[4, 24]]),
        }
        for name, (words, calls) in cases.items():
            body, row = row_for(words, calls)
            with self.subTest(name), self.assertRaises((ValueError, KeyError, TypeError)):
                verify_body(row, body)


if __name__ == "__main__":
    unittest.main()