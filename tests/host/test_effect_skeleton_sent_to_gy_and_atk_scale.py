"""Task S5b: the "card sent from the field to the Graveyard" trap trigger (TRAP_ON_CARD_SENT_TO_GY, with event_filter and
who EVENT_OWNER), the ATK scale op (SK_ATK_SCALE, DOUBLE / HALF, also the ATTACKER form), the attack window's pass-through
rows (a TRAP_ON_ATTACK row without SK_NEGATE_ATTACK does not cancel the attack), and four pilot cards: Skull Invitation,
Fatal Abacus, Limiter Removal and Mirror Wall. Magician's Circle and Attack Guidance Armor are the TRAP_ON_ATTACK rows the
window change touches.

Part 1 checks the manifest entries, the generated tables and registry rows, the removed legacy files and references, the card
text, the tally and the Limiter Removal screenshot layout (--layout 28). Part 2 checks the C side (the send event and its
detection in ClearZone, the trap guard, the ATK scale store and op, the attack window). Part 3 runs the generator's own check.
"""

from __future__ import annotations

import json
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_H = ROOT / "include" / "effect.h"
EVENTS_H = ROOT / "include" / "effect_events.h"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
ATK_SCALE_C = ROOT / "src_custom" / "effect_system" / "effect_atk_scale.c"
ATK_SCALE_H = ROOT / "include" / "effect_atk_scale.h"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
TRAP_WINDOW_H = ROOT / "include" / "effect_trap_window.h"
CLEAR_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"

PILOTS = ("SKULL_INVITATION", "FATAL_ABACUS", "LIMITER_REMOVAL", "MIRROR_WALL")

# The text printed on each pilot now (popup_1 and the effect sentence of description.pages).
NEW_TEXT = {
    "SKULL_INVITATION": "Each time a card is sent from the field to the Graveyard, its owner takes 300 damage.",
    "FATAL_ABACUS": "Each time a monster is sent from the field to the Graveyard, its owner takes 500 damage.",
    "LIMITER_REMOVAL": "Double the ATK of all face-up Machine monsters you control. Destroy them during the End Phase.",
    "MIRROR_WALL": "While this card is face-up, each monster your opponent controls that declares an attack has its ATK halved.",
}

REMOVED_FILES = (
    "src_custom/trap_effects/skull_invitation.c",
    "include/skull_invitation.h",
    "src_custom/trap_effects/mirror_wall.c",
    "include/mirror_wall.h",
    "src_custom/spell_effects/limiter_removal.c",
    "include/limiter_removal.h",
)

# Names the removed code defined or read. None may remain outside the build output and the generated files.
REMOVED_NAMES = (
    "TryApplySkullInvitationOnFieldLeave", "ShouldSuppressSkullInvitationDamageOnCopy", "IsActivatedSkullInvitationZone",
    "IsSkullInvitationActiveOnField", "TryActivateSkullInvitationOnOpponentTurnStart", "EffectSkullInvitation",
    "gSuppressSkullInvitationDamage", "TryApplyMirrorWallToPendingAction", "MarkMirrorWallJustSet", "AgeMirrorWallSetFlags",
    "ShouldActivateMirrorWallUpkeep", "ActivateMirrorWallUpkeep", "IsActivatedMirrorWallZone", "ApplyMirrorWallAtkHalving",
    "MirrorWall_OnZoneCleared", "gMirrorWallHalvedMask", "MirrorWall_SelfCheck", "EffectLimiterRemoval",
    "DestroyLimiterRemovalMonstersAtEndOfTurn", "ResetLimiterRemovalState", "gLimiterRemovalDestroyMask",
    "gLimiterRemovalFixedMonsterRow", "Duel_ResetDestroyMaskState", "Duel_DestroyMaskedMonstersFromState",
)

