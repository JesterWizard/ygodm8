"""PG33: Cat's Ear Tribe and Cost Down converted to skeleton rows; World Suppression and Rivalry of Warlords deferred (legacy kept).

Pins the RULE bit 34 (OPP_BATTLER_ORIGINAL_ATK_200), the SK_LEVEL_DELTA_HAND_TURN op and its generator checks, the Cost Down
rows, the hand Level state (gHandLevelDeltaTurn, AI-backed, the backup size 0x5C6), the legacy files and symbols removed for the
two converted cards, the legacy files kept for the two deferred ones, the triage and missing-block records, the notes, the
approved popup_1 texts and the two debug layouts. Counts and end positions are not pinned (see layout_helpers.py).
"""

import json
import re
import unittest
from pathlib import Path

from layout_helpers import SCRIPTS_MANIFEST, mechanics_symbols, read_text, tally_rows

ROOT = Path(__file__).resolve().parents[2]
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_DATA = ROOT / "tools" / "card_data_manifest.json"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
HAND_LEVEL_C = ROOT / "src_custom" / "effect_system" / "effect_hand_level_delta.c"
HAND_LEVEL_H = ROOT / "include" / "effect_hand_level_delta.h"
OPP_ATK_C = ROOT / "src_custom" / "effect_system" / "effect_opp_battler_atk.c"
OPP_ATK_H = ROOT / "include" / "effect_opp_battler_atk.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
INIT_BOARD_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"

CONVERTED = ("CATS_EAR_TRIBE", "COST_DOWN")
DEFERRED = ("WORLD_SUPPRESSION", "RIVALRY_OF_WARLORDS")
LEGACY_FILES = (
    ROOT / "src_custom" / "battle_effects" / "cats_ear_tribe.c",
    ROOT / "include" / "cats_ear_tribe.h",
    ROOT / "src_custom" / "spell_effects" / "cost_down.c",
    ROOT / "include" / "cost_down.h",
)
LEGACY_RAM = ("gCostDownActive", "gCostDownTargetDuelist")
LEGACY_CALLS = ("TryApplyCatsEarTribeToPendingAction", "ClearCostDown", "GetCostDownAdjustedLevel",
                "ShouldApplyCostDownLevelForTribute", "ShouldApplyCostDownForHandSlot", "EnableCostDownForTurn")


def _manifest_rows(card_id: str, trigger: str | None = None) -> list[dict]:
    scripts = json.loads(read_text(SCRIPTS_MANIFEST))["scripts"]
    return [s for s in scripts if s.get("cardId") == card_id and (trigger is None or s.get("trigger") == trigger)]


def _card(card_const: str) -> dict:
    cards = json.loads(read_text(CARD_DATA))["cards"]
    matches = [c for c in cards if c["card_const"] == card_const]
    if len(matches) != 1:
        raise AssertionError(f"{card_const} appears {len(matches)} times in the card manifest")
    return matches[0]


def _triage(card_const: str) -> dict:
    rows = [r for r in json.loads(read_text(TRIAGE)) if r["const"] == card_const]
    if len(rows) != 1:
        raise AssertionError(f"{card_const} appears {len(rows)} times in the triage")
    return rows[0]


class RuleFlagTests(unittest.TestCase):
    def test_bit_34_is_a_define_for_the_zone_flag(self):
        header = read_text(EFFECT_H)
        self.assertIn("#define EFFECT_RULE_OPP_BATTLER_ORIGINAL_ATK_200 ((u64)1 << 34)", header)
        self.assertNotIn("EFFECT_RULE_OPP_BATTLER_ORIGINAL_ATK_200 = 1 << ", header)

    def test_generator_names_the_flag_as_self_only(self):
        gen = read_text(GENERATOR)
        self.assertIn('"OPP_BATTLER_ORIGINAL_ATK_200"', gen)
        self.assertRegex(gen, r'SELF_ONLY_RULE_NAMES = \([^)]*"OPP_BATTLER_ORIGINAL_ATK_200", "CANNOT_SWITCH_CONTROL",')
        self.assertIn('"ATTACK_LOCKS_OPP_SPELL_TRAP"', gen)  # B1 (bit 39) is self-only too

    def test_cats_ear_tribe_row_is_a_rule_row(self):
        rows = _manifest_rows("CATS_EAR_TRIBE", "RULE")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["rules"], ["OPP_BATTLER_ORIGINAL_ATK_200"])
        self.assertNotIn("steps", rows[0])

    def test_generated_registry_carries_the_flag(self):
        registry = read_text(ROOT / "src_custom" / "generated" / "effect_registry.inc")
        self.assertIn("{ CATS_EAR_TRIBE, EFFECT_RULE_OPP_BATTLER_ORIGINAL_ATK_200, 0, 0 },", registry)


