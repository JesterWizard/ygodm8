"""Raigeki, Stop Defense, Heavy Storm, Final Destiny, Cyclon Laser and
Torrential Tribute, traced over their card art (all coordinates are art
pixels). See figures_fire.py for what draw(f, p, w, b) takes."""
import math

from figlib import ART, A, C, E, Q, S, Z, Palette, mv, polar, rot


def raigeki_draw(f, p, w, b):
    step = int(p * 8 / (2 * math.pi) + 0.5)
    # the dark violet sky the bolts tear through
    f.part("sky0", S(4, 4, 24, 0, 56, 0, 76, 6, 80, 36, 76, 66, 62, 78, 18, 78,
                     4, 66, 0, 32), vol=0, line=False)
    for x in (10, 20, 56, 72):
        f.part("sky1", Z(5, 2, x, 2, x + 4, 30, x + 12, 56), vol=0, line=False)
    fat = 0.82 + 0.16 * math.sin(p * 2) + 0.5 * b - 0.35 * w

    def bolt(wide, *v):
        j = []
        for i in range(0, len(v), 2):
            move = ((step * 3 + i) % 5 - 2) * 0.8 if 0 < i < len(v) - 2 else 0
            j += [v[i] + move, v[i + 1]]
        f.part("sky2", Z((wide + 4) * fat, 3 * fat, *j), vol=0, line=False)
        f.part("bolt0", Z((wide + 1.6) * fat, 1.6 * fat, *j), vol=0, line=False)
        f.flat("bolt1", Z(wide * fat, 1 * fat, *j))
        f.flat("bolt3", Z(wide * 0.45 * fat, 0.6, *j))

    bolt(3, 0, 12, 6, 24, 11, 31, 17, 41, 24, 48, 27, 58, 35, 68)
    bolt(2.6, 0, 40, 9, 46, 13, 52, 22, 56, 26, 64, 36, 69)
    bolt(3, 64, 0, 62, 17, 70, 25, 63, 30, 64, 40, 55, 46, 53, 56, 44, 68)
    bolt(3, 80, 27, 74, 36, 75, 44, 68, 52, 68, 60, 58, 66, 46, 71)
    bolt(2.6, 45, 14, 48, 30, 44, 40, 48, 48, 43, 58, 42, 68)
    bolt(10, 36, 0, 39, 10, 33, 22, 38, 34, 34, 48, 39, 58, 38, 70)
    # the burst where they all meet the ground
    r = 1 + 0.08 * math.sin(p * 3) + 0.28 * b - 0.2 * w

    def burst(k, col):
        pts = (2, 66, 20, 66, 16, 54, 29, 62, 29, 48, 36, 62, 44, 50, 45, 63,
               60, 55, 54, 66, 77, 62, 60, 72, 46, 78, 26, 77, 16, 71)
        f.part(col, A(*[38 + (v - 38) * r * k if i % 2 == 0 else
                        71 + (v - 71) * r * k for i, v in enumerate(pts)]),
               vol=0, line=False)

    burst(1.06, "bolt0")
    burst(0.9, "bolt1")
    burst(0.66, "bolt2")
    burst(0.4, "bolt3")
    f.part("bolt2", E(17, 43, 2.4 * fat, 2.4 * fat), vol=0)


