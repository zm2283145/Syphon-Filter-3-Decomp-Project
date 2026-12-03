import hashlib
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from match_shared import compile_worker, linker_script, rdata_address


class JumpTableTests(unittest.TestCase):
    def test_rdata_is_placed_at_its_retail_address_only_when_configured(self):
        self.assertNotIn(".rdata", linker_script(0x8003713C, {"f"}, {}))
        script = linker_script(0x8003713C, {"f"}, {}, rdata_address=0x8010C174)
        self.assertIn(".rdata 0x8010C174 : SUBALIGN(4) { *(.rdata) *(.rodata) }", script)
        for bad in (0x8010C176, 0x7FFFFFFC, 0x80200000):
            with self.assertRaises(ValueError):
                linker_script(0x8003713C, {"f"}, {}, rdata_address=bad)

    def test_rdata_address_requires_a_table_fingerprint(self):
        row = {"name": "f", "rdata_address": "0x8010C174"}
        with self.assertRaises(ValueError):
            rdata_address(row)
        row["rdata_sha256"] = "0" * 64
        self.assertEqual(rdata_address(row), 0x8010C174)
        self.assertIsNone(rdata_address({"name": "g"}))


class AbsoluteSymbolsTests(unittest.TestCase):
    def test_declared_constant_is_defined_only_when_listed(self):
        assembly = "la $5,stream_size\nlui $2,%hi(stream_size)\naddiu $2,$2,%lo(stream_size)\n"
        script = linker_script(0x8002BC20, {"f"}, {}, assembly,
                               absolute_symbols={"stream_size": "0x0000A000"})
        self.assertIn("stream_size = 0x0000A000;", script)
        self.assertNotIn("stream_size", linker_script(0x8002BC20, {"f"}, {}, assembly))

    def test_rejects_addresses_bad_names_and_memory_use(self):
        for value in ("0x80010000", "0xA000", 0xA000, "0x0000A000; x"):
            with self.subTest(value=value), self.assertRaises(ValueError):
                linker_script(0x8002BC20, {"f"}, {}, absolute_symbols={"size": value})
        for symbol in ("f", "callee", "_gp", "bad name"):
            with self.subTest(symbol=symbol), self.assertRaises(ValueError):
                linker_script(0x8002BC20, {"f"}, {"callee": "0x80010B14"},
                              absolute_symbols={symbol: "0x0000A000"})
        with self.assertRaises(ValueError):
            linker_script(0x8002BC20, {"f"}, {}, "lw $2,size\n",
                          absolute_symbols={"size": "0x0000A000"})
        with self.assertRaises(ValueError):
            linker_script(0x8002BC20, {"f"}, {}, absolute_symbols=[])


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

    def test_accepts_compiler_declared_byte_data_at_unaligned_address(self):
        assembly = ".extern byte_flag, 1\nsb $2,byte_flag\nlbu $3,byte_flag\n"
        for address in ("0x80121EDB", "0x801FFFFF"):
            with self.subTest(address=address):
                script = linker_script(
                    0x8009107C, {"caller"}, {"byte_flag": address}, assembly)
                self.assertIn(f"byte_flag = {address};", script)
                self.assertIn(".text 0x8009107C : SUBALIGN(4)", script)
        self.assertIn("byte_flag = 0x80121EDB;", linker_script(
            0x8009107C, {"caller"}, {"byte_flag": "0x80121EDB"},
            ".extern byte_flag, 0x1\nla $2,byte_flag\n"))

    def test_byte_evidence_does_not_relax_other_address_safety(self):
        assembly = ".extern byte_flag, 1\nsb $2,byte_flag\n"
        for address in (None, True, 0x80121EDB, "0x80121EDB; injected",
                        "0x8000FFFF", "0x80200000"):
            with self.subTest(address=address), self.assertRaises(ValueError):
                linker_script(0x8009107C, {"caller"}, {"byte_flag": address}, assembly)
        for symbol in ("bad; injected", "caller", "", 123):
            with self.subTest(symbol=symbol), self.assertRaises(ValueError):
                linker_script(0x8009107C, {"caller"}, {symbol: "0x80121EDB"}, assembly)
        for address in (True, "0x8009107C", 0x8009107D, 0x8000FFFC, 0x80200000):
            with self.subTest(code_address=address), self.assertRaises(ValueError):
                linker_script(address, {"caller"}, {"byte_flag": "0x80121EDB"}, assembly)

    def test_unknown_wider_and_code_symbols_remain_word_aligned(self):
        for assembly in ("", ".extern byte_flag\n",
                         ".extern byte_flag, 0\n", ".extern byte_flag, 2\n",
                         ".extern byte_flag, 4\n", ".extern byte_flag, 16\n",
                         ".extern byte_flag, 1\n.extern byte_flag, 4\n",
                         ".extern byte_flag, 1\nj byte_flag\n",
                         ".extern byte_flag, 1\njal byte_flag\n"):
            with self.subTest(assembly=assembly), self.assertRaises(ValueError):
                linker_script(
                    0x8009107C, {"caller"}, {"byte_flag": "0x80121EDB"}, assembly)

    def test_reserved_gp_remains_word_aligned_despite_byte_evidence(self):
        assembly = ".extern _gp, 1\nsb $2,_gp\n"
        with self.assertRaises(ValueError):
            linker_script(0x8009107C, {"caller"}, {"_gp": "0x80121939"}, assembly)
        self.assertIn("_gp = 0x80121938;", linker_script(
            0x8009107C, {"caller"}, {"_gp": "0x80121938"}, assembly))

    def test_byte_object_still_requires_aligned_wider_accesses(self):
        for instruction in ("lw $2,byte_flag", "sw $2,byte_flag",
                            "lh $2,byte_flag", "lhu $2,byte_flag", "sh $2,byte_flag",
                            "lwc2 $2,byte_flag", "swc2 $2,byte_flag",
                            "lw $2,byte_flag+2", "lw $2,byte_flag+(1)",
                            "lbu $2,byte_flag+0xDE125"):
            with self.subTest(instruction=instruction), self.assertRaises(ValueError):
                linker_script(
                    0x8009107C, {"caller"}, {"byte_flag": "0x80121EDB"},
                    ".extern byte_flag, 1\n" + instruction + "\n")
        for instruction in ("lw $2,byte_flag+1", "lh $2,byte_flag+1",
                            "lwl $2,byte_flag", "lwr $2,byte_flag"):
            with self.subTest(instruction=instruction):
                linker_script(
                    0x8009107C, {"caller"}, {"byte_flag": "0x80121EDB"},
                    ".extern byte_flag, 1\n" + instruction + "\n")

    def test_compile_uses_byte_evidence_before_assembling_and_linking(self):
        root = Path(__file__).resolve().parents[1]
        code = bytes(4)
        manifest = {
            "compiler": "unused", "compiler_flags": [], "assembler_version": "2.77",
            "version": "test",
            "functions": [
                {"name": "caller", "address": "0x8009107C", "size": 4,
                 "source_path": "group.c",
                 "target_sha256": hashlib.sha256(code).hexdigest(),
                 "linker_symbols": {"byte_flag": "0x80121EDB"}},
            ],
        }
        with tempfile.TemporaryDirectory(dir=root) as folder:
            build = Path(folder)

            def run(args, **kwargs):
                if args[0].endswith("/cc1"):
                    (build / "group" / "module.s").write_text(
                        ".extern byte_flag, 1\nsb $0,byte_flag\n")
                if args[0] == "mipsel-linux-gnu-ld":
                    self.assertIn("byte_flag = 0x80121EDB;",
                                  (build / "group" / "module.ld").read_text())

            linked = {"sections": [{"name": ".text", "data": code, "size": 4, "flags": 6}],
                      "symbols": [{"name": "caller", "type": 2, "value": 0x8009107C}]}
            with patch("match_shared.BUILD", build), \
                    patch("match_shared.run_checked", side_effect=run) as checked, \
                    patch("match_shared.read_elf", return_value=linked), \
                    patch("match_shared.function_bytes", return_value=code):
                compile_worker(manifest)
                self.assertEqual(checked.call_count, 4)
            self.assertTrue(json.loads(
                (build / "build.json").read_text())["functions"][0]["exact"])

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
