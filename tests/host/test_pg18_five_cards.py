"""PG18: five pre-GX conversions with small new blocks: Salvage, Negate Attack, Watapon, Final Countdown, Inferno Fire Blast.

The tests pin structure and wiring only (manifest rows, generated op and event names, the legacy files being gone, the RAM slots
and their AI backup, the call sites). They pin no counts and no end positions: the behaviour is checked in the emulator
(tools/emu_shot.py, layouts 129-135, see the PG18 report).
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_PICK_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_pick.c"
SKELETON_TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
ATTACK_RESTRICTIONS_C = ROOT / "src_custom" / "duel_attack_restrictions.c"
BATTLE_PHASE_C = ROOT / "src_custom" / "effect_system" / "effect_battle_phase.c"
BATTLE_PHASE_H = ROOT / "include" / "effect_battle_phase.h"
COUNTDOWN_C = ROOT / "src_custom" / "effect_system" / "effect_countdown.c"
COUNTDOWN_H = ROOT / "include" / "effect_countdown.h"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
MAIN_HOOKS_C = ROOT / "src_custom" / "duel_main_hooks.c"
DUEL_START_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
NAME_LOCK_C = ROOT / "src_custom" / "effect_system" / "effect_name_lock.c"

LEGACY_FILES = [
    "src_custom/spell_effects/salvage.c",
    "src_custom/spell_effects/inferno_fire_blast.c",
    "src_custom/spell_effects/final_countdown.c",
    "src_custom/trap_effects/negate_attack.c",
    "include/negate_attack.h",
    "include/final_countdown.h",
]

LEGACY_SYMBOLS = [
    "EffectSALVAGE",
    "CanActivateSalvage",
    "EffectINFERNO_FIRE_BLAST",
    "CanActivateINFERNO_FIRE_BLAST",
    "EffectFinalCountdown",
    "CanActivateFinalCountdown",
    "IsActivatedFinalCountdownZone",
    "AgeFinalCountdownTurns",
    "EffectNegateAttack",
    "TRAP_NEGATE_ATTACK",
]

FIVE = ("SALVAGE", "NEGATE_ATTACK", "WATAPON", "FINAL_COUNTDOWN", "INFERNO_FIRE_BLAST")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entries(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card]


class Pg18ManifestTests(unittest.TestCase):
    def test_each_card_has_one_entry(self):
        for card in FIVE:
            self.assertEqual(len(_manifest_entries(card)), 1, card)

    def test_salvage_adds_two_picked_exact_matches_from_the_graveyard(self):
        (entry,) = _manifest_entries("SALVAGE")
        self.assertEqual(entry["trigger"], "ACTIVATE")
        self.assertEqual(entry["kind"], "SPELL")
        (step,) = entry["steps"]
        self.assertEqual(step["op"], "SK_ADD_FROM_GY")
        self.assertEqual(step["count"], 2)
        self.assertIs(step["pick"], True)
        self.assertIs(step["exact"], True)
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "attribute": "AQUA", "atk_max": 1500})

    def test_negate_attack_is_an_automatic_trap_like_mirror_force(self):
        (entry,) = _manifest_entries("NEGATE_ATTACK")
        self.assertEqual(entry["kind"], "TRAP")
        self.assertEqual(entry["trigger"], "TRAP_ON_ATTACK")
        self.assertNotIn("stays_on_field", entry)
        self.assertEqual([s["op"] for s in entry["steps"]], ["SK_NEGATE_ATTACK", "SK_END_BATTLE_PHASE"])
        (mirror,) = _manifest_entries("MIRROR_FORCE")
        self.assertEqual(mirror["trigger"], entry["trigger"])
        self.assertNotIn("stays_on_field", mirror)

    def test_watapon_is_an_optional_hand_row_that_summons_itself(self):
        (entry,) = _manifest_entries("WATAPON")
        self.assertEqual(entry["trigger"], "ON_ADDED_TO_HAND_FROM_DECK")
        self.assertIs(entry["optional"], True)
        (step,) = entry["steps"]
        self.assertEqual(step["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual(step["from"], "HAND")
        self.assertEqual(step["filter"], {"card_id": "WATAPON"})

    def test_final_countdown_pays_2000_then_counts_twenty_turns(self):
        (entry,) = _manifest_entries("FINAL_COUNTDOWN")
        self.assertEqual(entry["kind"], "SPELL")
        self.assertEqual(entry["trigger"], "ACTIVATE")
        self.assertEqual(
            entry["steps"],
            [
                {"op": "SK_REQUIRE", "lp_min": 2000, "cost": True},
                {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -2000, "cost": True},
                {"op": "SK_WIN_COUNTDOWN", "turns": 20},
            ],
        )

    def test_inferno_binds_the_red_eyes_and_burns_its_original_atk(self):
        (entry,) = _manifest_entries("INFERNO_FIRE_BLAST")
        self.assertEqual(entry["kind"], "SPELL")
        bind, burn = entry["steps"]
        self.assertEqual(bind["op"], "SK_BIND")
        self.assertIs(bind["pick"], True)
        self.assertEqual(bind["filter"], {"card_id": "RED_EYES_B_DRAGON", "face_up_only": True})
        self.assertEqual(bind["rules"], ["CANNOT_ATTACK"])
        self.assertEqual(bind["until"], "END_OF_TURN")
        self.assertEqual(burn, {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1}})

    def test_approved_popup_texts(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        self.assertEqual(
            cards["NEGATE_ATTACK"]["effect_texts"]["popup_1"],
            "When an opponent's monster declares an attack: Target the attacking monster; negate the attack, then end the Battle Phase.",
        )
        self.assertEqual(
            cards["FINAL_COUNTDOWN"]["effect_texts"]["popup_1"],
            "Pay 2000 Life Points. After 20 turns have passed (counting the turn you activate this card as the 1st turn), you win the Duel.",
        )
        self.assertEqual(cards["NEGATE_ATTACK"]["trapEffect"], cards["MIRROR_FORCE"]["trapEffect"])

    def test_notes_exist_for_each_card(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in FIVE:
            self.assertIn(card, notes)


class Pg18GeneratorAndEnumTests(unittest.TestCase):
    def test_two_new_ops_are_appended_after_discard_self(self):
        header = _read(EFFECT_SCRIPTS_H)
        self.assertIsNotNone(re.search(r"EFFECT_SCRIPT_SK_DISCARD_SELF,.*?EFFECT_SCRIPT_SK_END_BATTLE_PHASE,", header, re.S))
        self.assertIsNotNone(re.search(r"EFFECT_SCRIPT_SK_END_BATTLE_PHASE,.*?EFFECT_SCRIPT_SK_WIN_COUNTDOWN,", header, re.S))

    def test_generator_maps_the_new_ops_and_keys(self):
        gen = _read(GENERATOR)
        self.assertIn('"SK_END_BATTLE_PHASE": "EFFECT_SCRIPT_SK_END_BATTLE_PHASE"', gen)
        self.assertIn('"SK_WIN_COUNTDOWN": "EFFECT_SCRIPT_SK_WIN_COUNTDOWN"', gen)
        self.assertIn('"SK_ADD_FROM_GY": {"keys": {"count", "filter", "pick", "exact", "ignore_necrovalley", "distinct_names"}', gen)
        self.assertIn('"ON_ADDED_TO_HAND_FROM_DECK": TriggerSpec(', gen)

    def test_event_enum_has_the_added_from_deck_event_before_count(self):
        header = _read(EFFECT_EVENTS_H)
        self.assertIsNotNone(re.search(r"EFFECT_EVENT_ON_DRAW,.*?EFFECT_EVENT_ON_ADDED_FROM_DECK,[\s\S]*?EFFECT_EVENT_ON_BATTLED,[\s\S]*?EFFECT_EVENT_COUNT", header, re.S))
        self.assertLess(header.index("EFFECT_EVENT_ON_ADDED_FROM_DECK,"), header.index("EFFECT_EVENT_COUNT"))

    def test_generated_table_has_the_new_ops_and_rows(self):
        table = _read(TABLE_INC)
        self.assertIn("EFFECT_SCRIPT_SK_END_BATTLE_PHASE, 0, 0, 0, 0, 0", table)
        self.assertIn("EFFECT_SCRIPT_SK_WIN_COUNTDOWN, 0, 0, 20, 0, 0", table)
        self.assertIn("EFFECT_LP_LAST_CARD, EFFECT_LAST_ATK, -1, 0", table)
        registry = _read(REGISTRY_INC)
        self.assertIn("EFFECT_EVENT_ON_ADDED_FROM_DECK", registry)
        self.assertIn("EffectCond_SkelAddedFromDeck", registry)


class Pg18LegacyRemovalTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_no_legacy_symbol_is_left_in_source_or_headers(self):
        for path in list((ROOT / "src_custom").rglob("*.c")) + list((ROOT / "src_custom").rglob("*.h")) + list(
            (ROOT / "include").rglob("*.h")
        ):
            if "generated" in path.parts:
                continue
            text = _read(path)
            for symbol in LEGACY_SYMBOLS:
                self.assertNotIn(symbol, text, f"{symbol} still in {path.relative_to(ROOT)}")


class Pg18RamAndBackupTests(unittest.TestCase):
    def test_ram_slots_are_in_the_ewram_map(self):
        text = _read(RAM_EWRAM)
        self.assertIn("_kernel_malloc_ewram_array gEffectCountdownTurns, 4", text)
        self.assertIn("_kernel_malloc_ewram_array gEffectCountdownOwners, 4", text)
        self.assertIn("_kernel_malloc_ewram gEffectBattlePhaseEnded, 1", text)

    def test_ai_backup_covers_the_slots(self):
        backup = _read(AI_BACKUP_C)
        for name in ("gEffectCountdownTurns", "gEffectCountdownOwners", "gEffectBattlePhaseEnded"):
            self.assertIn(f"AiSimEffectBackupOut(b, {'&' if name.endswith('Ended') else ''}{name}", backup)
            self.assertIn(f"AiSimEffectBackupIn(b, {'&' if name.endswith('Ended') else ''}{name}", backup)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x652", _read(AI_BACKUP_H))

    def test_no_c_file_hard_codes_the_addresses(self):
        for path in (BATTLE_PHASE_C, COUNTDOWN_C):
            self.assertNotIn("0x02", _read(path), path.name)


class Pg18BehaviourWiringTests(unittest.TestCase):
    def test_battle_phase_module_and_its_attack_check(self):
        self.assertIn("void EffectBattlePhase_End(void);", _read(BATTLE_PHASE_H))
        self.assertIn("u8 EffectBattlePhase_HasEnded(void);", _read(BATTLE_PHASE_H))
        self.assertIn("EffectBattlePhase_HasEnded()", _read(ATTACK_RESTRICTIONS_C))
        self.assertIn("EffectBattlePhase_ClearTurn();", _read(MAIN_HOOKS_C))
        self.assertIn("EffectBattlePhase_ClearTurn();", _read(DUEL_START_C))

    def test_countdown_module_is_ticked_at_the_turn_start_and_reset_per_duel(self):
        self.assertIn("u8 EffectCountdown_Start(u8 fixedDuelist, u8 turns);", _read(COUNTDOWN_H))
        self.assertIn("EffectCountdown_TurnStart();", _read(TURN_HOOKS_C))
        self.assertIn("EffectCountdown_ResetAll();", _read(DUEL_START_C))
        self.assertIn("DeclareLoser(loser);", _read(COUNTDOWN_C))

    def test_deck_to_hand_event_is_emitted_from_the_one_add_helper(self):
        self.assertIn("EffectEvent_EmitAddedFromDeck(fixedDuelist, foundId);", _read(DUEL_HELPERS_C))
        self.assertIn("void EffectEvent_EmitAddedFromDeck(u8 fixedDuelist, u16 cardId)", _read(EVENTS_C))

    def test_search_lock_is_set_before_the_card_moves(self):
        ops = _read(SKELETON_OPS_C)
        lock_at = ops.index("NameLock_Set(fixedDuelist, cardId);")
        add_at = ops.index("result = Duel_AddDeckCardToHand(controller, cardId, TRUE);")
        self.assertLess(lock_at, add_at)
        self.assertIn("NameLock_LockedCardId(fixedDuelist)", ops)

    def test_watapon_guard_refuses_a_locked_name(self):
        guard = _read(SKELETON_TRIGGERS_C)
        start = guard.index("u8 EffectCond_SkelAddedFromDeck(")
        body = guard[start:guard.index("u8 EffectCond_SkelSelfSentToGy(", start)]
        self.assertIn("NameLock_IsLocked(ev->controller, owner)", body)
        self.assertIn("return SkelTargetGate(ctx);", body)

    def test_graveyard_pick_helper_and_choice_flow(self):
        pick = _read(SKELETON_PICK_C)
        self.assertIn("s16 EffectSkeleton_PlayerPickGraveyardIndex(u8 fixedDuelist, const u8 *indices, u8 count)", pick)
        self.assertIn("DECKMENU_SAVE();", pick)
        self.assertIn("DECKMENU_RESTORE();", pick)
        self.assertIn("s16 EffectSkeleton_PlayerPickGraveyardIndex", _read(EFFECT_SKELETON_H))
        ops = _read(SKELETON_OPS_C)
        self.assertIn("static enum DuelActionResult AddChosenFromGraveyard(", ops)
        self.assertIn("EFFECT_STEP_EXACT", ops)

    def test_bind_notes_last_card_and_ops_are_dispatched(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("static enum DuelActionResult BindNotingLastCard(", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_END_BATTLE_PHASE:", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_WIN_COUNTDOWN:", ops)
        self.assertIn("|| op == EFFECT_SCRIPT_SK_WIN_COUNTDOWN || op == EFFECT_SCRIPT_SK_SET_FROM_HAND", ops)


class Pg18DebrisTests(unittest.TestCase):
    def test_no_file_scope_static_ram_in_the_pick_module(self):
        for line in _read(SKELETON_PICK_C).splitlines():
            self.assertFalse(re.match(r"^static\s+(?!.*\()", line), line)


if __name__ == "__main__":
    unittest.main()
