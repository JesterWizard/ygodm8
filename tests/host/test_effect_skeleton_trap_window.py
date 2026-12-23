"""Skeleton trap windows (S1a plumbing): TRAP_ON_ATTACK rows, target ATTACKER, SK_NEGATE_ATTACK, continuous traps.

No real card is converted here. The tests render in-memory entries through the generator, then check the C
wiring by reading the source: the three attack call sites open the attack window, the registry branch of the
trap check reads it, and the attacker and negate ops exist. The manifest must still hold no trap-window entry.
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
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_TRAP_WINDOW_H = ROOT / "include" / "effect_trap_window.h"
RAM_EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
CODE_HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
AI_ATTACK_C = ROOT / "src_custom" / "ai_attack_hooks.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _trap_entry(**fields):
    """A TRAP_ON_ATTACK entry on a Trap card (NEGATE_ATTACK is TRAP_CARD in the card data)."""
    base = {"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
            "steps": [{"op": "SK_NEGATE_ATTACK"}]}
    base.update(fields)
    return base


def _rows(entry):
    rows, _ = GEN.build_registry_rows({"scripts": [entry], "effects": []})
    return rows


class TestTrapOnAttackRows(unittest.TestCase):
    def test_trigger_is_a_trap_activate_row_with_the_window_flag(self):
        rows = _rows(_trap_entry())
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row.kind, "EFFECT_KIND_TRAP")
        self.assertEqual(row.type_name, "EFFECT_TYPE_ACTIVATE")
        self.assertEqual(row.code, "EFFECT_CODE_ACTIVATE")
        self.assertEqual(row.condition, "EffectCond_SkelTrapAttack")  # INF20: the attack guard (event_filter aware)
        self.assertEqual(row.flags, "EFFECT_FLAG_WINDOW_ATTACK | EFFECT_FLAG_NEGATES_ATTACK")  # S5b: the default entry negates

    def test_window_flag_is_a_new_bit_after_per_copy(self):
        text = _read(EFFECT_H)
        self.assertRegex(text, r"EFFECT_FLAG_WINDOW_ATTACK\s*=\s*1 << 3\b")
        self.assertRegex(text, r"EFFECT_FLAG_PER_COPY\s*=\s*1 << 2\b")

    def test_stays_on_field_is_allowed_and_sets_the_stays_flag_without_a_self_destroy(self):
        rows = _rows(_trap_entry(stays_on_field=True))
        self.assertEqual(rows[0].flags, "EFFECT_FLAG_STAYS_ON_FIELD | EFFECT_FLAG_WINDOW_ATTACK | EFFECT_FLAG_NEGATES_ATTACK")  # S5b
        expanded = GEN.expand_scripts([_trap_entry(stays_on_field=True)])[0]
        self.assertNotIn("SK_DESTROY_SELF", [s["op"] for s in expanded["steps"]])

    def test_without_stays_on_field_the_generator_appends_self_destroy(self):
        expanded = GEN.expand_scripts([_trap_entry(steps=[{"op": "SK_NEGATE_ATTACK"}])])[0]
        ops = [s["op"] for s in expanded["steps"]]
        self.assertEqual(ops, ["SHOW_TEXT", "SK_NEGATE_ATTACK", "SK_DESTROY_SELF", "END"])

    def test_opt_is_optional_and_not_forced(self):
        self.assertNotIn("EFFECT_FLAG_OPT", _rows(_trap_entry())[0].flags)
        self.assertIn("EFFECT_FLAG_OPT", _rows(_trap_entry(opt=True))[0].flags)

    def test_trigger_is_in_the_spec_table_with_a_trap_kind_rule(self):
        spec = GEN.TRIGGER_SPECS["TRAP_ON_ATTACK"]
        self.assertEqual(spec.kind_rule, "TRAP")
        self.assertEqual(GEN.WINDOW_FLAG_TRIGGERS["TRAP_ON_ATTACK"], "EFFECT_FLAG_WINDOW_ATTACK")

    def test_kind_must_be_trap_when_given(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts([_trap_entry(kind="SPELL")])
        self.assertIn("kind must be TRAP", str(ctx.exception))
        no_kind = {k: v for k, v in _trap_entry().items() if k != "kind"}
        self.assertEqual(GEN.expand_scripts([no_kind])[0]["kind"], "TRAP")

    def test_rejects_monster_and_spell_cards(self):
        for card, color in (("BLUE_EYES_WHITE_DRAGON", "NORMAL_CARD"), ("MONSTER_REBORN", "SPELL_CARD")):
            entry = {"cardId": card, "trigger": "TRAP_ON_ATTACK", "steps": [{"op": "SK_NEGATE_ATTACK"}]}
            with self.assertRaises(SystemExit) as ctx:
                GEN.expand_scripts([entry])
            self.assertIn(f"{card} is a {color}", str(ctx.exception))

    def test_is_not_a_player_activated_trigger(self):
        # The Effect menu never starts it, so it does not count toward the two-player-activated limit.
        self.assertNotIn("TRAP_ON_ATTACK", GEN.PLAYER_ACTIVATED_TRIGGERS)

    def test_registry_row_appears_in_the_rendered_table_and_sample(self):
        text = GEN.render_scripts_table([GEN.TRAP_WINDOW_SAMPLE], "test")
        self.assertIn("{ EFFECT_SCRIPT_SK_STAGE, EFFECT_STEP_ATTACKER, 1, 1, -1, 0 },", text)
        self.assertIn("{ EFFECT_SCRIPT_SK_NEGATE_ATTACK, 0, 0, 0, 0, 0 },", text)


class TestTargetAttacker(unittest.TestCase):
    def test_attacker_steps_encode_a0_as_the_attacker_bit(self):
        text = GEN.render_scripts_table(
            [_trap_entry(steps=[{"op": "SK_DESTROY", "target": "ATTACKER"}, {"op": "SK_NEGATE_ATTACK"}])], "t")
        self.assertIn("{ EFFECT_SCRIPT_SK_DESTROY, EFFECT_STEP_ATTACKER, 0, 1, 0, 0 },", text)

    def test_return_and_banish_take_the_attacker_too(self):
        text = GEN.render_scripts_table(
            [_trap_entry(steps=[{"op": "SK_RETURN_TO_HAND", "target": "ATTACKER"},
                                {"op": "SK_BANISH", "target": "ATTACKER"}, {"op": "SK_NEGATE_ATTACK"}])], "t")
        self.assertIn("{ EFFECT_SCRIPT_SK_RETURN_TO_HAND, EFFECT_STEP_ATTACKER, 0, 1, 0, 0 },", text)
        self.assertIn("{ EFFECT_SCRIPT_SK_BANISH, EFFECT_STEP_ATTACKER, 0, 1, 0, 0 },", text)

    def test_stage_attacker_takes_mode_and_amount(self):
        text = GEN.render_scripts_table(
            [_trap_entry(steps=[{"op": "SK_STAGE", "target": "ATTACKER", "mode": "PERM", "amount": 2},
                                {"op": "SK_NEGATE_ATTACK"}])], "t")
        self.assertIn("{ EFFECT_SCRIPT_SK_STAGE, EFFECT_STEP_ATTACKER, 0, 1, 2, 0 },", text)

    def test_the_attacker_bit_is_declared_and_distinct_from_face_down_and_who(self):
        text = _read(EFFECT_SKELETON_H)
        self.assertRegex(text, r"#define EFFECT_STEP_ATTACKER\s+0x20\b")
        self.assertRegex(text, r"#define EFFECT_STEP_FACE_DOWN\s+0x40\b")
        self.assertRegex(text, r"#define EFFECT_STEP_A0_MASK\s+0x3F\b")

    def test_who_pick_zone_and_filter_are_refused_with_the_attacker(self):
        for extra, key in (({"who": "OPP"}, "who"), ({"zone": "MONSTERS"}, "zone"),
                           ({"pick": True}, "pick"), ({"filter": {"card_kind": "MONSTER"}}, "filter")):
            step = {"op": "SK_DESTROY", "target": "ATTACKER", **extra}
            with self.assertRaises(SystemExit) as ctx:
                GEN.render_scripts_table([_trap_entry(steps=[step])], "t")
            self.assertIn(f"unknown keys ['{key}']", str(ctx.exception))

    def test_target_is_refused_on_other_trigger_entries_and_plain_entries(self):
        step = {"op": "SK_DESTROY", "target": "ATTACKER"}
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts([{"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "ACTIVATE",
                                 "steps": [step]}])
        self.assertIn("only valid in a TRAP_ON_ATTACK or TRAP_ON_DIRECT_DAMAGE_TAKEN entry", str(ctx.exception))
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([{"cardId": "NEGATE_ATTACK", "kind": "TRAP", "steps": [step]}], "t")
        self.assertIn("only valid in a TRAP_ON_ATTACK or TRAP_ON_DIRECT_DAMAGE_TAKEN entry", str(ctx.exception))

    def test_target_is_refused_on_ops_that_do_not_take_it(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([_trap_entry(steps=[{"op": "SK_DRAW", "target": "ATTACKER",
                                                          "who": "SELF", "count": 1}])], "t")
        self.assertIn("target is not used by this op", str(ctx.exception))

    def test_unknown_target_value_is_refused(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([_trap_entry(steps=[{"op": "SK_DESTROY", "target": "DEFENDER"}])], "t")
        self.assertIn("is not one of ['ATTACKER', 'EVENT']", str(ctx.exception))

    def test_stage_attacker_needs_perm_or_temp(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([_trap_entry(steps=[{"op": "SK_STAGE", "target": "ATTACKER",
                                                          "mode": "SELF_TEMP", "amount": 1}])], "t")
        self.assertIn("mode must be PERM, TEMP or TURN", str(ctx.exception))

    def test_runtime_resolves_the_attacker_from_the_origin_and_gates_on_it(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("static struct DuelCard *AttackerZone(const struct EffectRunCtx *run)", text)
        self.assertIn("gTrapEffectData.originRow", text)
        self.assertIn("gTrapEffectData.originCardId", text)
        self.assertIn("if (plain.a0 & EFFECT_STEP_ATTACKER)\n    return AttackerStepHasTarget(&plain, run);", text)
        self.assertIn("if (step->a0 & EFFECT_STEP_ATTACKER)\n    return AttackerStep(step, run);", text)
        # The helpers come before their first use (StepHasTarget is the first).
        self.assertLess(text.index("static u8 AttackerStepHasTarget("),
                        text.index("u8 EffectSkeleton_StepHasTarget("))


class TestNegateAttack(unittest.TestCase):
    def test_negate_attack_is_declared_before_negate_and_negate_stays_last(self):
        names = re.findall(r"\bEFFECT_SCRIPT_SK_[A-Z_]+\b", _read(EFFECT_SCRIPTS_H))
        self.assertLess(names.index("EFFECT_SCRIPT_SK_DESTROY_SELF"), names.index("EFFECT_SCRIPT_SK_NEGATE_ATTACK"))
        self.assertLess(names.index("EFFECT_SCRIPT_SK_NEGATE_ATTACK"), names.index("EFFECT_SCRIPT_SK_NEGATE"))
        self.assertLess(names.index("EFFECT_SCRIPT_SK_NEGATE"), names.index("EFFECT_SCRIPT_SK_ATK_SCALE"))  # S5b
        assert_in_order(names, ["EFFECT_SCRIPT_SK_ATK_SCALE", "EFFECT_SCRIPT_SK_COIN", "EFFECT_SCRIPT_SK_RETURN_TO_DECK", "EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT", "EFFECT_SCRIPT_SK_FUSION_SUMMON", "EFFECT_SCRIPT_SK_EQUIP", "EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE"])

    def test_op_map_and_no_argument_spec(self):
        self.assertEqual(GEN.OP_ENUM["SK_NEGATE_ATTACK"], "EFFECT_SCRIPT_SK_NEGATE_ATTACK")
        spec = GEN.SKELETON_SPECS["SK_NEGATE_ATTACK"]
        self.assertEqual(spec["keys"], set())
        self.assertEqual(spec["required"], set())
        self.assertFalse(spec["filter"])

    def test_only_valid_in_a_trap_on_attack_entry(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([{"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "ACTIVATE",
                                       "steps": [{"op": "SK_NEGATE_ATTACK"}]}], "t")
        self.assertIn("SK_NEGATE_ATTACK is only valid in a TRAP_ON_ATTACK entry", str(ctx.exception))
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([{"cardId": "NEGATE_ATTACK", "kind": "TRAP",
                                       "steps": [{"op": "SK_NEGATE_ATTACK"}]}], "t")
        self.assertIn("SK_NEGATE_ATTACK is only valid in a TRAP_ON_ATTACK entry", str(ctx.exception))
        with self.assertRaises(SystemExit):
            GEN.render_scripts_table([{"cardId": "SOLEMN_JUDGMENT", "kind": "TRAP", "trigger": "ON_OPP_ACTIVATE",
                                       "steps": [{"op": "SK_NEGATE_ATTACK"}]}], "t")

    def test_runtime_case_locks_the_attacker_and_succeeds(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_NEGATE_ATTACK:", text)
        case = text[text.index("case EFFECT_SCRIPT_SK_NEGATE_ATTACK:"):]
        self.assertIn("attackerZone->isLocked = TRUE;", case[:700])  # the attacker alone is locked (no attack again this turn)
        self.assertIn("return DUEL_ACTION_OK;", case[:700])
        self.assertNotIn("EffectEvent_RequestActivationNegate", case[:200])

    def test_skeleton_range_still_covers_the_new_op(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("op <= EFFECT_SCRIPT_SK_ATK_SCALE", text)


class TestAttackWindowWiring(unittest.TestCase):
    def test_header_declares_the_kinds_and_the_helper(self):
        text = _read(EFFECT_TRAP_WINDOW_H)
        for name in ("TRAP_WINDOW_NONE", "TRAP_WINDOW_ATTACK", "TRAP_WINDOW_SPELL"):
            self.assertIn(name, text)
        self.assertIn("extern u8 gTrapWindowKind;", text)
        self.assertIn("bool32 TrapWindow_IsTriggered(u8 window);", text)

    def test_ram_symbol_is_in_the_ewram_map(self):
        self.assertRegex(_read(RAM_EWRAM_S), r"_kernel_malloc_ewram gTrapWindowKind, 1\b")

    def test_helper_sets_and_resets_the_window_around_is_trap_triggered(self):
        text = _read(TRAP_HOOKS_C)
        start = text.index("bool32 TrapWindow_IsTriggered(u8 window)")
        body = text[start:text.index("\n}\n", start)]
        self.assertIn("gTrapWindowKind = window;", body)
        self.assertIn("IsTrapTriggered();", body)
        self.assertIn("gTrapWindowKind = TRAP_WINDOW_NONE;", body)

    def test_the_two_player_attack_sites_open_the_attack_window(self):
        text = _read(CODE_HOOKS_C)
        self.assertEqual(text.count("TrapWindow_IsTriggered(TRAP_WINDOW_ATTACK) != 1"), 2)
        self.assertNotIn("|| IsTrapTriggered() != 1) {", text)

    def test_the_ai_attack_site_opens_the_attack_window(self):
        text = _read(AI_ATTACK_C)
        self.assertEqual(text.count("TrapWindow_IsTriggered(TRAP_WINDOW_ATTACK) != TRUE"), 1)
        self.assertNotIn("if (IsTrapTriggered() != TRUE)", text)

    def test_the_spell_window_entry_point_opens_the_spell_window(self):
        text = _read(DUEL_HELPERS_C)
        self.assertIn("TrapWindow_IsTriggered(TRAP_WINDOW_SPELL) != TRUE || gHideEffectText", text)

    def test_registry_branch_is_the_trap_none_case_only(self):
        text = _read(TRAP_HOOKS_C)
        self.assertIn("case TRAP_NONE:\n      ret = TrapOnAttackRegistryOpen(id);", text)
        self.assertIn("case TRAP_WIDESPREAD_RUIN:", text)
        helper = text[text.index("static u8 TrapOnAttackRegistryOpen(u16 id)"):]
        helper = helper[:helper.index("\n}\n")]
        self.assertIn("gTrapWindowKind != TRAP_WINDOW_ATTACK", helper)
        self.assertIn("Effect_TrapAttackWindowShouldActivate(id)", helper)
        self.assertIn("Effect_CardStaysOnField(id)", helper)

    def test_registry_query_reads_only_window_rows_and_their_gate(self):
        text = _read(EFFECT_C)
        start = text.index("u8 Effect_TrapAttackWindowShouldActivate(u16 cardId)")
        body = text[start:text.index("\n}\n", start)]
        self.assertIn("EFFECT_KIND_TRAP", body)
        self.assertIn("EFFECT_FLAG_WINDOW_ATTACK", body)
        self.assertIn("EffectPassesCondition(e, &ctx)", body)
        self.assertNotIn("EffectRunPipeline", body)

    def test_continuous_trap_is_flipped_on_activation(self):
        text = _read(EFFECT_C)
        self.assertIn("ctx->kind == EFFECT_KIND_TRAP", text)
        self.assertIn("Duel_ActivateContinuousZone(zone);", text)
        self.assertIn("EFFECT_FLAG_STAYS_ON_FIELD", text)


class TestManifestUnchanged(unittest.TestCase):
    """S1a added no real card. S1b converts ATTACK_GUIDANCE_ARMOR, the only TRAP_ON_ATTACK entry; SK_NEGATE_ATTACK stays unused."""

    def test_no_real_card_uses_the_new_forms(self):
        text = _read(MANIFEST)
        data = json.loads(text)
        negate = [s["cardId"] for s in data.get("scripts", []) if any(st.get("op") == "SK_NEGATE_ATTACK" for st in s.get("steps", []))]
        self.assertEqual(negate, ["ATTACK_GUIDANCE_ARMOR", "LIGHTSWORN_BARRIER", "MAGIC_CYLINDER", "DRAINING_SHIELD", "MIRROR_FORCE", "NEGATE_ATTACK", "MAGICAL_HATS"])  # INF20: Lightsworn Barrier negates the attacked-Lightsworn attack  # PG18: Negate Attack  # FK1: Mirror Force negates too (its destroy runs first); S5b: only the row that ends the attack negates it; Magic Cylinder (LP formula batch) negates too; C6 Draining Shield
        attack = [s["cardId"] for s in data.get("scripts", []) if s.get("trigger") == "TRAP_ON_ATTACK"]
        self.assertEqual(attack, ["ATTACK_GUIDANCE_ARMOR", "MAGICIANS_CIRCLE", "LIGHTSWORN_BARRIER", "MIRROR_WALL", "STAUNCH_DEFENDER", "FAIRY_BOX", "MAGIC_CYLINDER", "DRAINING_SHIELD", "MIRROR_FORCE", "NEGATE_ATTACK", "LAST_TURN", "BLAST_HELD_BY_A_TRIBUTE", "A_HERO_EMERGES", "MAGICAL_HATS"])  # PG36: Blast Held by a Tribute (window row). PG18: Negate Attack  # FK1 Mirror Force; S5a, S5b; S6b Staunch, Fairy Box; Magic Cylinder (LP formula batch); C6 Draining Shield


if __name__ == "__main__":
    unittest.main()
