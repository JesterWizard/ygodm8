"""GB1: the Gladiator Beast tag-out skeleton (Laquari, Hoplomus, Murmillo, Bestiari, Equeste).

Shape checks only: the manifest rows, the new op / summon tag / while kinds, the legacy removal and the approved popup text.
Behaviour is proven in the emulator (layouts 367 onward, documentation/effect-data-system.md, GB1 section).
"""
import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_H = ROOT / "include" / "effect.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
BATTLED_C = ROOT / "src_custom" / "battle_effects" / "gladiator_beast_battled.c"
TAG_TRIGGERS_C = ROOT / "src_custom" / "battle_effects" / "gladiator_beast_tag_summon_triggers.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
ACTIVATED_DIR = ROOT / "src_custom" / "activated_effects"

FIVE = {
    "GLADIATOR_BEAST_LAQUARI": "Laquari",
    "GLADIATOR_BEAST_HOPLOMUS": "Hoplomus",
    "GLADIATOR_BEAST_MURMILLO": "Murmillo",
    "GLADIATOR_BEAST_BESTIARI": "Bestiari",
    "GLADIATOR_BEAST_EQUESTE": "Equeste",
}
LEGACY_FILES = ["laquari", "hoplomus", "murmillo", "bestiari", "equeste"]


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _rows(card: str, trigger: str):
    scripts = json.loads(_read(MANIFEST))["scripts"]
    return [s for s in scripts if s["cardId"] == card and s["trigger"] == trigger]


