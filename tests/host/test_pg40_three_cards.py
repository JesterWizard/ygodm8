"""PG40: De-Fusion and Magical Scientist are skeleton rows (SK_RETURN_TO_EXTRA_DECK and SK_SPECIAL_SUMMON_MATERIALS; the EXTRA_DECK
summon with position CHOICE and return_to_extra_at_end, and the End Phase record); Fusion Gate is DEFERRED (legacy kept).

Checks the wiring, not the counts or end positions: the generated rows, the generator rejections, the enum slots appended, the
summon constants, the RAM record and its AI backup entry, the legacy files and hooks removed, the triage and missing-blocks
records, the tally, and the PG40 layouts 294 to 300 in the debug table.
"""

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EXTRA_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_extra.c"
FUSION_RETURN_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_fusion_return.c"
DELAYED_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_delayed.c"
OPTIONAL_C = ROOT / "src_custom" / "effect_system" / "effect_optional.c"
ATTACK_C = ROOT / "src_custom" / "duel_attack_restrictions.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
CLEAR_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
SPELL_HOOKS_C = ROOT / "src_custom" / "spell_effect_hooks.c"
DUEL_HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"

LEGACY_FILES = [
    ROOT / "src_custom" / "spell_effects" / "de_fusion.c",
    ROOT / "include" / "de_fusion.h",
    ROOT / "src_custom" / "activated_effects" / "magical_scientist.c",
]


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _entry(cards: list, const: str) -> dict:
    rows = [r for r in cards if r.get("const") == const]
    if len(rows) != 1:
        raise AssertionError(f"{const}: {len(rows)} triage rows")
    return rows[0]


class Pg40Generated(unittest.TestCase):
    def test_manifest_scripts_for_the_two_cards(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        de = [s for s in scripts if s["cardId"] == "DE_FUSION"]
        ms = [s for s in scripts if s["cardId"] == "MAGICAL_SCIENTIST"]
        self.assertEqual(len(de), 1)
        self.assertEqual(len(ms), 1)
        self.assertEqual([st["op"] for st in de[0]["steps"]],
                         ["SK_RETURN_TO_EXTRA_DECK", "SK_SPECIAL_SUMMON_MATERIALS"])
        self.assertTrue(de[0]["steps"][1]["optional_step"])
        self.assertEqual(de[0]["trigger"], "ACTIVATE")
        self.assertEqual(ms[0]["trigger"], "IGNITION")
        self.assertFalse(ms[0]["opt"])
        summon = [st for st in ms[0]["steps"] if st["op"] == "SK_SPECIAL_SUMMON"][0]
        self.assertEqual(summon["from"], "EXTRA_DECK")
        self.assertEqual(summon["position"], "CHOICE")
        self.assertTrue(summon["return_to_extra_at_end"])
        self.assertEqual(summon["filter"]["level_max"], 6)

    def test_generated_rows_and_registry(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK, EFFECT_WHO_BOTH, (EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK), 1, 0,", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS, EFFECT_WHO_SELF, 0, 0, EFFECT_STEP_OPTIONAL, 0 },", table)
        self.assertIn("(EFFECT_SUMMON_POS_CHOICE << EFFECT_SUMMON_POS_SHIFT)) | EFFECT_SUMMON_RETURN_EXTRA_AT_END)", table)
        registry = _read(REGISTRY_INC)
        self.assertIn("    DE_FUSION,", registry)
        self.assertIn("    MAGICAL_SCIENTIST,", registry)

    def test_generator_sample_accepts_and_rejects(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], capture_output=True, text=True,
                                cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("PG40 De-Fusion and Magical Scientist ok", result.stdout)

    def test_notes_cover_both_cards(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertIn("PG40", notes["DE_FUSION"][0]["note"])
        self.assertIn("PG40", notes["MAGICAL_SCIENTIST"][0]["note"])


class Pg40EnumsAndConstants(unittest.TestCase):
    def test_new_ops_are_appended_after_send_all(self):
        enum = _read(SCRIPTS_H)
        self.assertRegex(enum, re.compile(
            r"EFFECT_SCRIPT_SK_SEND_ALL_TO_GY,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK,\s*/\*.*?\*/\s*"
            r"EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS,[\s\S]*?EFFECT_SCRIPT_SK_TIMED_WATCH,[\s\S]*?EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF,[\s\S]*?EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};", re.S))

    def test_summon_constants(self):
        header = _read(SKELETON_H)
        self.assertIn("EFFECT_SUMMON_POS_CHOICE = 3", header)
        self.assertIn("#define EFFECT_SUMMON_RETURN_EXTRA_AT_END 0x10000", header)
        self.assertIn("EFFECT_STEP_OPTIONAL", _read(SKELETON_H))

    def test_optional_step_covers_materials(self):
        text = _read(OPTIONAL_C)
        self.assertIn("EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS", text)
        self.assertIn("Special Summon the Materials?", text)


class Pg40Runtime(unittest.TestCase):
    def test_ops_dispatch_and_gates(self):
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK:", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS:", ops)
        self.assertIn("EffectSkeleton_SummonMaterials(step, run)", ops)
        self.assertIn("EffectSkeleton_ReturnMonsterToExtraDeck(zone)", ops)
        self.assertIn("op == EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK || op == EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS", ops)

    def test_fusion_return_file_uses_the_recipe_and_graveyard(self):
        text = _read(FUSION_RETURN_C)
        self.assertIn("FusionRecipe_FindByResult", text)
        self.assertIn("FusionRecipe_MaterialIsConcrete", text)
        self.assertIn("GraveyardExpand_RemoveAtFixed", text)
        self.assertIn("ExtraDeck_AddCard(cardId)", text)
        self.assertIn("DUEL_PLAYER", text)

    def test_end_phase_record_and_attack_restriction(self):
        self.assertIn("gEffectEndPhaseReturnIds", _read(DELAYED_C))
        self.assertIn("EffectSkeleton_EndPhaseReturnHolds(zone) && OpponentMonsterRowEmptyFor(zone)", _read(ATTACK_C))
        self.assertIn("EffectSkeleton_RunEndPhaseReturns();", _read(TURN_HOOKS_C))
        self.assertIn("EffectSkeleton_ForgetEndPhaseReturn(zone);", _read(CLEAR_HOOKS_C))
        self.assertIn("EffectSkeleton_ResetEndPhaseReturns();", _read(CLEAR_HOOKS_C))

    def test_extra_summon_position_and_record(self):
        text = _read(EXTRA_C)
        self.assertIn("Duel_PromptTwoOption(sText_ExtraSummonPositionPrompt", text)
        self.assertIn("EFFECT_SUMMON_RETURN_EXTRA_AT_END", text)
        self.assertIn("EffectSkeleton_RecordEndPhaseReturn(", text)


class Pg40RamAndBackup(unittest.TestCase):
    def test_ram_map_and_ai_backup_size(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectEndPhaseReturnIds, 0x14", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5", ram)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_BACKUP_H))
        backup = _read(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gEffectEndPhaseReturnIds, AI_SIM_SIZE_END_PHASE_RETURN_IDS)", backup)
        self.assertIn("AiSimEffectBackupIn(b, gEffectEndPhaseReturnIds, AI_SIM_SIZE_END_PHASE_RETURN_IDS)", backup)


