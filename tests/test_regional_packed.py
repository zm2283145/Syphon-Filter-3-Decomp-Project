import unittest
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "regional/tools"))
import report_regional as report
import pal_bnr


class CompleteModules(unittest.TestCase):
    def test_packed_ownership_is_contiguous_for_each_retail_image(self):
        for version in report.select(None):
            with self.subTest(build=version["build"]):
                scopes, missing = report.report_scopes(version)
                rows = report.regional_bnr_rows(version, scopes)
                self.assertFalse(missing)
                self.assertEqual(len(rows), 128)
                self.assertEqual(sum(r["size"] for r in rows), 73008)
                self.assertEqual(sum(r["size"] for r in rows if r.get("inherited")), 3032)
                for scope in scopes:
                    if "module" not in scope:
                        continue
                    cursor = 0
                    for r in rows:
                        if r["file"] == scope["file"]:
                            self.assertEqual(cursor, r["file_offset"])
                            cursor += r["size"]
                    self.assertEqual(cursor, int(scope["code_end"], 16))

    def test_missing_native_provider_cannot_be_guessed(self):
        with self.assertRaises(KeyError):
            pal_bnr.relocate(report.select(None)[0], {}, "0x80021000")

    def test_localized_callers_must_agree(self):
        b = report.select(["SCES_036.98_MAIN"])[0]
        main = report.ledger_for(b)["functions"]
        next(r for r in main if "InterfaceMessage" in r.get("group_linker_symbols", {}))[
            "group_linker_symbols"]["InterfaceMessage"] = "0x80010000"
        with self.assertRaisesRegex(ValueError, "Inconsistent MAIN calls"):
            pal_bnr.providers(b, main, report.overlay_rows_in_scope(b))
