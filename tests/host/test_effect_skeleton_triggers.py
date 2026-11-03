"""Skeleton trigger templates: generator rows per trigger, validation, and the menu / permanent hooks.

A card declared as one "trigger" script entry in tools/effect_scripts_manifest.json needs no
per-card C code. These tests prove the generator output and the integration points; no real card
is converted here.
"""

from __future__ import annotations

import copy
import importlib.util
import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
PERMANENT_HOOKS_C = ROOT / "src_custom" / "permanent_effect_hooks.c"
AI_TRIBUTE_C = ROOT / "src_custom" / "ai_tribute_hooks.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_H = ROOT / "include" / "effect.h"

FORBIDDEN_IN_TRIGGERS = (
    "PLAYER_MONSTER_ROW",
    "OPPONENT_MONSTER_ROW",
    "PLAYER_BACKROW",
    "OPPONENT_BACKROW",
    "gFixedZones",
    "APPEND_DATA",
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _entry(**fields):
    """A minimal manifest script entry; fields override the defaults."""
    base = {"cardId": "MONSTER_REBORN", "kind": "SPELL", "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
    base.update(fields)
    return base


def _rows_for(entry):
    rows, _ = GEN.build_registry_rows({"scripts": [entry], "effects": []})
    return rows


def _ops(entry_steps):
    return [step["op"] for step in entry_steps]


class TestSkeletonSampleCheck(unittest.TestCase):
    def test_check_skeleton_sample_covers_every_trigger(self):
        result = subprocess.run(
            [sys.executable, str(GENERATOR), "--check-skeleton-sample"],
            cwd=str(ROOT),
            capture_output=True,
            text=True,
        )
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("skeleton sample ok", result.stdout)
        self.assertIn("trigger samples ok (47 triggers", result.stdout)  # PG44 adds ON_ANY_SENT_TO_GY (the Pandemonium sample); PG42 adds TRAP_ON_MY_DISCARD (the Forced Requisition sample)  # S4b adds a PERMANENT sample; S7b adds ON_FLIP; LPG1 adds ON_LP_GAIN and ON_EFFECT_DAMAGE; STG1 adds ON_SENT_TO_GY; PG6 adds the two draw triggers

    def test_every_trigger_has_a_sample(self):
        triggers = {s["trigger"] for s in GEN.SKELETON_TRIGGER_SAMPLES}
        self.assertEqual(triggers, set(GEN.TRIGGER_SPECS))


class TestTriggerRows(unittest.TestCase):
    def test_on_destroyed_renders_two_rows_on_one_script(self):
        rows = _rows_for(_entry(trigger="ON_DESTROYED", kind="PERMANENT"))
        self.assertEqual(len(rows), 2)
        codes = sorted(r.code for r in rows)
        self.assertEqual(codes, ["EFFECT_EVENT_ON_BATTLE_DESTROY", "EFFECT_EVENT_ON_DESTROY"])
        self.assertEqual(len({r.script_index for r in rows}), 1)
        self.assertTrue(all(r.is_event and r.type_name == "EFFECT_TYPE_TRIGGER" for r in rows))
        self.assertTrue(all(r.condition == "EffectCond_SkelSelfEvent" for r in rows))
        self.assertTrue(all(r.operation == "EffectOp_RunScript" for r in rows))

    def test_on_summon_uses_face_up_guard(self):
        rows = _rows_for(_entry(trigger="ON_SUMMON", kind="PERMANENT"))
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0].code, "EFFECT_EVENT_ON_SUMMON")
        self.assertEqual(rows[0].condition, "EffectCond_SkelSelfSummoned")
        # Destroy triggers still count a face-down card.
        destroy = _rows_for(_entry(trigger="ON_DESTROYED", kind="PERMANENT"))
        self.assertTrue(all(r.condition == "EffectCond_SkelSelfEvent" for r in destroy))

    def test_ignition_renders_activated_opt_activate_row(self):
        rows = _rows_for(_entry(cardId="BLUE_EYES_WHITE_DRAGON", trigger="IGNITION", kind="SPELL",
                                steps=[{"op": "SK_DRAW", "who": "SELF", "count": 1}]))
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row.kind, "EFFECT_KIND_ACTIVATED")
        self.assertEqual(row.type_name, "EFFECT_TYPE_ACTIVATE")
        self.assertEqual(row.code, "EFFECT_CODE_ACTIVATE")
        self.assertEqual(row.flags, "EFFECT_FLAG_OPT")
        self.assertEqual(row.condition, "EffectCond_SkeletonGate")

    def test_activate_spell_steps_wrap_show_text_and_self_destroy(self):
        entry = _entry(trigger="ACTIVATE", kind="SPELL")
        steps = GEN.expand_scripts([entry])[0]["steps"]
        self.assertEqual(_ops(steps), ["SHOW_TEXT", "SK_DRAW", "SK_DESTROY_SELF", "END"])
        rows = _rows_for(entry)
        self.assertEqual([(r.type_name, r.code, r.kind) for r in rows],
                         [("EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EFFECT_KIND_SPELL")])

    def test_stays_on_field_skips_self_destroy(self):
        steps = GEN.expand_scripts([_entry(cardId="ICARUS_ATTACK", trigger="ACTIVATE", kind="TRAP",
                                          stays_on_field=True)])[0]["steps"]  # a manual Trap needs a Trap Card
        self.assertEqual(_ops(steps), ["SHOW_TEXT", "SK_DRAW", "END"])

    def test_show_text_false_and_permanent_skip_show_text(self):
        steps = GEN.expand_scripts([_entry(trigger="ACTIVATE", kind="SPELL", show_text=False)])[0]["steps"]
        self.assertEqual(_ops(steps), ["SK_DRAW", "SK_DESTROY_SELF", "END"])
        steps = GEN.expand_scripts([_entry(trigger="PERMANENT", kind="PERMANENT")])[0]["steps"]
        self.assertEqual(_ops(steps), ["SK_DRAW", "END"])

    def test_permanent_and_monster_triggers_default_kind(self):
        perm = GEN.expand_scripts([_entry(trigger="PERMANENT", kind="SPELL")])[0]
        self.assertEqual(perm["kind"], "PERMANENT")  # manifest kind ignored for PERMANENT
        no_kind = _entry(trigger="ON_SUMMON")
        del no_kind["kind"]
        summon = GEN.expand_scripts([no_kind])[0]
        self.assertEqual(summon["kind"], "PERMANENT")  # default for monster triggers

    def test_on_opp_activate_is_opt_and_negates(self):
        entry = _entry(trigger="ON_OPP_ACTIVATE", kind="TRAP", steps=[{"op": "SK_NEGATE"}])
        rows = _rows_for(entry)
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0].code, "EFFECT_EVENT_ON_CARD_ACTIVATE")
        self.assertEqual(rows[0].flags, "EFFECT_FLAG_OPT")
        self.assertEqual(rows[0].condition, "EffectCond_SkelOppActivate")
        self.assertIn("SK_NEGATE", _ops(GEN.expand_scripts([entry])[0]["steps"]))

    def test_end_phase_and_standby_use_turn_standby_event(self):
        for trigger, cond in (("ON_STANDBY", "EffectCond_SkelStandby"),
                              ("ON_END_PHASE", "EffectCond_SkelEndPhase")):
            rows = _rows_for(_entry(trigger=trigger, kind="SPELL"))
            self.assertEqual([r.code for r in rows], ["EFFECT_EVENT_ON_TURN_STANDBY"], msg=trigger)
            self.assertEqual(rows[0].condition, cond, msg=trigger)

    def test_plain_entry_keeps_legacy_activate_row(self):
        rows = _rows_for(_entry())
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0].condition, "EffectCond_ScriptGate")
        self.assertEqual(rows[0].flags, "EFFECT_FLAG_NONE")
        self.assertEqual(rows[0].code, "EFFECT_CODE_ACTIVATE")
        steps = GEN.expand_scripts([_entry()])[0]["steps"]
        self.assertEqual(_ops(steps), ["SK_DRAW"])  # no auto steps without a trigger

    def test_multiple_entries_for_one_card_keep_their_own_scripts(self):
        a = _entry(trigger="ON_SUMMON")
        b = _entry(trigger="IGNITION", steps=[{"op": "SK_DRAW", "who": "OPP", "count": 1}])
        rows, _ = GEN.build_registry_rows({"scripts": [a, b], "effects": []})
        self.assertEqual({r.script_index for r in rows}, {0, 1})

    def test_generated_table_matches_manifest(self):
        data = json.loads(MANIFEST.read_text(encoding="utf-8"))
        text = GEN.render_scripts_table(data["scripts"], str(MANIFEST.relative_to(ROOT)))
        self.assertEqual(text, TABLE_INC.read_text(encoding="utf-8"))
        self.assertEqual(GEN.render_registry(MANIFEST), REGISTRY_INC.read_text(encoding="utf-8"))


