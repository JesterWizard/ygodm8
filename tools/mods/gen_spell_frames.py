#!/usr/bin/env python3
"""Draws the spells and monsters that act on cards on the field: Raigeki, Stop
Defense, Heavy Storm, Cyclon Laser, Beckon to Darkness, Dragon Capture Jar,
Dark Necrofear and Castle of Dark Illusions, each as its card's art doing what
it does, and the pieces they throw.

usage: tools/mods/gen_spell_frames.py [--sheet out.png]
Writes src/mods/card_anim_spell_frames.c and .h.
"""
import math
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fxkit as k  # noqa: E402
from fxkit import TAU, XX, YY, Canvas, Churn, Palette  # noqa: E402
from gen_trap_frames import EDGE, field, thick  # noqa: E402


def zigzag(rng, a, b, jag, levels=4):
    pts = [a, b]
    for level in range(levels):
        out = [pts[0]]
        for p, q in zip(pts, pts[1:]):
            off = (rng.random() - 0.5) * jag / (level + 1)
            d = (q[0] - p[0], q[1] - p[1])
            m = math.hypot(*d) or 1
            out += [((p[0] + q[0]) / 2 - d[1] / m * off, (p[1] + q[1]) / 2 + d[0] / m * off), q]
        pts = out
    return pts


def forked(c, pal, pts, w, names):
    """A bolt: its halo, its body and its white core, thinning along."""
    n = len(pts) - 1
    for name, scale in zip(names, (2.6, 1.4, 0.55)):
        for i, (p, q) in enumerate(zip(pts, pts[1:])):
            c.poly(thick(p, q, max(w * scale * (1 - 0.7 * i / n), 0.8)), k.colour(pal, name))


# ---- Raigeki ----------------------------------------------------------------

def raigeki(i):
    """0, 1 gathering; 2-5 the card's bolts blazing up out of the strike."""
    pal = Palette(night=[(34, 14, 62), (74, 30, 108)],
                  gold=[(184, 62, 16), (248, 130, 16), (255, 200, 40), (255, 244, 130),
                        (255, 255, 244)])
    c = Canvas()
    rng = np.random.default_rng(40 + i)
    grow = [0.45, 0.7, 1, 1, 1, 1][i]
    foot = (48, 82)
    for x, y, w in ((8, 18, 2.6), (30, 2, 3.4), (52, 0, 6.5), (74, 6, 3.6), (92, 24, 3.0),
                    (2, 52, 2.0), (94, 56, 2.2)):
        end = (foot[0] + (x - foot[0]) * grow + (rng.random() - 0.5) * 6,
               foot[1] + (y - foot[1]) * grow)
        pts = zigzag(rng, foot, end, 26 * grow)
        forked(c, pal, pts, w * grow, ("gold0", "gold2", "gold4"))
        j = len(pts) // 2
        side = (pts[j][0] + (rng.random() - 0.5) * 34, pts[j][1] - 8 - rng.random() * 14)
        forked(c, pal, zigzag(rng, pts[j], side, 12, 3), 1.3, ("gold0", "gold2", "gold3"))
    for a in range(11):
        t = math.pi + a * math.pi / 10
        r = (20 + 14 * rng.random()) * grow
        k.line(c, pal, [foot, (foot[0] + math.cos(t) * r * 1.7, foot[1] + math.sin(t) * r * 0.7)],
               5 * grow, "gold1")
    for r, name in ((20, "gold1"), (15, "gold2"), (11, "gold3"), (7, "gold4")):
        k.glow(c, pal, name, foot[0], foot[1], r * grow * 1.5, r * grow)
    return c.frame(pal)


# ---- Stop Defense -----------------------------------------------------------

