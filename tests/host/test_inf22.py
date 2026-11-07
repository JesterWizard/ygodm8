"""INF22: the hand-credit fix in the activation and trigger gates (a draw, search or add earlier in an entry credits a later
unfiltered SELF hand gate), the manifest rows the fix touches, and the emulator proofs (layouts 641 and 644, outputs in
/home/user/shots/inf22_641y and /home/user/shots/inf22_644). Pin tests on the C text, as the other gate batches do."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIG_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
HEADER = ROOT / "include" / "effect_skeleton.h"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"

# Converted rows with an SK_DRAW / SK_SEARCH / SK_ADD_FROM_GY step before a hand-target step (INF22 grep of the manifest).
HAND_ADD_THEN_HAND_TARGET = {"GRACEFUL_CHARITY", "MORPHTRONIC_SCANNEN", "SHADDOLL_BEAST"}


def _read(path):
    return path.read_text(encoding="utf-8")


def _body(text, header):
    start = text.index(header)
    end = text.index("\n}\n", start)
    return text[start:end]


class HandCreditSource(unittest.TestCase):
    def test_header_declares_the_hands_gate_and_the_add_count(self):
        h = _read(HEADER)
        self.assertIn("u8 EffectSkeleton_StepHasTargetAfterHands(", h)
        self.assertIn("u8 EffectSkeleton_StepHandAddCount(", h)

    def test_add_count_covers_only_the_controller_hand_adds(self):
        ops = _read(OPS_C)
        body = _body(ops, "u8 EffectSkeleton_StepHandAddCount(")
        self.assertIn("case EFFECT_SCRIPT_SK_DRAW:", body)
        self.assertIn("step->a0 != EFFECT_WHO_SELF", body)
        self.assertIn("case EFFECT_SCRIPT_SK_SEARCH:", body)
        self.assertIn("case EFFECT_SCRIPT_SK_ADD_FROM_GY:", body)
        self.assertIn("default:\n    return 0;", body)

    def test_credit_needs_an_unfiltered_self_gate(self):
        ops = _read(OPS_C)
        body = _body(ops, "static u16 HandAddCredit(")
        self.assertIn("plain->a0 != EFFECT_WHO_SELF", body)
        self.assertIn("plain->filter != 0", body)

    def test_discard_and_return_hand_gates_take_the_credit(self):
        ops = _read(OPS_C)
        discard = ops[ops.index("  case EFFECT_SCRIPT_SK_DISCARD:\n    /* \"all\" (PG20)"):]
        discard = discard[:discard.index("case EFFECT_SCRIPT_SK_TRIBUTE:")]
        self.assertIn("HandAddCredit(&plain, handAdded) > 0", discard)
        self.assertIn("HandAddCredit(&plain, handAdded) >= plain.a2", discard)
        ret = ops[ops.index("  case EFFECT_SCRIPT_SK_RETURN_TO_DECK:\n    if (plain.a0 > EFFECT_WHO_BOTH)"):]
        ret = ret[:ret.index("case EFFECT_SCRIPT_SK_BANISH:")]
        self.assertIn("HandAddCredit(&plain, handAdded) > 0", ret)

    def test_single_hand_free_gate_still_wrapped(self):
        ops = _read(OPS_C)
        wrapper = _body(ops, "u8 EffectSkeleton_StepHasTargetAfterHand(")
        self.assertIn("EffectSkeleton_StepHasTargetAfterHands(step, run, monsterZoneFreed, handFreed, 0)", wrapper)

    def test_trigger_gate_threads_the_added_count_through_steps_and_coin_branches(self):
        text = _read(TRIG_C)
        gate = _body(text, "u8 EffectCond_SkeletonGate(struct EffectCtx *ctx)")
        self.assertIn("EffectSkeleton_StepHasTargetAfterHands(&script->steps[i], &run, monsterZoneFreed, handFreed, handAdded)", gate)
        self.assertIn("handAdded = (u8)(handAdded + EffectSkeleton_StepHandAddCount(&script->steps[i]));", gate)
        branch = _body(text, "static u8 CoinBranchHasTargets(")
        self.assertIn("EffectSkeleton_StepHasTargetAfterHands(&script->steps[k], run, freed, handFreed, handAdded)", branch)
        self.assertIn("handAdded = (u8)(handAdded + EffectSkeleton_StepHandAddCount(&script->steps[k]));", branch)

    def test_runtime_optional_gate_credits_steps_that_already_ran(self):
        text = _read(SCRIPTS_C)
        self.assertIn("u8 handAdded = 0;", text)
        self.assertIn("EffectSkeleton_StepHasTargetAfterHands(&script->steps[i], run, FALSE, FALSE, handAdded)", text)
        self.assertIn("handAdded = (u8)(handAdded + EffectSkeleton_StepHandAddCount(&script->steps[i]));", text)


class HandAddRowsInManifest(unittest.TestCase):
    def test_rows_with_an_add_before_a_hand_target_are_the_three_listed(self):
        manifest = json.loads(_read(MANIFEST))
        found = set()
        for row in manifest["scripts"]:
            steps = row.get("steps")
            if not steps or "trigger" not in row:
                continue
            for i, s in enumerate(steps):
                if s.get("op") not in ("SK_DRAW", "SK_SEARCH", "SK_ADD_FROM_GY"):
                    continue
                later = steps[i + 1:]
                if any(t.get("op") == "SK_DISCARD" or (t.get("op") == "SK_RETURN_TO_DECK" and "HAND" in json.dumps(t))
                       for t in later):
                    found.add(row["cardId"])
                    break
        self.assertEqual(found, HAND_ADD_THEN_HAND_TARGET)


if __name__ == "__main__":
    unittest.main()
