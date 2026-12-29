#!/usr/bin/env python3
"""Draws the six cards that burn the other player, each as its own art come
alive in the shared soft style, and the fire they throw.

usage: tools/mods/gen_burn_frames.py [--sheet out.png]
Writes src/mods/card_anim_burn_frames.c and .h.
"""
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fxkit as k  # noqa: E402
from fxkit import TAU, XX, YY, Canvas, Churn, Palette  # noqa: E402

FRAMES = 6
FIRE = [(92, 14, 30), (164, 30, 24), (226, 68, 18), (250, 128, 20), (255, 186, 40),
        (255, 232, 110), (255, 253, 226)]
NAMES = tuple("fire%d" % i for i in range(7))


def heat_field(ch, heat, ragged=0.34):
    """Tears a field of heat with the turbulence."""
    return np.clip(heat + (ragged * ch.coarse + 0.18 * ch.fine) * np.clip(heat * 3, 0, 1), 0, 1)


def fire(c, pal, ch, heat, floor=0.14, alpha=1.0, ragged=0.34):
    # thinned out towards the box's edges, so no flame ends in a straight cut
    edge = (np.clip((95 - YY) / 7, 0, 1) * np.clip((XX - 1) / 7, 0, 1)
            * np.clip((95 - XX) / 7, 0, 1) * np.clip((YY - 1) / 5, 0, 1))
    k.paint(c, pal, NAMES, heat_field(ch, heat, ragged) * edge ** 0.6, floor, 0.1, alpha)


def haze(c, pal, ch, names, x, y, rx, ry, ragged=0.55):
    """A torn cloud of colour behind the fire."""
    heat = heat_field(ch, np.clip(k.blob(x, y, rx, ry) * 1.7, 0, 1), ragged)
    k.paint(c, pal, names, heat, 0.3, 0.04)


def lick(x, y, height, width, phase, lean=0.0):
    """A tongue of flame rising from x,y and swaying."""
    pts = [(x + lean * t + math.sin(phase + t * 5) * t * 3.5, y - height * t)
           for t in (0, 0.25, 0.5, 0.75, 1)]
    return k.tongue(k.spline(pts), width, 0.3)


def bed(phase, ys, heights, width=7.0, xs=range(6, 96, 12)):
    heat = np.zeros_like(XX)
    for i, x in enumerate(xs):
        h = heights * (0.7 + 0.3 * math.sin(phase + i * 2.1))
        heat = np.maximum(heat, lick(x, ys, h, width, phase + i * 1.7) * 1.15)
    return heat


def embers(c, pal, phase, seed, n=10):
    rng = np.random.default_rng(seed)
    for i in range(n):
        x = 8 + 80 * rng.random()
        t = (rng.random() + phase / TAU) % 1
        y = 82 - 74 * t
        r = 1.6 - 1.1 * t
        k.line(c, pal, [(x, y + r * 3), (x + math.sin(t * 9) * 2, y - r)], r * 1.8, "fire4")


def sparks(phase):
    """The card's curling flame over a bed of fire, on violet."""
    pal = Palette(night=[(34, 18, 60), (70, 40, 116), (116, 76, 176)], fire=FIRE)
    c, ch = Canvas(), Churn(phase)
    haze(c, pal, Churn(phase, 1.6), ("night0", "night1", "night2"), 48, 48, 50, 48)
    sway = math.sin(phase) * 2.5
    hook = k.spline([(66, 82), (78, 62), (74, 40), (60 + sway, 18), (40 + sway, 12),
                     (26 + sway, 24), (23 + sway, 40), (30 + sway * 1.5, 50)])
    fire(c, pal, ch, k.tongue(hook[::-1], 3.5, 11) * 1.12, 0.14, ragged=0.42)
    fire(c, pal, ch, np.maximum(bed(phase, 92, 26), k.blob(48, 96, 60, 26) * 1.6))
    embers(c, pal, phase, 2)
    return c.frame(pal)