SCAN_DIRS = ("src_custom", "include", "asm", "tools", "configs")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_scripts(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


def _card(const: str) -> dict:
    return next(c for c in json.loads(_read(CARD_MANIFEST))["cards"] if c.get("card_const") == const)


def _registry_rows(card: str) -> list[str]:
    """The registry row lines of one card (the rows are written `{ CARD, kind, type, code, category, flags, ... }`)."""
    text = _read(REGISTRY_INC)
    rows = []
    for block in text.split("  {\n")[1:]:
        lines = block.split("\n")
        if lines[0].strip() == f"{card},":
            rows.append("\n".join(lines[:12]))
    return rows


class ManifestEntryTests(unittest.TestCase):
    def test_skull_invitation_entry(self):
        (entry,) = _manifest_scripts("SKULL_INVITATION")
        self.assertEqual((entry["kind"], entry["trigger"]), ("TRAP", "TRAP_ON_CARD_SENT_TO_GY"))
        self.assertTrue(entry["stays_on_field"])
        self.assertNotIn("event_filter", entry)
        self.assertEqual(entry["steps"], [{"op": "SK_CHANGE_LP", "who": "EVENT_OWNER", "amount": -300}])

    def test_fatal_abacus_entry(self):
        (entry,) = _manifest_scripts("FATAL_ABACUS")
        self.assertEqual((entry["kind"], entry["trigger"]), ("TRAP", "TRAP_ON_CARD_SENT_TO_GY"))
        self.assertTrue(entry["stays_on_field"])
        self.assertEqual(entry["event_filter"], {"card_kind": "MONSTER"})
        self.assertEqual(entry["steps"], [{"op": "SK_CHANGE_LP", "who": "EVENT_OWNER", "amount": -500}])

    def test_limiter_removal_entry(self):
        (entry,) = _manifest_scripts("LIMITER_REMOVAL")
        self.assertEqual((entry["kind"], entry["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertNotIn("stays_on_field", entry)
        machine = {"card_kind": "MONSTER", "type": "MACHINE", "face_up_only": True}
        self.assertEqual(entry["steps"], [
            {"op": "SK_ATK_SCALE", "who": "SELF", "count": "ALL", "factor": "DOUBLE", "filter": machine},
            {"op": "SK_DESTROY_AT_END_PHASE", "who": "SELF", "filter": machine}])

    def test_mirror_wall_entry(self):
        (entry,) = _manifest_scripts("MIRROR_WALL")
        self.assertEqual((entry["kind"], entry["trigger"]), ("TRAP", "TRAP_ON_ATTACK"))
        self.assertTrue(entry["stays_on_field"])
        self.assertEqual(entry["steps"], [{"op": "SK_ATK_SCALE", "target": "ATTACKER", "factor": "HALF"}])
        self.assertFalse(any(st["op"] == "SK_NEGATE_ATTACK" for st in entry["steps"]))

    def test_attack_guidance_armor_still_ends_the_attack(self):
        (entry,) = _manifest_scripts("ATTACK_GUIDANCE_ARMOR")
        self.assertEqual(entry["steps"], [{"op": "SK_DESTROY", "target": "ATTACKER"}, {"op": "SK_NEGATE_ATTACK"}])

    def test_magicians_circle_does_not_end_the_attack(self):
        # Its text does not negate the attack, so its row has no SK_NEGATE_ATTACK and the attack goes on after it.
        (entry,) = _manifest_scripts("MAGICIANS_CIRCLE")
        self.assertFalse(any(st["op"] == "SK_NEGATE_ATTACK" for st in entry["steps"]))

    def test_each_pilot_has_one_entry(self):
        for card in PILOTS:
            self.assertEqual(len(_manifest_scripts(card)), 1, card)


class GeneratedTableTests(unittest.TestCase):
    def test_registry_rows(self):
        for card in ("SKULL_INVITATION", "FATAL_ABACUS"):
            (row,) = _registry_rows(card)
            self.assertIn("EFFECT_EVENT_ON_SENT_TO_GY", row, card)
            self.assertIn("EFFECT_FLAG_PER_COPY", row, card)
            self.assertIn("EFFECT_FLAG_STAYS_ON_FIELD", row, card)
            self.assertIn("EffectCond_SkelTrapCardSentToGy", row, card)

    def test_attack_window_flags(self):
        (mirror,) = _registry_rows("MIRROR_WALL")
        self.assertIn("EFFECT_FLAG_WINDOW_ATTACK", mirror)
        self.assertNotIn("EFFECT_FLAG_NEGATES_ATTACK", mirror)
        (guidance,) = _registry_rows("ATTACK_GUIDANCE_ARMOR")
        self.assertIn("EFFECT_FLAG_NEGATES_ATTACK", guidance)
        (circle,) = _registry_rows("MAGICIANS_CIRCLE")
        self.assertIn("EFFECT_FLAG_WINDOW_ATTACK", circle)
        self.assertNotIn("EFFECT_FLAG_NEGATES_ATTACK", circle)

    def test_fatal_abacus_event_filter_is_rendered(self):
        text = _read(TABLE_INC)
        start = text.index("static const struct EffectScript sEffectScripts[]")
        blocks = text[start:].split("  {\n")[1:]
        fatal = next(b for b in blocks if b.split("\n")[0].strip() == "FATAL_ABACUS,")
        values = [line.strip() for line in fatal.split("\n")[1:] if line.strip() and line.strip() != "},"]
        # The row ends with whileCond (B2) and summonMode (SMT1); eventFilter is the field before whileCond.
        self.assertNotEqual(values[-3].rstrip(","), "0", "FATAL_ABACUS should carry a non-zero eventFilter index")
        self.assertIn("EFFECT_WHO_EVENT_OWNER", text)


class RemovedLegacyTests(unittest.TestCase):
    def test_removed_files_are_gone(self):
        for rel in REMOVED_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_removed_names_are_not_referenced(self):
        hits = []
        for folder in SCAN_DIRS:
            for path in (ROOT / folder).rglob("*"):
                if not path.is_file() or "generated" in path.parts or "debug" in path.parts:
                    continue
                if path.suffix not in (".c", ".h", ".s", ".py", ".inc", ".json", ".event"):
                    continue
                text = _read(path)
                for name in REMOVED_NAMES:
                    if name in text:
                        hits.append(f"{path.relative_to(ROOT)}: {name}")
        self.assertEqual(hits, [])

    def test_gone_from_the_ram_map(self):
        text = _read(RAM_MAP)
        self.assertNotIn("gMirrorWallHalvedMask", text)
        self.assertNotIn("gLimiterRemovalDestroyMask", text)
        self.assertNotIn("gSuppressSkullInvitationDamage", text)
        self.assertIn("gSuppressSentToGyEvent", text)
        self.assertIn("gEffectAtkScaleDelta", text)

    def test_card_text(self):
        for card in PILOTS:
            card_data = _card(card)
            self.assertEqual(card_data["effect_texts"]["popup_1"], NEW_TEXT[card], card)
            self.assertIn(NEW_TEXT[card], card_data["description"]["pages"], card)

    def test_skull_invitation_text_has_no_return_clause(self):
        self.assertNotIn("returned", json.dumps(_card("SKULL_INVITATION")))

    def test_mirror_wall_upkeep_text_is_dropped(self):
        self.assertNotIn("2000", json.dumps(_card("MIRROR_WALL")))

    def test_tally_total_matches_rows(self):
        text = _read(TALLY_MD)
        rows = sum(1 for line in text.split("\n") if line.startswith("| `"))
        self.assertIn(f"- `{rows}` effects", text)
        for gone in ("limiter_removal.c", "mirror_wall.c", "skull_invitation.c"):
            self.assertNotIn(gone, text)

    def test_limiter_removal_layout_is_entry_28(self):
        self.assertIn("sScreenshotLayout_LimiterRemoval", _read(LAYOUTS_H))
        self.assertIn("sScreenshotLayout_LimiterRemoval APPEND_RODATA", _read(LAYOUTS_C))
        entries = [line for line in _read(MECH_TABLE).split("\n") if "MECHANICS_TUTORIAL_ENTRY(" in line]
        self.assertEqual(len(entries), 70)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b appends Wild Nature's Release (--layout 33). S7a appends White-Horned Dragon (--layout 32). S6a appends Gravity Bind and Mirror Wall after Limiter Removal; S6b appends Paladin
        self.assertIn("sScreenshotLayout_LimiterRemoval", entries[27])  # --layout 28
        self.assertIn("sShot_Title_LimiterRemoval", _read(MECH_SCRIPTS))


class CSideTests(unittest.TestCase):
    def test_send_event_is_declared_before_the_count(self):
        text = _read(EVENTS_H)
        self.assertLess(text.index("EFFECT_EVENT_ON_SENT_TO_GY,"), text.index("EFFECT_EVENT_COUNT"))
        self.assertIn("void EffectEvent_EmitSentToGraveyard(struct DuelCard *zone);", text)

    def test_clear_zone_emits_send_event_first(self):
        text = _read(CLEAR_HOOKS_C)
        body = text[text.index("void ClearZone__Replacement(struct DuelCard *zone) {"):]
        self.assertLess(body.index("EffectEvent_EmitSentToGraveyard(zone);"), body.index("TryApplyCoffinSellerOnFieldLeave(zone);"))
        self.assertIn("EffectAtkScale_OnZoneCleared(zone);", body)

    def test_detection_is_the_legacy_one(self):
        text = _read(EVENTS_C)
        body = text[text.index("void EffectEvent_EmitSentToGraveyard"):]
        body = body[:body.index("void EffectEvent_RequestActivationNegate")]
        # The copy suppression is read and cleared first, then the AI simulation, then the zone and its duelist.
        self.assertLess(body.index("gSuppressSentToGyEvent = FALSE;"), body.index("gHideEffectText"))
        self.assertIn("GetDuelistForZone(zone)", body)
        self.assertIn("ev.controller = fixedDuelist;", body)
        copy = text[text.index("u8 EffectEvent_ShouldSuppressSentToGyOnCopy"):]
        copy = copy[:copy.index("void EffectEvent_EmitSentToGraveyard")]
        self.assertIn("Duel_ZoneIsHandSlot(dst)", copy)
        self.assertIn("Duel_ZoneIsHandSlot(src)", copy)
        hooks = _read(CLEAR_HOOKS_C)
        self.assertIn("EffectEvent_ShouldSuppressSentToGyOnCopy(dst, src)", hooks)

    def test_trap_guard_excludes_its_own_zone(self):
        text = _read(TRIGGERS_C)
        guard = text[text.index("u8 EffectCond_SkelTrapCardSentToGy"):]
        guard = guard[:guard.index("/* TRAP_ON_OPP_TURN_START")]
        self.assertIn("TrapEventCopyAnySideExcept(ctx->effect->cardId, ctx->copyIndex, ev->zone)", guard)
        self.assertIn("EffectFilter_MatchCardOwnedBy(script->eventFilter", guard)
        self.assertIn("return EffectCond_SkeletonGate(ctx);", guard)

    def test_owner_who_routes_to_the_event_duelist(self):
        text = _read(OPS_C)
        self.assertIn("step->a0 == EFFECT_WHO_EVENT_OWNER", text)
        self.assertIn("op <= EFFECT_SCRIPT_SK_ATK_SCALE", text)
        self.assertIn("EFFECT_WHO_EVENT_OWNER = 4", _read(SKELETON_H))

    def test_atk_scale_store_and_stat_pipeline(self):
        card = _read(CARD_HOOKS_C)
        self.assertEqual(card.count("ApplyEffectAtkScaleToCardInfo("), 2)
        self.assertIn("EffectAtkScale_ResetAll();", _read(CLEAR_HOOKS_C))
        store = _read(ATK_SCALE_C)
        self.assertIn("gEffectAtkScaleDelta", store)
        self.assertNotIn("AddRiryokuAtkDelta", store)
        self.assertIn("EFFECT_ATK_HALF", _read(OPS_C))
        self.assertIn("if (gEffectAtkTrapIds[row][col] != zone->id)", store)

    def test_attack_window_pass_through(self):
        window = _read(EFFECT_C)
        self.assertIn("!(e->flags & EFFECT_FLAG_NEGATES_ATTACK)", window)
        self.assertIn("EFFECT_FLAG_NEGATES_ATTACK", _read(EFFECT_H))
        hooks = _read(TRAP_HOOKS_C)
        self.assertIn("void TrapWindow_RunAttackPassThrough(void)", hooks)
        self.assertIn("RefreshPendingBattleActionStatsFromZones();", hooks)
        self.assertIn("void TrapWindow_RunAttackPassThrough(void);", _read(TRAP_WINDOW_H))
        call_sites = 0
        for folder in ("src_custom",):
            for path in (ROOT / folder).rglob("*.c"):
                call_sites += _read(path).count("TrapWindow_RunAttackPassThrough();")
        self.assertEqual(call_sites, 6)

    def test_limiter_destroy_mask_removed_from_end_phase(self):
        self.assertNotIn("DestroyLimiterRemovalMonstersAtEndOfTurn", _read(CLEAR_HOOKS_C))

    def test_atk_scale_header_declares_the_store(self):
        text = _read(ATK_SCALE_H)
        for name in ("gEffectAtkScaleDelta", "gEffectAtkTrapIds", "gEffectAtkTrapAmounts", "EffectAtkScale_ResetAll",
                     "EffectAtkScale_OnZoneCleared", "ApplyEffectAtkScaleToCardInfo"):
            self.assertIn(name, text)


class GeneratorCheckTests(unittest.TestCase):
    def test_skeleton_sample_check_passes(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=ROOT,
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("ATK scale and sent-to-GY ok", result.stdout)


if __name__ == "__main__":
    unittest.main()
