"""Batch B3b: seven cards converted to skeleton effect entries (designer-approved one-effect suggestions).

Burning Land (ON_STANDBY + ON_END_PHASE pair; the activation stays in C), Big Bang Shot (normal Spell, +1 perm stage
on a picked monster), Premature Burial (pay 800 LP, Special Summon the newest GY monster), Mask of the Accursed
(Nightmare Wheel shape: bind CANNOT_ATTACK, Standby 500), Royal Magical Library (Spell counters at activation, draw
with 3 counters), Skilled Dark Magician and Skilled White Magician (Spell counters, send self, summon from Deck).

This file checks the manifest entries, the registry rows, the removed legacy files and symbols, the GetSpellType and
on-resolve counter lists, the card text, the tally and the Royal Magical Library screenshot layout.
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
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
GATES_C = ROOT / "src_custom" / "generated" / "spell_activation_gates.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
CARD_HOOKS = ROOT / "src_custom" / "card_hooks.c"
COUNTER_ON_RESOLVE = ROOT / "src_custom" / "spell_counter_on_resolve.c"
TURN_HOOKS = ROOT / "src_custom" / "turn_effect_hooks.c"

NEW_TEXT = {
    "BURNING_LAND": "During each player's Standby Phase, that player takes 500 damage.",
    "BIG_BANG_SHOT": "Choose 1 face-up monster you control: it permanently gains 500 ATK and DEF.",
    "PREMATURE_BURIAL": "Pay 800 LP: Special Summon the most recent monster in your Graveyard in Attack Position.",
    "MASK_OF_THE_ACCURSED": "Equip to 1 monster your opponent controls: it cannot attack. During your Standby Phase, "
                            "inflict 500 damage to your opponent.",
    "ROYAL_MAGICAL_LIBRARY": "Each time a Spell Card is activated, place 1 Spell Counter on this card (max 3). "
                             "Remove 3 Spell Counters from this card: draw 1 card.",
    "SKILLED_DARK_MAGICIAN": "Each time a Spell Card is activated, place 1 Spell Counter on this card (max 3). "
                             "Send this card with 3 Spell Counters to the GY: Special Summon 1 Dark Magician from your Deck.",
    "SKILLED_WHITE_MAGICIAN": "Each time a Spell Card is activated, place 1 Spell Counter on this card (max 3). "
                              "Send this card with 3 Spell Counters to the GY: Special Summon 1 Buster Blader from your Deck.",
}

ENTRY_COUNT = {
    "BURNING_LAND": 2,
    "BIG_BANG_SHOT": 1,
    "PREMATURE_BURIAL": 1,
    "MASK_OF_THE_ACCURSED": 2,
    "ROYAL_MAGICAL_LIBRARY": 2,
    "SKILLED_DARK_MAGICIAN": 2,
    "SKILLED_WHITE_MAGICIAN": 2,
}

# Removed legacy files (repo-relative).
REMOVED_FILES = [
    "src_custom/spell_effects/big_bang_shot.c",
    "src_custom/battle_effects/big_bang_shot.c",
    "include/big_bang_shot.h",
    "src_custom/spell_effects/premature_burial.c",
    "include/premature_burial.h",
    "src_custom/spell_effects/mask_of_the_accursed.c",
    "src_custom/activated_effects/royal_magical_library.c",
    "src_custom/activated_effects/skilled_dark_magician.c",
    "src_custom/activated_effects/skilled_white_magician.c",
]

# Function, RAM and macro symbols that only the removed code (or its hook sites) used.
REMOVED_SYMBOLS = [
    "TryApplyBurningLandStandbyDamage", "IsBurningLandActiveOnField", "BURNING_LAND_STANDBY_DAMAGE",
    "TryApplyMaskOfTheAccursedStandbyDamage", "MaskOfTheAccursed_CanMonsterDeclareAttack",
    "EffectMASK_OF_THE_ACCURSED", "MASK_OF_THE_ACCURSED_STANDBY_DAMAGE",
    "EffectBigBangShot", "BigBangShot_ResetAllBoosts", "BigBangShot_OnTargetZoneLeaving",
    "BigBangShot_ClearEquipBonus", "BigBangShot_ClaimEquipSlot", "ApplyBigBangShotAtkBonusToCardInfo",
    "ApplyBigBangShotPiercingBattleEffect", "gBigBangShotTargetCol", "BIG_BANG_SHOT_ATK_BONUS",
    "EffectPrematureBurial", "CanActivatePrematureBurial", "PREMATURE_BURIAL_LP_COST",
    "ActivateROYAL_MAGICAL_LIBRARYEffect", "CanActivateROYAL_MAGICAL_LIBRARY",
    "ActivateSKILLED_DARK_MAGICIANEffect", "CanActivateSKILLED_DARK_MAGICIAN",
    "ActivateSKILLED_WHITE_MAGICIANEffect", "CanActivateSKILLED_WHITE_MAGICIAN",
    "SPELL_COUNTER_CAP_STANDARD",
]

# Card constants that must no longer be named by any hand-written C file (generated and debug files excluded).
REMOVED_CARD_IDS = [
    "BIG_BANG_SHOT", "PREMATURE_BURIAL", "MASK_OF_THE_ACCURSED", "ROYAL_MAGICAL_LIBRARY",
    "SKILLED_DARK_MAGICIAN", "SKILLED_WHITE_MAGICIAN",
]


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entries(card: str) -> list[dict]:
    scripts = json.loads(_read(MANIFEST))["scripts"]
    return [s for s in scripts if s.get("cardId") == card]


def _cards() -> dict:
    return {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"] if "card_const" in c}


def _c_files_outside_generated():
    for path in (ROOT / "src_custom").rglob("*.c"):
        rel = path.relative_to(ROOT).as_posix()
        if "/generated/" in rel or "/debug/" in rel:
            continue
        yield rel, _read(path)


class B3bManifestTests(unittest.TestCase):
    def test_entry_counts(self):
        for card, count in ENTRY_COUNT.items():
            self.assertEqual(len(_manifest_entries(card)), count, card)

    def test_triggers_and_kinds(self):
        want = {
            "BURNING_LAND": [("ON_STANDBY", "SPELL"), ("ON_END_PHASE", "SPELL")],
            "BIG_BANG_SHOT": [("ACTIVATE", "SPELL")],
            "PREMATURE_BURIAL": [("ACTIVATE", "SPELL")],
            "MASK_OF_THE_ACCURSED": [("ACTIVATE", "SPELL"), ("ON_STANDBY", "SPELL")],
            "ROYAL_MAGICAL_LIBRARY": [("ON_ANY_SPELL", None), ("IGNITION", None)],
            "SKILLED_DARK_MAGICIAN": [("ON_ANY_SPELL", None), ("IGNITION", None)],
            "SKILLED_WHITE_MAGICIAN": [("ON_ANY_SPELL", None), ("IGNITION", None)],
        }
        for card, pairs in want.items():
            entries = _manifest_entries(card)
            self.assertEqual([(e["trigger"], e.get("kind")) for e in entries], pairs, card)

    def test_burning_land_steps(self):
        standby, end_phase = _manifest_entries("BURNING_LAND")
        self.assertEqual(standby["steps"], [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": -500}])
        self.assertEqual(end_phase["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}])
        self.assertFalse(standby.get("stays_on_field", False))

    def test_big_bang_shot_is_a_normal_spell_stage(self):
        (entry,) = _manifest_entries("BIG_BANG_SHOT")
        self.assertEqual(entry["steps"], [{
            "op": "SK_STAGE", "who": "SELF", "mode": "PERM", "count": 1, "amount": 1, "pick": True,
        }])
        self.assertFalse(entry.get("stays_on_field", False))

    def test_premature_burial_steps(self):
        (entry,) = _manifest_entries("PREMATURE_BURIAL")
        self.assertEqual(entry["steps"], [
            {"op": "SK_REQUIRE", "lp_min": 800},
            {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -800},
            {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 1, "filter": {"card_kind": "MONSTER"}},
        ])

    def test_mask_is_a_nightmare_wheel_shaped_bind(self):
        bind, standby = _manifest_entries("MASK_OF_THE_ACCURSED")
        self.assertTrue(bind.get("stays_on_field"))
        self.assertEqual(bind["steps"], [{
            "op": "SK_BIND", "who": "OPP", "pick": True, "rules": ["CANNOT_ATTACK"],
            "destroy_self_when_target_leaves": True,
        }])
        self.assertEqual(standby["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}])

    def test_royal_magical_library_steps(self):
        on_spell, ignition = _manifest_entries("ROYAL_MAGICAL_LIBRARY")
        self.assertTrue(on_spell.get("show_text") is False)
        self.assertEqual(on_spell["steps"], [{"op": "SK_ADD_COUNTER", "count": 1, "max": 3}])
        self.assertIs(ignition.get("opt"), False)
        self.assertEqual(ignition["steps"], [
            {"op": "SK_REMOVE_COUNTER", "count": 3},
            {"op": "SK_DRAW", "who": "SELF", "count": 1},
        ])

    def test_skilled_monsters_steps(self):
        for card, target in (("SKILLED_DARK_MAGICIAN", "DARK_MAGICIAN"), ("SKILLED_WHITE_MAGICIAN", "BUSTER_BLADER")):
            on_spell, ignition = _manifest_entries(card)
            self.assertEqual(on_spell["steps"], [{"op": "SK_ADD_COUNTER", "count": 1, "max": 3}], card)
            self.assertEqual(ignition["steps"], [
                {"op": "SK_REMOVE_COUNTER", "count": 3},
                {"op": "SK_SEND_SELF_TO_GY"},
                {"op": "SK_SPECIAL_SUMMON", "from": "DECK", "count": 1,
                 "filter": {"card_kind": "MONSTER", "card_id": target}},
            ], card)


class B3bRegistryTests(unittest.TestCase):
    """Each card's registry row(s) (effect_registry.inc)."""

    def setUp(self):
        self.text = _read(REGISTRY_INC)

    def _fields(self, card: str) -> list[list[str]]:
        out = []
        for block in re.findall(rf"^  \{{\n    {card},\n(?:.*\n)*?  \}}, /\* row \d+ \*/\n", self.text, re.M):
            out.append([l.strip().rstrip(",") for l in block.splitlines()[2:-1]])
        return out

    def test_expected_rows(self):
        want = {
            "BURNING_LAND": [
                ["EFFECT_KIND_SPELL", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_TURN_STANDBY", "EFFECT_META_NONE",
                 "EFFECT_FLAG_PER_COPY", "EffectCond_SkelStandby"],
                ["EFFECT_KIND_SPELL", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_TURN_STANDBY", "EFFECT_META_NONE",
                 "EFFECT_FLAG_PER_COPY", "EffectCond_SkelEndPhase"],
            ],
            "BIG_BANG_SHOT": [
                ["EFFECT_KIND_SPELL", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EFFECT_META_NONE",
                 "EFFECT_FLAG_NONE", "EffectCond_SkeletonGate"],
            ],
            "PREMATURE_BURIAL": [
                ["EFFECT_KIND_SPELL", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EFFECT_META_NONE",
                 "EFFECT_FLAG_NONE", "EffectCond_SkeletonGate"],
            ],
            "MASK_OF_THE_ACCURSED": [
                ["EFFECT_KIND_SPELL", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EFFECT_META_NONE",
                 "EFFECT_FLAG_STAYS_ON_FIELD", "EffectCond_SkeletonGate"],
                ["EFFECT_KIND_SPELL", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_TURN_STANDBY", "EFFECT_META_NONE",
                 "EFFECT_FLAG_PER_COPY", "EffectCond_SkelStandby"],
            ],
            "ROYAL_MAGICAL_LIBRARY": [
                ["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_CARD_ACTIVATE", "EFFECT_META_NONE",
                 "EFFECT_FLAG_PER_COPY", "EffectCond_SkelAnySpell"],
                ["EFFECT_KIND_ACTIVATED", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EFFECT_META_NONE",
                 "EFFECT_FLAG_NONE", "EffectCond_SkeletonGate"],
            ],
        }
        for card in ("SKILLED_DARK_MAGICIAN", "SKILLED_WHITE_MAGICIAN"):
            want[card] = [
                ["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_CARD_ACTIVATE", "EFFECT_META_NONE",
                 "EFFECT_FLAG_PER_COPY", "EffectCond_SkelAnySpell"],
                ["EFFECT_KIND_ACTIVATED", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EFFECT_META_NONE",
                 "EFFECT_FLAG_OPT", "EffectCond_SkeletonGate"],
            ]
        for card, rows in want.items():
            got = self._fields(card)
            self.assertEqual(len(got), len(rows), card)
            for g, w in zip(got, rows):
                self.assertEqual(g[:len(w)], w, card)


