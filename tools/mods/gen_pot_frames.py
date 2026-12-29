#!/usr/bin/env python3
"""Draws the Pot of Greed animation: src/mods/card_anim_pot_frames.c and .h.

Pot of Greed draws two cards, and in the card game's lore the pot is alive and
bursts when a hand that reached into it is drawn out. So a hand reaches down
into the grinning pot and pulls two cards out, its eyes snap open, it cracks and
it shatters.

usage: tools/mods/gen_pot_frames.py [--sheet out.png]
"""
import math
import sys

import numpy as np
from PIL import Image, ImageDraw

from figlib import SIZE, TAU, Frame, Palette, band, smooth
from figures_other import FIGURE_POT
from gen_reaper_frames import lz77

POT, pot_draw = FIGURE_POT

# the duelist's hand and the two cards it pulls out
HAND = Palette(skin=[(104, 48, 40), (184, 112, 80), (232, 168, 120), (255, 216, 168)],
               sleeve=[(24, 24, 56), (48, 56, 112), (88, 104, 176)],
               cuff=[(200, 160, 56), (248, 224, 120)],
               back=[(72, 32, 16), (144, 80, 40), (200, 136, 64)],
               white=[(232, 232, 240)])


def card(f, cx, cy, tilt):
    """A card back, 13 x 20 pixels, about its centre."""
    def box(w, h):
        a = math.radians(tilt)
        return [(cx + x * math.cos(a) - y * math.sin(a), cy + x * math.sin(a) + y * math.cos(a))
                for x, y in ((-w, -h), (w, -h), (w, h), (-w, h))]

    f.part("back1", box(6.6, 10), vol=1)
    f.part("back2", box(5, 8.2), vol=0, line=False)
    f.part("back0", box(3.8, 6.8), vol=0, line=False)
    oval = [(cx + math.cos(TAU * i / 16) * 2.4, cy + math.sin(TAU * i / 16) * 4.6)
            for i in range(16)]
    f.part("back2", oval, vol=1, line=False)
    f.dot(cx - 1, cy - 2, "white0")


def finger(f, joints, width, nail=False):
    """A finger through its joints, knuckle to tip: one tapering shape, creased
    at the joints."""
    pts = [joints[0]]
    for a, b in zip(joints, joints[1:]):
        pts += [((a[0] + b[0]) / 2, (a[1] + b[1]) / 2), b]
    shape = band(pts, width, width * 0.8)
    tip = pts[-1]
    r = width * 0.4
    end = [(tip[0] + math.cos(TAU * k / 10) * r, tip[1] + math.sin(TAU * k / 10) * r)
           for k in range(10)]
    f.part("skin2", shape, vol=1)
    f.part("skin2", end, vol=0, line=False)
    for i, (x, y) in enumerate(joints[1:-1]):
        w = width * 0.28
        f.line([(x - w, y), (x + w, y + 0.6)], "skin1")
    if nail:
        a, b = joints[-2], joints[-1]
        q = (b[0] * 0.75 + a[0] * 0.25, b[1] * 0.75 + a[1] * 0.25)
        f.part("skin3", [(q[0] + math.cos(TAU * k / 8) * 1.2, q[1] + math.sin(TAU * k / 8) * 1.9)
                         for k in range(8)], vol=0, line=False)


def arm(f):
    f.part("sleeve1", [(8, -4), (25, -4), (23, 14), (9, 14)],
           ("sleeve2", [(10, -4), (14, -4), (13, 14), (11, 14)]),
           ("sleeve0", [(20, -4), (25, -4), (23, 14), (18, 14)]))
    f.line([(12, 2), (20, 8)], "sleeve0")
    f.part("cuff0", [(7.5, 12), (24.5, 12), (23.5, 18), (8.5, 18)],
           ("cuff1", [(9, 13), (16, 13), (15.5, 16), (9.5, 16)]))


