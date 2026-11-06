"""GB2: the Gladiator Beast skeleton rows for Retiari, Sagittarii, Dimacari, Tygerius, Secutor, Alexander and Torax.

Shape checks only: the manifest rows, the composite while kind, the summon tag count 2, the legacy removal (shared framework
kept), the approved popup text and the DEFERRED Octavius. Behaviour is proven in the emulator (layouts 376 onward,
documentation/effect-data-system.md, GB2 section).
"""
import json
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
RESEARCH = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
ACTIVATED_DIR = ROOT / "src_custom" / "activated_effects"
PERMANENT_DIR = ROOT / "src_custom" / "permanent_effects"
ON_SUMMON_HOOKS_C = ROOT / "src_custom" / "on_summon_hooks.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
PERMANENT_HOOKS_C = ROOT / "src_custom" / "permanent_effect_hooks.c"
EXTRA_ATTACK_C = ROOT / "src_custom" / "card_passives" / "extra_attack_unk4.c"
TORPEDO_C = ROOT / "src_custom" / "card_passives" / "torpedo_fish.c"
BATTLED_C = ROOT / "src_custom" / "battle_effects" / "gladiator_beast_battled.c"
TAG_TRIGGERS_C = ROOT / "src_custom" / "battle_effects" / "gladiator_beast_tag_summon_triggers.c"
DECK_TAG_OUT_C = ACTIVATED_DIR / "gladiator_beast_deck_tag_out.c"

SEVEN = {
    "GLADIATOR_BEAST_RETIARI": "Retiari",
    "GLADIATOR_BEAST_SAGITTARII": "Sagittarii",
    "GLADIATOR_BEAST_DIMACARI": "Dimacari",
    "GLADIATOR_BEAST_TYGERIUS": "Tygerius",
    "GLADIATOR_BEAST_SECUTOR": "Secutor",
    "GLADIATOR_BEAST_ALEXANDER": "Alexander",
    "GLADIATOR_BEAST_TORAX": "Torax",
}
LEGACY_FILES = {
    "GLADIATOR_BEAST_RETIARI": PERMANENT_DIR / "gladiator_beast_retiari.c",
    "GLADIATOR_BEAST_TYGERIUS": PERMANENT_DIR / "gladiator_beast_tygerius.c",
    "GLADIATOR_BEAST_SAGITTARII": ACTIVATED_DIR / "gladiator_beast_sagittarii.c",
}


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _scripts(card: str, trigger: str):
    scripts = json.loads(_read(MANIFEST))["scripts"]
    return [s for s in scripts if s["cardId"] == card and s["trigger"] == trigger]


def _card(const: str):
    return next(c for c in json.loads(_read(CARD_MANIFEST))["cards"] if c["card_const"] == const)


