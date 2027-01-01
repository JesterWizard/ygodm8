#!/usr/bin/env python3
"""Draws the Dian Keto the Cure Master animation: she rises out of a pool of
light with the orb in her cupped hands, as on her card, the orb swells, she
opens her hands and lets it go, and she sinks back into the light.

usage: tools/mods/gen_keto_frames.py [--sheet out.png] [--still out.png]
Writes src/mods/card_anim_keto_frames.c and .h.

Looked at, on the game's own 80x80 art (x, y in its pixels): green hair in
rolls from (28, 20) over (43, 1) to (53, 31), a bun low on the left at (27, 24)
and a smaller one on the right at (51, 28); a broad face, 17 wide and 22 high,
leaning to the left, so the right eye (47, 16) is lower than the left (39, 14);
a white cowl open to both shoulders, its peaks at (10, 21) and (69, 24), meeting
at (43, 42), lined blue with a red edge; a rose dress under it; blue sleeves
falling to the bottom; the orb at (43, 56), 14 across its radius; both hands
with their backs to us, four fingers up, in front of the orb, thumbs outside;
a white disc of light behind her with a blue rim. The show never has
her move. From memory, with no photo: the open hands and their wrists. Made up:
the light she stands in.
"""
import math
import multiprocessing
import os
import sys

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fxkit as k  # noqa: E402
from figlib import SIZE, TAU, Palette  # noqa: E402
from fxrender import BIG, SS, Canvas  # noqa: E402
from gen_burn_frames import STROKES  # noqa: E402

PAL = Palette(skin=[(104, 48, 40), (192, 120, 80), (240, 184, 136), (255, 232, 200)],
              green=[(8, 72, 48), (24, 144, 88), (112, 224, 152)],
              blue=[(24, 36, 84), (72, 104, 176), (128, 160, 224)],
              white=[(168, 208, 232), (250, 255, 255)],
              red=[(120, 16, 36), (208, 96, 112)])
# the orb let go, its sparks and the figures of the life points
STAMP = Palette(gold=[(240, 184, 136), (255, 232, 200), (250, 255, 255)],
                green=[(8, 72, 48), (24, 144, 88), (112, 224, 152), (208, 255, 216)])
XX, YY = k.XX, k.YY
FLOOR = 88.0  # the middle of the pool
ORB = (43.0, 56.0)
ORB_R = 14.0


def at(x, y):
    """A point of the card's art in the frame: as large as on the card."""
    return x + 8, y + 10


def col(name, pal=PAL):
    return k.colour(pal, name)


def mask(points):
    im = Image.new("L", (BIG, BIG), 0)
    ImageDraw.Draw(im).polygon([(x * SS, y * SS) for x, y in points], fill=255)
    return np.asarray(im) / 255.0


class Figure:
    """Paints in the art's coordinates, moved by dx, dy (in frame pixels)."""

    def __init__(self):
        self.c = Canvas()
        self.dx = self.dy = 0.0

    def p(self, points):
        return [(x + self.dx, y + self.dy) for x, y in (at(*q) for q in points)]

    def light(self, x, y, rx, ry, lx=-0.35, ly=-0.45):
        """How lit a rounded thing is: 1 facing the light, 0 at the far edge."""
        x, y = self.p([(x, y)])[0]
        u, v = (XX - x) / rx, (YY - y) / ry
        return np.clip(1.05 - 0.62 * np.hypot(u - lx, v - ly), 0, 1)

    def shape(self, points, names, light, smooth=True, edge=1.5, ink="ink"):
        pts = self.p(points)
        if smooth:
            pts = k.closed(pts, 6)
        if edge:
            im = Image.new("L", (BIG, BIG), 0)
            loop = [(x * SS, y * SS) for x, y in pts]
            ImageDraw.Draw(im).line(loop + loop[:2], fill=255,
                                    width=round(edge * SS), joint="curve")
            self.c.over(col(ink), np.asarray(im) / 255.0)
        m = mask(pts)
        self.c.over(k.ramp(PAL, names, light) if isinstance(names, tuple) else col(names), m)
        return m

    def line(self, points, width, name, alpha=1.0, within=None):
        pts = k.spline(self.p(points), 6)
        if within is None:
            self.c.streak(pts, width, col(name), alpha)
            return
        t = Canvas()
        t.streak(pts, width, col(name), alpha)
        self.c.over(col(name), t.a * within)

    def dot(self, x, y, w, h, name, alpha=1.0):
        x, y = self.p([(x, y)])[0]
        self.c.over(col(name), np.clip((1 - np.hypot((XX - x) / (w / 2), (YY - y) / (h / 2))) * 4,
                                       0, 1) * alpha)


