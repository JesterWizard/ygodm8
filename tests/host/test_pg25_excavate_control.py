"""PG25: excavate, LAST CARD tribute, level-relative and normal-summonable filters, the Tribute Doll bind, and the Jowls direct attack.

Pins the shapes the generator emits and the sites that read them. Counts and end positions are not pinned: the tests
find entries with tests/host/layout_helpers.py.
"""

import json
import unittest
from pathlib import Path

from layout_helpers import MECH_TABLE, SCRIPTS_MANIFEST, mechanics_symbols, read_text, layout_index

ROOT = Path(__file__).resolve().parents[2]
REGISTRY = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
CONTROL = ROOT / "src_custom" / "effect_system" / "effect_skeleton_control.c"
PLAYER = ROOT / "src_custom" / "code_8043EF4_hooks.c"
AI = ROOT / "src_custom" / "ai_attack_hooks.c"
LAYOUTS = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
PG25_CARDS = ["MAGICAL_MERCHANT", "MONSTER_GATE", "INSECT_IMITATION", "TRIBUTE_DOLL", "JOWLS_OF_DARK_DEMISE"]
PG25_LAYOUTS = ["PG25MagicalMerchant", "PG25MonsterGate", "PG25InsectImitation", "PG25TributeDoll", "PG25JowlsFlip"]
LEGACY_FILES = [
    "src_custom/activated_effects/magical_merchant.c",
    "src_custom/activated_effects/jowls_of_dark_demise.c",
    "src_custom/spell_effects/monster_gate.c",
    "src_custom/spell_effects/insect_imitation.c",
    "src_custom/spell_effects/tribute_doll.c",
    "include/tribute_doll.h",
]


def _scripts():
    return json.loads(read_text(SCRIPTS_MANIFEST))["scripts"]


def _entries(card_id):
    return [e for e in _scripts() if e.get("cardId") == card_id]