class TestTriggerValidation(unittest.TestCase):
    def assertRejects(self, entry, fragment):
        # Both outputs run the same checks; the table renderer also owns the SK_NEGATE rule.
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([entry], "test entry")
            GEN.build_registry_rows({"scripts": [entry], "effects": []})
        self.assertIn(fragment, str(ctx.exception))

    def test_unknown_trigger(self):
        self.assertRejects(_entry(trigger="ON_NOTHING"), "trigger 'ON_NOTHING'")

    def test_activate_needs_spell_or_trap(self):
        self.assertRejects(_entry(trigger="ACTIVATE", kind="PERMANENT"), "needs kind SPELL or TRAP")

    def test_activated_kind_is_ignition_only(self):
        self.assertRejects(_entry(trigger="ON_SUMMON", kind="ACTIVATED"), "takes kind")

    def test_neg_only_in_on_opp_activate(self):
        self.assertRejects(_entry(trigger="ON_SUMMON", steps=[{"op": "SK_NEGATE"}]),
                           "SK_NEGATE is only valid")
        self.assertRejects(_entry(steps=[{"op": "SK_NEGATE"}]), "SK_NEGATE is only valid")

    def test_stays_on_field_is_activate_only(self):
        self.assertRejects(_entry(trigger="ON_SUMMON", stays_on_field=True),
                           "stays_on_field is only for trigger ACTIVATE")

    def test_trigger_keys_need_a_trigger(self):
        self.assertRejects(_entry(opt=True), "needs a trigger")

    def test_generator_appends_end_and_self_destroy(self):
        self.assertRejects(_entry(trigger="ACTIVATE", kind="SPELL", steps=[{"op": "END"}]),
                           "END is appended")
        self.assertRejects(_entry(trigger="ACTIVATE", kind="SPELL", steps=[{"op": "SK_DESTROY_SELF"}]),
                           "SK_DESTROY_SELF is appended")
        self.assertRejects(_entry(trigger="ACTIVATE", kind="SPELL",
                                  steps=[{"op": "SHOW_TEXT"}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]),
                           "SHOW_TEXT is prepended")

    def test_expand_does_not_mutate_input(self):
        entry = _entry(trigger="ACTIVATE", kind="SPELL")
        before = copy.deepcopy(entry)
        GEN.expand_scripts([entry])
        self.assertEqual(entry, before)


