---
name: card-effect-animation
description: Use when adding or improving a visual effect or animation for a card in ygodm8 (duel card animations on the mods branch), including redraws of a card's figure and feedback on a preview video.
---

# Card effect animations (ygodm8, `mods` branch)

For a new animation follow Lucy's `card-animations` skill (and `sprites`) first;
this one holds what they have said about earlier ones.

Read `documentation/duel-card-animations.md` first. It holds the engine calls,
the hooks, the budget and the code locations. This skill is the process and the
bar Lucy holds the result to.

## The first rule: it is the card's art, moving

The animation must be **heavily based on the original card art**. Someone who
knows the card should recognise that picture at once. Lucy's 37-effect video is
the example of how to draw on the art: the sprite is plainly the thing on the
card, redrawn cleanly so it can move.

Take from the art, do not reinvent:

- **Composition**: where each thing sits in the frame, its size and tilt. Trace
  outlines in the art's own 80x80 coordinates.
- **Colours**: sample them from the art. No palette of your own.
- **Silhouette and pose**: every limb, prop and shape where the art has it.
- **Signature details**: the marks that identify the card (the white X of Stop
  Defense, the dragon face on the jar, the radiating bolts of Raigeki), including
  background elements that carry the picture.
- **Nothing the art lacks**: no invented clouds, faces, props or creatures.
  The exception is what it takes to act out the card's effect (see below), such
  as the hand that draws out of the Pot of Greed. The figure itself stays the
  art's.

The animation is that picture coming alive: its own parts move, its own effect
grows and bursts. Frame 0 should read as the card art with the background gone.

## What Lucy expects

- The figure is **redrawn for the animation**, traced over the art. Not pixels
  cut from the art (those "shows" were judged not good enough), and not a loose
  reinterpretation (also rejected).
- **Detail is drawn by hand, as whole parts.** Pasting the art's own pixels
  onto the traced shapes was rejected: it does not animate (parts tear and
  leave ghosts). Draw each moving thing complete, including what is hidden at
  rest, with its own shading, creases, teeth and highlights, and give it a
  movement of its own (`pot_draw` in `figures_other.py` is the example).
  `Frame.grain` (seeded brush strokes over one colour) and `Frame.soft`
  (dithered edges) carry flame, water, cloud and stone; plates, creases and
  highlights are drawn as lines and small parts.
- Higher quality than a first pass: volume shading, coloured outlines,
  supersampled shapes.
- Anatomy holds up. Hands grip what they hold, limbs stay attached, elbows and
  wrists never flip sides between frames. **Check every frame.**
- Parts move on their own. Natural motion, not bouncy, no stutter.
- About 3 s or less. No effect text box. Honours the duel menu's speed setting.
- The result (damage, destruction, new stats) shows just before the end.
- It grows out of the card's actual slot as one figure and fades back into it.
- Effects aim at wherever the targets really are.

## The shared style (Lucy's reference video)

Lucy asked (2026-12-29) for every effect from now on to copy the style of their
effects reel, pointing at its Dark Hole (`gen_hole_frames.py` and
`card_anim_hole.c` are ours). It is a lit, soft-edged spectacle over a dark
board, not a cartoon figure. It replaces the earlier outlined, hand painted
look. For Dark Hole and new work this also outranks "trace the art": the card's
art gives the subject, shapes and colours, drawn as the effect itself.

- **Render large, then average down.** Paint on `fxrender.Canvas` (4x
  supersampled, with alpha): soft gradients, glows, tapered streaks, then
  `frame(palette)` reduces to 15 colours. No ink outlines, no dither.
- **Few hues, long ramps**: a grey ramp for light and shadow plus two accents
  from the art (Dark Hole: teal and violet).
- **Depth.** Lay rings, pools and orbits on a tilted plane (about -24 degrees,
  flattened to 0.6). Things circling pass behind and in front.
- **The stage goes dark.** Tint the board nearly to black, but the cards in play
  much less (`CardAnim_TintApart`), so they stay readable.
- **The card is the start.** It leaves its slot and turns into the effect.
- **Energy and release**: jagged lightning with a glow to open, a collapse to a
  line, a spark, then a thin ring sweeping out as the light returns.
- **Fast.** The reference takes about a second; keep the whole effect near 2 s,
  with something new every few frames and no held pose.
- Loop a few frames for anything that keeps turning, and move and scale with
  affine sprites between them.

Compare against the reference side by side before showing it. Its video can only
be read as extracted stills, so say that. Older effects have not been redone.

Two limits found with Final Destiny: stretched sprites are costly, so many of
them on one scanline make the hardware drop parts of the figure (check full size
frames for missing strips); and there are 24 matrices for up to 24 cards, so
share them. `gen_destiny_frames.py` shows soft fire and smoke (value noise
carried round a circle, so the loop closes).

