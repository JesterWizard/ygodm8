#!/usr/bin/env python3
"""No writable APPEND_DATA state in src_custom (guard).

APPEND_DATA places a variable in cartridge ROM, so every write to it is lost. Per-duel and per-effect state belongs in
EWRAM (asm/ram_map_ewram.s, see documentation/ram-map.md). The only writable APPEND_DATA left is an allowlisted set:
one-time "EnsureInit" latches whose only job is to guard an EffectEvent_Subscribe (which ignores duplicates), a pointer
that is never reassigned, a never-written variable, and the dead permanent-override index (a follow-up task removes it).
Any new writable APPEND_DATA fails this test, and so does an allowlist entry that no longer exists.
"""

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC_CUSTOM = ROOT / "src_custom"

LATCH = "EnsureInit latch, subscribe-only: guards EffectEvent_Subscribe, which ignores duplicates"

# "repo/relative/path.c:varname" -> short reason. Every entry must still exist (see test_allowlist_entries_still_exist).
ALLOWLIST = {
    "src_custom/trap_effects/harpies_feather_storm.c:sFeatherStormInit": LATCH,
    "src_custom/trap_effects/hysteric_party.c:sHystericPartyInit": LATCH,
    "src_custom/trap_effects/necrovalley_temple.c:sTempleInit": LATCH,
    "src_custom/activated_effects/el_shaddoll_wendigo.c:sWendigoInit": LATCH,
    "src_custom/activated_effects/morphtronic_cameran.c:sCameranInit": LATCH,
    "src_custom/activated_effects/babycerasaurus.c:sBabyInit": LATCH,
    "src_custom/activated_effects/destiny_hero_dreamer.c:sDreamerInit": LATCH,
    "src_custom/activated_effects/evil_hero_darkest_knight.c:sDarkestKnightInit": LATCH,
    "src_custom/activated_effects/destiny_hero_captain_tenacious_standby.c:inited": LATCH,
    "src_custom/activated_effects/ancient_gear_megaton_golem.c:sMegatonInit": LATCH,
    "src_custom/activated_effects/colossal_fighter.c:sColossalInit": LATCH,
    "src_custom/activated_effects/mucus_yolk.c:sMucusInit": LATCH,
    "src_custom/activated_effects/blue_eyes_jet_dragon.c:sJetInit": LATCH,
    "src_custom/activated_effects/curious_the_lightsworn_dominion.c:sCuriousInit": LATCH,
    "src_custom/activated_effects/gravekeepers_nobleman.c:sNoblemanInit": LATCH,
    "src_custom/activated_effects/elder_entity_norden.c:sNordenInit": LATCH,
    "src_custom/activated_effects/amazoness_empress.c:sEmpressInit": LATCH,
    "src_custom/activated_effects/evil_hero_vicious_claws.c:sClawsInit": LATCH,
    "src_custom/activated_effects/cross_keeper.c:sCrossKeeperInit": LATCH,
    "src_custom/activated_effects/shaddoll_dragon.c:sShaddollDragonInit": LATCH,
    "src_custom/activated_effects/green_baboon_defender_of_the_forest.c:sBaboonInit": LATCH,
    "src_custom/activated_effects/aroma_lp_gain.c:sAromaLpInit": LATCH,
    "src_custom/activated_effects/dark_magician_the_magician_of_black_magic.c:sDmDestroyInit": LATCH,
    "src_custom/activated_effects/destiny_hero_denier.c:sDenierInit": LATCH,
    "src_custom/activated_effects/cyber_slash_harpie_lady.c:sCyberSlashInit": LATCH,
    "src_custom/activated_effects/gladiator_beast_darius.c:sDariusInit": LATCH,
    "src_custom/activated_effects/harpie_conductor.c:sHarpieConductorInit": LATCH,
    "src_custom/effect_system/effect_events.c:sEffectEventsInited":
        "EffectEvent_EnsureInit latch: subscribe-only, plus nested EnsureInit calls that are themselves subscribe-only",
    "src_custom/permanent_effect_hooks.c:sPermanentOverrideByCard":
        "lookup index is dead (ROM); being replaced by a direct binary search of sPermanentEffectOverrides in a follow-up task",
    "src_custom/permanent_effect_hooks.c:sPermanentOverrideIndexCount":
        "lookup index is dead (ROM); being replaced by a direct binary search of sPermanentEffectOverrides in a follow-up task",
    "src_custom/permanent_effect_hooks.c:sPermanentOverrideIndexReady":
        "lookup index is dead (ROM); being replaced by a direct binary search of sPermanentEffectOverrides in a follow-up task",
    "src_custom/card_sort_hooks.c:gSortableEntries":
        "pointer to gExpandedSortableEntries, set by the initialiser and never reassigned",
    "src_custom/spell_effects/morphtronic_converter.c:sMorphConverterExcludeId":
        "never written (only a (void) cast reads it), so the ROM initialiser is always the value",
}

