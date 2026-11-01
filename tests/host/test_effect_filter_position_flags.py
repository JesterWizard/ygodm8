"""FK1 revise: the position flags of an effect filter are enforced in EffectFilter_MatchCard.

face_down_only matches a field cell (a monster or Spell & Trap cell) that is not face-up for effects. defense_only matches a
field monster cell in Defense Position (isDefending). A hand, Deck or Graveyard candidate (zone NULL, or no fixed cell) never
matches either. The C runtime is not run on the host, so these tests read the source text.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"


def _body(text: str, signature: str) -> str:
    start = text.index(signature)
    end = text.index("\n}\n", start)
    return text[start:end]


class PositionFlagTests(unittest.TestCase):
    def setUp(self):
        self.text = OPS_C.read_text(encoding="utf-8")

    def test_face_down_only_is_checked_on_a_field_cell(self):
        helper = _body(self.text, "static u8 IsFaceDownFieldZone(")
        self.assertIn("Duel_FindFixedZone(field, &fixedRow, &col)", helper)
        self.assertIn("zone->id == CARD_NONE", helper)
        self.assertIn("return !EffectZone_IsFaceUpForEffects(zone);", helper)
        match = _body(self.text, "u8 EffectFilter_MatchCard(")
        self.assertIn("(filter->flags & EFFECT_FILTER_FACE_DOWN_ONLY) && !IsFaceDownFieldZone(zone)", match)

    def test_defense_only_is_checked_on_a_monster_cell(self):
        helper = _body(self.text, "static u8 IsDefenseMonsterZone(")
        self.assertIn("Duel_FindFixedMonsterZone(field, &fixedRow, &col)", helper)
        self.assertIn("return zone->isDefending != 0;", helper)
        match = _body(self.text, "u8 EffectFilter_MatchCard(")
        self.assertIn("(filter->flags & EFFECT_FILTER_DEFENSE_ONLY) && !IsDefenseMonsterZone(zone)", match)

    def test_both_checks_come_after_the_zone_free_keys_and_before_the_card_info(self):
        match = _body(self.text, "u8 EffectFilter_MatchCard(")
        attack = match.index("EFFECT_FILTER_ATTACK_ONLY")
        face_down = match.index("EFFECT_FILTER_FACE_DOWN_ONLY")
        info = match.index("needInfo = ")
        self.assertLess(attack, face_down)
        self.assertLess(face_down, info)
        self.assertIsNotNone(re.search(r"EFFECT_FILTER_DEFENSE_ONLY\) && !IsDefenseMonsterZone", match))


if __name__ == "__main__":
    unittest.main()
