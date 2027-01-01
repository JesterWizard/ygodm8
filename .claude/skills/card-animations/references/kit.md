# The kit: drawing, simulating, checking

Needs Node 18 or later and Python 3.10 or later with numpy and Pillow. It simulates a Game Boy Advance card duel:
240x160 dots, 15-bit color, five columns and four rows of 32x32 cards.

## Contents
Set up; Commands; Art (`ink.py`); Scene (`gba.js`); What the console can do; Numbers the owner can change

## Set up

Make a work folder with the kit in `kit/` and one folder per scene in `scenes/`. Leave the skill's own copy alone.

```
mkdir -p work/scenes && cp -r <this skill>/scripts work/kit && cp -r work/kit/example/hail work/scenes/hail
cd work && python3 kit/standin.py && python3 scenes/hail/art.py && node kit/strip.js hail
```

`standin.py` writes `kit/base.json`:
plain fields and plain cards in place of a real game's pictures. Its `CARDS` and `FIELDS` lists name them; add your own
names there. A name ending in `_d` is a card lying Set, `back` is the opponent's hidden card. The `hail` example shows
how the parts fit together, for both sides; read `art.py` and `scene.js` once, they are short. Its two lists,
`hail-walk.txt` and `hail-theirs-walk.txt`, show what a finished walk looks like.

## Commands

| Command | What it does |
| --- | --- |
| `python3 scenes/<x>/art.py` | draws the pictures: `sheet.json`, and `look/sheet.png` to look at |
| `node kit/strip.js <id>` | about 20 numbered frames in one picture, in `scenes/<x>/look/` |
| `node kit/strip.js <id> 24 2 12 4 2` | from frame 24, every 2nd, 12 of them, 4 across, double size |
| `node kit/strip.js <id> check` | the console's limits over the whole scene |
| `node kit/busy.js <id>` | how full the fullest line is in every frame, and which sprites fill it in the worst three; `busy.js <id> 42 43` for these frames |
| `node kit/anyboard.js <id> 60 1` | the scene on 60 random boards (the scene brings a `make`, see `hail`), and what fills the fullest line of them all; the last number is the seed, `1-35` runs 35 of them |
| `node kit/walk.js <id>` | every frame, enlarged, in pages (`look/<id>-walk-1.png` ...), and `<id>-walk.txt`: what changes from each frame to the next, with room for the cause |
| `node kit/walk.js <id> 3` | the same with larger pages, for small figures |
| `node kit/walk.js <id> close 56-61` | these frames side by side, up to 8 times enlarged, for grips, edges and gaps; `x,y,w,h` behind it picks the part of the screen |
| `node kit/walk.js <id> seams a,b/c,d` | where the pictures `a` and `b` meet `c` and `d` as pieces of one thing (`a,b,c`: all of them among each other; `fog*`: all that begin so). The hardest breaks on every field, enlarged in `look/<id>-seams.png`, and `<id>-seams.txt` with room for why each may stay. Without names: which pictures touch most. `seams none`: nothing here is made of more than one picture |
| `node kit/walk.js <id> compare before/hail stone,s.ev` | what differs from an older version, whose `scene.js` and `sheet.json` lie in that folder, thing by thing, and the frames that differ most in `look/<id>-compare.png`. With names of what you meant to change, it fails if anything else did |
| `python3 kit/squares.py --scene <id> --at 12,30,48 --out <folder>` | these frames in enlarged squares, each beside the frame before and after it, only the squares that changed: for the check [square by square](squares.md) |
| `node kit/why.js <id>` | fills causes that come again and again into the list, from `scenes/<x>/why.txt` (its first lines say how), each with a "?" until you have looked |
| `node kit/walk.js <id> check` | whether both lists are complete, every line with its reason, and whether the scene has changed since |
| `node kit/fade.js <field> 8 4 4,9,15` | the steps on which a field gets dark (8 of 16) and tinted (4 of 16, toward that color) without a shimmer, ready to paste, and how far the hue moves on each. If one step moves it much farther than the rest, try an end one step lighter or darker |
| `node kit/motion.js <id>` | dead stretches, light, flashes |
| `node kit/covers.js <id>` | untouched cards that the scene hides |
| `node kit/leftover.js <id>` | what still differs from the finished board in the last frames |
| `node kit/gif.js <id>` | the GIF for the owner, three times the size, true speed. It starts 14 frames before the scene and shows 50 frames a second, so frame n of the GIF is about frame 1.2 n - 14 of the scene |

