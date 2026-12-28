# Headless Screenshot Harness

---

## Index

- [Introduction](#introduction)
- [Install](#install)
- [How the boot hook works](#how-the-boot-hook-works)
- [Adding a screenshot layout](#adding-a-screenshot-layout)
- [Script format](#script-format)
- [Example command](#example-command)
- [Layouts](#layouts)
- [Input tips](#input-tips)
- [Code locations](#code-locations)
- [TODO](#todo)
- [Limitations & bugs](#limitations--bugs)

## Introduction

The harness takes a screenshot of a chosen duel board without a window or a player. `tools/emu_shot` is a small C runner on top of **libmgba**. `tools/emu_shot.py` patches a copy of `ygodm8.gba` so it boots straight into a duel, runs a key script, and writes PNGs.

It exists so a change to a duel board, card, or effect can be checked by looking at the frame, not only by the host tests.

## Install

- Build the ROM first (`make -j8`). The Python wrapper reads `ygodm8.elf` and copies `ygodm8.gba`.
- Install libmgba headers and library: `sudo apt install libmgba-dev` (libmgba 0.10 was used).
- Build the runner: `make emu-shot` from the repo root (not part of `make all`). The Python wrapper also rebuilds it when needed.
- The wrapper needs `arm-none-eabi-nm`, a host `cc`, and Pillow (`PIL`).

## How the boot hook works

`RuntimeConfig` has two fields for this (see `configs/runtime.h`):

| Field | Meaning |
|-------|---------|
| `skip_to_duel` | `TRUE` skips the boot screens and title, starts a new game in memory, and enters a duel. |
| `skip_to_duel_layout` | `0` = normal duel vs `skip_to_duel_opponent_id`. `N` = start mechanics table entry `N-1` as a fixed board (`MechanicsTutorial_RunAtIndex`). |

The branch is in `CopyrightScreensMain__Replacement` (`src_custom/copyright_screens_hooks.c`). The shipped ROM has both fields off (`skip_to_duel = FALSE`, `skip_to_duel_layout = 0`).

`--layout N` in the wrapper writes `skip_to_duel_layout = N` into the copy, so the number is one more than the table index. Print the table with `grep -n MECHANICS_TUTORIAL_ENTRY src_custom/debug/debug_menu_mechanics_table.inc`; the first entry is `--layout 1`.

## Adding a screenshot layout

1. Add a `struct TimedDuelLayout` to `src_custom/debug/debug_menu_screenshot_layouts.c` using the `TD_*` macros. Board rows are opponent backrow, opponent monsters, player monsters, player backrow. `hands[0]` is the player hand.
2. Declare it in `include/debug_menu_screenshot_layouts.h`.
3. Add a title string to `src_custom/debug/debug_menu_mechanics_scripts.inc`.
4. Append a `MECHANICS_TUTORIAL_ENTRY(...)` line to `src_custom/debug/debug_menu_mechanics_table.inc`. Use `NULL` for intro and outro (no textbox) and `CARD_NONE` for `winOnSummonCardId`.
5. Rebuild with `make -j8`, then run the wrapper with `--layout N`, where `N` is the new entry's table index plus one.

Screenshot layouts also show up in the in-game Mechanics list of the debug menu.

## Script format

One command per line. Text after `#` and blank lines are ignored. The whole script is parsed before the ROM runs. Keys are `A B SELECT START RIGHT LEFT UP DOWN R L` (case-insensitive).

| Command | Meaning |
|---------|---------|
| `wait N` | Run N frames with no keys held. |
| `press KEY [hold=4] [after=12]` | Hold KEY for `hold` frames, then run `after` idle frames. |
| `hold KEY[+KEY] N` | Hold the key combination for N frames. |
| `shot NAME` | Write `<out>/NAME.ppm` for the current frame (letters, digits, `_`, `-`). |
| `repeat N KEY [hold=] [after=]` | Press KEY N times with the same timing as `press`. |

Frame counts start at reset. With the smoke layout the board is up by frame 300, and `press A` (4 held frames + 12 idle) takes the count from 600 to 616.

## Example command

```sh
make emu-shot
python3 tools/emu_shot.py --layout 3 --script tools/emu_shot/examples/smoke.txt --out /tmp/shots
```

`--layout 3` is the `SHOT_SMOKE` board (table entry index 2). The output directory gets `duel_start.png` and `after_press_a.png`.

To run the runner by hand, `tools/emu_shot/emu_shot <rom> <script> <outdir>` takes a ROM that already has the boot hook patched in. Exit status is 0 on success, 2 on a script or usage error, and 1 on I/O or core errors.

Other options of `tools/emu_shot.py`: `--opponent ID|DUELIST_*`, `--deck-card CARD`, `--hand CARD,...` (max 5). `--rom` and `--elf` change the input files.

## Layouts

`--layout N` is the table index plus one (see [How the boot hook works](#how-the-boot-hook-works)). Layouts 1 and 2 are the
mechanics tutorials (Boss Cut-Ins, Type Elements), not screenshot boards. Layouts 3 to 49 are the 47 screenshot boards in
[`debug_menu_screenshot_layouts.c`](../src_custom/debug/debug_menu_screenshot_layouts.c). Each one is also listed in the
in-game Mechanics menu under its title.

The "Shows" column is the board and the result the layout comment expects. Those are the expected results from the code
comments; they are not checked on every run.

| Layout | Title | Shows |
|---|---|---|
| 3 | Screenshot smoke | Player Gravekeeper's Guard (ATK) against opponent Kuriboh (ATK), 8000 LP each. The example command uses this layout |
| 4 | Shining Dragon | Blue-Eyes Shining Dragon face-up; Dragons and a non-Dragon in the GY. The stage overlay reads 4000 / 3500 with no input |
| 5 | Spear Dragon | Spear Dragon attacks a Defense Position Kuriboh; piercing damage to the opponent |
| 6 | Kaiser Glider | Kaiser Glider attacks Blue-Eyes White Dragon and is destroyed; the on-destroy target cursor opens over both sides |
| 7 | Mefist | Mefist attacks a Defense Position Kuriboh; piercing damage (opponent LP 6400) |
| 8 | Airknight | Airknight Parshath attacks a Defense Position Kuriboh; piercing damage (opponent LP 6300) |
| 9 | Mataza | Mataza's first attack destroys Kuriboh; the second attack is direct (opponent LP 5700) |
| 10 | Goblin King | Goblin King with one opposing Fiend; the stat overlay reads 1000 / 1000 with no input |
| 11 | Granadora | Blue-Eyes White Dragon destroys Granadora; the opponent also takes 2000 from Granadora's on-destroy |
| 12 | Gyaku-Gire Panda | Gyaku-Gire Panda attacks a Defense Position Kuriboh; piercing damage (opponent LP 7400) |
| 13 | Black Luster Soldier | Black Luster Soldier's effect banishes the opponent's Blue-Eyes; Kuriboh stays |
| 14 | Silent Swordsman LV7 | LV7 on the opponent's side negates the player's Pot of Greed and destroys it, so no draw |
| 15 | Attack Guidance Armor | Blue-Eyes attacks a Set Armor; the Armor flips and destroys Blue-Eyes, so no battle |
| 16 | Robbin' Goblin | Gravekeeper's Guard attacks directly; Robbin' Goblin flips and stays; the opponent discards Kuriboh |
| 17 | Des Counterblow | Gravekeeper's Guard attacks directly; the opponent takes 1000; Des Counterblow flips and destroys the Guard |
| 18 | Damage Polarizer | Pot of Greed is negated and destroyed by a Set Damage Polarizer; each player draws 1 |
| 19 | Raigeki Break | Raigeki Break flips at the start of the AI's turn; Kuriboh is discarded and the picked Dark Magician is destroyed |
| 20 | Dark Dust Spirit | Dark Dust Spirit is Normal Summoned by tributing Gravekeeper's Guard; its On-Summon destroys the other face-up monsters |
| 21 | Royal Magical Library | Three Normal Spells each place a Spell Counter on the Library; its effect removes 3 counters and draws 1 |
| 22 | Silent Swordsman LV5 | LV5 alone on the field; the first Standby Phase summons LV7 from the Deck. Code-derived, not checked on the emulator |
| 23 | Theinen the Great Sphinx | Theinen summoned by tributing three monsters; 500 LP is paid and it gains 3000 ATK and DEF |
| 24 | Ryu-Kishin Clown | The Clown's On-Summon pick turns the opponent's Blue-Eyes White Dragon to Defense Position |
| 25 | Ojama Trio | A Set Trio's trap places three Ojama tokens (Moon Token stand-ins) on the opponent's side |
| 26 | Horus the Black Flame Dragon LV6 | Horus LV6 destroys Baby Dragon in battle; Horus LV8 is Special Summoned from the Deck |
| 27 | Ring of Destruction | A Set Ring triggers at the start of the AI's turn and destroys Blue-Eyes; both players drop to 5000 LP |
| 28 | Limiter Removal | Two face-up Normal Machines have double ATK until the End Phase (Cyber Falcon 2800, Mechanical Spider 800) |
| 29 | Gravity Bind | Gravity Bind's grant stops Blue-Eyes (Level 8) from attacking; the attack is refused. Kuriboh (Level 1) is not affected |
| 30 | Mirror Wall | Blue-Eyes attacks at half ATK (1500) into Baby Dragon; 300 battle damage to the player |
| 31 | Paladin of White Dragon | Paladin's attack trigger destroys the face-down Baby Dragon before damage; no battle damage |
| 32 | White-Horned Dragon | Tributing Baby Dragon summons White-Horned Dragon; its On-Summon banishes 3 Spells and gives +1500 ATK and DEF |
| 33 | Wild Nature's Release | Prevent Rat shows ATK 2500 (500 + DEF 2000) until the End Phase |
| 34 | Tornado Bird | A Set Tornado Bird flips and returns two Spell or Trap cards to their owners' hands, then attacks for 1100 |
| 35 | Mystical Space Typhoon vs Solemn Judgment | Solemn Judgment negates Mystical Space Typhoon and destroys it in the player's Spell zone; Mirror Wall stays face-up |
| 36 | Kaibaman | Kaibaman's effect tributes itself and Special Summons Blue-Eyes White Dragon from the hand |
| 37 | Dragon's Mirror | Dragon's Mirror in the hand; two Blue-Eyes White Dragons face-up and one in the GY. Activating it and picking Blue-Eyes Ultimate Dragon banishes the three materials and Fusion Summons it (the Extra Deck must hold it) |
| 38 | Gladiator Beast's Battle Gladius | Battle Gladius in the hand; Gladiator Beast Andal (ATK 1900) face-up on the player's side, Kuriboh (ATK 300) on the opponent's. Activating it and picking Andal gives Andal 500 ATK and DEF (2400 / 2000) |
| 39 | Icarus Attack | Icarus Attack Set in the player's backrow; Harpie Lady (the one Winged Beast) face-up on the player's side; Kuriboh and Gravekeeper's Guard face-up on the opponent's side. Activating it tributes Harpie Lady, then destroys the two picked cards |
| 40 | Icarus Attack (AI) | Icarus Attack Set in the opponent's backrow; Harpie Lady (the one Winged Beast) face-up on the opponent's side; Kuriboh and Gravekeeper's Guard face-up on the player's side. Input: A (banner), B, DOWN, A (turn end), then A about every 80 frames through the AI's turn. The AI activates Icarus Attack: tributes Harpie Lady, then destroys Kuriboh and Gravekeeper's Guard |
| 41 | Surface | Surface in the hand; Monsturtle (Level 3 Aqua, DEF 1000) in the player's Graveyard. Activating Surface Special Summons Monsturtle face-up in Defense Position from the Graveyard |
| 42 | Photon Generator Unit | Photon Generator Unit face-down in the hand; two face-up Cyber Dragons in the player's monster row; Cyber Laser Dragon on top of the Deck. Activating it tributes both Cyber Dragons and Special Summons Cyber Laser Dragon from the Deck |
| 43 | Mirror Force (AI) | Mirror Force Set in the player's backrow; the AI has Summoned Skull (ATK 2500) and Gaia the Fierce Knight (ATK 2300) face-up in Attack Position and Mystical Elf (DEF 2000) face-up in Defense Position, and the player has no monster, so the AI's attacks are direct. The AI attacks, Mirror Force is activated, destroys the two Attack Position monsters and negates the attack; Mystical Elf stays and both players stay at 8000 LP |
| 44 | Book of Moon | Book of Moon face-down in the hand; the opponent's Man-Eater Bug (ATK 450) face-up in Attack Position in the opponent's monster row, nothing on the player's side. Activating Book of Moon and picking the Man-Eater Bug turns it face-down in Defense Position (the card back shows) and Book of Moon leaves the Spell zone. Input: A (banner), A (place in the Spell zone), A (activate), then A three times while the popup shows, until the cursor is on Man-Eater Bug, then A to pick it |
| 45 | Fire Princess | Fire Princess face-up in Attack Position in the player's monster row; Dark Room of Nightmare face-up in the player's backrow (board row 3, col 0); Red Medicine in the player's hand. The opponent has no monster. Input: A (banner), A on Red Medicine in the hand, then A to activate it. Expect the player's LP 8000 to 8500 (Red Medicine), the opponent's LP 8000 to 7500 (Fire Princess, 500 damage), then 7200 (Dark Room answers the effect damage with 300; Dark Room does not answer its own damage). Final LP 8500 / 7200 |
| 46 | Invader of the Throne | Invader of the Throne Set face-down in Defense Position in the player's monster row, with Book of Taiyou in the player's hand. The opponent has Summoned Skull (ATK 2500) face-up in Attack Position. Activating Book of Taiyou turns Invader face-up (its FLIP effect fires), and the FLIP pick takes Summoned Skull: the two swap sides. Input: A (banner), A (place Book of Taiyou in the Spell zone), A (activate), A (close the popup), A (pick Invader), A (pick Summoned Skull) |
| 47 | Fenrir | Fenrir face-up in Attack Position in the player's monster row (ATK 1400); the opponent's Kuriboh (ATK 300) face-up in Attack Position. Both hands empty. Input: A (banner), UP UP, A on Fenrir, A (Attack), A on Kuriboh (Fenrir destroys it; the opponent's next Draw Phase is skipped), then B, DOWN, A (turn end) and A through the AI's turn. Expect the opponent at 6900 LP and no Draw Phase draw for the AI on its turn |
| 48 | Darklord Marie | Darklord Marie in the player's Graveyard under Kuriboh (not the top card); both boards empty. The layout starts on the player's turn, so its Standby runs at once: "Darklord Marie was activated", the player goes 8000 to 8200. Input: wait 900, A (banner), A through the two popups, B, DOWN, A (turn end), A through the AI's turn, then A through the popups of the next player Standby, which heals 200 again. The AI's own turn can change the player's LP (it is not Marie) |
| 49 | Destiny HERO - Malicious | Malicious in the player's Graveyard (the only card there) and a second Malicious as the Deck top (playerDeckTop); both boards and hands empty. The layout starts on the player's turn. Input: wait 900, A (banner), B, DOWN x3 (the B menu starts on DETAILS; three DOWNs reach the player's GRAVEYARD), A (open the viewer), A (on the Malicious: GY_IGNITION). Expect: "Destiny HERO - Malicious was activated", the Graveyard Malicious banished, a Malicious Special Summoned from the Deck (the player's Deck goes 35 to 34 in the B menu) |

## Input tips

These are the key sequences the layouts were captured with. Frame counts depend on the boot path, so re-check a `wait` if
the first frame is wrong.

- **Duel start:** `wait 900`, then `press A` dismisses the turn banner. The cursor starts on the hand row.
- **Rows:** `UP UP` moves to the player's monster row.
- **Monster menu:** `Attack` | `Tribute` / `Defend` | `Effect`. The Effect entry is `RIGHT`, `DOWN`, `A`.
- **Tribute Summon:** `Tribute` on each fodder monster (`A`, `RIGHT`, `A`), then `A` on the hand card. Tributes by level:
  Level 5 and 6 need 1, Level 7 and 8 need 2, Level 9 and up need 3.
- **Turn end:** `B`, `DOWN`, `A`.
- **Opponent's popups:** avoid an opponent whose effects show a popup at duel start; the popup stays in the frame.
- **Mirror:** the opponent's row is mirrored on screen.

## Code locations

| Feature | Location | Description |
|---------|----------|-------------|
| Boot branch | `CopyrightScreensMain__Replacement` in `src_custom/copyright_screens_hooks.c` | `skip_to_duel` path; calls `MechanicsTutorial_RunAtIndex` when `skip_to_duel_layout` is set. |
| Runtime fields | `RuntimeConfig` in `configs/runtime.h`, defaults in `configs/runtime.c` | `skip_to_duel_layout` is the last field. A size check keeps it inside `gRuntimeConfigEwram` (0x60 bytes). |
| Layout entries | `src_custom/debug/debug_menu_screenshot_layouts.c` | Screenshot boards (`sScreenshotLayout_*`). |
| Registry | `src_custom/debug/debug_menu_mechanics_table.inc` | One `MECHANICS_TUTORIAL_ENTRY` per layout. |
| Runner | `tools/emu_shot/emu_shot.c` | libmgba frame loop, key script, PPM output. |
| Wrapper | `tools/emu_shot.py` | Patches a ROM copy using offsets from `ygodm8.elf` and a host `offsetof` probe, runs the runner, converts PPM to PNG. |
| Build | `tools/emu_shot/Makefile`, `emu-shot` in top-level `Makefile` | Not part of `make all`. |

## TODO

- Let the wrapper take a layout name instead of a number.

## Limitations & bugs

- `--opponent` and `--hand` are overridden for `--layout N >= 1`, because a layout entry sets its own opponent and opening hand. `--deck-card` is written into the ROM copy, but its effect on layouts was not checked.
- In the SHOT_SMOKE frames, the player's Gravekeeper's Guard shows in the top monster row. The opponent's Kuriboh (`board[1][0]`, confirmed in EWRAM) does not appear in that frame. The opponent's rows are drawn: the duel view scrolls, and it shows the player's half while the cursor is on the player's rows. UP scrolls to the opponent's rows, and the opponent's row is mirrored on screen.
- Frame counts depend on boot timing. Re-check the frame count if the boot path changes.
- The turn banner shows a blank duelist name on the skip path, because the name is not set there.
- `--hand` takes at most 5 cards and only takes effect on a plain duel (`--layout 0`).
