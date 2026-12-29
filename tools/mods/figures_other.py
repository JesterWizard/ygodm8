"""Dragon Capture Jar, Dark Necrofear, Castle of Dark Illusions, Pot of Greed
and Beckon to Darkness, traced over their card art (all coordinates are art
pixels). See figures_fire.py for what draw(f, p, w, b) takes."""
import math

from figlib import ART, A, C, E, Q, S, Palette, ell, mv, polar, rot, smooth


def jar_draw(f, p, w, b):
    rattle = math.sin(p * 4) * 1.6 * w * (1 - b)

    def t(pts):
        return rot(mv(pts, rattle, 0), (48, 90), 2 * math.sin(p) - 6 * b)

    def line(points, colour, on=True):
        f.line(t(points), colour, on=on)

    # the blue energy swirling up round the jar, ragged and streaked
    def aura(k, col):
        pts = []
        for i, (x, y) in enumerate(((43, 14), (56, 18), (66, 22), (70, 34), (78, 40),
                                    (68, 46), (68, 58), (78, 70), (62, 72), (60, 79),
                                    (26, 79), (22, 70), (8, 72), (18, 58), (16, 46),
                                    (4, 40), (16, 32), (14, 22), (28, 20))):
            wob = 1 + 0.07 * math.sin(p * 2 + i * 2.1) + 0.14 * b - 0.08 * w
            pts += [43 + (x - 43) * k * wob, 46 + (y - 46) * k * wob]
        f.part(col, S(*pts), vol=0, line=False)

    aura(1.0, "blue0")
    aura(0.88, "blue1")
    aura(0.74, "blue2")
    rise = (p / (2 * math.pi)) * 8
    for side_, x in ((-1, 17), (1, 70)):
        for k, col in enumerate(("blue3", "blue2", "blue0")):
            y = 66 - k * 13 - rise
            line(Q(x + side_ * 4, y + 10, x - side_ * (3 - k), y, x + side_ * 3, y - 11),
                 col)
    f.soft("blue3", S(24, 24, 32, 26, 20, 40, 20, 58, 16, 46), "blue2")
    f.soft("blue3", S(56, 24, 66, 32, 68, 56, 62, 66, 64, 44), "blue2")

    # the flames that stand out of the mouth, hooked at both sides
    def lick(pts):
        out = []
        for x, y in pts:
            h = max(0, 22 * ART - y)
            out.append((x + math.sin(p * 2 + y * 0.14 + x * 0.05) * h * 0.09,
                        y - h * (0.3 * b - 0.16 * w)))
        return out

    f.part("fire1", lick(t(S(
        30, 22, 30, 16, 20, 17, 13, 14, 11, 8, 14, 3, 20, 2, 19, 5, 15, 7, 16,
        11, 21, 12, 24, 9, 22, 4, 27, 6, 29, 11, 34, 14, 35, 8, 33, 0, 38, 3,
        42, 0, 46, 4, 50, 1, 49, 8, 50, 14, 55, 12, 53, 6, 58, 3, 65, 5, 68,
        11, 66, 19, 60, 21, 62, 14, 61, 9, 57, 9, 58, 14, 55, 19, 55, 22))), vol=0)
    f.part("fire2", lick(t(S(32, 22, 31, 15, 23, 15, 15, 12, 14, 8, 17, 6, 19, 10,
                             24, 12, 29, 13, 36, 16, 37, 9, 35, 3, 40, 7, 44, 3, 47,
                             8, 47, 16, 53, 16, 57, 12, 56, 7, 62, 6, 66, 11, 64, 17,
                             61, 18, 63, 13, 60, 10, 59, 15, 53, 21))), vol=0, line=False)
    f.part("fire3", lick(t(S(35, 22, 36, 17, 41, 16, 39, 9, 43, 12, 45, 7, 46, 16,
                             50, 18, 52, 22))), vol=0, line=False)
    for x0 in (18, 31, 44, 57, 66):
        line(lick(Q(x0, 15, x0 + 2, 9, x0, 4)), "fire0")
    for i, (x, y) in enumerate(((10, 17), (15, 13), (72, 8), (70, 14), (75, 6), (8, 8))):
        q = lick(t(A(x, y + math.sin(p + x) * 2)))[0]
        f.part("fire1" if i % 2 else "fire0", ell(q[0], q[1], 1.8, 1.8), vol=0)

    # the jar: dark bronze, narrowing to its foot, with a ridged ear each side
    for sgn in (-1, 1):
        def m(*v):
            return [(43 - sgn * (43 - x)) if i % 2 == 0 else x
                    for i, x in enumerate(v)]
        f.part("bronze1", t(S(*m(24, 30, 18, 38, 18, 50, 23, 58, 27, 48, 26, 36))))
        for y in (36, 41, 46, 51):
            line(Q(*m(18.5, y + 2, 22, y, 26, y + 1)), "bronze0")
            line(Q(*m(19, y + 1, 22, y - 1, 25, y)), "bronze3")
    f.part("bronze1",
           t(S(27, 28, 44, 27, 60, 28, 66, 34, 68, 44, 66, 53, 59, 62, 56, 72,
               55, 76, 32, 76, 30, 70, 23, 60, 19, 50, 20, 40, 23, 33)),
           ("bronze0", t(S(56, 30, 70, 44, 62, 60, 56, 76, 52, 68, 58, 50))),
           ("bronze2", t(S(24, 36, 31, 34, 28, 46, 30, 56, 24, 52))))
    f.soft("bronze0", t(S(50, 34, 60, 40, 58, 58, 52, 70)), "bronze1")
    # the flutes of the belly, each lit on one edge
    for x in (24, 28.5, 33, 53, 58, 62):
        bend = (x - 43) * 0.22
        line(Q(x, 34, x + bend, 50, 43 + (x - 43) * 0.52, 74), "bronze0")
        line(Q(x + 1.4, 36, x + bend + 1.4, 50, 43 + (x - 43) * 0.52 + 1.4, 70), "bronze2")
    f.grain("bronze3", "bronze2", t(S(22, 34, 32, 34, 30, 58, 22, 52)), 14, 100, 3, 3)
    f.grain("bronze2", "bronze1", t(S(28, 56, 58, 56, 54, 74, 32, 74)), 24, 95, 3, 5)
    # the neck: a dark collar, a bright rim and the open mouth
    f.part("bronze0", t(S(25, 21.5, 34, 20.5, 54, 20.5, 62, 21.5, 60, 29, 43, 30, 27, 29)))
    f.part("bronze4", t(A(40, 22.5, 56, 22.5, 55, 25.5, 41, 25.5)), vol=0)
    line(A(29, 23, 37, 23), "bronze2")
    line(Q(27, 28, 43, 29.5, 60, 28), "bronze3")
    for x in range(28, 61, 5):
        f.part("bronze2", t(E(x, 29.5, 1.4, 1.3)))
    f.part("ink", t(E(43.5, 21, 13, 1.8)), vol=0)
    # the foot
    f.part("bronze1", t(A(31, 71, 56, 71, 59, 77, 28, 77)))
    line(A(31, 73, 56, 73), "bronze3")
    line(A(30, 75.5, 57, 75.5), "bronze0")
    line(A(36, 73, 44, 73), "bronze4")
    # the dragon's face: crest, brows that meet in a V, long snout, fangs
    f.part("bronze3", t(S(39, 30, 45, 29, 48, 34, 43.5, 42, 39, 36)),
           ("bronze4", t(S(40, 31, 45, 31, 43, 37))))
    line(A(43.5, 31, 43.5, 40), "bronze2")
    for sgn in (-1, 1):
        def m(*v):
            return [(43.5 - sgn * (43.5 - x)) if i % 2 == 0 else x
                    for i, x in enumerate(v)]
        f.part("bronze3", t(A(*m(26, 33, 33, 37, 42, 45, 40, 48, 31, 43, 27, 38))),
               ("bronze4", t(A(*m(28, 35, 33, 38, 41, 45, 39, 44, 31, 40)))))
        for horn in (((33, 39), (27, 34), (21, 34)), ((31, 46), (25, 46), (22, 53))):
            a, mid, c = (m(*q) for q in horn)
            f.part("bronze2", t(C(a, mid, c, 3, 0.6)))
            line(Q(a[0], a[1] - 1, mid[0], mid[1] - 1, c[0], c[1]), "bronze4")
        eye = "fire3" if (w > 0.5 or b > 0.2) else "fire1"
        f.part("ink", t(A(*m(30, 44, 39, 48, 36, 53, 31, 50))), vol=0)
        f.part(eye, t(A(*m(31.5, 46, 37.5, 48.5, 35, 51, 32.5, 49.5))), vol=0, line=False)
        f.dot(*t(A(*m(35, 49)))[0], "ink")
        line(Q(*m(30, 54, 34, 57, 36, 62)), "bronze3")
        line(Q(*m(28, 52, 31, 58, 33, 66)), "bronze0")
        line(Q(*m(37, 56, 40, 58, 39, 61)), "bronze2")
        if b > 0.3 or w > 0.7:
            f.twinkle(t(A(*m(34, 48.5)))[0], "fire3", int(2 + 3 * b))
    f.part("bronze2", t(A(41, 45, 46, 45, 47, 56, 50, 60, 43.5, 63, 37, 60, 40, 56)),
           ("bronze3", t(A(42, 46, 44, 46, 44.5, 58, 42, 58))))
    for y in (48, 51, 54):
        line(Q(41.5, y, 43.5, y + 1.5, 45.5, y), "bronze1")
    line(A(43, 46, 43, 57), "bronze4")
    f.dot(*t(A(40.5, 60))[0], "ink")
    f.dot(*t(A(46.5, 60))[0], "ink")
    # the jaws, gaping as it pulls
    gape = 3 * w + 2 * b
    f.part("ink", t(S(34, 63, 43.5, 65, 53, 63, 50, 70 + gape, 43.5, 72 + gape,
                      37, 70 + gape)), vol=0)
    f.part("red0", t(S(39, 67 + gape * 0.5, 43.5, 66 + gape * 0.5, 48, 67 + gape * 0.5,
                       46, 70 + gape, 41, 70 + gape)), vol=0, line=False)
    line(A(43.5, 67 + gape * 0.5, 43.5, 69.5 + gape * 0.8), "ink")
    for x, long_ in ((36, 5), (39.5, 2.5), (43.5, 2), (47.5, 2.5), (51, 5)):
        f.part("bronze4", t(A(x - 1.1, 63.5, x + 1.1, 64, x, 63.5 + long_)), vol=0, line=False)
    for x, long_ in ((38, 4), (41.5, 2), (45.5, 2), (49, 4)):
        f.part("bronze4", t(A(x - 1, 71 + gape, x + 1, 71 + gape, x, 71 + gape - long_)),
               vol=0, line=False)


