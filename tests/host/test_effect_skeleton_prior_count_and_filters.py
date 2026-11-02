"""Task S7a: SK_STAGE "amount": "PER_PRIOR_COUNT" (the cards the run's latest card-acting step moved), the filter keys
special_summoned / color / highest_atk, and five pilot cards converted to skeleton entries.

Bazoo the Soul-Eater (IGNITION: banish up to 3 monsters from the GY, then SELF_TURN stages per banished card),
White-Horned Dragon (ON_SUMMON: banish up to 5 Spells from the opponent's GY, then SELF_PERM stages per card),
Jowgen the Spiritualist (IGNITION: discard 1 at random, destroy every Special Summoned monster), Manju of the Ten Thousand
Hands (ON_SUMMON: search 1 Ritual Monster) and Bottomless Shifting Sand (a continuous Trap: flip on the opponent's turn
start, then destroy the highest-ATK face-up monsters at the start of your turn).

Part 1 checks the manifest entries, the generated rows, the removed legacy files and references, the card text, the tally and
the White-Horned Dragon screenshot layout (--layout 32). Part 2 checks the C side: the prior count (effect_skeleton.h,
effect_skeleton_ops.c, effect.c, effect_scripts.c), the highest-ATK destroy and the two filter checks, and the Special Summon
marks (effect_special_summon.c, duel_helpers.c, code_803F02C_hooks.c, code_8043EF4_hooks.c, asm/ram_map_ewram.s). Part 3 runs
the generator's own check.
"""

from __future__ import annotations

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
SPECIAL_C = ROOT / "src_custom" / "effect_system" / "effect_special_summon.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
CODE_803_HOOKS = ROOT / "src_custom" / "code_803F02C_hooks.c"
CODE_8043_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"

REMOVED_FILES = (
    "src_custom/trap_effects/bottomless_shifting_sand.c",
    "include/bottomless_shifting_sand.h",
    "src_custom/activated_effects/bazoo_the_soul_eater.c",
    "include/bazoo_the_soul_eater.h",
    "src_custom/activated_effects/white_horned_dragon.c",
    "src_custom/activated_effects/manju_of_the_ten_thousand_hands.c",
)
REMOVED_NAMES = (
    "MarkBottomlessShiftingSandJustSet", "AgeBottomlessShiftingSandSetFlags", "TryBottomlessShiftingSandTurnStart",
    "BazooTheSoulEater_ApplyDynamicZoneStats", "BazooTheSoulEater_ClearAtkBoostOnEndPhase",
    "TryWhiteHornedDragonOnMonsterPlacement", "TryManjuOfTheTenThousandHandsOnNormalSummon",
    "ActivateBAZOO_THE_SOUL_EATEREffect", "ActivateWHITE_HORNED_DRAGONEffect", "ActivateMANJU_OF_THE_TEN_THOUSAND_HANDSEffect",
)
PILOTS = ("BAZOO_THE_SOUL_EATER", "WHITE_HORNED_DRAGON", "JOWGEN_THE_SPIRITUALIST", "MANJU_OF_THE_TEN_THOUSAND_HANDS",
          "BOTTOMLESS_SHIFTING_SAND")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _scripts(card: str) -> list[dict]:
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s["cardId"] == card]


def _card(card: str) -> dict:
    for c in json.loads(_read(CARD_MANIFEST))["cards"]:
        if c.get("card_const") == card:
            return c
    raise AssertionError(f"{card} is not in the card manifest")


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    return text[start:text.index("\n}\n", start)]


