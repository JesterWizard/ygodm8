"""DT8a (the designer decision "make the cards match their text"). Turbo Booster is CONVERTED: its HAND_IGNITION Special Summon after a
Normal Summon and its IGNITION Tribute-destroy of a monster that battled one of ours this turn (approved text,
tools/card_data_manifest.json description.pages). The hand lock (LockMonsterCardsInRow after a Normal Summon) is exempted for
HAND_IGNITION rows: a locked monster's hand effect runs, its summon and Set stay refused. Engine pieces: the pair rule, the Normal
Summon record gNormalSummonedThisTurn (face-up summons only), SK_REQUIRE normal_summoned_this_turn, the battled_this_turn filter and
SK_TRIBUTE this_card. The legacy file and hooks are deleted. Layouts 719 to 728 are the DT8a proofs (the DT8a block of
src_custom/debug/debug_menu_screenshot_layouts.c). Documentation: documentation/effect-data-system.md, the DT8a section."""

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
DOC = ROOT / "documentation" / "effect-data-system.md"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
RAM_DOC = ROOT / "documentation" / "ram-map.md"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
NORMAL_H = ROOT / "include" / "effect_normal_summon.h"
NORMAL_C = ROOT / "src_custom" / "effect_system" / "effect_normal_summon.c"
PLACE_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
AI_TRIBUTE_HOOKS = ROOT / "src_custom" / "ai_tribute_hooks.c"
TURN_HOOKS = ROOT / "src_custom" / "turn_effect_hooks.c"
INIT_HOOKS = ROOT / "src_custom" / "code_803F02C_hooks.c"
MONSTER_HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
LEGACY = ROOT / "src_custom" / "activated_effects" / "turbo_booster.c"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _rows(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card]


def _gx_record(card: str) -> dict:
    return next(r for r in json.loads(_read(GX))["cards"] if r.get("cardId") == card)


