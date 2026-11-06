"""PG29: An Owl of Luck, A Cat of Ill Omen, Magical Dimension and Weapon Change as skeleton entries (Tornado Wall deferred).

Pins the manifest shapes, the new encodings (SK_DECK_TO_TOP with or_hand_if, the spell_kind FIELD filter, SK_REQUIRE own_monster,
SK_DESTROY optional_step, SK_TRIBUTE cancel_ends_row, SK_SWAP_ATK_DEF), the legacy files and hook calls gone, the per-cell swap in the
RAM map and the AI-sim backup, and the layouts. Counts and end positions are not pinned: entries and layouts are found with
tests/host/layout_helpers.py.
"""

import json
import unittest
from pathlib import Path

from layout_helpers import SCRIPTS_MANIFEST, mechanics_symbols, read_text, layout_index

ROOT = Path(__file__).resolve().parents[2]
TABLE = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DECK_TOP_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_deck_top.c"
OPTIONAL_C = ROOT / "src_custom" / "effect_system" / "effect_optional.c"
SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
TRIGGERS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
SWAP_C = ROOT / "src_custom" / "effect_system" / "effect_atk_def_swap.c"
SWAP_H = ROOT / "include" / "effect_atk_def_swap.h"
CARD_HOOKS = ROOT / "src_custom" / "card_hooks.c"
TURN_HOOKS = ROOT / "src_custom" / "turn_effect_hooks.c"
INIT_HOOKS = ROOT / "src_custom" / "code_803F02C_hooks.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
LAYOUTS = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"

LEGACY_FILES = [
    "src_custom/activated_effects/an_owl_of_luck.c",
    "src_custom/activated_effects/a_cat_of_ill_omen.c",
    "src_custom/activated_effects/flip_deck_search.c",
    "include/flip_deck_search.h",
    "src_custom/spell_effects/magical_dimension.c",
    "src_custom/spell_effects/weapon_change.c",
    "include/weapon_change.h",
    # PG30: Tornado Wall was converted (three entries, RULE NO_BATTLE_DAMAGE_TO_CONTROLLER); its legacy files are gone.
    "src_custom/trap_effects/tornado_wall.c",
    "include/tornado_wall.h",
]
KEPT_FILES = []
LEGACY_SYMBOLS = ["TryActivateFlipDeckSearchOnFaceUp", "ActivateAN_OWL_OF_LUCKEffect", "ActivateA_CAT_OF_ILL_OMENEffect",
                  "EffectMAGICAL_DIMENSION", "ApplyWeaponChangeAtkDefSwapToCardInfo", "TryApplyWeaponChangeStandby",
                  "TryClearWeaponChangeOnOpponentEndPhase", "gWeaponChangeSwapCells", "gWeaponChangeClearOnEndedFixed"]
LAYOUT_NAMES = ["PG29MagicalDimension", "PG29MagicalDimensionDecline", "PG29AnOwl", "PG29AnOwlNecro", "PG29ACat",
                "PG29ACatNecro", "PG29WeaponChange", "PG29WeaponChangeDecline", "PG29WeaponChangeAi"]


def _manifest_rows(card_id: str, trigger: str | None = None) -> list[dict]:
    rows = [s for s in json.loads(read_text(SCRIPTS_MANIFEST)).get("scripts", []) if s.get("cardId") == card_id]
    if trigger is not None:
        rows = [s for s in rows if s.get("trigger") == trigger]
    return rows


