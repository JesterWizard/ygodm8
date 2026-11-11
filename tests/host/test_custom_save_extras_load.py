#!/usr/bin/env python3
"""The custom flash extras (player decks, shiny zones, save-anywhere, timed duels,
Millennium items, debug settings) must load on Continue from the primary slot.

They were once no-op'd with `#if 0` for a MyBoy crash bisect and never re-enabled,
so Continue left them empty and the next save wrote the empty RAM over the saved
data. Checked in libmgba: marker bytes poked before a bed save survive Continue and
a second save only with the loader enabled.
"""

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SAVE_HOOKS = ROOT / "src_custom" / "code_800AC64_hooks.c"
TITLE_HOOKS = ROOT / "src_custom" / "title_screen_hooks.c"

PRIMARY_LOADERS = (
    "ShinyZones_LoadFlagsFromFlashPrimary",
    "PlayerDecks_OnSaveSlotRead",
    "DebugDeckSwap_LoadFromFlashPrimary",
    "DebugAiMode_LoadFromFlashPrimary",
    "DebugRuleset_LoadFromFlashPrimary",
    "MenuCursor_LoadFromFlashPrimary",
    "DebugSaveAnywhere_LoadFromFlashPrimary",
    "TimedDuel_LoadFromFlashPrimary",
    "MillenniumItems_LoadFromFlashPrimary",
)


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    open_brace = text.index("{", start)
    depth = 0
    for i in range(open_brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[open_brace + 1:i]
    raise AssertionError(f"unterminated body for {signature}")


class CustomSaveExtrasLoadTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.save_hooks = strip_comments(SAVE_HOOKS.read_text(encoding="utf-8"))
        cls.title_hooks = strip_comments(TITLE_HOOKS.read_text(encoding="utf-8"))

    def test_primary_loader_calls_every_extra(self):
        body = function_body(self.save_hooks, "void LoadCustomSaveExtrasFromFlashPrimary(void)")
        self.assertNotRegex(body, r"#\s*if\s+0", "the extras loader must not be compiled out")
        for loader in PRIMARY_LOADERS:
            self.assertIn(f"{loader}();", body, f"{loader} missing from the primary extras load")

    def test_continue_marks_extras_pending(self):
        body = function_body(self.title_hooks, "void TitleScreenMain__Replacement(void)")
        before_menu, after_menu = body.split("GameMenuMain();")
        self.assertIn("gLoadCustomSaveExtrasPending = TRUE;", before_menu,
                      "Continue must mark the extras pending before the Game Menu (a Trade can save there)")
        self.assertNotIn("gLoadCustomSaveExtrasPending = FALSE;", after_menu,
                         "the Continue path must not clear the pending load after the Game Menu")

    def test_save_loads_pending_extras_first(self):
        body = function_body(self.save_hooks, "void SaveGame__Replacement(void)")
        load = body.find("LoadCustomSaveExtrasFromFlashPrimaryIfPending();")
        self.assertGreaterEqual(load, 0, "SaveGame must load pending extras before writing them")
        self.assertLess(load, body.find("sub_800AD84();"), "the load must run before the primary write")


if __name__ == "__main__":
    unittest.main()
