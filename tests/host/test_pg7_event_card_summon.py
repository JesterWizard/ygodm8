#!/usr/bin/env python3
"""PG7: SK_SPECIAL_SUMMON event_card summons the ON_BATTLE_DESTROYS event's card (the battle loser) from its owner's
Graveyard, and Ghost Knight of Jackal and Goyo Guardian run from it; their legacy battle-finish hooks are gone.

Checks: the two manifest rows; the generated event_card step rows; the registry rows (optional, ON_BATTLE_DESTROY); the
popup texts; the runtime gate (top Graveyard entry only, one summon, the send happens before the event); the legacy files,
symbols and RAM entries; the notes, tally and progress records.

Totals and end-relative positions are not pinned (see tests/host/layout_helpers.py).
"""

from __future__ import annotations

import json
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
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
BATTLE_HOOKS = ROOT / "src_custom" / "battle_damage_hooks.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
PREGX = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"

JACKAL_PAGES = ("You can Special Summon an opponent's monster that is destroyed and sent to the Graveyard by this card as a "
                "result of battle to your side of the field in face-up Defense Position.")
GOYO_PAGES = ("1 EARTH Tuner + 1 or more non-Tuner monsters When this card destroys an opponent's monster by battle and sends "
              "it to the Graveyard: You can Special Summon that monster to your field in Defense Position.")
GOYO_EFFECT = ("When this card destroys an opponent's monster by battle and sends it to the Graveyard: You can Special Summon "
               "that monster to your field in Defense Position.")

EVENT_CARD_STEP = {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "to_who": "SELF",
                   "position": "DEFENSE", "event_card": True}
