"""B1: the shared LP-from-a-formula building block. SK_CHANGE_LP_PER_COUNT (LP per counted card), the LAST_CARD amount with any
mul 1..1000 (no EFFECT_LAST_MUL_100 in new output), and the ATTACKER amount of SK_CHANGE_LP (TRAP_ON_ATTACK only). Three pilots:
Des Koala (ON_FLIP), Needle Burrower (ON_BATTLE_DESTROYS) and Magic Cylinder (TRAP_ON_ATTACK).

The C runtime is not run on the host. These tests check the generator output and its rejections, the generated table, the
C sources and headers (the op, the amount constants, the target gate), the removed legacy files and names, the card text and
the tally, and the documentation.
"""

from __future__ import annotations

import importlib.util
import json
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
MONSTER_EFFECTS_H = ROOT / "include" / "constants" / "monster_effects.h"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
TRAP_HOOKS_C_TWO = ROOT / "src_custom" / "trap_effects_hooks.c"
NEEDLE_C = ROOT / "src_custom" / "battle_effects" / "needle_burrower.c"
DES_KOALA_C = ROOT / "src_custom" / "activated_effects" / "des_koala.c"
MAGIC_CYLINDER_C = ROOT / "src_custom" / "trap_effects" / "magic_cylinder.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"
SKILL_MD = ROOT / ".agents" / "skills" / "add-card-effect-skeleton" / "SKILL.md"


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _pilot_entries() -> dict:
    scripts = json.loads(_read(MANIFEST))["scripts"]
    return {s["cardId"]: s for s in scripts if s["cardId"] in ("DES_KOALA", "NEEDLE_BURROWER", "MAGIC_CYLINDER")}


