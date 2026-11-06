"""INF16: three engine blocks and the three cards they unlock.

1. RULE SS_BLOCK_ATK_MAX (global, param 1000): Power Filter. No monster whose printed ATK is at or below the param can be
   Special Summoned, by either player (Effect_SpecialSummonBlockedByAtkMax, effect_global_rules.c; Duel_CardCannotBeSpecialSummoned
   and Duel_BlocksExtraDeckSpecialSummon read it).
2. SK_SPECIAL_SUMMON "count": "PRIOR" (EFFECT_COUNT_PRIOR): up to the number the latest card-acting step moved. Amazoness Shamanism.
   The gate takes a PRIOR summon as passing (its count is known only in the run).
3. RULE CANNOT_BE_DESTROYED_BY_SPELLS (zone flag, bit 41): Duel_DestroyZone returns NO_TARGET while a Spell resolves (the destroy does
   nothing, the Spell goes on). Evil HERO Infernal Sniper, with its ON_STANDBY burn (Defense only).

Proofs are emulator layouts 553 to 564 (documentation/effect-data-system.md, INF16 section)."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT_H = ROOT / "include" / "effect.h"
GLOBAL_RULES = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
DUEL_HELPERS = ROOT / "src_custom" / "duel_helpers.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
DOC = ROOT / "documentation" / "effect-data-system.md"
STATUS_DIR = ROOT / "documentation" / "card_streamlining"

LEGACY_REMOVED = (
    "src_custom/spell_effects/power_filter.c",
    "include/power_filter.h",
    "src_custom/trap_effects/amazoness_shamanism.c",
    "src_custom/permanent_effects/evil_hero_infernal_sniper.c",
    "include/evil_hero_infernal_sniper.h",
)


def _read(path):
    return path.read_text(encoding="utf-8", errors="replace")


def _manifest_rows(card):
    data = json.loads(MANIFEST.read_text(encoding="utf-8"))
    return [row for row in data["scripts"] if row.get("cardId") == card]


def _status_record(filename, card):
    data = json.loads((STATUS_DIR / filename).read_text(encoding="utf-8"))
    hits = [r for r in data["cards"] if r.get("cardId") == card]
    assert len(hits) == 1, (filename, card, len(hits))
    return hits[0]


class Block1SsBlockAtkMax(unittest.TestCase):
    def test_flag_is_a_define_at_bit_40(self):
        self.assertIn("#define EFFECT_RULE_SS_BLOCK_ATK_MAX ((u64)1 << 40)", _read(EFFECT_H))

    def test_reader_uses_the_max_param_and_the_printed_atk(self):
        text = _read(GLOBAL_RULES)
        body = text.split("u8 Effect_SpecialSummonBlockedByAtkMax(u16 cardId)")[1].split("\n}\n")[0]
        self.assertIn("Effect_GlobalRuleActive(EFFECT_RULE_SS_BLOCK_ATK_MAX)", body)
        self.assertIn("Effect_GlobalRuleMaxParam(EFFECT_RULE_SS_BLOCK_ATK_MAX)", body)
        self.assertIn("gCardInfo.atk != 0xFFFF && gCardInfo.atk <= limit", body)

    def test_both_summon_gates_read_it(self):
        text = _read(DUEL_HELPERS)
        self.assertIn("Effect_SpecialSummonBlockedByAtkMax(cardId)", text.split("u8 Duel_CardCannotBeSpecialSummoned")[1][:600])
        self.assertIn("Effect_SpecialSummonBlockedByAtkMax(cardId)", text.split("u8 Duel_BlocksExtraDeckSpecialSummon")[1][:400])

    def test_legacy_power_filter_is_not_called(self):
        self.assertNotIn("PowerFilter_BlocksSpecialSummon", _read(DUEL_HELPERS))

    def test_generator_knows_the_flag_as_a_global_int_param(self):
        text = _read(GENERATOR)
        self.assertIn('"SS_BLOCK_ATK_MAX": "int"', text)
        self.assertIn('"SS_BLOCK_ATK_MAX")', text)

    def test_power_filter_rows(self):
        rows = _manifest_rows("POWER_FILTER")
        self.assertEqual(len(rows), 2)
        (act,) = [r for r in rows if r["trigger"] == "ACTIVATE"]
        self.assertEqual((act["kind"], act.get("stays_on_field"), act["steps"]), ("SPELL", True, []))
        (rule,) = [r for r in rows if r["trigger"] == "RULE"]
        self.assertEqual((rule["rules"], rule["param"]), (["SS_BLOCK_ATK_MAX"], 1000))

    def test_power_filter_legacy_is_removed(self):
        for rel in LEGACY_REMOVED[:2]:
            self.assertFalse((ROOT / rel).exists(), rel)
        self.assertNotIn("`Power Filter` | `src_custom/spell_effects/power_filter.c`", _read(TALLY))

    def test_power_filter_record_is_converted(self):
        record = _status_record("fiveds_research_status.json", "POWER_FILTER")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "INF16"))


class Block2SummonPrior(unittest.TestCase):
    def test_generator_allows_prior_on_special_summon_only_for_these_ops(self):
        text = _read(GENERATOR)
        self.assertIn('PRIOR_COUNT_OPS = ("SK_DRAW", "SK_SPECIAL_SUMMON")', text)
        self.assertIn("on SK_SPECIAL_SUMMON takes no pick and no who BOTH", text)

    def test_runtime_reads_the_prior_count_before_the_limit(self):
        body = _read(OPS_C).split("static enum DuelActionResult SpecialSummonFrom(")[1].split("\n}\n")[0]
        self.assertIn("if (step->a2 == EFFECT_COUNT_PRIOR) {", body)
        self.assertIn("limit = (run->prior != NULL) ? run->prior->count : 0;", body)
        self.assertIn("return DUEL_ACTION_NO_TARGET;", body.split("EFFECT_COUNT_PRIOR) {")[1][:400])

    def test_gate_passes_a_prior_summon(self):
        text = _read(OPS_C)
        self.assertIn("if (plain.a2 == EFFECT_COUNT_PRIOR) {", text)
        at = text.index("if (plain.a2 == EFFECT_COUNT_PRIOR) {")
        self.assertIn("return TRUE;", text[at:at + 700])

    def test_header_comment_names_the_summon(self):
        self.assertIn("INF16: SK_SPECIAL_SUMMON takes it too", _read(SKELETON_H))

    def test_shamanism_row(self):
        (row,) = _manifest_rows("AMAZONESS_SHAMANISM")
        self.assertEqual((row["kind"], row["trigger"]), ("TRAP", "ACTIVATE"))
        destroy, summon = row["steps"]
        self.assertEqual((destroy["op"], destroy["who"], destroy["zone"], destroy["count"]),
                         ("SK_DESTROY", "SELF", "MONSTERS", "ALL"))
        self.assertTrue(destroy["filter"]["face_up_only"])
        self.assertEqual((summon["op"], summon["from"], summon["count"], summon["position"]),
                         ("SK_SPECIAL_SUMMON", "GRAVEYARD", "PRIOR", "DEFENSE"))
        self.assertEqual(summon["filter"]["level_max"], 4)
        self.assertEqual(summon["filter"]["name_contains"], "Amazoness")

    def test_shamanism_legacy_and_todo_are_removed(self):
        self.assertFalse((ROOT / "src_custom/trap_effects/amazoness_shamanism.c").exists())
        self.assertNotIn("TODO: wire AMAZONESS_SHAMANISM", _read(ROOT / "src_custom" / "trap_effect_hooks.c"))

    def test_shamanism_record_is_converted(self):
        record = _status_record("vrains_research_status.json", "AMAZONESS_SHAMANISM")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "INF16"))


class Block3CannotBeDestroyedBySpells(unittest.TestCase):
    def test_flag_is_a_define_at_bit_41(self):
        self.assertIn("#define EFFECT_RULE_CANNOT_BE_DESTROYED_BY_SPELLS ((u64)1 << 41)", _read(EFFECT_H))

    def test_zone_flag_list_has_it(self):
        text = _read(GENERATOR)
        zone = text.split("ZONE_RULE_NAMES = (", 1)[1].split("SELF_ONLY_RULE_NAMES = (", 1)[0]
        self.assertIn('"CANNOT_BE_DESTROYED_BY_SPELLS"', zone)

    def test_reader_is_in_destroy_zone_and_returns_no_target(self):
        body = _read(DUEL_HELPERS).split("enum DuelActionResult Duel_DestroyZone(")[1].split("\n}\n")[0]
        self.assertIn("if (Duel_IsSpellEffectResolving() && Effect_ZoneHasRule(zone, EFFECT_RULE_CANNOT_BE_DESTROYED_BY_SPELLS))\n    return DUEL_ACTION_NO_TARGET;",
                      body)
        self.assertNotIn("EvilHeroInfernalSniper_PreventsDestroy", body)

    def test_sniper_legacy_is_removed(self):
        for rel in LEGACY_REMOVED[3:]:
            self.assertFalse((ROOT / rel).exists(), rel)
        self.assertNotIn("ShouldActivateEvilHeroInfernalSniperTurnEffect", _read(ROOT / "src_custom" / "turn_effect_hooks.c"))
        self.assertNotIn("evil_hero_infernal_sniper.h", _read(DUEL_HELPERS))

    def test_sniper_rows(self):
        rows = _manifest_rows("EVIL_HERO_INFERNAL_SNIPER")
        self.assertEqual(len(rows), 2)
        (rule,) = [r for r in rows if r["trigger"] == "RULE"]
        self.assertEqual(rule["rules"], ["CANNOT_BE_DESTROYED_BY_SPELLS"])
        (standby,) = [r for r in rows if r["trigger"] == "ON_STANDBY"]
        self.assertEqual(standby["while"], {"self_position": "DEFENSE"})
        self.assertEqual(standby["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000}])

    def test_sniper_record_is_converted(self):
        record = _status_record("gx_research_status.json", "EVIL_HERO_INFERNAL_SNIPER")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "INF16"))


class Bookkeeping(unittest.TestCase):
    def test_tally_total_and_rows(self):
        text = _read(TALLY)
        self.assertIn("- `678` effects", text)
        for row in ("Power Filter", "Amazoness Shamanism", "Evil Hero Infernal Sniper"):
            self.assertNotIn(f"`{row}`", text, row)

    def test_layouts_553_to_564_are_registered(self):
        table = _read(TABLE)
        self.assertEqual(table.count("MECHANICS_TUTORIAL_ENTRY("), 662)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)
        for name in ("INF16PFLowBlocked", "INF16SCLowCtl", "INF16PFHighAllowed", "INF16PFMixedGY",
                     "INF16ShamanCount2", "INF16ShamanFewer", "INF16ShamanNoCandidate", "INF16ShamanNoTargetCtl",
                     "INF16SniperSoulTakerBlocked", "INF16SoulTakerKuribohCtl", "INF16SniperStandbyBurn",
                     "INF16SniperAttackCtl"):
            self.assertIn(f"sScreenshotLayout_{name}", table, name)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", _read(LAYOUTS_C), name)

    def test_inf16_layouts_set_no_player_deck_top(self):
        text = _read(LAYOUTS_C).split("INF16 BEGIN", 1)[1].split("INF17 THUNDER GIANT BEGIN", 1)[0]
        self.assertNotIn("ELEMENTAL_HERO_BLAZEMAN, CARD_NONE, CARD_NONE", text)

    def test_doc_has_the_inf16_section(self):
        self.assertIn("## INF16", _read(DOC))

    def test_ai_sim_backup_size_is_unchanged(self):
        self.assertIn("0x646", _read(ROOT / "include" / "ai_sim_effect_backup.h"))


if __name__ == "__main__":
    unittest.main()