ROW_CARDS = ("GHOST_KNIGHT_OF_JACKAL", "GOYO_GUARDIAN")
LEGACY_FILES = (
    "src_custom/battle_effects/ghost_knight_of_jackal.c",
    "src_custom/permanent_effects/goyo_guardian.c",
    "include/ghost_knight_of_jackal.h",
    "include/goyo_guardian.h",
)
# The legacy functions, pending globals and headers. The PG7 debug layouts (sScreenshotLayout_GhostKnightOfJackal) are
# not legacy, so the names below are the legacy ones only.
LEGACY_SYMBOLS = (
    "ApplyGhostKnightOfJackal", "ResolveGhostKnightOfJackal", "ClearGhostKnightOfJackal",
    "ApplyGoyoGuardian", "ResolveGoyoGuardian", "ClearGoyoGuardian",
    "ghost_knight_of_jackal.h", "goyo_guardian.h",
    "GHOST_KNIGHT_OF_JACKAL_PENDING", "GOYO_GUARDIAN_PENDING", "gGhostKnightOfJackalPending", "gGoyoGuardianPending",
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


def _card(const: str) -> dict:
    data = json.loads(_read(CARD_MANIFEST))
    cards = data["cards"] if isinstance(data, dict) and "cards" in data else data
    return next(c for c in cards if c.get("card_const") == const)


class EventCardSummonManifestTests(unittest.TestCase):
    def test_manifest_rows(self):
        for card in ROW_CARDS:
            with self.subTest(card=card):
                rows = _rows(card)
                self.assertEqual(len(rows), 1)
                row = rows[0]
                self.assertEqual(row["trigger"], "ON_BATTLE_DESTROYS")
                self.assertIs(row.get("optional"), True)
                self.assertNotIn("opt", row)
                self.assertEqual(row["steps"], [EVENT_CARD_STEP])
                self.assertNotIn("count", row["steps"][0])
                self.assertNotIn("filter", row["steps"][0])

    def test_generated_steps_carry_the_marker(self):
        for name in ("GHOST_KNIGHT_OF_JACKAL", "GOYO_GUARDIAN"):
            with self.subTest(name=name):
                block = _steps_block(name)
                self.assertIn("EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_GRAVEYARD, "
                              "EFFECT_COUNT_EVENT_CARD, (EFFECT_WHO_OPP | (EFFECT_SUMMON_POS_DEFENSE << "
                              "EFFECT_SUMMON_POS_SHIFT)), 0 },", block)

    def test_registry_rows_are_optional_battle_destroys(self):
        for card in ROW_CARDS:
            with self.subTest(card=card):
                row = _registry_row(card)
                self.assertIn("EFFECT_EVENT_ON_BATTLE_DESTROYS,", row)
                self.assertIn("EffectCond_SkelBattleDestroys,", row)
                self.assertIn("EFFECT_FLAG_OPTIONAL,", row)
                self.assertNotIn("EFFECT_FLAG_OPT,", row)

    def test_popup_texts(self):
        jackal = _card("GHOST_KNIGHT_OF_JACKAL")
        self.assertEqual(jackal["description"]["pages"], JACKAL_PAGES)
        self.assertEqual(jackal["effect_texts"], {"popup_1": JACKAL_PAGES})
        goyo = _card("GOYO_GUARDIAN")
        self.assertEqual(goyo["description"]["pages"], GOYO_PAGES)
        self.assertEqual(goyo["effect_texts"], {"popup_1": GOYO_EFFECT})

    def test_notes_cover_both_cards(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in ROW_CARDS:
            with self.subTest(card=card):
                self.assertEqual(notes[card][-1]["entry"], "ON_BATTLE_DESTROYS")
                self.assertIn("PG7", notes[card][-1]["note"])


class EventCardSummonRuntimeTests(unittest.TestCase):
    def test_marker_is_defined_in_the_header(self):
        self.assertIn("#define EFFECT_COUNT_EVENT_CARD 0", _read(SKELETON_H))

    def test_gate_and_summon_take_only_the_top_entry(self):
        ops = _read(SKELETON_OPS)
        start = ops.index("static s16 EventCardGraveyardIndex(")
        body = ops[start:ops.index("\n}\n", start)]
        self.assertIn("GraveyardExpand_GetCardAt(fixedDuelist, count - 1) != cardId", body)
        self.assertIn("run->eventParam", body)
        self.assertIn("SlotMatches(cardId, NULL, filter, run, SK_FLAG_SUMMONABLE)", body)
        summon_start = ops.index("static enum DuelActionResult SpecialSummonEventCard(")
        summon = ops[summon_start:ops.index("\n}\n", summon_start)]
        self.assertIn("GraveyardExpand_RemoveAtTurn(fromTurn, (u8)index)", summon)
        self.assertIn("GraveyardExpand_PushTurn(fromTurn, cardId)", summon)
        self.assertEqual(summon.count("Duel_SpecialSummonMonsterId("), 1)

    def test_special_summon_branches_before_the_count(self):
        ops = _read(SKELETON_OPS)
        fn = ops.index("static enum DuelActionResult SpecialSummonFrom(")
        branch = ops.index("if (step->a2 == EFFECT_COUNT_EVENT_CARD) {", fn)
        count_check = ops.index("if (!CountLimit(step->a2, &limit))", fn)
        self.assertLess(branch, count_check)

    def test_battle_send_comes_before_the_event(self):
        # The event_card gate needs the loser on top of its Graveyard: the send must precede ON_BATTLE_DESTROYS.
        hooks = _read(BATTLE_HOOKS)
        for send, emit in (("ClearZoneAndSendMonToGraveyard2(zone, 0);", "EmitBattleDestroysFor(DUEL_OPPONENT"),
                           ("ClearZoneAndSendMonToGraveyard2(zone, 1);", "EmitBattleDestroysFor(DUEL_PLAYER")):
            with self.subTest(send=send):
                self.assertLess(hooks.index(send), hooks.index(emit))


class EventCardSummonLegacyTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_no_legacy_symbols_in_effect_code(self):
        for folder in ("src_custom", "include"):
            for path in (ROOT / folder).rglob("*"):
                if path.suffix not in (".c", ".h") or "generated" in path.parts or path.name.endswith("_generated.c"):
                    continue
                text = _read(path)
                for symbol in LEGACY_SYMBOLS:
                    self.assertNotIn(symbol, text, f"{path.relative_to(ROOT)} still names {symbol}")

    def test_pending_ram_entries_are_gone(self):
        ram = _read(RAM_MAP)
        self.assertNotIn("gGhostKnightOfJackalPending", ram)
        self.assertNotIn("gGoyoGuardianPending", ram)


class EventCardSummonRecordTests(unittest.TestCase):
    def test_tally_rows_and_total_agree(self):
        rows = tally_rows()
        self.assertEqual(tally_stated_total(), len(rows))
        text = _read(TALLY_MD)
        self.assertNotIn("`Goyo Guardian`", text)
        self.assertNotIn("`Ghost Knight of Jackal`", text)

    def test_missing_blocks_records_the_built_block(self):
        progress = json.loads(_read(MISSING_BLOCKS))["progress"]
        built = [b for b in progress["built"] if b.get("block") == "SS_LAST_CARD"]
        self.assertEqual(len(built), 1)
        self.assertEqual(built[0]["commit"], "PG7")
        self.assertEqual(set(built[0]["cards_converted"]), set(ROW_CARDS))
        self.assertTrue(any(c.get("commit") == "PG7" for c in progress["converted"]))
        cards = json.loads(_read(MISSING_BLOCKS))["cards"]
        self.assertFalse(any(c.get("cardId") in ROW_CARDS for c in cards))

    def test_pregx_triage_row_is_converted(self):
        rows = [r for r in json.loads(_read(PREGX)) if r.get("const") == "GHOST_KNIGHT_OF_JACKAL"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["status"], "CONVERTED")
        self.assertEqual(rows[0]["batch"], "PG7")
        self.assertEqual(rows[0]["commit"], "PG7")
        self.assertIsNone(rows[0]["missing"])


if __name__ == "__main__":
    unittest.main()
