"""DT9 (the designer decision "make the cards match their text"): Cyber Kirin is converted.

IGNITION: SK_TRIBUTE this_card (the card is the cost), then SK_NO_EFFECT_DAMAGE_THIS_TURN (who SELF): the controller's
gNoEffectDamageThisTurn turn-serial flags (asm/ram_map_ewram.s, u16[2] + gEffectTurnSerial, AI-backed: AI_SIM_EFFECT_BACKUP_BYTES 0x6C5). Duel_ChangeLp takes an
effect damage of a flagged duelist as 0. LP costs are marked (gLpCostDepth, transient, Duel_PayLpCost / the skeleton cost steps),
and battle damage does not go through Duel_ChangeLp. The legacy stub src_custom/permanent_effects/cyber_kirin.c is deleted.
Proofs: layouts 734 to 741 (the DT9 block), with fixed-view peeks in documentation/effect-data-system.md (DT9 section)."""

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
SKELETON_OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
NO_DAMAGE_C = ROOT / "src_custom" / "effect_system" / "effect_no_effect_damage.c"
NO_DAMAGE_H = ROOT / "include" / "effect_no_effect_damage.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
TURN_HOOKS = ROOT / "src_custom" / "turn_effect_hooks.c"
INIT_HOOKS = ROOT / "src_custom" / "code_803F02C_hooks.c"
BATTLE_HOOKS = ROOT / "src_custom" / "battle_damage_hooks.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
RAM_DOC = ROOT / "documentation" / "ram-map.md"
DOC = ROOT / "documentation" / "effect-data-system.md"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"

DT9_LAYOUTS = ("DT9KirinLamia", "DT9LamiaCtl", "DT9KirinPb", "DT9PbCtl", "DT9KirinBattle", "DT9BattleCtl",
               "DT9KirinDss", "DT9DssCtl", "DT9PwKirin", "DT9PwCtl")

# The LP payments that are costs (marked with Duel_PayLpCost): file -> the number of marked call sites.
COST_SITES = {
    "trap_effects/ultimate_offering.c": 1,
    "trap_effects/skill_drain.c": 1,
    "trap_effects/wall_of_revealing_light.c": 1,
    "trap_effects/dried_winds.c": 1,
    "spell_effects/instant_contact.c": 1,
    "spell_effects/chicken_game.c": 1,
    "spell_effects/mausoleum_of_the_emperor.c": 1,
    "spell_effects/cybernetic_fusion_support.c": 1,
    "spell_effects/ultra_polymerization.c": 2,
    "spell_effects/diffusion_wave_motion.c": 1,
    "activated_effects/green_baboon_defender_of_the_forest.c": 2,
    "activated_effects/aromalilith_magnolia.c": 1,
    "activated_effects/el_shaddoll_meshahrail.c": 1,
    "activated_effects/judgment_the_dragon_of_heaven.c": 1,
    "activated_effects/predaplant_verte_anaconda.c": 1,
    "activated_effects/andro_sphinx.c": 1,
    "activated_effects/gandora_g_the_dragon_of_destruction.c": 1,
    "activated_effects/divine_serpent_geh.c": 1,
    "activated_effects/injection_fairy_lily.c": 1,
    "activated_effects/punishment_dragon.c": 1,
    "effect_system/effect_cost_rules.c": 2,
    "effect_system/effect_skeleton_ops.c": 1,
}


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


