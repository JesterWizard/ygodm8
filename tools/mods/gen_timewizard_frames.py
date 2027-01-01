#!/usr/bin/env python3
"""Draws the Time Wizard animation: the clock man of the card steps out of a
whirl of time, winds himself up, throws his staff into the air, and time runs
a thousand years for the monsters it catches.

usage: tools/mods/gen_timewizard_frames.py [--sheet out.png] [--still out.png art.png]
Writes src/mods/card_anim_timewizard_frames.c and .h.

Looked at, on the game's own 80x80 art (x, y in its pixels): he is a pocket
watch. A red ring, middle (41.5, 45), 18.5 by 17, round a dial, middle (41.5,
43), 12 across its radius; on top a gold knurled crown, 31 to 53 by 17 to 28,
and a red button in it, 37 to 47 by 7 to 17. The dial is his face: blue above,
yellow below, two white eyes at (35.5, 38.5) and (48.5, 38.5), a red nose, and
a green moustache that hangs like a clock's hands at twenty past eight. Gold
pleated sleeves and ruffles at the legs, thin red arms, big white gloves,
purple boots with the toes turned up. A cape, purple outside and blue within,
spread to points at (1, 42) and (79, 40), its collar standing up in two horns
at (26, 5) and (58, 5). In the fist on our left a blue staff with a white tip,
and on it a wheel, red round blue and gold, middle (21.5, 21), radius 5.5. He
stands in a whirl of green. READ, of the show: the wheel is a roulette that is
spun, and time then runs on by a thousand years. From memory: what the back of
the open glove looks like. Made up: the button that clicks, the hands turning.
"""
import math
import multiprocessing
import os
import sys

import numpy as np
from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fxkit as k  # noqa: E402
from figlib import TAU, Palette  # noqa: E402
from fxrender import BIG, SS, Canvas  # noqa: E402

PAL = Palette(red=[(112, 24, 40), (226, 46, 54), (255, 140, 124)],
              gold=[(136, 84, 44), (226, 176, 60), (255, 250, 140)],
              purple=[(70, 48, 134), (140, 74, 214), (232, 124, 232)],
              blue=[(70, 92, 196), (128, 156, 240)],
              white=[(150, 158, 178), (255, 255, 255)],
              green=[(24, 168, 76)])
# time: the whirl, the dials and what flies between them
STAMP = Palette(green=[(8, 72, 44), (20, 150, 76), (52, 232, 120), (184, 255, 204)],
                white=[(255, 255, 255)],
                gold=[(136, 84, 44), (226, 176, 60), (255, 250, 140)])
XX, YY = k.XX, k.YY
RIGHT, DOWN = 8, 17  # the art's corner in the frame
LIGHT = (-0.5, -0.6, 0.62)


def col(name, pal=PAL):
    return k.colour(pal, name)


def mask(points):
    im = Image.new("L", (BIG, BIG), 0)
    ImageDraw.Draw(im).polygon([(x * SS, y * SS) for x, y in points], fill=255)
    return np.asarray(im) / 255.0


def along(p, q, t):
    return p[0] + (q[0] - p[0]) * t, p[1] + (q[1] - p[1]) * t


def turned(points, pivot, degrees):
    a = math.radians(degrees)
    c, s = math.cos(a), math.sin(a)
    return [(pivot[0] + (x - pivot[0]) * c - (y - pivot[1]) * s,
             pivot[1] + (x - pivot[0]) * s + (y - pivot[1]) * c) for x, y in points]


def elbow(a, b, upper, fore, side):
    """Where the arm bends between shoulder a and wrist b."""
    dx, dy = b[0] - a[0], b[1] - a[1]
    d = min(max(math.hypot(dx, dy), 1e-3), upper + fore - 0.01)
    d = max(d, abs(upper - fore) + 0.01)
    x = (upper * upper - fore * fore + d * d) / (2 * d)
    h = math.sqrt(max(upper * upper - x * x, 0))
    n = math.hypot(dx, dy) or 1
    ux, uy = dx / n, dy / n
    return a[0] + ux * x - uy * h * side, a[1] + uy * x + ux * h * side