def stop_defense_draw(f, p, w, b):
    breathe = math.sin(p) * 0.7
    stagger = 4 * b - 2 * w

    def t(pts):
        return rot(mv(pts, stagger, breathe + 1.5 * w - stagger * 0.5), (48, 90), 4 * b)

    # the violet burst behind
    for i in range(14):
        a = i * 360 / 14 + 8
        f.part("back%d" % (i % 2), [A(40, 40)[0], polar(A(40, 40)[0], a - 9, 50),
                                    polar(A(40, 40)[0], a + 9, 50)], vol=0, line=False)
    # the arm at the left, bladed
    f.part("blue1", t(S(20, 30, 27, 34, 24, 46, 16, 56, 10, 62, 7, 56, 12, 44)),
           ("blue2", t(A(18, 34, 23, 36, 12, 56, 9, 55))))
    for blade in (A(14, 50, 22, 52, 5, 73), A(20, 52, 27, 55, 17, 73),
                  A(26, 56, 30, 58, 24, 70)):
        f.part("blue3", t(blade), ("blue2", t(A(22, 52, 27, 55, 17, 73))))
    # hips and legs
    f.part("blue1", t(S(26, 52, 46, 50, 48, 66, 40, 74, 30, 66)),
           ("blue0", t(A(36, 56, 46, 52, 46, 66, 40, 72))))
    f.part("blue2", t(S(44, 52, 62, 50, 70, 62, 72, 72, 58, 74, 48, 66)),
           ("blue1", t(A(56, 54, 70, 62, 72, 74, 60, 72))))
    f.part("blue3", t(S(47, 62, 56, 64, 62, 75, 52, 76)))
    f.part("blue3", t(S(28, 66, 36, 60, 34, 74, 26, 76)))
    # torso and collar
    f.part("blue2", t(S(24, 26, 38, 24, 52, 24, 54, 40, 46, 56, 30, 54, 24, 42)),
           ("blue1", t(A(24, 30, 31, 34, 30, 54, 24, 44))),
           ("blue3", t(A(36, 30, 50, 30, 45, 46, 38, 40))))
    f.part("red1", t(S(17, 22, 23, 20, 26, 28, 24, 34, 18, 32)))
    f.part("blue2", t(S(18, 12, 26, 8, 31, 14, 30, 24, 20, 24, 14, 18)),
           ("blue1", t(A(14, 18, 24, 14, 26, 24, 18, 23))))
    f.part("red1", t(S(30, 21, 38, 25, 45, 20, 48, 24, 40, 30, 31, 27)))
    # helmet: blue crown, white cheek, black visor over the face
    f.part("skin1", t(S(34, 15, 43, 14, 43, 22, 38, 25, 34, 21)))
    f.part("blue2", t(S(27, 9, 30, 2, 37, -1, 43, 2, 45, 8, 40, 11, 33, 12, 29, 18)),
           ("blue1", t(A(27, 8, 31, 3, 32, 16, 28, 18))))
    f.part("white1", t(S(41, 2, 47, 8, 47, 19, 44, 23, 42, 14, 38, 9)))
    f.part("ink", t(A(31, 13, 36, 11, 43, 10, 42, 15, 36, 16, 32, 18)), vol=0)
    f.dot(*t(A(37, 18))[0], "ink")
    f.line(t(A(37, 22, 41, 21)), "skin0")
    # the white pauldron, the shield boss and the rod behind it
    f.part("white1", t(S(47, 24, 55, 19, 64, 20, 71, 32, 73, 42, 62, 41, 54, 34,
                         48, 35)), ("white0", t(A(58, 30, 70, 34, 73, 42, 62, 40))))
    f.part("blue2", t(S(52, 36, 68, 38, 70, 52, 62, 60, 50, 54, 46, 44)),
           ("blue1", t(A(62, 40, 72, 42, 68, 58, 60, 56))))
    f.part("gold0", t(A(56.5, 27, 59.5, 27, 59.5, 67, 56.5, 67)))
    f.part("gold1", t(E(58, 29, 2.2, 3)))
    f.part("gold1", t(E(57, 43.5, 9.6, 9.6)))
    f.part("blue2", t(E(57, 43.5, 7.6, 7.6)), ("blue1", t(E(58, 45, 5.5, 5.5))))
    f.part("gold1", t(E(57, 43.5, 3, 3)))
    f.dot(*t(A(56, 42.5))[0], "white1")
    f.part("gold1", t(A(65, 42.5, 70, 43.5, 65, 45)))
    # the white cross struck over everything
    grow = 1 + 0.02 * math.sin(p * 2) + 0.07 * b - 0.05 * w

    def bar(x0, y0, x1, y1):
        pts = [(40 + (x - 40) * grow, 39 + (y - 39) * grow)
               for x, y in ((x0, y0), (x1, y1))]
        f.part("white1", Z(4.6, 4.6, *pts[0], *pts[1]), vol=0)

    bar(6, 6, 73, 72)
    bar(72, 5, 8, 73)
    if b > 0.5:
        for q in ((6, 6), (73, 72), (72, 5), (8, 73), (40, 39)):
            f.twinkle(A(*q)[0], "white1", int(2 + 3 * b))


