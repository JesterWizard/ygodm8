"""Task PG15: HAND_IGNITION (a monster's effect activated from its owner's hand), SK_DISCARD_SELF, the generated hand row table,
the player's hand path and the AI's hand entry, and the converted card: Warrior of Atlantis.

Part 1 checks the manifest entry, the approved text, the notes, the legacy file and wiring that are gone, the tally and the
research files. Part 2 checks the C side: the code that keeps the rows off the field menu, the query and the dispatch, the cost
op, the player's A press and the AI hook. Part 3 runs the generator's own check. The layouts for the emulator runs are checked
by name only.
"""

from __future__ import annotations

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
    script_index,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
HAND_IGNITION_C = ROOT / "src_custom" / "hand_ignition.c"
HAND_IGNITION_H = ROOT / "include" / "hand_ignition.h"
AI_MAIN_C = ROOT / "src_custom" / "ai_main_hooks.c"
HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TIMED_DUEL_C = ROOT / "src_custom" / "timed_duel.c"
TIMED_DUEL_H = ROOT / "include" / "timed_duel.h"
DOC = ROOT / "documentation" / "effect-data-system.md"
PREGX = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
LEGACY_FILE = ROOT / "src_custom" / "activated_effects" / "warrior_of_atlantis.c"
CARD = "WARRIOR_OF_ATLANTIS"
APPROVED_TEXT = "You can discard this card to the Graveyard; add 1 A Legendary Ocean from your Deck to your hand."


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _hand_entries(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card and s.get("trigger") == "HAND_IGNITION"]


class ManifestAndTextTests(unittest.TestCase):
    def test_one_hand_ignition_entry_with_the_discard_cost_and_the_search(self):
        entries = _hand_entries(CARD)
        self.assertEqual(len(entries), 1)
        entry = entries[0]
        self.assertEqual(entry["steps"][0], {"op": "SK_DISCARD_SELF"})
        self.assertEqual(entry["steps"][1], {"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "A_LEGENDARY_OCEAN"}})
        self.assertEqual(len(entry["steps"]), 2)

    def test_opt_is_off_because_the_text_has_no_once_per_turn_sentence(self):
        entry = _hand_entries(CARD)[0]
        self.assertIs(entry.get("opt"), False)
        self.assertNotIn("once per turn", APPROVED_TEXT.lower())

    def test_popup_1_is_the_approved_text_and_the_pages_match(self):
        cards = json.loads(_read(CARD_MANIFEST))["cards"]
        by = {c["card_const"]: c for c in cards if "card_const" in c}
        self.assertEqual(by[CARD]["effect_texts"]["popup_1"], APPROVED_TEXT)
        self.assertEqual(by[CARD]["description"]["pages"], APPROVED_TEXT)
        self.assertEqual(by[CARD]["monsterEffect"], 0)

    def test_notes_name_the_card_with_the_hand_entry(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes[CARD]], ["HAND_IGNITION"])

    def test_the_entry_sits_in_the_manifest_scripts_array(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        self.assertIsNotNone(script_index(scripts, CARD, "HAND_IGNITION"))


class LegacyRemovedTests(unittest.TestCase):
    def test_legacy_file_and_hooks_are_gone(self):
        self.assertFalse(LEGACY_FILE.exists())
        for path in (HOOKS_C, MONSTER_HOOKS_C, AI_MAIN_C):
            text = _read(path)
            self.assertNotIn("WARRIOR_OF_ATLANTIS", text, msg=path.name)
            self.assertNotIn("WARRIOR_OF_ATLANTISFromHand", text, msg=path.name)
            self.assertNotIn("ActivateWARRIOR_OF_ATLANTISEffect", text, msg=path.name)

    def test_tally_drops_the_row_and_the_total_matches_the_rows(self):
        tally = _read(TALLY_MD)
        self.assertNotIn("| `Warrior Of Atlantis` |", tally)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))

    def test_research_files_mark_the_card_converted(self):
        pregx = json.loads(_read(PREGX))
        row = next(r for r in pregx if r.get("const") == CARD)
        self.assertEqual(row["status"], "CONVERTED")
        self.assertEqual(row["batch"], "PG15")
        missing = json.loads(_read(MISSING))
        self.assertFalse(any(c.get("cardId") == CARD for c in missing["cards"]))
        built = [b for b in missing["progress"]["built"] if b.get("block") == "HAND_ACTIVATE"]
        self.assertEqual(len(built), 1)
        self.assertEqual(built[0]["cards_converted"], [CARD])
        note = built[0]["note"]
        for other in ("CHARM_OF_SHABTI", "GRAVEKEEPERS_WATCHER", "DIVINE_SERPENT_GEH"):
            self.assertIn(other, note)


