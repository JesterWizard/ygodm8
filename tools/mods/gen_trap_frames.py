#!/usr/bin/env python3
"""Draws the six traps that spring on an attacker, each as its card's art doing
what it does, in the shared soft style, and the scraps they leave.

usage: tools/mods/gen_trap_frames.py [--sheet out.png]
Writes src/mods/card_anim_trap_frames.c and .h.
"""
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fxkit as k  # noqa: E402
from fxkit import TAU, XX, YY, Canvas, Churn, Palette  # noqa: E402

EDGE = (np.clip((95 - YY) / 6, 0, 1) * np.clip((XX - 1) / 6, 0, 1)
        * np.clip((95 - XX) / 6, 0, 1) * np.clip((YY - 1) / 5, 0, 1))


def field(c, pal, names, ch, heat, ragged=0.34, floor=0.14, alpha=1.0, soft=0.08):
    """A torn field of colour: liquid, cloud or light."""
    heat = np.clip(heat + (ragged * ch.coarse + 0.18 * ch.fine) * np.clip(heat * 3, 0, 1), 0, 1)
    k.paint(c, pal, names, heat * EDGE ** 0.6, floor, soft, alpha)


# ---- House of Adhesive Tape -------------------------------------------------
# The house sits in the top of the box; its tape lashes down to the card at
# DOOR_Y + 36 and reels it in (card_anim_trap.c moves the card with it).

DOOR = (48, 46)
CATCH = (48, 80)


def adhesive(i):
    pal = Palette(wall=[(132, 116, 96), (214, 204, 176), (250, 246, 228)],
                  roof=[(96, 26, 20), (188, 66, 38), (236, 122, 66)],
                  grass=[(30, 86, 34), (86, 164, 46), (162, 214, 70)],
                  tape=[(170, 116, 10), (244, 196, 28), (255, 240, 130)],
                  blue=[(24, 58, 128), (60, 134, 224)])
    c = Canvas()
    wob = math.sin(i * TAU / 3)
    k.part(c, pal, [(12, 60), (24, 48), (48, 45), (74, 49), (86, 60), (66, 63), (30, 63)],
           "grass1", 1.3)
    k.line(c, pal, [(18, 57), (34, 50), (56, 49)], 3, "grass2")
    k.line(c, pal, [(44, 61), (64, 60), (80, 58)], 3.4, "grass0")
    # walls, chimney and roof
    k.part(c, pal, [(58, 6), (66, 5), (66, 20), (58, 18)], "wall1", 1, False)
    k.part(c, pal, k.oval(62, 6, 4.4, 2.2), "wall2")
    k.part(c, pal, [(25, 26), (71, 26), (71, 52), (25, 52)], "wall2", 1.2, False)
    k.poly(c, pal, [(61, 27), (70, 27), (70, 51), (61, 51)], "wall1")
    k.part(c, pal, [(17, 31), (38, 7), (58, 9), (78, 31), (64, 29), (48, 18), (32, 29)], "roof1",
           1.2, False)
    for row, y in enumerate((14, 19, 24)):
        for x in range(28 + row % 2 * 3, 72, 7):
            if (x - 48) ** 2 / 4 > 2 * (y - 8) ** 2 + 20 or y < 17:
                k.line(c, pal, [(x - 3, y), (x, y + 2.6), (x + 3, y)], 1.3,
                       "roof2" if (x + y) % 2 else "roof0")
    k.line(c, pal, [(38, 8), (48, 7.5), (58, 10)], 2.4, "roof2")
    # the window and door, something blue and sticky inside both
    shut = i >= 8
    k.part(c, pal, k.oval(33, 36, 5, 5.4), "ink")
    k.part(c, pal, [(40, 52), (40, 40), (44, 35), (48, 34), (52, 35), (56, 40), (56, 52)], "ink",
           1, False)
    if not shut:
        for x, y, r in ((33, 36, 3.2), (45, 41, 3.6), (52, 45, 3)):
            yy = y + wob * (1 if x != 45 else -1.2)
            k.poly(c, pal, k.oval(x, yy, r, r * 0.8), "blue1")
            k.line(c, pal, [(x - r, yy + 1), (x, yy + r + 2), (x + 1, yy + r + 4)], 1.8, "blue0")
            for ex in (-1.2, 1.2):
                k.poly(c, pal, k.oval(x + ex, yy - 0.6, 0.7, 0.8), "wall2")
    else:
        k.part(c, pal, [(41, 52), (41, 40), (45, 36), (51, 36), (55, 40), (55, 52)], "roof0", 0.5,
               False)
        for x in (45, 51):
            k.line(c, pal, [(x, 37), (x, 51)], 1.1, "ink")
        k.poly(c, pal, k.oval(52, 45, 1.4, 1.4), "tape1")

    def strand(points, w):
        pts = k.spline(points)
        k.line(c, pal, pts, w + 2.4, "ink")
        k.line(c, pal, pts, w, "tape1")
        k.line(c, pal, [(x - w * 0.18, y - 0.6) for x, y in pts], w * 0.34, "tape2")

    def glob(x, y, r):
        k.part(c, pal, k.oval(x, y, r, r * 0.82), "tape1", 1)
        k.poly(c, pal, k.oval(x - r * 0.3, y - r * 0.3, r * 0.4, r * 0.3), "tape2")

    sway = wob * 3
    if i < 3:  # lolling out of the door
        strand([(44, 52), (48, 50), (50 + sway, 62), (60 + sway, 70), (54 + sway * 2, 76)], 11)
        glob(54 + sway * 2, 76, 7)
    elif i == 3:  # flung up
        strand([(46, 50), (66, 54), (80, 44), (86, 28)], 8)
        glob(86, 28, 8)
    elif i == 4:  # whipping down
        strand([(46, 50), (74, 56), (82, 74), (62, 85)], 8)
        glob(62, 85, 9)
    elif i in (5, 6, 7):  # caught, and reeled in
        tip = CATCH[1] - (i - 5) * 16
        for side in (-1, 1):
            strand([(48 + side * 4, 50), (48 + side * (13 - (i - 5) * 3) + wob, (tip + 50) / 2),
                    (48 + side * (17 - (i - 5) * 4), tip), (48 - side * 4, tip + 9)], 6.5)
        glob(48, tip + 9, 6)
    else:  # slammed, an end left hanging
        strand([(46, 51), (45, 57), (49 + sway * 0.4, 63)], 5)
        for x, y in ((20, 50), (76, 49), (30, 58), (68, 58)):
            k.line(c, pal, [(x, y), (x + (x - 48) * 0.22, y - 6 - (i - 8) * 5)], 3.4, "wall2")
    return c.frame(pal)


