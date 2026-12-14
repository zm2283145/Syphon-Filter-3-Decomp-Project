"""BNR remnant mode (match-ovl r22): a module byte-identical to another game's BNR (OBJ_SCEN.BNR is the
SF2 module). Foreign absolute references are checked word for word per site and never bound to SF3."""
import hashlib
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from match_bnr_modules import remnant, verify_remnant_body, verify_remnant_payload  # noqa: E402

JAL = 0x0C000000 | ((0x80012CE4 >> 2) & 0x03FFFFFF)
WORDS = [JAL, 0, 0x3C028012, 0x8C42209C, 0x03E00008, 0]


def body(words):
    return struct.pack(f"<{len(words)}I", *words)


def row(words=WORDS, **changes):
    data = body(words)
    value = dict(name="OBJ_SCEN_TEST", file_offset=0, size=len(data),
                 target_sha256=hashlib.sha256(data).hexdigest(),
                 linker_symbols={"scenCallee_80012CE4": "0x80012CE4", "D_8012209C": "0x8012209C"},
                 foreign_references={"scenCallee_80012CE4": {"address": "0x80012CE4", "sites": [0]},
                                     "D_8012209C": {"address": "0x8012209C", "sites": [[8, 12]]}})
    value.update(changes)
    return value


class BnrRemnantTests(unittest.TestCase):
    def test_declared_foreign_sites_verify(self):
        verify_remnant_body(row(), body(WORDS))

    def test_wrong_foreign_target_fails(self):
        bad = row(linker_symbols={"scenCallee_80012CE4": "0x80012CE8", "D_8012209C": "0x8012209C"},
                  foreign_references={"scenCallee_80012CE4": {"address": "0x80012CE8", "sites": [0]},
                                      "D_8012209C": {"address": "0x8012209C", "sites": [[8, 12]]}})
        with self.assertRaises(ValueError):
            verify_remnant_body(bad, body(WORDS))
        data = row(foreign_references={"scenCallee_80012CE4": {"address": "0x80012CE4", "sites": [0]},
                                       "D_8012209C": {"address": "0x8012209C", "sites": [[8, 12]]}})
        changed = WORDS.copy()
        changed[3] = 0x8C4220A0
        data.update(size=len(body(changed)), target_sha256=hashlib.sha256(body(changed)).hexdigest())
        with self.assertRaises(ValueError):
            verify_remnant_body(data, body(changed))

    def test_undeclared_sites_fail(self):
        for symbol, entry in (("scenCallee_80012CE4", {"address": "0x80012CE4", "sites": [16]}),
                              ("D_8012209C", {"address": "0x8012209C", "sites": [[0, 12]]})):
            references = dict(row()["foreign_references"], **{symbol: entry})
            with self.subTest(symbol=symbol), self.assertRaises(ValueError):
                verify_remnant_body(row(foreign_references=references), body(WORDS))
        references = {"D_8012209C": {"address": "0x8012209C", "sites": [[8, 12]]}}
        with self.assertRaises(ValueError):  # the jal at +0 is no longer declared
            verify_remnant_body(row(foreign_references=references,
                                    linker_symbols={"D_8012209C": "0x8012209C"}), body(WORDS))

    def test_remnant_declaration_and_payload_fingerprints(self):
        module = dict(name="OBJ_SCEN.BNR", file_sha256="ab" * 32, remnant_of="SF2 OBJ_SCEN.BNR",
                      remnant_payload_sha256="ab" * 32)
        self.assertTrue(remnant(module))
        self.assertFalse(remnant(dict(name="OBJ_X.BNR", file_sha256="ab" * 32)))
        for change in (dict(remnant_payload_sha256="cd" * 32), dict(remnant_of="SF1 OBJ_SCEN.BNR")):
            with self.subTest(change=change), self.assertRaises(ValueError):
                remnant(dict(module, **change))
        data = body(WORDS)
        payload = dict(code=dict(start="0x0", end=hex(len(data)), sha256=hashlib.sha256(data).hexdigest()),
                       functions=[dict(row(), incoming_sha256=hashlib.sha256(data).hexdigest())])
        verify_remnant_payload(payload, {"OBJ_SCEN_TEST": data})
        with self.assertRaises(ValueError):
            verify_remnant_payload(payload, {"OBJ_SCEN_TEST": body([0] * len(WORDS))})


if __name__ == "__main__":
    unittest.main()