class Figure:
    """Paints in the art's coordinates, leaned and squashed about his feet."""

    def __init__(self, lean=0.0, squash=1.0, dx=0.0, dy=0.0):
        self.c = Canvas()
        self.lean, self.squash, self.dx, self.dy = lean, squash, dx, dy

    def at(self, x, y):
        x, y = turned([(x, y)], (41.5, 60), self.lean)[0]
        y = 75 + (y - 75) * self.squash
        x = 41.5 + (x - 41.5) * (1 + (1 - self.squash) * 0.6)
        return x + self.dx + RIGHT, y + self.dy + DOWN

    def p(self, points):
        return [self.at(*q) for q in points]

    def shape(self, points, names, light=None, smooth=True, edge=1.5, ink="ink"):
        pts = self.p(points)
        if smooth:
            pts = k.closed(pts, 6)
        if edge:
            im = Image.new("L", (BIG, BIG), 0)
            loop = [(x * SS, y * SS) for x, y in pts]
            ImageDraw.Draw(im).line(loop + loop[:2], fill=255, width=round(edge * SS),
                                    joint="curve")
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

    def ball(self, x, y, rx, ry, names, edge=1.5, lx=-0.35, ly=-0.45):
        return self.shape(k.oval(x, y, rx, ry, 16), names, self.round(x, y, rx, ry, lx, ly),
                          edge=edge)

    def round(self, x, y, rx, ry, lx=-0.35, ly=-0.45):
        x, y = self.at(x, y)
        u, v = (XX - x) / rx, (YY - y) / ry
        return np.clip(1.05 - 0.62 * np.hypot(u - lx, v - ly), 0, 1)

    def tube(self, points, width, names, edge=1.5):
        """A thin round limb along the points, lit from the upper left."""
        path = k.spline(self.p(points), 6)
        for grow, name in ((edge, "ink"), (0, names[0]), (-width * 0.3, names[1])):
            w = width + grow
            off = (0, 0) if grow >= 0 else (-width * 0.13, -width * 0.13)
            for p, q in zip(path, path[1:]):
                d = (q[0] - p[0], q[1] - p[1])
                n = math.hypot(*d) or 1
                a = (-d[1] / n * w / 2, d[0] / n * w / 2)
                self.c.poly([(p[0] + a[0] + off[0], p[1] + a[1] + off[1]),
                             (q[0] + a[0] + off[0], q[1] + a[1] + off[1]),
                             (q[0] - a[0] + off[0], q[1] - a[1] + off[1]),
                             (p[0] - a[0] + off[0], p[1] - a[1] + off[1])], col(name))
            for p in path:
                self.c.poly(k.oval(p[0] + off[0], p[1] + off[1], w / 2, w / 2, 14), col(name))
        if len(names) > 2:
            self.c.streak([(x - width * 0.22, y - width * 0.22) for x, y in path], width * 0.34,
                          col(names[2]))

    def pleats(self, a, b, wa, wb, n, bulge=1.0, shade=(0.15, 0.95, 0.25), turn=0.0):
        """Gold cloth or knurled metal from a to b, wa wide there and wb at the
        end, with n folds running along it. turn moves the folds round."""
        d = (b[0] - a[0], b[1] - a[1])
        m = math.hypot(*d) or 1
        s = (-d[1] / m, d[0] / m)
        if s[0] < 0 or (s[0] == 0 and s[1] < 0):
            s = (-s[0], -s[1])  # across, from our left to our right

        def q(u, v):  # u across -1..1, v along 0..1
            w = (wa + (wb - wa) * v) / 2
            end = bulge * math.sqrt(max(1 - u * u, 0)) * (v * 2 - 1)
            x, y = along(a, b, v)
            return x + s[0] * u * w + d[0] / m * end, y + s[1] * u * w + d[1] / m * end

        rim = [q(-1 + i / 4, 0) for i in range(9)] + [q(1 - i / 4, 1) for i in range(9)]
        whole = self.shape(rim, "gold1", smooth=False)
        for i in range(-1, n + 1):
            u0 = -1 + 2 * (i + turn % 1) / n
            u1, um = u0 + 2 / n, u0 + 0.9 / n
            if u1 <= -1 or u0 >= 1:
                continue
            u0, um, u1 = (min(max(u, -1), 1) for u in (u0, um, u1))
            mid = (u0 + u1) / 2
            lo, hi, far = shade
            lit = np.interp(mid, (-1, -0.35, 1), (0.6, hi, far))
            bright = "gold2" if lit > 0.55 else "gold1" if lit > 0.3 else "gold0"
            dark = "gold1" if lit > 0.72 else "gold0"
            for left, right, name in ((u0, um, dark), (um, u1, bright)):
                self.c.over(col(name), mask(self.p([q(left, 0), q(right, 0), q(right, 1),
                                                    q(left, 1)])) * whole)
        # the last fold turns away into the dark
        self.c.over(col("ink"), mask(self.p([q(0.93, 0), q(1, 0), q(1, 1), q(0.93, 1)])) * whole)
        return q, whole


REST = dict(
    lean=0.0, squash=1.0, dx=0.0, dy=0.0,
    fist=(17.5, 34.5), staff=20.0, left=(21.0, 24.5), bend=-1, arm=(20, 8),
    palm=(69.0, 47.0), open=0.0, right=(65.5, 21.5), rbend=-1, hang=0.0,
    lboot=(0.0, 0.0, 0.0), rboot=(0.0, 0.0, 0.0),
    lwing=(0.0, 0.0), rwing=(0.0, 0.0),  # how far its tip has moved
    button=0.0, crown=0.0, hands=(0.0, 0.0), thin=0.0, wheel=0.0, look=(0.0, 0.0), eyes=1.0, glow=0.0,
)


