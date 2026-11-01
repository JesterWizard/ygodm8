"""Layouts 50-52 (Sangan, Yowie, Arcana Force I) that show the permanent-effect overrides running in the emulator."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _body(name: str) -> str:
    text = _read(LAYOUTS_C)
    start = text.index(f"const struct TimedDuelLayout {name} APPEND_RODATA")
    return text[start:text.index("\n};", start)]


class OverrideLayoutTests(unittest.TestCase):
    def test_layouts_are_declared_titled_and_appended(self):
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(len(names), 52)
        self.assertEqual(names[-3:], ["sScreenshotLayout_Sangan", "sScreenshotLayout_Yowie",
                                      "sScreenshotLayout_ArcanaForceI"])
        for name in ("Sangan", "Yowie", "ArcanaForceI"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", _read(LAYOUTS_H))
        self.assertIn('sShot_Title_Sangan[] APPEND_RODATA = "Sangan";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_Yowie[] APPEND_RODATA = "Yowie";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_ArcanaForceI[] APPEND_RODATA = "Arcana Force I";', _read(MECH_SCRIPTS))

    def test_sangan_has_face_up_sangan_and_a_stronger_opponent_and_a_deck_top(self):
        body = _body("sScreenshotLayout_Sangan")
        self.assertIn("{ TD_ATK(SANGAN), TD_EMPTY", body)
        self.assertIn("{ TD_ATK(DARK_MAGICIAN), TD_EMPTY", body)
        self.assertTrue(body.rstrip().endswith("{ DARK_MAGICIAN, KURIBOH },"))

    def test_yowie_and_arcana_start_face_up_in_the_player_hand(self):
        self.assertIn("{ TD_FACEUP(YOWIE), TD_EMPTY", _body("sScreenshotLayout_Yowie"))
        self.assertIn("{ TD_FACEUP(ARCANA_FORCE_I_THE_MAGICIAN), TD_EMPTY", _body("sScreenshotLayout_ArcanaForceI"))


if __name__ == "__main__":
    unittest.main()
