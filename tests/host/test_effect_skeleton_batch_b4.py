"""Batch B4: four cards converted to skeleton entries, and the skeleton trigger guards respect Imperial Order and World
Suppression.

Mazera DeVille (ON_SUMMON, SK_REQUIRE Pandemonium, discard 3), Horus the Black Flame Dragon LV6 (ON_BATTLE_DESTROYS, send
self and Special Summon LV8 from the Deck), Silent Magician LV4 (ON_ANY_SPELL counter, ON_STANDBY evolve with 5 counters)
and Triangle Ecstasy Spark (ACTIVATE, Harpie Lady Sisters +1 stage until the End Phase).

Part 1 checks the manifest entries, the registry rows, the removed legacy files and functions, the card text, the tally and
the Horus LV6 screenshot layout (--layout 26). Part 2 checks the guards in effect_skeleton_triggers.c.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
IMPERIAL_H = ROOT / "include" / "imperial_order.h"
WORLD_H = ROOT / "include" / "world_suppression.h"

NEW_TEXT = {
    "MAZERA_DEVILLE": "When this card is Summoned while Pandemonium is face-up on your side: your opponent discards 3 random cards.",
    "HORUS_THE_BLACK_FLAME_DRAGON_LV6": "When this card destroys a monster by battle: send it to the GY; Special Summon 1 Horus LV8 from your Deck.",
    "SILENT_MAGICIAN_LV4": "Each time a Spell Card is activated, place 1 Spell Counter on this card (max 5). During your Standby Phase, with 5 counters: send it to the GY; Special Summon 1 Silent Magician LV8 from your Deck.",
    "TRIANGLE_ECSTASY_SPARK": "All face-up Harpie Lady Sisters on the field gain 500 ATK and DEF until the End Phase.",
}

REMOVED_FILES = (
    ROOT / "src_custom" / "permanent_effects" / "horus_the_black_flame_dragon_lv6.c",
    ROOT / "src_custom" / "activated_effects" / "silent_magician_lv4.c",
    ROOT / "include" / "silent_magician_lv4.h",
    ROOT / "src_custom" / "spell_effects" / "triangle_ecstasy_spark.c",
    ROOT / "include" / "triangle_ecstasy_spark.h",
)

REMOVED_NAMES = (
    "TryMazeraDevilleOnMonsterPlacement", "CanActivateMAZERA_DEVILLE", "ActivateMAZERA_DEVILLEEffect",
    "ShouldActivateHORUS_THE_BLACK_FLAME_DRAGON_LV6", "ActivateHORUS_THE_BLACK_FLAME_DRAGON_LV6",
    "SilentMagicianLv4_ApplyDynamicZoneStats", "SilentMagicianLv4_NoteSpellResolved",
    "TryApplySilentMagicianLv4Standby", "CanActivateSILENT_MAGICIAN_LV4", "ActivateSILENT_MAGICIAN_LV4Effect",
    "ApplyTriangleEcstasySparkAtkToCardInfo", "TriangleEcstasySpark_ArmOppTrapLock",
    "TriangleEcstasySpark_BlocksOppTrap", "TriangleEcstasySpark_ClearOnTurnBoundary",
    "EffectTRIANGLE_ECSTASY_SPARK", "TRIANGLE_ECSTASY_SPARK_SelfCheck",
)

# Each card constant may still appear in these hand-written files, because other code reads it (see the reasons).
KEPT_REFERENCES = {
    # The summon procedure (Special Summon from hand by tributing a Warrior of Zera) is not an effect.
    "MAZERA_DEVILLE": {"src_custom/code_8043EF4_hooks.c", "src_custom/activated_effects/mazera_deville.c"},
    # LV4 evolves into LV6 at the End Phase; LV6 is the target of that route.
    "HORUS_THE_BLACK_FLAME_DRAGON_LV6": {"src_custom/permanent_effects/horus_end_phase.c"},
    # Harpie Perfumer's list of Spells and Traps that name Harpie Lady Sisters (archetype support).
    "TRIANGLE_ECSTASY_SPARK": {"src_custom/permanent_effects/harpie_perfumer.c"},
    "SILENT_MAGICIAN_LV4": set(),
}


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entries(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


def _card(const: str) -> dict:
    (entry,) = [c for c in json.loads(_read(CARD_MANIFEST))["cards"] if c.get("card_const") == const]
    return entry


def _function_body(text: str, signature: str) -> str:
    """Body of the C function whose header starts with signature (brace-matched)."""
    start = text.index(signature)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace:i + 1]
    raise AssertionError(f"unbalanced body for {signature}")


def _layout_body(name: str) -> str:
    text = _read(LAYOUTS_C)
    start = text.index(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA = {{")
    end = text.index("\n};", start)
    return text[start:end + 3]


def _c_sources():
    for base in (ROOT / "src_custom", ROOT / "include"):
        for path in base.rglob("*"):
            if path.suffix not in (".c", ".h", ".inc") or not path.is_file():
                continue
            rel = path.relative_to(ROOT)
            parts = rel.parts
            if "generated" in parts or "debug" in parts or "constants" in parts:
                continue
            yield rel.as_posix(), path


class TestManifestEntries(unittest.TestCase):
    def test_mazera_summon_entry(self):
        (entry,) = _manifest_entries("MAZERA_DEVILLE")
        self.assertEqual(entry["trigger"], "ON_SUMMON")
        self.assertEqual(entry["steps"], [
            {"op": "SK_REQUIRE", "who": "SELF", "card_on_field": "PANDEMONIUM"},
            {"op": "SK_DISCARD", "who": "OPP", "count": 3},
        ])

    def test_horus_lv6_battle_entry(self):
        (entry,) = _manifest_entries("HORUS_THE_BLACK_FLAME_DRAGON_LV6")
        self.assertEqual(entry["trigger"], "ON_BATTLE_DESTROYS")
        self.assertEqual(entry["steps"], [
            {"op": "SK_SEND_SELF_TO_GY"},
            {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
             "filter": {"card_kind": "MONSTER", "card_id": "HORUS_THE_BLACK_FLAME_DRAGON_LV8"}},
        ])
        self.assertNotIn("fires_without_target", entry)

    def test_silent_magician_lv4_has_counter_and_standby_entries(self):
        counter, standby = _manifest_entries("SILENT_MAGICIAN_LV4")
        self.assertEqual(counter["trigger"], "ON_ANY_SPELL")
        self.assertFalse(counter["show_text"])
        self.assertEqual(counter["steps"], [{"op": "SK_ADD_COUNTER", "count": 1, "max": 5}])
        self.assertEqual(standby["trigger"], "ON_STANDBY")
        self.assertEqual(standby["steps"], [
            {"op": "SK_REMOVE_COUNTER", "count": 5},
            {"op": "SK_SEND_SELF_TO_GY"},
            {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
             "filter": {"card_kind": "MONSTER", "card_id": "SILENT_MAGICIAN_LV8"}},
        ])
        for entry in (counter, standby):
            self.assertNotIn("fires_without_target", entry)

    def test_triangle_ecstasy_spark_is_an_activate_spell(self):
        (entry,) = _manifest_entries("TRIANGLE_ECSTASY_SPARK")
        self.assertEqual(entry["trigger"], "ACTIVATE")
        self.assertEqual(entry["kind"], "SPELL")
        self.assertEqual(entry["steps"], [
            {"op": "SK_STAGE", "who": "BOTH", "mode": "TURN", "count": "ALL", "amount": 1,
             "filter": {"card_kind": "MONSTER", "name_contains": "Harpie Lady Sisters"}},
        ])

    def test_no_entry_of_the_four_cards_fires_without_target(self):
        for card in NEW_TEXT:
            for entry in _manifest_entries(card):
                self.assertNotIn("fires_without_target", entry, msg=card)


class TestRegistryRows(unittest.TestCase):
    def _rows(self, card: str) -> str:
        text = _read(REGISTRY_INC)
        return "\n".join(block for block in text.split("  },") if f"    {card},\n" in block)

    def test_mazera_row_is_on_summon_with_self_summoned_guard(self):
        rows = self._rows("MAZERA_DEVILLE")
        self.assertIn("EFFECT_EVENT_ON_SUMMON", rows)
        self.assertIn("EffectCond_SkelSelfSummoned", rows)

    def test_horus_lv6_row_is_on_battle_destroys(self):
        rows = self._rows("HORUS_THE_BLACK_FLAME_DRAGON_LV6")
        self.assertIn("EFFECT_EVENT_ON_BATTLE_DESTROYS", rows)
        self.assertIn("EffectCond_SkelBattleDestroys", rows)
        self.assertNotIn("EFFECT_EVENT_ON_TURN_STANDBY", rows)

    def test_silent_magician_lv4_has_card_activate_and_standby_rows(self):
        rows = self._rows("SILENT_MAGICIAN_LV4")
        self.assertIn("EFFECT_EVENT_ON_CARD_ACTIVATE", rows)
        self.assertIn("EffectCond_SkelAnySpell", rows)
        self.assertIn("EFFECT_EVENT_ON_TURN_STANDBY", rows)
        self.assertIn("EffectCond_SkelStandby", rows)
        self.assertEqual(rows.count("    SILENT_MAGICIAN_LV4,\n"), 2)

    def test_triangle_row_is_an_activate_spell_row(self):
        rows = self._rows("TRIANGLE_ECSTASY_SPARK")
        self.assertIn("EFFECT_KIND_SPELL", rows)
        self.assertIn("EFFECT_TYPE_ACTIVATE", rows)
        self.assertIn("EffectCond_SkeletonGate", rows)

    def test_silent_standby_gate_uses_the_counter_count(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_REMOVE_COUNTER, 0, 0, 5, 0, 0 },", table)
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_REMOVE_COUNTER:", ops)
        self.assertIn("return run->source != NULL && EffectCounters_Get(run->source) >= plain.a2;", ops)


class TestLegacyWiringRemoved(unittest.TestCase):
    def test_bespoke_files_are_absent(self):
        for path in REMOVED_FILES:
            self.assertFalse(path.exists(), msg=f"{path} must be deleted")

    def test_removed_function_names_are_gone(self):
        for rel, path in _c_sources():
            text = _read(path)
            for name in REMOVED_NAMES:
                self.assertNotIn(name, text, msg=f"{rel} still names {name}")

    def test_card_constants_appear_only_in_kept_places(self):
        for card, allowed in KEPT_REFERENCES.items():
            found = {rel for rel, path in _c_sources() if re.search(rf"\b{card}\b", _read(path))}
            self.assertEqual(found, allowed, msg=card)

    def test_horus_lv6_route_is_gone_but_lv4_route_stays(self):
        text = _read(ROOT / "src_custom" / "permanent_effects" / "horus_end_phase.c")
        self.assertIn("{ HORUS_THE_BLACK_FLAME_DRAGON_LV4, HORUS_THE_BLACK_FLAME_DRAGON_LV6 },", text)
        self.assertNotIn("HORUS_THE_BLACK_FLAME_DRAGON_LV8", text)
        self.assertNotIn("{ 4, 8 }", text)
        self.assertIn("MarkHorusPendingIfDestroyedOpponent(HORUS_THE_BLACK_FLAME_DRAGON_LV4, 0);", text)

    def test_mazera_summon_procedure_is_still_wired(self):
        hooks = _read(ROOT / "src_custom" / "code_8043EF4_hooks.c")
        self.assertIn("handCardId == MAZERA_DEVILLE\n          && TrySpecialSummonMazeraDevilleFromHand(gDuelCursor.currentX)", hooks)
        text = _read(ROOT / "src_custom" / "activated_effects" / "mazera_deville.c")
        self.assertIn("u8 TrySpecialSummonMazeraDevilleFromHand(u8 handZone)", text)
        self.assertNotIn("MAZERA_DEVILLE, 2", text)  # popup 2 described the removed Pandemonium rider

    def test_torpedo_fish_keeps_the_other_spell_immunities(self):
        text = _read(ROOT / "src_custom" / "card_passives" / "torpedo_fish.c")
        self.assertIn("if (cardId == SILENT_MAGICIAN_LV8)", text)
        self.assertIn("if (cardId == THE_AGENT_OF_FORCE_MARS", text)


class TestCardText(unittest.TestCase):
    def test_popup_1_is_the_new_text(self):
        for card, text in NEW_TEXT.items():
            self.assertEqual(_card(card)["effect_texts"]["popup_1"], text, msg=card)

    def test_no_card_keeps_a_popup_beyond_popup_1(self):
        # popup_2 / popup_3 described the removed riders (Mazera's "not applied", Silent Magician's ATK and Standby text).
        for card in NEW_TEXT:
            popups = [k for k in _card(card)["effect_texts"] if k != "popup_1"]
            self.assertEqual(popups, [], msg=card)

    def test_pages_are_the_new_text_with_the_summon_procedure_kept(self):
        for card, text in NEW_TEXT.items():
            pages = _card(card)["description"]["pages"]
            if card == "MAZERA_DEVILLE":
                self.assertTrue(pages.startswith("This card cannot be Normal Summoned or Set."), msg=pages)
                self.assertTrue(pages.endswith(text), msg=pages)
                self.assertNotIn("not applied", pages)
            else:
                self.assertEqual(pages, text, msg=card)

    def test_horus_text_no_longer_says_spell_immunity(self):
        self.assertNotIn("unaffected by Spell effects", json.dumps(_card("HORUS_THE_BLACK_FLAME_DRAGON_LV6")))


class TestTally(unittest.TestCase):
    def test_removed_rows_are_gone_and_the_total_matches(self):
        tally = _read(TALLY_MD)
        for rel in ("src_custom/permanent_effects/horus_the_black_flame_dragon_lv6.c",
                    "src_custom/spell_effects/triangle_ecstasy_spark.c",
                    "src_custom/activated_effects/silent_magician_lv4.c"):
            self.assertNotIn(rel, tally)
        rows = sum(1 for line in tally.splitlines() if line.startswith("| `"))
        self.assertIn(f"- `{rows}` effects", tally)
        self.assertIn("mazera_deville.c", tally)  # the summon procedure stays in the file


class TestScreenshotLayout(unittest.TestCase):
    def test_horus_lv6_layout_board_and_deck_top(self):
        body = _layout_body("HorusTheBlackFlameDragonLv6")
        self.assertIn("{ TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("{ TD_ATK(HORUS_THE_BLACK_FLAME_DRAGON_LV6), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("  8000,\n  8000,\n  FIELD_NONE,\n  0,\n  2,\n  CARD_NONE,\n", body)  # turnNumber 2
        self.assertTrue(body.rstrip().endswith("{ HORUS_THE_BLACK_FLAME_DRAGON_LV8, CARD_NONE, CARD_NONE },\n};"))

    def test_horus_lv6_layout_is_declared_titled_and_last(self):
        # LB1 appends layouts 64 to 67 after the old last entry: the slice drops four more (was [:-32]).
        # OPT1 appends layout 63 (--layout 63) after the old last entry: the slice drops one more entry, the indices below stay.
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_HorusTheBlackFlameDragonLv6;",
                      _read(LAYOUTS_H))
        self.assertIn('static const u8 sShot_Title_HorusTheBlackFlameDragonLv6[] APPEND_RODATA = "Horus the Black Flame Dragon LV6";',
                      _read(MECH_SCRIPTS))
        # S7a appends White-Horned Dragon, S7b Wild Nature's Release, S8 Tornado Bird; this test checks the entries before them.
        entries = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))[:-39]  # PG1 appends Mad Sword Beast (was [:-38]). OPT2 appends Red Gadget and Cyber Phoenix (two more; was [:-36]). TS2 appends 4 more (was [:-27])  # SD2: Milus Radiant and Muka Muka (two more after the old last). C1a: Giant Rat (53) and Peten (54) are two more entries after it. GY_IGNITION: Destiny HERO - Malicious (--layout 49) is one more entry after it. FIX1: Fenrir (--layout 47) is one more entry after the old last. ITT: Invader of the Throne (--layout 46) is one more entry after the old last; LPG1: one more entry (FIRE_PRINCESS). POS1 appends Book of Moon (--layout 44). FK1 Mirror Force (AI) (--layout 43): strip it too. Surface (--layout 41): strip it too. Icarus Attack (AI) (--layout 40): strip it too. B2 appends Gladius (--layout 38): strip it too; B1 appends Dragon's Mirror (--layout 37): strip it too
        self.assertEqual(entries[-6], "sScreenshotLayout_HorusTheBlackFlameDragonLv6")  # S5a appended Ring, S5b Limiter Removal (S6a/S6b after)
        self.assertEqual(entries[-5], "sScreenshotLayout_RingOfDestruction")
        self.assertEqual(entries[-4], "sScreenshotLayout_LimiterRemoval")
        # C4b: [:-5] strips MST and Kaibaman too.
        # S6a appended Gravity Bind (--layout 29) and Mirror Wall (--layout 30)
        self.assertEqual(entries[-3], "sScreenshotLayout_GravityBind")
        self.assertEqual(entries[-2], "sScreenshotLayout_MirrorWall")
        self.assertEqual(entries[-1], "sScreenshotLayout_PaladinOfWhiteDragon")  # S6b, --layout 31
        self.assertEqual(len(entries), 31)  # --layout 26 (Horus LV6), --layout 27 (Ring of Destruction, S5a), 28 (Limiter, S5b), 29 and 30 (S6a), 31 (S6b)


class TestGuardsRespectNegation(unittest.TestCase):
    """Part 2: the skeleton guards that can run a Spell row refuse it under Imperial Order, and a Field Spell row under
    World Suppression. ACTIVATE rows are not changed (the activation is refused before it starts)."""

    SPELL_ROW_GUARDS = (
        "u8 EffectCond_SkelSelfEvent(",
        "u8 EffectCond_SkelSelfSummoned(",
        "u8 EffectCond_SkelStandby(",
        "u8 EffectCond_SkelEndPhase(",
        "u8 EffectCond_SkelOppActivate(",
        "u8 EffectCond_SkelPermanent(",
    )

    def test_helpers_are_declared_where_the_guards_include_them(self):
        self.assertIn("u8 IsImperialOrderNegatingSpell(u16 cardId);", _read(IMPERIAL_H))
        self.assertIn("u8 IsWorldSuppressionNegatingFieldSpell(u16 cardId);", _read(WORLD_H))
        self.assertIn('#include "world_suppression.h"', _read(TRIGGERS_C))

    def test_each_spell_row_guard_checks_both_negations_before_it_runs(self):
        text = _read(TRIGGERS_C)
        for signature in self.SPELL_ROW_GUARDS:
            body = _function_body(text, signature)
            self.assertIn("IsImperialOrderNegatingSpell(", body, msg=signature)
            self.assertIn("IsWorldSuppressionNegatingFieldSpell(", body, msg=signature)
            io_at = body.index("IsImperialOrderNegatingSpell(")
            ws_at = body.index("IsWorldSuppressionNegatingFieldSpell(")
            for at in (io_at, ws_at):
                self.assertIn("return FALSE;", body[at:at + 200], msg=signature)
            # The refusal comes before the guard hands the row to the gate or sets the zone it runs on.
            anchor = min(body.index(s) for s in ("ctx->zone =", "SkelTargetGate(ctx)") if s in body)
            self.assertLess(max(io_at, ws_at), anchor, msg=signature)

    def test_standby_and_end_phase_keep_the_imperial_order_literal(self):
        text = _read(TRIGGERS_C)
        for signature in ("u8 EffectCond_SkelStandby(", "u8 EffectCond_SkelEndPhase("):
            self.assertIn("IsImperialOrderNegatingSpell(ctx->effect->cardId)", _function_body(text, signature))
            self.assertIn("IsWorldSuppressionNegatingFieldSpell(ctx->effect->cardId)", _function_body(text, signature))

    def test_activate_gate_is_unchanged(self):
        body = _function_body(_read(TRIGGERS_C), "u8 EffectCond_SkeletonGate(")
        self.assertNotIn("IsImperialOrderNegatingSpell", body)
        self.assertNotIn("IsWorldSuppressionNegatingFieldSpell", body)

    def test_monster_event_and_trap_guards_do_not_check_negation(self):
        text = _read(TRIGGERS_C)
        for signature in ("u8 EffectCond_SkelAnySpell(", "u8 EffectCond_SkelBattleDestroys(",
                          "u8 EffectCond_SkelBattleDamage(", "u8 EffectCond_SkelOppSummon(",
                          "u8 EffectCond_SkelTrapOppSpell(", "u8 EffectCond_SkelTrapAnySpell("):
            body = _function_body(text, signature)
            self.assertNotIn("IsImperialOrderNegatingSpell", body, msg=signature)
            self.assertNotIn("IsWorldSuppressionNegatingFieldSpell", body, msg=signature)


if __name__ == "__main__":
    unittest.main()
