#!/usr/bin/env python3

import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import generate_voices as gv  # noqa: E402

HEADER = ROOT / "include" / "constants" / "custom_voices_generated.h"
HOOKS = ROOT / "src_custom" / "duel_voice_hooks.c"


class VoiceExpressionFieldTests(unittest.TestCase):
    def test_named_expression_resolves(self):
        entry = {"clip_id": "c1", "trigger": "turn_start", "expression": "angry"}
        self.assertEqual(gv.resolve_expression(entry, "c1", "turn_start"), 2)

    def test_int_expression_accepted(self):
        entry = {"clip_id": "c1", "trigger": "turn_start", "expression": 5}
        self.assertEqual(gv.resolve_expression(entry, "c1", "turn_start"), 5)

    def test_missing_expression_is_auto(self):
        entry = {"clip_id": "c1", "trigger": "turn_start"}
        self.assertEqual(gv.resolve_expression(entry, "c1", "turn_start"), 0xFF)

    def test_unknown_name_rejected(self):
        entry = {"clip_id": "c1", "trigger": "turn_start", "expression": "grumpy"}
        with self.assertRaises(SystemExit) as ctx:
            gv.resolve_expression(entry, "c1", "turn_start")
        self.assertIn("unknown expression", str(ctx.exception))

    def test_out_of_range_int_rejected(self):
        for raw in (10, -1, 0xFF):
            entry = {"clip_id": "c1", "trigger": "turn_start", "expression": raw}
            with self.assertRaises(SystemExit):
                gv.resolve_expression(entry, "c1", "turn_start")

    def test_bool_rejected(self):
        entry = {"clip_id": "c1", "trigger": "turn_start", "expression": True}
        with self.assertRaises(SystemExit):
            gv.resolve_expression(entry, "c1", "turn_start")

    def test_attack_card_expression_rejected(self):
        entry = {"clip_id": "c1", "trigger": "attack_card", "expression": "angry"}
        with self.assertRaises(SystemExit) as ctx:
            gv.resolve_expression(entry, "c1", "attack_card")
        self.assertIn("only valid for turn_start or opponent_lp_below", str(ctx.exception))

    def test_lp_below_expression_accepted(self):
        entry = {"clip_id": "c1", "trigger": "opponent_lp_below", "expression": "sad"}
        self.assertEqual(gv.resolve_expression(entry, "c1", "opponent_lp_below"), 3)

    def test_header_struct_has_expression_between_song_index_and_turn_text(self):
        text = HEADER.read_text()
        match = re.search(r"struct CustomVoiceClipMeta \{(.*?)\};", text, re.S)
        self.assertIsNotNone(match)
        body = match.group(1)
        pos_song = body.index("u8 songIndex;")
        pos_expr = body.index("u8 expression;")
        pos_turn = body.index("const u8 *turnText;")
        self.assertLess(pos_song, pos_expr)
        self.assertLess(pos_expr, pos_turn)

    def test_hook_compares_expression_against_auto_before_stage_fallback(self):
        text = HOOKS.read_text()
        match = re.search(
            r"static void ShowDuelVoicePortrait\(u8 stage, u8 expression\) \{(.*?)\n\}",
            text,
            re.S,
        )
        self.assertIsNotNone(match)
        body = match.group(1)
        pos_check = body.index("expression != PORTRAIT_EXPR_AUTO")
        pos_stage = body.index("ExpressionForVoiceStage(portrait, stage)")
        self.assertLess(pos_check, pos_stage)


if __name__ == "__main__":
    unittest.main()