def hinotama(phase):
    """Three comets falling to the lower left."""
    pal = Palette(night=[(32, 16, 66), (64, 36, 124), (108, 70, 190)], fire=FIRE)
    c, ch = Canvas(), Churn(phase, 0.8)
    for i, (x, y, n, w) in enumerate(((84, 6, 62, 10), (94, 40, 70, 9), (50, 8, 44, 8),
                                      (90, 62, 46, 8), (30, 4, 26, 6))):
        slide = math.sin(phase + i * 2) * 3
        k.line(c, pal, [(x + slide, y - slide), (x - n * 0.45, y + n * 0.33),
                        (x - n * 0.85, y + n * 0.64)], w, "night0")
        k.line(c, pal, [(x - 4, y + 3), (x - n * 0.6, y + n * 0.45)], w * 0.3, "night1")
    for i, (x0, y0, x1, y1, w) in enumerate(((60, 0, 14, 36, 8), (96, 2, 58, 34, 6),
                                             (96, 22, 28, 76, 13))):
        k.line(c, pal, [(x1 - 4, y1 + 14), (x0 + 6, y0 + 2)], 7, "night2", 0.8)
    for i, (x, y, r) in enumerate(((20, 30, 9), (64, 28, 7), (34, 68, 15))):
        bob = math.sin(phase + i * 2.3)
        x, y = x + bob * 1.5, y - bob * 1.5
        tail = [(x, y), (x + r * 1.5, y - r * 1.1 + math.sin(phase * 2 + i)),
                (x + r * 3.2, y - r * 2.4), (x + r * 4.6, y - r * 3.4)]
        fire(c, pal, ch, k.tongue(k.spline(tail), r * 1.25, 0.5) * 1.05, 0.12, ragged=0.45)
        fire(c, pal, ch, np.clip(k.blob(x, y, r * 1.5) * 2.1, 0, 1), 0.14, ragged=0.16)
    return c.frame(pal)


def final_flame(phase):
    """The green figure arched in the blaze."""
    pal = Palette(skin=[(14, 52, 34), (38, 108, 60), (92, 170, 88), (182, 224, 130)],
                  fire=FIRE)
    c, ch = Canvas(), Churn(phase)
    heat = k.blob(48, 50, 50, 52) * 1.35
    for i in range(9):
        a = i * TAU / 9 + phase / 9 + 0.2
        r = 40 + 8 * math.sin(phase + i * 2)
        heat = np.maximum(heat, k.tongue([(48, 52), (48 + math.cos(a) * r * 0.6,
                                                     52 + math.sin(a) * r * 0.6),
                                          (48 + math.cos(a + 0.25) * r,
                                           52 + math.sin(a + 0.25) * r - 5)], 13, 0.5))
    fire(c, pal, ch, heat * 0.8, 0.12, ragged=0.5)
    s = math.sin(phase)
    bob = s * 1.6

    def p(pts):
        return [(x, y + bob) for x, y in pts]

    # far leg and arm, then the trunk, then the near ones
    k.limb(c, pal, p([(52, 56), (66, 66 + s), (72, 82 + s)]), (10, 7, 4), "skin1", "skin2")
    k.limb(c, pal, p([(46, 34), (60, 26 - s), (70, 14 - s)]), (8, 6, 4.5), "skin1", "skin2")
    k.part(c, pal, p([(36, 30), (48, 28), (54, 36), (57, 48), (58, 58), (50, 62), (43, 55),
                      (37, 42)]), "skin1")
    k.part(c, pal, p([(40, 32), (48, 32), (50, 40), (44, 42)]), "skin2", 0, True)
    for y in (45, 50, 55):
        k.line(c, pal, p([(45, y), (50, y - 1), (54, y - 2)]), 1.2, "skin0")
    k.limb(c, pal, p([(50, 57), (40, 68 - s), (50, 84 - s)]), (11, 8, 4.5), "skin1", "skin2")
    k.limb(c, pal, p([(38, 33), (20, 34 + s), (20, 18 + s * 2)]), (9, 6.5, 4.5), "skin2",
           "skin3")
    k.part(c, pal, p(k.oval(20, 14 + s * 2, 4.2, 4.8)), "skin2")
    k.part(c, pal, p(k.oval(71, 11 - s, 3.8, 4.2)), "skin1")
    k.part(c, pal, p([(30, 17), (37, 13), (43, 18), (42, 27), (35, 29), (31, 24)]), "skin2")
    k.line(c, pal, p([(32, 21), (35, 20.5), (37, 22)]), 1.6, "ink")
    k.line(c, pal, p([(32, 16), (36, 14.5), (41, 17)]), 1.8, "skin3")
    # flames lick over the feet
    fire(c, pal, ch, bed(phase, 102, 26, 6.5, (8, 26, 68, 88)) * 1.05, 0.16, 0.95)
    embers(c, pal, phase, 7, 8)
    return c.frame(pal)


