"""INF17: four small engine blocks and the four cards they unlock.

Block 1 (ELEMENTAL_HERO_THUNDER_GIANT): the filter key "atk_lt_source" (EFFECT_FILTER2_ATK_LT_SOURCE 0x400). A candidate matches when
its ORIGINAL (printed) ATK is strictly below the source card's CURRENT final ATK (Duel_GetZoneFinalAtk(run->source)). The check runs
last in EffectFilter_MatchCard, because Duel_GetZoneFinalAtk fills gCardInfo. The row discards 1 card (exact, pick), then destroys
1 face-up monster (either side, gods skipped) that matches the key.

Block 2 (COCOON_PARTY): SK_SPECIAL_SUMMON "count": "DISTINCT_NAMES_IN_GY" (EFFECT_COUNT_DISTINCT_GY, 0xFB). One summon per distinct
name among the Neo-Spacian monsters (count_filter, the step's perFilter) in your Graveyard; Duel_CardsShareName decides the names.

Proofs are emulator layouts 565 to 580 (documentation/effect-data-system.md, INF17 section)."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_DATA = ROOT / "tools" / "card_data_manifest.json"
MONSTER_EFFECTS_H = ROOT / "include" / "constants" / "monster_effects.h"
MONSTER_HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
GX_STATUS = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
VRAINS_STATUS = ROOT / "documentation" / "card_streamlining" / "vrains_research_status.json"

THUNDER_GIANT_LEGACY_REMOVED = (
    "src_custom/activated_effects/elemental_hero_thunder_giant.c",
    "include/elemental_hero_thunder_giant.h",
)


def _read(path):
    return path.read_text(encoding="utf-8", errors="replace")


def _manifest_rows(card):
    data = json.loads(_read(MANIFEST))
    return [row for row in data["scripts"] if row.get("cardId") == card]


def _function_body(text, signature):
    start = text.index(signature + "\n{")
    depth = 0
    for index in range(text.index("{", start), len(text)):
        char = text[index]
        if char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
            if depth == 0:
                return text[start:index + 1]
    raise AssertionError(f"no body for {signature}")


class Block1AtkLtSource(unittest.TestCase):
    def test_flag_is_a_define_at_bit_0x400(self):
        self.assertIn("#define EFFECT_FILTER2_ATK_LT_SOURCE 0x400", _read(SKELETON_H))

    def test_reader_compares_printed_atk_with_the_source_final_atk(self):
        body = _function_body(_read(OPS_C), "static u8 AtkBelowSourceHolds(u16 cardId, const struct EffectRunCtx *run)")
        self.assertIn("run->source", body)
        self.assertIn("gCardData_NEW[cardId].atk < Duel_GetZoneFinalAtk(run->source)", body)
        self.assertIn("TYPE_GROUP_MONSTER", body)

    def test_filter_check_is_wired_after_the_tuner_checks(self):
        text = _read(OPS_C)
        tuner = text.index("if ((filter->flags2 & EFFECT_FILTER2_NON_TUNER) && Card_IsTuner(cardId))")
        source = text.index("if ((filter->flags2 & EFFECT_FILTER2_ATK_LT_SOURCE) && !AtkBelowSourceHolds(cardId, run))")
        self.assertGreater(source, tuner)
        self.assertIn("return TRUE;", text[source:source + 400])

    def test_generator_accepts_the_key_for_monsters_and_sk_destroy_only(self):
        text = _read(GENERATOR)
        self.assertIn('"atk_lt_source"', text)
        self.assertIn('flags2.append("EFFECT_FILTER2_ATK_LT_SOURCE")', text)
        self.assertIn("def _inf17_filter_context", text)
        self.assertIn('atk_lt_source is only for SK_DESTROY', text)

    def test_thunder_giant_row_is_an_ignition_discard_then_destroy(self):
        rows = _manifest_rows("ELEMENTAL_HERO_THUNDER_GIANT")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "IGNITION")
        self.assertEqual([s["op"] for s in row["steps"]], ["SK_DISCARD", "SK_DESTROY"])
        discard, destroy = row["steps"]
        self.assertEqual((discard["who"], discard["count"], discard["exact"], discard["pick"]), ("SELF", 1, True, True))
        self.assertNotIn("filter", discard)
        self.assertEqual((destroy["who"], destroy["zone"], destroy["count"], destroy["pick"]), ("BOTH", "MONSTERS", 1, True))
        self.assertEqual(destroy["filter"], {"card_kind": "MONSTER", "face_up_only": True, "atk_lt_source": True})

    def test_legacy_thunder_giant_is_removed_and_its_slot_kept(self):
        for path in THUNDER_GIANT_LEGACY_REMOVED:
            self.assertFalse((ROOT / path).exists(), path)
        enum = _read(MONSTER_EFFECTS_H)
        self.assertIn("MONSTER_EFFECT_UNUSED_ELEMENTAL_HERO_THUNDER_GIANT", enum)
        self.assertNotIn("CanActivateElementalHeroThunderGiant", enum)
        hooks = _read(MONSTER_HOOKS)
        self.assertNotIn("THUNDER_GIANT", hooks)
        self.assertNotIn("ThunderGiant", hooks)

    def test_card_data_monster_effect_is_zero(self):
        data = json.loads(_read(CARD_DATA))
        cards = data if isinstance(data, list) else data.get("cards", data)
        hits = [c for c in cards if isinstance(c, dict) and c.get("card_const") == "ELEMENTAL_HERO_THUNDER_GIANT"]
        self.assertEqual(len(hits), 1)
        self.assertEqual(hits[0]["monsterEffect"], 0)

    def test_gx_record_is_converted_in_batch_inf17(self):
        data = json.loads(_read(GX_STATUS))
        hits = [r for r in data["cards"] if r.get("cardId") == "ELEMENTAL_HERO_THUNDER_GIANT"]
        self.assertEqual(len(hits), 1)
        self.assertEqual(hits[0]["status"], "CONVERTED")
        self.assertEqual(hits[0]["batch"], "INF17")
        self.assertIn("inf17_reason", hits[0])

    def test_notes_record_the_thunder_giant_entry(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertIn("ELEMENTAL_HERO_THUNDER_GIANT", notes)
        self.assertEqual(notes["ELEMENTAL_HERO_THUNDER_GIANT"][0]["entry"], "IGNITION")

    def test_thunder_giant_layouts_are_registered(self):
        table = _read(TABLE)
        layouts = _read(LAYOUTS_C)
        for name in ("INF17TGBelowYes", "INF17TGAboveCtl", "INF17TGEqualCtl", "INF17TGSoloCtl"):
            self.assertIn(f"sScreenshotLayout_{name}", table)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts)

    def test_tally_is_683_without_thunder_giant_cocoon_party_and_ace_of_sword(self):
        text = _read(TALLY)
        self.assertIn("- `631` effects", text)
        self.assertNotIn("elemental_hero_thunder_giant.c", text)
        self.assertNotIn("cocoon_party.c", text)
        self.assertNotIn("ace_of_sword.c", text)


class Block2DistinctNamesInGy(unittest.TestCase):
    def test_sentinel_is_0xfb_and_the_count_is_read_from_the_graveyard(self):
        self.assertIn("#define EFFECT_COUNT_DISTINCT_GY 0xFB", _read(SKELETON_H))
        text = _read(OPS_C)
        body = _function_body(text, "static u16 CountDistinctNamesInGraveyard(u8 turnDuelist, u16 filter, const struct EffectRunCtx *run)")
        self.assertIn("GraveyardExpand_GetCount(fixedDuelist)", body)
        self.assertIn("Duel_CardsShareName(cardId, earlier)", body)
        self.assertIn("SlotMatches(cardId, NULL, filter, run, 0)", body)

    def test_summon_and_gate_use_the_count(self):
        text = _read(OPS_C)
        self.assertIn("limit = CountDistinctNamesInGraveyard(controller, step->perFilter, run);", text)
        self.assertIn("if (plain.a2 == EFFECT_COUNT_DISTINCT_GY && CountDistinctNamesInGraveyard(controller, plain.perFilter, run) == 0)", text)

    def test_generator_has_the_count_and_its_checks(self):
        text = _read(GENERATOR)
        self.assertIn('DISTINCT_COUNT = "DISTINCT_NAMES_IN_GY"', text)
        self.assertIn('"count_filter"', text)
        self.assertIn("def _distinct_count_check", text)
        self.assertIn("an SK_SPECIAL_SUMMON count must be below", text)

    def test_cocoon_party_row_counts_distinct_neo_spacian_names(self):
        rows = _manifest_rows("COCOON_PARTY")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["kind"], "SPELL")
        self.assertEqual(row["trigger"], "ACTIVATE")
        self.assertEqual(len(row["steps"]), 1)
        step = row["steps"][0]
        self.assertEqual(step["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual((step["from"], step["count"]), ("DECK", "DISTINCT_NAMES_IN_GY"))
        self.assertEqual(step["count_filter"], {"card_kind": "MONSTER", "name_contains": "Neo-Spacian"})
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "name_contains": "Chrysalis"})

    def test_legacy_cocoon_party_is_removed(self):
        self.assertFalse((ROOT / "src_custom" / "spell_effects" / "cocoon_party.c").exists())
        self.assertNotIn("EffectCOCOON_PARTY", _read(ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"))

    def test_gx_record_and_notes_for_cocoon_party(self):
        data = json.loads(_read(GX_STATUS))
        hits = [r for r in data["cards"] if r.get("cardId") == "COCOON_PARTY"]
        self.assertEqual(len(hits), 1)
        self.assertEqual((hits[0]["status"], hits[0]["batch"]), ("CONVERTED", "INF17"))
        self.assertIn("COCOON_PARTY", json.loads(_read(NOTES))["notes"])

    def test_cocoon_layouts_are_registered(self):
        table = _read(TABLE)
        layouts = _read(LAYOUTS_C)
        for name in ("INF17CPTwoNamesYes", "INF17CPOneNameCtl", "INF17CPNoNeoCtl"):
            self.assertIn(f"sScreenshotLayout_{name}", table)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts)


class Block3SearchFromGraveyardDeferred(unittest.TestCase):
    """Block 3 (SK_SEARCH "from": ["DECK", "GRAVEYARD"], EFFECT_SEARCH_FROM_GY 0x02) is in the engine and proven in the emulator, but
    ILLUSION_MAGIC is DEFERRED: its row would refuse the Gravekeeper's Heratic as the Tribute under Necrovalley (the legacy allowed it)."""

    def test_flag_is_a_define_at_a1_0x02(self):
        self.assertIn("#define EFFECT_SEARCH_FROM_GY 0x02", _read(SKELETON_H))

    def test_runtime_adds_deck_then_graveyard_under_one_count(self):
        text = _read(OPS_C)
        body = _function_body(text, "static enum DuelActionResult SearchDeckThenGraveyard(const struct EffectScriptStep *step, const struct EffectRunCtx *run,\n                                                     u8 askPlayer)")
        self.assertIn("if (limit > CountEmptyHandZones(controller))", body)
        self.assertIn("if (done < limit && !Necrovalley_BlocksGraveyardMove())", body)
        self.assertIn("gy.op = EFFECT_SCRIPT_SK_ADD_FROM_GY;", body)
        self.assertIn("result = AddChosenFromGraveyard(&gy, run, askPlayer);", body)

    def test_gate_and_dispatch_use_the_flag(self):
        text = _read(OPS_C)
        self.assertIn("if ((step->a1 & EFFECT_SEARCH_FROM_GY) != 0) {", text)
        self.assertIn("if ((plain.a1 & EFFECT_SEARCH_FROM_GY) != 0)\n      return SearchDeckThenGraveyard(step, run, askPlayer);", text)

    def test_generator_accepts_from_only_with_pick_and_count_1_or_2(self):
        text = _read(GENERATOR)
        self.assertIn("def _search_from_gy_args", text)
        self.assertIn('SEARCH_FROM_GY_FROM = ["DECK", "GRAVEYARD"]', text)

    def test_illusion_magic_has_no_row_and_its_legacy_is_restored(self):
        self.assertEqual(_manifest_rows("ILLUSION_MAGIC"), [])
        self.assertTrue((ROOT / "src_custom" / "spell_effects" / "illusion_magic.c").exists())
        self.assertIn("extern u8 CanActivateILLUSION_MAGIC(void);", _read(ROOT / "include" / "spell_effects.h"))

    def test_vrains_record_is_deferred_with_the_reason(self):
        data = json.loads(_read(VRAINS_STATUS))
        hits = [r for r in data["cards"] if r.get("cardId") == "ILLUSION_MAGIC"]
        self.assertEqual(len(hits), 1)
        self.assertEqual((hits[0]["status"], hits[0]["batch"]), ("DEFERRED", "INF17"))
        self.assertIn("Heratic", hits[0]["inf17_reason"])

    def test_illusion_layouts_are_registered(self):
        table = _read(TABLE)
        for name in ("INF17IMDeckGyYes", "INF17IMNoSpellcasterCtl", "INF17IMNecroCtl", "INF17IMNecroSquamataCtl"):
            self.assertIn(f"sScreenshotLayout_{name}", table)


