"""PG44: Pandemonium and Double Spell are skeleton cards (a RULE flag, the Field Spell's destruction and terrain revert, the optional
search row on any card's send, and the Double Spell copy op); Divine Serpent Geh and Stronghold the Moving Fortress are DEFERRED
(their legacy and missing blocks stay recorded).

Checks the wiring, not the counts or end positions: the RULE bit and its generator name, the two new ops and their encodings, the new
trigger, filter key and decider, the rule that replaced nothing (no legacy readers), the legacy files and RAM removed, the two deferrals,
the triage and missing-block records, and the PG44 layouts.
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_H = ROOT / "include" / "effect.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
COPY_H = ROOT / "include" / "effect_copy_spell.h"
COPY_C = ROOT / "src_custom" / "effect_system" / "effect_copy_spell.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
HOOKS_803 = ROOT / "src_custom" / "code_803F02C_hooks.c"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
DOC = ROOT / "documentation" / "effect-data-system.md"

LEGACY_FILES = (
    ROOT / "src_custom" / "spell_effects" / "pandemonium.c",
    ROOT / "include" / "pandemonium.h",
    ROOT / "src_custom" / "spell_effects" / "double_spell.c",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _rows(name: str, cards: list) -> list:
    return [s for s in cards if s.get("cardId") == name]


class Pg44Rule(unittest.TestCase):
    def test_no_archfiend_upkeep_is_bit_38_and_negate_stays_37(self):
        text = _read(EFFECT_H)
        self.assertIn("#define EFFECT_RULE_NO_ARCHFIEND_UPKEEP ((u64)1 << 38)", text)
        self.assertIn("#define EFFECT_RULE_NEGATE_SPELL_EFFECTS ((u64)1 << 37)", text)

    def test_generator_names_the_rule_as_a_global_flag_of_a_spell(self):
        text = _read(GENERATOR)
        self.assertIn('"NO_ARCHFIEND_UPKEEP"', text)
        self.assertIn("NO_ARCHFIEND_UPKEEP is a global flag of a Spell card", text)

    def test_registry_carries_the_rule_on_pandemonium_only(self):
        text = _read(REGISTRY_INC)
        self.assertRegex(text, r"\{ PANDEMONIUM, EFFECT_RULE_NO_ARCHFIEND_UPKEEP, 0, 0 \}")
        self.assertEqual(len(re.findall(r"EFFECT_RULE_NO_ARCHFIEND_UPKEEP", text)), 1)

    def test_the_rule_has_no_reader_because_no_archfiend_standby_cost_exists(self):
        # The waiver has nothing to waive: no Archfiend monster charges a Standby LP cost in the card data or the manifests.
        manifest = json.loads(_read(MANIFEST))
        standby = [s for s in manifest["scripts"] if s.get("trigger") in ("ON_STANDBY", "GY_STANDBY")]
        names = [s["cardId"] for s in standby]
        self.assertNotIn("RED_DRAGON_ARCHFIEND", names)
        self.assertNotIn("WEISS_LIGHTSWORN_ARCHFIEND", names)


class Pg44Ops(unittest.TestCase):
    def test_both_ops_are_appended_after_pay_or_destroy_self(self):
        header = _read(SCRIPTS_H)
        self.assertRegex(header, r"EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF,[\s\S]*?EFFECT_SCRIPT_SK_REVERT_FIELD,[\s\S]*?"
                                 r"EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};")

    def test_both_ops_are_named_in_the_generator(self):
        text = _read(GENERATOR)
        self.assertIn('"SK_REVERT_FIELD": "EFFECT_SCRIPT_SK_REVERT_FIELD"', text)
        self.assertIn('"SK_COPY_SPELL_FROM_OPP_GY": "EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY"', text)

    def test_both_ops_are_dispatched_listed_and_gated(self):
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_REVERT_FIELD:\n    return RevertFieldOp();", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY:\n    return EffectSkeleton_CopySpellFromOppGy(run);", ops)
        self.assertIn("op == EFFECT_SCRIPT_SK_REVERT_FIELD || op == EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY:\n    return EffectSkeleton_CopySpellFromOppGyHolds(run);", ops)

    def test_copy_op_lives_in_its_own_file_and_runs_the_legacy_dispatch(self):
        text = _read(COPY_C)
        self.assertIn("ActivateSpellEffect();", text)
        self.assertIn("ClearZoneAndSendMonToGraveyard(spellZone, ACTIVE_DUELIST);", text)
        self.assertIn("EffectSkeleton_CopySpellFromOppGy(const struct EffectRunCtx *run)", text)
        self.assertIn("EffectSkeleton_CopySpellFromOppGy", _read(COPY_H))

    def test_skeleton_sends_do_not_destroy_a_zone_that_holds_another_card(self):
        ops = _read(OPS_C)
        self.assertIn("run->source->id != run->cardId", ops)

    def test_level_lt_last_is_a_flag_bit_read_by_the_matcher(self):
        self.assertIn("#define EFFECT_FILTER2_LEVEL_LT_LAST 0x40", _read(SKELETON_H))
        ops = _read(OPS_C)
        self.assertIn("(filter->flags2 & EFFECT_FILTER2_LEVEL_LT_LAST) && !LevelBelowLastHolds(cardId, run)", ops)
        self.assertIn("SearchGateHolds(controller, &plain, run, handFreed)", ops)  # INF15 F1: the gate takes handFreed
        self.assertIn('"level_lt_last"', _read(GENERATOR))


class Pg44Trigger(unittest.TestCase):
    def test_the_sent_to_gy_trigger_guard_exists_and_is_declared(self):
        self.assertIn("u8 EffectCond_SkelAnySentToGy(struct EffectCtx *ctx)", _read(TRIGGERS_C))
        self.assertIn("u8 EffectCond_SkelAnySentToGy(struct EffectCtx *ctx);", _read(SKELETON_H))

    def test_the_run_starts_with_the_sent_card_as_last_card(self):
        text = _read(EFFECT_C)
        self.assertIn("ev->type == EFFECT_EVENT_ON_SENT_TO_GY && ev->cardId != CARD_NONE && ev->cardId != run->cardId", text)

    def test_the_generator_has_the_trigger_decider_and_from_cause(self):
        text = _read(GENERATOR)
        self.assertIn('"ON_ANY_SENT_TO_GY": TriggerSpec("MANIFEST"', text)
        self.assertIn('DECIDER_EVENT_OWNER = "EVENT_OWNER"', text)
        self.assertIn('"ON_ANY_SENT_TO_GY"', text.split("SENT_TO_GY_TRIGGERS = ")[1].split("\n")[0])

    def test_the_guard_checks_the_owner_backrow_copy_and_the_event_zone(self):
        text = _read(TRIGGERS_C)
        body = text.split("u8 EffectCond_SkelAnySentToGy(struct EffectCtx *ctx)")[1].split("\n}\n")[0]
        self.assertIn("FaceUpBackrowCopyAnySide(ctx->effect->cardId)", body)
        self.assertIn("ctx->zone = zone;", body)
        self.assertIn("EFFECT_EVENT_SENT_FROM_FIELD", body)


class Pg44Manifest(unittest.TestCase):
    def setUp(self):
        self.scripts = json.loads(_read(MANIFEST))["scripts"]
        self.effects = json.loads(_read(MANIFEST))["effects"]

    def test_pandemonium_rows(self):
        rows = _rows("PANDEMONIUM", self.scripts)
        triggers = [r.get("trigger") for r in rows]
        self.assertEqual(sorted(triggers), sorted(["RULE", "ACTIVATE", "ON_ANY_SENT_TO_GY"]))
        search = next(r for r in rows if r.get("trigger") == "ON_ANY_SENT_TO_GY")
        self.assertEqual(search["decider"], "EVENT_OWNER")
        self.assertIs(search["optional"], True)
        self.assertEqual(search["from"], "FIELD")
        self.assertEqual(search["cause"], "EFFECT")
        self.assertEqual(search["steps"][0]["op"], "SK_SEARCH")
        self.assertIs(search["steps"][0]["filter"]["level_lt_last"], True)
        act = next(r for r in rows if r.get("trigger") == "ACTIVATE")
        self.assertEqual([st["op"] for st in act["steps"]], ["SK_DESTROY", "SK_REVERT_FIELD"])

    def test_double_spell_row(self):
        rows = _rows("DOUBLE_SPELL", self.scripts)
        self.assertEqual(len(rows), 1)
        steps = rows[0]["steps"]
        self.assertEqual([st["op"] for st in steps], ["SK_DISCARD", "SK_COPY_SPELL_FROM_OPP_GY"])
        self.assertEqual(steps[0]["filter"], {"card_kind": "SPELL"})

    def test_pandemonium_legacy_effect_row_is_gone(self):
        self.assertEqual([e for e in self.effects if e.get("cardId") == "PANDEMONIUM"], [])


class Pg44Legacy(unittest.TestCase):
    def test_legacy_files_are_removed(self):
        for path in LEGACY_FILES:
            self.assertFalse(path.exists(), msg=path.name)

    def test_no_legacy_include_or_hook_is_left(self):
        self.assertNotIn('#include "pandemonium.h"', _read(EFFECT_C))
        self.assertNotIn("Pandemonium_ResetDuelState", _read(HOOKS_803))

    def test_legacy_pandemonium_ram_is_removed_from_map_and_backup(self):
        self.assertNotIn("gPandemoniumSearchMaxLevel", _read(RAM_MAP))
        self.assertNotIn("gPandemoniumSearchMaxLevel", _read(AI_BACKUP_C))
        self.assertNotIn("PANDEMONIUM_SEARCH_MAX_LEVEL", _read(AI_BACKUP_C))

    def test_ai_backup_size_is_the_ram_map_value(self):
        ram = _read(RAM_MAP)
        header = _read(AI_BACKUP_H)
        size = re.search(r"\.set AI_SIM_EFFECT_BACKUP_BYTES, (0x[0-9A-Fa-f]+)", ram).group(1)
        self.assertEqual(int(size, 16), int(re.search(r"#define AI_SIM_EFFECT_BACKUP_BYTES (0x[0-9A-Fa-f]+)", header).group(1), 16))


class Pg44Records(unittest.TestCase):
    def test_triage_status(self):
        triage = {e["const"]: e for e in json.loads(_read(TRIAGE))}
        for name in ("DOUBLE_SPELL", "PANDEMONIUM"):
            self.assertEqual(triage[name]["status"], "CONVERTED", msg=name)
            self.assertEqual(triage[name]["batch"], "PG44", msg=name)
            self.assertIsNone(triage[name]["missing"], msg=name)
        for name in ("DIVINE_SERPENT_GEH", "STRONGHOLD_THE_MOVING_FORTRESS"):
            self.assertEqual(triage[name]["status"], "DEFERRED", msg=name)
            self.assertIn("Not converted (PG44)", triage[name]["missing"], msg=name)

    def test_missing_blocks_moves_double_spell_and_keeps_the_deferred_card(self):
        data = json.loads(_read(MISSING))
        listed = [c["cardId"] for c in data["cards"]]
        self.assertNotIn("DOUBLE_SPELL", listed)
        self.assertIn("DIVINE_SERPENT_GEH", listed)
        built = [b for b in data["built"] if b.get("batch") == "PG44"]
        self.assertEqual(len(built), 1)
        self.assertEqual(sorted(built[0]["cards"]), ["DOUBLE_SPELL", "PANDEMONIUM"])

    def test_tally_no_longer_lists_the_two_converted_cards(self):
        text = _read(TALLY)
        self.assertNotIn("`src_custom/spell_effects/double_spell.c`", text)
        self.assertNotIn("`src_custom/spell_effects/pandemonium.c`", text)

    def test_doc_has_the_pg44_section(self):
        self.assertIn("### PG44: Pandemonium and Double Spell", _read(DOC))


class Pg44Layouts(unittest.TestCase):
    def test_layouts_323_to_333_are_in_the_table_and_the_header(self):
        table = _read(MECH_TABLE)
        layouts = _read(LAYOUTS_C)
        for name in ("PG44PdSearchYes", "PG44PdSearchCtl", "PG44PdBattleYes", "PG44PdBattleCtl", "PG44DsCopy", "PG44DsCtl",
                     "PG44PdAiDh", "PG44PdAiDhCtl", "PG44PdActYes", "PG44PdActCtl", "PG44PdNoField"):
            self.assertIn("sScreenshotLayout_" + name + " APPEND_RODATA", layouts)
            self.assertIn("sScreenshotLayout_" + name + ",", table)


if __name__ == "__main__":
    unittest.main()
