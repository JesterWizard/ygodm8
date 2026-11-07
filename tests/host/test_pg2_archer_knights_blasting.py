#!/usr/bin/env python3
"""Task PG2: Amazoness Archer, Knight's Title and Blasting the Ruins run from skeleton entries; their legacy C is gone.

Amazoness Archer: IGNITION, SK_TRIBUTE count 2 (pick), then SK_CHANGE_LP OPP -1200. Knight's Title: ACTIVATE SPELL,
SK_TRIBUTE of a face-up Dark Magician, then SK_SPECIAL_SUMMON Dark Magician Knight from HAND, DECK, GRAVEYARD.
Blasting the Ruins: ACTIVATE TRAP (card data spellEffect 2), SK_REQUIRE gy_min 30, then SK_CHANGE_LP OPP -3000.

Checks: the three manifest rows; the notes; the generated steps; the popup texts are the approved page text; the legacy
files and symbols are gone; the tally rows are removed and the stated total agrees with the rows; the triage and
missing_blocks records; the emulator layouts 71-75 are declared, titled and appended in order.
"""

from __future__ import annotations

import json
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
    layout_number,
    mechanics_symbols,
    read_text,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"

ARCHER_PAGES = "You can Tribute 2 monsters; inflict 1200 damage to your opponent."
KNIGHTS_TITLE_PAGES = ("Tribute 1 face-up Dark Magician; Special Summon 1 Dark Magician Knight from your hand, Deck or "
                       "Graveyard.")
BLASTING_PAGES = ("You can only activate this card if there are 30 or more cards in your Graveyard. Inflict 3000 points of "
                  "damage to your opponent's Life Points.")

ROWS = {
    "AMAZONESS_ARCHER": {"cardId": "AMAZONESS_ARCHER", "trigger": "IGNITION", "opt": False,
                         "steps": [{"op": "SK_TRIBUTE", "count": 2, "pick": True},
                                   {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1200}]},
    "KNIGHTS_TITLE": {"cardId": "KNIGHTS_TITLE", "kind": "SPELL", "trigger": "ACTIVATE",
                      "steps": [{"op": "SK_TRIBUTE", "filter": {"card_kind": "MONSTER", "card_id": "DARK_MAGICIAN",
                                                                "face_up_only": True}},
                                {"op": "SK_SPECIAL_SUMMON", "from": ["HAND", "DECK", "GRAVEYARD"], "count": 1,
                                 "filter": {"card_kind": "MONSTER", "card_id": "DARK_MAGICIAN_KNIGHT"}}]},
    "BLASTING_THE_RUINS": {"cardId": "BLASTING_THE_RUINS", "kind": "TRAP", "trigger": "ACTIVATE",
                           "steps": [{"op": "SK_REQUIRE", "who": "SELF", "gy_min": 30},
                                     {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -3000}]},
}

LEGACY_FILES = (
    "src_custom/activated_effects/amazoness_archer.c",
    "include/amazoness_archer.h",
    "src_custom/spell_effects/knights_title.c",
    "include/knights_title.h",
    "src_custom/trap_effects/blasting_the_ruins.c",
    "include/blasting_the_ruins.h",
)
LEGACY_SYMBOLS = (
    "DUEL_CURSOR_AMAZONESS_ARCHER_TRIBUTE1",
    "DUEL_CURSOR_AMAZONESS_ARCHER_TRIBUTE2",
    "ActivateAmazonessArcherEffect",
    "TrySelectAmazonessArcherTarget",
    "CanActivateAmazonessArcher",
    "EffectKnightsTitle",
    "CanActivateKnightsTitle",
    "KnightsTitle_ClearDarkMagicianKnightSpecialSummonLock",
    "TryActivateBlastingTheRuinsOnOpponentTurnStart",
)
LAYOUTS = (
    "sScreenshotLayout_AmazonessArcherTribute",
    "sScreenshotLayout_KnightsTitleDarkMagicianKnight",
    "sScreenshotLayout_BlastingTheRuinsGy30",
    "sScreenshotLayout_BlastingTheRuinsGy29",
    "sScreenshotLayout_AmazonessArcherAlone",
)


def _scripts(card: str) -> list:
    return [s for s in json.loads(read_text(MANIFEST))["scripts"] if s.get("cardId") == card]


def _steps_block(name: str) -> str:
    text = read_text(TABLE_INC)
    start = text.index(f"static const struct EffectScriptStep s{name}Steps[]")
    return text[start:text.index("};", start)]


def _card(const: str) -> dict:
    data = json.loads(read_text(CARD_MANIFEST))
    cards = data["cards"] if isinstance(data, dict) and "cards" in data else data
    return [c for c in cards if c.get("card_const") == const][0]


class Pg2ManifestTests(unittest.TestCase):
    def test_one_row_per_card_matches_the_approved_shape(self):
        for card, row in ROWS.items():
            with self.subTest(card=card):
                rows = _scripts(card)
                self.assertEqual(rows, [row])

    def test_notes_exist_for_each_card(self):
        notes = json.loads(read_text(NOTES))["notes"]
        for card in ROWS:
            with self.subTest(card=card):
                self.assertIn(card, notes)
                for entry in notes[card]:
                    self.assertNotIn("comment", entry)

    def test_archer_is_not_optional_and_knights_title_is_an_activate_spell(self):
        self.assertIs(ROWS["AMAZONESS_ARCHER"]["opt"], False)
        self.assertEqual(ROWS["KNIGHTS_TITLE"]["kind"], "SPELL")
        self.assertEqual(ROWS["BLASTING_THE_RUINS"]["kind"], "TRAP")


