"""Task S5a: LAST CARD amounts for SK_CHANGE_LP, the atk_max_lp filter key, SK_SPECIAL_SUMMON from_who / to_who, and five
pilot cards converted to skeleton entries.

Ring of Destruction (TRAP_ON_OPP_TURN_START: destroy an opponent monster with ATK <= its LP, both players take its ATK),
Sphinx Teleia (ON_BATTLE_DESTROYS: half the destroyed monster's DEF), Thestalos the Firestorm Monarch (ON_SUMMON: discard,
Level x 100 for a monster), Autonomous Action Unit (a normal Spell: pay 1500, summon the opponent's newest GY monster) and
Magician's Circle (TRAP_ON_ATTACK: each player summons a Spellcaster from the Deck).

Part 1 checks the manifest entries, the generated step arrays and registry rows, the removed legacy files and references,
the card text, the tally, and the Ring of Destruction screenshot layout (--layout 27). Part 2 checks the C side: the run's
LAST CARD (effect_skeleton.h, effect_skeleton_ops.c, effect.c), the battle loser in the event (battle_damage_hooks.c,
effect_events.c), and the cross-duelist summon helpers (duel_helpers.c). Part 3 runs the generator's own check.
"""

from __future__ import annotations

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
EVENTS_H = ROOT / "include" / "effect_events.h"
BATTLE_HOOKS_C = ROOT / "src_custom" / "battle_damage_hooks.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
EFFECT_H = ROOT / "include" / "effect.h"

PILOTS = ("RING_OF_DESTRUCTION", "SPHINX_TELEIA", "THESTALOS_THE_FIRESTORM_MONARCH", "AUTONOMOUS_ACTION_UNIT",
          "MAGICIANS_CIRCLE")

# The text printed on each card now (popup_1 and the effect sentence of description.pages).
NEW_TEXT = {
    "RING_OF_DESTRUCTION": "At the start of your opponent's turn: destroy 1 face-up monster they control with ATK at or below "
                           "their LP; both players take damage equal to its original ATK.",
    "SPHINX_TELEIA": "When this card destroys a monster by battle: inflict damage to your opponent equal to half its original DEF.",
    "THESTALOS_THE_FIRESTORM_MONARCH": "When this card is Summoned: your opponent discards 1 random card; if it was a monster, "
                                       "they take damage equal to its Level x 100.",
    "AUTONOMOUS_ACTION_UNIT": "Pay 1500 LP: Special Summon the most recent monster in your opponent's Graveyard to your field "
                              "in Attack Position.",
    "MAGICIANS_CIRCLE": "When an opponent's monster declares an attack: each player Special Summons 1 Spellcaster with 2000 or "
                        "less ATK from their Deck.",
}

REMOVED_FILES = (
    "src_custom/trap_effects/ring_of_destruction.c",
    "include/ring_of_destruction.h",
    "src_custom/activated_effects/thestalos_the_firestorm_monarch.c",
    "src_custom/spell_effects/autonomous_action_unit.c",
    "include/autonomous_action_unit.h",
    "src_custom/trap_effects/magicians_circle.c",
)

