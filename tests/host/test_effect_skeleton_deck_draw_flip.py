"""Skeleton entries for return-to-Deck, draw to a hand size, ATK gain from DEF with an End Phase destroy, the
ON_FLIP trigger, and backrow targets for SK_RETURN_TO_HAND.

Pilots: Trap Dustshoot (SK_RETURN_TO_DECK, SK_REQUIRE opp_hand_min), Mirage of Nightmare (ON_END_PHASE, SK_DRAW to_hand_size),
Wild Nature's Release (SK_ATK_SCALE ADD_DEF, pick, destroy_at_end_phase) and Tornado Bird (ON_FLIP, SK_RETURN_TO_HAND
SPELL_TRAP). The file checks the manifest, the generated registry rows, the new enum values, the event reservation, the
emit sites of the flip event, that the bespoke files are gone, and the generator's own checks.
"""

from __future__ import annotations

import importlib.util
import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
DELAYED_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_delayed.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SRC_CUSTOM = ROOT / "src_custom"

# Card -> (trigger, number of registry rows, the registry (code, condition) of each row).
PILOTS = {
    "TRAP_DUSTSHOOT": ("TRAP_ON_OPP_TURN_START", [("EFFECT_EVENT_ON_TURN_STANDBY", "EffectCond_SkelTrapOppTurnStart")]),
    "MIRAGE_OF_NIGHTMARE": ("ON_END_PHASE", [("EFFECT_EVENT_ON_TURN_STANDBY", "EffectCond_SkelEndPhase")]),
    "WILD_NATURES_RELEASE": ("ACTIVATE", [("EFFECT_CODE_ACTIVATE", "EffectCond_SkeletonGate")]),
    "TORNADO_BIRD": ("ON_FLIP", [("EFFECT_EVENT_ON_FLIP", "EffectCond_SkelSelfFlipped")]),
}

# The popup text each pilot prints (card data popup_1), which must match the manifest's new text.
POPUP_TEXT = {
    "TRAP_DUSTSHOOT": "At the start of your opponent's turn, if they have 4 or more cards in hand: return 1 Monster Card from "
                      "their hand to their Deck.",
    "MIRAGE_OF_NIGHTMARE": "Once per turn, during your opponent's Standby Phase: Draw cards until you have 4 cards in your hand.",
    "WILD_NATURES_RELEASE": "Target 1 face-up Beast or Beast-Warrior you control: It gains ATK equal to its DEF; destroy it "
                            "during the End Phase.",
    "TORNADO_BIRD": "FLIP: Return 2 Spell or Trap Cards on the field to their owners' hands.",
}

REMOVED_FILES = [
    SRC_CUSTOM / "trap_effects" / "trap_dustshoot.c",
    SRC_CUSTOM / "activated_effects" / "tornado_bird.c",
]


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _enum_names(text: str, enum_name: str) -> list[str]:
    body = re.search(r"enum\s+" + enum_name + r"\s*\{(.*?)\};", text, re.S)
    if body is None:
        raise AssertionError(f"enum {enum_name} not found")
    body = re.sub(r"/\*.*?\*/", "", body.group(1), flags=re.S)
    return [m.group(1) for m in re.finditer(r"^\s*([A-Z_][A-Z0-9_]*)", body, re.M)]


class ManifestEntryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
        cls.scripts = cls.manifest["scripts"]

    def entries(self, card):
        return [s for s in self.scripts if s.get("cardId") == card]

    def test_each_pilot_has_exactly_one_entry_with_its_trigger(self):
        for card, (trigger, _) in PILOTS.items():
            found = self.entries(card)
            self.assertEqual(len(found), 1, msg=card)
            self.assertEqual(found[0]["trigger"], trigger, msg=card)

    def test_wild_natures_release_is_an_add_def_pick_with_end_phase_destroy(self):
        step = self.entries("WILD_NATURES_RELEASE")[0]["steps"][0]
        self.assertEqual(step["op"], "SK_ATK_SCALE")
        self.assertEqual(step["factor"], "ADD_DEF")
        self.assertTrue(step["pick"])
        self.assertTrue(step["destroy_at_end_phase"])
        self.assertEqual(step["count"], 1)
        self.assertEqual(step["filter"]["types"], ["BEAST", "BEAST_WARRIOR"])

    def test_mirage_draws_to_four_only_when_the_hand_is_small(self):
        steps = self.entries("MIRAGE_OF_NIGHTMARE")[0]["steps"]
        self.assertEqual([s["op"] for s in steps], ["SK_REQUIRE", "SK_DRAW"])
        self.assertEqual(steps[0]["hand_max"], 3)
        self.assertEqual(steps[1]["to_hand_size"], 4)
        self.assertTrue(self.entries("MIRAGE_OF_NIGHTMARE")[0]["opt"])

    def test_dustshoot_gates_on_the_opponent_hand_and_returns_a_monster(self):
        steps = self.entries("TRAP_DUSTSHOOT")[0]["steps"]
        self.assertEqual(steps[0], {"op": "SK_REQUIRE", "opp_hand_min": 4})
        self.assertEqual(steps[1]["op"], "SK_RETURN_TO_DECK")
        self.assertEqual(steps[1]["who"], "OPP")
        self.assertEqual(steps[1]["zone"], "HAND")
        self.assertEqual(steps[1]["filter"], {"card_kind": "MONSTER"})

    def test_tornado_bird_takes_two_backrow_picks(self):
        steps = self.entries("TORNADO_BIRD")[0]["steps"]
        self.assertEqual([s["op"] for s in steps], ["SK_RETURN_TO_HAND", "SK_RETURN_TO_HAND"])
        for step in steps:
            self.assertEqual((step["zone"], step["count"], step["pick"]), ("SPELL_TRAP", 1, True))


class GeneratedRowTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
        cls.rows, _ = GEN.build_registry_rows(cls.manifest)

    def test_each_pilot_row_has_its_event_and_guard(self):
        for card, (_, want) in PILOTS.items():
            got = [(r.code, r.condition) for r in self.rows if r.card == card]
            self.assertEqual(got, want, msg=card)

    def test_mirage_end_phase_row_is_opt_and_not_per_copy_twice(self):
        # ON_END_PHASE rows are per copy by design; the OPT mark is per entry.
        row = next(r for r in self.rows if r.card == "MIRAGE_OF_NIGHTMARE")
        self.assertIn("EFFECT_FLAG_OPT", row.flags)
        self.assertIn("EFFECT_FLAG_PER_COPY", row.flags)

    def test_flip_row_is_a_trigger_without_per_copy(self):
        row = next(r for r in self.rows if r.card == "TORNADO_BIRD")
        self.assertNotIn("EFFECT_FLAG_PER_COPY", row.flags)
        self.assertNotIn("EFFECT_FLAG_OPT", row.flags)

    def test_generator_output_is_current(self):
        self.assertEqual(GEN.render_registry(MANIFEST),
                         (ROOT / "src_custom" / "generated" / "effect_registry.inc").read_text(encoding="utf-8"))


class EnumAndReservationTests(unittest.TestCase):
    def test_new_values_are_appended_not_inserted(self):
        events = [e for e in _enum_names(EFFECT_EVENTS_H.read_text(encoding="utf-8"), "EffectEventId")
                  if e != "EFFECT_EVENT_COUNT"]
        self.assertEqual(events[-2:], ["EFFECT_EVENT_ON_ATTACKED", "EFFECT_EVENT_ON_FLIP"])
        self.assertEqual(len(events), 16)

        atk = _enum_names(EFFECT_SKELETON_H.read_text(encoding="utf-8"), "EffectAtkFactor")
        self.assertEqual(atk, ["EFFECT_ATK_DOUBLE", "EFFECT_ATK_HALF", "EFFECT_ATK_ZERO", "EFFECT_ATK_ADD_DEF"])

        ops = _enum_names(EFFECT_SCRIPTS_H.read_text(encoding="utf-8"), "EffectScriptStepOp")
        self.assertEqual(ops[-5], "EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE")
        self.assertEqual(ops[-4:-2], ["EFFECT_SCRIPT_SK_TAKE_CONTROL", "EFFECT_SCRIPT_SK_SWAP_CONTROL"])  # SDP1 appends SK_SKIP_DRAW_PHASE (last); SK_EQUIP is second to last
        self.assertEqual(ops[-7], "EFFECT_SCRIPT_SK_FUSION_SUMMON")  # B1 appends SK_FUSION_SUMMON: now second to last
        self.assertEqual(ops[-8], "EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT")  # appended after SK_RETURN_TO_DECK (B2: now third to last)
        self.assertEqual(ops[-10], "EFFECT_SCRIPT_SK_COIN")  # B2 appends SK_EQUIP: COIN moves one place further from the end

    def test_event_handler_reservation_covers_every_event(self):
        ram = RAM_MAP.read_text(encoding="utf-8")
        self.assertRegex(ram, r"gEffectEventHandlers, 0x800\b")
        self.assertRegex(ram, r"gEffectEventHandlerCounts, 16\b")

    def test_registry_event_start_table_covers_the_new_event(self):
        registry = (ROOT / "src_custom" / "generated" / "effect_registry.inc").read_text(encoding="utf-8")
        self.assertIn("EFFECT_EVENT_ON_FLIP", registry)


