#!/usr/bin/env python3
"""Precious Cards From Beyond (PG13): a skeleton Continuous Spell. The legacy spell_effects file and the tribute hook are gone;
the card is two manifest rows (ACTIVATE stays_on_field, and ON_MY_SUMMON with summon_mode TRIBUTE and tributes_min 2)."""

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LEGACY = ROOT / "src_custom" / "spell_effects" / "precious_cards_from_beyond.c"
LEGACY_HEADER = ROOT / "include" / "precious_cards_from_beyond.h"
DUEL_HELPERS = ROOT / "src_custom" / "duel_helpers.c"
AI_HOOKS = ROOT / "src_custom" / "ai_tribute_hooks.c"
CODE_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
TRIGGERS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"


def _rows(card):
    return [s for s in json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"] if s["cardId"] == card]


class PreciousCardsFromBeyondTests(unittest.TestCase):
    def test_legacy_spell_file_and_header_are_removed(self):
        self.assertFalse(LEGACY.exists())
        self.assertFalse(LEGACY_HEADER.exists())

    def test_tribute_hooks_no_longer_call_the_legacy_draw(self):
        for path in (DUEL_HELPERS, AI_HOOKS, CODE_HOOKS):
            self.assertNotIn("TryApplyPreciousCardsFromBeyondOnTributeSummon", path.read_text(), msg=str(path))

    def test_activate_row_is_a_stays_on_field_continuous_spell(self):
        rows = [r for r in _rows("PRECIOUS_CARDS_FROM_BEYOND") if r["trigger"] == "ACTIVATE"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["kind"], "SPELL")
        self.assertTrue(rows[0]["stays_on_field"])

    def test_draw_row_needs_a_two_tribute_summon_and_draws_two(self):
        rows = [r for r in _rows("PRECIOUS_CARDS_FROM_BEYOND") if r["trigger"] == "ON_MY_SUMMON"]
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["summon_mode"], "TRIBUTE")
        self.assertEqual(row["tributes_min"], 2)
        self.assertTrue(row["stays_on_field"])
        self.assertEqual(row["steps"], [{"op": "SK_DRAW", "who": "SELF", "count": 2}])

    def test_guard_checks_the_summon_mode_and_the_tribute_record(self):
        source = TRIGGERS.read_text()
        start = source.index("u8 EffectCond_SkelMySummon(")
        body = source[start:start + 2000]
        self.assertIn("SummonModeBitsMatch(script, ev->flags)", body)
        self.assertIn("TributesMinMatches(ev->cardId, tributesMin)", body)
        helper = source[source.index("static u8 TributesMinMatches("):]
        self.assertIn("GetNumRequiredTributes(summonCardId) < min", helper)
        self.assertIn("GetDoubleCostonDarkBonusPaid()", helper)
        self.assertIn("TributeSummonRecord_Count()", helper)
        self.assertIn("FaceUpZoneOnRow(owner, BackrowOfFixed(ev->controller), &skip)", body)

    def test_manifest_entry_exists(self):
        manifest = CARD_MANIFEST.read_text()
        self.assertIn('"card_const": "PRECIOUS_CARDS_FROM_BEYOND"', manifest)
        self.assertIn('"cost": 150', manifest)


if __name__ == "__main__":
    unittest.main()
