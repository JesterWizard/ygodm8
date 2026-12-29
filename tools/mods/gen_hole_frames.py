#!/usr/bin/env python3
"""Draws the Dark Hole animation: a whirl seen at a slant, a pale galaxy with a
black heart inside thin teal and violet threads, the lightning that opens it,
its collapse and the ring it leaves.

usage: tools/mods/gen_hole_frames.py [--sheet out.png]
Writes src/mods/card_anim_hole_frames.c and .h.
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

PAL = Palette(grey=[(22, 30, 40), (46, 60, 78), (86, 106, 128), (140, 162, 184),
                    (200, 220, 232), (250, 255, 255)],
              teal=[(10, 46, 50), (20, 88, 84), (38, 146, 126), (104, 228, 196),
                    (206, 255, 240)],
              violet=[(30, 26, 62), (58, 50, 116), (98, 88, 168)])
SEED, BURST, LOOP = 2, 3, 8
TILT = math.radians(-24) # the whirl lies at a slant,
FLAT = 0.6               # seen from above and to one side
MID = 47.5


def colour(name):
    return np.array(PAL.colours[PAL[name]], float)


def at(r, a, flat=FLAT, tilt=TILT):
    """A point r out at angle a on the whirl's plane, on screen."""
    x, y = r * math.cos(a), r * math.sin(a) * flat
    return (MID + x * math.cos(tilt) - y * math.sin(tilt),
            MID + x * math.sin(tilt) + y * math.cos(tilt))


def plane(flat=FLAT):
    """Radius and angle on the whirl's plane of every fine pixel."""
    yy, xx = (np.indices((BIG, BIG)) + 0.5) / SS - MID - 0.5
    u = xx * math.cos(TILT) + yy * math.sin(TILT)
    v = (-xx * math.sin(TILT) + yy * math.cos(TILT)) / flat
    return np.hypot(u, v), np.arctan2(v, u), u, v


def threads(c, turn, near, reach=1.0, flat=FLAT, seed=3):
    """The threads wound round it: the same set four times round, so a quarter
    turn loops. near picks the ones that pass in front."""
    rng = np.random.default_rng(seed)
    kinds = ("teal0", "teal1", "violet0", "violet1", "teal2", "violet2", "teal1", "teal3")
    for i in range(22):
        a0 = rng.random() * TAU / 4
        r0 = (22 + 27 * rng.random() ** 0.7) * reach
        r1 = r0 - (8 + 12 * rng.random()) * reach
        sweep = 0.8 + 1.5 * rng.random()
        width = 0.8 + 3.0 * rng.random() ** 2 * reach
        kind = kinds[i % len(kinds)]
        if (i % 3 == 0) != near:
            continue
        for k in range(4):
            a = a0 + k * TAU / 4 + turn
            pts = [at(r0 + (r1 - r0) * t / 14, a + sweep * t / 14, flat) for t in range(15)]
            c.streak(pts, width, colour(kind), 0.95)


def bolt(c, a, b, rng, width, jag):
    """A forked line of lightning from a to b."""
    pts = [a, b]
    for level in range(4):
        out = [pts[0]]
        for p, q in zip(pts, pts[1:]):
            off = (rng.random() - 0.5) * jag / (level + 1)
            d = (q[0] - p[0], q[1] - p[1])
            k = math.hypot(*d) or 1
            out += [((p[0] + q[0]) / 2 - d[1] / k * off, (p[1] + q[1]) / 2 + d[0] / k * off), q]
        pts = out
    for w, col, alpha in ((width * 2.4, "teal2", 0.7), (width, "teal4", 1.0),
                          (width * 0.4, "grey5", 1.0)):
        for p, q in zip(pts, pts[1:]):
            d = (q[0] - p[0], q[1] - p[1])
            k = math.hypot(*d) or 1
            n = (-d[1] / k * w / 2, d[0] / k * w / 2)
            c.poly([(p[0] + n[0], p[1] + n[1]), (q[0] + n[0], q[1] + n[1]),
                    (q[0] - n[0], q[1] - n[1]), (p[0] - n[0], p[1] - n[1])], colour(col), alpha)


def galaxy(c, turn, size=1.0, bright=1.0, flat=FLAT):
    """The pale middle: shaded like a shallow bowl, spiral arms turning in it,
    a black heart and a few stars."""
    r, a, u, v = plane(flat)
    edge = 27 * size
    q = r / edge
    body = np.clip((1.12 - q) / 0.12, 0, 1)
    c.over(colour("grey0") * 0.6, np.clip((1.3 - q) / 0.25, 0, 1) * 0.95)
    arms = 0.5 + 0.5 * np.sin(2 * (a - turn * 2) + q * 9)
    light = np.clip(1.05 - q * 1.1, 0, 1) ** 0.8 + 0.22 * (arms - 0.5) * (1 - q)
    # lit from below the heart, as on the card
    light += 0.5 * np.exp(-(((u + 2) / (9 * size)) ** 2 + ((v - 6 * size) / (8 * size)) ** 2))
    light = np.clip(light * bright, 0, 1)
    stops = [colour("grey0") * 0.6] + [colour("grey%d" % i) for i in range(6)]
    pos = np.linspace(0, 1, len(stops))
    shade = np.stack([np.interp(light, pos, [s[i] for s in stops]) for i in range(3)], -1)
    c.over(shade, body)
    # the far side of the bowl lies in shadow
    c.over(colour("grey0") * 0.4, np.clip((q - 0.45) * 2, 0, 0.8) * np.clip(u / edge * 1.6 - v / edge, 0, 1)
           * body)
    # the heart, with a hooked tail that turns
    heart = 4.2 * size
    c.over(colour("grey0") * 0.2, np.clip((heart - r) * 2, 0, 1))
    hook = [at(heart * 0.6 + t * 0.7, turn * 2 + 1.5 + t * 0.34, flat) for t in range(9)]
    c.streak(hook, 2.6 * size, colour("grey0") * 0.2)
    rng = np.random.default_rng(9)
    for i in range(9):
        p = at(edge * (0.3 + 0.6 * rng.random()), rng.random() * TAU + turn * 2, flat)
        c.poly([(p[0] - 0.7, p[1]), (p[0], p[1] - 0.7), (p[0] + 0.7, p[1]), (p[0], p[1] + 0.7)],
               colour("grey5"))


