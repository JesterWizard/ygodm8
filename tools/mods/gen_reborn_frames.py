#!/usr/bin/env python3
"""Draws the Monster Reborn animation in the shared soft style: the card's
winged ankh before its turning blue rays, then the dome of light it leaves where
the monster comes back, which opens, shimmers and falls apart.

usage: tools/mods/gen_reborn_frames.py [--sheet out.png]
Writes src/mods/card_anim_reborn_frames.c and .h.
"""
import math
import os
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from figlib import SIZE, TAU, Palette  # noqa: E402
from fxrender import BIG, SS, Canvas  # noqa: E402
from gen_reaper_frames import lz77  # noqa: E402

# the art's colours
PAL = Palette(blue=[(8, 40, 112), (8, 96, 200), (24, 160, 240), (104, 224, 248)],
              silver=[(48, 72, 96), (104, 144, 160), (176, 208, 216), (250, 255, 255)],
              gold=[(216, 184, 104)], red=[(128, 8, 16), (240, 48, 32)],
              violet=[(40, 24, 104), (104, 88, 216), (184, 176, 248)])
RAYS, OPEN, SHIMMER, BREAK = 4, 2, 4, 3
MID = 48.0
FLOOR = 76  # where the dome stands, in its frames

YY, XX = (np.indices((BIG, BIG)) + 0.5) / SS


def colour(name):
    return np.array(PAL.colours[PAL[name]], float)


def ramp(value, names):
    stops = [colour(n) for n in names]
    pos = np.linspace(0, 1, len(stops))
    return np.stack([np.interp(value, pos, [s[i] for s in stops]) for i in range(3)], -1)


def oval(x, y, rx, ry):
    return np.hypot((XX - x) / rx, (YY - y) / ry)


def ball(c, x, y, rx, ry, names, light=(-0.35, -0.45)):
    """A rounded solid, lit from the upper left, with a hard glint."""
    q = oval(x, y, rx, ry)
    d = np.hypot((XX - x) / rx - light[0], (YY - y) / ry - light[1])
    c.over(ramp(np.clip(1.15 - d * 0.75 - q * 0.15, 0, 1), names), np.clip((1 - q) * rx, 0, 1))
    c.over(colour("silver3"), np.clip((0.22 - oval(x + light[0] * rx, y + light[1] * ry,
                                                  rx, ry)) * rx * 2, 0, 1))


def curve(p0, p1, p2, p3, n=16):
    out = []
    for k in range(n + 1):
        t = k / n
        a, b, cc, d = (1 - t) ** 3, 3 * (1 - t) ** 2 * t, 3 * (1 - t) * t * t, t ** 3
        out.append((a * p0[0] + b * p1[0] + cc * p2[0] + d * p3[0],
                    a * p0[1] + b * p1[1] + cc * p2[1] + d * p3[1]))
    return out


def rays(c, turn, strength=1.0):
    """The burst of blue behind the ankh, fading out to the rim."""
    x, y = MID, 36
    r = np.hypot(XX - x, YY - y)
    a = np.arctan2(YY - y, XX - x)
    spokes = 0.5 + 0.5 * np.sin(a * 16 + turn * TAU + 2 * np.sin(a * 5))
    reach = 36 + 9 * spokes
    alpha = np.clip((reach - r) / 14, 0, 1) * (spokes > 0.38) * strength
    c.over(ramp(np.clip(1.1 - r / 40 + 0.35 * (spokes - 0.6), 0, 1),
                ("blue0", "blue1", "blue2", "blue3", "silver3")), alpha)


