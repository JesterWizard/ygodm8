"""PG11: SK_STAT_COPY (Shield and Sword, Amazoness Spellcaster, Riryoku, Copycat) and the UNTIL_EOT stat store.

Shield and Sword, Amazoness Spellcaster and Riryoku are ACTIVATE Spells; Copycat is an ON_SUMMON monster that copies one
opponent monster's original ATK / DEF. The changes that end at the End Phase are kept in the UNTIL_EOT store
(gEffectEotAtkDelta / gEffectEotDefDelta). The legacy code for the four cards is gone. The C runtime is not run on the host:
these tests check the generator's rows and rejections, the runtime's modes, the store's clear sites and the RAM map.
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
STAT_DELTA_C = ROOT / "src_custom" / "effect_system" / "effect_stat_delta.c"
STAT_DELTA_H = ROOT / "include" / "effect_stat_delta.h"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
RAM_IWRAM = ROOT / "asm" / "ram_map_iwram.s"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
SRC_ROOTS = (ROOT / "src_custom", ROOT / "include")

PG11_CARDS = ("SHIELD_AND_SWORD", "AMAZONESS_SPELLCASTER", "RIRYOKU", "COPYCAT")
APPROVED_TEXT = {
    "SHIELD_AND_SWORD": "Switch the original ATK and DEF of all face-up monsters currently on the field, until the end of this turn.",
    "AMAZONESS_SPELLCASTER": "Target 1 Amazoness monster you control and 1 face-up monster your opponent controls; switch the original ATK "
                             "of those targets until the end of this turn.",
    "RIRYOKU": "Target 2 face-up monsters on the field; halve the ATK of 1 monster, and if you do, add that lost ATK to the other "
               "monster. These effects last until the end of this turn.",
    "COPYCAT": "If this card is Summoned: Target 1 face-up monster your opponent controls; this card's ATK/DEF become equal to "
               "that monster's original ATK/DEF.",
}
LEGACY_FILES = (
    ROOT / "src_custom" / "spell_effects" / "shield_and_sword.c",
    ROOT / "src_custom" / "spell_effects" / "amazoness_spellcaster.c",
    ROOT / "src_custom" / "spell_effects" / "riryoku.c",
    ROOT / "src_custom" / "activated_effects" / "copycat.c",
    ROOT / "src_custom" / "card_passives" / "copycat.c",
    ROOT / "include" / "copycat.h",
)
LEGACY_SYMBOLS = (
    "gShieldAndSwordActive", "EffectShieldAndSword", "EffectAMAZONESS_SPELLCASTER", "EffectRiryoku",
    "CanActivateAMAZONESS_SPELLCASTER", "gCopycatBoardStats", "gComputingCopycatStats", "ActivateCopycatEffect",
    "ApplyCopycatStatsToCardInfo", "StoreCopycatBoardStats", "ClearCopycatBoardStatsForZone", "MONSTER_EFFECT_COPYCAT",
    "gRiryokuSourceRow", "gRiryokuRecipientRow", "IsRiryokuCard", "BeginRiryokuTargeting", "DUEL_CURSOR_RIRYOKU_SOURCE",
)


def _load_generator():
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
    return text[open_brace + 1:end]


def _manifest_entries(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


def _render(entries: list[dict]) -> str:
    return GEN.render_scripts_table(entries, "pg11 test")


class ManifestRowTests(unittest.TestCase):
    def test_shield_and_amazoness_and_riryoku_are_activate_spells(self):
        for card in ("SHIELD_AND_SWORD", "AMAZONESS_SPELLCASTER", "RIRYOKU"):
            entries = _manifest_entries(card)
            self.assertEqual([(e.get("kind"), e["trigger"]) for e in entries], [("SPELL", "ACTIVATE")], msg=card)
            self.assertEqual(len(entries[0]["steps"]), 1, msg=card)
            self.assertEqual(entries[0]["steps"][0]["op"], "SK_STAT_COPY", msg=card)

    def test_copycat_is_a_mandatory_on_summon_row(self):
        entries = _manifest_entries("COPYCAT")
        self.assertEqual([e["trigger"] for e in entries], ["ON_SUMMON"])
        self.assertFalse(entries[0].get("optional", False))
        self.assertEqual(entries[0]["steps"], [{"op": "SK_STAT_COPY", "mode": "TO_SELF"}])

    def test_rendered_rows_name_the_side_and_mode(self):
        self.assertIn("{ EFFECT_SCRIPT_SK_STAT_COPY, EFFECT_WHO_BOTH, EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_DEF, 0, 0, ",
                      _render(_manifest_entries("SHIELD_AND_SWORD")))
        self.assertIn("{ EFFECT_SCRIPT_SK_STAT_COPY, EFFECT_WHO_SELF, EFFECT_STAT_COPY_SWAP_ORIGINAL_ATK_PICKED, 0, 0, ",
                      _render(_manifest_entries("AMAZONESS_SPELLCASTER")))
        self.assertIn("{ EFFECT_SCRIPT_SK_STAT_COPY, EFFECT_WHO_BOTH, EFFECT_STAT_COPY_HALVE_AND_GIVE, 0, 0, 0 }",
                      _render(_manifest_entries("RIRYOKU")))
        self.assertIn("{ EFFECT_SCRIPT_SK_STAT_COPY, EFFECT_WHO_OPP, EFFECT_STAT_COPY_TO_SELF, 0, 0, 0 }",
                      _render(_manifest_entries("COPYCAT")))

    def test_amazoness_first_pick_filter_is_an_amazoness_monster(self):
        step = _manifest_entries("AMAZONESS_SPELLCASTER")[0]["steps"][0]
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "name_contains": "Amazoness"})

    def test_card_popups_are_the_approved_texts(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for card, text in APPROVED_TEXT.items():
            with self.subTest(card=card):
                self.assertEqual(cards[card]["effect_texts"]["popup_1"], text)
                self.assertEqual(cards[card]["description"]["pages"], text)

    def test_copycat_has_no_monster_effect_id(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        self.assertEqual(cards["COPYCAT"]["monsterEffect"], 0)


class GeneratorRuleTests(unittest.TestCase):
    def test_turn_stages_and_copy_modes_are_refused_outside_their_entries(self):
        for entry in (
            {"cardId": "SKELETON_SAMPLE", "trigger": "PERMANENT", "steps": [{"op": "SK_STAT_COPY", "mode": "HALVE_AND_GIVE"}]},
            {"cardId": "SKELETON_SAMPLE", "trigger": "ACTIVATE", "kind": "SPELL",
             "steps": [{"op": "SK_STAT_COPY", "mode": "TO_SELF"}]},
            {"cardId": "SKELETON_SAMPLE", "trigger": "ON_SUMMON", "steps": [{"op": "SK_STAT_COPY", "mode": "HALVE_AND_GIVE"}]},
        ):
            with self.subTest(entry=entry):
                with self.assertRaises(SystemExit):
                    _render([entry])

    def test_until_eot_is_refused_in_a_permanent_entry(self):
        entry = {"cardId": "SKELETON_SAMPLE", "trigger": "PERMANENT",
                 "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 300, "mode": "UNTIL_EOT"}]}
        with self.assertRaises(SystemExit):
            _render([entry])

    def test_until_eot_row_renders_the_flag_without_lasting(self):
        entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE",
                 "steps": [{"op": "SK_STAT_DELTA", "stat": "DEF", "amount": 300, "mode": "UNTIL_EOT", "who": "SELF"}]}
        self.assertIn("EFFECT_STAT_DELTA_DEF | EFFECT_STAT_DELTA_UNTIL_EOT, 0, 300, ", _render([entry]))


class RuntimeTests(unittest.TestCase):
    def test_flags_and_modes_are_defined(self):
        header = _read(EFFECT_SKELETON_H)
        self.assertIn("#define EFFECT_STAT_DELTA_UNTIL_EOT  0x80", header)
        for name in ("SWAP_ORIGINAL_ATK_DEF", "SWAP_ORIGINAL_ATK_PICKED", "HALVE_AND_GIVE", "TO_SELF"):
            self.assertIn(f"#define EFFECT_STAT_COPY_{name} ", header, msg=name)
        self.assertIn("EFFECT_SCRIPT_SK_STAT_COPY", _read(EFFECT_SCRIPTS_H))

    def test_op_is_dispatched_gated_and_listed_as_a_skeleton_op(self):
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_STAT_COPY:\n    return StatCopyStepHasTarget(&plain, run);", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_STAT_COPY:\n    return StatCopyOp(step, run);", ops)
        self.assertIn("|| op == EFFECT_SCRIPT_SK_STAT_COPY || op == EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON\n      || op == EFFECT_SCRIPT_SK_DISCARD_SELF || op == EFFECT_SCRIPT_SK_END_BATTLE_PHASE\n      || op == EFFECT_SCRIPT_SK_WIN_COUNTDOWN || op == EFFECT_SCRIPT_SK_SET_FROM_HAND\n      || op == EFFECT_SCRIPT_SK_HAND_EXCHANGE || op == EFFECT_SCRIPT_SK_DECK_SELECT_OPP_PICK\n      || op == EFFECT_SCRIPT_SK_ROLL_DIE || op == EFFECT_SCRIPT_SK_DICE_DUEL || op == EFFECT_SCRIPT_SK_TIMED_LOCK)", ops)

    def test_halve_halves_the_first_pick_and_gives_the_lost_amount(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult StatCopyHalveAndGive(")
        self.assertIn("lost = (u16)(Duel_GetZoneFinalAtk(x) / 2);", body)
        self.assertIn("EffectStatDelta_AddEot(x, -(s32)lost, 0);", body)
        self.assertIn("EffectStatDelta_AddEot(y, (s32)lost, 0);", body)

    def test_halve_human_pick_lists_own_monsters_first(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult StatCopyHalveAndGive(")
        self.assertIn("candidates[nOwn + i] = opp[i];", body)
        self.assertLess(body.index("StatCopyCandidates(EFFECT_WHO_SELF"), body.index("EffectSkeleton_PlayerPickZoneOwnFirst(candidates, n"))
        self.assertIn("EffectSkeleton_PlayerPickZoneOwnFirst(candidates, n", body)

    def test_swap_picked_switches_the_two_original_atks(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult StatCopySwapPicked(")
        self.assertIn("EffectStatDelta_AddEot(a, origB - origA, 0);", body)
        self.assertIn("EffectStatDelta_AddEot(b, origA - origB, 0);", body)

    def test_swap_all_uses_the_card_data_originals_for_each_monster(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult StatCopySwapAll(")
        self.assertIn("EffectStatDelta_AddEot(zone, origDef - origAtk, origAtk - origDef);", body)
        self.assertIn("gCardData_NEW[zone->id].atk", _read(OPS_C))

    def test_to_self_is_lasting_and_takes_the_difference_from_the_source_originals(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult StatCopyToSelf(")
        self.assertIn("EffectAtkScale_AddDelta(self, StatCopyOriginalAtk(target) - StatCopyOriginalAtk(self));", body)
        self.assertIn("EffectStatDelta_AddLastingDef(self, StatCopyOriginalDef(target) - StatCopyOriginalDef(self));", body)

    def test_eot_store_is_applied_in_the_stat_pipeline(self):
        body = _function_body(_read(STAT_DELTA_C), "void ApplyEffectStatDeltasToCardInfo(")
        self.assertIn("gEffectEotAtkDelta[slot][col]", body)
        self.assertIn("gEffectEotDefDelta[slot][col]", body)

    def test_eot_store_is_cleared_at_the_turn_boundary_cell_clear_and_duel_start(self):
        turn = _read(TURN_HOOKS_C)
        self.assertEqual(turn.count("EffectStatDelta_ClearEot();"), 1)
        clear_zone = _function_body(_read(STAT_DELTA_C), "void EffectStatDelta_OnZoneCleared(")
        self.assertIn("gEffectEotAtkDelta[slot][col] = 0;", clear_zone)
        self.assertIn("gEffectEotDefDelta[slot][col] = 0;", clear_zone)
        reset_all = _function_body(_read(STAT_DELTA_C), "void EffectStatDelta_ResetAll(")
        self.assertIn("EffectStatDelta_ClearEot();", reset_all)

    def test_shield_swap_is_gone_from_the_stat_pipeline(self):
        text = _read(CARD_HOOKS_C)
        self.assertNotIn("CardUsesMonsterCombatStats(zone->id)) {\n    u16 atk", text)
        self.assertNotIn("gShieldAndSwordActive", text)


class RamMapTests(unittest.TestCase):
    def test_eot_stores_are_allocated_in_ewram(self):
        ram = _read(RAM_EWRAM)
        self.assertIn("_kernel_malloc_ewram_array gEffectEotAtkDelta, 0x14", ram)
        self.assertIn("_kernel_malloc_ewram_array gEffectEotDefDelta, 0x14", ram)

    def test_eot_stores_are_declared_and_backed_up(self):
        self.assertIn("extern s16 gEffectEotAtkDelta[2][MAX_ZONES_IN_ROW];", _read(STAT_DELTA_H))
        backup = _read(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gEffectEotAtkDelta, AI_SIM_SIZE_EFFECT_EOT_ATK_DELTA);", backup)
        self.assertIn("AiSimEffectBackupIn(b, gEffectEotDefDelta, AI_SIM_SIZE_EFFECT_EOT_DEF_DELTA);", backup)

    def test_backup_total_includes_the_two_stores(self):
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x645", _read(RAM_EWRAM))
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x645", _read(AI_BACKUP_H))

    def test_legacy_copycat_guard_and_riryoku_cursor_ram_are_gone(self):
        self.assertIsNone(re.search(r"\bgComputingCopycatStats\b", _read(RAM_IWRAM)))
        ewram = _read(RAM_EWRAM)
        self.assertNotIn("gCopycatBoardStats", ewram)
        self.assertNotIn("gRiryokuSourceRow", ewram)
        self.assertNotIn("gRiryokuRecipientRow", ewram)


class LegacyRemovalTests(unittest.TestCase):
    def test_legacy_files_are_deleted(self):
        for path in LEGACY_FILES:
            with self.subTest(path=path.name):
                self.assertFalse(path.exists(), msg=str(path))

    def test_legacy_symbols_are_gone_from_src_custom_and_include(self):
        generated = ROOT / "src_custom" / "generated"
        for root in SRC_ROOTS:
            for path in root.rglob("*"):
                if not path.is_file() or path.suffix not in (".c", ".h", ".inc") or generated in path.parents:
                    continue
                text = _read(path)
                for symbol in LEGACY_SYMBOLS:
                    if re.search(r"\b%s\b" % re.escape(symbol), text):
                        self.fail(f"{symbol} still in {path.relative_to(ROOT)}")

    def test_riryoku_atk_store_stays_for_its_other_callers(self):
        self.assertIn("void AddRiryokuAtkDelta(struct DuelCard *zone, s16 amount);", _read(ROOT / "include" / "riryoku.h"))


if __name__ == "__main__":
    unittest.main()
