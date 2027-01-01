# Square by square

At one look a picture hides its small faults: a chin a dot too low, a gap in an outline, a shoulder that does not meet
the arm. So whoever checks art goes through it in squares, and looks at the whole picture before and after, because
every square can be fine while the head is too big for the body.

**When:** the drawer, on each version before the owner sees it; and the fresh reviewer, on the version they get. After a
small fix, only the squares it changed.

## The check

1. **The whole picture,** at the size the game shows it, next to the art that will be around it: does it fit in, are the
   proportions right, does the light come from one side? If you were not given that other art, ask for it or say so.
2. **Every square,** enlarged. 16x16 dots for characters (walkers and portraits) and other small sprites, 32x32 for card
   art, animations and everything larger. These are the console's 8-dot blocks taken two or four at a time, and each
   square is shown with 4 dots of its neighbors, so that nothing hides on an edge. In each one ask:
   - **What is it?** Can you name what you see, and does it belong there?
   - **Does it match the rest?** The same outline, the same light, the same shades for the same material, and lines that
     run on into the next square.
   - **Is it clean?** No stray dots, no gaps in an outline, no holes, nothing cut off straight.
   - **Does it move sensibly?** Where frames lie side by side: each thing is still there, in a place it could have
     reached, and no dot changes that nothing moved.
3. **The whole picture again.** Do the pieces add up, now that you know them?
4. **Write it down:** the squares by name with what is in them (those without a fault can share a line, "a1 to d1: hair
   and frame, fine"), then each fault with its square, its frame and the fix. A square that is not in the list was not
   looked at.

## Cutting the squares

`scripts/squares.py` cuts them, lays neighboring frames side by side, and draws a map of the whole picture with the
squares' names on its rim. It needs Python with numpy and Pillow.

| Art | Command |
| --- | --- |
| A portrait or another small sprite | `python3 squares.py FACE.png --size 16 --out DIR` |
| A walker's sheet, the three steps of each direction side by side | `python3 squares.py SHEET.png --size 16 --frame 32x32 --out DIR` |
| Card art, a card back, a duel field, a screen | `python3 squares.py PICTURE.png --out DIR` |
| A scene of the kit, from the work folder ([kit.md](kit.md)) | `python3 kit/squares.py --scene <id> --at 12,30,48 --out DIR` |
| A new version after a fix, only what changed | `python3 squares.py OLD.png NEW.png --side 2 --changed --out DIR` |

A frame that only mirrors another one needs no second look, once a script has shown that it is an exact mirror.

Open every page (`page-1.png` and on) and every map. Give `DIR` outside the repository.

**An animation** has too many frames for this, so take its key frames: the hero at its best, the first frame of every
beat, every hit, and the frames the walk marked with "!". Five to eight are usual. Each lies between its two neighbors,
and only the squares that changed since the key frame before it are shown; a cross on the map marks those left out. For
the other side's scene, whose drawings are the same, the hits are enough. This does not replace [the walk through all
frames](motion.md#frame-by-frame): the walk finds what jumps from frame to frame, the squares find what is drawn wrong.
