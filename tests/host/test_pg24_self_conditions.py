#!/usr/bin/env python3
"""PG24: five self-condition monsters (Stealth Bird, Arsenal Bug, Berserk Gorilla, Yata-Garasu, Spirit of the Pot of Greed).

Checks the wiring, not the counts: the manifest rows and their encodings, the generator's new keys and their rejections, the
runtime sites that read them (flip summon event, set_to, the while kinds, MUST_ATTACK at the player's End Turn and the AI's
end-turn decision, the summoned-or-flipped mark and its turn-boundary clear, the optional decider, Yata-Garasu's Special Summon
ban), and that the legacy hooks, files and RAM of the five cards are gone. No tally total, end position or RAM address is pinned.
"""

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
GLOBAL_RULES_C = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
BATTLE_PHASE_C = ROOT / "src_custom" / "effect_system" / "effect_battle_phase.c"
SCROLL_HOOKS_C = ROOT / "src_custom" / "duel_opponent_hand_scroll_hooks.c"
AI_HOOKS_C = ROOT / "src_custom" / "ai_hooks.c"
AI_SIM_C = ROOT / "src_custom" / "ai_simulation_hooks.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
PERMANENT_HOOKS_C = ROOT / "src_custom" / "permanent_effect_hooks.c"
RAM_IWRAM = ROOT / "asm" / "ram_map_iwram.s"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"

FIVE = ("STEALTH_BIRD", "ARSENAL_BUG", "BERSERK_GORILLA", "YATA_GARASU", "SPIRIT_OF_THE_POT_OF_GREED")

LEGACY_FILES = [
    ROOT / "src_custom" / "activated_effects" / "stealth_bird.c",
    ROOT / "src_custom" / "permanent_effects" / "arsenal_bug.c",
    ROOT / "src_custom" / "permanent_effects" / "berserk_gorilla.c",
    ROOT / "src_custom" / "battle_effects" / "yata_garasu.c",
    ROOT / "src_custom" / "permanent_effects" / "spirit_of_the_pot_of_greed.c",
    ROOT / "include" / "arsenal_bug.h",
    ROOT / "include" / "berserk_gorilla.h",
    ROOT / "include" / "yata_garasu.h",
    ROOT / "include" / "spirit_of_the_pot_of_greed.h",
]

LEGACY_NAMES = (
    "ActivateStealthBirdEffect", "ShouldActivateArsenalBug", "ActivateArsenalBug", "ShouldActivateBerserkGorilla",
    "ActivateBerserkGorilla", "TryEnforceBerserkGorillaOnMonsterPlacement", "BerserkGorilla_CannotUseDefensePosition",
    "ApplyYataGarasuBattleEffect", "ShouldSkipDrawPhaseForYataGarasu", "ConsumeYataGarasuSkipDraw",
    "ResetYataGarasuSkipDraw", "gYataGarasuSkipDrawDuelist", "TrySpiritOfThePotOfGreedAfterPotOfGreed",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _scripts_for(card: str) -> list:
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s["cardId"] == card]


def _load_generator():
    sys.path.insert(0, str(GENERATOR.parent))
    try:
        import importlib.util

        spec = importlib.util.spec_from_file_location("generate_effect_scripts_pg24", GENERATOR)
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        return mod
    finally:
        sys.path.pop(0)


GEN = _load_generator()


