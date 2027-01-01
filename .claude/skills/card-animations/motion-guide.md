# Motion guide: how good card effects move

What a study of 2027-01-01 found, for more natural and fluid scenes. Read it before you fill in the brief's BEATS.
[references/motion.md](references/motion.md) holds the rules of the craft; this page adds measured timings, a way to
stage each kind of effect, and the faults our own scenes share.

**How sure is it?** Every finding carries its source:

- **SEEN**: looked at frame by frame in Lucy's reel of 37 effects (60 a second, sent 2026-12-29), 13 of them from the
  first frame to the last: Monster Reborn, Magic Cylinder, Raigeki, Dark Hole, Mirror Force, Barrel Dragon, Heavy
  Storm, Harpie's Feather Duster, Ring of Destruction, Crush Card, Change of Heart, Scapegoat, Dark Magic Curtain.
- **MEASURED**: counted by a script, over all 37 or over 22 of our own previews.
- **READ**: from a text about the show or a game. Nobody here watched the clip.
- **MEMORY**: general knowledge, not looked up. Check it before you lean on it.

No clip of the show, Master Duel or another GBA game could be opened here (the sites are blocked). If Lucy sends one,
study it the same way and replace the READ and MEMORY lines.

## Where our scenes fall short (MEASURED)

| | The reel, middle of 37 | Ours, middle of 22 |
| --- | --- | --- |
| Length | 73 frames (56 to 128) | 152 |
| Frames on which nothing moves | 0% (worst 12%) | 19% |
| Longest standstill | 0 (worst 3) | 7 |
| Field fully dark after | 8 frames | 17 |
| How dark the field gets | 36% of its light | 60% |

Ours are counted from the frame the info bar goes. They are mostly from before the reel's style was agreed, so this is the gap to close and no verdict on the newest.
Half of our standstill is at the two ends: about 7 frames after the info bar goes and before the field darkens, and 7
to 10 after the light is back. **Something must move there.** Start the card's turn or the first step of the dusk before
the long prepare step, and give the board back as soon as the last bit has left.

`tools/mods/motion_check.py VIDEO` gives these numbers for a preview and names every stretch that stands still. Run it on
each draft. It sees stillness, not quality: a scene can pass and still be dull.

## The clock of a good effect (SEEN)

Frame 0 is the last untouched frame.

| Frames | What happens | Seen in |
| --- | --- | --- |
| 1 to 7 | Hero or force is already out **while** the card still turns edge-on and the field still darkens. Three things at once | all 13 |
| by 8 | Field dark. It doesn't wait for the hero, nor the hero for it | all 37 (middle value, MEASURED) |
| 10 to 16 | Hero in its place, already at work | Reborn 12, Ring 14, Cylinder 10 |
| then | Gather, **breath**, hit, then what the hit leaves | below |
| last 9 to 15 | Light comes back **while** the last bits fly, fall or fade | 25 of 37 (MEASURED) |

**The hit is short and what follows is long.** In Ring of Destruction the blast is white for 2 frames; then the fireball
cools from yellow to orange to red to gray smoke and drifts off over some 25. A scene that ends with its hit feels cut off.

## What makes it fluid

1. **Never one speed (SEEN, measured on the picture).** Monster Reborn's ankh climbs 9, 13, 16, 13, 12, 3 dots a frame
   and is there. Before it strikes it *rises* 5 dots over 5 frames, then drops 2, 7, 13, 12 and stops dead in the
   ground, and shivers 2 to 4 dots from side to side for 5 frames. Slow, slow, fast, stop, shiver.
2. **A breath before the biggest hit, as light too (SEEN).** Ring of Destruction goes nearly black for 4 frames, the
   hero glows alone for 4, then the blast. Raigeki's last bolt comes after 5 dark frames in which only a thin leader
   creeps down to the card. Barrel Dragon darkens for 9 while it charges, and the shot lights the whole field for 4.