def necrofear_draw(f, p, w, b):
    bob = math.sin(p) * 1.8 - 3 * w + 2 * b

    def t(pts):
        return mv(pts, 0, bob)

    def part(colour, shape, *details, **kw):
        f.part(colour, t(shape), *[(c, t(s)) for c, s in details], **kw)

    def line(points, colour):
        f.line(t(points), colour)

    # the tall white light she stands in, licking upward
    swell = 1 + 0.06 * math.sin(p * 2) + 0.2 * b - 0.08 * w
    for k, col in ((1.0, "aura0"), (0.86, "aura1"), (0.66, "aura2")):
        f.part(col, t([(48 + (x - 48) * swell * k + math.sin(p * 2 + y * 0.21) * 1.6,
                        48 + (y - 48) * (1 + (k - 1) * 0.3))
                       for x, y in S(33, 2, 45, 2, 56, 14, 61, 34, 59, 60, 54, 80,
                                     26, 80, 21, 60, 20, 34, 24, 14)]),
               vol=0, line=False)
    aura = E(40, 40, 24, 42)
    f.soft("aura1", E(40, 40, 19, 36), "aura2")
    rise = (p / (2 * math.pi)) * 7
    for col, over, n, seed in (("aura2", "aura1", 40, 3), ("aura1", "aura0", 40, 4),
                               ("eye0", "aura0", 14, 5)):
        f.grain(col, over, mv(aura, 0, -rise), n, 95, 6, seed)
    # the purple blades at her back and feet, each with a bright edge
    wave = math.sin(p) * 1.5 + 4 * b
    for blade in (S(46, 36, 55 + wave, 26, 59 + wave, 22, 58 + wave, 34, 52, 46),
                  S(30, 58, 22 - wave, 55, 23 - wave, 68, 31, 80, 36, 76, 29, 66),
                  S(50, 66, 59 + wave, 57, 58 + wave, 70, 50, 80, 44, 78),
                  S(33, 66, 27 - wave, 70, 34, 80, 39, 80),
                  S(50, 40, 60 + wave, 36, 54, 46, 48, 48)):
        part("dress1", blade)
    for v in ((47, 40, 54 + wave, 30, 58 + wave, 23), (50, 44, 54, 38, 57 + wave, 30),
              (25 - wave, 57, 24 - wave, 68, 31, 78), (28, 62, 30, 72, 35, 76),
              (58 + wave, 59, 56, 70, 49, 78), (50, 46, 55, 42, 59 + wave, 37)):
        line(Q(*v), "aura1")
        line(Q(v[0] + 1.6, v[1] + 0.6, v[2] + 1.6, v[3] + 0.8, v[4] + 0.4, v[5] + 1.6), "dress0")
    # hips, the white keel and the jointed blue legs
    part("aura2", S(31, 50, 48, 50, 50, 62, 43, 80, 37, 80, 30, 62),
         ("dress1", A(40, 52, 44, 52, 41, 80, 39, 80)),
         ("aura1", A(30, 52, 35, 52, 37, 80, 33, 70)))
    line(A(42, 54, 40, 78), "aura1")
    for shape in (S(31, 58, 38, 60, 37, 66, 30, 68, 29, 63),
                  S(42, 63, 50, 58, 53, 62, 44, 70), S(33, 66, 37, 68, 37, 76, 34, 72),
                  S(43, 68, 47, 68, 45, 77, 42, 75)):
        part("shell1", shape)
    for v in ((31, 60, 34, 61, 36, 60), (44, 64, 47, 61, 51, 61), (34, 68, 35, 71, 36, 74)):
        line(Q(*v), "shell3")
    for x, y in ((33, 66), (44, 68)):
        part("shell2", E(x, y, 2.2, 2.2), ("shell0", E(x + 0.5, y + 0.5, 0.9, 0.9)))
    # the ribbed pale torso
    part("aura2", S(31, 24, 46, 24, 48, 34, 46, 44, 48, 52, 32, 52, 29, 42),
         ("aura1", A(40, 40, 47, 40, 47, 52, 40, 52)))
    for y in (40, 43, 46, 49):
        line(Q(32, y, 36, y + 2.4, 39, y + 1), "shell0")
        line(Q(32, y - 1, 36, y + 1.2, 39, y), "aura0")
        line(Q(40, y + 1, 43, y + 2, 46, y - 1), "aura0")
    line(A(39.5, 38, 39.5, 51), "shell0")
    # the doll in the crook of her arm: cracked skull, eyes, body
    rock = math.sin(p) * 1.2
    part("aura1", S(43 + rock, 49, 55 + rock, 49, 58 + rock, 57, 46 + rock, 56),
         ("dress1", A(48 + rock, 49, 56 + rock, 49, 57 + rock, 56, 50 + rock, 56)))
    part("aura2", E(49 + rock, 44, 8.4, 7, 15),
         ("aura1", E(52 + rock, 47, 5, 3.6, 15)))
    line(A(48 + rock, 37.5, 50 + rock, 40, 48.5 + rock, 42), "dress0")
    for x, y in ((46.5, 44.5), (52.5, 45.5)):
        part("ink", E(x + rock, y, 2, 1.9), vol=0, line=False)
        f.dot(*t(A(x + rock + 0.4, y))[0], "eye1" if w > 0.5 or b > 0.3 else "dress1")
    f.dot(*t(A(49.5 + rock, 47))[0], "dress0")
    line(Q(46 + rock, 49.5, 49.5 + rock, 48, 54 + rock, 50), "dress0")
    for x in (48, 50, 52):
        line(A(x + rock, 48.4, x + rock, 49.8), "dress0")
    # her arms, plated and jointed, cradling it
    part("shell2", C((30, 36), (20, 46), (27, 49), 5, 4.5))
    part("shell1", C((27, 49), (38, 55), (46, 49), 4.5, 3))
    line(Q(29, 37, 22, 44, 26, 48), "shell3")
    line(Q(29, 50, 37, 53, 45, 49), "shell3")
    for x, y, r in ((30, 36, 3), (25, 48, 2.6), (44, 50, 2)):
        part("shell2", E(x, y, r, r), ("shell0", E(x + 0.5, y + 0.5, r * 0.4, r * 0.4)))
    for dx in (0, 2.4, 4.8):
        part("shell2", C((43 + dx, 47), (47 + dx, 45), (48 + dx, 50), 1.6, 0.6))
    part("dress0", S(36, 50, 52, 50, 56, 56, 46, 58, 38, 56))
    line(Q(38, 52, 46, 56, 54, 52), "dress1")
    line(Q(40, 51, 46, 53, 52, 51), "aura1")
    # head: round orange eyes over a pale face, and the long blue crest
    part("aura2", S(31, 27, 34, 22, 42, 22, 46, 28, 46, 36, 42, 40, 34, 40, 30, 35),
         ("aura1", A(40, 22, 47, 28, 46, 38, 41, 40)))
    line(Q(31, 29, 34, 24, 37, 24), "shell2")
    line(Q(45, 29, 42, 24, 40, 24), "shell2")
    part("shell1", S(36.5, 8, 40.5, 8, 41.5, 20, 40.5, 32, 38.5, 36, 36.5, 32, 35.5, 20),
         ("shell2", A(36.5, 10, 38.5, 9, 38.5, 30, 36.8, 28)))
    for y in (14, 18, 22, 26):
        line(Q(36, y, 38.5, y + 1.6, 41, y), "shell0")
        line(A(36.5, y - 1, 38, y - 0.4), "shell3")
    part("shell2", E(38.5, 8.5, 4.4, 4.2), ("shell3", E(37.5, 7, 2.2, 2)))
    for horn in (((37, 16), (31, 16), (32, 11)), ((40, 16), (46, 16), (45, 11)),
                 ((36.5, 12), (33, 9), (34, 5)), ((40.5, 12), (44, 9), (43, 5))):
        part("shell1", C(*horn, 2.4, 0.7))
    for x in (33.5, 43):
        part("dress0", E(x, 33.5, 4, 4), vol=0)
        part("eye0", E(x, 33.5, 3.4, 3.4))
        part("eye1", E(x, 33, 2.4, 2.4), vol=0, line=False)
        f.dot(*t(A(x, 33.5))[0], "dress0")
        f.dot(*t(A(x - 1, 32))[0], "eye2")
        if w > 0.6 or b > 0.3:
            f.twinkle(t(A(x, 33))[0], "eye2", int(2 + 2 * b))
    line(A(36, 38.5, 41, 38.5), "dress0")
    for x in (37, 38.6, 40.2):
        line(A(x, 37.6, x, 39.6), "aura0")


