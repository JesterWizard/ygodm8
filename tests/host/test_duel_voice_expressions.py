#!/usr/bin/env python3

import re
import struct
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BASEROM = ROOT / "baserom.gba"
TABLE_INC = ROOT / "src_custom" / "duel_voice_expression_table.inc"
OVERWORLD_H = ROOT / "include" / "overworld.h"
DUEL_VOICE_H = ROOT / "include" / "duel_voice.h"
HOOKS_C = ROOT / "src_custom" / "duel_voice_hooks.c"

PORTRAIT_EXPR_TABLE_ROM = 0xFA31C0
ROM_BASE = 0x08000000
MAX_PORTRAIT = 50

LOW_LP_ORDER = [
    "PORTRAIT_EXPR_TEETH_GRITTED",
    "PORTRAIT_EXPR_ANGRY",
    "PORTRAIT_EXPR_SWEATDROP",
    "PORTRAIT_EXPR_SAD",
    "PORTRAIT_EXPR_DEFEATED",
]


def portrait_enum_values():
    text = OVERWORLD_H.read_text(encoding="utf-8")
    match = re.search(r"enum Portrait \{(.*?)\};", text, re.S)
    assert match, "enum Portrait not found in include/overworld.h"
    return {
        name: int(value)
        for name, value in re.findall(r"(PORTRAIT_\w+)\s*=\s*(\d+)\s*,", match.group(1))
    }


def parse_table_inc(enum_values):
    text = TABLE_INC.read_text(encoding="utf-8")
    entries = {}
    for name, value in re.findall(r"\[(PORTRAIT_\w+)\]\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*,", text):
        entries[enum_values[name]] = int(value, 0)
    return entries


def function_body(text, signature):
    start = text.index(signature)
    end = text.index("\n}\n", start)
    return text[start:end]


def expression_masks_from_rom():
    data = BASEROM.read_bytes()

    def ptr(offset):
        return struct.unpack_from("<I", data, offset)[0] - ROM_BASE

    masks = {}
    for portrait in range(1, MAX_PORTRAIT + 1):
        table = ptr(PORTRAIT_EXPR_TABLE_ROM + 4 * portrait)
        table_end = ptr(PORTRAIT_EXPR_TABLE_ROM + 4 * (portrait + 1))
        count = (table_end - table) // 4
        entries = [struct.unpack_from("<I", data, table + 4 * e)[0] for e in range(count)]
        mask = 0
        for e in range(1, count):
            if entries[e] != entries[0]:
                mask |= 1 << e
        if mask:
            masks[portrait] = mask
    return masks


class DuelVoiceExpressionTests(unittest.TestCase):
    def test_header_expression_values(self):
        text = DUEL_VOICE_H.read_text(encoding="utf-8")
        expected = {
            "PORTRAIT_EXPR_NEUTRAL": 0,
            "PORTRAIT_EXPR_HAPPY": 1,
            "PORTRAIT_EXPR_ANGRY": 2,
            "PORTRAIT_EXPR_SAD": 3,
            "PORTRAIT_EXPR_DEFEATED": 4,
            "PORTRAIT_EXPR_TEETH_GRITTED": 5,
            "PORTRAIT_EXPR_SURPRISED": 6,
            "PORTRAIT_EXPR_SWEATDROP": 7,
            "PORTRAIT_EXPR_POSSESSED": 8,
            "PORTRAIT_EXPR_EYES_CLOSED": 9,
            "PORTRAIT_EXPR_AUTO": 0xFF,
        }
        values = {
            name: int(v, 0)
            for name, v in re.findall(r"#define (PORTRAIT_EXPR_\w+) (0x[0-9A-Fa-f]+|\d+)\b", text)
        }
        self.assertEqual(values, expected)
        self.assertIn(
            "void Duel_ShowPortraitExpressionForTextbox(u8 portraitId, u8 expression, u8 hideBoardSprites);",
            text,
        )
        self.assertIn("u8 Duel_PortraitHasExpression(u8 portraitId, u8 expression);", text)

    def test_table_matches_rom_expression_masks(self):
        if not BASEROM.exists():
            self.skipTest("baserom.gba is missing")

        enum_values = portrait_enum_values()
        table = parse_table_inc(enum_values)
        masks = expression_masks_from_rom()

        self.assertEqual(sorted(table), sorted(masks))
        for portrait, mask in masks.items():
            self.assertEqual(table[portrait], mask, msg=f"portrait {portrait}")

    def test_table_lists_only_portraits_with_expressions(self):
        enum_values = portrait_enum_values()
        text = TABLE_INC.read_text(encoding="utf-8")
        lines = [line for line in text.splitlines() if line.startswith("  [PORTRAIT_")]
        self.assertEqual(len(lines), 27)
        for line in lines:
            self.assertRegex(line, r"^  \[PORTRAIT_\w+\] = 0x[0-9A-F]{4},$")
        table = parse_table_inc(enum_values)
        self.assertEqual(len(table), len(lines))
        for value in table.values():
            self.assertNotEqual(value, 0)

    def test_low_lp_order_in_hooks(self):
        text = HOOKS_C.read_text(encoding="utf-8")
        match = re.search(r"sLowLpExpressionOrder\[\][^=]*= \{(.*?)\};", text, re.S)
        self.assertIsNotNone(match)
        names = [n.strip() for n in match.group(1).split(",") if n.strip()]
        self.assertEqual(names, LOW_LP_ORDER)

    def test_low_lp_order_values(self):
        text = DUEL_VOICE_H.read_text(encoding="utf-8")
        values = {
            name: int(v)
            for name, v in re.findall(r"#define (PORTRAIT_EXPR_\w+) (\d+)\b", text)
        }
        self.assertEqual(
            [values[n] for n in LOW_LP_ORDER],
            [5, 2, 7, 3, 4],
        )

    def test_portrait_for_textbox_passes_neutral(self):
        text = HOOKS_C.read_text(encoding="utf-8")
        body = function_body(text, "void Duel_ShowPortraitForTextbox(")
        self.assertIn("EXPRESSION_NEUTRAL", body)
        self.assertIn("Duel_ShowPortraitExpressionForTextbox(", body)

    def test_expression_fallback_uses_has_expression(self):
        text = HOOKS_C.read_text(encoding="utf-8")
        body = function_body(text, "void Duel_ShowPortraitExpressionForTextbox(")
        self.assertIn("Duel_PortraitHasExpression(portraitId, expression)", body)
        self.assertIn("EXPRESSION_NEUTRAL", body)

    def test_expression_for_voice_stage_uses_lp_lead(self):
        text = HOOKS_C.read_text(encoding="utf-8")
        body = function_body(text, "static u8 ExpressionForVoiceStage(")
        self.assertIn("gDuelLifePoints[DUEL_OPPONENT] > gDuelLifePoints[DUEL_PLAYER]", body)
        self.assertIn("PORTRAIT_EXPR_HAPPY", body)

    def test_show_duel_voice_portrait_uses_stage(self):
        text = HOOKS_C.read_text(encoding="utf-8")
        body = function_body(text, "static void ShowDuelVoicePortrait(")
        self.assertIn("ExpressionForVoiceStage(portrait, stage)", body)
        self.assertIn("PORTRAIT_NONE", body)

    def test_mask_array_included_from_table(self):
        text = HOOKS_C.read_text(encoding="utf-8")
        self.assertIn(
            'static const u16 sPortraitExpressionMask[] APPEND_RODATA = {\n'
            '#include "duel_voice_expression_table.inc"\n};',
            text,
        )


if __name__ == "__main__":
    unittest.main()
