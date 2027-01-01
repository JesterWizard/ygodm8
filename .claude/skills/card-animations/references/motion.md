# Moving it

Times are frames at 60 a second.

- **Something within 8 frames.** The used card opens, and light or the hero is already coming out of it.
- **Overlap.** Dim in 6 to 8 frames while the hero arrives. Undim while the last bits leave.
- **Weight.** A small move the other way, a fast act, a hit, a settle. Ease hard; nothing moves at one speed. On the
  hit: hold 2 or 3 frames, shake the field 2 or 3 dots for at most 10 frames, throw a burst, settle. The field's
  picture must reach past the screen's edge by as much as it shakes, or the shake bares a strip there (the kit has 4
  dots to spare on the left and on the right).
- **A breath before the biggest hit.** For 4 to 6 frames nearly everything goes dark or still. It makes the hit twice as
  strong and costs nothing.
- **Arcs and drag.** Things travel on curves, lead with one part and drag another. What is thrown is fastest at the hand
  and slows down; what falls gets faster. Soft things stretch on fast moves and squash on landing; ice, steel and stone
  crack or dent.
- **Stagger.** Several targets go 3 to 6 frames apart, and the last or the greatest gets the strongest hit.
- **Real frames.** A new drawing of the hero or the force every 2 to 4 frames: opening, reaching, gripping, letting go.
  One picture that grows, slides and shrinks looks like cardboard, and is the first thing people call stiff.
- **Hold the best picture** for at least 14 frames with small life in it: a flicker, a breath, drifting sparks. More
  than about 20 frames without a new event is dead time.

## Show the choosing

When the rule picks (at random, the strongest, the nearest), the picking is a beat of its own: something passes over the
cards that were in question, slows down, stops on the one it takes, and that card answers with a lit rim before anything
hits it. A chance result (a coin, a die) must be seen as a result: a miss needs its own clear picture.

**When it picks by a number,** the number gets a height, and every card in question is held against it: flames as tall
as each attack for "the strongest", water as deep as the limit for "1500 or less". One scale for the whole board, small
enough that nothing covers a tip. Size and weight are no measure of it: a huge monster can have a low attack.

## Touch

What hits, grips or carries a card touches it, on the frame where the card starts to move, and the two move as one from
then on. Hands close on the card's edges, jaws on its corner, a shot goes in at a point and the card jerks away from
it. A gap between the two, or a card that turns by itself between two still hands, takes the life out of the scene.

**The rule decides who is touched, nature decides what happens to it,** and it happens on the frame of the touch. Wind
takes a leaf and leaves a rock; if the rule moves something heavy all the same, it drags and lands hard. Water lifts and
carries, fire starts at an edge and eats its way in. Everything that one force touches answers in the same way, each by
its own weight, and in the order the force reaches it: the storm takes the nearest card first. Only a rule that goes one
by one, each hit waiting for the last, sets the order itself.

What the rule spares stays still. If it stands in the middle of a stream, the water piles up before it, parts and closes
again behind it. Water that runs through it looks like a hit that failed.

## The cards take part

- **A destroyed card blows up.** Within about 20 frames of the hit: the card jerks, light breaks out of it from where
  it was hit, it flies apart in 6 or more pieces that still carry its picture, a ring of dust or smoke rolls outward,
  the pieces fall and fade, the place is empty. What hit it sets the color and the direction: a shot throws the pieces
  away from the shooter, lightning chars them, a storm tears them. The blast comes out of the card; one drawn over a
  whole card, which is then gone, hides the best moment.
- A returned, taken or turned card stays whole and readable, and is seen travelling to where it goes.
- Untouched cards stay visible, and still but for the shake of the whole field. What passes covers their numbers for
  about 8 frames. A big hero may cover a neighbor for as long as it stands there; the notes say which one, and how long.
- The card of a monster that has stepped out shows its picture without the monster until it is back.
- When light would erase a card under it, draw the card in front of all of that light.

## Changes and exits

