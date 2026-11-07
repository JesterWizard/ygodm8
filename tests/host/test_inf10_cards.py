"""INF10: Evil HERO Adusted Gold converted (Block A: SK_SEARCH "pick" with "prefer", a HAND_IGNITION gated to the player's turn, and the
RULE CANNOT_ATTACK while the owner controls no Fusion Monster). Blocks B (Backfire, Snake Whistle: own_gy and the DESTROYED cause)
and D (Gravekeeper's Nobleman: as_defender) built in the engine but DEFERRED (no row); Block C (SK_CHOICE, Poison of the Old Man)
not started. Layouts 503 to 514."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GEN = ROOT / "tools" / "generate_effect_scripts.py"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
PICK_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_pick.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
EVENTS_H = ROOT / "include" / "effect_events.h"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
BATTLE_C = ROOT / "src_custom" / "battle_damage_hooks.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
GATE = ROOT / "src_custom" / "activated_effects" / "evil_hero_adusted_gold_gate.c"
LEGACY_ADUSTED = ROOT / "src_custom" / "activated_effects" / "evil_hero_adusted_gold.c"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
MONSTER_HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
HAND_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"

INF10_LAYOUTS = (
    "INF10AdustedSearchYes", "INF10AdustedSearchCtl", "INF10AdustedAtkNoFusion", "INF10AdustedAtkFusion",
    "INF10BackfireBattleYes", "INF10BackfireTributeCtl", "INF10BackfireAiFireCtl",
    "INF10SnakeWhistleYes", "INF10SnakeWhistleAiCtl", "INF10SnakeWhistleTributeCtl",
    "INF10NobleDefenderYes", "INF10NobleAttackerCtl",
)
DEFERRED_LEGACY = (
    # INF13: gravekeepers_nobleman.c and gravekeepers_nobleman.h removed (the card is converted); no deferred legacy is left.
)


def _rows(card):
    return [s for s in json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"] if s.get("cardId") == card]


class AdustedRows(unittest.TestCase):
    def test_hand_ignition_search_pick_prefers_dark_fusion(self):
        rows = _rows("EVIL_HERO_ADUSTED_GOLD")
        hand = [r for r in rows if r["trigger"] == "HAND_IGNITION"]
        self.assertEqual(len(hand), 1)
        self.assertEqual(hand[0]["canActivate"], "CanActivateEVIL_HERO_ADUSTED_GOLD")
        search = [s for s in hand[0]["steps"] if s["op"] == "SK_SEARCH"][0]
        self.assertIs(search["pick"], True)
        self.assertEqual(search["prefer"], "DARK_FUSION")
        self.assertEqual(search["count"], 1)
        self.assertEqual(search["filter"], {"mentions_or_named": "Dark Fusion", "except_self_name": True})

    def test_attack_clause_is_a_while_on_cannot_attack(self):
        rules = [r for r in _rows("EVIL_HERO_ADUSTED_GOLD") if r["trigger"] == "RULE"]
        self.assertEqual(len(rules), 1)
        self.assertEqual(rules[0]["rules"], ["CANNOT_ATTACK"])
        self.assertEqual(rules[0]["while"], {"self_controls_no_monster": {"card_kind": "MONSTER", "color": "FUSION"}})

    def test_legacy_adusted_gold_removed(self):
        self.assertFalse(LEGACY_ADUSTED.exists())
        self.assertNotIn("ADUSTED_GOLD", MONSTER_HOOKS.read_text(encoding="utf-8"))
        self.assertNotIn("TryActivateEvilHeroAdustedGoldFromHand", HAND_HOOKS.read_text(encoding="utf-8"))

    def test_gate_is_player_turn_only(self):
        text = GATE.read_text(encoding="utf-8")
        self.assertIn("gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER]", text)


class SearchPickEngine(unittest.TestCase):
    def test_generator_encodes_pick_and_prefer_in_s0(self):
        text = GEN.read_text(encoding="utf-8")
        self.assertIn('"SK_SEARCH": {"keys": {"count", "filter", "lock_name", "pick", "prefer", "from"}', text)  # INF17: "from" key
        self.assertIn("def _search_pick_args", text)
        self.assertIn('"SK_SELECT"})', text)  # INF17: SK_SELECT is the last PICK_OPS entry

    def test_runtime_pick_branch_uses_wants_pick(self):
        text = OPS_C.read_text(encoding="utf-8")
        self.assertIn("if (wantsPick)\n      return SearchPickedFromDeck(step, run, askPlayer);", text)
        self.assertIn("static enum DuelActionResult SearchPickedFromDeck(", text)

    def test_generated_row_has_single_pick_bit(self):
        table = (ROOT / "src_custom" / "generated" / "effect_scripts_table.inc").read_text(encoding="utf-8")
        self.assertIn("{ EFFECT_SCRIPT_SK_SEARCH, 0, (0 | EFFECT_STEP_PICK), 1, DARK_FUSION,", table)


class DeferredBlocks(unittest.TestCase):
    def test_backfire_snake_whistle_nobleman_have_no_rows(self):
        # INF11: BACKFIRE and SNAKE_WHISTLE are converted (rows exist; see test_inf11_cards.py). Pin-only update.
        # INF12: POISON_OF_THE_OLD_MAN is converted now (pin-only: removed from this list).
        # INF13: GRAVEKEEPERS_NOBLEMAN is converted now (pin-only: the loop is empty).
        for card in ():
            self.assertEqual(_rows(card), [], card)

    def test_deferred_legacy_present(self):
        for rel in DEFERRED_LEGACY:
            self.assertTrue((ROOT / rel).exists(), rel)

    def test_block_b_engine_bits(self):
        events = EVENTS_H.read_text(encoding="utf-8")
        self.assertIn("#define EFFECT_EVENT_SENT_BY_DESTROY 0x08", events)
        self.assertIn("#define EFFECT_EVENT_SENT_BY_MASK    0x38", events)
        self.assertIn("#define EFFECT_EVENT_SENT_TRAP_OWN_GY_ROW      0x80", events)
        self.assertIn("#define EFFECT_EVENT_SENT_TRAP_DESTROYED_ROW   0x08", events)
        battle = BATTLE_C.read_text(encoding="utf-8")
        self.assertIn("EFFECT_EVENT_SENT_BY_BATTLE | EFFECT_EVENT_SENT_BY_DESTROY", battle)
        trig = TRIGGERS_C.read_text(encoding="utf-8")
        self.assertIn("EFFECT_EVENT_SENT_TRAP_OWN_GY_ROW", trig)

    def test_block_d_engine_bits(self):
        events = EVENTS_H.read_text(encoding="utf-8")
        self.assertIn("#define EFFECT_EVENT_BATTLE_DESTROYED_AS_DEFENDER 0x04", events)
        self.assertIn("#define EFFECT_EVENT_ROW_AS_DEFENDER              0x01", events)
        self.assertIn("EffectEvent_EmitBattleDestroyed(zone->id, zone, !BattleActionIsPlayerAttack());", BATTLE_C.read_text(encoding="utf-8"))
        self.assertIn("EffectEvent_EmitBattleDestroyed(zone->id, zone, BattleActionIsPlayerAttack());", BATTLE_C.read_text(encoding="utf-8"))


class Layouts(unittest.TestCase):
    def test_layouts_defined_and_titled(self):
        layouts = LAYOUTS_C.read_text(encoding="utf-8")
        header = LAYOUTS_H.read_text(encoding="utf-8")
        table = TABLE.read_text(encoding="utf-8")
        titles = TITLES.read_text(encoding="utf-8")
        for name in INF10_LAYOUTS:
            var = f"sScreenshotLayout_{name}"
            self.assertIn(f"const struct TimedDuelLayout {var} APPEND_RODATA", layouts, var)
            self.assertIn(f"extern const struct TimedDuelLayout {var};", header, var)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY({var}, ", table, var)
            self.assertIn(f"sShot_Title_{name}[]", titles, var)

    def test_table_has_502_plus_entries(self):
        table = TABLE.read_text(encoding="utf-8")
        entries = len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table))
        self.assertEqual(entries, 502 + len(INF10_LAYOUTS) + 10 + 10 + 101 + 15 + 5 + 7 + 8 + 6 + 12 + 4 + 13 + 13 + 10 + 5 + 10)  # DT9 (734 to 743) appends 8 (734 to 741)  # DT8b appends 5 (729 to 733)  # DT7 appends 13 (706 to 718)  # DT6 appends 13 (693 to 705)  # DT5 appends 4 (689 to 692)  # DT4 appends 12 (677 to 688)  # DT3 appends 6 (671 to 676)  # DT2 appends 8 (663 to 670)  # DT1 appends 7 (655 to 662)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF20 appends 16 (620 to 635)  # INF19 appends 23 more (597 to 619)  # INF18 appends 16 more (581 to 596)  # INF16 appends 12 more (553 to 564)  # INF14b adds 551 and 552  # INF14 appends 535 to 550 (16 layouts)  # INF13 appends 525 to 534 (10 layouts)  # INF11 appends 515 to 517 (3 layouts); INF12 appends 518 to 524 (7 layouts)


class Tally(unittest.TestCase):
    def test_adusted_gold_row_count(self):
        self.assertEqual(len(_rows("EVIL_HERO_ADUSTED_GOLD")), 2)


if __name__ == "__main__":
    unittest.main()