def knight(i):
    """0, 1 braced behind the shield; 2 struck by the cross; 3, 4 the shield
    knocked aside and the knight made to stand up."""
    pal = Palette(steel=[(20, 46, 110), (44, 100, 186), (96, 170, 236), (198, 236, 255)],
                  red=[(150, 20, 46), (222, 50, 70)],
                  gold=[(168, 124, 20), (248, 216, 72)],
                  skin=[(232, 176, 130)],
                  white=[(255, 255, 255), (204, 190, 236)])
    c = Canvas()
    lift = [0, 1, 1, -6, -8][i]
    open_ = i >= 3

    def p(pts):
        return [(x, y + lift) for x, y in pts]

    # legs, the near knee bent
    if open_:
        k.limb(c, pal, p([(40, 66), (32, 80), (30, 96)]), (13, 10, 9), "steel1", "steel2")
        k.limb(c, pal, p([(54, 66), (62, 80), (64, 96)]), (13, 10, 9), "steel1", "steel2")
    else:
        k.limb(c, pal, p([(42, 64), (24, 74), (30, 90)]), (14, 11, 9), "steel1", "steel2")
        k.limb(c, pal, p([(52, 66), (64, 82), (78, 88)]), (13, 10, 9), "steel1", "steel2")
    k.part(c, pal, p([(30, 34), (44, 28), (60, 32), (66, 44), (58, 56), (58, 70), (36, 68),
                      (38, 54), (28, 46)]), "steel1")
    k.line(c, pal, p([(36, 36), (44, 46), (44, 60)]), 7, "steel2")
    k.line(c, pal, p([(40, 67), (50, 68), (57, 68)]), 4.6, "gold0")
    k.part(c, pal, p([(34, 30), (50, 30), (60, 36), (48, 40), (34, 36)]), "red1", 1)
    k.part(c, pal, p(k.oval(46, 18, 11, 12)), "steel2")
    k.part(c, pal, p([(37, 19), (55, 17), (54, 27), (47, 31), (40, 27)]), "skin0", 0.8)
    k.part(c, pal, p([(33, 18), (36, 6), (48, 3), (58, 9), (58, 18), (46, 13)]), "steel1", 1)
    k.line(c, pal, p([(38, 8), (48, 5), (55, 9)]), 3, "steel3")
    for x in (42, 50):
        k.line(c, pal, p([(x - 2, 21), (x + 2, 21)]), 2.2, "ink")
    k.part(c, pal, p(k.oval(29, 37, 9, 8)), "steel2")
    k.part(c, pal, p(k.oval(65, 37, 9, 8)), "steel2")
    sword = 16 if open_ else 0
    k.limb(c, pal, p([(30, 40), (18 - sword * 0.4, 52 - sword * 0.6),
                      (28 - sword, 60 - sword * 1.4)]), (9, 7, 6), "steel1", "steel2")
    k.part(c, pal, p(k.oval(28 - sword, 60 - sword * 1.4, 4.6, 4.6)), "steel3", 1)
    # the round shield on the other arm
    sx, sy = (80, 66) if open_ else (66, 56)
    k.limb(c, pal, p([(64, 40), (78, 50), (sx, sy)]), (9, 7, 6), "steel1", "steel2")
    big = 13 if open_ else 21
    for r, name in ((big, "steel3"), (big - 3.5, "steel1"), (big - 7, "steel2")):
        k.part(c, pal, p(k.oval(sx, sy, r, r)), name, 1.2)
    k.part(c, pal, p(k.oval(sx, sy, big * 0.34, big * 0.34)), "gold1", 1)
    k.part(c, pal, p(k.oval(sx, sy, big * 0.14, big * 0.14)), "steel0", 0.7)
    k.line(c, pal, p([(sx - big * 0.6, sy - big * 0.45), (sx - big * 0.2, sy - big * 0.75),
                      (sx + big * 0.3, sy - big * 0.75)]), 3.4, "white0")
    if i == 2:
        for a, b in (((8, 8), (90, 90)), ((88, 6), (6, 90))):
            k.line(c, pal, [a, (48, 48), b], 17, "white1")
            k.line(c, pal, [a, (48, 48), b], 10, "white0")
    return c.frame(pal)


# ---- Heavy Storm ------------------------------------------------------------