- Nothing appears or vanishes from one frame to the next except in a hit. And nothing is swapped for another drawing
  under cover of a puff or a flash: a cover hides the moment, not the difference. Only a card that turns edge-on may
  come back with its other side, and it is edge-on at 2 or 3 dots wide, not at 9.
- Everything you brought in leaves for a reason: it folds, flies off, burns down to sparks, sinks back into its card.
- The last frame is the finished board, dot for dot.

## Frame by frame

At full speed a fault that lasts one frame is felt, not seen, and whoever made the scene looks past it. The owner steps
through and finds it. So walk every scene from the first frame to the last: all frames, in order, enlarged, on both
sides (a test scene may have only one; say so). Looking at chosen frames is how the faults below got through.

**When:** on the first version that moves, again after a few rounds of fixes, and always before the owner sees it. After
a small fix in between, look at the frames it changed; `node kit/walk.js <id> compare <folder of the version before>`
names them.

`node kit/walk.js <id>` lays the frames out in pages and lists what changes from each frame to the next. Open every
page. Is everything there? Look for a bare strip along the screen's edge, a hole in a drawing, a tail or a wing cut off
straight by the edge of its box, a thing that pops in or is suddenly gone. Then ask of every pair of neighbors: **what
changed, and what in the picture made it change?** Pick a few marks, such as a fold in the cloth, a highlight or the tip
of a flame, and follow them dot by dot. From one frame to the next a mark moves a little, fades or gets covered. It
never jumps, and it is never just gone.

Write the cause of each change behind `why:`. "The next drawing starts" is no cause. "The lantern's light reaches the
card" is one, if the picture shows the light getting there. A change without a cause is a fault: fix the scene and
walk it again, until `node kit/walk.js <id> check` passes. The list marks what looks sudden with "!", but it only
measures: it misses things, and it suspects good frames. Enlarge the frames of every "gone at once" before you wave it
off: twice one was called harmless, and twice it was a fault. ("65% of it differs" is the share of a thing's dots that
find no dot of a like color in their place or beside it in the next frame.) A line without "!" needs one sentence for
the whole picture. A line can hold a good change and a bad one: write both. Whoever only checks and may not fix writes
`FAULT:` and what is seen; that walk is done when every line has a cause or a `FAULT:`, and `check` stays red until
the fix. For a grip, an edge or a gap, `node kit/walk.js <id> close 56-61` puts those frames side by side, up to eight
times enlarged.

Two things keep the list short. Cards with the same picture, face-down ones above all, get mixed up, and the list
reports jumps that nobody makes: give each card the scene moves the place it came from, `card(name, x, y, {who:
'1,3'})`, and it is followed by that, even when it turns over. And most lists hold a few kinds of cause many times
over: write each kind once, and `node kit/why.js <id>` fills it in wherever the list has that change, with a "?" until
you have looked there.

