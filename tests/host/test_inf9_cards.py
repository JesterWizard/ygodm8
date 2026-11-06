"""INF9: Atlantean Attack Squad (PERMANENT scan) and Morphtronic Bind (flip row plus RULE grant) converted; Block A (field_not
and self_controls_no_monster while kinds) with Elemental HERO Captain Gold converted (Evil HERO Adusted Gold DEFERRED, its
clause kind is built but no row uses it); Block B (set_to with pick, UNTIL_EOT) with Cybernetic Magician converted; Block C
(exact and SELF pick for SK_RETURN_TO_DECK HAND) with Moray of Greed converted. Layouts 490 to 502."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
EFFECT_H = ROOT / "include" / "effect.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
GEN = ROOT / "tools" / "generate_effect_scripts.py"
CAPTAIN_GATE = ROOT / "src_custom" / "activated_effects" / "elemental_hero_captain_gold_gate.c"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"

INF9_CARDS = ("ATLANTEAN_ATTACK_SQUAD", "MORPHTRONIC_BIND", "ELEMENTAL_HERO_CAPTAIN_GOLD", "CYBERNETIC_MAGICIAN", "MORAY_OF_GREED")
LEGACY_FILES = (
    "src_custom/activated_effects/atlantean_attack_squad.c",
    "include/atlantean_attack_squad.h",
    "src_custom/trap_effects/morphtronic_bind.c",
    "include/morphtronic_bind.h",
    "src_custom/permanent_effects/elemental_hero_captain_gold.c",
    "src_custom/activated_effects/cybernetic_magician.c",
    "src_custom/spell_effects/moray_of_greed.c",
)


def _rows(card):
    return [s for s in json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"] if s.get("cardId") == card]


class Part1Rows(unittest.TestCase):
    def test_atlantean_permanent_scan(self):
        rows = _rows("ATLANTEAN_ATTACK_SQUAD")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "PERMANENT")
        self.assertEqual(row["while"], {"self_controls_monster": {"card_kind": "MONSTER",
                                                                  "types": ["FISH", "SEA_SERPENT", "AQUA"],
                                                                  "face_up_only": True}})
        step = row["steps"][0]
        self.assertEqual((step["op"], step["stat"], step["amount"], step["mode"], step["this_card"]),
                         ("SK_STAT_DELTA", "ATK", 800, "SCAN", True))

    def test_morphtronic_bind_rows(self):
        rows = _rows("MORPHTRONIC_BIND")
        self.assertEqual(len(rows), 2)
        flip = [r for r in rows if r["trigger"] == "TRAP_ON_OPP_TURN_START"]
        self.assertEqual(len(flip), 1)
        self.assertEqual((flip[0]["kind"], flip[0]["copy"], flip[0]["stays_on_field"]), ("TRAP", "SET", True))
        rule = [r for r in rows if r["trigger"] == "RULE"]
        self.assertEqual(len(rule), 1)
        self.assertEqual(rule[0]["rules"], ["CANNOT_ATTACK", "CANNOT_CHANGE_POSITION"])
        self.assertEqual(rule[0]["grant"], {"who": "OPP", "filter": {"card_kind": "MONSTER", "level_min": 4}})
        self.assertEqual(rule[0]["while"], {"self_controls_monster": {"card_kind": "MONSTER",
                                                                      "name_contains": "Morphtronic",
                                                                      "face_up_only": True}})

    def test_captain_gold_rows(self):
        rows = _rows("ELEMENTAL_HERO_CAPTAIN_GOLD")
        hand = [r for r in rows if r["trigger"] == "HAND_IGNITION"]
        self.assertEqual(len(hand), 1)
        self.assertFalse(hand[0]["opt"])
        self.assertEqual(hand[0]["canActivate"], "CanActivateELEMENTAL_HERO_CAPTAIN_GOLD")
        self.assertEqual([s["op"] for s in hand[0]["steps"]], ["SK_DISCARD_SELF", "SK_SEARCH"])
        self.assertEqual(hand[0]["steps"][1]["filter"], {"card_id": "SKYSCRAPER"})
        field = [r for r in rows if r["trigger"] == "PERMANENT"]
        self.assertEqual(len(field), 1)
        self.assertEqual(field[0]["while"], {"field_not": "CUSTOM_SKYSCRAPER"})
        self.assertEqual(field[0]["steps"], [{"op": "SK_DESTROY", "this_card": True}])

    def test_captain_gate_needs_player_turn_and_deck_skyscraper(self):
        text = CAPTAIN_GATE.read_text(encoding="utf-8")
        self.assertIn("gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER]", text)
        self.assertIn("Duel_FindDeckCardIndex(ACTIVE_DUELIST, SKYSCRAPER) >= 0", text)

    def test_cybernetic_magician_row(self):
        rows = _rows("CYBERNETIC_MAGICIAN")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "IGNITION")
        discard, stat = rows[0]["steps"]
        self.assertEqual(discard, {"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True})
        self.assertEqual(stat, {"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 2000, "mode": "UNTIL_EOT", "who": "BOTH",
                                "pick": True, "filter": {"card_kind": "MONSTER", "face_up_only": True}})

    def test_moray_of_greed_row(self):
        rows = _rows("MORAY_OF_GREED")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "ACTIVATE")
        ret, draw = rows[0]["steps"]
        self.assertEqual(ret, {"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "HAND", "count": 2, "exact": True,
                               "pick": True, "filter": {"card_kind": "MONSTER", "attribute": "AQUA"}})
        self.assertEqual(draw, {"op": "SK_DRAW", "who": "SELF", "count": 3})


class LegacyRemoved(unittest.TestCase):
    def test_legacy_files_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_no_legacy_references(self):
        for rel, names in (
            ("src_custom/duel_helpers.c", ("AtlanteanAttackSquad",)),
            ("src_custom/monster_effect_hooks.c", ("ATLANTEAN_ATTACK_SQUAD", "CYBERNETIC_MAGICIAN")),
            ("src_custom/duel_attack_restrictions.c", ("MorphtronicBind",)),
            ("src_custom/continuous_trap_turn_start.c", ("MORPHTRONIC_BIND",)),
            ("src_custom/permanent_effect_hooks.c", ("CaptainGold",)),
            ("src_custom/code_8043EF4_hooks.c", ("CAPTAIN_GOLD",)),
        ):
            text = (ROOT / rel).read_text(encoding="utf-8")
            for name in names:
                self.assertNotIn(name, text, f"{rel} still names {name}")

    def test_tally_rows_removed(self):
        text = TALLY.read_text(encoding="utf-8")
        for name in ("`Atlantean Attack Squad`", "`Morphtronic Bind`", "`Elemental HERO Captain Gold`",
                     "`Cybernetic Magician`", "`Moray Of Greed`"):
            self.assertNotIn(name, text)
        self.assertIn("- `678` effects", text)  # INF16: Power Filter, Amazoness Shamanism and Evil HERO Infernal Sniper rows dropped (700 -> 697)  # INF14: Destiny Draw, Dunker, Stele and Oil rows dropped (704 -> 700)  # INF12: Poison of the Old Man row dropped (707 -> 706)  # INF13: Overflowing Treasure and Gravekeepers Nobleman rows dropped (706 -> 704)


class BlockA(unittest.TestCase):
    def test_while_kinds_and_enum_slots(self):
        text = EFFECT_H.read_text(encoding="utf-8")
        self.assertIn("EFFECT_WHILE_FIELD_NOT,", text)
        self.assertIn("EFFECT_WHILE_SELF_CONTROLS_NO_MONSTER,", text)
        self.assertLess(text.index("EFFECT_WHILE_SELF_CONTROLS_MONSTER,"), text.index("EFFECT_WHILE_FIELD_NOT,"))
        self.assertLess(text.index("EFFECT_WHILE_FIELD_NOT,"), text.index("EFFECT_WHILE_SELF_CONTROLS_NO_MONSTER,"))

    def test_effect_whilehold_cases(self):
        text = EFFECT_C.read_text(encoding="utf-8")
        self.assertIn("case EFFECT_WHILE_FIELD_NOT:", text)
        self.assertIn("return gDuel.field != cond->param;", text)
        self.assertIn("return !WhileSelfControlsMonster(ownFixed, ownerZone, cond->param);", text)

    def test_generator_field_not_accepts_custom_names(self):
        text = GEN.read_text(encoding="utf-8")
        self.assertIn("def _custom_field_names()", text)
        self.assertIn('"field_not": "FIELD_NOT"', text)
        self.assertIn('"self_controls_no_monster": "SELF_CONTROLS_NO_MONSTER"', text)

    def test_adusted_gold_is_converted_in_inf10(self):
        # INF10 converted Evil HERO Adusted Gold (two rows); the INF9 deferral is superseded. Legacy file removed in INF10.
        self.assertEqual(len(_rows("EVIL_HERO_ADUSTED_GOLD")), 2)
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "evil_hero_adusted_gold.c").exists())


class BlockB(unittest.TestCase):
    def test_runtime_set_to_pick_branch(self):
        text = OPS_C.read_text(encoding="utf-8")
        self.assertIn("else if (pick && (step->a2 & EFFECT_STAT_DELTA_SET_TO))", text)
        self.assertIn("total = (s32)step->s0 - (s32)Duel_GetZoneFinalAtk(picked);", text)
        self.assertIn("StatDeltaSetToAiPick(step, run)", text)
        self.assertNotIn("gFixedZones", text[text.index("StatDeltaSetToAiPick(const"):text.index("StatDeltaSetToAiPick(const") + 900])

    def test_generator_set_to_pick_encoding(self):
        text = GEN.read_text(encoding="utf-8")
        self.assertIn('"EFFECT_STAT_DELTA_SET_TO | EFFECT_STAT_DELTA_PICK", str(step["set_to"])', text)


class BlockC(unittest.TestCase):
    def test_runtime_exact_and_self_pick(self):
        text = OPS_C.read_text(encoding="utf-8")
        self.assertIn("static enum DuelActionResult ReturnHandToDeckPickSelf(", text)
        self.assertIn("if (step->a0 == EFFECT_WHO_SELF && step->a1 == EFFECT_ZONE_HAND)", text)
        self.assertIn("if (plain.s0 == EFFECT_STEP_EXACT)\n      return CountHandGateTargets(plain.a0, plain.filter, run, SK_FLAG_SKIP_GODS) + HandAddCredit(&plain, handAdded) >= plain.a2;",
                      text)

    def test_generator_exact_return_and_self_pick(self):
        text = GEN.read_text(encoding="utf-8")
        self.assertIn('EXACT_OPS = frozenset({"SK_BANISH", "SK_DISCARD", "SK_ADD_FROM_GY", "SK_RETURN_TO_DECK"})', text)
        self.assertIn('"SK_RETURN_TO_DECK": {"keys": {"who", "zone", "count", "filter", "pick", "picker", "all", "exact"}',
                      text)
        self.assertIn("RETURN_HAND_PICK_MAX = 2", text)


class Layouts(unittest.TestCase):
    def test_layouts_490_to_502_registered(self):
        c = LAYOUTS_C.read_text(encoding="utf-8")
        table = TABLE.read_text(encoding="utf-8")
        names = re.findall(r"const struct TimedDuelLayout sScreenshotLayout_(INF9\w+) APPEND_RODATA", c)
        self.assertEqual(len(names), 13)
        for name in names:
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}", table)
        self.assertEqual(table.count("MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_INF9"), 13)


if __name__ == "__main__":
    unittest.main()
