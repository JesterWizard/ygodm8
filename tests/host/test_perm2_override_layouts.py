"""Layouts 50-54 (Sangan, Yowie, Arcana Force I, Giant Rat, Peten the Dark Clown) that show the effects running in the emulator."""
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
        # LB1 appends layouts 64 to 67 after the old last entry: from-the-end indices are four further out.
        # OPT1 appends layout 63 (--layout 63) after the old last entry: from-the-end indices are one further out.
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(len(names), 70)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58)
        self.assertEqual(names[-21:-12], ["sScreenshotLayout_Sangan", "sScreenshotLayout_Yowie",
                                      "sScreenshotLayout_ArcanaForceI", "sScreenshotLayout_GiantRat",
                                      "sScreenshotLayout_PetenTheDarkClown", "sScreenshotLayout_DarkMagicianKnight",
                                      "sScreenshotLayout_MobiusTheFrostMonarch", "sScreenshotLayout_MilusRadiant",
                                      "sScreenshotLayout_MukaMuka"])
        for name in ("Sangan", "Yowie", "ArcanaForceI", "GiantRat", "PetenTheDarkClown", "DarkMagicianKnight",
                     "MobiusTheFrostMonarch"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", _read(LAYOUTS_H))
        self.assertIn('sShot_Title_Sangan[] APPEND_RODATA = "Sangan";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_Yowie[] APPEND_RODATA = "Yowie";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_ArcanaForceI[] APPEND_RODATA = "Arcana Force I";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_GiantRat[] APPEND_RODATA = "Giant Rat";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_PetenTheDarkClown[] APPEND_RODATA = "Peten the Dark Clown";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_DarkMagicianKnight[] APPEND_RODATA = "Dark Magician Knight";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_MobiusTheFrostMonarch[] APPEND_RODATA = "Mobius the Frost Monarch";', _read(MECH_SCRIPTS))

    def test_sangan_has_face_up_sangan_and_a_stronger_opponent_and_a_deck_top(self):
        body = _body("sScreenshotLayout_Sangan")
        self.assertIn("{ TD_ATK(SANGAN), TD_EMPTY", body)
        self.assertIn("{ TD_ATK(DARK_MAGICIAN), TD_EMPTY", body)
        self.assertTrue(body.rstrip().endswith("{ DARK_MAGICIAN, KURIBOH },"))

    def test_giant_rat_layout_has_a_deck_top_with_dark_magician_then_giant_rat(self):
        body = _body("sScreenshotLayout_GiantRat")
        self.assertIn("{ TD_ATK(GIANT_RAT), TD_EMPTY", body)
        self.assertIn("{ TD_ATK(DARK_MAGICIAN), TD_EMPTY", body)
        self.assertTrue(body.rstrip().endswith("{ DARK_MAGICIAN, GIANT_RAT },"))

    def test_peten_layout_has_peten_face_up_and_on_deck_top(self):
        body = _body("sScreenshotLayout_PetenTheDarkClown")
        self.assertIn("{ TD_ATK(PETEN_THE_DARK_CLOWN), TD_EMPTY", body)
        self.assertIn("{ TD_ATK(DARK_MAGICIAN), TD_EMPTY", body)
        self.assertTrue(body.rstrip().endswith("{ PETEN_THE_DARK_CLOWN, KURIBOH },"))

    def test_yowie_and_arcana_start_face_up_in_the_player_hand(self):
        self.assertIn("{ TD_FACEUP(YOWIE), TD_EMPTY", _body("sScreenshotLayout_Yowie"))
        self.assertIn("{ TD_FACEUP(ARCANA_FORCE_I_THE_MAGICIAN), TD_EMPTY", _body("sScreenshotLayout_ArcanaForceI"))


if __name__ == "__main__":
    unittest.main()