# ---- Eatgaboon --------------------------------------------------------------

def eatgaboon(i):
    """0-3 gaping, its tongues writhing; 4 closing; 5 shut; 6, 7 chewing."""
    pal = Palette(hide=[(96, 36, 10), (194, 90, 24), (240, 148, 48)],
                  tooth=[(150, 138, 150), (244, 240, 236)],
                  tongue=[(104, 10, 30), (196, 34, 46), (240, 94, 82)],
                  mouth=[(34, 6, 22), (70, 12, 34)],
                  eye=[(120, 200, 60)])
    c = Canvas()
    gap = [25, 27, 26, 28, 13, 0, 4, 1][i]
    phase = i * TAU / 4
    if gap > 8:
        for side, y in ((-1, 48 - gap), (1, 48 + gap)):
            for n, x in enumerate((24, 40, 56, 72)):
                sway = math.sin(phase + n * 1.9 + side) * 5
                end = 48 - (48 - y) * (0.42 + 0.12 * math.sin(phase + n * 2.6))
                pts = k.spline([(x, y), (x + sway, (y + end) / 2),
                                (x - sway * 0.6 + (48 - x) * 0.14, end)])
                if n in (0, 3):
                    pts = k.spline([(x, y), (x + (x - 48) * 0.5 + sway, (y + 48) / 2),
                                    (x + (x - 48) * 0.32, 48 + side * 4 + sway)])
                k.line(c, pal, pts, 9, "ink")
                k.line(c, pal, pts, 7, "tongue1")
                k.line(c, pal, [(a - 1, b - 1) for a, b in pts], 2.2, "tongue2")

    for side in (-1, 1):
        edge = 48 + side * gap  # where this jaw's lip is
        back = edge + side * 17

        def y(t):
            return t

        lip = [(8 + 80 * t / 10, edge - side * 7 * ((t / 5 - 1) ** 2 - 0.35)) for t in range(11)]
        top = [(84, back - side * 8), (66, back), (48, back + side * 2), (30, back),
               (12, back - side * 8)]
        outline = lip + [(91, edge + side * 6)] + top + [(5, edge + side * 6)]
        k.part(c, pal, outline, "hide1", 1.6, False)
        k.line(c, pal, [(12, back - side * 8), (30, back - side * 2), (48, back),
                        (66, back - side * 2), (84, back - side * 8)], 5, "hide2" if side < 0
               else "hide0")
        for n in range(6):
            x = 15 + n * 13.2
            k.poly(c, pal, k.oval(x, back - side * 7 + side * abs(n - 2.5), 3.4, 2.6), "hide0")
        k.line(c, pal, lip, 5.6, "mouth1")
        for n in range(1, 10):
            x, ly = lip[n]
            long = 11 if n % 2 else 8
            k.poly(c, pal, [(x - 4.4, ly + side * 1), (x, ly - side * (long + 1.4)),
                            (x + 4.4, ly + side * 1)], "ink")
            k.poly(c, pal, [(x - 3.2, ly + side * 0.6), (x, ly - side * long),
                            (x + 3.2, ly + side * 0.6)], "tooth1")
            k.poly(c, pal, [(x + 0.4, ly), (x, ly - side * long), (x + 3, ly)], "tooth0")
    if gap <= 8:
        for x in (24, 72):
            k.part(c, pal, k.oval(x, 48 - gap - 13, 5, 3.6), "eye0")
            k.line(c, pal, [(x, 48 - gap - 16), (x, 48 - gap - 10)], 1.6, "ink")
    return c.frame(pal)