def castle_draw(f, p, w, b):
    bob = math.sin(p) * 2 - 3 * w + 2 * b
    wide = 1 + 0.07 * b

    def t(pts):
        return [(48 + (x - 48) * wide, y + bob) for x, y in pts]

    def part(colour, shape, *details, **kw):
        f.part(colour, t(shape), *[(c, t(s)) for c, s in details], **kw)

    def line(points, colour):
        f.line(t(points), colour)

    # the crag the castle floats on: ledges of broken stone, roots hanging
    part("rock1", A(15, 47, 63, 47, 60, 56, 55, 58, 57, 65, 50, 64, 48, 72, 43, 68,
                    40, 78, 36, 68, 31, 73, 29, 63, 22, 66, 23, 58, 14, 56),
         ("rock0", A(39, 50, 63, 47, 55, 58, 57, 65, 50, 64, 40, 78)))
    for x in (19, 24, 29, 34, 40, 45, 50, 55):
        drip = 4 + 3 * math.sin(p * 2 + x) + 5 * b + (x % 3) * 2
        part("rock1", A(x - 1.6, 61, x + 1.6, 61, x + 0.6, 65, x + math.sin(p + x), 66 + drip))
        line(A(x - 0.8, 62, x + math.sin(p + x) * 0.5, 63 + drip), "rock2")
    for x, y, dx in ((12, 53, 14), (30, 55, 16), (48, 53, 14), (20, 61, 12), (38, 62, 14),
                     (33, 68, 9)):
        part("rock1", A(x, y, x + dx * 0.4, y - 1.6, x + dx, y + 0.4, x + dx * 0.8, y + 3,
                        x + 2, y + 2.6))
        line(A(x + 1, y, x + dx * 0.4, y - 1, x + dx - 1, y + 0.6), "rock2")
        line(A(x + 3, y + 3.4, x + dx * 0.8, y + 4), "rock0")
    f.grain("rock2", "rock1", t(A(14, 50, 63, 50, 50, 74, 29, 70)), 30, 70, 2, 7)
    f.grain("rock0", "rock1", t(A(14, 50, 63, 50, 50, 74, 29, 70)), 40, 95, 3, 8)
    # the rings of the platform, rimmed and panelled
    part("gold1", E(39, 47, 27, 4.6), ("gold0", E(39, 48.5, 22, 2.8)))
    part("gold1", E(39, 43, 19, 3.2), ("gold0", E(39, 44, 15, 1.8)))
    line(Q(13, 46, 39, 40.5, 65, 46), "gold3")
    part("gold2", A(17, 50, 61, 50, 62, 53.5, 16, 53.5),
         ("gold1", A(16, 52, 62, 52, 62, 54, 16, 54)))
    line(A(18, 50.6, 60, 50.6), "gold3")
    for x in range(20, 60, 4):
        line(A(x, 51.5, x, 53), "gold0")

    def spire(x, top, foot):
        part("gold1", A(x - 2, top + 11, x + 2, top + 11, x + 2, foot, x - 2, foot),
             ("gold0", A(x + 0.4, top + 11, x + 2.2, top + 11, x + 2.2, foot, x + 0.4, foot)))
        line(A(x - 1, top + 17, x - 1, foot - 1), "gold2")
        for y in range(top + 20, foot - 2, 6):
            line(Q(x - 2, y, x, y + 1, x + 2, y), "gold0")
            f.dot(*t(A(x - 0.4, y + 2.6))[0], "ink")
        part("gold2", A(x, top, x + 3.6, top + 11, x, top + 13, x - 3.6, top + 11),
             ("gold0", A(x, top, x + 3.6, top + 11, x, top + 13)))
        line(A(x - 0.4, top + 1.6, x - 2.6, top + 10.6), "gold3")
        part("gold2", E(x, top + 15, 3.2, 1.4))
        line(A(x - 2.4, top + 14.4, x, top + 14.2), "gold3")

    spire(9, 14, 52)
    spire(23, 12, 36)
    spire(34, 1, 26)
    spire(46, 2, 26)
    spire(60, 1, 50)
    # the arms that hold the seal, each a carved beam with its claws
    part("gold2", A(7, 37, 16, 33, 28, 30, 31, 36, 18, 39, 11, 43, 7, 42),
         ("gold1", A(7, 40, 30, 35, 31, 36, 11, 43)))
    part("gold2", A(49, 29, 62, 30, 72, 35, 73, 40, 66, 40, 60, 37, 48, 36),
         ("gold1", A(48, 34, 66, 37, 73, 40, 66, 40)))
    line(Q(8, 37.5, 17, 33.5, 27, 31), "gold3")
    line(Q(50, 30, 62, 31, 71, 35.5), "gold3")
    line(Q(12, 40, 20, 37, 29, 35), "gold0")
    line(Q(50, 34, 60, 34.5, 68, 38), "gold0")
    for x0, y0, x1, y1 in ((10, 42, 9, 47), (16, 39, 16, 44), (67, 40, 68, 45), (71, 40, 74, 44)):
        part("gold1", C((x0, y0), (x0 - 1, (y0 + y1) / 2), (x1, y1), 2.2, 0.4))
    part("gold1", A(25, 22, 53, 21, 56, 25, 23, 26))
    line(A(26, 22.6, 52, 21.6), "gold3")
    for x in range(27, 52, 4):
        line(A(x, 23.4, x, 25.2), "gold0")
    part("gold1", A(58, 30, 62, 30, 61, 50, 59.5, 50))
    # the seal and its character
    c = t(A(39, 33))[0]
    r = (12 + 1.2 * w + 2.4 * b) * ART
    f.part("gold2", ell(c[0], c[1], r, r))
    f.part("gold0", ell(c[0], c[1], r - 2.2, r - 2.2))
    for k in range(16):
        f.dot(*polar(c, k * 22.5 + p * 180 / math.pi / 4, r - 1.2), "gold3")
    f.part("ink", ell(c[0], c[1], r - 3.4, r - 3.4), vol=0)
    col = "glow2" if (w > 0.4 or b > 0 or math.sin(p) > 0.6) else "glow1"

    def stroke(x0, y0, x1, y1):
        for x in range(x0, x1 + 1):
            for y in range(y0, y1 + 1):
                f.dot(c[0] - 8 + x, c[1] - 8 + y, col)

    # the two doors of a gate, and the word for sound between them
    for x0 in (0, 10):
        for y in (0, 3, 6):
            stroke(x0, y, x0 + 6, y)
    stroke(0, 0, 1, 16)
    stroke(6, 0, 6, 6)
    stroke(10, 0, 10, 6)
    stroke(15, 0, 16, 16)
    stroke(8, 6, 8, 7)
    stroke(4, 8, 12, 8)
    stroke(6, 9, 6, 9)
    stroke(10, 9, 10, 9)
    stroke(4, 10, 12, 10)
    for y in (12, 14, 16):
        stroke(5, y, 11, y)
    stroke(5, 12, 5, 16)
    stroke(11, 12, 11, 16)
    if b > 0:
        for i in range(10):
            a = i * 36 + 18
            f.line([polar(c, a, r + 2), polar(c, a, r + 3 + 16 * b)], "glow1", on=False)


