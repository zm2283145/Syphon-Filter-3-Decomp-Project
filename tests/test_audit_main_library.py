import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import audit_main_library as audit  # noqa: E402


class MainLibraryAuditTests(unittest.TestCase):
    ranges = {"functions": [dict(name="AddPrim", address="0x800F6F20", library="LIBGPU"),
                            dict(name="snd_PlayXA", address="0x800FB8EC", library="989SND")],
              "runs": [dict(start="0x800F6F20", end="0x800F6F60", library="LIBGPU"),
                       dict(start="0x800FB5E4", end="0x80101C2C", library="989SND")]}
    sdk = [dict(name="CdLastPos", address="0x800F8AEC", size=12)]

    def test_repository_has_no_library_routine_credited_as_game_code(self):
        errors = audit.ci_errors(audit.load("shared_functions.json")["functions"],
                                 audit.load("sdk_functions.json")["functions"], audit.load("sdk_ranges.json"))
        self.assertEqual(errors, [])
        self.assertEqual(audit.overlay_sdk_errors(
            audit.load("overlay_code_scope.json")["credited_exact_c"],
            audit.overlay_sdk_manifest()["functions"]), [])

    def test_short_overlay_helper_cannot_overlap_registered_sdk_span(self):
        sdk = [dict(name="SDK_EXPORT", target_file="BIN/MOVIE.OVL",
                    target_file_offset="0x14CC", size=1012)]
        credit = dict(name="guessed_helper", file="BIN/MOVIE.OVL",
                      file_offset="0x1824", size=24)
        self.assertTrue(audit.overlay_sdk_errors([credit], sdk))
        self.assertTrue(audit.overlay_sdk_errors([dict(credit, file_offset="0x14C8", size=8)], sdk))
        self.assertEqual(audit.overlay_sdk_errors([dict(credit, file="BIN/MENU.OVL")], sdk), [])
        self.assertEqual(audit.overlay_sdk_errors([dict(credit, file_offset="0x18C0")], sdk), [])

    def test_psyq_name_or_address_fails(self):
        self.assertTrue(audit.ci_errors([dict(name="AddPrim", address="0x800F6F20", size=60)], [], self.ranges))
        self.assertTrue(audit.ci_errors([dict(name="sf_func_800F6F20", address="0x800F6F20", size=60)], [],
                                        self.ranges))

    def test_row_inside_psyq_run_or_sdk_routine_fails(self):
        self.assertTrue(audit.ci_errors([dict(name="x", address="0x800F6F30", size=16)], [], self.ranges))
        self.assertTrue(audit.ci_errors([dict(name="y", address="0x800F8AEC", size=12)], self.sdk, self.ranges))

    def test_sound_driver_is_game_code(self):
        self.assertEqual(audit.ci_errors([dict(name="snd_PlayXA", address="0x800FB8EC", size=564)], self.sdk,
                                         self.ranges), [])


if __name__ == "__main__":
    unittest.main()
