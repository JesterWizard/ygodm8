# Drawing the hero

Draw the hero alone, at true size, before anything moves. Put four things side by side after every round: the card's
picture, the photos you looked at, your drawing at true size, your drawing three or four times larger. Do at least three
rounds, each with one sentence on what is weakest, and fix that first.

## Look first

What to take from the pictures, for a body:

- the long line from the head to the tail or the heel, and how steeply it slopes;
- how long and how thick each part is, against one other part (the head, or the whole height);
- every joint: where it sits and which way it bends. The joint in the middle of a bird's leg, or low on a horse's hind
  leg, is its ankle. It points back;
- where each limb leaves the body, and what covers that place: feathers, a skirt, armor;
- feet, hands and claws: how many toes or fingers, how long, which way they point;
- which part has a color of its own.

For a machine or a weapon: how many barrels, what turns, what slides, how it is held, which end the shot leaves.

Where to find photos: iNaturalist for animals and plants (in a photo's address, put `large` for `square`), the
Metropolitan Museum for weapons and armor, Wikipedia for sizes and habits. For water, ice, stone and weather, Geograph
and the category pages of Wikimedia Commons (its search turned our programs away), and the Internet Archive for films.

```
https://api.inaturalist.org/v1/observations?taxon_name=Ardea%20cinerea&photo_license=cc0,cc-by&order_by=votes
https://collectionapi.metmuseum.org/public/collection/v1.1/search?hasImages=true&q=longbow
https://collectionapi.metmuseum.org/public/collection/v1/objects/<id>
https://commons.wikimedia.org/wiki/Category:Breaking_waves
```

Open the pictures and look at them. A description in words doesn't show which way a knee bends.

## Order

1. **Silhouette.** Fill the shape with one flat color. Would a stranger name it? If not, change the pose or the angle;
   shading never rescues a silhouette.
2. **Angle and pose.** Take them from the card's picture. Three-quarter views with a turned head and overlapping limbs
   look alive. Dead frontal and exact side views look like toys, totem poles and road signs.
3. **Proportions.** Measure the card's picture and the photos: head against body, neck against leg, gun against hull.
   Write the numbers into the art file and draw to them. Where the two differ, the card's picture wins, unless it is
   only too small to show the part.
4. **Big light.** One light from the upper left. Every mass gets a light plane, a middle and a dark plane before any
   detail. At a glance you should see 3 or 4 masses, not 30 details.
5. **Color.** Ramps of 5 to 8 shades from dark to light, chosen by hand, that shift in hue: shadows cooler and richer,
   lights warmer and paler. No pure primaries. Metal wants hard reflections, not a smooth gradient.
6. **Telling details,** in the brief's order: rivets, scales, engraving, page edges. Leave out what turns to noise.
7. **Edge.** A dark outline tinted by the material, heavier below and to the right, lifts it off a busy field.

**Size.** As large as the screen and the limits bear. On a 240x160 screen that is 64 to 96 dots for the main object;
under 48 it stops being the hero. A body needs the upper end, because its face and limbs have to read.

## Bodies

A body is worth drawing only when it is right. The owner's first look goes to whether it is that creature.

- **Bones first.** Set the spine, the shoulders, the hips and the joints as points, then hang masses on them. A
  creature's character sits in the line from the head to the tail tip: one long curve, not a box with legs.
- **The face, measured.** On the picture, note where on the head the eyes, the brow, the jaw and the muzzle sit, and how
  big they are; draw them there, at the picture's angle. A face a few dots too low or turned to the front makes a
  different creature, and a silly one.
- **Name the wrong animal** and draw against it. Heavy haunches, a short muzzle, four straight legs and a side view
  make a dog. For a dragon: a long neck that bends back on itself, a wedge-shaped head with a jaw line and horns that
  sweep back, a chest higher than the hips, claws that spread, wings that start behind the shoulders.
- **Follow every limb back to the body.** If the eye can't, it sees a separate thing. A heron with one leg drawn up is
  true to nature, and at this size the foot hung below the bird like a stray claw. Being true is no defense: show the
  whole limb or choose another pose.
- **Limbs from photos.** The same heron then got two standing legs from memory: thick, as blue as the body, blunt where
  they met the water. It looked like a horse's. In photos a heron's leg is orange-brown and a fiftieth of its height thick.
  It leaves the middle of the body out of a pale cone of feathers, runs a little back to a small knob, then a little
  forward to four long toes spread flat. Each of those facts takes two or three dots to draw, and together they make it
  a heron.
- **Machines, weapons and buildings are built as solids.** Put the thing together from a few simple solid shapes
  (`march` in the kit) and look at them from the picture's own angle. Then its doors, dials and lights fit in every
  position, and when something opens or turns, nothing has to be drawn anew by eye. Long guns point somewhere; seen
  end-on and upright they are chimneys.
- **Joined figures** (several parts make one): each part must be recognizable alone, and the joint must be seen
  closing. Three equal emblems that circle and flash are a template, not a joining.
- **Several drawings that differ** (gather, strike, follow through) beat one drawing that slides about.
- **Parts of a body** (hands, a head) come out of something: an arm, a sleeve, flame, the dark of the card. Cut off
  straight at the wrist they float.
- **A figure the game already has as a sprite** goes in as it is, or evenly enlarged, every dot two or three dots wide.
  Redrawn large it gets a face and folds nobody asked for, and is no longer the one the player knows. This is for
  figures from the game itself; what comes out of a card's picture is drawn new.

## The card's own picture as the hero

When the owner wants the art that is already in the game to act, none of it is drawn anew. `card(name, x, y)` shows the
game's small picture dot for dot, `{k: 2}` doubles every dot. New are only the light on it and what it sends out.

- **Find the part that acts** (the eyes, a gun's mouth, a jewel) and note its place in dots from the middle of the card.
  Turn that point with the card, so that the light sits right in Defense Position and on the opponent's side too. See
  whether the card's own marks and numbers cover it.
- **Take the light's color from the picture,** and let it kindle in its place there before anything leaves it.
- **The still** is the card at true size with its light at the best moment.
- **The large picture,** if the owner wants that one, costs more: up to 30 colors of its own are two of the five banks,
  and it takes several sprites.

`project.md` says where to get the pictures. The stand-ins have none: with those, place the light by eye on the real
card and say in the notes which numbers to check.

## Things that share the frame

**Nothing covers anything else without a reason.** A wave may wash over the card it destroys, as long as the card is
still seen to go. Fire beside a person never runs across them, nor behind them as if they were cut out and pasted on.
Where there is no room, the effect gets smaller or goes around. The cards never move aside for it.

**Two things that touch by chance become one.** A reed that stood right below a hanging lantern read as its post.

**Two things need an edge between them.** When they overlap, such as a machine in fog or a rider and a horse, separate
them three ways: a different hue, a different edge (outline against none) and a clear order. Where the picture has fog
in front of an edge (the brief's OVERLAPS), draw it there as the picture has it, strands and all, in the same texture as
the fog around it. Check in grey as well. If the card's picture hides part of a shape behind smoke or light, find out
what the shape is; do not draw the gap as if it were a part.

**One thing must not have an edge inside it.** Nearly everything on this kind of screen is put together: sprites side by
side, a solid layer over a see-through one, copies of one drawing. Where two pieces of one thing meet, they fit like
pieces of a puzzle:

- The texture runs on across the break: the same grain, the same folds, in the same light. Cut the pieces out of one
  drawing instead of drawing each by itself.
- The colors are the same on every field. A see-through piece takes on the field's colors and a solid one doesn't, so a
  match on a dark field can be a hard corner on a bright one.
- A piece that lies in front turns into what lies under it, over its last 7 dots or so.

Then **inspect the breaks:** every place where two pieces meet, enlarged, on a dark field and on a bright one, first
in the still (a scene of a single frame is enough for the tool) and again once it moves. `node kit/walk.js <id> seams
<the pieces>` finds the hardest ones on every field, draws them eight times enlarged and lists them, with every pair
that has a gap of up to 3 dots between them, and behind each you write why it may stay. A fold of the drawing may, or
one puff that lies in front of another. "Too small to notice" is no reason: the owner notices. Take one pair of
neighbors at a time (`foot1/foot2`), because among all pieces at once the bright foam and the dark strokes push the
real breaks off the list; each run replaces the last one's picture and list, so copy what you want to keep. Where one
drawing is cut into strips that lean or sway, look too for strips that have slid beside each other.

Do not buy clarity with detail: a hero redrawn clean, frontal and simple is worse than the one it replaces.

## Light, fire, water, smoke

- Each acts by its nature, and the brief says how (HOW IT ACTS). Fire starts at one edge, climbs, hugs what it burns
  and dies down to sparks. Water comes in from a side, spreads, piles up against what stands in its way and runs round
  it. What stands in it is cut off along one level line, with a short ripple there. Wind shows only in what it carries.
- A drop is round, or a short streak when it is fast. A small cross reads as a spark.
- Light: hot core, colored edge, gone at the rim. No outline, no grey.
- Fire and water are made of shapes with a direction: tongues, sheets, torn edges. Round lumps in a row are popcorn;
  equal spikes in a fan are glass.
- Smoke, fog and mist are air. They gather, drift slowly, all one way, and thin out. Their shapes stay; the light on
  them rolls. In a fog that passed, the middle speed of what lay on the machine was 4 dots a second, and the clouds
  farther out were carried the same way at up to 19. In the one that failed the middle speed was 21, each strand its own
  way, and a fog that looked right as a still turned into tentacles. At such speeds fog can't cross the board: let it
  grow thicker where it is needed.
- Every drawing of it differs from the last. Two pictures in turn flicker; four or more that go somewhere flow.
