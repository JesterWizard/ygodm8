"""PG38: Chaos Emperor Dragon - Envoy of the End and Gilasaurus are skeleton rows; Spirit Ryu and Doppelganger are DEFERRED (legacy kept).

Checks the wiring, not the counts or end positions: the ON_SUMMON row with summon_from HAND and decider OPP, the SK_SEND_ALL_TO_GY
IGNITION cost, the PRIOR_OPP LP amount, the per-duelist NO_ACTIVATIONS timed lock and its enforcement sites, the RAM and backup
entries, the legacy files and symbols removed, and the card data change (monsterEffect 137 -> 0 for Chaos Emperor only).
"""

import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
CARD_DATA_INC = ROOT / "src_custom" / "generated" / "card_data_generated.inc"
EFFECT_H = ROOT / "include" / "effect.h"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
TIMED_LOCKS_C = ROOT / "src_custom" / "effect_system" / "effect_timed_locks.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
EFFECT_TEXT_HOOKS_C = ROOT / "src_custom" / "effect_text_hooks.c"
CED_LEGACY_C = ROOT / "src_custom" / "activated_effects" / "chaos_emperor_dragon_envoy_of_the_end.c"
GILASAURUS_C = ROOT / "src_custom" / "permanent_effects" / "gilasaurus.c"
MONSTER_EFFECTS_H = ROOT / "include" / "constants" / "monster_effects.h"
SPIRIT_RYU_C = ROOT / "src_custom" / "battle_effects" / "spirit_ryu.c"
DOPPELGANGER_C = ROOT / "src_custom" / "trap_effects" / "doppelganger.c"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def _entries(card_id: str):
    return [e for e in json.loads(_read(MANIFEST))["scripts"] if e["cardId"] == card_id]