class TestManifestRows(unittest.TestCase):
    def test_owl_and_cat_pick_from_the_deck_on_flip(self):
        owl = _manifest_rows("AN_OWL_OF_LUCK", "ON_FLIP")
        cat = _manifest_rows("A_CAT_OF_ILL_OMEN", "ON_FLIP")
        self.assertTrue(owl and cat)
        self.assertEqual(owl[0]["steps"], [{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "SPELL", "spell_kind": "FIELD"},
                                            "or_hand_if": {"card_on_field": "NECROVALLEY"}}])
        self.assertEqual(cat[0]["steps"], [{"op": "SK_DECK_TO_TOP", "filter": {"card_kind": "TRAP"},
                                            "or_hand_if": {"card_on_field": "NECROVALLEY"}}])

    def test_magical_dimension_gate_tribute_summon_and_optional_destroy(self):
        rows = _manifest_rows("MAGICAL_DIMENSION")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "ACTIVATE")
        self.assertEqual(rows[0]["steps"], [
            {"op": "SK_REQUIRE", "own_monster": {"type": "SPELLCASTER"}},
            {"op": "SK_TRIBUTE", "count": 1, "pick": True, "cancel_ends_row": True},
            {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "pick": True,
             "filter": {"card_kind": "MONSTER", "type": "SPELLCASTER"}},
            {"op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": 1, "pick": True, "optional_step": True},
        ])

    def test_weapon_change_places_then_optionally_swaps_at_standby(self):
        act = _manifest_rows("WEAPON_CHANGE", "ACTIVATE")
        standby = _manifest_rows("WEAPON_CHANGE", "ON_STANDBY")
        self.assertTrue(act and standby)
        self.assertIs(act[0].get("stays_on_field"), True)
        self.assertIs(standby[0].get("optional"), True)
        self.assertEqual(standby[0]["steps"], [
            {"op": "SK_REQUIRE", "lp_min": 700},
            {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -700},
            {"op": "SK_SWAP_ATK_DEF", "who": "SELF", "pick": True,
             "filter": {"card_kind": "MONSTER", "types": ["WARRIOR", "MACHINE"]}, "until": "OPP_NEXT_TURN_END"},
        ])

    def test_tornado_wall_has_its_pg30_rows(self):
        # PG30 (was deferred in PG29): the activation, the RULE and the destroy rows.
        self.assertEqual(sorted(s["trigger"] for s in _manifest_rows("TORNADO_WALL")), ["PERMANENT", "RULE", "TRAP_ON_OPP_TURN_START"])

    def test_triage_records_the_outcome(self):
        triage = {item["const"]: item for item in json.loads(read_text(TRIAGE))}
        for card in ("AN_OWL_OF_LUCK", "A_CAT_OF_ILL_OMEN", "MAGICAL_DIMENSION", "WEAPON_CHANGE"):
            with self.subTest(card=card):
                self.assertEqual(triage[card]["status"], "CONVERTED")
                self.assertEqual(triage[card]["batch"], "PG29")
        self.assertEqual(triage["TORNADO_WALL"]["status"], "CONVERTED")
        self.assertEqual(triage["TORNADO_WALL"]["batch"], "PG30")

    def test_notes_name_each_entry(self):
        notes = json.loads(read_text(NOTES))["notes"]
        self.assertEqual({n["entry"] for n in notes["WEAPON_CHANGE"]}, {"ON_STANDBY"})
        self.assertEqual({n["entry"] for n in notes["MAGICAL_DIMENSION"]}, {"ACTIVATE"})
        self.assertEqual({n["entry"] for n in notes["AN_OWL_OF_LUCK"]}, {"ON_FLIP"})
        for card in ("AN_OWL_OF_LUCK", "A_CAT_OF_ILL_OMEN", "MAGICAL_DIMENSION", "WEAPON_CHANGE"):
            for note in notes[card]:
                self.assertNotIn("comment", note)

    def test_built_blocks_are_recorded(self):
        built = {b["block"]: b for b in json.loads(read_text(MISSING))["built"]}
        for block in ("SK_DECK_TO_TOP", "FILTER_SPELL_KIND_FIELD", "SK_REQUIRE_OWN_MONSTER", "SK_DESTROY_OPTIONAL_STEP",
                      "SK_TRIBUTE_CANCEL_ENDS_ROW", "SK_SWAP_ATK_DEF"):
            with self.subTest(block=block):
                self.assertEqual(built[block]["batch"], "PG29")


