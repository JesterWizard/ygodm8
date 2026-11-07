"""TS1: ON_SUMMON "tributes" (an exact tribute count) and "tributed_filter" (one tributed card must match a filter).

The C runtime is not run on the host. These tests check the generator (its accepted shapes and their summonMode / eventFilter
values, and its rejections), the tribute summon record (RAM map entries, AI-sim backup entries, fill, reset and clear sites),
and the runtime condition that reads the record (EffectCond_SkelSelfSummoned).
"""

from __future__ import annotations

import importlib.util
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SUMMON_TRIBUTE_H = ROOT / "include" / "summon_tribute.h"
SUMMON_TRIBUTE_C = ROOT / "src_custom" / "summon_tribute.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
RAM_DOC = ROOT / "documentation" / "ram-map.md"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
KAISER_C = ROOT / "src_custom" / "permanent_effects" / "kaiser_sea_horse.c"
SOUL_EXCHANGE_C = ROOT / "src_custom" / "soul_exchange.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
TRIBUTE_HOOKS_C = ROOT / "src_custom" / "tribute_hooks.c"
AI_TRIBUTE_C = ROOT / "src_custom" / "ai_tribute_hooks.c"
CODE_803_C = ROOT / "src_custom" / "code_803F02C_hooks.c"


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    open_brace = text.index("{", start)
    end = text.index("\n}", open_brace)
    return text[open_brace + 1:end]


def _struct_block(text: str, card: str) -> list[str]:
    lines = text.splitlines()
    start = lines.index(f"    {card},", lines.index("static const struct EffectScript sEffectScripts[] "
                                                  "__attribute__((section(\".text\"))) = {"))
    end = start
    while lines[end] != "  },":
        end += 1
    return lines[start:end]


STEP = [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]
LIGHTSWORN = {"card_kind": "MONSTER", "name_contains": "Lightsworn"}


def _summon_row(**extra) -> dict:
    entry = {"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "summon_mode": "TRIBUTE", "steps": STEP}
    entry.update(extra)
    return entry


class TributeInfoGeneratorTests(unittest.TestCase):
    def _block(self, entry):
        return _struct_block(GEN.render_scripts_table([entry], "tribute info test"), "SUMMONED_SKULL")

    def test_count_renders_in_the_0xc0_bits_with_the_tribute_mode(self):
        self.assertEqual(self._block(_summon_row(tributes=1))[-1], "    66,")
        self.assertEqual(self._block(_summon_row(tributes=2))[-1], "    130,")
        self.assertEqual(self._block(_summon_row(tributes=3))[-1], "    194,")

    def test_filter_renders_a_non_zero_event_filter_and_keeps_the_mode_bits(self):
        block = self._block(_summon_row(tributed_filter=LIGHTSWORN))
        self.assertNotEqual(block[-3], "    0,")
        self.assertEqual(block[-1], "    2,")

    def test_count_and_filter_together(self):
        block = self._block(_summon_row(tributes=2, tributed_filter=LIGHTSWORN))
        self.assertEqual(block[-1], "    130,")
        self.assertNotEqual(block[-3], "    0,")

    def test_rows_without_the_keys_render_as_before(self):
        self.assertEqual(self._block(_summon_row())[-1], "    2,")
        self.assertEqual(self._block(_summon_row())[-3], "    0,")
        plain = {"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "steps": STEP}
        self.assertEqual(self._block(plain)[-1], "    0,")

    def test_the_filter_index_is_the_same_filter_table_row_as_an_equal_filter(self):
        first = self._block(_summon_row(tributed_filter=LIGHTSWORN))
        second = self._block(_summon_row(cardId="SUMMONED_SKULL", tributed_filter=dict(LIGHTSWORN)))
        self.assertEqual(first[-3], second[-3])

    def test_every_rejected_shape_raises_with_its_fragment(self):
        cases = [
            (_summon_row(summon_mode="NORMAL", tributes=3), "needs summon_mode TRIBUTE"),
            ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "steps": STEP, "tributes": 3},
             "needs summon_mode TRIBUTE"),
            ({"cardId": "SUMMONED_SKULL", "trigger": "ON_SUMMON", "steps": STEP, "tributed_filter": LIGHTSWORN},
             "needs summon_mode TRIBUTE"),
            (_summon_row(summon_mode="SPECIAL", tributed_filter=LIGHTSWORN), "needs summon_mode TRIBUTE"),
            (_summon_row(tributes=0), "tributes must be 1, 2 or 3"),
            (_summon_row(tributes=4), "tributes must be 1, 2 or 3"),
            (_summon_row(tributes=True), "tributes must be 1, 2 or 3"),
            (_summon_row(tributes="2"), "tributes must be 1, 2 or 3"),
            (_summon_row(tributed_filter={"face_up_only": True, "card_kind": "MONSTER"}),
             "tributed_filter takes card-data keys only"),
            (_summon_row(tributed_filter={"mentions": "Dark Magician"}), "tributed_filter takes card-data keys only"),
            (_summon_row(tributed_filter={"any_of": [{"card_kind": "SPELL"}, {"card_kind": "TRAP"}]}),
             "tributed_filter takes card-data keys only"),
            (_summon_row(tributed_filter={"exclude_self": True}), "tributed_filter takes card-data keys only"),
            (_summon_row(tributed_filter={}), "tributed_filter must name at least one card-data key"),
            (_summon_row(tributed_filter=["MONSTER"]), "tributed_filter must be a filter object"),
            ({"cardId": "KING_TIGER_WANGHU", "trigger": "ON_OPP_SUMMON", "summon_mode": "TRIBUTE", "tributes": 2,
              "steps": [{"op": "SK_DESTROY", "target": "EVENT", "filter": {"card_kind": "MONSTER"}}]},
             "tributes and tributed_filter are only for ON_SUMMON"),
            ({"cardId": "THE_WHITE_STONE_OF_LEGEND", "trigger": "ON_SENT_TO_GY", "summon_mode": "TRIBUTE",
              "tributed_filter": LIGHTSWORN, "steps": STEP}, "tributes and tributed_filter are only for ON_SUMMON"),
        ]
        for entry, fragment in cases:
            with self.subTest(entry=entry):
                with self.assertRaises(SystemExit) as ctx:
                    GEN.render_scripts_table([entry], "tribute info rejection")
                self.assertIn(fragment, str(ctx.exception))

    def test_the_generator_check_passes(self):
        self.assertIsNone(GEN.check_tributed_info())

    def test_mode_bits_and_count_fit_the_byte_without_overlap(self):
        self.assertEqual(max(GEN.SUMMON_MODE_BITS.values()) & 0xC0, 0)
        self.assertEqual(GEN.SUMMON_TRIBUTE_MAX << GEN.SUMMON_TRIBUTE_SHIFT, 0xC0)