def heavy_storm_draw(f, p, w, b):
    centre = (34, 29)
    swell = 1 + 0.02 * math.sin(p * 2) + 0.05 * b - 0.05 * w
    # the whirlpool of wind, pale at its eye
    f.part("wind0", E(40, 40, 40 * swell, 39 * swell), vol=0)
    for n, (r, col) in enumerate(((37, "wind1"), (32, "wind0"), (28, "wind1"),
                                  (24, "wind2"), (20, "wind1"), (17, "wind3"),
                                  (13, "wind2"), (10, "wind3"))):
        q = (centre[0] + (37 - r) * 0.04 + math.cos(p + n) * 0.8,
             centre[1] + (37 - r) * 0.04 + math.sin(p + n) * 0.8)
        f.part(col, E(q[0], q[1], r * swell, r * 0.92 * swell), vol=0, line=False)
    turn = p * 180 / math.pi
    for i in range(22):
        a = i * 67 + turn * (1 + (i % 3 == 0))
        r = 12 + (i * 11) % 30
        f.line([polar(A(*centre)[0], a + k * 9, r * ART + k * 0.6) for k in range(5)],
               ("wind3", "wind0", "ink")[i % 3])
    # splinters caught in the eye
    black = rot(S(27, 20, 31, 16, 34, 18, 38, 14, 36, 20, 40, 22, 33, 22, 28, 25),
                A(33, 20)[0], 30 * math.sin(p) + 60 * b)
    f.flat("ink", black)
    f.flat("ink", E(36 + 2 * math.sin(p), 32 + 2 * math.cos(p), 1.6, 2))

    # debris circling: brown slabs and black stones where the art has them
    def rock(x, y, r, col, n):
        dx, dy = x - centre[0], y - centre[1]
        a = math.sin(p + n) * 7 + 22 * b - 10 * w
        x, y = rot([(x, y)], centre, a)[0]
        f.part(col, rot(A(x - r, y + r * 0.4, x - r * 0.3, y - r, x + r, y - r * 0.6,
                          x + r * 0.5, y + r * 0.7, x - r * 0.2, y + r),
                        A(x, y)[0], a * 3 + n * 40), ("rock0", A(x, y, x + r, y - r,
                                                                  x + r, y + r)))

    for n, (x, y, r, col) in enumerate((
            (10, 16, 7, "rock2"), (20, 42, 6.5, "rock0"), (22, 54, 5, "rock0"),
            (47, 8, 8, "rock2"), (60, 19, 7, "rock2"), (14, 68, 7, "rock1"),
            (42, 24, 2, "rock1"), (31, 49, 1.6, "rock1"))):
        rock(x, y, r, col, n)

    # the man in red, thrown head downwards
    c = A(60, 50)[0]
    turn = 10 * math.sin(p) + 25 * b - 14 * w
    lift = -3 * b + math.sin(p) * 1.5

    def t(pts):
        return mv(rot(pts, c, turn), 0, lift)

    flail = math.sin(p * 2) * 2.5
    f.part("coat0", t(C((60, 36), (72, 26), (78 + flail, 34), 9, 5)))
    f.part("ink", t(E(78 + flail, 36, 3.6, 2.6, 30)), vol=0)
    f.part("coat1", t(C((56, 38), (64, 28), (70 - flail, 30), 10, 7)))
    f.part("ink", t(S(56, 30, 66, 29, 72, 34, 62, 40)), vol=0)
    f.part("coat2", t(S(47, 36, 56, 32, 62, 40, 62, 54, 57, 62, 49, 60, 46, 48)),
           ("coat1", t(A(55, 34, 64, 42, 62, 58, 55, 62))))
    f.part("coat1", t(C((58, 46), (70, 42), (76, 52 + flail), 7, 5)))
    f.part("coat0", t(C((76, 52 + flail), (78, 58), (73, 62 + flail), 5, 3.6)))
    f.part("skin1", t(E(73, 63 + flail, 2.4, 2.4)))
    f.part("coat1", t(C((50, 52), (46, 62), (48 - flail, 72), 7, 4.6)))
    f.part("skin1", t(E(49 - flail, 73, 2.6, 2.6)))
    f.part("rock1", t(S(52, 56, 62, 54, 65, 60, 62, 68, 55, 66)))
    f.part("skin1", t(S(53, 59, 60, 59, 60, 65, 56, 67, 53, 64)))
    f.line(t(A(54, 61, 56, 61)), "ink")
    f.line(t(A(58, 61, 59, 61)), "ink")
    f.part("rock2", t(A(50, 58, 54, 56, 55, 62)))


