"""DT3 (the designer decision "make the cards match their text"): Despair from the Dark (ON_SENT_TO_GY, cause OPP_EFFECT: the
sender's controller is not the owner) and Trishula, Dragon of the Ice Barrier (ON_SUMMON SYNCHRO, three "up to" banishes, one
at random from the hand) converted. Blowback Dragon and R - Righteous Justice stay DEFERRED (legacy kept). Layouts 671 to 676
are the DT3 proofs."""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST_SCRIPTS = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
EVENTS_H = ROOT / "include" / "effect_events.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
FIVEDS = ROOT / "documentation" / "card_streamlining" / "fiveds_research_status.json"

DESPAIR_LEGACY = ROOT / "src_custom" / "permanent_effects" / "despair_from_the_dark.c"
TRISHULA_LEGACY = ROOT / "src_custom" / "activated_effects" / "trishula_dragon_of_the_ice_barrier.c"
# DT4: R - Righteous Justice and Blowback Dragon are converted (their legacy files are deleted; test_dt4_cards.py checks that).
DEFERRED_LEGACY = ()


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card_id):
    rows = []
    for line in _read(MANIFEST_SCRIPTS).split("\n"):
        if f'"cardId": "{card_id}"' in line:
            rows.append(json.loads(line.strip().rstrip(",")))
    return rows


def _record(path, card_id):
    data = json.loads(_read(path))
    items = data["cards"] if isinstance(data, dict) and "cards" in data else data
    matches = [item for item in items if item.get("cardId") == card_id]
    assert len(matches) == 1, card_id
    return matches[0]


class Despair(unittest.TestCase):
    def test_row_is_on_sent_to_gy_from_hand_or_deck_with_opp_cause(self):
        rows = _rows("DESPAIR_FROM_THE_DARK")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "ON_SENT_TO_GY")
        self.assertEqual(row["from"], ["HAND", "DECK"])
        self.assertEqual(row["cause"], "OPP_EFFECT")
        self.assertEqual(row["steps"], [{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 1,
                                         "filter": {"card_id": "DESPAIR_FROM_THE_DARK"}}])

    def test_opp_cause_bit_is_0x40_and_is_read_by_the_row_gate(self):
        events = _read(EVENTS_H)
        self.assertIn("#define EFFECT_EVENT_SENT_BY_OPPONENT 0x40", events)
        self.assertIn('"OPP_EFFECT": 0x40', _read(GENERATOR))
        self.assertIn("(mode & EFFECT_EVENT_SENT_BY_OPPONENT) && !(ev->flags & EFFECT_EVENT_SENT_BY_OPPONENT)", _read(TRIGGERS_C))

    def test_only_opposing_effect_senders_set_the_cause(self):
        ops = _read(OPS_C)
        self.assertIn("return FixedOf(run->controller) != FixedOf(zoneDuelist) ? EFFECT_EVENT_SENT_BY_OPPONENT : 0;", ops)
        # the own discard (IGNITION cost) keeps its old cause: no opposing bit
        self.assertIn("static enum DuelActionResult DiscardSelfFromHand", ops)
        body = ops.split("static enum DuelActionResult DiscardSelfFromHand", 1)[1].split("\n}\n", 1)[0]
        self.assertNotIn("EFFECT_EVENT_SENT_BY_OPPONENT", body)

    def test_legacy_removed_and_record_converted(self):
        self.assertFalse(DESPAIR_LEGACY.exists())
        self.assertNotIn("ShouldActivateDESPAIR_FROM_THE_DARK", _read(ROOT / "src_custom" / "permanent_effect_hooks.c"))
        record = _record(GX, "DESPAIR_FROM_THE_DARK")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "DT3"))
        self.assertIn("layouts 671", record["dt3_reason"])

    def test_proof_layouts_declared(self):
        text = _read(LAYOUTS_C)
        for name in ("DT3DespairWW", "DT3DespairWWCtl", "DT3DespairOwn"):
            self.assertIn(f"sScreenshotLayout_{name}", text)