def halo(c, size, beat):
    """The card's disc of light, in rings as the art has it."""
    if size <= 0:
        return
    x, y = 48.0, FLOOR - 42.5 * size
    r = np.hypot(XX - x, YY - y)
    edge = (43.5 + 0.8 * math.sin(beat * TAU)) * size
    for inset, name in ((0, "blue1"), (2.2, "blue2"), (5.0, "white0"), (9.5, "white1")):
        c.over(col(name), np.clip(edge - inset - r, 0, 1))


def pool(c, size, beat):
    """The light she stands in, in front of her: it is what cuts her off."""
    if size <= 0:
        return
    rx, ry = 44 * size, 6 * min(size * 1.2, 1)
    # its near edge wells up in slow, rounded waves
    wave = 1.3 * np.sin(XX / 5.2 + beat * TAU) + 0.9 * np.sin(XX / 2.9 - beat * TAU)
    high = np.clip(1 - ((XX - 48) / rx) ** 2, 0, 1) ** 0.5
    top = FLOOR - 1 - (5.0 + wave) * high * min(size * 1.3, 1)
    low = FLOOR + ry * high
    inside = np.clip(YY - top, 0, 1) * np.clip(low - YY, 0, 1) * (high > 0)
    c.over(col("blue1"), inside)
    c.over(col("blue2"), inside * np.clip(low - 1.0 - YY, 0, 1))
    c.over(col("white0"), inside * np.clip(low - 2.4 - YY, 0, 1))
    c.over(col("white1"), inside * np.clip(YY - top - 1.2, 0, 1) * np.clip(low - 4.2 - YY, 0, 1))


def orb(f, x, y, r, heat):
    """Cream light with a white middle: no outline."""
    x, y = f.p([(x, y)])[0]
    d = np.hypot(XX - x, YY - y) / r
    f.c.over(col("skin2"), np.clip((1.0 - d) * r, 0, 1))
    f.c.over(col("skin3"), np.clip((0.90 - d) * r, 0, 1))
    f.c.over(col("white1"), np.clip((0.66 + 0.12 * heat - np.hypot(XX - x + 1, YY - y + 1.5) / r)
                                    * r, 0, 1))


def roll(f, x, y, rx, ry, tilt=0.0):
    """One roll of her hair."""
    pts = [(x + math.cos(t) * rx * math.cos(tilt) - math.sin(t) * ry * math.sin(tilt),
            y + math.cos(t) * rx * math.sin(tilt) + math.sin(t) * ry * math.cos(tilt))
           for t in (i * TAU / 10 for i in range(10))]
    f.shape(pts, ("green0", "green0", "green1", "green1", "green2"),
            f.light(x, y, rx, ry, -0.3, -0.5), edge=1.2)


def hair_back(f):
    f.shape([(33, 8), (39, 2), (46, 1.5), (51, 6), (54, 13), (54, 22), (54, 30), (51, 33),
             (47, 31), (38, 31), (31, 30), (26, 29), (26, 22), (29, 15)], "green0", None)