def cape(f, s):
    """The collar behind the crown, then the two wings."""
    sway = (s["lwing"][0] + s["rwing"][0]) * 0.06
    # the inside of the collar
    m = f.shape([(27, 11), (34, 10), (41, 9.6), (49, 10), (57, 11), (58, 30), (26, 30)], "blue0",
                smooth=False)
    for x in (31.5, 35.5, 48.5, 52.5):
        f.line([(x, 10), (x + (x - 41.5) * -0.05, 20), (x, 30)], 1.8, "purple0", within=m)
    f.line([(33.2, 11), (33.4, 20), (33, 28)], 1.5, "blue1", within=m)
    for side, x, tip, name in ((-1, 26, s["lwing"], "l"), (1, 57.5, s["rwing"], "r")):
        cx = 41.5
        ex, ey = (1.5, 42) if side < 0 else (79, 40.5)
        ex, ey = ex + tip[0], ey + tip[1]
        sx = cx + side * 19.5
        # the lining, hanging in three scallops
        hem = []
        foot = (cx + side * 17, 41 + tip[1] * 0.15)
        for i in range(10):
            t = i / 9
            x0, y0 = along((ex, ey), foot, t)
            dip = abs(math.sin(t * 3 * math.pi)) * 3.0
            hem.append((x0, y0 - dip))
        arch = (cx + side * 30 + tip[0] * 0.5, 23.5 + tip[1] * 0.45)
        m = f.shape([(sx, 15), arch] + hem, "blue0", smooth=False)
        for t, name2, w in ((0.3, "blue1", 2.6), (0.62, "blue1", 2.8), (0.46, "purple0", 2.0),
                            (0.8, "purple0", 2.2)):
            hx, hy = along((ex, ey), foot, t)
            f.line([along((sx, 18), arch, 1 - t), along((sx, 18), (hx, hy), 0.6), (hx, hy)], w,
                   name2, within=m)
        # the outside, folded over the shoulder and down to the tip
        band = [(cx + side * 17, 14.5), (cx + side * 21, 14.6),
                (cx + side * 31 + tip[0] * 0.45, 22.6 + tip[1] * 0.4),
                (ex - side * 2.2, ey - 9), (ex, ey),
                (ex - side * 7.5, ey - 6.5),
                (cx + side * 25 + tip[0] * 0.3, 28.5 + tip[1] * 0.3), (cx + side * 17, 24)]
        m = f.shape(band, "purple1", edge=1.5)
        f.line([band[7], band[6], band[5], band[4]], 4.2, "purple0", within=m)
        f.line([band[0], band[1], band[2], band[3], band[4]], 3.0, "purple2", within=m)
        # the horn of the collar
        h = [(cx + side * 12.5, 20), (cx + side * 13.2, 12), (cx + side * 13.6 + sway, 5),
             (cx + side * 16.2 + sway, 4.4), (cx + side * 18.4 + sway * 0.6, 8),
             (cx + side * 17.6, 14), (cx + side * 15, 20)]
        m = f.shape(h, "purple1")
        f.line([(cx + side * 13.8, 18), (cx + side * 14.4, 11), (cx + side * 14.8 + sway, 5)],
               2.6, "purple2", within=m)
        f.line([(cx + side * 14.6 + sway, 3.6), (cx + side * 15, 5.4), (cx + side * 15.1, 7.4)],
               2.2, "white1", within=m)


def boots(f, s):
    for side, (ox, oy, turn), pts, heel, glint in (
            (-1, s["lboot"],
             [(33, 65), (33.6, 70), (29, 73.4), (20, 74.4), (12.5, 73), (10, 69), (11.4, 64.4),
              (14, 61), (16.4, 65), (21, 64), (25, 61), (30, 62)], (31, 64),
             ((14.2, 62), (14.2, 66), (16.5, 69.4))),
            (1, s["rboot"],
             [(47, 65.5), (46.6, 71), (52, 74.4), (61, 75.4), (68, 74.6), (70.6, 70.4),
              (69.8, 65), (68.2, 61), (64.6, 65), (59.6, 65), (55, 62.4), (50, 63)], (50, 65),
             ((67.6, 62), (66.8, 66.4), (63.5, 69.6)))):
        def mv(q):
            return [(x + ox, y + oy) for x, y in turned(q, heel, turn)]
        cx = -side * 2 + sum(x for x, _ in pts) / len(pts)
        hx, hy = mv([(cx, 67)])[0]
        m = f.shape(mv(pts), ("purple0", "purple0", "purple1", "purple1", "purple2"),
                    f.round(hx, hy, 14, 8.5, 0.5 * side, -0.35))
        f.line(mv(glint), 4.0, "purple2", within=m)
        f.line(mv([(glint[0][0], 60.5), glint[0], (glint[0][0], 64.6)]), 2.6, "white1", within=m)
        f.line(mv([(pts[0][0], 71.5), (cx, 74), (pts[4][0], 73)]), 2.4, "purple0", within=m)
        # the ruffle, where the leg goes into it
        top = (30.6, 55.6) if side < 0 else (50.6, 57.0)
        foot = mv([(23.4, 65.0) if side < 0 else (54.0, 66.0)])[0]
        d = math.hypot(foot[0] - top[0], foot[1] - top[1]) or 1
        a = along(foot, top, min(8.5 / d, 1))
        f.tube([along(foot, top, 0.3), (top[0], top[1] - 4)], 5, ("red0", "red1"))
        f.pleats(a, foot, 14, 16.5, 5, 1.2)