## Art (`ink.py`)

- **2D shapes** are distance fields, negative inside: `circle ellipse box seg curve poly ring starpts`, put together
  with `join cut both melt turn`. `puff(d, depth)` lights a flat shape as if its edge were rounded.
- **Solids:** `march(f, w, h, rot=...)` looks at a 3D field built from `cube ball can slab torus rotm` and gives
  `hit, normals, points`; light them with `phong` or `metal`.
- **Fire, water, cloud, stone:** `noise`, `fbm`.
- **Color:** `Pal(gold=[dark ... light], ink='#..')`, 15 colors a bank. `Pal.light(...)` makes a bank for light.
- **Picture:** `Art(w, h)`, `.lay(where, ramp, value)` from back to front, `.shadow`, `.erase`, `.done(pal,
  outline='soft', ink='ink')`.
- **Sheet:** `put(name, u, v, picture, bank, cel=n)`. Give the same name on several cels for real frame-by-frame
  drawing; `cel='all'` for what never changes, and for the stages of a burst that several cards go through at different
  times (`boom0` to `boom4`): there is only one sheet on the screen at a time.

## Scene (`gba.js`)

`scene(id, {len, field, cards, spent, target, gone, after, glow, still, run(t, s), make})`. A card is `[name, row,
column, degrees]`; rows from the top are 0 opponent's back row, 1 opponent's monsters, 2 yours, 3 your back row.
`after` lists the cards that are new on the finished board. Degrees: 0 for your cards, 180 for the opponent's as they
lie there (stand-ins have no up or down), 90 and 270 for Defense Position. `keep: 1` leaves the used card on the
field; `art` names the folder of the sheet when several scenes share one. In `run`:

- `s.add(...)`: the first one added lies in front. `pic(name, x, y, {k|kx,ky, a, fx, fy, pal, glow})`, `card(name, x, y,
  {...})`, `at(row, col)` for a place, `s.hide.add('row,col')` to take a card off the field and move it yourself.
- `{who: '1,3'}` on a `card` names the place it came from, so that the walk's list can follow it among cards with the
  same picture. `pieces` takes it in what `fn` returns, and `pic` takes it too: one beam among several.
- `pieces(card, x, y, degrees, fn)` breaks a card as itself; `fold` closes the used card; `burst`, `quake`, `flash`.
- Time: `prog(t, start, length)`, `mv(t, start, length, a, b, ease)`, `lerp`, `E.in3 out3 io back bounce`.
- Field: `s.dim`, `s.dimCards`, `s.tint={to:[r,g,b],e}`, `s.cel` (which sheet), `s.ev=[16,16]` (strength of light),
  `s.palfx={bank:{to,e}}` (fade a bank to a color), `s.cam` (scroll).
- Places: the columns' middles are x 40, 80, 120, 160, 200, the rows' y 0, 39, 89, 127 from the top. A card shows 24x32
  dots, so there are 16 free dots between columns and 7, 18 and 6 between the rows.
- The view: `cam:92` (normal) cuts the top row in half; a scene with `cam:76` shows all four rows, 16 dots lower. The
  kit darkens the bottom 18 lines, where the game writes its text; `s.bar=0` in `run` stops that during the scene. A
  game without a text line sets `bar:false` in `stage()` in its copy of `gba.js`.
- A card that stays on the board after its effect (a monster, say) gets no `spent`. While the hero is out of it, take it
  off the field in view: turn it edge-on in the hero's light, and open it again from the edge on the way back. A bare
  `s.hide.add` makes it vanish from one frame to the next.
- `over(run, slide)` is the opponent's side of a scene written as if the card were yours. It turns everything over from
  top to bottom, columns stay as they are, and the view moves `slide(t)` dots to their side. A picture sent with `up:1`
  stays upright. A scene that works out every path from `spent` and `target`, as `hail` does, needs no `over`.

## What the console can do

