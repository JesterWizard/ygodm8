#!/usr/bin/env python3
"""Draws the Final Destiny animation in the shared soft style: the card's
mushroom cloud, lit from inside, going up from a white point over the running
figure and the stake, then thinning to smoke; and the puffs of the wave.

usage: tools/mods/gen_destiny_frames.py [--sheet out.png]
Writes src/mods/card_anim_destiny_frames.c and .h.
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

# the art's colours: fire from deep crimson to white, and violet smoke
PAL = Palette(
              smoke=[(46, 24, 48), (82, 44, 74), (124, 70, 96), (170, 108, 112)],
              fire=[(96, 14, 40), (150, 24, 56), (206, 40, 56), (236, 92, 56),
                    (250, 146, 72), (255, 200, 112), (255, 236, 180), (255, 255, 244)],
              glow=[(196, 80, 128), (128, 52, 112)])
IGNITE, RISE, ROLL, FADE = 2, 5, 6, 3
GROUND = 84  # where the column stands, in the frame
MID = 48.0

# the colours a cloud runs through, from its shadows to its hottest
RUN = ("smoke0", "smoke1", "fire0", "smoke2", "fire1", "fire2", "fire3",
       "fire4", "fire5", "fire6", "fire7")


def colour(name):
    return np.array(PAL.colours[PAL[name]], float)


def shade(value):
    """A picture of heats, 0 to 1, as colours."""
    stops = [colour(n) for n in RUN]
    pos = np.linspace(0, 1, len(stops))
    return np.stack([np.interp(value, pos, [s[i] for s in stops]) for i in range(3)], -1)


YY, XX = (np.indices((BIG, BIG)) + 0.5) / SS
_GRIDS = [np.random.default_rng(s).random((64, 64)) for s in (3, 8)]


def noise(scale, dx, dy, grid=0):
    """Smooth noise, -1 to 1, of blobs about scale pixels wide."""
    g = _GRIDS[grid]
    x = (XX + dx) / scale
    y = (YY + dy) / scale
    ix, iy = np.floor(x).astype(int), np.floor(y).astype(int)
    fx, fy = x - ix, y - iy
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b = g[iy % 64, ix % 64], g[iy % 64, (ix + 1) % 64]
    c, d = g[(iy + 1) % 64, ix % 64], g[(iy + 1) % 64, (ix + 1) % 64]
    return ((a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy) * 2 - 1


class Churn:
    """The turbulence, carried round a small circle so a full turn loops."""

    def __init__(self, phase):
        dx, dy = 2.5 * math.cos(phase), 2.5 * math.sin(phase)
        self.coarse = noise(7, dx, dy)
        self.fine = noise(3.2, -dy, dx, 1)


def lobe(c, ch, x, y, rx, ry, heat, under=0.35, alpha=1.0):
    """One ragged billow: hot underneath and in its creases, smoke on top."""
    u, v = (XX - x) / rx, (YY - y) / ry
    q = np.hypot(u, v) + 0.16 * ch.coarse + 0.1 * ch.fine
    body = np.clip((1.04 - q) / 0.12, 0, 1)
    value = heat + under * v - 0.24 * q * q + 0.2 * ch.fine - 0.12 * u
    c.over(shade(np.clip(value, 0, 1)), body * alpha)


def glow(c, x, y, rx, ry, name, strength=1.0):
    q = np.hypot((XX - x) / rx, (YY - y) / ry)
    c.over(colour(name), np.clip((1 - q) * 1.6, 0, 1) * strength)


def thin_ring(c, x, y, rx, ry, width, name, half=None):
    pts = []
    a0, a1 = {None: (0, TAU), "near": (0, TAU / 2)}[half]
    for k in range(41):
        a = a0 + (a1 - a0) * k / 40
        pts.append((x + math.cos(a) * rx, y + math.sin(a) * ry))
    if half:
        c.streak(pts, width * 1.6, colour(name))
    else:
        inner = [(x + math.cos(TAU * k / 40) * (rx - width),
                  y + math.sin(TAU * k / 40) * (ry - width * ry / rx)) for k in range(41)]
        c.poly(pts + inner[::-1], colour(name))


def bolt(c, a, b, rng, width):
    pts = [a, b]
    for level in range(3):
        out = [pts[0]]
        for p, q in zip(pts, pts[1:]):
            off = (rng.random() - 0.5) * 9 / (level + 1)
            d = (q[0] - p[0], q[1] - p[1])
            k = math.hypot(*d) or 1
            out += [((p[0] + q[0]) / 2 - d[1] / k * off, (p[1] + q[1]) / 2 + d[0] / k * off), q]
        pts = out
    c.streak(pts, width * 2.4, colour("glow0"), 0.9)
    c.streak(pts, width, colour("fire7"))


def silhouettes(c, phase):
    """The art's runner and broken stake, black against the light."""
    ink = colour("ink")

    def limb(points, w0, w1):
        for i, (p, q) in enumerate(zip(points, points[1:])):
            d = (q[0] - p[0], q[1] - p[1])
            k = math.hypot(*d) or 1
            a, b = w0 + (w1 - w0) * i / 2, w0 + (w1 - w0) * (i + 1) / 2
            n = (-d[1] / k, d[0] / k)
            c.poly([(p[0] + n[0] * a, p[1] + n[1] * a), (q[0] + n[0] * b, q[1] + n[1] * b),
                    (q[0] - n[0] * b, q[1] - n[1] * b), (p[0] - n[0] * a, p[1] - n[1] * a)], ink)

    limb([(14, 90), (11, 71)], 1.5, 1.0)
    limb([(6, 76), (12, 75)], 0.9, 0.7)
    limb([(12, 79), (17, 73)], 0.8, 0.5)
    s = math.sin(phase)
    neck, hip = (33, 75), (37, 82)
    limb([neck, hip], 2.6, 1.9)
    c.poly([(31 + 2.2 * math.cos(a * TAU / 12), 72 + 2.4 * math.sin(a * TAU / 12))
            for a in range(12)], ink)
    for k in (s, -s):
        knee = (hip[0] - 3.5 * k, hip[1] + 4 - max(k, 0))
        limb([hip, knee, (knee[0] - 1 - 2 * k, knee[1] + 5)], 1.4, 0.8)
        elbow = (neck[0] + 3 * k, neck[1] + 3)
        limb([neck, elbow, (elbow[0] - 2 + 2 * k, elbow[1] + 1 - 2 * k)], 1.1, 0.7)