class Pg38ManifestRows(unittest.TestCase):
    def test_gilasaurus_row_is_hand_summon_with_opponent_choice(self):
        (row,) = _entries("GILASAURUS")
        self.assertEqual(row["trigger"], "ON_SUMMON")
        self.assertEqual(row["summon_mode"], "SPECIAL")
        self.assertEqual(row["summon_from"], "HAND")
        self.assertIs(row["optional"], True)
        self.assertEqual(row["decider"], "OPP")
        self.assertIs(row["show_text"], False)
        (step,) = row["steps"]
        self.assertEqual(step["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual((step["from"], step["from_who"], step["to_who"]), ("GRAVEYARD", "OPP", "OPP"))
        self.assertEqual(step["position"], "DEFENSE")

    def test_chaos_emperor_row_is_send_all_cost_then_prior_damage_then_self_lock(self):
        (row,) = _entries("CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END")
        self.assertEqual(row["trigger"], "IGNITION")
        self.assertIs(row["opt"], True)
        ops = [s["op"] for s in row["steps"]]
        self.assertEqual(ops, ["SK_REQUIRE", "SK_CHANGE_LP", "SK_SEND_ALL_TO_GY", "SK_CHANGE_LP", "SK_TIMED_LOCK"])
        send = row["steps"][2]
        self.assertEqual((send["who"], send["zone"]), ("BOTH", ["HAND", "FIELD"]))
        damage = row["steps"][3]
        self.assertEqual((damage["who"], damage["amount"]), ("OPP", {"from": "PRIOR_OPP", "sign": -1, "mul": 300}))
        lock = row["steps"][4]
        self.assertEqual((lock["who"], lock["rules"], lock["until"]), ("SELF", ["NO_ACTIVATIONS"], "END_PHASE"))

    def test_spirit_ryu_and_doppelganger_have_no_skeleton_row(self):
        self.assertEqual(_entries("SPIRIT_RYU"), [])
        self.assertEqual(_entries("DOPPELGANGER"), [])

    def test_generator_check_renders_the_pg38_samples(self):
        gen = _load_generator()
        self.assertEqual(gen.check_pg38_four_cards(), None)


class Pg38GeneratedAndEncodings(unittest.TestCase):
    def test_table_renders_the_new_op_amount_and_self_lock(self):
        table = _read(TABLE_INC)
        self.assertIn("EFFECT_SCRIPT_SK_SEND_ALL_TO_GY, EFFECT_WHO_BOTH, 0, 0, 0, 0", table)
        self.assertIn("EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_PRIOR_OPP", table)
        self.assertIn("EFFECT_SCRIPT_SK_TIMED_LOCK, 0, EFFECT_TIMED_LOCK_SELF", table)

    def test_gilasaurus_registry_row_carries_the_opp_decider_flag(self):
        registry = _read(REGISTRY_INC)
        self.assertRegex(registry, r"GILASAURUS,\s*EFFECT_KIND_PERMANENT,\s*EFFECT_TYPE_TRIGGER,\s*EFFECT_EVENT_ON_SUMMON,"
                                   r"\s*EFFECT_META_NONE,\s*EFFECT_FLAG_OPTIONAL \| EFFECT_FLAG_OPTIONAL_OPP_DECIDER")

    def test_new_op_is_appended_after_send_field_card(self):
        enum = _read(SCRIPTS_H)
        self.assertRegex(enum, re.compile(r"EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_SEND_ALL_TO_GY,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS,[\s\S]*?EFFECT_SCRIPT_SK_TIMED_WATCH,[\s\S]*?EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF,[\s\S]*?EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};", re.S))

    def test_flags_and_rule_bits(self):
        effect = _read(EFFECT_H)
        self.assertIn("EFFECT_FLAG_OPTIONAL_OPP_DECIDER = 1 << 15", effect)
        self.assertIn("#define EFFECT_RULE_NO_ACTIVATIONS ((u64)1 << 36)", effect)
        skeleton = _read(SKELETON_H)
        self.assertIn("#define EFFECT_LP_PRIOR_OPP 7", skeleton)
        self.assertIn("#define EFFECT_TIMED_LOCK_SELF 1", skeleton)

    def test_generator_refuses_a_global_no_activations_lock_and_a_non_self_who(self):
        gen = _load_generator()
        entry = {"cardId": "CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", "trigger": "IGNITION", "opt": True,
                 "steps": [{"op": "SK_TIMED_LOCK", "rules": ["NO_ACTIVATIONS"], "until": "END_PHASE"}]}
        with self.assertRaises(SystemExit) as ctx:
            gen.render_scripts_table([entry], "pg38 test")
        self.assertIn("who SELF lock only", str(ctx.exception))


class Pg38EnforcementSites(unittest.TestCase):
    def test_per_duelist_lock_storage_and_api(self):
        timed = _read(TIMED_LOCKS_C)
        self.assertIn("u64 gEffectTimedSelfLocks[2];", timed)
        self.assertIn("void EffectTimedLocks_AddFor(u8 fixedDuelist, u64 rules)", timed)
        self.assertIn("u8 EffectTimedLocks_HasFor(u8 fixedDuelist, u64 rule)", timed)
        self.assertEqual(timed.count("gEffectTimedSelfLocks[DUEL_PLAYER] = 0;"), 2)  # turn boundary and duel start

    def test_check_sites_read_the_controller_lock(self):
        self.assertIn("EffectTimedLocks_HasFor(fixedDuelist, EFFECT_RULE_NO_ACTIVATIONS)", _read(DUEL_HELPERS_C))
        effect = _read(EFFECT_C)
        self.assertIn("EffectTimedLocks_HasFor(FixedDuelistOfTurn(ResolveController(ctx, &lockZone)), EFFECT_RULE_NO_ACTIVATIONS)",
                      effect)
        self.assertIn("e->kind == EFFECT_KIND_PERMANENT && e->type == EFFECT_TYPE_ACTIVATE", effect)
        self.assertIn("EffectTimedLocks_HasFor(Duel_FixedDuelistForMonsterRow(gMonEffect.row), EFFECT_RULE_NO_ACTIVATIONS)",
                      _read(MONSTER_HOOKS_C))

    def test_skeleton_ops_implement_the_send_all_and_prior_opp(self):
        ops = _read(OPS_C)
        self.assertIn("static enum DuelActionResult SendAllToGraveyard(const struct EffectRunCtx *run)", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_SEND_ALL_TO_GY:\n    return SendAllToGraveyard(run);", ops)
        self.assertIn("if (step->a1 == EFFECT_LP_PRIOR_OPP)\n    return ChangeLpPriorOpp(duelist, step, run);", ops)
        self.assertIn("EffectTimedLocks_AddFor(Duel_FixedDuelistForTurnDuelist(run->controller), EffectStep_RuleMask(step));", ops)

    def test_send_all_reads_no_fixed_rows(self):
        ops = _read(OPS_C)
        start = ops.index("static enum DuelActionResult SendAllToGraveyard(")
        body = ops[start:ops.index("\n}\n", start)]
        for token in ("gFixedZones", "OPPONENT_MONSTER_ROW", "PLAYER_MONSTER_ROW", "gDuel.board"):
            self.assertNotIn(token, body)


class Pg38RamAndBackup(unittest.TestCase):
    def test_ram_map_declares_the_per_duelist_locks_and_the_backup_size(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram gEffectTimedSelfLocks, 16", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5", ram)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_BACKUP_H))

    def test_backup_saves_and_restores_the_locks(self):
        backup = _read(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gEffectTimedSelfLocks, AI_SIM_SIZE_TIMED_SELF_LOCKS)", backup)
        self.assertIn("AiSimEffectBackupIn(b, gEffectTimedSelfLocks, AI_SIM_SIZE_TIMED_SELF_LOCKS)", backup)


class Pg38LegacyRemoved(unittest.TestCase):
    def test_chaos_emperor_effect_body_is_gone_summon_procedure_kept(self):
        legacy = _read(CED_LEGACY_C)
        for token in ("ActivateChaosEmperorDragonEnvoyOfTheEndEffect", "CanActivateChaosEmperorDragonEnvoyOfTheEnd",
                      "ResolveChaosEmperorDragonBoardWipe", "Duel_ChangeLp", "SendHandToGraveyardAndCount"):
            self.assertNotIn(token, legacy)
        self.assertIn("TrySpecialSummonChaosEmperorDragonEnvoyOfTheEndFromHand", legacy)

    def test_chaos_emperor_monster_branches_and_text_special_case_removed(self):
        self.assertNotIn("MONSTER_EFFECT_CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", _read(MONSTER_HOOKS_C))
        self.assertNotIn("CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", _read(EFFECT_TEXT_HOOKS_C))
        self.assertIn("MONSTER_EFFECT_UNUSED_CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END", _read(MONSTER_EFFECTS_H))

    def test_gilasaurus_opponent_summon_is_gone_from_the_procedure(self):
        gilasaurus = _read(GILASAURUS_C)
        self.assertNotIn("TrySummonOpponentGraveyardMonster", gilasaurus)
        self.assertIn("TrySpecialSummonGilasaurusFromHand", gilasaurus)

    def test_deferred_legacy_is_kept(self):
        self.assertIn("SPIRIT_RYU_ATK_BOOST", _read(ROOT / "include" / "spirit_ryu.h"))
        self.assertIn("TryApplySpiritRyuToPendingAction", _read(SPIRIT_RYU_C))
        self.assertIn("TryApplyDoppelgangerAfterEffectDamage", _read(DOPPELGANGER_C))


class Pg38CardData(unittest.TestCase):
    def test_chaos_emperor_points_at_the_registry_row(self):
        cards = json.loads(_read(CARD_MANIFEST))["cards"]
        (card,) = [c for c in cards if c.get("card_const") == "CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END"]
        self.assertEqual(card["monsterEffect"], 0)
        self.assertEqual(card["effect_texts"]["popup_1"].split(";")[0],
                         "Once per turn: You can pay 1000 LP")
        self.assertIn("You cannot activate other cards or effects during the turn you activate this card's effect.",
                      card["effect_texts"]["popup_2"])

    def test_generated_card_data_changes_only_chaos_emperor(self):
        text = _read(CARD_DATA_INC)
        self.assertIn(".monsterEffect = 0,", text)


if __name__ == "__main__":
    unittest.main()