DECL_RE = re.compile(r"\bAPPEND_DATA\b")
CONST_RE = re.compile(r"\bconst\b")


def strip_comments(text: str) -> str:
    """Blanks out comments but keeps newlines so line numbers stay right."""
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.DOTALL)
    return re.sub(r"//[^\n]*", "", text)


def _strip_groups(decl: str) -> str:
    """Removes balanced [...] and (...) groups so only the declarator names remain."""
    previous = None
    while previous != decl:
        previous = decl
        decl = re.sub(r"\[[^\[\]]*\]|\([^()]*\)", " ", decl)
    return decl


def find_writable_append_data(text: str):
    """Returns (name, line) for every non-const APPEND_DATA declaration in the given C text."""
    clean = strip_comments(text)
    found = []
    for match in DECL_RE.finditer(clean):
        before = clean[: match.start()]
        start = max(before.rfind(";"), before.rfind("{"), before.rfind("}")) + 1
        statement = before[start:]
        statement = "\n".join(line for line in statement.splitlines() if not line.lstrip().startswith("#"))
        if not statement.strip():
            continue
        consts = list(CONST_RE.finditer(statement))
        if consts and "*" not in statement[consts[-1].end():]:
            continue  # const object (or const pointer), lives in ROM and is never written
        names = re.findall(r"\w+", _strip_groups(statement))
        if not names:
            continue
        line = clean.count("\n", 0, match.start()) + 1
        found.append((names[-1], line))
    return found


def scan_tree(root: Path) -> dict:
    """Maps "repo/relative/path.c:varname" to the line of every writable APPEND_DATA declaration in src_custom."""
    result = {}
    for path in sorted(root.rglob("*.c")):
        rel = path.relative_to(ROOT).as_posix()
        text = path.read_text(encoding="utf-8", errors="replace")
        for name, line in find_writable_append_data(text):
            result.setdefault(f"{rel}:{name}", []).append(line)
    return result


class NoWritableAppendDataTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.found = scan_tree(SRC_CUSTOM)

    def test_scanner_recognises_writable_and_read_only_declarations(self):
        sample = (
            "/* static u8 commented APPEND_DATA = {0}; */\n"
            "// static u8 also_commented APPEND_DATA = {0};\n"
            "static u8 sInit APPEND_DATA = {0};\n"
            "void f(void)\n{\n  static u8 inited APPEND_DATA = {0};\n}\n"
            "static const PermanentEffectOverride *sTable[\n    ARRAY_COUNT(sRows)] APPEND_DATA = {0};\n"
            "static const u8 sRo[] APPEND_DATA = {1};\n"
            "static u8 *const sConstPtr APPEND_DATA = {0};\n"
            "static const char sName[] APPEND_RODATA = \"x\";\n"
        )
        self.assertEqual(
            find_writable_append_data(sample),
            [("sInit", 3), ("inited", 6), ("sTable", 9)],
        )

    def test_no_writable_append_data_outside_allowlist(self):
        unexpected = sorted(key for key in self.found if key not in ALLOWLIST)
        self.assertEqual(
            unexpected,
            [],
            "writable APPEND_DATA is lost in ROM; move it to EWRAM (asm/ram_map_ewram.s) instead: "
            + ", ".join(f"{key} (line {self.found[key][0]})" for key in unexpected),
        )

    def test_allowlist_entries_still_exist(self):
        stale = sorted(key for key in ALLOWLIST if key not in self.found)
        self.assertEqual(stale, [], "allowlist entries no longer declared as writable APPEND_DATA; remove them")

    def test_allowlist_reasons_are_given(self):
        for key, reason in ALLOWLIST.items():
            with self.subTest(key=key):
                self.assertTrue(reason.strip())


if __name__ == "__main__":
    unittest.main()