class TributeInfoHeaderTests(unittest.TestCase):
    def test_effect_events_defines_the_masks(self):
        text = _read(EFFECT_EVENTS_H)
        self.assertIn("#define EFFECT_SUMMON_MODE_MASK      0x1F", text)
        self.assertIn("#define EFFECT_SUMMON_TRIBUTES_MASK  0xC0", text)
        self.assertIn("#define EFFECT_SUMMON_TRIBUTES_SHIFT 6", text)

    def test_summon_tribute_header_declares_the_record(self):
        text = _read(SUMMON_TRIBUTE_H)
        self.assertIn("#define TRIBUTE_SUMMON_RECORD_MAX 3", text)
        self.assertIn("extern u16 gTributeSummonTributedIds[TRIBUTE_SUMMON_RECORD_MAX];", text)
        self.assertIn("extern u8 gTributeSummonTributedCount;", text)
        for name in ("TributeSummonRecord_Reset", "TributeSummonRecord_Add", "TributeSummonRecord_Count",
                     "TributeSummonRecord_CardId"):
            self.assertIn(f"{name}(", text)

    def test_effect_scripts_header_documents_the_encoding(self):
        text = _read(EFFECT_SCRIPTS_H)
        self.assertIn("EFFECT_SUMMON_TRIBUTES_MASK", text)
        self.assertIn("\"tributed_filter\"", text)


class TributeRecordRamTests(unittest.TestCase):
    def setUp(self):
        self.ram = _read(RAM_MAP)

    def test_entries_are_declared_after_the_stat_deltas_and_before_the_backup(self):
        ids = self.ram.index("_kernel_malloc_ewram_array gTributeSummonTributedIds, 6")
        count = self.ram.index("_kernel_malloc_ewram gTributeSummonTributedCount, 1")
        lasting = self.ram.index("_kernel_malloc_ewram_array gEffectLastingDefDelta, 0x14")
        backup = self.ram.index("_kernel_malloc_ewram_array gAiSimEffectBackup, AI_SIM_EFFECT_BACKUP_BYTES")
        self.assertLess(lasting, ids)
        self.assertLess(ids, count)
        self.assertLess(count, backup)

    def test_backup_size_is_bumped_by_seven_bytes(self):
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6BF", self.ram)
        self.assertIn("0x6BF", _read(AI_BACKUP_H))
        self.assertIn("Total 0x6BF = 1727 bytes", self.ram)

    def test_ram_doc_has_the_row(self):
        text = _read(RAM_DOC)
        self.assertIn("| Tribute summon record |", text)
        self.assertIn("gTributeSummonTributedIds", text)