def open_hand():
    """Reaching down, fingers spread, thumb to the right."""
    f = Frame(HAND)
    arm(f)
    finger(f, [(10, 30), (7, 39), (6, 45), (6.5, 50)], 5.2, True)
    finger(f, [(14, 31), (13, 42), (12.5, 49), (13, 55)], 5.6, True)
    finger(f, [(18.5, 31), (19, 42), (19, 49), (18.5, 54)], 5.6, True)
    f.part("skin2", smooth([(10, 17), (22, 17), (24, 24), (22, 33), (15, 35), (8, 32), (7, 24)]),
           ("skin3", [(11, 19), (16, 19), (14, 28), (10, 26)]),
           ("skin1", [(21, 20), (24, 24), (22, 33), (19, 30)]))
    finger(f, [(22, 25), (26.5, 34), (26, 40), (24, 44)], 6.2, True)
    for x in (11, 15, 19):
        f.line([(x - 1, 30), (x + 1.4, 30.6)], "skin1")
    return f


def card_hand():
    """Drawn out: two cards pinched between the thumb in front and the fingers
    behind them, their lower ends hanging free."""
    f = Frame(HAND)
    # the fingers behind the cards, their tips showing below the thumb
    finger(f, [(11, 30), (8, 37), (9.5, 43)], 4.6)
    finger(f, [(16, 31), (13, 39), (14, 45)], 5)
    card(f, 11.5, 49, 17)
    card(f, 21, 50.5, -11)
    arm(f)
    f.part("skin2", smooth([(10, 17), (22, 17), (24, 24), (23, 32), (16, 35), (9, 32), (7, 24)]),
           ("skin3", [(11, 19), (16, 19), (14, 28), (10, 26)]),
           ("skin1", [(21, 20), (24, 24), (22, 33), (19, 30)]))
    # curled little and ring fingers
    finger(f, [(9, 27), (6.5, 32), (9, 35)], 4.4)
    f.line([(11, 29), (13, 33)], "skin1")
    # the thumb, over the front of both cards
    finger(f, [(22, 25), (24, 34), (20, 39), (16, 42)], 5.8, True)
    return f