# ---- Invisible Wire ---------------------------------------------------------

WIRES = (((2, 14), (94, 66)), ((0, 58), (96, 30)), ((20, 2), (70, 94)), ((92, 8), (14, 88)),
         ((4, 82), (90, 46)), ((48, 0), (34, 96)))


def wire(i):
    """0, 1 shooting across; 2-4 humming; 5 cinched; 6 the cut; 7 snapped."""
    pal = Palette(web=[(12, 46, 56), (28, 88, 98)],
                  wire=[(120, 30, 40), (224, 92, 92), (250, 214, 210), (255, 255, 255)],
                  cut=[(170, 232, 240)])
    c = Canvas()
    jit = math.sin(i * 2.4)
    if 2 <= i <= 5:
        for a in range(10):
            t = a * TAU / 10 + 0.3
            k.line(c, pal, [(48, 48), (48 + math.cos(t) * 46, 48 + math.sin(t) * 46)], 1.6,
                   "web1")
        for r in (16, 30):
            pts = [(48 + math.cos(a * TAU / 10 + 0.3) * r, 48 + math.sin(a * TAU / 10 + 0.3) * r)
                   for a in range(11)]
            k.line(c, pal, pts, 1.3, "web0")
    pinch = {2: 0.0, 3: 0.1, 4: 0.2, 5: 0.75}.get(i, 0.0)
    for n, (a, b) in enumerate(WIRES):
        reach = {0: 0.45, 1: 0.85}.get(i, 1.0)
        end = (a[0] + (b[0] - a[0]) * reach, a[1] + (b[1] - a[1]) * reach)
        mid = ((a[0] + end[0]) / 2, (a[1] + end[1]) / 2)
        mid = (mid[0] + (48 - mid[0]) * pinch + jit * (1 if n % 2 else -1),
               mid[1] + (48 - mid[1]) * pinch + jit * (-1 if n % 3 else 1))
        if i == 7:  # parted in the middle, the ends springing back
            for p, away in ((a, 0.36), (b, 0.36)):
                q = (p[0] + (48 - p[0]) * away, p[1] + (48 - p[1]) * away)
                curl = (q[0] + (p[1] - 48) * 0.14, q[1] + (48 - p[0]) * 0.14)
                k.line(c, pal, k.spline([p, q, curl]), 2.6, "wire1")
            continue
        for pts in ([a, mid, end],):
            line = [pts[0], ((pts[0][0] + pts[1][0]) / 2, (pts[0][1] + pts[1][1]) / 2), pts[1],
                    ((pts[1][0] + pts[2][0]) / 2, (pts[1][1] + pts[2][1]) / 2), pts[2]]
            for p, q in zip(line, line[1:]):
                k.poly(c, pal, thick(p, q, 3.0), "ink")
            for p, q in zip(line, line[1:]):
                k.poly(c, pal, thick(p, q, 1.8), "wire1" if i != 5 else "wire2")
            k.line(c, pal, line, 1.0, "wire3")
        if i < 2:
            k.glow(c, pal, "wire3", end[0], end[1], 4)
        for p in (a, b if i > 1 else a):
            k.poly(c, pal, k.oval(p[0], p[1], 2.6, 2.6), "wire0")
    if i == 6:
        for a, b in (((10, 74), (86, 20)), ((16, 24), (80, 76))):
            k.line(c, pal, [a, (48, 48), b], 12, "cut0")
            k.line(c, pal, [a, (48, 48), b], 5, "wire3")
        k.glow(c, pal, "wire3", 48, 48, 14)
    return c.frame(pal)


