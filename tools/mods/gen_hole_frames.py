#!/usr/bin/env python3
"""Draws the Dark Hole animation: the card's whirl of teal and violet streaks
turning about the pale disc in its middle, and the dark heart that looks about
in it.

usage: tools/mods/gen_hole_frames.py [--sheet out.png]
Writes src/mods/card_anim_hole_frames.c and .h.
"""
import math
import os
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from figlib import SIZE, TAU, Frame, Palette, ell, polar, rot  # noqa: E402
from gen_reaper_frames import lz77  # noqa: E402

# the art's colours, the shadows leaning violet and the lights mint
PAL = Palette(teal=[(22, 20, 48), (22, 46, 78), (16, 92, 100), (28, 156, 138), (132, 232, 196)],
              violet=[(40, 28, 72), (60, 52, 112), (100, 92, 168)],
              eye=[(48, 52, 84), (86, 108, 136), (132, 172, 192), (184, 232, 232),
                   (250, 255, 255)],
              spark=[(255, 240, 200)])
ARMS = 5   # the whirl repeats this often round
TURN = 10  # frames that turn it one arm on
OPEN = 5   # frames of the disc opening
MID = 47.5


def spiral(angle, r0, r1, wind, steps=14):
    """Points from radius r0, at angle (degrees), in to radius r1."""
    out = []
    for i in range(steps + 1):
        t = i / steps
        r = r0 + (r1 - r0) * t
        out.append(polar((MID, MID), angle + wind * t, r))
    return out


def ribbon(f, colour, path, widest, bevel):
    """A thick streak of the whirl: a point at the rim, full by halfway, its
    end tucked under the middle."""
    n = len(path) - 1
    left, right = [], []
    for i, p in enumerate(path):
        t = i / n
        ahead, behind = path[min(i + 1, n)], path[max(i - 1, 0)]
        d = (ahead[0] - behind[0], ahead[1] - behind[1])
        k = math.hypot(*d) or 1
        w = widest / 2 * math.sin(math.pi * min(0.9, 0.02 + t * 0.95)) ** 0.8
        left.append((p[0] + d[1] / k * w, p[1] - d[0] / k * w))
        right.append((p[0] - d[1] / k * w, p[1] + d[0] / k * w))
    f.form(colour, left + right[::-1], bevel=bevel)


def scene(phase, opened):
    """The whirl phase (0 to 1) of the way round one arm, the disc opened from
    0 to 1."""
    f = Frame(PAL)
    turn = phase * 360 / ARMS
    # the funnel: rings stepping down into the dark
    for r, colour in ((36, "teal1"), (31, "teal0"), (25, "violet0")):
        f.flat(colour, ell(MID, MID, r, r))
    # the far ribbons, narrow and dim
    for i in range(ARMS):
        a = turn + i * 360 / ARMS + 36
        ribbon(f, "violet1", spiral(a, 45, 15, 150), 9, 3)
        f.stroke(spiral(a + 4, 41, 20, 125), "violet2", 1.6)
    # the near ones, thick, over them
    for i in range(ARMS):
        a = turn + i * 360 / ARMS
        ribbon(f, "teal2", spiral(a, 47, 14, 165), 13, 4)
        f.stroke(spiral(a + 9, 44, 24, 112), "teal3", 3)
        f.stroke(spiral(a + 16, 40, 30, 62), "teal4", 1.8)
        f.stroke(spiral(a - 8, 38, 17, 135), "teal1", 2.2)

    # the disc: a glassy eye, tilted as in the art, shut to a slit when closed
    tilt = -24
    tall = 1.5 + 15.5 * opened
    f.flat("violet0", ell(MID, MID, 30, tall + 4, tilt))
    f.form("eye2", ell(MID, MID, 26, tall, tilt), bevel=9, cast=0)
    if opened > 0.3:
        def at(u, v):
            return rot([(MID + u, MID + v * opened)], (MID, MID), tilt)[0]
        # light welling up from below, as on the card
        f.flat("eye3", ell(*at(-1, 6), 15 * opened, 7.5 * opened, tilt))
        f.flat("eye4", ell(*at(-2, 7), 9 * opened, 4.5 * opened, tilt))
        # threads of the whirl turning inside it
        for i in range(3):
            a = turn * 3 + i * 120
            f.stroke(spiral(a, 17, 6, 130), "eye1" if i else "eye3", 2.4)
        # the gloss
        f.flat("eye4", ell(*at(-13, -6), 4 * opened, 2 * opened, tilt - 10))
        f.flat("eye4", ell(*at(-7, -10), 1.3, 1.1))
    else:
        f.stroke(rot([(MID - 24, MID), (MID - 8, MID), (MID + 8, MID), (MID + 24, MID)],
                     (MID, MID), tilt), "eye4", 2.6, on=False)
    # the whirl crosses over it, lids above and below
    for k, (v, colour) in enumerate(((-1, "teal2"), (1, "violet1"))):
        edge = tall + 2.5
        lid = [rot([(MID + u, MID + v * (edge * math.sqrt(max(0, 1 - (u / 31) ** 2)) + 1))],
                   (MID, MID), tilt)[0] for u in range(-30 + 6 * k, 33 - 3 * k, 4)]
        ribbon(f, colour, lid, 6.5, 2.5)
        f.stroke(lid[3:-3], "teal3" if not k else "violet2", 1.6)
    # motes caught in it
    for i in range(7):
        t = (i * 0.37 + phase) % 1
        p = polar((MID, MID), i * 53 + turn + 120 * t, 45 - 17 * t)
        if i % 2:
            f.twinkle(p, "spark0", 1)
        else:
            f.dot(p[0], p[1], "teal4")
    return f


