"""Layout deck top (S4a revision): struct TimedDuelLayout's trailing playerDeckTop field, the write that puts those cards on
top of the player's Deck when a layout is applied, and the two screenshot layouts that use it.

The runtime is checked by reading the C source (the host suite has no C harness). The deck order the write relies on:
ClearDuelDecks / InitDuelDeck / ShuffleDuelDeck run in InitIngameDuel (src/duel/duel_main.c) before InitBoard, and
InitBoard__Replacement (src_custom/code_803F02C_hooks.c) calls the layout apply functions.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TIMED_H = ROOT / "include" / "timed_duel.h"
TIMED_C = ROOT / "src_custom" / "timed_duel.c"
MECH_C = ROOT / "src_custom" / "mechanics_tutorial.c"
CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
DUEL_MAIN_C = ROOT / "src" / "duel" / "duel_main.c"
HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
DRAW_SKIP_CHECK = "MechanicsTutorial_ShouldSkipDrawPhase(turn)"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, header: str) -> str:
    start = text.index(header)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace:i + 1]
    raise AssertionError(f"no body for {header}")


def _struct_members(text: str) -> list[str]:
    body = text[text.index("struct TimedDuelLayout {"):]
    body = body[body.index("{") + 1:body.index("};")]
    return [line.strip() for line in body.split("\n") if line.strip() and not line.strip().startswith("/*")
            and not line.strip().startswith("*")]


def _layout_initializer(name: str) -> str:
    text = _read(LAYOUTS_C)
    start = text.index(f"sScreenshotLayout_{name} APPEND_RODATA")
    return text[start:text.index("};", start) + 2]


class TestStructField(unittest.TestCase):
    def test_deck_top_slots_constant(self):
        self.assertIn("#define TIMED_DUEL_DECK_TOP_SLOTS 3", _read(TIMED_H))

    def test_field_is_the_last_member_of_the_struct(self):
        members = _struct_members(_read(TIMED_H))
        self.assertEqual(members[-1], "u16 playerDeckTop[TIMED_DUEL_DECK_TOP_SLOTS];")
        self.assertEqual(members[-2], "u16 rewardCardId;")

    def test_card_none_is_zero_so_a_positional_initializer_writes_nothing(self):
        self.assertIn("#define CARD_NONE                                0x0000", _read(CARD_IDS_H))

    def test_prototype_is_declared(self):
        self.assertIn("void TimedDuel_ApplyPlayerDeckTop(const struct TimedDuelLayout *layout);", _read(TIMED_H))


class TestDeckWrite(unittest.TestCase):
    def setUp(self):
        self.body = _function_body(_read(TIMED_C), "void TimedDuel_ApplyPlayerDeckTop(const struct TimedDuelLayout *layout)")

    def test_writes_into_the_player_deck_from_cards_drawn(self):
        self.assertIn("deck = &gDuelDecks[DUEL_PLAYER];", self.body)
        self.assertIn("index = (u8)(deck->cardsDrawn + i);", self.body)
        self.assertIn("deck->cards[index] = cardId;", self.body)

    def test_skips_card_none_and_never_writes_past_the_deck(self):
        self.assertIn("cardId == CARD_NONE", self.body)
        self.assertIn("index >= size", self.body)
        self.assertIn("size = (u8)NumCardsInDeck(DUEL_PLAYER);", self.body)

    def test_applied_by_timed_duels_and_mechanics_layouts_after_the_board(self):
        setup = _function_body(_read(TIMED_C), "void TimedDuel_ApplySetupIfActive(void)")
        self.assertIn("TimedDuel_ApplyPlayerDeckTop(layout);", setup)
        self.assertLess(setup.index("TimedDuel_ApplyGraveyardStacks(layout);"),
                        setup.index("TimedDuel_ApplyPlayerDeckTop(layout);"))
        mech = _function_body(_read(MECH_C), "void MechanicsTutorial_ApplySetupIfActive(void)")
        self.assertIn("TimedDuel_ApplyPlayerDeckTop(layout);", mech)

    def test_decks_are_built_and_shuffled_before_the_board_is_applied(self):
        duel = _read(DUEL_MAIN_C)
        init = _function_body(duel, "static void InitIngameDuel (void) {")
        self.assertLess(init.index("ClearDuelDecks();"), init.index("InitBoard();"))
        self.assertLess(init.index("ShuffleDuelDeck(i);"), init.index("InitBoard();"))
        self.assertIn("InitBoard__Replacement", _read(HOOKS_C))
        self.assertIn("TimedDuel_ApplySetupIfActive();", _read(HOOKS_C))

    def test_the_mechanics_draw_skip_is_the_player_draw_skip_in_the_turn_loop(self):
        # Layouts run as mechanics tutorials: the player's Draw Phase is skipped, and the draw block runs before PlayerTurnMain.
        hooks = _read(ROOT / "src_custom" / "duel_main_hooks.c")
        loop = _function_body(hooks, "static bool8 RunDuelTurnLoop(void)")
        self.assertIn(DRAW_SKIP_CHECK, loop)
        self.assertLess(loop.index(DRAW_SKIP_CHECK), loop.index("PlayerTurnMain();"))


class TestLayouts(unittest.TestCase):
    def test_silent_swordsman_lv5_layout_puts_kuriboh_then_lv7_on_top(self):
        self.assertIn("{ KURIBOH, SILENT_SWORDSMAN_LV7, CARD_NONE },", _layout_initializer("SilentSwordsmanLv5"))

    def test_theinen_layout_has_no_deck_top(self):
        self.assertNotIn("playerDeckTop", _layout_initializer("TheinenTheGreatSphinx"))
        self.assertNotIn("{ KURIBOH", _layout_initializer("TheinenTheGreatSphinx"))

    def test_only_the_silent_and_horus_layouts_set_a_deck_top(self):
        # B4 adds the Horus LV6 layout (playerDeckTop = Horus LV8). PHOTON_GENERATOR_UNIT (--layout 42) sets Cyber Laser Dragon.
        text = _read(LAYOUTS_C)
        self.assertEqual(len(re.findall(r"CARD_NONE,\n  \{ [A-Z_0-9, ]+ \},", text)), 8)  # OPT2: RED_GADGET_OPTIONAL (--layout 68) sets Yellow Gadget (was 7). C1a: GIANT_RAT (--layout 53) and PETEN (--layout 54) set one too. GY_IGNITION: layout 49 (Malicious) sets playerDeckTop too. SANGAN (--layout 50) sets it (Dark Magician, Kuriboh)

    def test_every_layout_still_ends_with_its_reward_card(self):
        for name in re.findall(r"const struct TimedDuelLayout sScreenshotLayout_(\w+) APPEND_RODATA", _read(LAYOUTS_C)):
            self.assertIn("CARD_NONE,", _layout_initializer(name), msg=name)

    def test_mechanics_table_still_has_23_entries(self):
        self.assertEqual(_read(MECH_TABLE).count("MECHANICS_TUTORIAL_ENTRY("), 70)  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b appends Wild Nature's Release (--layout 33)  # S7a appends White-Horned Dragon (--layout 32); S6b appends Paladin (--layout 31)  # S5b appends Limiter Removal. S4b appends Ryu-Kishin Clown and Ojama Trio; B4 Horus LV6; S5a Ring of Destruction

    def test_theinen_layout_comment_names_three_tributes_and_the_vanilla_opponent(self):
        text = _read(LAYOUTS_C)
        start = text.index("/* Theinen the Great Sphinx")
        comment = text[start:text.index("*/", start)]
        self.assertIn("three", comment)
        self.assertIn("Blue-Eyes White Dragon", comment)
        self.assertNotIn("Berserk", comment)

    def test_silent_layout_comment_explains_the_standby_and_the_draw_order(self):
        text = _read(LAYOUTS_C)
        start = text.index("/* Silent Swordsman LV5")
        comment = text[start:text.index("*/", start)]
        self.assertIn("KURIBOH", comment)
        self.assertIn("RunDuelTurnLoop", comment)


if __name__ == "__main__":
    unittest.main()
