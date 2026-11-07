"""PG32: Ground Collapse, Kaiser Colosseum, Mask of Dispel and Coffin Seller as skeleton rows; their legacy removed.

Pins the manifest rows and the encodings (SK_LOCK_ZONES, SK_MARK_TARGET, the marked_gone while, the MARKED_CONTROLLER who,
the OPP_MONSTER_CAP_BY_MINE RULE bit 33, the to_opp_gy TRAP_ON_CARD_SENT_TO_GY row), the query sites of the zone lock and the
Kaiser cap, the Makyura routing of Coffin Seller, the legacy files and symbols gone, the RAM moves and the AI-sim backup size,
the tally, the triage, the built and converted records, the notes, the approved popup_1 texts and the debug layouts.
Counts and end positions of the layouts are not pinned: layouts are found with tests/host/layout_helpers.py.
"""

import json
import re
import unittest
from pathlib import Path

from layout_helpers import SCRIPTS_MANIFEST, TALLY_MD, layout_index, mechanics_symbols, read_text, tally_rows

ROOT = Path(__file__).resolve().parents[2]
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_DATA = ROOT / "tools" / "card_data_manifest.json"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EFFECT_GLOBAL_RULES_C = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
ZONE_LOCK_C = ROOT / "src_custom" / "effect_system" / "effect_zone_lock.c"
MARK_TARGET_C = ROOT / "src_custom" / "effect_system" / "effect_mark_target.c"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
CODE_803F02C_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
CODE_8043EF4_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
BOARD_PLACEMENT_C = ROOT / "src_custom" / "board_placement.c"
AI_DECISION_C = ROOT / "src_custom" / "ai_decision" / "ai_decision_core.c"
MAKYURA_C = ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"

GROUND = "GROUND_COLLAPSE"
KAISER = "KAISER_COLOSSEUM"
MASK = "MASK_OF_DISPEL"
COFFIN = "COFFIN_SELLER"
CARDS = (GROUND, KAISER, MASK, COFFIN)

LEGACY_FILES = [
    "src_custom/spell_effects/ground_collapse.c", "include/ground_collapse.h",
    "src_custom/spell_effects/kaiser_colosseum.c", "include/kaiser_colosseum.h",
    "src_custom/spell_effects/mask_of_dispel.c",
    "src_custom/trap_effects/coffin_seller.c", "include/coffin_seller.h",
]
LEGACY_SYMBOLS = [
    "EffectGroundCollapse", "GroundCollapse_", "KaiserColosseum_", "EffectKaiserColosseum", "kaiser_colosseum.h",
    "EffectMaskOfDispel", "MaskOfDispel_", "TryApplyMaskOfDispelStandbyDamage", "ground_collapse.h", "mask_of_dispel.c",
    "EffectCoffinSeller", "TryApplyCoffinSellerOnFieldLeave", "ResolveCoffinSellerBattleEffect", "ClearCoffinSellerPending",
    "gPendingCoffinSellerDamageToPlayer", "gPendingCoffinSellerDamageToOpponent", "gCoffinSellerTriggeredLeaveMask",
    "AI_SIM_SIZE_COFFIN_LEAVE_MASK", "coffin_seller.h",
]
LAYOUT_NAMES = [
    "PG32CoffinAiMonsterControl", "PG32CoffinAiMonsterQuietControl", "PG32CoffinAiMonsterQuiet",
    "PG32CoffinAiMonsterQuietPlayerTop", "PG32CoffinDarkHoleControl", "PG32CoffinDarkHole", "PG32BlueEyesAloneQuiet",
    "PG32CoffinAiKuribohFaceUp", "PG32MaskControl", "PG32Mask", "PG32MaskTollTest", "PG32MaskChainEnergy",
    "PG32MaskBurningLand", "PG32MaskMoraleAiTrap", "PG32MaskOwnTargetControl", "PG32MaskOwnTarget",
    "PG32KaiserControl", "PG32Kaiser", "PG32KaiserGaiaControl", "PG32KaiserGaia",
    "PG32GroundCollapseControl", "PG32GroundCollapse",
    "PG32AiMorale", "PG32AiKaiser", "PG32AiGroundCollapse", "PG32AiMask", "PG32MakyuraCoffin", "PG32MakyuraCoffinControl",
]
AI_SPELL_TARGETS_C = ROOT / "src_custom" / "ai_spell_targets.c"
APPROVED_POPUP = {
    GROUND: "Select 2 Main Monster Zones on the field. Neither player can use the selected zones. "
            "You cannot select a zone that is occupied by a Monster Card.",
    KAISER: "If there is 1 or more monster(s) on the field of the controller of this card, his/her opponent cannot place a "
            "monster on the field if his/her number of monsters would exceed the number of monsters that are on the field of "
            "this card's controller. The cards that are already on the field before this card's activation are unaffected by "
            "this effect.",
    MASK: "Select 1 face-up Spell Card on the field. The controller of the Spell Card takes 500 points of damage during each "
          "of your Standby Phases. When the selected card is removed from the field, destroy this card.",
    COFFIN: "Each time a monster(s) is sent to your opponent's GY: Inflict 300 damage to your opponent.",
}


