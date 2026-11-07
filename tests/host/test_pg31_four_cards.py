"""PG31: Jar Robber, Seven Tools of the Bandit, Exchange of the Spirit and Wave-Motion Cannon as skeleton entries.

Pins the manifest shapes and the new encodings (TRAP_ON_OPP_SPELL event_filter, TRAP_ON_TRAP, once_per_duel and
EFFECT_FLAG_ONCE_PER_DUEL, SK_REQUIRE both_gy_min, SK_SWAP_DECK_GRAVEYARD, SPELL_IGNITION and THIS_COUNTER), the legacy files and
hook calls gone, the once-per-duel RAM (AI backup size unchanged), the tally, the triage and missing-block records, the card text
and the emulator layouts 215-223. Counts and end positions are not pinned: entries and layouts are found with
tests/host/layout_helpers.py.
"""

import json
import re
import unittest
from pathlib import Path

from layout_helpers import (SCRIPTS_MANIFEST, TALLY_MD, layout_index, mechanics_symbols, read_text, registry_rows_fields,
                            tally_rows)

ROOT = Path(__file__).resolve().parents[2]
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_DATA = ROOT / "tools" / "card_data_manifest.json"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
ONCE_H = ROOT / "include" / "effect_once_per_duel.h"
ONCE_C = ROOT / "src_custom" / "effect_system" / "effect_once_per_duel.c"
DECK_GY_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_deck_gy.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
SPELL_HOOKS_C = ROOT / "src_custom" / "spell_effect_hooks.c"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
TRAP_EFFECTS_HOOKS_C = ROOT / "src_custom" / "trap_effects_hooks.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
INIT_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
BACKROW_C = ROOT / "src_custom" / "duel_activated_backrow.c"
UI_C = ROOT / "src_custom" / "wave_motion_cannon_ui.c"
WMC_H = ROOT / "include" / "wave_motion_cannon.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
CARD_EFFECT_TEXTS_H = ROOT / "include" / "constants" / "card_effect_texts.h"
CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"

CARDS = ("JAR_ROBBER", "SEVEN_TOOLS_OF_THE_BANDIT", "EXCHANGE_OF_THE_SPIRIT", "WAVE_MOTION_CANNON")
LEGACY_FILES = [
    "src_custom/trap_effects/jar_robber.c", "include/jar_robber.h",
    "src_custom/trap_effects/seven_tools_of_the_bandit.c", "include/seven_tools_of_the_bandit.h",
    "src_custom/trap_effects/exchange_of_the_spirit.c",
    "src_custom/spell_effects/wave_motion_cannon.c",
]
LEGACY_SYMBOLS = ["TryJarRobberPotOfGreedCounter", "EffectSevenToolsOfTheBandit", "TRAP_SEVEN_TOOLS_OF_THE_BANDIT",
                  "TRAP_JAR_ROBBER", "EffectEXCHANGE_OF_THE_SPIRIT", "ExchangeOfTheSpirit_ResetDuelState",
                  "gExchangeOfTheSpiritUsed", "AgeWaveMotionCannonTurns", "IsChargedWaveMotionCannon",
                  "EffectWaveMotionCannon", "FireWaveMotionCannon"]
LAYOUT_NAMES = ["PG31JarRobber", "PG31JarRobberControl", "PG31SevenTools", "PG31SevenToolsControl", "PG31Exchange",
                "PG31ExchangeLowGy", "PG31WaveMotionCannon", "PG31WaveMotionCannonNoStandby", "PG31WaveMotionCannonAi",
                "PG31WaveMotionCannonUncharged", "PG31SevenToolsPlayer"]


def _manifest_rows(card_id: str) -> list[dict]:
    return [s for s in json.loads(read_text(SCRIPTS_MANIFEST)).get("scripts", []) if s.get("cardId") == card_id]


def _row(card_id: str, trigger: str) -> dict:
    rows = [s for s in _manifest_rows(card_id) if s.get("trigger") == trigger]
    assert len(rows) == 1, (card_id, trigger)
    return rows[0]