class B3bRemovedWiringTests(unittest.TestCase):
    def test_removed_files_are_absent(self):
        for rel in REMOVED_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_burning_land_c_file_is_kept_for_activation(self):
        text = _read(ROOT / "src_custom" / "spell_effects" / "burning_land.c")
        self.assertIn("APPEND_TEXT void EffectBurningLand(void)", text)
        self.assertIn("Duel_ActivateContinuousZone(zone)", text)

    def test_no_c_file_outside_generated_and_debug_names_removed_symbols(self):
        hits = []
        for rel, text in _c_files_outside_generated():
            for sym in REMOVED_SYMBOLS:
                if re.search(rf"\b{sym}\b", text):
                    hits.append(f"{rel}: {sym}")
        self.assertEqual(hits, [])

    def test_removed_card_ids_not_named_by_hand_written_c(self):
        hits = []
        for rel, text in _c_files_outside_generated():
            for card in REMOVED_CARD_IDS:
                if re.search(rf"\b{card}\b", text):
                    hits.append(f"{rel}: {card}")
        self.assertEqual(hits, [])

    def test_removed_symbols_gone_from_headers_and_ram_map(self):
        hits = []
        for path in list((ROOT / "include").rglob("*.h")) + [RAM_MAP]:
            text = _read(path)
            for sym in REMOVED_SYMBOLS:
                if re.search(rf"\b{sym}\b", text):
                    hits.append(f"{path.relative_to(ROOT).as_posix()}: {sym}")
        self.assertEqual(hits, [])

    def test_turn_hook_has_no_burning_land_or_mask_standby(self):
        text = _read(TURN_HOOKS)
        self.assertNotIn("TryApplyBurningLandStandbyDamage", text)
        self.assertNotIn("TryApplyMaskOfTheAccursedStandbyDamage", text)
        self.assertIn("TryApplyMaskOfDispelStandbyDamage", text)

    def test_generated_dispatch_drops_removed_spell_cases(self):
        cases = _read(DISPATCH_CASES)
        decls = _read(DISPATCH_DECLS)
        gates = _read(GATES_C)
        for needle in ("EffectBigBangShot", "EffectPrematureBurial", "EffectMASK_OF_THE_ACCURSED",
                       "CanActivatePrematureBurial"):
            self.assertNotIn(needle, cases + decls + gates, needle)
        self.assertIn("EffectBurningLand", cases)
        self.assertIn("case BURNING_LAND:", cases)

    def test_get_spell_type_lists(self):
        text = _read(CARD_HOOKS)
        self.assertNotIn("BIG_BANG_SHOT", text)
        self.assertNotIn("PREMATURE_BURIAL", text)
        self.assertIn("|| cardId == BURNING_LAND || cardId == LEVEL_LIMIT_AREA_B", text)

    def test_on_resolve_counter_file_is_removed(self):
        # Magical Marionette's counter now runs from its ON_ANY_SPELL skeleton row.
        self.assertFalse(COUNTER_ON_RESOLVE.exists())

    def test_kept_references_are_still_there(self):
        # Other cards and the shared systems still read these.
        self.assertIn("IsActivatedBurningLandZone", _read(ROOT / "src_custom" / "duel_activated_backrow.c"))
        self.assertIn("gElementalHeroGaiaBoostAmount", _read(RAM_MAP))