def hair_front(f):
    for args in ((29.6, 19.6, 2.5, 3.0), (30.4, 15.4, 2.5, 3.0), (31.8, 11.2, 2.7, 3.0),
                 (52.4, 23.6, 2.2, 3.0), (53.0, 18.8, 2.2, 3.0), (52.9, 14.0, 2.3, 3.0),
                 (51.6, 9.4, 2.6, 2.9)):
        roll(f, *args)
    # the swept crown, one mass with combed strands
    m = f.shape([(31.5, 11), (32, 7), (35.5, 3.6), (40, 1.2), (45, 0.9), (49.5, 2.6), (52.8, 6.4),
                 (53, 11), (50.6, 12.5), (49.2, 9.8), (45, 7.6), (40.5, 7.3), (36.3, 9),
                 (34, 12.5)], ("green0", "green0", "green1", "green1", "green2"),
                f.light(42, 7.4, 13, 9, 0.02, -0.28), edge=1.3)
    # combed back from the brow in waves, with the light lying across them
    for a, b in (((36.9, 8.4), (35.4, 5.6)), ((40.3, 7.0), (39.6, 4.6)), ((44.2, 7.0), (44.4, 4.4)),
                 ((47.8, 8.2), (48.8, 5.6)), ((50.6, 11), (51.6, 8.8))):
        f.line([a, b], 1.4, "green0", within=m)
    for pts in (((34.2, 7.6), (35.2, 5.6), (37, 4.4)), ((38.2, 4.2), (40, 3.4), (42.2, 3.4)),
                ((43.4, 3.4), (45.8, 3.4), (47.6, 4.4)), ((48.8, 4.8), (50.2, 6.2), (51, 7.8))):
        f.line(pts, 2.2, "green2", within=m)
    roll(f, 27.4, 24.4, 4.6, 4.0, -0.15)
    f.dot(27.6, 22.9, 3.6, 2.2, "green2")
    roll(f, 51.4, 28.6, 2.8, 3.6)


# Her features, pixel for pixel on the art's grid from (33, 11): digits are
# skin, i ink, w white, g and G green, r and R red.
OPEN_EYES = """
..1111............
.1....1...1111....
...0000..1....1...
..0wiGw0...000....
...11111..0wiGw...
....11.....1111...
............11....
"""
SHUT_EYES = """
..1111............
.1....1...1111....
.........1....1...
..0....0..........
...0000...0....0..
....11.....0000...
............11....
"""
FEATURES = """
.........33.......
.........331......
.........311......
......1.0110......
.....2........2...
....2..0....0.2...
....2...riir..2...
.........RR.......
........1111......
......33333.......
.....3333.....10..
...1........110...
.....11111100.....
"""


def features(frame, shut, dx, dy):
    rows = ((SHUT_EYES if shut else OPEN_EYES) + FEATURES.lstrip("\n")).split("\n")[1:]
    names = {"i": "ink", "w": "white1", "g": "green0", "G": "green1", "r": "red0", "R": "red1"}
    for y, row in enumerate(rows):
        for x, key in enumerate(row.replace(" ", "")):
            py, px = 21 + y + dy, 41 + x + dx
            if key != "." and py < FLOOR - 7:
                frame.px[py, px] = PAL[names.get(key, "skin" + key)]


def tidy(frame):
    """Where white melts into blue, a dot can come out the colour of her skin:
    each that stands alone takes the colour around it."""
    warm = PAL.ramps["skin"]
    for y in range(1, SIZE - 1):
        for x in range(1, SIZE - 1):
            around = [int(v) for v in frame.px[y - 1:y + 2, x - 1:x + 2].flat]
            own = around.pop(4)
            if own in warm and sum(v in warm for v in around) < 2:
                cold = [v for v in around if v and v not in warm]
                if cold:
                    frame.px[y, x] = max(sorted(set(cold)), key=cold.count)


def face(f, shut, warm):
    # the neck first, then the jowls over it
    f.shape([(34.5, 25), (49, 25), (48.5, 31), (46, 35), (41, 37), (35.5, 33)],
            ("skin0", "skin1", "skin1", "skin2"), f.light(41, 31, 9, 8, -0.1, 0.5))
    f.shape([(33, 14), (34.4, 10), (38, 7.8), (43, 7.2), (47.8, 8.6), (50.4, 12.5),
             (51, 18.5), (50.4, 24.5), (47.6, 28.8), (42, 30.6), (36.4, 29.4), (32.8, 25.4),
             (32, 19.6)],
            ("skin1", "skin2", "skin2", "skin3", "skin3"),
            f.light(41.4, 18, 10.5, 13, -0.05, -0.05 + 0.3 * warm))


