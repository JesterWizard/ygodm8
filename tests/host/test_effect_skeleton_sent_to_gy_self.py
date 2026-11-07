"""Task STG1: the sent-to-GY event says where the card came from and why, it does not fire for a banish or a return, a Deck mill
emits it, and a card can trigger on its own send (ON_SENT_TO_GY). Converted: The White Stone of Legend, Burning Algae, Light
Serpent and Wulf, Lightsworn Beast. Skipped: Shaddoll Core (its Trap-as-monster text stays in C), Peten the Dark Clown (its
banish-from-GY cost is not a send the trigger gate can pay first) and Elemental HERO Absolute Zero (leaves the field).

Part 1 checks the manifest rows, the generated tables and registry rows, the removed legacy files and wiring, the tally. Part 2
checks the C side (the flags, the emit, the cause, the suppress helper and its call sites, the mill emit, the guards, the RAM
byte). Part 3 runs the generator's own check (the from / cause rendering and the rejections).
"""

from __future__ import annotations

import json
import subprocess
import sys
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    define_value,
    registry_rows,
    registry_rows_fields,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
PERM_HOOKS = ROOT / "src_custom" / "permanent_effect_hooks.c"
EVENTS_H = ROOT / "include" / "effect_events.h"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
BATTLE_C = ROOT / "src_custom" / "battle_damage_hooks.c"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
CODE_803_HOOKS = ROOT / "src_custom" / "code_803F02C_hooks.c"

LEGACY_FILES = [
    "src_custom/permanent_effects/the_white_stone_of_legend.c",
    "src_custom/permanent_effects/burning_algae.c",
    "src_custom/permanent_effects/light_serpent.c",
    "src_custom/permanent_effects/wulf_lightsworn_beast.c",
    "include/wulf_lightsworn_beast.h",
]
CONVERTED = {
    "THE_WHITE_STONE_OF_LEGEND": None,
    "BURNING_ALGAE": None,
    "LIGHT_SERPENT": "HAND",
    "WULF_LIGHTSWORN_BEAST": "DECK",
}
# The sites that clear a zone for a non-send (ClearZoneNoSend), each as a file and the line that must hold the call.
NO_SEND_SITES = [
    ("src_custom/duel_helpers.c", "EffectEvent_ClearZoneNoSend(zone);"),  # Duel_BanishZone
    ("src_custom/card_passive_hooks.c", "EffectEvent_ClearZoneNoSend(zone);"),  # Kristya's send to the Deck top
    ("src_custom/return_monster_hooks.c", "EffectEvent_ClearZoneNoSend(zone);"),  # control returns
    ("src_custom/effect_system/effect_skeleton_ops.c", "EffectEvent_ClearZoneNoSend(zone);"),  # SK_RETURN_TO_DECK
    ("src_custom/spell_effects/en_shuffle.c", "EffectEvent_ClearZoneNoSend(target);"),
    ("src_custom/duel_helpers.c", "EffectEvent_ClearZoneNoSend(src);"),  # Duel_TakeControlZone (Reptilianne Viper's control, now SK_TAKE_CONTROL)
    ("src_custom/activated_effects/shaddoll_dragon.c", "EffectEvent_ClearZoneNoSend(zone);"),
]


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


