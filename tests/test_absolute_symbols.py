import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "regional/tools"))

import match_shared  # noqa: E402
import match_regional_overlays as mro  # noqa: E402

EVIDENCE = "0x11DB0 is the size of BIN/INIT.OVL, loaded with a lui/addiu %hi/%lo split"


class AbsoluteSymbolTests(unittest.TestCase):
    """Link-time constants are narrow and carry identity evidence."""

    def row(self, value="0x00011DB0", evidence=EVIDENCE):
        row = dict(name="ClearHeapBelow", absolute_symbols={"init_size": value})
        if evidence is not None:
            row["absolute_symbols_evidence"] = {"init_size": evidence}
        return row

    def test_evidenced_constant_is_accepted(self):
        match_shared.validate_absolute_evidence(self.row())
        match_shared.validate_absolute_evidence(dict(name="x"))

    def test_missing_or_thin_evidence_is_refused(self):
        for evidence in (None, "", "size"):
            with self.assertRaises(ValueError):
                match_shared.validate_absolute_evidence(self.row(evidence=evidence))

    def test_value_must_be_a_small_aligned_constant(self):
        for value in ("0x00000000", "0x00200000", "0x80123456", "0x00011DB2", "11DB0"):
            with self.assertRaises(ValueError):
                match_shared.validate_absolute_evidence(self.row(value=value))

    def test_evidence_for_undeclared_symbol_is_refused(self):
        row = self.row()
        row["absolute_symbols_evidence"]["other"] = EVIDENCE
        with self.assertRaises(ValueError):
            match_shared.validate_absolute_evidence(row)

    def test_regional_overlay_constants_split_from_addresses(self):
        group = dict(absolute_symbols={"init_size": "0x00011DB0"})
        symbols = {"EGSMemAvail": "0x80026264", "init_size": "0x00011E00"}
        self.assertEqual(mro.split_constants(group, symbols), {"init_size": "0x00011E00"})
        self.assertEqual(symbols, {"EGSMemAvail": "0x80026264"})
        self.assertEqual(mro.split_constants(group, {}), {"init_size": "0x00011DB0"})
        self.assertIsNone(mro.split_constants(dict(), {"a": "0x80010000"}))


if __name__ == "__main__":
    unittest.main()