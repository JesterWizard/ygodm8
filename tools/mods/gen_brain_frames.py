#!/usr/bin/env python3
"""Draws the Brain Control animation from the card's art: the brain before its
burst of light, one green clawed hand in three poses (the other is its mirror
image) inside a red aura, and the ring of the mind's pull.

usage: tools/mods/gen_brain_frames.py [--sheet out.png]
Writes src/mods/card_anim_brain_frames.c and .h.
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
PAL = Palette(green=[(32, 80, 40), (72, 136, 72), (136, 192, 112), (208, 240, 176)],
              flesh=[(104, 24, 24), (176, 72, 56), (232, 128, 104), (255, 200, 160)],
              red=[(152, 0, 16), (240, 32, 32)],
              light=[(88, 168, 200), (168, 224, 240), (255, 255, 255)])
SIDE = 64  # the hands and the brain are 64 pixels square
POSES = 3

YY, XX = (np.indices((BIG, BIG)) + 0.5) / SS


def colour(name):
    return np.array(PAL.colours[PAL[name]], float)


def dot(c, x, y, r, name, alpha=1.0):
    c.over(colour(name), np.clip((r - np.hypot(XX - x, YY - y)) * 2, 0, 1) * alpha)


def limb(c, points, widths, name, grow=0.0):
    """A jointed, rounded shape along the points."""
    for (p, q), (a, b) in zip(zip(points, points[1:]), zip(widths, widths[1:])):
        dx, dy = q[0] - p[0], q[1] - p[1]
        k = math.hypot(dx, dy) or 1
        nx, ny = -dy / k, dx / k
        a, b = a / 2 + grow, b / 2 + grow
        c.poly([(p[0] + nx * a, p[1] + ny * a), (q[0] + nx * b, q[1] + ny * b),
                (q[0] - nx * b, q[1] - ny * b), (p[0] - nx * a, p[1] - ny * a)], colour(name))
    for p, w in zip(points, widths):
        dot(c, p[0], p[1], w / 2 + grow, name)


def finger(base, angle, lengths, curl):
    pts = [base]
    a = angle
    for length in lengths:
        x, y = pts[-1]
        pts.append((x + math.cos(a) * length, y + math.sin(a) * length))
        a += curl
    return pts, a


def hand(curl):
    """The left hand, reaching right for the card; curl 0 open, 1 clutching."""
    c = Canvas()
    palm = (23, 37)
    wrist = [(5, 62), (12, 51), palm]
    digits = []
    for base, spread, lengths, width in (((23, 29), -1.75, (10, 8, 6), 8.0),
                                          ((28, 31), -1.05, (12, 9, 7), 8.4),
                                          ((31, 37), -0.45, (12, 10, 7), 8.2),
                                          ((30, 43), 0.15, (11, 9, 6), 7.4),
                                          ((18, 44), 1.25, (9, 7), 8.6)):
        bend = 0.22 + 0.5 * curl if spread < 1 else -0.25 - 0.45 * curl
        pts, a = finger(base, spread + 0.25 * curl * (1 if spread < -0.5 else 0), lengths, bend)
        digits.append((pts, a - bend, width))
    # the red aura, licking up off the whole hand
    rng = np.random.default_rng(5 + int(curl * 4))
    shapes = [(wrist, [13, 15, 20])] + [([palm] + pts, [14] + [w] * len(pts)) for pts, _, w in digits]
    for pts, widths in shapes:
        limb(c, pts, widths[:len(pts)], "red0", 3.6)
    for pts, _, _ in digits:
        for x, y in pts[1:]:
            h = 6 + 7 * rng.random()
            c.streak([(x - 3, y + 1), (x - 4 - rng.random() * 3, y - h * 0.5), (x - 2, y - h)], 4.5,
                     colour("red1"))
    for pts, widths in shapes:
        limb(c, pts, widths[:len(pts)], "red1", 2.0)
    # ink round everything, then the skin
    for pts, widths in shapes:
        limb(c, pts, widths[:len(pts)], "ink", 1.1)
    limb(c, wrist, [11, 13, 19], "green1")
    limb(c, [(5, 58), (13, 46), (22, 33)], [4, 6, 8], "green2")
    for pts, a, w in digits:
        limb(c, pts, [w * 1.05] + [w * 0.9] * (len(pts) - 2) + [w * 0.6], "green1")
        limb(c, [(x - 0.8, y - 1.2) for x, y in pts], [w * 0.5] * len(pts), "green2")
        for x, y in pts[1:-1]:  # knuckles
            dot(c, x - 0.6, y - 1, w * 0.28, "green3")
            c.streak([(x - 2.5, y + 2), (x, y + 1), (x + 2.5, y + 2)], 1.3, colour("green0"))
        tip = pts[-1]
        nail = (tip[0] + math.cos(a + curl * 0.3) * 6, tip[1] + math.sin(a + curl * 0.3) * 6)
        limb(c, [tip, nail], [w * 0.55, 0.8], "ink", 0.6)
        limb(c, [tip, nail], [w * 0.34, 0.4], "flesh0")
    dot(c, 23, 36, 7, "green2")
    for pts in ([(10, 52), (16, 44), (25, 40)], [(15, 45), (20, 34), (27, 29)], [(19, 38), (26, 36), (31, 33)]):
        c.streak(pts, 1.6, colour("green0"))
    return c.frame(PAL)


def curve(points, n=6):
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


def brain():
    c = Canvas()
    rng = np.random.default_rng(8)
    # the burst behind it
    r = np.hypot(XX - 32, (YY - 34) * 1.25)
    a = np.arctan2(YY - 34, XX - 32)
    spokes = 0.5 + 0.5 * np.sin(a * 18 + 2 * np.sin(a * 7))
    c.over(colour("light0"), np.clip((27 + 7 * spokes - r) / 4, 0, 1) * (spokes > 0.45))
    c.over(colour("light1"), np.clip((26 - r) / 3, 0, 1) * (spokes > 0.75))
    c.over(colour("light2"), np.clip((27 - r) / 3, 0, 1))
    half = [(32, 19), (23, 16), (13, 20), (7, 29), (6, 39), (11, 47), (20, 51), (28, 50), (32, 46)]
    for flip in (False, True):
        pts = [(64 - x, y) for x, y in half] if flip else half
        outline = curve(pts)
        c.poly([(x + (x - 32) * 0.05, y + (y - 34) * 0.07) for x, y in outline], colour("ink"))
        c.poly(outline, colour("flesh1"))
        c.poly([(32 + (x - 32) * 0.86, 32 + (y - 34) * 0.8) for x, y in outline], colour("flesh2"))
    # the folds: each a dark groove with a lit ridge above it
    folds = ([(12, 27), (17, 23), (22, 26), (20, 31), (25, 34), (29, 30)],
             [(8, 36), (13, 33), (16, 38), (12, 42), (17, 45)],
             [(20, 37), (25, 40), (22, 45), (28, 47)],
             [(22, 19), (27, 22), (30, 20)],
             [(26, 26), (30, 39), (27, 42)])
    for flip in (False, True):
        for k, f in enumerate(folds):
            pts = curve([(64 - x, y) if flip else (x, y) for x, y in f])
            for p, q in zip(pts, pts[1:]):
                limb(c, [p, q], [2.1, 2.1], "flesh0")
            for p, q in zip(pts, pts[1:]):
                limb(c, [(p[0] - 0.5, p[1] - 1.8), (q[0] - 0.5, q[1] - 1.8)], [1.3, 1.3], "flesh3")
    limb(c, [(32, 19), (31, 28), (33, 37), (32, 47)], [2, 2.6, 2.4, 2], "ink")
    return c.frame(PAL)


def ring():
    """The pull of the mind, 32 pixels square, drawn scaled up."""
    c = Canvas()
    r = np.hypot(XX - 16, (YY - 16) * 1.5)
    c.over(colour("red1"), np.clip(1 - np.abs(r - 13) / 2.2, 0, 1))
    c.over(colour("light2"), np.clip(1 - np.abs(r - 13) / 0.9, 0, 1))
    return c.frame(PAL)


def cut(frame, side):
    out = bytearray()
    for ty in range(side // 8):
        for tx in range(side // 8):
            tile = frame.px[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8].reshape(-1)
            out += bytes(int(tile[i]) | int(tile[i + 1]) << 4 for i in range(0, 64, 2))
    return bytes(out)


def rgb555(c):
    return c[0] >> 3 | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def array(f, name, data):
    f.write("static const u8 %s[] __attribute__((aligned(4))) = {\n" % name)
    for i in range(0, len(data), 16):
        f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
    f.write("};\n\n")


def write(hands, others):
    total = 0
    with open("src/mods/card_anim_brain_frames.c", "w") as f:
        f.write('/* Generated by tools/mods/gen_brain_frames.py. */\n'
                '#include "global.h"\n#include "card_anim_brain_frames.h"\n\n')
        f.write("const u16 gBrainPalette[16] = {\n  %s\n};\n\n"
                % ", ".join("0x%04X" % rgb555(c) for c in PAL.colours))
        for name, frame, side in [("sHand%d" % i, h, SIDE) for i, h in enumerate(hands)] + others:
            data = lz77(cut(frame, side))
            total += len(data)
            array(f, name, data)
        f.write("const u8 *const gBrainHands[] = {\n  %s\n};\n\n"
                % ", ".join("sHand%d" % i for i in range(len(hands))))
        f.write("const u8 *const gBrain = sBrain;\nconst u8 *const gBrainRing = sRing;\n")
    with open("src/mods/card_anim_brain_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_brain_frames.py. */
#ifndef GUARD_CARD_ANIM_BRAIN_FRAMES_H
#define GUARD_CARD_ANIM_BRAIN_FRAMES_H

#include "card_anim.h"

/* LZ77 compressed 4bpp tiles in row order. The left hand, 64x64: open,
   closing, clutching. */
#define BRAIN_HAND_POSES %d

extern const u16 gBrainPalette[16];
extern const u8 *const gBrainHands[];
extern const u8 *const gBrain;     /* 64x64 */
extern const u8 *const gBrainRing; /* 32x32 */

#endif
""" % POSES)
    print(total, "bytes compressed")


def main():
    hands = [hand(i / (POSES - 1)) for i in range(POSES)]
    others = [("sBrain", brain(), SIDE), ("sRing", ring(), 32)]
    if "--sheet" in sys.argv:
        every = hands + [o[1] for o in others]
        sheet = Image.new("RGB", (len(every) * 386, 386), (34, 22, 28))
        for n, f in enumerate(every):
            im = np.array(f.image())
            im[f.px == 0] = (34, 22, 28)
            sheet.paste(Image.fromarray(im[:64, :64]).resize((384, 384), Image.NEAREST), (n * 386, 0))
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    write(hands, others)


if __name__ == "__main__":
    main()
