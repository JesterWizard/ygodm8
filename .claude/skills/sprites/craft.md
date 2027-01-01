# Pixel craft at GBA scale

[SKILL.md](SKILL.md) owns the route from the ROM to a checked PNG, and
[formats.md](formats.md) owns the formats and the rules the art must keep. This page is the
drawing itself: how a senior sprite artist makes new art belong in the game's style and look like the character, and
the checks that judge it without relying on the eye that drew it. Use it for every drawing and when reviewing drafts.

## What Claude can and cannot do here

Claude draws by placing pixels in code and looking at the rendered result. It has no years of hand practice, and it
judges its own drawing with the same eye that made it, so a draft that looks right to Claude can look off-model to
the owner. Three things stand in for practice:

- **Start from the game's conventions, not from one sprite** (SKILL.md): a walker on the template body,
  which carries what the natives share ("A new walker" below); a portrait from official art scaled into the frame,
  keeping its shading, plus a hand pass.
- **Constrain the drawing with numbers** measured from the native art and from the official character art.
- **Let something other than the drawer judge**: the measurements, the official art at the same size, a subagent
  that didn't draw it, and the owner.

## Before drawing: a model sheet

1. **Gather the character's official art** from at least three sources drawn by different hands: the anime, Konami's
   own games (for a GX character the GBA game *Yu-Gi-Oh! GX Duel Academy* and the PSP *Tag Force* portraits; *Legacy
   of the Duelist* for every era; Yugipedia holds their images), and card or promotional art.
2. **List the landmarks** that make the character recognizable, each with the sources that agree on it: hair
   silhouette (how many spikes, which way, how long against the head), where each hair colour sits, the eyes, the
   outfit's marks (collar, jacket, trousers, shoes), and proportions (head height against total height, shoulder
   width against head width). Where sources disagree (a garment white in one and dark in another), the disagreement is
   a question for the owner, not a choice made while drawing.
3. **Measure the game's own translation.** For two or three native characters, put the official art and the game's
   sprite of the same character side by side at the same height and note what the game's artists changed: how much
   bigger they drew the head and hair, how many pixels an eye takes, which details they dropped. Apply the same
   changes to the new character. This calibrates "on model in the game's style" with the game's own examples instead of
   taste.
4. **Downscale test.** Scale the official art to the sprite's size by area averaging (not nearest-neighbour) and lay
   its silhouette over the draft's: the hair mass, head and body should sit in the same places, allowing the
   exaggeration measured in step 3. A draft whose hair is twice the downscaled area is "way too big" by measurement,
   before anyone has to say so. `style_check.py downscale ART DRAFT --box X,Y,W,H` does it for a walker's head.

## Measure the native style

From the extracted art (SKILL.md, Set up), record for portraits and for walkers, as numbers:

- **Proportions**: head height, eye size and row, body width, in pixels.
- **Colour use**: how many shades each material gets (skin, hair, cloth), how the ramps shift hue from light to dark,
  and which colour outlines what (black, or a darker shade of the material).
- **Light**: the direction the native art lights from.
- **Texture**: whether the native art dithers, and where it puts single highlight pixels (eyes, hair).
- **Motion**: the walk cycle's frames (SKILL.md) and its 1-pixel bob (style-guide.md, Rules).

New art falls inside the range the native art spans. [style_check.py](scripts/style_check.py) measures it: `guide` writes
the native numbers to [style-guide.md](style-guide.md), whose metric tables and Rules are what `check` reads, and
`check` compares a fitted draft with them and with the `--like` characters (SKILL.md; the docstring at its
top has the rest). It can't read garments (where a jacket ends and trousers start), light direction, hue shift or
likeness: those stay with the reviewing subagent and the owner (the checks table below). Two native facts a draft tends to
miss: the portraits are not flat but shade in many small steps (style-guide.md, Portraits, has their colour count and
region size), so a portrait cut to two or three flat tones per colour fails; and the walkers outline every edge in a
dark colour, black or a material's darkest shade (style-guide.md, Rules). A third the checker misses: the gold frame's
corner curls lie over the picture (168 pixels inside x 4-59, y 4-59, the same in 115 of the 117 native pictures), and
`portrait_kit.py` draws the picture over the 112 of them on rows 5-58, so put those back on top in the hand pass. It
also leaves the `--frame` face's own picture on rows 4 and 59 between the curls (56 pixels): redraw those too.

## A new walker

