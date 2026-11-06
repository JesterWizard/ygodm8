"""INF19: Elemental HERO Knospe, Elemental HERO Poison Rose, Court of Justice, the no_other_own_cards block (Bubbleman) and
once_per_duel on trigger rows (Destiny HERO - Disk Commander).

Block 1 (ELEMENTAL_HERO_KNOSPE): an ON_BATTLE_DAMAGE entry with two LASTING this_card stat deltas (ATK +100, DEF -100), and a
RULE entry (CANNOT_BE_ATTACKED and DIRECT_ATTACK, while self_controls_monster: an Elemental HERO, face-up, other than the owner).
Proofs are emulator layouts 597 to 603 (documentation/effect-data-system.md, INF19 section)."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SCRIPTS_TABLE = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
GX_STATUS = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
GX_CONVERSIONS = ROOT / "documentation" / "card_streamlining" / "gx_conversions.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CODE_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
AI_ATTACK = ROOT / "src_custom" / "ai_attack_hooks.c"
BATTLE_HOOKS = ROOT / "src_custom" / "battle_damage_hooks.c"
DUEL_HELPERS = ROOT / "src_custom" / "duel_helpers.c"

KNOSPE_LEGACY = [
    "src_custom/battle_effects/elemental_hero_knospe.c",
    "src_custom/permanent_effects/elemental_hero_knospe.c",
    "src_custom/card_passives/elemental_hero_knospe.c",
    "include/elemental_hero_knospe.h",
]
BUBBLEMAN_LEGACY = [
    "src_custom/activated_effects/elemental_hero_bubbleman.c",
    "include/elemental_hero_bubbleman.h",
]
BUBBLEMAN_LAYOUTS = ["INF19BubbleHandYes", "INF19BubbleHandCtl", "INF19BubbleOtherCtl"]
COURT_LEGACY = [
    "src_custom/spell_effects/court_of_justice.c",
    "include/court_of_justice.h",
]
COURT_LAYOUTS = [f"INF19Court{x}" for x in ("Yes", "Ctl", "HandAct", "Once", "AiYes", "AiCtl")]
IWRAM_MAP = ROOT / "asm" / "ram_map_iwram.s"
ROSE_LEGACY = [
    "src_custom/battle_effects/elemental_hero_poison_rose.c",
    "src_custom/permanent_effects/elemental_hero_poison_rose.c",
    "include/elemental_hero_poison_rose.h",
]
ROSE_LAYOUTS = [f"INF19Rose{x}" for x in ("MustRoseYes", "MustKurYes", "MustCtl", "DirectYes", "DirectCtl", "BattleYes", "BattleCtl")]
KNOSPE_LAYOUTS = ["INF19KnospeBattleYes", "INF19KnospeBattleCtl", "INF19KnospePersistYes", "INF19KnospeDirectYes",
                  "INF19KnospeDirectCtl", "INF19KnospeGuardYes", "INF19KnospeGuardCtl"]


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card_id):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card_id]


class KnospeRows(unittest.TestCase):
    def test_battle_damage_row_has_two_lasting_this_card_deltas(self):
        battle = [r for r in _rows("ELEMENTAL_HERO_KNOSPE") if r["trigger"] == "ON_BATTLE_DAMAGE"]
        self.assertEqual(len(battle), 1)
        self.assertEqual(battle[0]["steps"], [
            {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 100, "mode": "LASTING", "this_card": True},
            {"op": "SK_STAT_DELTA", "stat": "DEF", "amount": -100, "mode": "LASTING", "this_card": True}])
        self.assertNotIn("optional", battle[0])
        self.assertNotIn("opt", battle[0])

    def test_rule_row_is_cannot_be_attacked_and_direct_attack_while_another_hero(self):
        rule = [r for r in _rows("ELEMENTAL_HERO_KNOSPE") if r["trigger"] == "RULE"]
        self.assertEqual(len(rule), 1)
        self.assertEqual(rule[0]["rules"], ["CANNOT_BE_ATTACKED", "DIRECT_ATTACK"])
        self.assertEqual(rule[0]["while"], {"self_controls_monster": {"card_kind": "MONSTER",
                                                                      "name_contains": "Elemental HERO",
                                                                      "face_up_only": True}})

    def test_generated_registry_carries_the_rule_bits(self):
        registry = _read(REGISTRY_INC)
        self.assertIn("{ ELEMENTAL_HERO_KNOSPE, EFFECT_RULE_DIRECT_ATTACK | EFFECT_RULE_CANNOT_BE_ATTACKED,", registry)
        self.assertIn("EFFECT_EVENT_ON_BATTLE_DAMAGE", registry)

    def test_legacy_knospe_files_are_removed(self):
        for rel in KNOSPE_LEGACY:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_legacy_hooks_no_longer_name_knospe(self):
        for path in (CODE_HOOKS, AI_ATTACK, BATTLE_HOOKS, DUEL_HELPERS):
            text = _read(path)
            self.assertNotIn("Knospe", text, path.name)
            self.assertNotIn("KNOSPE", text, path.name)

    def test_knospe_layouts_are_registered(self):
        table = _read(TABLE)
        layouts_c = _read(LAYOUTS_C)
        layouts_h = _read(LAYOUTS_H)
        for name in KNOSPE_LAYOUTS:
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table, name)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts_c, name)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", layouts_h, name)

    def test_knospe_records(self):
        status = [e for e in json.loads(_read(GX_STATUS))["cards"] if e["cardId"] == "ELEMENTAL_HERO_KNOSPE"][0]
        self.assertEqual(status["status"], "CONVERTED")
        self.assertEqual(status["batch"], "INF19")
        self.assertIn("inf19_reason", status)
        conv = [e for e in json.loads(_read(GX_CONVERSIONS))["cards"] if e["cardId"] == "ELEMENTAL_HERO_KNOSPE"]
        self.assertEqual(len(conv), 1)
        self.assertEqual(conv[0]["batch"], "INF19")
        self.assertIn("ELEMENTAL_HERO_KNOSPE", json.loads(_read(NOTES))["notes"])

    def test_knospe_tally_rows_dropped(self):
        self.assertNotIn("`Elemental HERO Knospe`", _read(TALLY))


class PoisonRoseRows(unittest.TestCase):
    def test_battle_damage_row_has_two_lasting_this_card_deltas(self):
        battle = [r for r in _rows("ELEMENTAL_HERO_POISON_ROSE") if r["trigger"] == "ON_BATTLE_DAMAGE"]
        self.assertEqual(len(battle), 1)
        self.assertEqual(battle[0]["steps"], [
            {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 200, "mode": "LASTING", "this_card": True},
            {"op": "SK_STAT_DELTA", "stat": "DEF", "amount": -200, "mode": "LASTING", "this_card": True}])

    def test_rule_row_is_must_be_attacked_without_a_while(self):
        rule = [r for r in _rows("ELEMENTAL_HERO_POISON_ROSE") if r["trigger"] == "RULE"]
        self.assertEqual(rule, [{"cardId": "ELEMENTAL_HERO_POISON_ROSE", "trigger": "RULE", "rules": ["MUST_BE_ATTACKED"]}])

    def test_generated_registry_carries_must_be_attacked(self):
        self.assertIn("{ ELEMENTAL_HERO_POISON_ROSE, EFFECT_RULE_MUST_BE_ATTACKED, 0, 0 },", _read(REGISTRY_INC))

    def test_legacy_rose_files_are_removed_and_hooks_do_not_name_it(self):
        for rel in ROSE_LEGACY:
            self.assertFalse((ROOT / rel).exists(), rel)
        for path in (BATTLE_HOOKS, DUEL_HELPERS):
            text = _read(path)
            self.assertNotIn("PoisonRose", text, path.name)
            self.assertNotIn("POISON_ROSE", text, path.name)

    def test_rose_layouts_are_registered(self):
        table = _read(TABLE)
        for name in ROSE_LAYOUTS:
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table, name)

    def test_rose_records(self):
        status = [e for e in json.loads(_read(GX_STATUS))["cards"] if e["cardId"] == "ELEMENTAL_HERO_POISON_ROSE"][0]
        self.assertEqual(status["status"], "CONVERTED")
        self.assertEqual(status["batch"], "INF19")
        conv = [e for e in json.loads(_read(GX_CONVERSIONS))["cards"] if e["cardId"] == "ELEMENTAL_HERO_POISON_ROSE"]
        self.assertEqual(len(conv), 1)
        self.assertIn("ELEMENTAL_HERO_POISON_ROSE", json.loads(_read(NOTES))["notes"])

    def test_rose_tally_rows_dropped(self):
        self.assertNotIn("`Elemental HERO Poison Rose`", _read(TALLY))


class CourtOfJusticeRows(unittest.TestCase):
    def test_activate_row_is_a_stays_on_field_placement(self):
        act = [r for r in _rows("COURT_OF_JUSTICE") if r["trigger"] == "ACTIVATE"]
        self.assertEqual(act, [{"cardId": "COURT_OF_JUSTICE", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
                                "steps": []}])

    def test_spell_ignition_row_is_the_valhalla_shape(self):
        ign = [r for r in _rows("COURT_OF_JUSTICE") if r["trigger"] == "SPELL_IGNITION"]
        self.assertEqual(len(ign), 1)
        self.assertEqual(ign[0]["opt"], True)
        self.assertEqual(ign[0]["steps"], [
            {"op": "SK_REQUIRE", "own_monster": {"card_kind": "MONSTER", "type": "FAIRY", "level_max": 1, "face_up_only": True}},
            {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "pick": True, "filter": {"card_kind": "MONSTER", "type": "FAIRY"}}])

    def test_legacy_court_files_and_hooks_are_removed(self):
        for rel in COURT_LEGACY:
            self.assertFalse((ROOT / rel).exists(), rel)
        for path in (CODE_HOOKS, ROOT / "src_custom" / "code_803F02C_hooks.c", ROOT / "src_custom" / "duel_helpers.c",
                     ROOT / "src_custom" / "turn_effect_hooks.c", ROOT / "src_custom" / "card_hooks.c"):
            text = _read(path)
            self.assertNotIn("CourtOfJustice", text, path.name)
            self.assertNotIn("COURT_OF_JUSTICE", text, path.name)

    def test_court_ram_is_removed_from_the_iwram_map(self):
        text = _read(IWRAM_MAP)
        self.assertNotIn("gCourtOfJusticeIgnitionPending", text)
        self.assertNotIn("gCourtOfJusticeHandPlacementActive", text)

    def test_court_layouts_are_registered(self):
        table = _read(TABLE)
        for name in COURT_LAYOUTS:
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table, name)

    def test_court_records(self):
        status = [e for e in json.loads(_read(GX_STATUS))["cards"] if e["cardId"] == "COURT_OF_JUSTICE"][0]
        self.assertEqual(status["status"], "CONVERTED")
        self.assertEqual(status["batch"], "INF19")
        conv = [e for e in json.loads(_read(GX_CONVERSIONS))["cards"] if e["cardId"] == "COURT_OF_JUSTICE"]
        self.assertEqual(len(conv), 1)
        self.assertIn("COURT_OF_JUSTICE", json.loads(_read(NOTES))["notes"])

    def test_court_tally_row_dropped(self):
        self.assertNotIn("`Court Of Justice`", _read(TALLY))


class BubblemanRows(unittest.TestCase):
    def test_hand_ignition_is_the_only_card_special_summon(self):
        hand = [r for r in _rows("ELEMENTAL_HERO_BUBBLEMAN") if r["trigger"] == "HAND_IGNITION"]
        self.assertEqual(len(hand), 1)
        self.assertIs(hand[0]["opt"], False)
        self.assertEqual(hand[0]["steps"], [
            {"op": "SK_REQUIRE", "who": "SELF", "hand_max": 1},
            {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "filter": {"card_kind": "MONSTER", "card_id": "ELEMENTAL_HERO_BUBBLEMAN"}}])

    def test_summon_draw_row_needs_no_other_card_and_an_empty_hand(self):
        summon = [r for r in _rows("ELEMENTAL_HERO_BUBBLEMAN") if r["trigger"] == "ON_SUMMON"]
        self.assertEqual(len(summon), 1)
        self.assertIs(summon[0]["optional"], True)
        self.assertEqual(summon[0]["steps"], [
            {"op": "SK_REQUIRE", "who": "SELF", "hand_max": 0},
            {"op": "SK_REQUIRE", "no_other_own_cards": True},
            {"op": "SK_DRAW", "who": "SELF", "count": 2}])

    def test_generated_steps_carry_the_new_requirement(self):
        self.assertIn("{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_NO_OTHER_OWN_CARDS, 0, 0, 0 },", _read(SCRIPTS_TABLE))

    def test_legacy_bubbleman_files_and_monster_effect_branch_are_removed(self):
        for rel in BUBBLEMAN_LEGACY:
            self.assertFalse((ROOT / rel).exists(), rel)
        text = _read(ROOT / "src_custom" / "monster_effect_hooks.c")
        self.assertNotIn("MONSTER_EFFECT_BUBBLEMAN", text)
        self.assertNotIn("Bubbleman", text)
        self.assertIn("MONSTER_EFFECT_UNUSED_BUBBLEMAN", _read(ROOT / "include" / "constants" / "monster_effects.h"))

    def test_bubbleman_layouts_are_registered(self):
        table = _read(TABLE)
        for name in BUBBLEMAN_LAYOUTS:
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table, name)

    def test_bubbleman_records(self):
        status = [e for e in json.loads(_read(GX_STATUS))["cards"] if e["cardId"] == "ELEMENTAL_HERO_BUBBLEMAN"][0]
        self.assertEqual(status["status"], "CONVERTED")
        self.assertEqual(status["batch"], "INF19")
        conv = [e for e in json.loads(_read(GX_CONVERSIONS))["cards"] if e["cardId"] == "ELEMENTAL_HERO_BUBBLEMAN"]
        self.assertEqual(len(conv), 1)
        self.assertIn("ELEMENTAL_HERO_BUBBLEMAN", json.loads(_read(NOTES))["notes"])

    def test_bubbleman_tally_row_dropped(self):
        self.assertNotIn("`Elemental HERO Bubbleman`", _read(TALLY))


class DestinyHeroDiskCommanderDeferred(unittest.TestCase):
    """INF19 deferred Disk Commander (block B). INF20 builds the per-entry once-per-duel mark and converts it: these pins
    now check the converted state (the INF19 record is superseded by INF20)."""

    def test_legacy_is_removed_and_one_trigger_once_per_duel_row_exists(self):
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "destiny_hero_disk_commander.c").exists())
        rows = _rows("DESTINY_HERO_DISK_COMMANDER")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0].get("trigger"), "ON_SUMMON")
        self.assertTrue(rows[0].get("once_per_duel"))

    def test_trigger_once_per_duel_is_allowed_by_the_generator(self):
        generator = (ROOT / "tools" / "generate_effect_scripts.py").read_text(encoding="utf-8")
        self.assertIn('if s["once_per_duel"] is not True:', generator)

    def test_converted_record_names_the_per_entry_mark(self):
        status = [e for e in json.loads(_read(GX_STATUS))["cards"] if e["cardId"] == "DESTINY_HERO_DISK_COMMANDER"][0]
        self.assertEqual(status["status"], "CONVERTED")
        self.assertEqual(status["batch"], "INF20")
        self.assertIn("per script entry", status["inf20_reason"])


if __name__ == "__main__":
    unittest.main()