class Gb2ManifestRows(unittest.TestCase):
    def test_every_converted_card_with_a_tag_out_has_the_optional_row(self):
        # Tygerius has no tag-out in its text (its row is the on-summon search only).
        for card in SEVEN:
            if card == "GLADIATOR_BEAST_TYGERIUS":
                self.assertEqual(_scripts(card, "ON_END_OF_BATTLE_PHASE"), [])
                continue
            with self.subTest(card=card):
                rows = _scripts(card, "ON_END_OF_BATTLE_PHASE")
                self.assertEqual(len(rows), 1)
                self.assertIs(rows[0].get("optional"), True)

    def test_tag_out_rows_return_self_then_summon_gb_from_the_deck(self):
        for card in ("GLADIATOR_BEAST_RETIARI", "GLADIATOR_BEAST_SAGITTARII", "GLADIATOR_BEAST_DIMACARI",
                     "GLADIATOR_BEAST_ALEXANDER"):
            with self.subTest(card=card):
                row = _scripts(card, "ON_END_OF_BATTLE_PHASE")[0]
                self.assertEqual(row["while"], {"self_battled_this_turn": True})
                self.assertEqual([s["op"] for s in row["steps"]], ["SK_RETURN_SELF_TO_DECK", "SK_SPECIAL_SUMMON"])
                summon = row["steps"][1]
                self.assertEqual(summon, {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
                                          "filter": {"card_kind": "MONSTER", "name_contains": "Gladiator Beast",
                                                     "except_self_name": True},
                                          "summon_tag": "GB"})

    def test_secutor_summons_two_and_needs_both_gb_marks(self):
        row = _scripts("GLADIATOR_BEAST_SECUTOR", "ON_END_OF_BATTLE_PHASE")[0]
        self.assertEqual(row["while"], {"self_summoned_by_gb_and_battled": True})
        self.assertEqual(row["steps"][1]["count"], 2)
        self.assertEqual(row["steps"][1]["summon_tag"], "GB")
        self.assertTrue(row["steps"][1]["filter"]["except_self_name"])

    def test_torax_returns_self_and_draws_one_with_both_marks(self):
        row = _scripts("GLADIATOR_BEAST_TORAX", "ON_END_OF_BATTLE_PHASE")[0]
        self.assertEqual(row["while"], {"self_summoned_by_gb_and_battled": True})
        self.assertEqual(row["steps"], [{"op": "SK_RETURN_SELF_TO_DECK"},
                                        {"op": "SK_DRAW", "who": "SELF", "count": 1}])

    def test_on_summon_rows_need_a_gb_summon(self):
        expected = {
            "GLADIATOR_BEAST_RETIARI": [{"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 1}],
            "GLADIATOR_BEAST_SAGITTARII": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True,
                                            "filter": {"name_contains": "Gladiator Beast"}},
                                           {"op": "SK_DRAW", "who": "SELF", "count": 2}],
            "GLADIATOR_BEAST_TYGERIUS": [{"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True,
                                          "filter": {"name_contains": "Gladiator Beast"}},
                                         {"op": "SK_SEARCH", "count": 1,
                                          "filter": {"card_kind": "MONSTER", "name_contains": "Gladiator Beast"}}],
        }
        for card, steps in expected.items():
            with self.subTest(card=card):
                rows = _scripts(card, "ON_SUMMON")
                self.assertEqual(len(rows), 1)
                self.assertIs(rows[0].get("optional"), True)
                self.assertEqual(rows[0]["summon_mode"], "SPECIAL")
                self.assertEqual(rows[0]["while"], {"self_summoned_by_gb": True})
                self.assertEqual(rows[0]["steps"], steps)

    def test_dimacari_and_alexander_rules(self):
        rows = _scripts("GLADIATOR_BEAST_DIMACARI", "RULE")
        self.assertEqual([(r["rules"], r["while"]) for r in rows],
                         [(["EXTRA_ATTACK"], {"self_summoned_by_gb": True})])
        rows = _scripts("GLADIATOR_BEAST_ALEXANDER", "RULE")
        self.assertEqual([(r["rules"], r["while"]) for r in rows],
                         [(["IMMUNE_TO_SPELLS"], {"self_special_summoned": True})])

    def test_new_while_kinds_are_declared(self):
        text = _read(EFFECT_H)
        self.assertIn("EFFECT_WHILE_SELF_SPECIAL_SUMMONED", text)
        self.assertIn("EFFECT_WHILE_SUMMONED_BY_GB_AND_BATTLED", text)

    def test_new_while_kinds_are_read_by_effect_c_and_the_end_of_battle_guard(self):
        text = _read(EFFECT_C)
        self.assertIn("case EFFECT_WHILE_SELF_SPECIAL_SUMMONED:", text)
        self.assertIn("case EFFECT_WHILE_SUMMONED_BY_GB_AND_BATTLED:", text)
        self.assertIn("EFFECT_WHILE_SUMMONED_BY_GB_AND_BATTLED", _read(TRIGGERS_C))

    def test_generator_refuses_bad_gb2_shapes(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"],
                                capture_output=True, text=True, cwd=ROOT)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("GB2", result.stdout)


