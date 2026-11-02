"""Skeleton monster events (S2): ON_ANY_SPELL, ON_BATTLE_DESTROYS, ON_BATTLE_DAMAGE and ON_OPP_SUMMON; "target": "EVENT";
who "EVENT_CONTROLLER" (SK_CHANGE_LP); the "types" filter; the trap event target gate; and the three pilots (Curse of
Darkness, King Tiger Wanghu, Forgotten Temple of the Deep), with Sphinx Teleia left unconverted.

The generator is run in memory for the shapes and the manifest is read for the pilots. The C side is checked by reading the
source: the guards exist, the runtime reads the event payload, and the legacy Curse of Darkness code is gone. The C runtime
is not run on the host.
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
SUGGESTIONS = ROOT / "documentation" / "card_streamlining" / "suggestions.json"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SCREENSHOT_LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
CUSTOM_DIR = ROOT / "src_custom"
INCLUDE_DIR = ROOT / "include"

NEW_MONSTER_TRIGGERS = ("ON_ANY_SPELL", "ON_BATTLE_DESTROYS", "ON_BATTLE_DAMAGE", "ON_OPP_SUMMON")
NEW_TRIGGERS = NEW_MONSTER_TRIGGERS + ("TRAP_ON_ANY_SPELL",)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_scripts(card: str):
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s.get("cardId") == card]


def _rows(entry):
    rows, _ = GEN.build_registry_rows({"scripts": [entry], "effects": []})
    return rows


def _table(entry) -> str:
    return GEN.render_scripts_table([entry], "monster events test")


def _filter_entry(filter_spec: dict, card: str = "KURIBOH"):
    return {"cardId": card, "kind": "SPELL", "steps": [{"op": "SK_BANISH", "who": "SELF", "zone": "MONSTERS",
                                                       "count": 1, "filter": filter_spec}]}


class TestMonsterEventSpecs(unittest.TestCase):
    def test_new_triggers_have_specs_and_a_defined_guard(self):
        text = _read(TRIGGERS_C)
        for trigger in NEW_TRIGGERS:
            spec = GEN.TRIGGER_SPECS[trigger]
            self.assertRegex(text, rf"(?m)^u8 {spec.condition}\(struct EffectCtx \*ctx\)", msg=trigger)

    def test_monster_triggers_refuse_spell_and_trap_cards(self):
        for trigger in sorted(GEN.MONSTER_EVENT_TRIGGERS):
            entry = {"cardId": "MONSTER_REBORN", "trigger": trigger,
                     "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
            with self.assertRaises(SystemExit, msg=trigger) as ctx:
                GEN.expand_scripts([entry])
            self.assertIn("is for monsters; MONSTER_REBORN is a SPELL_CARD", str(ctx.exception))

    def test_monster_event_rows_carry_their_event_code(self):
        codes = {
            "ON_ANY_SPELL": "EFFECT_EVENT_ON_CARD_ACTIVATE",
            "ON_BATTLE_DESTROYS": "EFFECT_EVENT_ON_BATTLE_DESTROYS",
            "ON_BATTLE_DAMAGE": "EFFECT_EVENT_ON_BATTLE_DAMAGE",
            "ON_OPP_SUMMON": "EFFECT_EVENT_ON_SUMMON",
        }
        for trigger, code in codes.items():
            entry = {"cardId": "KURIBOH", "trigger": trigger, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
            rows = _rows(entry)
            self.assertEqual([r.code for r in rows], [code], msg=trigger)
            self.assertEqual(rows[0].kind, "EFFECT_KIND_PERMANENT", msg=trigger)

    def test_per_copy_only_where_every_face_up_copy_fires(self):
        for trigger in ("ON_ANY_SPELL", "ON_OPP_SUMMON"):
            entry = {"cardId": "KURIBOH", "trigger": trigger, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
            self.assertIn("EFFECT_FLAG_PER_COPY", _rows(entry)[0].flags, msg=trigger)
        for trigger in ("ON_BATTLE_DESTROYS", "ON_BATTLE_DAMAGE"):
            entry = {"cardId": "KURIBOH", "trigger": trigger, "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
            self.assertNotIn("EFFECT_FLAG_PER_COPY", _rows(entry)[0].flags, msg=trigger)

    def test_opt_is_a_generic_key_on_monster_events(self):
        entry = {"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON", "opt": True,
                 "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
        self.assertIn("EFFECT_FLAG_OPT", _rows(entry)[0].flags)

    def test_guards_count_only_and_check_the_owner_face_up(self):
        text = _read(TRIGGERS_C)
        for name in ("EffectCond_SkelBattleDestroys", "EffectCond_SkelBattleDamage", "EffectCond_SkelOppSummon",
                     "EffectCond_SkelAnySpell"):
            body = text[text.index(f"u8 {name}("):]
            body = body[:body.index("\n}\n")]
            self.assertNotIn("Duel_", body, msg=name)
            self.assertNotIn("ApplyStages", body, msg=name)
        self.assertIn("EffectZone_IsFaceUpForEffects(ev->zone)", text)


class TestTargetEvent(unittest.TestCase):
    def test_event_target_is_refused_outside_on_opp_summon(self):
        entry = {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "ON_BATTLE_DESTROYS",
                 "steps": [{"op": "SK_DESTROY", "target": "EVENT"}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts([entry])
        self.assertIn("a step with target EVENT is only valid in an ON_OPP_SUMMON or ON_ATTACK_DECLARED entry", str(ctx.exception))

    def test_event_target_renders_the_event_bit_and_the_filter(self):
        entry = {"cardId": "KING_TIGER_WANGHU", "trigger": "ON_OPP_SUMMON",
                 "steps": [{"op": "SK_DESTROY", "target": "EVENT",
                            "filter": {"card_kind": "MONSTER", "atk_max": 1400, "face_up_only": True}}]}
        text = _table(entry)
        self.assertIn("EFFECT_STEP_EVENT", text)
        self.assertIn("EFFECT_SCRIPT_SK_DESTROY, EFFECT_STEP_EVENT, 0, 1, 0, 1", text)

    def test_event_target_takes_only_its_ops_and_keys(self):
        for step, fragment in (
            ({"op": "SK_CHANGE_LP", "target": "EVENT", "amount": -500}, "target is not used by this op"),
            ({"op": "SK_DESTROY", "target": "EVENT", "count": 1}, "unknown keys ['count']"),
            ({"op": "SK_DESTROY", "target": "EVENT", "pick": True}, "unknown keys ['pick']"),
            ({"op": "SK_STAGE", "target": "EVENT", "mode": "SELF_PERM", "amount": 1},
             "with target EVENT mode must be PERM, TEMP or TURN"),
        ):
            entry = {"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON", "steps": [step]}
            with self.assertRaises(SystemExit, msg=str(step)) as ctx:
                GEN.render_scripts_table([entry], "event target")
            self.assertIn(fragment, str(ctx.exception))

    def test_unknown_target_names_both_targets(self):
        entry = {"cardId": "KURIBOH", "trigger": "ON_OPP_SUMMON", "steps": [{"op": "SK_DESTROY", "target": "OWNER"}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([entry], "event target")
        self.assertIn("is not one of ['ATTACKER', 'EVENT']", str(ctx.exception))

    def test_runtime_reads_the_event_zone_and_checks_its_card(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("if (step->a0 & EFFECT_STEP_EVENT)", ops)
        self.assertIn("if (plain.a0 & EFFECT_STEP_EVENT)", ops)
        self.assertIn("zone->id != run->eventCardId", ops)
        self.assertIn("ActOnFieldZoneNoting(SK_ACT_DESTROY, run->eventDuelist, zone, run)", ops)
        skeleton = _read(EFFECT_SKELETON_H)
        self.assertIn("#define EFFECT_STEP_EVENT 0x10", skeleton)
        self.assertIn("struct DuelCard *eventZone;", skeleton)

    def test_attacker_target_is_unchanged(self):
        entry = {"cardId": "NEGATE_ATTACK", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
                 "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}]}
        self.assertIn("EFFECT_STEP_ATTACKER, 0, 1, 0, 0", _table(entry))


class TestEventController(unittest.TestCase):
    def test_who_event_controller_is_sk_change_lp_on_an_any_spell_trigger(self):
        ok = {"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL",
              "steps": [{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": -1000}]}
        self.assertIn("EFFECT_WHO_EVENT_CONTROLLER", _table(ok))
        bad = {"cardId": "KURIBOH", "trigger": "ON_ANY_SPELL",
               "steps": [{"op": "SK_MILL", "who": "EVENT_CONTROLLER", "count": 1}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([bad], "who")
        self.assertIn("who EVENT_CONTROLLER is only for SK_CHANGE_LP", str(ctx.exception))

    def test_runtime_routes_it_to_the_event_duelist(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("if (step->a0 == EFFECT_WHO_EVENT_CONTROLLER || step->a0 == EFFECT_WHO_EVENT_OWNER)", ops)
        self.assertIn("return ChangeLpFor(run->eventDuelist, step, run);", ops)
        effect = _read(EFFECT_C)
        self.assertIn("run->eventDuelist = TurnDuelistOfFixed(ev->controller);", effect)
        self.assertIn("SetRunEvent(run, ctx);", effect)


class TestTypesFilter(unittest.TestCase):
    def test_types_and_type_are_exclusive(self):
        with self.assertRaises(SystemExit) as ctx:
            GEN.FilterTable({}).index_for({"type": "FISH", "types": ["AQUA"]}, "KURIBOH")
        self.assertIn("type and types are exclusive", str(ctx.exception))

    def test_types_renders_one_mask_and_the_flag(self):
        text = _table(_filter_entry({"types": ["FISH", "SEA_SERPENT", "AQUA"]}))
        self.assertIn("(1u << TYPE_FISH) | (1u << TYPE_SEA_SERPENT) | (1u << TYPE_AQUA)", text)
        self.assertIn("EFFECT_FILTER_HAS_TYPES", text)

    def test_types_refuses_empty_unknown_and_repeated_names(self):
        for value, fragment in (([], "types must be a non-empty list"), ("AQUA", "types must be a non-empty list"),
                                (["DRAGONX"], "unknown card type 'DRAGONX'"),
                                (["FISH", "FISH"], "types repeats 'FISH'")):
            with self.assertRaises(SystemExit, msg=str(value)) as ctx:
                GEN.FilterTable({}).index_for({"types": value}, "KURIBOH")
            self.assertIn(fragment, str(ctx.exception))

    def test_forgotten_temple_uses_the_three_types(self):
        entries = _manifest_scripts("FORGOTTEN_TEMPLE_OF_THE_DEEP")
        self.assertEqual(len(entries), 1)
        step = entries[0]["steps"][0]
        self.assertEqual(step["filter"]["types"], ["FISH", "SEA_SERPENT", "AQUA"])
        self.assertNotIn("type", step["filter"])

    def test_matcher_and_struct_read_the_mask(self):
        skeleton = _read(EFFECT_SKELETON_H)
        self.assertIn("#define EFFECT_FILTER_HAS_TYPES     0x10", skeleton)
        self.assertIn("u32 typeMask;", skeleton)
        ops = _read(SKELETON_OPS_C)
        self.assertIn("(filter->typeMask & (1u << gCardInfo.type)) == 0", ops)


class TestTrapEventGate(unittest.TestCase):
    def test_trap_event_copies_run_the_skeleton_gate(self):
        text = _read(TRIGGERS_C)
        body = text[text.index("static u8 TrapEventFor("):]
        body = body[:body.index("\n}\n")]
        self.assertIn("return EffectCond_SkeletonGate(ctx);", body)
        any_body = text[text.index("u8 EffectCond_SkelTrapAnySpell("):]
        any_body = any_body[:any_body.index("\n}\n")]
        self.assertIn("return EffectCond_SkeletonGate(ctx);", any_body)

    def test_every_trap_event_guard_goes_through_the_gate(self):
        text = _read(TRIGGERS_C)
        for trigger in GEN.TRAP_EVENT_TRIGGERS:
            condition = GEN.TRIGGER_SPECS[trigger].condition
            body = text[text.index(f"u8 {condition}("):]
            body = body[:body.index("\n}\n")]
            self.assertTrue("TrapEventFor(" in body or "EffectCond_SkeletonGate(ctx)" in body, msg=trigger)

    def test_gate_stops_at_end_so_a_flip_only_entry_passes(self):
        text = _read(TRIGGERS_C)
        body = text[text.index("u8 EffectCond_SkeletonGate("):]
        body = body[:body.index("\n}\n")]
        self.assertIn("if (script->steps[i].op == EFFECT_SCRIPT_END)\n      break;", body)
        needle = [s for s in _manifest_scripts("NEEDLE_WALL") if s["trigger"] == "TRAP_ON_OPP_TURN_START"]
        self.assertEqual(len(needle), 1)
        self.assertEqual(needle[0].get("steps"), [])
        block = _table(needle[0]).split("sNEEDLE_WALLSteps")[1].split("};")[0]
        self.assertIn("EFFECT_SCRIPT_END", block)
        self.assertNotIn("EFFECT_SCRIPT_SK_", block)


class TestPilots(unittest.TestCase):
    def test_curse_of_darkness_is_a_trap_on_any_spell_entry(self):
        entries = _manifest_scripts("CURSE_OF_DARKNESS")
        self.assertEqual(len(entries), 1)
        entry = entries[0]
        self.assertEqual((entry["kind"], entry["trigger"], entry.get("stays_on_field")),
                         ("TRAP", "TRAP_ON_ANY_SPELL", True))
        self.assertEqual(entry["steps"], [{"op": "SK_CHANGE_LP", "who": "EVENT_CONTROLLER", "amount": -1000}])

    def test_curse_of_darkness_legacy_wiring_is_gone(self):
        self.assertFalse((ROOT / "src_custom" / "trap_effects" / "curse_of_darkness.c").exists())
        self.assertFalse((INCLUDE_DIR / "curse_of_darkness.h").exists())
        names = ("TryApplyCurseOfDarknessSpellDamage", "TryActivateCurseOfDarknessOnOpponentTurnStart",
                 "IsActivatedCurseOfDarknessZone", "curse_of_darkness.h")
        for root in (CUSTOM_DIR, INCLUDE_DIR):
            for path in root.rglob("*"):
                if path.suffix not in (".c", ".h", ".inc") or "generated" in path.parts:
                    continue
                text = _read(path)
                for name in names:
                    self.assertNotIn(name, text, msg=str(path))
        self.assertNotIn("Curse Of Darkness", _read(TALLY_MD))

    def test_king_tiger_wanghu_destroys_the_summoned_monster(self):
        entries = _manifest_scripts("KING_TIGER_WANGHU")
        self.assertEqual([e["trigger"] for e in entries], ["ON_OPP_SUMMON"])
        self.assertEqual(entries[0]["steps"], [{"op": "SK_DESTROY", "target": "EVENT",
                                               "filter": {"card_kind": "MONSTER", "atk_max": 1400,
                                                          "face_up_only": True}}])

    def test_sphinx_teleia_is_a_battle_destroys_entry(self):
        entries = _manifest_scripts("SPHINX_TELEIA")  # S5a converts it: ON_BATTLE_DESTROYS, half the destroyed monster's DEF
        self.assertEqual([e["trigger"] for e in entries], ["ON_BATTLE_DESTROYS"])
        suggestion = next(s for s in json.loads(_read(SUGGESTIONS)) if s.get("const") == "SPHINX_TELEIA")
        self.assertEqual(suggestion["verdict"], "ADD_EFFECT")

    def test_popup_text_is_the_suggestion_text(self):
        suggestions = {s["const"]: s for s in json.loads(_read(SUGGESTIONS)) if "const" in s}
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"] if "card_const" in c}
        for card in ("CURSE_OF_DARKNESS", "KING_TIGER_WANGHU"):
            want = suggestions[card]["new_text"]
            self.assertEqual(cards[card]["effect_texts"]["popup_1"], want, msg=card)
            self.assertEqual(cards[card]["description"]["pages"], want, msg=card)


class TestScreenshotLayouts(unittest.TestCase):
    def _layout(self, name: str) -> str:
        text = _read(SCREENSHOT_LAYOUTS_C)
        start = text.index(f"const struct TimedDuelLayout {name} ")
        return text[start:text.index("\n};", start)]

    def test_silent_swordsman_holds_pot_of_greed_in_the_player_hand(self):
        block = self._layout("sScreenshotLayout_SilentSwordsmanLv7")
        self.assertIn("TD_FACEUP(POT_OF_GREED)", block)
        self.assertNotIn("{ POT_OF_GREED, CARD_NONE }", block)
        self.assertLess(block.index("TD_FACEUP(POT_OF_GREED)"), block.index("{ CARD_NONE },"))

    def test_robbin_goblin_holds_kuriboh_in_the_opponent_hand(self):
        block = self._layout("sScreenshotLayout_RobbinGoblin")
        self.assertIn("TD_FACEUP(KURIBOH)", block)
        self.assertNotIn("{ KURIBOH, CARD_NONE }", block)
        self.assertLess(block.index("TD_FACEUP(KURIBOH)"), block.index("{ CARD_NONE },"))


if __name__ == "__main__":
    unittest.main()
