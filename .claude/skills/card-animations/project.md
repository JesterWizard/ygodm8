# This project: ygodm8, `mods` branch

What the skill leaves to the project. The other files here are Lucy's, kept as
they wrote them, except `motion-guide.md`.

- **Before the brief's BEATS, read [motion-guide.md](motion-guide.md)**: timings
  measured in Lucy's reel, a staging for each kind of effect, and what makes our
  scenes look stiff. Check each draft with `tools/mods/motion_check.py VIDEO`.
- **Also read** `.claude/skills/card-effect-animation/SKILL.md` (what Lucy has
  said about the look, and the pitfalls met) and
  `documentation/duel-card-animations.md` (engine calls, hooks, budget, files).
- **The kit** in `scripts/` simulates a duel with its own stand-in board. This
  repo draws and plays scenes in the real game instead, so its `scene.js` tools
  (`strip`, `walk`, `busy`, `anyboard`) have nothing to read here. Use:

| The skill names | Here |
|---|---|
| `ink.py`, `art.py` | `tools/mods/fxkit.py`, `fxrender.py`, `figlib.py` and a `gen_<card>_frames.py` |
| `gba.js`, `scene.js`, `gif.js` | `src/mods/card_anim_<card>.c`, and `tools/mods/preview_anim.py SCENE`, which plays the real game and writes a video and a sheet; scenes are in `tools/mods/preview/scenes.py` |
| `walk.js` (every frame, and a cause for each change) | `preview_anim.py SCENE --walk` writes the pages, the list and the single frames. Set `ANIM_PREVIEW` to another folder to run two at once |
| `squares.py` | works as it is, on the single frames or a drawing |
| the board's limits, `anyboard.js` | more scenes in `scenes.py`: the card in an edge column, a full row, a trap that answers it |
| `SET`, the numbers the owner can change | the tick constants at the top of `card_anim_<card>.c` |

- **The brief** goes at the top of the generator (LOOKED AT, what is made up)
  and of the script (the story).
- **The card's picture** is the game's own 80x80 art
  (`tools/mods/dump_card_art.py`). The printed card's art is often a different
  picture: Dian Keto's is.
- **Both sides**: `_theirs(...)` in `scenes.py` plays a spell as the opponent.
- **Limits**: 96x96 figure in 15 colours plus two more palettes, 48 sprites, 24
  matrices, tile columns 0-15 of rows 0-11.
- **The dusk**: start and end on the engine's own fade (`TINT_COLOR` by 9) and
  keep one colour. Two tints that differ a little make the board change hue.
  A quick effect can do its own (`ownDusk`) and lose the still start; see
  `card_anim_raigeki.c`, the first made to the motion guide.
- **The fresh eyes** of step 5: give a helper a neutral folder (`/tmp/r1`), no
  card name, the still and the strip first, and the rest only afterwards. For
  Dian Keto that found mirrored figures in the board's life points.
- **The `sprites` skill** is about portraits and walking sprites. They are the
  same ROM's, so its tools run on `baserom.gba`; write `extract/` outside the
  repo. Here the art lives in the sources, not in a patched ROM: skip its part on
  putting art in a ROM. For a card animation only its drawing rules apply.
