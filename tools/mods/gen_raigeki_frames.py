#!/usr/bin/env python3
"""Draws Raigeki: the lightning of its card, falling on the monsters themselves.

usage: tools/mods/gen_raigeki_frames.py [--sheet out.png]
Writes src/mods/card_anim_raigeki_frames.c and .h.

THE RULE      every monster on the other side is destroyed (god cards stay).
              seen as: the card lets its lightning go up into the sky, the sky
              goes dark, and one bolt comes down on each monster, the greatest
              last
THE PICTURE   the game's 80x80 art: one broad white bolt, a little left of the
              middle, bent twice; a thin one hugging each side of it; a kinked
              one with knots to the right, one ending in a ball to the left; a
              bowl of white fire at its foot throwing out flat spikes; white,
              yellow, orange, red, magenta, violet from the core out; blue
              glints beside it; violet rain behind
LOOKED AT     that art, 12x; Raigeki in Lucy's reel, every frame (its order,
              timing and staging are followed here; the drawing is from the art)
FROM MEMORY   how the leader of a real lightning bolt creeps down and the bolt
              then follows its channel
HOW IT ACTS   a thin leader feels its way down in steps, forking; the moment it
              touches, the whole channel lights up; it thins and cools from
              white through orange to violet. It never moves sideways
NOT TO BE     a tree or a root (the old drawing's trouble: it grew up out of the
              ground and waited there)

Each picture is a field of depth: how far inside the nearest bolt a pixel lies
says its colour, so a thin bolt is orange at heart and a broad one white.
"""
import math
import os
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fxkit import _array, rgb555, tiles  # noqa: E402

CLEAR = (255, 0, 255)
# the colours from the core out, then the rain's
HOT = [(248, 248, 248), (248, 248, 176), (248, 224, 88), (248, 176, 56), (248, 128, 48),
       (232, 80, 56), (192, 40, 88), (136, 28, 144), (88, 24, 160), (48, 24, 104)]
RAIN = [(40, 64, 176), (72, 136, 240), (112, 32, 160), (40, 24, 24), (248, 208, 96)]
RAMP = len(HOT)


# the burnt ground once its glow is going: every light a dull red brown
ASH = [(136, 56, 32), (136, 56, 32), (128, 48, 32), (120, 44, 32), (108, 40, 32),
       (92, 36, 30), (76, 32, 28), (64, 30, 28), (52, 28, 26), (48, 26, 26)]
PALETTES = [HOT, ASH]
# how deep inside a bolt, in pixels, each colour starts, from the rim in
DEPTHS = (-1.0, -0.3, 0.3, 0.8, 1.25, 1.7, 2.15, 2.7, 3.3, 4.0)


class Field:
    """Depth inside the nearest bolt, for every pixel."""

    def __init__(self, width, height):
        self.y, self.x = np.indices((height, width)) + 0.5
        self.d = np.full((height, width), -99.0)

    def dot(self, x, y, r, flat=1.0):
        d = r - np.hypot(self.x - x, (self.y - y) / flat)
        self.d = np.maximum(self.d, d)

    def line(self, points, widths):
        """Straight pieces through the points; widths are half widths, one to a
        point."""
        for (a, b), (ra, rb) in zip(zip(points, points[1:]), zip(widths, widths[1:])):
            dx, dy = b[0] - a[0], b[1] - a[1]
            n = dx * dx + dy * dy or 1e-6
            t = np.clip(((self.x - a[0]) * dx + (self.y - a[1]) * dy) / n, 0, 1)
            d = ra + (rb - ra) * t - np.hypot(self.x - a[0] - dx * t, self.y - a[1] - dy * t)
            self.d = np.maximum(self.d, d)

    def spike(self, a, bend, b, r):
        """A spike from a to b, curving by bend, sharp at b."""
        pts, widths = [], []
        for i in range(13):
            t = i / 12
            pts.append(tuple(a[k] * (1 - t) ** 2 + 2 * bend[k] * t * (1 - t) + b[k] * t * t
                             for k in (0, 1)))
            widths.append(r * (1 - t) ** 0.85 + 0.2)
        self.line(pts, widths)

    def pixels(self, steps=0):
        """Colour indices; steps cools the drawing."""
        level = np.searchsorted(DEPTHS, self.d, side="right")  # 0 is outside
        px = np.where(level > 0, RAMP + 1 - level, 0)
        return np.where(px > 0, np.minimum(px + steps, RAMP), 0).astype(np.uint8)