def body(f, warm):
    """The blue robe, the rose dress and the white cowl."""
    # the cowl's far side, seen inside at her shoulders
    f.shape([(3, 29), (11, 20.5), (18, 25), (20, 33), (13, 39), (6, 37)], "blue0", None)
    f.shape([(71, 27), (67, 24), (62, 30), (62, 38), (68, 37)], "blue0", None)
    # the robe
    f.shape([(12, 35), (22, 33), (40, 36), (60, 34), (66, 37), (70, 50), (75, 62), (77, 84),
             (-1, 84), (2, 66), (6, 52), (9, 42)], "blue0", None)
    # the dress
    m = f.shape([(24, 36), (42, 42), (62, 35), (62, 50), (60, 84), (27, 84), (26, 60)],
                ("red0", "red0", "red1", "red1", "red1"),
                f.light(43, 54, 19, 22, 0, 0.0 + 0.1 * warm) + 0.12 * warm)
    for pts in (((28, 44), (28.5, 60), (29, 84)), ((59.5, 42), (59, 60), (58, 84)),
                ((35, 44), (37, 58), (39.5, 84)), ((51, 44), (49.5, 58), (47, 84)),
                ((43, 40), (43.4, 62), (43, 84))):
        f.line(pts, 1.8, "red0", within=m)
    # the sleeves, with their folds
    left = f.shape([(11, 37), (18, 35), (22.5, 41), (25.5, 51), (25, 64), (23, 84), (-1, 84),
                    (2.5, 66), (5.5, 54), (8, 45)],
                   ("blue0", "blue1", "blue1", "blue2", "blue2"),
                   f.light(12, 56, 15, 27, -0.15, -0.35))
    right = f.shape([(61.5, 38), (66, 38), (69.5, 49), (73.5, 60), (76, 72), (77, 84), (61, 84),
                     (61, 70), (61.5, 54)],
                    ("blue0", "blue1", "blue1", "blue2", "blue2"),
                    f.light(68, 56, 10, 27, -0.1, -0.35))
    for pts, w, name, m in (
            (((9, 45), (14, 48), (22, 52)), 2.6, "blue0", left),
            (((24, 53), (17, 58), (16, 66), (10, 82)), 3.0, "blue0", left),
            (((23, 64), (17, 72), (15, 84)), 2.4, "blue0", left),
            (((6, 62), (6, 70), (3, 82)), 2.0, "blue0", left),
            (((13, 40), (16, 43), (18, 46)), 2.2, "blue2", left),
            (((11, 54), (10, 62), (7, 76)), 2.4, "blue2", left),
            (((20, 62), (14, 72), (12, 82)), 1.6, "blue2", left),
            (((63, 50), (67, 58), (68, 70), (67, 84)), 2.4, "blue0", right),
            (((70, 56), (72, 66), (73, 82)), 1.8, "blue0", right),
            (((66, 44), (69, 54), (71, 64)), 2.0, "blue2", right),
            (((65, 62), (65.5, 72), (64.5, 82)), 1.6, "blue2", right)):
        f.line(pts, w, name, within=m)
    # the blue collar under the cowl, with its red edge
    f.shape([(27, 29), (33, 30.5), (40, 36.5), (47, 31), (54, 30), (55, 35), (43, 42), (26, 35)],
            ("blue0", "blue1", "blue2"), f.light(38, 33, 16, 8, -0.2, -0.3))
    f.line([(29, 30.5), (35, 36), (43, 40.5)], 2.0, "red1")
    f.line([(57, 30.5), (51, 35.5), (43, 40.5)], 2.0, "red1")


