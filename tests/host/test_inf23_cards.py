"""INF23 item 1: Elemental HERO Wildheart, zone RULE IMMUNE_TO_TRAPS (bit 42).

- include/effect.h: EFFECT_RULE_IMMUNE_TO_TRAPS is ((u64)1 << 42) (bits 32 to 41 are used).
- The manifest row (RULE, rules IMMUNE_TO_TRAPS) and the generated registry row use the flag.
- Duel_IsTrapEffectResolving is a depth counter (ram-map byte gTrapEffectResolveDepth); EffectRunPipeline wraps a TRAP
  row and ActivateTrapEffect wraps the legacy Trap body.
- Readers: Duel_DestroyZone, the skeleton candidate gate (SlotMatches) and the skeleton act (ActOnFieldZoneNoting) refuse
  the monster while a Trap resolves; the Trap window (OriginMonsterCanBeHarmfullyTargeted) reads the zone flag.
- The legacy list (IsImmuneToTrapEffectsOnField) keeps Tyrant Dragon and Lyrilusc only.

Proofs: emulator layouts 649 (Wildheart in the attacked cell survives Mirror Force, the Kuriboh is destroyed) and 650
(control: the Kuriboh is destroyed). Scripts and outputs: /home/user/shots/inf23_649, /home/user/shots/inf23_650."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT_H = ROOT / "include" / "effect.h"
DUEL_HELPERS = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRAP_HOOKS = ROOT / "src_custom" / "trap_effects_hooks.c"
TRAP_WINDOW = ROOT / "src_custom" / "trap_effect_hooks.c"
TYRANT = ROOT / "src_custom" / "card_passives" / "tyrant_dragon.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY = ROOT / "src_custom" / "generated" / "effect_registry.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"


def _read(p):
    return p.read_text(encoding="utf-8")


def _squash(s):
    return re.sub(r"\s+", " ", s)


class RuleBit(unittest.TestCase):
    def test_bit_42_is_the_immune_to_traps_flag(self):
        self.assertIn("#define EFFECT_RULE_IMMUNE_TO_TRAPS ((u64)1 << 42)", _read(EFFECT_H))

    def test_wildheart_row_in_manifest_and_registry(self):
        self.assertIn('{"cardId": "ELEMENTAL_HERO_WILDHEART", "trigger": "RULE", "rules": ["IMMUNE_TO_TRAPS"]}', _read(MANIFEST))
        self.assertIn("{ ELEMENTAL_HERO_WILDHEART, EFFECT_RULE_IMMUNE_TO_TRAPS, 0, 0 },", _read(REGISTRY))


class TrapResolveDepth(unittest.TestCase):
    def test_depth_byte_is_in_the_ram_map(self):
        self.assertIn("_kernel_malloc_ewram gTrapEffectResolveDepth, 1", _read(RAM_MAP))

    def test_pipeline_wraps_trap_rows(self):
        text = _squash(_read(EFFECT_C))
        self.assertIn("if (ctx->kind != EFFECT_KIND_TRAP) return EffectRunPipelineBody(e, ctx);", text)
        self.assertIn("Duel_BeginTrapEffectResolve(); result = EffectRunPipelineBody(e, ctx); Duel_EndTrapEffectResolve();", text)

    def test_legacy_trap_activation_is_wrapped(self):
        text = _squash(_read(TRAP_HOOKS))
        self.assertIn("Duel_BeginTrapEffectResolve(); ActivateTrapEffectResolveBody(lp); Duel_EndTrapEffectResolve();", text)


class Readers(unittest.TestCase):
    def test_destroy_zone_refuses_while_a_trap_resolves(self):
        text = _squash(_read(DUEL_HELPERS))
        self.assertIn("if (Duel_TrapEffectBlockedOnZone(zone)) return DUEL_ACTION_NO_TARGET;", text)

    def test_trap_helpers_are_declared(self):
        header = _read(DUEL_HELPERS_H)
        for name in ("Duel_BeginTrapEffectResolve", "Duel_EndTrapEffectResolve", "Duel_IsTrapEffectResolving",
                     "Duel_ZoneIsImmuneToTrapEffects", "Duel_TrapEffectBlockedOnZone"):
            self.assertIn(name, header)

    def test_skeleton_candidate_gate_and_act_read_the_flag(self):
        text = _squash(_read(OPS_C))
        self.assertIn("if (Duel_TrapEffectBlockedOnZone(zone)) return FALSE;", text)
        self.assertIn("if (Duel_TrapEffectBlockedOnZone(zone)) return DUEL_ACTION_NO_TARGET;", text)

    def test_trap_window_reads_the_zone_flag(self):
        text = _squash(_read(TRAP_WINDOW))
        self.assertIn("if (Duel_ZoneIsImmuneToTrapEffects(gTurnZones[gTrapEffectData.originRow][gTrapEffectData.originCol])) return FALSE;",
                      text)

    def test_legacy_list_no_longer_has_wildheart(self):
        text = _read(TYRANT)
        self.assertNotIn("ELEMENTAL_HERO_WILDHEART", text.split("IsImmuneToTrapEffectsOnField")[1])
        self.assertIn("BLUE_EYES_TYRANT_DRAGON", text)
        self.assertIn("LYRILUSC_INDEPENDENT_NIGHTINGALE", text)


class Layouts(unittest.TestCase):
    def test_layouts_649_and_650_are_declared(self):
        text = _read(LAYOUTS_C)
        self.assertIn("const struct TimedDuelLayout sScreenshotLayout_INF23WhMfYes APPEND_RODATA", text)
        self.assertIn("const struct TimedDuelLayout sScreenshotLayout_INF23WhMfCtl APPEND_RODATA", text)


if __name__ == "__main__":
    unittest.main()
