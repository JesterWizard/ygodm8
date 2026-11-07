"""PG42: Forced Requisition, Guardian Eatos and Deck Destruction Virus are skeleton rows; Gravekeeper's Watcher is DEFERRED (legacy kept).

Checks the wiring, not the counts or end positions: the manifest entries and the generated rows, the new event (ON_DISCARD) and its
emit sites, the new ops and flags (encodings), the timed draw watch and its hooks, the legacy files and hooks removed, the RAM record
and its AI backup entry, the triage and tally records, and the PG42 layouts in the debug table.
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
EVENTS_H = ROOT / "include" / "effect_events.h"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
WATCH_C = ROOT / "src_custom" / "effect_system" / "effect_timed_watch.c"
WATCH_H = ROOT / "include" / "effect_timed_watch.h"
DYNAMIC_EQUIP_C = ROOT / "src_custom" / "spell_effects" / "dynamic_equip.c"
DYNAMIC_EQUIP_H = ROOT / "include" / "dynamic_equip.h"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
EXPANDED_HAND_C = ROOT / "src_custom" / "expanded_card_hand.c"
DRAW_HOOKS_C = ROOT / "src_custom" / "duel_util_hooks.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
CLEAR_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
GUARDIAN_EATOS_C = ROOT / "src_custom" / "activated_effects" / "guardian_eatos.c"
DDV_LEGACY_C = ROOT / "src_custom" / "turn_effects" / "deck_destruction_virus.c"
GRAVEKEEPERS_WATCHER_C = ROOT / "src_custom" / "activated_effects" / "gravekeepers_watcher.c"
DUEL_HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
TURN_EFFECT_HOOKS_LEGACY = ("DECK_DESTRUCTION_VIRUS", "MatchDeckDestructionVirusRow", "ActivateDeckDestructionVirusEffect")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _script_entries(card_id: str):
    manifest = json.loads(_read(MANIFEST))
    return [entry for entry in manifest["scripts"] if entry.get("cardId") == card_id]


class ManifestEntriesTests(unittest.TestCase):
    def test_forced_requisition_is_a_continuous_trap_on_discard(self):
        (entry,) = _script_entries("FORCED_REQUISITION")
        self.assertEqual(entry["trigger"], "TRAP_ON_MY_DISCARD")
        self.assertEqual(entry["kind"], "TRAP")
        self.assertTrue(entry["stays_on_field"])
        self.assertEqual(entry["steps"], [{"op": "SK_DISCARD", "who": "OPP", "count": "EVENT", "pick": True, "picker": "OPP"}])

    def test_guardian_eatos_is_an_ignition_with_the_three_steps(self):
        (entry,) = _script_entries("GUARDIAN_EATOS")
        self.assertEqual(entry["trigger"], "IGNITION")
        ops = [step["op"] for step in entry["steps"]]
        self.assertEqual(ops, ["SK_SEND_LINKED_EQUIP_TO_GY", "SK_BANISH", "SK_STAT_DELTA"])
        self.assertEqual(entry["steps"][1]["zone"], "GRAVEYARD")
        self.assertTrue(entry["steps"][1]["pick"])
        self.assertEqual(entry["steps"][2]["amount"], {"from": "PRIOR", "mul": 500})

    def test_deck_destruction_virus_is_a_manual_trap_with_the_watch(self):
        (entry,) = _script_entries("DECK_DESTRUCTION_VIRUS")
        self.assertEqual(entry["trigger"], "ACTIVATE")
        self.assertEqual(entry["kind"], "TRAP")
        ops = [step["op"] for step in entry["steps"]]
        self.assertEqual(ops, ["SK_TRIBUTE", "SK_DESTROY", "SK_DESTROY", "SK_TIMED_WATCH"])
        self.assertEqual(entry["steps"][2]["zone"], "HAND")
        self.assertEqual(entry["steps"][3], {"op": "SK_TIMED_WATCH", "who": "OPP", "turns": 3, "atk_max": 1500})

    def test_gravekeepers_watcher_has_no_script_entry(self):
        self.assertEqual(_script_entries("GRAVEKEEPERS_WATCHER"), [])


class GeneratedRowsTests(unittest.TestCase):
    def test_the_discard_trap_row_carries_the_event_and_the_flags(self):
        registry = _read(REGISTRY_INC)
        self.assertIn("EFFECT_EVENT_ON_DISCARD", registry)
        self.assertIn("EffectCond_SkelTrapMyDiscard", registry)

    def test_the_new_ops_render_in_the_table(self):
        table = _read(TABLE_INC)
        self.assertIn("EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY, 0, 0, 0, 0, 0", table)
        self.assertIn("EFFECT_SCRIPT_SK_TIMED_WATCH, EFFECT_WHO_OPP, 0, 3, 1500, 0", table)
        self.assertIn("EFFECT_STAT_DELTA_AMOUNT_PRIOR", table)
        self.assertIn("EFFECT_COUNT_EVENT", table)


class GeneratorRejectionTests(unittest.TestCase):
    def test_the_generator_check_passes_and_renders_the_pg42_samples(self):
        import subprocess
        import sys

        result = subprocess.run(
            [sys.executable, str(GENERATOR), "--check-skeleton-sample"],
            cwd=str(ROOT), capture_output=True, text=True,
        )
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("PG42 four cards ok", result.stdout)


class EnumAndEncodingTests(unittest.TestCase):
    def test_the_event_is_appended_after_equip_leave(self):
        events = _read(EVENTS_H)
        self.assertRegex(events, r"EFFECT_EVENT_ON_EQUIP_LEAVE,[\s\S]*?EFFECT_EVENT_ON_DISCARD,\s*EFFECT_EVENT_COUNT")
        self.assertIn("void EffectEvent_EmitDiscard(u8 fixedDuelist, u8 count);", events)

    def test_the_new_ops_are_appended_after_the_last_op(self):
        header = _read(SCRIPTS_H)
        self.assertRegex(header, r"EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS,[\s\S]*?EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY,"
                                 r"[\s\S]*?EFFECT_SCRIPT_SK_TIMED_WATCH,[\s\S]*?EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF,[\s\S]*?EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};")

    def test_the_count_marker_and_the_stat_flag_are_defined(self):
        skeleton = _read(SKELETON_H)
        self.assertIn("#define EFFECT_COUNT_EVENT 0xFC", skeleton)
        self.assertIn("#define EFFECT_STAT_DELTA_AMOUNT_PRIOR   0x01", skeleton)

    def test_the_predicate_accepts_the_new_ops(self):
        ops = _read(OPS_C)
        self.assertIn("op == EFFECT_SCRIPT_SK_SEND_LINKED_EQUIP_TO_GY || op == EFFECT_SCRIPT_SK_TIMED_WATCH", ops)


class DiscardEventTests(unittest.TestCase):
    def test_the_hand_discard_helpers_emit_one_event_per_action(self):
        helpers = _read(DUEL_HELPERS_C)
        self.assertEqual(helpers.count("EffectEvent_EmitDiscard("), 2)
        self.assertIn("DiscardFromHandCounted(duelist, count, pred, &discarded)", helpers)
        self.assertIn("DiscardRandomCounted(duelist, count, &discarded)", helpers)

    def test_the_end_phase_hand_limit_emits_once(self):
        hand = _read(EXPANDED_HAND_C)
        self.assertIn("EffectEvent_EmitDiscard(fixedDuelist, discarded);", hand)

    def test_the_skeleton_discard_steps_emit_from_the_run_step(self):
        ops = _read(OPS_C)
        self.assertIn("(step->op == EFFECT_SCRIPT_SK_DISCARD || step->op == EFFECT_SCRIPT_SK_DISCARD_SELF)", ops)
        self.assertIn("EffectEvent_EmitDiscard(FixedOf(ACTIVE_DUELIST), run->prior->stepMovedFor[ACTIVE_DUELIST]);", ops)

    def test_the_owner_guard_refuses_the_opponent_discards(self):
        triggers = _read(TRIGGERS_C)
        self.assertIn("EffectCond_SkelTrapMyDiscard", triggers)
        body = triggers[triggers.index("u8 EffectCond_SkelTrapMyDiscard"):]
        body = body[:body.index("\n}\n")]
        self.assertIn("ev->type != EFFECT_EVENT_ON_DISCARD", body)
        self.assertIn("TrapEventFor(ctx, ev->controller, FALSE)", body)


class TimedWatchTests(unittest.TestCase):
    def test_the_watch_ram_is_declared_and_backed_up(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectDrawWatch, 0x12", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5", ram)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_BACKUP_H))
        self.assertIn("gEffectDrawWatch, AI_SIM_SIZE_DRAW_WATCH", _read(AI_BACKUP_C))

    def test_the_watch_hooks_are_in_place(self):
        draw = _read(DRAW_HOOKS_C)
        self.assertIn("EffectTimedWatch_OnCardDrawn(turn_u8, &gDuel.hands[turn_u8][i]);", draw)
        self.assertIn("EffectTimedWatch_OnCardDrawn(turn_u8, &gHandExtraSlots[turn_u8][i]);", draw)
        self.assertIn("EffectTimedWatch_OnEndPhase(endedFixedDuelist);", _read(TURN_HOOKS_C))
        self.assertIn("EffectTimedWatch_ResetAll();", _read(CLEAR_HOOKS_C))

    def test_the_watch_module_matches_the_struct(self):
        header = _read(WATCH_H)
        self.assertIn("#define EFFECT_DRAW_WATCH_SLOTS 3", header)
        self.assertIn("u16 atkMax;", header)
        module = _read(WATCH_C)
        self.assertIn("ClearZoneAndSendMonToGraveyard(zone, Duel_TurnDuelistForFixedDuelist(fixedDuelist));", module)
        self.assertIn("if (gAiSimInBatch || zone == NULL", module)

    def test_the_destroy_hand_and_the_watch_ops_are_in_the_ops_file(self):
        ops = _read(OPS_C)
        self.assertIn("if (step->a1 == EFFECT_ZONE_HAND) {", ops)
        self.assertIn("return TimedWatchOp(step, run);", ops)


class GuardianEatosAndLinkTests(unittest.TestCase):
    def test_the_link_reader_is_in_dynamic_equip(self):
        self.assertIn("struct DuelCard *DynamicEquip_SpellOfTargetFor(const struct DuelCard *target, u8 ownerFixed)",
                      _read(DYNAMIC_EQUIP_C))
        self.assertIn("DynamicEquip_SpellOfTargetFor(const struct DuelCard *target, u8 ownerFixed);", _read(DYNAMIC_EQUIP_H))

    def test_the_banish_pick_and_the_stat_amount_are_in_the_ops_file(self):
        ops = _read(OPS_C)
        self.assertIn("static enum DuelActionResult BanishGraveyardPicked(", ops)
        self.assertIn("if (wantsPick && step->a1 == EFFECT_ZONE_GRAVEYARD)", ops)
        self.assertIn("(step->a2 & EFFECT_STAT_DELTA_AMOUNT_PRIOR) && !(step->a2 & EFFECT_STAT_DELTA_SET_TO)", ops)

    def test_the_legacy_activation_is_gone_and_the_summon_stays(self):
        text = _read(GUARDIAN_EATOS_C)
        self.assertNotIn("ActivateGUARDIAN_EATOSEffect", text)
        self.assertNotIn("CanActivateGUARDIAN_EATOS", text)
        self.assertIn("u8 TrySpecialSummonGuardianEatosFromHand(u8 handZone)", text)
        self.assertIn("u8 CanSpecialSummonGuardianEatosFromHand(u8 handZone)", text)
        self.assertIn("TrySpecialSummonGuardianEatosFromHand(gDuelCursor.currentX)", _read(DUEL_HOOKS_C))


class LegacyRemovalTests(unittest.TestCase):
    def test_the_deck_destruction_virus_turn_effect_is_removed(self):
        self.assertFalse(DDV_LEGACY_C.exists())
        hooks = _read(TURN_HOOKS_C)
        for name in TURN_EFFECT_HOOKS_LEGACY:
            self.assertNotIn(name, hooks)

    def test_gravekeepers_watcher_legacy_is_kept(self):
        self.assertTrue(GRAVEKEEPERS_WATCHER_C.exists())
        self.assertIn("TryActivateGravekeepersWatcherFromHand", _read(DUEL_HOOKS_C))


class TriageAndTallyTests(unittest.TestCase):
    def _entry(self, const):
        (entry,) = [e for e in json.loads(_read(TRIAGE)) if e["const"] == const]
        return entry

    def test_the_triage_records_the_three_conversions_and_the_deferral(self):
        for const in ("FORCED_REQUISITION", "GUARDIAN_EATOS", "DECK_DESTRUCTION_VIRUS"):
            entry = self._entry(const)
            self.assertEqual(entry["status"], "CONVERTED", msg=const)
            self.assertEqual(entry["batch"], "PG42", msg=const)
        watcher = self._entry("GRAVEKEEPERS_WATCHER")
        self.assertEqual(watcher["status"], "DEFERRED")
        self.assertIn("hand response window", watcher["missing"])

    def test_the_tally_rows_match_the_stated_total(self):
        text = _read(TALLY)
        total = int(re.search(r"- `(\d+)` effects", text).group(1))
        rows = [line for line in text.split("\n") if line.startswith("| `")]
        self.assertEqual(total, len(rows))
        self.assertNotIn("`Deck Destruction Virus`", text)
        self.assertNotIn("`Guardian Eatos`", text)

    def test_the_missing_blocks_record_the_pg42_cards(self):
        records = json.loads(_read(MISSING))
        text = json.dumps(records)
        for card in ("FORCED_REQUISITION", "GUARDIAN_EATOS", "DECK_DESTRUCTION_VIRUS", "GRAVEKEEPERS_WATCHER"):
            self.assertIn(card, text)


class LayoutTests(unittest.TestCase):
    def test_the_pg42_layouts_are_in_the_debug_table(self):
        layouts = _read(LAYOUTS_C)
        table = _read(MECHANICS_TABLE)
        for name in ("PG42FrYes", "PG42FrControl", "PG42GeYes", "PG42GeControl", "PG42DdvYes", "PG42DdvControl"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", layouts)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", table)


if __name__ == "__main__":
    unittest.main()
