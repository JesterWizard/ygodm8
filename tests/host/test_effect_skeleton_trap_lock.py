"""RULE flag NO_TRAPS_ON_YOUR_TURN: Sorcerer of Dark Magic's Trap lock as a passive monster flag.

While Sorcerer of Dark Magic is face-up in its controller's monster row (the turn player's row during
its controller's turn), no Trap Card can be activated by either player. The flag is read through
Effect_RowHasRule(ACTIVE_DUELIST_MONSTER_ROW, EFFECT_RULE_NO_TRAPS_ON_YOUR_TURN) in the two activation
checks of src_custom/duel_helpers.c. The old per-card helper IsSorcererOfDarkMagicTrapLockActive and its
file src_custom/permanent_effects/sorcerer_of_dark_magic.c are gone.

The card keeps its printed summon restriction text (Tribute 2 Level 6+ Spellcasters). No code enforces it
(there is no custom procedure for it), so this test does not check it in C.
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
    define_value,
    rule_rows,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
OLD_FILE = ROOT / "src_custom" / "permanent_effects" / "sorcerer_of_dark_magic.c"
CARD = "SORCERER_OF_DARK_MAGIC"
FLAG = "NO_TRAPS_ON_YOUR_TURN"
ENTRY = {"cardId": CARD, "trigger": "RULE", "rules": [FLAG]}
REMOVED_NAMES = ("IsSorcererOfDarkMagicTrapLockActive", "ZoneHasFaceUpSorcererOfDarkMagic")


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()
IDS = GEN.load_card_ids()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _squash(text: str) -> str:
    return re.sub(r"\s+", " ", text)


def _manifest() -> dict:
    return json.loads(_read(MANIFEST))


def _card_manifest_entry() -> dict:
    cards = json.loads(_read(CARD_MANIFEST))
    cards = cards["cards"] if isinstance(cards, dict) and "cards" in cards else cards
    matches = [c for c in cards if c.get("card_const") == CARD]
    assert len(matches) == 1, matches
    return matches[0]


class TestFlagEnumAndGenerator(unittest.TestCase):
    def test_flag_is_the_next_free_bit(self):
        text = _read(EFFECT_H)
        self.assertRegex(text, r"EFFECT_RULE_NO_TRAPS_ON_YOUR_TURN = 1 << 7,")

    def test_generator_names_the_flag_last(self):
        # S6a added NO_TRAPS and NO_SPELLS after the zone flags, so the last name is now NO_SPELLS. S6b adds
        # CANNOT_BE_ATTACKED and MUST_BE_ATTACKED after the zone flags (before the globals), so FLAG comes before them.
        assert_in_order(GEN.RULE_FLAG_NAMES, [FLAG, "NO_SPELLS"])
        self.assertEqual(GEN.RULE_ENUM[FLAG], "EFFECT_RULE_NO_TRAPS_ON_YOUR_TURN")

    def test_enum_check_passes(self):
        GEN.check_rule_enum()  # raises SystemExit on drift

    def test_rule_row_renders_for_the_sorcerer(self):
        lines = [line for line in GEN.render_rule_table([ENTRY], IDS) if line.startswith("  { ")]
        self.assertEqual(lines, [f"  {{ {CARD}, EFFECT_RULE_{FLAG}, 0 }},"])

    def test_sample_check_passes(self):
        GEN.check_rule_entries()  # raises SystemExit if the in-memory samples drift

    def test_spell_card_is_rejected(self):
        bad = {"cardId": "MONSTER_REBORN", "trigger": "RULE", "rules": [FLAG]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_rule_table([bad], IDS)
        # S6a: a Spell may carry NO_TRAPS / NO_SPELLS or a grant; a monster-only flag without a grant is refused.
        self.assertIn("without a grant its RULE flags are NO_TRAPS or NO_SPELLS", str(ctx.exception))

    def test_trap_card_is_rejected(self):
        bad = {"cardId": "MIRROR_WALL", "trigger": "RULE", "rules": [FLAG]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_rule_table([bad], IDS)
        self.assertIn("without a grant its RULE flags are NO_TRAPS or NO_SPELLS", str(ctx.exception))

    def test_steps_on_the_flag_entry_are_rejected(self):
        bad = dict(ENTRY, steps=[{"op": "SK_DRAW", "who": "SELF", "count": 1}])
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts([bad])
        self.assertIn("may not have 'steps'", str(ctx.exception))

    def test_wrong_case_is_rejected(self):
        bad = {"cardId": CARD, "trigger": "RULE", "rules": [FLAG.lower()]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_rule_table([bad], IDS)
        self.assertIn(f"unknown rule {FLAG.lower()!r}", str(ctx.exception))

    def test_rule_is_not_a_registry_row(self):
        rows, _ = GEN.build_registry_rows({"scripts": [ENTRY], "effects": []})
        self.assertEqual(rows, [])


class TestManifestAndGeneratedTable(unittest.TestCase):
    def test_manifest_has_the_exact_entry(self):
        scripts = _manifest()["scripts"]
        matches = [s for s in scripts if s.get("cardId") == CARD]
        self.assertEqual(matches, [ENTRY])

    def test_flag_is_used_by_no_other_entry(self):
        users = [s["cardId"] for s in _manifest()["scripts"] if FLAG in (s.get("rules") or [])]
        self.assertEqual(users, [CARD])

    def test_generated_rule_table_has_the_row(self):
        text = _read(REGISTRY_INC)
        self.assertIn(f"  {{ {CARD}, EFFECT_RULE_{FLAG}, 0 }},", text)
        self.assertEqual(define_value(text, "EFFECT_RULE_ROW_COUNT"), len(rule_rows(text)))

    def test_generated_registry_has_no_row_for_the_sorcerer(self):
        text = _read(REGISTRY_INC)
        self.assertEqual(text.count(CARD), 1, "only the sEffectRuleRows row may name the card")


class TestEffectRowHasRuleHelper(unittest.TestCase):
    def test_header_declares_the_helper(self):
        self.assertIn("u8 Effect_RowHasRule(u8 turnRow, u32 rule);", _read(EFFECT_H))

    def test_helper_is_defined_over_the_five_zones(self):
        text = _squash(_read(EFFECT_C))
        self.assertIn(
            "u8 Effect_RowHasRule(u8 turnRow, u32 rule) { u8 i; "
            "for (i = 0; i < MAX_ZONES_IN_ROW; i++) { "
            "if (Effect_ZoneHasRule(gTurnZones[turnRow][i], rule)) return TRUE; } return FALSE; }",
            text)

    def test_helper_is_after_the_zone_query(self):
        text = _squash(_read(EFFECT_C))
        self.assertGreater(text.index("u8 Effect_RowHasRule("), text.index("u8 Effect_ZoneHasRule("))


class TestActivationCallSites(unittest.TestCase):
    def setUp(self):
        self.text = _squash(_read(DUEL_HELPERS_C))

    def test_both_trap_checks_use_the_row_query(self):
        call = "if (Effect_RowHasRule(ACTIVE_DUELIST_MONSTER_ROW, EFFECT_RULE_NO_TRAPS_ON_YOUR_TURN)) return TRUE;"
        self.assertEqual(self.text.count(call), 2)

    def test_the_old_helper_is_no_longer_called_or_declared(self):
        for name in REMOVED_NAMES:
            self.assertNotIn(name, self.text)

    def test_duel_helpers_includes_effect_h(self):
        self.assertIn('#include "effect.h"', _read(DUEL_HELPERS_C))


class TestLegacyWiringRemoved(unittest.TestCase):
    def test_old_file_is_absent(self):
        self.assertFalse(OLD_FILE.exists())

    def test_removed_names_are_gone_from_src_custom_and_include(self):
        hits = []
        for base in (ROOT / "src_custom", ROOT / "include"):
            for path in base.rglob("*"):
                if path.suffix not in (".c", ".h", ".inc", ".s", ".event"):
                    continue
                rel = path.relative_to(ROOT).parts
                if "generated" in rel or "debug" in rel:
                    continue
                text = _read(path)
                for name in REMOVED_NAMES:
                    if name in text:
                        hits.append(f"{path.relative_to(ROOT)}: {name}")
        self.assertEqual(hits, [])

    def test_no_c_file_outside_generated_and_debug_names_the_card_constant_in_a_permanent_effect(self):
        for path in (ROOT / "src_custom" / "permanent_effects").glob("*.c"):
            self.assertNotIn(CARD, _read(path), msg=str(path))

    def test_dispatch_override_list_no_longer_names_the_card(self):
        text = _squash(_read(CARD_HOOKS_C))
        self.assertIn("static const u16 sZeroUnk1ECardIds[] __attribute__((section(\".text\"))) = { MONSTER_TAMER, };",
                      text)
        self.assertNotIn(CARD, text)


class TestCardText(unittest.TestCase):
    def setUp(self):
        self.card = _card_manifest_entry()

    def test_popup_1_is_the_designer_sentence(self):
        self.assertEqual(self.card["effect_texts"],
                         {"popup_1": "While this card is face-up, Trap Cards cannot be activated during your turn."})

    def test_popup_2_is_gone(self):
        self.assertNotIn("popup_2", self.card["effect_texts"])

    def test_description_keeps_the_summon_procedure(self):
        pages = self.card["description"]["pages"]
        self.assertTrue(pages.startswith(
            "Cannot be Normal Summoned/Set. Must be Special Summoned (from your hand) by Tributing 2 "
            "Level 6 or higher Spellcaster-Type monsters, and cannot be Special Summoned by other ways."))

    def test_description_has_the_new_effect_sentence_and_no_old_one(self):
        pages = self.card["description"]["pages"]
        self.assertTrue(pages.endswith(
            "While this card is face-up, Trap Cards cannot be activated during your turn."))
        for old in ("negate", "destroy it", "face-up on the field to activate", "either player"):
            self.assertNotIn(old, pages)


class TestTally(unittest.TestCase):
    def test_removed_file_is_not_in_the_tally(self):
        self.assertNotIn("sorcerer_of_dark_magic.c", _read(TALLY_MD))

    def test_total_matches_the_row_count(self):
        text = _read(TALLY_MD)
        total = re.search(r"^- `(\d+)` effects", text, re.M)
        self.assertIsNotNone(total)
        self.assertEqual(int(total.group(1)), len(re.findall(r"^\| `", text, re.M)))


if __name__ == "__main__":
    unittest.main()
