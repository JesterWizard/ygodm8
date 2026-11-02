#!/usr/bin/env python3
"""Task PG5: five global RULE flags (NO_ATTACK_ON_SUMMON_TURN, OPP_NO_TRAPS_IN_BATTLE_PHASE, OPP_DRAW_ONLY_IN_DRAW_PHASE,
NO_TRIBUTES, ONE_ATTACK_PER_BATTLE_PHASE) and the five pre-GX cards that use them.

Checks are by name and shape, never by count or end position. The skeleton trap copy lock (TrapEventCopy) must use the
copy's own duelist, so that an opponent's Trap in the attack window is checked against its controller.
"""

from __future__ import annotations

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
EFFECT_H = ROOT / "include" / "effect.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
GLOBAL_RULES_C = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
GLOBAL_RULES_H = ROOT / "include" / "effect_global_rules.h"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
TRIBUTE_HOOKS_C = ROOT / "src_custom" / "tribute_hooks.c"
ATTACK_RESTRICTIONS_C = ROOT / "src_custom" / "duel_attack_restrictions.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"

PG5_ROWS = (
    ("VENGEFUL_BOG_SPIRIT", "NO_ATTACK_ON_SUMMON_TURN"),
    ("MIRAGE_DRAGON", "OPP_NO_TRAPS_IN_BATTLE_PHASE"),
    ("PROTECTOR_OF_THE_SANCTUARY", "OPP_DRAW_ONLY_IN_DRAW_PHASE"),
    ("MASK_OF_RESTRICT", "NO_TRIBUTES"),
    ("THE_DARK_DOOR", "ONE_ATTACK_PER_BATTLE_PHASE"),
)
PG5_FLAGS = tuple(flag for _, flag in PG5_ROWS)
PG5_ENUM = {
    "NO_ATTACK_ON_SUMMON_TURN": "EFFECT_RULE_NO_ATTACK_ON_SUMMON_TURN = 1 << 16,",
    "OPP_NO_TRAPS_IN_BATTLE_PHASE": "EFFECT_RULE_OPP_NO_TRAPS_IN_BATTLE_PHASE = 1 << 17,",
    "OPP_DRAW_ONLY_IN_DRAW_PHASE": "EFFECT_RULE_OPP_DRAW_ONLY_IN_DRAW_PHASE = 1 << 18,",
    "NO_TRIBUTES": "EFFECT_RULE_NO_TRIBUTES = 1 << 19,",
    "ONE_ATTACK_PER_BATTLE_PHASE": "EFFECT_RULE_ONE_ATTACK_PER_BATTLE_PHASE = 1 << 20,",
}
APPROVED_TEXT = {
    "VENGEFUL_BOG_SPIRIT": "Monsters cannot attack the turn they are Summoned.",
    "MIRAGE_DRAGON": "Your opponent cannot activate Trap Cards during the Battle Phase.",
    "PROTECTOR_OF_THE_SANCTUARY": "Your opponent cannot draw cards except during Draw Phases.",
    "MASK_OF_RESTRICT": "Neither player can Tribute cards.",
    "THE_DARK_DOOR": "Only 1 monster can attack during each Battle Phase.",
}
RETIRED_FILES = (
    ROOT / "src_custom" / "activated_effects" / "mirage_dragon.c",
    ROOT / "src_custom" / "activated_effects" / "protector_of_the_sanctuary.c",
    ROOT / "include" / "mirage_dragon.h",
    ROOT / "include" / "protector_of_the_sanctuary.h",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _squash(text: str) -> str:
    return " ".join(text.split())


class TestManifestRows(unittest.TestCase):
    def test_rule_rows_are_mirrored_from_royal_decree_shape(self):
        manifest = json.loads(_read(MANIFEST))
        for card, flag in PG5_ROWS:
            rows = [e for e in manifest["scripts"] if e.get("cardId") == card and e.get("trigger") == "RULE"]
            self.assertEqual(len(rows), 1, msg=card)
            self.assertEqual(rows[0], {"cardId": card, "trigger": "RULE", "rules": [flag]}, msg=card)

    def test_generated_registry_has_each_row(self):
        text = _read(REGISTRY_INC)
        for card, flag in PG5_ROWS:
            self.assertIn(f"{{ {card}, EFFECT_RULE_{flag}, 0, 0 }},", text, msg=card)

    def test_popup_text_is_the_approved_text(self):
        manifest = json.loads(_read(CARD_MANIFEST))
        by_const = {c["card_const"]: c for c in manifest["cards"]}
        for card, text in APPROVED_TEXT.items():
            self.assertEqual(by_const[card]["effect_texts"]["popup_1"], text, msg=card)
            self.assertEqual(by_const[card]["description"]["pages"], text, msg=card)


class TestRuleFlags(unittest.TestCase):
    def test_enum_has_the_five_bits(self):
        text = _read(EFFECT_H)
        for flag in PG5_FLAGS:
            self.assertIn(PG5_ENUM[flag], text, msg=flag)

    def test_generator_knows_the_global_names(self):
        text = _read(GENERATOR)
        for flag in PG5_FLAGS:
            self.assertIn(f'"{flag}"', text, msg=flag)

    def test_helpers_are_declared_and_defined(self):
        header = _read(EFFECT_H)
        self.assertIn("u8 Effect_GlobalRuleActive(u32 rule);", header)
        self.assertIn("u8 Effect_GlobalRuleAgainstDuelist(u32 rule, u8 victimFixedDuelist);", header)
        self.assertIn("u8 Effect_GlobalRuleActive(u32 rule)", _read(GLOBAL_RULES_C))
        self.assertIn("u8 Effect_GlobalRuleAgainstDuelist(u32 rule, u8 victimFixedDuelist)", _read(GLOBAL_RULES_C))

    def test_per_turn_state_lives_in_the_neutral_home(self):
        header = _read(GLOBAL_RULES_H)
        self.assertIn("extern u8 gNoAttackOnSummonTurnMaskOpponentRow;", header)
        self.assertIn("extern u8 gOneAttackPerTurnUsed;", header)
        retired = ("VengefulBogSpirit_CanMonsterAttack", "VengefulBogSpirit_ClearAllMarks", "TheDarkDoor_CanAttackThisTurn",
                   "TheDarkDoor_MarkAttackUsed", "gTheDarkDoorTurnAttackUsed", "IsMaskOfRestrictActiveOnField",
                   "IsVengefulBogSpiritActiveOnField")
        for old in retired:
            for path in (ROOT / "src_custom").rglob("*.c"):
                if "generated" in path.parts:
                    continue
                self.assertNotIn(old, _read(path), msg=f"{old} in {path}")

    def test_retired_card_files_are_gone(self):
        for path in RETIRED_FILES:
            self.assertFalse(path.exists(), msg=str(path))


class TestCheckSites(unittest.TestCase):
    def test_no_attack_on_summon_turn_is_read_by_the_attack_restrictions(self):
        text = _squash(_read(ATTACK_RESTRICTIONS_C))
        self.assertIn("if (Effect_GlobalRuleActive(EFFECT_RULE_NO_ATTACK_ON_SUMMON_TURN))", text)

    def test_tributes_are_read_by_the_tribute_gate(self):
        self.assertIn("Effect_GlobalRuleActive(EFFECT_RULE_NO_TRIBUTES)", _read(TRIBUTE_HOOKS_C))

    def test_opponent_flags_use_the_fixed_duelist_helper(self):
        text = _squash(_read(DUEL_HELPERS_C))
        self.assertIn("Effect_GlobalRuleAgainstDuelist(EFFECT_RULE_OPP_NO_TRAPS_IN_BATTLE_PHASE, fixedDuelist)", text)
        self.assertIn("Effect_GlobalRuleAgainstDuelist(EFFECT_RULE_OPP_DRAW_ONLY_IN_DRAW_PHASE, fixedDuelist)", text)

    def test_skeleton_trap_copy_is_checked_against_its_own_duelist(self):
        text = _squash(_read(TRIGGERS_C))
        self.assertIn("Duel_IsCardActivationBlockedFor(fixedDuelist, owner)", text)
        self.assertNotIn("Duel_IsCardActivationBlocked(owner)", text)

    def test_attack_window_counts_as_battle_phase(self):
        self.assertIn("gTrapWindowKind != TRAP_WINDOW_ATTACK", _read(DUEL_HELPERS_C))


class TestLayouts(unittest.TestCase):
    def test_pg5_layouts_exist(self):
        header = _read(LAYOUTS_H)
        source = _read(LAYOUTS_C)
        for name in ("VengefulBogSpiritSummonTurn", "TheDarkDoorTwoAttackers", "MaskOfRestrictSummon",
                     "MaskOfRestrictArcherTribute", "MirageDragonAiMirrorForce", "MirageDragonNoTrap"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header, msg=name)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", source, msg=name)


if __name__ == "__main__":
    unittest.main()
