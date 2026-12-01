import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from match_shared import compile_worker, linker_script


class LinkerSymbolsTests(unittest.TestCase):
    def test_external_callee_preserves_group_text_address(self):
        script = linker_script(
            0x8007E85C, {"NPCDeltaToPathPoint", "NPCPathDeltaToAction"},
            {"GTEMath_VectorNormal": "0x80010B14"},
        )
        self.assertIn("GTEMath_VectorNormal = 0x80010B14;", script)
        self.assertIn(".text 0x8007E85C", script)

    def test_rejects_invalid_or_redefined_symbol_names(self):
        for symbol in ("bad; injected", "", "NPCDeltaToPathPoint",
                       "NPCPathDeltaToAction", 123):
            with self.subTest(symbol=symbol), self.assertRaises(ValueError):
                linker_script(
                    0x8007E85C, {"NPCDeltaToPathPoint", "NPCPathDeltaToAction"},
                    {symbol: "0x80010B14"},
                )

    def test_rejects_invalid_addresses_and_non_mapping_symbols(self):
        for value in (0x80010B14, "0x80010B14; injected", "0x80010B15",
                      "0x8000FFFC", "0x80200000"):
            with self.subTest(value=value), self.assertRaises(ValueError):
                linker_script(0x8007E85C, {"caller"}, {"callee": value})
        with self.assertRaises(ValueError):
            linker_script(0x8007E85C, {"caller"}, [])

    def test_rejects_inconsistent_symbols_before_compiling_group(self):
        manifest = {
            "compiler": "unused",
            "functions": [
                {"name": "first", "address": "0x80010000", "size": 8,
                 "source_path": "group.c",
                 "linker_symbols": {"callee": "0x80010B14"}},
                {"name": "second", "address": "0x80010008", "size": 8,
                 "source_path": "group.c",
                 "linker_symbols": {"callee": "0x80010B18"}},
            ],
        }
        with tempfile.TemporaryDirectory() as folder:
            with patch("match_shared.BUILD", Path(folder)), \
                    patch("match_shared.run_checked") as run:
                with self.assertRaisesRegex(ValueError, "Mixed compiler/linker"):
                    compile_worker(manifest)
                run.assert_not_called()


if __name__ == "__main__":
    unittest.main()
