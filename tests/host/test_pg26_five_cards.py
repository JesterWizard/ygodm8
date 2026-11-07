"""PG26: Card of Sanctity, Monster Recovery and Mystik Wok as skeleton entries (Self-Destruct Button and Ultimate Offering deferred).

Pins the manifest shapes, the new encodings (SK_BANISH HAND, SK_RETURN_TO_DECK MONSTERS, SK_SET_LP, the owned_by_self filter, the
lp_behind_by / hand_no_opp_owned gates, SK_TRIBUTE note_last, the CHOOSE_ATK_DEF LAST CARD form), the legacy files gone, and the layouts.
Counts and end positions are not pinned: entries and layouts are found with tests/host/layout_helpers.py.
"""

import json
import unittest
from pathlib import Path

from layout_helpers import MECH_TABLE, SCRIPTS_MANIFEST, TALLY_MD, mechanics_symbols, read_text, layout_index

ROOT = Path(__file__).resolve().parents[2]
REGISTRY = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
CONTROL = ROOT / "src_custom" / "effect_system" / "effect_skeleton_control.c"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
LAYOUTS = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARDS = ["CARD_OF_SANCTITY", "MONSTER_RECOVERY", "MYSTIK_WOK"]
DEFERRED = ["SELF_DESTRUCT_BUTTON", "ULTIMATE_OFFERING"]
LAYOUT_NAMES = ["PG26CardOfSanctity", "PG26MonsterRecovery", "PG26MystikWok"]
LEGACY_FILES = [
    "src_custom/spell_effects/card_of_sanctity.c",
    "src_custom/spell_effects/monster_recovery.c",
    "src_custom/spell_effects/mystik_wok.c",
]


def _entries(card_id):
    scripts = json.loads(read_text(SCRIPTS_MANIFEST))["scripts"]
    return [e for e in scripts if e.get("cardId") == card_id]