class ManifestRowsTests(unittest.TestCase):
    def test_stealth_bird_rows(self):
        rows = _scripts_for("STEALTH_BIRD")
        triggers = {r["trigger"] for r in rows}
        self.assertEqual(triggers, {"IGNITION", "ON_FLIP"})
        ign = next(r for r in rows if r["trigger"] == "IGNITION")
        self.assertEqual(ign["steps"], [{"op": "SK_CHANGE_POSITION", "this_card": True, "position": "FACE_DOWN_DEFENSE"}])
        flip = next(r for r in rows if r["trigger"] == "ON_FLIP")
        self.assertIs(flip.get("flip_summon"), True)
        self.assertNotIn("optional", flip)
        self.assertEqual(flip["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000}])

    def test_arsenal_bug_row(self):
        (row,) = _scripts_for("ARSENAL_BUG")
        self.assertEqual(row["trigger"], "PERMANENT")
        self.assertEqual(row["while"], {"no_other_own_type": "INSECT"})
        self.assertEqual(row["steps"], [{"op": "SK_STAT_DELTA", "stat": "BOTH", "set_to": 1000, "mode": "SCAN",
                                         "this_card": True}])

    def test_berserk_gorilla_rows(self):
        rule = next(r for r in _scripts_for("BERSERK_GORILLA") if r["trigger"] == "RULE")
        self.assertEqual(rule["rules"], ["MUST_ATTACK"])
        destroy = next(r for r in _scripts_for("BERSERK_GORILLA") if r["trigger"] == "PERMANENT")
        self.assertEqual(destroy["while"], {"self_position": "DEFENSE"})
        self.assertEqual(destroy["steps"], [{"op": "SK_DESTROY", "this_card": True}])

    def test_yata_garasu_rows(self):
        draw = next(r for r in _scripts_for("YATA_GARASU") if r["trigger"] == "ON_BATTLE_DAMAGE")
        self.assertEqual(draw["steps"], [{"op": "SK_SKIP_DRAW_PHASE", "who": "OPP"}])
        ret = next(r for r in _scripts_for("YATA_GARASU") if r["trigger"] == "ON_END_PHASE")
        self.assertEqual(ret["while"], {"self_summoned_or_flipped_this_turn": True})
        self.assertEqual(ret["steps"], [{"op": "SK_RETURN_TO_HAND", "this_card": True}])

    def test_spirit_row(self):
        (row,) = _scripts_for("SPIRIT_OF_THE_POT_OF_GREED")
        self.assertEqual(row["trigger"], "ON_ANY_SPELL")
        self.assertIs(row.get("optional"), True)
        self.assertEqual(row["decider"], "EVENT_CONTROLLER")
        self.assertEqual(row["event_filter"], {"card_kind": "SPELL", "card_id": "POT_OF_GREED"})
        self.assertEqual(row["while"], {"self_position": "ATTACK"})
        self.assertEqual(row["steps"], [{"op": "SK_DRAW", "who": "EVENT_CONTROLLER", "count": 1}])

    def test_pot_of_greed_has_no_legacy_after_hook(self):
        (pot,) = [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == "POT_OF_GREED"]
        self.assertNotIn("afterSteps", pot)


class GeneratorRejectionTests(unittest.TestCase):
    def _rejects(self, entry, fragment):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([entry], "pg24")
        self.assertIn(fragment, str(ctx.exception))

    def test_flip_summon_only_on_on_flip(self):
        self._rejects({"cardId": "KURIBOH", "trigger": "ON_SUMMON", "flip_summon": True,
                       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "flip_summon (true) is only for trigger ON_FLIP")

    def test_decider_needs_optional_on_any_spell(self):
        self._rejects({"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL", "decider": "EVENT_CONTROLLER",
                       "steps": [{"op": "SK_DRAW", "who": "EVENT_CONTROLLER", "count": 1}]}, "decider EVENT_CONTROLLER needs")

    def test_this_card_destroy_only_permanent(self):
        self._rejects({"cardId": "KURIBOH", "trigger": "ON_BATTLED",
                       "steps": [{"op": "SK_DESTROY", "this_card": True}]}, "this_card is only for trigger PERMANENT")

    def test_this_card_position_needs_a_real_position(self):
        self._rejects({"cardId": "KURIBOH", "trigger": "IGNITION",
                       "steps": [{"op": "SK_CHANGE_POSITION", "this_card": True, "position": "TOGGLE"}]}, "this_card needs position")

    def test_set_to_excludes_amount(self):
        self._rejects({"cardId": "KURIBOH", "trigger": "PERMANENT",
                       "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 100, "set_to": 1000, "mode": "SCAN",
                                  "this_card": True}]}, "needs exactly one of amount and set_to")

    def test_set_to_needs_this_card_scan(self):
        self._rejects({"cardId": "KURIBOH", "trigger": "PERMANENT",
                       "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 1000, "mode": "SCAN"}]},
                      "set_to needs mode SCAN in a PERMANENT entry with this_card true")

    def test_no_other_own_type_needs_a_type_name(self):
        self._rejects({"cardId": "KURIBOH", "trigger": "PERMANENT", "while": {"no_other_own_type": "NOT_A_TYPE"},
                       "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 100, "mode": "SCAN", "this_card": True}]},
                      "no_other_own_type must be a TYPE_ name")

    def test_summoned_or_flipped_takes_true_only(self):
        self._rejects({"cardId": "KURIBOH", "trigger": "ON_END_PHASE",
                       "while": {"self_summoned_or_flipped_this_turn": False},
                       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}, "takes true only")

    def test_must_attack_is_a_self_rule(self):
        self.assertIn("MUST_ATTACK", GEN.SELF_ONLY_RULE_NAMES)
        self.assertIn("MUST_ATTACK", GEN.RULE_FLAG_NAMES)

    def test_skeleton_sample_still_passes(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"],
                                capture_output=True, text=True, cwd=ROOT)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


class HeaderEncodingTests(unittest.TestCase):
    def test_must_attack_is_bit_31(self):
        self.assertIn("#define EFFECT_RULE_MUST_ATTACK ((u64)1 << 31)", _read(EFFECT_H))

    def test_optional_decider_flag_is_bit_11(self):
        self.assertRegex(_read(EFFECT_H), r"EFFECT_FLAG_OPTIONAL_EVENT_DECIDER = 1 << 11")

    def test_while_kinds_are_appended(self):
        text = _read(EFFECT_H)
        opp_turn = text.index("EFFECT_WHILE_OPP_TURN,")
        self.assertLess(opp_turn, text.index("EFFECT_WHILE_NO_OTHER_OWN_TYPE,"))
        self.assertLess(text.index("EFFECT_WHILE_NO_OTHER_OWN_TYPE,"), text.index("EFFECT_WHILE_SUMMONED_OR_FLIPPED_THIS_TURN,"))

    def test_set_to_is_a2_bit_0x80(self):
        self.assertIn("#define EFFECT_STAT_DELTA_SET_TO         0x80", _read(EFFECT_SKELETON_H))

    def test_flip_summon_event_flag(self):
        self.assertIn("#define EFFECT_EVENT_FLIP_SUMMON 0x01", _read(EFFECT_EVENTS_H))

    def test_generated_while_table_has_the_new_kinds(self):
        table = _read(ROOT / "src_custom" / "generated" / "effect_registry.inc")
        self.assertIn("EFFECT_WHILE_NO_OTHER_OWN_TYPE", table)
        self.assertIn("EFFECT_WHILE_SUMMONED_OR_FLIPPED_THIS_TURN", table)


class RuntimeWiringTests(unittest.TestCase):
    def test_flip_summon_guard_checks_the_event_flag(self):
        text = _read(TRIGGERS_C)
        self.assertIn("FlipSummonRowNeedsFlipSummon(ctx)", text)
        self.assertIn("(ev->flags & EFFECT_EVENT_FLIP_SUMMON) == 0", text)

    def test_manual_flip_summon_emits_the_flip_summon_event(self):
        text = _read(MONSTER_HOOKS_C)
        self.assertIn("EffectEvent_EmitFlipSummon(zone, wasSet);", text)
        self.assertNotIn("EffectEvent_EmitFlipped(zone, wasSet);", text)

    def test_flipped_and_summoned_marks_are_set_and_cleared_at_the_boundary(self):
        events = _read(EVENTS_C)
        self.assertIn("EffectMark_SummonedOrFlipped(zone)", events)
        self.assertIn("EffectMark_ClearSummonedOrFlippedAfterEndPhase();", events)
        # The clear comes after the boundary's own emit, so the End Phase rows read the marks first.
        emit = events.index("EffectEvent_Emit(&ev);\n  /* PG24")
        clear = events.index("EffectMark_ClearSummonedOrFlippedAfterEndPhase();", emit)
        self.assertGreater(clear, emit)

    def test_summoned_marks_are_per_cell_rams(self):
        self.assertIn("gSummonedOrFlippedMaskOpponentRow", _read(RAM_IWRAM))
        self.assertIn("gSummonedOrFlippedMaskPlayerRow", _read(RAM_IWRAM))
        sim = _read(AI_SIM_C)
        self.assertIn("gAiSimSavedSummonedOrFlippedMaskPlayerRow", sim)
        self.assertIn("gSummonedOrFlippedMaskPlayerRow = gAiSimSavedSummonedOrFlippedMaskPlayerRow", sim)

    def test_while_readers(self):
        text = _read(EFFECT_C)
        self.assertIn("EffectMark_IsSummonedOrFlipped(ownerZone)", text)
        self.assertIn("WhileNoOtherOwnType(ownFixed, ownerZone, cond->param)", text)

    def test_decider_asks_the_event_controller(self):
        text = _read(EFFECT_C)
        self.assertIn("(e->flags & EFFECT_FLAG_OPTIONAL_EVENT_DECIDER) && ctx->event != NULL", text)
        self.assertIn("controllerFixed = ctx->event->controller;", text)

    def test_set_to_is_applied_in_the_scan_store(self):
        text = _read(OPS_C)
        self.assertIn("StatDeltaSetTo(zone, step);", text)
        self.assertIn("EffectStatDelta_AddScan(zone, atk, def);", text)

    def test_this_card_steps_cover_the_four_ops(self):
        text = _read(OPS_C)
        for op in ("EFFECT_SCRIPT_SK_BANISH:", "EFFECT_SCRIPT_SK_DESTROY:", "EFFECT_SCRIPT_SK_RETURN_TO_HAND:",
                   "EFFECT_SCRIPT_SK_CHANGE_POSITION:"):
            self.assertIn(op, text)

    def test_sk_draw_accepts_the_event_controller(self):
        text = _read(OPS_C)
        self.assertIn("if (step->a0 == EFFECT_WHO_EVENT_CONTROLLER) {", text)
        self.assertIn("return DrawFor(run->eventDuelist, step, run);", text)

    def test_event_filter_is_read_by_the_any_spell_guard(self):
        text = _read(TRIGGERS_C)
        self.assertIn("EventFilterMatchesRow(ctx)", text)

    def test_must_attack_enforced_for_the_player_end_turn(self):
        text = _read(SCROLL_HOOKS_C)
        self.assertEqual(text.count("EffectBattlePhase_MustAttackPending()"), 2)

    def test_must_attack_enforced_for_the_ai(self):
        text = _read(AI_HOOKS_C)
        self.assertIn("AiForceMustAttackAction()", text)
        self.assertIn("EffectBattlePhase_MustAttackCanAttack(zone)", text)

    def test_must_attack_reads_the_declared_attack_mask(self):
        text = _read(BATTLE_PHASE_C)
        self.assertIn("gMonstersDeclaredAttackThisTurn[fixedRow] & (1u << col)", text)
        self.assertIn("EFFECT_RULE_MUST_ATTACK", text)

    def test_yata_special_summon_ban_is_in_c(self):
        text = _read(DUEL_HELPERS_C)
        ban = text[text.index("u8 Duel_CardCannotBeSpecialSummoned"):]
        ban = ban[:ban.index("u8 Duel_BlocksExtraDeckSpecialSummon")]
        self.assertIn("cardId == YATA_GARASU", ban)

    def test_berserk_defense_block_is_gone_from_placement(self):
        self.assertNotIn("Berserk Gorilla cannot be placed in Defense", _read(DUEL_HELPERS_C))


class LegacyRemovalTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for path in LEGACY_FILES:
            with self.subTest(path=path.name):
                self.assertFalse(path.exists(), msg=str(path))

    def test_legacy_names_are_not_referenced(self):
        for path in (ROOT / "src_custom").rglob("*.c"):
            if "generated" in path.parts:
                continue
            text = _read(path)
            for name in LEGACY_NAMES:
                self.assertNotIn(name, text, msg=f"{name} still in {path}")
        for path in (ROOT / "src_custom").rglob("*.h"):
            text = _read(path)
            for name in LEGACY_NAMES:
                self.assertNotIn(name, text, msg=f"{name} still in {path}")

    def test_legacy_yata_ram_slot_is_gone(self):
        self.assertNotIn("gYataGarasuSkipDrawDuelist", _read(RAM_EWRAM))

    def test_permanent_override_table_has_no_five_cards(self):
        text = _read(PERMANENT_HOOKS_C)
        for const in ("ARSENAL_BUG", "BERSERK_GORILLA"):
            self.assertNotIn(f".cardId = {const}", text)

    def test_monster_enum_slot_is_kept(self):
        self.assertIn("MONSTER_EFFECT_STEALTH_BIRD", _read(ROOT / "include" / "constants" / "monster_effects.h"))

    def test_tally_has_no_legacy_rows_for_the_five(self):
        text = _read(TALLY)
        for name in ("Yata Garasu", "Arsenal Bug", "Berserk Gorilla", "Spirit of the Pot of Greed", "Stealth Bird"):
            self.assertIsNone(re.search(rf"^\| `[a-z_]+` \| `{re.escape(name)}` \|", text, re.M), msg=name)


class CardTextTests(unittest.TestCase):
    def test_popup_1_is_the_approved_text(self):
        data = json.loads(_read(ROOT / "tools" / "card_data_manifest.json"))
        cards = {c["card_const"]: c for c in data["cards"] if c.get("card_const") in FIVE}
        self.assertEqual(set(cards), set(FIVE))
        for const, card in cards.items():
            with self.subTest(card=const):
                self.assertEqual(card["effect_texts"]["popup_1"], card["description"]["pages"])


if __name__ == "__main__":
    unittest.main()
