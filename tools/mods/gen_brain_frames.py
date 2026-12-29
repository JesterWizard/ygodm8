#!/usr/bin/env python3
"""Draws the Brain Control animation from the card's art: the brain before its
burst of light, one green clawed hand in seven poses (the other is its mirror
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
POSES = len(range(7))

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


# knuckle, direction, the three bones, width; little finger to index, then the
# thumb, which closes the other way
FINGERS = (((25, 27), -1.50, (8, 6, 5), 5.6),
           ((30, 30), -0.98, (10, 8, 6), 6.0),
           ((33, 35), -0.52, (11, 9, 7), 6.4),
           ((32, 42), -0.06, (10, 8, 6), 6.6))
THUMB = ((17, 50), 0.50, (10, 8, 6), 7.4)
# how far each finger is curled in each pose (the thumb last): four of a ripple
# running across the hand, closing, clutching, and a tighter squeeze
CURLS = ((0.55, 0.20, 0.00, 0.10, 0.25),
         (0.15, 0.60, 0.20, 0.00, 0.10),
         (0.00, 0.20, 0.60, 0.20, 0.00),
         (0.20, 0.00, 0.20, 0.60, 0.15),
         (0.65, 0.60, 0.55, 0.50, 0.55),
         (1.00, 1.00, 0.95, 0.90, 0.95),
         (1.20, 1.15, 1.10, 1.10, 1.15))


def bones(base, angle, lengths, bends):
    pts, angles = [base], []
    a = angle
    for length, bend in zip(lengths, bends):
        a += bend
        x, y = pts[-1]
        pts.append((x + math.cos(a) * length, y + math.sin(a) * length))
        angles.append(a)
    return pts, angles


def digit(c, pts, angles, width, hook):
    """One finger over whatever is behind it: its own outline, bulging joints,
    a lit upper side and a hooked claw."""
    widths = [width * 1.1, width * 0.86, width * 0.74, width * 0.58]
    limb(c, pts, widths, "ink", 1.1)
    limb(c, pts, widths, "green1")
    limb(c, [(x - 0.5, y - 0.9) for x, y in pts], [w * 0.45 for w in widths], "green2")
    for i, (x, y) in enumerate(pts[1:-1], 1):
        dot(c, x, y, widths[i] * 0.6, "green1")
        dot(c, x - 0.5, y - 0.8, widths[i] * 0.34, "green3")
        a = angles[i] + math.pi / 2
        c.streak([(x + math.cos(a) * d - 0.9, y + math.sin(a) * d) for d in (-2.6, 0, 2.6)], 1.2,
                 colour("green0"))
    tip, a = pts[-1], angles[-1]
    mid = (tip[0] + math.cos(a + hook * 0.4) * 3.4, tip[1] + math.sin(a + hook * 0.4) * 3.4)
    end = (mid[0] + math.cos(a + hook) * 3.2, mid[1] + math.sin(a + hook) * 3.2)
    limb(c, [tip, mid, end], [width * 0.55, width * 0.34, 0.5], "ink", 0.6)
    limb(c, [tip, mid, end], [width * 0.3, width * 0.16, 0.2], "flesh0")


def hand(pose):
    """The left hand, reaching right for the card, seen from the back."""
    curls = CURLS[pose]
    c = Canvas()
    palm = (21, 39)
    wrist = [(3, 63), (10, 53), palm]
    digits = []
    for (base, angle, lengths, width), k in zip(FINGERS, curls):
        pts, angles = bones(base, angle, lengths, (0.12 + 0.20 * k, 0.16 + 0.62 * k, 0.10 + 0.55 * k))
        digits.append((pts, angles, width, 0.6))
    base, angle, lengths, width = THUMB
    pts, angles = bones(base, angle, lengths,
                        (-0.10 - 0.25 * curls[4], -0.35 - 0.60 * curls[4], -0.30 - 0.40 * curls[4]))
    digits.append((pts, angles, width, -0.6))
    shapes = [(wrist, [10, 9.5, 17])] + [([palm, pts[0]], [13, w * 1.2]) for pts, _, w, _ in digits]
    shapes += [(pts, [w * 1.1, w * 0.86, w * 0.74, w * 0.58]) for pts, _, w, _ in digits]
    # the red aura, licking up off the whole hand
    rng = np.random.default_rng(5 + pose)
    for pts, widths in shapes:
        limb(c, pts, widths, "red0", 3.2)
    for pts, _, _, _ in digits:
        for x, y in pts[1:]:
            h = 5 + 6 * rng.random()
            c.streak([(x - 2, y + 1), (x - 3 - rng.random() * 3, y - h * 0.5), (x - 1.5, y - h)], 3.6,
                     colour("red1"))
    for pts, widths in shapes:
        limb(c, pts, widths, "red1", 1.7)
    # the wrist and palm, with the tendons standing out to each knuckle
    for pts, widths in shapes[:6]:
        limb(c, pts, widths, "ink", 1.1)
    for pts, widths in shapes[:6]:
        limb(c, pts, widths, "green1")
    limb(c, [(4, 60), (11, 50), (20, 38)], [3.5, 3.5, 7], "green2")
    for pts, _, _, _ in digits[:4]:
        c.streak([(13, 49), ((13 + pts[0][0]) / 2, (49 + pts[0][1]) / 2 - 0.8), pts[0]], 1.8,
                 colour("green2"))
        c.streak([(15, 50), ((15 + pts[0][0]) / 2 + 1, (50 + pts[0][1]) / 2 + 0.8),
                  (pts[0][0] + 0.5, pts[0][1] + 2)], 1.2, colour("green0"))
    # fingers one over another, the little one furthest back
    for pts, angles, width, hook in digits:
        digit(c, pts, angles, width, hook)
    for pts, _, width, _ in digits[:4]:
        dot(c, pts[0][0] - 0.8, pts[0][1] - 0.8, width * 0.3, "green3")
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


def small(p):
    return (32 + (p[0] - 32) * 0.84, 34 + (p[1] - 34) * 0.84)


def brain():
    c = Canvas()
    rng = np.random.default_rng(8)
    # the burst behind it
    r = np.hypot(XX - 32, (YY - 34) * 1.25)
    a = np.arctan2(YY - 34, XX - 32)
    spokes = 0.5 + 0.5 * np.sin(a * 18 + 2 * np.sin(a * 7))
    c.over(colour("light0"), np.clip((27.5 + 3 * spokes - r) / 2, 0, 1) * (spokes > 0.45))
    c.over(colour("light1"), np.clip((27 - r) / 2, 0, 1) * (spokes > 0.75))
    c.over(colour("light2"), np.clip((23 - r) / 3, 0, 1))
    half = [(32, 19), (23, 16), (13, 20), (7, 29), (6, 39), (11, 47), (20, 51), (28, 50), (32, 46)]
    for flip in (False, True):
        pts = [(64 - x, y) for x, y in half] if flip else half
        pts = [small(p) for p in pts]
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
            pts = curve([small((64 - x, y) if flip else (x, y)) for x, y in f])
            for p, q in zip(pts, pts[1:]):
                limb(c, [p, q], [2.1, 2.1], "flesh0")
            for p, q in zip(pts, pts[1:]):
                limb(c, [(p[0] - 0.5, p[1] - 1.8), (q[0] - 0.5, q[1] - 1.8)], [1.3, 1.3], "flesh3")
    limb(c, [small(p) for p in ((32, 19), (31, 28), (33, 37), (32, 47))], [2, 2.6, 2.4, 2], "ink")
    return c.frame(PAL)


def ring():
    """The pull of the mind, 64 by 32 pixels, drawn scaled up."""
    c = Canvas()
    r = np.hypot((XX - 32) / 29.0, (YY - 16) / 13.0)
    c.over(colour("red1"), np.clip(1 - np.abs(r - 1) / 0.11, 0, 1))
    c.over(colour("light2"), np.clip(1 - np.abs(r - 1) / 0.045, 0, 1))
    return c.frame(PAL)


def cut(frame, side, tall=None):
    out = bytearray()
    for ty in range((tall or side) // 8):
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
        for name, frame, side, tall in [("sHand%d" % i, h, SIDE, SIDE) for i, h in enumerate(hands)] + others:
            data = lz77(cut(frame, side, tall))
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

/* LZ77 compressed 4bpp tiles in row order. The left hand, 64x64: four of a
   rippling of the fingers, closing, clutching and squeezing. */
#define BRAIN_HAND_POSES %d

extern const u16 gBrainPalette[16];
extern const u8 *const gBrainHands[];
extern const u8 *const gBrain;     /* 64x64 */
extern const u8 *const gBrainRing; /* 64x32 */

#endif
""" % POSES)
    print(total, "bytes compressed")


def main():
    hands = [hand(i) for i in range(POSES)]
    others = [("sBrain", brain(), SIDE, SIDE), ("sRing", ring(), 64, 32)]
    if "--sheet" in sys.argv:
        every = hands + [o[1] for o in others]
        sheet = Image.new("RGB", (5 * 386, (len(every) + 4) // 5 * 386), (34, 22, 28))
        for n, f in enumerate(every):
            im = np.array(f.image())
            im[f.px == 0] = (34, 22, 28)
            sheet.paste(Image.fromarray(im[:64, :64]).resize((384, 384), Image.NEAREST), (n % 5 * 386, n // 5 * 386))
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    write(hands, others)


if __name__ == "__main__":
    main()
