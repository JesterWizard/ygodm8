"""Stat/tribute helpers: cheap field-presence checks run before name searches."""

from __future__ import annotations

import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
COLOSSEUM = ROOT / "src_custom/spell_effects/colosseum_cage_of_the_gladiator_beasts.c"
ANCIENT_GEAR_CASTLE = ROOT / "src_custom/spell_effects/ancient_gear_castle.c"
RADION = ROOT / "src_custom/activated_effects/morphtronic_radion.c"
PRIESTESS = ROOT / "src_custom/activated_effects/gravekeepers_priestess.c"
NECROSHADE = ROOT / "src_custom/card_passives/elemental_hero_necroshade.c"


def function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace : i + 1]
    raise AssertionError("unterminated function body")


class TestNameSearchAfterFieldChecks(unittest.TestCase):
    def assertBefore(self, body: str, first: str, second: str):
        self.assertIn(first, body)
        self.assertIn(second, body)
        self.assertLess(body.index(first), body.index(second))

    def test_colosseum_cage_field_checks_precede_name_check(self):
        text = COLOSSEUM.read_text(encoding="utf-8")
        body = function_body(text, "void ApplyColosseumCageStatForZone(struct DuelCard *zone)")
        self.assertBefore(body, "Duel_FindFixedZone(", "IsGladiatorBeastMonster(")
        self.assertBefore(body, "FindFaceUpColosseumCage(", "IsGladiatorBeastMonster(")
        self.assertBefore(body, "colosseum->unk4 == 0", "IsGladiatorBeastMonster(")

    def test_ancient_gear_castle_field_checks_precede_name_check(self):
        text = ANCIENT_GEAR_CASTLE.read_text(encoding="utf-8")
        body = function_body(
            text, "void ApplyAncientGearCastleAtkBoostForZone(struct DuelCard *zone)"
        )
        self.assertBefore(body, "Duel_FindFixedZone(", "IsAncientGearMonster(")
        self.assertBefore(body, "Duel_FindBackrowCard(fixedDuelist", "IsAncientGearMonster(")

    def test_morphtronic_radion_field_checks_precede_name_check(self):
        text = RADION.read_text(encoding="utf-8")
        body = function_body(
            text, "void ApplyMorphtronicRadionStatBoostToCardInfo(const struct DuelCard *zone)"
        )
        self.assertBefore(body, "FindFaceUpRadion(controller)", "IsMorphtronic(")
        self.assertBefore(body, "controller > DUEL_OPPONENT", "IsMorphtronic(")

    def test_gravekeepers_priestess_field_check_precedes_name_check(self):
        text = PRIESTESS.read_text(encoding="utf-8")
        body = function_body(
            text, "void ApplyGravekeepersPriestessStatBoostToCardInfo(const struct DuelCard *zone)"
        )
        self.assertBefore(body, "AnyFaceUpPriestess()", "Necrovalley_IsGravekeeperMonster(")

    def test_necroshade_gate_precedes_name_search_in_both_summon_checks(self):
        text = NECROSHADE.read_text(encoding="utf-8")
        for signature in (
            "u8 ElementalHeroNecroshade_CanNormalSummonWithoutTribute(u16 cardId)",
            "u8 ElementalHeroNecroshade_CanNormalSummonWithoutTributeForHandSlot(u8 handSlot, u16 cardId)",
        ):
            with self.subTest(signature=signature):
                body = function_body(text, signature)
                self.assertBefore(body, "gElementalHeroNecroshadeUsed || !NecroshadeInActiveGraveyard()", "QualifiesForNecroshadeSummon(")


if __name__ == "__main__":
    unittest.main()
