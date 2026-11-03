"""PG30: Tornado Wall, Morale Boost and Charm of Shabti as skeleton entries (three entries per card allowed).

Coffin Seller is DEFERRED: its PG30 row damaged the controller for its own monster (layout 202), so it is back on the legacy
(trap_effects/coffin_seller.c, the ClearZone hooks, the legacy RAM). Its skeleton row is gone; the generic to_opp_gy block stays built.

Pins the manifest shapes, the new encodings (the umi_on_field while, the NO_BATTLE_DAMAGE_TO_CONTROLLER RULE bit, the equip events,
to_opp_gy, copy SET on the turn-start trap, SK_TIMED_GRANT with HAND_IGNITION), the legacy files and hook calls gone, the timed grant
RAM and AI-sim backup, the Painful Choice card-id mapping, the triage and the layouts. Counts and end positions are not pinned:
entries and layouts are found with tests/host/layout_helpers.py.
"""

import json
import re
import unittest
from pathlib import Path

from layout_helpers import (SCRIPTS_MANIFEST, TALLY_MD, layout_index, mechanics_symbols, read_text, rule_rows,
                            registry_rows_fields, tally_rows)

ROOT = Path(__file__).resolve().parents[2]
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_DATA = ROOT / "tools" / "card_data_manifest.json"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_GLOBAL_RULES_C = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
TIMED_GRANTS_C = ROOT / "src_custom" / "effect_system" / "effect_timed_grants.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
DYNAMIC_EQUIP_C = ROOT / "src_custom" / "spell_effects" / "dynamic_equip.c"
BATTLE_DAMAGE_C = ROOT / "src_custom" / "battle_damage_hooks.c"
DECK_PICK_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_deck_pick.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"

CARDS = ("TORNADO_WALL", "MORALE_BOOST", "CHARM_OF_SHABTI")
COFFIN = "COFFIN_SELLER"
LEGACY_FILES = [
    "src_custom/trap_effects/tornado_wall.c", "include/tornado_wall.h",
    "src_custom/spell_effects/morale_boost.c",
    "src_custom/activated_effects/charm_of_shabti.c", "include/charm_of_shabti.h",
]
COFFIN_LEGACY_FILES = ["src_custom/trap_effects/coffin_seller.c", "include/coffin_seller.h"]
LEGACY_SYMBOLS = ["TornadoWall_ShouldBlockBattleDamage", "TornadoWall_CheckAfterFieldChange", "MoraleBoost_OnEquipSpellEquipped",
                  "MoraleBoost_OnEquipSpellSentFromField",
                  "CharmOfShabti_PreventsBattleDestroy", "TryActivateCHARM_OF_SHABTIFromHand", "gCharmProtectMask"]
LAYOUT_NAMES = ["PG30TornadoWall", "PG30TornadoWallControl", "PG30TornadoWallUmiLeaves", "PG30MoraleBoost",
                "PG30CoffinSellerAiMonster", "PG30CoffinSellerOwnMonster", "PG30CharmOfShabti", "PG30TornadoWallNoUmi",
                "PG30MoraleBoostSet", "PG30MoraleBoostGladius", "PG30EquipOnly", "PG30MoraleBoostAi",
                "PG30MoraleBoostGladiusHand", "PG30MoraleBoostGladiusLeave", "PG30MoraleBoostGladiusKill",
                "PG30CoffinSellerControl", "PG30CharmAiHand"]


def _manifest_rows(card_id: str) -> list[dict]:
    return [s for s in json.loads(read_text(SCRIPTS_MANIFEST)).get("scripts", []) if s.get("cardId") == card_id]


