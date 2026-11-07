"""Skeleton pilot cards: six legacy effects moved onto one manifest "trigger" entry each.

Blue-Eyes Alternative White Dragon, Doom Virus Dragon, Vision HERO Increase, Reptilianne Gardna,
Stardust Dragon and Gravekeeper's Chief each need only a script entry in
tools/effect_scripts_manifest.json. This file checks the manifest, the generated registry rows,
that the bespoke files and legacy wiring are gone, and the player spell-activation gate.
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
GATE_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
SRC_CUSTOM = ROOT / "src_custom"

# Trigger, skeleton step ops (in order), and the registry rows the generator must emit.
# Each row: (kind, type, code, condition).
PILOTS = {
    "BLUE_EYES_ALTERNATIVE_WHITE_DRAGON": {
        "trigger": "IGNITION",
        "ops": ["SK_DESTROY"],
        "rows": [("EFFECT_KIND_ACTIVATED", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE",
                  "EffectCond_SkeletonGate")],
        "popup_1": "Once per turn: You can destroy 1 face-up monster your opponent controls. This card cannot attack the turn you use this effect.",
    },
    "DOOM_VIRUS_DRAGON": {
        "trigger": "ON_SUMMON",
        "ops": ["SK_DESTROY"],
        "rows": [("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_SUMMON",
                  "EffectCond_SkelSelfSummoned")],
        "popup_1": "When this card is Summoned: Destroy all monsters your opponent controls with 1500 or more ATK.",
    },
    "VISION_HERO_INCREASE": {
        "trigger": "IGNITION",
        "ops": ["SK_SPECIAL_SUMMON"],
        "rows": [("EFFECT_KIND_ACTIVATED", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE",
                  "EffectCond_SkeletonGate")],
        "popup_1": "Once per turn: You can Special Summon 1 Level 4 or lower \"Vision HERO\" monster from your Deck.",
    },
    "REPTILIANNE_GARDNA": {
        "trigger": "ON_DESTROYED",
        "ops": ["SK_SEARCH"],
        "rows": [("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_DESTROY",
                  "EffectCond_SkelSelfEvent"),
                 ("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_BATTLE_DESTROY",
                  "EffectCond_SkelSelfEvent")],
        "popup_1": "When this card is destroyed: Add 1 \"Reptilianne\" monster from your Deck to your hand.",
    },
    "STARDUST_DRAGON": {
        "trigger": "ON_OPP_ACTIVATE",
        "ops": ["SK_NEGATE", "SK_DESTROY"],
        "rows": [("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_CARD_ACTIVATE",
                  "EffectCond_SkelOppActivate")],
        "popup_1": "Once per turn, when your opponent activates a Spell or Trap Card: Negate the activation and destroy it, then destroy this card.",
    },
    "GRAVEKEEPERS_CHIEF": {
        "trigger": "ON_SUMMON",
        "ops": ["SK_SPECIAL_SUMMON"],
        "rows": [("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_SUMMON",
                  "EffectCond_SkelSelfSummoned")],
        "popup_1": "When this card is Summoned: Special Summon 1 \"Gravekeeper's\" monster from your Graveyard.",
    },
}

# Bespoke files of the pilots that must be gone.
DELETED_FILES = [
    "src_custom/activated_effects/vision_hero_increase.c",
    "src_custom/activated_effects/stardust_dragon.c",
    "src_custom/activated_effects/gravekeepers_chief.c",
    "src_custom/permanent_effects/reptilianne_gardna.c",
]

# Legacy function names removed from src_custom (monster / permanent dispatch and the files above).
LEGACY_FUNCTIONS = [
    "CanActivateVISION_HERO_INCREASE",
    "ActivateVISION_HERO_INCREASEEffect",
    "CanActivateSTARDUST_DRAGON",
    "ActivateSTARDUST_DRAGONEffect",
    "CanActivateGRAVEKEEPERS_CHIEF",
    "ActivateGRAVEKEEPERS_CHIEFEffect",
    "ShouldActivateREPTILIANNE_GARDNA",
    "ActivateREPTILIANNE_GARDNA",
]

# Kept on purpose: summon procedure / other cards' references (see the brief).
KEPT_FILES = [
    "src_custom/permanent_effects/blue_eyes_alternative_white_dragon.c",
    "src_custom/spell_effects/the_fang_of_critias.c",
]

SPELL_GATE = """  /* Registry spells (skeleton ACTIVATE rows): refuse when the targeting steps have no target. The Spell's own zone is named
   * (gSpellEffectData is only set below), so the gate's source is this card. */
  if (Effect_HasCardKind(id, EFFECT_KIND_SPELL)
      && Effect_QueryShouldActivateAt(id, EFFECT_KIND_SPELL, zone) == EFFECT_SHOULD_NO) {
    PlayMusic(SFX_FORBIDDEN);
    gDuelCursor.state = 0;
    DisplayCardInfoBar();
    sub_8041E70(gDuelCursor.destY, gDuelCursor.currentY);
    return;
  }