def storm(i):
    """The whirl of the card, turning (six frames that loop), rocks and the
    man in red caught in it."""
    pal = Palette(wind=[(10, 40, 72), (24, 82, 130), (60, 142, 190), (132, 204, 232),
                        (214, 244, 252)],
                  rock=[(58, 36, 24), (130, 88, 48), (196, 148, 80)],
                  red=[(110, 18, 24), (198, 44, 40)],
                  skin=[(236, 180, 130)])
    c = Canvas()
    turn = i * TAU / 6
    u, v = XX - 46, (YY - 42) / 0.86
    r = np.hypot(u, v)
    a = np.arctan2(v, u)
    arms = np.sin(3 * a - 3 * turn + r / 4.2) * 0.5 + 0.5
    ch = Churn(turn, 0.9)
    heat = np.clip(1.05 - r / 50 + 0.34 * (arms - 0.5) + 0.2 * ch.coarse + 0.12 * ch.fine, 0, 1)
    heat *= np.clip((52 - r) / 7, 0, 1)
    field(c, pal, ("wind0", "wind1", "wind2", "wind3", "wind4"), Churn(turn), heat, 0.12, 0.16)
    for n in range(7):
        start = n * TAU / 7 + turn * (3 / 3)
        pts = [(46 + math.cos(start + t * 0.32) * (46 - t * 4.4),
                42 + math.sin(start + t * 0.32) * (46 - t * 4.4) * 0.86) for t in range(9)]
        k.line(c, pal, pts, 3.4 if n % 2 else 2, "wind4" if n % 2 else "wind3")
    rng = np.random.default_rng(12)
    for n in range(9):
        start = rng.random() * TAU + turn * (1 if n % 3 else 2)
        d = 16 + 28 * rng.random()
        x, y = 46 + math.cos(start) * d, 42 + math.sin(start) * d * 0.86
        s = 2.4 + 4 * rng.random()
        spin = turn * 2 + n
        pts = [(x + math.cos(spin + t * TAU / 5) * s * (0.7 + 0.5 * ((t * 3 + n) % 3) / 2),
                y + math.sin(spin + t * TAU / 5) * s * (0.7 + 0.5 * ((t + n) % 3) / 2))
               for t in range(5)]
        k.part(c, pal, pts, "rock1", 1, False)
        k.poly(c, pal, [pts[0], pts[1], (x, y)], "rock2")
    # the man, tumbling at the whirl's edge
    cx, cy = 68 + math.sin(turn) * 3, 61 + math.cos(turn) * 3
    lean = -0.7 + math.sin(turn) * 0.25

    def p(pts):
        co, si = math.cos(lean), math.sin(lean)
        return [(cx + x * co - y * si, cy + x * si + y * co) for x, y in pts]

    s = math.sin(turn)
    k.limb(c, pal, p([(1, 4), (10 + s * 2, 13), (8 + s * 4, 23)]), (8, 6, 4.5), "red0", "red1")
    k.limb(c, pal, p([(-4, 4), (-10, 14 - s * 2), (-16 - s * 3, 19)]), (8, 6, 4.5), "red1")
    k.part(c, pal, p([(-7, -13), (6, -12), (5, 6), (-6, 7)]), "red1", 1.1)
    k.limb(c, pal, p([(5, -10), (14, -8 - s * 3), (19, -15 - s * 2)]), (6, 4.5, 3.4), "red0")
    k.limb(c, pal, p([(-5, -10), (-14, -13 + s * 3), (-19, -6 + s * 3)]), (6, 4.5, 3.4), "red1")
    k.part(c, pal, p(k.oval(0, -17, 5, 5.4)), "skin0")
    k.part(c, pal, p([(-6, -18), (-3, -25), (4, -24), (7, -18), (0, -20)]), "rock0", 0.8)
    return c.frame(pal)


# ---- Cyclon Laser -----------------------------------------------------------