class EmitSiteTests(unittest.TestCase):
    """Every site that turns a Set monster face-up emits ON_FLIP once. The flip helpers are the only writers of the event."""

    def test_flip_sites_use_the_flip_emitter(self):
        sites = {
            "monster_effect_hooks.c": "EffectEvent_EmitFlipped(zone, wasSet);",
            "code_8043EF4_hooks.c": "EffectEvent_FlipFaceUp(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);",
            "ai_attack_hooks.c": "EffectEvent_FlipFaceUp(defender);",
            "call_of_the_haunted_hooks.c": "EffectEvent_FlipFaceUp(defender);",
            "draining_shield_hooks.c": "EffectEvent_FlipFaceUp(defender);",
        }
        for name, needle in sites.items():
            text = next(SRC_CUSTOM.rglob(name)).read_text(encoding="utf-8")
            self.assertIn(needle, text, msg=name)

    def test_flip_helper_only_emits_for_a_set_monster(self):
        text = next(SRC_CUSTOM.rglob("effect_events.c")).read_text(encoding="utf-8")
        body = re.search(r"void EffectEvent_FlipFaceUp\(struct DuelCard \*zone\)\n\{(.*?)\n\}", text, re.S)
        self.assertIsNotNone(body)
        self.assertIn("zone->isDefending != 0 && zone->isFaceUp == 0", body.group(1))
        self.assertIn("EffectEvent_EmitFlipped(zone, wasSet);", body.group(1))


def _function_body(text: str, header: str) -> str:
    start = text.index(header)
    return text[start:text.index("\n}\n", start) + 3]


class AttackerFlipSiteTests(unittest.TestCase):
    """A Set attacker (Defense Position, face-down) is flipped face-up when it declares an attack, and ON_FLIP is emitted once
    for it, after it is face-up attack position. The wasSet test reads isDefending and isFaceUp before the writes, so an
    attack-position monster (isFaceUp 0 until the End Phase, isDefending 0) is not a flip."""

    @classmethod
    def setUpClass(cls):
        cls.hooks = next(SRC_CUSTOM.rglob("code_8043EF4_hooks.c")).read_text(encoding="utf-8")
        cls.ai = next(SRC_CUSTOM.rglob("ai_attack_hooks.c")).read_text(encoding="utf-8")

    def _check_human(self, header, zone):
        body = _function_body(self.hooks, header)
        # The Set state is snapshotted when the monster menu opens (the Attack preview clears isDefending before this runs).
        want = "attackerWasSet = gMonsterMenuWasSet;"
        flip = (f"gFixedZones[gDuelCursor.{zone}Y][gDuelCursor.{zone}X]->isDefending = 0;")
        emit = (f"EffectEvent_EmitFlipped(gFixedZones[gDuelCursor.{zone}Y][gDuelCursor.{zone}X], attackerWasSet);")
        for needle in (want, flip, emit):
            self.assertEqual(body.count(needle), 1, msg=needle)
        self.assertLess(body.index(want), body.index(flip))
        locked = body.index(f"gFixedZones[gDuelCursor.{zone}Y][gDuelCursor.{zone}X]->isLocked = 1;", body.index(flip))
        self.assertLess(body.index(flip), locked)
        self.assertLess(locked, body.index(emit))
        self.assertIn("u8 attackerWasSet = FALSE;", body)

    def test_human_direct_attack_emits_after_the_face_up_writes(self):
        self._check_human("void sub_8044570__Replacement(void)", "current")

    def test_human_monster_attack_emits_for_the_dest_attacker(self):
        self._check_human("void TryAttackWithMonster__Replacement(void)", "dest")

    def test_ai_direct_attack_emits_after_prepare(self):
        body = _function_body(self.ai, "static void AiAttackDirect(struct DuelCard *attacker) {")
        self.assertLess(body.index("attackerWasSet = attacker->isDefending && !attacker->isFaceUp;"),
                        body.index("AiPrepareAttacker(attacker);"))
        self.assertLess(body.index("AiPrepareAttacker(attacker);"),
                        body.index("EffectEvent_EmitFlipped(attacker, attackerWasSet);"))

    def test_ai_monster_attack_emits_after_prepare(self):
        body = _function_body(self.ai, "static void AiAttackMonster(struct DuelCard *attacker, struct DuelCard *defender) {")
        self.assertLess(body.index("attackerWasSet = attacker->isDefending && !attacker->isFaceUp;"),
                        body.index("AiPrepareAttacker(attacker);"))
        self.assertLess(body.index("AiPrepareAttacker(attacker);"),
                        body.index("EffectEvent_EmitFlipped(attacker, attackerWasSet);"))

    def test_ai_trap_negated_attack_emits_after_the_trap_resolves(self):
        body = _function_body(self.ai, "static u8 AiTryActivateTrapOnAttack(struct DuelCard *attacker, struct DuelCard *defender)")
        self.assertLess(body.index("attackerWasSet = attacker->isDefending && !attacker->isFaceUp;"),
                        body.index("attacker->isFaceUp = TRUE;"))
        self.assertLess(body.index("ActivateTrapEffect(0);"), body.index("EffectEvent_EmitFlipped(attacker, attackerWasSet);"))

    def test_attack_position_monsters_are_not_marked_as_flipped(self):
        # The flip test reads both fields: an attack-position summon has isDefending 0, so wasSet is FALSE.
        for text in (self.hooks, self.ai):
            self.assertNotIn("attackerWasSet = attacker->isFaceUp", text)
            self.assertNotIn("attackerWasSet = 1;", text)


