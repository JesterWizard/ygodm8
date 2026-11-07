"""INF18: the HAND_IGNITION and PERMANENT conversions (Zeradias, Herald of Heaven first).

Block 1 (ZERADIAS_HERALD_OF_HEAVEN): two manifest rows, the same shape as Elemental HERO Captain Gold (INF9). The HAND_IGNITION row
discards the card (SK_DISCARD_SELF) and searches The Sanctuary in the Sky (SK_SEARCH count 1, the Deck); its canActivate gate
(src_custom/activated_effects/zeradias_herald_of_heaven_gate.c) keeps the legacy player-only hand path. The PERMANENT row destroys
the card (SK_DESTROY this_card) while CUSTOM_SANCTUARY_IN_THE_SKY is not the active field (while field_not).

Proofs are emulator layouts 581 to 584 (documentation/effect-data-system.md, INF18 section)."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SCRIPTS_TABLE = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
GATE_C = ROOT / "src_custom" / "activated_effects" / "zeradias_herald_of_heaven_gate.c"
LEGACY_C = ROOT / "src_custom" / "activated_effects" / "zeradias_herald_of_heaven.c"
LEGACY_H = ROOT / "include" / "zeradias_herald_of_heaven.h"
CODE_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
MONSTER_HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
GX_STATUS = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
FIVEDS_STATUS = ROOT / "documentation" / "card_streamlining" / "fiveds_research_status.json"
GX_CONVERSIONS = ROOT / "documentation" / "card_streamlining" / "gx_conversions.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"


def _read(path):
    return path.read_text(encoding="utf-8")


class ZeradiasRows(unittest.TestCase):
    def setUp(self):
        self.rows = [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == "ZERADIAS_HERALD_OF_HEAVEN"]

    def test_two_rows_with_the_captain_gold_shape(self):
        self.assertEqual(len(self.rows), 2)
        hand = [r for r in self.rows if r["trigger"] == "HAND_IGNITION"][0]
        self.assertEqual(hand["canActivate"], "CanActivateZERADIAS_HERALD_OF_HEAVEN")
        self.assertIs(hand["opt"], False)
        self.assertEqual(hand["steps"], [{"op": "SK_DISCARD_SELF"},
                                         {"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "THE_SANCTUARY_IN_THE_SKY"}}])
        field = [r for r in self.rows if r["trigger"] == "PERMANENT"][0]
        self.assertEqual(field["while"], {"field_not": "CUSTOM_SANCTUARY_IN_THE_SKY"})
        self.assertEqual(field["steps"], [{"op": "SK_DESTROY", "this_card": True}])

    def test_generated_tables_carry_both_rows(self):
        registry = _read(REGISTRY_INC)
        self.assertIn("ZERADIAS_HERALD_OF_HEAVEN", re.findall(r"\{ (\w+) \}", registry[registry.find("sEffectHandIgnitionRows"):]))
        self.assertIn("CanActivateZERADIAS_HERALD_OF_HEAVEN", _read(SCRIPTS_TABLE))

    def test_gate_keeps_the_player_turn_and_the_deck_search(self):
        text = _read(GATE_C)
        self.assertIn("u8 CanActivateZERADIAS_HERALD_OF_HEAVEN(void)", text)
        self.assertIn("gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER]", text)
        self.assertIn("Duel_FindDeckCardIndex(ACTIVE_DUELIST, THE_SANCTUARY_IN_THE_SKY) >= 0", text)


class ZeradiasLegacyRemoved(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        self.assertFalse(LEGACY_C.exists())
        self.assertFalse(LEGACY_H.exists())

    def test_no_legacy_hooks_remain(self):
        for path in (CODE_HOOKS, MONSTER_HOOKS, EVENTS_C):
            self.assertNotIn("ZERADIAS_HERALD_OF_HEAVEN", _read(path), path.name)
        self.assertNotIn("TryMaintainZeradiasHeraldOfHeaven", _read(EVENTS_C))
        self.assertNotIn("zeradias_herald_of_heaven.h", _read(EVENTS_C))
        self.assertNotIn("TryActivateZERADIAS_HERALD_OF_HEAVEN", _read(CODE_HOOKS))
        self.assertNotIn("ActivateZERADIAS_HERALD_OF_HEAVEN", _read(MONSTER_HOOKS))
        self.assertNotIn("CanActivateZERADIAS_HERALD_OF_HEAVEN", _read(MONSTER_HOOKS))


class ZeradiasBookkeeping(unittest.TestCase):
    def test_layouts_581_to_584_are_declared_and_registered(self):
        table = _read(TABLE)
        decl = _read(LAYOUTS_C)
        header = _read(LAYOUTS_H)
        for name in ("INF18ZeraHandYes", "INF18ZeraHandCtl", "INF18ZeraFieldYes", "INF18ZeraFieldCtl"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", decl)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table)
        self.assertLess(table.index("sScreenshotLayout_INF17AceTwoMonYes"), table.index("sScreenshotLayout_INF18ZeraHandYes"))

    def test_tally_row_removed(self):
        text = _read(TALLY)
        self.assertNotIn("Zeradias Herald Of Heaven", text)
        self.assertIn("- `666` effects", text)

    def test_records_and_notes(self):
        status = json.loads(_read(GX_STATUS))["cards"]
        rec = [r for r in status if r["cardId"] == "ZERADIAS_HERALD_OF_HEAVEN"][0]
        self.assertEqual(rec["status"], "CONVERTED")
        self.assertEqual(rec["batch"], "INF18")
        conv = [c for c in json.loads(_read(GX_CONVERSIONS))["cards"] if c.get("cardId") == "ZERADIAS_HERALD_OF_HEAVEN"]
        self.assertEqual(len(conv), 1)
        self.assertEqual(conv[0]["batch"], "INF18")
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes["ZERADIAS_HERALD_OF_HEAVEN"]], ["HAND_IGNITION", "PERMANENT"])


HARPIE_QUEEN_GATE_C = ROOT / "src_custom" / "activated_effects" / "harpie_queen_gate.c"
HARPIE_QUEEN_LEGACY_C = ROOT / "src_custom" / "activated_effects" / "harpie_queen.c"
KING_GATE_C = ROOT / "src_custom" / "activated_effects" / "king_of_the_swamp_gate.c"
MONSTER_EFFECT_HOOKS_PATH = MONSTER_HOOKS


class HarpieQueenAndKingOfTheSwamp(unittest.TestCase):
    def _rows(self, card):
        return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card]

    def test_harpie_queen_hand_row(self):
        rows = self._rows("HARPIE_QUEEN")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "HAND_IGNITION")
        self.assertEqual(rows[0]["canActivate"], "CanActivateHARPIE_QUEEN")
        self.assertEqual(rows[0]["steps"], [{"op": "SK_DISCARD_SELF"},
                                            {"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "HARPIES_HUNTING_GROUND"}}])

    def test_king_of_the_swamp_hand_row(self):
        rows = self._rows("KING_OF_THE_SWAMP")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "HAND_IGNITION")
        self.assertEqual(rows[0]["canActivate"], "CanActivateKING_OF_THE_SWAMP")
        self.assertEqual(rows[0]["steps"], [{"op": "SK_DISCARD_SELF"},
                                            {"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "POLYMERIZATION"}}])

    def test_gates_keep_the_player_turn(self):
        for path, fn, card in ((HARPIE_QUEEN_GATE_C, "CanActivateHARPIE_QUEEN", "HARPIES_HUNTING_GROUND"),
                               (KING_GATE_C, "CanActivateKING_OF_THE_SWAMP", "POLYMERIZATION")):
            text = _read(path)
            self.assertIn(f"u8 {fn}(void)", text)
            self.assertIn("gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER]", text)
            self.assertIn(f"Duel_FindDeckCardIndex(ACTIVE_DUELIST, {card}) >= 0", text)

    def test_harpie_queen_legacy_removed(self):
        self.assertFalse(HARPIE_QUEEN_LEGACY_C.exists())
        for path in (CODE_HOOKS, MONSTER_EFFECT_HOOKS_PATH):
            text = _read(path)
            self.assertNotIn("TryActivateHARPIE_QUEENFromHand", text)
            self.assertNotIn("ActivateHARPIE_QUEENEffect", text)
            self.assertNotIn("CanActivateHARPIE_QUEEN(void)", text)
            self.assertNotIn("canActivate = CanActivateHARPIE_QUEEN", text)

    def test_harpie_perfumer_name_clause_kept(self):
        text = _read(ROOT / "src_custom" / "permanent_effects" / "harpie_perfumer.c")
        self.assertIn("case HARPIE_QUEEN:", text)

    def test_layouts_585_to_588_registered(self):
        table = _read(TABLE)
        decl = _read(LAYOUTS_C)
        for name in ("INF18HarpieQueenHandYes", "INF18HarpieQueenHandCtl", "INF18KingSwampHandYes", "INF18KingSwampHandCtl"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", decl)
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table)

    def test_records_and_notes(self):
        gx = {r["cardId"]: r for r in json.loads(_read(GX_STATUS))["cards"]}
        self.assertEqual(gx["KING_OF_THE_SWAMP"]["status"], "CONVERTED")
        self.assertEqual(gx["KING_OF_THE_SWAMP"]["batch"], "INF18")
        fiveds = {r["cardId"]: r for r in json.loads(_read(FIVEDS_STATUS))["cards"]}
        self.assertEqual(fiveds["HARPIE_QUEEN"]["status"], "CONVERTED")
        self.assertEqual(fiveds["HARPIE_QUEEN"]["batch"], "INF18")
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes["HARPIE_QUEEN"]], ["HAND_IGNITION"])
        self.assertEqual([n["entry"] for n in notes["KING_OF_THE_SWAMP"]], ["HAND_IGNITION"])
        tally = _read(TALLY)
        self.assertNotIn("Harpie Queen", tally)
        self.assertIn("- `666` effects", tally)


class TyrannoInfinityRow(unittest.TestCase):
    def test_row_is_the_golden_homunculus_shape(self):
        rows = [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == "TYRANNO_INFINITY"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "PERMANENT")
        self.assertEqual(rows[0]["steps"], [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 1000, "mode": "SCAN", "this_card": True,
                                             "per": {"who": "SELF", "zone": "BANISHED",
                                                     "filter": {"card_kind": "MONSTER", "type": "DINOSAUR"}}}])

    def test_legacy_removed(self):
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "tyranno_infinity.c").exists())
        self.assertFalse((ROOT / "include" / "tyranno_infinity.h").exists())
        self.assertNotIn("TyrannoInfinity_ApplyDynamicZoneStats", _read(ROOT / "src_custom" / "duel_helpers.c"))
        self.assertNotIn("TYRANNO_INFINITY", _read(MONSTER_HOOKS))

    def test_layouts_589_to_591_registered(self):
        table = _read(TABLE)
        decl = _read(LAYOUTS_C)
        for name in ("INF18TyrannoDinoYes", "INF18TyrannoNonDinoCtl", "INF18TyrannoAiDinoCtl"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", decl)
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table)

    def test_records_and_notes(self):
        fiveds = {r["cardId"]: r for r in json.loads(_read(FIVEDS_STATUS))["cards"]}
        self.assertEqual(fiveds["TYRANNO_INFINITY"]["status"], "CONVERTED")
        self.assertEqual(fiveds["TYRANNO_INFINITY"]["batch"], "INF18")
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes["TYRANNO_INFINITY"]], ["PERMANENT"])
        self.assertNotIn("Tyranno Infinity", _read(TALLY))


class AncientGearBlock1(unittest.TestCase):
    def test_generator_allows_require_on_hand_and_gy_ignition(self):
        text = _read(GENERATOR)
        self.assertIn('"HAND_IGNITION", "GY_IGNITION"}) | TRAP_EVENT_TRIGGERS', text)

    def test_row_and_gate(self):
        rows = [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == "ANCIENT_GEAR"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "HAND_IGNITION")
        self.assertIs(rows[0]["opt"], False)
        self.assertEqual(rows[0]["steps"], [
            {"op": "SK_REQUIRE", "own_monster": {"card_kind": "MONSTER", "name_contains": "Ancient Gear"}},
            {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1, "filter": {"card_id": "ANCIENT_GEAR"}}])
        gate = _read(ROOT / "src_custom" / "activated_effects" / "ancient_gear_gate.c")
        self.assertIn("u8 CanActivateANCIENT_GEAR(void)", gate)
        self.assertIn("gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER]", gate)

    def test_legacy_removed(self):
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "ancient_gear.c").exists())
        self.assertNotIn("TrySpecialSummonAncientGearFromHand", _read(CODE_HOOKS))
        self.assertNotIn("CanActivateANCIENT_GEAR(void);", _read(MONSTER_HOOKS))
        self.assertNotIn("ActivateANCIENT_GEAREffect", _read(MONSTER_HOOKS))

    def test_layouts_and_records(self):
        decl = _read(LAYOUTS_C)
        table = _read(TABLE)
        for name in ("INF18AGYes", "INF18AGNoGearCtl", "INF18AGAiGearCtl"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", decl)
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table)
        gx = {r["cardId"]: r for r in json.loads(_read(GX_STATUS))["cards"]}
        self.assertEqual(gx["ANCIENT_GEAR"]["status"], "CONVERTED")
        self.assertEqual(gx["ANCIENT_GEAR"]["batch"], "INF18")
        self.assertEqual([n["entry"] for n in json.loads(_read(NOTES))["notes"]["ANCIENT_GEAR"]], ["HAND_IGNITION"])
        self.assertNotIn("Ancient Gear` | `src_custom/activated_effects/ancient_gear.c", _read(TALLY))


class FlareScarabAndStatDeltaPriorBit(unittest.TestCase):
    def test_row(self):
        rows = [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == "NEO_SPACIAN_FLARE_SCARAB"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["steps"], [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 400, "mode": "SCAN", "this_card": True,
                                             "per": {"who": "OPP", "zone": "SPELL_TRAP"}}])

    def test_legacy_removed(self):
        self.assertFalse((ROOT / "src_custom" / "permanent_effects" / "neo_spacian_flare_scarab.c").exists())
        self.assertNotIn("NeoSpacianFlareScarab_ApplyDynamicZoneStats", _read(ROOT / "src_custom" / "duel_helpers.c"))

    def test_prior_bit_tests_are_read_only_without_per(self):
        ops = _read(OPS_C)
        start = ops.index("static enum DuelActionResult StatDeltaOp(")
        body = ops[start:start + 9000]
        self.assertIn("if (!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_PRIOR) && ((step->a2 & EFFECT_STAT_DELTA_SET_TO)", body)
        self.assertIn("if (!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_PRIOR) && !(step->a2 & EFFECT_STAT_DELTA_SET_TO) && total == 0\n"
                      "      && !StatDeltaIsLastCardAmount(step))", body)  # DT2: LAST_CARD shares the PRIOR bit and is excluded here
        self.assertIn("(!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_PRIOR))))", body)

    def test_layouts_595_596_registered(self):
        decl = _read(LAYOUTS_C)
        table = _read(TABLE)
        for name in ("INF18FlareYes", "INF18FlareCtl"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", decl)
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table)


if __name__ == "__main__":
    unittest.main()
