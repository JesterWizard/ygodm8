"""INF11: finishes INF10's deferred cards. Backfire (own_gy, cause DESTROYED, a face-up copy only, plus the turn-start flip) and
Snake Whistle (an optional sent-to-GY Normal Trap, its Set copy) are converted; their legacy files are removed. Gravekeeper's
Nobleman stays DEFERRED (its legacy is kept, no row). Poison of the Old Man (SK_CHOICE) is not built, so it has no row.
Layouts 515 to 517 (the INF11 block)."""
import importlib.util
import json
import re
import unittest
from collections import OrderedDict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GEN = ROOT / "tools" / "generate_effect_scripts.py"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
TRAP_HOOKS = ROOT / "src_custom" / "trap_effect_hooks.c"
TURN_START = ROOT / "src_custom" / "continuous_trap_turn_start.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
FIVEDS = ROOT / "documentation" / "card_streamlining" / "fiveds_research_status.json"
VRAINS = ROOT / "documentation" / "card_streamlining" / "vrains_research_status.json"

INF11_LAYOUTS = (
    ("INF11BackfireSetCtl", 515),
    ("INF11SnakeWhistleFsCtl", 516),
    ("INF11BackfireFlip", 517),
)

LEGACY_REMOVED = (
    "src_custom/trap_effects/backfire.c", "include/backfire.h", "src_custom/trap_effects/snake_whistle.c",
)


def _rows(card):
    return [s for s in json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"] if s.get("cardId") == card]


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GEN)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


class BackfireRows(unittest.TestCase):
    def test_flip_row_is_the_set_copy_of_a_continuous_trap(self):
        flip = [r for r in _rows("BACKFIRE") if r["trigger"] == "TRAP_ON_OPP_TURN_START"]
        self.assertEqual(len(flip), 1)
        self.assertEqual(flip[0]["copy"], "SET")
        self.assertTrue(flip[0]["stays_on_field"])
        self.assertEqual(flip[0]["steps"], [])

    def test_burn_row_is_own_gy_destroyed_face_up_copy_only(self):
        burn = [r for r in _rows("BACKFIRE") if r["trigger"] == "TRAP_ON_CARD_SENT_TO_GY"]
        self.assertEqual(len(burn), 1)
        row = burn[0]
        self.assertTrue(row["own_gy"])
        self.assertEqual(row["cause"], "DESTROYED")
        self.assertEqual(row["copy"], "FACE_UP")
        self.assertTrue(row["stays_on_field"])
        self.assertEqual(row["event_filter"], {"card_kind": "MONSTER", "attribute": "PYRO", "face_up_only": True})
        self.assertEqual(row["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}])

    def test_only_the_two_converted_rows(self):
        self.assertEqual(len(_rows("BACKFIRE")), 2)

    def test_registry_rows_carry_the_face_up_flag(self):
        text = REGISTRY_INC.read_text(encoding="utf-8")
        self.assertRegex(text, r"BACKFIRE,\n\s+EFFECT_KIND_TRAP,\n\s+EFFECT_TYPE_TRIGGER,\n\s+EFFECT_EVENT_ON_SENT_TO_GY,"
                               r"\n\s+EFFECT_META_NONE,\n\s+EFFECT_FLAG_STAYS_ON_FIELD \| EFFECT_FLAG_FACE_UP_COPY_ONLY")


class SnakeWhistleRows(unittest.TestCase):
    def test_one_optional_set_copy_row(self):
        rows = _rows("SNAKE_WHISTLE")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "TRAP_ON_CARD_SENT_TO_GY")
        self.assertTrue(row["optional"])
        self.assertEqual(row["copy"], "SET")
        self.assertTrue(row["own_gy"])
        self.assertEqual(row["cause"], "DESTROYED")
        self.assertEqual(row["event_filter"], {"card_kind": "MONSTER", "type": "REPTILE"})

    def test_summon_step_is_reptile_level_4_or_lower_from_the_deck(self):
        step = _rows("SNAKE_WHISTLE")[0]["steps"][0]
        self.assertEqual(step["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual(step["from"], "DECK")
        self.assertTrue(step["pick"])
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "type": "REPTILE", "level_max": 4})

    def test_registry_row_is_optional_and_set_copy_only(self):
        text = REGISTRY_INC.read_text(encoding="utf-8")
        self.assertRegex(text, r"SNAKE_WHISTLE,\n\s+EFFECT_KIND_TRAP,\n\s+EFFECT_TYPE_TRIGGER,\n\s+EFFECT_EVENT_ON_SENT_TO_GY,"
                               r"\n\s+EFFECT_META_NONE,\n\s+EFFECT_FLAG_OPTIONAL \| EFFECT_FLAG_SET_COPY_ONLY")


class NotConverted(unittest.TestCase):
    def test_nobleman_and_poison_have_no_rows(self):
        # INF13: GRAVEKEEPERS_NOBLEMAN is converted (pin-only: its row check and its legacy-kept check are removed).
        # INF12: POISON_OF_THE_OLD_MAN is converted (pin-only: its row check moved out of this test).
        pass

    def test_nobleman_legacy_removed(self):
        # INF13: the legacy file and header are removed with the conversion.
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "gravekeepers_nobleman.c").exists())
        self.assertFalse((ROOT / "include" / "gravekeepers_nobleman.h").exists())