class KirinRow(unittest.TestCase):
    def test_enum_op_is_appended_last(self):
        header = _read(SCRIPTS_H)
        self.assertIn("  EFFECT_SCRIPT_SK_SELECT,", header)
        self.assertRegex(header, r"EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};")

    def test_generator_names_the_op_and_gates_it(self):
        gen = _read(GENERATOR)
        self.assertIn('"SK_NO_EFFECT_DAMAGE_THIS_TURN": "EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN"', gen)
        self.assertIn('"SK_NO_EFFECT_DAMAGE_THIS_TURN": {"keys": {"who"}', gen)
        self.assertIn("def _no_effect_damage_args(", gen)
        self.assertIn('only for an IGNITION entry', gen)

    def test_kirin_steps_are_rendered(self):
        table = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sCYBER_KIRINSteps[]", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_STEP_THIS_CARD, 0, 1, 0, 0 },", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN, EFFECT_WHO_SELF, 0, 0, 0, 0 },", table)

    def test_manifest_and_notes_rows(self):
        manifest = _read(MANIFEST)
        self.assertIn('{"cardId": "CYBER_KIRIN", "trigger": "IGNITION", "opt": false, "steps": [{"op": "SK_TRIBUTE", "this_card": true}, '
                      '{"op": "SK_NO_EFFECT_DAMAGE_THIS_TURN", "who": "SELF"}]}', manifest)
        self.assertIn('"CYBER_KIRIN"', _read(NOTES))

    def test_skeleton_dispatch_and_op(self):
        ops = _read(SKELETON_OPS)
        self.assertIn("case EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN:\n    return NoEffectDamageThisTurnOp(step, run);", ops)
        self.assertIn("EffectNoEffectDamage_Set(FixedOf(duelist));", ops)

    def test_legacy_stub_is_removed(self):
        self.assertFalse((ROOT / "src_custom" / "permanent_effects" / "cyber_kirin.c").exists())

    def test_tally_and_research_record(self):
        self.assertNotIn("`Cyber Kirin` | `src_custom/permanent_effects/cyber_kirin.c`", _read(TALLY))
        self.assertIn('"status": "CONVERTED"', _read(GX).split('"cardId": "CYBER_KIRIN"', 1)[1][:400])
        self.assertIn('"batch": "DT9"', _read(GX).split('"cardId": "CYBER_KIRIN"', 1)[1][:600])


class EngineGate(unittest.TestCase):
    def test_flag_module(self):
        c = _read(NO_DAMAGE_C)
        self.assertIn("gNoEffectDamageThisTurn[fixedDuelist] = gEffectTurnSerial", c)
        self.assertIn("gNoEffectDamageThisTurn[DUEL_PLAYER] = 0;", c)
        self.assertIn("gNoEffectDamageThisTurn[DUEL_OPPONENT] = 0;", c)
        self.assertIn("extern u16 gNoEffectDamageThisTurn[2];", _read(NO_DAMAGE_H))

    def test_change_lp_gate(self):
        s = _read(DUEL_HELPERS_C)
        body = s[s.index("enum DuelActionResult Duel_ChangeLp(u8 targetDuelist"):]
        body = body[:body.index("\n}\n")]
        self.assertIn("u8 costMarked = gLpCostDepth;", body)
        self.assertIn("if (delta < 0 && !costMarked", body)
        self.assertIn("EffectNoEffectDamage_Blocks(Duel_FixedDuelistForTurnDuelist(targetDuelist))", body)
        self.assertIn("return DUEL_ACTION_OK;", body)  # a zeroed change emits nothing (as a zero change does)
        self.assertIn("gLpCostDepth = 0;", body)  # nested LP triggers are not costs
        self.assertIn("gLpCostDepth = costMarked;", body)

    def test_cost_helpers_and_declarations(self):
        s = _read(DUEL_HELPERS_C)
        self.assertIn("enum DuelActionResult Duel_PayLpCost(u8 targetDuelist, s32 delta, u8 updateGfx)", s)
        self.assertIn("void Duel_BeginLpCost(void)", s)
        self.assertIn("void Duel_EndLpCost(void)", s)
        h = _read(DUEL_HELPERS_H)
        self.assertIn("extern u8 gLpCostDepth;", h)
        self.assertIn("enum DuelActionResult Duel_PayLpCost(u8 targetDuelist, s32 delta, u8 updateGfx);", h)

    def test_cost_sites_are_marked(self):
        for rel, count in COST_SITES.items():
            text = _read(ROOT / "src_custom" / rel)
            self.assertEqual(text.count("Duel_PayLpCost("), count, rel)

    def test_skeleton_cost_steps_are_marked(self):
        ops = _read(SKELETON_OPS)
        self.assertIn("if (!(step->a2 & EFFECT_LP_COST_FLAG))", ops)
        self.assertIn("Duel_BeginLpCost();", ops)
        self.assertIn("static enum DuelActionResult ChangeLpForBody(", ops)

    def test_destiny_hero_dogma_is_effect_damage(self):
        # Destiny HERO - Dogma halves the OPPONENT's LP ("Halve your opponent's LP"): effect damage, not a cost.
        text = _read(ROOT / "src_custom" / "permanent_effects" / "destiny_hero_dogma_standby.c")
        self.assertIn("if (Duel_ChangeLp(standbyFixed, -pay, TRUE) == DUEL_ACTION_DUEL_OVER)", text)

    def test_battle_damage_does_not_use_change_lp(self):
        self.assertNotIn("Duel_ChangeLp(", _read(BATTLE_HOOKS))  # a comment mention is fine

    def test_turn_serial_advances_and_end_phase_group_is_marked(self):
        turn = _read(TURN_HOOKS)
        start = turn.index("void TryActivatingTurnEffects__Replacement(void) {")
        advance = turn.index("EffectNoEffectDamage_AdvanceTurn();", start)
        standby = turn.index("TryApplyDarkSnakeSyndromeStandbyDamage();", start)
        self.assertLess(advance, standby)
        self.assertIn("gLpEndPhaseMarker = TRUE;\n  RunTurnStartEndPhaseGroup();\n  gLpEndPhaseMarker = FALSE;", turn)
        self.assertIn("static void RunTurnStartEndPhaseGroup(void)", turn)
        self.assertIn("EffectNoEffectDamage_ResetAll(); /* DT9: duel start", _read(INIT_HOOKS))

    def test_vanilla_setters_are_replaced_and_gated(self):
        hooks = _read(INIT_HOOKS)
        self.assertIn("void SetPlayerLifePointsToSubtract__Replacement(unsigned lifePoints) {", hooks)
        self.assertIn("void SetOpponentLifePointsToSubtract__Replacement(unsigned lifePoints) {", hooks)
        self.assertIn("EffectNoEffectDamage_Blocks(DUEL_PLAYER)", hooks)
        self.assertIn("if (!gLpApplyingDelta && EffectNoEffectDamage_Blocks(DUEL_PLAYER))", hooks)
        self.assertIn("gLpApplyingDelta = TRUE;", _read(DUEL_HELPERS_C))
        self.assertIn("EffectNoEffectDamage_Blocks(DUEL_OPPONENT)", hooks)
        event = _read(ROOT / "src_custom" / "LynJump.event")
        self.assertIn("POIN SetPlayerLifePointsToSubtract__Replacement", event)
        self.assertIn("POIN SetOpponentLifePointsToSubtract__Replacement", event)


