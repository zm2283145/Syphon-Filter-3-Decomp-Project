import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import source_units  # noqa: E402


class SourceUnitTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        root = Path(temp.name)
        self.enterContext(patch.object(source_units, "ROOT", root))
        self.row = dict(source_path="src/main/example.c", name="first")
        self.path = root / self.row["source_path"]
        self.path.parent.mkdir(parents=True)
        self.first = b"/* SF3 unit: pair | first second */\r\nint x;\r\n\r\n"
        self.last = b"/* SF3 unit: single | third */\r\nint y;\r\n"
        self.path.write_bytes(self.first + self.last)

    def test_group_and_overlay_select_only_their_own_input(self):
        group = dict(self.row, items=[dict(name="second"), dict(name="first")])
        overlay = dict(self.row, function="third")
        self.assertEqual(source_units.key(group), (self.row["source_path"], "pair"))
        self.assertEqual(source_units.contents(group), b"int x;\n")
        self.assertEqual(source_units.contents(overlay), b"int y;")
        group["items"].append(dict(name="third"))
        with self.assertRaisesRegex(ValueError, "Mixed"):
            source_units.contents(group)

    def test_bad_boundaries_cannot_merge_inputs(self):
        for tail in (self.first, self.last.replace(b"third", b"second"),
                     self.last.replace(b" | ", b": "), b"/* SF3 unit: empty | x */\n\n"):
            with self.subTest(tail=tail), self.assertRaises(ValueError):
                self.path.write_bytes(self.first + tail)
                source_units.contents(self.row)