class TurboBoosterConverted(unittest.TestCase):
    def test_manifest_has_the_two_rows(self):
        rows = _rows("TURBO_BOOSTER")
        self.assertEqual(sorted(r["trigger"] for r in rows), ["HAND_IGNITION", "IGNITION"])
        hand = next(r for r in rows if r["trigger"] == "HAND_IGNITION")
        self.assertEqual(hand["steps"][0], {"op": "SK_REQUIRE", "normal_summoned_this_turn": True})
        self.assertEqual(hand["steps"][1]["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual(hand["steps"][1]["from"], "HAND")
        ign = next(r for r in rows if r["trigger"] == "IGNITION")
        self.assertEqual(ign["steps"][0], {"op": "SK_TRIBUTE", "this_card": True})
        self.assertEqual(ign["steps"][1], {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True,
                                           "filter": {"card_kind": "MONSTER", "battled_this_turn": True}})

    def test_generated_table_has_the_tribute_this_card_and_the_gate(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_STEP_THIS_CARD, 0, 1, 0, 0 }", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_NORMAL_SUMMONED_THIS_TURN, 0, 0, 0 }", table)

    def test_legacy_file_and_branches_are_gone(self):
        self.assertFalse(LEGACY.exists())
        for path in (MONSTER_HOOKS, PLACE_HOOKS):
            text = _read(path)
            self.assertNotIn("TURBO_BOOSTER", text, path.name)
            self.assertNotIn("TurboBooster", text, path.name)
        self.assertNotIn("TrySpecialSummonTurboBoosterFromHand", _read(PLACE_HOOKS))

    def test_record_is_converted_under_dt8a(self):
        record = _gx_record("TURBO_BOOSTER")
        self.assertEqual(record["status"], "CONVERTED")
        self.assertEqual(record["batch"], "DT8a")
        self.assertTrue(record["dt8a_reason"].startswith("CONVERTED (DT8a"))
        self.assertTrue(record["dt5_reason"].startswith("DEFERRED (DT5"))  # history kept

    def test_notes_name_both_entries_and_popup_one(self):
        notes = json.loads(_read(NOTES))["notes"]["TURBO_BOOSTER"]
        self.assertEqual([n["entry"] for n in notes], ["HAND_IGNITION", "IGNITION"])
        self.assertIn("Popup 1 is the approved text", notes[0]["note"])

    def test_tally_is_667_without_turbo_booster(self):
        tally = _read(TALLY)
        self.assertIn("- `666` effects", tally)
        self.assertNotIn("Turbo Booster", tally)

    def test_doc_has_the_dt8a_section(self):
        doc = _read(DOC)
        self.assertIn("## DT8a (the designer decision", doc)
        self.assertIn("Hand lock exemption", doc.split("## DT8a (the designer decision", 1)[1])


class HandLockExemption(unittest.TestCase):
    def test_a_locked_monster_runs_its_hand_row_first(self):
        text = _read(PLACE_HOOKS)
        self.assertIn("} else if (handZone->isLocked && HandIgnition_TryAt(handZone)) {", text)
        # the refusal of a locked card stays for every other card (after the exemption)
        self.assertLess(text.index("HandIgnition_TryAt(handZone)) {"), text.index("} else if (handZone->isLocked) {"))

    def test_the_lock_is_still_the_vanilla_pass(self):
        self.assertIn("LockMonsterCardsInRow(4);", _read(PLACE_HOOKS))
        code = _read(ROOT / "src" / "duel" / "code_803F02C.c")
        self.assertIn("void LockMonsterCardsInRow (unsigned char turnRow) {", code)

    def test_ai_hand_ignition_does_not_read_the_lock(self):
        text = _read(ROOT / "src_custom" / "hand_ignition.c")
        self.assertNotIn("isLocked", text)


class NormalSummonRecordFaceUp(unittest.TestCase):
    def test_player_setter_needs_a_face_up_zone(self):
        text = _read(PLACE_HOOKS)
        self.assertIn("if (gDuelCursor.destY == PLAYER_HAND && gFixedZones[placedRow][placedCol]->isFaceUp)\n      EffectNormalSummon_Mark();",
                      text)

    def test_ai_setter_needs_a_face_up_zone(self):
        text = _read(AI_TRIBUTE_HOOKS)
        self.assertIn("if (zone->isFaceUp)\n      EffectNormalSummon_Mark();", text)

    def test_special_summons_are_not_marked(self):
        # the only setters are the two summon commits above; Duel_SpecialSummon paths never call Mark
        for path in (ROOT / "src_custom" / "duel_helpers.c", ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"):
            self.assertNotIn("EffectNormalSummon_Mark", _read(path), path.name)


class EnginePieces(unittest.TestCase):
    def test_pair_rule_and_self_check(self):
        gen = _read(GENERATOR)
        self.assertIn('ALLOWED_PLAYER_ACTIVATED_PAIR = frozenset({HAND_IGNITION_TRIGGER, "IGNITION"})', gen)
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=ROOT,
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("player-activated pair ok", result.stdout)

    def test_ram_is_two_bytes_and_backed_up(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gNormalSummonedThisTurn, 0x2", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6BF", ram)
        self.assertIn("Total 0x6BF = 1727 bytes", ram)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6BF", _read(AI_BACKUP_H))
        self.assertIn("AiSimEffectBackupOut(b, gNormalSummonedThisTurn, AI_SIM_SIZE_NORMAL_SUMMONED_THIS_TURN);", _read(AI_BACKUP_C))
        self.assertIn("gNormalSummonedThisTurn", _read(RAM_DOC))

    def test_module_and_clears(self):
        text = _read(NORMAL_C)
        self.assertIn("gNormalSummonedThisTurn[WhoseTurn()] = TRUE;", text)
        self.assertIn("gNormalSummonedThisTurn[DUEL_PLAYER] = FALSE;", text)
        self.assertIn("extern u8 gNormalSummonedThisTurn[2];", _read(NORMAL_H))
        self.assertIn("EffectNormalSummon_ClearTurn();", _read(TURN_HOOKS))
        self.assertIn("EffectNormalSummon_ClearTurn();", _read(INIT_HOOKS))

    def test_requirement_key_is_the_last_enum_entry(self):
        self.assertIn("  EFFECT_REQ_NORMAL_SUMMONED_THIS_TURN\n};", _read(SKELETON_H))
        ops = _read(OPS_C)
        self.assertIn("return EffectNormalSummon_Done(FixedOf(duelist));", ops)

    def test_battled_filter_flag_and_clear(self):
        self.assertIn("#define EFFECT_FILTER2_BATTLED_THIS_TURN 0x800", _read(SKELETON_H))
        self.assertIn("!EffectCellGb_Battled(zone))", _read(OPS_C))
        self.assertIn("ClearGladiatorBeastBattledMarks();", _read(TURN_HOOKS))

    def test_self_tribute_runtime(self):
        ops = _read(OPS_C)
        self.assertIn("static enum DuelActionResult TributeThisCard(const struct EffectRunCtx *run)", ops)
        self.assertIn("if (step->a0 & EFFECT_STEP_THIS_CARD)\n    return TributeThisCard(run);", ops)
        gen = _read(GENERATOR)
        self.assertIn('return "EFFECT_STEP_THIS_CARD", "0", "1", "0", "0"', gen)


class DT8aLayoutsAndDocs(unittest.TestCase):
    def test_layout_block_names_the_proofs(self):
        layouts = _read(ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c")
        for name in ("DT8aTbNs", "DT8aTbNoNs", "DT8aTbSet", "DT8aBattleYes", "DT8aBattleCtl", "DT8aBattleClear",
                     "DT8aHecNs", "DT8aCGNs", "DT8aAGNs", "DT8aLockCtl"):
            self.assertIn("sScreenshotLayout_" + name, layouts, name)


if __name__ == "__main__":
    unittest.main()
