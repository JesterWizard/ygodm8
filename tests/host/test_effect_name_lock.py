#!/usr/bin/env python3
"""The per-turn name lock (src_custom/effect_system/effect_name_lock.c, include/effect_name_lock.h).

"You cannot activate cards, or the effects of cards, with that name for the rest of this turn" (Sangan, Witch of the Black
Forest). Checks: the generator's SK_SEARCH "lock_name" option (accepted for true only, SK_SEARCH only); the module's four
API functions; each activation gate calls NameLock_IsLocked; the turn-boundary and duel-start resets; the RAM map entry
gNameLockCardId (EWRAM, before the AI backup block, AI-backed).
"""

from __future__ import annotations

import importlib.util
import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_NAME_LOCK_C = ROOT / "src_custom" / "effect_system" / "effect_name_lock.c"
EFFECT_NAME_LOCK_H = ROOT / "include" / "effect_name_lock.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
TRAP_EFFECTS_HOOKS_C = ROOT / "src_custom" / "trap_effects_hooks.c"
TRAP_EFFECT_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
PERMANENT_HOOKS_C = ROOT / "src_custom" / "permanent_effect_hooks.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
INIT_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
RAM_MAP_DOC = ROOT / "documentation" / "ram-map.md"
MAKEFILE = ROOT / "Makefile"


def _load_generator():
    sys.path.insert(0, str(ROOT / "tools"))
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    open_brace = text.index("{", start)
    end = text.index("\n}", open_brace)
    return text[open_brace + 1 : end]


def _search(card_filter: dict | None = None, **extra) -> dict:
    step = {"op": "SK_SEARCH", "count": 1, "filter": card_filter or {"card_kind": "MONSTER"}}
    step.update(extra)
    return {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]}


def _render(entry: dict) -> str:
    return GEN.render_scripts_table([entry], "name lock test")


