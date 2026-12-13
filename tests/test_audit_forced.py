import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_forced  # noqa: E402


class AuditForcedTest(unittest.TestCase):
    def test_committed_forced_rows_are_flagged(self):
        errors, totals, inline = audit_forced.audit()
        self.assertEqual(errors, [])
        self.assertEqual(set(totals), {"MAIN", "OVERLAY"})
        self.assertEqual(set(inline), {"MAIN", "OVERLAY"})

    def test_scratchpad_switch_words(self):
        # lui at,0x1f80; sw sp,1020(at); lui sp,0x1f80; ori sp,sp,0x3dc; lw sp,1020(sp)
        for w in (0x3C011F80, 0xAC3D03FC, 0x3C1D1F80, 0x37BD03DC, 0x8FBD03FC):
            self.assertTrue(audit_forced.switch_word(w), hex(w))
        for w in (0x0C004000, 0x00000000, 0x02002021, 0x8FA40010):
            self.assertFalse(audit_forced.switch_word(w), hex(w))

    def test_scratch_call_words(self):
        # jal, nop, move a0,s0 (addu), move a1,s1 (or), addiu a2,zero,5, lui a3,0x8001
        for w in (0x0C004000, 0x00000000, 0x02002021, 0x02202825, 0x24060005, 0x3C078001):
            self.assertTrue(audit_forced.call_word(w), hex(w))
        # move s0,a0 (writes s0), lw a0,16(sp), jalr ra
        for w in (0x00808021, 0x8FA40010, 0x0200F809):
            self.assertFalse(audit_forced.call_word(w), hex(w))

    def test_inline_row_field_checks(self):
        errors = []
        row = {"name": "x", "address": "0x80013154", "size": 64, "original_inline_asm": "other"}
        audit_forced.check_inline(row, "t:x", errors, {})
        self.assertTrue(errors and "must be one of" in errors[0])
        errors = []
        row.update(original_inline_asm="scratch_call", original_inline_asm_ranges=[["0x80013150", "0x80013160"]])
        row["source_path"] = "tests/test_audit_forced.py"  # contains the __asm__ marker text below
        audit_forced.check_inline(row, "t:x", errors, {"SCUS_946.40": None})
        self.assertEqual(errors, ["t:x: scratch_call asm is forced C: forced_match must name scratch_call_asm",
                                  "t:x: inline asm range 0x80013150-0x80013160 outside the routine"])
        errors = []
        row.update(forced_match=["scratch_call_asm: switch + argument move + jal + restore in one asm"],
                   original_inline_asm_ranges=[["0x80013154", "0x80013168"]])
        audit_forced.check_inline(row, "t:x", errors, {"SCUS_946.40": None})
        self.assertEqual(errors, [])
        self.assertIsNone(audit_forced.parse_ranges([["0x10", "0x10"]]))
        self.assertEqual(audit_forced.parse_ranges(["0x10-0x18"]), [(0x10, 0x18)])

    def test_debug_break_is_a_known_kind(self):
        self.assertIn("debug_break", audit_forced.KINDS)


# __asm__ (marker for test_inline_row_field_checks)

if __name__ == "__main__":
    unittest.main()