#!/usr/bin/env python3
"""Build documentation/custom-card-streamlining.md from the card streamlining data.

Inputs (repo, relative to the repo root):
  documentation/card_streamlining/research.json     per-card research (what the code does today)
  documentation/card_streamlining/suggestions.json  per-card suggested one-effect version
  documentation/card_streamlining/annotations.json  extra notes per card const (object: const -> [text])
  documentation/card_streamlining/findings.md       engine-wide and per-card findings (copied into the report)

Output: documentation/custom-card-streamlining.md (default), or --out PATH.

Standard library only:  python3 tools/build_card_streamlining_report.py
"""
import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DATA_DIR = ROOT / "documentation" / "card_streamlining"
RESEARCH = DATA_DIR / "research.json"
SUGGESTIONS = DATA_DIR / "suggestions.json"
ANNOTATIONS = DATA_DIR / "annotations.json"
FINDINGS = DATA_DIR / "findings.md"
DEFAULT_OUT = ROOT / "documentation" / "custom-card-streamlining.md"

TRIG = {
    "ACTIVATE": "Activate", "IGNITION": "Effect menu", "ON_SUMMON": "On summon",
    "ON_FLIP": "On flip", "CONTINUOUS_STAT": "Continuous (stats)", "CONTINUOUS_RULE": "Continuous (rule)",
    "ON_DESTROY": "When destroyed", "ON_BATTLE_DESTROY": "Battle destruction",
    "ON_DAMAGE_CALC": "Damage calculation", "ON_STANDBY": "Turn start", "ON_END_PHASE": "End Phase",
    "ON_LP_CHANGE": "LP change", "ON_CARD_ACTIVATE": "Responds to activation", "GY_IGNITION": "From GY",
    "OTHER": "Other",
}


def verdict(r, g):
    n = r["effect_count"]
    v = g["verdict"]
    if v == "NO_EFFECT":
        return "No effect (stat card)"
    if v == "TWO_EFFECTS":
        return "Two effects (designer call)"
    if n == 0:
        return "Needs an effect (none works today)"
    if n == 1:
        return "Already one effect" if v in ("KEEP",) else "One effect today — swap suggested" if v == "ADD_EFFECT" else "Already one effect"
    return f"Split ({n} → 1)"


def fmt_filter(f):
    if not f:
        return ""
    parts = []
    for k, v in f.items():
        if v is True:
            parts.append(k)
        elif v not in (None, False, ""):
            parts.append(f"{k}={v}")
    return "{" + ", ".join(parts) + "}" if parts else ""


def fmt_step(st):
    """One step as `ACTION(args)`. Accepts the report's own {"action": ...} steps and the manifest's
    {"op": "SK_..."} steps (the SK_ prefix is dropped)."""
    st = dict(st)
    if "action" in st:
        act = str(st.pop("action"))
    else:
        act = str(st.pop("op", "?"))
        act = act[3:] if act.startswith("SK_") else act
    filt = fmt_filter(st.pop("filter", None))
    st.pop("note", None)
    st.pop("cardId", None)
    args = [f"{k}={v}" for k, v in st.items() if v not in (None, "")]
    if filt:
        args.append(filt)
    return f"`{act}({', '.join(args)})`"


def skeleton_entries(g):
    """The skeleton as a list of entries: {"entries": [...]} holds two (a card with two effects), a
    bare entry is one. Empty when the card has no skeleton."""
    sk = g.get("skeleton")
    if not sk:
        return []
    if "entries" in sk:
        return [e for e in sk["entries"] if isinstance(e, dict)]
    return [sk]


def fmt_entry(e):
    trig = e.get("trigger") or "?"
    out = f"**{trig}**"
    if e.get("stays_on_field"):
        out += " (stays on field)"
    if e.get("opt") is False:
        out += " (no once-per-turn)"
    steps = e.get("steps") or []
    if steps:
        out += " → " + " → ".join(fmt_step(s) for s in steps)
    flags = e.get("rules") or e.get("rule_flags") or []
    if flags:
        out += " flags: " + ", ".join(f"`{x}`" for x in flags)
    return out


def fmt_skeleton(g):
    entries = skeleton_entries(g)
    if not entries:
        return "—"
    return " ; ".join(fmt_entry(e) for e in entries)