def pot_draw(f, p, w, b):
    laugh = math.sin(p * 2)
    squash = 1 + 0.02 * laugh - 0.09 * w + 0.03 * b
    gape = 1.0 * laugh + 6 * b + 2 * w
    lift = 0.8 * laugh + 1.4 * w - 0.5 * b  # cheeks
    opened = min(max((max(w, b) - 0.35) / 0.5, 0), 1)
    centre = 45

    def t(pts):
        return [(48 + (x - 48) / squash ** 0.6, 94 - (94 - y) * squash) for x, y in pts]

    def both(points, sgn):
        """Art points of the left half, mirrored for sgn 1."""
        return [(centre - sgn * (centre - x), y) for x, y in points]

    def part(colour, shape, *details, **kw):
        f.part(colour, t(shape), *[(c, t(s)) for c, s in details], **kw)

    def line(points, colour, on=True):
        f.line(t(points), colour, on=on)

    def curve(sgn, a, m, c, w0, w1, colour="blue1", shine="blue2"):
        """A raised curl of the pot's blue ornament, lit along its spine."""
        a, m, c = both((a, m, c), sgn)
        part(colour, C(a, m, c, w0, w1))
        line(Q(a[0], a[1], m[0], m[1] - 0.6, c[0], c[1]), shine)

    # the handle: one piece, swinging about where it joins the neck
    swing = 3 * math.sin(p) + 7 * b - 4 * w

    def h(pts):
        return rot(pts, A(27, 17)[0], swing)

    for a, m, c, w0, w1 in (((28, 17), (20, 14), (16, 7), 6, 6),
                            ((17, 8), (11, 0), (4, 5), 5.5, 5.5),
                            ((5, 4), (-2, 10), (4, 20), 5, 5.5),
                            ((3, 19), (13, 25), (11, 33), 5.5, 5),
                            ((11, 32), (10, 41), (3, 43), 5, 4),
                            ((4, 43), (1, 41), (5, 37), 4, 1.5)):
        part("blue1", h(C(a, m, c, w0, w1)))
    for v in ((26, 15, 20, 11, 16, 5), (16, 5, 9, 0, 4, 7), (3, 8, 0, 14, 4, 19),
              (5, 21, 13, 26, 11, 33), (11, 34, 9, 40, 4, 42)):
        line(h(Q(*v)), "blue2")
    line(h(Q(14, 4, 9, 2, 5, 6)), "blue3")
    line(h(Q(2, 10, 2, 15, 6, 20)), "blue0")
    part("blue0", h(C((19, 13), (12, 12), (9, 17), 3.5, 1)))

    # neck, with its ribbed pale band
    part("green2", S(29, 6, 45, 5, 61, 6, 65, 13, 67, 20, 45, 22, 23, 20, 26, 13),
         ("green1", A(55, 6, 61, 6, 67, 20, 56, 20)),
         ("green3", A(31, 7, 53, 7, 55, 17, 29, 17)),
         ("green4", A(37, 8, 49, 8, 49, 16, 36, 16)))
    for x in range(32, 60, 4):
        lean = (x - centre) * 0.14
        line(A(x, 8, x + lean, 16), "tooth0")
        line(A(x + 1, 9, x + 1 + lean, 15), "green4")
    line(Q(27, 17, 45, 16, 63, 17), "tooth0")
    line(Q(29, 8, 45, 7, 60, 8), "green1")
    # the mouth of the pot
    part("blue2", S(27, 1.5, 36, 0.8, 54, 0.8, 63, 1.5, 62, 6, 54, 7, 36, 7, 28, 6),
         ("blue1", A(27, 4.5, 63, 4.5, 62, 8, 28, 8)),
         ("blue3", A(31, 1, 52, 1, 50, 3, 33, 3)))
    gleam = 30 + (p / (2 * math.pi) * 30) % 30
    line(A(gleam, 2, gleam + 4, 2), "tooth1")

    # the body
    part("green2", S(24, 22, 45, 20.5, 66, 22, 71, 28, 72, 36, 76, 46, 72, 57,
                     64, 65, 59, 71, 45, 73, 31, 71, 25, 65, 17, 57, 13, 47,
                     18, 36, 19, 28),
         ("green1", S(64, 24, 72, 36, 76, 48, 68, 62, 58, 71, 46, 73, 60, 62, 68, 48)),
         ("green3", S(24, 25, 33, 22, 30, 30, 21, 38, 19, 32)))
    f.soft("green1", t(S(58, 24, 68, 36, 68, 52, 56, 68, 66, 50, 62, 34)), "green2")
    f.soft("green3", t(S(22, 34, 38, 22, 34, 34, 20, 48)), "green2")
    # the collar under the mouth
    part("blue2", S(22, 19, 33, 18, 57, 18, 68, 19, 68, 22.5, 57, 23.5, 33, 23.5, 22, 22.5),
         ("blue1", A(22, 21.5, 68, 21.5, 68, 24, 22, 24)),
         ("blue3", A(27, 18, 45, 18, 43, 20, 29, 20)))

    for sgn in (-1, 1):
        def m(*v):
            return both(list(zip(v[::2], v[1::2])), sgn)

        def S_(*v):
            return smooth(A(*[n for xy in m(*v) for n in xy]))

        lit, dim = ("green3", "green1") if sgn < 0 else ("green2", "green0")
        # the cheek, a round fold pushed up by the grin
        cheek = [(x, y - lift) for x, y in m(19, 34, 25, 31, 31, 35, 30, 41, 24, 46, 18, 43)]
        part(lit, smooth(A(*[n for xy in cheek for n in xy])))
        line(A(*[n for xy in cheek[1:4] for n in xy]), "green4")
        line(Q(*[n for xy in m(17, 43, 22, 49, 27, 45) for n in xy]), dim)
        line(Q(*[n for xy in m(16, 38, 17, 31, 23, 28) for n in xy]), "green0")

        # the eye socket: a great dark ring, open or shut
        ex = centre - sgn * (centre - 33)
        part("green0", E(ex, 29.5, 8.8, 8.2), vol=0)
        part("green2", E(ex, 29.8, 7.4, 6.9), ("green3", E(ex - 1.5, 27, 4.5, 3)))
        ring = ell(ex * ART, 29.6 * ART, 8.2 * ART, 7.6 * ART)
        f.line(t(ring + ring[:1]), "ink")
        if opened > 0:
            high = 1.2 + 3.6 * opened
            part("ink", E(ex, 31, 6.6, high + 0.8), vol=0, line=False)
            part("tooth1", E(ex, 31, 5.6, high), vol=0, line=False)
            part("lip1", E(ex - sgn * 0.8, 31, 2.6, min(2.6, high)), vol=0, line=False)
            part("lip0", E(ex - sgn * 0.8, 31, 1.2, min(1.6, high)), vol=0, line=False)
            f.dot(*t(A(ex - sgn * 0.8 - 1, 30))[0], "tooth1")
            line(Q(ex - 6, 30 - high, ex, 26.5 - high, ex + 6, 30 - high), "green0")
        else:
            part("lip2", S(ex - 6, 30, ex, 26.5, ex + 6, 30, ex, 29), vol=0, line=False)
            line(Q(ex - 6, 31, ex, 26, ex + 6, 31), "lip1")
            for dy in (0, 0.9):
                line(Q(ex - 6.5, 32 + dy, ex, 28 + dy, ex + 6.5, 32 + dy), "ink")
            line(Q(ex - 5.5, 34.5, ex, 31.5, ex + 5.5, 34.5), "green0")
            line(Q(ex - 5, 36, ex, 33.5, ex + 5, 36), "green4")
        # the brow, lifting as it gloats
        a, mid, c = m(22, 27 - w, 31, 17.5 - 2 * w, 43, 27 - w)
        part("green3", C(a, mid, c, 1.5, 3.5))
        line(Q(a[0], a[1] - 1, mid[0], mid[1] - 1, c[0], c[1] - 1), "green4")
        line(Q(*[n for xy in m(31, 37, 36, 38.5, 39, 35) for n in xy]), "green0")

    # furrows between the eyes and the squat nose
    for x, top, low in ((43, 22, 28), (45, 21, 27), (47, 22, 28)):
        line(A(x, top, x + (x - 45) * 0.4, low), "green0")
    part("green2", S(42, 30, 45, 28, 48, 30, 50.5, 36, 48, 39, 45, 38, 42, 39, 39.5, 36),
         ("green3", S(43, 30, 45.5, 29, 46, 35, 43, 36)),
         ("green4", A(44, 30, 45.5, 30, 45.5, 33, 44, 33)))
    line(A(41, 37.5, 43, 36.5), "ink")
    line(A(49, 37.5, 47, 36.5), "ink")
    for sgn in (-1, 1):
        line(Q(45 + sgn * 2, 40, 45 + sgn * 6, 41.5, 45 + sgn * 9, 40), "green0")
        line(Q(45 + sgn * 5, 34, 45 + sgn * 9, 39, 45 + sgn * 15, 40), "green3")
        line(Q(45 + sgn * 2, 41.5, 45 + sgn * 3, 42.5, 45 + sgn * 2, 43), "green4")

    # the blue ornament curling round the chin
    sway = math.sin(p) * 1.2
    for sgn in (-1, 1):
        green = "green3" if sgn < 0 else "green2"
        curve(sgn, (17, 37), (20, 46), (15, 56), 1.5, 5)
        curve(sgn, (14, 51), (14, 66), (29, 69), 5, 4.5)
        curve(sgn, (28, 69), (38, 72), (44, 67), 4.5, 3)
        curve(sgn, (44, 68), (45, 60), (38 - sway, 60.5), 3.5, 3)
        curve(sgn, (39 - sway, 60.5), (33 - sway, 63), (38 - sway, 65.5), 3, 1.5)
        curve(sgn, (21, 62), (15, 52), (22 + sway, 47), 3.5, 1.2)
        curve(sgn, (26, 68), (22, 61), (30 + sway, 58), 3, 1)
        curve(sgn, (13, 49), (9, 44), (12 - sway, 40), 2.5, 1)
        line(Q(*[n for xy in both(((20, 60), (28, 66), (36, 66)), sgn) for n in xy]), green)
    part("blue2", E(45, 65, 1.6, 2.4), ("blue3", E(44.4, 64, 0.8, 0.9)))
    # the grin: upper lip, the dark of the mouth, teeth, tongue, lower lip
    drop = gape
    part("ink", S(24, 40.5, 34, 43.5, 45, 44, 56, 43.5, 66, 40.5, 62, 51 + drop * 0.5,
                  55, 54 + drop, 45, 56.5 + drop, 35, 54 + drop, 28, 51 + drop * 0.5), vol=0)
    if drop > 2:
        part("lip1", S(35, 53 + drop * 0.5, 45, 50 + drop * 0.6, 55, 53 + drop * 0.5,
                       50, 55 + drop * 0.8, 45, 56 + drop * 0.8, 40, 55 + drop * 0.8),
             ("lip2", E(41, 53 + drop * 0.65, 3, 1.5)), vol=0, line=False)
        line(A(45, 51 + drop * 0.6, 45, 54.5 + drop * 0.7), "lip0")
    # upper teeth, each its own, longest in the middle
    edges = (29, 33, 36.5, 40, 43.3, 46.7, 50, 53.5, 57, 61)
    for i, (x0, x1) in enumerate(zip(edges, edges[1:])):
        mid = 1 - abs(i - 4) / 4
        top = 44 + 1.6 * mid
        low = 48.5 + 3 * mid
        part("tooth1", A(x0, top - 0.6, x1, top - 0.6, x1, low - 1, (x0 + x1) / 2, low,
                         x0, low - 1), ("tooth0", A(x0, top - 1, x1, top - 1, x1, top + 1, x0, top + 1)),
             vol=0, line=False)
    for i, x in enumerate(edges[1:-1]):
        line(A(x, 44, x, 48 + 3 * (1 - abs(i - 3.5) / 4)), "ink")
    line(Q(29, 46, 45, 49, 61, 46), "tooth0")
    # lower teeth ride the jaw
    edges = (33, 36.5, 40, 43.3, 46.7, 50, 53.5, 57)
    for i, (x0, x1) in enumerate(zip(edges, edges[1:])):
        mid = 1 - abs(i - 3) / 3
        low = 51.5 + 2 * mid + drop * 0.85
        top = low - 2.6 - 0.6 * mid
        part("tooth1", A(x0, top + 0.8, (x0 + x1) / 2, top, x1, top + 0.8, x1, low, x0, low),
             ("tooth0", A(x0, low - 1.2, x1, low - 1.2, x1, low + 1, x0, low + 1)),
             vol=0, line=False)
    for i, x in enumerate(edges[1:-1]):
        low = 51.5 + 2 * (1 - abs(i - 2.5) / 3) + drop * 0.85
        line(A(x, low - 3, x, low), "ink")
    # lips: red rims with a wet pink edge
    for sgn in (-1, 1):
        a, mid, c = both(((22, 39), (31, 45.5), (46, 44)), sgn)
        part("lip1", C(a, mid, c, 1.5, 3))
        line(Q(a[0], a[1] - 0.5, mid[0], mid[1] - 1, c[0], c[1] - 0.8), "lip2")
        a, mid, c = both(((23, 39.5), (27, 52 + drop * 0.8), (46, 56.5 + drop)), sgn)
        part("lip1", C(a, mid, c, 2, 4.5))
        line(Q(a[0] + sgn * -1, a[1] + 3, mid[0], mid[1] + 0.5, c[0], c[1] + 0.8), "lip2")
        line(Q(a[0], a[1] + 1, mid[0] - sgn * 2.5, mid[1] - 3, c[0], c[1] - 2.5), "lip0")
        line(Q(*[n for xy in both(((20, 37), (21, 41), (25, 39)), sgn) for n in xy]), "green0")
    part("lip2", S(36, 55 + drop, 45, 54.5 + drop, 54, 55 + drop, 45, 58 + drop),
         vol=0, line=False)

    # the foot
    part("blue2", S(31, 71.5, 45, 70.5, 59, 71.5, 62, 75, 59, 77.5, 45, 79, 31, 77.5, 28, 75),
         ("blue1", A(28, 75.5, 62, 75.5, 62, 80, 28, 80)),
         ("blue3", A(31, 72, 50, 72, 46, 74, 33, 74)))

    if b > 0:
        for i in range(7):
            q = polar(A(45, 3)[0], 200 + i * 23, 6 + 18 * b)
            f.twinkle(q, "tooth1", 2)