def ookazi(phase):
    """The town going up: roofs and walls dark against the blaze."""
    pal = Palette(dusk=[(56, 32, 66), (118, 62, 92)], wall=[(98, 46, 40), (170, 92, 62),
                                                            (222, 150, 96)], fire=FIRE)
    c, ch = Canvas(), Churn(phase)
    haze(c, pal, Churn(phase, 1.8), ("dusk0", "dusk0", "dusk1"), 48, 46, 52, 48)
    heat = np.zeros_like(XX)
    for i, (x, h, lean) in enumerate(((14, 50, -6), (30, 36, 4), (48, 66, -2), (68, 44, 6),
                                      (84, 56, 8))):
        heat = np.maximum(heat, lick(x, 72, h * (0.85 + 0.15 * math.sin(phase + i * 2)), 11,
                                     phase + i, lean))
    fire(c, pal, ch, heat * 1.15, ragged=0.4)

    def house(x, y, w, h, roof, tone):
        k.part(c, pal, [(x, y), (x + w, y), (x + w, y + h), (x, y + h)], tone, 1, False)
        k.part(c, pal, [(x - 4, y + 1), (x + w / 2, y - roof), (x + w + 4, y + 1)], "wall0", 1,
               False)
        k.line(c, pal, [(x - 2, y), (x + w / 2, y - roof + 1), (x + w + 2, y)], 2, "fire3")
        for wx in range(int(x) + 4, int(x + w) - 4, 9):
            flick = "fire5" if math.sin(phase * 2 + wx) > 0 else "fire4"
            k.poly(c, pal, [(wx, y + 5), (wx + 4, y + 5), (wx + 4, y + 11), (wx, y + 11)], flick)

    house(8, 62, 20, 24, 14, "wall1")
    house(66, 66, 24, 20, 12, "wall1")
    house(32, 50, 28, 36, 20, "wall2")
    k.poly(c, pal, [(42, 86), (42, 73), (46, 70), (50, 73), (50, 86)], "fire6")
    fire(c, pal, ch, bed(phase + 1.3, 100, 24, 8), 0.18)
    for x, y, h in ((18, 50, 18), (47, 32, 20), (80, 56, 18)):
        fire(c, pal, ch, lick(x, y, h, 6, phase * 1 + x), 0.2, 0.95)
    embers(c, pal, phase, 11, 12)
    return c.frame(pal)


