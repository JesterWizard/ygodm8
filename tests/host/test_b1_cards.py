"""B1: stat-target picks, the ATK-zero and the attack lock. Five later-era cards are skeleton rows (Forbidden Lance, Reptilianne Medusa,
Reptilianne Viper, Reptilianne Hydra, Ancient Gear Soldier). Factory of 100 Machines and Reptilianne Gorgon are DEFERRED with their legacy
kept.

Checks the wiring, not counts or end positions: the manifest rows and their op shapes, the legacy files and RAM removed (and the deferred
ones kept), the RULE bit, the picked-target bind, the attack lock, the AI backup entry, the generator's B1 rejections, the B1 layouts, the
tally and the research records. The emulator proofs are recorded in documentation/effect-data-system.md (B1).
"""

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_H = ROOT / "include" / "effect.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
ATTACK_LOCK_C = ROOT / "src_custom" / "effect_system" / "effect_attack_lock.c"
ATTACK_LOCK_H = ROOT / "include" / "effect_attack_lock.h"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
CODE_803F_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
CODE_8043_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
AI_ATTACK_C = ROOT / "src_custom" / "ai_attack_hooks.c"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECHANICS_TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
CARD_STREAMLINING = ROOT / "documentation" / "card_streamlining"
DOC = ROOT / "documentation" / "effect-data-system.md"
RAM_DOC = ROOT / "documentation" / "ram-map.md"

CONVERTED = ("FORBIDDEN_LANCE", "REPTILIANNE_MEDUSA", "REPTILIANNE_VIPER", "REPTILIANNE_HYDRA", "ANCIENT_GEAR_SOLDIER")
DEFERRED = ("FACTORY_OF_ONE_HUNDRED_MACHINES", "REPTILIANNE_GORGON")

# Legacy files the conversions removed.
REMOVED_FILES = (
    "src_custom/spell_effects/forbidden_lance.c",
    "include/forbidden_lance.h",
    "src_custom/activated_effects/reptilianne_medusa.c",
    "src_custom/permanent_effects/reptilianne_viper.c",
    "src_custom/permanent_effects/reptilianne_hydra.c",
    "src_custom/activated_effects/ancient_gear_soldier.c",
)
# Legacy files of the deferred cards stay.
KEPT_FILES = (
    "src_custom/spell_effects/factory_of_one_hundred_machines.c",
    "src_custom/battle_effects/reptilianne_gorgon.c",
)
# The shared Ancient Gear check stays for the other Ancient Gear cards.
SHARED_AG_CASES = ("ANCIENT_GEAR_BEAST", "ANCIENT_GEAR_KNIGHT", "ANCIENT_GEAR_ENGINEER", "ANCIENT_GEAR_GADJILTRON_DRAGON",
                   "ANCIENT_GEAR_GOLEM_ULTIMATE_POUND")
B1_LAYOUTS = ("B1LanceYes", "B1LanceCtl", "B1MedYes", "B1MedCtl", "B1VipYes", "B1VipCtl", "B1AgsYes", "B1AgsCtl",
              "B1HydYes", "B1HydCtl")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _rows(card: str, trigger: str | None = None) -> list:
    data = json.loads(_read(MANIFEST))
    return [r for r in data["scripts"] if r.get("cardId") == card and (trigger is None or r.get("trigger") == trigger)]


def _research(card: str):
    for path in sorted(CARD_STREAMLINING.glob("*_research_status.json")):
        for rec in json.loads(_read(path))["cards"]:
            if rec.get("cardId") == card:
                return rec
    return None


def _conversion(card: str):
    for path in sorted(CARD_STREAMLINING.glob("*_conversions.json")):
        for rec in json.loads(_read(path))["cards"]:
            if rec.get("cardId") == card:
                return rec
    return None