class TestEncodings(unittest.TestCase):
    def test_generator_knows_the_new_ops_and_keys(self):
        gen = read_text(GENERATOR)
        for name in ("SK_DECK_TO_TOP", "SK_SWAP_ATK_DEF"):
            self.assertIn(f'"{name}": "EFFECT_SCRIPT_{name}"', gen)
        for needle in ("EFFECT_DECK_TO_TOP_HAND_IF_CARD_ON_FIELD", "EFFECT_FILTER2_FIELD_SPELL", "EFFECT_REQ_OWN_MONSTER",
                       "EFFECT_STEP_OPTIONAL", "EFFECT_STEP_CANCEL_ENDS_ROW", '"optional_step"', '"cancel_ends_row"',
                       '"spell_kind"', '"own_monster"'):
            self.assertIn(needle, gen)

    def test_generated_table_renders_the_pg29_rows(self):
        table = read_text(TABLE)
        self.assertIn("EFFECT_SCRIPT_SK_DECK_TO_TOP, EFFECT_WHO_SELF, EFFECT_DECK_TO_TOP_HAND_IF_CARD_ON_FIELD", table)
        self.assertIn("EFFECT_REQ_OWN_MONSTER", table)
        self.assertIn("EFFECT_STEP_OPTIONAL", table)
        self.assertIn("EFFECT_STEP_CANCEL_ENDS_ROW", table)
        self.assertIn("EFFECT_SCRIPT_SK_SWAP_ATK_DEF, EFFECT_WHO_SELF, EFFECT_STEP_PICK", table)

    def test_runtime_sources_implement_the_ops(self):
        ops = read_text(OPS)
        self.assertIn("EffectSkeleton_DeckToTop(step, run)", ops)
        self.assertIn("SwapAtkDefOp(step, run, askPlayer)", ops)
        self.assertIn("SK_ACT_SWAP_ATK_DEF", ops)
        self.assertIn("EFFECT_FILTER2_FIELD_SPELL", ops)
        self.assertIn("EFFECT_REQ_OWN_MONSTER", ops)
        self.assertIn("EFFECT_SCRIPT_SK_DECK_TO_TOP", ops)
        deck_top = read_text(DECK_TOP_C)
        for needle in ("PickDeckTopIndex", "MoveDeckCardToTop", "Duel_AddDeckCardToHand", "Duel_IsBackrowCardOnField"):
            self.assertIn(needle, deck_top)
        self.assertIn("EFFECT_STEP_OPTIONAL", read_text(OPTIONAL_C))
        self.assertIn("EffectOptionalStep_Accepts", read_text(SCRIPTS_C))
        self.assertIn("EffectStep_IsOptional", read_text(TRIGGERS))
        self.assertIn("EFFECT_STEP_CANCEL_ENDS_ROW", read_text(SCRIPTS_C))

    def test_swap_is_per_board_cell_and_wired_into_the_stat_pipeline(self):
        swap = read_text(SWAP_C)
        for needle in ("gEffectAtkDefSwapUntil", "EffectAtkDefSwap_Mark", "EffectAtkDefSwap_ApplyToCardInfo",
                       "EffectAtkDefSwap_OnEndPhase", "EffectAtkDefSwap_OnZoneCleared", "EffectAtkDefSwap_ResetDuel"):
            self.assertIn(needle, swap)
        self.assertTrue(SWAP_H.exists())
        self.assertIn("EffectAtkDefSwap_ApplyToCardInfo(zone);", read_text(CARD_HOOKS))
        self.assertIn("EffectAtkDefSwap_ApplyToCardInfo(gSetFinalStatZone);", read_text(CARD_HOOKS))
        self.assertIn("EffectAtkDefSwap_OnEndPhase(endedFixedDuelist);", read_text(TURN_HOOKS))
        self.assertIn("EffectAtkDefSwap_OnZoneCleared(zone);", read_text(INIT_HOOKS))
        self.assertIn("EffectAtkDefSwap_ResetDuel();", read_text(INIT_HOOKS))

    def test_legacy_files_and_symbols_are_gone(self):
        for rel in LEGACY_FILES:
            with self.subTest(file=rel):
                self.assertFalse((ROOT / rel).exists())
        for rel in KEPT_FILES:
            with self.subTest(file=rel):
                self.assertTrue((ROOT / rel).exists())
        hooks = "".join(read_text(ROOT / p) for p in ("src_custom/card_hooks.c", "src_custom/turn_effect_hooks.c",
                                                      "src_custom/code_803F02C_hooks.c", "src_custom/monster_effect_hooks.c",
                                                      "src_custom/ai_attack_hooks.c", "src_custom/draining_shield_hooks.c",
                                                      "src_custom/call_of_the_haunted_hooks.c",
                                                      "src_custom/code_8043EF4_hooks.c"))
        for symbol in LEGACY_SYMBOLS:
            with self.subTest(symbol=symbol):
                self.assertNotIn(symbol, hooks)


class TestRamAndBackup(unittest.TestCase):
    def test_ram_map_has_the_per_cell_array_and_no_legacy_weapon_change(self):
        ram = read_text(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectAtkDefSwapUntil, 20", ram)
        self.assertNotIn("gWeaponChangeSwapCells", ram)
        self.assertNotIn("gWeaponChangeClearOnEndedFixed", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x646", ram)

    def test_ai_backup_carries_the_array(self):
        backup = read_text(AI_BACKUP_C)
        self.assertIn("gEffectAtkDefSwapUntil", backup)
        self.assertIn("AI_SIM_SIZE_EFFECT_ATK_DEF_SWAP_UNTIL 0x14", backup)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x646", read_text(AI_BACKUP_H))


class TestLayouts(unittest.TestCase):
    def test_layouts_are_registered(self):
        text = read_text(LAYOUTS)
        symbols = mechanics_symbols()
        for name in LAYOUT_NAMES:
            with self.subTest(layout=name):
                self.assertIn(f"sScreenshotLayout_{name}", text)
                self.assertGreaterEqual(layout_index(f"sScreenshotLayout_{name}", symbols), 0)


if __name__ == "__main__":
    unittest.main()