class GeneratedTableTests(unittest.TestCase):
    def test_hand_ignition_row_table_lists_the_card(self):
        registry = _read(REGISTRY_INC)
        match = re.search(r"static const struct EffectHandIgnitionRow sEffectHandIgnitionRows\[\][^=]*= \{(.*?)\};", registry, re.S)
        self.assertIsNotNone(match)
        # PG30: Charm of Shabti is a HAND_IGNITION entry too (its hand discard and timed grant).
        # E1 adds Hecatrice and Gravekeeper's Commandant (HAND_IGNITION rows).
        self.assertEqual(re.findall(r"\{ (\w+) \}", match.group(1)),
                         ["ELEMENTAL_HERO_BUBBLEMAN", "ELEMENTAL_HERO_CAPTAIN_GOLD", "HECATRICE", "KING_OF_THE_SWAMP",
                          "DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_MAGIC", "EVIL_HERO_ADUSTED_GOLD", "HARPIE_QUEEN",
                          "ARCANA_FORCE_XIX_THE_SUN", "ANCIENT_GEAR", "DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_CHAOS", "TURBO_BOOSTER", CARD, "CHARM_OF_SHABTI", "GRAVEKEEPERS_COMMANDANT", "ZERADIAS_HERALD_OF_HEAVEN"])  # DT8a converts Turbo Booster (HAND_IGNITION Special Summon). DT7 adds both Dark Magician the Magician of Black Magic cards (HAND_IGNITION Special Summon). DT5 adds Arcana Force XIX (sorted by card id)  # INF19 adds Bubbleman (HAND_IGNITION Special Summon, first in the generated order); INF9 adds Captain Gold (HAND_IGNITION search); INF10 adds Adusted Gold; INF18 adds Zeradias, Harpie Queen, King of the Swamp and Ancient Gear
        self.assertRegex(registry, r"#define EFFECT_HAND_IGNITION_ROW_COUNT \d+")

    def test_registry_row_uses_the_hand_ignition_code_and_the_gate(self):
        registry = _read(REGISTRY_INC)
        i = registry.index(f"    {CARD},\n    EFFECT_KIND_ACTIVATED,")
        row = registry[i:registry.index("},", i)]
        self.assertIn("EFFECT_TYPE_ACTIVATE,\n    EFFECT_CODE_HAND_IGNITION,", row)
        self.assertIn("EffectCond_SkeletonGate,", row)
        self.assertNotIn("EFFECT_FLAG_OPT", row)
        self.assertNotIn("EFFECT_CODE_ACTIVATE", row)

    def test_op_enum_appends_sk_discard_self_after_extra_normal_summon(self):
        names = [line.strip().rstrip(",") for line in _read(EFFECT_SCRIPTS_H).split("\n")
                 if line.strip().startswith("EFFECT_SCRIPT_SK_")]
        assert_in_order(names, ["EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY", "EFFECT_SCRIPT_SK_STAT_DELTA",
                                "EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON", "EFFECT_SCRIPT_SK_DISCARD_SELF"])


