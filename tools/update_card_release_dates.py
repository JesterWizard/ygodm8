#!/usr/bin/env python3
"""Refresh tools/card_release_dates.json from the YGOPRODeck card database.

Each custom card gets the date of its first English (TCG) print, or null when it
never had one (anime, manga and video game cards). The "launch" card set is every
custom card dated on or before launch_cutoff.
"""

from __future__ import annotations

import json
import re
import urllib.request

from card_manifest import CUSTOM_CARD_START_CONST, ROOT

MANIFEST = ROOT / "tools/card_data_manifest.json"
OUT = ROOT / "tools/card_release_dates.json"
API = "https://db.ygoprodeck.com/api/v7/cardinfo.php?misc=yes"

# North American release of Yu-Gi-Oh! Reshef of Destruction (the AY8E ROM).
DEFAULT_CUTOFF = "2004-06-29"

# Manifest spellings that differ from the database name.
ALIASES = {
    "Deck Destruction Virus": "Deck Devastation Virus",
    "Shield And Sword": "Shield & Sword",
    "Obnoxious Celtic Guardian": "Obnoxious Celtic Guard",
    "Seal of Orichalcos": "The Seal of Orichalcos",
    "Moister Creature": "Moisture Creature",
    "Just Deserts": "Just Desserts",
    "Man-Thro-Thro": "Man-Thro' Tro'",
    "The Splendid Venus": "Splendid Venus",
}


def normalize(name: str) -> str:
    return re.sub(r"[^a-z0-9]", "", name.lower())


def main() -> None:
    request = urllib.request.Request(API, headers={"User-Agent": "card-release-dates"})
    with urllib.request.urlopen(request) as response:
        database = json.load(response)["data"]

    dates: dict[str, str | None] = {}
    for card in database:
        misc = (card.get("misc_info") or [{}])[0]
        dates[normalize(card["name"])] = misc.get("tcg_date")

    cards = json.loads(MANIFEST.read_text(encoding="utf-8"))["cards"]
    start = next(i for i, c in enumerate(cards) if c["card_const"] == CUSTOM_CARD_START_CONST)
    cutoff = DEFAULT_CUTOFF
    if OUT.exists():
        cutoff = json.loads(OUT.read_text(encoding="utf-8"))["launch_cutoff"]

    rows = {}
    for card in cards[start:]:
        name = ALIASES.get(card["card_name"], card["card_name"])
        rows[card["card_const"]] = dates.get(normalize(name))

    OUT.write_text(
        json.dumps({"launch_cutoff": cutoff, "tcg_dates": rows}, indent=1) + "\n",
        encoding="utf-8",
    )
    launch = sum(1 for date in rows.values() if date and date <= cutoff)
    print(f"{OUT.name}: {len(rows)} custom cards, {launch} released by {cutoff}")


if __name__ == "__main__":
    main()
