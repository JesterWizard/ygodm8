#!/usr/bin/env python3
"""PG21: dice (Graceful Dice, Dice Jar), the turn-player End Phase row (Ectoplasmer), the timed rule locks (Sasuke Samurai #2) and
the battle-position row (Andro Sphinx). The checks name the shapes and the wiring, not counts or end positions."""

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
TABLE = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EVENTS_H = ROOT / "include" / "effect_events.h"
TIMED_C = ROOT / "src_custom" / "effect_system" / "effect_timed_locks.c"
DICE_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_dice.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
BATTLE_C = ROOT / "src_custom" / "battle_damage_hooks.c"
INIT_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
FIVE = ("GRACEFUL_DICE", "DICE_JAR", "ECTOPLASMER", "SASUKE_SAMURAI_2", "ANDRO_SPHINX")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


class Pg21ManifestTests(unittest.TestCase):
    def test_each_of_the_five_cards_has_a_skeleton_entry(self):
        cards = {s["cardId"] for s in json.loads(_read(MANIFEST))["scripts"]}
        for card in FIVE:
            with self.subTest(card=card):
                self.assertIn(card, cards)

    def test_generator_skeleton_sample_check_passes(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("PG21 dice and locks ok", result.stdout)

    def test_new_ops_are_in_the_generated_table(self):
        table = _read(TABLE)
        for name in ("EFFECT_SCRIPT_SK_ROLL_DIE", "EFFECT_SCRIPT_SK_DICE_DUEL", "EFFECT_SCRIPT_SK_TIMED_LOCK"):
            with self.subTest(op=name):
                self.assertIn(name, table)
        self.assertIn("EFFECT_WHO_TURN_PLAYER", table)
        self.assertIn("EFFECT_WHO_OPP_OF_TURN_PLAYER", table)
        self.assertIn("EFFECT_STAT_DELTA_AMOUNT_DIE", table)

    def test_end_phase_both_guard_is_registered(self):
        self.assertIn("EffectCond_SkelEndPhaseBoth", _read(REGISTRY))

    def test_skeleton_header_declares_the_pg21_entry_points(self):
        header = _read(SKELETON_H)
        for name in ("EffectSkeleton_RollDie", "EffectSkeleton_DiceDuel", "EffectTimedLocks_Add", "EffectTimedLocks_Has",
                     "EffectTimedLocks_OnTurnBoundary", "EffectTimedLocks_ResetAll", "EffectCond_SkelEndPhaseBoth"):
            with self.subTest(name=name):
                self.assertIn(name, header)


class Pg21LegacyRemovalTests(unittest.TestCase):
    def test_legacy_bodies_are_gone(self):
        # PG21: the emptied legacy files are deleted (their enum slots stay).
        for path in ("spell_effects/ectoplasmer.c", "spell_effects/graceful_dice.c", "activated_effects/dice_jar.c"):
            self.assertFalse((ROOT / "src_custom" / path).exists(), path)
        self.assertFalse((ROOT / "include" / "ectoplasmer.h").exists())
        self.assertNotIn("ApplyAndroSphinxBattleEffect", _read(ROOT / "src_custom" / "activated_effects" / "andro_sphinx.c"))
        self.assertNotIn("ApplyAndroSphinxBattleEffect", _read(BATTLE_C))
        self.assertNotIn("ActivateSasukeSamurai2Effect", _read(ROOT / "src_custom" / "activated_effects" / "sasuke_samurai_2.c"))

    def test_generated_dispatch_no_longer_routes_the_legacy_effects(self):
        cases = _read(ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc")
        self.assertNotIn("EffectGracefulDice", cases)
        self.assertNotIn("EffectEctoplasmer", cases)


class Pg21TimedLockTests(unittest.TestCase):
    def test_storage_is_declared_in_the_ram_map_and_the_backup(self):
        self.assertIn("gEffectTimedRuleLocks", _read(RAM_EWRAM))
        self.assertIn("gEffectTimedRuleLocks", _read(AI_BACKUP_C))

    def test_global_lock_check_consults_the_timed_locks(self):
        body = _read(EFFECT_C)
        start = body.index("u8 Effect_GlobalRuleLocks(u64 rule, u16 exceptCardId)")
        self.assertIn("EffectTimedLocks_Has(rule)", body[start:start + 400])

    def test_timed_locks_are_cleared_at_the_turn_boundary_and_at_duel_start(self):
        self.assertIn("EffectTimedLocks_OnTurnBoundary();", _read(EVENTS_C))
        self.assertIn("EffectTimedLocks_ResetAll();", _read(INIT_HOOKS_C))

    def test_timed_lock_module_only_ors_clears_and_reads(self):
        body = _read(TIMED_C)
        self.assertIn("gEffectTimedRuleLocks |= rules;", body)
        self.assertIn("gEffectTimedRuleLocks = 0;", body)


class Pg21DiceTests(unittest.TestCase):
    def test_die_is_rolled_into_the_run_and_announced(self):
        body = _read(DICE_C)
        self.assertIn("RandRangeU8(1, DIE_SIDES)", body)
        self.assertIn("*run->die = roll;", body)
        self.assertIn("Die result:", body)

    def test_dice_duel_rerolls_ties_and_keeps_the_legacy_maths(self):
        body = _read(DICE_C)
        self.assertIn("while (activeRoll == inactiveRoll)", body)
        self.assertIn("DICE_JAR_MAX_DAMAGE 6000", body)
        self.assertIn("DICE_JAR_DAMAGE_PER_PIP 500", body)


class Pg21EventPositionTests(unittest.TestCase):
    def test_loser_defense_flag_is_declared_and_set_by_the_emitter(self):
        self.assertIn("EFFECT_EVENT_BATTLE_LOSER_DEFENSE", _read(EVENTS_H))
        self.assertIn("if (loserDefense)", _read(EVENTS_C))

    def test_battle_hook_reads_the_loser_position_before_the_clear(self):
        body = _read(BATTLE_C)
        self.assertEqual(len(re.findall(r"u8 loserDefense = zone->isDefending", body)), 2)
        self.assertIn("destroyedId, DUEL_PLAYER, loserDefense);", body)
        self.assertIn("destroyedId, DUEL_OPPONENT, loserDefense);", body)


if __name__ == "__main__":
    unittest.main()