class B1ManifestRowsTests(unittest.TestCase):
    def test_forbidden_lance_is_a_pick_and_a_picked_immunity(self):
        rows = _rows("FORBIDDEN_LANCE", "ACTIVATE")
        self.assertEqual(len(rows), 1)
        pick, bind = rows[0]["steps"]
        self.assertEqual(pick["op"], "SK_STAT_DELTA")
        self.assertEqual((pick["stat"], pick["amount"], pick["mode"], pick["who"]), ("ATK", -800, "UNTIL_EOT", "BOTH"))
        self.assertTrue(pick["pick"])
        self.assertEqual(pick["filter"], {"card_kind": "MONSTER", "face_up_only": True})
        self.assertEqual(bind, {"op": "SK_BIND", "target": "PICKED", "rules": ["IMMUNE_TO_SPELLS"], "until": "END_OF_TURN"})
        self.assertEqual(rows[0]["kind"], "SPELL")

    def test_medusa_discards_then_zeroes_then_locks_the_position(self):
        rows = _rows("REPTILIANNE_MEDUSA", "IGNITION")
        self.assertEqual(len(rows), 1)
        discard, zero, bind = rows[0]["steps"]
        self.assertEqual((discard["op"], discard["who"], discard["count"], discard["pick"]), ("SK_DISCARD", "SELF", 1, True))
        self.assertEqual((zero["op"], zero["set_to"], zero["mode"], zero["who"], zero["pick"]),
                         ("SK_STAT_DELTA", 0, "LASTING", "OPP", True))
        self.assertEqual(bind, {"op": "SK_BIND", "target": "PICKED", "rules": ["CANNOT_CHANGE_POSITION"],
                                "until": "TARGET_LEAVES"})

    def test_viper_takes_a_zero_atk_monster_on_its_normal_summon(self):
        rows = _rows("REPTILIANNE_VIPER", "ON_SUMMON")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["summon_mode"], "NORMAL")
        (step,) = rows[0]["steps"]
        self.assertEqual(step["op"], "SK_TAKE_CONTROL")
        self.assertTrue(step["pick"])
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "face_up_only": True, "atk_final_max": 0})

    def test_hydra_destroys_the_zero_atk_opponent_monsters_and_draws_the_count(self):
        rows = _rows("REPTILIANNE_HYDRA", "ON_SUMMON")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["summon_mode"], "SYNCHRO")
        destroy, draw = rows[0]["steps"]
        self.assertEqual((destroy["op"], destroy["who"], destroy["zone"], destroy["count"]), ("SK_DESTROY", "OPP", "MONSTERS", "ALL"))
        self.assertEqual(destroy["filter"], {"card_kind": "MONSTER", "face_up_only": True, "atk_final_max": 0})
        self.assertEqual((draw["op"], draw["who"], draw["count"]), ("SK_DRAW", "SELF", "PRIOR"))

    def test_ancient_gear_soldier_is_the_attack_lock_rule(self):
        rows = _rows("ANCIENT_GEAR_SOLDIER", "RULE")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["rules"], ["ATTACK_LOCKS_OPP_SPELL_TRAP"])
        self.assertNotIn("grant", rows[0])

    def test_converted_cards_have_no_legacy_effects_rows(self):
        data = json.loads(_read(MANIFEST))
        for row in data.get("effects", []):
            self.assertNotIn(row.get("cardId"), CONVERTED + DEFERRED)

    def test_deferred_cards_have_no_manifest_rows(self):
        for card in DEFERRED:
            with self.subTest(card=card):
                self.assertEqual(_rows(card), [])


class B1LegacyRemovedTests(unittest.TestCase):
    def test_removed_files_are_gone(self):
        for rel in REMOVED_FILES:
            with self.subTest(path=rel):
                self.assertFalse((ROOT / rel).exists(), rel)

    def test_deferred_files_are_kept(self):
        for rel in KEPT_FILES:
            with self.subTest(path=rel):
                self.assertTrue((ROOT / rel).exists(), rel)

    def test_forbidden_lance_ram_and_backup_are_gone(self):
        self.assertNotIn("_kernel_malloc_ewram_array gForbiddenLanceSpellTrapImmunity", _read(RAM_MAP))
        self.assertNotIn("gForbiddenLanceSpellTrapImmunity", _read(AI_BACKUP_C))
        self.assertNotIn("AI_SIM_SIZE_FORBIDDEN_LANCE", _read(AI_BACKUP_C))
        self.assertNotIn("ForbiddenLance_", _read(DUEL_HELPERS_C))
        self.assertNotIn("ForbiddenLance_", _read(EVENTS_C))
        self.assertNotIn("ForbiddenLance_", _read(CODE_803F_C))

    def test_legacy_dispatch_lines_are_gone(self):
        monster = _read(ROOT / "src_custom" / "monster_effect_hooks.c")
        perm = _read(ROOT / "src_custom" / "permanent_effect_hooks.c")
        for name in ("REPTILIANNE_MEDUSA", "ANCIENT_GEAR_SOLDIER"):
            self.assertNotIn(f"gMonEffect.id == {name}", monster, name)
        for name in ("REPTILIANNE_VIPER", "REPTILIANNE_HYDRA"):
            self.assertNotIn(f".cardId = {name},", perm, name)

    def test_shared_ancient_gear_check_keeps_the_other_cards(self):
        text = _read(ROOT / "src_custom" / "card_passives" / "ancient_gear_attack_lock.c")
        self.assertNotIn("case ANCIENT_GEAR_SOLDIER:", text)
        self.assertIn("Effect_ZoneHasRule(attacker, EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP)", text)
        for name in SHARED_AG_CASES:
            self.assertIn(f"case {name}:", text, name)