class Pg40LegacyRemoved(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for path in LEGACY_FILES:
            self.assertFalse(path.exists(), f"{path} should be removed")

    def test_legacy_hooks_are_gone(self):
        self.assertNotIn("MAGICAL_SCIENTIST", _read(MONSTER_HOOKS_C))
        self.assertNotIn("case DE_FUSION:", _read(SPELL_HOOKS_C))
        duel = _read(DUEL_HOOKS_C)
        for name in ("IsDeFusionCard", "BeginDeFusionTargeting", "TrySelectDeFusionTarget", "CancelDeFusionTargeting",
                     "DUEL_CURSOR_DE_FUSION_TARGET", "de_fusion.h"):
            self.assertNotIn(name, duel)

    def test_fusion_gate_is_kept(self):
        self.assertTrue((ROOT / "src_custom" / "spell_effects" / "fusion_gate.c").exists())
        self.assertTrue((ROOT / "include" / "fusion_gate.h").exists())


class Pg40DocsAndLayouts(unittest.TestCase):
    def test_triage_rows(self):
        cards = json.loads(_read(TRIAGE))
        self.assertEqual(_entry(cards, "DE_FUSION")["status"], "CONVERTED")
        self.assertEqual(_entry(cards, "DE_FUSION")["batch"], "PG40")
        self.assertEqual(_entry(cards, "MAGICAL_SCIENTIST")["status"], "CONVERTED")
        self.assertEqual(_entry(cards, "MAGICAL_SCIENTIST")["batch"], "PG40")
        fusion_gate = _entry(cards, "FUSION_GATE")
        self.assertEqual(fusion_gate["status"], "DEFERRED")
        self.assertIn("SPELL_IGNITION", fusion_gate["missing"])

    def test_missing_blocks_built_records(self):
        built = json.loads(_read(MISSING))["built"]
        pg40 = [b for b in built if b.get("batch") == "PG40"]
        self.assertEqual(sorted(c for b in pg40 for c in b["cards"]), ["DE_FUSION", "DE_FUSION", "MAGICAL_SCIENTIST"])

    def test_tally_has_no_converted_rows(self):
        tally = _read(TALLY)
        self.assertNotIn("src_custom/spell_effects/de_fusion.c", tally)
        self.assertNotIn("src_custom/activated_effects/magical_scientist.c", tally)
        self.assertIn("Fusion Gate", tally)

    def test_layouts_294_to_300_are_in_the_table(self):
        layouts = _read(LAYOUTS_C)
        table = _read(MECHANICS_TABLE)
        for name in ("PG40DfYes", "PG40DfControl", "PG40MsYes", "PG40MsDefense", "PG40MsLowLp", "PG40MsDirectControl",
                     "PG40MsTurn2"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", layouts)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", table)


if __name__ == "__main__":
    unittest.main()