# ---- the card's own lightning, in its art's coordinates ----------------------

FOOT = (37.5, 75.0)
MAIN = ((38.5, -6), (38.5, 8), (39.5, 17), (37.5, 27), (36, 36), (36.5, 48), (35.5, 58), FOOT)
MAIN_W = (6.4, 6.2, 4.9, 4.9, 4.2, 4.0, 4.0, 4.6)
# thin ones: points, half width, where the knots are
LEFT_HUG = (((28, -6), (26.5, 10), (31, 15), (28.5, 24), (32.5, 34), (30.5, 46), (27.5, 56),
             (33, 72)), 1.9, (2,))
RIGHT_HUG = (((48, -6), (43, 11), (43, 21), (47.5, 32), (44.5, 45), (42, 56), (40, 72)), 1.9, (3,))
RIGHT = (((64, -6), (61, 17), (67.5, 25), (62, 33), (62.5, 39), (56, 44), (53, 54), (43, 66)), 2.1,
         (1, 4))
# on the card it ends in a ball in mid-air; on the board that looks unfinished
LEFT = (((8.5, -6), (4.5, 10), (12.5, 19), (7.5, 30), (17.5, 36), (16, 45), (24, 53), (30, 68)),
        2.1, (2, 5))
# the other way about, for when it strikes again
RIGHT_AGAIN = (((66, -6), (71, 9), (62, 18), (68, 30), (57, 37), (60, 47), (50, 55), (44, 68)),
               2.1, (1, 4))
LEFT_AGAIN = (((16, -6), (20, 8), (10, 18), (15, 31), (8.5, 40), (20, 48), (30, 66)), 2.1, (2, 4))
SPIKES = (  # tip, bend, half width
    ((3, 65), (20, 75), 5.6), ((15, 47), (24, 66), 5.0), ((26, 40), (31, 58), 4.2),
    ((65, 48), (53, 62), 5.4), ((75, 60), (55, 75), 5.6), ((49, 45), (44, 60), 3.6),
    ((71, 56), (57, 68), 3.4), ((7, 55), (22, 70), 3.2))


def jitter(rng, points, amount, pin=True):
    out = []
    for i, p in enumerate(points):
        k = 0 if pin and i == len(points) - 1 else amount
        out.append((p[0] + (rng.random() * 2 - 1) * k, p[1] + (rng.random() * 2 - 1) * k * 0.6))
    return out


class Scene:
    """A box of the screen and where the art's foot and scale fall in it."""

    def __init__(self, width, height, foot, sx, sy, mirror=False):
        self.size = (width, height)
        self.foot, self.sx, self.sy = foot, -sx if mirror else sx, sy

    def at(self, p):
        return (self.foot[0] + (p[0] - FOOT[0]) * self.sx,
                self.foot[1] + (p[1] - FOOT[1]) * self.sy)

    def points(self, pts):
        return [self.at(p) for p in pts]

    def field(self):
        return Field(*self.size)


def reach(points, upto):
    """The first part of a line, upto of it from 0 to 1."""
    lengths = [math.dist(a, b) for a, b in zip(points, points[1:])]
    left = sum(lengths) * upto
    out = [points[0]]
    for a, b, n in zip(points, points[1:], lengths):
        if left <= 0:
            break
        t = min(left / n, 1)
        out.append((a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t))
        left -= n
    return out


