#!/usr/bin/env python3
"""PG13: five small skeleton blocks and their pre-GX cards (Molten Zombie, Precious Cards From Beyond, Man-Thro' Tro', Reload,
Double Summon). Checks the encodings, the removed legacy, the card data and the records. No counts and no end positions."""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
PREGX = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
PG13_CARDS = ("MOLTEN_ZOMBIE", "PRECIOUS_CARDS_FROM_BEYOND", "MAN_THRO_TRO", "RELOAD", "DOUBLE_SUMMON")
LEGACY_FILES = (
    "src_custom/activated_effects/molten_zombie.c",
    "src_custom/activated_effects/man_thro_tro.c",
    "include/man_thro_tro.h",
    "src_custom/spell_effects/precious_cards_from_beyond.c",
    "include/precious_cards_from_beyond.h",
    "src_custom/spell_effects/reload.c",
    "src_custom/spell_effects/double_summon.c",
)
LEGACY_SYMBOLS = ("CanActivateManThroTro", "ActivateManThroTroEffect", "ActivateMOLTEN_ZOMBIEEffect",
                  "TryMoltenZombieOnMonsterPlacement", "EffectReload", "EffectDoubleSummon", "EffectPreciousCardsFromBeyond",
                  "TryApplyPreciousCardsFromBeyondOnTributeSummon", "DUEL_CURSOR_MAN_THRO_TRO_TARGET")


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


def _enum_names(text, start_marker):
    body = text[text.index(start_marker):]
    body = body[:body.index("};")]
    return [m.group(1) for m in re.finditer(r"^\s*([A-Z][A-Z0-9_]*)\s*(?:,|=|$)", body, re.MULTILINE)]


class Pg13ManifestTests(unittest.TestCase):
    def test_molten_zombie_draws_on_a_special_summon_from_the_graveyard(self):
        (row,) = _rows("MOLTEN_ZOMBIE")
        self.assertEqual(row["trigger"], "ON_SUMMON")
        self.assertEqual(row["summon_mode"], "SPECIAL")
        self.assertEqual(row["summon_from"], "GRAVEYARD")
        self.assertEqual(row["steps"], [{"op": "SK_DRAW", "who": "SELF", "count": 1}])
        self.assertNotIn("opt", row)  # mandatory

    def test_precious_cards_is_a_stays_on_field_spell_with_a_two_tribute_draw(self):
        rows = _rows("PRECIOUS_CARDS_FROM_BEYOND")
        activate = [r for r in rows if r["trigger"] == "ACTIVATE"]
        draw = [r for r in rows if r["trigger"] == "ON_MY_SUMMON"]
        self.assertEqual(len(activate), 1)
        self.assertEqual(len(draw), 1)
        self.assertTrue(activate[0]["stays_on_field"])
        self.assertEqual(draw[0]["tributes_min"], 2)
        self.assertEqual(draw[0]["summon_mode"], "TRIBUTE")
        self.assertTrue(draw[0]["stays_on_field"])
        self.assertEqual(draw[0]["steps"], [{"op": "SK_DRAW", "who": "SELF", "count": 2}])

    def test_man_thro_tro_tributes_a_normal_non_token_monster_for_800(self):
        (row,) = _rows("MAN_THRO_TRO")
        self.assertEqual(row["trigger"], "IGNITION")
        self.assertFalse(row["opt"])
        self.assertEqual(row["steps"][0], {"op": "SK_TRIBUTE", "count": 1, "pick": True,
                                           "filter": {"card_kind": "MONSTER", "color": "NORMAL", "exclude_token": True}})
        self.assertEqual(row["steps"][1], {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -800})

    def test_reload_returns_the_hand_and_draws_the_same_number(self):
        (row,) = _rows("RELOAD")
        self.assertEqual(row["trigger"], "ACTIVATE")
        self.assertEqual(row["steps"], [{"op": "SK_RETURN_TO_DECK", "who": "SELF", "all": True},
                                        {"op": "SK_DRAW", "who": "SELF", "count": "PRIOR"}])

    def test_double_summon_grants_one_extra_normal_summon(self):
        (row,) = _rows("DOUBLE_SUMMON")
        self.assertEqual(row["trigger"], "ACTIVATE")
        self.assertEqual(row["steps"], [{"op": "SK_EXTRA_NORMAL_SUMMON"}])