"""

REGISTRY_ROW_RE = re.compile(
    r"  \{\n    (\w+),\n    (\w+),\n    (\w+),\n    (\w+),\n    \w+,\n    [^\n]+,\n    (\w+),\n"
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _registry_rows(text: str) -> dict[str, list[tuple]]:
    """card -> [(kind, type, code, condition), ...] parsed from the committed registry."""
    out: dict[str, list[tuple]] = {}
    for m in REGISTRY_ROW_RE.finditer(text):
        card, kind, type_, code, cond = m.groups()
        out.setdefault(card, []).append((kind, type_, code, cond))
    return out


class SkeletonPilotManifestTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))

    def test_each_pilot_has_exactly_one_trigger_entry(self):
        for card, spec in PILOTS.items():
            entries = [s for s in self.manifest["scripts"] if s.get("cardId") == card]
            self.assertEqual(len(entries), 1, msg=card)
            self.assertEqual(entries[0].get("trigger"), spec["trigger"], msg=card)
            self.assertNotIn("canActivate", entries[0], msg=card)

    def test_each_pilot_has_the_expected_skeleton_ops(self):
        for card, spec in PILOTS.items():
            entry = next(s for s in self.manifest["scripts"] if s.get("cardId") == card)
            ops = [step["op"] for step in entry["steps"]]
            self.assertEqual(ops, spec["ops"], msg=card)

    def test_pilot_filters_name_only_kept_cards(self):
        # Every name_contains filter must match at least one kept card (include/constants/card_ids.h).
        kept_consts = self._kept_card_consts()
        kept_names = self._kept_card_names()
        for entry in self.manifest["scripts"]:
            for step in entry.get("steps", []):
                name = step.get("filter", {}).get("name_contains")
                if name is None or entry["cardId"] not in PILOTS:
                    continue
                # A trimmed pilot (not in card_ids.h) has no in-game effect, so it needs no kept target.
                if entry["cardId"] not in kept_consts:
                    continue
                self.assertTrue(any(name in n for n in kept_names), msg=f"{entry['cardId']}: {name}")

    def _kept_card_consts(self) -> set[str]:
        card_ids = set()
        for line in (ROOT / "include" / "constants" / "card_ids.h").read_text(encoding="utf-8").splitlines():
            m = re.match(r"\s*#define\s+(\w+)\s+0x", line)
            if m:
                card_ids.add(m.group(1))
        return card_ids

    def _kept_card_names(self) -> list[str]:
        card_ids = self._kept_card_consts()
        data = json.loads(CARD_MANIFEST.read_text(encoding="utf-8"))["cards"]
        return [c["card_name"] for c in data if c["card_const"] in card_ids]


class SkeletonPilotRegistryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.registry = _registry_rows(REGISTRY_INC.read_text(encoding="utf-8"))

    def test_generated_registry_has_the_expected_rows(self):
        for card, spec in PILOTS.items():
            self.assertEqual(self.registry.get(card), spec["rows"], msg=card)

    def test_generator_output_is_current(self):
        self.assertEqual(GEN.render_registry(MANIFEST), REGISTRY_INC.read_text(encoding="utf-8"))

    def test_filter_name_strings_live_in_text_section(self):
        # ldscript.ld discards .rodata; a filter name placed there would break the link.
        text = TABLE_INC.read_text(encoding="utf-8")
        names = re.findall(r"^static const char sEffectFilterName\d+\[\].*$", text, re.M)
        self.assertGreater(len(names), 0)
        for line in names:
            self.assertIn('__attribute__((section(".text")))', line, msg=line)


class SkeletonPilotCardTextTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cards = {c["card_const"]: c for c in
                     json.loads(CARD_MANIFEST.read_text(encoding="utf-8"))["cards"]}

    def test_popup_1_is_the_new_effect_text(self):
        for card, spec in PILOTS.items():
            self.assertEqual(self.cards[card]["effect_texts"]["popup_1"], spec["popup_1"], msg=card)

    def test_old_effect_sentences_are_gone_from_descriptions(self):
        removed = [
            ("DOOM_VIRUS_DRAGON", "Look at your opponent's hand"),
            ("REPTILIANNE_GARDNA", "sent to the Graveyard, add 1"),
            ("GRAVEKEEPERS_CHIEF", "When this card is Tribute Summoned"),
            ("GRAVEKEEPERS_CHIEF", "You can only control 1 face-up"),
            ("GRAVEKEEPERS_CHIEF", "unaffected by Necrovalley"),
            ("STARDUST_DRAGON", "You can Tribute this card; negate"),
            ("STARDUST_DRAGON", "During the End Phase"),
            ("BLUE_EYES_ALTERNATIVE_WHITE_DRAGON", "You can target 1 monster your opponent controls"),
            ("VISION_HERO_INCREASE", "If this card is Special Summoned from the Spell & Trap Zone"),
            ("VISION_HERO_INCREASE", "Continuous Trap"),
            ("VISION_HERO_INCREASE", "Tribute 1 HERO monster"),
        ]
        for card, phrase in removed:
            self.assertNotIn(phrase, self.cards[card]["description"]["pages"], msg=f"{card}: {phrase}")

    def test_popups_are_numbered_from_one_without_gaps(self):
        for card in PILOTS:
            popups = self.cards[card]["effect_texts"]
            numbers = sorted(int(k.split("_")[-1]) for k in popups if k.startswith("popup_"))
            self.assertEqual(numbers, list(range(1, len(numbers) + 1)), msg=card)

    def test_vision_and_stardust_and_chief_drop_unimplemented_popups(self):
        self.assertEqual(list(self.cards["VISION_HERO_INCREASE"]["effect_texts"]), ["popup_1"])
        self.assertEqual(list(self.cards["STARDUST_DRAGON"]["effect_texts"]), ["popup_1"])
        self.assertEqual(list(self.cards["GRAVEKEEPERS_CHIEF"]["effect_texts"]), ["popup_1"])

    def test_bewd_summon_popup_uses_popup_2(self):
        text = (ROOT / "src_custom" / "permanent_effects" / "blue_eyes_alternative_white_dragon.c").read_text(encoding="utf-8")
        self.assertIn("gActivationDescription_BlueEyesAlternativeWhiteDragon_Popup2", text)
        self.assertNotIn("gActivationDescription_BlueEyesAlternativeWhiteDragon_Popup1", text)
        generated = (ROOT / "src_custom" / "generated" / "card_activation_text_generated.inc").read_text(encoding="utf-8")
        self.assertIn("gActivationDescription_BlueEyesAlternativeWhiteDragon_Popup2[]", generated)


class SkeletonPilotLegacyRemovalTests(unittest.TestCase):
    def test_bespoke_files_are_deleted(self):
        for rel in DELETED_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_kept_files_still_exist(self):
        for rel in KEPT_FILES:
            self.assertTrue((ROOT / rel).exists(), msg=rel)

    def test_no_src_custom_source_references_removed_functions(self):
        offenders = []
        for path in SRC_CUSTOM.rglob("*.c"):
            rel = path.relative_to(ROOT).as_posix()
            if "/generated/" in rel or "/debug/" in rel:
                continue
            text = path.read_text(encoding="utf-8", errors="replace")
            for name in LEGACY_FUNCTIONS:
                if re.search(r"\b" + re.escape(name) + r"\b", text):
                    offenders.append(f"{rel}: {name}")
        self.assertEqual(offenders, [])

    def test_tally_has_no_rows_for_deleted_files(self):
        tally = TALLY_MD.read_text(encoding="utf-8")
        for rel in DELETED_FILES:
            self.assertNotIn(rel, tally)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        self.assertIsNotNone(total)
        self.assertEqual(int(total.group(1)), len(rows))


class SpellActivationGateTests(unittest.TestCase):
    def test_gate_block_is_in_the_spell_handler(self):
        text = GATE_C.read_text(encoding="utf-8")
        self.assertIn(SPELL_GATE, text)

    def test_gate_runs_after_the_generated_reject_gate(self):
        text = GATE_C.read_text(encoding="utf-8")
        self.assertLess(text.index("if (TryRejectSpellActivationGate(id))"), text.index(SPELL_GATE))

    def test_gate_headers_are_included(self):
        text = GATE_C.read_text(encoding="utf-8")
        self.assertIn('#include "effect.h"', text)
        self.assertIn('#include "effect_system.h"', text)


if __name__ == "__main__":
    unittest.main()
