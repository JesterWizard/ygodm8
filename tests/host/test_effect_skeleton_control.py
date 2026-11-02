"""SK_TAKE_CONTROL and SK_SWAP_CONTROL, the shared control-change helpers, the End Phase return table, and the three
cards converted to these ops: Possessed Dark Soul, Invader of the Throne and Evil HERO Neos Lord.

The C runtime is not run on the host. These tests check the generator output and its rejections, the manifest and the
removed files, the op enum and the skeleton predicates, and the source text of the helpers and their call sites.
"""

from __future__ import annotations

import importlib.util
import json
import re
import sys
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
CONTROL_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_control.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
INIT_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
CREATURE_SWAP_C = ROOT / "src_custom" / "spell_effects" / "creature_swap.c"
EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
EFFECT_DATA_DOC = ROOT / "documentation" / "effect-data-system.md"

REMOVED_FILES = (
    ROOT / "src_custom" / "activated_effects" / "possessed_dark_soul.c",
    ROOT / "src_custom" / "activated_effects" / "invader_of_the_throne.c",
    ROOT / "src_custom" / "activated_effects" / "evil_hero_neos_lord.c",
    ROOT / "include" / "possessed_dark_soul.h",
    ROOT / "include" / "invader_of_the_throne.h",
)


def _load_generator():
    sys.path.insert(0, str(ROOT / "tools"))
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _entries(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


class ControlOpsGeneratorTests(unittest.TestCase):
    def test_default_take_renders_opp_one_permanent(self):
        text = GEN.render_scripts_table([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
                                          "steps": [{"op": "SK_TAKE_CONTROL"}]}], "test")
        self.assertIn("{ EFFECT_SCRIPT_SK_TAKE_CONTROL, EFFECT_WHO_OPP, 0, 1, EFFECT_TAKE_PERMANENT, 0 }", text)

    def test_take_all_until_end_of_turn_renders_count_all_and_the_return_value(self):
        text = GEN.render_scripts_table([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
                                          "steps": [{"op": "SK_TAKE_CONTROL", "count": "ALL",
                                                     "until": "END_OF_TURN"}]}], "test")
        self.assertIn("{ EFFECT_SCRIPT_SK_TAKE_CONTROL, EFFECT_WHO_OPP, 0, EFFECT_COUNT_ALL, EFFECT_TAKE_END_OF_TURN, 0 }",
                      text)

    def test_swap_self_renders_pick_bit_and_self_value(self):
        text = GEN.render_scripts_table([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
                                          "steps": [{"op": "SK_SWAP_CONTROL", "mine": "SELF", "pick": True}]}], "test")
        self.assertIn("{ EFFECT_SCRIPT_SK_SWAP_CONTROL, EFFECT_WHO_OPP, EFFECT_STEP_PICK, 0, EFFECT_SWAP_SELF, 0 }", text)

    def test_swap_pick_renders_swap_pick_value(self):
        text = GEN.render_scripts_table([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
                                          "steps": [{"op": "SK_SWAP_CONTROL", "mine": "PICK", "pick": True}]}], "test")
        self.assertIn("EFFECT_SWAP_PICK, 0 }", text)

    def test_mine_pick_without_pick_is_refused(self):
        entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "steps": [{"op": "SK_SWAP_CONTROL", "mine": "PICK"}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([entry], "test")
        self.assertIn("mine PICK needs pick true", str(ctx.exception))

    def test_take_is_refused_in_a_permanent_entry(self):
        entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
                 "steps": [{"op": "SK_TAKE_CONTROL"}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([entry], "test")
        self.assertIn("not allowed in a PERMANENT entry", str(ctx.exception))

    def test_both_ops_are_declared_last_and_in_the_skeleton_predicate(self):
        names = re.findall(r"\bEFFECT_SCRIPT_SK_[A-Z_]+\b", _read(EFFECT_SCRIPTS_H))
        assert_in_order(names, ["EFFECT_SCRIPT_SK_TAKE_CONTROL", "EFFECT_SCRIPT_SK_SWAP_CONTROL"])
        self.assertEqual(GEN.OP_ENUM["SK_TAKE_CONTROL"], "EFFECT_SCRIPT_SK_TAKE_CONTROL")
        self.assertEqual(GEN.OP_ENUM["SK_SWAP_CONTROL"], "EFFECT_SCRIPT_SK_SWAP_CONTROL")
        ops = _read(OPS_C)
        self.assertIn("op == EFFECT_SCRIPT_SK_TAKE_CONTROL", ops)
        self.assertIn("op == EFFECT_SCRIPT_SK_SWAP_CONTROL", ops)

    def test_manifest_table_has_the_three_converted_rows(self):
        table = _read(TABLE_INC)
        self.assertIn("EFFECT_SCRIPT_SK_TAKE_CONTROL, EFFECT_WHO_OPP, 0, EFFECT_COUNT_ALL, EFFECT_TAKE_PERMANENT", table)
        self.assertIn("EFFECT_SCRIPT_SK_TAKE_CONTROL, EFFECT_WHO_OPP, EFFECT_STEP_PICK, 1, EFFECT_TAKE_PERMANENT", table)
        self.assertIn("EFFECT_SCRIPT_SK_SWAP_CONTROL, EFFECT_WHO_OPP, EFFECT_STEP_PICK, 0, EFFECT_SWAP_SELF", table)


class ControlCardsManifestTests(unittest.TestCase):
    def test_possessed_dark_soul_is_an_ignition_that_tributes_then_takes(self):
        entries = _entries("POSSESSED_DARK_SOUL")
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["trigger"], "IGNITION")
        self.assertIs(entries[0]["opt"], False)
        self.assertEqual([s["op"] for s in entries[0]["steps"]], ["SK_SEND_SELF_TO_GY", "SK_TAKE_CONTROL"])
        self.assertEqual(entries[0]["steps"][1]["filter"], {"card_kind": "MONSTER", "level_max": 3})

    def test_invader_of_the_throne_is_a_flip_swap_with_a_picked_monster(self):
        entries = _entries("INVADER_OF_THE_THRONE")
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["trigger"], "ON_FLIP")
        self.assertEqual(entries[0]["steps"], [{"op": "SK_SWAP_CONTROL", "mine": "SELF", "pick": True}])

    def test_neos_lord_takes_one_on_special_summon_once_per_turn(self):
        entries = _entries("EVIL_HERO_NEOS_LORD")
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["trigger"], "ON_SUMMON")
        self.assertEqual(entries[0]["summon_mode"], "SPECIAL")
        self.assertIs(entries[0]["opt"], True)
        self.assertEqual(entries[0]["steps"], [{"op": "SK_TAKE_CONTROL", "who": "OPP", "count": 1, "pick": True,
                                                "until": "PERMANENT"}])

    def test_the_three_cards_have_notes_and_no_monster_effect(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in ("POSSESSED_DARK_SOUL", "INVADER_OF_THE_THRONE", "EVIL_HERO_NEOS_LORD"):
            self.assertIn(card, notes)
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for card in ("POSSESSED_DARK_SOUL", "INVADER_OF_THE_THRONE", "EVIL_HERO_NEOS_LORD"):
            self.assertEqual(cards[card]["monsterEffect"], 0, card)
            self.assertNotIn("effect_usage", cards[card], card)

    def test_neos_lord_popup_text_is_the_approved_summon_effect(self):
        card = next(c for c in json.loads(_read(CARD_MANIFEST))["cards"] if c["card_const"] == "EVIL_HERO_NEOS_LORD")
        self.assertEqual(card["effect_texts"]["popup_2"],
                         "If this card is Special Summoned: You can target 1 face-up monster your opponent controls; "
                         "take control of it.")
        self.assertNotIn("sent to your opponent's GY", card["description"]["pages"])

    def test_legacy_files_are_removed(self):
        for path in REMOVED_FILES:
            self.assertFalse(path.exists(), str(path))

    def test_legacy_wiring_is_removed(self):
        names = ("TryEvilHeroNeosLordOnMonsterPlacement", "ActivateEVIL_HERO_NEOS_LORDEffect",
                 "CanActivatePossessedDarkSoul", "ActivatePossessedDarkSoulEffect",
                 "CanActivateInvaderOfTheThrone", "ActivateInvaderOfTheThroneEffect",
                 "DUEL_CURSOR_INVADER_OF_THE_THRONE_TARGET", "MONSTER_EFFECT_POSSESSED_DARK_SOUL",
                 "MONSTER_EFFECT_INVADER_OF_THE_THRONE")
        for path in (ROOT / "src_custom" / "monster_effect_hooks.c", ROOT / "src_custom" / "on_summon_hooks.c",
                     ROOT / "src_custom" / "code_8043EF4_hooks.c",
                     ROOT / "src_custom" / "card_passives" / "chaos_command_magician.c"):
            text = _read(path)
            for name in names:
                self.assertNotIn(name, text, f"{name} in {path.name}")

    def test_tally_drops_the_three_rows_and_the_total_is_878(self):
        tally = _read(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        for name in ("Possessed Dark Soul", "Invader of the Throne", "Evil HERO Neos Lord"):
            self.assertNotIn(f"| `activated_effects` | `{name}`", tally)


class ControlHelpersSourceTests(unittest.TestCase):
    def test_take_and_swap_helpers_are_declared_and_defined(self):
        self.assertIn("struct DuelCard *Duel_TakeControlZone(struct DuelCard *src, u8 newTurnDuelist);", _read(DUEL_HELPERS_H))
        self.assertIn("void Duel_SwapControlZones(struct DuelCard *zoneA, struct DuelCard *zoneB);", _read(DUEL_HELPERS_H))
        text = _read(DUEL_HELPERS_C)
        take = text[text.index("struct DuelCard *Duel_TakeControlZone("):]
        take = take[:take.index("\n}\n") + 3]
        self.assertIn("CopyCard(dst, src);", take)
        self.assertLess(take.index("EffectEvent_ClearZoneNoSend(src);"), take.index("Duel_NotifyMonsterControlSwitched(cardId, newFixedRow);"))
        self.assertIn("dst->willChangeSides = FALSE;", take)
        self.assertIn("if (!gAiSimInBatch)\n    Duel_RefreshMonsterStatOverlays();", take)
        self.assertIn("return NULL;", take)

    def test_creature_swap_uses_the_shared_swap_and_has_no_static_copy(self):
        text = _read(CREATURE_SWAP_C)
        self.assertIn("Duel_SwapControlZones(playerZone, oppZone);", text)
        self.assertNotIn("static void SwapMonsterZones", text)

    def test_control_switch_flags_and_slot_count(self):
        ops = _read(OPS_C)
        self.assertIn("#define SK_FLAG_CONTROL_SWITCHABLE 0x10", ops)
        self.assertIn("IsImmuneToControlSwitch(cardId)", ops)
        skeleton = _read(SKELETON_H)
        self.assertIn("#define EFFECT_CONTROL_RETURN_SLOTS 4", skeleton)
        self.assertIn("#define EFFECT_TAKE_END_OF_TURN 1", skeleton)

    def test_return_table_is_drained_at_the_turn_boundary_and_reset_at_init(self):
        turn = _read(TURN_HOOKS_C)
        self.assertIn("EffectSkeleton_RunControlReturns();", turn)
        self.assertLess(turn.index("EffectSkeleton_RunDelayedDestroys();"), turn.index("EffectSkeleton_RunControlReturns();"))
        self.assertIn("EffectSkeleton_ResetControlReturns();", _read(INIT_HOOKS_C))

    def test_return_table_slots_are_in_ewram(self):
        ram = _read(EWRAM_S)
        for name in ("gEffectControlReturnIds", "gEffectControlReturnCells", "gEffectControlReturnOwners"):
            self.assertIn(f"_kernel_malloc_ewram_array {name}", ram)

    def test_return_file_sends_a_full_row_to_the_graveyard(self):
        text = _read(CONTROL_C)
        self.assertIn("Duel_TakeControlZone(zone, ownerTurn) == NULL", text)
        self.assertIn("ClearZoneAndSendMonToGraveyard(zone, ownerTurn);", text)
        self.assertIn("gEffectControlReturnIds[slot] = CARD_NONE;", text)

    def test_doc_describes_the_control_ops(self):
        doc = _read(EFFECT_DATA_DOC)
        self.assertIn("### Control change", doc)
        self.assertIn("SK_TAKE_CONTROL", doc)
        self.assertIn("SK_SWAP_CONTROL", doc)


if __name__ == "__main__":
    unittest.main()
