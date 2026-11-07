"""Spell Counters (SK_ADD_COUNTER / SK_REMOVE_COUNTER) and Breaker the Magical Warrior on skeleton entries.

SK_ADD_COUNTER {"count", "max"?, "stages"?} adds Spell Counters to the owning card (run->source), capped at max
(0 = no cap), and gives one perm stage per counter actually added. SK_REMOVE_COUNTER {"count", "stages"?} removes
counters and gives back the stages of each one removed. The gate needs at least count counters, so the Effect
menu refuses Breaker with none. Storage is gEffectZoneCounters (asm/ram_map_ewram.s), the logic is
src_custom/effect_system/effect_counters.c, and the zones are reset at placement and at duel start.

Breaker: an ON_SUMMON entry places one counter (max 1, one stage each) and an IGNITION entry removes one counter
(one stage) then destroys one Spell/Trap on either side (pick).
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
COUNTERS_C = ROOT / "src_custom" / "effect_system" / "effect_counters.c"
EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
HOOKS_8043EF4_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
HOOKS_803F02C_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
MONSTER_EFFECT_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
CHAOS_COMMAND_C = ROOT / "src_custom" / "card_passives" / "chaos_command_magician.c"
MONSTER_EFFECTS_H = ROOT / "include" / "constants" / "monster_effects.h"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
CARD = "BREAKER_THE_MAGICAL_WARRIOR"
COUNTER_OPS = ("SK_ADD_COUNTER", "SK_REMOVE_COUNTER")
DELETED_FILES = (
    ROOT / "src_custom" / "permanent_effects" / "breaker_the_magical_warrior.c",
    ROOT / "src_custom" / "activated_effects" / "breaker_the_magical_warrior.c",
    ROOT / "include" / "breaker_the_magical_warrior.h",
)
REMOVED_NAMES = (
    "breaker_the_magical_warrior.h",
    "DUEL_CURSOR_BREAKER_THE_MAGICAL_WARRIOR_TARGET",
    "TryBreakerTheMagicalWarriorOnMonsterPlacement",
    "BreakerTheMagicalWarrior_ZoneHasSpellCounter",
    "BreakerTheMagicalWarrior_ClearZoneSpellCounter",
    "BreakerTheMagicalWarrior_SelfCheck",
    "CanActivateBreakerTheMagicalWarrior",
    "ActivateBreakerTheMagicalWarriorEffect",
    "TrySelectBreakerTheMagicalWarriorTarget",
    "CancelBreakerTheMagicalWarriorTargeting",
    "BREAKER_THE_MAGICAL_WARRIOR_TARGET",
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()
IDS = GEN.load_card_ids()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entries() -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == CARD]


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    return text[start:text.index("\n}\n", start)]


def _render(steps: list[dict]) -> str:
    entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": steps}
    return GEN.render_scripts_table([entry], "in-memory counter test")


class TestEnumAndSpecs(unittest.TestCase):
    def test_ops_are_declared_before_destroy_self_and_atk_scale_stays_last(self):
        names = re.findall(r"\bEFFECT_SCRIPT_SK_[A-Z_]+\b", _read(EFFECT_SCRIPTS_H))
        for op in ("EFFECT_SCRIPT_SK_ADD_COUNTER", "EFFECT_SCRIPT_SK_REMOVE_COUNTER"):
            self.assertIn(op, names)
            self.assertLess(names.index("EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE"), names.index(op))
            self.assertLess(names.index(op), names.index("EFFECT_SCRIPT_SK_DESTROY_SELF"))
        assert_in_order(names, ["EFFECT_SCRIPT_SK_ATK_SCALE", "EFFECT_SCRIPT_SK_COIN", "EFFECT_SCRIPT_SK_RETURN_TO_DECK", "EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT", "EFFECT_SCRIPT_SK_FUSION_SUMMON", "EFFECT_SCRIPT_SK_EQUIP", "EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE"])

    def test_op_map_and_specs(self):
        self.assertEqual(GEN.OP_ENUM["SK_ADD_COUNTER"], "EFFECT_SCRIPT_SK_ADD_COUNTER")
        self.assertEqual(GEN.OP_ENUM["SK_REMOVE_COUNTER"], "EFFECT_SCRIPT_SK_REMOVE_COUNTER")
        add = GEN.SKELETON_SPECS["SK_ADD_COUNTER"]
        self.assertEqual(add["keys"], {"count", "max", "stages"})
        self.assertEqual(add["required"], {"count"})
        self.assertFalse(add["filter"])
        remove = GEN.SKELETON_SPECS["SK_REMOVE_COUNTER"]
        self.assertEqual(remove["keys"], {"count", "stages"})
        self.assertEqual(remove["required"], {"count"})
        self.assertFalse(remove["filter"])
        self.assertEqual(GEN.COUNTER_OPS, frozenset(COUNTER_OPS))

    def test_header_and_ops_dispatch_the_new_ops(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("op <= EFFECT_SCRIPT_SK_ATK_SCALE", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_ADD_COUNTER:", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_REMOVE_COUNTER:", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_REMOVE_COUNTER:\n    /* Needs count counters", ops)


class TestRendering(unittest.TestCase):
    def test_add_counter_row_has_count_max_and_stages(self):
        text = _render([{"op": "SK_ADD_COUNTER", "count": 1, "max": 1, "stages": 1}])
        self.assertIn("{ EFFECT_SCRIPT_SK_ADD_COUNTER, 0, 1, 1, 1, 0 },", text)

    def test_add_counter_defaults_to_no_max_and_no_stages(self):
        text = _render([{"op": "SK_ADD_COUNTER", "count": 2}])
        self.assertIn("{ EFFECT_SCRIPT_SK_ADD_COUNTER, 0, 0, 2, 0, 0 },", text)

    def test_remove_counter_row_has_count_and_stages(self):
        text = _render([{"op": "SK_REMOVE_COUNTER", "count": 1, "stages": 1}])
        self.assertIn("{ EFFECT_SCRIPT_SK_REMOVE_COUNTER, 0, 0, 1, 1, 0 },", text)

    def test_stages_may_be_zero_and_negative_is_refused(self):
        text = _render([{"op": "SK_REMOVE_COUNTER", "count": 1, "stages": 0}])
        self.assertIn("{ EFFECT_SCRIPT_SK_REMOVE_COUNTER, 0, 0, 1, 0, 0 },", text)
        with self.assertRaises(SystemExit):
            _render([{"op": "SK_REMOVE_COUNTER", "count": 1, "stages": -1}])

    def test_sample_renders_both_ops(self):
        text = GEN.render_scripts_table([GEN.SKELETON_SAMPLE_SCRIPT], "sample")
        self.assertIn("EFFECT_SCRIPT_SK_ADD_COUNTER", text)
        self.assertIn("EFFECT_SCRIPT_SK_REMOVE_COUNTER", text)

    def test_rejection_cases_all_raise_and_check_passes(self):
        GEN.check_counter_rejections()  # raises SystemExit on drift
        self.assertGreaterEqual(len(GEN.COUNTER_REJECTS), 10)

    def test_every_rejection_message_is_specific(self):
        for step, fragment in GEN.COUNTER_REJECTS:
            with self.assertRaises(SystemExit) as ctx:
                _render([step])
            self.assertIn(fragment, str(ctx.exception), step)

    def test_all_is_refused_for_both_ops(self):
        for op in COUNTER_OPS:
            with self.assertRaises(SystemExit):
                _render([{"op": op, "count": "ALL"}])


class TestBreakerManifest(unittest.TestCase):
    def test_breaker_has_exactly_two_entries_on_summon_and_ignition(self):
        entries = _manifest_entries()
        self.assertEqual(sorted(e["trigger"] for e in entries), ["IGNITION", "ON_SUMMON"])

    def test_on_summon_places_one_counter_max_one_and_one_stage(self):
        entry = next(e for e in _manifest_entries() if e["trigger"] == "ON_SUMMON")
        self.assertEqual(entry["steps"], [{"op": "SK_ADD_COUNTER", "count": 1, "max": 1, "stages": 1}])
        # The summon places a counter silently, as the old placement hook did: no popup.
        self.assertIs(entry.get("show_text"), False)

    def test_ignition_destroys_one_spell_or_trap_then_removes_a_counter(self):
        # The pick comes first, so a cancelled pick costs no counter (the activation stops, see TestCancelledPick).
        entry = next(e for e in _manifest_entries() if e["trigger"] == "IGNITION")
        self.assertEqual(entry["steps"], [
            {"op": "SK_DESTROY", "who": "BOTH", "zone": "SPELL_TRAP", "count": 1, "pick": True},
            {"op": "SK_REMOVE_COUNTER", "count": 1, "stages": 1},
        ])

    def test_ignition_has_no_once_per_turn_flag(self):
        # The real card has no once-per-turn limit; the counter is the limit. The row has no EFFECT_FLAG_OPT.
        entry = next(e for e in _manifest_entries() if e["trigger"] == "IGNITION")
        self.assertIs(entry.get("opt"), False)
        rows, _ = GEN.build_registry_rows({"scripts": [entry], "effects": []})
        self.assertEqual([r.flags for r in rows], ["EFFECT_FLAG_NONE"])

    def test_breaker_rows_in_generated_table(self):
        text = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_ADD_COUNTER, 0, 1, 1, 1, 0 },", text)
        self.assertIn("{ EFFECT_SCRIPT_SK_REMOVE_COUNTER, 0, 0, 1, 1, 0 },", text)
        destroy = "{ EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_BOTH, (EFFECT_ZONE_SPELL_TRAP | EFFECT_STEP_PICK), 1, 0, 0 },"
        self.assertIn(destroy, text)
        self.assertLess(text.index(destroy), text.index("{ EFFECT_SCRIPT_SK_REMOVE_COUNTER, 0, 0, 1, 1, 0 },"))

    def test_card_data_uses_no_legacy_monster_effect_and_no_effect_usage(self):
        card = next(c for c in json.loads(_read(CARD_MANIFEST))["cards"] if c.get("card_const") == CARD)
        self.assertEqual(card["monsterEffect"], 0)
        self.assertNotIn("effect_usage", card)
        self.assertEqual(card["effect_texts"]["popup_1"],
                         "Remove 1 Spell Counter from this card and destroy 1 Spell/Trap Card on the field.")


class TestLegacyRemoved(unittest.TestCase):
    def test_bespoke_files_are_gone(self):
        for path in DELETED_FILES:
            self.assertFalse(path.exists(), path)

    def test_no_hand_written_file_names_the_removed_functions_or_header(self):
        offenders = []
        for base in (ROOT / "src_custom", ROOT / "include"):
            for path in base.rglob("*"):
                if path.suffix not in (".c", ".h", ".inc"):
                    continue
                parts = path.relative_to(ROOT).parts
                if "generated" in parts or "debug" in parts:
                    continue
                text = _read(path)
                for name in REMOVED_NAMES:
                    if name in text:
                        offenders.append(f"{path.relative_to(ROOT)}: {name}")
        self.assertEqual(offenders, [])

    def test_tally_has_no_breaker_rows(self):
        self.assertNotIn("Breaker the Magical Warrior", _read(TALLY_MD))

    def test_monster_effect_enum_value_is_kept_and_its_prototypes_are_gone(self):
        # Removing the enum value would renumber every later MONSTER_EFFECT_*; it stays, unused.
        self.assertIn("MONSTER_EFFECT_BREAKER_THE_MAGICAL_WARRIOR", _read(MONSTER_EFFECTS_H))
        self.assertNotIn("CanActivateBreakerTheMagicalWarrior", _read(MONSTER_EFFECTS_H))
        self.assertNotIn("MONSTER_EFFECT_BREAKER_THE_MAGICAL_WARRIOR", _read(MONSTER_EFFECT_HOOKS_C))

    def test_hook_call_sites_are_removed(self):
        self.assertNotIn("BREAKER", _read(MONSTER_EFFECT_HOOKS_C))
        self.assertNotIn("BREAKER", _read(CHAOS_COMMAND_C))
        self.assertNotIn("BREAKER", _read(HOOKS_8043EF4_C))
        self.assertNotIn("BREAKER", _read(DUEL_HELPERS_C))


class TestCounterStorageAndApi(unittest.TestCase):
    def test_ewram_allocation_is_u8_two_by_five(self):
        text = _read(EWRAM_S)
        self.assertRegex(text, r"_kernel_malloc_ewram_array gEffectZoneCounters, 0xA\b")
        self.assertNotIn("gEffectZoneCounters, 0x14", text)

    def test_header_declares_the_api(self):
        text = _read(SKELETON_H)
        self.assertIn("extern u8 gEffectZoneCounters[2][MAX_ZONES_IN_ROW];", text)
        self.assertIn("u8 EffectCounters_Get(const struct DuelCard *zone);", text)
        self.assertIn("void EffectCounters_Add(struct DuelCard *zone, u8 n, u8 max);", text)
        self.assertIn("u8 EffectCounters_Remove(struct DuelCard *zone, u8 n);", text)
        self.assertIn("void EffectCounters_ResetZone(const struct DuelCard *zone);", text)
        self.assertIn("void EffectCounters_ResetAll(void);", text)

    def test_counters_file_defines_the_api_on_fixed_monster_rows_only(self):
        self.assertTrue(COUNTERS_C.exists())
        text = _read(COUNTERS_C)
        for fn in ("EffectCounters_Get", "EffectCounters_Add", "EffectCounters_Remove",
                   "EffectCounters_ResetZone", "EffectCounters_ResetAll"):
            self.assertIn(fn + "(", text)
        self.assertIn("gFixedZones[PLAYER_MONSTER_ROW]", text)
        self.assertIn("gFixedZones[OPPONENT_MONSTER_ROW]", text)
        # Empty zones and non-monster zones hold no counters.
        self.assertIn("if (zone == NULL || zone->id == CARD_NONE)", text)

    def test_add_is_capped_and_remove_is_all_or_nothing(self):
        text = _read(COUNTERS_C)
        body = _function_body(text, "void EffectCounters_Add(")
        self.assertIn("if (max != 0 && total > max)", body)
        body = _function_body(text, "u8 EffectCounters_Remove(")
        self.assertIn("if (gEffectZoneCounters[slot][col] < n)", body)
        self.assertIn("return FALSE;", body)


def _function_text(path: Path, signature: str) -> str:
    return _function_body(_read(path), signature)


class TestFaceUpForEffects(unittest.TestCase):
    """Attack-position summons keep isFaceUp 0 until the End Phase flip, so effect checks use the helper."""

    def test_helper_is_declared_and_defined_in_effect_system(self):
        self.assertIn("u8 EffectZone_IsFaceUpForEffects(const struct DuelCard *zone);", _read(SKELETON_H))
        path = ROOT / "src_custom" / "effect_system" / "effect_zone_state.c"
        body = _function_text(path, "u8 EffectZone_IsFaceUpForEffects(")
        self.assertIn("zone->isFaceUp", body)
        self.assertIn("!zone->isDefending", body)
        self.assertIn("Duel_FindFixedMonsterZone(", body)
        self.assertIn("zone->id == CARD_NONE", body)

    def test_effect_rule_check_uses_the_helper(self):
        body = _function_text(ROOT / "src_custom" / "effect_system" / "effect.c", "u8 Effect_ZoneHasRule(")
        self.assertIn("EffectZone_IsFaceUpForEffects(zone)", body)
        self.assertNotIn("isFaceUp", body)

    def test_skeleton_face_up_flag_and_filter_use_the_helper(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("(flags & SK_FLAG_FACE_UP) && !EffectZone_IsFaceUpForEffects(zone)", ops)
        self.assertIn("(filter->flags & EFFECT_FILTER_FACE_UP_ONLY) && !EffectZone_IsFaceUpForEffects(zone)", ops)
        self.assertNotIn("!zone->isFaceUp", ops)

    def test_triggers_use_the_helper(self):
        path = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
        self.assertIn("EffectZone_IsFaceUpForEffects(zone)", _function_text(path, "static struct DuelCard *FaceUpZoneOnRow("))
        self.assertIn("EffectZone_IsFaceUpForEffects(ctx->event->zone)",
                      _function_text(path, "u8 EffectCond_SkelSelfSummoned("))
        self.assertIn("EffectZone_IsFaceUpForEffects(zone)", _function_text(path, "u8 EffectCond_SkelPermanent("))
        self.assertNotIn("isFaceUp", _read(path))

    def test_legacy_conditions_are_not_changed(self):
        self.assertNotIn("EffectZone_IsFaceUpForEffects", _read(ROOT / "src_custom" / "effect_system" / "effect_conditions.c"))

    def test_on_summon_guard_accepts_attack_position_normal_summons(self):
        # Yellow Gadget, Gravekeeper's Chief and Doom Virus Dragon are ON_SUMMON entries; the same guard covers Breaker.
        for card in ("YELLOW_GADGET", "GRAVEKEEPERS_CHIEF", "DOOM_VIRUS_DRAGON", CARD):
            self.assertTrue(any(e["cardId"] == card and e["trigger"] == "ON_SUMMON"
                                for e in json.loads(_read(MANIFEST))["scripts"]), card)


class TestAutoPickWithoutCursor(unittest.TestCase):
    """A pick step takes exactly one target when no cursor is shown (AI, AI simulation)."""

    def test_should_ask_player_does_not_depend_on_the_turn(self):
        body = _function_body(_read(SKELETON_OPS_C), "static u8 ShouldAskPlayer(")
        self.assertIn("if (!(step->a1 & EFFECT_STEP_PICK))", body)
        self.assertIn("if (FixedOf(duelist) != DUEL_PLAYER)", body)
        self.assertIn("return !gHideEffectText;", body)
        self.assertNotIn("WhoseTurn()", body)

    def test_pick_steps_route_through_one_target_helpers(self):
        text = _read(SKELETON_OPS_C)
        run = _function_body(text, "static enum DuelActionResult RunStepBody(const struct EffectScriptStep *step, const struct EffectRunCtx *run)\n{")
        self.assertIn("wantsPick = (step->a1 & EFFECT_STEP_PICK) != 0;", run)
        self.assertIn("return PickOneField(SK_ACT_DESTROY, step->a1, askPlayer, step, run);", run)
        self.assertIn("return PickOneField(SK_ACT_RETURN_TO_HAND, step->a1, askPlayer, step, run);", run)  # S7b: the zone is a1
        self.assertIn("return PickOneField(SK_ACT_BANISH, step->a1, askPlayer, step, run);", run)
        self.assertIn("return StageOp(&plain, run, askPlayer, wantsPick);", run)

    def test_non_pick_steps_keep_one_per_side(self):
        run = _function_body(_read(SKELETON_OPS_C), "static enum DuelActionResult RunStepBody(const struct EffectScriptStep *step, const struct EffectRunCtx *run)\n{")
        self.assertIn("return ForEachWho(step, run, DestroyFor);", run)
        self.assertIn("return ForEachWho(step, run, ReturnFor);", run)
        self.assertIn("return ForEachWho(step, run, BanishFor);", run)

    def test_one_target_helper_picks_the_cursor_or_the_automatic_choice(self):
        text = _read(SKELETON_OPS_C)
        body = _function_body(text, "static enum DuelActionResult PickOneField(")
        self.assertIn("if (askPlayer)", body)
        self.assertIn("return PickFieldAndActOne(act, zoneKind, step, run);", body)
        self.assertIn("return AutoPickFieldAndAct(act, zoneKind, step, run);", body)

    def test_automatic_choice_tries_the_opponent_side_first(self):
        body = _function_body(_read(SKELETON_OPS_C), "static struct DuelCard *AutoPickZone(")
        self.assertIn("duelist = pass == 0 ? OtherDuelist(run->controller) : run->controller;", body)
        self.assertIn("if (!WhoIncludesDuelist(who, duelist, run->controller))", body)
        self.assertIn("m = BuildPicks(duelist, zoneKind, picks);", body)
        self.assertIn("return picks[j].zone;", body)

    def test_who_limits_the_sides_for_the_automatic_choice(self):
        body = _function_body(_read(SKELETON_OPS_C), "static u8 WhoIncludesDuelist(")
        self.assertIn("if (who == EFFECT_WHO_SELF)", body)
        self.assertIn("if (who == EFFECT_WHO_OPP)", body)

    def test_stage_pick_without_cursor_stages_one_monster(self):
        stage = _function_body(_read(SKELETON_OPS_C), "static enum DuelActionResult AutoPickStage(")
        self.assertIn("AutoPickZone(step->a0, EFFECT_ZONE_MONSTERS, step->filter, SK_FLAG_FACE_UP, step->s0 > 0, run);", stage)
        self.assertIn("ApplyStages(zone, step->a1, step->s0);", stage)

    def test_stage_boost_without_cursor_prefers_the_own_side(self):
        text = _read(SKELETON_OPS_C)
        stage = _function_body(text, "static enum DuelActionResult AutoPickStage(")
        self.assertIn("step->s0 > 0", stage)
        fld = _function_body(text, "static enum DuelActionResult AutoPickFieldAndAct(")
        self.assertIn("AutoPickZone(step->a0, zoneKind, step->filter, SK_FLAG_SKIP_GODS, FALSE, run);", fld)
        body = _function_body(text, "static struct DuelCard *AutoPickZone(")
        self.assertIn("if (ownSideFirst)", body)
        self.assertIn("duelist = pass == 0 ? run->controller : OtherDuelist(run->controller);", body)


class TestCancelledPick(unittest.TestCase):
    """A cancelled cursor pick on an IGNITION stops the script: nothing activated, nothing marked."""

    def test_result_values_exist(self):
        self.assertIn("  DUEL_ACTION_CANCELLED,", _read(ROOT / "include" / "duel_helpers.h"))
        self.assertIn("#define EFFECT_DISPATCH_CANCELLED 2", _read(ROOT / "include" / "effect_system.h"))

    def test_cursor_cancel_reports_cancelled_for_field_and_stage_picks(self):
        text = _read(SKELETON_OPS_C)
        # S4b: ChangePositionOp (SK_CHANGE_POSITION pick) is the fourth cancellable pick.
        self.assertEqual(text.count(": DUEL_ACTION_CANCELLED;"), 14)  # INF17: SelectLastOp (SK_SELECT pick) adds one cancelled pick. # INF9: ReturnHandToDeckPickSelf (Moray of Greed) adds one cancelled pick. B1: StatDeltaPickOne (SK_STAT_DELTA pick) is the twelfth. PG32: LockZonesOp (SK_LOCK_ZONES) adds the two cancelled picks. S7b: AtkScalePickOne is the fifth; TAKE_CONTROL and SWAP_CONTROL picks add three; PG11 StatCopyCancelled is the ninth

    def test_runner_stops_only_activated_scripts_and_skips_after_steps(self):
        body = _function_text(ROOT / "src_custom" / "effect_system" / "effect_scripts.c",
                              "u8 EffectScript_RunAsCancellable(")
        self.assertIn("if (script->kind == EFFECT_KIND_ACTIVATED) {", body)
        self.assertIn("cancelled = TRUE;", body)
        self.assertIn("result = DUEL_ACTION_NO_TARGET;", body)
        self.assertIn("if (cancelled) {", body)
        self.assertLess(body.index("if (cancelled) {"), body.index("script->afterSteps();"))

    def test_op_reports_cancel_and_dispatch_passes_it_on(self):
        effect_c = _read(ROOT / "src_custom" / "effect_system" / "effect.c")
        op = _function_text(ROOT / "src_custom" / "effect_system" / "effect.c", "enum DuelActionResult EffectOp_RunScript(")
        self.assertIn("if (cancelled)\n    return DUEL_ACTION_CANCELLED;", op)
        self.assertIn("cancelled = TRUE;", effect_c)
        self.assertIn("return cancelled ? EFFECT_DISPATCH_CANCELLED : EFFECT_DISPATCH_HANDLED;", effect_c)

    def test_opt_is_not_marked_for_a_cancel(self):
        effect_c = _read(ROOT / "src_custom" / "effect_system" / "effect.c")
        self.assertIn("if ((e->flags & EFFECT_FLAG_OPT) && result == DUEL_ACTION_OK)", effect_c)

    def test_ignition_caller_marks_nothing_on_cancel(self):
        body = _function_text(ROOT / "src_custom" / "monster_effect_hooks.c", "static void ActivateMonsterEffectBody(")
        cancel_at = body.index("EFFECT_DISPATCH_CANCELLED")
        self.assertLess(cancel_at, body.index("MarkMonsterEffectUsed(zone);"))
        self.assertIn("return;", body[cancel_at:body.index("if (dispatch == EFFECT_DISPATCH_HANDLED)")])

    def test_activated_only_scripts_stop_on_cancel(self):
        # Spells and traps keep today's path: a cancel is treated as no target, and the script runs on.
        body = _function_text(ROOT / "src_custom" / "effect_system" / "effect_scripts.c",
                              "u8 EffectScript_RunAsCancellable(")
        self.assertNotIn("EFFECT_KIND_SPELL", body)
        self.assertNotIn("EFFECT_KIND_TRAP", body)


class TestOptOverride(unittest.TestCase):
    def _entry(self, **fields):
        base = {"cardId": "GRAVEKEEPERS_GUARD", "trigger": "IGNITION",
                "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
        base.update(fields)
        return base

    def test_ignition_default_is_once_per_turn(self):
        self.assertTrue(GEN.expand_scripts([self._entry()])[0]["_opt"])

    def test_ignition_opt_false_has_no_opt_flag(self):
        expanded = GEN.expand_scripts([self._entry(opt=False)])[0]
        self.assertIs(expanded["_opt"], False)
        rows, _ = GEN.build_registry_rows({"scripts": [self._entry(opt=False)], "effects": []})
        self.assertEqual([r.flags for r in rows], ["EFFECT_FLAG_NONE"])

    def test_ignition_opt_true_is_accepted(self):
        self.assertIs(GEN.expand_scripts([self._entry(opt=True)])[0]["_opt"], True)

    def test_opt_must_still_be_a_boolean(self):
        with self.assertRaises(SystemExit):
            GEN.expand_scripts([self._entry(opt="no")])

    def test_other_triggers_keep_forced_opt(self):
        entry = {"cardId": "SOLEMN_JUDGMENT", "kind": "TRAP", "trigger": "ON_OPP_ACTIVATE", "opt": False,
                 "steps": [{"op": "SK_NEGATE"}]}
        self.assertIs(GEN.expand_scripts([entry])[0]["_opt"], True)


class TestCounterOps(unittest.TestCase):
    def test_add_op_stages_only_counters_actually_added(self):
        body = _function_body(_read(SKELETON_OPS_C), "static enum DuelActionResult AddCountersSelf(")
        self.assertIn("added = (u8)(EffectCounters_Get(zone) - before);", body)
        self.assertIn("ApplyStages(zone, EFFECT_STAGE_PERM, (s32)added * (s32)step->s0);", body)
        self.assertIn("Duel_RefreshMonsterStatOverlays();", body)

    def test_remove_op_gives_back_stages_per_counter_and_refreshes(self):
        body = _function_body(_read(SKELETON_OPS_C), "static enum DuelActionResult RemoveCountersSelf(")
        self.assertIn("EffectCounters_Remove(zone, step->a2)", body)
        self.assertIn("ApplyStages(zone, EFFECT_STAGE_PERM, -((s32)step->a2 * (s32)step->s0));", body)
        self.assertIn("Duel_RefreshMonsterStatOverlays();", body)

    def test_gate_needs_count_counters_on_the_owning_card(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("return run->source != NULL && EffectCounters_Get(run->source) >= plain.a2;", text)

    def test_ops_act_on_the_owning_card_only(self):
        text = _read(SKELETON_OPS_C)
        for name in ("AddCountersSelf", "RemoveCountersSelf"):
            body = _function_body(text, f"static enum DuelActionResult {name}(")
            self.assertIn("run->source", body)
            self.assertNotIn("who", body)


class TestResets(unittest.TestCase):
    def test_init_monster_zone_resets_counters_with_the_stages(self):
        body = _function_body(_read(DUEL_HELPERS_C), "static void InitMonsterZone(")
        self.assertIn("ResetPermStage(zone);", body)
        self.assertIn("EffectCounters_ResetZone(zone);", body)

    def test_hand_placement_resets_counters_before_the_summon_hooks_and_event(self):
        text = _read(HOOKS_8043EF4_C)
        body = _function_body(text, "static void PlaceCursorCardOnField(u8 courtOfJusticeHand)\n{")  # SMT1: the body moved here
        copy_at = body.index("CopySelectedCardToZone(")
        reset_at = body.index("EffectCounters_ResetZone(")
        emit_at = body.index("EffectEvent_EmitSummon(")  # SMT1: the summon emit carries summon_mode
        self.assertLess(copy_at, reset_at)
        self.assertLess(reset_at, emit_at)

    def test_duel_start_resets_all_counters(self):
        body = _function_body(_read(HOOKS_803F02C_C), "void InitBoard__Replacement(void)")
        self.assertIn("EffectCounters_ResetAll();", body)


if __name__ == "__main__":
    unittest.main()