class TributeRecordBackupTests(unittest.TestCase):
    def test_save_and_restore_visit_the_record(self):
        text = _read(AI_BACKUP_C)
        self.assertIn("extern u16 gTributeSummonTributedIds[3];", text)
        self.assertIn("extern u8 gTributeSummonTributedCount;", text)
        self.assertIn("#define AI_SIM_SIZE_TRIBUTE_SUMMON_IDS 0x6", text)
        self.assertIn("#define AI_SIM_SIZE_TRIBUTE_SUMMON_COUNT 0x1", text)
        save = _function_body(text, "void AiSimEffectBackup_Save(void)")
        restore = _function_body(text, "void AiSimEffectBackup_Restore(void)")
        for body, direction in ((save, "Out"), (restore, "In")):
            self.assertIn(f"AiSimEffectBackup{direction}(b, gTributeSummonTributedIds, AI_SIM_SIZE_TRIBUTE_SUMMON_IDS)",
                          body)
            self.assertIn(f"AiSimEffectBackup{direction}(b, &gTributeSummonTributedCount, "
                          "AI_SIM_SIZE_TRIBUTE_SUMMON_COUNT)", body)
        # The record is the last table of the backup, after the stat deltas.
        self.assertLess(save.index("gEffectLastingDefDelta"), save.index("gTributeSummonTributedIds"))


class TributeRecordSiteTests(unittest.TestCase):
    def test_module_functions_exist(self):
        text = _read(SUMMON_TRIBUTE_C)
        self.assertIn("void TributeSummonRecord_Reset(void)", text)
        self.assertIn("void TributeSummonRecord_Add(u16 cardId, u8 units)", text)
        self.assertIn("u8 TributeSummonRecord_Count(void)", text)
        self.assertIn("u16 TributeSummonRecord_CardId(u8 index)", text)

    def test_add_keeps_the_units_past_three_ids(self):
        body = _function_body(_read(SUMMON_TRIBUTE_C), "void TributeSummonRecord_Add(u16 cardId, u8 units)")
        self.assertIn("gTributeSummonTributedCount += units", body)
        self.assertIn("0xFF", body)

    def test_player_field_tribute_fills_through_add_tribute_credit(self):
        body = _function_body(_read(KAISER_C), "void AddTributeCredit(u16 tributeCardId)")
        self.assertIn("TributeSummonRecord_Add(tributeCardId, GetKaiserSeaHorseTributeCount(tributeCardId))", body)
        menu = _read(ROOT / "src_custom" / "monster_effect_hooks.c")
        case3 = menu[menu.index("void MonsterActionMenu__Replacement(void)"):]
        case3 = case3[case3.index("    case 3:"):case3.index("    case 4:")]
        self.assertIn("AddTributeCredit(", case3)

    def test_soul_exchange_opponent_tribute_fills_the_record(self):
        body = _function_body(_read(SOUL_EXCHANGE_C), "void ApplyMonsterTributeFromFixedRow(struct DuelCard *zone, u8 fixedMonsterRow)")
        grant = body.index("GrantSoulExchangeTributeCredit();")
        self.assertIn("TributeSummonRecord_Add(zone->id, 1);", body[grant:])
        self.assertLess(grant, body.index("ClearZoneAndSendMonToGraveyard2(zone, graveyardDuelist)"))
        self.assertIn('#include "summon_tribute.h"', _read(SOUL_EXCHANGE_C))

    def test_script_tribute_summon_resets_then_records_before_each_clear(self):
        text = _read(DUEL_HELPERS_C)
        body = _function_body(text, "static enum DuelActionResult PayTributesFromMonsterRow(u8 turnDuelist, u8 count, u16 avoidCardId)")
        self.assertLess(body.index("TributeSummonRecord_Add(zone->id, 1);"),
                        body.index("ClearZoneAndSendMonToGraveyard2(zone, fixedDuelist);"))
        summon = _function_body(text, "enum DuelActionResult Duel_NormalSummonFromHand(")
        self.assertLess(summon.index("SetPendingTributeSummonCardId(monsterId);"),
                        summon.index("TributeSummonRecord_Reset();"))
        self.assertLess(summon.index("TributeSummonRecord_Reset();"),
                        summon.index("PayTributesFromMonsterRow(duelist, (u8)requiredTributes, CARD_NONE)"))

    def test_ai_tribute_summon_records_its_cards_before_the_vanilla_action(self):
        text = _read(AI_TRIBUTE_C)
        body = _function_body(text, "static void RecordAiTributeSummonTributes(void)")
        self.assertIn("IsAiTributeSummonAction(sAI_Command.action)", body)
        self.assertIn("TributeSummonRecord_Reset();", body)
        self.assertIn("sAI_Command.zone2Position", body)
        self.assertIn("sAI_Command.zone3Position", body)
        self.assertIn("sAI_Command.zone4Position", body)
        self.assertIn("TributeSummonRecord_Add(cardId, count);", body)  # Double Coston: one card, two units
        self.assertIn("TributeSummonRecord_Add(cardId, 1);", body)
        handler = _function_body(text, "void sub_800E0D4__Replacement(void)")
        self.assertLess(handler.index("RecordAiTributeSummonTributes();"),
                        handler.index("g8DFF600[sAI_Command.action]();"))

    def test_resets_at_reset_num_tributes_clear_and_duel_start(self):
        tributes = _read(TRIBUTE_HOOKS_C)
        body = _function_body(tributes, "void ResetNumTributes__Replacement(void)")
        self.assertIn("TributeSummonRecord_Reset();", body)
        summon = _read(SUMMON_TRIBUTE_C)
        clear = _function_body(summon, "void ClearPendingTributeSummonCardId(void)")
        self.assertIn("TributeSummonRecord_Reset();", clear)
        init = _function_body(_read(CODE_803_C), "void InitBoard__Replacement(void)")
        self.assertIn("TributeSummonRecord_Reset();", init)
        self.assertIn('#include "summon_tribute.h"', _read(CODE_803_C))