class Pg13SourceTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_legacy_symbols_are_gone_from_custom_code(self):
        hits = []
        for path in list((ROOT / "src_custom").rglob("*.c")) + list((ROOT / "src_custom").rglob("*.h")) + \
                list((ROOT / "include").rglob("*.h")):
            if "generated" in path.parts:
                continue
            text = _read(path)
            for sym in LEGACY_SYMBOLS:
                if sym in text:
                    hits.append(f"{path.relative_to(ROOT)}: {sym}")
        self.assertEqual(hits, [])

    def test_monster_effect_slot_is_kept_as_unused(self):
        text = _read(ROOT / "include" / "constants" / "monster_effects.h")
        names = _enum_names(text, "enum {")
        self.assertIn("MONSTER_EFFECT_UNUSED_MAN_THRO_TRO", names)
        self.assertNotIn("MONSTER_EFFECT_MAN_THRO_TRO", names)
        i = names.index("MONSTER_EFFECT_UNUSED_MAN_THRO_TRO")
        # The slot did not move: its neighbours are the same as before the removal.
        self.assertEqual(names[i - 1], "MONSTER_EFFECT_SASUKE_SAMURAI_2")
        self.assertEqual(names[i + 1], "MONSTER_EFFECT_BREAKER_THE_MAGICAL_WARRIOR")

    def test_skeleton_encodings_are_in_the_headers(self):
        events = _read(ROOT / "include" / "effect_events.h")
        self.assertIn("#define EFFECT_SUMMON_FROM_HAND      0x20", events)
        self.assertIn("#define EFFECT_SUMMON_FROM_DECK      0x40", events)
        self.assertIn("#define EFFECT_SUMMON_FROM_GRAVEYARD 0x80", events)
        skel = _read(ROOT / "include" / "effect_skeleton.h")
        self.assertIn("#define EFFECT_FILTER_EXCLUDE_TOKEN  0x4000", skel)
        self.assertIn("#define EFFECT_COUNT_PRIOR 0xFE", skel)
        self.assertIn("u8 EffectCond_SkelMySummon(struct EffectCtx *ctx);", skel)

    def test_extra_summon_op_is_appended_after_stat_copy(self):
        names = _enum_names(_read(ROOT / "include" / "effect_scripts.h"), "enum EffectScriptStepOp")
        self.assertEqual(names[names.index("EFFECT_SCRIPT_SK_STAT_COPY") + 1], "EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON")

    def test_ops_run_the_new_paths(self):
        ops = _read(ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c")
        self.assertIn("case EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON:", ops)
        self.assertIn("EnableDoubleSummonForTurn();", ops)
        self.assertIn("if (step->a2 == EFFECT_COUNT_PRIOR) {", ops)
        self.assertIn("if ((filter->flags & EFFECT_FILTER_EXCLUDE_TOKEN)\n"
                      "      && (cardId == MOON_TOKEN || cardId == REPTILIANNE_TOKEN || cardId == WICKED_TOKEN))", ops)
        self.assertIn("opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;", ops)

    def test_summon_source_is_set_at_the_special_summon_sites(self):
        helpers = _read(ROOT / "src_custom" / "duel_helpers.c")
        self.assertIn("opts.summonFrom = EFFECT_SUMMON_FROM_HAND;", helpers)
        self.assertIn("opts.summonFrom = EFFECT_SUMMON_FROM_DECK;", helpers)
        self.assertIn("opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;", helpers)
        self.assertIn("return EFFECT_SUMMON_SPECIAL | from;", helpers)
        self.assertIn("opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;",
                      _read(ROOT / "src_custom" / "spell_effects" / "monster_reborn.c"))

    def test_generated_tables_carry_the_new_rows(self):
        table = _read(ROOT / "src_custom" / "generated" / "effect_scripts_table.inc")
        self.assertIn("EFFECT_SCRIPT_SK_EXTRA_NORMAL_SUMMON", table)
        self.assertIn("EFFECT_FILTER_EXCLUDE_TOKEN", table)
        dispatch = _read(ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc")
        for card in ("RELOAD", "DOUBLE_SUMMON", "PRECIOUS_CARDS_FROM_BEYOND"):
            self.assertNotIn(card, dispatch)


class Pg13CardDataTests(unittest.TestCase):
    def test_man_thro_tro_has_no_legacy_monster_effect(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        self.assertEqual(cards["MAN_THRO_TRO"]["monsterEffect"], 0)

    def test_popup_texts_are_the_approved_pages(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for card in PG13_CARDS:
            self.assertEqual(cards[card]["effect_texts"]["popup_1"], cards[card]["description"]["pages"], msg=card)

    def test_records_mark_the_five_converted_and_built(self):
        pregx = {r["const"]: r for r in json.loads(_read(PREGX))}
        for card in PG13_CARDS:
            self.assertEqual(pregx[card]["status"], "CONVERTED", msg=card)
            self.assertEqual(pregx[card]["batch"], "PG13", msg=card)
        missing = json.loads(_read(MISSING))
        self.assertEqual([c for c in missing["cards"] if c["cardId"] in PG13_CARDS], [])
        self.assertIn("PG13", [c["commit"] for c in missing["progress"]["converted"]])

    def test_tally_has_no_legacy_rows(self):
        text = _read(TALLY)
        for name in ("Molten Zombie", "Reload", "Double Summon", "Precious Cards From Beyond", "Man Thro Tro"):
            self.assertNotIn(f"`{name}`", text, msg=name)


if __name__ == "__main__":
    unittest.main()
