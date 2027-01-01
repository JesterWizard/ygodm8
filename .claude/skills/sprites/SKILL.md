---
name: sprites
description: Use when drawing, editing, recolouring or reviewing a character portrait or an overworld walking sprite for a ROM hack of Yu-Gi-Oh! Reshef of Destruction (Game Boy Advance), when turning a drawing or official art into a sprite the game can show, or when a new sprite looks off next to the game's own art.
---

# Sprites for Reshef of Destruction

How to make portraits (64x64) and walking sprites (32x32 frames) that look as if the game had always had them, and how
to check them by measurement before anybody is asked for an opinion. "The owner" is whoever decides how the hack looks.

- [craft.md](craft.md): the drawing itself. Read it before you draw: the model sheet, the native style, a walker's
  anatomy, the checks.
- [style-guide.md](style-guide.md): the numbers measured from the game's own art, per character.
- [formats.md](formats.md): how the game stores, colours and shows this art, what a PNG must be, and how to put it in.
- [squares.md](squares.md): how to go through a picture square by square.
- `scripts/`: the tools. Each has its commands and formats at its top.

## Set up

Python 3.10 or later with Pillow (`pip install pillow`). In the commands below, `scripts/` is this skill's folder: give
its full path when you work somewhere else. The tools look for `extract/` in the folder you run them from.

Most steps compare with the game's own art or borrow its palettes, and that art is not in this skill. Take it from your
own copy of the original ROM (SHA-1 `dad3aa7dd470c9b475236fed2ea867b04ab1b089`):

```
python3 scripts/extract_sprites.py YOUR_ROM.gba
```

It writes `extract/`: every face and sheet as an indexed PNG, `manifest.json`, and two contact sheets to find things on.
Keep that folder to yourself.

| Without a ROM | Needs `extract/` |
| --- | --- |
| `walker_kit.py new`; `walker_kit.py build`, `preview` and `fit_art.py fit` in an added bank (`bank: 10`) | the same in the game's own banks 0-6, `fit_art.py banks` |
| `style_check.py check` and `downscale`, `squares.py` | `check --sheet` and its copy check, `preview --like`, `portrait_kit.py`, `validate_sprites.py` |

## What the art can be

Settle this before drawing, and ask the owner what it raises.

| Request | What holds |
| --- | --- |
| Edit a face | Only the character's own 63 colours |
| Edit a sheet | Only the 15 colours of its bank, which other sprites share |
| Recolour a sprite | Only to other colours of its bank; changing the bank recolours everyone drawn with it |
| New character (52 and up) | A portrait with 63 colours of its own |
| New sprite (153 and up) | One of banks 0-6 if its colours fit, else an added bank (10 or 11) in `scripts/banks.json` |

A new character's walker is a brand-new sprite, never another character's body with a new head. Its portrait starts
from scaled official art and gets a hand pass. Show the art to the owner before it goes into the game.

## A new walker

1. **Model sheet** (craft.md): official art from three or more hands, the landmarks they agree on, and each
   disagreement as a question for the owner.
2. **Bank:** `python3 scripts/fit_art.py banks ART.png` ranks the banks by how far the drawing's colours are from them.
   The numbers only rank: a bank fits when a red jacket still reads as red, and each material gets two or three shades.
3. **References:** two to four native characters of the same build (age, sex, hair length) from style-guide.md, for
   `--like`.
4. **Start from the template body:**
   `python3 scripts/walker_kit.py new NAME.txt --template teen-boy --name NAME --sprite 153 --bank 3`. Map each role
   letter to an index of the bank, then draw the hair over the three heads and the clothes over the nine bodies, and keep
   the face, hands, legs and feet. The teenage boy is the only template here: for a girl, a child or a tall adult, draw
   `scripts/kit/template-<build>.txt` first, with proportions inside the native range.
5. **Build and look:** `python3 scripts/walker_kit.py build NAME.txt s153-NAME.png`, then
   `python3 scripts/walker_kit.py preview NAME.txt look.png --like 49,3 --gif walk.gif` (add `--before OLD.png` from the
   second round on).
6. **Check** (below), fix, and show the owner the preview, the walk and the calls you made.

## A new portrait

1. The model sheet, as above.
2. `python3 scripts/portrait_kit.py ART.png --box X,Y,W,H drawing.png --like 9,3 --sheet look.png` crops the art as close
   as the game does and shrinks it into a native frame. Its docstring says how to choose the box.
3. `python3 scripts/fit_art.py fit drawing.png extract/portraits/<any face>.png c52-NAME-e0-neutral.png --new` gives it 63
   colours of its own. For more expressions, name the other drawings after `--new`, then fit each on face 0 without it.
4. A hand pass on the eyes, the outline and the frame's corner curls (craft.md).
5. **Check** (below).

## An edit

Paint on the extracted PNG's picture, then `python3 scripts/fit_art.py fit DRAWING.png <the extracted PNG> OUT.png`.
Pixels you didn't paint keep their indices: the number of changed pixels it prints must be the number you painted.

## Check

1. `python3 scripts/style_check.py check DRAFT.png --like 49,3 --sheet look.png`. No `FAIL` may be left. Notes and `LIKE`
   flags say where to look; the game's own characters get 10 to 27 of them, so their count is no score. Look at the sheet
   to see that it found the chin and the crotch. Without `extract/`, leave `--sheet` out.
2. Go through it [square by square](squares.md), in squares of 16:
   `python3 scripts/squares.py DRAFT.png --size 16 --frame 32x32 --out squares`.
3. Let somebody who didn't draw it compare it with the official art and the native characters (craft.md, last table).
   The checker measures style, not likeness.
4. `python3 scripts/validate_sprites.py OUT.png`: no `FAIL`. This is whether the game can read it at all.

## In the game

[formats.md](formats.md) says what has to be written where. Then look at it on screen beside native characters, at the
size people play, in an emulator: a picture judged alone and zoomed says little.

## Common mistakes

| Mistake | Instead |
| --- | --- |
| Recolouring a shared bank, or giving a new sprite colours of its own | A bank's colours only, or an added bank |
| Showing a draft judged only by the eye that drew it | `style_check.py check` first |
| `--new` on every face of a new character | Once, on face 0, naming the other faces: all faces share one palette |
| Opening a finished PNG in an editor that merges equal colours | Edit the drawing and fit it again |
| Expecting a new id in play before a map or script names it | Point a map object or a script at it |
