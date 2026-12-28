---
name: card-effect-animation
description: Use when adding or improving a visual effect or animation for a card in ygodm8 (duel card animations on the mods branch), including redraws of a card's figure and feedback on a preview video.
---

# Card effect animations (ygodm8, `mods` branch)

Read `documentation/duel-card-animations.md` first. It holds the engine calls,
the hooks, the budget and the code locations. This skill is the process and the
bar Lucy holds the result to.

## What Lucy expects

- The figure is **redrawn for the animation**, with the card art as reference:
  its colours, pose, silhouette and mood. Not a cut-out of the art, and not a
  trace or copy of it. Cut-out "shows" were judged not good enough.
- Higher quality than a first pass: volume shading, coloured outlines,
  supersampled shapes.
- Anatomy holds up. Hands grip what they hold, limbs stay attached, elbows and
  wrists never flip sides between frames. **Check every frame.**
- Parts move on their own. Natural motion, not bouncy, no stutter.
- About 3 s or less. No effect text box. Honours the duel menu's speed setting.
- The result (damage, destruction, new stats) shows just before the end.
- It grows out of the card's actual slot as one figure and fades back into it.
- Effects aim at wherever the targets really are.

## Steps

1. **Read the effect** in the card's code: what it does, who it targets, which
   hook runs it. Do not assume the real card game's effect.
2. **Look at the art.** `tools/mods/dump_card_art.py CARD_ID art.png`, enlarged.
   Note the palette, the pose, where the weapon and hands sit, what is in shadow.
3. **Draw the figure.** For a card that fits the shared effects (verbs in
   `card_anim_show.c`), add a `draw` function to a `tools/mods/figures_*.py`
   file, a line in `sShows`, and run `gen_show_figures.py --stills out.png`.
   No new script is needed. For its own choreography, write a generator like
   `tools/mods/gen_reaper_frames.py`:
   16 colours, 96x96, a small rig posed per frame, weapon and hand positions
   computed from one grip point so they cannot drift apart. Small hand-made
   pixel templates read better than tiny computed fingers.
4. **Pose the performance**: idle, wind-up, a short held beat, a fast blow with
   smear, follow-through, recover to the first pose.
5. **Script it** in `src/mods/card_anim_<card>.c` (see
   `card_anim_reaper.c`): rise from the card, play frames, lunge, impact
   effects on the targets, `CardAnim_RevealBoard`, return. Register it in
   `sCardAnims` and `include/card_anim.h`.
6. **Review the frames** with `--sheet out.png`. Compare the rest pose with the
   art side by side, then zoom into the hands on every fast frame. Fix clipping
   at the edges of the 96x96 box.
7. **Preview in game**: add a scene to `tools/mods/preview/scenes.py`, then
   `tools/mods/preview_anim.py SCENE`. Check real frames from the video. For a
   Trap, spring it directly, since a turn-1 attack is not possible.
8. **Verify**: `make -j4 MODS=1` with no warnings, then `make compare` run
   **without `-j`** (it races its own clean), which must be OK.
9. **Show the video** (scaled with nearest neighbour) before doing more cards in
   the same style, and record new feedback in this file.

## Pitfalls already met

- Art work belongs in the prepare step. Work during play drops frames.
- Unpack a frame one ahead and copy tiles with `CardAnim_QueueTiles`; cancel a
  pending copy before decompressing into the same buffer.
- No static variables in mod code, C89 only, warnings are errors.
- A file using a `MOD_*` switch must include `mods.h`, or it is silently off.
- A full-frame figure costs about 90 KB of ROM; say so when it matters.
- An effect's `apply` must only change duel state. Redraw field graphics after
  the animation, not before (the Castle field showed early).
