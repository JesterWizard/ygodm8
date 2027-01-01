# This project: ygodm8, `mods` branch

What the skill leaves to the project. Lucy's `SKILL.md` is kept as they wrote it.

- **Also read** `.claude/skills/card-effect-animation/SKILL.md` (what Lucy has
  said about the look, and the pitfalls met) and
  `documentation/duel-card-animations.md` (engine calls, hooks, budget, files).
- **Not here yet**: the files SKILL.md links under `references/` and `kit/` were
  not uploaded with it. Until they are, use this instead:

| SKILL.md names | Use |
|---|---|
| `kit/` drawing tool | `tools/mods/fxkit.py`, `fxrender.py`, `figlib.py` and a `gen_<card>_frames.py` |
| screen simulator, limits check, GIF maker | `tools/mods/preview_anim.py SCENE`, which plays the real game and writes a video and a sheet; scenes are in `tools/mods/preview/scenes.py` |
| `references/brief.md` | the LOOKED AT note at the top of the generator, and the story at the top of the script |
| numbers the owner can change | the tick constants at the top of `src/mods/card_anim_<card>.c` |

- **The card's picture** is the game's own 80x80 art
  (`tools/mods/dump_card_art.py`). The printed card's art is often a different
  picture: Dian Keto's is.
- **Both sides**: `_theirs(...)` in `scenes.py` plays a spell as the opponent.
- **Limits**: 96x96 figure in 15 colours plus two more palettes, 48 sprites, 24
  matrices, tile columns 0-15 of rows 0-11.
- **The `sprites` skill** is written for another ROM hack (`romhack/`, Python
  3.14 on a PC, its own validator and palette banks). Here only its drawing
  rules apply: open the references first, keep to the palette, go through the
  drawing square by square, show the owner before it is final.
