"""Batch B3a: eight cards converted to skeleton effect entries (designer-approved one-effect suggestions).

Guardian Treasure (ACTIVATE, discard 4 then draw 2), Reaper on the Nightmare (ON_BATTLE_DAMAGE, opponent discards 1),
Amazoness Tiger (PERMANENT, +500 per Amazoness), Dark Dust Spirit (ON_SUMMON, destroy the other face-up monsters),
Harpie Lady 1 (PERMANENT, WIND aura), Necrovalley (PERMANENT aura on the Gravekeepers; activation stays in C),
Horus the Black Flame Dragon LV8 (ON_OPP_ACTIVATE, negate) and Dark Magician of Chaos (ON_SUMMON, add a Spell from the GY).

This file checks the manifest entries, the registry rows, the removed legacy files and functions, the card text, the
tally and the Dark Dust Spirit screenshot layout.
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
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"

NEW_TEXT = {
    "GUARDIAN_TREASURE": "Discard 4 random cards from your hand, then draw 2 cards.",
    "REAPER_ON_THE_NIGHTMARE": "When this card inflicts battle damage to your opponent: they discard 1 random card.",
    "AMAZONESS_TIGER": "This card gains 500 ATK and DEF for each Amazoness monster you control.",
    "DARK_DUST_SPIRIT": "When this card is Summoned: destroy all other face-up monsters on the field.",
    "HARPIE_LADY_1": "(Always treated as Harpie Lady.) All face-up WIND monsters on the field gain 500 ATK and DEF.",
    "NECROVALLEY": "While this card is face-up, all face-up Gravekeeper monsters on the field gain 500 ATK and DEF.",
    "HORUS_THE_BLACK_FLAME_DRAGON_LV8": "Once per turn, when your opponent activates a Spell Card: negate the activation and destroy it.",
    "DARK_MAGICIAN_OF_CHAOS": "Once per turn, when this card is Summoned: add the most recent Spell in your Graveyard to your hand.",
}

# Removed legacy files (repo-relative).
REMOVED_FILES = [
    "src_custom/spell_effects/guardian_treasure.c",
    "include/guardian_treasure.h",
    "src_custom/battle_effects/reaper_on_the_nightmare.c",
    "include/reaper_on_the_nightmare.h",
    "src_custom/card_passives/reaper_on_the_nightmare.c",
    "src_custom/permanent_effects/amazoness_tiger.c",
    "include/amazoness_tiger.h",
    "src_custom/activated_effects/dark_dust_spirit.c",
    "include/dark_dust_spirit.h",
    "src_custom/permanent_effects/harpie_lady_1.c",
    "include/harpie_lady_1.h",
    "src_custom/activated_effects/horus_the_black_flame_dragon_lv8.c",
    "src_custom/permanent_effects/dark_magician_of_chaos.c",
    "src_custom/battle_effects/dark_magician_of_chaos.c",
    "include/dark_magician_of_chaos.h",
]

# Function and RAM symbols that only the removed files (or their hook sites) used.
REMOVED_SYMBOLS = [
    "EffectGuardianTreasure", "CanActivateGuardianTreasure", "IsGuardianTreasureActiveOnField",
    "PerformGuardianTreasureDrawPhaseDraws",
    "ApplyReaperOnTheNightmareDirectDamageEffect", "ResolveReaperOnTheNightmareDirectDamageEffect",
    "CanReaperOnTheNightmareAttackDirectly", "ClearReaperDiscardPending", "gPendingReaperDiscardDuelist",
    "AmazonessTiger_ApplyDynamicZoneStats", "AmazonessTiger_CanAttackMonsterZone",
    "AmazonessTiger_EnforceUniquenessOnField", "TryAmazonessTigerOnMonsterPlacement",
    "Duel_CheckAmazonessTigerAfterFieldChange",
    "TryActivateDarkDustSpiritOnMonsterPlacement", "CanActivateDarkDustSpirit", "ActivateDarkDustSpiritEffect",
    "ShouldActivateDarkDustSpiritSummon", "ActivateDarkDustSpiritSummon", "ShouldActivateDarkDustSpiritTurnEffect",
    "ActivateDarkDustSpiritTurnEffect",
    "ApplyHarpieLady1WindAtkBoost", "HarpieLady1_SelfCheck",
    "Necrovalley_ApplyGravekeeperStatBonusToCardInfo",
    "CanActivateHORUS_THE_BLACK_FLAME_DRAGON_LV8", "ActivateHORUS_THE_BLACK_FLAME_DRAGON_LV8Effect",
    "ShouldActivateDARK_MAGICIAN_OF_CHAOS", "ActivateDARK_MAGICIAN_OF_CHAOS",
    "ApplyDarkMagicianOfChaosBattleEffect", "ResolveDarkMagicianOfChaosBattleEffect",
    "ClearDarkMagicianOfChaosPending", "DarkMagicianOfChaosBattleZoneIsPendingBanish",
    "gPendingDarkMagicianOfChaosBanishRow", "gPendingDarkMagicianOfChaosBanishCol",
]

# Hook sites that must no longer name the removed cards' hooks (file -> constants and symbols that must be gone).
HOOK_FILES_CLEAN = {
    "src_custom/card_hooks.c": ["GUARDIAN_TREASURE", "harpie_lady_1.h", "ApplyHarpieLady1WindAtkBoost",
                                "Necrovalley_ApplyGravekeeperStatBonusToCardInfo"],
    "src_custom/duel_helpers.c": ["REAPER_ON_THE_NIGHTMARE", "AmazonessTiger_", "dark_dust_spirit.h",
                                  "TryActivateDarkDustSpiritOnMonsterPlacement"],
    "src_custom/monster_effect_hooks.c": ["MONSTER_EFFECT_DARK_DUST_SPIRIT", "CanActivateDarkDustSpirit",
                                          "ActivateDarkDustSpiritEffect"],
    "src_custom/permanent_effect_hooks.c": ["DARK_DUST_SPIRIT", "DARK_MAGICIAN_OF_CHAOS"],
    "src_custom/turn_effect_hooks.c": ["DARK_DUST_SPIRIT"],
    "src_custom/battle_damage_hooks.c": ["DarkMagicianOfChaos", "ReaperOnTheNightmare"],
    "src_custom/duel_main_hooks.c": ["PerformGuardianTreasure", "guardian_treasure.h"],
    "src_custom/code_8043EF4_hooks.c": ["CanReaperOnTheNightmareAttackDirectly", "DarkMagicianOfChaos",
                                        "ReaperOnTheNightmare", "AmazonessTiger", "DarkDustSpirit"],
    "src_custom/card_passives/torpedo_fish.c": ["HORUS_THE_BLACK_FLAME_DRAGON_LV8"],
    "src_custom/permanent_effects/harpies_pet_baby_dragon_stat.c": ["ApplyHarpieLady1WindAtkBoost", "harpie_lady_1.h"],
    "src_custom/spell_effects/necrovalley.c": ["NECROVALLEY_GRAVEKEEPER_STAT_BONUS"],
    "src_custom/effect_system/effect_events.c": ["Duel_CheckAmazonessTigerAfterFieldChange"],
}


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entries(card: str) -> list[dict]:
    scripts = json.loads(_read(MANIFEST))["scripts"]
    return [s for s in scripts if s.get("cardId") == card]


def _card_block(text: str, card: str) -> str:
    """The registry block of one card: from its '    CARD,' line to the closing '  },'."""
    m = re.search(rf"^  \{{\n    {card},\n(.*?)^  \}},\n", text, re.M | re.S)
    return m.group(0) if m else ""


class B3aManifestTests(unittest.TestCase):
    def test_one_entry_per_card(self):
        for card in NEW_TEXT:
            self.assertEqual(len(_manifest_entries(card)), 1, card)

    def test_triggers_and_kinds(self):
        want = {
            "GUARDIAN_TREASURE": ("ACTIVATE", "SPELL"),
            "REAPER_ON_THE_NIGHTMARE": ("ON_BATTLE_DAMAGE", None),
            "AMAZONESS_TIGER": ("PERMANENT", None),
            "DARK_DUST_SPIRIT": ("ON_SUMMON", None),
            "HARPIE_LADY_1": ("PERMANENT", None),
            "NECROVALLEY": ("PERMANENT", None),
            "HORUS_THE_BLACK_FLAME_DRAGON_LV8": ("ON_OPP_ACTIVATE", None),
            "DARK_MAGICIAN_OF_CHAOS": ("ON_SUMMON", None),
        }
        for card, (trigger, kind) in want.items():
            (entry,) = _manifest_entries(card)
            self.assertEqual(entry["trigger"], trigger, card)
            self.assertEqual(entry.get("kind"), kind, card)

    def test_guardian_treasure_steps(self):
        (entry,) = _manifest_entries("GUARDIAN_TREASURE")
        self.assertEqual(entry["steps"], [
            {"op": "SK_REQUIRE", "who": "SELF", "hand_min": 4},
            {"op": "SK_DISCARD", "who": "SELF", "count": 4},
            {"op": "SK_DRAW", "who": "SELF", "count": 2},
        ])
        self.assertFalse(entry.get("stays_on_field", False))

    def test_reaper_steps(self):
        (entry,) = _manifest_entries("REAPER_ON_THE_NIGHTMARE")
        self.assertEqual(entry["steps"], [{"op": "SK_DISCARD", "who": "OPP", "count": 1}])

    def test_amazoness_tiger_steps(self):
        (entry,) = _manifest_entries("AMAZONESS_TIGER")
        self.assertEqual(entry["steps"], [{
            "op": "SK_STAGE_PER_COUNT", "who": "SELF", "zone": "MONSTERS", "amount": 1,
            "filter": {"card_kind": "MONSTER", "name_contains": "Amazoness"},
        }])

    def test_dark_dust_spirit_steps(self):
        (entry,) = _manifest_entries("DARK_DUST_SPIRIT")
        self.assertEqual(entry["steps"], [{
            "op": "SK_DESTROY", "who": "BOTH", "zone": "MONSTERS", "count": "ALL",
            "filter": {"card_kind": "MONSTER", "face_up_only": True, "exclude_self": True},
        }])

    def test_harpie_lady_1_and_necrovalley_are_temp_auras(self):
        (hl1,) = _manifest_entries("HARPIE_LADY_1")
        self.assertEqual(hl1["steps"], [{
            "op": "SK_STAGE", "who": "BOTH", "mode": "TEMP", "count": "ALL", "amount": 1,
            "filter": {"card_kind": "MONSTER", "attribute": "WIND"},
        }])
        (nv,) = _manifest_entries("NECROVALLEY")
        self.assertEqual(nv["steps"], [{
            "op": "SK_STAGE", "who": "BOTH", "mode": "TEMP", "count": "ALL", "amount": 1,
            "filter": {"card_kind": "MONSTER", "name_contains": "Gravekeeper"},
        }])

    def test_horus_and_dark_magician_steps(self):
        (horus,) = _manifest_entries("HORUS_THE_BLACK_FLAME_DRAGON_LV8")
        self.assertEqual(horus["steps"], [{"op": "SK_NEGATE"}])
        (dmoc,) = _manifest_entries("DARK_MAGICIAN_OF_CHAOS")
        self.assertTrue(dmoc.get("opt"))
        self.assertEqual(dmoc["steps"], [{"op": "SK_ADD_FROM_GY", "count": 1, "filter": {"card_kind": "SPELL"}}])


class B3aRegistryTests(unittest.TestCase):
    """Each card's registry row(s): kind, type, event, flags and condition (effect_registry.inc)."""

    def setUp(self):
        self.text = _read(REGISTRY_INC)

    def _rows(self, card: str) -> list[str]:
        return re.findall(rf"^  \{{\n    {card},\n(?:.*\n)*?  \}}, /\* row \d+ \*/\n", self.text, re.M)

    def _fields(self, card: str) -> list[list[str]]:
        out = []
        for block in self._rows(card):
            lines = [l.strip().rstrip(",") for l in block.splitlines()[2:-1]]
            out.append(lines)
        return out

    def test_expected_rows(self):
        want = {
            "GUARDIAN_TREASURE": [["EFFECT_KIND_SPELL", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE",
                                   "EFFECT_META_NONE", "EFFECT_FLAG_NONE", "EffectCond_SkeletonGate"]],
            "REAPER_ON_THE_NIGHTMARE": [["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER",
                                         "EFFECT_EVENT_ON_BATTLE_DAMAGE", "EFFECT_META_NONE",
                                         "EFFECT_FLAG_FIRES_WITHOUT_TARGET",
                                         "EffectCond_SkelBattleDamage"]],
            "AMAZONESS_TIGER": [["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE",
                                 "EFFECT_META_NONE", "EFFECT_FLAG_NONE", "EffectCond_SkelPermanent"]],
            "DARK_DUST_SPIRIT": [["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_SUMMON",
                                  "EFFECT_META_NONE", "EFFECT_FLAG_FIRES_WITHOUT_TARGET",
                                  "EffectCond_SkelSelfSummoned"]],
            "HARPIE_LADY_1": [["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE",
                               "EFFECT_META_NONE", "EFFECT_FLAG_NONE", "EffectCond_SkelPermanent"]],
            "NECROVALLEY": [["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE",
                             "EFFECT_META_NONE", "EFFECT_FLAG_NONE", "EffectCond_SkelPermanent"]],
            "HORUS_THE_BLACK_FLAME_DRAGON_LV8": [["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER",
                                                  "EFFECT_EVENT_ON_CARD_ACTIVATE", "EFFECT_META_NONE",
                                                  "EFFECT_FLAG_OPT", "EffectCond_SkelOppActivate"]],
            "DARK_MAGICIAN_OF_CHAOS": [["EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_SUMMON",
                                        "EFFECT_META_NONE", "EFFECT_FLAG_OPT | EFFECT_FLAG_FIRES_WITHOUT_TARGET",
                                        "EffectCond_SkelSelfSummoned"]],
        }
        for card, rows in want.items():
            got = self._fields(card)
            self.assertEqual(len(got), len(rows), card)
            for g, w in zip(got, rows):
                self.assertEqual(g[:len(w)], w, card)

    def test_necrovalley_has_only_the_aura_row(self):
        # Necrovalley's activation is still C (spell dispatch), so its only skeleton row is the PERMANENT aura.
        self.assertEqual(len(self._rows("NECROVALLEY")), 1)