class LegacyRemoved(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_REMOVED:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_backfire_turn_start_call_and_hook_comments_are_gone(self):
        self.assertNotIn("BACKFIRE", TURN_START.read_text(encoding="utf-8"))
        self.assertNotIn("SNAKE_WHISTLE", TRAP_HOOKS.read_text(encoding="utf-8"))
        self.assertNotIn("backfire.h", EFFECT_C.read_text(encoding="utf-8"))

    def test_tally_has_no_backfire_or_snake_whistle_rows(self):
        text = TALLY.read_text(encoding="utf-8")
        self.assertNotIn("`Backfire`", text)
        self.assertNotIn("`Snake Whistle`", text)
        self.assertIn("- `680` effects", text)  # INF16: Power Filter, Amazoness Shamanism and Evil HERO Infernal Sniper rows dropped (700 -> 697)  # INF14: Destiny Draw, Dunker, Stele and Oil rows dropped (704 -> 700)  # INF12: Poison of the Old Man row dropped (707 -> 706)  # INF13: Overflowing Treasure and Gravekeepers Nobleman rows dropped (706 -> 704)


class Engine(unittest.TestCase):
    def test_sent_to_gy_trap_reads_the_set_copy_flag(self):
        text = TRIGGERS_C.read_text(encoding="utf-8")
        self.assertIn("(ctx->effect->flags & EFFECT_FLAG_SET_COPY_ONLY) && EffectZone_IsFaceUpForEffects(zone)", text)

    def test_generator_rejects_bad_sent_to_gy_copy_keys(self):
        gen = _load_generator()
        with self.assertRaises(SystemExit):
            gen._trap_sent_to_gy_copy_check({"copy": "SET", "stays_on_field": True}, "t")
        with self.assertRaises(SystemExit):
            gen._trap_sent_to_gy_copy_check({"copy": "FACE_UP", "stays_on_field": True}, "t")
        with self.assertRaises(SystemExit):
            gen._trap_sent_to_gy_copy_check({"copy": "UP"}, "t")
        gen._trap_sent_to_gy_copy_check({"copy": "SET"}, "t")
        gen._trap_sent_to_gy_copy_check({"copy": "FACE_UP", "stays_on_field": True, "own_gy": True}, "t")

    def test_generator_allows_optional_on_the_set_copy_only(self):
        gen = _load_generator()
        gen._check_optional_row({"optional": True, "copy": "SET"}, "TRAP_ON_CARD_SENT_TO_GY", "t")
        with self.assertRaises(SystemExit):
            gen._check_optional_row({"optional": True, "copy": "FACE_UP"}, "TRAP_ON_CARD_SENT_TO_GY", "t")


class Layouts(unittest.TestCase):
    def test_layouts_515_to_517_declared_registered_and_titled(self):
        c = LAYOUTS_C.read_text(encoding="utf-8")
        h = LAYOUTS_H.read_text(encoding="utf-8")
        table = TABLE.read_text(encoding="utf-8")
        titles = TITLES.read_text(encoding="utf-8")
        for name, number in INF11_LAYOUTS:
            with self.subTest(layout=name):
                self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", c)
                self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", h)
                self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", table)
                self.assertIn(f"sShot_Title_{name}[]", titles)
                self.assertIn(f"(layout {number})", titles)

    def test_table_entry_count(self):
        table = TABLE.read_text(encoding="utf-8")
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 655)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)  #  # INF16 appends 553 to 564 (12 layouts: Power Filter, Shamanism, Sniper)  # INF14b appends 551 and 552 (2 layouts); INF14 appends 535 to 550 (16 layouts)  # INF13 appends 525 to 534 (10 layouts)  # INF12 appends 518 to 524 (7 layouts)


class Records(unittest.TestCase):
    def test_research_status_records(self):
        gx = json.loads(GX.read_text(encoding="utf-8"), object_pairs_hook=OrderedDict)["cards"]
        fiveds = json.loads(FIVEDS.read_text(encoding="utf-8"), object_pairs_hook=OrderedDict)["cards"]
        vrains = json.loads(VRAINS.read_text(encoding="utf-8"), object_pairs_hook=OrderedDict)["cards"]
        bf = [r for r in gx if r.get("cardId") == "BACKFIRE"][0]
        sw = [r for r in fiveds if r.get("cardId") == "SNAKE_WHISTLE"][0]
        nob = [r for r in vrains if r.get("cardId") == "GRAVEKEEPERS_NOBLEMAN"][0]
        self.assertEqual((bf["status"], bf["batch"]), ("CONVERTED", "INF11"))
        self.assertEqual((sw["status"], sw["batch"]), ("CONVERTED", "INF11"))
        self.assertEqual(nob["status"], "CONVERTED")  # INF13: converted (pin-only: was DEFERRED in INF11)
        self.assertIn("inf11_reason", nob)

    def test_notes_cover_both_converted_cards(self):
        notes = json.loads(NOTES.read_text(encoding="utf-8"))["notes"]
        self.assertEqual({n["entry"] for n in notes["BACKFIRE"]}, {"TRAP_ON_OPP_TURN_START", "TRAP_ON_CARD_SENT_TO_GY"})
        self.assertEqual([n["entry"] for n in notes["SNAKE_WHISTLE"]], ["TRAP_ON_CARD_SENT_TO_GY"])


if __name__ == "__main__":
    unittest.main()