def tremendous(phase):
    """Three thrown about in a wall of fire."""
    pal = Palette(hair=[(62, 14, 26), (128, 34, 30)], skin=[(176, 104, 74), (232, 170, 116)],
                  blue=[(22, 52, 130), (48, 118, 214)], fire=FIRE[:6] + [FIRE[6]])
    c, ch = Canvas(), Churn(phase)
    wall = np.clip(0.34 + 0.12 * np.sin(XX / 7 + phase) + 0.2 * (YY / 96 - 0.3), 0, 1)
    wall = np.maximum(wall, bed(phase, 98, 70, 10) * 0.9)
    wall = wall * np.clip(k.blob(48, 52, 56, 56) * 2.6, 0, 1)
    fire(c, pal, ch, wall, 0.12, ragged=0.42)

    def person(x, y, tilt, s, size=1.0):
        co, si = math.cos(tilt), math.sin(tilt)

        def p(pts):
            return [(x + (u * co - v * si) * size, y + (u * si + v * co) * size)
                    for u, v in pts]

        k.limb(c, pal, p([(2, 6), (8 + s * 2, 14), (4 + s * 4, 23)]), (4.6, 3.6, 2.6), "skin0",
               "skin1")
        k.limb(c, pal, p([(-3, 6), (-10 - s * 2, 12), (-7 - s * 4, 20)]), (4.6, 3.6, 2.6),
               "skin0", "skin1")
        k.part(c, pal, p([(-7, -8), (6, -8), (5, 0), (6, 8), (-7, 8), (-5, 0)]), "blue1", 1.1)
        k.line(c, pal, p([(-3, -6), (-4, 0), (-3, 7)]), 2.4, "blue0")
        k.limb(c, pal, p([(5, -6), (13, -10 - s * 3), (18 + s, -18)]), (3.6, 3, 2.2), "skin1")
        k.limb(c, pal, p([(-6, -6), (-14, -4 + s * 3), (-18, -13 + s)]), (3.6, 3, 2.2), "skin1")
        k.part(c, pal, p(k.oval(0, -14, 5, 5.4)), "skin1")
        k.part(c, pal, p([(-7, -13), (-6, -21), (2, -23), (9, -24 + s), (15, -29), (10, -18),
                          (6, -14), (3, -19), (-3, -18)]), "hair1")
        k.line(c, pal, p([(-4, -20), (3, -21), (10, -25)]), 1.6, "hair0")

    s = math.sin(phase)
    person(24 + s, 30 - s * 2, -0.75, s)
    person(70 - s, 33 + s * 2, 0.55, -s)
    person(52 + s * 2, 68 + s, -0.2, math.cos(phase), 1.05)
    fire(c, pal, ch, bed(phase + 2, 104, 30, 7, (4, 22, 40, 76, 92)), 0.2, 0.95)
    embers(c, pal, phase, 5, 10)
    return c.frame(pal)