class Pg2GeneratedTests(unittest.TestCase):
    def test_archer_steps_are_generated(self):
        steps = _steps_block("AMAZONESS_ARCHER")
        self.assertIn("{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, EFFECT_STEP_PICK, 2, 0, 0 },", steps)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, 0, 0, -1200, 0 },", steps)

    def test_knights_title_steps_are_generated(self):
        steps = _steps_block("KNIGHTS_TITLE")
        self.assertEqual(steps.count("EFFECT_SCRIPT_SK_TRIBUTE"), 1)
        self.assertIn("EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, (EFFECT_ZONE_MULTI_FLAG | EFFECT_ZONE_MULTI_HAND "
                      "| EFFECT_ZONE_MULTI_DECK | EFFECT_ZONE_MULTI_GRAVEYARD), 1, EFFECT_WHO_SELF,", steps)

    def test_blasting_steps_are_generated(self):
        steps = _steps_block("BLASTING_THE_RUINS")
        self.assertIn("{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_GY_MIN, 0, 30, 0 },", steps)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, 0, 0, -3000, 0 },", steps)

    def test_blasting_card_data_is_a_spell_effect_trap(self):
        card = _card("BLASTING_THE_RUINS")
        self.assertEqual(card["spellEffect"], 2)
        self.assertEqual(card["trapEffect"], 0)
        self.assertEqual(card["monsterEffect"], 0)


class Pg2PopupTests(unittest.TestCase):
    def test_popup_texts_are_the_approved_pages(self):
        cases = (("AMAZONESS_ARCHER", ARCHER_PAGES), ("KNIGHTS_TITLE", KNIGHTS_TITLE_PAGES),
                 ("BLASTING_THE_RUINS", BLASTING_PAGES))
        for const, pages in cases:
            with self.subTest(card=const):
                card = _card(const)
                self.assertEqual(card["description"]["pages"], pages)
                self.assertEqual(card["effect_texts"]["popup_1"], pages)


class Pg2LegacyRemovedTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            with self.subTest(file=rel):
                self.assertFalse((ROOT / rel).exists())

    def test_legacy_symbols_are_gone_from_src_custom_and_include(self):
        for root in (ROOT / "src_custom", ROOT / "include"):
            for path in root.rglob("*"):
                if path.suffix not in (".c", ".h", ".inc") or not path.is_file():
                    continue
                text = read_text(path)
                for symbol in LEGACY_SYMBOLS:
                    with self.subTest(file=str(path), symbol=symbol):
                        self.assertNotIn(symbol, text)

    def test_blasting_turn_start_calls_are_gone(self):
        for rel in ("src_custom/duel_main_hooks.c", "src_custom/continuous_trap_turn_start.c"):
            self.assertNotIn("BlastingTheRuins", read_text(ROOT / rel))


class Pg2TallyAndProgressTests(unittest.TestCase):
    def test_tally_rows_removed_and_total_agrees_with_the_rows(self):
        tally = read_text(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        for name in ("Amazoness Archer", "Knight's Title", "Blasting The Ruins"):
            with self.subTest(card=name):
                self.assertNotIn(f"| `{name}` |", tally)

    def test_triage_records_the_conversion(self):
        for item in json.loads(read_text(TRIAGE)):
            if item.get("const") in ROWS:
                with self.subTest(card=item["const"]):
                    self.assertEqual(item["status"], "CONVERTED")
                    self.assertEqual(item["batch"], "PG2")
                    self.assertEqual(item["commit"], "PG2")
                    self.assertIsNone(item["missing"])

    def test_missing_blocks_progress_records_the_three_cards(self):
        records = json.loads(read_text(MISSING_BLOCKS))["progress"]["converted"]
        pg2 = [r for r in records if r["commit"] == "uncommitted (PG2)"]
        self.assertEqual(len(pg2), 1)
        self.assertEqual(pg2[0]["cards_converted"], ["AMAZONESS_ARCHER", "KNIGHTS_TITLE", "BLASTING_THE_RUINS"])


class Pg2LayoutTests(unittest.TestCase):
    def test_layouts_are_declared_and_titled(self):
        header = read_text(LAYOUTS_H)
        scripts = read_text(MECH_SCRIPTS)
        for name in LAYOUTS:
            with self.subTest(layout=name):
                self.assertIn(f"extern const struct TimedDuelLayout {name};", header)
                self.assertIn(f"const struct TimedDuelLayout {name} APPEND_RODATA = {{", read_text(LAYOUTS_C))
        self.assertIn('sShot_Title_BlastingTheRuinsGy30[] APPEND_RODATA = "Blasting the Ruins GY 30";', scripts)

    def test_layouts_are_appended_in_order_after_mad_sword_beast(self):
        symbols = mechanics_symbols()
        assert_in_order(symbols, ("sScreenshotLayout_MadSwordBeastPiercing",) + LAYOUTS)

    def test_layout_numbers_are_71_to_75(self):
        symbols = mechanics_symbols()
        numbers = [layout_number(name, symbols) for name in LAYOUTS]
        self.assertEqual(numbers, [71, 72, 73, 74, 75])

    def test_seeded_graveyards_hold_30_and_29_cards(self):
        text = read_text(LAYOUTS_C)
        for name, count in (("sScreenshotLayout_BlastingTheRuinsGy30", 30), ("sScreenshotLayout_BlastingTheRuinsGy29", 29)):
            with self.subTest(layout=name):
                start = text.index(f"const struct TimedDuelLayout {name} APPEND_RODATA")
                block = text[start:text.index("\n};", start)]
                # The only Kuriboh in these layouts are the Graveyard filler (the board holds just the Set Blasting).
                self.assertEqual(block.count("KURIBOH"), count)


if __name__ == "__main__":
    unittest.main()