def laser(i):
    """0 the gun; 1 charging; 2-5 firing, the beam crackling up to (30, 28)."""
    pal = Palette(red=[(96, 8, 20), (184, 24, 32), (244, 82, 56)],
                  gold=[(180, 120, 16), (252, 208, 48)],
                  metal=[(34, 34, 52), (100, 104, 130)],
                  beam=[(16, 52, 170), (26, 130, 232), (86, 214, 255), (196, 248, 255),
                        (255, 255, 255)])
    c = Canvas()
    kick = 2 if i >= 2 and i % 2 else 0

    def p(pts):
        return [(x + kick, y + kick) for x, y in pts]

    muzzle = (60 + kick, 60 + kick)
    # barrel running down to the lower right, as on the card
    k.part(c, pal, p([(54, 66), (66, 54), (90, 74), (90, 90), (74, 90)]), "red1", 1.4, False)
    k.poly(c, pal, p([(60, 58), (66, 54), (90, 74), (90, 80)]), "red2")
    k.part(c, pal, p([(56, 70), (62, 70), (80, 88), (72, 92)]), "red0", 1, False)
    for t in (0.2, 0.52, 0.84):
        x, y = 60 + 26 * t, 60 + 22 * t
        k.line(c, pal, p([(x - 7, y + 8), (x + 1, y), (x + 8, y - 7)]), 5.4, "gold0")
        k.line(c, pal, p([(x - 4, y + 5), (x + 1, y), (x + 5, y - 4)]), 2.4, "gold1")
    k.part(c, pal, p([(72, 62), (86, 60), (92, 68), (82, 70)]), "gold1", 1, False)
    k.part(c, pal, p([(52, 58), (58, 52), (70, 64), (64, 70)]), "metal1", 1.2, False)
    k.part(c, pal, p(k.oval(58, 58, 7, 7)), "metal0", 1)
    if i >= 1:
        size = 1.0 if i == 1 else 0.85 + 0.15 * (i % 2)
        rng = np.random.default_rng(60 + i)
        if i >= 2:
            end = (18, 16)
            k.line(c, pal, [muzzle, (38, 36), end, (8, 6)], 20, "beam0", 0.9)
            k.line(c, pal, [muzzle, (38, 36), end], 14, "beam1")
            k.line(c, pal, [muzzle, (38, 36), end], 7, "beam3")
            k.line(c, pal, [muzzle, (38, 36), (22, 20)], 3, "beam4")
            for n in range(3):
                pts = zigzag(rng, muzzle, (16 + n * 8, 32 - n * 9), 30)
                forked(c, pal, pts, 2.0, ("beam1", "beam2", "beam4"))
        for n in range(7):
            a = n * TAU / 7 + i
            r = (11 + 6 * rng.random()) * size
            pts = zigzag(rng, muzzle, (muzzle[0] + math.cos(a) * r, muzzle[1] + math.sin(a) * r), 8, 2)
            forked(c, pal, pts, 1.4, ("beam1", "beam3", "beam4"))
        for r, name in ((12, "beam2"), (8, "beam3"), (5, "beam4")):
            k.glow(c, pal, name, muzzle[0], muzzle[1], r * size * (1.3 if i > 1 else 1))
    return c.frame(pal)


# ---- Beckon to Darkness -----------------------------------------------------

def claw(i):
    """The card's red clawed hand, reaching down to the lower left: 0, 1 open
    and flexing; 2 closing; 3 shut; 4 shut and shaking. Its grip is at
    (40, 56)."""
    pal = Palette(red=[(74, 8, 26), (150, 22, 34), (212, 52, 46), (250, 116, 84)],
                  bone=[(132, 118, 140), (216, 210, 224), (255, 255, 255)],
                  dark=[(34, 14, 68), (74, 34, 128)],
                  glow=[(236, 60, 50)])
    c = Canvas()
    shut = [0.0, 0.12, 0.6, 1.0, 0.95][i]
    for n, (x, y) in enumerate(((90, 34), (96, 20), (74, 2), (96, 48))):
        k.line(c, pal, [(x, y), (x - 22, y + 16), (x - 44, y + 34)], 10 - n, "dark1" if n % 2
               else "dark0")
    k.limb(c, pal, [(100, -6), (82, 12), (66, 26)], (30, 22, 19), "red1", "red2")
    for n in range(3):
        x, y = 90 - n * 9, 5 + n * 8.5
        k.line(c, pal, [(x - 9, y - 8), (x, y), (x + 8, y + 9)], 3, "bone0")
    k.part(c, pal, [(52, 24), (68, 16), (78, 26), (74, 40), (58, 42), (50, 34)], "red2", 1.4)
    # the arm comes out of the dark
    heat = np.clip(k.blob(84, 12, 30, 28, 0.6) * 2.2, 0, 1)
    wob = [0, 2, 0, 0, 1.2][i]
    # each finger: knuckle, middle joint, tip when open and when closed
    fingers = (((56, 22), (34, 16), (16, 30), (36, 26), (24, 46)),
               ((54, 30), (30, 28), (12, 50), (34, 38), (30, 62)),
               ((60, 40), (48, 58), (28, 74), (58, 62), (38, 68)),
               ((72, 40), (74, 64), (58, 82), (68, 62), (50, 66)))
    for n, (root, mo, to, mc, tc) in enumerate(fingers):
        mid = (mo[0] + (mc[0] - mo[0]) * shut + wob * (n % 2), mo[1] + (mc[1] - mo[1]) * shut)
        tip = (to[0] + (tc[0] - to[0]) * shut, to[1] + (tc[1] - to[1]) * shut - wob * (n % 2))
        k.limb(c, pal, [root, mid, tip], (10, 8, 6), "red1" if n > 1 else "red2",
               "red2" if n > 1 else "red3")
        for p in (root, mid):
            k.part(c, pal, k.oval(p[0], p[1], 3.6, 3.6), "bone1", 0.8)
        d = (tip[0] - mid[0], tip[1] - mid[1])
        m = math.hypot(*d) or 1
        d = (d[0] / m, d[1] / m)
        turn = 0.55 * (1 if n < 2 else -1)
        hook = (d[0] * math.cos(turn) + d[1] * math.sin(turn) * -1,
                d[0] * math.sin(turn) * 1 + d[1] * math.cos(turn))
        end = (tip[0] + hook[0] * 13, tip[1] + hook[1] * 13)
        nr = (-d[1] * 3.6, d[0] * 3.6)
        k.part(c, pal, [(tip[0] + nr[0], tip[1] + nr[1]), (tip[0] + d[0] * 6, tip[1] + d[1] * 6),
                        end, (tip[0] - nr[0], tip[1] - nr[1])], "bone2", 1, False)
    field(c, pal, ("dark0", "dark1"), Churn(i * 1.3), heat, 0.5, 0.2)
    return c.frame(pal)


