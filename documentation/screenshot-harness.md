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

The harness takes a screenshot of a chosen duel board without a window or a player. `tools/emu_shot` is a small C runner on top of **libmgba**. `tools/emu_shot.py` patches a copy of `ygodm8_mods.gba` so it boots straight into a duel, runs a key script, and writes PNGs.

It exists so a change to a duel board, card, or effect can be checked by looking at the frame, not only by the host tests.

## Install

- Build the mods ROM first (`make -j4 MODS=1`). The Python wrapper reads `ygodm8_mods.elf` and copies `ygodm8_mods.gba`.
- Install libmgba headers and library: `sudo apt install libmgba-dev` (libmgba 0.10 was used).
- Build the runner: `make emu-shot` from the repo root (not part of `make all`). The Python wrapper also rebuilds it when needed.
- The wrapper needs `arm-none-eabi-nm`, a host `cc`, and Pillow (`PIL`).

## How the boot hook works

`struct EmuShotConfig` (`include/emu_shot_config.h`, ROM copy in
`src/mods/emu_shot_config.c`) has the fields the wrapper patches:

| Field | Meaning |
|-------|---------|
| `enabled` | Boots into a duel at power on, whatever the Skip to Duel setting says. |
| `layout` | `0` = plain duel vs `opponent`. `N` = emu shot board `N` (see Layouts). |
| `opponent` | Duelist id for a plain duel; `0` keeps the Skip to Duel opponent. |
| `deckCard` | If nonzero, the player's deck is 40 copies of this card. |
| `hand[5]` | Opening hand cards for a plain duel; `CARD_NONE` keeps the dealt card. |
| `suppressInstantWin` | START does not win the duel (the wrapper always sets this). |

The branch is in `TrySkipToDuel` (`src/mods/skip_to_duel.c`), called at the
top of `CopyrightScreensMain`. With `layout` set it runs
`RunTutorial(layout)`; the wrapper writes the absolute tutorial index
(built-in tutorials first, then the emu shot boards). The shipped ROM
has the config all zero, so the game boots normally.

## Adding a screenshot layout

1. Add a `struct PuzzleLayout` to `src/mods/puzzle_duel_data.inc` using the
   `ATK`/`DEF`/`SET`/`HAND`/`STAGE` macros. Board rows are opponent backrow,
   opponent monsters, player monsters, player backrow. `hands[0]` is the
   player hand. Use retail cards only for emu shot boards.
2. Append a `{"Title", &layout, DUELIST_TRISTAN_092, firstTurn, CARD_NONE,
   sEmuShotNoLines, sEmuShotNoLines}` entry to `sTutorials` in the emu shot
   section. `firstTurn` is the tutorial counter the board starts on (2 in
   nearly all boards).
3. Rebuild with `make -j4 MODS=1`, then run the wrapper with `--layout N`,
   where `N` is the board's position in the emu shot section (1-based).