def revolution(phase):
    """The crowd with its swords up, the sun of the uprising behind."""
    pal = Palette(green=[(24, 58, 44), (62, 122, 72)], steel=[(52, 62, 96), (128, 150, 190),
                                                              (226, 240, 255)],
                  hide=[(116, 60, 30), (200, 128, 56)], fire=FIRE)
    c, ch = Canvas(), Churn(phase)
    haze(c, pal, Churn(phase, 1.6), ("fire0", "fire1", "fire2"), 48, 46, 50, 46)
    for i in range(12):
        a = i * TAU / 12 + phase / 12
        r = 50 if i % 2 else 40
        k.poly(c, pal, [(34, 24), (34 + math.cos(a - 0.09) * r, 24 + math.sin(a - 0.09) * r),
                        (34 + math.cos(a + 0.09) * r, 24 + math.sin(a + 0.09) * r)],
               "fire4" if i % 2 else "fire5", 0.85)
    k.glow(c, pal, "fire5", 34, 24, 20, 20, 1.0)
    k.glow(c, pal, "fire6", 34, 24, 10, 10, 1.0)
    fire(c, pal, ch, bed(phase, 66, 40, 9), 0.2, 0.9)

    def sword(x, y, a, n):
        tip = (x + math.sin(a) * n, y - math.cos(a) * n)
        k.line(c, pal, [(x, y), ((x + tip[0]) / 2, (y + tip[1]) / 2), tip], 4.6, "ink")
        k.line(c, pal, [(x, y), ((x + tip[0]) / 2, (y + tip[1]) / 2), tip], 2.6, "steel1")
        k.line(c, pal, [((x + tip[0]) / 2, (y + tip[1]) / 2), tip], 1.4, "steel2")
        k.limb(c, pal, [(x - math.cos(a) * 4, y - math.sin(a) * 4),
                        (x + math.cos(a) * 4, y + math.sin(a) * 4)], (2.6, 2.6), "hide1")

    s = math.sin(phase)
    sword(24, 52 + s, -0.45 - s * 0.05, 34)
    sword(80, 54 - s, 0.4 + s * 0.05, 36)
    # the rider on the horse, sword high
    k.part(c, pal, [(54, 62), (60, 50), (68, 36), (74, 32), (76, 38), (86, 50), (88, 57),
                    (83, 60), (75, 50), (72, 58), (76, 74), (58, 76)], "hide1")
    k.part(c, pal, [(69, 36), (68, 26), (74, 33)], "hide1", 1, False)
    k.part(c, pal, [(74, 33), (78, 26), (78, 37)], "hide1", 1, False)
    k.line(c, pal, [(72, 34), (64, 42), (58, 54), (55, 66)], 5, "hide0")
    k.poly(c, pal, k.oval(77, 41, 1.6, 1.4), "ink")
    k.poly(c, pal, k.oval(85.5, 55, 1.2, 1), "ink")
    k.line(c, pal, [(73, 45), (80, 52), (86, 54)], 1.2, "hide0")
    k.part(c, pal, [(46, 34), (56, 34), (60, 54), (44, 54)], "steel1")
    k.line(c, pal, [(49, 37), (50, 45), (49, 52)], 2.4, "steel2")
    k.limb(c, pal, [(54, 38), (62, 28), (62, 20 - s)], (5, 4, 3.4), "steel1", "steel2")
    sword(62, 20 - s, 0.12, 19)
    k.part(c, pal, k.oval(51, 27, 5.4, 6), "steel2")
    k.line(c, pal, [(47, 27), (51, 26), (55, 27)], 1.6, "steel0")
    # the people
    for i, (x, y, r, col) in enumerate(((12, 68, 8, "green1"), (34, 66, 8, "steel0"),
                                        (86, 70, 8, "green1"), (24, 80, 9, "hide0"),
                                        (50, 76, 9, "green1"), (72, 82, 9, "steel0"))):
        dy = math.sin(phase + i * 1.9) * 2
        foot = min(y + r * 2.4, 94)
        k.part(c, pal, [(x - r * 1.1, foot), (x - r * 1.2, y + r), (x, y + r * 0.5 + dy),
                        (x + r * 1.2, y + r), (x + r * 1.1, foot)], col)
        k.part(c, pal, k.oval(x, y + dy, r * 0.72, r * 0.8), "hide1" if i % 2 else col)
        k.line(c, pal, [(x - r * 0.6, y - r * 0.4 + dy), (x, y - r * 0.7 + dy),
                        (x + r * 0.6, y - r * 0.4 + dy)], 2.4, "hide0" if i % 2 else "green0")
        if i in (0, 2, 4):
            hand = (x + 9, y - 3 + dy)
            k.limb(c, pal, [(x + 6, y + 10), hand], (5, 3.6), col)
            sword(hand[0], hand[1], 0.25 if x > 40 else -0.2, 17)
    embers(c, pal, phase, 13, 10)
    return c.frame(pal)


# ---- what they throw --------------------------------------------------------

STAMP = Palette(fire=FIRE, rim=[(40, 8, 18)])


def fireball(i):
    """Flying up: the head at the top, its tail below."""
    def paint(c):
        ch = Churn(i * TAU / 2, 2.2, 7)
        tail = k.tongue([(48, 34), (48 + (6 if i else -6), 62), (48, 94)], 24, 1)
        fire(c, STAMP, ch, tail * 1.05, 0.12, ragged=0.5)
        fire(c, STAMP, ch, np.clip(k.blob(48, 30, 29) * 2.1, 0, 1), 0.14, ragged=0.22)
    return k.stamp(STAMP, 32, paint, 0.45)


