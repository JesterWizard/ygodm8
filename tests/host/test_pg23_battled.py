#!/usr/bin/env python3
"""PG23: the ON_BATTLED trigger and the four pre-GX conversions (D.D. Warrior, Des Kangaroo, Hyper Hammerhead, Harpie Lady #3).

Checks the wiring, not the counts: the event is appended to the enum and emitted from the battle hook, the row bits agree between
the generator and the trigger guard, the manifest rows exist, the legacy battle hooks and their RAM are gone, and the Harpie Lady #3
monster lock is in the AI backup. No tally total, end position or RAM address is pinned here.
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EVENTS_H = ROOT / "include" / "effect_events.h"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
BATTLE_C = ROOT / "src_custom" / "battle_damage_hooks.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
BIND_C = ROOT / "src_custom" / "effect_system" / "effect_bind.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"

LEGACY_FILES = [
    ROOT / "src_custom" / "battle_effects" / "d_d_warrior.c",
    ROOT / "src_custom" / "battle_effects" / "des_kangaroo.c",
    ROOT / "src_custom" / "battle_effects" / "hyper_hammerhead.c",
    ROOT / "src_custom" / "battle_effects" / "harpie_lady_3.c",
    ROOT / "src_custom" / "activated_effects" / "d_d_warrior.c",
    ROOT / "include" / "d_d_warrior.h",
    ROOT / "include" / "des_kangaroo.h",
    ROOT / "include" / "hyper_hammerhead.h",
    ROOT / "include" / "harpie_lady_3.h",
]
LEGACY_SYMBOLS = [
    "ApplyDDWarriorBattleEffect", "ResolveDDWarriorBattleEffect", "ApplyDesKangarooBattleEffect",
    "ResolveDesKangarooBattleEffect", "ApplyHyperHammerheadBattleEffect", "ResolveHyperHammerheadBattleEffect",
    "ApplyHarpieLady3AttackLock", "HarpieLady3_RefreshAttackRestrictions", "gHarpieLady3RestrictTurns",
    "gHarpieLady3LastProcessedTurn", "gPendingDDWarrior", "gPendingDesKangaroo", "gPendingHyperHammerhead",
]
PG23_CARDS = ("D_D_WARRIOR", "DES_KANGAROO", "HYPER_HAMMERHEAD", "HARPIE_LADY_3")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _entries(cards: list) -> dict:
    return {c["card_const"]: c for c in cards}


class Pg23EventTests(unittest.TestCase):
    def test_event_is_appended_after_added_from_deck_and_before_count(self):
        header = _read(EVENTS_H)
        self.assertIn("EFFECT_EVENT_ON_BATTLED,", header)
        self.assertLess(header.index("EFFECT_EVENT_ON_ADDED_FROM_DECK,"), header.index("EFFECT_EVENT_ON_BATTLED,"))
        self.assertLess(header.index("EFFECT_EVENT_ON_BATTLED,"), header.index("EFFECT_EVENT_COUNT"))

    def test_event_flags_are_declared_and_distinct(self):
        header = _read(EVENTS_H)
        names = ["EFFECT_EVENT_BATTLED_SELF_ATTACKED", "EFFECT_EVENT_BATTLED_SELF_DEFENSE",
                 "EFFECT_EVENT_BATTLED_OPP_DESTROYED", "EFFECT_EVENT_BATTLED_OPP_ATK_LT_SELF_DEF"]
        values = []
        for name in names:
            match = re.search(rf"#define {name}\s+(0x[0-9A-Fa-f]+)", header)
            self.assertIsNotNone(match, name)
            values.append(int(match.group(1), 16))
        self.assertEqual(len(set(values)), len(values))
        for value in values:
            self.assertEqual(value & (value - 1), 0, "each flag is one bit")

    def test_event_carries_the_partner_fields(self):
        header = _read(EVENTS_H)
        self.assertIn("u8 partnerRow;", header)
        self.assertIn("u8 partnerCol;", header)
        self.assertIn("EffectEvent_EmitBattled", header)
        self.assertIn("EffectEvent_BattledPartnerZone", header)

    def test_emitter_sets_the_event_and_the_partner(self):
        body = _read(EVENTS_C)
        start = body.index("void EffectEvent_EmitBattled(")
        emitter = body[start:body.index("}\n", start)]
        self.assertIn("EFFECT_EVENT_ON_BATTLED", emitter)
        self.assertIn("ev.partnerRow = ownerRow;", emitter)
        self.assertIn("ev.partnerCol = ownerCol;", emitter)

    def test_battle_hook_emits_after_damage_and_before_the_loser_is_declared(self):
        body = _read(BATTLE_C)
        self.assertIn("static void EmitBattledEvents(void)", body)
        call = body.index("    EmitBattledEvents();")
        self.assertLess(body.index("EmitBattleDamageFor(DUEL_OPPONENT);"), call)
        self.assertLess(call, body.index("DeclareLoser(0);"))

    def test_battle_hook_only_emits_for_monster_battles_and_live_duels(self):
        body = _read(BATTLE_C)
        start = body.index("static void EmitBattledEvents(void)")
        emitter = body[start:body.index("\n}\n", start)]
        self.assertIn("sActionData.id != 1 && sActionData.id != 2 && sActionData.id != 5", emitter)
        self.assertIn("gDuelLifePoints[DUEL_PLAYER] == 0", emitter)


class Pg23GeneratorAndGuardTests(unittest.TestCase):
    def test_row_bits_agree_between_generator_and_guard(self):
        gen = _read(GENERATOR)
        guard = _read(TRIGGERS_C)
        generator_bits = dict(re.findall(r'"(\w+)": (0x0[0-9A-F])', gen.split("BATTLED_KEY_BITS = ")[1].split("}")[0]))
        expected = {"self_attacked": "0x01", "self_defense": "0x02", "opp_not_destroyed": "0x04",
                    "opp_atk_lt_self_def": "0x08"}
        self.assertEqual(generator_bits, expected)
        for key, value in expected.items():
            self.assertIn(value, guard, key)

    def test_guard_is_declared_and_registered(self):
        self.assertIn("u8 EffectCond_SkelBattled(struct EffectCtx *ctx);", _read(SKELETON_H))
        self.assertIn('"ON_BATTLED": TriggerSpec("MANIFEST", None, (("TRIGGER", "ON_BATTLED"),),', _read(GENERATOR))
        self.assertIn('"ON_BATTLED": ("EFFECT_EVENT_ON_BATTLED", False),', _read(GENERATOR))

    def test_step_constants_are_declared(self):
        header = _read(SKELETON_H)
        self.assertIn("#define EFFECT_STEP_THIS_CARD 0x08", header)
        self.assertIn("#define EFFECT_BIND_UNTIL_OPP_NEXT_2_TURNS 0x04", header)
        self.assertIn("u8 eventBattled;", header)

    def test_run_contexts_initialise_the_new_field(self):
        for path in (ROOT / "src_custom" / "effect_system" / "effect.c", ROOT / "src_custom" / "effect_system" / "effect_scripts.c",
                     OPS_C):
            self.assertIn("eventBattled", _read(path), path.name)

    def test_event_card_steps_use_the_event_target_and_the_graveyard_fallback(self):
        ops = _read(OPS_C)
        self.assertIn("static enum DuelActionResult BanishBattledEventCardFromGraveyard(", ops)
        self.assertIn("EFFECT_STEP_THIS_CARD", ops)
        self.assertIn("EffectBind_RecordMonsterLock(zone, EffectStep_RuleMask(step), step->a2)", ops)

    def test_bind_store_counts_the_controllers_turns(self):
        bind = _read(BIND_C)
        self.assertIn("slot->turnsLeft = WhoseTurn() == duelist ? 3 : 2;", bind)
        self.assertIn("if (gEffectMonsterLocks", bind.replace("gEffectMonsterLocks[duelist][col]", "gEffectMonsterLocks"))
        self.assertIn("void EffectBind_OnTurnBoundary(void)", bind)
        self.assertIn("MonsterLockHasRule(zone, fixedRow, fixedCol, rule)", bind)

    def test_generator_rejects_battled_keys_outside_the_trigger(self):
        gen = _read(GENERATOR)
        self.assertIn("is only for trigger ON_BATTLED, not", gen)
        self.assertIn("SK_BANISH this_card is only for trigger ON_BATTLED", gen)


class Pg23ManifestTests(unittest.TestCase):
    def test_four_rows_are_on_battled(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        rows = {s["cardId"]: s for s in scripts if s.get("trigger") == "ON_BATTLED"}
        self.assertEqual(set(rows), set(PG23_CARDS))

    def test_row_keys_match_each_card(self):
        scripts = {s["cardId"]: s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("trigger") == "ON_BATTLED"}
        self.assertEqual({k: scripts["DES_KANGAROO"][k] for k in ("self_attacked", "self_defense", "opp_atk_lt_self_def")},
                         {"self_attacked": True, "self_defense": True, "opp_atk_lt_self_def": True})
        self.assertIs(scripts["HYPER_HAMMERHEAD"]["opp_not_destroyed"], True)
        self.assertNotIn("self_attacked", scripts["D_D_WARRIOR"])
        self.assertNotIn("opp_not_destroyed", scripts["HARPIE_LADY_3"])

    def test_step_shapes(self):
        scripts = {s["cardId"]: s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("trigger") == "ON_BATTLED"}
        self.assertEqual(scripts["D_D_WARRIOR"]["steps"],
                         [{"op": "SK_BANISH", "target": "EVENT"}, {"op": "SK_BANISH", "this_card": True}])
        self.assertEqual(scripts["DES_KANGAROO"]["steps"], [{"op": "SK_DESTROY", "target": "EVENT"}])
        self.assertEqual(scripts["HYPER_HAMMERHEAD"]["steps"], [{"op": "SK_RETURN_TO_HAND", "target": "EVENT"}])
        self.assertEqual(scripts["HARPIE_LADY_3"]["steps"],
                         [{"op": "SK_BIND", "target": "EVENT", "rules": ["CANNOT_ATTACK"], "until": "OPP_NEXT_2_TURNS"}])

    def test_card_texts_are_the_approved_pages(self):
        cards = _entries(json.loads(_read(CARD_MANIFEST))["cards"])
        for const in PG23_CARDS:
            with self.subTest(card=const):
                self.assertEqual(cards[const]["effect_texts"]["popup_1"], cards[const]["description"]["pages"])
                self.assertEqual(cards[const]["monsterEffect"], 0)


class Pg23LegacyRemovedTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for path in LEGACY_FILES:
            with self.subTest(path=path.name):
                self.assertFalse(path.exists())

    def test_legacy_symbols_are_gone_from_custom_code(self):
        for path in list((ROOT / "src_custom").rglob("*.c")) + list((ROOT / "src_custom").rglob("*.h")) + \
                list((ROOT / "include").rglob("*.h")) + [RAM_MAP]:
            if "generated" in path.parts:
                continue
            text = _read(path)
            for symbol in LEGACY_SYMBOLS:
                with self.subTest(symbol=symbol, path=str(path)):
                    self.assertNotIn(symbol, text)

    def test_tally_has_no_row_for_the_four_cards(self):
        tally = _read(TALLY)
        for name in ("D.D. Warrior", "Des Kangaroo", "Hyper Hammerhead", "Harpie Lady 3"):
            with self.subTest(card=name):
                self.assertNotIn(f"`battle_effects` | `{name}`", tally)

    def test_monster_effect_slot_is_kept_as_unused(self):
        constants = _read(ROOT / "include" / "constants" / "monster_effects.h")
        self.assertIn("MONSTER_EFFECT_UNUSED_D_D_WARRIOR,", constants)
        self.assertNotIn("CanActivateD_D_WARRIOR", constants)


class Pg23RamTests(unittest.TestCase):
    def test_monster_lock_table_is_allocated_and_backed_up(self):
        ram = _read(RAM_MAP)
        self.assertRegex(ram, r"_kernel_malloc_ewram_array gEffectMonsterLocks, 0xA0")
        module = _read(AI_BACKUP_C)
        self.assertIn("AI_SIM_SIZE_MONSTER_LOCKS 0xA0", module)
        self.assertIn("gEffectMonsterLocks", module)

    def test_backup_total_is_the_sum_with_the_new_table(self):
        ram = _read(RAM_MAP)
        header = _read(AI_BACKUP_H)
        total = re.search(r"\.set AI_SIM_EFFECT_BACKUP_BYTES, (0x[0-9A-Fa-f]+)", ram)
        self.assertIsNotNone(total)
        self.assertEqual(int(total.group(1), 16), int(re.search(r"AI_SIM_EFFECT_BACKUP_BYTES (0x[0-9A-Fa-f]+)", header).group(1), 16))


if __name__ == "__main__":
    unittest.main()
