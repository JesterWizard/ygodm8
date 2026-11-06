"""INF2 host checks: the Heated Heart conversion (skeleton row, legacy removed), the cards that stay legacy with their reasons, and
the layouts 414-415. No count or end-position pins."""
import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
DISPATCH = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


class HeatedHeartRow(unittest.TestCase):
    def test_one_activate_spell_with_a_picked_stat_delta_then_a_piercing_bind(self):
        rows = _rows("H_HEATED_HEART")
        self.assertEqual(len(rows), 1)
        self.assertEqual((rows[0]["kind"], rows[0]["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertNotIn("stays_on_field", rows[0])
        delta, bind = rows[0]["steps"]
        self.assertEqual(delta["op"], "SK_STAT_DELTA")
        self.assertEqual((delta["stat"], delta["amount"], delta["mode"], delta["who"]), ("ATK", 500, "UNTIL_EOT", "SELF"))
        self.assertTrue(delta["pick"])
        self.assertEqual(bind["op"], "SK_BIND")
        self.assertEqual((bind["target"], bind["rules"], bind["until"]), ("PICKED", ["PIERCING"], "END_OF_TURN"))

    def test_legacy_equip_files_are_gone(self):
        for rel in ("src_custom/spell_effects/h_heated_heart.c", "src_custom/battle_effects/h_heated_heart.c",
                    "include/h_heated_heart.h"):
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_no_legacy_dispatch_case_or_cursor_remains(self):
        self.assertNotIn("H_HEATED_HEART", _read(DISPATCH))
        for rel in ("src_custom/code_8043EF4_hooks.c", "src_custom/card_hooks.c", "src_custom/battle_damage_hooks.c",
                    "src_custom/spell_effect_hooks.c", "src_custom/spell_effects/dynamic_equip.c"):
            text = _read(ROOT / rel)
            self.assertNotIn("H_HEATED_HEART", text.replace("H_HEATED_HEART_", "X"), rel)
            self.assertNotIn("HeatedHeart", text, rel)
            self.assertNotIn("DUEL_CURSOR_H_HEATED", text, rel)


class StayingLegacy(unittest.TestCase):
    def test_flare_air_snake_rain_level_tuning_have_no_row_yet(self):
        for card in ("ELEMENTAL_HERO_FLARE_NEOS", "ELEMENTAL_HERO_AIR_NEOS", "SNAKE_RAIN", "LEVEL_TUNING"):
            self.assertEqual(_rows(card), [], card)

    def test_flare_and_air_legacy_files_stay(self):
        for rel in ("src_custom/permanent_effects/elemental_hero_flare_neos.c",
                    "src_custom/permanent_effects/elemental_hero_air_neos.c", "src_custom/spell_effects/snake_rain.c"):
            self.assertTrue((ROOT / rel).exists(), rel)


class Inf2Layouts(unittest.TestCase):
    def test_layouts_414_and_415_are_declared_registered_and_defined(self):
        header = _read(LAYOUTS_H)
        table = _read(TABLE)
        source = _read(LAYOUTS_C)
        for name in ("INF2HeatYes", "INF2HeatCtl"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
            self.assertIn(f"sScreenshotLayout_{name}, ", table)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", source)


if __name__ == "__main__":
    unittest.main()