def sleeve(f, s, side):
    a = (31.5, 27.0) if side < 0 else (51.5, 27.0)
    b = s["left"] if side < 0 else s["right"]
    f.pleats(a, b, 8.5, 12, 4, 1.4, shade=(0.15, 0.95, 0.35))
    # its dark mouth, toward the arm
    d = (b[0] - a[0], b[1] - a[1])
    turn = math.degrees(math.atan2(d[1], d[0]))
    f.shape(turned(k.oval(b[0], b[1], 2.7, 5.6, 16), b, turn), "gold1", edge=1.2)
    f.shape(turned(k.oval(b[0], b[1], 1.5, 4.2, 16), b, turn), "red0", edge=0)
    return b


def body(f, s):
    """The red case, lit as the solid ring it is, and the face in it."""
    f.shape(k.oval(41.5, 45, 18.6, 17.2, 32), "red0", edge=1.7)
    x, y = f.at(41.5, 45)
    ix, iy = f.at(41.5, 43)
    sq = f.squash
    u, v = (XX - x) / 18.6, (YY - y) / (17.2 * sq)
    out = np.hypot(u, v)
    iu, iv = (XX - ix) / 12.2, (YY - iy) / (11.6 * sq)
    inner = np.hypot(iu, iv)
    # across the ring's thickness, -1 inside to 1 outside
    w = np.clip((inner - 1) / np.maximum((inner - 1) + (1 - out) * 1.45, 1e-6), 0, 1) * 2 - 1
    ang = np.arctan2(v, u)
    nz = np.sqrt(np.clip(1 - w * w, 0, 1))
    lit = LIGHT[0] * w * np.cos(ang) + LIGHT[1] * w * np.sin(ang) + LIGHT[2] * nz
    # and the whole case is darker away from the light
    lit = 0.30 + 0.52 * lit - 0.26 * (u * 0.6 + v * 0.7)
    ring = (out <= 1) & (inner > 1)
    f.c.over(k.ramp(PAL, ("red0", "red0", "red1", "red1", "red1", "red2", "red2"), lit), ring * 1.0)
    f.c.over(col("ink"), np.clip(1.5 - np.abs(inner - 1) * 11, 0, 1) * (out <= 1))
    dial(f, s)


def dial(f, s):
    inside = mask(f.p(k.oval(41.5, 43, 11.5, 10.9, 32)))
    f.c.over(col("blue0"), inside)
    f.c.over(col("blue1"), inside * mask(f.p(k.closed([(30, 42), (31, 36), (36, 32), (41, 31.5),
                                                       (36, 35), (33.4, 40), (33, 46)]))))
    f.c.over(col("purple0"), inside * mask(f.p(k.closed([(49, 32), (54, 38), (54, 48), (51, 46),
                                                         (52, 40)]))))
    low = [(29, 45.4), (33, 45.6), (37, 46.8), (41.5, 44.2), (46, 46.8), (50, 45.8), (54, 46),
           (54, 56), (29, 56)]
    f.c.over(col("gold2"), inside * mask(f.p(low)))
    f.c.over(col("gold1"), inside * mask(f.p(k.closed([(47, 55), (52, 50), (54, 46), (54, 56),
                                                       (40, 57), (34, 53.6), (41, 53.2)]))))
    # the moustache: the two hands of the clock, from the nose
    nose = (41.5, 44.0)
    for turn, size, wide in ((s["hands"][0], 8.6, 3.0), (s["hands"][1], 8.0, 3.0)):
        a = math.radians(turn)
        rest = math.radians(143 if size > 8.3 else 35)
        size, wide = size + s["thin"] * (1.6 if size > 8.3 else -1), wide - s["thin"] * 0.4
        dx, dy = math.cos(a + rest), math.sin(a + rest)
        q = lambda r, n: (nose[0] + dx * r - dy * n, nose[1] + dy * r + dx * n)  # noqa: E731
        f.shape([q(0.6, -1.0), q(size * 0.55, -wide / 2), q(size, 0), q(size * 0.55, wide / 2),
                 q(0.6, 1.0)], "green0", smooth=False, edge=1.0)
    # wide eyes, in front of the hands when these go round
    for side, x in ((-1, 35.4), (1, 48.0)):
        y = 38.6
        if s["eyes"] < 0.3:
            f.line([(x - 4, y + 0.4), (x, y - 1.4), (x + 4, y + 0.4)], 2.4, "ink", within=inside)
            continue
        rx, ry = 3.9, 3.6 * s["eyes"]
        f.shape(k.oval(x, y, rx, ry, 18), "white1", edge=1.0, ink="purple0")
        gx, gy = x + 0.3 - side * 0.3 + s["look"][0], y + 0.1 + s["look"][1]
        f.c.poly(f.p(k.oval(gx, gy, 2.3, min(2.5, ry), 14)), col("blue0"))
        f.c.poly(f.p(k.oval(gx, gy, 1.25, min(1.5, ry), 12)), col("ink"))
    f.ball(nose[0], nose[1], 1.9, 1.7, ("red1", "red1", "red2"), edge=0.8)