def ankh(c, pulse):
    def mirrored(points):
        return [(2 * MID - x, y) for x, y in points]

    for flip in (False, True):
        m = mirrored if flip else (lambda p: p)
        # the long filigree: an upper horn with a curl, and a lower scroll
        for pts, w in ((curve((40, 34), (20, 36), (2, 26), (9, 9)), 3.6),
                       (curve((9, 9), (10, 22), (20, 24), (25, 18)), 2.4),
                       (curve((38, 45), (20, 46), (8, 52), (15, 61)), 3.0),
                       (curve((15, 61), (22, 67), (28, 57), (21, 54)), 2.2),
                       (curve((24, 34), (14, 40), (8, 36), (5, 44)), 2.2)):
            c.streak(m(pts), w * 1.8, colour("blue0"))
            c.streak(m(pts), w, colour("silver2"))
            c.streak(m([(x, y - 0.5) for x, y in pts]), w * 0.45, colour("silver3"))
        # the wing: feathers fanned from the gem, the top one longest
        for i, (tip, w) in enumerate((((15, 24), 8), ((17, 31), 7.5), ((21, 37), 7),
                                      ((26, 43), 6))):
            root = (45, 33 + i * 3.4)
            pts = curve(root, ((root[0] + tip[0]) / 2, root[1] - 7),
                        (tip[0] + 6, tip[1] - 3), tip)
            c.streak(m(pts), w * 1.25, colour("silver0"))
            c.streak(m(pts), w * 0.8, colour("silver1" if i % 2 else "silver2"))
            c.streak(m([(x, y - 1) for x, y in pts]), w * 0.3, colour("silver3"))
        c.streak(m(curve((44, 30), (36, 24), (24, 24), (16, 22))), 2.2, colour("gold0"))
        c.streak(m(curve((44, 46), (38, 50), (30, 48), (28, 54))), 2.6, colour("gold0"))
    # the orb above, frosted
    ball(c, MID, 17, 15, 14, ("blue0", "blue1", "silver1", "blue3", "silver3"))
    rng = np.random.default_rng(12)
    for i in range(14):
        a, d = rng.random() * TAU, rng.random() * 9
        x, y = MID + math.cos(a) * d, 14 + math.sin(a) * d * 0.8
        c.streak([(x - 3, y + 1), (x, y - 1), (x + 3, y)], 1.6, colour("silver2"), 0.8)
    # the collar over the orb's foot
    c.streak(curve((34, 29), (40, 24), (56, 24), (62, 29)), 5, colour("silver1"))
    c.streak(curve((36, 28), (42, 24), (54, 24), (60, 28)), 2, colour("gold0"))
    # the crystal below
    c.poly([(42, 55), (54, 55), (54, 85), (48, 93), (42, 85)], colour("violet0"))
    c.poly([(43, 56), (49, 56), (49, 90), (43, 84)], colour("violet1"))
    c.streak([(46, 58), (46.5, 72), (46, 86)], 3.4, colour("violet2"))
    c.streak([(46, 60), (46, 72)], 2, colour("silver3"))
    # the body and its studs
    ball(c, MID, 52, 9, 7, ("silver0", "silver1", "silver2", "silver3"))
    c.streak([(39, 56), (48, 59), (57, 56)], 3, colour("gold0"))
    ball(c, MID, 51, 2.4, 2.4, ("red0", "red1"))
    # the red stone in its setting, breathing light
    ball(c, MID, 37, 8, 10.5, ("silver0", "gold0", "gold0"))
    ball(c, MID, 37, 6.2, 8.8, ("red0", "red0", "red1"))
    if pulse:
        q = oval(MID, 37, 10, 12)
        c.over(colour("red1"), np.clip(1 - q, 0, 1) * 0.5 * pulse)
        for dx, dy in ((12 * pulse, 0), (0, 14 * pulse)):
            c.streak([(MID - dx, 34 - dy), (MID - dx * 0.5, 34 - dy * 0.5), (MID, 34),
                      (MID + dx * 0.5, 34 + dy * 0.5), (MID + dx, 34 + dy)], 1.8,
                     colour("silver3"))


def emblem(i):
    c = Canvas()
    rays(c, i / RAYS)
    ankh(c, (0, 0.6, 1.0, 0.6)[i])
    return c


def pool(c, size):
    q = oval(MID, FLOOR, 36 * size, 12 * size)
    c.over(ramp(np.clip(1.25 - q, 0, 1), ("blue0", "blue1", "blue2", "silver3", "silver3")),
           np.clip((1.05 - q) * 8, 0, 1))
    pts = [(MID + math.cos(a * TAU / 40) * 37 * size, FLOOR + math.sin(a * TAU / 40) * 12.5 * size)
           for a in range(41)]
    c.streak(pts[:21], 3.2, colour("silver3"))
    c.streak(pts[20:], 2.0, colour("blue3"))


def column(c, t, size, height):
    """Shafts of light standing in the pool."""
    rng = np.random.default_rng(31)
    for i in range(17):
        x = MID + (rng.random() - 0.5) * 46 * size
        near = 1 - abs(x - MID) / (26 * size)
        h = max(height * (0.35 + 0.65 * ((rng.random() + t) % 1)) * (0.4 + 0.6 * near), 4)
        foot = FLOOR + 3 * rng.random()
        pts = [(x, foot - h * k / 6) for k in range(7)]
        c.streak(pts, 4.5 * size * (0.5 + near * 0.7),
                 colour(("blue2", "blue3", "silver3")[i % 3]), 0.95)


def shell(c, size, part=1.0):
    """The dome's skin: a bright rim and a few glints, the middle left open."""
    u, v = (XX - MID) / (40 * size), (YY - FLOOR) / (48 * size)
    q = np.hypot(u, v)
    rim = np.clip(1 - np.abs(q - 0.95) / 0.07, 0, 1) * (v < 0.04)
    c.over(ramp(np.clip(-v * 1.1, 0, 1), ("blue3", "blue2", "blue1", "blue2", "blue3")),
           rim * part)
    for k, (a0, a1, w) in enumerate(((200, 248, 2.6), (262, 282, 1.6), (305, 325, 1.4))):
        pts = [(MID + math.cos(math.radians(a0 + (a1 - a0) * t / 8)) * 34 * size,
                FLOOR + math.sin(math.radians(a0 + (a1 - a0) * t / 8)) * 41 * size)
               for t in range(9)]
        c.streak(pts, w, colour("silver3" if k == 0 else "blue3"), part)


