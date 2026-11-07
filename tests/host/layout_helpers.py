"""Shared lookups for host tests that must not pin totals or end-relative positions.

Layouts, tally rows, registry rows and manifest scripts keep growing as cards are
converted and debug layouts are appended. Tests use these helpers to find an entry by
its symbol / cardId and to derive expected totals from the file itself, so appending a
row does not break them. Negative indexes and literal totals are deliberately absent.
"""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SCRIPTS_MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"

_LAYOUT_SYMBOL_RE = re.compile(r"MECHANICS_TUTORIAL_ENTRY\((\w+),")
_TALLY_ROW_RE = re.compile(r"^\| `[^`]+` \| `", re.M)
_TALLY_TOTAL_RE = re.compile(r"^- `(\d+)` effects$", re.M)


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def mechanics_table_text() -> str:
    return read_text(MECH_TABLE)


def mechanics_symbols(text: str | None = None) -> list[str]:
    """Layout symbols (first argument of MECHANICS_TUTORIAL_ENTRY) in table order."""
    return _LAYOUT_SYMBOL_RE.findall(mechanics_table_text() if text is None else text)


def layout_index(symbol: str, symbols: list[str]) -> int:
    """Position of a layout symbol in a table-ordered list; fails with a clear message if absent."""
    matches = [i for i, name in enumerate(symbols) if name == symbol]
    if len(matches) != 1:
        raise AssertionError(f"{symbol} appears {len(matches)} times in the mechanics table")
    return matches[0]


def layout_number(symbol: str, symbols: list[str]) -> int:
    """The --layout number of a layout: its table index + 1 (appending never renumbers)."""
    return layout_index(symbol, symbols) + 1


def symbols_from(symbols: list[str], anchor: str, count: int) -> list[str]:
    """The `count` entries starting at `anchor` (inclusive), in table order."""
    start = layout_index(anchor, symbols)
    return symbols[start:start + count]


def entries_between(symbols: list[str], first: str, last: str) -> list[str]:
    """Entries from `first` to `last` inclusive, in table order."""
    start = layout_index(first, symbols)
    end = layout_index(last, symbols)
    if end < start:
        raise AssertionError(f"{last} is declared before {first}")
    return symbols[start:end + 1]


def assert_in_order(sequence, expected) -> None:
    """Each expected item is present in `sequence` exactly once, and they appear in the given order."""
    positions = []
    for item in expected:
        found = [i for i, x in enumerate(sequence) if x == item]
        if len(found) != 1:
            raise AssertionError(f"{item} appears {len(found)} times, expected once")
        positions.append(found[0])
    if positions != sorted(positions):
        raise AssertionError(f"expected order {list(expected)} not found in sequence")


def script_index(scripts: list[dict], card_id: str, trigger: str | None = None) -> int:
    """Index of the single manifest script for a cardId (and trigger, when given)."""
    matches = [i for i, s in enumerate(scripts)
               if s.get("cardId") == card_id and (trigger is None or s.get("trigger") == trigger)]
    if len(matches) != 1:
        raise AssertionError(f"{card_id} {trigger or ''} matches {len(matches)} manifest scripts, expected one")
    return matches[0]


def tally_rows(text: str | None = None) -> list[str]:
    """Data rows of card_effect_tally.md (the `| `category` | `Card` | `file` |` lines)."""
    body = read_text(TALLY_MD) if text is None else text
    return [line for line in body.splitlines() if _TALLY_ROW_RE.match(line)]


def tally_stated_total(text: str | None = None) -> int:
    """The number in the `- `N` effects` line of card_effect_tally.md."""
    body = read_text(TALLY_MD) if text is None else text
    matches = _TALLY_TOTAL_RE.findall(body)
    if len(matches) != 1:
        raise AssertionError(f"expected one total line in the tally, found {len(matches)}")
    return int(matches[0])