class CostDownRowTests(unittest.TestCase):
    def test_activate_row_order_and_keys(self):
        rows = _manifest_rows("COST_DOWN", "ACTIVATE")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["kind"], "SPELL")
        self.assertEqual([s["op"] for s in row["steps"]],
                         ["SK_REQUIRE", "SK_DISCARD", "SK_LEVEL_DELTA_HAND_TURN"])
        self.assertEqual(row["steps"][0], {"op": "SK_REQUIRE", "who": "SELF", "hand_min": 2})
        self.assertEqual(row["steps"][1], {"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True})
        self.assertEqual(row["steps"][2], {"op": "SK_LEVEL_DELTA_HAND_TURN", "who": "SELF", "amount": -2})

    def test_generator_refuses_wrong_shapes(self):
        gen = read_text(GENERATOR)
        for fragment in ("only for a Spell Card's ACTIVATE entry", "who must be SELF",
                         "amount must be an integer from -9 to -1"):
            self.assertIn(fragment, gen)

    def test_op_is_appended_after_lock_zones(self):
        enum = read_text(EFFECT_SCRIPTS_H)
        # PG37: the enum now ends with SK_SEND_FIELD_CARD_TO_GY (appended after SK_LEVEL_DELTA_HAND_TURN).
        self.assertRegex(enum, re.compile(r"EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_SEND_ALL_TO_GY,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS,[\s\S]*?EFFECT_SCRIPT_SK_TIMED_WATCH,[\s\S]*?EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF,[\s\S]*?EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};", re.S))

    def test_op_is_wired_in_the_runtime(self):
        ops = read_text(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN:", ops)
        self.assertIn("return LevelDeltaHandTurnOp(step, run);", ops)
        self.assertIn("HandLevelDelta_SetForDuelist(FixedOf(duelist), step->a2);", ops)


class HandLevelStateTests(unittest.TestCase):
    def test_state_is_declared_in_the_ram_map_and_backed_up(self):
        ram = read_text(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gHandLevelDeltaTurn, 2", ram)
        self.assertRegex(ram, r"\.set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5")
        self.assertIn("Total 0x6C5 = 1733 bytes", ram)  # INF3: Viper stores removed (4 bytes)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", read_text(AI_BACKUP_H))
        backup = read_text(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gHandLevelDeltaTurn, AI_SIM_SIZE_HAND_LEVEL_DELTA_TURN)", backup)
        self.assertIn("AiSimEffectBackupIn(b, gHandLevelDeltaTurn, AI_SIM_SIZE_HAND_LEVEL_DELTA_TURN)", backup)

    def test_turn_boundary_and_duel_start_clear_it(self):
        self.assertIn("HandLevelDelta_ClearTurn();", read_text(TURN_HOOKS_C))
        self.assertIn("HandLevelDelta_ClearTurn();", read_text(INIT_BOARD_C))

    def test_readers_use_the_new_module(self):
        header = read_text(HAND_LEVEL_H)
        for name in ("HandLevelDelta_SetForDuelist", "HandLevelDelta_ClearTurn", "HandLevelDelta_IsActive",
                     "GetHandLevelDeltaAdjustedLevel", "ShouldApplyHandLevelDeltaForTribute",
                     "ShouldApplyHandLevelDeltaForHandSlot"):
            self.assertIn(name, header)
        self.assertIn("HAND_LEVEL_DELTA_MAX_DUELISTS 2", header)

    def test_cat_ears_hook_reads_the_rule_and_the_turn(self):
        src = read_text(OPP_ATK_C)
        self.assertIn("Effect_ZoneHasRule(carrierZone, EFFECT_RULE_OPP_BATTLER_ORIGINAL_ATK_200)", src)
        self.assertIn("WhoseTurn() != Duel_FixedDuelistForMonsterRow(carrierRow)", src)
        self.assertIn("void TryApplyOppBattlerOriginalAtk200ToPendingAction(void);", read_text(OPP_ATK_H))


class ConvertedCardsRemovedTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for path in LEGACY_FILES:
            with self.subTest(path=path.name):
                self.assertFalse(path.exists(), f"{path} should be removed")

    def test_legacy_ram_is_gone(self):
        ram = read_text(RAM_MAP)
        for name in LEGACY_RAM:
            with self.subTest(name=name):
                self.assertNotIn(name, ram)
                self.assertNotIn(name, read_text(AI_BACKUP_C))

    def test_legacy_calls_are_gone_from_src_custom(self):
        for path in sorted((ROOT / "src_custom").rglob("*.c")):
            if "generated" in path.parts:
                continue
            text = read_text(path)
            for name in LEGACY_CALLS:
                with self.subTest(path=path.name, name=name):
                    self.assertNotIn(name, text)

    def test_no_tally_row_for_cost_down(self):
        self.assertFalse(any("`Cost Down`" in row for row in tally_rows()))

    def test_popup_texts_are_the_approved_ones(self):
        cat = _card("CATS_EAR_TRIBE")["effect_texts"]["popup_1"]
        cost = _card("COST_DOWN")["effect_texts"]["popup_1"]
        self.assertEqual(cat, "The original ATK of your opponent's monster(s) that battles with this card during "
                              "his/her turn becomes 200 points during the Damage Step.")
        self.assertEqual(cost, "Discard 1 card; for the rest of this turn, reduce the Levels of all monsters in "
                               "your hand by 2 (even after they are Summoned).")

    def test_triage_marks_the_converted_cards(self):
        for const in CONVERTED:
            with self.subTest(const=const):
                row = _triage(const)
                self.assertEqual(row["status"], "CONVERTED")
                self.assertEqual(row["batch"], "PG33")
                self.assertEqual(row["commit"], "PG33")

    def test_missing_blocks_records_both_encodings(self):
        built = json.loads(read_text(MISSING))["built"]
        blocks = {b["block"] for b in built if b.get("batch") == "PG33"}
        self.assertIn("RULE OPP_BATTLER_ORIGINAL_ATK_200", blocks)
        self.assertIn("SK_LEVEL_DELTA_HAND_TURN", blocks)


class DeferredCardsTests(unittest.TestCase):
    def test_legacy_kept_for_deferred_cards(self):
        self.assertTrue((ROOT / "src_custom" / "trap_effects" / "world_suppression.c").exists())
        self.assertTrue((ROOT / "include" / "world_suppression.h").exists())
        self.assertTrue((ROOT / "src_custom" / "trap_effects" / "rivalry_of_warlords.c").exists())
        self.assertTrue((ROOT / "include" / "rivalry_of_warlords.h").exists())

    def test_triage_records_the_deferral_with_a_reason(self):
        for const in DEFERRED:
            with self.subTest(const=const):
                row = _triage(const)
                self.assertEqual(row["status"], "DEFERRED")
                self.assertTrue(row["missing"])

    def test_no_rows_for_deferred_cards(self):
        for const in DEFERRED:
            with self.subTest(const=const):
                self.assertEqual(_manifest_rows(const, "ACTIVATE"), [])
                self.assertEqual(_manifest_rows(const, "TRAP_ON_OPP_SPELL"), [])


class DebugLayoutTests(unittest.TestCase):
    def test_the_two_test_layouts_are_in_the_table(self):
        symbols = mechanics_symbols(read_text(MECH_TABLE))
        self.assertIn("sScreenshotLayout_PG33CatsEarAiTurn", symbols)
        self.assertIn("sScreenshotLayout_PG33CostDown", symbols)
        self.assertEqual(symbols.count("sScreenshotLayout_PG33CostDown"), 1)
        titles = read_text(MECH_SCRIPTS)
        self.assertIn("sShot_Title_PG33CatsEarAiTurn", titles)
        self.assertIn("sShot_Title_PG33CostDown", titles)


if __name__ == "__main__":
    unittest.main()