def destiny_draw(f, p, w, b):
    grow = 1 + 0.025 * math.sin(p * 2) - 0.1 * w + 0.12 * b

    # the scorched sky and plain
    frame = S(4, 6, 24, 0, 56, 0, 76, 6, 80, 40, 76, 74, 56, 80, 24, 80, 4, 74,
              0, 40)
    f.part("sky0", frame,
           ("red0", A(0, 20, 20, 24, 40, 30, 60, 22, 80, 20, 80, 52, 0, 52)),
           ("red1", A(0, 34, 26, 36, 34, 46, 52, 46, 58, 34, 80, 36, 80, 50, 0, 50)),
           ("glow0", A(0, 46, 20, 52, 60, 52, 80, 46, 80, 62, 0, 62)),
           ("earth1", A(0, 60, 80, 60, 80, 80, 0, 80)),
           ("earth0", A(0, 70, 30, 66, 50, 68, 80, 66, 80, 80, 0, 80)), vol=0)
    for i in range(16):
        x = 4 + (i * 23) % 72
        y = 63 + (i * 7) % 14
        f.line(A(x, y, x + 4, y + 1), "earth2" if i % 2 else "ink")
    # ridges of dust on the horizon
    for x, y, r in ((8, 30, 9), (20, 28, 7), (64, 28, 8), (74, 32, 9)):
        f.part("red0", E(x, y + math.sin(p + x) * 1, r, 4), vol=1, line=False)
    # light at the foot of the column
    f.part("glow1", E(41, 52, (17 + 14 * b) * grow, 8 + 4 * b), vol=0, line=False)
    f.part("glow2", E(41, 52, (10 + 9 * b) * grow, 5 + 3 * b), vol=0, line=False)

    def g(*v):
        return A(*[41 + (x - 41) * grow if i % 2 == 0 else 54 - (54 - x) * grow
                   for i, x in enumerate(v)])

    # the stem, flaring into the ground
    f.part("ash1", g(34, 12, 50, 12, 47, 24, 47, 40, 52, 48, 60, 54, 22, 54, 31, 48,
                     36, 40, 36, 24),
           ("ash2", g(37, 14, 41, 14, 40, 46, 33, 52, 39, 40, 39, 24)),
           ("ash0", g(46, 14, 50, 12, 47, 40, 55, 52, 45, 48, 44, 30)))
    for k in range(5):
        y = 48 - (k * 8 + p * 8 / (2 * math.pi)) % 40
        f.line(g(37, y + 3, 41, y, 46, y + 2), "ash3")
    # the wide flat cap, billowing
    roll = p
    for i, (x, y, rx, ry) in enumerate((
            (16, 10, 8, 6), (64, 10, 8, 6), (26, 7, 11, 8), (55, 7, 11, 8),
            (41, 5, 14, 9), (32, 13, 9, 5), (51, 13, 9, 5), (41, 14, 8, 4))):
        x += math.sin(roll + i) * 0.9
        y += math.cos(roll + i * 2) * 0.7
        f.part("ash1", g(*[v for q in zip(
            [x + math.cos(k * math.pi / 8) * rx for k in range(16)],
            [y + math.sin(k * math.pi / 8) * ry for k in range(16)]) for v in q]),
            ("ash2", g(x - rx * 0.7, y - ry * 0.3, x, y - ry * 0.8, x + rx * 0.5,
                       y - ry * 0.4, x, y)),
            ("ash3", g(x - rx * 0.4, y - ry * 0.4, x, y - ry * 0.6, x + rx * 0.1,
                       y - ry * 0.2)))
    f.part("red1", g(38, 4, 44, 3, 43, 8, 39, 8), vol=0, line=False)
    # the runner and the stake, black against the blast
    lean = math.sin(p * 2)
    f.part("ink", E(37.5 + lean, 49, 1.8, 2), vol=0, line=False)
    f.part("ink", Z(3, 2.6, 37.5 + lean, 50, 36.5, 56), vol=0)
    f.part("ink", Z(1.8, 1.2, 36.5, 56, 33 - lean, 59), vol=0, line=False)
    f.part("ink", Z(1.8, 1.2, 36.5, 56, 39 + lean, 61), vol=0, line=False)
    f.part("ink", Z(1.4, 1, 33 + lean, 54, 37, 52, 41, 53 - lean), vol=0, line=False)
    f.line(A(19, 46, 18, 58), "ink", on=False)
    f.line(A(17, 49, 21, 50), "ink", on=False)
    f.part("ink", A(15, 60, 18, 56, 22, 58), vol=0, line=False)


