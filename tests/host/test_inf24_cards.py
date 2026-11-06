"""INF24: COLOSSAL_FIGHTER converted (batch INF24).

- The manifest rows: a PERMANENT SCAN ATK row (100 per Warrior monster in either Graveyard, this_card) and an optional
  ON_SENT_TO_GY (from FIELD, cause BATTLE) row with SK_SPECIAL_SUMMON from GRAVEYARD, from_who BOTH, pick, count 1, the Warrior filter (no except clause: the approved text has none).
- The generator accepts from_who BOTH only for that shape (_summon_both_gy_pick); every other BOTH shape keeps the SELF / OPP
  refusal.
- Engine (src_custom/effect_system/effect_skeleton_ops.c): SpecialSummonPickBothGraveyards (the controller's Graveyard menu, then
  the opponent's; the AI takes the highest ATK over both), SummonBothGyPickOf, the BOTH branch of SummonStepHasTarget, and the
  dispatcher's PICK restore for BOTH (the run's copy drops EFFECT_STEP_PICK).
- The legacy is gone: src_custom/activated_effects/colossal_fighter.c, include/colossal_fighter.h, the EnsureInit call, the
  dynamic stat table row, the monster-effect dispatch and prototypes, and the sColossalInit latch (pin removed).
- Layouts 651 to 654 (INF24 block): 651 / 652 are the both-Graveyard pick proof and its control, 653 / 654 the ATK row and its
  control.

Proofs: /home/user/shots/inf24_651 (Armed Ninja picked from the AI Graveyard and summoned), /home/user/shots/inf24_652 (control: no
Warrior, no summon), /home/user/shots/inf24_653e and /home/user/shots/inf24_654e (ATK 3000 and 2800 after the end-turn scan)."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
ENGINE = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DUEL_HELPERS = ROOT / "src_custom" / "duel_helpers.c"
EFFECT_EVENTS = ROOT / "src_custom" / "effect_system" / "effect_events.c"
MONSTER_HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
LEGACY_C = ROOT / "src_custom" / "activated_effects" / "colossal_fighter.c"
LEGACY_H = ROOT / "include" / "colossal_fighter.h"
REGISTRY = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TABLE_INC = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"


def _read(p):
    return p.read_text(encoding="utf-8")


def _rows(card):
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s.get("cardId") == card]


class ManifestRows(unittest.TestCase):
    def test_two_colossal_rows(self):
        rows = _rows("COLOSSAL_FIGHTER")
        self.assertEqual(len(rows), 2)

    def test_stat_row_is_scan_per_both_graveyards_warrior(self):
        stat = [r for r in _rows("COLOSSAL_FIGHTER") if r["trigger"] == "PERMANENT"]
        self.assertEqual(len(stat), 1)
        step = stat[0]["steps"][0]
        self.assertEqual(step["op"], "SK_STAT_DELTA")
        self.assertEqual((step["stat"], step["amount"], step["mode"], step["this_card"]), ("ATK", 100, "SCAN", True))
        self.assertEqual(step["per"]["who"], "BOTH")
        self.assertEqual(step["per"]["zone"], "GRAVEYARD")
        self.assertEqual(step["per"]["filter"], {"card_kind": "MONSTER", "type": "WARRIOR"})

    def test_battle_destroyed_row_is_optional_graveyard_pick_from_both(self):
        row = [r for r in _rows("COLOSSAL_FIGHTER") if r["trigger"] == "ON_SENT_TO_GY"]
        self.assertEqual(len(row), 1)
        self.assertIs(row[0]["optional"], True)
        step = row[0]["steps"][0]
        self.assertEqual(step["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual((row[0]["from"], row[0]["cause"]), ("FIELD", "BATTLE"))
        self.assertEqual((step["from"], step["from_who"], step["count"], step["pick"]), ("GRAVEYARD", "BOTH", 1, True))
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "type": "WARRIOR"})

    def test_registry_rows_carry_both_triggers(self):
        text = _read(REGISTRY)
        # Two rows of kind PERMANENT: the ATK row (EFFECT_TYPE_ACTIVATE, the PERMANENT scan) and the battle-destroy trigger.
        self.assertEqual(len(re.findall(r"^\s*COLOSSAL_FIGHTER,\n\s*EFFECT_KIND_PERMANENT,", text, re.M)), 2)
        self.assertEqual(len(re.findall(r"^\s*COLOSSAL_FIGHTER,\n\s*EFFECT_KIND_PERMANENT,\n\s*EFFECT_TYPE_TRIGGER,\n\s*EFFECT_EVENT_ON_SENT_TO_GY,\n"
                                       r"\s*EFFECT_META_NONE,\n\s*EFFECT_FLAG_OPTIONAL,\n\s*EffectCond_SkelSelfSentToGy,", text, re.M)), 1)

    def test_generated_summon_step_is_both_from_grave_pick(self):
        text = _read(ROOT / "src_custom" / "generated" / "effect_scripts_table.inc")
        self.assertIn("{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, (EFFECT_ZONE_GRAVEYARD | EFFECT_STEP_PICK), 1, EFFECT_WHO_BOTH, 188 },",
                      text)


class GeneratorShape(unittest.TestCase):
    def test_from_who_both_only_for_graveyard_pick(self):
        text = _read(GENERATOR)
        self.assertIn("def _summon_both_gy_pick(step: dict, where: str) -> None:", text)
        self.assertIn('if step.get("from") != "GRAVEYARD" or step.get("pick") is not True or step.get("count") != 1:', text)
        self.assertIn('if from_who is None and step.get("from_who") == "BOTH":', text)

    def test_other_both_shapes_still_refused(self):
        # The SELF / OPP refusal text is kept for every other shape (the PG39 and LAST_CARD pins).
        text = _read(GENERATOR)
        self.assertIn('raise SystemExit(f"{where}: {key} must be SELF or OPP, got {value!r}")', text)


class EngineShape(unittest.TestCase):
    def test_both_graveyard_pick_path(self):
        text = _read(ENGINE)
        self.assertIn("static enum DuelActionResult SpecialSummonPickBothGraveyards(", text)
        self.assertIn("for (pass = 0; pass < 2 && index < 0; pass++) {", text)
        self.assertIn("if (SummonFromWhoOf(step) == EFFECT_WHO_BOTH)\n    return SpecialSummonPickBothGraveyards(step, run);", text)
        self.assertIn("if (wantsPick && SummonFromWhoOf(&plain) == EFFECT_WHO_BOTH) {", text)
        self.assertIn("pickStep.a1 |= EFFECT_STEP_PICK;", text)

    def test_gate_branch_uses_both_graveyards(self):
        text = _read(ENGINE)
        self.assertIn("CountZonesFor(OtherDuelist(run->controller), EFFECT_ZONE_GRAVEYARD, step->filter, run, SK_FLAG_SUMMONABLE) > 0",
                      text)
        self.assertNotIn("EFFECT_STEP_PICK) != 0\n      && (step->a1 & EFFECT_STEP_A1_MASK) == EFFECT_ZONE_GRAVEYARD && step->a2 == 1",
                         text)


class LegacyRemoved(unittest.TestCase):
    def test_legacy_files_gone(self):
        self.assertFalse(LEGACY_C.exists())
        self.assertFalse(LEGACY_H.exists())

    def test_legacy_hooks_gone(self):
        self.assertNotIn("ColossalFighter_EnsureInit", _read(EFFECT_EVENTS))
        self.assertNotIn("colossal_fighter.h", _read(EFFECT_EVENTS))
        self.assertNotIn("ColossalFighter_ApplyDynamicZoneStats", _read(DUEL_HELPERS))
        self.assertNotIn("COLOSSAL_FIGHTER, ColossalFighter", _read(DUEL_HELPERS))
        self.assertNotIn("COLOSSAL_FIGHTER", _read(MONSTER_HOOKS))

    def test_latch_pin_removed(self):
        self.assertNotIn("colossal_fighter.c:sColossalInit", _read(ROOT / "tests" / "host" / "test_no_writable_append_data.py"))


class ProofLayouts(unittest.TestCase):
    def test_layouts_651_to_654_declared_and_registered(self):
        header = _read(LAYOUTS_H)
        for name in ("INF24ColYes", "INF24ColCtl", "INF24ColAtk", "INF24AtkCtl", "INF24SelfRevive"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
        table = _read(TABLE_INC)
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 676)
        for name in ("INF24ColYes", "INF24ColCtl", "INF24ColAtk", "INF24AtkCtl", "INF24SelfRevive"):
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", table)
        self.assertIn("sShot_Title_INF24ColYes[]", _read(TITLES))

    def test_layout_651_graveyards_and_board(self):
        text = _read(LAYOUTS_C)
        start = text.index("const struct TimedDuelLayout sScreenshotLayout_INF24ColYes")
        block = text[start:text.index("};", start)]
        self.assertIn("TD_DEF(COLOSSAL_FIGHTER)", block)
        self.assertIn("TD_FACEUP(ELEMENTAL_HERO_WILDHEART)", block)
        self.assertIn("{ ELEMENTAL_HERO_WILDHEART, CARD_NONE", block)  # my Graveyard: a second Warrior (the own menu has two)
        self.assertIn("{ ARMED_NINJA, ARMED_NINJA, CARD_NONE", block)  # the AI Graveyard: two Warriors (the second menu has two)


if __name__ == "__main__":
    unittest.main()
