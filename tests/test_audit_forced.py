import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_forced  # noqa: E402


class AuditForcedTest(unittest.TestCase):
    def test_committed_forced_rows_are_flagged(self):
        errors, totals = audit_forced.audit()
        self.assertEqual(errors, [])
        self.assertEqual(set(totals), {"MAIN", "OVERLAY"})


if __name__ == "__main__":
    unittest.main()