def thick(p, q, w):
    d = (q[0] - p[0], q[1] - p[1])
    m = math.hypot(*d) or 1
    n = (-d[1] / m * w / 2, d[0] / m * w / 2)
    return [(p[0] + n[0], p[1] + n[1]), (q[0] + n[0], q[1] + n[1]),
            (q[0] - n[0], q[1] - n[1]), (p[0] - n[0], p[1] - n[1])]


# ---- Acid Trap Hole ---------------------------------------------------------

def acid(i):
    """0 cracking; 1 opening; 2-5 bubbling; 6, 7 the splash. The pool lies flat
    about (48, 60)."""
    pal = Palette(rock=[(50, 26, 16), (110, 64, 34), (170, 112, 62)],
                  acid=[(10, 62, 60), (20, 126, 106), (50, 196, 150), (140, 240, 190),
                        (232, 255, 232)],
                  fume=[(60, 150, 110)])
    c, ch = Canvas(), Churn(i * TAU / 4)
    size = [0.45, 0.75, 1, 1, 1, 1, 1.02, 0.95][i]
    cx, cy, rx, ry = 48, 60, 40 * size, 25 * size
    rng = np.random.default_rng(5)
    jag = [(cx + math.cos(a) * (rx + 6 + rng.random() * 5),
            cy + math.sin(a) * (ry + 4 + rng.random() * 5))
           for a in (n * TAU / 16 for n in range(16))]
    k.part(c, pal, jag, "rock1", 1.4, False)
    for n in range(16):
        a = n * TAU / 16
        k.line(c, pal, [(cx + math.cos(a) * rx, cy + math.sin(a) * ry), jag[n]], 2,
               "rock2" if math.sin(a) > 0 else "rock0")
    k.part(c, pal, k.oval(cx, cy, rx, ry), "rock0", 1)
    u, v = (XX - cx) / (rx - 2), (YY - cy - 2) / (ry - 3)
    q = np.hypot(u, v)
    swirl = 0.5 + 0.22 * np.sin(q * 9 - i * TAU / 4 + np.arctan2(v, u) * 2)
    heat = np.clip(swirl + 0.25 * ch.coarse + 0.15 * ch.fine - 0.25 * q * q, 0.05, 1)
    c.over(k.ramp(pal, ("acid0", "acid1", "acid2", "acid3"), heat), np.clip((1 - q) / 0.05, 0, 1))
    for n in range(9):
        t = (rng.random() + i / 4) % 1
        a, d = rng.random() * TAU, rng.random() * 0.8
        x, y = cx + math.cos(a) * rx * d, cy + math.sin(a) * ry * d
        r = (1.2 + 3.2 * rng.random()) * (0.4 + t) * size
        k.part(c, pal, k.oval(x, y - t * 4, r, r * 0.85), "acid2", 0.7)
        k.poly(c, pal, k.oval(x - r * 0.3, y - t * 4 - r * 0.3, r * 0.35, r * 0.3), "acid4")
    if 2 <= i <= 5:
        for n in range(5):
            t = (n / 5 + i / 4) % 1
            x = 18 + n * 15 + math.sin(n + i) * 3
            r = 4.5 * (1 - t) + 1
            k.line(c, pal, [(x, cy - 8 - t * 34), (x + 3, cy - 16 - t * 34),
                            (x - 1, cy - 24 - t * 34)], r, "fume0", 1 - t * 0.5)
    if i >= 6:
        high = 1.0 if i == 6 else 0.62
        for n, x in enumerate((20, 30, 40, 48, 57, 66, 76)):
            h = (20 + 26 * math.sin((n + 0.5) / 7 * math.pi)) * high * (0.75 if n % 2 else 1)
            lean = (x - 48) * 0.3
            pts = k.spline([(x, cy + 4), (x + lean * 0.5, cy - h * 0.6), (x + lean, cy - h)])
            field(c, pal, ("acid1", "acid2", "acid3", "acid4"), ch,
                  k.tongue(pts, 6, 1) * 1.2, 0.25, 0.2)
            k.part(c, pal, k.oval(x + lean * 1.25, cy - h - 7 - (i - 6) * 3, 2.8, 3.4), "acid3",
                   0.8)
    return c.frame(pal)


