"""Duel_CardNameContains answers from the precomputed needle bit table before the SetCardInfo scan."""

from __future__ import annotations

import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DUEL_HELPERS = ROOT / "src_custom/duel_helpers.c"


def function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace : i + 1]
    raise AssertionError("unterminated function body")


class TestCardNameContainsFastPath(unittest.TestCase):
    def test_duel_helpers_includes_generated_needles(self):
        text = DUEL_HELPERS.read_text(encoding="utf-8")
        self.assertIn('#include "generated/card_name_needles_generated.inc"', text)

    def test_needle_lookup_follows_gaze_special_case_and_precedes_scan(self):
        text = DUEL_HELPERS.read_text(encoding="utf-8")
        body = function_body(text, "u8 Duel_CardNameContains(u16 cardId, const char *needle)")
        gaze = body.index("Gaze is also treated as Eye of Timaeus")
        lookup = body.index("CardNameNeedleIndex(needle)")
        scan = body.index("SetCardInfo(cardId);")
        self.assertLess(gaze, lookup)
        self.assertLess(lookup, scan)

    def test_fast_path_guard_covers_neos_alius_and_custom_card_gate(self):
        text = DUEL_HELPERS.read_text(encoding="utf-8")
        body = function_body(text, "u8 Duel_CardNameContains(u16 cardId, const char *needle)")
        lookup = body.index("CardNameNeedleIndex(needle)")
        guard = body[:lookup]
        self.assertIn("ELEMENTAL_HERO_NEOS_ALIUS", guard)
        self.assertIn("enable_custom_cards_past_800", guard)


if __name__ == "__main__":
    unittest.main()