class Part1ManifestAndGenerated(unittest.TestCase):
    def test_manifest_rows_are_on_sent_to_gy_with_the_from_key(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        for card, frm in CONVERTED.items():
            rows = [s for s in scripts if s.get("cardId") == card]
            self.assertEqual(len(rows), 1, card)
            self.assertEqual(rows[0]["trigger"], "ON_SENT_TO_GY", card)
            self.assertEqual(rows[0].get("from"), frm, card)
            self.assertNotIn("comment", rows[0])
            self.assertNotIn("cause", rows[0], card)

    def test_generated_table_has_the_from_bits_in_summon_mode(self):
        table = _read(TABLE_INC)
        # summonMode is the last field of each sEffectScripts row: LIGHT_SERPENT from HAND = 0x02, WULF from DECK = 0x04.
        self.assertIn("    LIGHT_SERPENT,\n    EFFECT_KIND_PERMANENT,", table)
        for card, bits in (("LIGHT_SERPENT", 2), ("WULF_LIGHTSWORN_BEAST", 4), ("BURNING_ALGAE", 0)):
            block = table.split(f"    {card},\n", 1)[1].split("  },", 1)[0]
            self.assertEqual(block.rstrip().split("\n")[-1].strip(), f"{bits},", card)

    def test_registry_has_one_on_sent_to_gy_row_per_converted_card(self):
        registry = _read(REGISTRY_INC)
        self.assertEqual(define_value(registry, "EFFECT_REGISTRY_COUNT"), len(registry_rows(registry)))  # IV1: Arcana Force IV ON_SUMMON row (was 505); TS2: Moister Creature and Celestia rows (was 503); SD2: Milus Radiant and Muka Muka rows (was 501); C1b: Dark Magician Knight and Mobius rows (was 499); C1a: Giant Rat and Peten rows (was 497); NL2: Sangan and Witch rows (was 495)
        self.assertEqual(registry.count("EffectCond_SkelSelfSentToGy,"),
                         sum(1 for f in registry_rows_fields(registry) if f[6] == "EffectCond_SkelSelfSentToGy"))  # C1a: + Peten (was 6); NL2: + Sangan and Witch (was 4)
        self.assertEqual(registry.count("    EFFECT_EVENT_ON_SENT_TO_GY,"),
                         sum(1 for f in registry_rows_fields(registry) if f[3] == "EFFECT_EVENT_ON_SENT_TO_GY"))  # the seven self rows and the two trap rows (FATAL_ABACUS, SKULL_INVITATION); C1a: + Peten (was 8); NL2: + Sangan and Witch (was 6)
        self.assertIn("u8 EffectCond_SkelSelfSentToGy(struct EffectCtx *ctx);", registry)

    def test_legacy_files_and_wiring_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)
        hooks = _read(PERM_HOOKS)
        for name in ("BURNING_ALGAE", "LIGHT_SERPENT", "THE_WHITE_STONE_OF_LEGEND", "WULF_LIGHTSWORN_BEAST",
                     "ShouldActivateBurningAlgae", "ShouldActivateLIGHT_SERPENT", "ShouldActivateWULF_LIGHTSWORN_BEAST",
                     "ShouldActivateTHE_WHITE_STONE_OF_LEGEND"):
            self.assertNotIn(name, hooks)
        self.assertNotIn("TryApplyWulfAfterDeckMill", _read(DUEL_HELPERS_C))
        self.assertNotIn("wulf_lightsworn_beast.h", _read(DUEL_HELPERS_C))

    def test_tally_drops_the_four_rows_and_the_total_is_881(self):
        tally = _read(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        for name in ("Burning Algae", "Light Serpent", "The White Stone Of Legend", "Wulf Lightsworn Beast"):
            self.assertNotIn(f"`{name}`", tally)
        self.assertIn("The White Stone Of Ancients", tally)  # a different card, kept

    def test_notes_cover_the_converted_cards(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in CONVERTED:
            self.assertIn(card, notes)
            self.assertEqual(notes[card][0]["entry"], "ON_SENT_TO_GY")

    def test_skipped_cards_still_have_their_legacy_c(self):
        self.assertTrue((ROOT / "src_custom/trap_effects/shaddoll_core.c").exists())
        self.assertFalse((ROOT / "src_custom/permanent_effects/peten_the_dark_clown.c").exists())  # C1a removed it


class Part2CSide(unittest.TestCase):
    def test_flags_and_prototypes_are_declared(self):
        h = _read(EVENTS_H)
        for name in ("EFFECT_EVENT_SENT_FROM_FIELD 0x01", "EFFECT_EVENT_SENT_FROM_HAND  0x02",
                     "EFFECT_EVENT_SENT_FROM_DECK  0x04", "EFFECT_EVENT_SENT_BY_BATTLE  0x10",
                     "EFFECT_EVENT_SENT_BY_EFFECT  0x20", "EFFECT_EVENT_SENT_FROM_MASK  0x07",
                     "EFFECT_EVENT_SENT_BY_MASK    0x38"):
            self.assertIn(name, h)
        for proto in ("void EffectEvent_EmitSentToGraveyardId(u16 cardId, u8 fixedDuelist, u8 flags);",
                      "void EffectEvent_SetSentToGyCause(u8 causeFlags);",
                      "void EffectEvent_ClearZoneNoSend(struct DuelCard *zone);"):
            self.assertIn(proto, h)
        self.assertNotIn("Only the field zones of a duelist are reported", h)  # the stale comment is fixed

    def test_emit_sets_from_and_cause_and_clears_the_pending_byte(self):
        c = _read(EVENTS_C)
        body = c.split("void EffectEvent_EmitSentToGraveyard(struct DuelCard *zone)", 1)[1].split("void EffectEvent_EmitSentToGraveyardId", 1)[0]
        self.assertIn("u8 cause = gSentToGyPendingCause;", body)
        self.assertIn("gSentToGyPendingCause = 0;", body)
        self.assertIn("ev.flags = cause & EFFECT_EVENT_SENT_BY_OPP_MASK;", body)
        self.assertIn("if (fixedRow == PLAYER_HAND)", body)
        self.assertIn("ev.flags |= EFFECT_EVENT_SENT_FROM_HAND;", body)
        self.assertIn("ev.flags |= EFFECT_EVENT_SENT_FROM_FIELD;", body)
        self.assertIn("extern u8 gSentToGyPendingCause;", c)

    def test_mill_emit_has_no_zone_and_is_skipped_in_the_ai_sim(self):
        c = _read(EVENTS_C)
        body = c.split("void EffectEvent_EmitSentToGraveyardId", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("if (gHideEffectText || gAiSimInBatch)", body)
        self.assertIn("ev.zone = NULL;", body)

    def test_clear_zone_no_send_sets_the_suppress_flag_before_clear_zone(self):
        c = _read(EVENTS_C)
        body = c.split("void EffectEvent_ClearZoneNoSend(struct DuelCard *zone)", 1)[1].split("\n}\n", 1)[0]
        self.assertLess(body.index("gSuppressSentToGyEvent = TRUE;"), body.index("ClearZone(zone);"))

    def test_mill_emits_after_each_push_and_wulf_hook_is_gone(self):
        d = _read(DUEL_HELPERS_C)
        body = d.split("enum DuelActionResult Duel_MillTopDeckCards", 1)[1].split("enum DuelActionResult Duel_DestroyZone", 1)[0]
        self.assertIn("EffectEvent_EmitSentToGraveyardId(cardId, fixedDuelist,", body)
        self.assertIn("EFFECT_EVENT_SENT_FROM_DECK | EFFECT_EVENT_SENT_BY_EFFECT", body)
        self.assertNotIn("Wulf", body)

    def test_senders_set_the_cause_around_their_clear(self):
        d = _read(DUEL_HELPERS_C)
        destroy = d.split("enum DuelActionResult Duel_DestroyZone", 1)[1].split("void Duel_DestroyMaskedMonstersInFixedRow", 1)[0]
        # INF10: a destroy also carries EFFECT_EVENT_SENT_BY_DESTROY (the trap "cause": "DESTROYED" bit).
        self.assertIn("EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_EFFECT | EFFECT_EVENT_SENT_BY_DESTROY);\n"
                      "  ClearZoneAndSendMonToGraveyard(zone, graveyardDuelist);\n"
                      "  EffectEvent_SetSentToGyCause(0);", destroy)
        skel = _read(SKELETON_OPS_C)
        self.assertIn("EffectEvent_SetSentToGyCause(causeFlags);\n  ClearZoneAndSendMonToGraveyard(zone, turnDuelist);",
                      skel)
        battle = _read(BATTLE_C)
        self.assertIn("EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_BATTLE | EFFECT_EVENT_SENT_BY_DESTROY);\n"
                      "      ClearZoneAndSendMonToGraveyard2(zone, 0);", battle)
        self.assertIn("EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_BATTLE | EFFECT_EVENT_SENT_BY_DESTROY);\n"
                      "      ClearZoneAndSendMonToGraveyard2(zone, 1);", battle)
        discards = d.count("EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_EFFECT);")
        self.assertGreaterEqual(discards, 6)  # the destroy-all and discard helpers, besides Duel_DestroyZone

    def test_no_send_sites_call_the_helper(self):
        for rel, line in NO_SEND_SITES:
            self.assertIn(line, _read(ROOT / rel), rel)

    def test_banish_is_not_a_send_and_the_copy_flag_is_untouched(self):
        d = _read(DUEL_HELPERS_C)
        banish = d.split("enum DuelActionResult Duel_BanishZone", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("EffectEvent_ClearZoneNoSend(zone);", banish)
        self.assertNotIn("ClearZone(zone);", banish)
        self.assertIn("EffectEvent_ShouldSuppressSentToGyOnCopy(dst, src)", _read(CODE_803_HOOKS))

    def test_self_guard_checks_the_owner_and_the_from_and_cause_bits(self):
        t = _read(TRIGGERS_C)
        body = t.split("u8 EffectCond_SkelSelfSentToGy(struct EffectCtx *ctx)", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("ev->cardId != owner", body)
        self.assertIn("EFFECT_EVENT_SENT_FROM_MASK", body)
        self.assertIn("SentByGroupHolds(mode, ev->flags)", body)  # DT7: the cause group test is the helper (AND for DESTROYED_BY_EFFECT)
        self.assertIn("ctx->zone = NULL;", body)
        self.assertIn("return SkelTargetGate(ctx);", body)
        self.assertIn("u8 EffectCond_SkelSelfSentToGy(struct EffectCtx *ctx);", _read(SKELETON_H))

    def test_trap_guard_accepts_only_a_send_from_the_field(self):
        t = _read(TRIGGERS_C)
        body = t.split("u8 EffectCond_SkelTrapCardSentToGy(struct EffectCtx *ctx)", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("(ev->flags & EFFECT_EVENT_SENT_FROM_FIELD) == 0", body)
        self.assertNotIn("EFFECT_EVENT_SENT_FROM_DECK", body)

    def test_ram_byte_is_appended_after_the_last_entry(self):
        ram = _read(RAM_EWRAM)
        self.assertTrue(ram.rstrip().endswith("_kernel_malloc_ewram_array gAiSimEffectBackup, AI_SIM_EFFECT_BACKUP_BYTES"))  # AI sim backup (ai_sim_effect_backup.c) is appended after
        self.assertLess(ram.index("_kernel_malloc_ewram gSentToGyPendingCause, 1"), ram.index("gAiSimEffectBackup,"))

    def test_generator_refuses_a_destroy_trigger_on_the_same_card(self):
        g = _read(GENERATOR)
        self.assertIn('"ON_SENT_TO_GY and a destroy trigger', g)


class Part3GeneratorCheck(unittest.TestCase):
    def test_generator_sample_check_renders_and_refuses(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr + result.stdout)
        self.assertIn("sent to GY ok (5 rejects)", result.stdout)


if __name__ == "__main__":
    unittest.main()