def cowl(f):
    """One broad fold of white from shoulder to shoulder."""
    m = f.shape([(1.5, 29), (4, 24.5), (10.5, 19.6), (15, 21.5), (23, 26), (30, 33), (37, 37.6),
                 (43, 39), (50, 37.4), (58, 32), (64, 26), (68.5, 22.6), (71.5, 27), (72, 33),
                 (65, 37), (57.5, 41.6), (50, 44.6), (43, 45.6), (36, 44.6), (28, 41), (20, 34.5),
                 (13, 30), (8, 30.5), (3, 31.5)],
                ("white0", "white1", "white1"), f.light(38, 22, 40, 26, -0.1, -0.1),
                edge=2.6, ink="blue1")
    for w, fold in ((1.9, ((7, 25), (17, 27), (27, 35), (36, 40.6), (44, 42), (53, 39), (62, 32.4),
                           (70, 27))),
                    (1.5, ((16, 29.4), (24, 35), (33, 41), (43, 43.8), (52, 42), (60, 37.4),
                           (70.5, 32))),
                    (1.2, ((14, 23), (23, 28.6), (31, 35.6), (38, 39.2)))):
        f.line(fold, w, "blue2", within=m)
        f.line([(a, b + 0.6) for a, b in fold], w * 0.4, "blue1", within=m)


def hand(f, side, wrist, angle, splay, warm):
    """Her hand with its back to us and the fingers up. side is -1 for the
    left one on screen, whose thumb is on the left; angle leans it outward."""
    co, si = math.cos(angle), math.sin(angle)

    def t(u, v):  # u across, toward the thumb; v up the hand
        u2, v2 = u * co + v * si, v * co - u * si
        return wrist[0] + side * u2, wrist[1] - v2

    def finger(points, width, lit):
        pts = [t(*q) for q in points]
        for grow, name in ((1.5, "ink"), (0.0, "skin2")):
            path = f.p(pts)
            for (p, q) in zip(path, path[1:]):
                d = (q[0] - p[0], q[1] - p[1])
                n = math.hypot(*d) or 1
                a = (-d[1] / n * (width + grow) / 2, d[0] / n * (width + grow) / 2)
                f.c.poly([(p[0] + a[0], p[1] + a[1]), (q[0] + a[0], q[1] + a[1]),
                          (q[0] - a[0], q[1] - a[1]), (p[0] - a[0], p[1] - a[1])], col(name))
            for p in path:
                f.c.poly(k.oval(p[0], p[1], (width + grow) / 2, (width + grow) / 2, 14), col(name))
        f.line([(x - 0.3, y) for x, y in pts[1:]], width * 0.5, lit)

    # the wrist, coming out of the dark of her sleeve
    f.shape([t(-7, -6), t(-4, -3), t(4, -3), t(7.5, -6), t(4, -9), t(-4, -9)], "blue0", None)
    f.shape([t(-3.9, -9), t(-3.7, -4), t(-4.2, 1), t(4.2, 1), t(3.7, -4), t(3.9, -9)],
            ("skin1", "skin1", "skin2"), f.light(*t(0, -1), 6, 9, -0.2, 0.0), edge=1.4)
    cuff = [t(-8.4, -15), t(-7.4, -5.2), t(-3.5, -7), t(0, -7.4), t(3.5, -7), t(8, -5.2),
            t(11, -15)]
    m = f.shape(cuff, ("blue0", "blue1", "blue2"),
                f.light(*t(1, -9), 12, 10, -0.2, -0.4), smooth=False)
    f.line([t(-2, -7), t(-2, -11), t(0, -16)], 1.6, "blue0", within=m)
    f.line([t(5, -7), t(6, -11), t(9, -16)], 1.4, "blue0", within=m)
    f.line([t(-7.4, -5.4), t(-3.5, -7.2), t(0, -7.6), t(3.5, -7.2), t(8, -5.4)], 1.3, "blue2")
    # the thumb: short, thick and low on the hand
    finger([(4, 2.2), (7.0 + 0.6 * splay, 5.2), (7.8 + 1.4 * splay, 8.4)], 3.9, "skin3")
    back = [t(-4.4, -1), t(-5.6, 5), t(-6, 10), t(0, 11), t(6, 10), t(6.2, 5), t(4.4, -1)]
    f.shape(back, ("skin1", "skin2", "skin2", "skin3"),
            f.light(*t(0, 6), 8, 8, -0.1, -0.4 - 0.3 * warm), edge=1.5)
    for i, (u, n) in enumerate(((4.7, 7.4), (1.6, 9.0), (-1.6, 9.0), (-4.7, 7.6))):
        lean = (u / 4.7) * splay * 2.2
        bend = -0.9 * (1 - splay)  # curled round the orb until the hands open
        finger([(u, 8.4), (u + lean * 0.5 + 0.4 * bend, 8.4 + n * 0.55),
                (u + lean + 1.6 * bend, 8.4 + n)], 2.9, "skin3")
        a, b = t(u, 9.2), t(u, 6.4)
        f.line([a, ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2), b], 0.8, "skin1")
        if i:
            g = t(u + 1.6, 9.6), t(u + 1.6, 12.6)
            f.line([g[0], ((g[0][0] + g[1][0]) / 2, (g[0][1] + g[1][1]) / 2), g[1]], 0.9, "skin0")


