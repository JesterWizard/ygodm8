#!/usr/bin/env python3
"""Task C1a: Giant Rat and Peten the Dark Clown run from skeleton entries; their legacy permanent-effect code is gone.

Giant Rat: ON_BATTLE_DESTROYED, Special Summon 1 EARTH monster with 1500 or less ATK from the Deck, in Attack Position.
Peten the Dark Clown: ON_SENT_TO_GY, banish this card from the Graveyard (the cost, SK_BANISH zone GRAVEYARD, exact), then
Special Summon 1 Peten from the hand or Deck (SK_SPECIAL_SUMMON from HAND and DECK).

Checks: the two manifest rows; the generated registry rows carry no OPT flag; the generated steps; the popup_1 texts are the
approved page text; the legacy override rows, files, mask and battle-destruction hook are gone; the tally and progress record.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
PERM_HOOKS = ROOT / "src_custom" / "permanent_effect_hooks.c"
BATTLE_HOOKS = ROOT / "src_custom" / "battle_damage_hooks.c"
DRAW_C = ROOT / "src_custom" / "activated_effects" / "graveyard_draw_on_destroy.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"

GIANT_RAT_PAGES = ("When this card is destroyed by battle and sent to the Graveyard: You can Special Summon 1 EARTH monster "
                   "with 1500 or less ATK from your Deck, in Attack Position.")
PETEN_PAGES = ("When this card is sent to your Graveyard: You can banish this card from your Graveyard; Special Summon 1 "
               "Peten the Dark Clown from your hand or Deck.")

LEGACY_FILES = (
    "src_custom/permanent_effects/giant_rat.c",
    "src_custom/permanent_effects/peten_the_dark_clown.c",
    "include/giant_rat.h",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _rows(card: str) -> list:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card]


def _registry_row(card: str) -> str:
    text = _read(REGISTRY_INC)
    start = text.index(f"    {card},\n")
    return text[start:text.index("}, /* row", start)]


def _steps_block(name: str) -> str:
    text = _read(TABLE_INC)
    start = text.index(f"static const struct EffectScriptStep s{name}Steps[]")
    return text[start:text.index("};", start)]


class GiantRatPetenSentToGyTests(unittest.TestCase):
    def test_giant_rat_manifest_row(self):
        rows = _rows("GIANT_RAT")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "ON_BATTLE_DESTROYED")
        self.assertNotIn("opt", row)
        self.assertEqual(row["steps"], [{
            "op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
            "filter": {"card_kind": "MONSTER", "attribute": "EARTH", "atk_max": 1500},
            "position": "ATTACK",
        }])

    def test_peten_manifest_row(self):
        rows = _rows("PETEN_THE_DARK_CLOWN")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "ON_SENT_TO_GY")
        self.assertNotIn("from", row)
        self.assertNotIn("cause", row)
        self.assertNotIn("opt", row)
        self.assertEqual(row["steps"], [
            {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 1, "exact": True,
             "filter": {"card_kind": "MONSTER", "card_id": "PETEN_THE_DARK_CLOWN"}},
            {"op": "SK_SPECIAL_SUMMON", "from": ["HAND", "DECK"], "count": 1,
             "filter": {"card_kind": "MONSTER", "card_id": "PETEN_THE_DARK_CLOWN"}},
        ])

    def test_registry_rows_have_no_opt_flag(self):
        giant = _registry_row("GIANT_RAT")
        self.assertIn("EFFECT_EVENT_ON_BATTLE_DESTROY,", giant)
        # OPT2 REVISE: "You can Special Summon" makes the row optional (EFFECT_FLAG_OPTIONAL), not OPT (no once-per-turn).
        self.assertIn("EFFECT_FLAG_OPTIONAL,", giant)
        self.assertIn("EffectCond_SkelSelfEvent,", giant)
        self.assertNotIn("EFFECT_FLAG_OPT,", giant)
        peten = _registry_row("PETEN_THE_DARK_CLOWN")
        self.assertIn("EFFECT_EVENT_ON_SENT_TO_GY,", peten)
        # OPT2 REVISE: "You can banish this card from your Graveyard" makes the row optional (EFFECT_FLAG_OPTIONAL).
        self.assertIn("EFFECT_FLAG_OPTIONAL,", peten)
        self.assertIn("EffectCond_SkelSelfSentToGy,", peten)
        self.assertNotIn("EFFECT_FLAG_OPT,", peten)

    def test_generated_steps(self):
        giant = _steps_block("GIANT_RAT")
        self.assertIn("EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_DECK, 1, EFFECT_WHO_SELF,", giant)
        peten = _steps_block("PETEN_THE_DARK_CLOWN")
        self.assertIn("EFFECT_SCRIPT_SK_BANISH, EFFECT_WHO_SELF, EFFECT_ZONE_GRAVEYARD, 1, EFFECT_STEP_EXACT,", peten)
        self.assertIn("EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, (EFFECT_ZONE_MULTI_FLAG | EFFECT_ZONE_MULTI_HAND | "
                      "EFFECT_ZONE_MULTI_DECK), 1, EFFECT_WHO_SELF,", peten)

    def test_popup_texts_are_the_approved_text(self):
        data = json.loads(_read(CARD_MANIFEST))
        cards = data["cards"] if isinstance(data, dict) and "cards" in data else data
        by_const = {c["card_const"]: c for c in cards if "card_const" in c}
        for card, pages in (("GIANT_RAT", GIANT_RAT_PAGES), ("PETEN_THE_DARK_CLOWN", PETEN_PAGES)):
            with self.subTest(card=card):
                self.assertEqual(by_const[card]["description"]["pages"], pages)
                self.assertEqual(by_const[card]["effect_texts"], {"popup_1": pages})

    def test_notes_cover_both_cards(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual(notes["GIANT_RAT"][0]["entry"], "ON_BATTLE_DESTROYED")
        self.assertEqual(notes["PETEN_THE_DARK_CLOWN"][0]["entry"], "ON_SENT_TO_GY")
        self.assertIn("SK_BANISH", notes["PETEN_THE_DARK_CLOWN"][0]["note"])

    def test_legacy_code_is_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)
        perm = _read(PERM_HOOKS)
        self.assertNotIn(".cardId = GIANT_RAT", perm)
        self.assertNotIn(".cardId = PETEN_THE_DARK_CLOWN", perm)
        self.assertNotIn("giant_rat.h", perm)
        self.assertNotIn("ShouldActivateGiantRat", perm)
        self.assertNotIn("ShouldActivatePetenTheDarkClown", perm)
        battle = _read(BATTLE_HOOKS)
        self.assertNotIn("MarkGiantRatBattleDestruction", battle)
        self.assertNotIn("giant_rat.h", battle)
        self.assertNotIn("gGiantRatBattleDestroyMask", battle)

    def test_defer_list_no_longer_names_them(self):
        text = _read(DRAW_C)
        start = text.index("u8 CardDefersGraveyardEffectUntilBattleFinish(u16 cardId)")
        body = text[start:text.index("}", start)]
        self.assertNotIn("GIANT_RAT", body)
        self.assertNotIn("PETEN_THE_DARK_CLOWN", body)

    def test_tally_rows_removed_and_total_is_868(self):
        tally = _read(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        self.assertIsNone(re.search(r"`Giant Rat`", tally))
        self.assertIsNone(re.search(r"`Peten The Dark Clown`", tally))

    def test_missing_blocks_progress_records_the_conversion(self):
        progress = json.loads(_read(MISSING_BLOCKS))["progress"]
        records = progress.get("converted", [])
        cards = [card for record in records for card in record["cards_converted"]]
        self.assertIn("GIANT_RAT", cards)
        self.assertIn("PETEN_THE_DARK_CLOWN", cards)
        for record in progress.get("built", []):
            self.assertNotIn("GIANT_RAT", record["cards_converted"])


if __name__ == "__main__":
    unittest.main()