# ---- Widespread Ruin --------------------------------------------------------

def lobe(c, pal, ch, x, y, r, heat, names):
    u, v = (XX - x) / r, (YY - y) / r
    q = np.hypot(u, v) + 0.16 * ch.coarse + 0.1 * ch.fine
    value = heat - 0.3 * v - 0.2 * u - 0.3 * q * q + 0.16 * ch.fine
    body = np.clip((1.04 - q) / 0.08, 0, 1)
    rim = np.clip((1.16 - q) / 0.06, 0, 1)
    c.over(k.colour(pal, names[0]), rim * EDGE)
    c.over(k.ramp(pal, names, value), body * EDGE)


def ruin(i):
    """0 the flash; 1-3 the cloud swelling; 4, 5 rolling; 6, 7 to smoke."""
    pal = Palette(smoke=[(40, 26, 36), (86, 60, 68), (138, 106, 104)],
                  fire=[(116, 44, 16), (206, 86, 18), (244, 140, 24), (255, 190, 40),
                        (255, 230, 100), (255, 252, 214)],
                  red=[(196, 40, 52)])
    c, ch = Canvas(), Churn(i * 1.1)
    fire = ("fire0", "fire1", "fire2", "fire3", "fire4", "fire5")
    grow = [0.3, 0.62, 0.85, 1.0, 1.05, 1.08, 1.1, 1.12][i]
    for n in range(14):
        a = n * TAU / 14 + 0.2
        d = (30 + 14 * ((n * 7) % 5) / 4) * grow
        x, y = 48 + math.cos(a) * d * 0.7, 48 + math.sin(a) * d * 0.7
        if i == 0:
            k.line(c, pal, [(48, 48), (48 + math.cos(a) * 46, 48 + math.sin(a) * 46)], 5,
                   "fire5" if n % 2 else "fire3")
        else:
            k.line(c, pal, [(x, y), (48 + math.cos(a) * d * 1.45, 48 + math.sin(a) * d * 1.45)],
                   3.4, "fire2" if i < 5 else "smoke2")
    if i == 0:
        lobe(c, pal, ch, 48, 48, 20, 1.3, fire)
    else:
        spots = ((-18, -12, 17), (16, -16, 18), (22, 10, 16), (-20, 14, 16), (2, 20, 17),
                 (0, -24, 15), (-4, -2, 24), (12, 2, 18), (-10, 8, 16))
        for n, (dx, dy, r) in enumerate(spots):
            swell = 1 + 0.08 * math.sin(i * 1.7 + n * 2)
            if i >= 6 and n % 3 != 2:
                names, heat = ("smoke0", "smoke1", "smoke2", "fire0"), 0.55
            else:
                names = fire
                heat = (0.62 if n < 6 else 0.92) - max(i - 3, 0) * 0.06
            if i < 7 or n not in (6, 8):
                rise = -(i - 3) * 2 if i > 3 else 0
                lobe(c, pal, ch, 48 + dx * grow, 48 + dy * grow + rise,
                     r * grow * swell * (0.85 if i == 7 else 1), heat, names)
        rng = np.random.default_rng(17)
        for n in range(12):
            a, d = rng.random() * TAU, (30 + 17 * rng.random()) * min(grow * 1.1, 1.1)
            x, y = 48 + math.cos(a) * d, 48 + math.sin(a) * d + max(i - 3, 0) * 2
            if 2 < x < 93 and 2 < y < 93:
                k.part(c, pal, k.oval(x, y, 1.6, 1.3), "red0" if n % 2 else "smoke0", 0.6)
    return c.frame(pal)