class B3bCardTextTests(unittest.TestCase):
    def test_popup_is_new_text_and_second_popup_removed(self):
        cards = _cards()
        for card, text in NEW_TEXT.items():
            effect_texts = cards[card]["effect_texts"]
            self.assertEqual(effect_texts["popup_1"], text, card)
            self.assertNotIn("popup_2", effect_texts, card)

    def test_description_has_new_text(self):
        cards = _cards()
        for card, text in NEW_TEXT.items():
            self.assertIn(text, cards[card]["description"]["pages"], card)

    def test_burning_land_keeps_activation_sentence(self):
        pages = _cards()["BURNING_LAND"]["description"]["pages"]
        self.assertTrue(pages.startswith("When this card is activated: If there are any Field Spell Cards"))

    def test_monster_effect_is_zero_for_converted_monsters(self):
        cards = _cards()
        for card in ("ROYAL_MAGICAL_LIBRARY", "SKILLED_DARK_MAGICIAN", "SKILLED_WHITE_MAGICIAN"):
            self.assertEqual(cards[card]["monsterEffect"], 0, card)


class B3bTallyTests(unittest.TestCase):
    def test_no_rows_for_deleted_files(self):
        text = _read(TALLY_MD)
        for rel in REMOVED_FILES:
            if rel.endswith(".c"):
                self.assertNotIn(rel, text, rel)