def keto(rise=0.0, light=1.0, size=1.0, beat=0.0, heat=0.0, opening=0.0, held=True,
         lift=0.0, shut=False, breath=0.0):
    """One drawing. rise is how far down she still is in the pool, opening 0
    to 1 the hands, lift how far the orb has left them."""
    c = Canvas()
    halo(c, light, beat)
    f = Figure()
    f.dy = rise
    warm = 0.5 + heat * 0.5 if held else 0.2
    body(f, warm)
    f.dy = rise + breath
    hair_back(f)
    f.dy = rise + breath * 0.5
    face_dy = f.dy
    cowl_after = f
    f.dy = rise + breath
    face(f, shut, 0.35 * warm)
    f.dy = face_dy
    cowl(cowl_after)
    f.dy = rise + breath
    hair_front(f)
    f.dy = rise
    if held:
        orb(f, ORB[0], ORB[1] - lift, ORB_R * (1 + 0.1 * heat), heat)
    up = 9 * opening
    for side, x in ((-1, 31.5), (1, 54.5)):
        hand(f, side, (x + side * (1.0 * heat + 5.5 * opening), 74.5 - up), -0.12 + 0.6 * opening,
             opening, warm)
    # only what is above the pool's near edge shows
    f.c.a = f.c.a * (YY < FLOOR - 1)
    c.over(f.c.rgb, f.c.a)
    pool(c, size, beat)
    frame = c.frame(PAL)
    frame.px[int(FLOOR) + 5:] = 0  # the pool's faint last row comes out dark
    tidy(frame)
    features(frame, shut, 0, round(rise + breath))
    return frame


RISE, HOLD, LET, FALL = 8, 6, 4, 6


def performance():
    """Every drawing, as the arguments keto() takes."""
    out = []
    for i, (rise, light, size) in enumerate(((82, 0.0, 0.45), (73, 0.26, 0.68), (64, 0.46, 0.86),
                                             (46, 0.69, 0.97), (31, 0.84, 1.0), (18, 0.94, 1.0),
                                             (8, 0.99, 1.0), (2, 1.0, 1.0))):
        out.append(dict(rise=rise, light=light, size=size, beat=i / 8))
    # a breath: the orb swells with light twice, higher the second time
    for i, (heat, breath) in enumerate(((0.1, 0), (0.45, -0.5), (0.3, -0.5), (0.7, -1), (1.0, -1),
                                        (0.8, -0.5))):
        out.append(dict(beat=i / 6, heat=heat, breath=breath, shut=i >= 4))
    for i, (opening, lift) in enumerate(((0.3, 3), (0.65, 9), (0.95, 0), (1.0, 0))):
        out.append(dict(beat=i / 4, heat=0.8, opening=opening, lift=lift, held=i < 2, shut=True))
    for i, (rise, light, size) in enumerate(((5, 0.95, 1.0), (16, 0.85, 1.0), (31, 0.72, 1.0),
                                             (46, 0.54, 0.9), (65, 0.34, 0.7), (82, 0.12, 0.42))):
        out.append(dict(rise=rise, light=light, size=size, beat=i / 6, opening=0.9, held=False,
                        shut=True))
    return out


def drawn(arguments):
    return keto(**arguments)


