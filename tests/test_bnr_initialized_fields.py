import hashlib
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from match_bnr_modules import verify_body, verify_initialized_record_owners  # noqa: E402

RECORD = 0x80121D5C
# lui v0,0x8012; lh v0,0x1D5E(v0) / lui v1,0x8012; sw a0,0x1D64(v1) / lui v0,0x8012; lhu v0,0x1D60(v0) / jr ra; nop
WORDS = [0x3C028012, 0x84421D5E, 0x3C038012, 0xAC641D64, 0x3C028012, 0x94421D60, 0x03E00008, 0]
FIELDS = [["load_halfword", 0, 4, 2], ["store_word", 8, 12, 8], ["load_uhalfword", 16, 20, 4]]


def row_for(words, evidence, symbol=hex(RECORD)):
    body = struct.pack(f"<{len(words)}I", *words)
    return body, dict(size=len(body), target_sha256=hashlib.sha256(body).hexdigest(), call_sites={},
                      linker_symbols={"record": symbol},
                      main_initialized_field_accesses={"record": evidence})


class InitializedFieldAccessTests(unittest.TestCase):
    def test_fields_of_initialized_record_verify(self):
        body, row = row_for(WORDS, {"size": 12, "accesses": FIELDS})
        verify_body(row, body)

    def test_rejections(self):
        cases = {
            "field past record": {"size": 8, "accesses": FIELDS},
            "addend mismatch": {"size": 12, "accesses": [["load_halfword", 0, 4, 4]] + FIELDS[1:]},
            "wrong width": {"size": 12, "accesses": [["load_word", 0, 4, 2]] + FIELDS[1:]},
            "store as load": {"size": 12, "accesses": [FIELDS[0], ["load_word", 8, 12, 8], FIELDS[2]]},
            "duplicate site": {"size": 12, "accesses": FIELDS + [FIELDS[0]]},
            "empty": {"size": 12, "accesses": []},
            "missing size": {"accesses": FIELDS},
            "negative addend": {"size": 12, "accesses": [["load_halfword", 0, 4, -2]]},
            "short entry": {"size": 12, "accesses": [["load_halfword", 0, 4]]},
        }
        for name, evidence in cases.items():
            body, row = row_for(WORDS, evidence)
            with self.subTest(name), self.assertRaises((ValueError, KeyError, TypeError)):
                verify_body(row, body)

    def test_split_lui_and_register_mismatch_rejected(self):
        for index, value in ((1, 0x84621D5E), (2, 0x3C038011), (0, 0x3C028012 | (1 << 21))):
            words = WORDS.copy()
            words[index] = value
            body, row = row_for(words, {"size": 12, "accesses": FIELDS})
            with self.subTest(index=index), self.assertRaises(ValueError):
                verify_body(row, body)

    def test_record_must_be_writable_initialized_data(self):
        # A BSS address and an rdata record with a store are refused; an rdata record with loads only is allowed.
        body, row = row_for(WORDS, {"size": 12, "accesses": FIELDS}, symbol="0x80122554")
        with self.assertRaises(ValueError):
            verify_body(row, body)
        loads = [0x3C028011, 0x8442E002, 0x03E00008, 0]
        body, row = row_for(loads, {"size": 4, "accesses": [["load_halfword", 0, 4, 2]]}, symbol="0x8010E000")
        verify_body(row, body)
        stores = [0x3C028011, 0xA440E002, 0x03E00008, 0]
        body, row = row_for(stores, {"size": 4, "accesses": [["store_halfword", 0, 4, 2]]}, symbol="0x8010E000")
        with self.assertRaises(ValueError):
            verify_body(row, body)

    def test_record_owner_cover(self):
        memory = bytes(range(32))
        native = lambda address, size: memory[address - 0x1000:address - 0x1000 + size]  # noqa: E731

        def owner(address, size, section="sdata"):
            return dict(address=hex(address), size=size, section=section,
                        target_sha256=hashlib.sha256(native(address, size)).hexdigest())
        owners = [owner(0x1000, 2), owner(0x1002, 2), owner(0x1004, 4), owner(0x1008, 4), owner(0x100C, 8)]
        verify_initialized_record_owners("r", 0x1000, 12, owners, native)
        for address, size, changed in ((0x1001, 11, owners), (0x1000, 10, owners),
                                       (0x1000, 12, owners[:2] + owners[3:]),
                                       (0x1000, 12, owners[:1] + [owner(0x1002, 2, "data")] + owners[2:]),
                                       (0x1000, 12, owners[:1] + [dict(owner(0x1002, 2), target_sha256="0" * 64)]
                                        + owners[2:]),
                                       (0x1000, 12, [owner(0x1000, 12, "rdata")])):
            with self.subTest(address=address, size=size), self.assertRaises(ValueError):
                verify_initialized_record_owners("r", address, size, changed, native)


if __name__ == "__main__":
    unittest.main()
