"""B2: Aromage Cananga and Aromage Bergamot on the skeleton (LP while, ON_LP_GAIN, grant while, UNTIL_OPP_TURN_END).

Aromage Jasmine stays on its legacy hook (DEFERRED: SK_EXTRA_NORMAL_SUMMON unlocks the whole hand and has no filter).
These checks read the source and the generated tables; the behaviour is proven in the emulator (layouts 399-410).
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
SCRIPTS_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
GRANT_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
STAT_DELTA_C = ROOT / "src_custom" / "effect_system" / "effect_stat_delta.c"
STAT_DELTA_H = ROOT / "include" / "effect_stat_delta.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKILL_H = ROOT / "include" / "effect_skeleton.h"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AROMA_LP_GAIN_C = ROOT / "src_custom" / "activated_effects" / "aroma_lp_gain.c"
SIMPLE_PIERCERS_C = ROOT / "src_custom" / "battle_effects" / "simple_piercers.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_rows(card: str) -> list:
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s.get("cardId") == card]


class CananRowTests(unittest.TestCase):
    def test_cananga_permanent_scan_is_lp_higher_and_minus_500_on_opp_monsters(self):
        rows = [r for r in _manifest_rows("AROMAGE_CANANGA") if r["trigger"] == "PERMANENT"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["while"], {"lp_higher": True})
        step = rows[0]["steps"][0]
        self.assertEqual(step["op"], "SK_STAT_DELTA")
        self.assertEqual((step["stat"], step["amount"], step["mode"], step["who"]), ("BOTH", -500, "SCAN", "OPP"))
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "face_up_only": True})

    def test_cananga_lp_gain_bounces_an_opp_spell_trap_once_per_turn(self):
        rows = [r for r in _manifest_rows("AROMAGE_CANANGA") if r["trigger"] == "ON_LP_GAIN"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["who"], "SELF")
        self.assertTrue(rows[0]["opt"])
        self.assertNotIn("optional", rows[0])  # "if you gain LP": mandatory
        self.assertEqual(rows[0]["steps"], [{"op": "SK_RETURN_TO_HAND", "who": "OPP", "zone": "SPELL_TRAP",
                                             "count": 1, "pick": True}])

    def test_cananga_generated_rows_use_the_lp_higher_while(self):
        text = _read(SCRIPTS_INC)
        self.assertIn("EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_OPP, EFFECT_STAT_DELTA_BOTH, 0, -500, 25", text)  # INF11: step-array offset moved 23 -> 25 (Backfire and Snake Whistle rows added before it)
        scripts = _read(REGISTRY_INC)
        lp_higher = re.search(r"\{ EFFECT_WHILE_LP_HIGHER, 0, 0 \}", scripts)
        self.assertIsNotNone(lp_higher)
        self.assertRegex(text, r"sAROMAGE_CANANGASteps,\s*\{ EFFECT_META_NONE, 0, 0 \},\s*NULL,\s*NULL,\s*0,\s*18,")


class BergamotRowTests(unittest.TestCase):
    def test_bergamot_piercing_grant_is_plant_monsters_while_lp_higher(self):
        rows = [r for r in _manifest_rows("AROMAGE_BERGAMOT") if r["trigger"] == "RULE"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["rules"], ["PIERCING"])
        self.assertEqual(rows[0]["while"], {"lp_higher": True})
        self.assertEqual(rows[0]["grant"], {"who": "SELF", "filter": {"card_kind": "MONSTER", "type": "PLANT"}})

    def test_bergamot_lp_gain_is_once_per_turn_and_lasts_to_the_opponent_turn_end(self):
        rows = [r for r in _manifest_rows("AROMAGE_BERGAMOT") if r["trigger"] == "ON_LP_GAIN"]
        self.assertEqual(len(rows), 1)
        self.assertTrue(rows[0]["opt"])
        self.assertEqual(rows[0]["steps"], [{"op": "SK_STAT_DELTA", "this_card": True, "stat": "BOTH", "amount": 1000,
                                             "mode": "UNTIL_OPP_TURN_END"}])

    def test_bergamot_grant_row_carries_the_lp_higher_while(self):
        text = _read(SCRIPTS_INC)
        self.assertRegex(text, r"\{ AROMAGE_BERGAMOT, EFFECT_WHO_SELF, \d+, EFFECT_RULE_PIERCING, 18 \}")

    def test_until_opp_turn_end_encoding_is_the_a2_bit(self):
        text = _read(SCRIPTS_INC)
        self.assertIn("EFFECT_STAT_DELTA_BOTH | EFFECT_STAT_DELTA_THIS_CARD, EFFECT_STAT_DELTA_UNTIL_OPP_END, 1000, 0 }", text)
        self.assertIn("#define EFFECT_STAT_DELTA_UNTIL_OPP_END 0x08", _read(SKILL_H))


class RuntimeTests(unittest.TestCase):
    def test_lp_while_kinds_are_declared_and_evaluated(self):
        effect_h = _read(EFFECT_H)
        self.assertIn("EFFECT_WHILE_LP_HIGHER", effect_h)
        self.assertIn("EFFECT_WHILE_LP_LOWER", effect_h)
        text = _read(EFFECT_C)
        self.assertIn("static u8 WhileLpCompare(u8 ownFixed, u8 higher)", text)
        self.assertIn("gDuelLifePoints[ownFixed] > gDuelLifePoints[opp]", text)
        self.assertIn("case EFFECT_WHILE_LP_HIGHER:", text)

    def test_grant_row_has_a_while_column_and_the_reader_checks_it(self):
        self.assertIn("u8 whileCond;", _read(EFFECT_H))
        text = _read(GRANT_C)
        self.assertIn("static u8 GrantWhileHolds(", text)
        self.assertIn("Effect_WhileHolds(grant->whileCond, source, sourceDuelist)", text)
        self.assertIn("if (!GrantWhileHolds(grant, sourceRow, sourceDuelist))", text)

    def test_until_opp_turn_end_store_expiry_and_stat_pipeline(self):
        stat = _read(STAT_DELTA_C)
        self.assertIn("void EffectStatDelta_OnEndPhase(u8 endedFixed)", stat)
        self.assertIn("if (slot == endedFixed)", stat)
        self.assertIn("+ (s32)gEffectOppEndAtkDelta[slot][col]);", stat)
        self.assertIn("extern s16 gEffectOppEndAtkDelta[2][MAX_ZONES_IN_ROW];", _read(STAT_DELTA_H))
        self.assertIn("EffectStatDelta_OnEndPhase(endedFixedDuelist);", _read(TURN_HOOKS_C))

    def test_until_opp_turn_end_op_branch(self):
        ops = _read(OPS_C)
        self.assertIn("static u8 StatDeltaUntilOppEnd(const struct EffectScriptStep *step)", ops)
        self.assertIn("EffectStatDelta_AddOppEnd(zone, atk, def);", ops)
        self.assertIn("if (StatDeltaUntilOppEnd(step)) {", ops)

    def test_ram_map_and_ai_backup_carry_the_two_stores(self):
        ram = _read(RAM_EWRAM)
        self.assertIn("_kernel_malloc_ewram_array gEffectOppEndAtkDelta, 0x14", ram)
        self.assertIn("_kernel_malloc_ewram_array gEffectOppEndDefDelta, 0x14", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6BF", ram)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6BF", _read(AI_BACKUP_H))
        backup = _read(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gEffectOppEndAtkDelta, AI_SIM_SIZE_EFFECT_OPP_END_ATK_DELTA)", backup)
        self.assertIn("AiSimEffectBackupIn(b, gEffectOppEndDefDelta, AI_SIM_SIZE_EFFECT_OPP_END_DEF_DELTA)", backup)


class LegacyRemovedTests(unittest.TestCase):
    def test_cananga_and_bergamot_legacy_files_are_gone(self):
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "aromage_cananga.c").exists())
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "aromage_bergamot.c").exists())
        self.assertFalse((ROOT / "include" / "aromage_cananga.h").exists())

    def test_no_legacy_hooks_or_lp_branches_remain(self):
        card_hooks = _read(CARD_HOOKS_C)
        self.assertNotIn("ApplyAromageCanangaStatPenaltyToCardInfo", card_hooks)
        monster = _read(MONSTER_HOOKS_C)
        self.assertNotIn("AROMAGE_BERGAMOT", monster)
        self.assertNotIn("AROMAGE_CANANGA", monster)
        piercers = _read(SIMPLE_PIERCERS_C)
        self.assertNotIn("ControllerHasBergamotLpHigher", piercers)
        self.assertNotIn("AROMAGE_BERGAMOT", piercers)
        lp = _read(AROMA_LP_GAIN_C)
        self.assertNotIn("TryBergamotOnLpGain", lp)
        self.assertNotIn("TryCanangaOnLpGain", lp)
        self.assertNotIn("BounceFirstOppSpellTrapToHand", lp)

    def test_shared_aroma_lp_gain_still_runs_jasmine_and_the_other_aromas(self):
        lp = _read(AROMA_LP_GAIN_C)
        self.assertIn("TryJasmineOnLpGain(ev->controller);", lp)
        self.assertIn("TryMarjoramOnLpGain(ev->controller);", lp)
        self.assertIn("TryLaurelTunerOnLpGain(ev->controller);", lp)

    def test_tally_total_drops_by_two(self):
        text = _read(TALLY_MD)
        self.assertIn("- `666` effects", text)  # INF16: Power Filter, Amazoness Shamanism and Evil HERO Infernal Sniper rows dropped (700 -> 697)  # INF14: Destiny Draw, Dunker, Stele and Oil rows dropped (704 -> 700)  # INF12: Poison of the Old Man row dropped (707 -> 706)  # INF6 (Golden, Helios and Heat rows dropped, 724 -> 721). INF5 (Pot of Avarice row dropped, 725 -> 724). INF4 (five rows dropped, 730 -> 725)  # INF13: Overflowing Treasure and Gravekeepers Nobleman rows dropped (706 -> 704)
        self.assertNotIn("aromage_bergamot.c", text)
        self.assertNotIn("aromage_cananga.c", text)


class CardTextTests(unittest.TestCase):
    def _card(self, const):
        data = json.loads(_read(CARD_MANIFEST))
        return next(c for c in data["cards"] if c["card_const"] == const)

    def test_cananga_and_bergamot_popup_is_the_approved_text(self):
        for const in ("AROMAGE_CANANGA", "AROMAGE_BERGAMOT"):
            with self.subTest(card=const):
                card = self._card(const)
                self.assertEqual(card["effect_texts"]["popup_1"], card["description"]["pages"])
                self.assertNotIn("popup_2", card["effect_texts"])

    def test_retired_popup_slots_stay_as_unused_enum_entries(self):
        enum = _read(ROOT / "include" / "constants" / "card_effect_texts.h")
        self.assertIn("CARD_EFFECT_TEXT_AROMAGE_BERGAMOT_POPUP_2_UNUSED,", enum)
        self.assertIn("CARD_EFFECT_TEXT_AROMAGE_CANANGA_POPUP_2_UNUSED,", enum)

    def test_jasmine_is_untouched_and_still_legacy(self):
        card = self._card("AROMAGE_JASMINE")
        self.assertIn("popup_1", card["effect_texts"])
        self.assertTrue((ROOT / "src_custom" / "activated_effects" / "aromage_jasmine.c").exists())
        self.assertEqual(_manifest_rows("AROMAGE_JASMINE"), [])


if __name__ == "__main__":
    unittest.main()