class TestPilotManifest(unittest.TestCase):
    def test_three_pilot_entries_have_the_approved_shape(self):
        pilots = _pilot_entries()
        self.assertEqual(sorted(pilots), ["DES_KOALA", "MAGIC_CYLINDER", "NEEDLE_BURROWER"])
        self.assertEqual(pilots["DES_KOALA"]["trigger"], "ON_FLIP")
        self.assertEqual(pilots["DES_KOALA"]["steps"], [{"op": "SK_CHANGE_LP_PER_COUNT", "who": "OPP", "count_who": "OPP",
                                                         "zone": "HAND", "each": -500}])
        self.assertEqual(pilots["NEEDLE_BURROWER"]["trigger"], "ON_BATTLE_DESTROYS")
        self.assertEqual(pilots["NEEDLE_BURROWER"]["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP",
                                                               "amount": {"from": "LAST_CARD", "stat": "LEVEL", "sign": -1,
                                                                          "mul": 500}}])
        self.assertEqual(pilots["MAGIC_CYLINDER"]["trigger"], "TRAP_ON_ATTACK")
        self.assertEqual(pilots["MAGIC_CYLINDER"]["kind"], "TRAP")
        self.assertNotIn("stays_on_field", pilots["MAGIC_CYLINDER"])  # a Normal Trap
        self.assertEqual(pilots["MAGIC_CYLINDER"]["steps"], [
            {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "ATTACKER", "stat": "ATK", "sign": -1}},
            {"op": "SK_NEGATE_ATTACK"}])

    def test_card_texts_and_monster_effect_are_set(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        want = {
            "DES_KOALA": "FLIP: Inflict 500 damage to your opponent for each card in their hand.",
            "NEEDLE_BURROWER": "When this card destroys a monster by battle: Inflict 500 damage to your opponent for each "
                               "Level of that monster.",
            "MAGIC_CYLINDER": "When an opponent's monster declares an attack: Negate the attack; inflict damage to your "
                              "opponent equal to its ATK.",
        }
        for const, text in want.items():
            self.assertEqual(cards[const]["description"]["pages"], text)
            self.assertEqual(cards[const]["effect_texts"]["popup_1"], text)
        self.assertEqual(cards["DES_KOALA"]["monsterEffect"], 0)
        self.assertEqual(cards["NEEDLE_BURROWER"]["monsterEffect"], 0)
        self.assertEqual(cards["MAGIC_CYLINDER"]["trapEffect"], 0)  # the registry window (TRAP_NONE) opens the trap
        self.assertNotIn("effect_usage", cards["DES_KOALA"])


class TestGeneratorOutput(unittest.TestCase):
    def setUp(self):
        self.scripts = list(_pilot_entries().values())
        self.scripts.sort(key=lambda s: ["DES_KOALA", "NEEDLE_BURROWER", "MAGIC_CYLINDER"].index(s["cardId"]))
        self.text = GEN.render_scripts_table(self.scripts, "pilot LP formula")

    def test_pilot_step_lines_have_the_expected_arguments(self):
        # a0 = who, a1 = zone / EFFECT_LP_*, a2 = count_who / stat, s0 = each / sign * mul / sign, filter.
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT, EFFECT_WHO_OPP, EFFECT_ZONE_HAND, EFFECT_WHO_OPP, -500, 0 },",
                      self.text)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_LAST_CARD, EFFECT_LAST_LEVEL, -500, 0 },",
                      self.text)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_ATTACKER, 0, -1, 0 },", self.text)
        self.assertIn("{ EFFECT_SCRIPT_SK_NEGATE_ATTACK, 0, 0, 0, 0, 0 },", self.text)

    def test_pilot_steps_are_rendered_in_order_per_card(self):
        self.assertIn("static const struct EffectScriptStep sDES_KOALASteps", self.text)
        self.assertIn("static const struct EffectScriptStep sMAGIC_CYLINDERSteps", self.text)
        cylinder = self.text.split("sMAGIC_CYLINDERSteps[]", 1)[1]
        self.assertLess(cylinder.index("EFFECT_LP_ATTACKER"), cylinder.index("EFFECT_SCRIPT_SK_NEGATE_ATTACK"))

    def test_generated_table_has_the_pilot_rows(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT, EFFECT_WHO_OPP, EFFECT_ZONE_HAND, EFFECT_WHO_OPP, -500, 0 },", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_ATTACKER, 0, -1, 0 },", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_LAST_CARD, EFFECT_LAST_LEVEL, -500, 0 },", table)

    def test_no_new_output_sets_the_mul_100_flag(self):
        self.assertNotIn("EFFECT_LAST_MUL_100", _read(TABLE_INC))
        self.assertNotIn("EFFECT_LAST_MUL_100", self.text)

    def test_absorbing_kid_still_compiles_with_the_new_mul_encoding(self):
        table = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sABSORBING_KID_FROM_THE_SKYSteps[]", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_SELF, EFFECT_LP_LAST_CARD, EFFECT_LAST_LEVEL, 100, 0 },", table)

    def test_mul_1000_fits_s16_in_both_signs(self):
        for sign in (-1, 1):
            entry = {"cardId": "DES_KOALA", "trigger": "ON_FLIP",
                     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                                "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": sign, "mul": 1000}}]}
            text = GEN.render_scripts_table([entry], "mul 1000")
            self.assertIn(f"EFFECT_LAST_ATK, {sign * 1000}, 0 }},", text)