def laser_draw(f, p, w, b):
    step = int(p * 8 / (2 * math.pi) + 0.5)
    kick = 3 * b - 1.2 * w

    def t(pts):
        return mv(pts, kick * 1.2, kick)

    # the deep blue rush behind
    f.part("sea0", S(6, 6, 40, 0, 72, 6, 80, 40, 76, 72, 40, 80, 8, 74, 0, 38),
           vol=0, line=False)
    for i in range(14):
        a = 200 + i * 12 + step * 3
        f.line([polar(A(70, 76)[0], a + k * 3, 30 + (i * 13) % 60 + k) for k in range(6)],
               "sea1")
    # the cannon across the bottom corner
    f.part("red1", t(A(26, 74, 40, 66, 60, 60, 80, 56, 80, 80, 28, 80)),
           ("red0", t(A(50, 72, 80, 66, 80, 80, 44, 80))),
           ("red2", t(A(30, 73, 44, 66, 60, 61, 56, 66))))
    f.part("gold1", t(A(27, 76, 36, 72, 40, 80, 30, 80)))
    f.part("gold1", t(A(62, 63, 74, 60, 76, 70, 64, 71)), ("gold0", t(A(68, 66, 76, 64, 76, 70, 68, 71))))
    f.part("iron0", t(S(32, 56, 40, 48, 50, 42, 60, 40, 68, 46, 66, 62, 56, 66,
                        46, 62, 40, 66)),
           ("iron1", t(A(40, 52, 54, 46, 58, 52, 44, 60))),
           ("red0", t(A(56, 42, 66, 46, 64, 56, 54, 52))))
    for x, y, c, r in ((39, 51, "red1", 3.6), (60, 47, "gold1", 2.8), (65, 55, "gold1", 2.2),
                       (42, 60, "gold0", 2), (52, 46, "red2", 2), (56, 60, "iron2", 2.6)):
        f.part(c, t(E(x, y, r, r * 0.8, 35)))
    f.part("iron1", t(A(52, 60, 58, 62, 56, 76, 50, 74)))
    # electricity looping off the coils
    reach = 1 + 0.03 * math.sin(p * 2) + 0.12 * b - 0.14 * w
    base = (60, 56)

    def arc(wide, *v):
        pts = []
        for i in range(0, len(v), 2):
            j = ((step * 3 + i) % 5 - 2) * 0.7
            pts += [base[0] + (v[i] - base[0]) * reach + j,
                    base[1] + (v[i + 1] - base[1]) * reach - j]
        f.part("zap1", t(Z(wide + 2, wide + 1, *pts)), vol=0, line=False)
        f.flat("zap2", t(Z(wide, wide * 0.8, *pts)))
        f.flat("zap3", t(Z(wide * 0.4, wide * 0.3, *pts)))

    arc(3.4, 40, 58, 22, 56, 8, 50, 4, 42, 12, 40, 18, 46, 26, 50, 34, 56)
    arc(3.2, 36, 52, 24, 48, 16, 40, 17, 34, 24, 37, 28, 44, 38, 44, 46, 48)
    arc(3.4, 44, 46, 36, 38, 30, 28, 33, 23, 40, 28, 40, 36, 48, 38, 56, 42)
    arc(3.2, 50, 42, 46, 30, 44, 17, 49, 15, 52, 22, 58, 24, 56, 34, 62, 38)
    arc(3, 56, 40, 56, 28, 66, 24, 70, 28, 68, 36, 76, 42, 78, 50, 70, 46)
    arc(2.4, 66, 44, 74, 40, 72, 52, 64, 50, 56, 56, 46, 52, 36, 62, 30, 58)
    for i in range(6):
        k = (p / (2 * math.pi) + i / 6) % 1
        q = polar(A(*base)[0], 180 + i * 22, (20 + 34 * k + 8 * b) * ART)
        f.twinkle(q, "zap3", 1 + (k < 0.4))