- One sheet of 128x96 dots at a time, five banks of 15 colors. Pictures on a sheet may not overlap, empty rims included.
- `check` allows 24 sheets a scene. That is a budget, not the console's limit: each sheet takes 6 KB of the game, full
  or nearly empty, so plan them in the brief's line ROOM. A scene that is worth more says so in `scene(...)`, with
  `sheets: 39`, and its notes name the cost.
- 98 sprites a frame, 27 different turns or scales, 1210 cycles a line.
- **A full line** is nearly always wide sprites that are turned or scaled. A plain sprite costs its width in cycles; a
  turned or scaled one 10 plus twice its width, and that width doubles when it sticks out of its box. A picture wider
  than 32 dots is several sprites: 64 wide and scaled, it costs 148. `busy.js` says what fills the line. So give the
  hero new drawings instead of turning or scaling it, keep light unscaled, and leave an empty rim in the box of what
  must turn. A full piece of 16 dots sticks out from about 5 degrees on: when a card breaks, let its pieces fly first
  and turn later. Run the random boards after every change of size.
- **Light only adds to the field.** A `glow` sprite erases whatever lies under it, the cards at rest on the field too,
  and it does so however weak it is: fade it out over a card, and the card blinks. So fog or smoke over a card wears
  thin by its drawings, with holes that grow. Where light crosses a card, take the card off the field with `s.hide.add`
  and add it yourself with `card(...)` before the light in the list.
- **One thing in a solid and a see-through layer** (fog on a machine and round it): what lies over another sprite has to
  be solid. While both layers show, darken the field and let at most a quarter of it through (`s.ev[1]` of 4 or less).
  Draw both from one ramp, the see-through one a level of 31 darker, for the bit of the field that still comes through.
  To blend the rim, ask the scene for every frame which picture lies behind each of the solid layer's outer 7 dots, and
  lead those dots step by step to its color.
- **A big body on one sheet:** give it one block, such as 96x96, in the same place on every cel, one pose a cel. The
  strip that is left holds the small things with `cel='all'`. A body that rises out of water or a card is drawn cut off
  at that line, pose by pose; the near half of the water, laid in front of it, lets the crown come up first. A body on
  two sprites gets a false "another drawing" in the walk whenever it crosses the line between them.
- **Thin parts** (beak, legs, blades): `outline='soft'` turns their own rim dark and eats them; `outline='out'` puts the
  ink outside. A picture scaled below half its size loses them between the dots: draw it small instead.
- All small cards share one palette: to light up a single card, draw a lit copy of it in one of your own banks. Let the
  light slide over the card from the side it comes from, in strips, and be full when the light is nearest. The lit copy
  laid over it whole is a change without a cause.

## Numbers the owner can change

The owner will want to change small things without asking: how fast the shots come, how strong a glow is, its color.
Write every new scene so that this needs no second pass through its code.

- **One table.** Every number that may change without a new drawing stands in `const SET = {gap: 12, glow: 1, ...}` at
  the top of `scene.js`, with a word on what it does: the length of each beat, the wait between two hits, the strength
  of a light, the size of a burst, how dark the field gets, the shake. Work every later frame out from the table; a
  frame number written out in the middle of the code stays behind when the beat before it gets longer.
- **Hand it over.** Give `scene(...)` three more fields, which the kit itself doesn't read: `set: SET`,
  `time: d => frames` (the length for this board, from the table) and `marks: d => ({glow: 20, shot: 37})` (the frame
  that shows each part best). `len` is `time` of the board as drawn.
- **Colors.** A light that should be able to change color alone gets a color bank of its own in `art.py`, as long as
  the five banks last. A color that two things share changes both.
- **Try the ends.** Run the limits check with each number at its smallest and its largest useful value, and with
  several at an end together. A number that breaks a limit gets a smaller range, or a plain warning beside its slider.
- **The page.** It loads `gba.js`, the scene and its pictures (they run in a browser as they are), plays the scene in a
  loop at true speed, and has one slider in plain words for each entry the owner cares about. Five or six are enough;
  the rest is folded away. A change shows at once, one tap compares it with the scene as drawn, another puts it back.
  It saves what the owner sets by itself and sends the exact numbers.
- **When numbers come back,** put them into `SET`, prove that the scene now equals what the page showed, and go through
  it frame by frame again: a new speed is a new motion.