def thin(f, scene, bolt, rng, grow=1.0, wobble=1.2, power=1.0):
    points, r, knots = bolt
    pts = scene.points(jitter(rng, points, wobble))
    shown = reach(pts, grow)
    f.line(shown, [r * power] * len(shown))
    for k in knots:
        if k < len(shown):
            f.dot(*pts[k], (r + 1.5) * power)


def splash(f, scene, rng, wide, tall, power, count=8, white=7.0):
    """The bowl of fire at the foot: wide and tall say how far its spikes are."""
    foot = scene.foot
    for (tip, bend, r) in SPIKES[:count]:
        tx, ty = scene.at(tip)
        bx, by = scene.at(bend)
        wob = 0.92 + 0.16 * rng.random()
        t = (foot[0] + (tx - foot[0]) * wide * wob, foot[1] + (ty - foot[1]) * tall * wob)
        b = (foot[0] + (bx - foot[0]) * wide, foot[1] + (by - foot[1]) * tall)
        f.spike((foot[0], foot[1] - 1), b, t, r * power)
    f.dot(foot[0], foot[1] - 3.5, white * power * 1.25, 0.55)


# ---- the small strikes, 64 x 80, foot at 32,75 --------------------------------

def small_scene(variant):
    return Scene(64, 80, (32, 74), 0.66, 1.02, mirror=variant == 1)


def strike(variant, i):
    """0 the channel lights up; 1 and 2 it blazes and the fire spreads; 3 it
    thins."""
    s = small_scene(variant)
    f = s.field()
    rng = np.random.default_rng(300 + variant * 10 + i)
    power = (1.35, 1.0, 0.86, 0.5)[i]
    main = s.points(jitter(rng, MAIN, 0.8))
    f.line(main, [w * power for w in MAIN_W])
    if i < 3:
        thin(f, s, RIGHT_HUG if i != 1 else RIGHT, rng, power=(1.0, 0.95, 0.8)[i])
    if i:
        thin(f, s, LEFT_HUG, rng, power=(0, 0.9, 0.8, 0.6)[i])
    splash(f, s, rng, (0.85, 0.98, 1.12, 1.2)[i], (0.85, 0.95, 1.0, 0.8)[i],
           (1.5, 1.05, 0.85, 0.55)[i], count=7, white=(6.2, 6, 5.5, 5)[i])
    return f.pixels()


def leader(variant, i):
    """It feels its way down in five steps, forking, a ball of light at its tip."""
    s = small_scene(variant)
    f = s.field()
    rng = np.random.default_rng(200 + variant)
    down = (0.2, 0.38, 0.55, 0.74, 0.9)[i]
    main = s.points([(x * 1.0 + k, y) for (x, y), k in
                     zip(MAIN, (0, 6, -7, 8, -5, 7, -3, 0))])
    pts = reach(main, down)
    f.line(pts, [1.5] * len(pts))
    f.dot(*pts[-1], 3.6)
    for k, side in ((2, 1), (3, -1), (4, 1), (5, -1)):
        if k < len(pts) - 1:  # once the ball is past
            x, y = main[k]
            n = min(1, (len(pts) - 1 - k) * 0.6)
            a = 9 * (1 + rng.random() * 0.5) * n * side
            f.line([(x, y), (x + a * 0.55, y + 7 * n), (x + a * 1.25, y + 9 * n),
                    (x + a * 1.5, y + 16 * n)], [1.1, 1.0, 0.8, 0.4])
    return f.pixels()