def define_value(text: str, name: str) -> int:
    m = re.search(rf"#define {re.escape(name)} (\d+)", text)
    if m is None:
        raise AssertionError(f"#define {name} missing")
    return int(m.group(1))


def registry_rows(text: str) -> list[str]:
    """First token of every sEffectRegistry row (rows open with a line `  {`)."""
    lines = text.splitlines()
    tokens = []
    start = text.index("sEffectRegistry[EFFECT_REGISTRY_COUNT]")
    prefix_lines = text[:start].count("\n")
    for i in range(prefix_lines + 1, len(lines)):
        if lines[i] == "  {":
            tokens.append(lines[i + 1].strip().rstrip(","))
        elif lines[i].startswith("};"):
            break
    return tokens


def registry_rows_fields(text: str) -> list[list[str]]:
    """Each sEffectRegistry row as its field lines in order: 0 cardId, 3 event code, 5 flags, 6 condition."""
    start = text.index("sEffectRegistry[EFFECT_REGISTRY_COUNT]")
    rows: list[list[str]] = []
    current = None
    for line in text[start:].splitlines()[1:]:
        if line == "  {":
            current = []
        elif line.startswith("  }") and current is not None:
            rows.append(current)
            current = None
        elif line.startswith("};"):
            break
        elif current is not None:
            current.append(line.strip().rstrip(","))
    return rows


def rule_rows(text: str) -> list[str]:
    """Rows of sEffectRuleRows, excluding the CARD_NONE placeholder the generator emits for an empty table."""
    start = text.index("sEffectRuleRows[]")
    body_end = text.index("};", start)
    body = text[start:body_end]
    return [line for line in body.splitlines() if re.match(r"^\s*\{ (?!CARD_NONE,)\w+,", line)]


_FILTER_ROW_LINE_RE = re.compile(r"^\s*\{ (.*) \}, /\* (\d+) \*/\s*$")


def filter_rows(table_text: str) -> dict:
    """The sEffectFilters rows of a generated table: index (from the /* N */ comment) -> the row's 15 fields as text.
    Fields: 0 cardKind, 1 flags, 2 type, 3 attribute, 4 color, 5 levelMin, 6 levelMax, 7 atkMin, 8 atkMax, 9 defMin,
    10 defMax, 11 cardId, 12 typeMask, 13 idSet, 14 nameContains (a sEffectFilterName<N> symbol or NULL)."""
    start = table_text.index("static const struct EffectFilter sEffectFilters[")
    block = table_text[start:table_text.index("\n};", start)]
    rows = {}
    for line in block.split("\n"):
        match = _FILTER_ROW_LINE_RE.match(line)
        if match:
            rows[int(match.group(2))] = [field.strip() for field in match.group(1).split(", ")]
    return rows


def filter_name(table_text: str, row: list) -> str | None:
    """The nameContains string of a filter row (None when the row has no name)."""
    symbol = row[14]
    if symbol == "NULL":
        return None
    match = re.search(r'static const char %s\[\][^=]*= "([^"]*)";' % re.escape(symbol), table_text)
    if match is None:
        raise AssertionError(f"no string for {symbol}")
    return match.group(1)


def step_filter_index(table_text: str, prefix: str, block: str | None = None) -> int:
    """The filter index of the single generated step whose text starts with `prefix` (everything up to the filter column).
    The step's last column is its filter index; prefix must end just before it. With `block` (a steps symbol such as
    "sMILUS_RADIANTSteps"), only that EffectScriptStep array is searched, for prefixes shared by several cards."""
    if block is not None:
        start = table_text.index(f"static const struct EffectScriptStep {block}[]")
        table_text = table_text[start:table_text.index("};", start)]
    hits = [line.strip() for line in table_text.split("\n") if line.strip().startswith(prefix)]
    if len(hits) != 1:
        raise AssertionError(f"{len(hits)} steps start with {prefix!r}, expected one")
    return int(hits[0][len(prefix):].split()[0])
