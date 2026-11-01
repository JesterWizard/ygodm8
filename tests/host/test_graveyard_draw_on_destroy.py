#!/usr/bin/env python3
"""The legacy graveyard draw (Sangan, Witch of the Black Forest) is gone; the battle-finish defer for the other cards stays.

Sangan and Witch of the Black Forest now run from ON_SENT_TO_GY skeleton entries (tests/host/test_sangan_witch_sent_to_gy.py).
This file keeps the source-level checks that the legacy pending-draw path is removed and that the battle-finish wiring the
other graveyard cards use (Elemental HERO Flash, Peten, Giant Rat, Elemental HERO Core, Yubel) is still there.
"""

import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GRAVEYARD_DRAW_C = ROOT / "src_custom/activated_effects/graveyard_draw_on_destroy.c"
GRAVEYARD_H = ROOT / "include/graveyard_effects.h"
PERMANENT_HOOKS_C = ROOT / "src_custom/permanent_effect_hooks.c"
BATTLE_HOOKS_C = ROOT / "src_custom/battle_damage_hooks.c"
ATTACK_HOOKS_C = ROOT / "src_custom/code_8043EF4_hooks.c"
GFX_HOOKS_C = ROOT / "src_custom/code_8041C94_hooks.c"

REMOVED_NAMES = (
    "CardTriggersDrawOnFieldDestroy",
    "ShouldActivateGraveyardDrawOnDestroy",
    "ActivateGraveyardDrawOnDestroy",
    "ResolvePendingGraveyardDrawOnDestroy",
    "SANGAN",
    "WITCH_OF_THE_BLACK_FOREST",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


class SanganWitchLegacyDrawRemovedTests(unittest.TestCase):
    def test_legacy_draw_functions_and_card_ids_are_gone(self):
        for path in (GRAVEYARD_DRAW_C, GRAVEYARD_H):
            text = _read(path)
            for name in REMOVED_NAMES:
                self.assertNotIn(name, text, f"{name} still in {path.name}")

    def test_override_rows_for_sangan_and_witch_are_gone(self):
        text = _read(PERMANENT_HOOKS_C)
        self.assertNotIn(".cardId = SANGAN", text)
        self.assertNotIn(".cardId = WITCH_OF_THE_BLACK_FOREST", text)
        self.assertNotIn("ResolvePendingGraveyardDrawOnDestroy", text)

    def test_battle_defer_list_keeps_the_other_cards(self):
        text = _read(GRAVEYARD_DRAW_C)
        start = text.index("u8 CardDefersGraveyardEffectUntilBattleFinish(u16 cardId)")
        body = text[start:text.index("}", start)]
        for card in ("ELEMENTAL_HERO_FLASH", "ELEMENTAL_HERO_CORE", "YUBEL"):
            self.assertIn(card, body)
        # C1a: Giant Rat and Peten now run from skeleton entries, so the defer no longer lists them
        for card in ("PETEN_THE_DARK_CLOWN", "GIANT_RAT", "SANGAN", "WITCH_OF_THE_BLACK_FOREST"):
            self.assertNotIn(card, body)

    def test_battle_finish_wiring_still_present(self):
        battle = _read(BATTLE_HOOKS_C)
        attack = _read(ATTACK_HOOKS_C)
        gfx = _read(GFX_HOOKS_C)
        self.assertIn("CardDefersGraveyardEffectUntilBattleFinish", battle)
        self.assertIn("FinishGraveyardDrawBattleResolve", attack)
        self.assertIn("FinishGraveyardDrawBattleResolve", gfx)
        self.assertIn("FinishGraveyardDrawBattleResolve", _read(GRAVEYARD_H))


if __name__ == "__main__":
    unittest.main()
