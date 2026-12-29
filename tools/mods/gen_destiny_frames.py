#!/usr/bin/env python3
"""Draws the Final Destiny animation: the card's mushroom cloud over the broken
plain, the runner and the stake, with the sky left to the board behind.

usage: tools/mods/gen_destiny_frames.py [--sheet out.png]
Writes src/mods/card_anim_destiny_frames.c and .h.
"""
import math
import os
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from figlib import SIZE, TAU, Frame, Palette, band, ell  # noqa: E402
from gen_reaper_frames import lz77  # noqa: E402

# the art's colours
PAL = Palette(sky=[(48, 64, 104)],
              red=[(128, 40, 80), (192, 24, 64)],
              glow=[(232, 112, 88), (248, 176, 128), (255, 232, 192)],
              earth=[(88, 40, 48), (152, 80, 72), (208, 136, 104)],
              ash=[(104, 80, 104), (168, 108, 108), (224, 152, 120), (255, 216, 184)])
BLOOM = 8 # frames of the column rising
ROLL = 6  # and of the cloud turning over, looping


def lobe(f, x, y, rx, ry, hot):
    """One billow of the cloud: lit above, red with the fire below."""
    f.part("ash1", ell(x, y, rx, ry),
           ("ash0", ell(x + rx * 0.35, y + ry * 0.45, rx * 0.8, ry * 0.6)),
           ("ash2", ell(x - rx * 0.2, y - ry * 0.25, rx * 0.65, ry * 0.55)),
           ("ash3", ell(x - rx * 0.35, y - ry * 0.45, rx * 0.3, ry * 0.25)), vol=1)
    if hot:
        f.part("red1" if hot > 1 else "glow0",
               band([(x - rx * 0.6, y + ry * 0.55), (x, y + ry * 0.8), (x + rx * 0.6, y + ry * 0.5)],
                    1, 2.5), vol=0, line=False)


def ground(f, blast):
    edge = [(2, 80), (8, 76), (18, 78), (28, 74), (40, 77), (56, 74), (68, 78), (78, 75),
            (88, 79), (94, 82), (90, 90), (70, 95), (48, 93), (26, 95), (6, 90)]
    f.part("earth1", edge,
           ("earth0", [(2, 86), (30, 84), (50, 87), (72, 84), (94, 86), (94, 96), (2, 96)]),
           vol=1)
    f.grain("earth2", "earth1", edge, 46, 8, 3, 11)
    f.grain("earth0", "earth1", edge, 34, 170, 2, 12)
    f.grain("ink", "earth0", edge, 16, 20, 4, 13)
    rng = np.random.default_rng(5)
    for i in range(20):
        x, y = 6 + rng.random() * 84, 80 + rng.random() * 11
        f.part("earth%d" % (i % 3), ell(x, y, 1.6 + i % 2, 1.1), vol=1)
    # the light at the column's foot
    if blast > 0:
        f.part("glow1", ell(52, 77, 8 + 20 * blast, 2 + 3 * blast), vol=0, line=False)
        f.part("glow2", ell(52, 77, 4 + 12 * blast, 1 + 2 * blast), vol=0, line=False)


def stake(f, lean):
    """The broken post on the left, bent over by the blast."""
    base = (20, 79)
    top = (19 - 9 * lean, 59 + 4 * lean)
    f.part("ink", band([base, top], 2.6, 1.6), vol=0, line=False)
    mid = (base[0] * 0.25 + top[0] * 0.75, base[1] * 0.25 + top[1] * 0.75)
    f.part("ink", band([(mid[0] - 5, mid[1] + 2 * lean - 1), (mid[0] + 5, mid[1] - 2 * lean + 1)], 1.8, 1.8),
           vol=0, line=False)
    f.part("ink", [(16, 81), (19, 76), (24, 80)], vol=0, line=False)


def runner(f, phase):
    """The black figure running from the blast, legs and arms swinging."""
    s = math.sin(phase)
    x = 34
    y = 66 - abs(math.cos(phase))
    hip = (x + 1, y + 5)
    neck = (x - 2, y - 3)
    f.part("ink", band([neck, hip], 4.6, 3.4), vol=0, line=False)
    f.part("ink", ell(x - 4, y - 6, 2.4, 2.6), vol=0, line=False)
    for k in (s, -s):
        knee = (hip[0] - 4 * k, hip[1] + 4 - max(k, 0))
        foot = (knee[0] - 2 * k + 3 * max(-k, 0), knee[1] + 5 - 2 * max(-k, 0))
        f.part("ink", band([hip, knee, foot], 2.6, 1.6), vol=0, line=False)
        elbow = (neck[0] + 3.5 * k, neck[1] + 3)
        hand = (elbow[0] - 2 + 2 * k, elbow[1] + 2 - 2 * k)
        f.part("ink", band([(neck[0], neck[1] + 1), elbow, hand], 2, 1.4), vol=0, line=False)