class ManifestShapes(unittest.TestCase):
    def test_jar_robber_is_a_trap_event_row_on_the_opponents_spell_with_the_pot_filter(self):
        row = _row("JAR_ROBBER", "TRAP_ON_OPP_SPELL")
        self.assertEqual(row["kind"], "TRAP")
        self.assertEqual(row["event_filter"], {"card_kind": "SPELL", "card_id": "POT_OF_GREED"})
        self.assertEqual(row["steps"], [{"op": "SK_NEGATE"}, {"op": "SK_DRAW", "who": "SELF", "count": 1}])
        self.assertEqual(len(_manifest_rows("JAR_ROBBER")), 1)

    def test_seven_tools_pays_then_negates_a_trap_activation(self):
        row = _row("SEVEN_TOOLS_OF_THE_BANDIT", "TRAP_ON_TRAP")
        self.assertEqual(row["kind"], "TRAP")
        self.assertEqual(row["steps"], [{"op": "SK_REQUIRE", "lp_min": 1000},
                                        {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1000},
                                        {"op": "SK_NEGATE"}])
        self.assertNotIn("event_filter", row)

    def test_exchange_is_a_once_per_duel_manual_trap_activation(self):
        row = _row("EXCHANGE_OF_THE_SPIRIT", "ACTIVATE")
        self.assertEqual(row["kind"], "TRAP")
        self.assertTrue(row["once_per_duel"])
        self.assertEqual(row["steps"], [{"op": "SK_REQUIRE", "both_gy_min": 15}, {"op": "SK_REQUIRE", "lp_min": 1000},
                                        {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -1000},
                                        {"op": "SK_SWAP_DECK_GRAVEYARD", "who": "BOTH"}])

    def test_wave_motion_cannon_has_placement_counter_and_fire_rows(self):
        rows = {s["trigger"]: s for s in _manifest_rows("WAVE_MOTION_CANNON")}
        self.assertEqual(set(rows), {"ACTIVATE", "ON_STANDBY", "SPELL_IGNITION"})
        self.assertEqual(rows["ACTIVATE"]["steps"], [])
        self.assertTrue(rows["ACTIVATE"]["stays_on_field"])
        self.assertEqual(rows["ON_STANDBY"]["steps"], [{"op": "SK_STAGE", "mode": "SELF_PERM", "amount": 1}])
        self.assertFalse(rows["ON_STANDBY"].get("show_text", True))
        self.assertEqual(rows["SPELL_IGNITION"]["steps"],
                         [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": {"from": "THIS_COUNTER", "sign": -1, "mul": 1000}},
                          {"op": "SK_SEND_SELF_TO_GY"}])
        self.assertTrue(rows["SPELL_IGNITION"]["stays_on_field"])

    def test_card_data_popups_are_the_approved_text_and_legacy_trap_ids_are_gone(self):
        cards = {c["card_const"]: c for c in json.loads(read_text(CARD_DATA))["cards"]}
        self.assertEqual(cards["JAR_ROBBER"]["trapEffect"], 0)
        self.assertEqual(cards["SEVEN_TOOLS_OF_THE_BANDIT"]["trapEffect"], 0)
        self.assertEqual(cards["JAR_ROBBER"]["effect_texts"]["popup_1"], cards["JAR_ROBBER"]["description"]["pages"])
        self.assertEqual(cards["SEVEN_TOOLS_OF_THE_BANDIT"]["effect_texts"]["popup_1"],
                         cards["SEVEN_TOOLS_OF_THE_BANDIT"]["description"]["pages"])
        self.assertEqual(cards["WAVE_MOTION_CANNON"]["effect_texts"]["popup_1"], cards["WAVE_MOTION_CANNON"]["description"]["pages"])
        # Exchange of the Spirit: popup_1 and popup_2 together are the approved text (the enum keeps popup_2).
        ex = cards["EXCHANGE_OF_THE_SPIRIT"]["effect_texts"]
        self.assertEqual(ex["popup_1"] + " " + ex["popup_2"], cards["EXCHANGE_OF_THE_SPIRIT"]["description"]["pages"])