class ManifestShapeTests(unittest.TestCase):
    def test_each_card_has_one_skeleton_entry(self):
        for card in CARDS:
            self.assertEqual(len(_entries(card)), 1, card)

    def test_card_of_sanctity_banishes_the_field_and_hand_then_draws_to_two(self):
        steps = _entries("CARD_OF_SANCTITY")[0]["steps"]
        self.assertEqual(steps[0], {"op": "SK_BANISH", "who": "SELF", "zone": "FIELD", "count": "ALL",
                                    "filter": {"exclude_self": True}})
        self.assertEqual(steps[1], {"op": "SK_BANISH", "who": "SELF", "zone": "HAND", "count": "ALL"})
        self.assertEqual(steps[2], {"op": "SK_DRAW", "who": "SELF", "to_hand_size": 2})

    def test_monster_recovery_gates_then_returns_the_monster_and_the_hand_then_draws_prior(self):
        steps = _entries("MONSTER_RECOVERY")[0]["steps"]
        self.assertEqual(steps[0], {"op": "SK_REQUIRE", "hand_no_opp_owned": True})
        self.assertEqual(steps[1]["zone"], "MONSTERS")
        self.assertTrue(steps[1]["pick"])
        self.assertTrue(steps[1]["filter"]["owned_by_self"])
        self.assertEqual(steps[2], {"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "HAND", "all": True})
        self.assertEqual(steps[3], {"op": "SK_DRAW", "who": "SELF", "count": "PRIOR"})

    def test_mystik_wok_tributes_with_note_last_and_gains_the_chosen_stat(self):
        steps = _entries("MYSTIK_WOK")[0]["steps"]
        self.assertTrue(steps[0]["note_last"])
        self.assertEqual(steps[0]["op"], "SK_TRIBUTE")
        self.assertEqual(steps[1], {"op": "SK_CHANGE_LP", "who": "SELF",
                                    "amount": {"from": "LAST_CARD", "stat": "CHOOSE_ATK_DEF", "sign": 1}})

    def test_deferred_cards_have_no_skeleton_entry(self):
        for card in DEFERRED:
            self.assertEqual(_entries(card), [], card)

    def test_deferred_cards_keep_their_legacy_files(self):
        for rel in ["src_custom/trap_effects/self_destruct_button.c", "src_custom/trap_effects/ultimate_offering.c",
                    "include/self_destruct_button.h"]:
            self.assertTrue((ROOT / rel).exists(), rel)

    def test_notes_exist_for_the_five_cards_without_comment_keys(self):
        notes = json.loads(read_text(NOTES))["notes"]
        for card in CARDS:
            self.assertIn(card, notes)
            for note in notes[card]:
                self.assertNotIn("comment", note)

    def test_card_data_popups_use_the_approved_texts(self):
        manifest = json.loads(read_text(ROOT / "tools" / "card_data_manifest.json"))["cards"]
        by_const = {c["card_const"]: c for c in manifest}
        for card in CARDS:
            self.assertEqual(by_const[card]["effect_texts"]["popup_1"], by_const[card]["description"]["pages"], card)
        self.assertEqual(by_const["SELF_DESTRUCT_BUTTON"]["spellEffect"], 0)


class GeneratedTableTests(unittest.TestCase):
    def test_used_flags_are_in_the_generated_table(self):
        table = read_text(REGISTRY)
        self.assertIn("EFFECT_LAST_CHOOSE_ATK_DEF", table)
        self.assertIn("EFFECT_TRIBUTE_NOTE_LAST", table)

    def test_unused_blocks_are_built_and_tested_in_source(self):
        # SK_SET_LP and lp_behind_by have no card now (Self-Destruct Button deferred): they stay in the generator, the C ops
        # and the header, and the generator's own sample check renders them (check_pg26_five_cards).
        generator = read_text(GENERATOR)
        ops = read_text(OPS)
        header_ops = read_text(ROOT / "include" / "effect_scripts.h")
        header_req = read_text(ROOT / "include" / "effect_skeleton.h")
        self.assertIn('"SK_SET_LP": "EFFECT_SCRIPT_SK_SET_LP"', generator)
        self.assertIn('"lp_behind_by": ("EFFECT_REQ_LP_BEHIND_BY"', generator)
        self.assertIn("EFFECT_SCRIPT_SK_SET_LP", header_ops)
        self.assertIn("EFFECT_REQ_LP_BEHIND_BY", header_req)
        self.assertIn("case EFFECT_REQ_LP_BEHIND_BY:", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_SET_LP:\n    return SetLpOp(step, run);", ops)


class CSideTests(unittest.TestCase):
    def test_set_lp_is_dispatched_gated_and_listed(self):
        ops = read_text(OPS)
        self.assertIn("case EFFECT_SCRIPT_SK_SET_LP:\n    return SetLpOp(step, run);", ops)
        self.assertIn("op == EFFECT_SCRIPT_SK_SET_LP", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_SET_LP:\n    return TRUE;", ops)

    def test_ownership_helper_reads_the_control_return_slots(self):
        control = read_text(CONTROL)
        self.assertIn("u8 EffectSkeleton_ZoneOwnedBySelf(const struct DuelCard *zone)", control)
        self.assertIn("gEffectControlReturnCells[slot] == cell", control)

    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_tally_has_no_rows_for_the_five_cards(self):
        tally = read_text(TALLY_MD)
        for name in ["Monster Recovery", "Mystik Wok"]:
            self.assertNotIn("`" + name + "`", tally)
        self.assertIn("`Self-Destruct Button`", tally)
        self.assertIn("`Ultimate Offering`", tally)


class LayoutTests(unittest.TestCase):
    def test_pg26_layouts_are_in_the_mechanics_table_after_the_old_ones(self):
        symbols = mechanics_symbols(read_text(MECH_TABLE))
        last_old = layout_index("sScreenshotLayout_PG25JowlsDirectSwords", symbols)
        header = read_text(LAYOUTS_H)
        for name in LAYOUT_NAMES:
            self.assertGreater(layout_index("sScreenshotLayout_" + name, symbols), last_old, name)
            self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_" + name, header)
            self.assertIn("const struct TimedDuelLayout sScreenshotLayout_" + name, read_text(LAYOUTS))


class HandGateSourceTests(unittest.TestCase):
    """PG27: a Spell's hand-zone gate leaves the source out of the hand count, and a hand Spell is gated before it leaves the hand."""

    def test_hand_zone_gates_count_through_the_source_exclusion(self):
        ops = read_text(OPS)
        self.assertIn("static u8 ZoneInHandOf(u8 turnDuelist, const struct DuelCard *zone)", ops)
        self.assertIn("static u16 CountHandGateTargets(u8 who, u16 filter, const struct EffectRunCtx *run, u8 flags)", ops)
        helper = ops[ops.index("static u16 CountHandGateTargets("):]
        helper = helper[:helper.index("\n}\n")]
        self.assertIn("ZoneInHandOf(duelist, run->source)", helper)
        self.assertIn("total--;", helper)
        banish = ops[ops.index("  case EFFECT_SCRIPT_SK_BANISH:\n    if (plain.a0 > EFFECT_WHO_BOTH)"):]
        banish = banish[:banish.index("case EFFECT_SCRIPT_SK_SET_LP:")]
        self.assertIn("CountHandGateTargets(plain.a0, plain.filter, run, SK_FLAG_SKIP_GODS)", banish)
        discard = ops[ops.index("  case EFFECT_SCRIPT_SK_DISCARD:\n    /* \"all\" (PG20)"):]
        discard = discard[:discard.index("case EFFECT_SCRIPT_SK_TRIBUTE:")]
        self.assertIn("CountHandGateTargets(plain.a0, plain.filter, run, 0) + HandAddCredit(&plain, handAdded) > 0", discard)
        self.assertNotIn("CountTargetsForWho(&plain, run, EFFECT_ZONE_HAND, 0)", discard)

    def test_the_source_is_not_counted_in_the_hand_so_a_lone_card_of_sanctity_is_refused(self):
        ops = read_text(OPS)
        banish = ops[ops.index("  case EFFECT_SCRIPT_SK_BANISH:\n    if (plain.a0 > EFFECT_WHO_BOTH)"):]
        banish = banish[:banish.index("case EFFECT_SCRIPT_SK_SET_LP:")]
        self.assertIn("if (zone == EFFECT_ZONE_HAND)", banish)

    def test_effect_query_takes_the_card_zone_and_the_zone_wins_in_resolve(self):
        effect_c = read_text(ROOT / "src_custom" / "effect_system" / "effect.c")
        self.assertIn("u8 Effect_QueryShouldActivateAt(u16 cardId, u8 kind, struct DuelCard *zone)", effect_c)
        at = effect_c[effect_c.index("u8 Effect_QueryShouldActivateAt("):]
        at = at[:at.index("u8 Effect_QueryShouldActivate(u16 cardId, u8 kind)")]
        self.assertIn("ctx.zone = zone;", at)
        self.assertIn("e->code != EFFECT_CODE_ACTIVATE", at)
        wrapper = effect_c[effect_c.index("u8 Effect_QueryShouldActivate(u16 cardId, u8 kind)"):]
        self.assertIn("return Effect_QueryShouldActivateAt(cardId, kind, NULL);", wrapper[:200])
        self.assertIn("u8 Effect_QueryShouldActivateAt(u16 cardId, u8 kind, struct DuelCard *zone);",
                      read_text(ROOT / "include" / "effect.h"))

    def test_backrow_gate_names_the_spell_zone_and_placement_is_not_gated(self):
        # A hand Spell is Set on placement (no gate there: it may be Set before it can be activated). The refusal is at the
        # activation, on the backrow card, with its own zone as the gate's source.
        hooks = read_text(ROOT / "src_custom" / "code_8043EF4_hooks.c")
        self.assertIn("Effect_QueryShouldActivateAt(id, EFFECT_KIND_SPELL, zone) == EFFECT_SHOULD_NO", hooks)
        self.assertNotIn("HandSpellPlacementRefused", hooks)
        place = hooks[hooks.index("static void TryPlaceSelectedCardOnField_Local(void)"):]
        place = place[:place.index("default:")]
        self.assertNotIn("Effect_QueryShouldActivateAt", place)


if __name__ == "__main__":
    unittest.main()