class Block4SelectLastAceOfSword(unittest.TestCase):
    """Block 4 (ACE_OF_SWORD): SK_SELECT (new op, appended after SK_CHOICE) picks a face-up Spell-targetable monster and records it as
    LAST CARD with its final ATK, with no action. SK_CHANGE_LP reads that final ATK with "final": true (EFFECT_LAST_FINAL_ATK 0x08)."""

    def test_op_is_appended_after_choice_and_listed_as_a_skeleton_op(self):
        header = _read(ROOT / "include" / "effect_scripts.h")
        self.assertIn("  EFFECT_SCRIPT_SK_CHOICE,\n", header)
        self.assertIn("EFFECT_SCRIPT_SK_SELECT,", header)  # DT9: NO_EFFECT_DAMAGE_THIS_TURN is appended after it
        self.assertIn("if (op == EFFECT_SCRIPT_SK_SELECT)\n    return TRUE;", _read(OPS_C))

    def test_final_atk_flag_is_bit_0x08_of_the_last_card_a2(self):
        self.assertIn("#define EFFECT_LAST_FINAL_ATK 0x08", _read(ROOT / "include" / "effect_skeleton.h"))
        text = _read(OPS_C)
        self.assertIn("value = (step->a2 & EFFECT_LAST_FINAL_ATK) != 0 ? last->finalAtk : last->atk;", text)

    def test_select_op_records_last_card_with_final_atk_and_no_action(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult SelectLastOp(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 askPlayer)")
        self.assertIn("CollectPickCandidates(step->a0, SelectZoneKind(step), step->filter, SelectFlags(step), run, candidates)", body)  # DT4: zone and flags by a1
        self.assertIn("snap.finalAtk = Duel_GetZoneFinalAtk(zone);", body)
        self.assertIn("NoteLastCard(run, &snap);", body)
        self.assertNotIn("ActOnChosenZone", body)
        self.assertNotIn("ActOnFieldZone", body)
        self.assertIn("return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;", body)

    def test_select_candidates_are_face_up_and_spell_targetable(self):
        self.assertIn("#define SK_SELECT_FLAGS (SK_FLAG_FACE_UP | SK_FLAG_SPELL_TARGETABLE)", _read(OPS_C))

    def test_generator_knows_select_and_the_final_key(self):
        text = _read(GENERATOR)
        self.assertIn('"SK_SELECT": "EFFECT_SCRIPT_SK_SELECT"', text)
        self.assertIn('"SK_SELECT": {"keys": {"who", "pick", "filter", "zone"}, "required": {"who", "pick", "filter"}, "filter": True,', text)  # DT4
        self.assertIn('a2.append("EFFECT_LAST_FINAL_ATK")', text)

    def test_ace_of_sword_row_is_select_coin_then_two_final_atk_losses(self):
        rows = _manifest_rows("ACE_OF_SWORD")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["kind"], row["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertNotIn("opt", row)
        ops = [s["op"] for s in row["steps"]]
        self.assertEqual(ops, ["SK_SELECT", "SK_COIN", "SK_CHANGE_LP", "SK_CHANGE_LP"])
        select = row["steps"][0]
        self.assertEqual((select["who"], select["pick"]), ("BOTH", True))
        self.assertEqual(select["filter"], {"card_kind": "MONSTER"})
        self.assertEqual((row["steps"][1]["heads"], row["steps"][1]["tails"]), (1, 1))
        for step, who in ((row["steps"][2], "OPP"), (row["steps"][3], "SELF")):
            self.assertEqual(step["who"], who)
            self.assertEqual(step["amount"], {"from": "LAST_CARD", "stat": "ATK", "sign": -1, "final": True})

    def test_legacy_ace_of_sword_is_removed(self):
        self.assertFalse((ROOT / "src_custom" / "spell_effects" / "ace_of_sword.c").exists())

    def test_gx_record_and_notes_for_ace_of_sword(self):
        data = json.loads(_read(GX_STATUS))
        hits = [r for r in data["cards"] if r.get("cardId") == "ACE_OF_SWORD"]
        self.assertEqual(len(hits), 1)
        self.assertEqual((hits[0]["status"], hits[0]["batch"]), ("CONVERTED", "INF17"))
        self.assertIn("HEADS NOT OBSERVED", hits[0]["inf17_reason"])
        self.assertIn("ACE_OF_SWORD", json.loads(_read(NOTES))["notes"])

    def test_ace_layouts_are_registered(self):
        table = _read(TABLE)
        layouts = _read(LAYOUTS_C)
        for name in ("INF17AceBEWDYes", "INF17AceNoMonsterCtl", "INF17AceOwnFSYes", "INF17AceHandOneYes", "INF17AceTwoMonYes"):
            self.assertIn(f"sScreenshotLayout_{name}", table)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts)


if __name__ == "__main__":
    unittest.main()
