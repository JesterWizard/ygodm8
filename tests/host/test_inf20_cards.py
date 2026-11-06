"""INF20: Destiny HERO - Disk Commander (per-entry once-per-Duel mark), Instant Fusion (binder-less LAST CARD monster lock), Lightsworn
Barrier (TRAP_ON_ATTACK event_filter on the attacked monster) and Evil HERO Inferno Wing (RULE PIERCING, the higher printed ATK or DEF
burn). Proofs are emulator layouts 620 to 635 (documentation/effect-data-system.md, INF20 section; outputs in /home/user/shots/inf20_N,
N = layout - 619)."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
GX_STATUS = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
FIVEDS_STATUS = ROOT / "documentation" / "card_streamlining" / "fiveds_research_status.json"
GX_CONVERSIONS = ROOT / "documentation" / "card_streamlining" / "gx_conversions.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
ONCE_C = ROOT / "src_custom" / "effect_system" / "effect_once_per_duel.c"
ONCE_H = ROOT / "include" / "effect_once_per_duel.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
BIND_C = ROOT / "src_custom" / "effect_system" / "effect_bind.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
TARGET_C = ROOT / "src_custom" / "effect_system" / "effect_attack_target.c"
TARGET_H = ROOT / "include" / "effect_attack_target.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
CODE_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
AI_ATTACK = ROOT / "src_custom" / "ai_attack_hooks.c"
BATTLE_HOOKS = ROOT / "src_custom" / "battle_damage_hooks.c"
SIMPLE_PIERCERS = ROOT / "src_custom" / "battle_effects" / "simple_piercers.c"
TURN_HOOKS = ROOT / "src_custom" / "turn_effect_hooks.c"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"

DISK_LEGACY = ["src_custom/activated_effects/destiny_hero_disk_commander.c"]
INSTANT_FUSION_LEGACY = ["src_custom/spell_effects/instant_fusion.c", "include/instant_fusion.h"]
LIGHTSWORN_LEGACY = ["src_custom/trap_effects/lightsworn_barrier.c", "include/lightsworn_barrier.h"]
INFERNO_LEGACY = ["src_custom/permanent_effects/evil_hero_inferno_wing.c", "include/evil_hero_inferno_wing.h"]


def _read(path):
    return Path(path).read_text(encoding="utf-8")


def _rows(card_id):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card_id]


def _status(card_id, path=GX_STATUS):
    cards = json.loads(_read(path))["cards"]
    return [c for c in cards if c.get("cardId") == card_id][0]


class DiskCommanderRows(unittest.TestCase):
    def test_one_optional_once_per_duel_summon_row(self):
        rows = _rows("DESTINY_HERO_DISK_COMMANDER")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "ON_SUMMON")
        self.assertEqual(row["summon_mode"], "SPECIAL")
        self.assertEqual(row["summon_from"], "GRAVEYARD")
        self.assertIs(row["optional"], True)
        self.assertIs(row["once_per_duel"], True)
        self.assertEqual(row["steps"], [{"op": "SK_DRAW", "who": "SELF", "count": 2}])

    def test_legacy_removed_and_monster_effect_slot_kept(self):
        for rel in DISK_LEGACY:
            self.assertFalse((ROOT / rel).exists(), rel)
        self.assertIn("MONSTER_EFFECT_UNUSED_DISK_COMMANDER", _read(ROOT / "include" / "constants" / "monster_effects.h"))
        card = [c for c in json.loads(_read(ROOT / "tools" / "card_data_manifest.json"))["cards"]
                if c.get("card_const") == "DESTINY_HERO_DISK_COMMANDER"][0]
        self.assertEqual(card["monsterEffect"], 0)
        self.assertNotIn("TryDestinyHeroDiskCommanderOnMonsterPlacement", _read(ROOT / "src_custom" / "on_summon_hooks.c"))

    def test_generator_accepts_once_per_duel_on_any_entry(self):
        gen = _read(GENERATOR)
        self.assertIn('if s["once_per_duel"] is not True:', gen)
        self.assertNotIn('if s["once_per_duel"] is not True or trigger != "ACTIVATE":', gen)


class PerEntryOncePerDuelMark(unittest.TestCase):
    def test_keyed_table_in_the_ram_map(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectOncePerDuelKeys, 0x10", ram)
        self.assertIn("_kernel_malloc_ewram_array gEffectOncePerDuelMask, 0x8", ram)
        self.assertIn("_kernel_malloc_ewram gEffectOncePerDuelCount, 1", ram)
        self.assertNotIn("_kernel_malloc_ewram gEffectOncePerDuelUsed", ram)

    def test_keys_are_the_opt_entry_keys(self):
        text = _read(ONCE_C)
        self.assertIn("EffectOncePerDuel_IsUsed(u16 key, u8 fixedDuelist)", text)
        self.assertIn("EffectOncePerDuel_MarkUsed(u16 key, u8 fixedDuelist)", text)
        effect = _read(EFFECT_C)
        self.assertIn("EffectOncePerDuel_IsUsed(EffectOptKey(e), ", effect)
        self.assertIn("EffectOncePerDuel_MarkUsed(EffectOptKey(e), onceFixed);", effect)
        self.assertIn("#define EFFECT_ONCE_PER_DUEL_MAX 8", _read(ONCE_H))

    def test_backup_carries_the_keyed_table(self):
        backup = _read(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gEffectOncePerDuelKeys, AI_SIM_SIZE_ONCE_PER_DUEL_KEYS)", backup)
        self.assertIn("AiSimEffectBackupIn(b, &gEffectOncePerDuelCount, AI_SIM_SIZE_ONCE_PER_DUEL_COUNT)", backup)

    def test_exchange_still_uses_its_own_entry(self):
        rows = _rows("EXCHANGE_OF_THE_SPIRIT")
        self.assertTrue(any(r.get("once_per_duel") for r in rows))


class InstantFusionRow(unittest.TestCase):
    def test_row_shape(self):
        rows = _rows("INSTANT_FUSION")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["kind"], row["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertIs(row["opt"], True)
        self.assertEqual(row["steps"][0], {"op": "SK_REQUIRE", "lp_min": 1000, "cost": True})
        self.assertEqual(row["steps"][1], {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1000, "cost": True})
        self.assertEqual(row["steps"][2], {"op": "SK_SPECIAL_SUMMON", "from": "EXTRA_DECK", "count": 1,
                                           "filter": {"card_kind": "MONSTER", "color": "FUSION", "level_max": 5}})
        self.assertEqual(row["steps"][3], {"op": "SK_BIND", "target": "LAST_CARD", "binder": False,
                                           "rules": ["CANNOT_ATTACK"], "until": "END_OF_TURN"})
        self.assertEqual(row["steps"][4], {"op": "SK_DESTROY_AT_END_PHASE", "target": "LAST_CARD"})

    def test_legacy_stamp_and_hooks_removed(self):
        for rel in INSTANT_FUSION_LEGACY:
            self.assertFalse((ROOT / rel).exists(), rel)
        ram = _read(RAM_MAP)
        self.assertNotIn("_kernel_malloc_ewram_array gInstantFusionStampedCardIds", ram)  # the comment in the RAM map records the removal
        self.assertNotIn("gInstantFusionStampedCardIds", _read(AI_BACKUP_C))
        self.assertNotIn("DestroyInstantFusionMonstersAtEndPhase", _read(TURN_HOOKS))
        self.assertNotIn("InstantFusion_", _read(CODE_HOOKS))

    def test_bind_without_binder_is_a_turn_monster_lock(self):
        self.assertIn("#define EFFECT_BIND_NO_BINDER 0x40", _read(EFFECT_SKELETON_H))
        self.assertIn("#define EFFECT_MONSTER_LOCK_UNTIL_TURN_END 0xFE", _read(EFFECT_SKELETON_H))
        bind = _read(BIND_C)
        self.assertIn("(flags & EFFECT_BIND_UNTIL_END_OF_TURN)", bind)
        self.assertIn("slot->turnsLeft = EFFECT_MONSTER_LOCK_UNTIL_TURN_END;", bind)
        self.assertIn("gEffectMonsterLocks[slotRow][col].turnsLeft == EFFECT_MONSTER_LOCK_UNTIL_TURN_END", bind)
        ops = _read(OPS_C)
        self.assertIn("static enum DuelActionResult BindLastCardNoBinder(", ops)
        self.assertIn("snap.zone = zone;", ops)  # the LAST CARD keeps its zone for the End Phase record
        self.assertIn("EffectBind_RecordMonsterLock(zone, EffectStep_RuleMask(step), EFFECT_BIND_UNTIL_END_OF_TURN)", ops)

    def test_generator_binder_false_rules(self):
        gen = _read(GENERATOR)
        self.assertIn('"EFFECT_BIND_LAST_CARD | EFFECT_BIND_UNTIL_END_OF_TURN | EFFECT_BIND_NO_BINDER"', gen)
        self.assertIn("binder false needs an ACTIVATE SPELL without stays_on_field", gen)


class LightswornBarrierRow(unittest.TestCase):
    def test_row_shape_and_filter(self):
        rows = _rows("LIGHTSWORN_BARRIER")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["kind"], row["trigger"]), ("TRAP", "TRAP_ON_ATTACK"))
        self.assertIs(row["stays_on_field"], True)
        self.assertEqual(row["event_filter"], {"card_kind": "MONSTER", "name_contains": "Lightsworn"})
        self.assertEqual(row["steps"], [{"op": "SK_MILL", "who": "SELF", "count": 2}, {"op": "SK_NEGATE_ATTACK"}])

    def test_legacy_and_turn_start_removed(self):
        for rel in LIGHTSWORN_LEGACY:
            self.assertFalse((ROOT / rel).exists(), rel)
        self.assertNotIn("LightswornBarrier_OnAttackDeclare", _read(CODE_HOOKS))
        self.assertNotIn("LightswornBarrier_OnAttackDeclare", _read(AI_ATTACK))
        self.assertNotIn("LIGHTSWORN_BARRIER", _read(ROOT / "src_custom" / "continuous_trap_turn_start.c"))

    def test_attack_target_is_recorded_before_the_window(self):
        code = _read(CODE_HOOKS)
        self.assertIn("EffectAttackTarget_SetNone();", code)
        self.assertIn("EffectAttackTarget_SetZone(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);", code)
        ai = _read(AI_ATTACK)
        self.assertIn("EffectAttackTarget_SetZone(defender);", ai)
        # The record is set before the window in each path (the window is the TrapWindow_IsTriggered call after it).
        self.assertLess(code.index("EffectAttackTarget_SetZone(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);"),
                        code.index("TrapWindow_IsTriggered(TRAP_WINDOW_ATTACK)", code.index("EffectAttackTarget_SetZone(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);")))
        self.assertLess(ai.index("EffectAttackTarget_SetZone(defender);"), ai.index("TrapWindow_IsTriggered(TRAP_WINDOW_ATTACK)"))

    def test_guard_matches_the_target(self):
        self.assertIn("u8 EffectAttackTarget_Zone(struct DuelCard **outZone)", _read(TARGET_C))
        self.assertIn("EffectAttackTarget_Zone(&target)", _read(TRIGGERS_C))
        self.assertIn("u8 EffectCond_SkelTrapAttack(struct EffectCtx *ctx)", _read(TRIGGERS_C))
        self.assertIn("EffectCond_SkelTrapAttack(struct EffectCtx *ctx);", _read(EFFECT_SKELETON_H))
        gen = _read(GENERATOR)
        self.assertIn('"TRAP_ON_ATTACK": TriggerSpec("TRAP", None, (("ACTIVATE", "ACTIVATE"),),\n                                  "EffectCond_SkelTrapAttack", False)', gen)
        self.assertTrue(TARGET_H.exists())

    def test_registry_row_uses_the_attack_guard(self):
        registry = _read(REGISTRY_INC)
        block = registry[registry.index("    LIGHTSWORN_BARRIER,"):]
        block = block[:block.index("},")]
        self.assertIn("EffectCond_SkelTrapAttack", block)
        self.assertIn("EFFECT_FLAG_NEGATES_ATTACK", block)


class InfernoWingRows(unittest.TestCase):
    def test_piercing_and_burn_rows(self):
        rows = _rows("EVIL_HERO_INFERNO_WING")
        self.assertEqual(len(rows), 2)
        self.assertIn({"cardId": "EVIL_HERO_INFERNO_WING", "trigger": "RULE", "rules": ["PIERCING"]}, rows)
        burn = [r for r in rows if r["trigger"] == "ON_BATTLE_DESTROYS"][0]
        self.assertEqual(burn["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP",
                                          "amount": {"from": "LAST_CARD", "stat": "MAX_ATK_DEF", "sign": -1}}])

    def test_legacy_removed(self):
        for rel in INFERNO_LEGACY:
            self.assertFalse((ROOT / rel).exists(), rel)
        self.assertNotIn("ApplyEvilHeroInfernoWingBattleEffect", _read(BATTLE_HOOKS))
        self.assertNotIn("EVIL_HERO_INFERNO_WING", _read(SIMPLE_PIERCERS))
        # The Backfire card keeps its own battle burn.
        self.assertIn("ApplyEvilHeroInfernoWingBackfireBattleBurn", _read(BATTLE_HOOKS))

    def test_max_atk_def_stat(self):
        self.assertIn("#define EFFECT_LAST_MAX_ATK_DEF 0x04", _read(EFFECT_SKELETON_H))
        ops = _read(OPS_C)
        self.assertIn("if ((step->a2 & EFFECT_LAST_MAX_ATK_DEF) != 0) {", ops)
        self.assertIn("value = last->atk > last->def ? last->atk : last->def;", ops)
        self.assertIn('"MAX_ATK_DEF": "EFFECT_LAST_MAX_ATK_DEF"', _read(GENERATOR))


class LayoutsAndRecords(unittest.TestCase):
    def test_layouts_620_to_635_are_registered(self):
        table = _read(TABLE)
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 662)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)
        layouts = _read(LAYOUTS_C)
        for name in ("INF20DiskYes", "INF20DiskCtl", "INF20DiskTwiceA", "INF20DiskExYes", "INF20DiskExCtl",
                     "INF20IFYes", "INF20IFLp999", "INF20IFLp500", "INF20IFAtkCtl",
                     "INF20LbYes", "INF20LbNonLs", "INF20LbCtl",
                     "INF20WingPierceYes", "INF20WingPierceCtl", "INF20WingBurnYes", "INF20WingBurnCtl"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", layouts, name)

    def test_records_are_converted_in_batch_inf20(self):
        for card in ("DESTINY_HERO_DISK_COMMANDER", "INSTANT_FUSION", "EVIL_HERO_INFERNO_WING"):
            status = _status(card)
            self.assertEqual(status["status"], "CONVERTED", card)
            self.assertEqual(status["batch"], "INF20", card)
        lb = _status("LIGHTSWORN_BARRIER", FIVEDS_STATUS)
        self.assertEqual(lb["status"], "CONVERTED")
        self.assertEqual(lb["batch"], "INF20")

    def test_conversion_records_and_notes(self):
        conv = {c["cardId"]: c for c in json.loads(_read(GX_CONVERSIONS))["cards"]}
        for card in ("INSTANT_FUSION", "EVIL_HERO_INFERNO_WING", "LIGHTSWORN_BARRIER"):
            self.assertIn(card, conv)
            self.assertEqual(conv[card]["batch"], "INF20")
        notes = json.loads(_read(NOTES))["notes"]
        for card in ("DESTINY_HERO_DISK_COMMANDER", "INSTANT_FUSION", "LIGHTSWORN_BARRIER", "EVIL_HERO_INFERNO_WING"):
            self.assertIn(card, notes)

    def test_tally_rows_dropped(self):
        tally = _read(TALLY)
        for name in ("Destiny Hero Disk Commander", "Instant Fusion", "Evil Hero Inferno Wing"):
            self.assertNotIn(f"`{name}`", tally, name)
        self.assertIn("- `678` effects", tally)


if __name__ == "__main__":
    unittest.main()