3. **The hit has steps (SEEN).** Raigeki, one card: bolt covers it (1 frame), card shows again **on top of** the light
   with glowing cracks (4), then flies apart, its pieces still in the air 10 frames later. Never a star in the card's place.
4. **Parts arrive one after the other (SEEN).** In Change of Heart the heart flies first, the wings follow, the body
   fades last. The feather's quill leads and its vanes whip after. Lead, follow, drag: a body whose parts all start
   and stop on one frame is a cut-out.
5. **Landing has weight (SEEN).** Scapegoat: a shadow on the ground shows the height; each sheep is squashed flat for
   about 2 frames, puffs of dust go out to both sides, it rebounds about 13 dots, then rocks. The four land 2 to 6 frames
   apart, each from its own height.
6. **Staying alive (SEEN).** When the hero holds its place, something on it changes every frame or two: flames licking
   round the cylinders, rays turning behind the ankh, the cloak swirling, feathers coming loose. Mirror Force keeps its
   clash for 14 frames, and sparks leave it on every one.
7. **Several small clocks (SEEN).** Hero, field light, cards, sparks and the used card each start and stop on
   frames of their own. If a list of your beats has two things that start together and end together, shift one.
8. **The board moves with the act (SEEN).** In Raigeki and Feather Duster the field slides down about 25 dots over some 12
   frames as the act moves to the far row, and back with the light. Slide it gently under the motion, not as a beat of its own.

## Which staging for which rule

Ask the game's code what happens, then take the row. The reel's own way is SEEN unless marked.

| The rule | How it is staged |
| --- | --- |
| Destroys a whole row or field | One force, short gaps: Raigeki strikes 4 frames apart and saves the biggest for last. A wave or a storm takes each card when it *gets there*: nearest first (Heavy Storm), or as the curved front crosses it (Mirror Force) |
| Destroys one card | Hero goes to the card and closes on it, tension builds on it, one blast. Its neighbors stay |
| Destroys some by a number | Every card hit is marked first (Crush Card: small viruses land, the card darkens and glows), then all go within 6 frames. The spared ones in between never change |
| Answers an attack | The attack is shown too: the attacker's card lights up within 5 frames, so cause and answer share the screen |
| Turns damage back | Follow the one shot all the way: in, a hush, across, out (Magic Cylinder). One color throughout |
| Chance (coin, die, barrels) | Same wind-up for hit and miss. The miss has its own clear end: Barrel Dragon's muzzle glows, dies, coughs smoke |
| Takes or moves a monster | Cover it, lift it (a shadow opens under it), carry it on a curve, set it down with a small glow. The card is never out of sight for long |
| Brings a monster back or out | The place opens first, the card rises out of it, the opening falls apart around it |
| Makes tokens | They come out as themselves, land in their places, and only there turn into cards, one after the other |
| Heals, raises, lowers | No reel example. READ: slow pulses, under one a second, read as kind; fast ones as hostile. Let the number move on the frame the light reaches it |
| Lasts on, or shuts something off | READ: Master Duel shows Skill Drain at its own card, and leaves a mark on the column Infinite Impermanence has shut. If our game keeps no mark, end on the cards it changed |

## What the other games and the show do

- READ: in Master Duel an effect plays when it **resolves**, not when the card is used, so a stopped card shows nothing.
  Ours plays from the effect hook as well; keep it there, so a trap that answers the card comes first.
- READ: an effect on one card plays **at that card**. An effect on a side turns top and bottom with whoever used it.
- READ: a few use only the picture's main thing and its one act: Raigeki's bolt falls on the field, the feather sweeps
  the row and *then* the cards go, Monster Reborn's ankh flashes up for some moments. None adds a second idea.
- READ: each kind of event keeps one look throughout (banished cards leave a purple trail, a beaten monster's card
  cracks, a failed attack clinks off a blue shield). So cards destroyed by *our* effects should break in one way too, and
  only the color and direction come from the force.