class PilotManifestTests(unittest.TestCase):
    def test_bazoo_is_one_ignition_banish_then_self_turn_stage(self):
        (entry,) = _scripts("BAZOO_THE_SOUL_EATER")
        self.assertEqual(entry["trigger"], "IGNITION")
        self.assertEqual(entry["steps"], [
            {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 3, "filter": {"card_kind": "MONSTER"}},
            {"op": "SK_STAGE", "mode": "SELF_TURN", "amount": "PER_PRIOR_COUNT"},
        ])

    def test_white_horned_is_one_on_summon_banish_then_self_perm_stage(self):
        (entry,) = _scripts("WHITE_HORNED_DRAGON")
        self.assertEqual(entry["trigger"], "ON_SUMMON")
        self.assertEqual(entry["steps"], [
            {"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 5, "filter": {"card_kind": "SPELL"}},
            {"op": "SK_STAGE", "mode": "SELF_PERM", "amount": "PER_PRIOR_COUNT"},
        ])

    def test_jowgen_discards_then_destroys_special_summoned_monsters(self):
        (entry,) = _scripts("JOWGEN_THE_SPIRITUALIST")
        self.assertEqual(entry["trigger"], "IGNITION")
        self.assertIs(entry["opt"], False)  # the printed effect has no once-per-turn clause
        self.assertEqual(entry["steps"], [
            {"op": "SK_DISCARD", "who": "SELF", "count": 1},
            {"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": "ALL",
             "filter": {"card_kind": "MONSTER", "special_summoned": True}},
        ])

    def test_manju_searches_a_ritual_monster(self):
        (entry,) = _scripts("MANJU_OF_THE_TEN_THOUSAND_HANDS")
        self.assertEqual(entry["trigger"], "ON_SUMMON")
        self.assertEqual(entry["steps"], [
            {"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "MONSTER", "color": "RITUAL"}},
        ])

    def test_bottomless_is_two_trap_rows_in_needle_walls_shape(self):
        rows = _scripts("BOTTOMLESS_SHIFTING_SAND")
        self.assertEqual([r["trigger"] for r in rows], ["TRAP_ON_OPP_TURN_START", "TRAP_ON_MY_STANDBY"])
        for row in rows:
            self.assertEqual(row["kind"], "TRAP")
            self.assertIs(row["stays_on_field"], True)
        self.assertEqual(rows[0]["steps"], [])
        self.assertEqual(rows[1]["steps"], [
            {"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": "ALL",
             "filter": {"card_kind": "MONSTER", "face_up_only": True, "highest_atk": True}},
        ])

    def test_each_pilot_has_its_own_entries_and_no_others_are_duplicated(self):
        data = json.loads(_read(MANIFEST))
        ids = [s["cardId"] for s in data["scripts"]]
        for card in PILOTS:
            self.assertIn(card, ids)
        self.assertEqual(ids.count("BOTTOMLESS_SHIFTING_SAND"), 2)
        self.assertEqual(ids.count("BAZOO_THE_SOUL_EATER"), 1)

    def test_generated_rows_use_the_new_words(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_STAGE, 0, 5, 0, EFFECT_STAGE_PRIOR_COUNT, 0 },", table)  # Bazoo SELF_TURN
        self.assertIn("{ EFFECT_SCRIPT_SK_STAGE, 0, 2, 0, EFFECT_STAGE_PRIOR_COUNT, 0 },", table)  # White-Horned SELF_PERM
        self.assertIn("EFFECT_FILTER_SPECIAL_SUMMONED", table)
        self.assertIn("EFFECT_FILTER_HAS_COLOR", table)
        self.assertIn("RITUAL_CARD", table)
        self.assertIn("EFFECT_FILTER_HIGHEST_ATK", table)
        registry = _read(REGISTRY_INC)
        for card in ("BAZOO_THE_SOUL_EATER", "WHITE_HORNED_DRAGON", "JOWGEN_THE_SPIRITUALIST",
                     "MANJU_OF_THE_TEN_THOUSAND_HANDS", "BOTTOMLESS_SHIFTING_SAND"):
            self.assertIn(card, registry)


class LegacyRemovedTests(unittest.TestCase):
    def test_removed_files_are_absent(self):
        for rel in REMOVED_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_removed_names_are_gone_from_source(self):
        for path in list((ROOT / "src_custom").rglob("*.c")) + list((ROOT / "src_custom").rglob("*.h")) \
                + list((ROOT / "include").rglob("*.h")):
            rel = path.relative_to(ROOT).as_posix()
            if "/generated/" in rel or "/debug/" in rel:
                continue
            text = _read(path)
            for name in REMOVED_NAMES:
                self.assertNotIn(name, text, f"{name} in {rel}")

    def test_dispatch_tool_no_longer_lists_bottomless(self):
        self.assertNotIn('"bottomless_shifting_sand"', _read(ROOT / "tools" / "generate_spell_effect_dispatch.py"))

    def test_executor_makyura_no_longer_names_bottomless(self):
        self.assertNotIn("case BOTTOMLESS_SHIFTING_SAND:", _read(ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c"))

    def test_card_texts_are_the_new_text(self):
        expected = {
            "BAZOO_THE_SOUL_EATER": "Once per turn: banish up to 3 monsters from your GY; this card gains 500 ATK and DEF for "
                                    "each monster banished until the End Phase.",
            "WHITE_HORNED_DRAGON": "When this card is Summoned: banish up to 5 Spells from your opponent's GY; it gains 500 ATK "
                                   "and DEF for each.",
            "JOWGEN_THE_SPIRITUALIST": "Discard 1 random card: destroy all Special Summoned monsters on the field.",
            "MANJU_OF_THE_TEN_THOUSAND_HANDS": "When this card is Summoned: add 1 Ritual Monster from your Deck to your hand.",
            "BOTTOMLESS_SHIFTING_SAND": "At the start of your turn: destroy the face-up monster(s) with the highest ATK on the field.",
        }
        for card, text in expected.items():
            self.assertEqual(_card(card)["effect_texts"]["popup_1"], text, card)
            self.assertNotIn("Neither player can Special Summon", json.dumps(_card(card)), card)

    def test_tally_total_and_rows(self):
        tally = _read(TALLY_MD)
        self.assertIn("- `863` effects", tally)  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); CF1 removes five Chrysalis rows (911 - 5); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows (952 - 7)  # V1 removes seven rows (959 - 7)  # A1 removes seven rows (981 - 7)  # G10 removes five rows (1023 - 5)  # G9 removes ten rows (1033 - 10)  # G8 removes six rows (1039 - 6)  # G7 removes eight rows (1047 - 8)  # G6 removes nine rows (1056 - 9)  # G5 removes ten rows (1066 - 10)  # G4 removes eight rows (1074 - 8)  # S7b: 1144 - 3 rows (Tornado Bird x2, Trap Dustshoot). 1150 - 6 rows (Bottomless x2, Manju x2, Bazoo, White-Horned)  # C2 removes eight rows (1137 - 8)  # G1 removes six rows (1094 - 6)  # G2 removes seven rows (1088 - 7)
        for name in ("bottomless_shifting_sand.c", "manju_of_the_ten_thousand_hands.c", "bazoo_the_soul_eater.c",
                     "white_horned_dragon.c"):
            self.assertNotIn(name, tally)


class ScreenshotLayoutTests(unittest.TestCase):
    def test_white_horned_layout_is_declared_titled_and_the_32nd_entry(self):
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_WhiteHornedDragon;", _read(LAYOUTS_H))
        self.assertIn('static const u8 sShot_Title_WhiteHornedDragon[] APPEND_RODATA = "White-Horned Dragon";',
                      _read(MECH_SCRIPTS))
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(len(names), 69)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b appends Wild Nature's Release (--layout 33)
        self.assertEqual(names[31], "sScreenshotLayout_WhiteHornedDragon")  # --layout 32
        self.assertEqual(names[32], "sScreenshotLayout_WildNaturesRelease")  # --layout 33

    def test_white_horned_layout_board(self):
        text = _read(LAYOUTS_C)
        start = text.index("const struct TimedDuelLayout sScreenshotLayout_WhiteHornedDragon")
        body = text[start:text.index("\n};\n", start)]
        self.assertIn("{ TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)  # tribute fodder
        self.assertIn("{ TD_FACEUP(WHITE_HORNED_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)  # in hand
        self.assertIn("{ POT_OF_GREED, DARK_HOLE, MOOYAN_CURRY },", body)  # opponent GY (graveyard[1])
        self.assertIn("  2,\n  CARD_NONE,", body)  # turnNumber 2


class CSideTests(unittest.TestCase):
    def test_prior_count_state_is_run_owned(self):
        skeleton = _read(SKELETON_H)
        self.assertIn("#define EFFECT_STAGE_PRIOR_COUNT 0", skeleton)
        self.assertIn("struct EffectPriorCount {", skeleton)
        self.assertIn("struct EffectPriorCount *prior;", skeleton)
        self.assertIn("#define EFFECT_FILTER_HAS_COLOR      0x100", skeleton)
        self.assertIn("#define EFFECT_FILTER_SPECIAL_SUMMONED 0x200", skeleton)
        self.assertIn("#define EFFECT_FILTER_HIGHEST_ATK    0x400", skeleton)
        self.assertIn("u16 flags;     /* EFFECT_FILTER_* */", skeleton)
        self.assertIn("u8 color;", skeleton)

    def test_run_contexts_own_the_prior_storage(self):
        self.assertIn("struct EffectPriorCount prior;", _read(SCRIPTS_C))
        self.assertIn("run.prior = &prior;", _read(SCRIPTS_C))
        effect = _read(EFFECT_C)
        self.assertIn("struct EffectPriorCount prior;", effect)
        self.assertIn("run.prior = &prior;", effect)
        self.assertIn("run->prior = NULL;", effect)  # the target gate keeps none

    def test_run_step_clears_and_records_the_moved_count(self):
        ops = _read(OPS_C)
        wrapper = _function_body(ops, "enum DuelActionResult EffectSkeleton_RunStep(")
        self.assertIn("run->prior->stepMoved = 0;", wrapper)
        self.assertIn("run->prior->count = run->prior->stepMoved;", wrapper)
        self.assertIn("IsCardActingOp(step->op)", wrapper)
        body = _function_body(ops, "static enum DuelActionResult RunStepBody(const struct EffectScriptStep *step, "
                                   "const struct EffectRunCtx *run)\n{")
        self.assertIn("plain.op == EFFECT_SCRIPT_SK_STAGE && plain.s0 == EFFECT_STAGE_PRIOR_COUNT", body)
        self.assertIn("if (run->prior == NULL || run->prior->count == 0)", body)
        self.assertIn("return DUEL_ACTION_NO_TARGET;", body)

    def test_every_card_move_site_counts_one(self):
        ops = _read(OPS_C)
        self.assertIn("static void NotePriorMoved(const struct EffectRunCtx *run)", ops)
        # destroy / return / banish / tribute (ActOnFieldZoneNoting), graveyard banish, random discard, discard pick,
        # send self to the GY, automatic tribute.
        self.assertGreaterEqual(ops.count("NotePriorMoved(run);"), 7)
        self.assertIn("if (act == SK_ACT_TRIBUTE) {\n    result = ActOnFieldZone(act, turnDuelist, zone);", ops)

    def test_highest_atk_destroy_takes_one_threshold_before_any_destroy(self):
        ops = _read(OPS_C)
        body = _function_body(ops, "static enum DuelActionResult DestroyHighestAtk(")
        # pass 1 reads the highest ATK over every duelist of who; pass 2 destroys only zones at that ATK.
        self.assertIn("if (!found)\n    return DUEL_ACTION_NO_TARGET;", body)
        self.assertIn("if (picks[j].atk != highest ||", body)
        self.assertIn("ActOnFieldZoneNoting(SK_ACT_DESTROY, duelist, zone, run)", body)
        self.assertIn("if (step->a1 == EFFECT_ZONE_MONSTERS && FilterHighestAtk(step->filter))", ops)

    def test_filter_checks_for_special_summoned_and_color(self):
        ops = _read(OPS_C)
        self.assertIn("if ((filter->flags & EFFECT_FILTER_SPECIAL_SUMMONED) && !EffectSpecialSummon_Get(zone))", ops)
        self.assertIn("if ((filter->flags & EFFECT_FILTER_HAS_COLOR) && gCardInfo.color != filter->color)", ops)

    def test_special_summon_storage_and_accessors(self):
        special = _read(SPECIAL_C)
        self.assertIn("gFixedZones[PLAYER_MONSTER_ROW][col] == zone", special)
        self.assertIn("u8 EffectSpecialSummon_Get(const struct DuelCard *zone)", special)
        self.assertIn("void EffectSpecialSummon_Set(const struct DuelCard *zone, u8 special)", special)
        self.assertIn("void EffectSpecialSummon_ResetAll(void)", special)
        ram = _read(RAM_EWRAM)
        self.assertIn("_kernel_malloc_ewram_array gEffectSpecialSummoned, 0xA", ram)
        self.assertIn("_kernel_malloc_ewram gSentToGyPendingCause, 1", ram)  # STG1: appended after gEffectSpecialSummoned
        self.assertLess(ram.index("_kernel_malloc_ewram gSentToGyPendingCause, 1"), ram.index("gAiSimEffectBackup,"),
                        "the new RAM entry is appended, so existing addresses do not move")

    def test_set_sites_are_the_summon_placement_and_the_hand_placement(self):
        helpers = _read(DUEL_HELPERS_C)
        self.assertEqual(helpers.count("EffectSpecialSummon_Set(zone,"), 1)  # InitMonsterZone: every summon placement
        # the special modes, tokens included
        self.assertIn("mode == DUEL_SUMMON_SPECIAL_FACE_UP_ATK || mode == DUEL_SUMMON_SPECIAL_FACE_UP_DEF\n"
                      "          || mode == DUEL_SUMMON_SPECIAL_SET);", helpers)  # SPECIAL_SET (face-down special summon) is special too
        hooks = _read(CODE_8043_HOOKS)
        self.assertIn("carriedSpecialSummon = EffectSpecialSummon_Get(sourceZone);", hooks)
        self.assertIn("EffectSpecialSummon_Set(gFixedZones[placedRow][placedCol], carriedSpecialSummon);", hooks)

    def test_clear_sites_are_the_zone_leave_and_the_duel_start(self):
        hooks = _read(CODE_803_HOOKS)
        self.assertIn("  EffectSpecialSummon_Set(zone, FALSE);\n", hooks)  # ClearZone__Replacement
        self.assertIn("  EffectSpecialSummon_ResetAll();\n", hooks)  # InitBoard__Replacement


class SkeletonSampleTests(unittest.TestCase):
    def test_generator_skeleton_sample_check_passes(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=ROOT,
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr + result.stdout)
        self.assertIn("PER_PRIOR_COUNT and filter keys ok", result.stdout)


if __name__ == "__main__":
    unittest.main()