def sparks(c, t, count, lift):
    rng = np.random.default_rng(17)
    for i in range(count):
        x = MID + (rng.random() - 0.5) * 76
        y = FLOOR - 4 - ((rng.random() + t * lift) % 1) * 50
        r = 1.0 + 1.6 * rng.random()
        c.streak([(x, y - r * 2), (x, y), (x, y + r * 2)], r * 1.4, colour("silver3"))


def opening(i):
    c = Canvas()
    size = (0.55, 0.85)[i]
    pool(c, size)
    column(c, i * 0.2, size, 70)
    q = oval(MID, FLOOR - 4, 20 * size, 12 * size)
    c.over(colour("silver3"), np.clip((1 - q) * 3, 0, 1))
    return c


def shimmer(i):
    c = Canvas()
    shell(c, 1.0)
    pool(c, 1.0)
    column(c, i / SHIMMER, 1.0, 34)
    sparks(c, i / SHIMMER, 9, 1)
    return c


def breaking(i):
    """The skin comes apart into falling drops."""
    c = Canvas()
    left = 1 - (i + 1) / (BREAK + 1)
    shell(c, 1.02 + 0.03 * i)
    rng = np.random.default_rng(23)
    holes = rng.random((24, 24))
    keep = holes[(YY * 0.25 + 0 * i).astype(int), (XX * 0.25).astype(int)] < left
    c.a = c.a * keep
    if i == 0:
        pool(c, 0.8)
    rng = np.random.default_rng(41)
    for k in range(22):
        a = math.pi + rng.random() * math.pi
        d = 0.9 + 0.12 * i + 0.1 * rng.random()
        x = MID + math.cos(a) * 40 * d
        y = FLOOR + math.sin(a) * 46 * d + (i + 1) * (5 + 6 * rng.random())
        length = 3 + 4 * rng.random() - i
        c.streak([(x, y - length), (x, y), (x, y + 1.5)], 2.2,
                 colour(("silver3", "blue3", "blue2")[k % 3]))
    return c


def performance():
    out = [emblem(i) for i in range(RAYS)]
    out += [opening(i) for i in range(OPEN)]
    out += [shimmer(i) for i in range(SHIMMER)]
    out += [breaking(i) for i in range(BREAK)]
    return [c.frame(PAL) for c in out]


def rgb555(c):
    return c[0] >> 3 | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def write(frames):
    total = 0
    with open("src/mods/card_anim_reborn_frames.c", "w") as f:
        f.write('/* Generated by tools/mods/gen_reborn_frames.py. */\n'
                '#include "global.h"\n#include "card_anim_reborn_frames.h"\n\n')
        f.write("const u16 gRebornPalette[16] = {\n  %s\n};\n\n"
                % ", ".join("0x%04X" % rgb555(c) for c in PAL.colours))
        for n, frame in enumerate(frames):
            data = lz77(frame.tiles())
            total += len(data)
            f.write("static const u8 sFrame%d[] __attribute__((aligned(4))) = {\n" % n)
            for i in range(0, len(data), 16):
                f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
            f.write("};\n\n")
        f.write("const u8 *const gRebornFrames[] = {\n")
        for n in range(len(frames)):
            f.write("  sFrame%d,\n" % n)
        f.write("};\n")
    with open("src/mods/card_anim_reborn_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_reborn_frames.py. */
#ifndef GUARD_CARD_ANIM_REBORN_FRAMES_H
#define GUARD_CARD_ANIM_REBORN_FRAMES_H

#include "card_anim.h"

/* 96 x 96 pixel frames, LZ77 compressed 4bpp tiles in row order: the ankh with
   its rays turning (which loops), the dome opening, shimmering (which loops)
   and breaking. */
#define REBORN_FRAME_TILES %d
#define REBORN_RAYS %d
#define REBORN_OPEN REBORN_RAYS
#define REBORN_OPEN_FRAMES %d
#define REBORN_SHIMMER (REBORN_OPEN + REBORN_OPEN_FRAMES)
#define REBORN_SHIMMER_FRAMES %d
#define REBORN_BREAK (REBORN_SHIMMER + REBORN_SHIMMER_FRAMES)
#define REBORN_BREAK_FRAMES %d

extern const u16 gRebornPalette[16];
extern const u8 *const gRebornFrames[];

#endif
""" % (SIZE // 8, RAYS, OPEN, SHIMMER, BREAK))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    frames = performance()
    if "--sheet" in sys.argv:
        sheet = Image.new("RGB", (5 * 290, (len(frames) + 4) // 5 * 290), (8, 18, 30))
        for n, f in enumerate(frames):
            im = np.array(f.image())
            im[f.px == 0] = (8, 18, 30)
            sheet.paste(Image.fromarray(im).resize((288, 288), Image.NEAREST),
                        (n % 5 * 290, n // 5 * 290))
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    write(frames)


if __name__ == "__main__":
    main()