class RamAndBackup(unittest.TestCase):
    def test_ram_map_entries(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gNoEffectDamageThisTurn, 0x4", ram)
        self.assertIn("_kernel_malloc_ewram_array gEffectTurnSerial, 0x2", ram)
        self.assertIn("_kernel_malloc_ewram gLpEndPhaseMarker, 1", ram)
        self.assertIn("_kernel_malloc_ewram gLpCostDepth, 1", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5", ram)
        self.assertIn("Total 0x6C5 = 1733 bytes", ram)
        # gLpCostDepth is transient: it is declared near the other transient depths, not in the backup.
        self.assertIn("gTrapEffectResolveDepth, 1\n", ram)

    def test_backup_header_and_order(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_BACKUP_H))
        backup = _read(AI_BACKUP_C)
        self.assertIn("#define AI_SIM_SIZE_NO_EFFECT_DAMAGE_THIS_TURN 0x4", backup)
        out = re.findall(r"AiSimEffectBackupOut\(b, &?(\w+)", backup)
        self.assertEqual(out[-2], "gNoEffectDamageThisTurn")
        self.assertEqual(out[-1], "gEffectTurnSerial")
        self.assertNotIn("gLpCostDepth", backup)
        self.assertNotIn("gLpEndPhaseMarker", backup)
        back = re.findall(r"AiSimEffectBackupIn\(b, &?(\w+)", backup)
        self.assertEqual(back[-1], "gEffectTurnSerial")

    def test_ram_doc_rows(self):
        doc = _read(RAM_DOC)
        self.assertIn("`gNoEffectDamageThisTurn`", doc)
        self.assertIn("`gLpCostDepth`", doc)
        self.assertIn("1733 = 0x6C5 bytes after DT9", doc)


class Layouts(unittest.TestCase):
    def test_layouts_in_header_and_table(self):
        header = _read(LAYOUTS_H)
        table = _read(MECH_TABLE)
        for name in DT9_LAYOUTS:
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", table, name)
        self.assertIn("/* DT9 BEGIN (layouts 734-741) */", _read(LAYOUTS_C))

    def test_layouts_follow_the_last_dt8b_entry(self):
        table = _read(MECH_TABLE)
        self.assertLess(table.index("sScreenshotLayout_DT8bBanish,"), table.index("sScreenshotLayout_DT9KirinLamia,"))


class Documentation(unittest.TestCase):
    def test_dt9_section(self):
        doc = _read(DOC)
        self.assertIn("## DT9 (the designer decision", doc)
        section = doc.split("## DT9 (the designer decision", 1)[1]
        self.assertIn("CYBER_KIRIN", section)
        self.assertIn("gLpCostDepth", section)
        self.assertIn("Duel_PayLpCost", section)


if __name__ == "__main__":
    unittest.main()