def pool(c, ch, reach):
    """The light on the ground and the rays of dirt thrown across it."""
    glow(c, MID, GROUND + 1, 46 * reach, 11 * reach, "glow1", 0.9)
    glow(c, MID, GROUND, 34 * reach, 8 * reach, "fire3")
    glow(c, MID, GROUND - 1, 24 * reach, 6 * reach, "fire5")
    glow(c, MID, GROUND - 2, 15 * reach, 4.5 * reach, "fire7")
    rng = np.random.default_rng(6)
    for i in range(16):
        a = i * TAU / 16 + rng.random() * 0.3
        r0, r1 = 14 * reach, (30 + 18 * rng.random()) * reach
        pts = [(MID + math.cos(a) * (r0 + (r1 - r0) * t / 6),
                GROUND + math.sin(a) * (r0 + (r1 - r0) * t / 6) * 0.25) for t in range(7)]
        c.streak(pts, 1.6, colour("fire%d" % (3 + i % 3)))


def cloud(c, ch, rise, roll, cool=0.0):
    """The column and its cap; rise 0 to 1, roll the turn of the billows."""
    top = GROUND - 8 - 46 * rise
    g = 0.35 + 0.65 * rise
    hot = 0.66 - cool
    # the stem: billows climbing it
    for k in range(7):
        h = (k + roll / TAU) / 7
        y = GROUND - 4 - h * (GROUND - 4 - top)
        w = (5.5 + 7 * (2 * h - 1) ** 2) * g
        lobe(c, ch, MID + 1.2 * math.sin(k * 2.4), y, w, 7 * g, hot + 0.1 - 0.12 * h, 0.1)
    core = [(MID - 1 + 2 * math.sin(t + roll), GROUND - 2 - t * (GROUND - top) / 8) for t in range(9)]
    c.streak(core, 4.5 * g, colour("fire6"), max(0, 0.95 - cool * 2))
    # the foot's skirt
    for side in (-1, 1):
        for x, ry, lag in ((21, 4, 0.0), (13, 5.5, 1.6), (6, 7, 3.1)):
            lobe(c, ch, MID + side * (x * g + math.sin(roll + lag)), GROUND - 4 - ry * 0.4 * g,
                 (ry + 3) * g, ry * g, hot + 0.06, 0.3)
    # the cap: rim billows rolling under, the crown over them
    cy = top
    for x, y, rx, ry, heat, lag in ((31, 6, 11, 9, -0.06, 0.0), (23, -4, 13, 11, -0.1, 1.3),
                                    (20, 9, 12, 8, 0.1, 2.2), (9, -10, 14, 12, -0.14, 2.5),
                                    (9, 8, 12, 9, 0.16, 4.0)):
        for side in (-1, 1):
            lobe(c, ch, MID + side * (x + 1.8 * math.cos(roll - lag)) * g,
                 cy + (y + 1.8 * math.sin(roll - lag)) * g, rx * g, ry * g, hot + heat,
                 0.52)
    lobe(c, ch, MID + 2 * math.sin(roll), cy - 8 * g, 16 * g, 12 * g, hot - 0.08, 0.55)
    lobe(c, ch, MID, cy + 2 * g, 13 * g, 9 * g, hot + 0.2, 0.2)
    if cool < 0.2:
        glow(c, MID, cy + 7 * g, 14 * g, 6 * g, "fire7", 0.85)