def crown(f, s):
    """The winding crown, and the button in it."""
    up = s["button"]
    pts = [(36.6, 19), (36.6, 9 - up), (38.5, 7.4 - up), (42, 7 - up), (45.5, 7.4 - up),
           (47.4, 9 - up), (47.4, 19)]
    m = f.shape(pts, "red1", smooth=False)
    f.line([(39.3, 6 - up), (39.3, 13 - up), (39.3, 20)], 3.4, "red2", within=m)
    f.line([(39.1, 8.4 - up), (39.1, 10.4 - up), (39.1, 12.6 - up)], 2.0, "white1", within=m)
    f.line([(46.4, 6 - up), (46.4, 13 - up), (46.4, 21)], 3.0, "red0", within=m)
    f.line([(37, 8.8 - up), (42, 9.6 - up), (47, 8.8 - up)], 1.3, "red0", within=m)
    for x in (39.2, 44.4):
        f.c.poly(f.p(k.oval(x, 12.4 - up, 0.7, 0.7, 8)), col("red0"))
    f.pleats((41.8, 17.4), (41.8, 28.4), 21.5, 22.5, 9, 1.2, turn=s["crown"],
             shade=(0.1, 1.0, 0.1))


def fist(f, x, y):
    """A round white glove closed on the staff, three knuckles to us."""
    m = f.ball(x, y, 6.2, 6.0, ("white0", "white1", "white1", "white1"), lx=-0.3, ly=-0.35)
    for i in range(3):
        f.line([(x - 0.5, y - 3.4 + i * 3.2), (x + 2.6, y - 3.0 + i * 3.2),
                (x + 6.2, y - 2.2 + i * 3.1)], 1.5, "white0", within=m)
    f.line([(x - 4, y + 3.4), (x, y + 5.4), (x + 5, y + 4)], 2.0, "white0", within=m)


def staff(f, s):
    x, y = s["fist"]
    a = math.radians(s["staff"])
    ux, uy = math.sin(a), -math.cos(a)

    def q(r, n=0.0):  # r toward the wheel
        return x + ux * r - uy * n, y + uy * r + ux * n

    f.tube([q(13), q(0), q(-18)], 2.4, ("blue0", "blue1"))
    f.shape([q(-15, -2), q(-17.5, -2), q(-17.5, 2), q(-15, 2)], "gold1", smooth=False, edge=1.1)
    f.shape([q(-17.5, -1.6), q(-23, -0.7), q(-23, 0.7), q(-17.5, 1.6)], "white1", smooth=False,
            edge=1.1)
    wheel(f, *q(13.6), s)
    return q


def wheel(f, x, y, s):
    """The roulette: a red rim, and in it fields of blue and gold."""
    f.ball(x, y, 6.6, 6.6, ("red0", "red1", "red1", "red2"))
    spin = s["wheel"]
    for i in range(6):
        a0, a1 = (spin + i * 60) * math.pi / 180, (spin + i * 60 + 60) * math.pi / 180
        pts = [(x, y)] + [(x + math.cos(a0 + (a1 - a0) * j / 5) * 4.7,
                           y + math.sin(a0 + (a1 - a0) * j / 5) * 4.7) for j in range(6)]
        name = ("blue0", "gold2")[i % 2]
        if s["glow"] > 0.5:
            name = ("blue1", "white1")[i % 2]
        f.c.poly(f.p(pts), col(name))
    f.ball(x, y, 1.7, 1.7, ("red1", "red1", "red2"), edge=0.7)


def palm(f, s, wrist):
    """The open glove: hanging at rest, spread as he works."""
    x, y = s["palm"]
    turn = s["hang"]
    wide = s["open"]

    def mv(q):
        return [(x + a, y + b) for a, b in turned(q, (0, 0), turn)]

    for a, n in ((-24 - 18 * wide, 7.8), (-3 - 2 * wide, 9.2), (19 + 14 * wide, 8.4)):
        t = math.radians(a)
        f.tube(mv([(math.sin(t) * r, math.cos(t) * r) for r in (1, n * 0.55, n)]), 4.6,
               ("white0", "white1"), edge=1.3)
    t = [(4.0, -2.6), (6.0 + 1.6 * wide, -0.6 - wide), (6.0 + 3.2 * wide, 2.6 - 2.6 * wide)]
    f.tube(mv(t), 3.8, ("white0", "white1"), edge=1.3)
    hx, hy = mv([(0.2, -1.2)])[0]
    f.ball(hx, hy, 6.0, 5.6, ("white0", "white0", "white0", "white1", "white1"), edge=1.3,
               lx=-0.2 + 0.2 * wide, ly=0.5 - wide)
    f.shape(k.oval(wrist[0], wrist[1], 3.5, 2.5, 14), "white1", edge=1.2)


def wizard(**pose):
    s = dict(REST, **pose)
    f = Figure(s["lean"], s["squash"], s["dx"], s["dy"])
    cape(f, s)
    boots(f, s)
    crown(f, s)
    rs = sleeve(f, s, 1)
    ls = sleeve(f, s, -1)
    body(f, s)

    # the arm with the open hand
    d = math.radians(s["hang"])
    px, py = s["palm"]
    wrist = (px + math.sin(d) * 6.8 - 2.2 * math.cos(d), py - math.cos(d) * 6.8 - 2.2 * math.sin(d))
    start = along((51.5, 27), rs, 0.94)
    e = elbow(start, wrist, 11, 10, s["rbend"])
    f.tube([start, e, wrist], 3.4, ("red0", "red1", "red2"))
    palm(f, s, wrist)
    # and the one with the staff: its elbow hangs below the fist
    x, y = s["fist"]
    start = along((31.5, 27), ls, 0.94)
    hold = (x + 0.6, y + 3)
    e = elbow(start, hold, *s["arm"], s["bend"])
    f.tube([start, e, hold], 3.8, ("red0", "red1", "red2"))
    staff(f, s)
    fist(f, x, y)
    frame = f.c.frame(PAL, 0.45)
    tidy(frame)
    return frame


