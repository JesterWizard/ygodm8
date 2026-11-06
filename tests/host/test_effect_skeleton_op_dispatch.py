"""Every skeleton op the enum declares must reach the skeleton runner.

EffectScript_RunStep (effect_scripts.c) hands a step to EffectSkeleton_RunStep only when EffectSkeleton_IsSkeletonOp accepts
its op; any other op falls to the legacy switch's default and returns DUEL_ACTION_INVALID. SK_SKIP_DRAW_PHASE was missing from
that predicate (Fenrir, Time Seal, Reckless Greed never skipped). This test reads the enum in include/effect_scripts.h and the
predicate's source in effect_skeleton_ops.c, works out which enumerators the predicate accepts (its range and its explicit
list), and checks that every enumerator except SK_COIN and SK_CHOICE is accepted. SK_COIN and SK_CHOICE (INF12) are run by the script runner itself.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
RUNNER_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"


def _strip_comments(text: str) -> str:
    return re.sub(r"/\*.*?\*/", "", text, flags=re.S)


def enumerators(header_text: str) -> list[str]:
    """The SK_ enumerators of enum EffectScriptStepOp, in declaration order."""
    start = header_text.index("enum EffectScriptStepOp {")
    body = _strip_comments(header_text[start:header_text.index("};", start)])
    return re.findall(r"\b(EFFECT_SCRIPT_SK_[A-Z0-9_]+)\b", body)


def all_enumerators(header_text: str) -> list[str]:
    start = header_text.index("enum EffectScriptStepOp {")
    body = _strip_comments(header_text[start:header_text.index("};", start)])
    return re.findall(r"\b(EFFECT_SCRIPT_[A-Z0-9_]+)\b", body)


def predicate_body(ops_text: str) -> str:
    start = ops_text.index("u8 EffectSkeleton_IsSkeletonOp(u8 op)\n{")
    return _strip_comments(ops_text[start:ops_text.index("\n}\n", start)])


def accepted_ops(header_text: str, ops_text: str) -> set[str]:
    """The enumerators EffectSkeleton_IsSkeletonOp accepts, read from its source: the explicit `op == X` tests and the
    `op >= A && op <= B` range (every enumerator between A and B in declaration order)."""
    order = all_enumerators(header_text)
    body = predicate_body(ops_text)
    accepted = set(re.findall(r"op == (EFFECT_SCRIPT_[A-Z0-9_]+)", body))
    for low, high in re.findall(r"op >= (EFFECT_SCRIPT_[A-Z0-9_]+) && op <= (EFFECT_SCRIPT_[A-Z0-9_]+)", body):
        lo, hi = order.index(low), order.index(high)
        accepted.update(order[lo:hi + 1])
    return accepted


class SkeletonOpDispatchTests(unittest.TestCase):
    def setUp(self) -> None:
        self.header = EFFECT_SCRIPTS_H.read_text(encoding="utf-8")
        self.ops = OPS_C.read_text(encoding="utf-8")

    def test_every_skeleton_op_except_coin_is_accepted(self):
        # INF12: SK_CHOICE joins SK_COIN as a branch op the runner handles (pin-only: the exception list).
        accepted = accepted_ops(self.header, self.ops)
        missing = [name for name in enumerators(self.header)
                   if name not in ("EFFECT_SCRIPT_SK_COIN", "EFFECT_SCRIPT_SK_CHOICE") and name not in accepted]
        self.assertEqual(missing, [], "ops the runner would refuse (DUEL_ACTION_INVALID): " + ", ".join(missing))

    def test_coin_is_not_in_the_predicate_and_the_runner_handles_it(self):
        self.assertNotIn("EFFECT_SCRIPT_SK_COIN", accepted_ops(self.header, self.ops))
        self.assertIn("EFFECT_SCRIPT_SK_COIN", RUNNER_C.read_text(encoding="utf-8"))

    def test_skip_draw_phase_and_control_ops_are_accepted(self):
        accepted = accepted_ops(self.header, self.ops)
        for name in ("EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE", "EFFECT_SCRIPT_SK_TAKE_CONTROL", "EFFECT_SCRIPT_SK_SWAP_CONTROL"):
            self.assertIn(name, accepted)

    def test_predicate_comment_names_the_op_list(self):
        self.assertIn("SK_SKIP_DRAW_PHASE", predicate_body(self.ops))

    def test_skeleton_gate_has_no_target_for_skip_draw(self):
        # StepHasTargetAfter: a "no target" op must pass the gate; SK_SKIP_DRAW_PHASE has its own explicit TRUE case.
        self.assertIn("case EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE:", self.ops)


if __name__ == "__main__":
    unittest.main()
