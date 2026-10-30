#!/usr/bin/env python3

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MINI_CARD_HOOKS = ROOT / "src_custom" / "mini_card_hooks.c"
CARD_HOOKS = ROOT / "src_custom" / "card_hooks.c"
HOURGLASS_EFFECT = ROOT / "src_custom" / "activated_effects" / "hourglass_of_life.c"
MANIFEST = ROOT / "tools" / "card_data_manifest.json"

NON_MONSTER_TYPES = {"TYPE_SPELL", "TYPE_TRAP", "TYPE_RITUAL"}
# Trap cards that intentionally carry monster ATK/DEF for tokens they summon.
NON_MONSTER_STAT_EXCEPTIONS = {"OJAMA_TRIO"}


def extract_function_body(source: str, function_name: str) -> str:
    pattern = rf"(?:void|u8) {re.escape(function_name)}\([^)]*\)\s*\{{"
    match = re.search(pattern, source)
    if match is None:
        raise AssertionError(f"Could not find function {function_name}")

    start = match.end()
    depth = 1
    index = start
    while index < len(source) and depth:
        char = source[index]
        if char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
        index += 1

    return source[start : index - 1]


class MiniCardStatOverlayTests(unittest.TestCase):
    def test_field_stat_overlay_uses_field_zone_stats(self):
        source = MINI_CARD_HOOKS.read_text()

        for function_name in (
            "sub_80572A8__Replacement",
            "sub_805733C__Replacement",
        ):
            body = extract_function_body(source, function_name)
            with self.subTest(function_name=function_name):
                self.assertIn("ZoneShowsCombatStats(arg1)", body)
                self.assertIn("ApplyFieldZoneStatsToCardInfo(arg1)", body)
                self.assertNotIn("SetFinalStat(&gStatMod)", body)
                self.assertNotIn("gCardInfo.spellEffect != SPELL_EFFECT_MONSTER", body)

    def test_shared_combat_stat_gate_uses_card_type_group(self):
        card_hooks = CARD_HOOKS.read_text()
        mini_card_hooks = MINI_CARD_HOOKS.read_text()

        self.assertIn("ZoneShowsCombatStats", card_hooks)
        self.assertIn("gCardData_NEW[zone->id].type < TYPE_SPELL", card_hooks)
        self.assertIn("EmbodimentOfApophisZoneIsMonsterForm(zone)", card_hooks)

        apply_body = extract_function_body(card_hooks, "ApplyFieldZoneStatsToCardInfo")
        self.assertIn("ZoneShowsCombatStats(zone)", apply_body)
        self.assertIn("GetStageModifiedStat_Hook", apply_body)
        self.assertIn("ComputeFinalStage(zone)", apply_body)
        dyn_pos = apply_body.index("Duel_TryApplyDynamicZoneStats(zone)")
        after_dyn = apply_body[dyn_pos : dyn_pos + 500]
        self.assertIn("ComputeFinalStage(zone)", after_dyn)
        self.assertIn("GetStageModifiedStat_Hook", after_dyn)
        self.assertIn("gSetFinalStatZone = NULL", apply_body)
        self.assertNotIn("SetFinalStat(&statMod)", apply_body)
        self.assertNotIn("GetFinalStage(zone)", apply_body)
        self.assertNotIn("gCardInfo.spellEffect != SPELL_EFFECT_MONSTER", apply_body)

        set_final_body = extract_function_body(card_hooks, "SetFinalStat__Replacement")
        self.assertIn("Duel_TryApplyDynamicStatMod(ptr)", set_final_body)
        self.assertIn("GetTypeGroup(ptr->card) == TYPE_GROUP_MONSTER", set_final_body)
        self.assertIn("gSetFinalStatZone->id == ptr->card", set_final_body)
        self.assertIn("ComputeFinalStage(gSetFinalStatZone)", set_final_body)
        self.assertNotIn("GetFinalStage(gSetFinalStatZone)", set_final_body)
        self.assertNotIn("gCardInfo.spellEffect == SPELL_EFFECT_MONSTER", set_final_body)

        self.assertNotIn("ShouldShowMiniCardCombatStats", mini_card_hooks)

    def test_overlay_archetype_helpers_avoid_get_type_group(self):
        """GetTypeGroup→SetCardInfo wipes stage ATK mid-ApplyFieldZoneStats (Hourglass)."""
        paths = [
            ROOT / "src_custom" / "spell_effects" / "ancient_gear_castle.c",
            ROOT / "src_custom" / "activated_effects" / "spined_gillman.c",
            ROOT / "src_custom" / "activated_effects" / "morphtronic_radion.c",
            ROOT / "src_custom" / "spell_effects" / "colosseum_cage_of_the_gladiator_beasts.c",
            ROOT / "src_custom" / "spell_effects" / "morphtronic_map.c",
            ROOT / "src_custom" / "spell_effects" / "necrovalley.c",
            ROOT / "src_custom" / "spell_effects" / "neo_space.c",
        ]
        for path in paths:
            source = path.read_text()
            with self.subTest(path=path.name):
                # Monster-gate helpers used from Apply* overlays must use Duel_CardIsMonster.
                self.assertNotRegex(
                    source,
                    r"GetTypeGroup\(cardId\)\s*!=\s*TYPE_GROUP_MONSTER",
                    msg=f"{path.name} still gates monsters via GetTypeGroup",
                )

        helpers = (ROOT / "src_custom" / "duel_helpers.c").read_text()
        has_monster_type = extract_function_body(helpers, "Duel_CardHasMonsterType")
        self.assertIn("gCardData_NEW[cardId].type", has_monster_type)
        self.assertNotIn("SetCardInfo(cardId)", has_monster_type)
        name_contains = extract_function_body(helpers, "Duel_CardNameContains")
        self.assertIn("savedAtk", name_contains)
        self.assertIn("gCardInfo.atk = savedAtk", name_contains)

    def test_hourglass_defers_gfx_until_after_effect_text(self):
        source = HOURGLASS_EFFECT.read_text()
        text_pos = source.index("Duel_ShowEffectTextTyped(HOURGLASS_OF_LIFE, 2);")

        self.assertIn("Duel_IncrementPermStageOnDuelistMonsters(ACTIVE_DUELIST)", source)
        self.assertIn("Duel_ChangeLp(ACTIVE_DUELIST, -1000, FALSE)", source)
        self.assertIn("Duel_IncrementPermStageOnDuelistMonsters(ACTIVE_DUELIST)", source[:text_pos])
        self.assertNotIn("Duel_RefreshMonsterStatOverlays();", source[:text_pos])
        self.assertNotIn("UpdateDuelGfxExceptField();", source[:text_pos])

    def test_refresh_field_monster_stat_overlays_updates_atk_and_def_tiles(self):
        source = MINI_CARD_HOOKS.read_text()
        body = extract_function_body(source, "RefreshFieldMonsterStatOverlays")

        self.assertIn("StampFieldCardAtkDefForZone(tilePtr, zone)", body)
        self.assertIn("StampFieldCardStage(tilePtr, ComputeFinalStage(zone))", body)

    def test_battle_action_stats_resync_from_field_zones(self):
        card_hooks = CARD_HOOKS.read_text()
        # Fairy Box's legacy hook is gone (S6b): the refresh runs in the attack pass-through (trap_effect_hooks.c).
        fairy_box = (ROOT / "src_custom" / "trap_effect_hooks.c").read_text()

        refresh_body = extract_function_body(card_hooks, "RefreshPendingBattleActionStatsFromZones")
        helper_body = extract_function_body(card_hooks, "RefreshActionCardStatsFromZone")
        self.assertIn("ApplyFieldZoneStatsToCardInfo(zone)", helper_body)
        self.assertIn("sActionData.playerCardAtkOrLifePointsMod", refresh_body)
        self.assertIn("sActionData.opponentCardAtkOrLifePointsMod", refresh_body)
        self.assertIn("RefreshPendingBattleActionStatsFromZones();", fairy_box)

    def test_custom_spell_and_trap_cards_are_not_monster_type(self):
        manifest = json.loads(MANIFEST.read_text())
        custom_start = next(
            index
            for index, item in enumerate(manifest["cards"])
            if item["card_const"] == "SORCERER_OF_DARK_MAGIC"
        )

        spell_trap_cards = [
            item
            for item in manifest["cards"][custom_start:]
            if item["type"] in NON_MONSTER_TYPES
        ]
        self.assertTrue(spell_trap_cards, "Expected custom spell/trap cards past card 800.")

        for item in spell_trap_cards:
            if item["card_const"] in NON_MONSTER_STAT_EXCEPTIONS:
                continue
            with self.subTest(card_const=item["card_const"]):
                self.assertIn(item["type"], NON_MONSTER_TYPES)
                self.assertEqual(
                    item["atk"],
                    65535,
                    "Non-monster cards should keep placeholder ATK so duel overlays stay hidden.",
                )
                self.assertEqual(
                    item["def"],
                    65535,
                    "Non-monster cards should keep placeholder DEF so duel overlays stay hidden.",
                )


if __name__ == "__main__":
    unittest.main()