class B1RuntimeWiringTests(unittest.TestCase):
    def test_rule_bit_39_is_the_attack_lock(self):
        self.assertIn("#define EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP ((u64)1 << 39)", _read(EFFECT_H))
        self.assertIn('"ATTACK_LOCKS_OPP_SPELL_TRAP"', _read(GENERATOR))

    def test_new_skeleton_flags_are_defined(self):
        header = _read(SKELETON_H)
        for define in ("#define EFFECT_STAT_DELTA_TO_ZERO 0x02", "#define EFFECT_STAT_DELTA_PICK    0x04",
                       "#define EFFECT_BIND_UNTIL_TARGET_LEAVES 0x10", "#define EFFECT_BIND_PICKED 0x20",
                       "#define EFFECT_MONSTER_LOCK_UNTIL_LEFT 0xFF", "#define EFFECT_FILTER2_FINAL_ATK_ZERO 0x80"):
            self.assertIn(define, header)
        self.assertIn("struct DuelCard **picked;", header)

    def test_picked_bind_and_pick_are_in_the_skeleton_ops(self):
        text = _read(ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c")
        self.assertIn("static enum DuelActionResult BindPickedTarget(", text)
        self.assertIn("if ((step->a2 & EFFECT_BIND_PICKED) != 0)\n    return BindPickedTarget(step, run);", text)
        self.assertIn("StatDeltaPickOne(step, run, StatDeltaAskPlayer(step, run), &picked)", text)
        self.assertIn("if (toZero)\n      total = -(s32)Duel_GetZoneFinalAtk(picked);", text)
        self.assertIn("*run->picked = picked;", text)

    def test_monster_lock_until_leaves_is_skipped_by_the_end_phase(self):
        text = _read(ROOT / "src_custom" / "effect_system" / "effect_bind.c")
        self.assertIn("EFFECT_BIND_UNTIL_TARGET_LEAVES", text)
        self.assertIn("slot->turnsLeft == EFFECT_MONSTER_LOCK_UNTIL_LEFT", text)
        self.assertIn("turnsLeft != EFFECT_MONSTER_LOCK_UNTIL_LEFT", text)

    def test_filter_final_atk_zero_is_matched_in_the_filter(self):
        text = _read(ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c")
        self.assertIn("(filter->flags2 & EFFECT_FILTER2_FINAL_ATK_ZERO)", text)
        self.assertIn("Duel_GetZoneFinalAtk((struct DuelCard *)zone) != 0", text)

    def test_attack_lock_module_and_its_hooks(self):
        self.assertTrue(ATTACK_LOCK_C.exists())
        self.assertTrue(ATTACK_LOCK_H.exists())
        c = _read(ATTACK_LOCK_C)
        self.assertIn("EffectAttackLock_BlocksDuelist(u8 fixedDuelist)", c)
        self.assertIn("EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP", c)
        self.assertIn("EffectAttackLock_BlocksDuelist(fixedDuelist))", _read(DUEL_HELPERS_C))
        resolved = _read(EVENTS_C).split("void EffectEvent_AttackResolved(struct DuelCard *defender)", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("EffectAttackLock_End();", resolved)
        self.assertIn("EffectAttackLock_ResetAll();", _read(EVENTS_C))
        self.assertIn("EffectAttackLock_ResetAll();", _read(CODE_803F_C))
        player = _read(CODE_8043_C)
        self.assertEqual(player.count("EffectAttackLock_Begin("), 2)
        self.assertEqual(player.count("EffectAttackLock_End();"), 2)
        self.assertIn("EffectAttackLock_Begin(attacker);", _read(AI_ATTACK_C))

    def test_attack_lock_is_in_the_ai_backup_and_ram_map(self):
        self.assertIn("gEffectAttackLock[4]", _read(ATTACK_LOCK_H))
        self.assertIn("_kernel_malloc_ewram_array gEffectAttackLock, 4", _read(RAM_MAP))
        backup = _read(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gEffectAttackLock, AI_SIM_SIZE_ATTACK_LOCK)", backup)
        self.assertIn("AiSimEffectBackupIn(b, gEffectAttackLock, AI_SIM_SIZE_ATTACK_LOCK)", backup)
        self.assertIn("#define AI_SIM_SIZE_ATTACK_LOCK 0x04", backup)
        # The backup order is the same on save and restore: B2 (Aromage Bergamot) appends the two UNTIL_OPP_TURN_END stores after
        # the attack lock, so the attack lock is the second-to-last table on both.
        out = re.findall(r"AiSimEffectBackupOut\(b, &?(\w+)", backup)
        back = re.findall(r"AiSimEffectBackupIn\(b, &?(\w+)", backup)
        # B3 appends the two Xyz Material tables after the B2 stores (the attack lock is then the fourth-to-last table).
        # INF20 appends the attack target (Id, Row, Col) after the Xyz tables: the attack lock is now the seventh-to-last table.
        self.assertEqual(out[out.index("gEffectAttackLock") + 1], "gEffectOppEndAtkDelta")
        self.assertEqual(back[back.index("gEffectAttackLock") + 1], "gEffectOppEndAtkDelta")
        # DT8a appends gNormalSummonedThisTurn (u8[2]) after INF20's attack target stores (the last table on both lists).
        # DT8b appends gSynchroMaterialRecord after it (the last table on both lists).
        self.assertEqual(out[-4], "gNormalSummonedThisTurn")
        self.assertEqual(back[-4], "gNormalSummonedThisTurn")
        self.assertEqual(out[-3], "gSynchroMaterialRecord")
        self.assertEqual(out[-2], "gNoEffectDamageThisTurn")  # DT9
        self.assertEqual(out[-1], "gEffectTurnSerial")  # DT9 rev 1
        self.assertEqual(back[-3], "gSynchroMaterialRecord")
        self.assertEqual(back[-2], "gNoEffectDamageThisTurn")  # DT9
        self.assertEqual(back[-1], "gEffectTurnSerial")  # DT9 rev 1

    def test_backup_size_is_the_ram_map_and_header_value(self):
        header = _read(AI_BACKUP_H)
        ram = _read(RAM_MAP)
        size = re.search(r"#define AI_SIM_EFFECT_BACKUP_BYTES (0x[0-9A-Fa-f]+)", header).group(1)
        self.assertEqual(int(size, 16), int(re.search(r"\.set AI_SIM_EFFECT_BACKUP_BYTES, (0x[0-9A-Fa-f]+)", ram).group(1), 16))


class B1GeneratorTests(unittest.TestCase):
    def test_generator_b1_checks_pass(self):
        code = ("import sys; sys.path.insert(0, %r); import generate_effect_scripts as G; G.check_b1_blocks()"
                % str(GENERATOR.parent))
        result = subprocess.run([sys.executable, "-c", code], capture_output=True, text=True, cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("B1 ok", result.stdout)

    def test_filter_key_and_picked_target_are_named_in_the_generator(self):
        text = _read(GENERATOR)
        self.assertIn('"atk_final_max"', text)
        self.assertIn('PICKED_TARGET = "PICKED"', text)
        self.assertIn('"TARGET_LEAVES"', text)


class B1NotesAndRecordsTests(unittest.TestCase):
    def test_each_converted_card_has_a_note(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in CONVERTED:
            with self.subTest(card=card):
                self.assertTrue(notes.get(card), f"{card} has no note")

    def test_deferred_cards_have_no_note(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in DEFERRED:
            with self.subTest(card=card):
                self.assertFalse(notes.get(card))

    def test_research_status_marks_the_batch(self):
        for card in CONVERTED:
            with self.subTest(card=card):
                rec = _research(card)
                self.assertIsNotNone(rec)
                self.assertEqual((rec["status"], rec["batch"]), ("CONVERTED", "B1"))
        for card in DEFERRED:
            with self.subTest(card=card):
                rec = _research(card)
                self.assertIsNotNone(rec)
                self.assertEqual((rec["status"], rec["batch"]), ("DEFERRED", "B1"))

    def test_conversion_records_exist_for_converted_cards(self):
        for card in CONVERTED:
            with self.subTest(card=card):
                rec = _conversion(card)
                self.assertIsNotNone(rec)
                self.assertEqual(rec["batch"], "B1")
                self.assertIn("deviation", rec)

    def test_deferred_cards_have_no_conversion_record(self):
        for card in DEFERRED:
            with self.subTest(card=card):
                self.assertIsNone(_conversion(card))

    def test_tally_no_longer_lists_the_removed_hooks(self):
        text = _read(TALLY)
        for rel in REMOVED_FILES:
            if rel.endswith(".c") and rel.startswith("src_custom/"):
                self.assertNotIn(rel, text, rel)


class B1LayoutsTests(unittest.TestCase):
    def test_b1_layouts_are_declared_and_listed(self):
        layouts_c = _read(LAYOUTS_C)
        header = _read(LAYOUTS_H)
        table = _read(MECHANICS_TABLE)
        titles = _read(MECHANICS_TITLES)
        for name in B1_LAYOUTS:
            with self.subTest(layout=name):
                self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts_c)
                self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
                self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", table)
                self.assertIn(f"static const u8 sShot_Title_{name}[] APPEND_RODATA", titles)

    def test_b1_layouts_come_after_the_bug1_control(self):
        table = _read(MECHANICS_TABLE)
        self.assertLess(table.index("sScreenshotLayout_BUG1PlainSummonCtl"), table.index("sScreenshotLayout_B1LanceYes"))


if __name__ == "__main__":
    unittest.main()