def beckon_draw(f, p, w, b):
    clench = w - 1.1 * b
    reach = -6 * w + 9 * b

    def t(pts):
        return mv(pts, reach * 0.8 + math.sin(p) * 0.8, -reach * 0.6 + math.cos(p))

    def line(points, colour):
        f.line(t(points), colour)

    # the rushing dark: blue streaks, turning to red toward the lower left
    flow = (p / (2 * math.pi)) * 9
    f.part("blue0", E(40, 40, 40, 40), vol=0, line=False)
    f.soft("void0", S(52, 40, 80, 30, 80, 70, 50, 80), "blue0")
    f.part("glare0", S(0, 24, 24, 34, 50, 56, 56, 80, 20, 80, 2, 66), vol=0, line=False)
    f.soft("glare0", S(0, 10, 34, 26, 66, 62, 62, 80, 30, 50), "blue0")
    f.grain("blue1", "blue0", E(40, 40, 40, 40), 110, 145, 9, 3)
    f.grain("ink", "blue0", E(40, 40, 40, 40), 30, 145, 8, 8)
    f.grain("blue1", "glare0", E(40, 40, 40, 40), 50, 145, 8, 6)
    f.grain("bone1", "glare0", E(40, 40, 40, 40), 30, 145, 7, 9)
    # the red heart it drags things to
    swell = 1 + 0.06 * math.sin(p * 2) + 0.2 * b
    f.part("glare1", E(6, 74, 25 * swell, 22 * swell), vol=0, line=False)
    f.soft("glare0", E(6, 74, 29 * swell, 26 * swell), "blue0")
    f.soft("glare1", E(6, 74, 31 * swell, 28 * swell), "glare0")
    f.part("glare2", E(3, 78, 14 * swell, 12 * swell), vol=0, line=False)
    f.soft("glare2", E(4, 76, 20 * swell, 17 * swell), "glare1")
    for i in range(9):
        k = (p / (2 * math.pi) + i * 0.29) % 1
        x, y = 22 + i * 6, 78 - (i % 3) * 9
        sx, sy = x + 16 * (1 - k), y - 13 * (1 - k)
        f.part(("bone2", "glare1", "bone3")[i % 3],
               C((sx + 8, sy - 7), (sx + 4, sy - 3), (sx, sy), 2.4, 0.4),
               vol=0, line=False)
    f.grain("bone2", "glare0", S(30, 40, 70, 56, 66, 80, 40, 70), 26, 140, 6, 12)
    f.grain("blue1", "glare0", S(10, 20, 80, 20, 80, 80, 40, 80), 60, 143, 11, 21)
    f.grain("glare0", "blue0", E(40, 40, 40, 40), 50, 143, 10, 22)
    f.grain("blue0", "glare0", E(40, 40, 40, 40), 50, 143, 9, 23)
    # the arm from the top corner: red plates between bone ribs
    f.part("red1", t(A(54, 4, 62, -2, 82, -2, 82, 14, 72, 28, 66, 22)),
           ("red0", t(A(70, 16, 82, 6, 82, 14, 72, 28))))
    for a, c in (((58, 1), (70, 20)), ((66, -2), (76, 16)), ((74, -2), (81, 8))):
        mid = ((a[0] + c[0]) / 2 + 2, (a[1] + c[1]) / 2 - 2)
        f.part("bone2", t(C(a, mid, c, 2.4, 2.4)))
        line(Q(a[0], a[1], mid[0], mid[1], c[0], c[1]), "bone3")
        line(Q(a[0] + 4, a[1], mid[0] + 4, mid[1], c[0] + 3, c[1] - 1), "red2")
        line(Q(a[0] - 2, a[1] + 1, mid[0] - 2, mid[1] + 1, c[0] - 2, c[1] + 1), "ink")
    # the hole it holds open, a dim hollow
    f.part("void0", t(E(50, 27, 16, 11.5, 8)), ("void1", t(E(47, 25, 11, 7, 8))), vol=0)
    f.soft("void1", t(E(48, 26, 14, 9, 8)), "void0")
    f.grain("void0", "void1", t(E(47, 25, 11, 7, 8)), 14, 30, 3, 2)

    def segment(a, c, width):
        dx, dy = c[0] - a[0], c[1] - a[1]
        n = math.hypot(dx, dy) or 1
        m = ((a[0] + c[0]) / 2 - dy / n * 2, (a[1] + c[1]) / 2 + dx / n * 2)
        f.part("red1", t(C(a, m, c, width, width * 0.8)),
               ("red2", t(C(a, (m[0], m[1] - 1), c, width * 0.35, width * 0.3))))
        line(Q(a[0], a[1] + width * 0.25, m[0], m[1] + width * 0.3, c[0], c[1] + width * 0.2),
             "red0")
        line(Q(a[0], a[1] - 1.5, m[0], m[1] - 1.8, c[0], c[1] - 1.5), "bone3")
        f.part("bone2", t(E(c[0], c[1], width * 0.55, width * 0.55)),
               ("bone1", t(E(c[0] + 0.8, c[1] + 0.8, width * 0.4, width * 0.4))),
               ("red1", t(E(c[0], c[1], width * 0.27, width * 0.27))))
        f.dot(*t(A(c[0] - width * 0.25, c[1] - width * 0.25))[0], "bone3")

    # fingers over the top of the hole and down its far side
    top = ((60, 10), (50, 9), (40, 12), (31, 16 + 2 * clench), (23, 22 + 4 * clench))
    for i in range(4):
        segment(top[i], top[i + 1], 8.5 - i * 0.8)
    segment((62, 12), (68, 24), 9)
    segment((68, 24), (70, 34), 8)
    segment((70, 34), (64, 44 - 3 * clench), 7)
    segment((40, 14), (32, 25 + 3 * clench), 6)
    segment((32, 25 + 3 * clench), (21, 28 + 6 * clench), 5)
    # pale claws that hang from the fingertips
    wig = math.sin(p) * 1.5
    for a, m, c in (((23, 22 + 4 * clench), (13, 27), (12 + wig + 6 * clench, 43 + 2 * clench)),
                    ((22, 29 + 6 * clench), (16, 36), (19 - wig + 7 * clench, 50)),
                    ((27, 27 + 5 * clench), (24, 37), (29 + wig + 5 * clench, 46)),
                    ((64, 44 - 3 * clench), (62, 52), (52 + wig - 4 * clench, 54 - 6 * clench)),
                    ((67, 38), (70, 47), (62 - wig - 3 * clench, 50 - 4 * clench))):
        f.part("bone2", t(C(a, m, c, 4.6, 0.4)),
               ("bone1", t(C((a[0] + 1.4, a[1]), (m[0] + 1.8, m[1]), c, 1.6, 0.2))))
        line(Q(a[0] - 0.8, a[1], m[0] - 0.8, m[1], c[0], c[1]), "bone3")


