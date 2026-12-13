"""SDK source ownership and CI compilation checks without proprietary inputs."""
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match_sdk


class SdkSourceTests(unittest.TestCase):
    def test_sdk_source_must_be_in_the_matching_library_range(self):
        manifest = json.loads(match_sdk.MANIFEST.read_text())
        row = next(r for r in manifest["functions"] if "source_path" in r)
        for changes in ({"source_path": "../external.c"}, {"library": "LIBGPU.LIB"},
                        {"module": "TYPE"}, {"source_provenance": ""},
                        {"name": "snd_MakeVolumes", "symbol": "snd_MakeVolumes",
                         "address": "0x800FE9C4", "library": "989SND.LIB"}):
            with self.subTest(changes=changes), tempfile.TemporaryDirectory() as tmp:
                changed = dict(manifest, functions=[dict(r, **changes) if r is row else r
                                                    for r in manifest["functions"]])
                path = Path(tmp) / "sdk.json"
                changed["functions"].sort(key=lambda r: int(r["address"], 16))
                path.write_text(json.dumps(changed))
                with patch.object(match_sdk, "MANIFEST", path), self.assertRaises(ValueError):
                    match_sdk.load_manifest()

    def test_sdk_compile_worker_receives_only_sdk_c(self):
        manifest = match_sdk.load_manifest()
        sources = [r for r in manifest["functions"] if "source_path" in r]
        self.assertTrue(sources)
        with patch.object(match_sdk, "compile_worker") as compile_worker:
            match_sdk.compile_sources(manifest)
        settings, folder = compile_worker.call_args.args
        self.assertEqual(settings["functions"], sources)
        self.assertEqual(folder, match_sdk.BUILD / "source")
        self.assertNotEqual(folder, ROOT / "local/build/shared")