BUILDABLE_TRIGGERS = {
    "ACTIVATE", "IGNITION", "PERMANENT", "ON_SUMMON", "ON_DESTROYED", "ON_BATTLE_DESTROYED",
    "ON_STANDBY", "ON_END_PHASE", "ON_OPP_ACTIVATE", "RULE",
}
BUILDABLE_STEPS = {
    "DRAW", "CHANGE_LP", "MILL", "DISCARD", "DESTROY", "RETURN_TO_HAND", "BANISH", "SEARCH",
    "ADD_FROM_GY", "SPECIAL_SUMMON", "STAGE", "STAGE_PER_COUNT", "NEGATE", "BIND", "ADD_COUNTER",
    "REMOVE_COUNTER", "DESTROY_AT_END_PHASE",
}


# RULE flags the engine checks today (the RULE_FLAG_NAMES of tools/generate_effect_scripts.py).
BUILDABLE_RULE_FLAGS = {
    "PIERCING", "CANNOT_ATTACK", "EXTRA_ATTACK", "DIRECT_ATTACK", "CANNOT_BE_DESTROYED_BY_BATTLE",
    "CANNOT_CHANGE_POSITION", "UNTARGETABLE_BY_SPELLS", "NO_TRAPS_ON_YOUR_TURN",
    "IMMUNE_TO_SPELLS", "IMMUNE_TO_OPP_SPELLS",
}


def entry_buildable(e):
    """One entry: an implemented trigger, and either a RULE entry whose flags are all implemented, or
    steps that are all implemented."""
    if e.get("trigger") not in BUILDABLE_TRIGGERS:
        return False
    if e.get("trigger") == "RULE":
        flags = e.get("rules") or e.get("rule_flags") or []
        return bool(flags) and all(f in BUILDABLE_RULE_FLAGS for f in flags)
    steps = e.get("steps") or []
    if not steps:
        return False
    for st in steps:
        if not isinstance(st, dict):
            return False
        if "action" in st:
            act = st["action"]
        elif "op" in st:
            act = str(st["op"])
            act = act[3:] if act.startswith("SK_") else act
        else:
            return False
        if act not in BUILDABLE_STEPS:
            return False
    return True


def buildable_today(g):
    """True when the entry is expressible in v1 with no missing piece and every skeleton entry
    (one, or two under {"entries": [...]}) is buildable (see entry_buildable and BUILDABLE_*)."""
    if not g.get("expressible_in_v1") or g.get("missing"):
        return False
    entries = skeleton_entries(g)
    if not entries:
        return False
    return all(entry_buildable(e) for e in entries)


def esc(s):
    return (s or "").replace("|", "\\|").replace("\n", " ").strip()


def load_records(path, what):
    data = json.loads(path.read_text(encoding="utf-8"))
    if not isinstance(data, list):
        raise SystemExit(f"{path}: {what} must be a JSON array")
    out = {}
    for c in data:
        if c["id"] in out:
            raise SystemExit(f"{path}: duplicate id {c['id']}")
        out[c["id"]] = c
    return out