class B3aRemovedWiringTests(unittest.TestCase):
    def test_removed_files_are_absent(self):
        for rel in REMOVED_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_no_c_file_outside_generated_and_debug_names_removed_symbols(self):
        hits = []
        for path in (ROOT / "src_custom").rglob("*.c"):
            rel = path.relative_to(ROOT).as_posix()
            if "/generated/" in rel or "/debug/" in rel:
                continue
            text = _read(path)
            for sym in REMOVED_SYMBOLS:
                if re.search(rf"\b{sym}\b", text):
                    hits.append(f"{rel}: {sym}")
        self.assertEqual(hits, [])

    def test_removed_symbols_gone_from_headers_and_ram_map(self):
        hits = []
        for path in list((ROOT / "include").rglob("*.h")) + [RAM_MAP]:
            text = _read(path)
            for sym in REMOVED_SYMBOLS:
                if re.search(rf"\b{sym}\b", text):
                    hits.append(f"{path.relative_to(ROOT).as_posix()}: {sym}")
        self.assertEqual(hits, [])

    def test_hook_sites_no_longer_name_removed_wiring(self):
        for rel, needles in HOOK_FILES_CLEAN.items():
            text = _read(ROOT / rel)
            for needle in needles:
                self.assertNotIn(needle, text, f"{rel} still names {needle}")

    def test_kept_references_are_still_there(self):
        # Other cards read these ids; they must stay.
        self.assertIn("HARPIE_LADY_1", _read(ROOT / "src_custom" / "spell_effects" / "harpies_hunting_ground.c"))
        self.assertIn("AMAZONESS_TIGER", _read(ROOT / "src_custom" / "activated_effects" / "amazoness_baby_tiger.c"))
        self.assertIn("DARK_MAGICIAN_OF_CHAOS", _read(ROOT / "src_custom" / "spell_effects" /
                                                      "dedication_through_light_and_darkness.c"))
        # B4 removed the Horus LV6 route (LV6 to LV8 at the End Phase); the LV4 route stays in the same file.
        self.assertIn("HORUS_THE_BLACK_FLAME_DRAGON_LV4", _read(ROOT / "src_custom" / "permanent_effects" /
                                                               "horus_end_phase.c"))
        self.assertIn("gDrawPhaseNormalDrawActive", _read(RAM_MAP))
        self.assertIn("Necrovalley_IsActive", _read(ROOT / "src_custom" / "spell_effects" / "necrovalley.c"))

    def test_dark_dust_spirit_cannot_be_special_summoned_kept(self):
        self.assertIn("DARK_DUST_SPIRIT", _read(ROOT / "src_custom" / "duel_helpers.c"))


