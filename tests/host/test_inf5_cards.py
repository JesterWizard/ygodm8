"""INF5 host checks: the two new engine blocks (SK_SET_FROM_DECK, and SK_RETURN_TO_DECK zone GRAVEYARD), the Pot of Avarice
conversion, and the deferred cards (Rinyan, Arcana Force XIX, Bond Between Teacher and Student, both Dark Magicians) kept as they
were. No count or end-position pins: the emulator layouts 447 and 448 carry the Pot proof."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
ENUM_H = ROOT / "include" / "effect_scripts.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card):
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s["cardId"] == card]


class EnumAndDispatch(unittest.TestCase):
    def test_set_from_deck_is_appended_after_send_from_deck(self):
        header = _read(ENUM_H)
        self.assertRegex(header, re.compile(
            r"EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};", re.S))

    def test_generator_maps_the_op_and_checks_it(self):
        gen = _read(GENERATOR)
        self.assertIn('"SK_SET_FROM_DECK": "EFFECT_SCRIPT_SK_SET_FROM_DECK"', gen)
        self.assertIn('"SK_SET_FROM_DECK": {"keys": {"filter", "optional_step"}, "required": {"filter"}, "filter": True}', gen)
        self.assertIn("def _set_from_deck_args(", gen)
        self.assertIn('"zones": {"HAND", "MONSTERS", "GRAVEYARD"}', gen)
        self.assertIn("RETURN_GY_PICK_MAX = 5", gen)

    def test_runtime_has_gate_run_and_is_skeleton_op(self):
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_SET_FROM_DECK:\n    return SetFromDeckGateHolds(controller, &plain, run);", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_SET_FROM_DECK:\n    return SetFromDeck(step, run);", ops)
        self.assertIn("if (op == EFFECT_SCRIPT_SK_SET_FROM_DECK)\n    return TRUE;", ops)

    def test_set_from_deck_takes_spell_or_trap_and_empty_backrow(self):
        ops = _read(OPS_C)
        body = re.search(r"static enum DuelActionResult SetFromDeck\(.*?\n\}\n", ops, re.S)
        self.assertIsNotNone(body)
        text = body.group(0)
        self.assertIn("FirstEmptyZoneInRow(gTurnZones[SetFromDeckBackrowRow(controller)])", text)
        self.assertIn("Duel_RemoveDeckCardAt(controller, (u8)pick, FALSE)", text)
        self.assertIn("Duel_ShuffleDeckFromDrawn(controller);", text)
        self.assertIn("zone->isFaceUp = FALSE;", text)
        matches = re.search(r"static u8 SetFromDeckMatches\(.*?\n\}\n", ops, re.S).group(0)
        self.assertIn("TYPE_GROUP_SPELL", matches)
        self.assertIn("TYPE_GROUP_TRAP", matches)

    def test_graveyard_return_is_pick_only_and_exact(self):
        ops = _read(OPS_C)
        self.assertIn("if (step->a1 == EFFECT_ZONE_GRAVEYARD)\n      return wantsPick ? ReturnGraveyardToDeckPicked(step, run, askPlayer) : DUEL_ACTION_INVALID;", ops)
        self.assertIn("if (plain.a1 == EFFECT_ZONE_GRAVEYARD) {", ops)
        self.assertIn("return plain.a0 == EFFECT_WHO_SELF && CountZonesFor(", ops)
        body = re.search(r"static enum DuelActionResult ReturnGraveyardToDeckPicked\(.*?\n\}\n", ops, re.S).group(0)
        self.assertIn("GraveyardExpand_RemoveAtTurn(controller, (u8)chosen[i])", body)
        self.assertIn("PutCardOnTopOfDeck(controller, cardId);", body)
        self.assertIn("if (n < want)\n    return DUEL_ACTION_NO_TARGET;", body)

    def test_necrovalley_refuses_the_graveyard_return_at_precheck(self):
        ops = _read(OPS_C)
        self.assertIn("if (Necrovalley_BlocksGraveyardMove())\n        return FALSE;", ops)

    def test_ai_pick_is_lowest_atk(self):
        ops = _read(OPS_C)
        body = re.search(r"static s16 AiLeastValuableGraveyardIndex\(.*?\n\}\n", ops, re.S).group(0)
        self.assertIn("SetCardInfo(cardId);", body)
        self.assertIn("key = gCardInfo.atk;", body)
        self.assertIn("if (best < 0 || key < bestKey)", body)


class PotOfAvarice(unittest.TestCase):
    def test_row_is_the_approved_shape(self):
        rows = _rows("POT_OF_AVARICE")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["kind"], "SPELL")
        self.assertEqual(rows[0]["trigger"], "ACTIVATE")
        self.assertEqual(rows[0]["steps"], [
            {"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "GRAVEYARD", "count": 5, "pick": True,
             "filter": {"card_kind": "MONSTER"}},
            {"op": "SK_DRAW", "who": "SELF", "count": 2},
        ])

    def test_generated_steps_encode_the_graveyard_pick(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_RETURN_TO_DECK, EFFECT_WHO_SELF, (EFFECT_ZONE_GRAVEYARD | EFFECT_STEP_PICK), 5, 0, 1 },",
                      table)
        self.assertIn("{ EFFECT_SCRIPT_SK_DRAW, EFFECT_WHO_SELF, 0, 2, 0, 0 },", table)


class DeferredCardsUnchanged(unittest.TestCase):
    """The deferred cards have no skeleton row: their legacy stays until the owner decides (INF5 IMPORTANT RULE)."""

    def test_deferred_cards_have_no_rows(self):
        # DT1: RINYAN_LIGHTSWORN_ROGUE is converted (removed from this list; its legacy file is deleted).
        # DT2: BOND_BETWEEN_TEACHER_AND_STUDENT is converted (removed from this list; its legacy file is deleted).
        # DT5: ARCANA_FORCE_XIX_THE_SUN is converted (removed from this list; its legacy file is deleted; two rows now).
        # DT7: both Dark Magician the Magician of Black Magic cards are converted (removed from this list; the legacy files are
        # deleted; two rows each now, so these rows are no longer empty).
        for card in ("DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_CHAOS", "DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_MAGIC"):
            self.assertEqual(len(_rows(card)), 2, card)

    def test_deferred_legacy_files_still_present(self):
        # DT7: both legacy files are deleted (the cards are converted); the test now asserts they are gone.
        for rel in ("src_custom/activated_effects/dark_magician_the_magician_of_black_chaos.c",
                    "src_custom/activated_effects/dark_magician_the_magician_of_black_magic.c"):
            self.assertFalse((ROOT / rel).is_file(), rel)


class Documentation(unittest.TestCase):
    def test_inf5_section_and_op_row(self):
        doc = _read(EFFECT_DOC)
        self.assertIn("## INF5 (Pot of Avarice; two engine blocks)", doc)
        self.assertIn("`SK_SET_FROM_DECK` (INF5)", doc)
        self.assertIn("`ReturnGraveyardToDeckPicked`", doc)


if __name__ == "__main__":
    unittest.main()