## Show what the card does (lessons from the Pot of Greed redesign)

- **Tell the effect as a short story**, not a figure that poses and throws
  sparks: a hand reaches in, pulls two cards out, the pot pays for it by
  bursting, you get the cards.
- **One beat at a time.** The hand holds the cards clear while the pot breaks,
  and only then lets them go. Cards flying through the shatter competed with it.
- **End in the real game state.** Cards go to the hand slots they actually fill,
  whichever those are, turn face up on the way and settle as the game's own
  sprites (`drawn` in the context, `CardAnim_CardSprite`, `CardAnim_TakeCard`,
  `CardAnim_ReturnCard`). Never fly to a fixed spot. Slide the board
  (`CardAnim_Shake`) if the destination is off screen.
- **Keep what matters in front.** The hand sits behind the figure while it
  reaches in and moves in front once it is out, so debris doesn't cover it.
- **Break things into a few large pieces** with pale broken edges, kept inside
  the frame. Many small outlined pieces read as noise.
- **Preview the board states that change the ending**: gaps in different hand
  slots, only one empty slot, a full hand, the opponent playing it.

## Steps

1. **Read the effect** in the card's code: what it does, who it targets, which
   hook runs it. Do not assume the real card game's effect.
2. **Stage what the card does.** For a redesign, read up on the card (effect,
   lore, inspiration; say which parts are only fan theory) and let the pose
   tell the effect, as `gen_pot_frames.py` does with a hand drawing two cards.
   A separate sprite behind the figure lets something reach into it.
3. **Study the art.** `tools/mods/dump_card_art.py CARD_ID art.png`, enlarged
   8x with a grid every 10 art pixels. List its parts, their coordinates and
   colours, and which parts will move.
4. **Paint it.** Add a frame function to `tools/mods/gen_burn_frames.py`,
   `gen_trap_frames.py` or `gen_spell_frames.py` (or a new generator on
   `fxkit.py`): liquid, fire, cloud and light are fields of heat with `Churn`
   turbulence, characters and objects are outlined parts and limbs. Add a table
   line in the matching `card_anim_{burn,trap,spell}.c`. A card that needs its
   own choreography gets its own script.
5. **Pose the performance**: idle, wind-up, a short held beat, a fast blow with
   smear, follow-through, recover to the first pose.
6. **Script it** in `src/mods/card_anim_<card>.c` (see
   `card_anim_reaper.c`): rise from the card, play frames, lunge, impact
   effects on the targets, `CardAnim_RevealBoard`, return. Register it in
   `sCardAnims` and `include/card_anim.h`.
7. **Review the frames** with `--sheet out.png`. Put the rest pose beside the
   art for every card and fix anything in the wrong place, shape or colour. Then then zoom into the hands on every fast frame. Fix clipping
   at the edges of the 96x96 box.
8. **Preview in game**: add a scene to `tools/mods/preview/scenes.py`, then
   `tools/mods/preview_anim.py SCENE`. Check real frames from the video. For a
   Trap, spring it directly, since a turn-1 attack is not possible.
9. **Verify**: `make -j4 MODS=1` with no warnings, then `make compare` run
   **without `-j`** (it races its own clean), which must be OK.
10. **Show the video** (scaled with nearest neighbour) before doing more cards in
   the same style, and record new feedback in this file.

## Limits met with the painted set

- Many rotated sprites over a large figure overrun a scanline and parts of the
  figure vanish: with more than four fireballs, drop rotation past full size and
  trails.
- A target near the top needs the board slid down (`CardAnim_Shake`) by the
  whole animation, with the card copies moved with it.
- Cards the effect only changes must be taken with `CardAnim_TakeCard` and
  returned; only destroyed cards are simply hidden.
- The preview keeps a copy of the tree: delete `/tmp/anim-preview/tree` after
  removing a source file.

## Pitfalls already met

- Art work belongs in the prepare step. Work during play drops frames.
- Unpack a frame one ahead and copy tiles with `CardAnim_QueueTiles`; cancel a
  pending copy before decompressing into the same buffer.
- No static variables in mod code, C89 only, warnings are errors.
- A file using a `MOD_*` switch must include `mods.h`, or it is silently off.
- A painted card costs about 15 KB of ROM; a figure redrawn every frame 60 to
  90 KB. Loop a few frames and move them in code.
- A spell added to `sCardAnims` also needs its `case` in
  `AnimateSpell` (`spell_effects.c`), or it silently plays the text box.
- An effect's `apply` must only change duel state. Redraw field graphics after
  the animation, not before (the Castle field showed early).