# ---- Dragon Capture Jar -----------------------------------------------------

def jar(i):
    """0-3 the jar and the pale fire at its mouth (looping); 4, 5 its face
    wide open, drawing in."""
    pal = Palette(bronze=[(58, 22, 12), (126, 58, 28), (188, 112, 58), (238, 186, 118),
                          (255, 236, 196)],
                  flame=[(230, 92, 40), (255, 160, 100), (255, 214, 190), (255, 250, 244)],
                  aura=[(36, 60, 180), (90, 140, 240), (184, 214, 255)],
                  eye=[(255, 40, 40)])
    c = Canvas()
    wide = i >= 4
    ch = Churn(i * TAU / 4)
    heat = np.clip(k.blob(48, 56, 46, 48) * 1.5, 0, 1)
    field(c, pal, ("aura0", "aura1", "aura2"), Churn(i * TAU / 4, 1.5), heat, 0.6, 0.25, 0.9)
    flame = np.zeros_like(XX)
    for n, (x, h) in enumerate(((36, 20), (43, 30), (50, 24), (58, 32), (63, 16))):
        high = h * (0.8 + 0.3 * math.sin(i * TAU / 4 + n * 2)) * (0.45 if wide else 1)
        pts = k.spline([(48 + (x - 48) * 0.6, 34), (x + math.sin(i * 1.6 + n) * 4, 34 - high * 0.55),
                        (x - math.sin(i * 1.6 + n) * 5, 34 - high)])
        flame = np.maximum(flame, k.tongue(pts, 6.5, 0.6))
    field(c, pal, ("flame0", "flame1", "flame2", "flame3"), ch, flame * 1.3, 0.3, 0.12)
    body = [(30, 34), (66, 34), (64, 40), (72, 50), (70, 66), (60, 82), (64, 92), (32, 92),
            (36, 82), (26, 66), (24, 50), (32, 40)]
    k.part(c, pal, body, "bronze1", 1.6, False)
    k.poly(c, pal, [(32, 42), (28, 52), (30, 64), (38, 78), (44, 80), (38, 60), (40, 42)],
           "bronze2")
    k.line(c, pal, [(32, 48), (31, 58), (35, 68)], 3.4, "bronze3")
    k.poly(c, pal, [(62, 42), (70, 52), (68, 66), (58, 80), (52, 80), (60, 64)], "bronze0")
    for y, w in ((34, 20), (91, 17)):
        k.part(c, pal, [(48 - w, y - 3), (48 + w, y - 3), (48 + w - 2, y + 4), (48 - w + 2, y + 4)],
               "bronze2", 1, False)
        k.line(c, pal, [(48 - w + 3, y - 1), (48, y - 1.5), (48 + w - 3, y - 1)], 2, "bronze4")
    # the dragon's face
    for side in (-1, 1):
        def p(pts):
            return [(48 + side * x, y) for x, y in pts]

        k.part(c, pal, p([(4, 52), (16, 42), (30, 36), (20, 50), (10, 56)]), "bronze3", 1, False)
        k.part(c, pal, p([(3, 58), (15, 51), (16, 58), (7, 62)]), "ink", 0.6, False)
        k.poly(c, pal, p([(6, 58), (13, 54), (12, 58), (8, 60)]), "eye0" if wide else "flame3")
        k.line(c, pal, p([(2, 54), (10, 50), (19, 46)]), 3.4, "bronze4")
        k.part(c, pal, p([(12, 62), (22, 60), (18, 70), (11, 72)]), "bronze2", 0.8, False)
    k.part(c, pal, [(44, 54), (52, 54), (55, 68), (48, 72), (41, 68)], "bronze3", 1, False)
    for x in (44.5, 51.5):
        k.poly(c, pal, k.oval(x, 68, 1.7, 1.3), "ink")
    gape = 15 if wide else 8
    mouth = [(36, 73), (60, 73), (57, 73 + gape), (48, 75 + gape), (39, 73 + gape)]
    k.part(c, pal, mouth, "ink", 1, False)
    if wide:
        for n, r in enumerate((8, 5.5, 3)):
            k.glow(c, pal, ("aura1", "aura2", "flame3")[n], 48, 82, r * (1.1 if i == 5 else 0.9))
    for x in (39, 44, 52, 57):
        k.poly(c, pal, [(x - 2.4, 73), (x + 2.4, 73), (x, 78.5)], "bronze4")
    for x in (43, 53):
        k.poly(c, pal, [(x - 2.4, 73 + gape), (x + 2.4, 73 + gape), (x, 68 + gape)], "bronze4")
    return c.frame(pal)


