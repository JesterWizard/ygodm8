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
}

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


def step_args(step: dict) -> tuple[str, str, str, str]:
    a0 = step.get("a0", 0)
    a1 = step.get("a1", 0)
    a2 = step.get("a2", 0)
    s0 = step.get("s0", 0)
    a0_s = str(a0) if not isinstance(a0, bool) else bool_c(a0)
    a1_s = str(a1) if not isinstance(a1, bool) else bool_c(a1)
    a2_s = bool_c(a2) if isinstance(a2, bool) else str(a2)
    return a0_s, a1_s, a2_s, str(s0)


def emit_steps(card_id: str, steps: list[dict]) -> str:
    lines = [
        f"static const struct EffectScriptStep s{card_id}Steps[] "
        f"__attribute__((section(\".text\"))) = {{"
    ]
    for step in steps:
        op = step["op"]
        if op not in OP_ENUM:
            raise SystemExit(f"unknown op {op!r} for {card_id}")
        a0, a1, a2, s0 = step_args(step)
        lines.append(f"  {{ {OP_ENUM[op]}, {a0}, {a1}, {a2}, {s0} }},")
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


def generate(manifest_path: Path, out_path: Path, registry_path: Path) -> None:
    data = json.loads(manifest_path.read_text(encoding="utf-8"))
    scripts = data.get("scripts", [])
    if not scripts:
        raise SystemExit("manifest has no scripts")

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

    parts: list[str] = [
        "/* AUTO-GENERATED by tools/generate_effect_scripts.py — do not edit. */",
        f"/* Source: {manifest_path.relative_to(ROOT)} */",
        "",
    ]
    if decls:
        parts.extend(decls)
        parts.append("")

    for s in scripts:
        parts.append(emit_steps(s["cardId"], s["steps"]))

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

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(parts), encoding="utf-8")
    print(f"wrote {out_path.relative_to(ROOT)} ({len(scripts)} scripts)")

    reg_text = render_registry(manifest_path)
    registry_path.parent.mkdir(parents=True, exist_ok=True)
    registry_path.write_text(reg_text, encoding="utf-8")
    n_rows = reg_text.count("  }, /* row ")
    print(f"wrote {registry_path.relative_to(ROOT)} ({n_rows} effects)")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--manifest", type=Path, default=MANIFEST)
    ap.add_argument("--out", type=Path, default=OUT)
    ap.add_argument("--registry-out", type=Path, default=OUT_REGISTRY)
    args = ap.parse_args()
    generate(args.manifest, args.out, args.registry_out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