- READ: a player called a flash there misleading, since it looked like a card being used when an effect was only
  applying. Don't light up a card that isn't doing anything.
- READ: fighting games freeze both sides on a hit and let them shake a little, smaller and smaller; the harder the
  hit, the longer, with a cap. Their usual 8 to 16 frames are too long for a one-second scene. Use the 2 or 3 in motion.md.
- READ: League of Legends' effects team wants the peak in the first quarter and a quick, smooth fade. The reel differs:
  its big hit mostly comes in the middle or later, because a card effect has a story to tell first. Follow the reel.
- MEMORY: in the show the card swings up face-on, its picture lights, the thing comes out of it, and everyone has time
  to see it before it acts. Destroyed monsters burst into shards of light. Our one second has room for the order, not the pauses.

About other GBA titles no text said how they stage effects, so nothing here rests on them.

## What the card game's rulings add

The game's code always wins; these only matter where it does the same. READ, unless marked:

- **Destroyed together means together.** Raigeki destroys all at once, so no card may look as if it went because
  another one did. Gaps of 3 to 6 frames still read as one blow; finish it before anything else starts.
- **Aim only when the rule picks.** Raigeki doesn't target. No crosshair or pointer for "all"; do show one for "one".
- **A price comes first.** What is paid (life points, a discarded card) leaves before the effect starts.
- **"Then" is a new beat, "and" is the same beat.**
- **Nothing to hit:** the effect may still play; it must then not break anything. (MEMORY, and our code may not allow it.)

## Before you send a draft

1. `motion_check.py`: nothing stands still for more than 3 frames, dark by about 8, no dead ends.
2. Name the slowest and the fastest frame of the hero's path. If they are nearly the same, it slides.
3. Point to the breath, to the card breaking, and to the last bit that leaves while the light returns.
4. Play it beside the reel's nearest effect, from the table above, at true speed.

## Sources

- Lucy's reel, `All_26_effects_phone_size.mp4` (it holds 37), first play of each effect.
- When and where Master Duel plays an effect: [Namuwiki's list](https://namu.wiki/w/%EC%9C%A0%ED%9D%AC%EC%99%95%20%EB%A7%88%EC%8A%A4%ED%84%B0%20%EB%93%80%EC%96%BC/%ED%8A%B9%EC%88%98%20%EC%97%B0%EC%B6%9C%20%EB%AA%A9%EB%A1%9D),
  [Yugipedia](https://yugipedia.com/wiki/Yu-Gi-Oh!_Master_Duel), [TV Tropes](https://tvtropes.org/pmwiki/pmwiki.php/VideoGame/YuGiOhMasterDuel),
  and the trivia pages of [Raigeki](https://yugipedia.com/wiki/Card_Trivia:Raigeki),
  [Monster Reborn](https://yugipedia.com/wiki/Card_Trivia:Monster_Reborn) and
  [Harpie's Feather Duster](https://yugipedia.com/wiki/Card_Trivia:Harpie%27s_Feather_Duster).
- The misleading flash: [a Steam thread](https://steamcommunity.com/app/1449850/discussions/0/3274691973502707431).
- Rulings: [Raigeki](https://yugipedia.com/wiki/Card_Rulings:Raigeki),
  [how card text is built](https://outof.games/realms/yugioh/guides/147-everything-you-need-to-know-about-yu-gi-ohs-problem-solving-card-text-psct/).
- Timing: [VFX Apprentice](https://www.vfxapprentice.com/blog/the-soul-of-effects-what-is-timing-in-vfx), their
  [notes on Riot's style guide](https://www.vfxapprentice.com/blog/10-league-of-legends-vfx-design-tips),
  [Sakurai on hit stop](https://sourcegaming.info/2015/11/11/thoughts-on-hitstop-sakurais-famitsu-column-vol-490-1/),
  [Capcom's seminar](https://game.capcom.com/cfn/sfv/column/131545?lang=en).