class TestGeneratorRejections(unittest.TestCase):
    FLIP = {"cardId": "DES_KOALA", "trigger": "ON_FLIP"}
    ATTACK = {"cardId": "MAGIC_CYLINDER", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK"}
    PER_COUNT = {"op": "SK_CHANGE_LP_PER_COUNT", "who": "OPP", "count_who": "OPP", "zone": "HAND", "each": -500}

    def _rejects(self, entry: dict, fragment: str):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([entry], "rejection")
        self.assertIn(fragment, str(ctx.exception))

    def test_bad_count_who(self):
        self._rejects({**self.FLIP, "steps": [{**self.PER_COUNT, "count_who": "EVENT_OWNER"}]},
                      "count_who must be SELF, OPP or BOTH")

    def test_bad_zone(self):
        self._rejects({**self.FLIP, "steps": [{**self.PER_COUNT, "zone": "DECK"}]}, "zone 'DECK' not allowed")

    def test_who_must_be_one_duelist(self):
        self._rejects({**self.FLIP, "steps": [{**self.PER_COUNT, "who": "BOTH"}]}, "who must be SELF or OPP")

    def test_mul_0_and_mul_1001_are_refused(self):
        for mul, text in ((0, "got 0"), (1001, "got 1001")):
            entry = {"cardId": "NEEDLE_BURROWER", "trigger": "ON_BATTLE_DESTROYS",
                     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                                "amount": {"from": "LAST_CARD", "stat": "LEVEL", "sign": -1, "mul": mul}}]}
            self._rejects(entry, f"amount mul must be an integer in 1..1000, {text}")

    def test_attacker_amount_only_in_trap_on_attack(self):
        for entry in (
            {"cardId": "DES_KOALA", "trigger": "ON_FLIP",
             "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "ATTACKER", "stat": "ATK", "sign": -1}}]},
            {"cardId": "MAGIC_CYLINDER", "kind": "TRAP", "trigger": "TRAP_ON_DIRECT_DAMAGE_TAKEN",
             "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "ATTACKER", "stat": "ATK", "sign": -1}}]},
        ):
            self._rejects(entry, "an ATTACKER amount is only valid in a TRAP_ON_ATTACK entry")

    def test_attacker_amount_stat_and_sign(self):
        self._rejects({**self.ATTACK, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                                                 "amount": {"from": "ATTACKER", "stat": "DEF", "sign": -1}}]},
                      "an ATTACKER amount stat must be ATK")
        self._rejects({**self.ATTACK, "steps": [{"op": "SK_CHANGE_LP", "who": "OPP",
                                                 "amount": {"from": "ATTACKER", "stat": "ATK", "sign": 2}}]},
                      "amount sign must be -1 or 1")


class TestSelfCheck(unittest.TestCase):
    def test_check_skeleton_sample_passes_and_prints_the_lp_formula_line(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stderr)
        self.assertIn("LP formula ok (3 samples, 16 rejections)", result.stdout)