def heart():
    """The dark speck that looks about, 16 pixels square."""
    f = Frame(PAL)
    f.form("violet0", ell(7.5, 7.5, 6.3, 6.3), bevel=5, cast=0)
    f.flat("ink", ell(7.8, 7.8, 3.8, 3.8))
    f.flat("eye4", ell(5.3, 5.2, 1.5, 1.3))
    f.dot(10, 10, "teal4")
    return f


def performance():
    """The disc opening, then the open whirl turning, which loops."""
    out = [scene(i / TURN, i / (OPEN)) for i in range(OPEN)]
    out += [scene(i / TURN, 1) for i in range(TURN)]
    return out


def rgb555(c):
    return c[0] >> 3 | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def array(f, name, data):
    f.write("static const u8 %s[] __attribute__((aligned(4))) = {\n" % name)
    for i in range(0, len(data), 16):
        f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
    f.write("};\n\n")


def write(frames):
    total = 0
    with open("src/mods/card_anim_hole_frames.c", "w") as f:
        f.write('/* Generated by tools/mods/gen_hole_frames.py. */\n'
                '#include "global.h"\n#include "card_anim_hole_frames.h"\n\n')
        f.write("const u16 gHolePalette[16] = {\n  %s\n};\n\n"
                % ", ".join("0x%04X" % rgb555(c) for c in PAL.colours))
        for n, frame in enumerate(frames):
            data = lz77(frame.tiles())
            total += len(data)
            array(f, "sFrame%d" % n, data)
        f.write("const u8 *const gHoleFrames[] = {\n")
        for n in range(len(frames)):
            f.write("  sFrame%d,\n" % n)
        f.write("};\n\n")
        eye = heart()
        data = bytearray()
        for ty in range(2):
            for tx in range(2):
                tile = eye.px[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8].reshape(-1)
                data += bytes(int(tile[i]) | int(tile[i + 1]) << 4 for i in range(0, 64, 2))
        array(f, "sHeart", data)
        f.write("const struct CardAnimGfx gHoleHeart = {sHeart, 2, 2};\n")
    with open("src/mods/card_anim_hole_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_hole_frames.py. */
#ifndef GUARD_CARD_ANIM_HOLE_FRAMES_H
#define GUARD_CARD_ANIM_HOLE_FRAMES_H

#include "card_anim.h"

/* 96 x 96 pixel frames, LZ77 compressed 4bpp tiles in row order: the disc
   opening, then the open whirl turning, which loops. */
#define HOLE_FRAME_TILES %d
#define HOLE_OPEN %d
#define HOLE_TURN %d

extern const u16 gHolePalette[16];
extern const u8 *const gHoleFrames[];
extern const struct CardAnimGfx gHoleHeart; /* 16x16 */

#endif
""" % (SIZE // 8, OPEN, TURN))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    frames = performance()
    if "--sheet" in sys.argv:
        sheet = Image.new("RGB", (5 * 290, (len(frames) + 4) // 5 * 290), (88, 56, 56))
        for n, f in enumerate(frames):
            im = f.image()
            if n >= OPEN:
                e = heart()
                a = np.array(im)
                c = np.array(PAL.colours, np.uint8)[e.px[:16, :16]]
                mask = e.px[:16, :16] != 0
                a[36:52, 42:58][mask] = c[mask]
                im = Image.fromarray(a)
            sheet.paste(im.resize((288, 288), Image.NEAREST), (n % 5 * 290, n // 5 * 290))
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    write(frames)


if __name__ == "__main__":
    main()