class GeneratorEncodings(unittest.TestCase):
    def test_new_trigger_guards_and_flags_are_declared(self):
        self.assertIn("u8 EffectCond_SkelTrapOppTrap(struct EffectCtx *ctx);", read_text(ROOT / "include" / "effect_skeleton.h"))
        self.assertIn("EFFECT_FLAG_ONCE_PER_DUEL = 1 << 12", read_text(EFFECT_H))
        self.assertIn("#define EFFECT_CODE_SPELL_IGNITION 0xFC", read_text(EFFECT_H))
        self.assertIn("EFFECT_REQ_BOTH_GY_MIN", read_text(EFFECT_SKELETON_H))
        self.assertIn("EFFECT_LP_THIS_COUNTER 6", read_text(EFFECT_SKELETON_H))
        self.assertIn("EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD", read_text(EFFECT_SCRIPTS_H))

    def test_new_op_is_appended_after_the_last_op(self):
        text = read_text(EFFECT_SCRIPTS_H)
        self.assertLess(text.index("EFFECT_SCRIPT_SK_TIMED_GRANT"), text.index("EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD"))

    def test_row_flags_carry_the_once_per_duel_and_spell_ignition_codes(self):
        rows = registry_rows_fields(read_text(ROOT / "src_custom" / "generated" / "effect_registry.inc"))
        exchange = [r for r in rows if r and r[0] == "EXCHANGE_OF_THE_SPIRIT"]
        self.assertTrue(any("EFFECT_FLAG_ONCE_PER_DUEL" in r[5] for r in exchange), exchange)
        wmc = [r for r in rows if r and r[0] == "WAVE_MOTION_CANNON"]
        self.assertTrue(any(r[3] == "EFFECT_CODE_SPELL_IGNITION" for r in wmc), wmc)
        seven = [r for r in rows if r and r[0] == "SEVEN_TOOLS_OF_THE_BANDIT"]
        self.assertTrue(any(r[3] == "EFFECT_EVENT_ON_CARD_ACTIVATE" and r[6] == "EffectCond_SkelTrapOppTrap" for r in seven))

    def test_generator_refuses_the_new_shapes(self):
        gen = (ROOT / "tools" / "generate_effect_scripts.py").read_text(encoding="utf-8")
        for fragment in ("once_per_duel must be true",
                         "who must be BOTH", "only for an ACTIVATE entry",
                         "SPELL_IGNITION needs stays_on_field true",
                         "a THIS_COUNTER amount is only valid in a SPELL_IGNITION entry",
                         "check_pg31_four_cards"):
            self.assertIn(fragment, gen)


