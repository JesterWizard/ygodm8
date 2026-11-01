"""Skeleton round 2: six kept custom cards moved onto one manifest "trigger" entry each.

Yellow Gadget has no effect today. Gravekeeper's Guard, Gravekeeper's Spy, Gravekeeper's Cannonholder,
The Creator and The Creator Incarnate each had a bespoke activated file that the player's Effect menu
could never reach (no registry row). Each now needs only a script entry in
tools/effect_scripts_manifest.json. This file checks the manifest, the generated registry rows, the
card text, that the bespoke files and legacy wiring are gone, and the filter matches.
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
KEEP_LIST = ROOT / "tools" / "custom_card_keep_list.json"
CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MONSTER_HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
SRC_CUSTOM = ROOT / "src_custom"

# Trigger, skeleton step ops (in order), and the registry rows the generator must emit.
# Each row: (kind, type, code, condition).
ACTIVATE_ROW = ("EFFECT_KIND_ACTIVATED", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE",
                "EffectCond_SkeletonGate")
SUMMON_ROW = ("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_SUMMON",
              "EffectCond_SkelSelfSummoned")

ROUND2 = {
    "YELLOW_GADGET": {
        "trigger": "ON_SUMMON",
        "ops": ["SK_SEARCH"],
        "rows": [SUMMON_ROW],
        "popup_1": "When this card is Summoned: Add 1 \"Green Gadget\" from your Deck to your hand.",
    },
    "GRAVEKEEPERS_GUARD": {
        "trigger": "IGNITION",
        "ops": ["SK_RETURN_TO_HAND"],
        "rows": [ACTIVATE_ROW],
        "popup_1": "Once per turn: You can return 1 monster your opponent controls to the hand.",
    },
    "GRAVEKEEPERS_SPY": {
        "trigger": "IGNITION",
        "ops": ["SK_SPECIAL_SUMMON"],
        "rows": [ACTIVATE_ROW],
        "popup_1": "Once per turn: You can Special Summon 1 \"Gravekeeper's\" monster with 1500 or less ATK from your Deck.",
    },
    "GRAVEKEEPERS_CANNONHOLDER": {
        "trigger": "IGNITION",
        "ops": ["SK_DESTROY", "SK_CHANGE_LP"],
        "rows": [ACTIVATE_ROW],
        "popup_1": "You can Tribute 1 other Gravekeeper's monster you control; inflict 700 damage to your opponent.",
    },
    "THE_CREATOR": {
        "trigger": "IGNITION",
        "ops": ["SK_DISCARD", "SK_SPECIAL_SUMMON"],
        "rows": [ACTIVATE_ROW],
        "popup_1": "Once per turn: You can discard 1 random card, then Special Summon 1 monster from your Graveyard.",
    },
    "THE_CREATOR_INCARNATE": {
        "trigger": "IGNITION",
        "ops": ["SK_DESTROY", "SK_SPECIAL_SUMMON"],
        "rows": [ACTIVATE_ROW],
        "popup_1": "Tribute this card: Special Summon 1 The Creator from your hand.",
    },
}

# Bespoke files of the round-2 cards that must be gone.
DELETED_FILES = [
    "src_custom/activated_effects/gravekeepers_guard.c",
    "src_custom/activated_effects/gravekeepers_spy.c",
    "src_custom/activated_effects/gravekeepers_cannonholder.c",
    "src_custom/activated_effects/the_creator.c",
    "src_custom/activated_effects/the_creator_incarnate.c",
]

# Legacy function names removed from src_custom (the five files above and their dispatch).
LEGACY_FUNCTIONS = [
    "CanActivateGRAVEKEEPERS_GUARD",
    "ActivateGRAVEKEEPERS_GUARDEffect",
    "CanActivateGRAVEKEEPERS_SPY",
    "ActivateGRAVEKEEPERS_SPYEffect",
    "CanActivateGRAVEKEEPERS_CANNONHOLDER",
    "ActivateGRAVEKEEPERS_CANNONHOLDEREffect",
    "CanActivateTHE_CREATOR",
    "ActivateTHE_CREATOREffect",
    "CanActivateTHE_CREATOR_INCARNATE",
    "ActivateTHE_CREATOR_INCARNATEEffect",
]

# Dispatch branches in monster_effect_hooks.c that must be gone.
REMOVED_BRANCH_IDS = [
    "GRAVEKEEPERS_GUARD",
    "GRAVEKEEPERS_SPY",
    "GRAVEKEEPERS_CANNONHOLDER",
    "THE_CREATOR",
    "THE_CREATOR_INCARNATE",
]

# Other cards read these IDs (Gravekeeper name checks in the Necrovalley / Stele family). Kept on purpose.
KEPT_REFERENCES = {
    "src_custom/spell_effects/gravekeepers_stele.c": "GRAVEKEEPERS_SPY",
    "src_custom/spell_effects/hidden_temples_of_necrovalley.c": "GRAVEKEEPERS_SPY",
}

# Old printed sentences that must be gone from the card descriptions.
OLD_DESCRIPTION_PHRASES = [
    ("GRAVEKEEPERS_GUARD", "FLIP:"),
    ("GRAVEKEEPERS_SPY", "FLIP:"),
    ("GRAVEKEEPERS_CANNONHOLDER", "You can Tribute 1 Gravekeeper's monster"),
    ("THE_CREATOR", "target 1 monster in your Graveyard"),
    ("THE_CREATOR", "send 1 card from your hand"),
    ("THE_CREATOR_INCARNATE", "You can Tribute this card"),
    ("YELLOW_GADGET", "Normal or Special Summoned"),
]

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


def _card_ids() -> set[str]:
    ids = set()
    for line in CARD_IDS_H.read_text(encoding="utf-8").splitlines():
        m = re.match(r"\s*#define\s+(\w+)\s+0x", line)
        if m:
            ids.add(m.group(1))
    return ids


class Round2ManifestTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))

    def test_each_round2_card_has_exactly_one_trigger_entry(self):
        for card, spec in ROUND2.items():
            entries = [s for s in self.manifest["scripts"] if s.get("cardId") == card]
            self.assertEqual(len(entries), 1, msg=card)
            self.assertEqual(entries[0].get("trigger"), spec["trigger"], msg=card)
            self.assertNotIn("canActivate", entries[0], msg=card)
            self.assertNotIn("afterSteps", entries[0], msg=card)

    def test_each_round2_card_has_the_expected_skeleton_ops_in_order(self):
        for card, spec in ROUND2.items():
            entry = next(s for s in self.manifest["scripts"] if s.get("cardId") == card)
            ops = [step["op"] for step in entry["steps"]]
            self.assertEqual(ops, spec["ops"], msg=card)

    def test_yellow_gadget_searches_green_gadget_monsters(self):
        entry = self._entry("YELLOW_GADGET")
        self.assertEqual(entry["steps"][0]["count"], 1)
        self.assertEqual(entry["steps"][0]["filter"], {"card_kind": "MONSTER", "card_id": "GREEN_GADGET"})

    def test_guard_returns_one_opponent_monster_by_pick(self):
        step = self._entry("GRAVEKEEPERS_GUARD")["steps"][0]
        self.assertEqual((step["who"], step["count"], step["pick"]), ("OPP", 1, True))

    def test_spy_summons_a_gravekeeper_with_1500_or_less_atk_from_deck(self):
        step = self._entry("GRAVEKEEPERS_SPY")["steps"][0]
        self.assertEqual(step["from"], "DECK")
        self.assertEqual(step["count"], 1)
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "name_contains": "Gravekeeper",
                                          "atk_max": 1500})

    def test_cannonholder_destroys_another_gravekeeper_then_deals_700(self):
        steps = self._entry("GRAVEKEEPERS_CANNONHOLDER")["steps"]
        self.assertEqual(steps[0]["who"], "SELF")
        self.assertEqual(steps[0]["zone"], "MONSTERS")
        self.assertEqual(steps[0]["count"], 1)
        self.assertTrue(steps[0]["pick"])
        self.assertEqual(steps[0]["filter"], {"card_kind": "MONSTER", "name_contains": "Gravekeeper",
                                              "exclude_self": True})
        self.assertEqual(steps[1], {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -700})

    def test_the_creator_discards_then_summons_from_graveyard(self):
        steps = self._entry("THE_CREATOR")["steps"]
        self.assertEqual(steps[0], {"op": "SK_DISCARD", "who": "SELF", "count": 1})
        self.assertEqual(steps[1]["from"], "GRAVEYARD")
        self.assertEqual(steps[1]["count"], 1)
        self.assertEqual(steps[1]["filter"], {"card_kind": "MONSTER"})

    def test_the_creator_incarnate_destroys_itself_then_summons_the_creator_from_hand(self):
        steps = self._entry("THE_CREATOR_INCARNATE")["steps"]
        self.assertEqual(steps[0]["zone"], "MONSTERS")
        self.assertEqual(steps[0]["filter"], {"card_id": "THE_CREATOR_INCARNATE", "face_up_only": True})
        self.assertEqual(steps[1]["from"], "HAND")
        self.assertEqual(steps[1]["count"], 1)
        self.assertEqual(steps[1]["filter"], {"card_kind": "MONSTER", "card_id": "THE_CREATOR"})

    def test_name_filters_match_kept_cards(self):
        # Every name_contains filter in a round-2 entry must match at least one kept card name.
        card_ids = _card_ids()
        data = json.loads(CARD_MANIFEST.read_text(encoding="utf-8"))["cards"]
        kept_names = [c["card_name"] for c in data if c["card_const"] in card_ids]
        for card in ROUND2:
            for step in self._entry(card)["steps"]:
                name = step.get("filter", {}).get("name_contains")
                if name is None:
                    continue
                self.assertTrue(any(name in n for n in kept_names), msg=f"{card}: {name}")

    def test_card_id_filters_name_kept_cards(self):
        card_ids = _card_ids()
        keep = set(json.loads(KEEP_LIST.read_text(encoding="utf-8"))["keep_consts"])
        for card in ROUND2:
            for step in self._entry(card)["steps"]:
                cid = step.get("filter", {}).get("card_id")
                if cid is None:
                    continue
                self.assertIn(cid, card_ids, msg=f"{card}: {cid}")
                self.assertIn(cid, keep, msg=f"{card}: {cid} not in the keep list")

    def _entry(self, card: str) -> dict:
        return next(s for s in self.manifest["scripts"] if s.get("cardId") == card)


class Round2RegistryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.registry = _registry_rows(REGISTRY_INC.read_text(encoding="utf-8"))

    def test_generated_registry_has_the_expected_rows(self):
        for card, spec in ROUND2.items():
            self.assertEqual(self.registry.get(card), spec["rows"], msg=card)

    def test_generator_output_is_current(self):
        self.assertEqual(GEN.render_registry(MANIFEST), REGISTRY_INC.read_text(encoding="utf-8"))

    def test_generated_script_table_has_one_entry_per_round2_card(self):
        text = TABLE_INC.read_text(encoding="utf-8")
        for card in ROUND2:
            self.assertIn(f"s{card}Steps[]", text, msg=card)


class Round2CardTextTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cards = {c["card_const"]: c for c in
                     json.loads(CARD_MANIFEST.read_text(encoding="utf-8"))["cards"]}

    def test_popup_1_is_the_new_effect_text(self):
        for card, spec in ROUND2.items():
            self.assertEqual(self.cards[card]["effect_texts"]["popup_1"], spec["popup_1"], msg=card)

    def test_description_pages_carry_the_new_effect_text(self):
        for card, spec in ROUND2.items():
            self.assertIn(spec["popup_1"], self.cards[card]["description"]["pages"], msg=card)

    def test_old_effect_sentences_are_gone_from_descriptions(self):
        for card, phrase in OLD_DESCRIPTION_PHRASES:
            self.assertNotIn(phrase, self.cards[card]["description"]["pages"], msg=f"{card}: {phrase}")

    def test_the_creator_keeps_its_restriction_sentence(self):
        # Not the effect sentence: "Cannot be Special Summoned from the Graveyard." is kept as printed.
        self.assertTrue(self.cards["THE_CREATOR"]["description"]["pages"].startswith(
            "Cannot be Special Summoned from the Graveyard. "))

    def test_popups_are_numbered_from_one_without_gaps(self):
        for card in ROUND2:
            popups = self.cards[card]["effect_texts"]
            numbers = sorted(int(k.split("_")[-1]) for k in popups if k.startswith("popup_"))
            self.assertEqual(numbers, list(range(1, len(numbers) + 1)), msg=card)


class Round2LegacyRemovalTests(unittest.TestCase):
    def test_bespoke_files_are_deleted(self):
        for rel in DELETED_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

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

    def test_monster_hooks_have_no_branch_for_removed_ids(self):
        text = MONSTER_HOOKS.read_text(encoding="utf-8")
        for card in REMOVED_BRANCH_IDS:
            self.assertNotIn(f"gMonEffect.id == {card})", text, msg=card)
            self.assertNotIn(f"gMonEffect.id != {card})", text, msg=card)

    def test_kept_references_still_exist(self):
        for rel, ident in KEPT_REFERENCES.items():
            text = (ROOT / rel).read_text(encoding="utf-8")
            self.assertIn(ident, text, msg=rel)
        # V5: the Necrovalley Throne file (its self-check was the last kept reference) is removed.
        self.assertFalse((ROOT / "src_custom/spell_effects/necrovalley_throne.c").exists())

    def test_tally_has_no_rows_for_deleted_files(self):
        tally = TALLY_MD.read_text(encoding="utf-8")
        for rel in DELETED_FILES:
            self.assertNotIn(rel, tally)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        self.assertIsNotNone(total)
        self.assertEqual(int(total.group(1)), len(rows))


if __name__ == "__main__":
    unittest.main()