class ManifestShapeTests(unittest.TestCase):
    def test_each_card_has_its_skeleton_entry(self):
        for card in PG25_CARDS:
            self.assertEqual(len(_entries(card)), 1, card)

    def test_magical_merchant_is_an_on_flip_excavate_to_hand(self):
        (entry,) = _entries("MAGICAL_MERCHANT")
        self.assertEqual(entry["trigger"], "ON_FLIP")
        self.assertEqual(entry["steps"][0]["op"], "SK_EXCAVATE_UNTIL")
        self.assertEqual(entry["steps"][0]["dest"], "HAND")
        self.assertEqual(entry["steps"][0]["filter"], {"card_kind": "SPELL_OR_TRAP"})

    def test_monster_gate_tributes_then_excavates_a_normal_summonable_monster(self):
        (entry,) = _entries("MONSTER_GATE")
        self.assertEqual([s["op"] for s in entry["steps"]], ["SK_TRIBUTE", "SK_EXCAVATE_UNTIL"])
        self.assertEqual(entry["steps"][1]["dest"], "SUMMON")
        self.assertTrue(entry["steps"][1]["filter"]["normal_summonable"])

    def test_insect_imitation_links_the_tribute_level_to_the_summon(self):
        (entry,) = _entries("INSECT_IMITATION")
        tribute, summon = entry["steps"]
        self.assertEqual(tribute["op"], "SK_TRIBUTE")
        self.assertIn("deck_level_rel", tribute["filter"])
        self.assertEqual(tribute["filter"]["deck_level_rel"]["level_rel_last"], 1)
        self.assertEqual(summon["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual(summon["from"], "DECK")
        self.assertEqual(summon["filter"]["level_rel_last"], 1)

    def test_tribute_doll_summons_from_hand_then_binds_the_summoned_monster(self):
        (entry,) = _entries("TRIBUTE_DOLL")
        ops = [s["op"] for s in entry["steps"]]
        self.assertEqual(ops, ["SK_TRIBUTE", "SK_SPECIAL_SUMMON", "SK_BIND"])
        self.assertTrue(entry["steps"][1]["pick"])
        self.assertEqual(entry["steps"][1]["from"], "HAND")
        self.assertEqual(entry["steps"][2]["target"], "LAST_CARD")
        self.assertEqual(entry["steps"][2]["rules"], ["CANNOT_ATTACK"])
        self.assertEqual(entry["steps"][2]["until"], "END_OF_TURN")

    def test_jowls_takes_control_until_the_end_with_direct_attack(self):
        (entry,) = _entries("JOWLS_OF_DARK_DEMISE")
        self.assertEqual(entry["trigger"], "ON_FLIP")
        self.assertEqual(entry["steps"], [{"op": "SK_TAKE_CONTROL", "pick": True, "until": "END_OF_TURN",
                                           "direct_attack": True}])

    def test_notes_exist_for_the_five_cards_without_comment_keys(self):
        notes = json.loads(read_text(NOTES))["notes"]
        for card in PG25_CARDS:
            self.assertIn(card, notes)
            for note in notes[card]:
                self.assertNotIn("comment", note)


class GeneratedTableTests(unittest.TestCase):
    def test_flags_and_rows_are_in_the_generated_table(self):
        text = read_text(REGISTRY)
        self.assertIn("EFFECT_FILTER_NORMAL_SUMMONABLE", text)
        self.assertIn("EFFECT_FILTER2_LEVEL_REL_LAST", text)
        self.assertIn("EFFECT_FILTER2_DECK_LEVEL_REL", text)
        self.assertIn("EFFECT_SCRIPT_SK_EXCAVATE_UNTIL", text)
        self.assertIn("EFFECT_EXCAVATE_HAND", text)
        self.assertIn("EFFECT_EXCAVATE_SUMMON", text)
        self.assertIn("EFFECT_TAKE_DIRECT_ATTACK", text)
        self.assertIn("EFFECT_BIND_LAST_CARD", text)


class CSideTests(unittest.TestCase):
    def test_excavate_op_is_dispatched_gated_and_listed(self):
        ops = read_text(OPS)
        self.assertIn("case EFFECT_SCRIPT_SK_EXCAVATE_UNTIL:\n    return ExcavateUntilOp(step, run);", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_EXCAVATE_UNTIL:", ops)
        self.assertIn("if (op == EFFECT_SCRIPT_SK_EXCAVATE_UNTIL)\n    return TRUE;", ops)

    def test_level_rel_and_normal_summonable_read_last_card_and_the_placement_lock(self):
        ops = read_text(OPS)
        self.assertIn("static u8 LevelRelLastHolds(", ops)
        self.assertIn("return !CardRequiresSpecialSummonOnly(cardId);", ops)
        self.assertIn("EFFECT_FILTER2_LEVEL_REL_LAST", ops)
        self.assertIn("EFFECT_FILTER2_DECK_LEVEL_REL", ops)

    def test_direct_attack_is_read_by_the_player_and_the_ai(self):
        control = read_text(CONTROL)
        self.assertIn("u8 EffectSkeleton_TakenMonsterAttacksDirectly(const struct DuelCard *zone)", control)
        self.assertIn("EffectSkeleton_TakenMonsterAttacksDirectly(", read_text(PLAYER))
        self.assertIn("EffectSkeleton_TakenMonsterAttacksDirectly(attacker)", read_text(AI))
        self.assertNotIn("CanJowlsControlledMonsterAttackDirectly", read_text(PLAYER) + read_text(AI))

    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_chaos_command_magician_keeps_the_jowls_cursor_define(self):
        header = read_text(ROOT / "include" / "jowls_of_dark_demise.h")
        self.assertIn("#define DUEL_CURSOR_JOWLS_OF_DARK_DEMISE_TARGET 17", header)
        self.assertIn("DUEL_CURSOR_JOWLS_OF_DARK_DEMISE_TARGET",
                      read_text(ROOT / "src_custom" / "card_passives" / "chaos_command_magician.c"))


class LayoutTests(unittest.TestCase):
    def test_pg25_layouts_are_in_the_mechanics_table_after_the_old_ones(self):
        symbols = mechanics_symbols(read_text(MECH_TABLE))
        last_old = layout_index("sScreenshotLayout_PG24MustAttackControl", symbols)
        for name in PG25_LAYOUTS:
            self.assertGreater(layout_index("sScreenshotLayout_" + name, symbols), last_old, name)
            self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_" + name,
                          read_text(ROOT / "include" / "debug_menu_screenshot_layouts.h"))
        self.assertIn("sScreenshotLayout_PG25JowlsFlip", read_text(LAYOUTS))


if __name__ == "__main__":
    unittest.main()