def tidy(frame):
    """Where two colours average to a third one, a dot of it stands alone: it
    takes the colour most of its neighbours have."""
    family = np.zeros(16, int)
    for n, ramp in enumerate(PAL.ramps.values()):
        family[ramp] = n + 2
    family[1] = 1
    for _ in range(2):
        px = np.pad(frame.px, 1)
        for y in range(1, px.shape[0] - 1):
            for x in range(1, px.shape[1] - 1):
                own = px[y, x]
                if own == 0:
                    continue
                around = [int(v) for v in px[y - 1:y + 2, x - 1:x + 2].flat]
                around.pop(4)
                if own == 1 and 0 in around:
                    continue
                if sum(family[v] == family[own] for v in around) < (1 if own == 1 else 2):
                    near = [v for v in around if v]
                    if near:
                        frame.px[y - 1, x - 1] = max(sorted(set(near)), key=near.count)


# The drawings, in groups the script knows by their first number.
LEAP, LAND, WIND, WHIRR, BREATH, THROW, RUN, DONE, BACK, SHRUG = 0, 3, 6, 9, 12, 13, 15, 21, 23, 25

UP = dict(left=(23.5, 19.0), bend=-1, arm=(9, 9), right=(62.5, 18.5), rbend=-1, hang=205.0,
          open=1.0)


def performance():
    """Every drawing, as what differs from how he stands on the card."""
    low = dict(arm=(17, 8), look=(-1.0, 0.4))
    out = [
        # up out of the whirl, knees to his body, the cape behind
        dict(lean=-10, fist=(18, 35), staff=34, palm=(66, 41), hang=-20, lboot=(6, -7, 18),
             rboot=(-5, -8, -16), lwing=(10, 9), rwing=(-10, 9), look=(0, -1)),
        dict(lean=-4, dy=-3, fist=(13, 27), staff=14, arm=(10, 8), palm=(74, 36), hang=-60, open=0.7,
             lboot=(3, 1, -14), rboot=(-3, 0, 14), lwing=(4, 6), rwing=(-4, 6), look=(0, -1)),
        dict(lean=3, fist=(11, 26), staff=2, arm=(10, 8), palm=(74.5, 34), hang=-85, open=1,
             lboot=(-1, -3, 10), rboot=(1, -3, -10), lwing=(2, -13), rwing=(-2, -13), look=(0, 1)),
        # he lands, gives, and comes up
        dict(squash=0.84, fist=(14, 38), staff=12, palm=(70.5, 41), hang=-40, open=1, lwing=(0, -19),
             rwing=(0, -19), look=(0, 1), eyes=0.75),
        dict(squash=1.04, fist=(17, 33), staff=24, palm=(70, 46), hang=-12, open=0.4,
             lwing=(0, -5), rwing=(0, -5)),
        dict(lwing=(0, 2), rwing=(0, 2)),
        # down with the staff, the wheel beginning to turn; he watches it
        dict(low, lean=-3, squash=0.97, fist=(15.5, 37), staff=10, palm=(68, 45), hang=10,
             wheel=14, button=1, lwing=(2, 2), rwing=(-1, 2), crown=0.3, hands=(8, 4)),
        dict(low, lean=-6, squash=0.92, fist=(13.5, 42), staff=-2, palm=(66, 42), hang=24,
             wheel=44, button=2, lwing=(5, 3), rwing=(-2, 3), crown=0.7, hands=(40, 16)),
        dict(low, lean=-8, squash=0.87, fist=(12.5, 46), staff=-10, palm=(64.5, 40), hang=34,
             wheel=100, button=3, lwing=(7, 3), rwing=(-2, 2), crown=1.2, hands=(100, 36)),
    ]
    for i in range(3):  # wound up tight, all of it whirring
        out.append(dict(low, lean=-8 + (i == 1), squash=(0.85, 0.86, 0.84)[i],
                        fist=(12.5 + (i == 2) * 0.8, 47), staff=-12 + i, palm=(64, 39.5), hang=38,
                        wheel=100 + 40 * (i + 1), button=4, lwing=(8, 3 - i), rwing=(-2, 2 - i),
                        crown=1.2 + 0.35 * i, thin=1, hands=(100 + 120 * (i + 1), 36 + 40 * (i + 1))))
    # the breath: all of it stops, at twelve
    out.append(dict(low, lean=-9, squash=0.82, fist=(12, 48), staff=-15, palm=(63.5, 39), hang=42,
                    wheel=0, button=5, lwing=(9, 1), rwing=(-2, 1), thin=1, hands=(127, 235), eyes=1.14,
                    look=(0, 0), glow=1))
    # the throw
    out.append(dict(UP, lean=-2, squash=1.03, fist=(11, 22), staff=-4, arm=(9, 9), palm=(74, 30),
                    hang=230, wheel=30, button=2, left=(20, 21), lwing=(3, 7), rwing=(-3, 7),
                    thin=1, hands=(150, 250), look=(-0.6, -1), glow=1, lboot=(1, 0, 6),
                    rboot=(-1, 0, -6)))
    out.append(dict(UP, lean=5, squash=1.02, fist=(15, 7.5), staff=14, palm=(73.5, 19), wheel=60,
                    thin=1, hands=(200, 270), lwing=(-1, -6), rwing=(1, -6), look=(-0.8, -1), eyes=1.1,
                    glow=1, button=-1, lboot=(1, 0, 9), rboot=(-1, 0, -9)))
    for i in range(6):  # time runs: the cape streams up, the hands whirl
        a = i * TAU / 6
        out.append(dict(UP, lean=3 + math.sin(a), squash=1.0 + 0.012 * math.cos(a),
                        fist=(15 + 0.6 * math.cos(a), 7.6), staff=12 + 3 * math.sin(a),
                        palm=(73, 20 + math.sin(a)), hang=203 + 5 * math.cos(a),
                        wheel=60 + 40 * (i + 1), crown=0.33 * i, glow=i % 2,
                        thin=1, hands=(200 + 120 * (i + 1), 270 + 60 * (i + 1)),
                        lwing=(-1 + math.cos(a), -11 + 3.5 * math.sin(a)),
                        rwing=(1 + math.cos(a), -11 - 3.5 * math.sin(a)),
                        look=(0.8 * math.sin(a), 1), lboot=(1, 0, 6), rboot=(-1, 0, -6)))
    out += [
        # it is done: down with the staff, a bow
        dict(lean=1, fist=(13, 24), staff=4, left=(20.5, 21), arm=(10, 9), bend=1, palm=(75, 38),
             hang=-50, open=0.6, wheel=24, hands=(30, 20), lwing=(1, -4), rwing=(-1, -4),
             look=(0, 0.6)),
        dict(lean=5, squash=0.94, fist=(17, 35), staff=24, palm=(66, 46), hang=16, eyes=0.0,
             lwing=(1, 3), rwing=(-1, 3), wheel=6),
        # and back into the whirl, feet first, the cape over him
        dict(squash=1.03, lean=-5, fist=(13, 22), staff=8, arm=(9, 9), bend=1, left=(21, 21),
             palm=(73, 33), hang=-95, open=0.6, lboot=(4, -2, -10), rboot=(-4, -2, 10),
             lwing=(5, -16), rwing=(-5, -16), look=(0, 1)),
        dict(dy=-3, lean=-8, fist=(17, 20), staff=14, arm=(9, 8), bend=1, left=(23, 20),
             palm=(68, 31), hang=-110, open=0.3, lboot=(7, 0, -16), rboot=(-7, 0, 16),
             lwing=(12, -15), rwing=(-12, -15), look=(0, 1)),
        # nobody there to grow old: he shrugs
        dict(lean=-4, squash=0.98, fist=(13, 31), staff=-6, left=(20.5, 21), arm=(13, 8),
             palm=(75, 33), hang=250, open=1.0, right=(64, 18), rbend=-1, look=(1.3, -1.1),
             hands=(-34, 34), lwing=(0, -2), rwing=(0, -2)),
    ]
    return out