# ---- Dark Necrofear ---------------------------------------------------------

def necrofear(i):
    """The pale figure in her aura with the broken doll (four frames that
    loop)."""
    pal = Palette(aura=[(92, 10, 90), (168, 48, 180), (232, 140, 244), (255, 226, 255)],
                  skin=[(24, 72, 160), (56, 144, 222), (150, 216, 250)],
                  pale=[(150, 140, 186), (224, 220, 244), (255, 255, 255)],
                  eye=[(240, 70, 40), (255, 200, 60)],
                  doll=[(172, 130, 130), (236, 210, 196)])
    c = Canvas()
    s = math.sin(i * TAU / 4)
    lift = s * 1.6
    heat = np.clip(k.blob(48, 48, 34, 54) * 1.6, 0, 1)
    for n in range(7):
        x = 26 + n * 7.4
        pts = k.spline([(x, 60), (x + math.sin(i * TAU / 4 + n) * 5, 34), (48 + (x - 48) * 1.25,
                        8 + 9 * ((n + i) % 3))])
        heat = np.maximum(heat, k.tongue(pts, 9, 1) * 0.95)
    field(c, pal, ("aura0", "aura1", "aura2", "aura3"), Churn(i * TAU / 4), heat, 0.4, 0.14)

    def p(pts):
        return [(x, y + lift) for x, y in pts]

    # the trailing robe
    for side in (-1, 1):
        k.part(c, pal, p([(48, 56), (48 + side * 14, 62), (48 + side * (22 + s * 2), 78),
                          (48 + side * 12, 74), (48 + side * (14 - s), 92), (48 + side * 3, 78)]),
               "aura1", 1.2)
        k.line(c, pal, p([(48 + side * 9, 62), (48 + side * 15, 74), (48 + side * 12, 86)]), 3,
               "aura2")
    k.part(c, pal, p([(40, 56), (56, 56), (52, 72), (48, 90), (44, 72)]), "pale1", 1)
    k.part(c, pal, p([(39, 32), (57, 32), (54, 44), (52, 50), (56, 58), (40, 58), (44, 50),
                      (42, 44)]), "skin1", 1.1)
    k.line(c, pal, p([(43, 34), (45, 40), (46, 50)]), 3, "skin2")
    k.part(c, pal, p(k.oval(48, 21, 7.6, 9.4)), "skin2", 1)
    k.part(c, pal, p([(40, 19), (42, 10), (48, 7), (54, 10), (56, 19), (52, 15), (48, 16),
                      (44, 15)]), "skin0", 0.9)
    for x in (44.6, 51.4):
        k.poly(c, pal, p(k.oval(x, 22, 2.2, 1.3)), "eye1")
        k.poly(c, pal, p(k.oval(x, 22, 0.8, 1)), "ink")
    k.line(c, pal, p([(46, 27), (48, 27.6), (50, 27)]), 1.2, "skin0")
    for x in (43, 53):
        k.poly(c, pal, p(k.oval(x, 37, 3.4, 3.4)), "eye0")
        k.poly(c, pal, p(k.oval(x - 0.8, 36, 1.2, 1.2)), "eye1")
    # arms folded about the doll
    k.limb(c, pal, p([(39, 35), (30, 48), (46, 52 + s)]), (6.4, 5, 3.6), "skin1", "skin2")
    k.part(c, pal, p(k.oval(56, 48, 6.6, 6.2)), "doll1", 1)
    for x in (53.6, 58.4):
        k.poly(c, pal, p(k.oval(x, 47, 1.4, 1.7)), "ink")
    k.line(c, pal, p([(54, 52), (56, 51), (58, 52.4)]), 1, "ink")
    k.line(c, pal, p([(56, 42), (58, 45), (56.6, 48)]), 1, "doll0")
    k.part(c, pal, p([(51, 53), (61, 53), (64, 62), (59, 61), (60, 68), (52, 66)]), "doll0", 1)
    k.limb(c, pal, p([(57, 35), (68, 48), (60, 58 - s)]), (6.4, 5, 3.6), "skin1", "skin2")
    for hx, hy, side in ((46, 52 + s, 1), (60, 58 - s, -1)):
        for n in range(4):
            k.line(c, pal, p([(hx, hy - 3 + n * 2), (hx + side * 4, hy - 3 + n * 2.2),
                              (hx + side * 6.4, hy - 2 + n * 2.3)]), 1.8, "skin2")
    return c.frame(pal)