def cloud(f, rise, roll):
    """The column and its cap; rise 0 to 1, roll the turn of the billows."""
    if rise <= 0:
        return
    top = 72 - 48 * rise
    foot = 77
    w = 5 + 3 * rise
    stem = [(52 - w, top), (52 + w, top), (52 + w * 0.7, (top + foot) / 2),
            (52 + w * 1.1, foot - 8), (52 + w * 2.6 * rise + 4, foot),
            (52 - w * 2.6 * rise - 4, foot), (52 - w * 1.1, foot - 8),
            (52 - w * 0.7, (top + foot) / 2)]
    f.part("ash1", stem,
           ("ash2", band([(52 - w * 0.5, top), (52 - w * 0.3, foot - 4)], w * 0.7, w)),
           ("ash0", band([(52 + w * 0.6, top), (52 + w * 0.6, foot - 4)], w * 0.6, w)),
           vol=1)
    f.grain("ash0", "ash1", stem, 24, 90, 5, 21)
    # streaks racing up it
    for k in range(5):
        h = (k / 5 + roll / TAU) % 1
        y = foot - 3 - h * (foot - top - 6)
        x = 52 + (k * 5) % 11 - 5
        f.line([(x, y + 4), (x, y)], "glow2" if h < 0.4 else "ash3")
    # dust flung out around the foot
    for side in (-1, 1):
        for k in range(3):
            x = 52 + side * (6 + 8 * k + 3 * math.sin(roll + k)) * rise
            lobe(f, x, 75 - (2 - k), (6 - k) * rise + 1, (4.5 - k) * rise + 1, 1)
    # the cap: its billows roll up out of the middle and over the rim
    g = 0.3 + 0.7 * rise
    cy = top - 3 * rise
    lobe(f, 52, cy + 7 * g, 13 * g, 6 * g, 2)
    for side in (-1, 1):
        for x, y, rx, ry, hot, lag in ((30, 4, 11, 8, 2, 0.0), (22, -3, 11, 9, 1, 1.3),
                                       (13, -8, 12, 10, 0, 2.5)):
            dx = side * (x + 2.2 * math.sin(roll - lag)) * g
            dy = (y + 2.2 * math.cos(roll - lag)) * g
            lobe(f, 52 + dx, cy + dy, rx * g, ry * g, hot)
    lobe(f, 52, cy - 9 * g + math.sin(roll), 17 * g, 11 * g, 0)
    lobe(f, 52 + 3 * math.sin(roll), cy - 2 * g, 10 * g, 7 * g, 0)
    f.part("red1", ell(52, cy + 3 * g, 4 * g + math.sin(roll * 2), 3 * g), vol=0, line=False)
    f.part("glow1", ell(52, cy + 3 * g, 2 * g, 1.5 * g), vol=0, line=False)


def scene(rise, roll, run):
    f = Frame(PAL)
    if rise < 0.4: # the first light, and its rays
        for i in range(11):
            a = math.pi + i * math.pi / 10
            r = 14 + (i * 7) % 12 + 50 * rise
            f.line([(52 + math.cos(a) * 6, 75 + math.sin(a) * 4),
                    (52 + math.cos(a) * r, 75 + math.sin(a) * r * 0.8)],
                   "glow2" if i % 2 else "glow1", on=False)
        f.part("glow2", ell(52, 74, 4 + 10 * rise, 3 + 6 * rise), vol=0, line=False)
    cloud(f, rise, roll)
    ground(f, max(rise, 0.25))
    stake(f, min(rise * 1.2, 1))
    runner(f, run)
    return f


def performance():
    out = [scene(0, 0, 0)]
    for i in range(1, BLOOM + 1):
        t = i / BLOOM
        out.append(scene(1 - (1 - t) ** 2, TAU * (i % ROLL) / ROLL, TAU * i / 4 + TAU / 8))
    for i in range(ROLL):
        out.append(scene(1, TAU * i / ROLL, TAU * i / ROLL + TAU / 12))
    return out