class TestSkeletonOpsMapped(unittest.TestCase):
    def test_new_ops_are_in_enum_and_generator(self):
        header = (ROOT / "include" / "effect_scripts.h").read_text(encoding="utf-8")
        self.assertIn("EFFECT_SCRIPT_SK_DESTROY_SELF", header)
        self.assertIn("EFFECT_SCRIPT_SK_NEGATE", header)
        self.assertEqual(GEN.OP_ENUM["SK_DESTROY_SELF"], "EFFECT_SCRIPT_SK_DESTROY_SELF")
        self.assertEqual(GEN.OP_ENUM["SK_NEGATE"], "EFFECT_SCRIPT_SK_NEGATE")

    def test_new_ops_are_recognised_as_skeleton_ops_in_c(self):
        text = (ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c").read_text(encoding="utf-8")
        self.assertIn("op <= EFFECT_SCRIPT_SK_ATK_SCALE", text)
        self.assertIn("EFFECT_SCRIPT_SK_DESTROY_SELF:", text)
        self.assertIn("EFFECT_SCRIPT_SK_NEGATE:", text)


class TestIntegrationPoints(unittest.TestCase):
    def test_effect_menu_uses_registry_ignition_rows(self):
        text = MONSTER_HOOKS_C.read_text(encoding="utf-8")
        self.assertIn("Effect_HasCardKind(effectCardId, EFFECT_KIND_ACTIVATED)", text)
        self.assertIn("Effect_HasCardKind(gMonEffect.id, EFFECT_KIND_ACTIVATED)", text)

    def test_menu_activation_marks_lock_after_handled_effect(self):
        text = MONSTER_HOOKS_C.read_text(encoding="utf-8")
        # A cancelled pick returns before the mark (TestCancelledPick in test_effect_skeleton_counters.py).
        text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
        match = re.search(r"dispatch = EffectDispatch_TryActivate\(gMonEffect\.id, EFFECT_KIND_ACTIVATED\);\s*"
                          r"if \(dispatch == EFFECT_DISPATCH_CANCELLED\) \{\s*return;\s*\}\s*"
                          r"if \(dispatch == EFFECT_DISPATCH_HANDLED\) \{\s*MarkMonsterEffectUsed\(zone\);\s*return;",
                          text)
        self.assertIsNotNone(match)

    def test_permanent_scan_sees_registry_permanent_rows(self):
        text = PERMANENT_HOOKS_C.read_text(encoding="utf-8")
        self.assertIn("Effect_HasCardKind(cardId, EFFECT_KIND_PERMANENT)", text)

    def test_ai_summon_emits_on_summon_once(self):
        text = AI_TRIBUTE_C.read_text(encoding="utf-8")
        self.assertIn("EffectEvent_EmitSummon(cardId, zone,", text)  # SMT1: summon_mode bits (was EmitSimple)
        self.assertIn("EmitAiSummonOnSummon(aiSummonCardId)", text)
        self.assertIn("sAI_Command.action != AI_ACTION_ACTIVATE_RITUAL_SPELL", text)

    def test_registry_helpers_declared(self):
        header = EFFECT_H.read_text(encoding="utf-8")
        self.assertIn("u8 Effect_HasCardKind(u16 cardId, u8 kind);", header)
        self.assertIn("Effect_ScriptRunFor", header)
        self.assertIn("u8 Effect_HasCardKind(u16 cardId, u8 kind)", EFFECT_C.read_text(encoding="utf-8"))

    def test_guards_are_declared_for_the_registry(self):
        header = SKELETON_H.read_text(encoding="utf-8")
        for guard in ("EffectCond_SkeletonGate", "EffectCond_SkelSelfEvent", "EffectCond_SkelSelfSummoned",
                      "EffectCond_SkelStandby",
                      "EffectCond_SkelEndPhase", "EffectCond_SkelOppActivate",
                      "EffectCond_SkelPermanent", "EffectSkeleton_StepHasTarget"):
            self.assertIn(guard, header)

    def test_trigger_guards_use_no_fixed_rows(self):
        text = TRIGGERS_C.read_text(encoding="utf-8")
        for token in FORBIDDEN_IN_TRIGGERS:
            self.assertNotIn(token, text, msg=f"{token} must not appear in effect_skeleton_triggers.c")


if __name__ == "__main__":
    unittest.main()
