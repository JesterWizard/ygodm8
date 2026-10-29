#!/usr/bin/env python3
"""Phase 4b: JSON effect-script manifest → C tables + build-time Effect registry.

Source: tools/effect_scripts_manifest.json
Output: src_custom/generated/effect_scripts_table.inc   (EffectScript rows + step arrays)
        src_custom/generated/effect_registry.inc        (struct Effect rows, sorted by cardId,
                                                         event index, kind mask)

Hand-authored canActivate / afterSteps / condition / operation symbols stay in C; the
generator only emits step arrays, EffectScript rows and Effect rows (plus prototypes).

The registry index is computed here, at build time, so the runtime keeps no index
state in RAM or in the ROM-resident .append_data section.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import NamedTuple, Optional

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
OUT = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
OUT_REGISTRY = ROOT / "src_custom" / "generated" / "effect_registry.inc"

CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
CARD_STUBS_H = ROOT / "include" / "constants" / "custom_card_removed_stubs.h"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_SYSTEM_H = ROOT / "include" / "effect_system.h"

OP_ENUM = {
    "END": "EFFECT_SCRIPT_END",
    "SHOW_TEXT": "EFFECT_SCRIPT_SHOW_TEXT",
    "DRAW": "EFFECT_SCRIPT_DRAW",
    "CHANGE_LP": "EFFECT_SCRIPT_CHANGE_LP",
    "DESTROY_ALL_MONSTERS_ROW": "EFFECT_SCRIPT_DESTROY_ALL_MONSTERS_ROW",
    "DESTROY_ACTIVATING_SPELL": "EFFECT_SCRIPT_DESTROY_ACTIVATING_SPELL",
    "OPT_REQUIRE": "EFFECT_SCRIPT_OPT_REQUIRE",
    "OPT_MARK": "EFFECT_SCRIPT_OPT_MARK",
    "REQUIRE_COND": "EFFECT_SCRIPT_REQUIRE_COND",
    "DESTROY_FIRST_BY_COND": "EFFECT_SCRIPT_DESTROY_FIRST_BY_COND",
    "BURN_THROUGH_TRAPS": "EFFECT_SCRIPT_BURN_THROUGH_TRAPS",
    "HEAL_THROUGH_TRAPS": "EFFECT_SCRIPT_HEAL_THROUGH_TRAPS",
    "DESTROY_INACTIVE_MONSTERS_THROUGH_TRAPS": "EFFECT_SCRIPT_DESTROY_INACTIVE_MONSTERS_THROUGH_TRAPS",
    "SEARCH_DECK_BY_ID": "EFFECT_SCRIPT_SEARCH_DECK_BY_ID",
    "DESTROY_ALL_MONSTERS_OF_TYPE": "EFFECT_SCRIPT_DESTROY_ALL_MONSTERS_OF_TYPE",
    "DESTROY_ALL_IN_TURN_ROW": "EFFECT_SCRIPT_DESTROY_ALL_IN_TURN_ROW",
    "STEAL_LP_THROUGH_TRAPS": "EFFECT_SCRIPT_STEAL_LP_THROUGH_TRAPS",
    "UPSTART_THROUGH_TRAPS": "EFFECT_SCRIPT_UPSTART_THROUGH_TRAPS",
    "BOTH_PLAYERS_HEAL_THROUGH_TRAPS": "EFFECT_SCRIPT_BOTH_PLAYERS_HEAL_THROUGH_TRAPS",
    "DESTROY_ALL_HAND_EXCEPT_GODS": "EFFECT_SCRIPT_DESTROY_ALL_HAND_EXCEPT_GODS",
    "DESTROY_MONSTERS_FINAL_ATK_GTE": "EFFECT_SCRIPT_DESTROY_MONSTERS_FINAL_ATK_GTE",
    "DESTROY_HIGHEST_ATK_IN_ROW": "EFFECT_SCRIPT_DESTROY_HIGHEST_ATK_IN_ROW",
    "BURN_PER_OPP_HAND_CARD": "EFFECT_SCRIPT_BURN_PER_OPP_HAND_CARD",
    "FACE_UP_MONSTERS_IN_ROW": "EFFECT_SCRIPT_FACE_UP_MONSTERS_IN_ROW",
    "FACE_UP_HAND": "EFFECT_SCRIPT_FACE_UP_HAND",
    "DECREMENT_PERM_STAGE_ROW": "EFFECT_SCRIPT_DECREMENT_PERM_STAGE_ROW",
    "RESET_NEGATIVE_PERM_STAGE_ROW": "EFFECT_SCRIPT_RESET_NEGATIVE_PERM_STAGE_ROW",
    "APPLY_STOP_DEFENSE": "EFFECT_SCRIPT_APPLY_STOP_DEFENSE",
    "ACTIVATE_CONTINUOUS_ZONE": "EFFECT_SCRIPT_ACTIVATE_CONTINUOUS_ZONE",
    "MILL_DECK_DIFFERENCE_TO_OPP": "EFFECT_SCRIPT_MILL_DECK_DIFFERENCE_TO_OPP",
    "DESTROY_ACTIVE_MONSTERS_BURN_PER_THROUGH_TRAPS": "EFFECT_SCRIPT_DESTROY_ACTIVE_MONSTERS_BURN_PER_THROUGH_TRAPS",
    # Skeleton ops (include/effect_skeleton.h): controller-relative, optional filter.
    "SK_DRAW": "EFFECT_SCRIPT_SK_DRAW",
    "SK_CHANGE_LP": "EFFECT_SCRIPT_SK_CHANGE_LP",
    "SK_MILL": "EFFECT_SCRIPT_SK_MILL",
    "SK_DISCARD": "EFFECT_SCRIPT_SK_DISCARD",
    "SK_DESTROY": "EFFECT_SCRIPT_SK_DESTROY",
    "SK_RETURN_TO_HAND": "EFFECT_SCRIPT_SK_RETURN_TO_HAND",
    "SK_BANISH": "EFFECT_SCRIPT_SK_BANISH",
    "SK_SEARCH": "EFFECT_SCRIPT_SK_SEARCH",
    "SK_ADD_FROM_GY": "EFFECT_SCRIPT_SK_ADD_FROM_GY",
    "SK_SPECIAL_SUMMON": "EFFECT_SCRIPT_SK_SPECIAL_SUMMON",
    "SK_STAGE": "EFFECT_SCRIPT_SK_STAGE",
    "SK_STAGE_PER_COUNT": "EFFECT_SCRIPT_SK_STAGE_PER_COUNT",
}

# Legacy ops take only these step keys; skeleton ops take the keys in SKELETON_SPECS.
LEGACY_STEP_KEYS = frozenset({"op", "a0", "a1", "a2", "s0"})

KIND_ENUM = {
    "SPELL": "EFFECT_KIND_SPELL",
    "TRAP": "EFFECT_KIND_TRAP",
    "ACTIVATED": "EFFECT_KIND_ACTIVATED",
    "PERMANENT": "EFFECT_KIND_PERMANENT",
    "TURN": "EFFECT_KIND_TURN",
}

META_ENUM = {
    "NONE": "EFFECT_META_NONE",
    "DRAW": "EFFECT_META_DRAW",
    "DESTROY": "EFFECT_META_DESTROY",
    "BURN": "EFFECT_META_BURN",
    "SEARCH": "EFFECT_META_SEARCH",
    "HEAL": "EFFECT_META_HEAL",
}

# Effect rows: "type" key → C enum name (EFFECT_TYPE_* in include/effect.h).
TYPE_ENUM = {
    "ACTIVATE": "EFFECT_TYPE_ACTIVATE",
    "TRIGGER": "EFFECT_TYPE_TRIGGER",
    "CONTINUOUS": "EFFECT_TYPE_CONTINUOUS",
}

# Effect rows: "flags" entries → C enum name (EFFECT_FLAG_* in include/effect.h).
FLAG_ENUM = {
    "OPT": "EFFECT_FLAG_OPT",
}

# Activate code: "ACTIVATE" in the manifest → EFFECT_CODE_ACTIVATE (include/effect.h).
ACTIVATE_CODE_KEY = "ACTIVATE"
ACTIVATE_CODE_C = "EFFECT_CODE_ACTIVATE"

# Shared helpers declared in include/effect.h; never re-prototyped in the registry.
SHARED_REGISTRY_SYMBOLS = frozenset({"EffectCond_ScriptGate", "EffectOp_RunScript"})

_C_COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
_IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")
_HEX_DEFINE_RE = re.compile(
    r"^\s*#define\s+([A-Za-z_]\w*)\s+0x([0-9A-Fa-f]+)\s*(?:/[*/].*)?$"
)
_STUB_DEFINE_RE = re.compile(
    r"^\s*#define\s+([A-Za-z_]\w*)\s+\(\s*0xE000\s*\+\s*(\d+)\s*\)\s*(?:/[*/].*)?$"
)


def bool_c(v: bool | int | None) -> str:
    if v is True or v == 1:
        return "TRUE"
    return "FALSE"


WHO_ENUM = {"SELF": "EFFECT_WHO_SELF", "OPP": "EFFECT_WHO_OPP", "BOTH": "EFFECT_WHO_BOTH"}

ZONE_ENUM = {
    "MONSTERS": "EFFECT_ZONE_MONSTERS",
    "SPELL_TRAP": "EFFECT_ZONE_SPELL_TRAP",
    "FIELD": "EFFECT_ZONE_FIELD",
    "HAND": "EFFECT_ZONE_HAND",
    "DECK": "EFFECT_ZONE_DECK",
    "GRAVEYARD": "EFFECT_ZONE_GRAVEYARD",
}

STAGE_MODE = {"PERM": 0, "TEMP": 1, "SELF_PERM": 2, "SELF_TEMP": 3}

# "pick": true ops. a1 gets EFFECT_STEP_PICK (0x80) OR-ed in; the runtime masks it off.
PICK_OPS = frozenset({"SK_DESTROY", "SK_RETURN_TO_HAND", "SK_BANISH", "SK_STAGE"})

FILTER_KIND_ENUM = {
    "ANY": "EFFECT_FILTER_KIND_ANY",
    "MONSTER": "EFFECT_FILTER_KIND_MONSTER",
    "SPELL": "EFFECT_FILTER_KIND_SPELL",
    "TRAP": "EFFECT_FILTER_KIND_TRAP",
    "SPELL_OR_TRAP": "EFFECT_FILTER_KIND_SPELL_OR_TRAP",
}

COUNT_ALL = "EFFECT_COUNT_ALL"
FILTER_KEYS = frozenset({
    "card_kind", "type", "attribute", "level_min", "level_max", "atk_min", "atk_max",
    "def_min", "def_max", "card_id", "name_contains", "face_up_only", "exclude_self",
})
FILTER_EMPTY_KEY = ("EFFECT_FILTER_KIND_ANY", "0", "0", "0", "0", "0xFF", "0", "0xFFFF",
                    "0", "0xFFFF", "CARD_NONE", "NULL")

# Per skeleton op: allowed step keys (beyond op), required keys, whether a filter is allowed.
SKELETON_SPECS = {
    "SK_DRAW": {"keys": {"who", "count"}, "required": {"who", "count"}, "filter": False},
    "SK_CHANGE_LP": {"keys": {"who", "amount"}, "required": {"who", "amount"}, "filter": False},
    "SK_MILL": {"keys": {"who", "count"}, "required": {"who", "count"}, "filter": False},
    "SK_DISCARD": {"keys": {"who", "count"}, "required": {"who", "count"}, "filter": False},
    "SK_DESTROY": {"keys": {"who", "zone", "count", "filter", "pick"},
                   "required": {"who", "zone", "count"},
                   "zones": {"MONSTERS", "SPELL_TRAP", "FIELD"}, "filter": True},
    "SK_RETURN_TO_HAND": {"keys": {"who", "count", "filter", "pick"}, "required": {"who", "count"},
                          "filter": True},
    "SK_BANISH": {"keys": {"who", "zone", "count", "filter", "pick"},
                  "required": {"who", "zone", "count"},
                  "zones": {"MONSTERS", "SPELL_TRAP", "FIELD", "GRAVEYARD"}, "filter": True},
    "SK_SEARCH": {"keys": {"count", "filter"}, "required": {"count"}, "filter": True},
    "SK_ADD_FROM_GY": {"keys": {"count", "filter"}, "required": {"count"}, "filter": True},
    "SK_SPECIAL_SUMMON": {"keys": {"from", "count", "filter"}, "required": {"from", "count"},
                          "from": {"HAND", "DECK", "GRAVEYARD"}, "filter": True},
    # Self modes (2, 3) target the owning card only: who/count are not allowed there.
    "SK_STAGE": {"keys": {"who", "mode", "count", "amount", "filter", "pick"},
                 "required": {"mode", "amount"}, "filter": True},
    "SK_STAGE_PER_COUNT": {"keys": {"who", "zone", "amount", "filter"},
                           "required": {"who", "zone", "amount"},
                           "zones": {"MONSTERS", "SPELL_TRAP", "FIELD", "HAND", "GRAVEYARD"},
                           "filter": True},
}


def _load_name_set(path: Path, enum_name: str) -> frozenset[str]:
    return frozenset(name for name, _ in _enum_items(path, enum_name))


TYPE_NAMES = None  # filled lazily from include/card.h (enum CardType)
ATTRIBUTE_NAMES = None  # filled lazily from include/card.h (enum CardAttribute)
CARD_H = ROOT / "include" / "card.h"


def _type_name(value: str, where: str) -> str:
    global TYPE_NAMES
    if TYPE_NAMES is None:
        TYPE_NAMES = _load_name_set(CARD_H, "CardType")
    if not value.isupper() or f"TYPE_{value}" not in TYPE_NAMES:
        raise SystemExit(f"{where}: unknown card type {value!r}")
    return f"TYPE_{value}"


def _attribute_name(value: str, where: str) -> str:
    global ATTRIBUTE_NAMES
    if ATTRIBUTE_NAMES is None:
        ATTRIBUTE_NAMES = _load_name_set(CARD_H, "CardAttribute")
    if not value.isupper() or f"ATTRIBUTE_{value}" not in ATTRIBUTE_NAMES:
        raise SystemExit(f"{where}: unknown attribute {value!r}")
    return f"ATTRIBUTE_{value}"


def _enum_value(table: dict, value, field: str, where: str) -> str:
    if not isinstance(value, str) or value not in table:
        raise SystemExit(f"{where}: {field} {value!r} is not one of {sorted(table)}")
    return table[value]


def _int_in(value, lo: int, hi: int, field: str, where: str) -> int:
    if isinstance(value, bool) or not isinstance(value, int) or not lo <= value <= hi:
        raise SystemExit(f"{where}: {field} must be an integer in {lo}..{hi}, got {value!r}")
    return value


def _count_value(value, where: str) -> str:
    if value == "ALL":
        return COUNT_ALL
    return str(_int_in(value, 1, 254, "count", where))


def _max_c(value: int, unbounded: int, sentinel: str) -> str:
    return sentinel if value == unbounded else str(value)


def _c_string(value: str, where: str) -> str:
    if not all(32 <= ord(ch) < 127 for ch in value):
        raise SystemExit(f"{where}: name_contains must be printable ASCII, got {value!r}")
    escaped = value.replace("\\", "\\\\").replace('"', '\\"')
    return f'"{escaped}"'


class FilterTable:
    """Deduplicated sEffectFilters rows; index 0 is the empty (match anything) filter."""

    def __init__(self, card_ids: dict[str, int]):
        self.card_ids = card_ids
        self.keys: list[tuple[str, ...]] = [FILTER_EMPTY_KEY]
        self.names: dict[int, str] = {}  # index -> C string literal

    def index_for(self, spec: dict, card_id: str) -> int:
        where = f"scripts ({card_id}) filter"
        if not isinstance(spec, dict):
            raise SystemExit(f"{where}: must be an object")
        unknown = set(spec) - FILTER_KEYS
        if unknown:
            raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")

        kind = _enum_value(FILTER_KIND_ENUM, spec.get("card_kind", "ANY"), "card_kind", where)
        flags: list[str] = []
        type_c = "0"
        if "type" in spec:
            type_c = _type_name(spec["type"], where)
            flags.append("EFFECT_FILTER_HAS_TYPE")
        attr_c = "0"
        if "attribute" in spec:
            attr_c = _attribute_name(spec["attribute"], where)
            flags.append("EFFECT_FILTER_HAS_ATTRIBUTE")
        if spec.get("face_up_only", False) is True:
            flags.insert(0, "EFFECT_FILTER_FACE_UP_ONLY")
        if spec.get("exclude_self", False) is True:
            flags.insert(0, "EFFECT_FILTER_EXCLUDE_SELF")
        flag_c = " | ".join(flags) if flags else "0"

        # Max fields print as the sentinel spelling (0xFF / 0xFFFF) when unbounded, so that
        # an explicit "no bound" dedups to the empty filter at index 0.
        lmin = str(_int_in(spec.get("level_min", 0), 0, 255, "level_min", where))
        lmax = _max_c(_int_in(spec.get("level_max", 255), 0, 255, "level_max", where), 255, "0xFF")
        amin = str(_int_in(spec.get("atk_min", 0), 0, 65535, "atk_min", where))
        amax = _max_c(_int_in(spec.get("atk_max", 65535), 0, 65535, "atk_max", where), 65535, "0xFFFF")
        dmin = str(_int_in(spec.get("def_min", 0), 0, 65535, "def_min", where))
        dmax = _max_c(_int_in(spec.get("def_max", 65535), 0, 65535, "def_max", where), 65535, "0xFFFF")

        cid_c = "CARD_NONE"
        if "card_id" in spec:
            name = spec["card_id"]
            if name not in self.card_ids:
                raise SystemExit(f"{where}: unknown card_id {name!r}")
            cid_c = name

        name_c = "NULL"
        if "name_contains" in spec:
            name_c = _c_string(spec["name_contains"], where)

        key = (kind, flag_c, type_c, attr_c, lmin, lmax, amin, amax, dmin, dmax, cid_c, name_c)
        if key in self.keys:
            return self.keys.index(key)
        self.keys.append(key)
        index = len(self.keys) - 1
        if name_c != "NULL":
            self.names[index] = name_c
        return index

    def render(self) -> list[str]:
        lines: list[str] = []
        for index in sorted(self.names):
            lines.append(f"static const char sEffectFilterName{index}[] = {self.names[index]};")
        if self.names:
            lines.append("")
        lines.append(
            f"static const struct EffectFilter sEffectFilters[{len(self.keys)}] "
            "__attribute__((section(\".text\"))) = {"
        )
        for index, key in enumerate(self.keys):
            fields = list(key)
            if fields[-1] != "NULL":
                fields[-1] = f"sEffectFilterName{index}"
            lines.append("  { " + ", ".join(fields) + f" }}, /* {index} */")
        lines.append("};")
        lines.append("")
        return lines


def _legacy_step_args(step: dict) -> tuple[str, str, str, str]:
    a0 = step.get("a0", 0)
    a1 = step.get("a1", 0)
    a2 = step.get("a2", 0)
    s0 = step.get("s0", 0)
    a0_s = str(a0) if not isinstance(a0, bool) else bool_c(a0)
    a1_s = str(a1) if not isinstance(a1, bool) else bool_c(a1)
    a2_s = bool_c(a2) if isinstance(a2, bool) else str(a2)
    return a0_s, a1_s, a2_s, str(s0)


def _pick_a1(op: str, step: dict, a1: str, where: str) -> str:
    """a1 for a "pick": true step: the zone / mode with EFFECT_STEP_PICK OR-ed in.

    Picks take exactly one target, so count must be 1; the zone must be a field zone (no
    GRAVEYARD); SK_STAGE takes perm / temp only (self modes target the owning card).
    """
    count = step.get("count")
    if type(count) is not int or count != 1:
        raise SystemExit(f"{where}: pick needs count 1")
    if op == "SK_BANISH" and step["zone"] == "GRAVEYARD":
        raise SystemExit(f"{where}: pick is not allowed for zone GRAVEYARD")
    if op == "SK_STAGE" and STAGE_MODE[step["mode"]] >= 2:
        raise SystemExit(f"{where}: pick is not allowed for mode {step['mode']}")
    if op == "SK_RETURN_TO_HAND":
        a1 = ZONE_ENUM["MONSTERS"]
    return f"({a1} | EFFECT_STEP_PICK)"


def _skeleton_args(step: dict, card_id: str, filters: FilterTable) -> tuple[str, str, str, str, str]:
    """(a0, a1, a2, s0, filter index) for an SK_ step; enforces the per-op key table."""
    op = step["op"]
    where = f"scripts ({card_id}) {op}"
    spec = SKELETON_SPECS[op]
    if "pick" in step and op not in PICK_OPS:
        raise SystemExit(f"{where}: pick is not used by this op")
    unknown = set(step) - {"op"} - spec["keys"]
    if unknown:
        raise SystemExit(f"{where}: unknown keys {sorted(unknown)}")
    missing = spec["required"] - set(step)
    if missing:
        raise SystemExit(f"{where}: missing keys {sorted(missing)}")

    a0 = a1 = a2 = s0 = "0"
    if "who" in step:
        a0 = _enum_value(WHO_ENUM, step["who"], "who", where)
    if "zone" in step:
        zone = step["zone"]
        if zone not in spec.get("zones", set()):
            raise SystemExit(f"{where}: zone {zone!r} not allowed (use {sorted(spec.get('zones', []))})")
        a1 = ZONE_ENUM[zone]
    if "from" in step:
        if step["from"] not in spec["from"]:
            raise SystemExit(f"{where}: from {step['from']!r} not allowed")
        a1 = ZONE_ENUM[step["from"]]
    if "count" in step:
        if op in ("SK_DRAW", "SK_MILL", "SK_DISCARD") and step["count"] == "ALL":
            raise SystemExit(f"{where}: count ALL is not valid for this op")
        a2 = _count_value(step["count"], where)
    if "amount" in step:
        s0 = str(_int_in(step["amount"], -32768, 32767, "amount", where))
    if op == "SK_STAGE":
        mode = step["mode"]
        if mode not in STAGE_MODE:
            raise SystemExit(f"{where}: mode {mode!r} is not one of {sorted(STAGE_MODE)}")
        a1 = str(STAGE_MODE[mode])
        if STAGE_MODE[mode] >= 2:
            if "who" in step or "count" in step:
                raise SystemExit(f"{where}: who/count are not used with mode {mode}")
        else:
            if "who" not in step or "count" not in step:
                raise SystemExit(f"{where}: mode {mode} needs who and count")
    if op == "SK_CHANGE_LP" and step["amount"] == 0:
        raise SystemExit(f"{where}: amount must be non-zero")
    if op == "SK_STAGE" and step["amount"] == 0:
        raise SystemExit(f"{where}: amount must be non-zero")

    if "pick" in step:
        if not isinstance(step["pick"], bool):
            raise SystemExit(f"{where}: pick must be true or false")
        if step["pick"]:
            a1 = _pick_a1(op, step, a1, where)

    filter_index = "0"
    if "filter" in step:
        if not spec["filter"]:
            raise SystemExit(f"{where}: filter is not used by this op")
        filter_index = str(filters.index_for(step["filter"], card_id))
    return a0, a1, a2, s0, filter_index


def emit_steps(card_id: str, steps: list[dict], filters: FilterTable) -> str:
    lines = [
        f"static const struct EffectScriptStep s{card_id}Steps[] "
        f"__attribute__((section(\".text\"))) = {{"
    ]
    for step in steps:
        if not isinstance(step, dict):
            raise SystemExit(f"scripts ({card_id}): step must be an object")
        op = step.get("op")
        if op not in OP_ENUM:
            raise SystemExit(f"unknown op {op!r} for {card_id}")
        if op in SKELETON_SPECS:
            a0, a1, a2, s0, filt = _skeleton_args(step, card_id, filters)
        else:
            unknown = set(step) - LEGACY_STEP_KEYS
            if unknown:
                raise SystemExit(f"scripts ({card_id}) {op}: unknown keys {sorted(unknown)}")
            a0, a1, a2, s0 = _legacy_step_args(step)
            filt = "0"
        lines.append(f"  {{ {OP_ENUM[op]}, {a0}, {a1}, {a2}, {s0}, {filt} }},")
    lines.append("};")
    lines.append("")
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# Build-time parsing of C headers (card ids, event order, dispatch kinds).
# ---------------------------------------------------------------------------


def _strip_c_comments(text: str) -> str:
    return _C_COMMENT_RE.sub(" ", text)


def _enum_items(path: Path, enum_name: str) -> list[tuple[str, Optional[str]]]:
    """(name, explicit value text or None) for each enumerator, in source order."""
    text = _strip_c_comments(path.read_text(encoding="utf-8"))
    m = re.search(r"\benum\s+" + re.escape(enum_name) + r"\s*\{(.*?)\}\s*;", text, re.S)
    if m is None:
        raise SystemExit(f"{path.relative_to(ROOT)}: enum {enum_name} not found")
    items: list[tuple[str, Optional[str]]] = []
    for raw in m.group(1).split(","):
        item = raw.strip()
        if not item:
            continue
        name, eq, value = item.partition("=")
        items.append((name.strip(), value.strip() if eq else None))
    return items


def load_card_ids(
    card_ids_h: Path = CARD_IDS_H, stubs_h: Path = CARD_STUBS_H
) -> dict[str, int]:
    """Map every card id macro name to its numeric value.

    card_ids.h:                  #define NAME 0xHEX
    custom_card_removed_stubs.h: #define NAME (0xE000 + N)
    """
    ids: dict[str, int] = {}

    def add(name: str, value: int, origin: Path) -> None:
        if name in ids and ids[name] != value:
            raise SystemExit(
                f"{origin.relative_to(ROOT)}: card id {name} redefined "
                f"({ids[name]:#x} vs {value:#x})"
            )
        ids[name] = value

    for line in card_ids_h.read_text(encoding="utf-8").splitlines():
        m = _HEX_DEFINE_RE.match(line)
        if m:
            add(m.group(1), int(m.group(2), 16), card_ids_h)
    for line in stubs_h.read_text(encoding="utf-8").splitlines():
        m = _STUB_DEFINE_RE.match(line)
        if m:
            add(m.group(1), 0xE000 + int(m.group(2)), stubs_h)

    if ids.get("CARD_NONE") != 0:
        raise SystemExit(f"{card_ids_h.relative_to(ROOT)}: CARD_NONE must be 0")
    return ids


def load_event_order(path: Path = EFFECT_EVENTS_H) -> list[str]:
    """Event enumerators in enum order, without EFFECT_EVENT_COUNT."""
    names: list[str] = []
    for name, value in _enum_items(path, "EffectEventId"):
        if not re.fullmatch(r"EFFECT_EVENT_[A-Z0-9_]+", name):
            raise SystemExit(f"{path.relative_to(ROOT)}: unexpected enumerator {name!r}")
        if name == "EFFECT_EVENT_COUNT":
            continue
        if value is not None and int(value, 0) != len(names):
            raise SystemExit(
                f"{path.relative_to(ROOT)}: {name} = {value} breaks positional event order"
            )
        names.append(name)
    if not names:
        raise SystemExit(f"{path.relative_to(ROOT)}: no event enumerators found")
    return names


def load_kind_values(path: Path = EFFECT_SYSTEM_H) -> dict[str, int]:
    """EFFECT_KIND_* name (without prefix) → value."""
    kinds: dict[str, int] = {}
    for pos, (name, value) in enumerate(_enum_items(path, "EffectDispatchKind")):
        if not name.startswith("EFFECT_KIND_"):
            raise SystemExit(f"{path.relative_to(ROOT)}: unexpected enumerator {name!r}")
        kinds[name[len("EFFECT_KIND_"):]] = int(value, 0) if value is not None else pos
    if not kinds:
        raise SystemExit(f"{path.relative_to(ROOT)}: no EFFECT_KIND_* enumerators found")
    return kinds


# ---------------------------------------------------------------------------
# Registry rows.
# ---------------------------------------------------------------------------


class Row(NamedTuple):
    card: str  # C macro name, e.g. ONE_DAY_OF_PEACE
    card_value: int
    kind: str  # C enum name
    kind_value: int
    type_name: str  # C enum name
    is_event: bool  # TRIGGER / CONTINUOUS
    event_index: Optional[int]  # index into event order when is_event
    code: str  # C expression: EFFECT_CODE_ACTIVATE or EFFECT_EVENT_*
    category: str
    flags: str
    condition: str
    cost: str
    target: str
    operation: str
    script_index: Optional[int]  # index into sEffectScripts, None → NONE


def _card_value(card: str, card_ids: dict[str, int], where: str) -> int:
    if card not in card_ids:
        raise SystemExit(
            f"{where}: unknown cardId {card!r} (not in include/constants/card_ids.h "
            f"or include/constants/custom_card_removed_stubs.h)"
        )
    return card_ids[card]


def _kind_c(kind: str, kind_values: dict[str, int], where: str) -> tuple[str, int]:
    if kind not in KIND_ENUM:
        raise SystemExit(f"{where}: unknown kind {kind!r}")
    c_name = KIND_ENUM[kind]
    key = c_name[len("EFFECT_KIND_"):]
    if key not in kind_values:
        raise SystemExit(f"{where}: {c_name} is not defined in include/effect_system.h")
    return c_name, kind_values[key]


def _symbol(value: Optional[str], where: str, field: str) -> str:
    if value is None:
        return "NULL"
    if not _IDENT_RE.match(value):
        raise SystemExit(f"{where}: {field} {value!r} is not a C identifier")
    return value


def _script_rows(
    scripts: list[dict], card_ids: dict[str, int], kind_values: dict[str, int]
) -> list[Row]:
    rows: list[Row] = []
    for idx, s in enumerate(scripts):
        card = s["cardId"]
        where = f"scripts[{idx}] ({card})"
        kind_c, kind_val = _kind_c(s["kind"], kind_values, where)
        meta = s.get("meta", "NONE")
        if meta not in META_ENUM:
            raise SystemExit(f"{where}: unknown meta {meta!r}")
        rows.append(
            Row(
                card=card,
                card_value=_card_value(card, card_ids, where),
                kind=kind_c,
                kind_value=kind_val,
                type_name=TYPE_ENUM["ACTIVATE"],
                is_event=False,
                event_index=None,
                code=ACTIVATE_CODE_C,
                category=META_ENUM[meta],
                flags="EFFECT_FLAG_NONE",
                condition="EffectCond_ScriptGate",
                cost="NULL",
                target="NULL",
                operation="EffectOp_RunScript",
                script_index=idx,
            )
        )
    return rows


def event_code_indices(event_order: list[str]) -> dict[str, int]:
    """Manifest event code (no EFFECT_EVENT_ prefix) → index in enum order."""
    prefix = "EFFECT_EVENT_"
    return {name[len(prefix):]: i for i, name in enumerate(event_order)}


def _effect_rows(
    effects: list[dict],
    card_ids: dict[str, int],
    kind_values: dict[str, int],
    event_order: list[str],
) -> list[Row]:
    event_codes = event_code_indices(event_order)
    rows: list[Row] = []
    for idx, e in enumerate(effects):
        card = e.get("cardId", "<missing>")
        where = f"effects[{idx}] ({card})"
        for key in ("kind", "type", "code", "operation"):
            if not e.get(key):
                raise SystemExit(f"{where}: missing required field {key!r}")

        kind_c, kind_val = _kind_c(e["kind"], kind_values, where)

        type_key = e["type"]
        if type_key not in TYPE_ENUM:
            raise SystemExit(f"{where}: unknown type {type_key!r}")

        code_key = e["code"]
        if type_key == "ACTIVATE":
            if code_key != ACTIVATE_CODE_KEY:
                raise SystemExit(f"{where}: type ACTIVATE requires code ACTIVATE, got {code_key!r}")
            code_c = ACTIVATE_CODE_C
            event_index = None
            is_event = False
        else:
            if code_key not in event_codes:
                raise SystemExit(
                    f"{where}: type {type_key} requires an event code "
                    f"(EFFECT_EVENT_ name without prefix), got {code_key!r}"
                )
            code_c = "EFFECT_EVENT_" + code_key
            event_index = event_codes[code_key]
            is_event = True

        meta = e.get("meta", "NONE")
        if meta not in META_ENUM:
            raise SystemExit(f"{where}: unknown meta {meta!r}")

        flag_keys = e.get("flags", [])
        if not isinstance(flag_keys, list):
            raise SystemExit(f"{where}: flags must be a list")
        for fk in flag_keys:
            if fk not in FLAG_ENUM:
                raise SystemExit(f"{where}: unknown flag {fk!r}")
        flags = " | ".join(FLAG_ENUM[fk] for fk in flag_keys) or "EFFECT_FLAG_NONE"

        rows.append(
            Row(
                card=card,
                card_value=_card_value(card, card_ids, where),
                kind=kind_c,
                kind_value=kind_val,
                type_name=TYPE_ENUM[type_key],
                is_event=is_event,
                event_index=event_index,
                code=code_c,
                category=META_ENUM[meta],
                flags=flags,
                condition=_symbol(e.get("condition"), where, "condition"),
                cost=_symbol(e.get("cost"), where, "cost"),
                target=_symbol(e.get("target"), where, "target"),
                operation=_symbol(e["operation"], where, "operation"),
                script_index=None,
            )
        )
    return rows


def build_registry_rows(manifest: dict) -> tuple[list[Row], list[str]]:
    """Sorted (by cardId, stable) registry rows plus the event order used."""
    card_ids = load_card_ids()
    event_order = load_event_order()
    kind_values = load_kind_values()

    scripts = manifest.get("scripts", [])
    effects = manifest.get("effects", [])
    if not scripts:
        raise SystemExit("manifest has no scripts")

    rows = _script_rows(scripts, card_ids, kind_values)
    rows += _effect_rows(effects, card_ids, kind_values, event_order)
    check_roles(rows)
    return sorted(rows, key=lambda r: r.card_value), event_order


def check_roles(rows: list[Row]) -> None:
    """A symbol may be a condition/cost/target or an operation, never both."""
    check_sym: set[str] = set()
    op_sym: set[str] = set()
    for r in rows:
        for sym in (r.condition, r.cost, r.target):
            if sym != "NULL" and sym not in SHARED_REGISTRY_SYMBOLS:
                check_sym.add(sym)
        if r.operation not in SHARED_REGISTRY_SYMBOLS:
            op_sym.add(r.operation)
    clash = check_sym & op_sym
    if clash:
        raise SystemExit(f"symbol used as both condition and operation: {sorted(clash)}")


def render_registry(manifest_path: Path = MANIFEST) -> str:
    """Text of src_custom/generated/effect_registry.inc for the given manifest."""
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    rows, event_order = build_registry_rows(manifest)
    try:
        src = manifest_path.relative_to(ROOT)
    except ValueError:
        src = manifest_path

    parts: list[str] = [
        "/* AUTO-GENERATED by tools/generate_effect_scripts.py — do not edit. */",
        f"/* Source: {src} (+ card ids, EffectEventId, EffectDispatchKind headers) */",
        "/* Build-time Effect registry: rows sorted by cardId; scriptIndex → sEffectScripts. */",
        "",
    ]

    # Prototypes: conditions / costs / targets, then operations.
    cond_syms: list[str] = []
    op_syms: list[str] = []
    for r in rows:
        for sym in (r.condition, r.cost, r.target):
            if sym != "NULL" and sym not in SHARED_REGISTRY_SYMBOLS and sym not in cond_syms:
                cond_syms.append(sym)
        if r.operation not in SHARED_REGISTRY_SYMBOLS and r.operation not in op_syms:
            op_syms.append(r.operation)
    for sym in cond_syms:
        parts.append(f"u8 {sym}(struct EffectCtx *ctx);")
    for sym in op_syms:
        parts.append(f"enum DuelActionResult {sym}(struct EffectCtx *ctx);")
    if cond_syms or op_syms:
        parts.append("")

    parts.append(f"#define EFFECT_REGISTRY_COUNT {len(rows)}")
    parts.append("")
    parts.append(
        "static const struct Effect sEffectRegistry[EFFECT_REGISTRY_COUNT] "
        "__attribute__((section(\".text\"))) = {"
    )
    for i, r in enumerate(rows):
        script = (
            "EFFECT_SCRIPT_INDEX_NONE" if r.script_index is None else str(r.script_index)
        )
        parts.append("  {")
        parts.append(f"    {r.card},")
        parts.append(f"    {r.kind},")
        parts.append(f"    {r.type_name},")
        parts.append(f"    {r.code},")
        parts.append(f"    {r.category},")
        parts.append(f"    {r.flags},")
        parts.append(f"    {r.condition},")
        parts.append(f"    {r.cost},")
        parts.append(f"    {r.target},")
        parts.append(f"    {r.operation},")
        parts.append(f"    {script},")
        parts.append(f"  }}, /* row {i} */")
    parts.append("};")
    parts.append("")

    # Event index: TRIGGER/CONTINUOUS rows grouped by event enum order.
    event_rows: list[int] = []
    counts = [0] * len(event_order)
    for k in range(len(event_order)):
        for i, r in enumerate(rows):
            if r.is_event and r.event_index == k:
                event_rows.append(i)
                counts[k] += 1
    if not event_rows:
        event_rows_body = ["  0,"]
    else:
        event_rows_body = _wrap_numbers(event_rows)
    parts.append(
        "static const u16 sEffectEventRows[] __attribute__((section(\".text\"))) = {"
    )
    parts.extend(event_rows_body)
    parts.append("};")
    parts.append("")

    starts: list[int] = []
    running = 0
    for k in range(len(event_order)):
        starts.append(running)
        running += counts[k]
    starts.append(running)
    parts.append(
        "static const u16 sEffectEventStart[EFFECT_EVENT_COUNT + 1] "
        "__attribute__((section(\".text\"))) = {"
    )
    parts.extend(_wrap_numbers(starts))
    parts.append("};")
    parts.append("")

    mask = 0
    for r in rows:
        mask |= 1 << r.kind_value
    parts.append(f"#define EFFECT_REGISTRY_KIND_MASK 0x{mask:02X}u")
    parts.append("")
    return "\n".join(parts)


def _wrap_numbers(values: list[int], per_line: int = 12) -> list[str]:
    lines = []
    for i in range(0, len(values), per_line):
        chunk = values[i:i + per_line]
        lines.append("  " + ", ".join(str(v) for v in chunk) + ",")
    return lines


def render_scripts_table(scripts: list[dict], source_label: str,
                         card_ids: Optional[dict[str, int]] = None) -> str:
    """Text of src_custom/generated/effect_scripts_table.inc for the given script rows."""
    decls: list[str] = []
    seen_cb: set[str] = set()
    for s in scripts:
        ca = s.get("canActivate")
        if ca and ca not in seen_cb:
            decls.append(f"u8 {ca}(void);")
            seen_cb.add(ca)
        af = s.get("afterSteps")
        if af and af not in seen_cb:
            decls.append(f"void {af}(void);")
            seen_cb.add(af)

    filters = FilterTable(card_ids if card_ids is not None else load_card_ids())
    step_blocks = [emit_steps(s["cardId"], s["steps"], filters) for s in scripts]

    parts: list[str] = [
        "/* AUTO-GENERATED by tools/generate_effect_scripts.py — do not edit. */",
        f"/* Source: {source_label} */",
        "",
    ]
    if decls:
        parts.extend(decls)
        parts.append("")

    # Filters (and their name strings) come before the step arrays that reference them.
    parts.extend(filters.render())

    parts.extend(step_blocks)

    parts.append(
        "static const struct EffectScript sEffectScripts[] "
        "__attribute__((section(\".text\"))) = {"
    )
    for s in scripts:
        card = s["cardId"]
        kind = KIND_ENUM[s["kind"]]
        meta = META_ENUM[s.get("meta", "NONE")]
        can = s.get("canActivate") or "NULL"
        after = s.get("afterSteps") or "NULL"
        parts.append("  {")
        parts.append(f"    {card},")
        parts.append(f"    {kind},")
        parts.append(f"    ARRAY_COUNT(s{card}Steps),")
        parts.append(f"    s{card}Steps,")
        parts.append(f"    {{ {meta}, 0, 0 }},")
        parts.append(f"    {can},")
        parts.append(f"    {after},")
        parts.append("  },")
    parts.append("};")
    parts.append("")
    return "\n".join(parts)


def generate(manifest_path: Path, out_path: Path, registry_path: Path) -> None:
    data = json.loads(manifest_path.read_text(encoding="utf-8"))
    scripts = data.get("scripts", [])
    if not scripts:
        raise SystemExit("manifest has no scripts")

    table_text = render_scripts_table(scripts, str(manifest_path.relative_to(ROOT)))
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(table_text, encoding="utf-8")
    print(f"wrote {out_path.relative_to(ROOT)} ({len(scripts)} scripts)")

    reg_text = render_registry(manifest_path)
    registry_path.parent.mkdir(parents=True, exist_ok=True)
    registry_path.write_text(reg_text, encoding="utf-8")
    n_rows = reg_text.count("  }, /* row ")
    print(f"wrote {registry_path.relative_to(ROOT)} ({n_rows} effects)")


# Every SK_ op, with a filter on each op that takes one. Rendered in memory only.
SKELETON_SAMPLE_SCRIPT = {
    "cardId": "SKELETON_SAMPLE",
    "kind": "SPELL",
    "steps": [
        {"op": "SK_DRAW", "who": "SELF", "count": 1},
        {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500},
        {"op": "SK_MILL", "who": "BOTH", "count": 2},
        {"op": "SK_DISCARD", "who": "OPP", "count": 1},
        {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1,
         "filter": {"card_kind": "MONSTER", "face_up_only": True, "atk_min": 1500}},
        {"op": "SK_BANISH", "who": "OPP", "zone": "FIELD", "count": 1, "pick": True},
        {"op": "SK_RETURN_TO_HAND", "who": "OPP", "count": "ALL",
         "filter": {"card_kind": "MONSTER", "type": "DRAGON", "level_max": 4}},
        {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 1,
         "filter": {"name_contains": "Dragon", "exclude_self": True}},
        {"op": "SK_SEARCH", "count": 1,
         "filter": {"card_kind": "SPELL_OR_TRAP", "card_id": "DARK_MAGICIAN"}},
        {"op": "SK_ADD_FROM_GY", "count": 1,
         "filter": {"card_kind": "MONSTER", "attribute": "LIGHT", "def_max": 2000}},
        {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1,
         "filter": {"card_kind": "MONSTER", "level_min": 5}},
        {"op": "SK_STAGE", "who": "SELF", "mode": "TEMP", "count": "ALL", "amount": 1,
         "filter": {"card_kind": "MONSTER", "face_up_only": True}},
        {"op": "SK_STAGE", "mode": "SELF_PERM", "amount": -1},
        {"op": "SK_STAGE_PER_COUNT", "who": "SELF", "zone": "GRAVEYARD", "amount": 1,
         "filter": {"card_kind": "MONSTER"}},
    ],
}


def check_skeleton_sample() -> int:
    """Render an in-memory script that uses every SK_ op and a filter; write nothing."""
    text = render_scripts_table([SKELETON_SAMPLE_SCRIPT], "in-memory skeleton sample")
    missing = [c for c in OP_ENUM.values() if c.startswith("EFFECT_SCRIPT_SK_")
               and c not in text]
    if missing:
        raise SystemExit(f"skeleton sample did not render: {missing}")
    for name in SKELETON_SPECS:
        if OP_ENUM[name] not in text:
            raise SystemExit(f"skeleton sample missing op {name}")
    if "sEffectFilters[" not in text or "sEffectFilterName" not in text:
        raise SystemExit("skeleton sample did not emit the filter table")
    print(f"skeleton sample ok ({len(SKELETON_SAMPLE_SCRIPT['steps'])} steps)")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--manifest", type=Path, default=MANIFEST)
    ap.add_argument("--out", type=Path, default=OUT)
    ap.add_argument("--registry-out", type=Path, default=OUT_REGISTRY)
    ap.add_argument("--check-skeleton-sample", action="store_true",
                    help="render an in-memory SK_ sample and exit; writes no files")
    args = ap.parse_args()
    if args.check_skeleton_sample:
        return check_skeleton_sample()
    generate(args.manifest, args.out, args.registry_out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