Then the breaks between pieces of one thing: `node kit/walk.js <id> seams <the pieces>`, as for the still
([drawing.md](drawing.md#things-that-share-the-frame)), on every board you walk; `seams none` says that nothing in the
scene is made of more than one picture. Pieces that fitted there can come apart once each has its own
drawings, its own strength of light or its own way to go.

A thing keeps its shape, texture, color, place and layer until something acts on it:

- **One thing, one look.** Four puffs of fog turned into entirely different fog as a machine landed; gray smoke turned
  into purple flecks. A thing is one drawing from its first frame to its last. It gets thicker or thinner, opens or
  closes, and each new drawing takes the last one a step further; it never becomes another one.
- **What moves through something moves it too.** A machine that takes off drags the fog up, tears it, leaves a gap that
  closes. It does not slide through fog that stays behind as it was.
- **What is held moves with what holds it,** and only then. A caught card slid along the beak while the beak stood
  still. Pin one point of the card to one point of the beak and work out the rest from there.
- **One thing, one layer.** A cloud, a wave or a beam lies in front of the cards with all of it, or behind them with all
  of it. A card that lies over one end of a cloud and under the other looks sliced into it. Where there is room, the
  effect covers no other card at all; where it has to overlap a neighbor, all of it goes in front. Nothing changes from
  behind to in front while the two overlap: a wave takes a card up on the frame its water first touches it, and what
  circles on a rim changes sides at the rim's ends. The one exception is a grip: fingers before the card, palm behind
  it.
- **Coming and going take frames.** Out of the water the crown comes first. A figure printed on a card lights up in its
  place there, then grows out of it. A ring of ripples breaks up. The tail of a shot follows it into the hit. Only the
  flash of a hit may be there at once.
- **The way back is drawn too.** After a throw, a strike or a landing the body needs drawings on its way to rest, and
  what comes back comes back the way it went.
- **Light over light leaves a hole.** The console mixes a see-through sprite with the field only, so a halo cuts a dark
  bite out of the flame behind it. Let the one end before the other gets there. Where two must stand together, the
  weaker one lies behind, the front one has no dark rim, and neither is scaled so far that its parts gape.
- **The field counts too.** Darkened and tinted at once, its few colors round against each other: the whole screen turns
  greenish for a frame, or its grid is gone, or it shimmers from hue to hue all the way down although nothing in it gets
  brighter. `node kit/fade.js` finds the steps on which red, green and blue fall together. Give it the tint's color, and
  play one step a frame at most.

After the fixes, run the limits check and the random boards again: fixes cost sprites. Three seeds will do while you
work (`node kit/anyboard.js <id> 60 1-3`), but take 35 for each side before you hand the scene over (`1-35`, a few
minutes): the boards that break a limit can be rare. The tool prints the fullest board and what fills it; make that
board an entry of its own and look at it. If every sheet is taken and the walk asks for one more drawing, merge the
two drawings that differ least and use the free place.

**A scene that saves on a full board is two scenes.** To stay inside the limits, a wave tumbled the cards of a full
board in a cheaper way than those of the demo board: they snapped to thin strips, and one was gone in mid-fall. The
demo board never showed it. So look through `run` for every condition that hangs on the board: a full one, cards that
stay, a single card, the used card at the far end. Give each an entry of its own in `scene.js` (`<id>_full`,
`<id>_stay`), every card with another picture, or with a `who` (above), so that the list can tell them apart. Add them
before you fill in any list, because a change in `scene.js` outdates them all. Then walk them like the rest.

**Work the beats out from the board, in one place.** When the number of targets decides how long the scene is, one
function takes the board and gives every beat and the length, and `run`, `len` and `make` all ask it. The more
targets, the shorter the wait from one hit to the next: one scene took 12 frames for up to three, 8 for four or five
and 6 for more, and a longer breath before the last. The same function decides when a board is crowded and gets the
lighter version. Save on what is small and many: fewer pieces that turn, less dust and gone sooner, bursts that aren't
enlarged, a shake only at the last hit. The hit itself and the card's own pieces stay.

Then the true speed. Stepping shows what is wrong in a frame; only speed shows what is dull, hectic or over too soon.
If you can see stills only, say so in your report, so that the owner knows nobody has watched it move yet. When the
owner has set another speed, the frames are new ones: walk them again, and run the limits and the random boards again.

## Easy on the eyes

One white flash at most, under half strength. Light up the field in its own colors rather than whitening it: white over
a dimmed field is fog, and it makes the loudest beat the palest. Never more than three flashes in a second.

## True

Show what the effect does and nothing else. If only one card is hit, only one card is aimed at. A shot that visibly hits
a card and does nothing to it reads as a failure, so aim salutes elsewhere or leave them out.

## The other side

When the opponent plays it, the scene comes from their side. Swap top and bottom. Faces, bodies and lettering stay
upright, and what falls still falls down. Left and right are the game's to decide: look up which columns face each other
before you swap them. Then go through the brief's WHERE line again, because the mirrored place can mean something else.
A line that keeps two sides apart belongs between them for both players; in one scene it lay behind the very monsters it
should have stood in front of, on one side only, and it was nearly missed.