class TributeConditionTests(unittest.TestCase):
    def setUp(self):
        self.text = _read(TRIGGERS_C)

    def test_self_summon_cond_checks_mode_then_tribute_info(self):
        body = _function_body(self.text, "u8 EffectCond_SkelSelfSummoned(struct EffectCtx *ctx)")
        mode = body.index("SummonModeBitsMatch(script, ctx->event->flags)")
        info = body.index("SummonTributeInfoMatches(script)")
        gate = body.index("SkelTargetGate(ctx)")
        self.assertLess(mode, info)
        self.assertLess(info, gate)

    def test_tribute_info_uses_the_record_and_the_static_filter_matcher(self):
        body = _function_body(self.text, "static u8 SummonTributeInfoMatches(const struct EffectScript *script)")
        self.assertIn("TributeSummonRecord_Count() != tributes", body)
        self.assertIn("EffectFilter_MatchCard(script->eventFilter, TributeSummonRecord_CardId(i), NULL, NULL)", body)
        self.assertIn("TRIBUTE_SUMMON_RECORD_MAX", body)

    def test_mode_check_masks_the_count_bits(self):
        body = _function_body(self.text, "static u8 SummonModeBitsMatch(const struct EffectScript *script, u8 flags)")
        self.assertIn("EFFECT_SUMMON_MODE_MASK", body)
        opp = _function_body(self.text, "u8 EffectCond_SkelOppSummon(struct EffectCtx *ctx)")
        self.assertIn("SummonModeBitsMatch(script, ev->flags)", opp)
        self.assertNotIn("script->summonMode & ev->flags", opp)

    def test_rows_without_the_keys_skip_the_record_check(self):
        body = _function_body(self.text, "static u8 SummonTributeInfoMatches(const struct EffectScript *script)")
        self.assertIn("if (tributes != 0 && TributeSummonRecord_Count() != tributes)", body)
        self.assertIn("if (script->eventFilter == 0)\n    return TRUE;", body)


class TributeDocTests(unittest.TestCase):
    def test_effect_doc_describes_the_keys_and_encoding(self):
        text = _read(EFFECT_DOC)
        self.assertIn("#### Tribute summon record (`tributes`, `tributed_filter`)", text)
        self.assertIn("`0xC0` bits", text)
        self.assertIn("`eventFilter`", text)
        self.assertIn("SummonTributeInfoMatches", text)
        row = [line for line in text.splitlines() if line.startswith("| `ON_SUMMON` |")]
        self.assertEqual(len(row), 1)
        self.assertIn("`tributes` / `tributed_filter`", row[0])


if __name__ == "__main__":
    unittest.main()
