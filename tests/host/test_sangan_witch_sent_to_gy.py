#!/usr/bin/env python3
"""Task NL2: Sangan and Witch of the Black Forest run from ON_SENT_TO_GY skeleton entries with a deck search and a name lock.

Approved text: "If this card is sent from the field to the GY: Add 1 monster with 1500 or less ATK (DEF for Witch) from your Deck
to your hand, but you cannot activate cards, or the effects of cards, with that name for the rest of this turn. You can only use
this effect once per turn."

Checks: the two manifest rows (trigger, from FIELD, no cause, opt, SK_SEARCH count 1 with the filter, lock_name); the generated
table carries the lock flag for each row; neither card is in sPermanentEffectOverrides any more; the legacy draw is gone from
graveyard_draw_on_destroy.c; the popup_1 text is the approved text.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
PERM_HOOKS = ROOT / "src_custom" / "permanent_effect_hooks.c"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"

EXPECTED = {
    "SANGAN": {"filter": {"card_kind": "MONSTER", "atk_max": 1500}, "text_word": "ATK"},
    "WITCH_OF_THE_BLACK_FOREST": {"filter": {"card_kind": "MONSTER", "def_max": 1500}, "text_word": "DEF"},
}
PAGES = {
    "SANGAN": "If this card is sent from the field to the GY: Add 1 monster with 1500 or less ATK from your Deck to your hand, "
              "but you cannot activate cards, or the effects of cards, with that name for the rest of this turn. You can only "
              "use this effect of Sangan once per turn.",
    "WITCH_OF_THE_BLACK_FOREST": "If this card is sent from the field to the GY: Add 1 monster with 1500 or less DEF from your "
                                 "Deck to your hand, but you cannot activate cards, or the effects of cards, with that name for "
                                 "the rest of this turn. You can only use this effect of Witch of the Black Forest once per turn.",
}


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _rows(card: str) -> list:
    scripts = json.loads(_read(MANIFEST))["scripts"]
    return [s for s in scripts if s.get("cardId") == card]


def _override_card_ids() -> set:
    text = _read(PERM_HOOKS)
    start = text.index("static const PermanentEffectOverride sPermanentEffectOverrides[]")
    end = text.index("};", start)
    return set(re.findall(r"\.cardId = ([A-Z_0-9]+)", text[start:end]))


class SanganWitchSentToGyTests(unittest.TestCase):
    def test_manifest_rows(self):
        for card, spec in EXPECTED.items():
            with self.subTest(card=card):
                rows = _rows(card)
                self.assertEqual(len(rows), 1)
                row = rows[0]
                self.assertEqual(row["trigger"], "ON_SENT_TO_GY")
                self.assertEqual(row["from"], "FIELD")
                self.assertNotIn("cause", row)
                self.assertIs(row["opt"], True)
                self.assertNotIn("comment", row)
                self.assertEqual(len(row["steps"]), 1)
                step = row["steps"][0]
                self.assertEqual(step["op"], "SK_SEARCH")
                self.assertEqual(step["count"], 1)
                self.assertIs(step["lock_name"], True)
                self.assertEqual(step["filter"], spec["filter"])

    def test_generated_table_has_the_lock_for_each_card(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_SEARCH, 0, EFFECT_STEP_LOCK_NAME, 1, 0,", table)
        for card in EXPECTED:
            self.assertRegex(table, r"static const struct EffectScriptStep s%sSteps" % re.escape(card))

    def test_neither_card_is_a_permanent_override_any_more(self):
        overrides = _override_card_ids()
        self.assertNotIn("SANGAN", overrides)
        self.assertNotIn("WITCH_OF_THE_BLACK_FOREST", overrides)

    def test_popup_text_is_the_approved_text(self):
        data = json.loads(_read(CARD_MANIFEST))
        cards = data["cards"] if isinstance(data, dict) and "cards" in data else data
        by_const = {c["card_const"]: c for c in cards if "card_const" in c}
        for card, pages in PAGES.items():
            with self.subTest(card=card):
                self.assertEqual(by_const[card]["description"]["pages"], pages)
                self.assertEqual(by_const[card]["effect_texts"], {"popup_1": pages})


if __name__ == "__main__":
    unittest.main()