# ---- Castle of Dark Illusions ----------------------------------------------

def castle(i):
    """The floating castle (four frames that loop), darkness pouring off it."""
    pal = Palette(olive=[(36, 38, 18), (84, 86, 34), (148, 146, 62), (214, 208, 112)],
                  rock=[(30, 26, 28), (62, 54, 48)],
                  dark=[(26, 8, 40), (62, 24, 78), (112, 52, 116)],
                  orb=[(10, 46, 66), (34, 120, 150), (150, 232, 240)])
    c = Canvas()
    s = math.sin(i * TAU / 4)
    ch = Churn(i * TAU / 4, 1.3)
    heat = np.clip(k.blob(48, 52, 50, 46) * 1.5, 0, 1)
    for n, x in enumerate((22, 36, 48, 62, 76)):
        pts = k.spline([(x, 62), (x + math.sin(i * TAU / 4 + n) * 6, 78), (x - 2, 96)])
        heat = np.maximum(heat, k.tongue(pts, 9, 2))
    field(c, pal, ("dark0", "dark1", "dark2"), ch, heat, 0.45, 0.14)

    def p(pts):
        return [(x, y + s * 1.4) for x, y in pts]

    def spire(x, base, tip, w):
        k.part(c, pal, p([(x - w, base), (x + w, base), (x + w * 0.8, base - 6),
                          (x - w * 0.8, base - 6)]), "olive1", 1, False)
        k.part(c, pal, p([(x - w, base - 6), (x, tip), (x + w, base - 6)]), "olive2", 1, False)
        k.line(c, pal, p([(x - w * 0.5, base - 7), (x - 0.4, tip + 4)]), 1.6, "olive3")

    spire(26, 42, 14, 4)
    spire(70, 42, 16, 4)
    spire(38, 36, 6, 4.4)
    spire(57, 34, 2, 4.4)
    # the rock it stands on, ragged underneath
    k.part(c, pal, p([(20, 58), (76, 58), (70, 68), (62, 64), (60, 78), (52, 72), (48, 90),
                      (42, 72), (34, 80), (34, 66), (24, 68)]), "rock1", 1.3, False)
    for x, y in ((30, 62), (46, 70), (58, 64)):
        k.line(c, pal, p([(x, y), (x + 2, y + 7), (x, y + 12)]), 2.6, "rock0")
    # the crowned keep
    k.part(c, pal, p([(12, 44), (26, 40), (70, 40), (86, 46), (78, 52), (74, 60), (22, 60),
                      (20, 50)]), "olive1", 1.4, False)
    k.line(c, pal, p([(14, 45), (28, 42), (48, 41), (70, 42), (84, 46)]), 3.4, "olive2")
    k.line(c, pal, p([(22, 58), (48, 59), (74, 58)]), 3, "olive0")
    spire(16, 56, 30, 3.4)
    spire(80, 56, 32, 3.4)
    spire(28, 58, 38, 3)
    spire(68, 58, 38, 3)
    k.part(c, pal, p(k.oval(48, 46, 15, 15)), "olive2", 1.3)
    k.part(c, pal, p(k.oval(48, 46, 11.5, 11.5)), "orb0", 1)
    glow = "orb2" if i % 2 == 0 else "orb1"
    for stroke in (((-7, -7), (-7, 8)), ((-7, -7), (-2, -7), (-2, -3), (-7, -3)), ((7, -7), (7, 8)),
                   ((7, -7), (2, -7), (2, -3), (7, -3)), ((-4, 0), (4, 0)), ((-2, 0), (-2, 6)),
                   ((2, 0), (2, 6)), ((-4, 3), (4, 3)), ((-4, 6), (4, 6))):
        pts = [(48 + x, 46 + y + s * 1.4) for x, y in stroke]
        for a, b in zip(pts, pts[1:]):
            c.poly(thick(a, b, 1.7), k.colour(pal, glow))
    return c.frame(pal)


