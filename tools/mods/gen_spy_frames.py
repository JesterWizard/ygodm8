#!/usr/bin/env python3
"""Draws the Inexperienced Spy animation: the card's spy, recreated part by
part so the head can turn, the glasses can flash and the hat can tip, and the
light that picks out a card.

usage: tools/mods/gen_spy_frames.py [--sheet out.png]
Writes src/mods/card_anim_spy_frames.c and .h.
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
PAL = Palette(coat=[(96, 48, 40), (152, 88, 56), (200, 128, 88), (240, 176, 128)],
              hat=[(56, 32, 32), (104, 64, 48)],
              green=[(16, 72, 56), (32, 136, 104), (112, 208, 160)],
              pink=[(232, 136, 184)],
              pale=[(208, 200, 184), (255, 255, 240)],
              red=[(224, 32, 56), (255, 128, 112)])

YY, XX = (np.indices((BIG, BIG)) + 0.5) / SS


def colour(name):
    return np.array(PAL.colours[PAL[name]], float)


def curve(points, n=8):
    """A closed smooth outline through the points."""
    out = []
    m = len(points)
    for i in range(m):
        p0, p1, p2, p3 = (points[(i + k - 1) % m] for k in range(4))
        for s in range(n):
            t = s / n
            out.append(tuple(0.5 * (2 * p1[d] + (p2[d] - p0[d]) * t +
                                    (2 * p0[d] - 5 * p1[d] + 4 * p2[d] - p3[d]) * t * t +
                                    (3 * p1[d] - p0[d] - 3 * p2[d] + p3[d]) * t ** 3)
                             for d in (0, 1)))
    return out


def part(c, points, name, edge=1.3, smooth=True):
    """A shape with a dark rim round it, as the reference draws its figures."""
    pts = curve(points) if smooth else points
    cx = sum(p[0] for p in pts) / len(pts)
    cy = sum(p[1] for p in pts) / len(pts)
    grown = []
    for x, y in pts:
        d = math.hypot(x - cx, y - cy) or 1
        grown.append((x + (x - cx) / d * edge, y + (y - cy) / d * edge))
    c.poly(grown, colour("ink"))
    c.poly(pts, colour(name))


def fold(c, points, width, name):
    c.streak(curve_open(points), width, colour(name))


def curve_open(points, n=6):
    pts = [points[0]] + list(points) + [points[-1]]
    out = []
    for i in range(1, len(pts) - 2):
        p0, p1, p2, p3 = pts[i - 1:i + 3]
        for s in range(n):
            t = s / n
            out.append(tuple(0.5 * (2 * p1[d] + (p2[d] - p0[d]) * t +
                                    (2 * p0[d] - 5 * p1[d] + 4 * p2[d] - p3[d]) * t * t +
                                    (3 * p1[d] - p0[d] - 3 * p2[d] + p3[d]) * t ** 3)
                             for d in (0, 1)))
    out.append(pts[-2])
    return out


def oval(x, y, rx, ry, n=24):
    return [(x + math.cos(i * TAU / n) * rx, y + math.sin(i * TAU / n) * ry) for i in range(n)]


def body(c):
    # trousers and the shiny shoes under the coat's hem
    part(c, [(34, 68), (58, 68), (60, 86), (50, 88), (46, 78), (42, 88), (32, 86)], "green1")
    fold(c, [(38, 72), (36, 80), (38, 86)], 3, "green0")
    fold(c, [(53, 72), (55, 80), (53, 86)], 3, "green2")
    for x in (35, 59):
        part(c, oval(x, 89, 9, 4.5), "green0")
        c.streak([(x - 5, 88), (x - 1, 86.5), (x + 3, 87)], 2.2, colour("green2"))
        c.poly(oval(x - 3, 87.5, 1.6, 1), colour("pale1"))
    # the coat, too big for him
    part(c, [(33, 41), (48, 38), (63, 42), (72, 54), (76, 72), (80, 85), (68, 83), (62, 87),
             (56, 74), (46, 72), (36, 75), (28, 86), (16, 84), (22, 68), (24, 52)], "coat2")
    for pts, w, name in (([(30, 52), (27, 64), (20, 80)], 6, "coat1"),
                         ([(64, 50), (70, 66), (75, 82)], 7, "coat3"),
                         ([(58, 56), (60, 70), (62, 84)], 3, "coat1"),
                         ([(40, 56), (38, 66), (33, 76)], 3, "coat1"),
                         ([(48, 50), (49, 62), (47, 72)], 2, "coat0"),
                         ([(68, 60), (72, 72), (71, 80)], 2, "coat0"),
                         ([(26, 66), (24, 74), (25, 82)], 2, "coat0")):
        fold(c, pts, w, name)


def arm(c, side, hand):
    """A sleeve from the shoulder to the hand."""
    sx = 48 + side * 17
    hx, hy = hand
    mx, my = 48 + side * 26, (48 + hy) / 2 + 9
    part(c, [(sx - side * 4, 43), (sx + side * 6, 47), (mx + side * 3, my + 3), (mx - side * 4, my + 5),
             (hx + side * 3, hy + 6), (hx - side * 2, hy - 2), (mx - side * 6, my - 6)], "coat2")
    fold(c, [(sx, 47), (mx, my), (hx + side * 2, hy + 3)], 4, "coat1" if side < 0 else "coat3")
    part(c, oval(hx, hy, 4.5, 4.2), "coat3")
    for k in (-1.4, 1.4):
        c.streak([(hx - 3, hy + k), (hx, hy + k), (hx + 3, hy + k)], 1, colour("coat1"))


def head(c, look, tip=0.0, flash=0.0, grin=1.0):
    """look -1 to 1 turns the face; tip lifts the hat."""
    x = 48 + look * 4
    part(c, oval(x, 30, 14, 13), "coat2")
    part(c, oval(x - 14 - look, 31, 3, 4), "coat2")
    part(c, oval(x + 14 - look, 31, 3, 4), "coat2")
    c.poly(curve([(x - 11, 33), (x, 30), (x + 11, 33), (x + 8, 42), (x, 45), (x - 8, 42)]), colour("coat3"))
    # the grin
    gx = x + look * 3
    part(c, [(gx - 9, 37), (gx, 39), (gx + 9, 37), (gx + 5, 43 + grin), (gx, 44 + grin), (gx - 5, 43 + grin)],
         "pink0", 1.0)
    c.streak(curve_open([(gx - 7, 38.5), (gx, 40.5), (gx + 7, 38.5)]), 2.4, colour("pale1"))
    # round dark glasses
    lens = []
    for side in (-1, 1):
        lx = x + look * 4 + side * 6
        part(c, oval(lx, 30.5, 5.2, 4.4), "green0", 1.2)
        lens.append((lx, 30.5))
        c.streak([(lx - 3.5, 31), (lx - 1.5, 28.5), (lx + 1, 28)], 1.8, colour("green2"))
    c.streak([(lens[0][0] + 4, 29.5), (x + look * 4, 28.5), (lens[1][0] - 4, 29.5)], 1.6, colour("ink"))
    # the collar's two points
    for side in (-1, 1):
        part(c, [(48 + side * 3, 47), (48 + side * 17, 35), (48 + side * 14, 48), (48 + side * 6, 55)],
             "pale0" if side < 0 else "pale1", 1.2, smooth=False)
    # the fedora
    hy = 20 - tip * 8
    hx = x + look * 2 + tip * 3
    lean = tip * 0.2

    def turned(points):
        return [(hx + (px * math.cos(lean) - py * math.sin(lean)),
                 hy + (px * math.sin(lean) + py * math.cos(lean))) for px, py in points]

    part(c, turned([(-12, 0), (-13, -9), (-7, -15), (0, -12), (8, -15), (13, -8), (12, 0)]), "hat1")
    c.streak(turned([(-9, -9), (-5, -13), (0, -11)]), 2.6, colour("coat0"))
    c.poly(turned([(-12.6, -5), (12.6, -5), (12.4, 0), (-12.4, 0)]), colour("green1"))
    part(c, turned([(-23, 1), (-12, -1.5), (0, -2), (12, -1.5), (23, 1), (14, 5), (0, 6), (-14, 5)]), "hat1")
    c.streak(turned(curve_open([(-19, 2), (0, 4), (19, 2)])), 2.6, colour("hat0"))
    if flash:
        for lx, ly in lens:
            c.poly(oval(lx, ly, 4.4 * flash, 3.6 * flash), colour("pale1"))
        for lx, ly in lens:
            for dx, dy in ((12, 0), (0, 9)):
                c.streak([(lx - dx * flash, ly - dy * flash), (lx - dx * flash / 2, ly - dy * flash / 2),
                          (lx, ly), (lx + dx * flash / 2, ly + dy * flash / 2),
                          (lx + dx * flash, ly + dy * flash)], 2.2, colour("pale1"))


def spy(look, tip=0.0, flash=0.0, grin=1.0):
    c = Canvas()
    body(c)
    head(c, look, tip, flash, grin)
    # hands rubbing together, or one up at the brim
    arm(c, -1, (43 + look * 2, 63))
    if tip:
        arm(c, 1, (70, 24))
    else:
        arm(c, 1, (53 + look * 2, 63))
    return c


def performance():
    out = [spy(-1), spy(0), spy(1), spy(0, flash=1.0, grin=3), spy(0.3, tip=1.0, grin=3)]
    return [c.frame(PAL) for c in out]


def light(k):
    """The ring of light on a card being read, 32 pixels square."""
    c = Canvas()
    r = np.hypot(XX - 16, YY - 16)
    size = (14, 11)[k]
    c.over(colour("red0"), np.clip(1 - np.abs(r - size) / 2.4, 0, 1))
    c.over(colour("pale1"), np.clip(1 - np.abs(r - size) / 1.0, 0, 1))
    for i in range(4):
        a = i * TAU / 4 + k * TAU / 8
        c.streak([(16 + math.cos(a) * (size + d), 16 + math.sin(a) * (size + d)) for d in range(-3, 4)],
                 2.6, colour("pale1"))
    return c.frame(PAL)


def cut(frame):
    out = bytearray()
    for ty in range(4):
        for tx in range(4):
            tile = frame.px[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8].reshape(-1)
            out += bytes(int(tile[i]) | int(tile[i + 1]) << 4 for i in range(0, 64, 2))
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
    with open("src/mods/card_anim_spy_frames.c", "w") as f:
        f.write('/* Generated by tools/mods/gen_spy_frames.py. */\n'
                '#include "global.h"\n#include "card_anim_spy_frames.h"\n\n')
        f.write("const u16 gSpyPalette[16] = {\n  %s\n};\n\n"
                % ", ".join("0x%04X" % rgb555(c) for c in PAL.colours))
        for n, frame in enumerate(frames):
            data = lz77(frame.tiles())
            total += len(data)
            array(f, "sFrame%d" % n, data)
        f.write("const u8 *const gSpyFrames[] = {\n")
        for n in range(len(frames)):
            f.write("  sFrame%d,\n" % n)
        f.write("};\n\n")
        for k in range(2):
            array(f, "sLight%d" % k, cut(light(k)))
        f.write("const struct CardAnimGfx gSpyLights[] = {\n  {sLight0, 4, 4},\n  {sLight1, 4, 4},\n};\n")
    with open("src/mods/card_anim_spy_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_spy_frames.py. */
#ifndef GUARD_CARD_ANIM_SPY_FRAMES_H
#define GUARD_CARD_ANIM_SPY_FRAMES_H

#include "card_anim.h"

/* 96 x 96 pixel frames, LZ77 compressed 4bpp tiles in row order: looking left,
   ahead and right, the glasses flashing, the hat tipped. */
#define SPY_FRAME_TILES %d
#define SPY_LEFT 0
#define SPY_AHEAD 1
#define SPY_RIGHT 2
#define SPY_FLASH 3
#define SPY_TIP 4

extern const u16 gSpyPalette[16];
extern const u8 *const gSpyFrames[];
/* 32x32: the ring of light, wide and narrow */
extern const struct CardAnimGfx gSpyLights[];

#endif
""" % (SIZE // 8))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    frames = performance()
    if "--sheet" in sys.argv:
        every = frames + [light(0), light(1)]
        sheet = Image.new("RGB", (4 * 386, (len(every) + 3) // 4 * 386), (40, 30, 34))
        for n, f in enumerate(every):
            im = np.array(f.image())
            im[f.px == 0] = (40, 30, 34)
            sheet.paste(Image.fromarray(im).resize((384, 384), Image.NEAREST),
                        (n % 4 * 386, n // 4 * 386))
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    write(frames)


if __name__ == "__main__":
    main()