class MenuSetSnapshotTests(unittest.TestCase):
    """The monster action menu's Attack preview clears isDefending before the attack hooks run. The Set state is therefore
    snapshotted when the menu opens (gMonsterMenuWasSet, before the preview), and both human attack hooks read the snapshot.
    Without it a face-down Tornado Bird that attacks from the menu never emits ON_FLIP."""

    def test_snapshot_is_taken_before_the_attack_preview(self):
        text = next(SRC_CUSTOM.rglob("monster_action_menu_hooks.c")).read_text(encoding="utf-8")
        body = _function_body(text, "unsigned HandlePlayerMonsterAction__Replacement(void)")
        snap = body.index("gMonsterMenuWasSet = menuZone->isDefending && !menuZone->isFaceUp;")
        preview = body.index("isDefending = 0;\n      sub_80574A8(gDuelCursor.currentX, gDuelCursor.currentY);")
        self.assertLess(snap, preview)
        self.assertEqual(body.count("gMonsterMenuWasSet = "), 1)

    def test_snapshot_symbol_is_in_the_ram_map(self):
        self.assertEqual(RAM_MAP.read_text(encoding="utf-8").count("_kernel_malloc_ewram gMonsterMenuWasSet, 1"), 1)

    def test_attack_hooks_read_the_snapshot(self):
        hooks = next(SRC_CUSTOM.rglob("code_8043EF4_hooks.c")).read_text(encoding="utf-8")
        self.assertEqual(hooks.count("attackerWasSet = gMonsterMenuWasSet;"), 2)
        self.assertNotIn("attackerWasSet = gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->isDefending", hooks)
        self.assertNotIn("attackerWasSet = gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending", hooks)


class RemovedWiringTests(unittest.TestCase):
    def test_bespoke_files_are_gone(self):
        for path in REMOVED_FILES:
            self.assertFalse(path.exists(), msg=str(path))

    def test_no_legacy_references_remain(self):
        for name in ("TryApplyMirageOfNightmareStandby", "ActivateTORNADO_BIRDEffect", "CanActivateTORNADO_BIRD",
                     "EffectTRAP_DUSTSHOOT", "TRAP_DUSTSHOOT"):
            for path in SRC_CUSTOM.rglob("*.[ch]"):
                if "generated" in path.parts or "debug" in path.parts:
                    continue
                self.assertNotIn(name, path.read_text(encoding="utf-8"), msg=f"{name} in {path}")

    def test_mirage_c_keeps_only_the_activation(self):
        text = (SRC_CUSTOM / "spell_effects" / "mirage_of_nightmare.c").read_text(encoding="utf-8")
        self.assertIn("EffectMIRAGE_OF_NIGHTMARE", text)
        self.assertNotIn("Duel_DrawCardsUntilHandSize", text)
        self.assertNotIn("effectUsedThisTurn", text)

    def test_delayed_destroy_records_one_zone(self):
        text = DELAYED_C.read_text(encoding="utf-8")
        self.assertIn("u8 EffectSkeleton_RecordDelayedDestroyZone(const struct DuelCard *zone)", text)

    def test_return_to_deck_keeps_the_deck_size(self):
        text = OPS_C.read_text(encoding="utf-8")
        self.assertIn("static void PutCardOnTopOfDeck(u8 turnDuelist, u16 cardId)", text)
        self.assertIn("Duel_ShuffleDeckFromDrawn(turnDuelist);", text)


class CardTextTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cards = {c["card_const"]: c for c in json.loads(CARD_MANIFEST.read_text(encoding="utf-8"))["cards"]}

    def test_popup_text_is_the_new_effect_text(self):
        for card, text in POPUP_TEXT.items():
            self.assertEqual(self.cards[card]["effect_texts"]["popup_1"], text, msg=card)

    def test_dropped_discard_drawback_is_gone_from_mirage(self):
        pages = self.cards["MIRAGE_OF_NIGHTMARE"]["description"]["pages"]
        self.assertNotIn("discard", pages.lower())


class GeneratorChecksTests(unittest.TestCase):
    def test_skeleton_sample_check_passes(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=ROOT,
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("deck, draw and flip checks ok", result.stdout)


if __name__ == "__main__":
    unittest.main()
