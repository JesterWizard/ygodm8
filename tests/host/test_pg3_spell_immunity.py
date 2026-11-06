#!/usr/bin/env python3
"""Task PG3: "unaffected by Spell effects" as RULE flags; skeleton Spell rows respect them.

Torpedo Fish and Cannonball Spear Shellfish: RULE IMMUNE_TO_SPELLS while Umi is face-up. Silent Magician LV8: RULE
IMMUNE_TO_OPP_SPELLS (its summon restriction stays in C). The three ids leave the legacy spell-immunity list, and
SilentMagicianLv8_PreventsDestroy is gone. Skeleton candidate matching (SlotMatches, and the delayed record) skips a
monster that a Spell effect does not affect.

Checks are by name and shape, never by count or end position (tests/host/layout_helpers.py for the table helpers).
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
    rule_rows,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TORPEDO_C = ROOT / "src_custom" / "card_passives" / "torpedo_fish.c"
LV8_C = ROOT / "src_custom" / "activated_effects" / "silent_magician_lv8.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
CARD_PASSIVE_HOOKS_C = ROOT / "src_custom" / "card_passive_hooks.c"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DELAYED_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_delayed.c"

UMI_PAGES = "While Umi is face-up on the field, this card is unaffected by any Spell Cards."
LV8_PAGES = ("Cannot be Normal Summoned/Set. Must be Special Summoned by Silent Magician LV4 and cannot be Special Summoned "
             "by other ways. Unaffected by your opponent's Spell effects.")
LV8_POPUP = "Unaffected by your opponent's Spell effects."

ROWS = {
    "TORPEDO_FISH": {"cardId": "TORPEDO_FISH", "trigger": "RULE", "rules": ["IMMUNE_TO_SPELLS"],
                     "while": {"field": "UMI"}},
    "CANNONBALL_SPEAR_SHELLFISH": {"cardId": "CANNONBALL_SPEAR_SHELLFISH", "trigger": "RULE",
                                   "rules": ["IMMUNE_TO_SPELLS"], "while": {"field": "UMI"}},
    "SILENT_MAGICIAN_LV8": {"cardId": "SILENT_MAGICIAN_LV8", "trigger": "RULE", "rules": ["IMMUNE_TO_OPP_SPELLS"]},
}

LEGACY_SYMBOLS = ("SilentMagicianLv8_PreventsDestroy",)
LAYOUTS = (
    "sScreenshotLayout_TorpedoFishUmi",
    "sScreenshotLayout_TorpedoFishNoUmi",
    "sScreenshotLayout_SilentMagicianLv8OppSpell",
    "sScreenshotLayout_TorpedoFishUmiDarkHole",
    "sScreenshotLayout_SilentMagicianLv8Raigeki",
)


def _scripts(card: str) -> list:
    return [s for s in json.loads(read_text(MANIFEST))["scripts"] if s.get("cardId") == card]


def _card(const: str) -> dict:
    data = json.loads(read_text(CARD_MANIFEST))
    cards = data["cards"] if isinstance(data, dict) and "cards" in data else data
    return [c for c in cards if c.get("card_const") == const][0]


class Pg3ManifestTests(unittest.TestCase):
    def test_one_rule_row_per_card_with_the_approved_flags(self):
        for card, row in ROWS.items():
            with self.subTest(card=card):
                self.assertEqual(_scripts(card), [row])

    def test_notes_exist_for_each_card(self):
        notes = json.loads(read_text(NOTES))["notes"]
        for card in ROWS:
            with self.subTest(card=card):
                self.assertIn(card, notes)
                for entry in notes[card]:
                    self.assertNotIn("comment", entry)


class Pg3GeneratedTests(unittest.TestCase):
    def test_rule_rows_carry_the_flags_and_the_while(self):
        rows = rule_rows(read_text(REGISTRY_INC))
        for card, flag in (("TORPEDO_FISH", "EFFECT_RULE_IMMUNE_TO_SPELLS"),
                           ("CANNONBALL_SPEAR_SHELLFISH", "EFFECT_RULE_IMMUNE_TO_SPELLS"),
                           ("SILENT_MAGICIAN_LV8", "EFFECT_RULE_IMMUNE_TO_OPP_SPELLS")):
            with self.subTest(card=card):
                matching = [r for r in rows if r.strip().startswith(f"{{ {card}, {flag},")]
                self.assertEqual(len(matching), 1, msg=matching)

    def test_flag_bits_fit_the_rule_field(self):
        text = read_text(ROOT / "include" / "effect.h")
        self.assertIn("EFFECT_RULE_IMMUNE_TO_SPELLS = 1 << 14,", text)
        self.assertIn("EFFECT_RULE_IMMUNE_TO_OPP_SPELLS = 1 << 15,", text)


class Pg3PopupTests(unittest.TestCase):
    def test_umi_cards_popup_and_pages_are_the_approved_text(self):
        for const in ("TORPEDO_FISH", "CANNONBALL_SPEAR_SHELLFISH"):
            with self.subTest(card=const):
                card = _card(const)
                self.assertEqual(card["description"]["pages"], UMI_PAGES)
                self.assertEqual(card["effect_texts"]["popup_1"], UMI_PAGES)

    def test_silent_magician_lv8_pages_are_the_approved_text(self):
        card = _card("SILENT_MAGICIAN_LV8")
        self.assertEqual(card["description"]["pages"], LV8_PAGES)
        self.assertEqual(card["effect_texts"]["popup_1"], LV8_POPUP)


class Pg3LegacyRemovedTests(unittest.TestCase):
    def test_the_three_ids_left_the_legacy_list(self):
        text = read_text(TORPEDO_C)
        for const in ("TORPEDO_FISH", "CANNONBALL_SPEAR_SHELLFISH", "SILENT_MAGICIAN_LV8"):
            with self.subTest(card=const):
                self.assertNotIn(const, text)
        self.assertIn("THE_AGENT_OF_FORCE_MARS", text)
        self.assertIn("LYRILUSC_INDEPENDENT_NIGHTINGALE", text)
        self.assertNotIn("GLADIATOR_BEAST_ALEXANDER", text)  # GB2: Alexander's spell immunity is the IMMUNE_TO_SPELLS RULE row now

    def test_spell_destroy_check_for_lv8_is_gone(self):
        for root in (ROOT / "src_custom", ROOT / "include"):
            for path in root.rglob("*"):
                if path.suffix not in (".c", ".h", ".inc") or not path.is_file():
                    continue
                text = read_text(path)
                for symbol in LEGACY_SYMBOLS:
                    with self.subTest(file=str(path), symbol=symbol):
                        self.assertNotIn(symbol, text)
        self.assertIn("ActivateSILENT_MAGICIAN_LV8Effect", read_text(LV8_C))


class Pg3PredicateTests(unittest.TestCase):
    def test_predicate_and_owner_helper_are_defined(self):
        text = read_text(DUEL_HELPERS_C)
        self.assertIn("u8 Duel_ZoneIsImmuneToSpellFrom(struct DuelCard *zone, u8 spellOwnerFixed)", text)
        self.assertIn("u8 Duel_SpellEffectOwnerFixed(void)", text)

    def test_the_opponent_flag_needs_a_known_owner(self):
        text = read_text(DUEL_HELPERS_C)
        self.assertIn("spellOwnerFixed <= DUEL_OPPONENT && spellOwnerFixed != GetDuelistForZone(zone)", text)

    def test_no_caller_uses_the_ownerless_wrapper(self):
        for path in (ROOT / "src_custom").rglob("*.c"):
            if path.name == "duel_helpers.c" or "generated" in path.parts:
                continue
            with self.subTest(file=str(path)):
                self.assertNotIn("Duel_ZoneIsImmuneToSpellEffects(", read_text(path))

    def test_skeleton_candidates_skip_monsters_a_spell_does_not_affect(self):
        text = read_text(SKELETON_OPS_C)
        self.assertIn("if (EffectSkeleton_SpellSkipsZone(zone, run))", text)
        self.assertIn("return Duel_ZoneIsImmuneToSpellFrom((struct DuelCard *)zone, FixedOf(run->controller));", text)
        self.assertIn("if (GetTypeGroup(run->cardId) != TYPE_GROUP_SPELL)", text)

    def test_legacy_destroy_refuses_an_immune_monster_before_any_event(self):
        text = read_text(DUEL_HELPERS_C)
        start = text.index("enum DuelActionResult Duel_DestroyZone(")
        body = text[start:text.index("ColosseumCage_TryPreventDestroyByCardEffect", start)]
        self.assertIn("if (Duel_IsSpellEffectResolving() && Duel_ZoneIsImmuneToSpellFrom(zone, Duel_SpellEffectOwnerFixed()))\n    return DUEL_ACTION_BLOCKED;", body)
        self.assertNotIn("SilentMagicianLv8_PreventsDestroy", text)

    def test_destroy_all_path_still_goes_through_the_clear_guard(self):
        text = read_text(CARD_PASSIVE_HOOKS_C)
        self.assertIn("if (Duel_IsSpellEffectResolving() && Duel_ZoneIsImmuneToSpellFrom(zone, Duel_SpellEffectOwnerFixed()))", text)
        self.assertIn("LYN_REPLACE_CHECK(ClearZoneAndSendMonToGraveyard);", text)

    def test_delayed_destroy_record_skips_them_too(self):
        self.assertIn("EffectSkeleton_SpellSkipsZone(zone, run)", read_text(DELAYED_C))


class Pg3TallyAndProgressTests(unittest.TestCase):
    def test_tally_rows_removed_and_total_agrees_with_the_rows(self):
        tally = read_text(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        self.assertNotIn("| `Torpedo Fish` |", tally)
        self.assertNotIn("| `Cannonball Spear Shellfish` |", tally)

    def test_triage_records_the_conversion(self):
        for item in json.loads(read_text(TRIAGE)):
            if item.get("const") in ROWS:
                with self.subTest(card=item["const"]):
                    self.assertEqual(item["status"], "CONVERTED")
                    self.assertEqual(item["batch"], "PG3")
                    self.assertEqual(item["commit"], "PG3")
                    self.assertIsNone(item["missing"])

    def test_missing_blocks_records_the_two_flags(self):
        built = json.loads(read_text(MISSING_BLOCKS))["progress"]["built"]
        for block, cards in (("IMMUNE_TO_SPELLS", ["TORPEDO_FISH", "CANNONBALL_SPEAR_SHELLFISH"]),
                             ("IMMUNE_TO_OPP_SPELLS", ["SILENT_MAGICIAN_LV8"])):
            with self.subTest(block=block):
                records = [r for r in built if r.get("block") == block]
                self.assertEqual(len(records), 1)
                self.assertEqual(records[0]["commit"], "PG3")
                self.assertEqual(records[0]["cards_converted"], cards)


class Pg3LayoutTests(unittest.TestCase):
    def test_layouts_are_declared_and_appended_in_order(self):
        header = read_text(LAYOUTS_H)
        for name in LAYOUTS:
            with self.subTest(layout=name):
                self.assertIn(f"extern const struct TimedDuelLayout {name};", header)
                self.assertIn(f"const struct TimedDuelLayout {name} APPEND_RODATA = {{", read_text(LAYOUTS_C))
        symbols = mechanics_symbols()
        assert_in_order(symbols, ("sScreenshotLayout_AmazonessArcherAlone",) + LAYOUTS)

    def test_titles_are_declared(self):
        scripts = read_text(MECH_SCRIPTS)
        for title in ("Torpedo Fish with Umi", "Torpedo Fish no Umi", "Silent Magician LV8", "Torpedo Fish Dark Hole",
                      "LV8 vs AI Raigeki"):
            with self.subTest(title=title):
                self.assertIn(f'"{title}";', scripts)

    def test_layout_numbers_are_76_to_80(self):
        symbols = mechanics_symbols()
        self.assertEqual([layout_number(name, symbols) for name in LAYOUTS], [76, 77, 78, 79, 80])


if __name__ == "__main__":
    unittest.main()