class NameLockGeneratorTests(unittest.TestCase):
    def test_lock_name_true_renders_the_lock_flag_in_a1(self):
        text = _render(_search(lock_name=True))
        self.assertIn("{ EFFECT_SCRIPT_SK_SEARCH, 0, EFFECT_STEP_LOCK_NAME, 1, 0,", text)

    def test_search_without_lock_name_has_no_flag(self):
        self.assertNotIn("EFFECT_STEP_LOCK_NAME", _render(_search()))

    def test_lock_name_must_be_true(self):
        for value in (False, "yes", 1, None, [True]):
            with self.subTest(value=value):
                with self.assertRaises(SystemExit) as ctx:
                    _render(_search(lock_name=value))
                self.assertIn("lock_name must be true", str(ctx.exception))

    def test_lock_name_needs_count_one(self):
        for count in (2, "ALL", 0):
            with self.subTest(count=count):
                with self.assertRaises(SystemExit) as ctx:
                    _render(_search(count=count, lock_name=True))
                self.assertIn("lock_name needs count 1", str(ctx.exception))
        self.assertIn("EFFECT_STEP_LOCK_NAME", _render(_search(lock_name=True)))

    def test_lock_name_is_refused_on_other_ops(self):
        others = [
            {"op": "SK_ADD_FROM_GY", "count": 1, "lock_name": True},
            {"op": "SK_DRAW", "who": "SELF", "lock_name": True},
            {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "lock_name": True},
            {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "lock_name": True},
        ]
        for step in others:
            with self.subTest(op=step["op"]):
                with self.assertRaises(SystemExit) as ctx:
                    _render({"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [step]})
                self.assertIn("unknown keys ['lock_name']", str(ctx.exception))

    def test_the_generator_self_check_covers_lock_name(self):
        self.assertTrue(callable(GEN.check_search_lock_name))
        self.assertIn("check_search_lock_name()", _read(GENERATOR))
        GEN.check_search_lock_name()

    def test_the_spec_lists_lock_name_on_sk_search_only(self):
        keys = {op: spec["keys"] for op, spec in GEN.SKELETON_SPECS.items() if "lock_name" in spec["keys"]}
        self.assertEqual(set(keys), {"SK_SEARCH"})


class NameLockModuleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = _read(EFFECT_NAME_LOCK_C)
        cls.header = _read(EFFECT_NAME_LOCK_H)

    def test_header_declares_the_four_api_functions(self):
        self.assertRegex(self.header, r"void NameLock_Set\(u8 fixedDuelist, u16 cardId\);")
        self.assertRegex(self.header, r"u8 NameLock_IsLocked\(u8 fixedDuelist, u16 cardId\);")
        self.assertRegex(self.header, r"void NameLock_OnTurnBoundary\(void\);")
        self.assertRegex(self.header, r"void NameLock_ResetDuelState\(void\);")

    def test_module_defines_the_four_api_functions(self):
        for signature in ("void NameLock_Set(u8 fixedDuelist, u16 cardId)", "u8 NameLock_IsLocked(u8 fixedDuelist, u16 cardId)",
                          "void NameLock_OnTurnBoundary(void)", "void NameLock_ResetDuelState(void)"):
            with self.subTest(signature=signature):
                self.assertIn(signature + "\n{", self.source)

    def test_is_locked_is_false_for_no_card_or_a_bad_duelist(self):
        body = _function_body(self.source, "u8 NameLock_IsLocked(u8 fixedDuelist, u16 cardId)")
        self.assertIn("cardId == CARD_NONE", body)
        self.assertIn("fixedDuelist > DUEL_OPPONENT", body)

    def test_both_clears_cover_both_duelists(self):
        for signature in ("void NameLock_OnTurnBoundary(void)", "void NameLock_ResetDuelState(void)"):
            body = _function_body(self.source, signature)
            self.assertIn("gNameLockCardId[DUEL_PLAYER] = CARD_NONE;", body)
            self.assertIn("gNameLockCardId[DUEL_OPPONENT] = CARD_NONE;", body)

    def test_the_module_is_picked_up_by_the_wildcard_build(self):
        makefile = _read(MAKEFILE)
        self.assertIn("CUSTOM_SRCS := $(wildcard $(C_SUBDIR_CUSTOM)/*.c $(C_SUBDIR_CUSTOM)/*/*.c", makefile)
        self.assertNotIn("effect_name_lock", makefile)


class NameLockGateTests(unittest.TestCase):
    """Each activation gate calls NameLock_IsLocked (or the trap-response variant that does)."""

    def test_turn_player_activation_check_applies_the_turn_player_lock(self):
        text = _read(DUEL_HELPERS_C)
        body = _function_body(text, "u8 Duel_IsCardActivationBlocked(u16 cardId)")
        self.assertIn("NameLock_IsLocked(TurnDuelistToFixed(ACTIVE_DUELIST), cardId)", body)
        self.assertIn("IsCardActivationBlockedById(cardId, TurnDuelistToFixed(ACTIVE_DUELIST))", body)

    def test_fixed_duelist_variant_is_declared_and_applies_its_own_lock(self):
        text = _read(DUEL_HELPERS_C)
        self.assertIn("u8 Duel_IsCardActivationBlockedFor(u8 fixedDuelist, u16 cardId)", _read(DUEL_HELPERS_H))
        body = _function_body(text, "u8 Duel_IsCardActivationBlockedFor(u8 fixedDuelist, u16 cardId)")
        self.assertIn("NameLock_IsLocked(fixedDuelist, cardId)", body)
        self.assertIn("IsCardActivationBlockedById(cardId, fixedDuelist)", body)

    def test_card_checks_are_one_static_helper(self):
        text = _read(DUEL_HELPERS_C)
        self.assertIn("static u8 IsCardActivationBlockedById(u16 cardId, u8 fixedDuelist)", text)
        self.assertNotIn("NameLock", _function_body(text, "static u8 IsCardActivationBlockedById(u16 cardId, u8 fixedDuelist)"))

    def test_inactive_backrow_trap_responses_use_the_fixed_variant(self):
        for path, count in ((TRAP_EFFECTS_HOOKS_C, 2), (TRAP_EFFECT_HOOKS_C, 3)):
            with self.subTest(file=path.name):
                text = _read(path)
                self.assertEqual(text.count("Duel_IsCardActivationBlockedFor(Duel_FixedDuelistForTurnDuelist(INACTIVE_DUELIST)"),
                                 count)
                self.assertNotRegex(text, r"Duel_IsCardActivationBlocked\((?!For)")

    def test_monster_effect_gates_use_the_monster_row_duelist(self):
        text = _read(MONSTER_HOOKS_C)
        self.assertEqual(text.count("NameLock_IsLocked(Duel_FixedDuelistForMonsterRow(gMonEffect.row), zone->id)"), 2)
        self.assertIn("if (NameLock_IsLocked(Duel_FixedDuelistForMonsterRow(gMonEffect.row), zone->id))\n    return FALSE;",
                      text)

    def test_permanent_effect_gates_use_the_row_controller(self):
        text = _read(PERMANENT_HOOKS_C)
        self.assertEqual(text.count("NameLock_IsLocked(PermanentRowFixedDuelist(gActiveEffect.turnRow), gActiveEffect.cardId)"), 2)
        body = _function_body(text, "static u8 PermanentRowFixedDuelist(u8 turnRow)")
        self.assertIn("Duel_FixedDuelistForTurnDuelist(ACTIVE_DUELIST)", body)
        self.assertIn("Duel_FixedDuelistForTurnDuelist(INACTIVE_DUELIST)", body)

    def test_turn_effect_gate_uses_the_row_controller(self):
        text = _read(TURN_HOOKS_C)
        self.assertIn("NameLock_IsLocked(TurnRowFixedDuelist(gActiveEffect.turnRow), gActiveEffect.cardId)", text)
        gate =_function_body(text, "static unsigned char ShouldActivateTurnEffect__Hook(void)")
        self.assertIn("NameLock_IsLocked(", gate)

    def test_skeleton_trigger_guards_check_the_owner_lock(self):
        text = _read(SKELETON_TRIGGERS_C)
        for guard in ("u8 EffectCond_SkelSelfEvent(struct EffectCtx *ctx)",
                      "u8 EffectCond_SkelSelfSentToGy(struct EffectCtx *ctx)",
                      "u8 EffectCond_SkelSelfSummoned(struct EffectCtx *ctx)"):
            with self.subTest(guard=guard):
                self.assertIn("NameLock_IsLocked(", _function_body(text, guard))

    def test_continuous_stat_and_rule_paths_do_not_check_the_lock(self):
        text = _read(SKELETON_TRIGGERS_C)
        for guard in ("u8 EffectCond_SkelStandby(struct EffectCtx *ctx)",):
            self.assertNotIn("NameLock_IsLocked", _function_body(text, guard))


class NameLockResetAndSearchTests(unittest.TestCase):
    def test_turn_boundary_clears_the_lock_in_the_turn_hook(self):
        body = _function_body(_read(TURN_HOOKS_C), "void TryActivatingTurnEffects__Replacement(void)")
        self.assertEqual(body.count("NameLock_OnTurnBoundary();"), 1)

    def test_duel_start_clears_the_lock_in_init_board(self):
        body = _function_body(_read(INIT_HOOKS_C), "void InitBoard__Replacement(void)")
        self.assertEqual(body.count("NameLock_ResetDuelState();"), 1)

    def test_search_sets_the_lock_only_for_the_added_card(self):
        text = _read(SKELETON_OPS_C)
        body = _function_body(text, "static enum DuelActionResult SearchFromDeck(const struct EffectScriptStep *step,")
        # PG18: the lock is set before the card moves (so the card's own add trigger sees it), and a failed add puts the
        # earlier lock back. The lock is not set after the add any more.
        self.assertIn("NameLock_Set(fixedDuelist, cardId);", body)
        self.assertLess(body.index("NameLock_Set(fixedDuelist, cardId);"), body.index("Duel_AddDeckCardToHand(controller, cardId, TRUE)"))
        self.assertLess(body.index("Duel_AddDeckCardToHand(controller, cardId, TRUE)"), body.index("NameLock_Set(fixedDuelist, previousLock)"))

    def test_step_flag_is_defined_in_the_skeleton_header(self):
        self.assertIn("#define EFFECT_STEP_LOCK_NAME 0x01", _read(SKELETON_H))


class NameLockRamMapTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.ram = _read(EWRAM_S)
        cls.lines = [line.split("@", 1)[0].strip() for line in cls.ram.splitlines()]

    def _index(self, needle: str) -> int:
        for index, line in enumerate(self.lines):
            if line == needle:
                return index
        self.fail(f"{needle!r} not in ram_map_ewram.s")

    def test_name_lock_array_is_two_u16(self):
        self._index("_kernel_malloc_ewram_array gNameLockCardId, 4")

    def test_name_lock_is_after_hangman_and_before_the_ai_backup(self):
        lock = self._index("_kernel_malloc_ewram_array gNameLockCardId, 4")
        hangman = self._index("_kernel_malloc_ewram gHangmanSelf, 4")
        backup = self._index("_kernel_malloc_ewram_array gAiSimEffectBackup, AI_SIM_EFFECT_BACKUP_BYTES")
        self.assertLess(hangman, lock)
        self.assertLess(lock, backup)

    def test_ai_backup_includes_the_name_lock(self):
        text = _read(AI_BACKUP_C)
        self.assertIn("extern u16 gNameLockCardId[2];", text)
        self.assertIn("#define AI_SIM_SIZE_NAME_LOCK_CARD_ID 0x4", text)
        self.assertEqual(text.count("AiSimEffectBackupOut(b, gNameLockCardId, AI_SIM_SIZE_NAME_LOCK_CARD_ID);"), 1)
        self.assertEqual(text.count("AiSimEffectBackupIn(b, gNameLockCardId, AI_SIM_SIZE_NAME_LOCK_CARD_ID);"), 1)

    def test_ram_map_doc_has_a_row(self):
        self.assertIn("| Per-turn name lock |", _read(RAM_MAP_DOC))


if __name__ == "__main__":
    unittest.main()
