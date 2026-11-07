"""BUG1: a Special Summoned monster gets one attack, not two.

The second attack is granted only by an EXTRA_ATTACK RULE or by the per-cell grant EFFECT_CELL_EXTRA_ATTACK
(effect_cell_gb.c). DuelCard.unk4 = 2 (set for every Special Summon) is no longer read as a grant. Shape checks only;
the behaviour is proven in the emulator (layouts 387 and 388 for the plain Special Summon, GB2 layouts 379 and 382 for
Dimacari and Secutor; documentation/effect-data-system.md, BUG1 note).
"""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EXTRA_ATTACK_C = ROOT / "src_custom" / "card_passives" / "extra_attack_unk4.c"
EXTRA_ATTACK_H = ROOT / "include" / "extra_attack_unk4.h"
CELL_GB_H = ROOT / "include" / "effect_cell_gb.h"
CELL_GB_C = ROOT / "src_custom" / "effect_system" / "effect_cell_gb.c"
POUND_C = ROOT / "src_custom" / "activated_effects" / "ancient_gear_golem_ultimate_pound.c"
GAINER_C = ROOT / "src_custom" / "activated_effects" / "evil_hero_infernal_gainer.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
MONSTER_EFFECTS_C = ROOT / "src" / "duel" / "monster_effects.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECHANICS_TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
DECK_TOP_TEST = ROOT / "tests" / "host" / "test_timed_duel_deck_top.py"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _unlock_body(text: str) -> str:
    start = text.index("void TryUnlockUnk4MarkedExtraAttack(")
    end = text.index("\n}\n", start) + 3
    return text[start:end]


class ExtraAttackReader(unittest.TestCase):
    def test_the_unlock_does_not_read_unk4_as_a_grant(self):
        body = _unlock_body(_read(EXTRA_ATTACK_C))
        self.assertIsNone(re.search(r"unk4", body), body)

    def test_the_unlock_reads_the_per_cell_grant_and_the_extra_attack_rule(self):
        body = _unlock_body(_read(EXTRA_ATTACK_C))
        self.assertIn("EffectCellGb_ExtraAttackGranted(attacker)", body)
        self.assertIn("EFFECT_RULE_EXTRA_ATTACK)", body)

    def test_the_monsters_only_rule_branch_is_kept(self):
        body = _unlock_body(_read(EXTRA_ATTACK_C))
        self.assertIn("EFFECT_RULE_EXTRA_ATTACK_MONSTERS_ONLY", body)
        self.assertIn("OpponentControlsMonsterOf(attacker)", body)

    def test_the_header_keeps_the_public_names(self):
        text = _read(EXTRA_ATTACK_H)
        self.assertIn("void TryUnlockUnk4MarkedExtraAttack(struct DuelCard *attacker);", text)
        self.assertIn("void TryMarkBuiltInExtraAttackOnPlacement(struct DuelCard *zone);", text)


class PerCellGrant(unittest.TestCase):
    def test_grant_bit_is_declared_and_kept_by_the_mask(self):
        header = _read(CELL_GB_H)
        self.assertIn("#define EFFECT_CELL_EXTRA_ATTACK", header)
        self.assertIn("EFFECT_CELL_EXTRA_ATTACK)", _read(CELL_GB_C).split("void EffectCellGb_SetMarks")[1])
        self.assertIn("EffectCellGb_GrantExtraAttack(const struct DuelCard *zone);", header)
        self.assertIn("u8 EffectCellGb_ExtraAttackGranted(const struct DuelCard *zone);", header)

    def test_grant_is_a_bit_in_the_existing_mark_array(self):
        # No new RAM: the grant lives in gEffectCellGbMarks (already in the AI-sim backup and the RAM map).
        text = _read(CELL_GB_C)
        self.assertIn("gEffectCellGbMarks[row][col] |= EFFECT_CELL_EXTRA_ATTACK;", text)
        self.assertIn("(gEffectCellGbMarks[row][col] & EFFECT_CELL_EXTRA_ATTACK) != 0", text)

    def test_send_clear_and_duel_start_still_take_the_marks(self):
        text = _read(CELL_GB_C)
        self.assertIn("void EffectCellGb_OnZoneCleared(", text)
        self.assertIn("gEffectCellGbMarks[row][col] = 0;", text)


class Writers(unittest.TestCase):
    def test_the_intended_extra_attackers_grant_through_the_cell(self):
        self.assertIn("EffectCellGb_GrantExtraAttack(zone);", _read(EXTRA_ATTACK_C))
        self.assertIn("EffectCellGb_GrantExtraAttack(self);", _read(POUND_C))
        self.assertIn("EffectCellGb_GrantExtraAttack(target);", _read(GAINER_C))

    def test_the_intended_extra_attackers_no_longer_write_unk4_2(self):
        for path in (POUND_C, GAINER_C, EXTRA_ATTACK_C):
            with self.subTest(path=path.name):
                self.assertIsNone(re.search(r"unk4\s*=\s*2;", _read(path)))

    def test_special_summon_writers_are_unchanged(self):
        # The vanilla InitMonsterZone marks and the custom duel_helpers mark stay (they are a state, not a grant).
        self.assertIn("gTurnZones[2][emptyZone]->unk4 = 2;", _read(ROOT / "src" / "duel" / "spell_effects.c"))
        self.assertIn("gTurnZones[2][zone]->unk4 = 2;", _read(MONSTER_EFFECTS_C))
        self.assertIn("zone->unk4 = 2;", _read(DUEL_HELPERS_C))

    def test_placement_hook_stamps_only_ultimate_pound(self):
        body = _read(EXTRA_ATTACK_C).split("void TryMarkBuiltInExtraAttackOnPlacement(")[1]
        self.assertIn("ANCIENT_GEAR_GOLEM_ULTIMATE_POUND", body)
        self.assertNotIn("GLADIATOR_BEAST_DIMACARI", body)
        self.assertNotIn("AMAZONESS_AUGUSTA", body)


class Layouts(unittest.TestCase):
    def test_the_two_bug1_layouts_are_declared_and_registered(self):
        header = _read(LAYOUTS_H)
        titles = _read(MECHANICS_TITLES)
        table = _read(MECHANICS_TABLE)
        for name in ("BUG1PlainSummonYes", "BUG1PlainSummonCtl"):
            with self.subTest(layout=name):
                self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
                self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", _read(LAYOUTS_C))
                self.assertIn(f"sShot_Title_{name}[]", titles)
                self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", table)

    def test_the_bug1_layouts_set_a_deck_top_and_are_on_the_allowlist(self):
        self.assertIn('"BUG1PlainSummonYes"', _read(DECK_TOP_TEST))
        self.assertIn('"BUG1PlainSummonCtl"', _read(DECK_TOP_TEST))


if __name__ == "__main__":
    unittest.main()