def cut(f, w, h):
    """The top left w x h pixels of a frame, as tiles."""
    px = f.px[:h, :w]
    t = px.reshape(h // 8, 8, w // 8, 8).transpose(0, 2, 1, 3).reshape(-1, 2)
    return (t[:, 0] | t[:, 1] << 4).astype(np.uint8).tobytes()


def flying_card():
    f = Frame(HAND)
    card(f, 16, 16, 0)
    return f


# ---- the pot ----------------------------------------------------------------

def pot(p, w, b):
    f = Frame(POT)
    pot_draw(f, p, w, b)
    return f


def cracks(f, k):
    """Splits running down from the mouth, k from 0 to 1."""
    paths = (((48, 24), (44, 34), (50, 42), (41, 54), (44, 66), (36, 78), (38, 88)),
             ((50, 42), (60, 46), (63, 58), (74, 64), (76, 74)),
             ((44, 34), (32, 38), (30, 48), (18, 52), (16, 62)),
             ((48, 24), (58, 22), (66, 30), (76, 30)),
             ((41, 54), (54, 66), (55, 80), (62, 86)))
    for n, path in enumerate(paths):
        have = k * (len(path) - 1) * (1.25 if n else 1.6) - (n > 2)
        pts = [path[0]]
        for i in range(len(path) - 1):
            t = min(max(have - i, 0), 1)
            if t <= 0:
                break
            a, b = path[i], path[i + 1]
            pts.append((a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t))
        for dx, dy, col in ((1, 0, "green4"), (-1, 0, "green0"), (0, 0, "ink"), (0, 1, "ink")):
            f.line([(x + dx, y + dy) for x, y in pts], col)


def shards():
    """The pot cut into pieces, each with where it is and how it flies."""
    whole = pot(0, 0.3, 1.0)
    cracks(whole, 1)
    rng = np.random.default_rng(7)
    seeds = []
    for gy in range(3):
        for gx in range(3):
            seeds.append((18 + gx * 30 + rng.uniform(-8, 8), 18 + gy * 30 + rng.uniform(-8, 8)))
    yy, xx = np.indices((SIZE, SIZE))
    # ragged edges between the pieces
    jx = xx + 2.6 * np.sin(yy * 0.45) + 0.6 * np.sin(yy * 1.3 + xx * 0.4)
    jy = yy + 2.6 * np.sin(xx * 0.4) + 0.6 * np.sin(xx * 1.2 + yy * 0.3)
    near = np.argmin([(jx - x) ** 2 + (jy - y) ** 2 for x, y in seeds], axis=0)
    out = []
    for i in range(len(seeds)):
        mask = (near == i) & (whole.px != 0)
        if mask.sum() < 12:
            continue
        ys, xs = np.nonzero(mask)
        x0, y0, x1, y1 = xs.min(), ys.min(), xs.max() + 1, ys.max() + 1
        px = np.where(mask, whole.px, 0)[y0:y1, x0:x1]
        cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
        out.append((px.astype(np.uint8), cx, cy, (cx - 48) * 0.95 + rng.uniform(-5, 5),
                    (cy - 56) * 0.8 - 10 + rng.uniform(-5, 5), rng.uniform(-110, 110)))
    return out


def burst(pieces, k):
    """The shards k of the way (0 to 1) through flying apart."""
    f = Frame(POT)
    go = 1 - (1 - k) ** 2
    for n, (px, cx, cy, vx, vy, spin) in enumerate(pieces):
        if k > 0.6 and (n * 5) % 11 < (k - 0.6) * 22:  # some are gone
            continue
        size = 1 - 0.45 * k
        im = Image.fromarray(px).resize((max(int(px.shape[1] * size), 2),
                                         max(int(px.shape[0] * size), 2)), Image.NEAREST)
        a = np.asarray(im.rotate(spin * go, Image.NEAREST, expand=True))
        # kept inside the frame: a shard cut off square would give it away
        x = int(round(np.clip(cx + vx * go - a.shape[1] / 2, 1, max(SIZE - 1 - a.shape[1], 1))))
        y = int(round(np.clip(cy + vy * go + 34 * k * k - a.shape[0] / 2, 1,
                              max(SIZE - 1 - a.shape[0], 1))))
        solid = np.pad(a != 0, 1)
        edge = np.zeros_like(solid)
        for dy, dx in ((0, 1), (1, 0), (0, -1), (-1, 0)):
            edge |= np.roll(solid, (dy, dx), (0, 1))
        edge &= ~solid
        tile = np.pad(a, 1)
        # the pale clay showing where it broke
        under = np.roll(~solid, (1, 1), (0, 1)) & solid
        tile = np.where(under, f.pal["tooth1"], tile)
        tile = np.where(edge, 1, tile)
        for (j, i), c in np.ndenumerate(tile):
            if c and 0 <= x + i - 1 < SIZE and 0 <= y + j - 1 < SIZE:
                f.px[y + j - 1, x + i - 1] = c
    # splinters of its glaze, and the flash at its heart
    rng = np.random.default_rng(11)
    for i in range(36):
        a, r, c = rng.random(3)
        d = (12 + 46 * r) * go
        x, y = 48 + math.cos(a * TAU) * d, 54 + math.sin(a * TAU) * d * 0.9 + 26 * k * k
        if i % 3 >= k * 3:
            for dx, dy in ((0, 0), (1, 0), (0, 1)):
                f.dot(x + dx, y + dy, ("green3", "blue2", "tooth1")[int(c * 3)])
    if k < 0.35:
        r = 10 + 60 * k
        for i in range(8):
            a = i * TAU / 8 + 0.3
            f.part("tooth1", [(48 + math.cos(a - 0.22) * 6, 54 + math.sin(a - 0.22) * 6),
                              (48 + math.cos(a) * r, 54 + math.sin(a) * r),
                              (48 + math.cos(a + 0.22) * 6, 54 + math.sin(a + 0.22) * 6)],
                   vol=0, line=False)
    return f


# the ticks each frame is up; the script in card_anim_pot.c counts from these
def performance():
    out = []
    # it grins and chuckles, eyes shut with glee
    for i in range(8):
        out.append((pot(TAU * i / 8, 0, 0), 3))
    # the hand is inside: it bulges and gulps
    for w in (0.2, 0.34, 0.1, 0.3):
        out.append((pot(TAU * len(out) / 8, w, 0), 3))
    pulled = len(out)
    # the cards come out: its eyes snap open
    for b in (0.45, 0.65, 0.85, 1.0, 0.8, 0.9):
        out.append((pot(TAU * len(out) / 8, 0, b), 3))
    cracked = len(out)
    for i, k in enumerate((0.3, 0.55, 0.8, 1.0)):
        f = pot(TAU * (2 if i % 2 else 6) / 8, 0.3, 1.0 - 0.04 * i)
        cracks(f, k)
        out.append((f, 4))
    broke = len(out)
    pieces = shards()
    for i, k in enumerate((0.08, 0.22, 0.38, 0.52, 0.65, 0.77, 0.88, 0.96)):
        out.append((burst(pieces, k), 3 if i < 4 else 4))
    return out, pulled, cracked, broke


def rgb555(c):
    return c[0] >> 3 | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def array(f, name, data):
    f.write("static const u8 %s[] __attribute__((aligned(4))) = {\n" % name)
    for i in range(0, len(data), 16):
        f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
    f.write("};\n\n")


def write(frames, pulled, cracked, broke):
    total = 0
    with open("src/mods/card_anim_pot_frames.c", "w") as f:
        f.write('/* Generated by tools/mods/gen_pot_frames.py. */\n'
                '#include "global.h"\n#include "card_anim_pot_frames.h"\n\n')
        for name, pal in (("gPotPalette", POT), ("gPotHandPalette", HAND)):
            f.write("const u16 %s[16] = {\n  %s\n};\n\n"
                    % (name, ", ".join("0x%04X" % rgb555(c) for c in pal.colours)))
        for n, (frame, _) in enumerate(frames):
            data = lz77(frame.tiles())
            total += len(data)
            array(f, "sFrame%d" % n, data)
        for name, symbol, fr, w, h in (("sOpen", "gPotHandOpen", open_hand(), 32, 64),
                                       ("sHold", "gPotHandHold", card_hand(), 32, 64),
                                       ("sCard", "gPotCard", flying_card(), 32, 32)):
            array(f, name, cut(fr, w, h))
            f.write("const struct CardAnimGfx %s = {%s, %d, %d};\n\n"
                    % (symbol, name, w // 8, h // 8))
        f.write("const struct PotFrame gPotFrames[] = {\n")
        for n, (_, ticks) in enumerate(frames):
            f.write("  {sFrame%d, %d},\n" % (n, ticks))
        f.write("};\n")
    with open("src/mods/card_anim_pot_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_pot_frames.py. */
#ifndef GUARD_CARD_ANIM_POT_FRAMES_H
#define GUARD_CARD_ANIM_POT_FRAMES_H

#include "card_anim.h"

/* 96 x 96 pixel frames, LZ77 compressed 4bpp tiles in row order. */
#define POT_FRAME_TILES %d
#define POT_FRAMES %d
/* the first frames of: the cards coming out, the cracks, the shatter */
#define POT_PULLED %d
#define POT_CRACKED %d
#define POT_BROKE %d

struct PotFrame {
  const u8 *tiles;
  u8 ticks;
};

extern const u16 gPotPalette[16];
extern const u16 gPotHandPalette[16];
extern const struct PotFrame gPotFrames[];
/* 32x64 each, the arm from above; and a 32x32 card back */
extern const struct CardAnimGfx gPotHandOpen;
extern const struct CardAnimGfx gPotHandHold;
extern const struct CardAnimGfx gPotCard;

#endif
""" % (SIZE // 8, len(frames), pulled, cracked, broke))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    frames, pulled, cracked, broke = performance()
    if "--sheet" in sys.argv:
        out = sys.argv[sys.argv.index("--sheet") + 1]
        sheet = Image.new("RGB", (6 * 290, (len(frames) + 6) // 6 * 290))
        extra = [open_hand(), card_hand(), flying_card()]
        for n, f in enumerate([f for f, _ in frames] + extra):
            at = (n % 6 * 290, n // 6 * 290)
            sheet.paste(f.image().resize((288, 288), Image.NEAREST), at)
            ImageDraw.Draw(sheet).text((at[0] + 3, at[1] + 3), str(n), fill=(255, 255, 0))
        sheet.save(out)
    write(frames, pulled, cracked, broke)


if __name__ == "__main__":
    main()