def whirl(turn, size=1.0, bright=1.0, arcs=None, flat=FLAT):
    c = Canvas()
    threads(c, turn, False, size, flat)
    galaxy(c, turn, size, bright, flat)
    threads(c, turn, True, size, flat)
    if arcs is not None:
        rng = np.random.default_rng(100 + arcs)
        for i in range(2):
            a = rng.random() * TAU
            pts = [at(30 * size, a + k * 0.55, flat) for k in range(3)]
            bolt(c, pts[0], pts[1], rng, 1.3, 9)
            bolt(c, pts[1], pts[2], rng, 1.0, 8)
    return c


def seed_frame(i):
    """Before it lights: a black knot of threads."""
    c = Canvas()
    threads(c, i * 0.7, False, 0.55 + 0.2 * i, 0.85)
    r = plane(0.85)[0]
    c.over(colour("grey0") * 0.2, np.clip((9 + 4 * i - r) / 2, 0, 1))
    threads(c, i * 0.7, True, 0.5 + 0.2 * i, 0.85)
    return c


def burst_frame(i):
    c = whirl(i * 0.5, 0.6 + 0.15 * i, 0.35 + 0.2 * i, flat=0.75 - 0.05 * i)
    rng = np.random.default_rng(50 + i)
    for k in range(9):
        a = k * TAU / 9 + rng.random() * 0.4 + i * 0.3
        reach = (26 + 20 * rng.random()) * (0.75 + 0.13 * i)
        end = (MID + math.cos(a) * reach, MID + math.sin(a) * reach * 0.8)
        bolt(c, (MID, MID), end, rng, 2.2 - 0.3 * i, 14)
    r = plane(1)[0]
    c.over(colour("grey5"), np.clip((7 - 2 * i - r) / 3, 0, 1))
    return c


def collapse_frame(i):
    c = Canvas()
    flat = (0.24, 0.07)[i]
    size = (0.85, 0.6)[i]
    threads(c, 0.9, False, size, flat)
    galaxy(c, 0.9, size, 1.15, flat)
    threads(c, 0.9, True, size, flat)
    return c


def spark_frame():
    c = Canvas()
    rng = np.random.default_rng(4)
    bolt(c, at(17, math.pi), at(17, 0), rng, 1.6, 9)
    return c


def ring_frame():
    """The wave it leaves, to be drawn large."""
    c = Canvas()
    for width, col, alpha in ((5.0, "teal0", 0.8), (2.4, "teal2", 1.0), (0.9, "teal4", 1.0)):
        pts = [at(44, k * TAU / 60) for k in range(61)]
        inner = [at(44 - width, k * TAU / 60) for k in range(61)]
        c.poly(pts + inner[::-1], colour(col), alpha)
    return c


def performance():
    out = [seed_frame(i) for i in range(SEED)]
    out += [burst_frame(i) for i in range(BURST)]
    out += [whirl(i * TAU / 4 / LOOP, arcs=i if i % 3 != 2 else None) for i in range(LOOP)]
    out += [collapse_frame(0), collapse_frame(1), spark_frame(), ring_frame()]
    return [c.frame(PAL) for c in out]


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
    with open("src/mods/card_anim_hole_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_hole_frames.py. */
#ifndef GUARD_CARD_ANIM_HOLE_FRAMES_H
#define GUARD_CARD_ANIM_HOLE_FRAMES_H

#include "card_anim.h"

/* 96 x 96 pixel frames, LZ77 compressed 4bpp tiles in row order: the black
   knot, the lightning, the whirl turning (which loops), two of it closing, a
   spark and a ring. */
#define HOLE_FRAME_TILES %d
#define HOLE_SEED %d
#define HOLE_BURST %d
#define HOLE_LOOP %d
#define HOLE_COLLAPSE (HOLE_SEED + HOLE_BURST + HOLE_LOOP)
#define HOLE_SPARK (HOLE_COLLAPSE + 2)
#define HOLE_RING (HOLE_COLLAPSE + 3)

extern const u16 gHolePalette[16];
extern const u8 *const gHoleFrames[];

#endif
""" % (SIZE // 8, SEED, BURST, LOOP))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    frames = performance()
    if "--sheet" in sys.argv:
        sheet = Image.new("RGB", (6 * 290, (len(frames) + 5) // 6 * 290), (6, 10, 14))
        for n, f in enumerate(frames):
            im = np.array(f.image())
            im[f.px == 0] = (6, 10, 14)
            sheet.paste(Image.fromarray(im).resize((288, 288), Image.NEAREST),
                        (n % 6 * 290, n // 6 * 290))
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    write(frames)


if __name__ == "__main__":
    main()