def drawn(arguments):
    return wizard(**arguments)


# ---- time ---------------------------------------------------------------------

DIALS = 12  # drawings of the dial, a third of a turn: then it looks the same


def face(n):
    """The dial that opens under what time has hold of, lying on the board: the
    card's whirl of green with a clock's twelve strokes."""
    y, x = (np.indices((32 * 8, 64 * 8)) + 0.5) / 8
    x, y = (x - 32) / 20.5, (y - 16) / 10
    d = np.hypot(x, y)
    a = np.arctan2(y, x) - n * TAU / 3 / DIALS
    rgb = np.zeros(x.shape + (3,))

    def over(colour, alpha):
        alpha = np.clip(alpha, 0, 1)[..., None]
        rgb[:] = colour * alpha + rgb * (1 - alpha)

    # three arms winding in, as the green behind him does
    arm = np.cos(3 * (a - d * 3.4))
    heat = np.clip(arm * 1.5, 0, 1) * np.clip((0.87 - d) * 7, 0, 1)
    over(k.ramp(STAMP, ("green0", "green1", "green2"), heat), np.ones(x.shape))
    over(col("green2", STAMP), np.clip((d - 0.83) * 20, 0, 1))
    u = (a / TAU * 12 + 0.5) % 1 - 0.5
    which = np.floor(a / TAU * 12 + 0.5) % 3 == 0
    wide = np.abs(u) * TAU / 12 * d
    over(col("green3", STAMP), (wide < 0.06) * (d > 0.72) * ~which)
    over(col("white0", STAMP), (wide < 0.085) * (d > 0.60) * which)
    small = rgb.reshape(32, 8, 64, 8, 3).mean((1, 3))
    cover = (d <= 1).reshape(32, 8, 64, 8).mean((1, 3))
    colours = np.array(STAMP.colours[2:7], float)  # greens and white alone
    near = ((small[..., None, :] - colours) ** 2).sum(-1).argmin(-1) + 2
    return np.where(cover >= 0.5, near, 0).astype(np.uint8)