The natives are drawn alike below the hair: the same face, hands, legs, feet and walk, with the character in the
hair, the clothes and the colours. [walker_kit.py](scripts/walker_kit.py) builds on that: a template body in [kit/](scripts/kit/)
(`template-teen-boy.txt` first) holds the shared parts at the guide's median proportions, and the character's hair
and clothes are drawn over it. The commands and the spec format are in the docstring at its top, the order in the
SKILL.md, **A new character**. A plain template fails the checker's detail and stray counts on purpose:
the hair and clothes add them.

What the natives share, as drawn in the template (Tristan 49, Seto 3, Joey 4 and Duke 54 checked by eye; the ranges are
the guide's):

- **Face, front**: the chin on row 13 with the head's top on row 0 or 1; eyes two pixels square, the white outside and
  the pupil inside, one skin pixel apart, on the two rows above the jaw; a 7-pixel jaw row and a 5-pixel neck shaded
  at its sides. No mouth and no nose.
- **Face, side** (facing left): a straight outline down the face's front, skin about six pixels deep at the jaw, the
  eye just behind that outline with the pupil first, then the hair or the ear. The profile is flat.
- **Body, front**: 11 wide at the shoulders and 13 with the arms; two-pixel arms set off from the torso by shade, not
  by outline; hands three pixels wide and two rows tall, one pixel outside the arm; a hem row with the outline under
  the hands; two-pixel legs with one outline pixel between them; three-pixel shoes; the bottom outline split in two.
- **Walk**: each step frame's head and torso one row lower than the standing frame's. Front and back steps: one leg
  planted, reaching one row lower; the other's shoe drawn two rows higher; the hand on the planted leg's opposite side
  swung forward, lower and four pixels wide, the other hidden behind. The second step mirrors the first. Side steps: a
  stride with the front foot raised toe-up and the back foot planted, then the reverse; the lowest foot stays on the
  standing frame's bottom row (97 of 97 natives), which `style_check.py` doesn't check.

What makes the character his own is the silhouette, mostly the hair, at a native head's size. Past rounds set these rules:

- An oversized head makes the legs look short: keep the head's width within two pixels of at least one `--like`
  character's.
- Each garment takes two or three shades of its ramp; one flat colour blends in.
- A side head no deeper than the deepest `--like` character's: deeper reads as fat, and hair much shallower than the
  references' reads as flat.
- Every hair tip outlined.
- The copy check keeps the sheet a new one: no more edges shared with one native than two natives share
  (style-guide.md, Rules).

## Craft rules the reviewing subagent checks

- **No stray pixels**: a pixel that no neighbour shares is noise, unless the native art uses one there (an eye's
  highlight).
- **No banding or pillow shading**: shades that run in parallel strips, or that follow the outline from every side
  whatever the light, flatten the form.
- **Clean lines**: along a curve the run lengths grow or shrink steadily (1, 1, 2, 2, 3); one odd step reads as a
  jag.
- **Silhouette and value**: filled with one colour, the shape still reads as the character; in grayscale, hair, skin
  and cloth stay apart.
- **Colour depth**: the GBA keeps 5 bits per channel (BGR555), so 8-bit colours that differ only in their low 3 bits
  are the same colour on the GBA. Choose ramps with real steps between shades.

## Judge it in the game

Judge the art in a screenshot of the running game (SKILL.md, In the game), beside native characters at 1x and at the scale the owner
plays, never zoomed alone. Once, also view it under a GBA colour-correction filter (mGBA has one, off by default): the
original screen shows colours darker and less saturated than a monitor, and the native art was drawn for that screen,
so a new palette that matches on a monitor can stand out on the hardware or the reverse.

## Checks that are not Claude's eye

| Claim | Check |
| --- | --- |
| On model | The model sheet's landmarks, the official art side by side at the same size, the downscale overlay, then the owner |
| In the game's style | `style_check.py check`: its numbers inside the native range and near the `--like` characters', then a subagent that didn't draw it, reading the `--sheet` and preview pictures for what the checker can't read |
| Clean | The craft rules above, checked by that subagent [square by square](squares.md) |
| Readable | The silhouette and grayscale tests and the 1x in-game screenshot |
| Good | the owner; an outside pixel artist only if the owner chooses one |

## Sources

- **The game's own art**: what `extract_sprites.py` writes, the rawest source and the one that decides style.
- **Official character art** (model sheet, step 1) and **the owner's reference pictures**. Keep both out of any
  repository.
- **Tools**: Python with Pillow, for everything the kit does.