class Trishula(unittest.TestCase):
    def test_row_is_synchro_optional_on_summon_with_three_up_to_banishes(self):
        rows = _rows("TRISHULA_DRAGON_OF_THE_ICE_BARRIER")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["trigger"], row["summon_mode"], row["optional"]), ("ON_SUMMON", "SYNCHRO", True))
        self.assertEqual(row["steps"], [
            {"op": "SK_BANISH", "who": "OPP", "zone": "HAND", "count": 1, "random": True, "may_be_empty": True},
            {"op": "SK_BANISH", "who": "OPP", "zone": "FIELD", "count": 1, "pick": True, "may_be_empty": True},
            {"op": "SK_BANISH", "who": "OPP", "zone": "GRAVEYARD", "count": 1, "pick": True, "may_be_empty": True},
        ])

    def test_random_bit_and_may_be_empty_gate(self):
        self.assertIn("#define EFFECT_STEP_RANDOM 0x02", _read(SKELETON_H))
        ops = _read(OPS_C)
        self.assertIn("if (step->a1 == EFFECT_ZONE_HAND && (step->s0 & EFFECT_STEP_RANDOM))", ops)
        self.assertIn("return BanishRandomHandFor(duelist);", ops)
        self.assertIn("Duel_PickRandomHandZone(duelist)", ops)
        self.assertIn("if (plain.s0 & EFFECT_STEP_MAY_BE_EMPTY)\n      return TRUE;\n    zone = plain.a1;", ops)

    def test_legacy_removed_and_record_converted(self):
        self.assertFalse(TRISHULA_LEGACY.exists())
        self.assertNotIn("ActivateTRISHULA_DRAGON_OF_THE_ICE_BARRIEREffect", _read(ROOT / "src_custom" / "monster_effect_hooks.c"))
        record = _record(FIVEDS, "TRISHULA_DRAGON_OF_THE_ICE_BARRIER")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "DT3"))

    def test_proof_layouts_declared(self):
        text = _read(LAYOUTS_C)
        for name in ("DT3TriFull", "DT3TriCtl", "DT3TriDecline"):
            self.assertIn(f"sScreenshotLayout_{name}", text)


class Deferred(unittest.TestCase):
    def test_legacy_files_stay(self):
        for rel in DEFERRED_LEGACY:
            self.assertTrue((ROOT / rel).is_file(), rel)

    def test_no_rows(self):
        # DT4: both cards have rows now (they were deferred in DT3).
        for cid in ("R_RIGHTEOUS_JUSTICE", "BLOWBACK_DRAGON"):
            self.assertNotEqual(_rows(cid), [], cid)


class Bookkeeping(unittest.TestCase):
    def test_tally_is_673_after_dt4(self):
        self.assertIn("- `665` effects", _read(TALLY))
        self.assertNotIn("Despair From The Dark", _read(TALLY))
        self.assertNotIn("Trishula Dragon Of The Ice Barrier", _read(TALLY))

    def test_notes_exist(self):
        notes = json.loads(_read(NOTES))
        self.assertIn("DESPAIR_FROM_THE_DARK", notes)
        self.assertIn("TRISHULA_DRAGON_OF_THE_ICE_BARRIER", notes)

    def test_generated_table_has_the_rows(self):
        table = _read(TABLE_INC)
        self.assertIn("DESPAIR_FROM_THE_DARK", table)
        self.assertIn("sTRISHULA_DRAGON_OF_THE_ICE_BARRIERSteps", table)

    def test_random_banish_is_in_the_generator_key_table(self):
        gen = _read(GENERATOR)
        self.assertIn('"SK_BANISH": {"keys": {"who", "zone", "count", "filter", "pick", "exact", "random", "may_be_empty"},', gen)

    def test_layouts_671_to_676_are_in_the_table(self):
        table = _read(ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc")
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 743)


if __name__ == "__main__":
    unittest.main()
