"""Skeleton trap events (S1b): TRAP_ON_* triggers, the battle events, and the three pilot traps.

The generator is run in-memory for the shapes (rejections, rows, flags) and the manifest is read for the pilots. The C
side is checked by reading the source: the new events are emitted at the battle sites, the guards exist and read the
turn rows, the resolve path flips a Set trap, and the legacy Robbin Goblin and Attack Guidance Armor bodies are gone.
The C runtime is not run on the host.
"""

from __future__ import annotations

import importlib.util
import json
import re
import subprocess
import sys
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
BATTLE_HOOKS_C = ROOT / "src_custom" / "battle_damage_hooks.c"
CONTINUOUS_TURN_C = ROOT / "src_custom" / "continuous_trap_turn_start.c"
DUEL_MAIN_HOOKS_C = ROOT / "src_custom" / "duel_main_hooks.c"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
TRAP_EFFECTS_DIR = ROOT / "src_custom" / "trap_effects"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"

TRAP_EVENT_TRIGGERS = (
    "TRAP_ON_OPP_TURN_START",
    "TRAP_ON_MY_STANDBY",
    "TRAP_ON_OPP_SPELL",
    "TRAP_ON_BATTLE_DAMAGE_DEALT",
    "TRAP_ON_DIRECT_DAMAGE_TAKEN",
    "TRAP_ON_DAMAGE_TAKEN",
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _trap(card: str, trigger: str, steps, **fields):
    entry = {"cardId": card, "kind": "TRAP", "trigger": trigger, "steps": steps}
    entry.update(fields)
    return entry


def _rows(entry):
    rows, _ = GEN.build_registry_rows({"scripts": [entry], "effects": []})
    return rows


def _manifest_scripts(card: str):
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s.get("cardId") == card]