def burst(i):
    def paint(c):
        ch = Churn(i * 2.0, 2.0, 8)
        heat = np.zeros_like(XX)
        for n in range(8):
            a = n * TAU / 8 + i * 0.4
            heat = np.maximum(heat, k.tongue([(48, 48), (48 + math.cos(a) * 47,
                                                         48 + math.sin(a) * 47)], 17, 0.5))
        heat = np.maximum(heat, np.clip(k.blob(48, 48, 34) * 2, 0, 1))
        if i:
            heat = heat * (1 - np.clip(k.blob(48, 48, 34) * 2.4, 0, 1))
        fire(c, STAMP, ch, heat, 0.14, ragged=0.4)
    return k.stamp(STAMP, 32, paint, 0.45)


# seven segments would look like a clock: these are strokes in a 10 x 14 box
STROKES = {
    0: [[(5, 0), (9, 3), (9, 11), (5, 14), (1, 11), (1, 3), (5, 0)]],
    1: [[(2, 3), (6, 0), (6, 14)]],
    2: [[(1, 3), (5, 0), (9, 3), (8, 7), (1, 14), (9, 14)]],
    3: [[(1, 0), (9, 0), (4, 6), (9, 9), (8, 13), (1, 14)]],
    4: [[(7, 14), (7, 0), (0, 10), (10, 10)]],
    5: [[(9, 0), (2, 0), (1, 6), (7, 6), (9, 10), (6, 14), (1, 13)]],
    6: [[(8, 0), (2, 6), (1, 11), (5, 14), (9, 11), (7, 7), (2, 8)]],
    7: [[(1, 0), (9, 0), (4, 14)]],
    8: [[(5, 0), (8, 3), (5, 6), (2, 3), (5, 0)], [(5, 6), (9, 10), (5, 14), (1, 10), (5, 6)]],
    9: [[(8, 6), (3, 7), (1, 3), (5, 0), (9, 3), (8, 8), (2, 14)]],
    10: [[(1, 7), (9, 7)]],
}


def digit(n):
    def paint(c):
        for width, name, up in ((27, "rim0", 0), (14, "fire5", 0), (6, "fire6", -2)):
            for path in STROKES[n]:
                pts = [(20 + x * 5.6, 9 + y * 5.6 + up) for x, y in path]
                col = k.colour(STAMP, name)
                for p, q in zip(pts, pts[1:]):
                    d = (q[0] - p[0], q[1] - p[1])
                    m = math.hypot(*d) or 1
                    a = (-d[1] / m * width / 2, d[0] / m * width / 2)
                    c.poly([(p[0] + a[0], p[1] + a[1]), (q[0] + a[0], q[1] + a[1]),
                            (q[0] - a[0], q[1] - a[1]), (p[0] - a[0], p[1] - a[1])], col)
                for p in pts:
                    c.poly(k.oval(p[0], p[1], width / 2, width / 2, 14), col)
    return k.stamp(STAMP, 16, paint, 0.5)


SCENES = (("Sparks", sparks), ("Hinotama", hinotama), ("FinalFlame", final_flame),
          ("Ookazi", ookazi), ("Tremendous", tremendous), ("Revolution", revolution))


def main():
    scenes = {}
    for name, draw in SCENES:
        frames = [draw(i * TAU / FRAMES) for i in range(FRAMES)]
        scenes[name] = (frames[0].palette if hasattr(frames[0], "palette") else frames[0].pal,
                        frames)
    stamps = {"Fireball": (32, [fireball(0), fireball(1)]),
              "Burst": (32, [burst(0), burst(1)]),
              "Digits": (16, [digit(n) for n in range(11)])}
    if "--sheet" in sys.argv:
        k.preview(scenes, stamps, STAMP, sys.argv[sys.argv.index("--sheet") + 1])
    k.write("burn", "gen_burn_frames.py", scenes, stamps, STAMP)


if __name__ == "__main__":
    main()