class TestCSourceAndHeaders(unittest.TestCase):
    def test_new_op_is_the_last_enumerator(self):
        text = _read(SCRIPTS_H)
        enum = text.split("enum EffectScriptStepOp {", 1)[1].split("};", 1)[0]
        names = [line.strip().rstrip(",").split("=")[0].strip() for line in enum.splitlines()
                 if line.strip() and not line.strip().startswith("/*") and not line.strip().startswith("*")]
        names = [n for n in names if n.startswith("EFFECT_SCRIPT_")]
        self.assertEqual(names[-4], "EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE")
        self.assertEqual(names[-3:-1], ["EFFECT_SCRIPT_SK_TAKE_CONTROL", "EFFECT_SCRIPT_SK_SWAP_CONTROL"])  # SDP1 appends SK_SKIP_DRAW_PHASE (last)
        self.assertEqual(names[-5], "EFFECT_SCRIPT_SK_EQUIP")  # B1 appends SK_FUSION_SUMMON: now second to last
        self.assertEqual(names[-6], "EFFECT_SCRIPT_SK_FUSION_SUMMON")  # B2: one op later (SK_EQUIP appended)
        self.assertEqual(names[-7], "EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT")
        self.assertEqual(names[-8], "EFFECT_SCRIPT_SK_RETURN_TO_DECK")  # B2: one op later (SK_EQUIP appended)

    def test_lp_attacker_constant_is_defined_after_last_card(self):
        text = _read(SKELETON_H)
        self.assertIn("#define EFFECT_LP_ATTACKER 3", text)
        self.assertLess(text.index("#define EFFECT_LP_LAST_CARD 2"), text.index("#define EFFECT_LP_ATTACKER 3"))

    def test_ops_file_wires_the_op_the_amounts_and_the_gate(self):
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT:\n    return ChangeLpPerCount(step, run);", ops)
        self.assertIn("|| op == EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT;", ops)
        self.assertIn("if (step->a1 == EFFECT_LP_ATTACKER)\n    return ChangeLpAttacker(duelist, step, run);", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT:\n    /* A row fires only with at least one counted card", ops)
        self.assertIn("return PerCountTotal(&plain, run) > 0;", ops)
        self.assertIn("amount /= 2;", ops)
        self.assertNotIn("value /= 2;", ops)
        self.assertIn("Duel_GetZoneFinalAtk(zone) * (s32)step->s0", ops)


class TestNegateAttackLocksAttacker(unittest.TestCase):
    """SK_NEGATE_ATTACK locks the attacker (its zone only), so a negated monster cannot attack again that turn."""

    def _case(self) -> str:
        ops = _read(OPS_C)
        start = ops.index("case EFFECT_SCRIPT_SK_NEGATE_ATTACK: {")
        return ops[start:ops.index("case EFFECT_SCRIPT_SK_TRIBUTE:", start)]

    def test_case_locks_the_attacker_zone_only(self):
        case = self._case()
        self.assertIn("struct DuelCard *attackerZone = AttackerZone(run);", case)
        self.assertIn("if (attackerZone != NULL && attackerZone->id != CARD_NONE)", case)
        self.assertIn("attackerZone->isLocked = TRUE;", case)
        self.assertNotIn("LockMonsterCardsInRow(", case)
        self.assertIn("return DUEL_ACTION_OK;", case)

    def test_document_states_the_lock(self):
        self.assertIn("locked for the rest of the turn", _read(EFFECT_DOC))


class TestLegacyRemoved(unittest.TestCase):
    def test_pilot_files_are_gone(self):
        self.assertFalse(DES_KOALA_C.exists())
        self.assertFalse(MAGIC_CYLINDER_C.exists())

    def test_no_legacy_case_or_name_is_left(self):
        self.assertNotIn("MONSTER_EFFECT_DES_KOALA", _read(MONSTER_HOOKS_C))
        self.assertNotIn("CanActivateDesKoala", _read(MONSTER_HOOKS_C))
        self.assertNotIn("ActivateDesKoalaEffect", _read(MONSTER_EFFECTS_H))
        self.assertNotIn("TRAP_MAGIC_CYLINDER", _read(TRAP_HOOKS_C))
        self.assertNotIn("TRAP_MAGIC_CYLINDER", _read(TRAP_HOOKS_C_TWO))
        self.assertNotIn("EffectMagicCylinder", _read(TRAP_HOOKS_C_TWO))

    def test_monster_effect_enum_value_is_kept(self):
        self.assertIn("MONSTER_EFFECT_DES_KOALA,", _read(MONSTER_EFFECTS_H))

    def test_needle_burrower_battle_file_is_gone(self):
        self.assertFalse(NEEDLE_C.exists())

    def test_tally_total_and_rows(self):
        tally = _read(TALLY_MD)
        self.assertIn("- `868` effects", tally)  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); CF1 removes five Chrysalis rows (911 - 5); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows (952 - 7)  # V1 removes seven rows (959 - 7)  # A1 removes seven rows (981 - 7)  # G10 removes five rows (1023 - 5)  # G9 removes ten rows (1033 - 10)  # G8 removes six rows (1039 - 6)  # G7 removes eight rows (1047 - 8)  # G6 removes nine rows (1056 - 9)  # G5 removes ten rows (1066 - 10)  # G4 removes eight rows (1074 - 8)  # G2 removes seven rows (1088 - 7)
        self.assertNotIn("magic_cylinder.c", tally)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(len(rows), 868)  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows  # V1 removes seven rows (959 - 7)  # A1 removes seven rows (981 - 7)  # G10 removes five rows (1023 - 5)  # G9 removes ten rows (1033 - 10)  # G8 removes six rows (1039 - 6)  # G6 removes nine rows (1056 - 9)  # G1 removes six rows (1094 - 6)  # G2 removes seven rows (1088 - 7)


class TestDocs(unittest.TestCase):
    def test_skeleton_ops_table_has_the_new_row(self):
        doc = _read(EFFECT_DOC)
        self.assertIn("| `SK_CHANGE_LP_PER_COUNT` |", doc)
        self.assertIn("`count_who`", doc)

    def test_last_card_section_describes_any_mul_and_the_attacker_amount(self):
        doc = _read(EFFECT_DOC)
        section = doc.split("#### LAST CARD", 1)[1].split("#### Per-copy turn rows", 1)[0]
        self.assertIn("from 1 to 1000", section)
        self.assertIn("ATTACKER", section)

    def test_skill_step_mentions_the_new_op(self):
        self.assertIn("SK_CHANGE_LP_PER_COUNT", _read(SKILL_MD))


if __name__ == "__main__":
    unittest.main()