Emu shot boards also show up in the in-game Tutorials list of the debug menu.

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
python3 tools/emu_shot.py --layout 1 --script tools/emu_shot/examples/smoke.txt --out /tmp/shots
```

`--layout 1` is the first emu shot board. The output directory gets `duel_start.png` and `after_press_a.png`.

To run the runner by hand, `tools/emu_shot/emu_shot <rom> <script> <outdir>` takes a ROM that already has the boot hook patched in. Exit status is 0 on success, 2 on a script or usage error, and 1 on I/O or core errors.

Other options of `tools/emu_shot.py`: `--opponent ID|DUELIST_*`, `--deck-card CARD`, `--hand CARD,...` (max 5). `--rom` and `--elf` change the input files.

## Layouts

`--layout N` is the Nth emu shot board in `src/mods/puzzle_duel_data.inc`
(the 69 retail-only boards ported from old-mods; boards using custom cards
were left out). Layouts 1 and 2 in the debug menu's Tutorials list are the
built-in tutorials, not emu shot boards.

| Layout | Board |
|---|---|
| 1 | Sangan |
| 2 | GiantRat |
| 3 | MilusRadiant |
| 4 | MukaMuka |
| 5 | PG18Watapon |
| 6 | PG24KuribohDirectProbe |
| 7 | PG24KuribohVsDefense |
| 8 | PG24MustAttackControl |
| 9 | PG28DropOffControl |
| 10 | PG28VampireBabyControl |
| 11 | PG30TornadoWallControl |
| 12 | PG30CoffinSellerControl |
| 13 | PG31JarRobberControl |
| 14 | PG32CoffinAiMonsterControl |
| 15 | PG32CoffinAiMonsterQuietControl |
| 16 | PG32CoffinDarkHoleControl |
| 17 | PG32CoffinAiMonsterQuietPlayerTop |
| 18 | PG32BlueEyesAloneQuiet |
| 19 | PG32KaiserControl |
| 20 | PG32KaiserGaiaControl |
| 21 | PG32GroundCollapseControl |
| 22 | PG32MakyuraCoffinControl |
| 23 | PG35MummyAiControl |
| 24 | PG36WallLegacyControl |
| 25 | PG36JinzoFaceUpAi |
| 26 | PG36BewdFaceUpAi |
| 27 | PG37HorusChangeOfHeartControl |
| 28 | PG38CedWipeControl |
| 29 | PG39DfControl |
| 30 | PG39MetaControl |
| 31 | PG41ExAiControl |
| 32 | PG41CothTimingControl |
| 33 | PG42DdvControl |
| 34 | PG43IoDhCtl |
| 35 | PG43IoAiCtl |
| 36 | PG43IoStbCtl |
| 37 | PG43IoPoorCtl |
| 38 | E1VoltCtl |
| 39 | E1GkCtl |
| 40 | E1HecCtl |
| 41 | E1HeraldCtl |
| 42 | E2TerCtl |
| 43 | E2WetCtl |
| 44 | E2GilCtl |
| 45 | E2ValAiCtl |
| 46 | E2WetActCtl |
| 47 | BUG1PlainSummonYes |
| 48 | BUG1PlainSummonCtl |
| 49 | B1MedCtl |
| 50 | B3AirCtl |
| 51 | INF2HeatCtl |
| 52 | INF4GillStaleCtl |
| 53 | INF4IofielCtl |
| 54 | INF7SubstitoadCtl |
| 55 | INF12KuribohSetDef |
| 56 | INF13NobleNonGkCtl |
| 57 | INF19KnospeBattleCtl |
| 58 | INF19RoseMustCtl |
| 59 | INF19RoseDirectCtl |
| 60 | INF19RoseBattleCtl |
| 61 | INF19CourtAiCtl |
| 62 | INF20IFAtkCtl |
| 63 | INF20WingPierceCtl |
| 64 | INF20WingBurnCtl |
| 65 | INF21bKoalaAiCtl |
| 66 | INF21bKoalaPlCtl |
| 67 | INF21bShadAiCtl |
| 68 | DT8aLockCtl |
| 69 | DT9BattleCtl |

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
| Boot branch | `TrySkipToDuel` in `src/mods/skip_to_duel.c`, called from `CopyrightScreensMain` in `src/copyright_screens.c` | Skip-to-duel path; runs `RunTutorial(layout)` when the emu config's layout is set. |
| ROM config | `struct EmuShotConfig` in `include/emu_shot_config.h`, instance in `src/mods/emu_shot_config.c` | Patched by the wrapper in the ROM copy. |
| Layout entries | `src/mods/puzzle_duel_data.inc` (emu shot section) | Retail-only screenshot boards (`sEmuShotLayout_*`) plus their `sTutorials` entries. |
| Runner | `tools/emu_shot/emu_shot.c` | libmgba frame loop, key script, PPM output. |
| Wrapper | `tools/emu_shot.py` | Patches a ROM copy using offsets from `ygodm8_mods.elf` and a host `offsetof` probe, runs the runner, converts PPM to PNG. |
| Build | `tools/emu_shot/Makefile`, `emu-shot` in top-level `Makefile` | Not part of `make all`. |

## TODO

- Let the wrapper take a layout name instead of a number.

## Limitations & bugs

- `--opponent` and `--hand` are overridden for `--layout N >= 1`, because a layout entry sets its own opponent and opening hand. `--deck-card` is written into the ROM copy, but its effect on layouts was not checked.
- The opponent's rows are drawn only when the duel view scrolls to them; while the cursor is on the player's rows it shows the player's half. UP scrolls to the opponent's rows, and the opponent's row is mirrored on screen.
- Frame counts depend on boot timing. Re-check the frame count if the boot path changes.
- The turn banner shows a blank duelist name on the skip path, because the name is not set there.
- `--hand` takes at most 5 cards (the base hand slots) and only takes effect on a plain duel (`--layout 0`).
- Only the 69 retail-card boards are ported; the ~680 boards using custom cards are not, so `--layout` numbering differs from old-mods.