def build(out_path):
    R = load_records(RESEARCH, "research")
    G = load_records(SUGGESTIONS, "suggestions")
    if set(R) != set(G):
        raise SystemExit("research.json and suggestions.json cover different card ids")
    EXTRA = json.loads(ANNOTATIONS.read_text(encoding="utf-8")) if ANNOTATIONS.exists() else {}
    FINDINGS_TEXT = FINDINGS.read_text(encoding="utf-8") if FINDINGS.exists() else ""

    lines = []
    P = lines.append
    ids = sorted(R)
    counts = {}
    for i in ids:
        key = verdict(R[i], G[i]).split(" (")[0]
        counts[key] = counts.get(key, 0) + 1

    P("# Custom Card Streamlining (IDs 801+)")
    P("")
    P(f"Every custom card past ID 800 that is in the default ROM build (the pre-GX keep list: {len(ids)} cards,")
    P("`CUSTOM_CARD_KEEP_LIST=1`), with what its effects do **in-game today** (read from the C code, not")
    P("the printed text) and a suggestion to cut it down to **one effect** (two where the card needs both) that the effect skeleton system")
    P("([`effect-data-system.md`](effect-data-system.md)) can build without per-card C.")
    P("The keep list rule and the per-card era calls are in [custom-card-keep-list.md](custom-card-keep-list.md).")
    P("")
    P("---")
    P("")
    P("## Index")
    P("")
    P("- [Summary](#summary)")
    P("- [How to read an entry](#how-to-read-an-entry)")
    P("- [Engine-wide findings](#engine-wide-findings)")
    P("- [Cards](#cards)")
    P("")
    P("## Summary")
    P("")
    P("| Verdict | Cards |")
    P("|---|---:|")
    for k, v in sorted(counts.items(), key=lambda kv: -kv[1]):
        P(f"| {k} | {v} |")
    P(f"| **Total** | **{len(ids)}** |")
    P("")
    expr = sum(1 for i in ids if G[i].get("expressible_in_v1"))
    P(f"Suggested one-effect versions that the v1 skeleton vocabulary can express as written: **{expr} / {len(ids)}**.")
    buildable = sum(1 for i in ids if buildable_today(G[i]))
    P(f"Buildable today with implemented triggers and steps only: **{buildable} / {len(ids)}**.")
    P("Cards outside these counts need a vocabulary addition (named in each entry's *missing* line) or a bespoke escape hatch.")
    P("")
    P(FINDINGS_TEXT)
    P("")
    P("## How to read an entry")
    P("")
    P("- **In-game now** — every distinct effect the code runs today, with its trigger. Summon procedures (Fusion")
    P("  materials, *cannot be Normal Summoned*) are listed separately and are not counted as effects.")
    P("- **Differs from print** — printed text the code does not do, or does differently.")
    P("- **Suggestion** — the one effect to keep, its new card text, and the skeleton it maps to")
    P("  (trigger → steps). *v1* means the current vocabulary can express it; otherwise *missing* says what is needed.")
    P("- **Two effects** — the designer chose to keep both; the skeleton allows at most two entries per card.")
    P("- **Dropped** — effects removed by the split; **Spin-off** — a dropped effect worth giving to another card.")
    P("- Numbers: the engine moves ATK/DEF in **stages of 500**, so odd values are rounded (noted per card).")
    P("")
    P("## Cards")
    P("")
    for i in ids:
        r, g = R[i], G[i]
        P(f"### {i} — {r['name']}")
        P("")
        P(f"`{r['const']}` · {r['card_kind']} · **{verdict(r, g)}**")
        P("")
        if r.get("summon_procedure"):
            P(f"- **Summon procedure:** {esc(r['summon_procedure'])}")
        effs = r.get("implemented_effects") or []
        if effs:
            P(f"- **In-game now ({len(effs)}):**")
            for e in effs:
                opt = " *(once per turn)*" if e.get("once_per_turn") else ""
                cc = f" — *{esc(e['conditions_costs'])}*" if e.get("conditions_costs") else ""
                P(f"  {e['n']}. [{TRIG.get(e['trigger'], e['trigger'])}] {esc(e['summary'])}{opt}{cc}")
        else:
            P("- **In-game now:** nothing (no reachable effect code).")
        for note in EXTRA.get(r["const"], []):
            P(f"  - Note: {esc(note)}")
        diffs = r.get("not_implemented_or_differs") or []
        if diffs:
            P("- **Differs from print:**")
            for d in diffs[:4]:
                P(f"  - {esc(d)}")
            if len(diffs) > 4:
                P(f"  - …and {len(diffs) - 4} more (see research data).")
        P(f"- **Suggestion:** {esc(g.get('keep'))}")
        P(f"  - New text: “{esc(g.get('new_text'))}”")
        P(f"  - Skeleton: {fmt_skeleton(g)} — {'v1' if g.get('expressible_in_v1') else 'missing: ' + esc(g.get('missing'))}")
        if g.get("dropped"):
            P("  - Dropped: " + "; ".join(esc(x) for x in g["dropped"]))
        if g.get("spin_off"):
            P(f"  - Spin-off: {esc(g['spin_off'])}")
        if g.get("rationale"):
            P(f"  - Why: {esc(g['rationale'])}")
        if g.get("notes"):
            P(f"  - Notes: {esc(g['notes'])}")
        P("")

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("wrote", out_path, len(lines), "lines")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", type=Path, default=DEFAULT_OUT, help="output markdown (default: %(default)s)")
    args = ap.parse_args()
    build(args.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
