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
over the duel board when their effect happens. The switch is `MOD_CARD_ANIMATIONS` in `include/mods.h` (on in
`make MODS=1`, absent from the retail build).

Hourglass of Life, Jinzo, Crush Card Virus, Obelisk the Tormentor, Hoshiningen,
Witch's Apprentice, Swords of Revealing Light and Spellbinding Circle have one
of their own. Twenty-three more are [shows](#shows), built from shared pieces.

## Player Flow

1. The card is turned face up.
2. The info bar and cursor disappear and the board turns a deep teal.
3. The card's animation plays. Partway through, the board shows the effect's
   result (the new ATK and DEF for Hourglass of Life, the destroyed Traps for
   Jinzo).
4. The board's colours return. There is no text box: the animation says what
   happened.

Hourglass of Life: the winged hourglass from the card art flies out of the
card, hovers on steady wing beats while its sand runs down, raises its wings,
sends its light to each of the owner's monsters with one strong stroke, and
climbs away leaving a few feathers. The body is rigid and only the wings move
against it. It takes under three
seconds at normal speed, including a short still moment while the art is cut
up.

Jinzo: it grows out of the card as one figure, its eyes light up, a sight
locks on to each Trap in the other player's back row, beams run from its eyes
to them, they shatter, and it draws back into its card. There are as many sights and beams as there are
Traps, wherever they are, and the board slides if their row is near the edge of
the screen. Other cards in that row are left alone. It takes about two and a
half seconds. Jinzo's effect is continuous, so this plays on its own whenever it
finds a Trap to destroy, for either player.

Crush Card Virus: the card's big virus grows out of it, throws off small ones
that circle it, and one flies to each of the other player's monsters with 1500
ATK or more, swells on it and bursts. The rest shrinks back into the card, which
then goes to the graveyard. It takes about two and a half seconds.

Obelisk the Tormentor: the god rises out of its card and roars with its arms
flung wide, gathers light in its fists and punches at the other side with one
and then the other, which destroys their monsters (Ra survives), -4000 is struck
up on their side, and it sinks back into the card. It takes about two and a half
seconds.

Hoshiningen: the star tumbles out of its card with its ribbons waving, rocks and
kicks its boots, turns a cartwheel and flings gold stars at the LIGHT monsters
and blue ones at the SHADOW monsters. Each gets an arrow up or down as its ATK
and DEF change.

Witch's Apprentice: she rises out of her card, opens and beats her wings, draws
the broom back and sweeps it, sending violet orbs to the SHADOW monsters and
dark ones to the LIGHT monsters, with the same arrows.

Both effects are continuous and are worked out again after every move, so the
animation plays only when the card is first turned face up. After that the
effect applies with no text box. The other player's face-down monsters get no
arrow, so their attribute isn't given away.

Swords of Revealing Light: the seal and three swords on the card rise out of it,
the seal spins up, and the swords fly over to the other side. They hang above
the monsters, fall one after another and stand joined by bars of light while the
face-down ones are turned up. There is a sword to each of their monsters, and
never fewer than three. The card then goes to the graveyard.

Spellbinding Circle: the circle on the card rises out of it, its wheel of
jewels turning one way and its middle the other. It swells, then throws a small
circle onto each of the other side's monsters. The circles close, the new ATK and
DEF appear with a down arrow, and everything sinks back. The card then goes to
the graveyard.

### Painted effects

Nineteen cards are painted in one shared style and share their machinery. Each is
its card's art come alive as a few looping or one-shot 96x96 frames, shown large
over the dimmed board: the card flies out of its slot, opens into the picture,
the picture does what the card does to the cards in play, and folds back into
the slot.

| Script | Cards | What happens |
|---|---|---|
| `card_anim_burn.c` | Sparks, Hinotama, Final Flame, Ookazi, Tremendous Fire, Restructer Revolution | 2 to 8 fireballs fly at the life points and the damage comes up |
| `card_anim_trap.c` | House of Adhesive Tape, Eatgaboon, Invisible Wire, Acid Trap Hole, Widespread Ruin, Torrential Tribute | tape hauls the attacker into the house, jaws bite, wires cinch and cut, it sinks in the pool, a cloud blows it apart, water sweeps the row away |
| `card_anim_spell.c` | Stop Defense, Heavy Storm, Cyclon Laser, Beckon to Darkness, Dragon Capture Jar, Dark Necrofear, Castle of Dark Illusions | a white X makes defenders stand, the whirl takes the field, the beam powers its monster, the claw drags one away, threads pull dragons into defence, she carries a monster across, darkness hides the row |

The frames come from `tools/mods/gen_{burn,trap,spell}_frames.py`, painted with
`tools/mods/fxkit.py` (looping turbulence, fields of heat, outlined figure
parts) on `fxrender.Canvas`. `--sheet out.png` shows every frame.
`card_anim_fx.c` puts a frame on screen.

Dragon Capture Jar and Castle of Dark Illusions are continuous, so theirs plays
only when the card is turned face up. Traps play when they spring.

### Drawn figures

Reaper of the Cards has a script of its own. The figure is drawn for the animation, in its colours and pose, and played frame
by frame. `tools/mods/gen_reaper_frames.py` poses a small rig (robe, hood,
two-bone arms that reach for the scythe's shaft) and writes each frame as LZ77
compressed tiles: 47 frames of 96x96 pixels, about 92 KB. The script unpacks one
frame ahead and `CardAnim_QueueTiles` copies it to the sprite tiles in the blank
that shows it. Run the generator with `--sheet out.png` to see every frame.

Pot of Greed has its own too (`card_anim_pot.c`, `gen_pot_frames.py`, about
90 KB). The card draws two cards, and in its lore the pot is alive and bursts
once a hand that reached into it comes out: the pot chuckles, a hand goes in
behind the rim, draws two cards, the eyes snap open, it cracks and shatters while the hand holds
the cards clear, then
the cards drift into the
hand slots they fill and the shards fall back into the card. The board slides
down to show the hand, and each card turns over on the way and settles as the
hand's own sprite (`drawn` in the context, `CardAnim_CardSprite`,
`CardAnim_TakeCard` and `CardAnim_ReturnCard`). The hand is a
separate sprite behind the figure, which is how the fingers vanish inside.

Final Destiny has its own too (`card_anim_destiny.c`, `gen_destiny_frames.py`,
about 32 KB), in the same style. The board goes dark, the card flies up out of
its slot, turns to a point of light and drops; after a white flash the mushroom
cloud from its art goes up, and a ring of fire throws every card it reaches
(`gone` in the context lists every sprite the effect removed), with the board
sliding to the hand and then the far side. The cloud comes apart into smoke and
embers. God cards are not in the list, so they stay.

Dark Hole has its own too (`card_anim_hole.c`, `gen_hole_frames.py`, about
32 KB), and is the model for the shared style. The board goes almost black, the
card flies out of its slot and becomes a knot between the rows, and lightning
bursts it open into a slanted whirl. Each monster the effect removed is torn off
as its own sprite (`gone`, `CardAnim_CardSprite` and `CardAnim_CardAngle`, so
upside down and defending cards start as they lay) and circles the whirl, passing
behind and in front, on its way in. The whirl closes to a line, sparks and sends
out a ring as the board comes back.

Monster Reborn has its own too (`card_anim_reborn.c`, `gen_reborn_frames.py`,
about 20 KB). The ankh from its art rises out of the card, hangs before turning
blue rays over the zone to be filled and plunges into it; a dome of light opens,
the monster rises out of the pool and the dome falls apart in drops. The zone
the effect filled is `raisedCard` in the context: its sprite is taken off in the
prepare step and given back once it has risen. With nothing to bring back, the
card plays its text as before.

The Inexperienced Spy has its own too (`card_anim_spy.c`, `gen_spy_frames.py`,
about 11 KB). The spy from its art pops out of the card, the board slides to the
other hand, and each card turns face up as his light reaches it. The faces and
backs are drawn into the player's hand slots' tiles while that row is off the
screen (`CardAnim_SlotSprite`, `CardAnim_LoadSlot`); the hand is redrawn at the
end. When the opponent plays it, the hand at the bottom is read instead.

Brain Control has its own too (`card_anim_brain.c`, `gen_brain_frames.py`,
about 5 KB). The brain from its art rises out of the card and beats, its two
green hands (one drawing and its mirror) go out to the monster being taken,
close on it and drag it across, turning it round, to the zone it now holds
(`gone` and `raisedCard` in the context).

Dian Keto the Cure Master has her own too (`card_anim_keto.c`,
`gen_keto_frames.py`, 24 drawings, about 50 KB). The card lies down into a pool
of light and she rises out of it as on her card, the orb in her hands. It swells
twice, she opens her hands, and it flies to the life points of whoever played
her, which count up on the board while the gain comes up over them; she sinks
back into the light. She stands on the card, or beside it where she would cover
the life points. For the opponent the board slides down and she stands on their
side, and the orb goes to their figures on the right. It takes about 1.7
seconds; the length of each beat is a constant at the top of the script.

Raigeki has its own too (`card_anim_raigeki.c`, `gen_raigeki_frames.py`, 35
drawings, about 130 KB). The card throws a bolt up out of its slot and the sky
goes dark in rain as the board slides to the other side. A faint bolt feels its
way down, and then the strikes come four frames apart, one to each monster
destroyed: the card cracks in the light and flies to pieces as the next one
lands. After a short dark breath the greatest bolt, the one in its art, takes
the last, fails, and strikes again down the same path; the light comes back while
the sparks fall. God cards are not in
the list, so they stay; with nobody to destroy, the bolt goes into an empty
zone. It takes under a second, and four or five monsters share fewer pieces and
sparks to stay within the sprites. A new drawing goes up every tick, so they are
stored plain: there is no time to unpack one.

Time Wizard too (`card_anim_timewizard.c`, `gen_timewizard_frames.py`, 26
drawings, about 70 KB). The card turns edge-on over a clock dial and he leaps out
of it, winds himself up, and throws up his staff. A curl of time flies from its
wheel to each card that grows old, in turn: a dial opens under it, its hands race
round, and the card whirls up on it, faster and faster, until it is edge-on and
comes round as the card it becomes. He bows and leaps back into his card. The
cards are those the effect changes, his owner's Baby Dragons and Dark Magicians;
a face-down one of the opponent's changes without being shown. With nobody to
age, the wheel sputters and he shrugs. It takes about 1.6 seconds with two cards.
The dials are drawn lying flat, because a sprite squashed at run time
costs the double-size box and four of them on one line lose the cards beside them.

### Speed and turning them off

Pressing R in the duel B menu cycles x1, x1.5, x2 and off; the bottom right place
shows the choice until the cursor moves. (With `MOD_SURRENDER` off, that place
is an `Anim x1` entry instead, chosen with A.) System > Card Animations in
the debug menu (R on the overworld) turns them on or off and keeps the speed. The
choice is stored when the player saves (`src/mods/extra_save.c`). While they are
off, `CardAnim_Has` and `PlayCardAnimation` say FALSE and each effect runs with its
text boxes as in the retail game. Summon animations are a separate mod and stay.
A faster speed shows fewer of a
script's frames, so scripts need no changes; unpacking the card art takes the
same time at any speed.

## Adding a Card

`tools/mods/preview_anim.py SCENE` builds a throwaway copy of the game that
starts in a duel with the cards of the scene, drives it and writes a video and a
sheet of frames to `/tmp/anim-preview/`, in a few seconds. `--walk` also writes
every frame enlarged, in order, and a list of what changes. Add a scene for a new
card to `tools/mods/preview/scenes.py`.

Parts that move on their own (arms, fists, wings) read as alive far better than
one picture that grows and shrinks: cut them out separately.

Animations are built from the card's own art.

1. Trace the parts that should move independently, in art pixels (the art is
   80x80), in a script like `tools/mods/gen_hourglass_gfx.py`. It lists one
   outline per part and draws the small effect sprites (glow, sights, shards);
   `tools/mods/card_anim_gfx.py` turns both into C. No card art is stored: the
   parts are cut from it while the game runs. Get the art as an image with
   `tools/mods/dump_card_art.py CARD_ID art.png`, and run the generator with it
   to preview the cuts.
2. Write `src/mods/card_anim_<card>.c` with two functions taking a
   `const struct CardAnimContext *` (the centre of the activating card, and
   the centres of the cards the effect acts on): one prepares, with the board
   still, and one plays.
   Load every graphic and do all art work while preparing. Work done while
   playing shows as dropped frames.
3. Declare them in `include/card_anim.h` and add a line to `sCardAnims` in
   `src/mods/card_anim.c`.

A monster effect with an animation has its text box skipped in
`ActivateMonsterEffect`, so an effect that needs the box to explain itself
should show it some other way.

The caller of `PlayCardAnimation` chooses the targets: at most ten zones (both monster rows), with
the empty ones skipped. Scripts loop over `targetCount`, so they follow the
board.

The effect itself runs while preparing, through the `apply` argument of
`PlayCardAnimation`; the script calls `CardAnim_RevealBoard` when its result
should appear. So an animated effect must only change the duel's state, with no
screens of its own. Cards it removes from the field disappear at the reveal;
it must not add any (only the tiles of cards already on screen are copied).

| Call | Use |
|---|---|
| `CardAnim_LoadArt`, `CardAnim_ArtPixel` | Unpack the card art, and repaint it (the draining sand). |
| `CardAnim_ArtPalette` | Reduce the colours of some parts to one 16-colour palette. |
| `CardAnim_UploadLayer` | Cut a part out of the art into a sprite, 32 pixels wide. |
| `CardAnim_RenderLayer` | The same into memory, to upload later (the stages of the sand). |
| `CardAnim_SetPalette`, `CardAnim_Upload` | Load drawn graphics to a tile slot, `CARD_ANIM_TILE(col, row)`. |
| `CardAnim_Frame` | Wait for the next frame and show the sprites. |
| `CardAnim_Sprite` | Place a sprite by its centre. |
| `CardAnim_AffineSprite` | The same, with separate width and height scale (squash and stretch) and rotation. |
| `CardAnim_FlatSprite` | A round or turning thing lying on the board: turned first and then pressed flat (a dial's hand). |
| `CardAnim_TilesQueued` | Whether this frame's tile copy is taken already. |
| `CardAnim_Hide` | Remove a sprite. |
| `CardAnim_Line` | A stretched beam between any two points. |
| `CardAnim_JitterCard`, `CardAnim_HideCard` | Shake or remove one of the target cards. |
| `CardAnim_CutCard`, `CardAnim_CardPiece` | Cut a field card into pieces with drawn masks, and place a piece. |
| `CardAnim_RevealBoard` | Show the field cards as the effect left them. |
| `CardAnim_TintApart` | Tint the board and the cards on it by different amounts. It takes a good part of a frame, so call it only when an amount changes. |
| `CardAnim_TintBoard`, `CardAnim_Shake` | Colour flashes and screen shake, shown with the next `CardAnim_Frame` so neither tears. |
| `CardAnim_LifePoints`, `CardAnim_ShowLifePoints`, `CardAnim_TintLifePoints` | Where a player's life points are on the board, other figures in their place, and a tint of their own (`healed`, `healedPlayer` and `lifeBefore` in the context). |
| `CardAnim_FxNumber` (`card_anim_fx.h`) | Load the figures of a gain or a loss. |
| `CardAnim_Lerp`, `CardAnim_Sin`, `CardAnim_Cos` | Movement. |
| `CardAnim_EaseOut`, `CardAnim_EaseInOut`, `CardAnim_Mix` | Easing from one value to another. |
| `CardAnim_Pan` | How far to slide the board to bring the targets into view. |

The screen can only draw about eight large rotated sprites on one line; past
that the higher ids lose pieces.

Budget: 48 sprites, 24 matrices, three palettes, and the tiles in columns 0-15
of rows 0-11. A context also lends 1 KB of working memory (`work`) and 4 KB for
sprites cut ahead of time (`frames`). An animation cannot be skipped.

The player darkens the board before a script and lights it after. A script that
should start at once sets `ownDusk` in its `sCardAnims` row and does both
itself. `CardAnim_QueueTiles` holds one copy per frame: a second call in the same
frame replaces the first.

Scripts must not use static variables: the mods sections in `ldscript.ld` hold
code and constants only. The card art is unpacked into the shared scratch
buffer.

A card that is not dispatched by one of the hooks above needs a call to
`PlayCardAnimation` where its effect is run, with its own zone as `source`.

## Size

Each animation adds 5 to 8 KB to the ROM: about 3 to 5 KB of script and 2 to 3 KB of
masks and drawn sprites. The painted effects are about 15 KB a card (270 KB
for the nineteen), Raigeki is about 130 KB, Time Wizard about 70 KB, and all
animations together about 870 KB. The shared player is
about 8 KB, once. No card art is
stored, as parts are cut from the art the game already has.

## Code Locations

| Responsibility | File |
|---|---|
| Player, art cutting, tint and shake, card table | `src/mods/card_anim.c` |
| Script interface | `include/card_anim.h` |
| Hourglass of Life script | `src/mods/card_anim_hourglass.c` |
| Hourglass of Life parts and sprites (generator and output) | `tools/mods/gen_hourglass_gfx.py`, `src/mods/card_anim_hourglass_gfx.c` |
| Jinzo script | `src/mods/card_anim_jinzo.c` |
| Jinzo parts and sprites (generator and output) | `tools/mods/gen_jinzo_gfx.py`, `src/mods/card_anim_jinzo_gfx.c` |
| Jinzo hook | `Jinzo` in `src/duel/permanent_effect.c` |
| Crush Card Virus script, parts and hook | `src/mods/card_anim_crush.c`, `tools/mods/gen_crush_gfx.py`, `EffectCrushCard` in `src/duel/spell_effects.c` |
| Obelisk script and parts | `src/mods/card_anim_obelisk.c`, `tools/mods/gen_obelisk_gfx.py` |
| Hoshiningen and Witch's Apprentice script and parts | `src/mods/card_anim_field.c`, `tools/mods/gen_field_gfx.py` |
| Hoshiningen and Witch's Apprentice hook | `AnimateFieldBoost` in `src/duel/permanent_effect.c` |
| Swords of Revealing Light script, parts and hook | `src/mods/card_anim_swords.c`, `tools/mods/gen_swords_gfx.py`, `EffectSwordsOfRevealingLight` in `src/duel/spell_effects.c` |
| Spellbinding Circle script, parts and hook | `src/mods/card_anim_binding.c`, `tools/mods/gen_binding_gfx.py`, `EffectSpellBindingCircle` in `src/duel/spell_effects.c` |
| Painted effects (scripts) | `src/mods/card_anim_burn.c`, `card_anim_trap.c`, `card_anim_spell.c`, `card_anim_fx.c` |
| Painted effects (frames) | `tools/mods/fxkit.py`, `gen_burn_frames.py`, `gen_trap_frames.py`, `gen_spell_frames.py` |
| Dian Keto script and frames | `src/mods/card_anim_keto.c`, `tools/mods/gen_keto_frames.py` |
| Raigeki script and frames | `src/mods/card_anim_raigeki.c`, `tools/mods/gen_raigeki_frames.py` |
| Time Wizard script, frames and hook | `src/mods/card_anim_timewizard.c`, `tools/mods/gen_timewizard_frames.py`, `PlayMonsterAnimation` in `src/duel/monster_effects.c` |
| Life points on the board | `src/mods/duel_hud.c` |
| Speed entry in the duel B menu | `src/duel/code_80421CC.c` (`gCardAnimSpeed` in `asm/ram_map_ewram.s`) |
| On/off entry in the debug menu | `src/mods/debug_menu.c` |
| Saved setting | `src/mods/extra_save.c` |
| Hook for monster effects, text skip | `ActivateMonsterEffect` in `src/duel/monster_effects.c` |

## TODO

- Animate more cards.

## Limitations & Bugs

- No animation in link duels, so the two consoles stay in step.
- Parts are traced by hand, so another art needs its own masks.
