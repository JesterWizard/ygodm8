"""PG20: five pre-GX conversions on the new hand and Deck blocks: Card Destruction, Royal Tribute, Dust Tornado, Exchange and
Painful Choice.

The tests pin structure and wiring only (manifest rows, the approved card texts, generated op names, the legacy files being
gone, the new op dispatch and its gate, the UI reuse, the layouts). They pin no counts and no end positions: the behaviour is
checked in the emulator (tools/emu_shot.py, layouts 136-141, see the PG20 report).
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
HAND_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_hand.c"
DECK_PICK_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_deck_pick.c"
PICK_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_pick.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
MAKYURA_C = ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c"
CODE_HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
SPELL_HOOKS_C = ROOT / "src_custom" / "spell_effect_hooks.c"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECHANICS_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
DOC = ROOT / "documentation" / "effect-data-system.md"

PG20_CARDS = ("CARD_DESTRUCTION", "ROYAL_TRIBUTE", "DUST_TORNADO", "EXCHANGE", "PAINFUL_CHOICE")
LEGACY_FILES = (
    "src_custom/spell_effects/card_destruction.c",
    "src_custom/spell_effects/royal_tribute.c",
    "src_custom/spell_effects/exchange.c",
    "src_custom/spell_effects/painful_choice.c",
    "src_custom/trap_effects/dust_tornado.c",
    "include/dust_tornado.h",
)
APPROVED_TEXT = {
    "CARD_DESTRUCTION": "Both players discard as many cards as possible from their hands, then each player draws the same "
                        "number of cards they discarded.",
    "ROYAL_TRIBUTE": "If you control Necrovalley: Both players discard any monsters in their hands.",
    "DUST_TORNADO": "Target 1 Spell/Trap your opponent controls; destroy that target, then you can Set 1 Spell/Trap from your hand.",
    "EXCHANGE": "Both players reveal their hands and add 1 card from each other's hand to their hand.",
    "PAINFUL_CHOICE": "Select 5 cards from your Deck and show them to your opponent. Your opponent selects 1 card among them. "
                      "Add that card to your hand and discard the remaining cards to the Graveyard.",
}
NEW_OPS = ("EFFECT_SCRIPT_SK_SET_FROM_HAND", "EFFECT_SCRIPT_SK_HAND_EXCHANGE", "EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[start:i + 1]
    raise AssertionError(f"unterminated body for {signature}")


class Pg20ManifestTests(unittest.TestCase):
    def setUp(self):
        self.scripts = {e["cardId"]: e for e in json.loads(_read(MANIFEST))["scripts"] if e["cardId"] in PG20_CARDS}

    def test_each_card_has_one_activate_entry_with_the_pg20_ops(self):
        self.assertEqual(sorted(self.scripts), sorted(PG20_CARDS))
        ops = {c: [s["op"] for s in e["steps"]] for c, e in self.scripts.items()}
        self.assertEqual(ops["CARD_DESTRUCTION"], ["SK_DISCARD", "SK_DRAW"])
        self.assertEqual(ops["ROYAL_TRIBUTE"], ["SK_REQUIRE", "SK_DISCARD"])
        self.assertEqual(ops["DUST_TORNADO"], ["SK_DESTROY", "SK_SET_FROM_HAND"])
        self.assertEqual(ops["EXCHANGE"], ["SK_HAND_EXCHANGE"])
        self.assertEqual(ops["PAINFUL_CHOICE"], ["SK_DECK_SELECT_OPP_PICK"])
        for card, entry in self.scripts.items():
            self.assertEqual(entry["trigger"], "ACTIVATE", card)

    def test_discard_all_and_prior_draw_keep_their_encodings(self):
        discard = self.scripts["CARD_DESTRUCTION"]["steps"][0]
        self.assertEqual(discard.get("who"), "BOTH")
        self.assertIs(discard.get("all"), True)
        draw = self.scripts["CARD_DESTRUCTION"]["steps"][1]
        self.assertEqual(draw.get("count"), "PRIOR")
        self.assertEqual(draw.get("who"), "BOTH")

    def test_royal_tribute_gates_on_necrovalley_and_discards_only_monsters(self):
        require, discard = self.scripts["ROYAL_TRIBUTE"]["steps"]
        self.assertEqual(require.get("card_on_field"), "NECROVALLEY")
        self.assertEqual(require.get("who"), "SELF")
        self.assertEqual(discard.get("filter"), {"card_kind": "MONSTER"})
        self.assertIs(discard.get("all"), True)

    def test_dust_tornado_is_a_manual_trap_that_destroys_then_sets(self):
        self.assertEqual(self.scripts["DUST_TORNADO"]["kind"], "TRAP")
        destroy = self.scripts["DUST_TORNADO"]["steps"][0]
        self.assertEqual((destroy.get("who"), destroy.get("zone"), destroy.get("pick")), ("OPP", "SPELL_TRAP", True))
        self.assertEqual(self.scripts["DUST_TORNADO"]["steps"][1].get("filter"), {"card_kind": "SPELL_OR_TRAP"})

    def test_painful_choice_selects_five(self):
        step = self.scripts["PAINFUL_CHOICE"]["steps"][0]
        self.assertEqual(step.get("count"), 5)


class Pg20CardDataTests(unittest.TestCase):
    def test_approved_texts_are_on_the_description_and_popup_1(self):
        cards = {c.get("card_const"): c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for const, text in APPROVED_TEXT.items():
            card = cards[const]
            self.assertEqual(card["effect_texts"]["popup_1"], text, const)
            self.assertEqual(card["description"]["pages"], text, const)


class Pg20LegacyRemovalTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_no_dispatch_or_hook_names_the_removed_cards(self):
        for path in (DISPATCH_CASES, DISPATCH_DECLS, MAKYURA_C, CODE_HOOKS_C, SPELL_HOOKS_C, DUEL_HELPERS_C):
            text = _read(path)
            for const in ("DUST_TORNADO", "EffectDustTornado", "EffectCARD_DESTRUCTION", "EffectROYAL_TRIBUTE",
                          "EffectEXCHANGE", "EffectPAINFUL_CHOICE"):
                self.assertNotIn(const, text, f"{path.name} still names {const}")

    def test_tally_has_no_rows_for_the_removed_files(self):
        tally = _read(TALLY)
        for rel in LEGACY_FILES:
            if rel.endswith(".c"):
                self.assertNotIn(f"`{rel}`", tally, rel)


class Pg20EnumAndGeneratorTests(unittest.TestCase):
    def test_new_ops_are_appended_after_win_countdown_in_order(self):
        header = _read(EFFECT_SCRIPTS_H)
        self.assertIsNotNone(re.search(
            r"EFFECT_SCRIPT_SK_WIN_COUNTDOWN,.*?EFFECT_SCRIPT_SK_SET_FROM_HAND,.*?EFFECT_SCRIPT_SK_HAND_EXCHANGE,"
            r".*?EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK\n\};", header, re.S))

    def test_generated_table_uses_the_new_ops(self):
        table = _read(TABLE_INC)
        for op in NEW_OPS:
            self.assertIn(op, table)

    def test_prior_count_struct_has_per_duelist_counts(self):
        header = _read(EFFECT_SKELETON_H)
        self.assertIn("u16 countFor[2];", header)
        self.assertIn("u16 stepMovedFor[2];", header)


class Pg20RuntimeWiringTests(unittest.TestCase):
    def test_op_list_and_gate_and_dispatch_know_the_new_ops(self):
        ops = _read(SKELETON_OPS_C)
        for op in NEW_OPS:
            self.assertIn(f"case {op}:", ops)
            self.assertIn(f"op == {op}", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_HAND_EXCHANGE:\n    /* PG20 (Exchange)", ops)

    def test_discard_all_path_and_per_duelist_prior_draw(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("EFFECT_DISCARD_ALL", ops)
        self.assertIn("static enum DuelActionResult DiscardAllFor(", ops)
        draw = _function_body(ops, "static enum DuelActionResult DrawFor(")
        self.assertIn("countFor[", draw)
        self.assertIn("EFFECT_WHO_BOTH", draw)

    def test_note_prior_moved_takes_the_duelist(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("static void NotePriorMoved(const struct EffectRunCtx *run, u8 turnDuelist)", ops)
        self.assertNotIn("NotePriorMoved(run);", ops)

    def test_new_ops_reuse_the_shared_pick_ui_and_heuristic(self):
        hand = _read(HAND_C)
        self.assertIn("EffectSkeleton_PlayerPickHandCard(", hand)
        self.assertIn("EffectSkeleton_PlayerPickOppHand(", hand)
        self.assertIn("AiPickFromCandidates(", hand)
        self.assertIn("EffectSkeleton_ShowOppHandResult()", hand)
        deck = _read(DECK_PICK_C)
        self.assertIn("DeckMenuMainPickConfirmWithLabels(", deck)
        self.assertIn("DECKMENU_SAVE();", deck)
        self.assertIn("GraveyardExpand_PushTurn(", deck)
        ops_text = _read(SKELETON_OPS_C)
        self.assertIn("struct DuelCard *AiPickFromCandidates(struct DuelCard **candidates, u8 n)\n{", ops_text)
        self.assertIn("struct DuelCard *AiPickFromCandidates(struct DuelCard **candidates, u8 n);", _read(EFFECT_SKELETON_H))

    def test_no_op_opens_a_ui_in_an_ai_simulation(self):
        for path in (HAND_C, DECK_PICK_C):
            text = _read(path)
            self.assertIn("gHideEffectText", text, path.name)

    def test_set_from_hand_and_exchange_have_no_card_specific_branch(self):
        for path in (HAND_C, DECK_PICK_C):
            text = _read(path)
            for const in PG20_CARDS:
                self.assertIsNone(re.search(rf"\b{const}\b", text), f"{path.name} names {const}")

    def test_dust_tornado_legacy_cursor_is_gone(self):
        self.assertNotIn("DUEL_CURSOR_DUST_TORNADO_TARGET", _read(CODE_HOOKS_C))
        self.assertNotIn("IsDustTornadoCard", _read(CODE_HOOKS_C))


class Pg20LayoutTests(unittest.TestCase):
    LAYOUTS = ("PG20CardDestruction", "PG20RoyalTribute", "PG20RoyalTributeNone", "PG20RoyalTributeSet", "PG20DustTornado", "PG20Exchange",
               "PG20PainfulChoice")

    def test_each_layout_is_declared_defined_titled_and_in_the_table(self):
        layouts = _read(LAYOUTS_C)
        header = _read(LAYOUTS_H)
        table = _read(MECHANICS_TABLE)
        titles = _read(MECHANICS_SCRIPTS)
        for name in self.LAYOUTS:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts, name)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", table, name)
            self.assertIn(f"static const u8 sShot_Title_{name}[]", titles, name)


class Pg20TriageTests(unittest.TestCase):
    def test_triage_rows_match_the_outcome(self):
        rows = {r["const"]: r for r in json.loads(_read(TRIAGE))}
        for const in PG20_CARDS:
            self.assertEqual(rows[const]["status"], "CONVERTED", const)
            self.assertEqual(rows[const]["batch"], "PG20", const)

    def test_missing_blocks_records_the_four_new_blocks(self):
        built = [b["block"] for b in json.loads(_read(MISSING))["progress"]["built"]]
        for block in ("SK_DISCARD_ALL", "SK_SET_FROM_HAND", "HAND_TRANSFER_PICK", "DECK_SELECT_N_OPP_PICK"):
            self.assertIn(block, built)
        cards = [c["cardId"] for c in json.loads(_read(MISSING))["cards"]]
        for const in PG20_CARDS:
            self.assertNotIn(const, cards)


class Pg20NotesAndDocsTests(unittest.TestCase):
    def test_notes_cover_the_five_cards_under_activate(self):
        notes = json.loads(_read(NOTES))["notes"]
        for const in PG20_CARDS:
            self.assertIn(const, notes)
            self.assertEqual(notes[const][0]["entry"], "ACTIVATE")

    def test_doc_names_the_new_ops_and_the_open_gate(self):
        doc = _read(DOC)
        for op in ("SK_SET_FROM_HAND", "SK_HAND_EXCHANGE", "SK_DECK_SELECT_OPP_PICK"):
            self.assertIn(f"`{op}`", doc)
        self.assertIn("#### PG20 hand and Deck blocks", doc)


if __name__ == "__main__":
    unittest.main()