def torrential_draw(f, p, w, b):
    tall = 1 + 0.03 * math.sin(p * 2) - 0.2 * w + 0.07 * b
    root = (42, 82)

    def q(x, y):
        return (root[0] + (x - root[0]) * (1 + 0.05 * b), root[1] + (y - root[1]) * tall)

    # the violet and green dusk at the sides of the art
    f.part("dusk0", S(0, 8, 14, 2, 24, 14, 18, 34, 0, 44), vol=0, line=False)
    f.part("dusk1", S(52, 6, 72, 2, 80, 20, 78, 46, 62, 30), vol=0, line=False)

    def spike(col, x, y, wide, seed):
        sway = math.sin(p * 2 + seed) * 1.6
        tip = q(x + sway, y + math.sin(p + seed * 2) * 2)
        base = (root[0] + (x - root[0]) * 0.22, root[1])
        mid = ((base[0] + tip[0]) / 2 + (x - 42) * 0.05, (base[1] + tip[1]) / 2)
        f.part(col, C(base, mid, tip, wide, 0.4), vol=0, line=col == "water1")

    for n, (x, y, wd) in enumerate((
            (-2, 26, 9), (10, 6, 10), (24, -1, 11), (38, -1, 12), (50, 0, 9),
            (62, 4, 10), (74, 14, 9), (82, 32, 8), (-4, 52, 9), (82, 56, 9))):
        spike("water0", x, y, wd, n)
    for n, (x, y, wd) in enumerate((
            (4, 16, 8), (18, 8, 9), (33, 6, 10), (46, 14, 9), (58, 10, 8),
            (70, 24, 8), (0, 40, 8), (78, 46, 8))):
        spike("water1", x, y, wd, n + 3)
    for n, (x, y, wd) in enumerate((
            (8, 30, 8), (14, 44, 9), (27, 24, 8), (40, 28, 9), (54, 26, 8),
            (66, 38, 9), (72, 54, 8), (2, 62, 8), (31, 46, 8), (52, 44, 8))):
        spike("water2", x, y, wd, n + 7)
    for n, (x, y, wd) in enumerate((
            (10, 42, 4), (20, 36, 4), (36, 46, 5), (48, 52, 4), (60, 50, 4),
            (70, 62, 4), (16, 62, 5), (44, 36, 3), (6, 72, 5))):
        spike("water3", x, y, wd, n + 11)
    # the white heart where it bursts out
    f.part("water2", S(8, 80, 20, 66, 30, 68, 38, 56, 46, 66, 56, 62, 64, 72, 76, 80),
           vol=0, line=False)
    f.part("water3", S(16, 80, 28, 70, 36, 72, 41, 62, 47, 72, 54, 70, 66, 80),
           vol=0, line=False)
    for i in range(14):
        k = (p / (2 * math.pi) + i * 0.27) % 1
        d = polar(A(*root)[0], 190 + i * 12.5, (30 + 44 * k) * ART * tall)
        f.twinkle(d, "water3" if i % 2 else "water2", 1)


BOLT = [(200, 64, 40), (248, 144, 32), (255, 216, 72), (255, 255, 232)]

FIGURES = {
    "Raigeki": (Palette(bolt=BOLT, sky=[(24, 16, 40), (48, 32, 112), (112, 48, 144)]),
                raigeki_draw),
    "StopDefense": (Palette(blue=[(16, 56, 120), (24, 104, 192), (64, 152, 240),
                                  (184, 232, 255)],
                            white=[(176, 200, 232), (248, 248, 248)],
                            back=[(112, 32, 176), (168, 24, 176)],
                            red=[(128, 16, 48), (232, 32, 72)],
                            gold=[(152, 112, 32), (232, 208, 80)],
                            skin=[(176, 112, 88), (248, 208, 168)]),
                    stop_defense_draw),
    "HeavyStorm": (Palette(wind=[(48, 96, 144), (56, 168, 224), (120, 208, 240),
                                 (208, 248, 255)],
                           rock=[(32, 24, 40), (112, 80, 56), (200, 144, 56)],
                           coat=[(96, 24, 32), (184, 32, 48), (240, 72, 72)],
                           skin=[(240, 184, 136)]), heavy_storm_draw),
    "FinalDestiny": (Palette(sky=[(48, 64, 104)],
                             red=[(128, 48, 88), (192, 24, 64)],
                             glow=[(224, 112, 96), (248, 168, 128), (255, 224, 184)],
                             earth=[(96, 48, 48), (160, 88, 72), (208, 136, 104)],
                             ash=[(120, 88, 104), (168, 112, 112), (224, 152, 120),
                                  (255, 216, 184)]), destiny_draw),
    "CyclonLaser": (Palette(sea=[(0, 0, 112), (0, 16, 208)],
                            zap=[(0, 112, 216), (8, 168, 248), (96, 232, 255),
                                 (240, 255, 255)],
                            red=[(120, 0, 8), (224, 8, 16), (255, 104, 80)],
                            gold=[(192, 128, 8), (255, 216, 40)],
                            iron=[(24, 16, 32), (72, 56, 80), (144, 136, 168)]),
                    laser_draw),
    "Torrential": (Palette(water=[(24, 64, 152), (16, 128, 224), (56, 216, 248),
                                  (240, 255, 255)],
                           dusk=[(112, 80, 144), (104, 136, 112)]), torrential_draw),
}
