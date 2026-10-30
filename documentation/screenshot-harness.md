# Headless Screenshot Harness

---

## Index

- [Introduction](#introduction)
- [Install](#install)
- [How the boot hook works](#how-the-boot-hook-works)
- [Adding a screenshot layout](#adding-a-screenshot-layout)
- [Script format](#script-format)
- [Example command](#example-command)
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
- Find out why the opponent monster row is not drawn in headless frames.

## Limitations & bugs

- `--opponent` and `--hand` are overridden for `--layout N >= 1`, because a layout entry sets its own opponent and opening hand. `--deck-card` is written into the ROM copy, but its effect on layouts was not checked.
- In the SHOT_SMOKE frames, the player's Gravekeeper's Guard shows in the top monster row. The opponent's Kuriboh (`board[1][0]`, confirmed in EWRAM) does not appear in the captured frames. The cause is not investigated.
- Frame counts depend on boot timing. Re-check the frame count if the boot path changes.
- The turn banner shows a blank duelist name on the skip path, because the name is not set there.
- `--hand` takes at most 5 cards and only takes effect on a plain duel (`--layout 0`).
