"""S4a: the target gate on the monster and Standby triggers, SK_REQUIRE on them, the SK_STAGE TURN modes (until the
End Phase), and the four pilots (Silent Swordsman LV3 and LV5, Theinen the Great Sphinx, Thousand Energy).

The generator's encodings are checked by rendering in memory. The runtime is checked by reading the C source, as the other
skeleton tests do: which guard calls the gate, the turn table's reset and re-apply points, and the RAM symbols.
"""

from __future__ import annotations

import importlib.util
import json
import re
import subprocess
import sys
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    layout_number,
    registry_rows_fields,
    symbols_from,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
EFFECT_H = ROOT / "include" / "effect.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TURN_C = ROOT / "src_custom" / "effect_system" / "effect_turn_stages.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
PERMANENT_HOOKS_C = ROOT / "src_custom" / "permanent_effect_hooks.c"
INIT_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, header: str) -> str:
    start = text.index(header)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace:i + 1]
    raise AssertionError(f"no body for {header}")


def _manifest_entries(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


def _card(card: str) -> dict:
    for c in json.loads(_read(CARD_MANIFEST))["cards"]:
        if c.get("card_const") == card:
            return c
    raise AssertionError(card)


# The monster and Standby triggers whose guard runs the target gate (S4a Part A).
GATED_GUARDS = {
    "EffectCond_SkelSelfEvent": "ON_DESTROYED / ON_BATTLE_DESTROYED",
    "EffectCond_SkelSelfSummoned": "ON_SUMMON",
    "EffectCond_SkelStandby": "ON_STANDBY",
    "EffectCond_SkelEndPhase": "ON_END_PHASE",
    "EffectCond_SkelOppActivate": "ON_OPP_ACTIVATE",
    "EffectCond_SkelAnySpell": "ON_ANY_SPELL",
    "EffectCond_SkelBattleDestroys": "ON_BATTLE_DESTROYS",
    "EffectCond_SkelBattleDamage": "ON_BATTLE_DAMAGE",
    "EffectCond_SkelOppSummon": "ON_OPP_SUMMON",
}

GATED_TRIGGERS = {"ON_SUMMON", "ON_STANDBY", "ON_END_PHASE", "ON_BATTLE_DESTROYS", "ON_BATTLE_DAMAGE", "ON_ANY_SPELL",
                  "ON_OPP_SUMMON", "ON_MY_SUMMON", "ON_OPP_ACTIVATE", "ON_DESTROYED", "ON_BATTLE_DESTROYED",
                  "ON_ATTACK_DECLARED", "ON_ATTACKED", "ON_FLIP",  # S6b: the attack triggers are gated too; S7b: ON_FLIP
                  "ON_LP_GAIN", "ON_EFFECT_DAMAGE", "ON_ADDED_TO_HAND_FROM_DECK",  # PG18: Watapon's hand row
                  "ON_BATTLED",  # PG23: the surviving monster's battle (D.D. Warrior, Des Kangaroo, Hyper Hammerhead, Harpie Lady #3)
                  "ON_END_OF_BATTLE_PHASE",  # PG28: Vampire Baby's Battle Phase end (the target gate; the summon needs a target)
                  # LPG1: the LP triggers (the face-up monster or Spell guard)
                  "ON_SENT_TO_GY",  # STG1: the card's own send (the target gate)
                  "ON_ANY_SENT_TO_GY",  # PG44: a Field Spell row on any card's send (the target gate: the Archfiend search)
                  "GY_STANDBY", "GY_END_PHASE"}  # GY1: the Graveyard turn triggers (the target gate, per copy)

# Existing manifest rows that fire with no target (the gate would refuse them; their behaviour before S4a was the popup).
FIRES_WITHOUT_TARGET = {"DOOM_VIRUS_DRAGON", "REPTILIANNE_GARDNA", "GRAVEKEEPERS_CHIEF", "YELLOW_GADGET", "RED_GADGET",
                        "KAISER_GLIDER", "DARK_MAGICIAN_OF_CHAOS", "DARK_DUST_SPIRIT", "KING_TIGER_WANGHU",
                        "REAPER_ON_THE_NIGHTMARE", "FAMILIAR_KNIGHT", "GREEN_GADGET", "RYKO_LIGHTSWORN_HUNTER",
                        "CELESTIA_LIGHTSWORN_ANGEL"}


class TestTargetGateWiring(unittest.TestCase):
    def test_every_gated_guard_runs_the_target_gate(self):
        text = _read(TRIGGERS_C)
        for guard in GATED_GUARDS:
            body = _function_body(text, f"u8 {guard}(struct EffectCtx *ctx)")
            self.assertIn("SkelTargetGate(ctx)", body, msg=guard)

    def test_gate_helper_skips_only_the_flagged_rows(self):
        body = _function_body(_read(TRIGGERS_C), "static u8 SkelTargetGate(struct EffectCtx *ctx)")
        self.assertIn("EFFECT_FLAG_FIRES_WITHOUT_TARGET", body)
        self.assertIn("return EffectCond_SkeletonGate(ctx);", body)

    def test_permanent_guard_has_no_gate(self):
        body = _function_body(_read(TRIGGERS_C), "u8 EffectCond_SkelPermanent(struct EffectCtx *ctx)")
        self.assertNotIn("SkelTargetGate", body)
        self.assertNotIn("EffectCond_SkeletonGate", body)

    def test_gate_tracks_the_zone_freed_by_a_send_to_gy(self):
        body = _function_body(_read(TRIGGERS_C), "u8 EffectCond_SkeletonGate(struct EffectCtx *ctx)")
        self.assertIn("EffectSkeleton_StepHasTargetAfterHands(&script->steps[i], &run, monsterZoneFreed, handFreed, handAdded)", body)  # INF14 revision
        self.assertIn("EffectSkeleton_StepFreesMonsterZone(&script->steps[i], &run)", body)

    def test_special_summon_gate_accepts_a_freed_zone(self):
        ops = _read(OPS_C)
        body = _function_body(ops, "u8 EffectSkeleton_StepHasTargetAfterHands(")
        self.assertIn("if (!(monsterZoneFreed && summonTurn == controller)", body)  # S5a: the freed row is the controller's own
        self.assertIn("EffectSkeleton_StepHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)",
                      ops)

    def test_tribute_counts_as_a_freed_zone_for_a_later_summon(self):
        # FIX1 (A): an SK_TRIBUTE of count monsters from the controller's row frees a zone, so a later SK_SPECIAL_SUMMON
        # in the same entry passes the gate even with the row full (Photon Generator Unit).
        ops = _read(OPS_C)
        body = _function_body(ops, "u8 EffectSkeleton_StepFreesMonsterZone(")
        self.assertIn("if (step->op == EFFECT_SCRIPT_SK_TRIBUTE)", body)
        self.assertIn("return TributeFreesMonsterZone(step, run);", body)
        helper = _function_body(ops, "static u8 TributeFreesMonsterZone(")
        self.assertIn("CountZonesFor(WhoDuelistAt(step->a0, 0, run->controller), EFFECT_ZONE_MONSTERS, step->filter, run, SK_FLAG_SKIP_GODS)",
                      helper)
        self.assertIn("u16 want = step->a2 == 0 ? 1 : step->a2;", helper)
        self.assertIn("if (!(monsterZoneFreed && summonTurn == controller)", _function_body(
            ops, "u8 EffectSkeleton_StepHasTargetAfterHands("))

    def test_flag_is_declared_in_the_header(self):
        self.assertIn("EFFECT_FLAG_FIRES_WITHOUT_TARGET = 1 << 4", _read(EFFECT_H))


class TestGeneratorGate(unittest.TestCase):
    def test_gated_triggers_are_the_monster_and_standby_set(self):
        self.assertEqual(GEN.GATED_TRIGGERS, frozenset(GATED_TRIGGERS))

    def test_require_is_accepted_on_every_gated_trigger(self):
        for trigger in GATED_TRIGGERS:
            self.assertIn(trigger, GEN.REQUIRE_TRIGGERS)
            entry = {"cardId": "SUMMONED_SKULL", "trigger": trigger,
                     "steps": [{"op": "SK_REQUIRE", "lp_min": 1000}]}
            if trigger in GEN.LP_WHO_TRIGGERS:  # LPG1: the LP triggers need who
                entry["who"] = "SELF"
            if trigger in GEN.MY_SUMMON_TRIGGERS:  # PG13: ON_MY_SUMMON is a face-up Spell or Trap row
                entry = {"cardId": "PRECIOUS_CARDS_FROM_BEYOND", "kind": "SPELL", "trigger": trigger,
                         "stays_on_field": True, "steps": [{"op": "SK_REQUIRE", "lp_min": 1000}]}
            if trigger == "ON_ANY_SENT_TO_GY":  # PG44: a Field Spell row (kind SPELL)
                entry = {"cardId": "PANDEMONIUM", "kind": "SPELL", "trigger": trigger,
                         "steps": [{"op": "SK_REQUIRE", "lp_min": 1000}]}
            GEN.render_scripts_table([entry], f"require on {trigger}")

    def test_require_is_refused_on_the_permanent_and_rule_triggers(self):
        self.assertNotIn("PERMANENT", GEN.REQUIRE_TRIGGERS)
        self.assertNotIn("RULE", GEN.REQUIRE_TRIGGERS)

    def test_fires_without_target_is_refused_outside_the_gated_triggers(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([{"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
                                       "fires_without_target": True,
                                       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}], "x")
        self.assertIn("fires_without_target is only for the gated triggers", str(ctx.exception))

    def test_check_skeleton_sample_reports_the_turn_and_gate_rules(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("TURN stage and gate rules ok", result.stdout)

    def test_fires_without_target_reaches_the_registry_row(self):
        rows, _ = GEN.build_registry_rows({"scripts": [{"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON",
                                                        "fires_without_target": True,
                                                        "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                                                                   "amount": -500}]}],
                                           "effects": []})
        self.assertEqual(len(rows), 1)
        self.assertIn("EFFECT_FLAG_FIRES_WITHOUT_TARGET", rows[0].flags)


class TestManifestAudit(unittest.TestCase):
    def test_existing_gated_rows_keep_their_old_behaviour_where_the_gate_would_refuse(self):
        flagged = {s["cardId"] for s in json.loads(_read(MANIFEST))["scripts"]
                   if s.get("fires_without_target")}
        self.assertEqual(flagged, FIRES_WITHOUT_TARGET)

    def test_gated_rows_that_always_pass_are_not_flagged(self):
        # Every row on a gated trigger whose steps never refuse (CHANGE_LP, NEGATE, ADD_COUNTER) carries no flag.
        for card in ("BREAKER_THE_MAGICAL_WARRIOR", "NIGHTMARE_WHEEL", "GRANADORA", "STARDUST_DRAGON",
                     "SILENT_SWORDSMAN_LV7", "HORUS_THE_BLACK_FLAME_DRAGON_LV8", "BURNING_LAND", "MASK_OF_THE_ACCURSED",
                     "ROYAL_MAGICAL_LIBRARY", "SKILLED_DARK_MAGICIAN", "SKILLED_WHITE_MAGICIAN"):
            for entry in _manifest_entries(card):
                self.assertNotIn("fires_without_target", entry, msg=card)

    def test_every_gated_manifest_entry_is_on_a_gated_trigger(self):
        for entry in json.loads(_read(MANIFEST))["scripts"]:
            if entry.get("trigger") in ("ON_STANDBY", "ON_END_PHASE", "ON_SUMMON", "ON_DESTROYED"):
                self.assertIn(entry["trigger"], GATED_TRIGGERS)

    def test_registry_rows_of_flagged_cards_carry_the_flag(self):
        registry = _read(ROOT / "src_custom" / "generated" / "effect_registry.inc")
        for card in FIRES_WITHOUT_TARGET:
            self.assertIn(f"    {card},", registry, msg=card)
        self.assertEqual(registry.count("EFFECT_FLAG_FIRES_WITHOUT_TARGET"),
                         sum(1 for f in registry_rows_fields(registry) if "EFFECT_FLAG_FIRES_WITHOUT_TARGET" in f[5]))  # TS2 adds CELESTIA_LIGHTSWORN_ANGEL; C2 adds FAMILIAR_KNIGHT; C3 adds GREEN_GADGET; G6 adds RYKO_LIGHTSWORN_HUNTER


class TestTurnStageGenerator(unittest.TestCase):
    def test_stage_modes_match_the_c_enum(self):
        header = _read(SKELETON_H)
        for name, value in (("PERM", 0), ("TEMP", 1), ("SELF_PERM", 2), ("SELF_TEMP", 3), ("TURN", 4),
                            ("SELF_TURN", 5)):
            self.assertEqual(GEN.STAGE_MODE[name], value)
            self.assertIn(f"EFFECT_STAGE_{name} = {value}", header)

    def test_turn_modes_are_accepted_wherever_temp_is(self):
        # Monsters of who, face-down included, a pick, a target step (ATTACKER / EVENT).
        ok = [
            {"op": "SK_STAGE", "who": "SELF", "mode": "TURN", "count": 1, "amount": 2},
            {"op": "SK_STAGE", "who": "OPP", "mode": "TURN", "count": "ALL", "amount": -1,
             "filter": {"card_kind": "MONSTER"}},
            {"op": "SK_STAGE", "who": "SELF", "mode": "TURN", "count": 1, "amount": 1, "pick": True},
            {"op": "SK_STAGE", "who": "SELF", "mode": "TURN", "count": 1, "amount": 1, "include_face_down": True},
        ]
        for step in ok:
            GEN.render_scripts_table([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}], "turn ok")
        GEN.render_scripts_table([{"cardId": "MIRROR_FORCE", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
                                   "steps": [{"op": "SK_STAGE", "target": "ATTACKER", "mode": "TURN",
                                              "amount": -1}]}], "attacker turn")
        GEN.render_scripts_table([{"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON",
                                   "steps": [{"op": "SK_STAGE", "target": "EVENT", "mode": "TURN",
                                              "amount": -1}]}], "event turn")

    def test_self_turn_takes_no_who_or_count_and_no_pick(self):
        for step in ({"op": "SK_STAGE", "mode": "SELF_TURN", "who": "SELF", "amount": 1},
                     {"op": "SK_STAGE", "mode": "SELF_TURN", "amount": 1, "pick": True}):
            with self.assertRaises(SystemExit):
                GEN.render_scripts_table([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}], "x")

    def test_turn_mode_stage_maps_to_the_turn_stage_enum_in_the_script_table(self):
        text = GEN.render_scripts_table([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [
            {"op": "SK_STAGE", "who": "SELF", "mode": "TURN", "count": 1, "amount": 2}]}], "t")
        self.assertIn("EFFECT_SCRIPT_SK_STAGE, EFFECT_WHO_SELF, 4, 1, 2, 0", text)


class TestTurnStageRuntime(unittest.TestCase):
    def test_ops_apply_the_mode_and_record_the_turn_modes(self):
        ops = _read(OPS_C)
        apply_body = _function_body(ops, "static void ApplyStages(struct DuelCard *zone, u8 mode, s32 delta)")
        self.assertIn("EffectTurnStages_Add(zone, delta);", apply_body)
        self.assertIn("StageModeIsTemp(mode)", apply_body)
        self.assertIn("step->a1 > EFFECT_STAGE_SELF_TURN", ops)
        self.assertIn("if (StageModeIsSelf(step->a1)) {", ops)

    def test_self_turn_stage_goes_through_stage_self(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult StageSelf(")
        self.assertIn("ApplyStages(zone, step->a1, step->s0);", body)

    def test_turn_stage_helpers_are_declared_and_defined(self):
        header = _read(SKELETON_H)
        text = _read(TURN_C)
        for name in ("EffectTurnStages_Add", "EffectTurnStages_Reapply", "EffectTurnStages_OnZoneLeave",
                     "EffectTurnStages_ResetAll"):
            self.assertIn(f"void {name}(", header, msg=name)
            self.assertIn(f"void {name}(", text, msg=name)

    def test_reapply_checks_the_card_and_face_up_and_drops_the_rest(self):
        body = _function_body(_read(TURN_C), "void EffectTurnStages_Reapply(void)")
        self.assertIn("zone->id == cardId && EffectZone_IsFaceUpForEffects(zone)", body)
        self.assertIn("ClearEntry(slot, col);", body)
        self.assertIn("if (!gAiSimInBatch)", body)

    def test_table_mutations_are_skipped_in_the_ai_batch_simulation(self):
        text = _read(TURN_C)
        for name in ("EffectTurnStages_Add", "EffectTurnStages_OnZoneLeave", "EffectTurnStages_ResetAll"):
            self.assertIn("gAiSimInBatch", _function_body(text, f"void {name}("), msg=name)

    def test_permanent_scan_reapplies_after_every_temp_reset(self):
        text = _read(PERMANENT_HOOKS_C)
        self.assertEqual(text.count("EffectTurnStages_Reapply();"), 3)
        self.assertIn("ResetTempStagesForFieldCards();\n    EffectTurnStages_Reapply();", text)  # AI simulation path
        self.assertIn("ResetTempStagesForAllCards();\n    EffectTurnStages_Reapply();\n    CheckBoardForPermanentEffects__Hook(FALSE);", text)
        self.assertIn("ResetTempStagesForAllCards();\n  EffectTurnStages_Reapply();\n  if (showScanner)", text)

    def test_turn_boundary_and_duel_start_clear_the_table(self):
        self.assertIn("EffectTurnStages_ResetAll();", _function_body(_read(EVENTS_C), "void EffectEvent_OnTurnBoundary(void)"))
        self.assertIn("EffectTurnStages_ResetAll();", _function_body(_read(INIT_HOOKS_C),
                                                                     "void InitBoard__Replacement(void)"))

    def test_zone_leave_clears_the_cell(self):
        self.assertIn("EffectTurnStages_OnZoneLeave(zone);",
                      _function_body(_read(INIT_HOOKS_C), "void ClearZone__Replacement(struct DuelCard *zone)"))

    def test_table_is_declared_in_the_ewram_map_and_not_defined_in_c(self):
        ewram = _read(EWRAM_S)
        self.assertRegex(ewram, r"_kernel_malloc_ewram_array gEffectTurnStageIds, 0x14")
        self.assertRegex(ewram, r"_kernel_malloc_ewram_array gEffectTurnStageAmounts, 0xA")
        self.assertNotRegex(_read(TURN_C), r"^(u16|s8) gEffectTurnStage", msg="defined in C; the map owns it")

    def test_thousand_energy_ram_is_gone(self):
        self.assertNotIn("gThousandEnergy", _read(EWRAM_S))

    def test_turn_table_is_cleared_for_the_turn_change_not_at_the_end_phase_destroy(self):
        # The boundary clear runs in EffectEvent_OnTurnBoundary (after the End Phase work, before the new turn's scan).
        body = _function_body(_read(EVENTS_C), "void EffectEvent_OnTurnBoundary(void)")
        self.assertLess(body.index("EffectTurnStages_ResetAll();"), body.index("AncientGearDrill_OnTurnBoundary();"))


class TestPilotEntries(unittest.TestCase):
    def test_silent_swordsman_lv3_standby_sends_then_summons_lv5_from_the_deck(self):
        (entry,) = _manifest_entries("SILENT_SWORDSMAN_LV3")
        self.assertEqual(entry["trigger"], "ON_STANDBY")
        self.assertEqual(entry["steps"], [
            {"op": "SK_SEND_SELF_TO_GY"},
            {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "filter": {"card_id": "SILENT_SWORDSMAN_LV5"}},
        ])

    def test_silent_swordsman_lv5_standby_sends_then_summons_lv7_from_the_deck(self):
        (entry,) = _manifest_entries("SILENT_SWORDSMAN_LV5")
        self.assertEqual(entry["trigger"], "ON_STANDBY")
        self.assertEqual(entry["steps"], [
            {"op": "SK_SEND_SELF_TO_GY"},
            {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "filter": {"card_id": "SILENT_SWORDSMAN_LV7"}},
        ])

    def test_theinen_summon_requires_500_lp_pays_it_and_gains_3000(self):
        (entry,) = _manifest_entries("THEINEN_THE_GREAT_SPHINX")
        self.assertEqual(entry["trigger"], "ON_SUMMON")
        self.assertEqual(entry["steps"], [
            {"op": "SK_REQUIRE", "lp_min": 500},
            {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -500},
            {"op": "SK_STAGE", "mode": "SELF_TURN", "amount": 6},
        ])

    def test_thousand_energy_is_a_spell_turn_stage_on_level_two_monsters(self):
        (entry,) = _manifest_entries("THOUSAND_ENERGY")
        self.assertEqual((entry["kind"], entry["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertEqual(entry["steps"], [
            {"op": "SK_STAGE", "who": "SELF", "mode": "TURN", "count": "ALL", "amount": 2,
             "filter": {"card_kind": "MONSTER", "level_min": 2, "level_max": 2}},
        ])

    def test_pilot_registry_rows(self):
        rows, _ = GEN.build_registry_rows({"scripts": [
            e for e in json.loads(_read(MANIFEST))["scripts"]
            if e["cardId"] in ("SILENT_SWORDSMAN_LV3", "SILENT_SWORDSMAN_LV5", "THEINEN_THE_GREAT_SPHINX",
                               "THOUSAND_ENERGY")], "effects": []})
        by_card = {}
        for row in rows:
            by_card.setdefault(row.card, []).append(row)
        self.assertEqual(sorted(by_card), sorted(["SILENT_SWORDSMAN_LV3", "SILENT_SWORDSMAN_LV5",
                                                  "THEINEN_THE_GREAT_SPHINX", "THOUSAND_ENERGY"]))
        for card in ("SILENT_SWORDSMAN_LV3", "SILENT_SWORDSMAN_LV5"):
            (row,) = [r for r in by_card[card] if r.is_event]
            self.assertEqual(row.condition, "EffectCond_SkelStandby")
            self.assertIn("EFFECT_FLAG_PER_COPY", row.flags)
        (row,) = by_card["THEINEN_THE_GREAT_SPHINX"]
        self.assertEqual(row.condition, "EffectCond_SkelSelfSummoned")
        (row,) = by_card["THOUSAND_ENERGY"]
        self.assertEqual(row.condition, "EffectCond_SkeletonGate")

    def test_pilot_card_text_is_the_new_text(self):
        expected = {
            "SILENT_SWORDSMAN_LV3": "During your Standby Phase: send this face-up card to the GY; Special Summon 1 "
                                    "Silent Swordsman LV5 from your Deck.",
            "SILENT_SWORDSMAN_LV5": "During your Standby Phase: send this face-up card to the GY; Special Summon 1 "
                                    "Silent Swordsman LV7 from your Deck.",
            "THEINEN_THE_GREAT_SPHINX": "When this card is Summoned: pay 500 LP; it gains 3000 ATK and DEF until the "
                                        "End Phase.",
            "THOUSAND_ENERGY": "All face-up Level 2 monsters you control gain 1000 ATK and DEF until the End Phase.",
        }
        for card, text in expected.items():
            popups = _card(card)["effect_texts"]
            self.assertEqual(popups, {"popup_1": text}, msg=card)
            self.assertIn(text, _card(card)["description"]["pages"], msg=card)

    def test_theinen_pages_keep_the_summon_sentences(self):
        pages = _card("THEINEN_THE_GREAT_SPHINX")["description"]["pages"]
        self.assertTrue(pages.startswith("This card cannot be Normal Summoned or Set."))

    def test_thousand_energy_text_has_no_end_phase_destroy(self):
        text = _card("THOUSAND_ENERGY")["description"]["pages"]
        self.assertNotIn("Destroy", text)
        self.assertNotIn("Normal", text)


class TestPilotLegacyRemoved(unittest.TestCase):
    DELETED = (
        "src_custom/activated_effects/silent_swordsman_lv3.c",
        "src_custom/activated_effects/silent_swordsman_lv5.c",
        "src_custom/activated_effects/theinen_the_great_sphinx.c",
        "src_custom/spell_effects/thousand_energy.c",
        "include/thousand_energy.h",
    )

    def test_bespoke_files_are_deleted(self):
        for rel in self.DELETED:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_no_dispatch_or_wiring_left(self):
        for path in (ROOT / "src_custom" / "monster_effect_hooks.c", ROOT / "src_custom" / "turn_effect_hooks.c",
                     ROOT / "src_custom" / "code_803F02C_hooks.c", ROOT / "src_custom" / "generated" /
                     "spell_effect_dispatch_cases.inc", ROOT / "src_custom" / "generated" /
                     "spell_effect_dispatch_decls.inc"):
            text = _read(path)
            for name in ("ThousandEnergy", "THOUSAND_ENERGY", "CanActivateTHEINEN", "ActivateTHEINEN",
                         "SILENT_SWORDSMAN_LV3Effect", "SILENT_SWORDSMAN_LV5Effect", "CanActivateSILENT_SWORDSMAN_LV"):
                self.assertNotIn(name, text, msg=f"{name} in {path}")

    def test_thousand_energy_end_of_turn_hooks_are_gone(self):
        for path in (ROOT / "src_custom" / "turn_effect_hooks.c", INIT_HOOKS_C):
            self.assertNotIn("DestroyThousandEnergyMonstersAtEndOfTurn", _read(path), msg=str(path))
        self.assertNotIn("ResetThousandEnergyState", _read(INIT_HOOKS_C))

    def test_torpedo_fish_and_chaos_max_no_longer_grant_the_dropped_immunities(self):
        self.assertNotIn("SILENT_SWORDSMAN_LV5", _read(ROOT / "src_custom" / "card_passives" / "torpedo_fish.c"))
        self.assertNotIn("SILENT_SWORDSMAN_LV3", _read(
            ROOT / "src_custom" / "card_passives" / "blue_eyes_chaos_max_dragon.c"))

    def test_tally_rows_are_removed_and_total_updated(self):
        tally = _read(TALLY_MD)
        for rel in ("thousand_energy.c", "theinen_the_great_sphinx.c", "silent_swordsman_lv3.c",
                    "silent_swordsman_lv5.c"):
            self.assertNotIn(rel, tally)
        rows = sum(1 for line in tally.splitlines() if line.startswith("| `"))
        self.assertIn(f"- `{rows}` effects", tally)


class TestScreenshotLayouts(unittest.TestCase):
    def test_two_layouts_are_the_last_two_table_entries(self):
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(symbols_from(names, "sScreenshotLayout_PaladinOfWhiteDragon", 7), ["sScreenshotLayout_PaladinOfWhiteDragon", "sScreenshotLayout_WhiteHornedDragon", "sScreenshotLayout_WildNaturesRelease", "sScreenshotLayout_TornadoBird", "sScreenshotLayout_MysticalSpaceTyphoon", "sScreenshotLayout_Kaibaman", "sScreenshotLayout_DragonsMirror"])  # B2 appends Gladius (--layout 38): the last entry. B1 appends Dragon's Mirror (--layout 37), after Kaibaman. S6a; S6b; S7a
        self.assertEqual(layout_number("sScreenshotLayout_GladiatorBeastsBattleGladius", names), 38)
        self.assertEqual(layout_number("sScreenshotLayout_IcarusAttack", names), 39)  # --layout 39
        self.assertEqual(layout_number("sScreenshotLayout_IcarusAttackAi", names), 40)  # --layout 40
        self.assertEqual(layout_number("sScreenshotLayout_Surface", names), 41)  # SURFACE appends --layout 41
        self.assertEqual(layout_number("sScreenshotLayout_MirrorForceAi", names), 43)  # POS1 appends Book of Moon (--layout 44). 
        self.assertEqual(layout_number("sScreenshotLayout_BookOfMoon", names), 44)  # FK1: MIRROR_FORCE_AI appends --layout 43 (PHOTON_GENERATOR_UNIT is --layout 42)  # PHOTON_GENERATOR_UNIT appends --layout 42
        self.assertEqual(layout_number("sScreenshotLayout_FirePrincess", names), 45)  # LPG1: --layout 45
        self.assertEqual(layout_number("sScreenshotLayout_InvaderOfTheThrone", names), 46)  # ITT: Invader of the Throne is --layout 46, the last entry
        self.assertEqual(layout_number("sScreenshotLayout_Fenrir", names), 47)
        self.assertEqual(layout_number("sScreenshotLayout_DarklordMarie", names), 48)  # GY1: Darklord Marie is --layout 48
        self.assertEqual(layout_number("sScreenshotLayout_DestinyHeroMalicious", names), 49)  # GY_IGNITION: Destiny HERO - Malicious is --layout 49, the last entry

    def test_titles_and_declarations(self):
        scripts = _read(MECH_SCRIPTS)
        self.assertIn('sShot_Title_SilentSwordsmanLv5[] APPEND_RODATA = "Silent Swordsman LV5";', scripts)
        self.assertIn('sShot_Title_TheinenTheGreatSphinx[] APPEND_RODATA = "Theinen the Great Sphinx";', scripts)
        header = _read(LAYOUTS_H)
        layouts = _read(LAYOUTS_C)
        for name in ("SilentSwordsmanLv5", "TheinenTheGreatSphinx"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts)

    def test_theinen_layout_has_the_hand_card_three_tributes_and_a_vanilla_opponent(self):
        layouts = _read(LAYOUTS_C)
        body = layouts[layouts.index("sScreenshotLayout_TheinenTheGreatSphinx APPEND_RODATA"):]
        body = body[:body.index("};")]
        self.assertIn("TD_FACEUP(THEINEN_THE_GREAT_SPHINX)", body)
        self.assertIn("TD_ATK(KURIBOH), TD_ATK(KAIBAMAN), TD_ATK(BABY_DRAGON)", body)
        self.assertIn("TD_ATK(BLUE_EYES_WHITE_DRAGON)", body)
        self.assertNotIn("BERSERK_DRAGON", body)


if __name__ == "__main__":
    unittest.main()
