# Duel Card Effect Animations

---

## Index

- [Introduction](#introduction)
- [Player Flow](#player-flow)
- [Adding a Card](#adding-a-card)
- [Code Locations](#code-locations)
- [TODO](#todo)
- [Limitations & Bugs](#limitations--bugs)

## Introduction

This page describes the `mods` branch. Chosen cards play a sprite animation
over the duel board when their effect is activated, before the effect changes
anything. The switch is `MOD_CARD_ANIMATIONS` in `include/mods.h` (on in
`make MODS=1`, absent from the retail build).

Hourglass of Life is the first card.

## Player Flow

1. The card is turned face up.
2. The info bar and cursor disappear and the board dims.
3. The card's animation plays.
4. The board brightens, and the effect and its text happen as usual.

Hourglass of Life: the hourglass rises out of the card, its sand runs down, it
turns over, light flies to each of the owner's monsters, and a ring and an
upward arrow mark each one.

## Adding a Card

1. Draw its sprites with a script like `tools/mods/gen_hourglass_gfx.py`,
   which writes 4bpp tiles and one 16-colour palette as C data. Sprites are
   square: 8, 16, 32 or 64 pixels.
2. Write `src/mods/card_anim_<card>.c` with one function taking a
   `const struct CardAnimContext *` (the centre of the activating card and of
   the owner's monsters).
3. Declare it in `include/card_anim.h` and add a line to `sCardAnims` in
   `src/mods/card_anim.c`.

A script loads its palette and graphics, then loops:

| Call | Use |
|---|---|
| `CardAnim_SetPalette` | Load the 16 colours. |
| `CardAnim_Upload` | Copy a graphic to a tile slot, `CARD_ANIM_TILE(col, row)`. |
| `CardAnim_Frame` | Wait for the next frame and show the sprites. |
| `CardAnim_Sprite` | Place a sprite by its centre. |
| `CardAnim_AffineSprite` | The same, scaled and rotated. Four matrices. |
| `CardAnim_Hide` | Remove a sprite. |
| `CardAnim_Lerp`, `CardAnim_Sin`, `CardAnim_Cos` | Movement. |

Budget: 32 sprites, the tiles in columns 0-15 of rows 0-11, one palette.
Keep a script to a few seconds; it cannot be skipped.

Scripts must not use static variables: the mods sections in `ldscript.ld` hold
code and constants only.

Only monster effects call `PlayCardAnimation` so far. A spell or trap needs
the same call where its effect is dispatched, with its own zone as `source`.

## Code Locations

| Responsibility | File |
|---|---|
| Player, dimming, card table | `src/mods/card_anim.c` |
| Script interface | `include/card_anim.h` |
| Hourglass of Life script | `src/mods/card_anim_hourglass.c` |
| Hourglass of Life art (generator and output) | `tools/mods/gen_hourglass_gfx.py`, `src/mods/card_anim_hourglass_gfx.c` |
| Hook for monster effects | `ActivateMonsterEffect` in `src/duel/monster_effects.c` |

## TODO

- Call the player from spell and trap activation.
- Animate more cards.

## Limitations & Bugs

- No animation in link duels, so the two consoles stay in step.
- The AI's activation of an animated card has not been tried in the emulator.