def puff(k):
    """A burst of fire and dust, for the wave: ragged tongues of flame round a
    white heart, with dirt thrown off the top."""
    f = Frame(PAL)
    rng = np.random.default_rng(40 + k)

    def star(cx, cy, r, spike, n, turn):
        pts = []
        for i in range(n * 2):
            a = i * math.pi / n + turn
            d = r * (spike if i % 2 == 0 else 0.62) * (0.8 + 0.4 * rng.random())
            if math.sin(a) > 0:
                d *= 0.7 # flatter along the ground
            pts.append((cx + math.cos(a) * d, cy + math.sin(a) * d))
        return pts

    f.part("red1", star(16, 20, 11, 1.4, 7, k * 0.3), vol=0, line=False)
    f.part("glow0", star(16, 21, 9, 1.25, 6, 0.4 + k * 0.5), vol=0, line=False)
    f.part("glow1", star(16, 22, 6.5, 1.15, 5, k), vol=0, line=False)
    f.part("glow2", ell(16, 23, 4, 2.5), vol=0, line=False)
    for i in range(7):
        x, y = 5 + rng.random() * 22, 4 + rng.random() * 12
        f.part("earth%d" % (i % 3), ell(x, y, 1 + rng.random() * 1.8, 1 + rng.random()), vol=1)
    f.part("ash%d" % (1 + k % 2), ell(10 + 5 * k, 13 + k, 3.5, 3), vol=1, line=False)
    return f


def charred(k):
    """A card burnt black: whole with its edges alight, then crumbling."""
    f = Frame(PAL)
    f.part("glow0", [(5, 3), (27, 3), (27, 29), (5, 29)], vol=0)
    f.part("ink", [(7, 5), (25, 5), (25, 27), (7, 27)],
           ("ash0", [(9, 7), (23, 7), (23, 18), (9, 18)]), vol=0, line=False)
    for a, b, c in (((9, 6), (18, 15), (13, 27)), ((25, 11), (17, 20), (23, 26)),
                    ((7, 18), (12, 21), (8, 25))):
        f.line([a, b, c], "glow1")
    for i in range(9):
        x = 6 + (i * 7) % 21
        f.part("glow1" if i % 2 else "red1", [(x - 2, 4), (x, 0.5 + i % 3), (x + 2, 4)],
               vol=0, line=False)
    if k:
        rng = np.random.default_rng(31)
        yy, xx = np.indices((SIZE, SIZE))
        for i in range(12):
            x, y = 4 + rng.random() * 24, 2 + rng.random() * 28
            f.px[((xx - x) ** 2 + (yy - y) ** 2) < (3 + rng.random() * 2.5) ** 2] = 0
        for i in range(16):
            x, y = 2 + rng.random() * 28, 1 + rng.random() * 30
            f.dot(x, y, "glow%d" % (i % 3))
    return f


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
    sprites = (("sPuffA", puff(0)), ("sPuffB", puff(1)), ("sPuffC", puff(2)),
               ("sCharred", charred(0)), ("sCrumbs", charred(1)))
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
        for name, frame in sprites:
            array(f, name, cut(frame))
        f.write("const struct CardAnimGfx gDestinySprites[] = {\n")
        for name, _ in sprites:
            f.write("  {%s, 4, 4},\n" % name)
        f.write("};\n")
    with open("src/mods/card_anim_destiny_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_destiny_frames.py. */
#ifndef GUARD_CARD_ANIM_DESTINY_FRAMES_H
#define GUARD_CARD_ANIM_DESTINY_FRAMES_H

#include "card_anim.h"

/* 96 x 96 pixel frames, LZ77 compressed 4bpp tiles in row order: the first
   light, the column rising, then the cloud turning over, which loops. */
#define DESTINY_FRAME_TILES %d
#define DESTINY_BLOOM %d
#define DESTINY_ROLL %d

extern const u16 gDestinyPalette[16];
extern const u8 *const gDestinyFrames[];
/* 32x32: three puffs of the wave, then a burnt card whole and crumbling */
extern const struct CardAnimGfx gDestinySprites[];

#endif
""" % (SIZE // 8, BLOOM, ROLL))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    frames = performance()
    if "--sheet" in sys.argv:
        extra = [puff(0), puff(1), puff(2), charred(0), charred(1)]
        every = frames + extra
        sheet = Image.new("RGB", (5 * 290, (len(every) + 4) // 5 * 290), (88, 56, 56))
        for n, f in enumerate(every):
            im = f.image().convert("RGBA").resize((288, 288), Image.NEAREST)
            sheet.paste(im, (n % 5 * 290, n // 5 * 290), im)
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    write(frames)


if __name__ == "__main__":
    main()
