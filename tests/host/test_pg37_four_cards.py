"""PG37: Armed Dragon LV5, Horus the Black Flame Dragon LV4, Levia-Dragon - Daedalus and Maju Garzett.

Pins the skeleton rows, the new encodings (RULE bit 35, the atk_le_last filter key, the battle-kill while, the field-card
cost, may_be_empty, the tribute ATK sum and the picked filtered discard), the enforcement sites of CANNOT_SWITCH_CONTROL, the
removal of the four legacy files and their RAM, the approved popup text, and the emulator layouts. No counts or end
positions are pinned here.
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_H = ROOT / "include" / "effect.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
CELL_C = ROOT / "src_custom" / "effect_system" / "effect_cell_battle_kill.c"
CELL_H = ROOT / "include" / "effect_cell_battle_kill.h"
PASSIVES_C = ROOT / "src_custom" / "card_passives" / "mataza_the_zapper.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"

ARMED = "ARMED_DRAGON_LV5"
HORUS = "HORUS_THE_BLACK_FLAME_DRAGON_LV4"
LEVIA = "LEVIA_DRAGON_DAEDALUS"
MAJU = "MAJU_GARZETT"
CARDS = (ARMED, HORUS, LEVIA, MAJU)

LEGACY_FILES = (
    ROOT / "src_custom" / "activated_effects" / "armed_dragon_lv5.c",
    ROOT / "include" / "armed_dragon_lv5.h",
    ROOT / "src_custom" / "permanent_effects" / "horus_end_phase.c",
    ROOT / "include" / "horus_end_phase.h",
    ROOT / "src_custom" / "activated_effects" / "levia_dragon_daedalus.c",
    ROOT / "include" / "levia_dragon_daedalus.h",
    ROOT / "src_custom" / "permanent_effects" / "maju_garzett.c",
    ROOT / "include" / "maju_garzett.h",
)

APPROVED_POPUPS = {
    ARMED: ("You can send 1 monster from your hand to the GY, then target 1 monster your opponent controls with ATK less than or "
            "equal to the sent monster's ATK; destroy that target.",
            "During the End Phase, if this card destroyed a monster by battle this turn: You can send this card to the GY; "
            "Special Summon 1 Armed Dragon LV7 from your hand or Deck."),
    HORUS: ("Control of this face-up card cannot switch.",
            "During the End Phase, if this card destroyed a monster by battle this turn: You can send this face-up card to the "
            "Graveyard; Special Summon 1 Horus the Black Flame Dragon LV6 from your hand or Deck."),
    LEVIA: ("You can send 1 face-up Umi you control to the GY; destroy all other cards on the field.",),
    MAJU: ("The ATK of this card becomes equal to the combined original ATK of the 2 monsters you Tributed for the Tribute "
           "Summon of this card.",),
}


def _read(path):
    return path.read_text(encoding="utf-8")


def _scripts(card):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card]


class Pg37ManifestRows(unittest.TestCase):
    def test_armed_dragon_lv5_has_ignition_and_end_phase_rows(self):
        rows = _scripts(ARMED)
        self.assertEqual(sorted(r["trigger"] for r in rows), ["IGNITION", "ON_END_PHASE"])
        ign = next(r for r in rows if r["trigger"] == "IGNITION")
        ops = [s["op"] for s in ign["steps"]]
        self.assertEqual(ops, ["SK_DISCARD", "SK_DESTROY"])
        self.assertTrue(ign["steps"][0].get("pick") and ign["steps"][0]["who"] == "SELF")
        self.assertTrue(ign["steps"][1]["filter"].get("atk_le_last"))
        end = next(r for r in rows if r["trigger"] == "ON_END_PHASE")
        self.assertTrue(end.get("optional"))
        self.assertEqual(end["while"], {"self_battle_killed_this_turn": True})
        self.assertEqual([s["op"] for s in end["steps"]], ["SK_SEND_SELF_TO_GY", "SK_SPECIAL_SUMMON"])
        self.assertEqual(end["steps"][1]["filter"]["card_id"], "ARMED_DRAGON_LV7")

    def test_horus_lv4_has_the_rule_and_the_end_phase_row(self):
        rows = _scripts(HORUS)
        rule = [r for r in rows if r["trigger"] == "RULE"]
        self.assertEqual([r["rules"] for r in rule], [["CANNOT_SWITCH_CONTROL"]])
        end = next(r for r in rows if r["trigger"] == "ON_END_PHASE")
        self.assertTrue(end.get("optional"))
        self.assertEqual(end["steps"][1]["filter"]["card_id"], "HORUS_THE_BLACK_FLAME_DRAGON_LV6")

    def test_levia_is_an_ignition_with_the_field_card_cost(self):
        (row,) = _scripts(LEVIA)
        self.assertEqual(row["trigger"], "IGNITION")
        cost, destroy = row["steps"]
        self.assertEqual(cost["op"], "SK_SEND_FIELD_CARD_TO_GY")
        self.assertEqual(cost["or_field"], "UMI")
        self.assertEqual(cost["filter"]["card_id"], "UMI")
        self.assertEqual(destroy["op"], "SK_DESTROY")
        self.assertTrue(destroy.get("may_be_empty"))
        self.assertEqual(destroy["count"], "ALL")
        self.assertEqual(destroy["who"], "BOTH")
        self.assertEqual(destroy["zone"], "FIELD")

    def test_maju_is_a_tribute_summon_atk_sum(self):
        (row,) = _scripts(MAJU)
        self.assertEqual(row["trigger"], "ON_SUMMON")
        self.assertEqual(row["summon_mode"], "TRIBUTE")
        self.assertEqual(row["tributes"], 2)
        (step,) = row["steps"]
        self.assertEqual(step["op"], "SK_STAT_DELTA")
        self.assertEqual(step["set_to"], {"from": "TRIBUTED_ORIGINAL_ATK_SUM"})
        self.assertEqual((step["stat"], step["mode"], step["this_card"]), ("ATK", "LASTING", True))


class Pg37GeneratorAndEncodings(unittest.TestCase):
    def test_rule_bit_35_is_a_define_and_a_generator_name(self):
        header = _read(EFFECT_H)
        self.assertIn("#define EFFECT_RULE_CANNOT_SWITCH_CONTROL ((u64)1 << 35)", header)
        self.assertIn('"CANNOT_SWITCH_CONTROL"', _read(GENERATOR))

    def test_new_op_and_flags_are_appended_not_reordered(self):
        enum = _read(SCRIPTS_H)
        self.assertRegex(enum, r"EFFECT_SCRIPT_SK_LEVEL_DELTA_HAND_TURN,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FIELD_CARD_TO_GY,[\s\S]*?EFFECT_SCRIPT_SK_SEND_ALL_TO_GY,[\s\S]*?EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS,[\s\S]*?EFFECT_SCRIPT_SK_TIMED_WATCH,[\s\S]*?EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF,[\s\S]*?EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};")
        self.assertIn("#define EFFECT_FILTER2_ATK_LE_LAST 0x10", _read(SKELETON_H))
        self.assertIn("#define EFFECT_STEP_MAY_BE_EMPTY 0x10", _read(SKELETON_H))
        self.assertIn("#define EFFECT_STEP_OR_FIELD  0x02", _read(SKELETON_H))
        self.assertIn("#define EFFECT_STAT_DELTA_TRIBUTE_SUM    0x01", _read(SKELETON_H))

    def test_while_kind_is_appended(self):
        header = _read(EFFECT_H)
        self.assertIn("EFFECT_WHILE_BATTLE_KILLED_THIS_TURN", header)
        self.assertIn('"self_battle_killed_this_turn": "BATTLE_KILLED_THIS_TURN"', _read(GENERATOR))

    def test_generator_checks_cover_the_new_shapes(self):
        gen = _read(GENERATOR)
        for fragment in ("def check_pg37_four_cards", "PG37_REJECTS", "PG37_RENDER_SAMPLES",
                         "only an IGNITION entry", "atk_le_last is only for SK_DESTROY", "may_be_empty is for an ACTIVATE",
                         "needs stat ATK, mode LASTING, this_card true, on an ON_SUMMON entry"):
            self.assertIn(fragment, gen)


class Pg37Runtime(unittest.TestCase):
    def test_control_switch_sites_read_the_zone_rule(self):
        self.assertIn("IsZoneImmuneToControlSwitch((struct DuelCard *)zone)", _read(OPS_C))
        self.assertIn("IsZoneImmuneToControlSwitch(*zonePtr)", _read(ROOT / "src_custom" / "duel_util_hooks.c"))
        creature = _read(ROOT / "src_custom" / "spell_effects" / "creature_swap.c")
        self.assertIn("IsZoneImmuneToControlSwitch(zone)", creature)
        self.assertIn("IsZoneImmuneToControlSwitch(*zonePtr)", creature)
        passives = _read(PASSIVES_C)
        self.assertIn("Effect_ZoneHasRule(zone, EFFECT_RULE_CANNOT_SWITCH_CONTROL)", passives)
        for spell in ("change_of_heart.c", "brain_control.c"):
            text = _read(ROOT / "src_custom" / "spell_effects" / spell)
            self.assertIn("RowHasControlSwitchableMonster(gTurnZones[1])", text)

    def test_battle_kill_marks_are_set_cleared_and_read(self):
        self.assertIn("EffectCellBattleKill_Set(zone);", _read(EVENTS_C))
        self.assertIn("EffectCellBattleKill_ResetAll();", _read(EVENTS_C))
        self.assertIn("EffectCellBattleKill_Get(ownerZone)", _read(EFFECT_C))
        self.assertIn("EffectCellBattleKill_ResetAll();", _read(ROOT / "src_custom" / "code_803F02C_hooks.c"))
        self.assertIn("EffectCellBattleKill_Get", _read(CELL_H))
        self.assertIn("gEffectCellBattleKill[slot][col] = TRUE;", _read(CELL_C))

    def test_atk_le_last_and_the_pairing_gate_exist(self):
        ops = _read(OPS_C)
        self.assertIn("static u8 AtkLeLastHolds(u16 cardId, const struct EffectRunCtx *run)", ops)
        self.assertIn("static u8 AtkLeLastGateHolds(const struct EffectScriptStep *step, const struct EffectRunCtx *run)", ops)
        self.assertIn("return gCardData_NEW[cardId].atk <= run->last->atk;", ops)

    def test_send_field_card_cost_and_the_umi_revert(self):
        ops = _read(OPS_C)
        self.assertIn("static enum DuelActionResult SendFieldCardToGraveyard(", ops)
        self.assertIn("static void RevertFieldToArenaForCost(void)", ops)

    def test_tribute_sum_is_read_from_the_record(self):
        ops = _read(OPS_C)
        self.assertIn("static s32 TributeSummonOriginalAtkSum(void)", ops)
        self.assertIn("TributeSummonRecord_CardId(i)", ops)


class Pg37LegacyRemoved(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for path in LEGACY_FILES:
            self.assertFalse(path.exists(), str(path))

    def test_legacy_ram_is_out_of_the_ram_map_and_backup(self):
        ram = _read(RAM_MAP)
        for symbol in ("gArmedDragonLv5Pending", "gHorusPending", "gMajuGarzettTributeAtk", "gMajuGarzettBoardAtk",
                       "gMajuGarzettBoardActive", "gMajuGarzettPendingSummon"):
            self.assertNotIn(symbol, ram)
            self.assertNotIn(symbol, _read(AI_BACKUP_C))
        self.assertIn("_kernel_malloc_ewram_array gEffectCellBattleKill, 0xA", ram)
        self.assertIn("gEffectCellBattleKill", _read(AI_BACKUP_C))

    def test_great_maju_keeps_its_legacy_ram(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gGreatMajuGarzettBoardAtk, 0x14", ram)
        self.assertIn("_kernel_malloc_ewram gGreatMajuGarzettPendingSummon, 1", ram)

    def test_backup_size_is_the_sum_of_the_tables(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_BACKUP_H))
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5", _read(RAM_MAP))

    def test_enum_slot_is_kept_as_unused(self):
        consts = _read(ROOT / "include" / "constants" / "monster_effects.h")
        self.assertIn("MONSTER_EFFECT_UNUSED_LEVIA_DRAGON_DAEDALUS", consts)
        self.assertNotIn("\n  MONSTER_EFFECT_LEVIA_DRAGON_DAEDALUS,", consts)

    def test_card_data_monster_effect_is_cleared_for_levia(self):
        manifest = json.loads(_read(CARD_MANIFEST))
        cards = manifest["cards"] if isinstance(manifest, dict) and "cards" in manifest else manifest
        levia = next(c for c in cards if c.get("card_const") == LEVIA)
        self.assertEqual(levia["monsterEffect"], 0)


class Pg37Texts(unittest.TestCase):
    def test_popups_are_the_approved_text(self):
        manifest = json.loads(_read(CARD_MANIFEST))
        cards = manifest["cards"] if isinstance(manifest, dict) and "cards" in manifest else manifest
        for card, popups in APPROVED_POPUPS.items():
            entry = next(c for c in cards if c.get("card_const") == card)
            texts = entry["effect_texts"]
            shown = [texts[k] for k in sorted(texts) if k.startswith("popup_")]
            flat = []
            for t in shown:
                flat.extend(t if isinstance(t, list) else [t])
            for want in popups:
                self.assertIn(want, flat, card)

    def test_triage_and_tally_record_the_conversion(self):
        triage = {r["const"]: r for r in json.loads(_read(TRIAGE))}
        for card in CARDS:
            self.assertEqual(triage[card]["status"], "CONVERTED", card)
            self.assertEqual(triage[card]["batch"], "PG37", card)
        tally = _read(TALLY)
        for name in ("Levia Dragon Daedalus", "Maju Garzett", "Armed Dragon Lv5", "Horus The Black Flame Dragon Lv4"):
            self.assertNotRegex(tally, rf"\| `\w+` \| `{re.escape(name)}` \|", name)


class Pg37Layouts(unittest.TestCase):
    NAMES = ("PG37ArmedIgnitionYes", "PG37ArmedIgnitionRefused", "PG37ArmedEndPhaseYes", "PG37ArmedEndPhaseControl",
             "PG37HorusEndPhaseYes", "PG37HorusEndPhaseControl", "PG37HorusChangeOfHeartRefused",
             "PG37HorusChangeOfHeartControl", "PG37LeviaUmiYes", "PG37LeviaNoUmiRefused", "PG37MajuTribute",
             "PG37MajuNoTributeControl")

    def test_each_proof_layout_is_defined_and_in_the_table(self):
        c = _read(LAYOUTS_C)
        table = _read(LAYOUTS_TABLE)
        for name in self.NAMES:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", c, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", table, name)


if __name__ == "__main__":
    unittest.main()
