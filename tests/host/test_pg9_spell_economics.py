#!/usr/bin/env python3
"""PG9: Spell Economics is the NO_SPELL_LP_COST global rule (own side only). A skeleton Spell's LP cost is marked
"cost": true (SK_CHANGE_LP, and the lp_min of its SK_REQUIRE); the marked cost pays nothing, and its lp_min is not checked,
while the controller has the rule. The legacy Spell LP costs read the same rule through IsSpellEconomicsActiveForActiveDuelist.

Checks: the Spell Economics RULE row; the eight marked Spell rows; the generated step rows (the cost flag, the LP_MIN_COST
require); the registry row; the generator's cost rejections; the runtime entry points; the tally, notes, triage and
missing-block records; the effect data doc.

Totals and end-relative positions are not pinned (see tests/host/layout_helpers.py).
"""

from __future__ import annotations

import importlib.util
import json
import sys
import unittest
from pathlib import Path

from tests.host.layout_helpers import (  # noqa: E402
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_H = ROOT / "include" / "effect.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
GLOBAL_RULES = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
SPELL_ECONOMICS_C = ROOT / "src_custom" / "spell_effects" / "spell_economics.c"
SPELL_ECONOMICS_H = ROOT / "include" / "spell_economics.h"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
PREGX = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"

# The Spell rows whose approved text pays LP to activate (the cost-marked steps, PG9).
COST_CARDS = ("PREMATURE_BURIAL", "AUTONOMOUS_ACTION_UNIT", "DARK_MAGIC_CURTAIN", "TOON_WORLD", "TWISTER",
              "DARK_MAGIC_VEIL", "CONFISCATION", "DELINQUENT_DUO", "FINAL_COUNTDOWN",
              "DIMENSION_FUSION",
              "A_HERO_LIVES", "INSTANT_FUSION",
              "DIFFUSION_WAVE_MOTION", "ULTIMATE_OFFERING")  # INF20: Instant Fusion (the 1000 LP cost, SK_REQUIRE cost and SK_CHANGE_LP cost)  # PG18: Final Countdown's LP cost; PG39: Dimension Fusion's 2000 LP cost (SK_CHANGE_LP cost); INF8: A Hero Lives (half LP)

EXPECTED_RULE_ROW = {"cardId": "SPELL_ECONOMICS", "trigger": "RULE", "rules": ["NO_SPELL_LP_COST"]}

# The cost step and its require, as the manifest carries them (no other key on the marked steps).
COST_STEP_TABLE_LINES = (
    "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_SELF, 0, EFFECT_LP_COST_FLAG, -1000, 0 },",
    "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_SELF, EFFECT_LP_HALF, EFFECT_LP_COST_FLAG, 0, 0 },",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _load_generator():
    sys.path.insert(0, str(ROOT / "tools"))
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def _cost_steps(steps: list[dict]) -> list[dict]:
    return [s for s in steps if "cost" in s]


class ManifestRowsTest(unittest.TestCase):
    def test_spell_economics_rule_row(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        rows = [s for s in scripts if s.get("cardId") == "SPELL_ECONOMICS"]
        self.assertEqual(rows, [EXPECTED_RULE_ROW])

    def test_cost_marks_are_on_the_spell_rows_only(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        marked = []
        for s in scripts:
            if _cost_steps(s.get("steps", [])):
                marked.append(s["cardId"])
                self.assertEqual(s.get("kind"), "SPELL", s["cardId"])
                self.assertEqual(s.get("trigger"), "ACTIVATE", s["cardId"])
                for step in _cost_steps(s["steps"]):
                    self.assertIs(step["cost"], True, s["cardId"])
                    self.assertIn(step["op"], ("SK_CHANGE_LP", "SK_REQUIRE"), s["cardId"])
        self.assertEqual(sorted(marked), sorted(COST_CARDS))

    def test_each_marked_cost_is_a_self_loss_or_half(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        for card in COST_CARDS:
            row = [s for s in scripts if s.get("cardId") == card]
            self.assertEqual(len(row), 1, card)
            change = [s for s in row[0]["steps"] if s["op"] == "SK_CHANGE_LP" and s.get("cost") is True]
            self.assertEqual(len(change), 1, card)
            self.assertEqual(change[0]["who"], "SELF", card)
            amount = change[0]["amount"]
            self.assertTrue(amount == "HALF" or (isinstance(amount, int) and amount < 0), card)

    def test_damage_on_standby_is_not_a_cost(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        burning = [s for s in scripts if s.get("cardId") == "BURNING_LAND"]
        self.assertTrue(burning)
        self.assertFalse(any("cost" in step for s in burning for step in s["steps"]))


class GeneratedOutputTest(unittest.TestCase):
    def test_cost_steps_carry_the_flag(self):
        table = _read(TABLE_INC)
        for line in COST_STEP_TABLE_LINES:
            self.assertIn(line, table)

    def test_cost_requires_carry_the_lp_min_cost_kind(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_LP_MIN_COST, 0, 1000, 0 },", table)

    def test_registry_row(self):
        registry = _read(REGISTRY_INC)
        self.assertIn("{ SPELL_ECONOMICS, EFFECT_RULE_NO_SPELL_LP_COST, 0, 0 },", registry)


class GeneratorRejectionsTest(unittest.TestCase):
    def setUp(self):
        self.gen = _load_generator()

    def _rejects(self, entry: dict, fragment: str):
        with self.assertRaises(SystemExit) as ctx:
            self.gen.render_scripts_table([entry], "pg9 test")
        self.assertIn(fragment, str(ctx.exception))

    def test_cost_on_a_positive_amount(self):
        self._rejects({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
                       "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 500, "cost": True}]},
                      "an SK_CHANGE_LP cost needs who SELF and a negative amount or HALF")

    def test_cost_on_a_trap(self):
        self._rejects({"cardId": "DRAINING_SHIELD", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
                       "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": -500, "cost": True}]},
                      "only a Spell Card's ACTIVATE entry can mark an LP cost")

    def test_require_cost_without_a_following_cost(self):
        self._rejects({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
                       "steps": [{"op": "SK_REQUIRE", "lp_min": 500, "cost": True}]},
                      "must be followed by an SK_CHANGE_LP cost step")

    def test_require_cost_needs_lp_min(self):
        self._rejects({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
                       "steps": [{"op": "SK_REQUIRE", "opp_hand_min": 1, "cost": True},
                                 {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -500, "cost": True}]},
                      "cost marks the lp_min condition, so it needs lp_min")

    def test_cost_on_other_ops(self):
        self._rejects({"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE",
                       "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "cost": True}]},
                      "cost is only for SK_CHANGE_LP and SK_REQUIRE")


class RuntimeEntryPointsTest(unittest.TestCase):
    def test_rule_bit_is_bit_21(self):
        self.assertIn("EFFECT_RULE_NO_SPELL_LP_COST = 1 << 21", _read(EFFECT_H))
        self.assertIn("Effect_GlobalRuleOfDuelist(u64 rule, u8 fixedDuelist)", _read(EFFECT_H))

    def test_skeleton_header_constants(self):
        header = _read(SKELETON_H)
        self.assertIn("#define EFFECT_LP_COST_FLAG 0x40", header)
        self.assertIn("EFFECT_REQ_LP_MIN_COST", header)

    def test_skeleton_waiver_and_gates(self):
        ops = _read(SKELETON_OPS)
        self.assertIn("static u8 SpellLpCostWaived(const struct EffectRunCtx *run)", ops)
        self.assertIn("Effect_GlobalRuleOfDuelist(EFFECT_RULE_NO_SPELL_LP_COST, FixedOf(run->controller))", ops)
        self.assertIn("if ((step->a2 & EFFECT_LP_COST_FLAG) && SpellLpCostWaived(run))", ops)
        self.assertIn("return lp >= (s32)step->s0 || SpellLpCostWaived(run);", ops)

    def test_global_rule_reader(self):
        rules = _read(GLOBAL_RULES)
        self.assertIn("u8 Effect_GlobalRuleOfDuelist(u64 rule, u8 fixedDuelist)", rules)

    def test_legacy_count_is_gone_and_the_card_effect_stays(self):
        text = _read(SPELL_ECONOMICS_C)
        self.assertNotIn("CountFaceUpSpellEconomicsForDuelist", text)
        self.assertNotIn("IsImperialOrderNegatingSpell", text)
        self.assertIn("Effect_GlobalRuleOfDuelist(EFFECT_RULE_NO_SPELL_LP_COST, duelist)", text)
        self.assertIn("APPEND_TEXT void EffectSpellEconomics(void)", text)
        self.assertIn("u8 IsSpellEconomicsActiveForActiveDuelist(void);", _read(SPELL_ECONOMICS_H))


class TallyNotesTriageTest(unittest.TestCase):
    def test_tally_row_and_total(self):
        rows = tally_rows()
        self.assertEqual(tally_stated_total(), len(rows))
        self.assertTrue(any("`Spell Economics`" in r for r in rows))

    def test_notes_drop_the_gap_sentence(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in ("CONFISCATION", "DELINQUENT_DUO"):
            text = " ".join(e.get("note", "") for e in notes.get(card, []))
            self.assertNotIn("Known gap: Spell Economics", text, card)
            self.assertIn("PG9", text, card)

    def test_triage_rows(self):
        rows = json.loads(_read(PREGX))
        se = [r for r in rows if r.get("const") == "SPELL_ECONOMICS"]
        self.assertEqual(len(se), 1)
        self.assertEqual((se[0]["status"], se[0]["batch"], se[0]["commit"]), ("CONVERTED", "PG9", "PG9"))
        for card in ("CONFISCATION", "DELINQUENT_DUO"):
            row = [r for r in rows if r.get("const") == card]
            self.assertEqual(len(row), 1, card)
            self.assertNotIn("does not waive", row[0]["deviation"], card)

    def test_missing_blocks_built_record(self):
        data = json.loads(_read(MISSING_BLOCKS))
        built = [b for b in data["progress"]["built"] if b.get("block") == "RULE_NO_SPELL_LP_COST"]
        self.assertEqual(len(built), 1)
        self.assertEqual(built[0]["cards_converted"], ["SPELL_ECONOMICS"])

    def test_effect_doc_names_the_cost_key(self):
        doc = _read(EFFECT_DOC)
        self.assertIn('"cost": true', doc)
        self.assertIn("NO_SPELL_LP_COST", doc)
        self.assertIn("EFFECT_REQ_LP_MIN_COST", doc)


if __name__ == "__main__":
    unittest.main()
