"""Task GY2: GY_IGNITION (a card activates from its owner's Graveyard), SK_BANISH_SELF_FROM_GY, the generated GY row table, the
AI's Graveyard ignition, and the three converted cards: Destiny HERO - Malicious, Mezuki and Evil HERO Sinister Necrom.

Part 1 checks the manifest entries, the card texts (the once-per-turn sentence), the generated table and registry rows, and the
removed legacy files and wiring. Part 2 checks the C side: the code that keeps the rows off the field menu, the query and the
dispatch, the cost op, the viewer's flags in EWRAM, and the AI hook. Part 3 runs the generator's own check.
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
    layout_number,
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
GY_IGNITION_C = ROOT / "src_custom" / "gy_ignition.c"
GY_IGNITION_H = ROOT / "include" / "gy_ignition.h"
GY_VIEWER_C = ROOT / "src_custom" / "duel_gy_viewer.c"
AI_MAIN_C = ROOT / "src_custom" / "ai_main_hooks.c"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
DOC = ROOT / "documentation" / "effect-data-system.md"

THREE = ("DESTINY_HERO_MALICIOUS", "MEZUKI", "EVIL_HERO_SINISTER_NECROM")
LEGACY_FILES = ("src_custom/activated_effects/destiny_hero_malicious.c", "src_custom/activated_effects/mezuki.c",
                "src_custom/activated_effects/evil_hero_sinister_necrom.c")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entries(card: str, trigger: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card and s.get("trigger") == trigger]


class ManifestAndTextTests(unittest.TestCase):
    def test_each_card_has_one_gy_ignition_entry_at_the_end(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        for card in THREE:
            self.assertEqual(len(_manifest_entries(card, "GY_IGNITION")), 1, msg=card)
        # appended in this order at the end of the manifest (GY1's DARKLORD_MARIE is the entry before them); NL2 appends
        # Sangan and Witch of the Black Forest (ON_SENT_TO_GY) after them; C1a appends Giant Rat and Peten after those;
        # C1b appends Dark Magician Knight and Mobius the Frost Monarch (ON_SUMMON) last
        # SD2 appends Milus Radiant and Muka Muka (PERMANENT); TS2 appends Moister Creature and Celestia (ON_SUMMON) last
        # PG11 appends Shield and Sword, Amazoness Spellcaster, Riryoku and Copycat after the last row (Mage Power); the slice ends at Celestia
        start = script_index(scripts, THREE[0], "GY_IGNITION")
        self.assertEqual([s["cardId"] for s in scripts[start:start + 13]],
                         list(THREE) + ["SANGAN", "WITCH_OF_THE_BLACK_FOREST", "GIANT_RAT", "PETEN_THE_DARK_CLOWN",
                                        "DARK_MAGICIAN_KNIGHT", "MOBIUS_THE_FROST_MONARCH", "MILUS_RADIANT", "MUKA_MUKA",
                                        "MOISTER_CREATURE", "CELESTIA_LIGHTSWORN_ANGEL"])

    def test_cost_is_the_first_step_and_summon_filters_are_the_approved_ones(self):
        malicious = _manifest_entries("DESTINY_HERO_MALICIOUS", "GY_IGNITION")[0]
        self.assertEqual(malicious["steps"][0], {"op": "SK_BANISH_SELF_FROM_GY"})
        self.assertEqual(malicious["steps"][1],
                         {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "filter": {"card_id": "DESTINY_HERO_MALICIOUS"}})
        mezuki = _manifest_entries("MEZUKI", "GY_IGNITION")[0]
        self.assertEqual(mezuki["steps"][1]["from"], "GRAVEYARD")
        self.assertEqual(mezuki["steps"][1]["filter"], {"card_kind": "MONSTER", "type": "ZOMBIE", "except_self_name": True})
        necrom = _manifest_entries("EVIL_HERO_SINISTER_NECROM", "GY_IGNITION")[0]
        self.assertEqual(necrom["steps"][1]["from"], ["HAND", "DECK"])
        self.assertEqual(necrom["steps"][1]["filter"],
                         {"card_kind": "MONSTER", "name_contains": "Evil HERO", "except_self_name": True})

    def test_opt_is_kept_for_all_three_because_the_legacy_code_was_once_per_turn(self):
        for card in THREE:
            entry = _manifest_entries(card, "GY_IGNITION")[0]
            self.assertNotIn("opt", entry, msg=card)  # GY_IGNITION is OPT by default
        self.assertIn("You can only use this effect of Destiny HERO - Malicious once per turn.",
                      _read(CARD_MANIFEST))
        self.assertIn("You can only use this effect of Mezuki once per turn.", _read(CARD_MANIFEST))

    def test_mezuki_and_malicious_pages_carry_the_once_per_turn_sentence(self):
        cards = json.loads(_read(CARD_MANIFEST))["cards"]
        by = {c["card_const"]: c for c in cards if "card_const" in c}
        self.assertTrue(by["MEZUKI"]["description"]["pages"].endswith("You can only use this effect of Mezuki once per turn."))
        self.assertEqual(by["MEZUKI"]["effect_texts"]["popup_2"], "You can only use this effect of Mezuki once per turn.")
        self.assertTrue(by["DESTINY_HERO_MALICIOUS"]["description"]["pages"].endswith(
            "You can only use this effect of Destiny HERO - Malicious once per turn."))
        self.assertEqual(by["DESTINY_HERO_MALICIOUS"]["effect_texts"]["popup_2"],
                         "You can only use this effect of Destiny HERO - Malicious once per turn.")
        self.assertEqual(by["EVIL_HERO_SINISTER_NECROM"]["effect_texts"]["popup_2"],
                         "You can only use this effect of Evil HERO Sinister Necrom once per turn.")
        for card in THREE:
            self.assertEqual(by[card]["monsterEffect"], 0, msg=card)
            self.assertNotIn("effect_usage", by[card], msg=card)

    def test_notes_name_each_card_with_the_gy_ignition_entry(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in THREE:
            self.assertEqual([n["entry"] for n in notes[card]], ["GY_IGNITION"], msg=card)

    def test_legacy_files_and_wiring_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)
        monster_hooks = _read(MONSTER_HOOKS_C)
        for name in ("CanActivateDESTINY_HERO_MALICIOUS", "ActivateDESTINY_HERO_MALICIOUSEffect", "CanActivateMEZUKI",
                     "ActivateMEZUKIEffect", "ActivateEVIL_HERO_SINISTER_NECROMEffect"):
            self.assertNotIn(name, monster_hooks)
        gy = _read(GY_IGNITION_C)
        for name in ("CanActivateDestinyHeroMaliciousGy", "CanActivateMezukiGy", "CanActivateEvilHeroSinisterNecromGy"):
            self.assertNotIn(name, gy)
        # the legacy GY ignition table keeps its other rows
        for card in ("ARCANA_READING", "LEVEL_EATER", "DESTINY_HERO_DYNATAG"):
            self.assertIn(f"  {{ {card},", gy)

    def test_tally_drops_three_rows_and_the_total_is_874(self):
        tally = _read(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(len(rows), tally_stated_total(tally))
        for name in ("Destiny Hero Malicious", "Mezuki", "Evil Hero Sinister Necrom"):
            self.assertNotIn(f"| `{name}` |", tally, msg=name)

    def test_layout_49_is_the_last_entry_and_sets_the_deck_top(self):
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_DestinyHeroMalicious;", _read(LAYOUTS_H))
        self.assertIn('static const u8 sShot_Title_DestinyHeroMalicious[] APPEND_RODATA = "Destiny HERO - Malicious";',
                      _read(MECH_SCRIPTS))
        entries = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(layout_number("sScreenshotLayout_DestinyHeroMalicious", entries), 49)  # GY2: --layout 49, the last entry
        self.assertEqual(layout_number("sScreenshotLayout_DarklordMarie", entries), 48)
        layouts = _read(LAYOUTS_C)
        body = layouts[layouts.index("const struct TimedDuelLayout sScreenshotLayout_DestinyHeroMalicious"):]
        body = body[:body.index("};")]
        self.assertIn("{ DESTINY_HERO_MALICIOUS },\n    { CARD_NONE },", body)  # graveyard[0] = player's Malicious
        self.assertTrue(body.rstrip().endswith("{ DESTINY_HERO_MALICIOUS },"))  # the Deck top


class GeneratedTableTests(unittest.TestCase):
    def test_gy_ignition_row_table_lists_the_three_cards_sorted(self):
        registry = _read(REGISTRY_INC)
        match = re.search(r"static const struct EffectGyIgnitionRow sEffectGyIgnitionRows\[\][^=]*= \{(.*?)\};", registry, re.S)
        self.assertIsNotNone(match)
        rows = re.findall(r"\{ (\w+) \}", match.group(1))
        self.assertEqual(sorted(rows), sorted(THREE))
        self.assertIn("#define EFFECT_GY_IGNITION_ROW_COUNT 3", registry)
        ids = {card: int(re.search(rf"#define {card}\s+0x([0-9A-Fa-f]+)", _read(ROOT / "include" / "constants" / "card_ids.h")).group(1), 16)
               for card in THREE}
        self.assertEqual(rows, sorted(rows, key=lambda c: ids[c]))

    def test_registry_rows_use_the_gy_ignition_code_and_the_gate(self):
        registry = _read(REGISTRY_INC)
        for card in THREE:
            i = registry.index(f"    {card},\n    EFFECT_KIND_ACTIVATED,")
            row = registry[i:registry.index("},", i)]
            self.assertIn("EFFECT_TYPE_ACTIVATE,\n    EFFECT_CODE_GY_IGNITION,", row, msg=card)
            self.assertIn("EFFECT_FLAG_OPT,", row, msg=card)
            self.assertIn("EffectCond_SkeletonGate,", row, msg=card)
            self.assertNotIn("EFFECT_CODE_ACTIVATE", row, msg=card)

    def test_op_enum_appends_sk_banish_self_from_gy_last(self):
        names = [line.strip().rstrip(",") for line in _read(EFFECT_SCRIPTS_H).split("\n")
                 if line.strip().startswith("EFFECT_SCRIPT_SK_")]
        assert_in_order(names, ["EFFECT_SCRIPT_SK_SWAP_CONTROL", "EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY",
                               "EFFECT_SCRIPT_SK_STAT_DELTA"])  # SK_STAT_DELTA is appended after SK_BANISH_SELF_FROM_GY


class CSideTests(unittest.TestCase):
    def test_gy_ignition_code_is_separate_from_activate_and_kept_off_the_field_menu(self):
        header = _read(EFFECT_H)
        self.assertIn("#define EFFECT_CODE_GY_IGNITION 0xFE", header)
        effect_c = _read(EFFECT_C)
        query = effect_c[effect_c.index("u8 Effect_QueryShouldActivateAt(u16 cardId, u8 kind, struct DuelCard *zone)"):]
        query = query[:query.index("u8 Effect_HasManualTrap")]
        self.assertIn("e->code != EFFECT_CODE_ACTIVATE", query)
        has_kind = effect_c[effect_c.index("u8 Effect_HasCardKind(u16 cardId, u8 kind)"):]
        has_kind = has_kind[:has_kind.index("u8 Effect_TryActivate(")]
        self.assertIn("EFFECT_CODE_GY_IGNITION", has_kind)

    def test_query_and_dispatch_check_the_copy_and_use_the_gy_context(self):
        effect_c = _read(EFFECT_C)
        self.assertIn("u8 Effect_QueryGyIgnition(u16 cardId, u8 fixedDuelist, u8 gyIndex)", effect_c)
        self.assertIn("u8 Effect_TryActivateGyIgnition(u16 cardId, u8 fixedDuelist, u8 gyIndex)", effect_c)
        self.assertIn("if (!GyIgnitionCopyIsAt(cardId, fixedDuelist, gyIndex))", effect_c)
        self.assertIn("ctx->gyFixed = fixedDuelist;", effect_c)
        self.assertIn("ctx->gyIndex = gyIndex;", effect_c)
        self.assertIn("return EFFECT_DISPATCH_HANDLED;", effect_c[effect_c.index("u8 Effect_TryActivateGyIgnition"):])

    def test_cost_op_gate_and_run_check_the_position_and_the_blockers(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("static u8 OwnerAtGraveyardIndex(const struct EffectRunCtx *run)", ops)
        self.assertIn("static u8 GraveyardBanishBlocked(void)", ops)
        self.assertIn("Necrovalley_BlocksGraveyardBanish() || GravekeepersInscription_BlocksGraveyardBanish()", ops)
        run = ops[ops.index("static enum DuelActionResult BanishSelfFromGraveyard"):]
        run = run[:run.index("\n}\n")]
        self.assertIn("if (gAiSimInBatch)", run)
        self.assertIn("Duel_BanishGraveyardAtFixed(run->gyFixed, run->gyIndex)", run)
        self.assertIn("case EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY:\n    /* The gate", ops)
        self.assertIn("|| op == EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY || op == EFFECT_SCRIPT_SK_STAT_DELTA\n      || op == EFFECT_SCRIPT_SK_STAT_COPY || op == EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON\n      || op == EFFECT_SCRIPT_SK_DISCARD_SELF || op == EFFECT_SCRIPT_SK_END_BATTLE_PHASE\n      || op == EFFECT_SCRIPT_SK_WIN_COUNTDOWN || op == EFFECT_SCRIPT_SK_SET_FROM_HAND\n      || op == EFFECT_SCRIPT_SK_HAND_EXCHANGE || op == EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK\n      || op == EFFECT_SCRIPT_SK_ROLL_DIE || op == EFFECT_SCRIPT_SK_DICE_DUEL || op == EFFECT_SCRIPT_SK_TIMED_LOCK)", ops)  # IsSkeletonOp (PG15 appends SK_DISCARD_SELF)
        self.assertIn("|| op == EFFECT_SCRIPT_SK_RETURN_TO_DECK || op == EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY\n      || op == EFFECT_SCRIPT_SK_DISCARD_SELF || op == EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY\n      || op == EFFECT_SCRIPT_SK_SEND_ALL_TO_GY || op == EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY;", ops)  # PG42

    def test_gy_ignition_wrapper_falls_back_to_the_rows_and_has_the_ai_entry(self):
        gy = _read(GY_IGNITION_C)
        self.assertIn("if (entry == NULL)\n    return TryGyIgnitionRowAt(fixedDuelist, cardId);", gy)
        self.assertIn("Effect_TryActivateGyIgnition(cardId, fixedDuelist, i) == EFFECT_DISPATCH_HANDLED", gy)
        self.assertIn("u8 GyIgnition_AiTryOne(void)", gy)
        self.assertIn("u8 GyIgnition_AiTryOne(void);", _read(GY_IGNITION_H))

    def test_viewer_flags_are_in_ewram_not_append_data(self):
        viewer = _read(GY_VIEWER_C)
        self.assertNotRegex(viewer, r"static u8 \w+ APPEND_DATA")
        self.assertIn("extern u8 gViewerAllowGyIgnition;", viewer)
        self.assertIn("extern u8 gViewerFixedDuelist;", viewer)
        ram = _read(RAM_EWRAM)
        self.assertIn("_kernel_malloc_ewram gViewerAllowGyIgnition, 1", ram)
        self.assertIn("_kernel_malloc_ewram gViewerFixedDuelist, 1", ram)

    def test_ai_main_runs_one_graveyard_ignition_per_decision_step_before_the_simulation(self):
        ai = _read(AI_MAIN_C)
        self.assertIn('#include "gy_ignition.h"', ai)
        loop = ai[ai.index("  while (IsDuelOver() != TRUE) {"):]
        loop = loop[:loop.index("ResolveYubelEndPhaseEffectsAtTurnEnd")]
        self.assertLess(loop.index("GyIgnition_AiTryOne()"), loop.index("AiSimulateAllCandidateActions();"))
        self.assertIn("AiRefreshAfterGyIgnition();\n      continue;", loop)

    def test_the_gy_ignition_doc_section_exists(self):
        doc = _read(DOC)
        self.assertIn("#### Graveyard ignition", doc)
        self.assertIn("| `GY_IGNITION` |", doc)
        self.assertIn("| `SK_BANISH_SELF_FROM_GY` |", doc)


class GeneratorTests(unittest.TestCase):
    def test_skeleton_sample_check_passes_and_covers_the_gy_ignition_rules(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=ROOT,
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stderr)
        self.assertIn("gy ignition rules ok (7 rejections)", result.stdout)


if __name__ == "__main__":
    unittest.main()