# not one of the shows: tools/mods/gen_pot_frames.py plays it
FIGURE_POT = (Palette(green=[(24, 80, 32), (48, 144, 48), (88, 208, 56), (160, 240, 88),
                           (232, 248, 112)],
                    blue=[(32, 24, 104), (80, 72, 208), (104, 144, 248), (192, 232, 255)],
                    lip=[(120, 16, 48), (216, 40, 88), (248, 120, 152)],
                    tooth=[(184, 152, 72), (248, 240, 144)]), pot_draw)

FIGURES = {
    "Jar": (Palette(bronze=[(48, 16, 16), (104, 48, 32), (168, 96, 56), (224, 160, 104),
                            (255, 232, 200)],
                    fire=[(224, 80, 32), (240, 128, 56), (255, 188, 140),
                          (255, 240, 236)],
                    blue=[(72, 56, 160), (80, 104, 208), (72, 168, 240), (192, 232, 255)],
                    red=[(184, 40, 56)]), jar_draw),
    "Necrofear": (Palette(aura=[(200, 152, 192), (200, 192, 232), (248, 244, 255)],
                          shell=[(16, 80, 152), (24, 128, 200), (80, 184, 240),
                                 (192, 240, 255)],
                          dress=[(72, 16, 112), (136, 40, 168)],
                          eye=[(184, 56, 120), (248, 144, 48), (255, 232, 144)]),
                  necrofear_draw),
    "Castle": (Palette(gold=[(64, 64, 24), (128, 128, 56), (208, 208, 104), (248, 248, 168)],
                       rock=[(24, 24, 16), (56, 56, 32), (96, 96, 56)],
                       glow=[(48, 104, 144), (104, 184, 216), (184, 240, 255)]),
               castle_draw),
    "Beckon": (Palette(red=[(120, 8, 16), (200, 24, 40), (248, 80, 80)],
                       bone=[(112, 88, 112), (152, 128, 152), (208, 192, 200),
                             (248, 236, 240)],
                       void=[(48, 36, 44), (80, 64, 68)],
                       blue=[(40, 24, 184), (104, 72, 232)],
                       glare=[(152, 64, 152), (240, 48, 56), (248, 112, 32)]),
               beckon_draw),
}