# ---- Torrential Tribute -----------------------------------------------------

def torrential(i):
    """0-2 bursting up; 3-6 pouring; 7, 8 falling away. Its foot is at the
    bottom of the box."""
    pal = Palette(water=[(8, 32, 110), (14, 80, 180), (26, 140, 228), (84, 200, 250),
                         (170, 236, 255), (255, 255, 255)],
                  tint=[(196, 140, 214), (90, 190, 160)])
    c, ch = Canvas(), Churn(i * TAU / 4, 0.8, 4)
    names = tuple("water%d" % n for n in range(6))
    rise = [0.34, 0.66, 0.95, 1, 0.97, 1, 0.97, 0.66, 0.34][i]
    spread = [0.6, 0.8, 1, 1, 1, 1, 1, 1.05, 1.1][i]
    rng = np.random.default_rng(31)
    heat = np.zeros_like(XX)
    spikes = []
    for n in range(17):
        x = 48 + (n - 8) * 4.6 * spread
        h = (38 + 52 * math.cos((n - 8) / 9.5 * math.pi / 2) ** 2 * (0.7 + 0.3 * rng.random()))
        h *= rise * (1 + 0.12 * math.sin(i * TAU / 4 + n * 2.3))
        lean = (n - 8) * 2.6 * spread
        pts = k.spline([(x, 96), (x + lean * 0.3, 96 - h * 0.55), (x + lean, 96 - h)])
        spikes.append((pts, 6.5 + 2 * rng.random()))
    for pts, w in spikes:
        heat = np.maximum(heat, k.tongue(pts, w, 0.6))
    heat = np.maximum(heat * 0.95, k.blob(48, 100, 50 * spread, 34 * rise + 6) * 1.5)
    field(c, pal, names, ch, heat, 0.34, 0.12)
    for n, (pts, w) in enumerate(spikes):
        if n % 2 == 0:
            start = (i * 3 + n * 5) % max(len(pts) - 6, 1)
            k.line(c, pal, pts[start:start + 8], 1.8, "water5")
        elif n % 4 == 1:
            k.line(c, pal, pts[len(pts) // 3:], 1.6, "tint0" if n % 8 == 1 else "tint1")
    for n in range(20):
        t = (rng.random() + i / 4) % 1
        x = 48 + (rng.random() - 0.5) * 84
        y = 96 - (44 + 50 * rng.random()) * rise - t * 10 + (i - 6) * 12 * (i > 6)
        if 3 < x < 93 and 3 < y < 92:
            k.part(c, pal, k.oval(x, y, 1.5, 2.1), "water4" if n % 3 else "water5", 0.5)
    return c.frame(pal)


# ---- what is left of the card -----------------------------------------------

SCRAP = Palette(paper=[(40, 22, 10), (150, 92, 36), (214, 164, 80), (250, 232, 180)])


def shard(i):
    def paint(c):
        pts = ([(20, 24), (76, 34), (44, 80)], [(30, 14), (78, 62), (22, 70)],
               [(14, 40), (60, 18), (80, 72), (40, 66)], [(36, 22), (64, 30), (54, 82)])[i]
        k.part(c, SCRAP, pts, "paper1", 9, False)
        k.poly(c, SCRAP, [((x + 48) / 2, (y + 48) / 2) for x, y in pts], "paper2")
        k.line(c, SCRAP, pts[:2], 8, "paper3")
    return k.stamp(SCRAP, 16, paint, 0.45)


SCENES = (("Adhesive", adhesive, 10), ("Eatgaboon", eatgaboon, 8), ("Wire", wire, 8),
          ("Acid", acid, 8), ("Ruin", ruin, 8), ("Torrential", torrential, 9))


def main():
    scenes = {}
    for name, draw, count in SCENES:
        frames = [draw(i) for i in range(count)]
        scenes[name] = (frames[0].pal, frames)
    stamps = {"Shards": (16, [shard(i) for i in range(4)])}
    if "--sheet" in sys.argv:
        k.preview(scenes, stamps, SCRAP, sys.argv[sys.argv.index("--sheet") + 1])
    k.write("trap", "gen_trap_frames.py", scenes, stamps, SCRAP)


if __name__ == "__main__":
    main()