# ---- the pieces thrown at cards ---------------------------------------------

BITS = Palette(gold=[(236, 120, 12), (255, 220, 60)], white=[(255, 255, 255), (196, 180, 240)],
               blue=[(26, 110, 220), (130, 220, 255)], violet=[(84, 30, 130), (190, 100, 230)],
               dust=[(150, 110, 70), (90, 60, 40)])


def beam(names):
    """A crackling thread running left to right, for CardAnim_Line."""
    def paint(c):
        rng = np.random.default_rng(len(names[0]) * 7)
        pts = zigzag(rng, (-4, 48), (100, 48), 44, 3)
        for name, w in zip(names, (30, 15, 6)):
            for p, q in zip(pts, pts[1:]):
                c.poly(thick(p, q, w), k.colour(BITS, name))
    return k.stamp(BITS, 32, paint, 0.45)


def strike(c):
    for a in range(10):
        t = a * TAU / 10
        r = 46 if a % 2 else 30
        k.line(c, BITS, [(48, 48), (48 + math.cos(t) * r, 48 + math.sin(t) * r)], 15, "gold0")
    for r, name in ((27, "gold1"), (15, "white0")):
        k.glow(c, BITS, name, 48, 48, r)


def cross(c):
    for a, b in (((8, 8), (88, 88)), ((88, 8), (8, 88))):
        c.poly(thick(a, b, 21), k.colour(BITS, "violet0"))
    for a, b in (((10, 10), (86, 86)), ((86, 10), (10, 86))):
        c.poly(thick(a, b, 12), k.colour(BITS, "white0"))


def up(c):
    k.poly(c, BITS, [(48, 4), (88, 48), (64, 46), (64, 92), (32, 92), (32, 46), (8, 48)], "violet0")
    k.poly(c, BITS, [(48, 15), (73, 42), (57, 40), (57, 84), (39, 84), (39, 40), (23, 42)], "gold1")


def mote(c):
    for r, name in ((44, "violet0"), (30, "violet1"), (15, "white1")):
        k.glow(c, BITS, name, 48, 48, r)


SCENES = (("Raigeki", raigeki, 6), ("Knight", knight, 5), ("Storm", storm, 6), ("Laser", laser, 6),
          ("Claw", claw, 5), ("Jar", jar, 6), ("Necrofear", necrofear, 4), ("Castle", castle, 4))


def main():
    scenes = {}
    for name, draw, count in SCENES:
        frames = [draw(i) for i in range(count)]
        scenes[name] = (frames[0].pal, frames)
    stamps = {"Spark": (32, [beam(("gold0", "gold1", "white0"))]),
              "Arc": (32, [beam(("blue0", "blue1", "white0"))]),
              "Strike": (32, [k.stamp(BITS, 32, strike, 0.45)]),
              "Cross": (32, [k.stamp(BITS, 32, cross, 0.45)]),
              "Up": (16, [k.stamp(BITS, 16, up, 0.45)]),
              "Mote": (16, [k.stamp(BITS, 16, mote, 0.4)])}
    if "--sheet" in sys.argv:
        k.preview(scenes, stamps, BITS, sys.argv[sys.argv.index("--sheet") + 1])
    k.write("spell", "gen_spell_frames.py", scenes, stamps, BITS)


if __name__ == "__main__":
    main()