class CSideTests(unittest.TestCase):
    def test_hand_ignition_code_is_separate_and_kept_off_the_field_menu(self):
        self.assertIn("#define EFFECT_CODE_HAND_IGNITION 0xFD", _read(EFFECT_H))
        effect_c = _read(EFFECT_C)
        query = effect_c[effect_c.index("u8 Effect_QueryShouldActivateAt(u16 cardId, u8 kind, struct DuelCard *zone)"):]
        query = query[:query.index("u8 Effect_HasManualTrap")]
        self.assertIn("e->code != EFFECT_CODE_ACTIVATE", query)
        has_kind = effect_c[effect_c.index("u8 Effect_HasCardKind(u16 cardId, u8 kind)"):]
        has_kind = has_kind[:has_kind.index("u8 Effect_TryActivate(")]
        self.assertIn("EFFECT_CODE_HAND_IGNITION", has_kind)

    def test_query_and_dispatch_use_the_hand_zone_as_the_context_zone(self):
        effect_c = _read(EFFECT_C)
        self.assertIn("u8 Effect_QueryHandIgnition(u16 cardId, struct DuelCard *handZone)", effect_c)
        self.assertIn("u8 Effect_TryActivateHandIgnition(u16 cardId, struct DuelCard *handZone)", effect_c)
        self.assertIn("if (!HandZoneIsActiveHandCopy(cardId, handZone))", effect_c)
        self.assertIn("ctx->zone = handZone;", effect_c)
        dispatch = effect_c[effect_c.index("u8 Effect_TryActivateHandIgnition"):]
        self.assertIn("return EFFECT_DISPATCH_HANDLED;", dispatch)

    def test_cost_op_gate_and_run(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("static u8 SourceInHand(const struct EffectRunCtx *run)", ops)
        run = ops[ops.index("static enum DuelActionResult DiscardSelfFromHand"):]
        run = run[:run.index("\n}\n")]
        self.assertIn("if (!SourceInHand(run))", run)
        self.assertIn("if (gAiSimInBatch)", run)
        self.assertIn("EFFECT_EVENT_SENT_BY_EFFECT", run)
        self.assertIn("ClearZoneAndSendMonToGraveyard(run->source, run->controller);", run)
        self.assertIn("case EFFECT_SCRIPT_SK_DISCARD_SELF:\n    /* The gate of a HAND_IGNITION entry", ops)
        self.assertIn("op == EFFECT_SCRIPT_SK_DISCARD_SELF", ops)  # IsSkeletonOp
        self.assertIn("case EFFECT_SCRIPT_SK_DISCARD_SELF:\n    return DiscardSelfFromHand(run);", ops)

    def test_hand_ignition_module_has_the_player_and_ai_entries(self):
        module = _read(HAND_IGNITION_C)
        self.assertIn("u8 HandIgnition_TryAt(struct DuelCard *handZone)", module)
        self.assertIn("u8 HandIgnition_AiTryOne(void)", module)
        self.assertIn("if (gAiSimInBatch)", module)
        self.assertIn("Effect_QueryHandIgnition(cardId, handZone) != EFFECT_SHOULD_YES", module)
        self.assertIn("Effect_TryActivateHandIgnition(cardId, handZone) == EFFECT_DISPATCH_HANDLED", module)
        header = _read(HAND_IGNITION_H)
        self.assertIn("u8 HandIgnition_TryAt(struct DuelCard *handZone);", header)
        self.assertIn("u8 HandIgnition_AiTryOne(void);", header)

    def test_player_hand_path_offers_the_hand_row_before_the_summon_branches(self):
        hooks = _read(HOOKS_C)
        self.assertIn('#include "hand_ignition.h"', hooks)
        hand = hooks[hooks.index("    case PLAYER_HAND: {"):]
        self.assertIn("} else if (HandIgnition_TryAt(handZone)) {", hand)
        self.assertLess(hand.index("HandIgnition_TryAt(handZone)"), hand.index("CardRequiresSpecialSummonOnly(handCardId)"))

    def test_ai_main_runs_the_hand_entry_after_the_graveyard_one(self):
        ai = _read(AI_MAIN_C)
        self.assertIn('#include "hand_ignition.h"', ai)
        loop = ai[ai.index("  while (IsDuelOver() != TRUE) {"):]
        loop = loop[:loop.index("ResolveYubelEndPhaseEffectsAtTurnEnd")]
        self.assertLess(loop.index("GyIgnition_AiTryOne()"), loop.index("HandIgnition_AiTryOne()"))
        self.assertLess(loop.index("HandIgnition_AiTryOne()"), loop.index("AiSimulateAllCandidateActions();"))

    def test_timed_duel_layouts_can_set_the_opponent_deck_top(self):
        self.assertIn("u16 opponentDeckTop[TIMED_DUEL_DECK_TOP_SLOTS];", _read(TIMED_DUEL_H))
        timed = _read(TIMED_DUEL_C)
        self.assertIn("TimedDuel_ApplyDeckTop(DUEL_OPPONENT, layout->opponentDeckTop);", timed)

    def test_the_hand_ignition_doc_section_and_rows_exist(self):
        doc = _read(DOC)
        self.assertIn("#### Hand ignition", doc)
        self.assertIn("| `HAND_IGNITION` |", doc)
        self.assertIn("| `SK_DISCARD_SELF` |", doc)
        self.assertIn("| `EFFECT_CODE_HAND_IGNITION` |", doc)


class LayoutTests(unittest.TestCase):
    def test_three_pg15_layouts_are_registered_with_titles(self):
        header = _read(LAYOUTS_H)
        for name in ("PG15WarriorOcean", "PG15WarriorNoOcean", "PG15WarriorOpponent"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", _read(MECH_TABLE))
            self.assertRegex(_read(MECH_SCRIPTS), rf"sShot_Title_{name}\[\] APPEND_RODATA = \"PG15 ")
        layouts = _read(LAYOUTS_C)
        self.assertIn("{ A_LEGENDARY_OCEAN, CARD_NONE, CARD_NONE },", layouts)
        self.assertIn("{ KURIBOH, A_LEGENDARY_OCEAN, CARD_NONE },", layouts)


class GeneratorTests(unittest.TestCase):
    def test_skeleton_sample_check_passes_and_covers_the_hand_ignition_rules(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=ROOT,
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stderr)
        self.assertIn("hand ignition rules ok (6 rejections)", result.stdout)


if __name__ == "__main__":
    unittest.main()