def pointer():
    """A clock's hand from the middle outward, in the upper half of its square."""
    def paint(c):
        c.poly([(44, 19), (76, 13), (95, 24), (76, 35), (44, 29)], col("ink", STAMP))
        c.poly([(44, 21), (75, 18), (92, 24), (75, 30), (44, 27)], col("gold1", STAMP))
        c.poly([(46, 22), (75, 20), (88, 24), (46, 25)], col("gold2", STAMP))
    return k.stamp(STAMP, 32, paint, 0.5)


def mote():
    """A curl of time on its way from the wheel to a card."""
    def paint(c):
        x, y = XX - 48, YY - 48
        d, a = np.hypot(x, y), np.arctan2(y, x)
        arm = np.cos(2 * (a - d * 0.09))
        c.over(k.ramp(STAMP, ("green1", "green2", "green3"), 0.5 + 0.5 * arm),
               np.clip((44 - d) / 3, 0, 1) * np.clip((arm + 1.2 - d / 60) * 2, 0, 1))
        c.over(col("white0", STAMP), np.clip((17 - d) / 3, 0, 1))
    return k.stamp(STAMP, 16, paint, 0.4)


def glint():
    def paint(c):
        for reach, name in ((47, "green2"), (34, "green3"), (20, "white0")):
            c.poly([(48 + math.cos(n * TAU / 8) * (reach if n % 2 == 0 else reach * 0.26),
                     48 + math.sin(n * TAU / 8) * (reach if n % 2 == 0 else reach * 0.26))
                    for n in range(8)], col(name, STAMP))
    return k.stamp(STAMP, 16, paint, 0.35)


def still(path, art):
    frame = wizard()
    im = np.array(frame.image())
    im[frame.px == 0] = (18, 46, 36)
    sheet = Image.new("RGB", (80 * 8 + 96 * 8 + 24, 96 * 8), (18, 46, 36))
    sheet.paste(Image.open(art).convert("RGB").resize((640, 640), Image.NEAREST), (0, 128))
    sheet.paste(Image.fromarray(im).resize((768, 768), Image.NEAREST), (664, 0))
    sheet.save(path)


def main():
    if "--still" in sys.argv:
        n = sys.argv.index("--still")
        still(sys.argv[n + 1], sys.argv[n + 2])
        return
    with multiprocessing.Pool() as workers:
        frames = workers.map(drawn, performance())
    for n, frame in enumerate(frames):
        rim = (frame.px[0], frame.px[-1], frame.px[:, 0], frame.px[:, -1])
        if any(np.count_nonzero(r) for r in rim):
            print("drawing %d touches the edge" % n, [np.count_nonzero(r) for r in rim])
    scenes = {"Wizard": (PAL, frames)}
    stamps = {"WizardHand": (32, [pointer()]), "WizardMote": (16, [mote()]),
              "WizardGlint": (16, [glint()])}
    dials = [face(n) for n in range(DIALS)]
    if "--sheet" in sys.argv:
        sheet = Image.new("RGB", (7 * 292, 5 * 292), (18, 46, 36))
        for n, frame in enumerate(frames):
            im = np.array(frame.image())
            im[frame.px == 0] = (18, 46, 36)
            sheet.paste(Image.fromarray(im).resize((288, 288), Image.NEAREST),
                        (n % 7 * 292, n // 7 * 292))
        x = 0
        for size, pics in stamps.values():
            im = np.array(STAMP.colours, np.uint8)[pics[0]]
            im[pics[0] == 0] = (18, 46, 36)
            sheet.paste(Image.fromarray(im).resize((size * 8, size * 8), Image.NEAREST),
                        (x, 4 * 292))
            x += size * 8 + 8
        for px in dials[:3]:
            im = np.array(STAMP.colours, np.uint8)[px]
            im[px == 0] = (18, 46, 36)
            sheet.paste(Image.fromarray(im).resize((448, 224), Image.NEAREST), (x, 4 * 292))
            x += 456
        sheet.save(sys.argv[sys.argv.index("--sheet") + 1])
    k.write("timewizard", "gen_timewizard_frames.py", scenes, stamps, STAMP)
    # the dials lie flat, 64 by 32 in two halves, and aren't compressed: one goes up every
    # other frame
    data = b"".join(k.tiles(px[:, x:x + 32]) for px in dials for x in (0, 32))
    with open("src/mods/card_anim_timewizard_frames.c", "a") as f:
        f.write("\n/* %d drawings, each a left and a right half of 4 by 4 tiles */\n"
                "const u8 gWizardDials[] __attribute__((aligned(4))) = {\n" % DIALS)
        for i in range(0, len(data), 16):
            f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
        f.write("};\n")
    path = "src/mods/card_anim_timewizard_frames.h"
    with open(path) as f:
        text = f.read()
    with open(path, "w") as f:
        f.write(text.replace("\n\n#endif", "\n#define WIZARD_DIALS %d\n"
                             "extern const u8 gWizardDials[];\n\n#endif" % DIALS))


if __name__ == "__main__":
    main()