class Gb2LegacyRemoved(unittest.TestCase):
    def test_converted_card_files_are_gone(self):
        for card, path in LEGACY_FILES.items():
            with self.subTest(card=card):
                self.assertFalse(path.exists(), path)

    def test_dispatch_and_prototypes_are_gone(self):
        monster = _read(MONSTER_HOOKS_C)
        perm = _read(PERMANENT_HOOKS_C)
        for card in SEVEN:
            name = card[len("GLADIATOR_BEAST_"):]
            self.assertNotIn(f"CanActivateGLADIATOR_BEAST_{name}(", monster, card)
            self.assertNotIn(f"ActivateGLADIATOR_BEAST_{name}Effect(", monster, card)
        self.assertNotIn("GLADIATOR_BEAST_RETIARI", perm)
        self.assertNotIn("GLADIATOR_BEAST_TYGERIUS", perm)
        self.assertNotIn("TryGladiatorBeastSagittariiOnMonsterPlacement", _read(ON_SUMMON_HOOKS_C))

    def test_octavius_stays_legacy(self):
        monster = _read(MONSTER_HOOKS_C)
        self.assertIn("ActivateGLADIATOR_BEAST_OCTAVIUSEffect", monster)
        self.assertIn("DEFINE_GB_DECK_TAG_OUT(GLADIATOR_BEAST_OCTAVIUS)", _read(DECK_TAG_OUT_C))
        self.assertTrue((PERMANENT_DIR / "gladiator_beast_octavius.c").exists())
        self.assertEqual(_scripts("GLADIATOR_BEAST_OCTAVIUS", "ON_SUMMON"), [])

    def test_dimacari_and_alexander_legacy_branches_are_gone(self):
        self.assertNotIn("GLADIATOR_BEAST_DIMACARI", _read(EXTRA_ATTACK_C))
        self.assertIn("ANCIENT_GEAR_GOLEM_ULTIMATE_POUND", _read(EXTRA_ATTACK_C))
        self.assertNotIn("GLADIATOR_BEAST_ALEXANDER", _read(TORPEDO_C))

    def test_shared_framework_is_kept(self):
        battled = _read(BATTLED_C)
        for fn in ("GladiatorBeast_ActivateDeckTagOut(", "GladiatorBeast_SpecialSummonTwoFromDeck(",
                   "ClearGladiatorBeastBattledMarks(", "GladiatorBeast_MarkTagSummonedZone(",
                   "GladiatorBeast_ActivateDeckTagOutDraw(", "GladiatorBeast_ActivateDeckTagOutTwo("):
            self.assertIn(fn, battled)
        self.assertIn("case GLADIATOR_BEAST_DARIUS:", _read(TAG_TRIGGERS_C))


class Gb2TextsAndBookkeeping(unittest.TestCase):
    def test_popup_1_is_the_approved_text_and_popup_2_is_gone(self):
        for card in SEVEN:
            with self.subTest(card=card):
                c = _card(card)
                self.assertEqual(c["effect_texts"], {"popup_1": c["description"]["pages"]})

    def test_octavius_keeps_its_legacy_texts(self):
        self.assertIn("popup_2", _card("GLADIATOR_BEAST_OCTAVIUS")["effect_texts"])

    def test_notes_cover_each_converted_card(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in SEVEN:
            with self.subTest(card=card):
                self.assertIn(card, notes)

    def test_research_records(self):
        recs = {r["cardId"]: r for r in json.loads(_read(RESEARCH))["cards"]}
        for card in ("GLADIATOR_BEAST_RETIARI", "GLADIATOR_BEAST_SAGITTARII", "GLADIATOR_BEAST_DIMACARI",
                     "GLADIATOR_BEAST_SECUTOR", "GLADIATOR_BEAST_ALEXANDER"):
            with self.subTest(card=card):
                self.assertEqual(recs[card]["status"], "CONVERTED")
                self.assertEqual(recs[card]["batch"], "GB2")
        self.assertEqual(recs["GLADIATOR_BEAST_OCTAVIUS"]["status"], "DEFERRED")
        self.assertEqual(recs["GLADIATOR_BEAST_OCTAVIUS"]["batch"], "GB2")


if __name__ == "__main__":
    unittest.main()
