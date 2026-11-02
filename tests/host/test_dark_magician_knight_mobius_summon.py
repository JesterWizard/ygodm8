#!/usr/bin/env python3
"""Task C1b: Dark Magician Knight and Mobius the Frost Monarch run from skeleton ON_SUMMON entries; their legacy
permanent-effect code (override rows, files, cursor states and handlers) is gone.

Dark Magician Knight: ON_SUMMON, summon_mode SPECIAL (Knight's Title is the only summon the approved text allows; that
restriction stays in C), SK_DESTROY on any card on the field (who BOTH, zone FIELD, count 1, pick, no exclude_self).
Mobius the Frost Monarch: ON_SUMMON, summon_mode TRIBUTE, two SK_DESTROY picks on Spell/Trap cards (the Tornado Bird
two-pick shape: a second pick with no target does nothing, and a cancelled pick on a trigger counts as no target).

Checks: the two manifest rows; the generated registry rows carry no OPT flag and the summon mode bits; the generated
steps; the popup_1 texts are the approved page text; the legacy files, override rows, cursor states and handlers are
gone; the Knight's Title summon path emits the SPECIAL summon kind; the tally and progress record; the emulator layouts.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
PERM_HOOKS = ROOT / "src_custom" / "permanent_effect_hooks.c"
CURSOR_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
CHAOS_CMD = ROOT / "src_custom" / "card_passives" / "chaos_command_magician.c"
KNIGHTS_TITLE = ROOT / "src_custom" / "spell_effects" / "knights_title.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"

DMK_PAGES = ("Cannot be Normal Summoned/Set. Must be Special Summoned with Knight's Title and cannot be Special Summoned by "
             "other ways. When this card is Special Summoned: Target 1 card on the field; destroy that target.")
MOBIUS_PAGES = ("When this card is Tribute Summoned: You can target up to 2 Spell/Trap Cards on the field; destroy those "
                "targets.")

LEGACY_FILES = (
    "src_custom/permanent_effects/dark_magician_knight.c",
    "src_custom/permanent_effects/mobius_the_frost_monarch.c",
    "include/dark_magician_knight.h",
    "include/mobius_the_frost_monarch.h",
)
LEGACY_SYMBOLS = (
    "DUEL_CURSOR_DARK_MAGICIAN_KNIGHT_TARGET",
    "DUEL_CURSOR_MOBIUS_THE_FROST_MONARCH_TARGET",
    "TrySelectDarkMagicianKnightTarget",
    "CancelDarkMagicianKnightTargeting",
    "TrySelectMobiusTheFrostMonarchTarget",
    "CancelMobiusTheFrostMonarchTargeting",
    "ShouldActivateDarkMagicianKnight",
    "ActivateDarkMagicianKnight",
    "ShouldActivateMobiusTheFrostMonarch",
    "ActivateMobiusTheFrostMonarch",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _rows(card: str) -> list:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card]


def _registry_row(card: str) -> str:
    text = _read(REGISTRY_INC)
    start = text.index(f"    {card},\n")
    return text[start:text.index("}, /* row", start)]


def _steps_block(name: str) -> str:
    text = _read(TABLE_INC)
    start = text.index(f"static const struct EffectScriptStep s{name}Steps[]")
    return text[start:text.index("};", start)]


def _table_row_last_value(card: str) -> str:
    """The summonMode column (the last value) of the EffectScript row generated for card."""
    text = _read(TABLE_INC)
    start = text.index(f"    {card},\n    EFFECT_KIND_PERMANENT,")
    block = text[start:text.index("\n  },", start)]
    return block.split("\n")[-1].strip().rstrip(",")


def _layout_body(name: str) -> str:
    text = _read(LAYOUTS_C)
    start = text.index(f"const struct TimedDuelLayout {name} APPEND_RODATA = {{")
    return text[start:text.index("\n};", start)]


class DarkMagicianKnightMobiusSummonTests(unittest.TestCase):
    def test_dark_magician_knight_manifest_row(self):
        rows = _rows("DARK_MAGICIAN_KNIGHT")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "ON_SUMMON")
        self.assertEqual(row["summon_mode"], "SPECIAL")
        self.assertNotIn("opt", row)
        self.assertNotIn("exclude_self", json.dumps(row))
        self.assertEqual(row["steps"], [{"op": "SK_DESTROY", "who": "BOTH", "zone": "FIELD", "count": 1, "pick": True}])

    def test_mobius_manifest_row_is_the_tornado_bird_two_pick_shape(self):
        rows = _rows("MOBIUS_THE_FROST_MONARCH")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "ON_SUMMON")
        self.assertEqual(row["summon_mode"], "TRIBUTE")
        self.assertNotIn("opt", row)
        pick = {"op": "SK_DESTROY", "who": "BOTH", "zone": "SPELL_TRAP", "count": 1, "pick": True,
                "filter": {"card_kind": "SPELL_OR_TRAP"}}
        self.assertEqual(row["steps"], [pick, dict(pick)])
        tornado = [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == "TORNADO_BIRD"][0]
        self.assertEqual(tornado["steps"][0]["filter"], pick["filter"])
        self.assertEqual(tornado["steps"][0]["zone"], pick["zone"])

    def test_registry_rows_have_no_opt_flag_and_summon_event(self):
        # DARK_MAGICIAN_KNIGHT is mandatory. MOBIUS is "You can target up to 2 ..." (OPT2: optional, so the player may decline).
        expected_flags = {"DARK_MAGICIAN_KNIGHT": "EFFECT_FLAG_NONE,", "MOBIUS_THE_FROST_MONARCH": "EFFECT_FLAG_OPTIONAL,"}
        for card, flag in expected_flags.items():
            with self.subTest(card=card):
                row = _registry_row(card)
                self.assertIn("EFFECT_EVENT_ON_SUMMON,", row)
                self.assertIn(flag, row)
                self.assertNotIn("EFFECT_FLAG_OPT,", row)  # EFFECT_FLAG_OPTIONAL is the new flag, not OPT

    def test_generated_steps_and_summon_mode_bits(self):
        dmk = _steps_block("DARK_MAGICIAN_KNIGHT")
        self.assertIn("EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_BOTH, (EFFECT_ZONE_FIELD | EFFECT_STEP_PICK), 1,", dmk)
        self.assertEqual(dmk.count("EFFECT_SCRIPT_SK_DESTROY"), 1)
        mobius = _steps_block("MOBIUS_THE_FROST_MONARCH")
        self.assertEqual(mobius.count("EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_BOTH, (EFFECT_ZONE_SPELL_TRAP | EFFECT_STEP_PICK), 1,"), 2)
        self.assertEqual(_table_row_last_value("DARK_MAGICIAN_KNIGHT"), "4")
        self.assertEqual(_table_row_last_value("MOBIUS_THE_FROST_MONARCH"), "2")

    def test_popup_texts_are_the_approved_text(self):
        data = json.loads(_read(CARD_MANIFEST))
        cards = data["cards"] if isinstance(data, dict) and "cards" in data else data
        by_const = {c["card_const"]: c for c in cards if "card_const" in c}
        for card, pages in (("DARK_MAGICIAN_KNIGHT", DMK_PAGES), ("MOBIUS_THE_FROST_MONARCH", MOBIUS_PAGES)):
            with self.subTest(card=card):
                self.assertEqual(by_const[card]["description"]["pages"], pages)
                self.assertEqual(by_const[card]["effect_texts"], {"popup_1": pages})

    def test_notes_cover_both_cards(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual(notes["DARK_MAGICIAN_KNIGHT"][0]["entry"], "ON_SUMMON")
        self.assertEqual(notes["MOBIUS_THE_FROST_MONARCH"][0]["entry"], "ON_SUMMON")

    def test_legacy_code_is_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)
        perm = _read(PERM_HOOKS)
        self.assertNotIn(".cardId = DARK_MAGICIAN_KNIGHT", perm)
        self.assertNotIn(".cardId = MOBIUS_THE_FROST_MONARCH", perm)
        self.assertNotIn("dark_magician_knight.h", perm)
        self.assertNotIn("mobius_the_frost_monarch.h", perm)
        for rel in (CURSOR_HOOKS, CHAOS_CMD, PERM_HOOKS):
            text = _read(rel)
            for symbol in LEGACY_SYMBOLS:
                self.assertNotIn(symbol, text, f"{symbol} in {rel}")
        for rel in (CURSOR_HOOKS, CHAOS_CMD):
            self.assertNotIn("dark_magician_knight.h", _read(rel))
            self.assertNotIn("mobius_the_frost_monarch.h", _read(rel))

    def test_knights_title_summon_is_special_and_keeps_the_restriction(self):
        text = _read(KNIGHTS_TITLE)
        # Every Knight's Title path goes through Duel_DefaultSpecialSummonOpts, whose mode is a special face-up summon,
        # so PlaceMonsterFromId emits ON_SUMMON with EFFECT_SUMMON_SPECIAL (duel_helpers.c SummonModeBitsFor).
        self.assertIn("struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(FALSE);", text)
        self.assertIn("Duel_SpecialSummonFromHand(ACTIVE_DUELIST, DARK_MAGICIAN_KNIGHT, IsDarkMagicianKnight, opts)", text)
        self.assertIn("Duel_SpecialSummonFromDeck(ACTIVE_DUELIST, DARK_MAGICIAN_KNIGHT, opts)", text)
        self.assertIn("Duel_SpecialSummonFromGrave(ACTIVE_DUELIST, DARK_MAGICIAN_KNIGHT, opts)", text)
        helpers = _read(ROOT / "src_custom" / "duel_helpers.c")
        self.assertIn("if (SummonModeIsSpecial(opts->mode)) {", helpers)
        self.assertIn("return EFFECT_SUMMON_SPECIAL;", helpers)

    def test_tally_rows_removed_and_total_is_868(self):
        tally = _read(TALLY_MD)
        self.assertIn("- `862` effects", tally)
        self.assertIsNone(re.search(r"`Dark Magician Knight`", tally))
        self.assertIsNone(re.search(r"`Mobius the Frost Monarch`", tally))

    def test_missing_blocks_progress_records_the_conversion(self):
        progress = json.loads(_read(MISSING_BLOCKS))["progress"]
        records = progress.get("converted", [])
        by_commit = {r["commit"]: r["cards_converted"] for r in records}
        self.assertEqual(by_commit["6cf7446"], ["GIANT_RAT", "PETEN_THE_DARK_CLOWN"])
        self.assertEqual(by_commit["b5d45e1"], ["DARK_MAGICIAN_KNIGHT", "MOBIUS_THE_FROST_MONARCH"])
        self.assertNotIn("uncommitted (C1a)", _read(MISSING_BLOCKS))

    def test_layouts_55_and_56_are_declared_titled_and_appended(self):
        # LB1 appends layouts 64 to 67 after the old last entry: from-the-end indices are four further out.
        # OPT1 appends layout 63 (--layout 63) after the old last entry: from-the-end indices are one further out.
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(names[-16:-12], ["sScreenshotLayout_DarkMagicianKnight", "sScreenshotLayout_MobiusTheFrostMonarch",
                                      "sScreenshotLayout_MilusRadiant", "sScreenshotLayout_MukaMuka"])
        self.assertEqual(len(names), 70)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58)
        for name in ("DarkMagicianKnight", "MobiusTheFrostMonarch"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", _read(LAYOUTS_H))
        self.assertIn('sShot_Title_DarkMagicianKnight[] APPEND_RODATA = "Dark Magician Knight";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_MobiusTheFrostMonarch[] APPEND_RODATA = "Mobius the Frost Monarch";', _read(MECH_SCRIPTS))

    def test_layout_55_has_knights_title_in_hand_and_dark_magician_on_the_row(self):
        body = _layout_body("sScreenshotLayout_DarkMagicianKnight")
        self.assertIn("{ TD_ATK(DARK_MAGICIAN), TD_EMPTY", body)
        self.assertIn("{ TD_FACEUP(KNIGHTS_TITLE), TD_FACEUP(DARK_MAGICIAN_KNIGHT)", body)
        self.assertIn("{ TD_ATK(KURIBOH), TD_EMPTY", body)
        self.assertIn("{ TD_SET(MIRROR_FORCE), TD_EMPTY", body)

    def test_layout_56_has_mobius_in_hand_one_tribute_and_two_opponent_spell_traps(self):
        body = _layout_body("sScreenshotLayout_MobiusTheFrostMonarch")
        self.assertIn("{ TD_SET(MIRROR_FORCE), TD_SET(MONSTER_REBORN)", body)
        self.assertIn("{ TD_ATK(KURIBOH), TD_EMPTY", body)  # Level 6: one Tribute
        self.assertIn("{ TD_FACEUP(MOBIUS_THE_FROST_MONARCH)", body)


if __name__ == "__main__":
    unittest.main()