def scene(rise, roll, run, ring=None, arcs=None, ch=None):
    ch = ch or Churn(roll)
    c = Canvas()
    pool(c, ch, 0.6 + 0.4 * rise)
    cloud(c, ch, rise, roll)
    if ring is not None:  # the halo round the column
        thin_ring(c, MID, GROUND - 24 * rise - 4, 26 * ring, 6.5 * ring, 1.7, "fire7", "near")
    if arcs is not None:
        rng = np.random.default_rng(70 + arcs)
        cy = GROUND - 8 - 46 * rise
        for side in (-1, 1):
            a = (MID + side * 6, cy + rng.random() * 8 - 4)
            bolt(c, a, (MID + side * (24 + 14 * rng.random()), cy + rng.random() * 22 - 12),
                 rng, 1.1)
    silhouettes(c, run)
    return c


def point():
    """The card turned to a point of light."""
    c = Canvas()
    glow(c, MID, MID, 20, 20, "glow1", 0.85)
    glow(c, MID, MID, 13, 13, "fire3")
    glow(c, MID, MID, 9, 9, "fire6")
    for k, reach in enumerate((30, 22, 30, 22)):
        a = k * TAU / 4
        c.streak([(MID + math.cos(a) * reach * t / 6, MID + math.sin(a) * reach * t / 6)
                  for t in range(-6, 7)], 4, colour("fire7"))
    glow(c, MID, MID, 7, 7, "fire7")
    return c


def ignite(i):
    """A blinding dome on the ground."""
    c = Canvas()
    ch = Churn(i)
    reach = (0.7, 1.0)[i]
    pool(c, ch, reach + 0.1)
    lobe(c, ch, MID, GROUND - 7 - 6 * i, 22 * reach, 17 * reach, 0.88, 0.25)
    glow(c, MID, GROUND - 5 - 6 * i, 18 * reach, 13 * reach, "fire7")
    rng = np.random.default_rng(20 + i)
    for k in range(11):
        a = math.pi + k * math.pi / 10
        r = (30 + 20 * rng.random()) * reach
        c.streak([(MID + math.cos(a) * r * t / 8, GROUND - 6 + math.sin(a) * r * t / 8)
                  for t in range(2, 9)], 2.6, colour("fire7"))
    return c


def fade(i):
    """The cloud cooled to smoke and coming apart."""
    c = Canvas()
    ch = Churn(i * 1.3)
    cloud(c, ch, 1.0 + 0.06 * i, i * 1.3, cool=0.2 + 0.13 * i)
    holes = noise(9, 11 * i, 5 * i, 1) + 0.5 * ch.fine
    c.a *= np.clip((holes + 1.0 - 0.34 * (i + 1)) * 3, 0, 1)
    return c


def performance():
    out = [point(), ignite(0), ignite(1)]
    for i in range(RISE):
        t = (i + 1) / RISE
        out.append(scene(1 - (1 - t) ** 2, TAU * i / ROLL, TAU * i / 4,
                         ring=None if i < 3 else 0.5 + 0.25 * (i - 3)))
    for i in range(ROLL):
        out.append(scene(1, TAU * i / ROLL, TAU * i / ROLL + TAU / 12,
                         ring=1.0 + 0.1 * math.sin(TAU * i / ROLL),
                         arcs=i if i % 3 != 2 else None))
    out += [fade(i) for i in range(FADE)]
    return [c.frame(PAL) for c in out]