def _rows(card_id: str) -> list[dict]:
    return [s for s in json.loads(read_text(SCRIPTS_MANIFEST)).get("scripts", []) if s.get("cardId") == card_id]


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    end = text.index("\n}\n", start)
    return text[start:end]


class TestManifestRows(unittest.TestCase):
    def test_ground_collapse_row(self):
        rows = _rows(GROUND)
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "ACTIVATE")
        self.assertTrue(rows[0]["stays_on_field"])
        self.assertEqual(rows[0]["steps"], [{"op": "SK_LOCK_ZONES", "count": 2}])

    def test_kaiser_colosseum_rows(self):
        rows = _rows(KAISER)
        activate = next(r for r in rows if r["trigger"] == "ACTIVATE")
        rule = next(r for r in rows if r["trigger"] == "RULE")
        self.assertTrue(activate["stays_on_field"])
        self.assertEqual(activate["steps"], [])
        self.assertEqual(rule["rules"], ["OPP_MONSTER_CAP_BY_MINE"])

    def test_mask_of_dispel_rows(self):
        rows = _rows(MASK)
        self.assertEqual(sorted(r["trigger"] for r in rows), ["ACTIVATE", "ON_STANDBY", "PERMANENT"])
        activate = next(r for r in rows if r["trigger"] == "ACTIVATE")
        self.assertEqual(activate["steps"], [{"op": "SK_MARK_TARGET", "who": "BOTH", "pick": True,
                                              "filter": {"card_kind": "SPELL", "face_up_only": True, "exclude_self": True}}])
        standby = next(r for r in rows if r["trigger"] == "ON_STANDBY")
        self.assertEqual(standby["steps"], [{"op": "SK_CHANGE_LP", "who": "MARKED_CONTROLLER", "amount": -500}])
        destroy = next(r for r in rows if r["trigger"] == "PERMANENT")
        self.assertEqual(destroy["while"], {"marked_gone": True})
        self.assertEqual(destroy["steps"], [{"op": "SK_DESTROY", "this_card": True}])

    def test_coffin_seller_row(self):
        rows = _rows(COFFIN)
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "TRAP_ON_CARD_SENT_TO_GY")
        self.assertTrue(row["stays_on_field"])
        self.assertTrue(row["to_opp_gy"])
        self.assertEqual(row["event_filter"], {"card_kind": "MONSTER"})
        self.assertEqual(row["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -300}])


class TestEncodings(unittest.TestCase):
    def test_op_and_who_and_flag_encodings(self):
        self.assertIn("EFFECT_SCRIPT_SK_MARK_TARGET", read_text(EFFECT_SCRIPTS_H))
        self.assertIn("EFFECT_SCRIPT_SK_LOCK_ZONES", read_text(EFFECT_SCRIPTS_H))
        self.assertIn("EFFECT_WHO_MARKED_CONTROLLER = 7", read_text(EFFECT_SKELETON_H))
        self.assertIn("#define EFFECT_RULE_OPP_MONSTER_CAP_BY_MINE ((u64)1 << 33)", read_text(EFFECT_H))
        self.assertIn("EFFECT_WHILE_MARKED_GONE", read_text(EFFECT_H))
        self.assertIn("case EFFECT_WHILE_MARKED_GONE:", read_text(EFFECT_C))
        self.assertIn("EffectMarkTarget_Gone(ownerZone) == (cond->param == 0)", read_text(EFFECT_C))

    def test_skeleton_ops_have_run_step_and_gate_cases(self):
        ops = read_text(SKELETON_OPS_C)
        self.assertIn("EFFECT_SCRIPT_SK_LOCK_ZONES", ops)
        self.assertIn("EFFECT_SCRIPT_SK_MARK_TARGET", ops)
        self.assertIn("ChangeLpMarkedController", ops)


class TestZoneLockAndKaiserSites(unittest.TestCase):
    def test_zone_lock_storage_is_two_sides_by_five_zones_by_two(self):
        text = read_text(ZONE_LOCK_C)
        self.assertIn("gEffectZoneLockCells[rowIndex][col][slot]", text)
        self.assertIn("_kernel_malloc_ewram_array gEffectZoneLockCells, 20", read_text(RAM_MAP))

    def test_zone_lock_query_sites(self):
        self.assertIn("Effect_ZoneLocked(PLAYER_MONSTER_ROW, gDuelCursor.currentX)", read_text(CODE_8043EF4_C))
        self.assertIn("Effect_ZoneLocked(placedRow, placedCol)", read_text(CODE_8043EF4_C))
        self.assertIn("Effect_ZoneLocked(lockFixedRow, lockFixedCol)", read_text(DUEL_HELPERS_C))
        self.assertIn("Effect_ZoneLocked(dstFixedRow, dstFixedCol)", read_text(CODE_803F02C_C))
        self.assertIn("!Effect_ZoneLocked(fixedRow, (u8)fixedCol)", read_text(BOARD_PLACEMENT_C))
        self.assertIn("Effect_ZoneLocked(Duel_FixedMonsterRowForDuelist", read_text(AI_DECISION_C))

    def test_zone_lock_is_released_on_zone_leave(self):
        hooks = read_text(CODE_803F02C_C)
        self.assertIn("EffectZoneLock_OnZoneLeave(", hooks)
        self.assertIn("EffectMarkTarget_OnZoneLeave(", hooks)
        self.assertNotIn("MaskOfDispel", hooks)
        self.assertNotIn("Coffin", hooks)

    def test_kaiser_cap_sites(self):
        self.assertIn("!Effect_OppMonsterCapAllows(placedRow)", read_text(CODE_8043EF4_C))
        self.assertIn("!Effect_OppMonsterCapAllows(Duel_FixedMonsterRowForDuelist", read_text(DUEL_HELPERS_C))
        self.assertIn("!Effect_OppMonsterCapAllows(dstFixedRow)", read_text(CODE_803F02C_C))
        text = read_text(EFFECT_GLOBAL_RULES_C)
        self.assertIn("Effect_ZoneHasRule(zone, EFFECT_RULE_OPP_MONSTER_CAP_BY_MINE)", text)
        body = _function_body(text, "u8 Effect_OppMonsterCapAllows(u8 fixedMonsterRow)")
        self.assertIn("MonsterCapControllerAt(", body)

    def test_mask_storage_is_per_backrow_zone(self):
        text = read_text(MARK_TARGET_C)
        self.assertIn("gEffectMarkCell[rowIndex][col] = ", text)
        self.assertIn("gEffectMarkCardId[rowIndex][col] = CARD_NONE", text)
        ram = read_text(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectMarkCell, 10", ram)
        self.assertIn("_kernel_malloc_ewram_array gEffectMarkCardId, 20", ram)


class TestMakyuraCoffinSeller(unittest.TestCase):
    def test_coffin_is_played_by_makyura_as_a_continuous_trap(self):
        text = read_text(MAKYURA_C)
        flip = _function_body(text, "static u8 TrapNeedsMakyuraContinuousFlip(u16 trapId)")
        self.assertIn("case COFFIN_SELLER:", flip)
        immediate = _function_body(text, "static u8 TrapHasImmediateSpellEffectHandler(u16 trapId)")
        self.assertNotIn("COFFIN_SELLER", immediate)

    def test_no_coffin_spell_dispatch_case_is_left(self):
        self.assertNotIn("case COFFIN_SELLER:", read_text(ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"))


class TestRemovedLegacy(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            with self.subTest(file=rel):
                self.assertFalse((ROOT / rel).exists())

    def test_legacy_symbols_are_gone_from_src_custom_and_include(self):
        for symbol in LEGACY_SYMBOLS:
            for folder in ("src_custom", "include"):
                for path in (ROOT / folder).rglob("*"):
                    if path.suffix not in (".c", ".h", ".inc") or "generated" in path.parts or "__pycache__" in path.parts:
                        continue
                    if path.name in ("card_description_data_generated.inc",):
                        continue
                    with self.subTest(symbol=symbol, path=str(path)):
                        self.assertNotIn(symbol, path.read_text(encoding="utf-8", errors="replace"))

    def test_ram_map_moves_and_drops_the_coffin_stores(self):
        ram = read_text(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectMarkCell, 10", ram)
        self.assertIn("_kernel_malloc_ewram_array gEffectMarkCardId, 20", ram)
        self.assertIn("_kernel_malloc_ewram_array gEffectZoneLockCells, 20", ram)
        for name in ("gPendingCoffinSellerDamageToPlayer", "gPendingCoffinSellerDamageToOpponent",
                     "gCoffinSellerTriggeredLeaveMask"):
            with self.subTest(name=name):
                self.assertNotIn(name, ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x645", ram)

    def test_ai_backup_size_and_new_entries(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x645", read_text(AI_BACKUP_H))
        backup = read_text(AI_BACKUP_C)
        self.assertIn("gEffectMarkCell", backup)
        self.assertIn("gEffectMarkCardId", backup)
        self.assertIn("gEffectZoneLockCells", backup)
        self.assertNotIn("gCoffinSellerTriggeredLeaveMask", backup)

    def test_turn_hook_has_no_mask_standby_call(self):
        text = read_text(TURN_HOOKS_C)
        self.assertNotIn("TryApplyMaskOfDispelStandbyDamage", text)


class TestTallyTriageAndRecords(unittest.TestCase):
    def test_tally_drops_the_four_rows(self):
        text = read_text(TALLY_MD)
        for name in ("Ground Collapse", "Kaiser Colosseum", "Mask Of Dispel", "Coffin Seller"):
            with self.subTest(name=name):
                self.assertFalse(any(f"`{name}`" in row for row in tally_rows(text)))
        self.assertIn("- `668` effects", text)  # INF16: Power Filter, Amazoness Shamanism and Evil HERO Infernal Sniper rows dropped (700 -> 697)  # INF14: Destiny Draw, Dunker, Stele and Oil rows dropped (704 -> 700)  # INF12: Poison of the Old Man row dropped (707 -> 706)  # INF6: 724 -> 721 (Golden, Helios, Heat rows dropped). INF5 (Pot of Avarice row dropped, 725 -> 724). INF4 (five rows dropped, 730 -> 725)  # B1 (five rows dropped, 740 -> 735). GB2 (seven rows dropped, 747 -> 740). GB1 (five rows dropped, 752 -> 747). E2 (five rows dropped, 757 -> 752). E1 (five rows dropped, 761 -> 756). PG44 (Double Spell and Pandemonium rows dropped, 763 -> 761). PG43 (Imperial Order rows dropped, 765 -> 763). PG42 (Deck Destruction Virus, Guardian Eatos rows removed: 767 -> 765). PG40: De-Fusion and Magical Scientist rows removed (770 -> 767). PG39: Dimension Fusion and Metamorphosis rows removed (772 -> 770). PG38: 774 -> 772. PG37: four rows removed (778 -> 774). PG36: Blast removed (779 -> 778). PG35: Call of the Mummy removed (780 -> 779)  # INF13: Overflowing Treasure and Gravekeepers Nobleman rows dropped (706 -> 704)

    def test_triage_records_pg32(self):
        triage = {item["const"]: item for item in json.loads(read_text(TRIAGE))}
        for card in CARDS:
            with self.subTest(card=card):
                self.assertEqual(triage[card]["status"], "CONVERTED")
                self.assertEqual(triage[card]["batch"], "PG32")
                self.assertEqual(triage[card]["commit"], "PG32")

    def test_missing_blocks_drop_the_cards_and_record_the_blocks(self):
        missing = json.loads(read_text(MISSING))
        self.assertFalse(any(c.get("cardId") in CARDS for c in missing["cards"]))
        built = [b for b in missing["progress"]["built"] if b.get("commit") == "PG32"]
        self.assertEqual(sorted({c for b in built for c in b["cards_converted"]}), sorted(CARDS))
        converted = [c for c in missing["progress"]["converted"] if c.get("commit") == "PG32"]
        self.assertEqual(len(converted), 1)
        self.assertEqual(sorted(converted[0]["cards_converted"]), sorted(CARDS))

    def test_notes_name_each_pg32_entry(self):
        notes = json.loads(read_text(NOTES))["notes"]
        self.assertEqual([e["entry"] for e in notes[GROUND]], ["ACTIVATE"])
        self.assertEqual([e["entry"] for e in notes[KAISER]], ["ACTIVATE", "RULE"])
        self.assertEqual(sorted(e["entry"] for e in notes[MASK]), ["ACTIVATE", "ON_STANDBY", "PERMANENT"])
        self.assertEqual([e["entry"] for e in notes[COFFIN]], ["TRAP_ON_CARD_SENT_TO_GY"])
        for card in CARDS:
            for entry in notes[card]:
                self.assertNotIn("comment", entry)

    def test_popup_1_is_the_approved_text_and_mask_has_no_popup_2(self):
        data = json.loads(read_text(CARD_DATA))
        by_const = {c["card_const"]: c for c in data["cards"]}
        for card in CARDS:
            with self.subTest(card=card):
                self.assertEqual(by_const[card]["effect_texts"], {"popup_1": APPROVED_POPUP[card]})

    def test_layouts_are_declared_titled_and_appended(self):
        symbols = mechanics_symbols()
        for name in LAYOUT_NAMES:
            with self.subTest(layout=name):
                self.assertIn(f"sScreenshotLayout_{name}", symbols)
                layout_index(f"sScreenshotLayout_{name}", symbols)
        titles = read_text(MECH_SCRIPTS)
        for name in LAYOUT_NAMES:
            self.assertIn(f"sShot_Title_{name}[] APPEND_RODATA", titles)


class TestAiFaceUpSpellGate(unittest.TestCase):
    def test_ai_does_not_reoffer_a_face_up_spell_without_ignition(self):
        text = read_text(AI_SPELL_TARGETS_C)
        body = _function_body(text, "u8 AiSpellZoneCanActivate(struct DuelCard *zone)")
        self.assertIn("zone->isFaceUp != FALSE && !Effect_HasSpellIgnition(zone->id)", body)


class TestNoCountOrPositionPins(unittest.TestCase):
    def test_layout_numbers_are_not_in_the_layout_names(self):
        self.assertFalse(any(re.search(r"PG32\w*\d{3}", name) for name in LAYOUT_NAMES))


if __name__ == "__main__":
    unittest.main()