def flying_orb():
    """The orb by itself, in the colours it has in her hands."""
    def paint(c):
        r = 42.0
        d = np.hypot(XX - 48, YY - 48) / r
        c.over(col("gold0", STAMP), np.clip((1.0 - d) * r / 3, 0, 1))
        c.over(col("gold1", STAMP), np.clip((0.90 - d) * r / 3, 0, 1))
        c.over(col("gold2", STAMP), np.clip((0.74 - np.hypot(XX - 45, YY - 43) / r) * r / 3, 0, 1))
    return k.stamp(STAMP, 32, paint, 0.75)


def ring():
    """The light going out from the life points, to be stretched."""
    def paint(c):
        d = np.hypot(XX - 48, YY - 48)
        c.over(col("green1", STAMP), np.clip((46 - d) / 2, 0, 1) * np.clip((d - 31) / 2, 0, 1))
        c.over(col("green2", STAMP), np.clip((44 - d) / 2, 0, 1) * np.clip((d - 35) / 2, 0, 1))
        c.over(col("green3", STAMP), np.clip((42 - d) / 2, 0, 1) * np.clip((d - 38) / 2, 0, 1))
    return k.stamp(STAMP, 32, paint, 0.5)


def spark():
    """A four pointed glint."""
    names = ("green1", "green2", "green3")

    def paint(c):
        for reach, name in ((46, names[0]), (36, names[1]), (22, names[2])):
            pts = []
            for n in range(8):
                r = reach if n % 2 == 0 else reach * 0.26
                pts.append((48 + math.cos(n * TAU / 8) * r, 48 + math.sin(n * TAU / 8) * r))
            c.poly(pts, col(name, STAMP))
    return k.stamp(STAMP, 16, paint, 0.35)


def digit(n):
    """A figure of the life points gained; 10 is the plus sign."""
    strokes = STROKES[n] if n < 10 else [[(1, 7), (9, 7)], [(5, 3), (5, 11)]]

    def paint(c):
        for width, name, up in ((27, "ink", 0), (15, "green1", 0), (11, "green2", -2),
                                (5, "green3", -3)):
            for path in strokes:
                pts = [(20 + x * 5.6, 9 + y * 5.6 + up) for x, y in path]
                for p, q in zip(pts, pts[1:]):
                    d = (q[0] - p[0], q[1] - p[1])
                    m = math.hypot(*d) or 1
                    a = (-d[1] / m * width / 2, d[0] / m * width / 2)
                    c.poly([(p[0] + a[0], p[1] + a[1]), (q[0] + a[0], q[1] + a[1]),
                            (q[0] - a[0], q[1] - a[1]), (p[0] - a[0], p[1] - a[1])],
                           col(name, STAMP))
                for p in pts:
                    c.poly(k.oval(p[0], p[1], width / 2, width / 2, 14), col(name, STAMP))
    return k.stamp(STAMP, 16, paint, 0.5)


def still(path, art):
    """Her at rest beside the card's art, both eight times as large."""
    frame = keto(heat=0.1)
    im = np.array(frame.image())
    im[frame.px == 0] = (28, 24, 36)
    sheet = Image.new("RGB", (80 * 8 + 96 * 8 + 24, 96 * 8), (28, 24, 36))
    sheet.paste(Image.open(art).convert("RGB").resize((640, 640), Image.NEAREST), (0, 64))
    sheet.paste(Image.fromarray(im).resize((768, 768), Image.NEAREST), (664, 0))
    sheet.save(path)


def main():
    if "--still" in sys.argv:
        n = sys.argv.index("--still")
        still(sys.argv[n + 1], sys.argv[n + 2])
        return
    with multiprocessing.Pool() as workers:
        frames = workers.map(drawn, performance())
    scenes = {"Keto": (PAL, frames)}
    stamps = {"KetoOrb": (32, [flying_orb()]),
              "KetoRing": (32, [ring()]),
              "KetoSpark": (16, [spark()]),
              "KetoDigits": (16, [digit(n) for n in range(11)])}
    if "--sheet" in sys.argv:
        k.preview(scenes, stamps, STAMP, sys.argv[sys.argv.index("--sheet") + 1])
    k.write("keto", "gen_keto_frames.py", scenes, stamps, STAMP)


if __name__ == "__main__":
    main()