class TestTrapEventSpecs(unittest.TestCase):
    def test_every_trap_event_is_a_trap_trigger_with_a_guard(self):
        for trigger in TRAP_EVENT_TRIGGERS:
            spec = GEN.TRIGGER_SPECS[trigger]
            self.assertEqual(spec.kind_rule, "TRAP", trigger)
            self.assertTrue(spec.condition.startswith("EffectCond_SkelTrap"), trigger)
            self.assertIn(trigger, GEN.TRAP_EVENT_TRIGGERS)
            self.assertIn(trigger, GEN.PER_COPY_TRIGGERS, trigger)
            self.assertIn(trigger, GEN.STAYS_ON_FIELD_TRIGGERS, trigger)

    def test_the_guards_are_declared_in_the_header_and_defined_in_the_trigger_file(self):
        header = _read(EFFECT_SKELETON_H)
        source = _read(TRIGGERS_C)
        for trigger in TRAP_EVENT_TRIGGERS:
            cond = GEN.TRIGGER_SPECS[trigger].condition
            self.assertIn(f"u8 {cond}(struct EffectCtx *ctx);", header, cond)
            self.assertIn(f"u8 {cond}(struct EffectCtx *ctx)\n", source, cond)

    def test_event_codes_and_rows(self):
        expect = {
            "TRAP_ON_OPP_TURN_START": ["EFFECT_EVENT_ON_TURN_STANDBY"],
            "TRAP_ON_MY_STANDBY": ["EFFECT_EVENT_ON_TURN_STANDBY"],
            "TRAP_ON_OPP_SPELL": ["EFFECT_EVENT_ON_CARD_ACTIVATE"],
            "TRAP_ON_BATTLE_DAMAGE_DEALT": ["EFFECT_EVENT_ON_BATTLE_DAMAGE"],
            "TRAP_ON_DIRECT_DAMAGE_TAKEN": ["EFFECT_EVENT_ON_BATTLE_DAMAGE"],
            "TRAP_ON_DAMAGE_TAKEN": ["EFFECT_EVENT_ON_BATTLE_DAMAGE", "EFFECT_EVENT_ON_LP_LOSS"],
        }
        for trigger, codes in expect.items():
            stays = trigger == "TRAP_ON_MY_STANDBY"
            rows = _rows(_trap("ROBBIN_GOBLIN", trigger, [{"op": "SK_DRAW", "who": "SELF", "count": 1}],
                               **({"stays_on_field": True} if stays else {})))
            self.assertEqual(sorted(r.code for r in rows), sorted(codes), trigger)
            for row in rows:
                self.assertEqual(row.kind, "EFFECT_KIND_TRAP")
                self.assertEqual(row.type_name, "EFFECT_TYPE_TRIGGER")
                self.assertIn("EFFECT_FLAG_PER_COPY", row.flags)
                self.assertEqual(row.condition, GEN.TRIGGER_SPECS[trigger].condition)

    def test_non_continuous_trap_event_gets_the_self_destroy_and_continuous_does_not(self):
        once = GEN.expand_scripts([_trap("SIXTH_SENSE", "TRAP_ON_OPP_TURN_START",
                                         [{"op": "SK_DRAW", "who": "SELF", "count": 1}])])[0]
        self.assertEqual([s["op"] for s in once["steps"]], ["SHOW_TEXT", "SK_DRAW", "SK_DESTROY_SELF", "END"])
        cont = GEN.expand_scripts([_trap("ROBBIN_GOBLIN", "TRAP_ON_BATTLE_DAMAGE_DEALT",
                                         [{"op": "SK_DISCARD", "who": "OPP", "count": 1}],
                                         stays_on_field=True)])[0]
        self.assertNotIn("SK_DESTROY_SELF", [s["op"] for s in cont["steps"]])
        self.assertEqual(_rows(_trap("ROBBIN_GOBLIN", "TRAP_ON_BATTLE_DAMAGE_DEALT",
                                     [{"op": "SK_DISCARD", "who": "OPP", "count": 1}],
                                     stays_on_field=True))[0].flags,
                         "EFFECT_FLAG_STAYS_ON_FIELD | EFFECT_FLAG_PER_COPY")

    def test_my_standby_needs_stays_on_field(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts([_trap("SIXTH_SENSE", "TRAP_ON_MY_STANDBY",
                                      [{"op": "SK_DRAW", "who": "SELF", "count": 1}])])
        self.assertIn("TRAP_ON_MY_STANDBY needs stays_on_field true", str(ctx.exception))

    def test_sk_negate_is_allowed_for_an_opponent_spell_only_among_the_spell_triggers(self):
        self.assertEqual(GEN.SK_NEGATE_TRIGGERS, frozenset({"ON_OPP_ACTIVATE", "TRAP_ON_OPP_SPELL", "TRAP_ON_TRAP"}))
        GEN.expand_scripts([_trap("MAGIC_JAMMER", "TRAP_ON_OPP_SPELL", [{"op": "SK_NEGATE"}])])
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([_trap("SIXTH_SENSE", "TRAP_ON_OPP_TURN_START", [{"op": "SK_NEGATE"}])], "t")
        self.assertIn("SK_NEGATE is only valid in an ON_OPP_ACTIVATE, TRAP_ON_OPP_SPELL or TRAP_ON_TRAP entry",
                      str(ctx.exception))

    def test_target_attacker_is_allowed_on_direct_damage_and_refused_on_the_others(self):
        self.assertEqual(GEN.ATTACKER_TRIGGERS, frozenset({"TRAP_ON_ATTACK", "TRAP_ON_DIRECT_DAMAGE_TAKEN"}))
        GEN.expand_scripts([_trap("DRAINING_SHIELD", "TRAP_ON_DIRECT_DAMAGE_TAKEN",
                                  [{"op": "SK_DESTROY", "target": "ATTACKER"}])])
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts([_trap("ROBBIN_GOBLIN", "TRAP_ON_BATTLE_DAMAGE_DEALT",
                                      [{"op": "SK_DESTROY", "target": "ATTACKER"}])])
        self.assertIn("only valid in a TRAP_ON_ATTACK or TRAP_ON_DIRECT_DAMAGE_TAKEN entry", str(ctx.exception))

    def test_stays_on_field_is_refused_on_non_trap_triggers_and_the_message_names_the_traps(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts([{"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_SUMMON", "kind": "MONSTER",
                                 "stays_on_field": True, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}])
        self.assertIn("stays_on_field is only for trigger ACTIVATE, TRAP_ON_ATTACK", str(ctx.exception))

    def test_a_trap_event_card_must_be_a_trap(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts([{"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "TRAP_ON_BATTLE_DAMAGE_DEALT",
                                 "steps": [{"op": "SK_DISCARD", "who": "OPP", "count": 1}]}])
        self.assertIn("is for Trap cards; BLUE_EYES_WHITE_DRAGON is a NORMAL_CARD", str(ctx.exception))

    def test_generator_sample_check_covers_the_trap_event_rejections(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("trap event rejections ok (10 cases)", result.stdout)
        self.assertIn("trigger samples ok (48 triggers", result.stdout)  # PG44 adds ON_ANY_SENT_TO_GY (the Pandemonium sample); PG42 adds TRAP_ON_MY_DISCARD (the Forced Requisition sample)  # S4b adds a PERMANENT sample; S7b adds ON_FLIP; LPG1 adds ON_LP_GAIN and ON_EFFECT_DAMAGE; STG1 adds ON_SENT_TO_GY; PG6 adds the two draw triggers


class TestPilotManifest(unittest.TestCase):
    def test_sixth_sense_draws_on_the_opponents_turn_start(self):
        entries = _manifest_scripts("SIXTH_SENSE")
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["trigger"], "TRAP_ON_OPP_TURN_START")
        self.assertEqual(entries[0]["kind"], "TRAP")
        self.assertEqual(entries[0]["steps"], [{"op": "SK_DRAW", "who": "SELF", "count": 1}])
        self.assertNotIn("stays_on_field", entries[0])

    def test_attack_guidance_armor_destroys_the_attacker(self):
        entries = _manifest_scripts("ATTACK_GUIDANCE_ARMOR")
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["trigger"], "TRAP_ON_ATTACK")
        self.assertEqual(entries[0]["steps"], [{"op": "SK_DESTROY", "target": "ATTACKER"}, {"op": "SK_NEGATE_ATTACK"}])  # S5b
        self.assertNotIn("stays_on_field", entries[0])

    def test_robbin_goblin_discards_for_the_opponent_and_stays(self):
        entries = _manifest_scripts("ROBBIN_GOBLIN")
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["trigger"], "TRAP_ON_BATTLE_DAMAGE_DEALT")
        self.assertTrue(entries[0]["stays_on_field"])
        self.assertEqual(entries[0]["steps"], [{"op": "SK_DISCARD", "who": "OPP", "count": 1}])

    def test_pilot_registry_rows_are_generated(self):
        text = _read(REGISTRY_INC)
        self.assertIn("ROBBIN_GOBLIN,\n    EFFECT_KIND_TRAP,\n    EFFECT_TYPE_TRIGGER,\n"
                      "    EFFECT_EVENT_ON_BATTLE_DAMAGE,", text)
        self.assertIn("ATTACK_GUIDANCE_ARMOR,\n    EFFECT_KIND_TRAP,\n    EFFECT_TYPE_ACTIVATE,", text)
        self.assertIn("SIXTH_SENSE,\n    EFFECT_KIND_TRAP,\n    EFFECT_TYPE_TRIGGER,\n"
                      "    EFFECT_EVENT_ON_TURN_STANDBY,", text)

    def test_the_pilot_card_text_is_the_new_text(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        texts = {
            "SIXTH_SENSE": "When this card is activated: Draw 1 card.",
            "ATTACK_GUIDANCE_ARMOR": "When a monster declares an attack: destroy that attacking monster.",
            "ROBBIN_GOBLIN": ("When a monster you control inflicts battle damage to your opponent: "
                              "Your opponent discards 1 random card."),
        }
        for card, text in texts.items():
            self.assertEqual(cards[card]["effect_texts"]["popup_1"], text, card)
            self.assertEqual(cards[card]["description"]["pages"], text, card)

    def test_the_tally_has_no_rows_for_the_deleted_files(self):
        tally = _read(TALLY_MD)
        for rel in ("trap_effects/robbin_goblin.c", "trap_effects/attack_guidance_armor.c",
                    "trap_effects/sixth_sense.c"):
            self.assertNotIn(rel, tally)
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(int(total.group(1)), len(rows))

    def test_the_legacy_bodies_are_gone(self):
        self.assertFalse((TRAP_EFFECTS_DIR / "robbin_goblin.c").exists())
        self.assertFalse((TRAP_EFFECTS_DIR / "attack_guidance_armor.c").exists())
        self.assertFalse((TRAP_EFFECTS_DIR / "sixth_sense.c").exists())
        self.assertNotIn("SIXTH_SENSE trap effect", _read(TRAP_HOOKS_C))
        self.assertFalse((ROOT / "include" / "robbin_goblin.h").exists())
        for path in (BATTLE_HOOKS_C, CONTINUOUS_TURN_C, DUEL_MAIN_HOOKS_C, TRAP_HOOKS_C):
            text = _read(path)
            self.assertNotIn("RobbinGoblin", text, path.name)
            self.assertNotIn("ATTACK_GUIDANCE_ARMOR", text, path.name)
        self.assertNotIn("robbin_goblin.h", _read(BATTLE_HOOKS_C))


class TestBattleEvents(unittest.TestCase):
    def test_event_ids_are_appended_before_the_count(self):
        text = _read(EFFECT_EVENTS_H)
        self.assertLess(text.index("EFFECT_EVENT_ON_CARD_ACTIVATE,"), text.index("EFFECT_EVENT_ON_BATTLE_DAMAGE,"))
        names = [n for n, _ in GEN._enum_items(EFFECT_EVENTS_H, "EffectEventId")]
        self.assertEqual(names[-1], "EFFECT_EVENT_COUNT")
        assert_in_order(names, ["EFFECT_EVENT_ON_ATTACK_DECLARED", "EFFECT_EVENT_ON_ATTACKED",
                               "EFFECT_EVENT_ON_FLIP"])  # S6b adds the attack events; S7b ON_FLIP
        self.assertIn("#define EFFECT_EVENT_BATTLE_DIRECT 0x01", text)

    def test_emitters_are_defined_and_declared(self):
        header = _read(EFFECT_EVENTS_H)
        source = _read(EFFECT_EVENTS_C)
        self.assertIn("void EffectEvent_EmitBattleDamage(u8 damagedDuelist, s32 damage, u16 cardId,", header)
        self.assertIn("void EffectEvent_EmitBattleDestroys(u8 winnerDuelist, u16 cardId, struct DuelCard *zone, u16 loserCardId,",
                      header)
        self.assertIn("void EffectEvent_EmitBattleDamage(u8 damagedDuelist, s32 damage, u16 cardId, struct DuelCard *zone, u8 flags)",
                      source)
        self.assertIn("ev.type = EFFECT_EVENT_ON_BATTLE_DAMAGE;", source)
        self.assertIn("ev.type = EFFECT_EVENT_ON_BATTLE_DESTROYS;", source)

    def test_lp_events_carry_the_fixed_duelist(self):
        # LPG1: EffectEvent_EmitLpChange takes the fixed duelist (CheckLoserFlags passes one), the flags and the AI-sim gate.
        source = _read(EFFECT_EVENTS_C)
        self.assertIn("ev.controller = fixedDuelist;", source)
        self.assertIn("ev.flags = flags;", source)
        self.assertIn("gAiSimInBatch", source)

    def test_battle_damage_is_emitted_once_per_loser_and_not_in_the_ai_sim(self):
        text = _read(BATTLE_HOOKS_C)
        body = text[text.index("void CheckGraveyardAndLoserFlags__Replacement(void) {"):]
        self.assertIn("if (!gHideEffectText) {\n    EmitBattleDamageFor(DUEL_PLAYER);\n    EmitBattleDamageFor(DUEL_OPPONENT);",
                      body)
        helper = text[text.index("static void EmitBattleDamageFor(u8 damagedDuelist)"):]
        helper = helper[:helper.index("\n}\n")]
        self.assertIn("EFFECT_EVENT_BATTLE_DIRECT", helper)
        self.assertIn("gDuelLifePoints[damagedDuelist] == 0", helper)
        self.assertIn("EffectEvent_EmitBattleDamage(damagedDuelist, loss, CARD_NONE, NULL, flags);", helper)

    def test_battle_destroys_is_emitted_for_the_winner_in_both_destroy_blocks(self):
        text = _read(BATTLE_HOOKS_C)
        self.assertIn("if ((sActionData.flags & 2) == 0)\n        EmitBattleDestroysFor(DUEL_OPPONENT,", text)
        self.assertIn("if ((sActionData.flags & 1) == 0)\n        EmitBattleDestroysFor(DUEL_PLAYER,", text)
        self.assertIn("EffectEvent_EmitBattleDestroys(winnerDuelist, winner->id, winner, loserCardId, loserDuelist, loserDefense);", text)


class TestResolvePath(unittest.TestCase):
    def test_run_context_carries_the_event_attacker(self):
        header = _read(EFFECT_SKELETON_H)
        self.assertIn("struct DuelCard *attacker;", header)
        self.assertIn("u8 attackerFromEvent;", header)
        ops = _read(SKELETON_OPS_C)
        self.assertIn("static struct DuelCard *AttackerZone(const struct EffectRunCtx *run)", ops)
        self.assertIn("if (run != NULL && run->attackerFromEvent) {", ops)

    def test_a_set_trap_is_flipped_before_its_steps_and_a_continuous_one_stays_up(self):
        text = _read(EFFECT_C)
        self.assertIn("static u8 IsBackrowZone(const struct DuelCard *zone)", text)
        self.assertIn("if (ctx->effect->flags & EFFECT_FLAG_STAYS_ON_FIELD)\n      Duel_ActivateContinuousZone(zone);\n"
                      "    else\n      FlipCardFaceUp(zone);", text)
        self.assertIn("run.attackerFromEvent", text.replace("SetRunAttackerFromEvent(&run, ctx);", "run.attackerFromEvent"))

    def test_the_trap_event_copy_reads_the_turn_rows_and_the_block_rule(self):
        text = _read(TRIGGERS_C)
        self.assertIn("static struct DuelCard *TrapEventCopy(u16 owner, u8 fixedDuelist, u8 copyIndex, u8 faceUpOnly)",
                      text)
        self.assertIn("if (owner == CARD_NONE || fixedDuelist > DUEL_OPPONENT || Duel_IsCardActivationBlockedFor(fixedDuelist, owner))",
                      text)
        self.assertIn("Effect_CardStaysOnField(owner)", text)

    def test_the_turn_start_order_is_registry_first(self):
        # The registry dispatch (EffectEvent_OnTurnBoundary) runs before the legacy continuous-trap turn start.
        text = _read(ROOT / "src_custom" / "turn_effect_hooks.c")
        self.assertLess(text.index("EffectEvent_OnTurnBoundary();"),
                        text.index("ContinuousTraps_TryActivateOnOpponentTurnStart();"))


if __name__ == "__main__":
    unittest.main()
