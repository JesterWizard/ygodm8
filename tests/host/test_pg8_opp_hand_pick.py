#!/usr/bin/env python3
"""PG8: the opponent-hand picks. SK_DISCARD and SK_RETURN_TO_DECK take "pick": true on who OPP with "picker" SELF (the
controller chooses a card of the opponent's hand) or OPP (the opponent chooses from its own hand). Confiscation, The Forceful
Sentry and Delinquent Duo run on them; their legacy spell effects are gone.

Checks: the three manifest rows; the generated step rows (the a1 picker bit); the registry rows; the generator's picker
rejections; the popup texts; the legacy files, headers and dispatch cases; the tally, notes, triage and missing-block records;
the runtime entry points that the emulator layouts exercise.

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
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
ACTIVATION_GATES = ROOT / "src_custom" / "generated" / "spell_activation_gates.c"
SPELL_HOOKS = ROOT / "src_custom" / "spell_effect_hooks.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_PICK = ROOT / "src_custom" / "effect_system" / "effect_skeleton_pick.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
PREGX = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"

CARDS = ("CONFISCATION", "THE_FORCEFUL_SENTRY", "DELINQUENT_DUO")
LP_REQUIRE = {"op": "SK_REQUIRE", "lp_min": 1000, "cost": True, "opp_hand_min": 1}  # PG9: the LP minimum is a cost
LP_COST = {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1000, "cost": True}  # PG9

EXPECTED_ROWS = {
    "CONFISCATION": {"cardId": "CONFISCATION", "kind": "SPELL", "trigger": "ACTIVATE",
                     "steps": [LP_REQUIRE, LP_COST,
                               {"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True, "picker": "SELF"}]},
    "THE_FORCEFUL_SENTRY": {"cardId": "THE_FORCEFUL_SENTRY", "kind": "SPELL", "trigger": "ACTIVATE",
                            "steps": [{"op": "SK_RETURN_TO_DECK", "who": "OPP", "count": 1, "pick": True,
                                       "picker": "SELF"}]},
    "DELINQUENT_DUO": {"cardId": "DELINQUENT_DUO", "kind": "SPELL", "trigger": "ACTIVATE",
                       "steps": [LP_REQUIRE, LP_COST,
                                 {"op": "SK_DISCARD", "who": "OPP", "count": 1},
                                 {"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True, "picker": "OPP"}]},
}

POPUPS = {
    "DELINQUENT_DUO": ("Pay 1000 LP; your opponent discards 1 random card, and if they have any other cards in their hand, "
                       "discard 1 more card of their choice."),
    "THE_FORCEFUL_SENTRY": ("Look at your opponent's hand. Select 1 card among them and return it to his/her Deck. "
                            "The Deck is then shuffled."),
    "CONFISCATION": ("Pay 1000 Life Points. Look at your opponent's hand, select 1 card in it and discard that card."),
}

LEGACY_FILES = (
    "src_custom/spell_effects/confiscation.c",
    "src_custom/spell_effects/the_forceful_sentry.c",
    "src_custom/spell_effects/delinquent_duo.c",
    "include/confiscation.h",
    "include/the_forceful_sentry.h",
    "include/delinquent_duo.h",
)
LEGACY_SYMBOLS = (
    "CanActivateConfiscation", "EffectConfiscation", "CanActivateTheForcefulSentry", "EffectTheForcefulSentry",
    "CanActivateDelinquentDuo", "EffectDelinquentDuo",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _load_generator():
    sys.path.insert(0, str(ROOT / "tools"))
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


class ManifestRowsTest(unittest.TestCase):
    def test_rows_are_exact(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        for card, expected in EXPECTED_ROWS.items():
            rows = [s for s in scripts if s.get("cardId") == card]
            self.assertEqual(len(rows), 1, card)
            self.assertEqual(rows[0], expected, card)

    def test_generated_steps_carry_the_picker_bits(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_DISCARD, EFFECT_WHO_OPP, (0 | EFFECT_STEP_PICK), 1, 0, 0 },", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_RETURN_TO_DECK, EFFECT_WHO_OPP, (EFFECT_ZONE_HAND | EFFECT_STEP_PICK), 1, 0, 0 },",
                      table)
        self.assertIn("{ EFFECT_SCRIPT_SK_DISCARD, EFFECT_WHO_OPP, ((0 | EFFECT_STEP_PICK) | EFFECT_STEP_PICKER_OPP), 1, 0, 0 },",
                      table)

    def test_registry_has_one_row_each(self):
        registry = _read(REGISTRY_INC)
        for card in CARDS:
            self.assertEqual(registry.count(f"    {card},"), 1, card)


class GeneratorRejectionsTest(unittest.TestCase):
    def setUp(self):
        self.gen = _load_generator()

    def _rejects(self, step: dict, fragment: str):
        entry = {"cardId": "MONSTER_REBORN", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [step]}
        with self.assertRaises(SystemExit) as ctx:
            self.gen.render_scripts_table([entry], "pg8 test")
        self.assertIn(fragment, str(ctx.exception))

    def test_picker_without_pick(self):
        self._rejects({"op": "SK_DISCARD", "who": "OPP", "count": 1, "picker": "OPP"}, "picker needs pick true")

    def test_picker_on_who_self(self):
        self._rejects({"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True, "picker": "OPP"},
                      "picker is only for who OPP")

    def test_unknown_picker_value(self):
        self._rejects({"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True, "picker": "BOTH"},
                      "picker must be SELF or OPP")

    def test_picker_on_other_ops(self):
        self._rejects({"op": "SK_SEARCH", "count": 1, "picker": "OPP"}, "unknown keys ['picker']")

    def test_opp_pick_needs_picker(self):
        self._rejects({"op": "SK_DISCARD", "who": "OPP", "count": 1, "pick": True},
                      "pick with who OPP needs picker SELF or OPP")

    def test_return_to_deck_pick_takes_no_filter(self):
        self._rejects({"op": "SK_RETURN_TO_DECK", "who": "OPP", "count": 1, "pick": True, "picker": "SELF",
                       "filter": {"card_kind": "MONSTER"}}, "pick takes no filter")


class PopupTextTest(unittest.TestCase):
    def test_popup_texts_are_the_approved_pages(self):
        cards = json.loads(_read(CARD_MANIFEST))["cards"]
        for card, text in POPUPS.items():
            entry = [c for c in cards if c.get("card_const") == card]
            self.assertEqual(len(entry), 1, card)
            self.assertEqual(entry[0]["effect_texts"]["popup_1"], text, card)


class LegacyRemovedTest(unittest.TestCase):
    def test_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_no_legacy_symbols_or_constants_in_source(self):
        roots = [ROOT / "src_custom", ROOT / "include"]
        for base in roots:
            for path in base.rglob("*"):
                if path.suffix not in (".c", ".h", ".inc") or not path.is_file():
                    continue
                text = _read(path)
                for name in LEGACY_SYMBOLS:
                    self.assertNotIn(name, text, f"{path} still names {name}")
        hooks = _read(SPELL_HOOKS)
        for card in CARDS:
            self.assertNotIn(f"case {card}:", hooks, card)
        cases = _read(DISPATCH_CASES)
        decls = _read(DISPATCH_DECLS)
        gates = _read(ACTIVATION_GATES)
        for card in CARDS:
            self.assertNotIn(f"case {card}:", cases, card)
        for name in ("EffectConfiscation", "EffectTheForcefulSentry", "EffectDelinquentDuo"):
            self.assertNotIn(name, decls)
        self.assertNotIn("CanActivateConfiscation", gates)


class RuntimeEntryPointsTest(unittest.TestCase):
    def test_picker_bit_and_helpers_exist(self):
        header = _read(SKELETON_H)
        self.assertIn("#define EFFECT_STEP_PICKER_OPP 0x40", header)
        self.assertIn("EffectSkeleton_PlayerPickOppHand", header)
        self.assertIn("EffectSkeleton_ShowOppHandResult", header)
        pick = _read(SKELETON_PICK)
        self.assertIn("SelectExchangeHandCard(handRow)", pick)
        ops = _read(SKELETON_OPS)
        for name in ("AiPickFromCandidates", "ChooseOppHandCard", "DiscardPick", "ReturnHandToDeckPick"):
            self.assertIn(name, ops, name)
        self.assertIn("case EFFECT_SCRIPT_SK_RETURN_TO_DECK:\n    if (step->a1 == EFFECT_ZONE_GRAVEYARD)", ops)  # INF5: the Graveyard return is checked first

    def test_random_discard_is_unchanged(self):
        ops = _read(SKELETON_OPS)
        self.assertIn("return DiscardRandomNoting(duelist, step->a2, run);", ops)
        self.assertIn("zone = Duel_PickRandomHandZone(", ops.split("DiscardRandomNoting(u8 duelist")[1])


class TallyNotesTriageTest(unittest.TestCase):
    def test_tally_total_matches_rows_and_drops_the_three(self):
        rows = tally_rows()
        self.assertEqual(tally_stated_total(), len(rows))
        for card in ("Confiscation", "The Forceful Sentry", "Delinquent Duo"):
            self.assertFalse(any(f"`{card}`" in r for r in rows), card)

    def test_notes_exist_for_each_card(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in CARDS:
            self.assertTrue(any(e.get("entry") == "ACTIVATE" for e in notes.get(card, [])), card)

    def test_triage_rows_are_converted_in_pg8(self):
        rows = json.loads(_read(PREGX))
        for card in CARDS:
            row = [r for r in rows if r.get("const") == card]
            self.assertEqual(len(row), 1, card)
            self.assertEqual(row[0]["status"], "CONVERTED", card)
            self.assertEqual(row[0]["batch"], "PG8", card)
            self.assertEqual(row[0]["commit"], "PG8", card)

    def test_missing_blocks_built_record(self):
        data = json.loads(_read(MISSING_BLOCKS))
        ids = [c["cardId"] for c in data["cards"]]
        for card in CARDS:
            self.assertNotIn(card, ids, card)
        built = [b for b in data["progress"]["built"] if b.get("block") == "OPP_HAND_PICK"]
        self.assertEqual(len(built), 1)
        self.assertEqual(sorted(built[0]["cards_converted"]), sorted(CARDS))

    def test_effect_doc_names_the_picker(self):
        doc = _read(EFFECT_DOC)
        self.assertIn('"picker"', doc)
        self.assertIn("EFFECT_STEP_PICKER_OPP", doc)


if __name__ == "__main__":
    unittest.main()