def launch(i):
    """The card's lightning leaves it: 0 and 1 a burst at its edge, then the
    bolt itself, its head a ball of light and its tail thinning out. The foot is
    the card's upper edge until 2; 3 to 5 is the bolt on its way."""
    f = Field(64, 80)
    rng = np.random.default_rng(100 + i)
    length = (16, 34, 52, 62, 62, 58)[i]
    bottom = 74
    top = bottom - length
    n = 2 + length // 11
    pts = []
    for k in range(n + 1):
        sway = 0 if k in (0, n) else (1 if (k + i // 2) % 2 else -1) * (1.5 + 6 * rng.random())
        step = 0 if k in (0, n) else (rng.random() - 0.5) * 7
        pts.append((32 + sway, bottom - length * k / n + step))
    tail = 0.5 if i >= 3 else 1.9
    f.line(pts, [tail + (2.5 - tail) * min(1, k / n * 2) for k in range(n + 1)])
    f.dot(32, top, 5.4)
    for k in range(1, n):
        side = 1 if pts[k][0] > 32 else -1
        x, y = pts[k]
        if k % 2 == 0 and k >= (2 if i >= 3 else 1):
            f.line([(x, y), (x + side * 7, y - 2), (x + side * 11, y - 8)], [1.4, 1.1, 0.4])
    if i < 3:
        for a in (-80, -58, -36, 0, 36, 58, 80):
            r = (15, 21, 15)[i] * (0.8 + 0.35 * rng.random())
            t = math.radians(a)
            tip = (32 + math.sin(t) * r * 1.35, bottom - math.cos(t) * r)
            f.spike((32, bottom + 1), ((32 + tip[0]) / 2, (bottom + tip[1]) / 2 + 2), tip,
                    (3.4, 3.0, 1.5)[i])
    px = f.pixels()
    if i < 3:  # the field is still bright: a dark rim would be an outline
        px[px >= RAMP - 1] = 0
    return px


# ---- the great one, 128 x 96 with the upper corners left out, foot at 64,90 ---

def great_scene():
    return Scene(128, 96, (64, 89), 1.42, 1.16)


def great_leader(i):
    """Across the sky and down, while everything holds its breath."""
    s = great_scene()
    f = s.field()
    down = (0.24, 0.36, 0.52, 0.7, 0.88)[i]
    main = s.points([(x + k, y) for (x, y), k in zip(MAIN, (0, 4, -5, 5, -5, 5, -2, 0))])
    pts = reach(main, down)
    f.line(pts, [1.9] * len(pts))
    f.dot(*pts[-1], 4.2)
    sky = min(1, 0.35 + i * 0.2)
    for side in (-1, 1):
        arm = [(64, 15), (64 + side * 15, 22), (64 + side * 24, 17), (64 + side * 36, 27),
               (64 + side * 46, 22)]
        arm = reach(arm, sky)
        f.line(arm, [1.7 - 0.25 * k for k in range(len(arm))])
        if i > 2:
            f.dot(64 + side * 24, 17, 2.6)
    for k, side, size in ((2, -1, 15), (3, 1, 17), (4, -1, 14), (5, 1, 12)):
        if k < len(pts) - 1:
            x, y = main[k]
            n = min(1, (len(pts) - 1 - k) * 0.6)
            f.line([(x, y), (x + side * size * 0.5 * n, y + 7 * n),
                    (x + side * size * n, y + 9 * n), (x + side * size * 1.2 * n, y + 17 * n)],
                   [1.5, 1.3, 1.0, 0.4])
    return f.pixels()


def great(i):
    """0 the strike; 1 to 3 the card's picture; 4 its light fails; 5 it strikes
    again down the same channel, its side bolts elsewhere; 8 to 10 it dies away."""
    s = great_scene()
    f = s.field()
    rng = np.random.default_rng(400 + i)
    power = (1.75, 1.45, 1.3, 1.15, 0.7, 1.6, 1.3, 1.05, 0.75, 0.5, 0.3)[i]
    main = s.points(jitter(rng, MAIN, 1.8 if i > 2 else 0.9 if i else 0.4))
    f.line(main, [w * power for w in MAIN_W])
    side = (1.1, 1.15, 1.15, 1.0, 0.6, 1.25, 1.1, 0.9, 0.7, 0.55, 0)[i]
    if side:
        thin(f, s, LEFT_HUG, rng, power=side)
        thin(f, s, RIGHT_HUG, rng, power=side)
        if i < 5 and i != 4:
            thin(f, s, LEFT, rng, wobble=1.0, power=side)
        if i < 5:
            thin(f, s, RIGHT, rng, wobble=1.5, power=side)
        elif i < 8:
            thin(f, s, RIGHT_AGAIN, rng, wobble=1.8, power=side)
        if 5 <= i < 9 and i != 7:
            thin(f, s, LEFT_AGAIN, rng, wobble=1.8, power=side)
    wide = (0.78, 0.85, 0.97, 1.05, 0.85, 0.95, 1.08, 1.02, 0.85, 0.65, 0.4)[i]
    splash(f, s, rng, wide, (0.95, 1.0, 1.05, 1.0, 0.75, 1.2, 1.1, 0.95, 0.8, 0.6, 0.4)[i],
           (2.1, 1.55, 1.35, 1.15, 0.8, 1.6, 1.25, 1.05, 0.8, 0.6, 0.4)[i],
           white=(8, 7, 7.5, 8, 7, 8, 8, 8, 8, 8, 8)[i])
    px = f.pixels()
    px[0:64, 112:] = 0  # the corners there is no room for
    px[0:64, :16] = 0
    return px


# ---- small things -------------------------------------------------------------

def embers():
    """Half of the burnt ground, still glowing in its cracks, to be mirrored."""
    burnt = Field(32, 16)
    burnt.dot(32, 8, 22, 0.3)
    for tip in ((3, 9), (7, 4), (12, 13), (20, 1), (24, 15)):
        burnt.spike((32, 8), ((32 + tip[0]) / 2, 8), tip, 3.0)
    f = Field(32, 16)
    f.line([(33, 8), (25, 9.4), (19, 7.4), (12, 8.6), (7, 7.6)], [2.3, 1.7, 1.3, 0.9, 0.3])
    f.line([(25, 9.4), (20, 11.6), (15, 11.2)], [1.2, 0.8, 0.3])
    f.line([(28, 8), (25, 4.8), (20, 3.8)], [1.3, 0.9, 0.3])
    px = f.pixels(2)
    px[px >= RAMP - 1] = 0
    px[(px == 0) & (burnt.d > 0)] = RAMP + 4
    return px


def rain():
    """Three threads of rain leaning the way they fall, near and far."""
    px = np.zeros((16, 16), np.uint8)
    for x, y, n, tail, head in ((14, 0, 12, RAMP + 1, RAMP + 2), (7, 7, 9, RAMP + 1, RAMP + 1),
                                (5, 0, 6, RAMP, RAMP)):
        for k in range(n):
            px[y + k, x - k // 4] = head if k >= n // 2 else tail
    return px


def sparks():
    """Four 8 pixel ones: a dash each way, a dot, a speck."""
    gold, white, dull = RAMP + 5, 2, 5
    out = []
    for cells in (((2, 5, dull), (3, 4, gold), (4, 3, white), (5, 2, white)),
                  ((5, 5, dull), (4, 4, gold), (3, 3, white), (2, 2, white)),
                  ((3, 3, white), (4, 3, gold), (3, 4, dull)),
                  ((3, 3, gold), (3, 4, dull))):
        px = np.zeros((8, 8), np.uint8)
        for x, y, c in cells:
            px[y, x] = c
        out.append(px)
    return out


# ---- how a card breaks --------------------------------------------------------

# the pieces' boxes on the 32 pixel card: x, y, size
PIECES = ((0, 0, 16), (16, 0, 8), (24, 0, 8), (16, 8, 8), (24, 8, 8), (0, 16, 16), (16, 16, 16))


def cracks():
    """Which of the card's pixels are in a crack (and go), and the light in it.
    The cracks wander along the edges of the pieces."""
    f = Field(32, 32)
    lines = [[(16, 16), (14.5, 11), (17, 7), (15.5, 0)], [(16, 16), (17, 21), (14.5, 26), (16.5, 32)],
             [(16, 16), (10, 14.6), (5, 17.2), (0, 15.5)], [(16, 16), (21, 17.3), (26, 14.8), (32, 16.5)],
             [(16, 10), (20, 7.2), (26, 9), (32, 7.5)], [(24, 0), (22.8, 5), (25, 10), (24, 16)]]
    for n, pts in enumerate(lines):
        f.line(pts, [1.5, 1.2, 1.0, 0.7] if n < 4 else [0.9, 0.9, 0.8, 0.5])
    gap = f.d > 0
    # corners knocked off the pieces
    for x, y in ((15, 15), (16, 15), (15, 16), (16, 16), (14, 15), (17, 16)):
        gap[y, x] = True
    light = Field(32, 32)
    for n, pts in enumerate(lines):
        light.line(pts, [3.2, 2.5, 1.9, 1.3] if n < 4 else [1.7, 1.7, 1.5, 1.0])
    for a in range(8):
        t = a * math.pi / 4 + 0.3
        r = 8 if a % 2 else 5.5
        light.spike((16, 16), (16 + math.cos(t) * r / 2, 16 + math.sin(t) * r / 2),
                    (16 + math.cos(t) * r, 16 + math.sin(t) * r), 3.4)
    light.dot(16, 16, 5.8)
    px = light.pixels()
    px[px > 7] = 0  # no violet over the card's own colours
    px[gap & (px == 0)] = 7
    return gap, px


# ---- output -------------------------------------------------------------------

def sheet_small(px):
    """64 x 80: 8 x 10 tiles as they are."""
    return tiles(px)


def sheet_great(px):
    """128 x 96 packed into 16 x 10 tiles: the middle 96 of the upper 64 rows,
    then the lower 32 rows cut up into what is left."""
    out = np.zeros((80, 128), np.uint8)
    out[0:64, 0:96] = px[0:64, 16:112]
    out[0:32, 96:128] = px[64:96, 0:32]
    out[32:64, 96:128] = px[64:96, 96:128]
    out[64:80, 0:64] = px[64:80, 32:96]
    out[64:80, 64:128] = px[80:96, 32:96]
    lost = np.count_nonzero(px[0:64, 0:16]) + np.count_nonzero(px[0:64, 112:])
    return tiles(out), lost


def rgb(px, palette):
    table = np.array([(14, 10, 26)] + palette + RAIN, np.uint8)
    return table[px]


def main():
    small = [launch(i) for i in range(6)]
    small += [leader(0, i) for i in range(5)]
    small += [strike(v, i) for v in range(2) for i in range(4)]
    big = [great_leader(i) for i in range(5)] + [great(i) for i in range(11)]
    gap, light = cracks()
    bits = {"Crack": light, "Embers": embers(), "Rain": rain()}

    if "--sheet" in sys.argv:
        sheet = Image.new("RGB", (8 * 260, 3 * 244 + 2 * 388 + 140), (60, 60, 60))

        def put(px, x, y, scale, palette=HOT):
            im = Image.fromarray(rgb(px, palette))
            sheet.paste(im.resize((im.width * scale, im.height * scale), Image.NEAREST), (x, y))

        for n, px in enumerate(small):
            put(px, n % 10 * 196, n // 10 * 244, 3)
        for n, px in enumerate(big):
            put(px, n % 8 * 260, 488 + n // 8 * 196, 2, PALETTES[0])
        x = 0
        for px in list(bits.values()) + sparks():
            put(px, x, 900, 6)
            x += px.shape[1] * 6 + 8
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])

    total = 0
    with open("src/mods/card_anim_raigeki_frames.c", "w") as f:
        f.write('/* Generated by tools/mods/gen_raigeki_frames.py. */\n#include "global.h"\n'
                '#include "card_anim_raigeki_frames.h"\n\n')
        f.write("const u16 gRaigekiPalettes[2][16] = {\n")
        for p in PALETTES:
            f.write("  {%s},\n" % ", ".join("0x%04X" % rgb555(c) for c in [CLEAR] + p + RAIN))
        f.write("};\n\n")
        names = []
        for n, px in enumerate(small):
            data = sheet_small(px)
            total += len(data)
            _array(f, "sSmall%d" % n, data)
            names.append("sSmall%d" % n)
        f.write("const u8 *const gRaigekiSmall[] = {\n  %s\n};\n\n" % ",\n  ".join(names))
        names = []
        for n, px in enumerate(big):
            data, lost = sheet_great(px)
            if lost:
                print("great %d: %d pixels fall in the corners left out" % (n, lost))
            total += len(data)
            _array(f, "sGreat%d" % n, data)
            names.append("sGreat%d" % n)
        f.write("const u8 *const gRaigekiGreat[] = {\n  %s\n};\n\n" % ",\n  ".join(names))
        # the crack goes in as two halves side by side: only two rows are left
        bits["Crack"] = np.hstack([light[:16], light[16:]])
        bits["Sparks"] = np.vstack([np.hstack(sparks()[:2]), np.hstack(sparks()[2:])])
        for name, px in bits.items():
            data = tiles(px)
            total += len(data)
            _array(f, "s%s" % name, data)
            f.write("const struct CardAnimGfx gRaigeki%s = {s%s, %d, %d};\n\n"
                    % (name, name, px.shape[1] // 8, px.shape[0] // 8))
        f.write("const u32 gRaigekiGaps[32] = {\n")
        for row in gap:
            f.write("  0x%08X,\n" % sum(1 << x for x in range(32) if row[x]))
        f.write("};\n\nconst u8 gRaigekiPieces[RAIGEKI_PIECES][3] = {\n")
        for p in PIECES:
            f.write("  {%d, %d, %d},\n" % p)
        f.write("};\n")
    with open("src/mods/card_anim_raigeki_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_raigeki_frames.py. */
#ifndef GUARD_CARD_ANIM_RAIGEKI_FRAMES_H
#define GUARD_CARD_ANIM_RAIGEKI_FRAMES_H

#include "card_anim.h"

/* the lightning, and the burnt ground once it cools */
extern const u16 gRaigekiPalettes[2][16];

/* 64 x 80 pixels, 8 x 10 tiles, not compressed: a new one goes up every tick */
#define RAIGEKI_LAUNCH 0  /* 6 */
#define RAIGEKI_LEADER 6  /* 5 */
#define RAIGEKI_STRIKE 11 /* 4, and 4 mirrored */
extern const u8 *const gRaigekiSmall[];

/* 128 x 96 pixels without the upper corners, in 16 x 10 tiles */
#define RAIGEKI_GREAT_LEADER 0 /* 5 */
#define RAIGEKI_GREAT 5        /* 11 */
extern const u8 *const gRaigekiGreat[];

extern const struct CardAnimGfx gRaigekiCrack; /* upper half, lower half */
extern const struct CardAnimGfx gRaigekiEmbers;
extern const struct CardAnimGfx gRaigekiRain;
extern const struct CardAnimGfx gRaigekiSparks; /* 2 x 2 */

/* a struck card: the pixels that fall out of it, a word to a row, and the
   boxes of the pieces it breaks into (x, y, size) */
#define RAIGEKI_PIECES %d
extern const u32 gRaigekiGaps[32];
extern const u8 gRaigekiPieces[RAIGEKI_PIECES][3];

#endif
""" % len(PIECES))
    print("raigeki", total, "bytes")


if __name__ == "__main__":
    main()