def puff(k):
    """A tongue of fire for the wave, 32 pixels square, wide and low so that
    neighbours join."""
    c = Canvas()
    ch = Churn(k * 2.1)
    glow(c, 16, 20, 16, 8, "fire1", 0.9)
    lobe(c, ch, 16, 20, 13, 6, 0.7, 0.3)
    lobe(c, ch, 9 + 3 * k, 16, 6, 6, 0.55, 0.45)
    lobe(c, ch, 23 - 4 * k, 19, 7, 5, 0.85, 0.2)
    glow(c, 16, 21, 10, 3.5, "fire7")
    for side in (-1, 1):  # trailing along the ground
        c.streak([(16 + side * t * 3.2, 22 - t * 0.3) for t in range(6)], 3.5, colour("fire3"))
    rng = np.random.default_rng(40 + k)
    for i in range(4):
        x, y = 5 + rng.random() * 22, 7 + rng.random() * 7
        c.streak([(x, y), (x + (x - 16) * 0.1, y - 2), (x + (x - 16) * 0.2, y - 4)], 1.8,
                 colour("fire5"))
    return c.frame(PAL)


def rgb555(c):
    return c[0] >> 3 | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def array(f, name, data):
    f.write("static const u8 %s[] __attribute__((aligned(4))) = {\n" % name)
    for i in range(0, len(data), 16):
        f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
    f.write("};\n\n")


def cut(frame):
    """The 32x32 corner of a frame as 4bpp tiles."""
    out = bytearray()
    for ty in range(4):
        for tx in range(4):
            tile = frame.px[ty * 8:ty * 8 + 8, tx * 8:tx * 8 + 8].reshape(-1)
            out += bytes(int(tile[i]) | int(tile[i + 1]) << 4 for i in range(0, 64, 2))
    return out


def write(frames):
    total = 0
    with open("src/mods/card_anim_destiny_frames.c", "w") as f:
        f.write('/* Generated by tools/mods/gen_destiny_frames.py. */\n'
                '#include "global.h"\n#include "card_anim_destiny_frames.h"\n\n')
        f.write("const u16 gDestinyPalette[16] = {\n  %s\n};\n\n"
                % ", ".join("0x%04X" % rgb555(c) for c in PAL.colours))
        for n, frame in enumerate(frames):
            data = lz77(frame.tiles())
            total += len(data)
            array(f, "sFrame%d" % n, data)
        f.write("const u8 *const gDestinyFrames[] = {\n")
        for n in range(len(frames)):
            f.write("  sFrame%d,\n" % n)
        f.write("};\n\n")
        for k in range(3):
            array(f, "sPuff%d" % k, cut(puff(k)))
        f.write("const struct CardAnimGfx gDestinySprites[] = {\n")
        for k in range(3):
            f.write("  {sPuff%d, 4, 4},\n" % k)
        f.write("};\n")
    with open("src/mods/card_anim_destiny_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_destiny_frames.py. */
#ifndef GUARD_CARD_ANIM_DESTINY_FRAMES_H
#define GUARD_CARD_ANIM_DESTINY_FRAMES_H

#include "card_anim.h"

/* 96 x 96 pixel frames, LZ77 compressed 4bpp tiles in row order: the point of
   light, the dome, the column rising, the cloud turning over (which loops) and
   its smoke coming apart. */
#define DESTINY_FRAME_TILES %d
#define DESTINY_IGNITE 1
#define DESTINY_RISE (DESTINY_IGNITE + %d)
#define DESTINY_RISE_FRAMES %d
#define DESTINY_ROLL (DESTINY_RISE + DESTINY_RISE_FRAMES)
#define DESTINY_ROLL_FRAMES %d
#define DESTINY_FADE (DESTINY_ROLL + DESTINY_ROLL_FRAMES)
#define DESTINY_FADE_FRAMES %d

extern const u16 gDestinyPalette[16];
extern const u8 *const gDestinyFrames[];
/* 32x32: three puffs of the wave */
extern const struct CardAnimGfx gDestinySprites[];

#endif
""" % (SIZE // 8, IGNITE, RISE, ROLL, FADE))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    frames = performance()
    if "--sheet" in sys.argv:
        every = frames + [puff(k) for k in range(3)]
        sheet = Image.new("RGB", (5 * 290, (len(every) + 4) // 5 * 290), (14, 6, 10))
        for n, f in enumerate(every):
            im = np.array(f.image())
            im[f.px == 0] = (14, 6, 10)
            sheet.paste(Image.fromarray(im).resize((288, 288), Image.NEAREST),
                        (n % 5 * 290, n // 5 * 290))
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    write(frames)


if __name__ == "__main__":
    main()