class TestManifestRows(unittest.TestCase):
    def test_tornado_wall_rows(self):
        rows = _manifest_rows("TORNADO_WALL")
        self.assertEqual(sorted(r["trigger"] for r in rows), ["PERMANENT", "RULE", "TRAP_ON_OPP_TURN_START"])
        turn = next(r for r in rows if r["trigger"] == "TRAP_ON_OPP_TURN_START")
        self.assertEqual(turn["copy"], "SET")
        self.assertTrue(turn["stays_on_field"])
        self.assertEqual(turn["while"], {"umi_on_field": True})
        rule = next(r for r in rows if r["trigger"] == "RULE")
        self.assertEqual(rule["rules"], ["NO_BATTLE_DAMAGE_TO_CONTROLLER"])
        self.assertEqual(rule["while"], {"umi_on_field": True})
        destroy = next(r for r in rows if r["trigger"] == "PERMANENT")
        self.assertEqual(destroy["while"], {"umi_on_field": False})
        self.assertEqual(destroy["steps"], [{"op": "SK_DESTROY", "this_card": True}])

    def test_morale_boost_rows(self):
        rows = _manifest_rows("MORALE_BOOST")
        self.assertEqual(sorted(r["trigger"] for r in rows), ["ACTIVATE", "ON_ANY_EQUIP", "ON_ANY_EQUIP_LEAVE"])
        gain = next(r for r in rows if r["trigger"] == "ON_ANY_EQUIP")
        loss = next(r for r in rows if r["trigger"] == "ON_ANY_EQUIP_LEAVE")
        self.assertEqual(gain["steps"], [{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": 1000}])
        self.assertEqual(loss["steps"], [{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": -1000}])

    def test_coffin_seller_has_no_skeleton_row(self):
        # DEFERRED (layout 202): no manifest row and no generated step table; the legacy trap is the implementation.
        self.assertEqual(_manifest_rows(COFFIN), [])
        generated = read_text(ROOT / "src_custom" / "generated" / "effect_scripts_table.inc")
        self.assertNotIn("sCOFFIN_SELLERSteps", generated)
        self.assertNotIn(COFFIN, read_text(ROOT / "src_custom" / "generated" / "effect_registry.inc"))

    def test_coffin_seller_legacy_is_back(self):
        for rel in COFFIN_LEGACY_FILES:
            with self.subTest(file=rel):
                self.assertTrue((ROOT / rel).exists())
        hooks = read_text(ROOT / "src_custom" / "code_803F02C_hooks.c")
        self.assertIn("TryApplyCoffinSellerOnFieldLeave(zone);", hooks)
        self.assertIn("ResolveCoffinSellerBattleEffect();", hooks)
        self.assertIn("ClearCoffinSellerPending();", hooks)
        self.assertIn("case COFFIN_SELLER:", read_text(ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c"))

    def test_charm_row(self):
        rows = _manifest_rows("CHARM_OF_SHABTI")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "HAND_IGNITION")
        self.assertEqual(rows[0]["canActivate"], "CanActivateCHARM_OF_SHABTI")
        steps = rows[0]["steps"]
        self.assertEqual(steps[0], {"op": "SK_DISCARD_SELF"})
        self.assertEqual(steps[1]["op"], "SK_TIMED_GRANT")
        self.assertEqual(steps[1]["rules"], ["CANNOT_BE_DESTROYED_BY_BATTLE"])
        self.assertEqual(steps[1]["until"], "END_PHASE")
        self.assertEqual(steps[1]["who"], "SELF")
        self.assertEqual(steps[1]["filter"]["name_contains"], "Gravekeeper's")

    def test_three_entries_is_the_limit_and_the_generator_says_so(self):
        text = read_text(ROOT / "tools" / "generate_effect_scripts.py")
        self.assertIn("MAX_TRIGGER_ENTRIES_PER_CARD = 3", text)
        self.assertIn("a card may have at most {MAX_TRIGGER_ENTRIES_PER_CARD}", text)

    def test_registry_has_the_new_event_codes(self):
        registry = read_text(ROOT / "src_custom" / "generated" / "effect_registry.inc")
        self.assertIn("EFFECT_EVENT_ON_EQUIP,", registry)
        self.assertIn("EFFECT_EVENT_ON_EQUIP_LEAVE,", registry)
        self.assertIn("EffectCond_SkelSpellEquip,", registry)
        self.assertIn("EffectCond_SkelSpellEquipLeave,", registry)


class TestEncodings(unittest.TestCase):
    def test_umi_while_and_negation(self):
        effect_h = read_text(EFFECT_H)
        self.assertIn("EFFECT_WHILE_UMI_ON_FIELD,", effect_h)
        self.assertIn("EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER ((u64)1 << 32)", effect_h)
        c = read_text(EFFECT_C)
        self.assertIn("case EFFECT_WHILE_UMI_ON_FIELD:", c)
        self.assertIn("EffectUmi_OnField() == (cond->param == 0)", c)

    def test_umi_test_is_the_legacy_one(self):
        text = read_text(EFFECT_GLOBAL_RULES_C)
        body = text[text.index("u8 EffectUmi_OnField(void)"):]
        body = body[:body.index("\n}\n")]
        self.assertIn("gDuel.field == FIELD_UMI || IsLegendaryOceanActive()", body)
        for name in ("UMI", "A_LEGENDARY_OCEAN"):
            self.assertIn(f"Duel_FindBackrowCard(DUEL_PLAYER, {name}, TRUE)", body)
            self.assertIn(f"Duel_FindBackrowCard(DUEL_OPPONENT, {name}, TRUE)", body)

    def test_battle_damage_reads_the_controller_rule_for_both_players(self):
        text = read_text(BATTLE_DAMAGE_C)
        self.assertIn("Effect_ControllerTakesNoBattleDamage(DUEL_PLAYER)", text)
        self.assertIn("Effect_ControllerTakesNoBattleDamage(DUEL_OPPONENT)", text)
        self.assertNotIn("TornadoWall_ShouldBlockBattleDamage", text)

    def test_equip_events_are_emitted_where_the_legacy_called_morale_boost(self):
        text = read_text(DYNAMIC_EQUIP_C)
        self.assertIn("EffectEvent_EmitEquip(spellId, spellZone, GetDuelistForZone(spellZone));", text)
        self.assertEqual(text.count("EffectEvent_EmitEquipLeave("), 2)
        self.assertNotIn("MoraleBoost_", text)

    def test_spell_equip_guard_takes_spells_only(self):
        text = read_text(TRIGGERS_C)
        body = text[text.index("static u8 SpellEquipEventFor"):]
        body = body[:body.index("\n}\n")]
        self.assertIn("GetTypeGroup(ev->cardId) != TYPE_GROUP_SPELL", body)

    def test_to_opp_gy_uses_the_row_bit(self):
        events = read_text(EVENTS_C)
        self.assertIn("EFFECT_EVENT_SENT_TO_OPP_GY_ROW", read_text(EFFECT_EVENTS_H))
        self.assertIn("summonMode & EFFECT_EVENT_SENT_TO_OPP_GY_ROW", read_text(TRIGGERS_C))
        self.assertIn("TrapEventCopy(ctx->effect->cardId, OtherFixedDuelist(ev->controller), ctx->copyIndex, FALSE)",
                      read_text(TRIGGERS_C))
        self.assertNotIn("TO_OPP_GY_ROW_BIT", events)

    def test_timed_grant_state_is_reset_at_the_boundary(self):
        grants = read_text(TIMED_GRANTS_C)
        self.assertIn("u64 gEffectTimedGrantRules[2];", grants)
        self.assertIn("EffectFilter_MatchCardOwnedBy(gEffectTimedGrantFilter[duelist]", grants)
        locks = read_text(ROOT / "src_custom" / "effect_system" / "effect_timed_locks.c")
        self.assertIn("EffectTimedGrants_ResetAll();", locks)
        ram = read_text(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram gEffectTimedGrantRules, 16", ram)
        self.assertIn("_kernel_malloc_ewram_array gEffectTimedGrantFilter, 2", ram)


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
                    with self.subTest(symbol=symbol, path=str(path)):
                        self.assertNotIn(symbol, path.read_text(encoding="utf-8", errors="replace"))

    def test_ram_map_drops_the_legacy_stores(self):
        ram = read_text(RAM_MAP)
        self.assertNotIn("gCharmProtectMask", ram)
        self.assertIn("gSuppressSentToGyEvent", ram)

    def test_ram_map_keeps_the_coffin_seller_legacy_stores(self):
        ram = read_text(RAM_MAP)
        for name in ("gPendingCoffinSellerDamageToPlayer", "gPendingCoffinSellerDamageToOpponent",
                     "gCoffinSellerTriggeredLeaveMask"):
            with self.subTest(name=name):
                self.assertIn(f"_kernel_malloc_ewram {name}", ram)

    def test_ai_backup_size_and_entries(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x558", read_text(AI_BACKUP_H))
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x558", read_text(RAM_MAP))
        backup = read_text(AI_BACKUP_C)
        self.assertIn("gEffectTimedGrantRules, AI_SIM_SIZE_TIMED_GRANT_RULES", backup)
        self.assertIn("gEffectTimedGrantFilter, AI_SIM_SIZE_TIMED_GRANT_FILTER", backup)
        self.assertNotIn("gCharmProtectMask", backup)
        self.assertIn("&gCoffinSellerTriggeredLeaveMask, AI_SIM_SIZE_COFFIN_LEAVE_MASK", backup)


class TestPaintfulChoicePicker(unittest.TestCase):
    def test_the_pick_is_read_by_card_id(self):
        text = read_text(DECK_PICK_C)
        body = text[text.index("static u8 PickDeckIndexExcluding"):]
        body = body[:body.index("\n}\n")]
        self.assertIn("chosenId = gDeckMenu.cards[gDeckMenu.currentPos];", body)
        self.assertNotIn("deckIndexMap[gDeckMenu.currentPos]", body)
        self.assertIn("gDuelDecks[FixedOfTurn(turnDuelist)].cards[deckIndexMap[i]] == chosenId", body)


class TestTallyTriageAndLayouts(unittest.TestCase):
    def test_tally_rows_and_total(self):
        text = read_text(TALLY_MD)
        for name in ("Morale Boost", "Tornado Wall", "Charm Of Shabti"):
            self.assertNotIn(f"| `{name}` |", text)
        self.assertIn("| `trap_effects` | `Coffin Seller` | `src_custom/trap_effects/coffin_seller.c` |", text)
        self.assertIn("- `786` effects", text)  # PG31: four rows removed (Jar Robber, Seven Tools, Exchange, Wave-Motion Cannon)

    def test_triage_records_pg30(self):
        triage = {item["const"]: item for item in json.loads(read_text(TRIAGE))}
        for card in CARDS:
            with self.subTest(card=card):
                self.assertEqual(triage[card]["status"], "CONVERTED")
                self.assertEqual(triage[card]["batch"], "PG30")
                self.assertEqual(triage[card]["commit"], "PG30")
        self.assertEqual(triage[COFFIN]["status"], "BLOCKED")
        self.assertIsNone(triage[COFFIN]["batch"])
        self.assertEqual(triage[COFFIN]["note"],
                         "PG30: deferred - converted row damaged the controller for its own monster (layout 202)")

    def test_missing_blocks_drop_the_cards_and_record_the_blocks(self):
        missing = json.loads(read_text(MISSING))
        self.assertFalse(any(c.get("cardId") in CARDS for c in missing["cards"]))
        self.assertIn(COFFIN, [c.get("cardId") for c in missing["cards"]])
        built = [b for b in missing["progress"]["built"] if b.get("commit") == "PG30"]
        self.assertEqual(sorted({c for b in built for c in b["cards_converted"]}), sorted(CARDS))
        unused = [b for b in built if b["block"] == "SENT_TO_OPP_GY_FILTER"]
        self.assertEqual(len(unused), 1)
        self.assertEqual(unused[0]["cards_converted"], [])
        self.assertIn("DEFERRED", unused[0]["note"])

    def test_notes_name_each_pg30_entry(self):
        notes = json.loads(read_text(NOTES))["notes"]
        self.assertEqual(sorted(notes["TORNADO_WALL"][i]["entry"] for i in range(3)),
                         ["PERMANENT", "RULE", "TRAP_ON_OPP_TURN_START"])
        for card in CARDS:
            with self.subTest(card=card):
                self.assertIn(card, notes)
        self.assertNotIn(COFFIN, notes)
        for card in CARDS:
            for entry in notes[card]:
                self.assertNotIn("comment", entry)

    def test_card_data_popup_is_the_approved_text(self):
        data = json.loads(read_text(CARD_DATA))
        by_const = {c["card_const"]: c for c in data["cards"]}
        self.assertEqual(by_const["TORNADO_WALL"]["effect_texts"], {"popup_1": "Activate only while Umi is on the field. "
                         "While Umi is face-up on the field, you take no Battle Damage from attacking monsters. "
                         "Destroy this card when Umi leaves the field."})

    def test_layouts_are_declared_titled_and_appended(self):
        symbols = mechanics_symbols()
        for name in LAYOUT_NAMES:
            with self.subTest(layout=name):
                self.assertIn(f"sScreenshotLayout_{name}", symbols)
                layout_index(f"sScreenshotLayout_{name}", symbols)
        titles = read_text(MECH_SCRIPTS)
        for name in LAYOUT_NAMES:
            self.assertIn(f"sShot_Title_{name}[] APPEND_RODATA", titles)


MAKYURA_C = ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c"


class MakyuraCoffinSellerTests(unittest.TestCase):
    """PG30 review, reverted with Coffin Seller: the Makyura immediate-spell list routes COFFIN_SELLER to ActivateSpellEffect,
    and the legacy spell dispatch has the Coffin handler again (generated from TRAP_SPELL_DISPATCH_STEMS), so the case stays."""

    def test_makyura_immediate_list_has_coffin_seller(self):
        text = read_text(MAKYURA_C)
        body = re.search(r"static u8 TrapHasImmediateSpellEffectHandler\(u16 trapId\)\s*\{(.*?)\n\}", text, re.S)
        self.assertIsNotNone(body)
        self.assertIn("case COFFIN_SELLER:", body.group(1))
        self.assertIn("JAR_OF_GREED", body.group(1))

    def test_coffin_seller_spell_dispatch_is_back(self):
        dispatch = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
        self.assertIn("case COFFIN_SELLER:", read_text(dispatch))
        self.assertIn("EffectCoffinSeller();", read_text(dispatch))


if __name__ == "__main__":
    unittest.main()