class B3aCardTextTests(unittest.TestCase):
    def test_popup_is_new_text(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"] if "card_const" in c}
        for card, text in NEW_TEXT.items():
            self.assertEqual(cards[card]["effect_texts"]["popup_1"], text, card)

    def test_description_has_new_text(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"] if "card_const" in c}
        for card, text in NEW_TEXT.items():
            self.assertIn(text, cards[card]["description"]["pages"], card)

    def test_dark_dust_spirit_monster_effect_is_zero(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"] if "card_const" in c}
        self.assertEqual(cards["DARK_DUST_SPIRIT"]["monsterEffect"], 0)


class B3aTallyTests(unittest.TestCase):
    def test_no_rows_for_deleted_files_and_total_matches(self):
        text = _read(TALLY_MD)
        for rel in REMOVED_FILES:
            if rel.endswith(".c"):
                self.assertNotIn(rel, text, rel)
        total = re.search(r"^- `(\d+)` effects", text, re.M)
        self.assertIsNotNone(total)
        self.assertEqual(int(total.group(1)), len(re.findall(r"^\| `", text, re.M)))


class B3aLayoutTests(unittest.TestCase):
    def test_dark_dust_spirit_layout_is_the_twentieth_entry(self):
        table = _read(MECH_TABLE)
        self.assertEqual(table.count("MECHANICS_TUTORIAL_ENTRY("), 69)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b appends Wild Nature's Release (--layout 33)  # S7a appends White-Horned Dragon (--layout 32). S6b appends Paladin (--layout 31). S5b appends Limiter Removal. S5a appends Ring of Destruction. B3b appends Royal Magical Library; S4a appends two more; S4b two more; B4 Horus LV6
        self.assertIn("MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_DarkDustSpirit", table)
        self.assertIn("sShot_Title_DarkDustSpirit", _read(MECH_SCRIPTS))
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_DarkDustSpirit;", _read(LAYOUTS_H))
        self.assertIn("const struct TimedDuelLayout sScreenshotLayout_DarkDustSpirit APPEND_RODATA", _read(LAYOUTS_C))


if __name__ == "__main__":
    unittest.main()