class B3bLayoutTests(unittest.TestCase):
    def test_royal_magical_library_layout_is_the_twenty_first_entry(self):
        table = _read(MECH_TABLE)
        self.assertEqual(table.count("MECHANICS_TUTORIAL_ENTRY("), 70)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b appends Wild Nature's Release (--layout 33)  # S7a appends White-Horned Dragon (--layout 32). S6b appends Paladin (--layout 31). S4a appends two entries after it; S4b two more; B4 one more; S5a one more; S5b one more
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", table)
        self.assertEqual(names[20], "sScreenshotLayout_RoyalMagicalLibrary")
        self.assertIn("sShot_Title_RoyalMagicalLibrary, NULL, NULL, CARD_NONE)", table)
        self.assertIn("sShot_Title_RoyalMagicalLibrary", _read(MECH_SCRIPTS))
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_RoyalMagicalLibrary;", _read(LAYOUTS_H))
        layouts = _read(LAYOUTS_C)
        self.assertIn("const struct TimedDuelLayout sScreenshotLayout_RoyalMagicalLibrary APPEND_RODATA", layouts)
        block = layouts[layouts.index("sScreenshotLayout_RoyalMagicalLibrary APPEND_RODATA"):]
        block = block[:block.index("};")]
        self.assertIn("TD_ATK(ROYAL_MAGICAL_LIBRARY)", block)
        self.assertIn("TD_FACEUP(POT_OF_GREED)", block)
        self.assertIn("TD_FACEUP(MOOYAN_CURRY)", block)
        self.assertIn("TD_FACEUP(OOKAZI)", block)
        self.assertIn("  2,\n", block)  # turnNumber 2 so attacks are allowed


if __name__ == "__main__":
    unittest.main()