class Gb1ManifestRows(unittest.TestCase):
    def test_each_card_has_a_stat_or_on_summon_row_and_the_tag_out_row(self):
        for card in FIVE:
            with self.subTest(card=card):
                self.assertEqual(len(_rows(card, "ON_END_OF_BATTLE_PHASE")), 1)
                self.assertEqual(_rows(card, "ON_END_OF_BATTLE_PHASE")[0].get("optional"), True)
                self.assertEqual(_rows(card, "ON_END_OF_BATTLE_PHASE")[0].get("while"),
                                 {"self_battled_this_turn": True})

    def test_tag_out_row_steps_are_the_shuffle_then_the_gb_deck_summon(self):
        for card in FIVE:
            with self.subTest(card=card):
                steps = _rows(card, "ON_END_OF_BATTLE_PHASE")[0]["steps"]
                self.assertEqual([s["op"] for s in steps], ["SK_RETURN_SELF_TO_DECK", "SK_SPECIAL_SUMMON"])
                summon = steps[1]
                self.assertEqual(summon["from"], "DECK")
                self.assertEqual(summon["count"], 1)
                self.assertEqual(summon["summon_tag"], "GB")
                self.assertEqual(summon["filter"], {"card_kind": "MONSTER", "name_contains": "Gladiator Beast",
                                                    "except_self_name": True})

    def test_stat_rows_are_original_stat_sets_while_summoned_by_gb(self):
        laquari = _rows("GLADIATOR_BEAST_LAQUARI", "PERMANENT")
        hoplomus = _rows("GLADIATOR_BEAST_HOPLOMUS", "PERMANENT")
        self.assertEqual(len(laquari), 1)
        self.assertEqual(len(hoplomus), 1)
        self.assertEqual(laquari[0]["while"], {"self_summoned_by_gb": True})
        self.assertEqual(laquari[0]["steps"], [{"op": "SK_STAT_DELTA", "stat": "ATK", "set_to": 2100, "mode": "SCAN",
                                                "this_card": True}])
        self.assertEqual(hoplomus[0]["while"], {"self_summoned_by_gb": True})
        self.assertEqual(hoplomus[0]["steps"], [{"op": "SK_STAT_DELTA", "stat": "DEF", "set_to": 2400, "mode": "SCAN",
                                                 "this_card": True}])

    def test_on_summon_rows_are_special_summons_by_gb(self):
        for card in ("GLADIATOR_BEAST_MURMILLO", "GLADIATOR_BEAST_BESTIARI", "GLADIATOR_BEAST_EQUESTE"):
            with self.subTest(card=card):
                rows = _rows(card, "ON_SUMMON")
                self.assertEqual(len(rows), 1)
                self.assertEqual(rows[0]["summon_mode"], "SPECIAL")
                self.assertEqual(rows[0]["while"], {"self_summoned_by_gb": True})
                self.assertEqual(len(rows[0]["steps"]), 1)

    def test_every_card_is_in_the_notes_with_its_entries(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in FIVE:
            with self.subTest(card=card):
                triggers = sorted(n["entry"] for n in notes[card])
                self.assertIn("ON_END_OF_BATTLE_PHASE", triggers)
                self.assertTrue(all(n["note"] for n in notes[card]))


class Gb1CardText(unittest.TestCase):
    def test_popup_1_is_the_approved_text_and_there_is_no_popup_2(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for card in FIVE:
            with self.subTest(card=card):
                texts = cards[card]["effect_texts"]
                self.assertEqual(list(texts.keys()), ["popup_1"])
                self.assertEqual(texts["popup_1"], cards[card]["description"]["pages"])


class Gb1Engine(unittest.TestCase):
    def test_op_is_appended_after_copy_spell_and_named(self):
        header = _read(SCRIPTS_H)
        self.assertRegex(header, r"EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,[\s\S]*?EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};")
        self.assertIn('"SK_RETURN_SELF_TO_DECK": "EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK"', _read(GENERATOR))
        self.assertIn("case EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK:\n    return ReturnSelfToDeckOp(run);", _read(SKELETON_OPS_C))
        self.assertIn("if (op == EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK)", _read(SKELETON_OPS_C))

    def test_summon_tag_bit_and_while_kinds_are_defined(self):
        self.assertIn("#define EFFECT_SUMMON_TAG_GB 0x20000", _read(SKELETON_H))
        self.assertIn("#define EFFECT_SUMMON_RETURN_EXTRA_AT_END 0x10000", _read(SKELETON_H))
        effect = _read(EFFECT_H)
        self.assertIn("EFFECT_WHILE_SUMMONED_BY_GB", effect)
        self.assertIn("EFFECT_WHILE_BATTLED_THIS_TURN", effect)
        self.assertIn('"self_summoned_by_gb": "SUMMONED_BY_GB"', _read(GENERATOR))
        self.assertIn('"self_battled_this_turn": "BATTLED_THIS_TURN"', _read(GENERATOR))

    def test_summon_tag_marks_the_zone_before_on_summon(self):
        text = _read(DUEL_HELPERS_C)
        placed = text.index("InitMonsterZone(summonZone, opts);")
        marked = text.index("EffectCellGb_OnPlace(summonZone, opts.summonByGb);", placed)
        emitted = text.index("EffectEvent_EmitSummon(monsterId, summonZone", placed)
        self.assertLess(placed, marked)
        self.assertLess(marked, emitted)

    def test_skeleton_summon_reads_the_tag(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("opts.summonByGb = (step->s0 & EFFECT_SUMMON_TAG_GB) != 0;", text)

    def test_guard_exempts_only_the_battled_tag_out_row(self):
        text = _read(TRIGGERS_C)
        self.assertIn("if (!EndOfBattleRowIsBattled(ctx) && EffectBattlePhase_RememberedKill(ev->controller) == CARD_NONE)", text)
        self.assertIn("Effect_WhileCondIsKind(script->whileCond, EFFECT_WHILE_BATTLED_THIS_TURN)", text)

    def test_while_reads_the_legacy_marks(self):
        text = _read(EFFECT_C)
        self.assertIn("return EffectCellGb_SummonedByGb(ownerZone);", text)
        self.assertIn("return EffectCellGb_Battled(ownerZone);", text)
        self.assertNotIn("unk4", text.split("EFFECT_WHILE_SUMMONED_BY_GB:")[1].split("EFFECT_WHILE_UMI_ON_FIELD:")[0])

    def test_generator_samples_pass(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stderr + result.stdout)
        self.assertIn("GB1 Gladiator Beast tag-out ok (4 renders, 5 rejections)", result.stdout)


class Gb1LegacyRemoved(unittest.TestCase):
    def test_the_five_card_files_are_gone(self):
        for name in LEGACY_FILES:
            with self.subTest(name=name):
                self.assertFalse((ACTIVATED_DIR / f"gladiator_beast_{name}.c").exists())

    def test_the_five_cards_have_no_legacy_branches(self):
        hooks = _read(MONSTER_HOOKS_C)
        for card in FIVE:
            with self.subTest(card=card):
                self.assertNotIn(card, hooks)

    def test_hoplomus_and_laquari_stat_boost_is_gone(self):
        self.assertNotIn("ApplyGladiatorBeastTagOutStatBoostToCardInfo", _read(CARD_HOOKS_C))
        self.assertNotIn("GLADIATOR_BEAST_HOPLOMUS_TAG_DEF", _read(BATTLED_C))
        self.assertNotIn("GLADIATOR_BEAST_LAQUARI_TAG_ATK", _read(BATTLED_C))

    def test_shared_framework_is_kept(self):
        battled = _read(BATTLED_C)
        for fn in ("GladiatorBeast_ActivateDeckTagOut(", "GladiatorBeast_SpecialSummonTwoFromDeck(",
                   "ClearGladiatorBeastBattledMarks(", "GladiatorBeast_MarkTagSummonedZone("):
            self.assertIn(fn, battled)
        self.assertIn("case GLADIATOR_BEAST_DARIUS:", _read(TAG_TRIGGERS_C))
        deck_tag_out = _read(ACTIVATED_DIR / "gladiator_beast_deck_tag_out.c")
        # GB2: only Octavius (deferred) keeps its DEFINE here; Retiari, Tygerius, Dimacari and Alexander moved to skeleton rows.
        self.assertIn("DEFINE_GB_DECK_TAG_OUT(GLADIATOR_BEAST_OCTAVIUS)", deck_tag_out)
        for card in ("RETIARI", "TYGERIUS", "DIMACARI", "ALEXANDER"):
            self.assertNotIn(f"DEFINE_GB_DECK_TAG_OUT(GLADIATOR_BEAST_{card})", deck_tag_out)

    def test_the_legacy_tag_summons_mark_the_summoned_monster(self):
        battled = _read(BATTLED_C)
        self.assertEqual(battled.count("opts.summonByGb = TRUE;"), 2)

    def test_triggers_for_the_three_on_summon_cards_are_gone(self):
        text = _read(TAG_TRIGGERS_C)
        for word in ("Bestiari", "Murmillo", "Equeste"):
            self.assertNotIn(word, text)


if __name__ == "__main__":
    unittest.main()