# Names the removed hand-written code defined. None may remain outside generated/, debug/ and the manifest.
REMOVED_NAMES = (
    "RingOfDestruction_CheckAfterFieldChange", "TryRingOfDestructionOnMonsterPlacement", "IsRingOfDestructionCard",
    "CanActivateRingOfDestruction", "FieldHasRingOfDestructionTarget", "BeginRingOfDestructionTargeting",
    "TrySelectRingOfDestructionTarget", "CancelRingOfDestructionTargeting", "Duel_CheckRingOfDestructionAfterFieldChange",
    "gRingOfDestructionPending", "DUEL_CURSOR_RING_OF_DESTRUCTION_TARGET",
    "ShouldActivateThestalosTheFirestormMonarchTribute", "ActivateThestalosTheFirestormMonarchTribute",
    "CanActivateTHESTALOS_THE_FIRESTORM_MONARCH", "ActivateTHESTALOS_THE_FIRESTORM_MONARCHEffect",
    "RegisterDynamicEquip(spellZone, summonedZone, AUTONOMOUS_ACTION_UNIT", "AutonomousActionUnit_ResolveBody",
    "CanActivateAutonomousActionUnit", "EffectAutonomousActionUnit", "EffectMAGICIANS_CIRCLE",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_scripts(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


def _card(const: str) -> dict:
    return next(c for c in json.loads(_read(CARD_MANIFEST))["cards"] if c.get("card_const") == const)


class ManifestEntryTests(unittest.TestCase):
    def test_ring_of_destruction_entry(self):
        (entry,) = _manifest_scripts("RING_OF_DESTRUCTION")
        self.assertEqual(entry["trigger"], "TRAP_ON_OPP_TURN_START")
        self.assertEqual(entry["kind"], "TRAP")
        self.assertEqual(entry["steps"][0], {
            "op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True,
            "filter": {"card_kind": "MONSTER", "face_up_only": True, "atk_max_lp": True}})
        self.assertEqual(entry["steps"][1], {"op": "SK_CHANGE_LP", "who": "BOTH",
                                             "amount": {"from": "LAST_CARD", "stat": "ATK", "sign": -1}})

    def test_sphinx_teleia_entry(self):
        (entry,) = _manifest_scripts("SPHINX_TELEIA")
        self.assertEqual(entry["trigger"], "ON_BATTLE_DESTROYS")
        self.assertEqual(entry["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP",
                                           "amount": {"from": "LAST_CARD", "stat": "DEF", "sign": -1, "div": 2}}])

    def test_thestalos_entry(self):
        (entry,) = _manifest_scripts("THESTALOS_THE_FIRESTORM_MONARCH")
        self.assertEqual(entry["trigger"], "ON_SUMMON")
        self.assertEqual(entry["steps"], [
            {"op": "SK_DISCARD", "who": "OPP", "count": 1},
            {"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "LAST_CARD", "stat": "LEVEL", "sign": -1, "mul": 100}}])

    def test_autonomous_action_unit_is_a_normal_spell(self):
        (entry,) = _manifest_scripts("AUTONOMOUS_ACTION_UNIT")
        self.assertEqual((entry["kind"], entry["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertNotIn("stays_on_field", entry)
        self.assertEqual(entry["steps"], [
            {"op": "SK_REQUIRE", "lp_min": 1500},
            {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1500},
            {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "count": 1,
             "filter": {"card_kind": "MONSTER"}}])

    def test_magicians_circle_entry(self):
        (entry,) = _manifest_scripts("MAGICIANS_CIRCLE")
        self.assertEqual((entry["kind"], entry["trigger"]), ("TRAP", "TRAP_ON_ATTACK"))
        spellcaster = {"card_kind": "MONSTER", "type": "SPELLCASTER", "atk_max": 2000}
        self.assertEqual(entry["steps"], [
            {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1, "filter": spellcaster},
            {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "from_who": "OPP", "to_who": "OPP", "count": 1,
             "filter": spellcaster}])

    def test_each_pilot_has_one_entry(self):
        for card in PILOTS:
            self.assertEqual(len(_manifest_scripts(card)), 1, card)


class GeneratedTableTests(unittest.TestCase):
    def setUp(self):
        self.table = _read(TABLE_INC)
        self.registry = _read(REGISTRY_INC)

    def test_last_card_rows(self):
        rows = [
            "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_BOTH, EFFECT_LP_LAST_CARD, EFFECT_LAST_ATK, -1, 0 },",
            "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_LAST_CARD, EFFECT_LAST_DEF | EFFECT_LAST_DIV_2, -1, 0 },",
            "{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, EFFECT_LP_LAST_CARD, EFFECT_LAST_LEVEL, -100, 0 },",
        ]
        for row in rows:
            self.assertIn(row, self.table)

    def test_summon_who_rows(self):
        # Plain summons keep SELF / SELF (the default); Magician's Circle's second step is OPP / OPP; Autonomous takes
        # the opponent's Graveyard for the SELF field.
        self.assertIn("{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_OPP, EFFECT_ZONE_DECK, 1, EFFECT_WHO_OPP, ", self.table)
        self.assertIn("{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_GRAVEYARD, 1, EFFECT_WHO_OPP, ",
                      self.table)
        self.assertIn("{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_DECK, 1, EFFECT_WHO_SELF, 28 },",
                      self.table)

    def test_registry_rows_use_the_trigger_guards(self):
        expected = {
            "RING_OF_DESTRUCTION": "EffectCond_SkelTrapOppTurnStart",
            "SPHINX_TELEIA": "EffectCond_SkelBattleDestroys",
            "THESTALOS_THE_FIRESTORM_MONARCH": "EffectCond_SkelSelfSummoned",
            "MAGICIANS_CIRCLE": "EffectCond_SkeletonGate",
        }
        for card, condition in expected.items():
            block = self.registry[self.registry.index(f"    {card},"):]
            block = block[:block.index("},")]
            self.assertIn(condition, block, card)
        self.assertIn("    AUTONOMOUS_ACTION_UNIT,", self.registry)


class LegacyRemovedTests(unittest.TestCase):
    def test_removed_files_are_absent(self):
        for rel in REMOVED_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_removed_names_are_gone_from_source(self):
        skip = {"debug", "generated"}
        for base in ("src_custom", "include", "asm"):
            for path in (ROOT / base).rglob("*"):
                if not path.is_file() or path.suffix not in (".c", ".h", ".inc", ".s"):
                    continue
                if skip & set(path.parts):
                    continue
                text = path.read_text(encoding="utf-8", errors="replace")
                for name in REMOVED_NAMES:
                    self.assertNotIn(name, text, f"{name} still in {path.relative_to(ROOT)}")

    def test_card_constants_remain_only_in_other_card_references(self):
        # The removed card ids may appear in the manifest, the generated tables, the keep lists and the card constants.
        # No hand-written C under src_custom outside debug/ and generated/ may name them.
        for card in PILOTS:
            for path in (ROOT / "src_custom").rglob("*.c"):
                if {"debug", "generated"} & set(path.parts):
                    continue
                text = path.read_text(encoding="utf-8", errors="replace")
                self.assertNotIn(card, text, f"{card} in {path.relative_to(ROOT)}")

    def test_generated_dispatch_has_no_removed_cases(self):
        cases = _read(ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc")
        self.assertNotIn("EffectRingOfDestruction", cases)
        self.assertNotIn("EffectAutonomousActionUnit", cases)
        gates = _read(ROOT / "src_custom" / "generated" / "spell_activation_gates.c")
        self.assertNotIn("AUTONOMOUS_ACTION_UNIT", gates)

    def test_ring_is_not_a_makyura_trap_or_a_placement_trigger(self):
        makyura = _read(ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c")
        self.assertNotIn("RING_OF_DESTRUCTION", makyura)


class CardTextTests(unittest.TestCase):
    def test_popup_and_effect_sentence_are_the_new_text(self):
        for card, text in NEW_TEXT.items():
            entry = _card(card)
            self.assertEqual(entry["effect_texts"]["popup_1"], text, card)
            self.assertIn(text, entry["description"]["pages"], card)

    def test_old_effect_sentences_are_gone(self):
        pages = {c: _card(c)["description"]["pages"] for c in PILOTS}
        self.assertNotIn("Target 1 face-up monster", pages["RING_OF_DESTRUCTION"])
        self.assertNotIn("equip", pages["AUTONOMOUS_ACTION_UNIT"])
        self.assertNotIn("Tribute Summoned", pages["THESTALOS_THE_FIRESTORM_MONARCH"])
        self.assertNotIn("cannot attack", pages["SPHINX_TELEIA"])
        self.assertIn("Pyramid of Light", pages["SPHINX_TELEIA"])  # the summon procedure sentence stays

    def test_tally_rows_and_total(self):
        tally = _read(TALLY_MD)
        self.assertIn("- `862` effects", tally)  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); CF1 removes five Chrysalis rows (911 - 5); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows (952 - 7)  # V1 removes seven rows (959 - 7)  # A1 removes seven rows (981 - 7)  # G10 removes five rows (1023 - 5)  # G9 removes ten rows (1033 - 10)  # G8 removes six rows (1039 - 6)  # G7 removes eight rows (1047 - 8)  # G6 removes nine rows (1056 - 9)  # G5 removes ten rows (1066 - 10)  # G4 removes eight rows (1074 - 8)  # S7a removes six rows (1150 - 6)  # S6a removes four rows (1159 - 4); S5b removes four rows (1163 - 4)  # C2 removes eight rows (1137 - 8)  # G1 removes six rows (1094 - 6)  # G2 removes seven rows (1088 - 7)
        for name in ("ring_of_destruction.c", "autonomous_action_unit.c", "thestalos_the_firestorm_monarch.c",
                     "magicians_circle.c"):
            self.assertNotIn(name, tally)


class RingLayoutTests(unittest.TestCase):
    def test_layout_is_declared_titled_and_the_27th_entry(self):
        # LB1 appends layouts 64 to 67 after the old last entry: from-the-end indices are four further out.
        # OPT1 appends layout 63 (--layout 63) after the old last entry: from-the-end indices are one further out.
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_RingOfDestruction;", _read(LAYOUTS_H))
        self.assertIn('static const u8 sShot_Title_RingOfDestruction[] APPEND_RODATA = "Ring of Destruction";',
                      _read(MECH_SCRIPTS))
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(len(names), 70)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b: Wild Nature's Release is --layout 33. S7a: White-Horned Dragon is --layout 32; --layout 27 (Ring, S5a); --layout 28 is Limiter Removal (S5b); 29 and 30 are S6a; 31 is S6b
        self.assertEqual(names[26], "sScreenshotLayout_RingOfDestruction")
        self.assertEqual(names[-40], "sScreenshotLayout_PaladinOfWhiteDragon")  # B2 appends Gladius (--layout 38): one entry later. S7b adds Wild Nature's Release after White-Horned; S8 adds Tornado Bird last. B1 appends Dragon's Mirror (--layout 37) last
        self.assertEqual(names[-39], "sScreenshotLayout_WhiteHornedDragon")  # B2 appends Gladius (--layout 38); B1 appends Dragon's Mirror (--layout 37)
        self.assertEqual(names[-41], "sScreenshotLayout_MirrorWall")  # B2 appends Gladius (--layout 38); B1 appends Dragon's Mirror (--layout 37)
        self.assertEqual(names[-43], "sScreenshotLayout_LimiterRemoval")
        self.assertEqual(names[-28], "sScreenshotLayout_MirrorForceAi")  # POS1 appends Book of Moon (--layout 44). 
        self.assertEqual(names[-27], "sScreenshotLayout_BookOfMoon")  # FK1: MIRROR_FORCE_AI appends --layout 43 (PHOTON_GENERATOR_UNIT is --layout 42)  # --layout 41 is the last entry  # S7a adds White-Horned Dragon after Paladin. B1 appends Dragon's Mirror (--layout 37); B2 appends Gladius (--layout 38)
        self.assertEqual(names[-26], "sScreenshotLayout_FirePrincess")  # LPG1: --layout 45
        self.assertEqual(names[-25], "sScreenshotLayout_InvaderOfTheThrone")  # ITT: Invader of the Throne is --layout 46, the last entry
        self.assertEqual(names[-24], "sScreenshotLayout_Fenrir")
        self.assertEqual(names[-23], "sScreenshotLayout_DarklordMarie")  # GY1: Darklord Marie is --layout 48
        self.assertEqual(names[-22], "sScreenshotLayout_DestinyHeroMalicious")  # GY_IGNITION: Destiny HERO - Malicious is --layout 49, the last entry

    def test_layout_board_and_life_points(self):
        text = _read(LAYOUTS_C)
        body = text[text.index("const struct TimedDuelLayout sScreenshotLayout_RingOfDestruction"):]
        self.assertIn("{ TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("{ TD_SET(RING_OF_DESTRUCTION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("  8000,\n  8000,\n  FIELD_NONE,\n  0,\n  2,\n  CARD_NONE,\n", body)  # turnNumber 2, no popups


class CSourceTests(unittest.TestCase):
    """Part 2: the run's LAST CARD and the cross-duelist summon, read from the C source."""

    def test_header_declares_the_last_card(self):
        header = _read(SKELETON_H)
        self.assertIn("#define EFFECT_LP_LAST_CARD 2", header)
        self.assertIn("#define EFFECT_FILTER_ATK_MAX_LP    0x20", header)
        self.assertIn("struct EffectLastCard {", header)
        self.assertIn("struct EffectLastCard *last;", header)
        self.assertIn("void EffectLastCard_Set(struct EffectLastCard *last, u16 cardId, u8 fixedOwner);", header)

    def test_steps_record_the_first_card_they_act_on(self):
        ops = _read(OPS_C)
        self.assertIn("static void NoteLastCard(const struct EffectRunCtx *run, const struct EffectLastCard *snap)", ops)
        self.assertIn("if (run == NULL || run->last == NULL || run->last->stepRecorded || snap->cardId == CARD_NONE)",
                      ops)
        self.assertIn("if (run->last != NULL)\n    run->last->stepRecorded = FALSE;", ops)
        # destroy / return / banish (pick, automatic, event, attacker) and the discards all note, a tribute does not
        self.assertIn("if (act == SK_ACT_TRIBUTE) {\n    result = ActOnFieldZone(act, turnDuelist, zone);", ops)
        self.assertIn("return ActOnFieldZoneNoting(act, OwnerOfZone(zone, step->a0, run->controller), zone, run);", ops)
        self.assertIn("return DiscardRandomNoting(duelist, step->a2, run);", ops)
        self.assertIn("return SendZoneToGraveyardNoting(zone, run->controller, run);", ops)

    def test_random_discard_keeps_the_engine_picks(self):
        ops = _read(OPS_C)
        body = ops[ops.index("static enum DuelActionResult DiscardRandomNoting("):]
        body = body[:body.index("\n}\n")]
        self.assertIn("Duel_PickRandomHandZone(duelist)", body)
        self.assertIn("ClearZoneAndSendMonToGraveyard(slot, duelist);", body)
        self.assertIn("if (!gHideEffectText)\n    UpdateDuelGfxExceptField();", body)

    def test_lp_last_card_amount(self):
        ops = _read(OPS_C)
        body = ops[ops.index("static enum DuelActionResult ChangeLpLastCard("):]
        body = body[:body.index("\n}\n")]
        self.assertIn("if (last == NULL || last->cardId == CARD_NONE || !last->isMonster)", body)
        self.assertIn("return DUEL_ACTION_NO_TARGET;", body)
        self.assertIn("value *= 100;", body)
        self.assertIn("amount /= 2;", body)
        self.assertIn("amount = (s32)value * (s32)step->s0;", body)
        self.assertIn("return Duel_ChangeLp(duelist, amount, TRUE);", ops)
        self.assertIn("if (step->a1 == EFFECT_LP_LAST_CARD)\n    return ChangeLpLastCard(duelist, step, run);", ops)

    def test_gate_passes_last_card_amounts(self):
        ops = _read(OPS_C)
        # SK_CHANGE_LP falls through to the default: TRUE (its value is known only at resolve time).
        gate = ops[ops.index("u8 EffectSkeleton_StepHasTargetAfter("):]
        gate = gate[:gate.index("\n}\n")]
        self.assertIn("  default:\n    return TRUE;", gate)
        self.assertNotIn("case EFFECT_SCRIPT_SK_CHANGE_LP:", gate)

    def test_atk_max_lp_filter(self):
        ops = _read(OPS_C)
        self.assertIn("static u8 AtkAtOrBelowControllerLp(const struct DuelCard *zone)", ops)
        self.assertIn("if ((filter->flags & EFFECT_FILTER_ATK_MAX_LP) && !AtkAtOrBelowControllerLp(zone))", ops)
        self.assertIn("return (s32)Duel_GetZoneFinalAtk(field) <= (s32)gDuelLifePoints[fixedDuelist];", ops)

    def test_special_summon_from_and_to(self):
        ops = _read(OPS_C)
        self.assertIn("summonTurn = WhoDuelistAt(step->a0, 0, controller);", ops)
        self.assertIn("fromTurn = WhoDuelistAt(SummonFromWhoOf(step), 0, controller);", ops)  # s0 low byte: from_who
        self.assertIn("opts.mode = SummonModeOf(step);", ops)  # s0 high byte: the position (ATTACK / DEFENSE / SET)
        self.assertIn("fromTurn = WhoDuelistAt(SummonFromWhoOf(&plain), 0, controller);", ops)
        self.assertIn("Duel_SpecialSummonFromDeckFor(fromTurn, summonTurn,", ops)
        self.assertIn("Duel_SpecialSummonFromHandZoneFor(fromTurn, summonTurn, (s8)index, opts);", ops)
        self.assertIn("GraveyardExpand_RemoveAtTurn(fromTurn, (u8)index);", ops)
        self.assertIn("result = Duel_SpecialSummonMonsterId(summonTurn, cardId, opts);", ops)
        self.assertIn("if (!SummonWhoOk(&plain))\n      return FALSE;", ops)

    def test_generator_writes_summon_who_into_a0_and_s0(self):
        gen = _read(GENERATOR)
        self.assertIn('a0 = _summon_duelist(step.get("to_who", "SELF"), "to_who", where)', gen)
        self.assertIn("s0 = _summon_s0(step, where)", gen)
        self.assertIn('who = _summon_duelist(step.get("from_who", "SELF"), "from_who", where)', gen)

    def test_run_starts_with_the_battle_loser(self):
        effect = _read(EFFECT_C)
        self.assertIn("static void SetRunLastCard(struct EffectRunCtx *run, const struct EffectCtx *ctx)", effect)
        self.assertIn("if (ev != NULL && ev->type == EFFECT_EVENT_ON_BATTLE_DESTROYS && ev->param != CARD_NONE)", effect)
        self.assertIn("EffectLastCard_Set(run->last, ev->param, ev->flags);", effect)
        self.assertIn("run->last = NULL;", effect)  # the target gate keeps no storage
        self.assertIn("SetRunLastCard(&run, ctx);", effect)
        scripts = _read(SCRIPTS_C)
        self.assertIn("run.last = &last;", scripts)

    def test_battle_event_carries_the_loser(self):
        hooks = _read(BATTLE_HOOKS_C)
        self.assertIn("EmitBattleDestroysFor(DUEL_OPPONENT, gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16],\n"
                      "                              destroyedId, DUEL_PLAYER);", hooks)
        self.assertIn("EmitBattleDestroysFor(DUEL_PLAYER, gFixedZones[sActionData.playerMonsterRow][sActionData.unkA],\n"
                      "                              destroyedId, DUEL_OPPONENT);", hooks)
        self.assertIn("EffectEvent_EmitBattleDestroys(winnerDuelist, winner->id, winner, loserCardId, loserDuelist);", hooks)
        events = _read(EVENTS_C)
        self.assertIn("ev.flags = loserDuelist;", events)
        self.assertIn("ev.param = loserCardId;", events)
        self.assertIn("void EffectEvent_EmitBattleDestroys(u8 winnerDuelist, u16 cardId, struct DuelCard *zone, u16 loserCardId,",
                      _read(EVENTS_H))

    def test_event_handler_no_longer_checks_the_ring(self):
        self.assertNotIn("Duel_CheckRingOfDestructionAfterFieldChange", _read(EVENTS_C))

    def test_duel_helpers_have_the_cross_duelist_summons(self):
        helpers = _read(DUEL_HELPERS_C)
        self.assertIn("enum DuelActionResult Duel_SpecialSummonFromDeckFor(u8 deckDuelist, u8 summonDuelist, u16 cardId,",
                      helpers)
        self.assertIn("enum DuelActionResult Duel_SpecialSummonFromHandZoneFor(u8 handDuelist, u8 summonDuelist, s8 handZone,",
                      helpers)
        self.assertIn("return Duel_SpecialSummonFromDeckFor(duelist, duelist, cardId, opts);", helpers)
        self.assertIn("return Duel_SpecialSummonFromHandZoneFor(duelist, duelist, handZone, opts);", helpers)
        self.assertIn("Duel_FixedMonsterRowForDuelist(DUEL_PLAYER)", _read(OPS_C))
        self.assertIn("Duel_SpecialSummonFromDeckFor", _read(DUEL_HELPERS_H))
        self.assertIn("Duel_SpecialSummonFromHandZoneFor", _read(DUEL_HELPERS_H))


class GeneratorCheckTests(unittest.TestCase):
    def test_generator_samples_and_rejections_pass(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"],
                                capture_output=True, text=True, cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, result.stderr + result.stdout)
        self.assertIn("LAST_CARD and summon-who ok (5 samples, 14 rejections)", result.stdout)


if __name__ == "__main__":
    unittest.main()