class Legacy(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_legacy_symbols_are_gone_from_src_custom_and_include(self):
        for path in list((ROOT / "src_custom").rglob("*.c")) + list((ROOT / "src_custom").rglob("*.h")) + \
                list((ROOT / "include").rglob("*.h")):
            if "generated" in path.parts:
                continue
            text = path.read_text(encoding="utf-8", errors="replace")
            for symbol in LEGACY_SYMBOLS:
                self.assertNotIn(symbol, text, f"{symbol} still in {path.relative_to(ROOT)}")

    def test_hooks_no_longer_call_the_legacy_card(self):
        self.assertNotIn("TryJarRobberPotOfGreedCounter", read_text(SPELL_HOOKS_C))
        self.assertNotIn("case WAVE_MOTION_CANNON:", read_text(SPELL_HOOKS_C))
        spell_type = read_text(CARD_HOOKS_C).split("int GetSpellType__Replacement", 1)[1][:1200]
        self.assertNotIn("WAVE_MOTION_CANNON", spell_type)
        self.assertNotIn("AgeWaveMotionCannonTurns", read_text(TURN_HOOKS_C))
        self.assertNotIn("EffectSevenToolsOfTheBandit", read_text(TRAP_EFFECTS_HOOKS_C))
        self.assertNotIn("TRAP_SEVEN_TOOLS_OF_THE_BANDIT", read_text(TRAP_HOOKS_C))
        self.assertNotIn("EXCHANGE_OF_THE_SPIRIT trap effect", read_text(TRAP_HOOKS_C))

    def test_spell_ignition_placement_and_fire_are_in_the_activation_path(self):
        text = read_text(SPELL_HOOKS_C)
        self.assertIn("Effect_HasSpellIgnition(gSpellEffectData.id)", text)
        self.assertIn("Effect_TryActivateSpellIgnition(gSpellEffectData.id, ignitionZone)", text)
        self.assertIn("Duel_ActivateContinuousZone(ignitionZone)", text)
        self.assertIn("kind == EFFECT_KIND_SPELL && Effect_SpellIgnitionCharged(zone) && Effect_HasSpellIgnition(cardId)",
                      read_text(EFFECT_C))

    def test_no_face_up_stays_on_field_spell_is_selectable_except_spell_ignition(self):
        text = read_text(BACKROW_C)
        self.assertIn("!Effect_HasSpellIgnition(zone->id)", text)

    def test_wave_motion_counter_display_keeps_only_the_ui(self):
        ui = read_text(UI_C)
        self.assertIn("RefreshAllWaveMotionCannonFieldCounters", ui)
        self.assertIn("zone->permStage", ui)
        self.assertNotIn("isLocked", ui)
        header = read_text(WMC_H)
        self.assertIn("RefreshAllWaveMotionCannonFieldCounters", header)
        self.assertNotIn("IsCharged", header)

    def test_zero_counter_is_no_target_and_the_ai_uses_the_gate(self):
        ops = read_text(OPS_C)
        self.assertIn("if (plain.op == EFFECT_SCRIPT_SK_CHANGE_LP && plain.a1 == EFFECT_LP_THIS_COUNTER)", ops)
        self.assertIn("return run->source != NULL && run->source->permStage > 0;", ops)
        ai = read_text(ROOT / "src_custom" / "ai_spell_targets.c")
        self.assertIn("Effect_QueryShouldActivateAt(zone->id, EFFECT_KIND_SPELL, zone) == EFFECT_SHOULD_YES", ai)
        self.assertIn("AiSpellZoneCanActivate(zone)", read_text(ROOT / "src_custom" / "ai_hooks.c"))

    def test_stage_self_counts_a_charged_spell_only_for_perm(self):
        text = read_text(OPS_C)
        self.assertIn("GetTypeGroup(zone->id) != TYPE_GROUP_SPELL", text)
        self.assertIn("step->a1 != EFFECT_STAGE_SELF_PERM", text)
        self.assertIn("!Effect_SpellIgnitionCharged(zone)", text)


class RamAndAiBackup(unittest.TestCase):
    def test_once_per_duel_byte_replaces_the_legacy_byte(self):
        ram = read_text(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectOncePerDuelKeys, 0x10", ram)  # INF20: keyed table
        self.assertIn("_kernel_malloc_ewram_array gEffectOncePerDuelMask, 0x8", ram)
        self.assertIn("_kernel_malloc_ewram gEffectOncePerDuelCount, 1", ram)
        self.assertNotIn("gExchangeOfTheSpiritUsed", ram)
        backup = read_text(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gEffectOncePerDuelKeys, AI_SIM_SIZE_ONCE_PER_DUEL_KEYS)", backup)
        self.assertIn("AiSimEffectBackupIn(b, gEffectOncePerDuelMask, AI_SIM_SIZE_ONCE_PER_DUEL_MASK)", backup)
        self.assertIn("#define AI_SIM_SIZE_ONCE_PER_DUEL_COUNT    0x1", backup)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6BF", read_text(AI_BACKUP_H))
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6BF", ram)

    def test_once_per_duel_store_and_reset(self):
        self.assertIn("gEffectOncePerDuelKeys", read_text(ONCE_H))
        self.assertIn("EffectOncePerDuel_ResetDuelState", read_text(INIT_HOOKS_C))
        self.assertIn("EffectOncePerDuel_ResetDuelState(void)", read_text(ONCE_C))
        self.assertIn("EffectOncePerDuel_ResetDuelState();", read_text(INIT_HOOKS_C))

    def test_swap_op_skips_the_ai_batch_simulation_and_shuffles(self):
        text = read_text(DECK_GY_C)
        self.assertIn("if (AiSimSuppressesGraveyardMutations())", text)
        self.assertIn("Duel_ShuffleDeckFromDrawn", text)
        self.assertIn("gDuelDecks[fixedDuelist].cardsDrawn = 0;", text)


class Triage(unittest.TestCase):
    def test_four_cards_are_converted_in_pg31(self):
        triage = {e["const"]: e for e in json.loads(read_text(TRIAGE))}
        for card in CARDS:
            self.assertEqual(triage[card]["status"], "CONVERTED", card)
            self.assertEqual(triage[card]["batch"], "PG31", card)
            self.assertEqual(triage[card]["commit"], "PG31", card)
            self.assertIsNone(triage[card]["missing"], card)

    def test_missing_blocks_drop_the_cards_and_record_the_blocks(self):
        missing = json.loads(read_text(MISSING))
        listed = {c["cardId"] for c in missing["cards"]}
        for card in CARDS:
            self.assertNotIn(card, listed)
        blocks = {b["block"] for b in missing["progress"]["built"] if b.get("commit") == "PG31"}
        self.assertTrue({"TRAP_ON_TRAP", "SK_SWAP_DECK_GRAVEYARD", "SPELL_IGNITION", "SK_CHANGE_LP_THIS_COUNTER"} <= blocks, blocks)


class Notes(unittest.TestCase):
    def test_each_converted_card_has_its_design_note_on_a_manifest_entry(self):
        notes = json.loads(read_text(NOTES))["notes"]
        for card in CARDS:
            entries = {n["entry"] for n in notes[card]}
            manifest = {s["trigger"] for s in _manifest_rows(card)}
            self.assertTrue(entries <= manifest, (card, entries, manifest))
            for n in notes[card]:
                self.assertNotIn("comment", n)


class Tally(unittest.TestCase):
    def test_the_four_hook_files_are_not_in_the_tally(self):
        text = read_text(TALLY_MD)
        for name in ("Jar Robber", "Seven Tools of the Bandit", "Exchange Of The Spirit", "Wave Motion Cannon"):
            self.assertFalse([r for r in tally_rows(text) if f"`{name}`" in r], name)


class Layouts(unittest.TestCase):
    def test_pg31_layouts_are_in_the_mechanics_table_after_the_pg30_ones(self):
        symbols = mechanics_symbols()
        pg30_last = max(layout_index(s, symbols) for s in symbols if "PG30" in s)
        indexes = [layout_index(f"sScreenshotLayout_{n}", symbols) for n in LAYOUT_NAMES]
        self.assertTrue(all(i > pg30_last for i in indexes))
        self.assertEqual(indexes, sorted(indexes))

    def test_each_pg31_layout_has_a_definition_and_a_title(self):
        text = read_text(LAYOUTS_C)
        for name in LAYOUT_NAMES:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", text)
            self.assertIn(f"sShot_Title_{name}", read_text(ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"))

    def test_jar_robber_control_layout_has_no_robber(self):
        text = read_text(LAYOUTS_C)
        block = text[text.index("sScreenshotLayout_PG31JarRobberControl APPEND_RODATA"):]
        block = block[:block.index("};")]
        self.assertNotIn("JAR_ROBBER", block)


class CardIds(unittest.TestCase):
    def test_constants_exist_for_the_filters_and_decks(self):
        ids = read_text(CARD_IDS_H)
        for name in ("POT_OF_GREED", "JAR_ROBBER", "SEVEN_TOOLS_OF_THE_BANDIT", "EXCHANGE_OF_THE_SPIRIT",
                     "WAVE_MOTION_CANNON", "DUST_TORNADO", "SOLEMN_JUDGMENT", "BLUE_EYES_ULTIMATE_DRAGON"):
            self.assertIn(f"#define {name} ", ids, name)


if __name__ == "__main__":
    unittest.main()
