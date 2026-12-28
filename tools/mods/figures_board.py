"""Raigeki, Stop Defense, Heavy Storm, Final Destiny, Cyclon Laser and
Torrential Tribute, traced over their card art (all coordinates are art
pixels). See figures_fire.py for what draw(f, p, w, b) takes."""
import math

from figlib import ART, A, C, E, Q, S, Z, Palette, ell, mv, polar, rot


def raigeki_draw(f, p, w, b):
    step = int(p * 8 / (2 * math.pi) + 0.5)
    # the dark violet sky the bolts tear through
    f.part("sky0", S(4, 4, 24, 0, 56, 0, 76, 6, 80, 36, 76, 66, 62, 78, 18, 78,
                     4, 66, 0, 32), vol=0, line=False)
    for x in (10, 20, 56, 72):
        f.part("sky1", Z(5, 2, x, 2, x + 4, 30, x + 12, 56), vol=0, line=False)
    sky = S(4, 4, 24, 0, 56, 0, 76, 6, 80, 36, 76, 66, 62, 78, 18, 78, 4, 66, 0, 32)
    for x0, ang, seed in ((0, 55, 51), (20, 78, 52), (40, 100, 53), (60, 122, 54)):
        f.grain("sky1", "sky0", A(x0, 0, x0 + 22, 0, x0 + 22, 72, x0, 72), 34, ang, 7, seed)
        f.grain("sky2", "sky1", A(x0, 0, x0 + 22, 0, x0 + 22, 72, x0, 72), 14, ang, 4, seed + 9)
    f.soft("sky2", S(14, 34, 30, 40, 34, 62, 18, 58), "sky0")
    f.soft("sky2", S(52, 36, 66, 28, 62, 58, 48, 62), "sky0")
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
    # small forks splitting off them
    for i, v in enumerate(((11, 31, 16, 30, 19, 36), (6, 24, 2, 32, 4, 37), (24, 48, 32, 50, 34, 58),
                           (13, 52, 20, 49, 21, 43), (62, 17, 56, 22, 52, 30), (64, 40, 72, 42, 77, 50),
                           (68, 52, 61, 50, 57, 55), (48, 30, 55, 27, 58, 20), (33, 22, 27, 26, 26, 34),
                           (38, 34, 45, 38, 46, 46), (74, 36, 68, 30, 69, 24))):
        j = list(v)
        j[2] += ((step + i) % 3 - 1) * 1.4
        f.part("bolt0", Z(2.2 * fat, 0.4, *j), vol=0, line=False)
        f.flat("bolt%d" % (1 + i % 2), Z(1 * fat, 0.3, *j))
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
    for i in range(15):
        a = 182 + i * 12.6
        far = (20 + (i * 7) % 15 + 3 * ((step + i) % 2) + 14 * b) * ART * r
        near, tip = polar(A(38, 71)[0], a, 9 * ART), polar(A(38, 71)[0], a, far)
        f.line([near, tip], "bolt2" if i % 2 else "bolt1", on=False)
    f.twinkle(A(17, 43)[0], "bolt3", 4)
    f.part("bolt2", E(17, 43, 2.4 * fat, 2.4 * fat), vol=0)


def stop_defense_draw(f, p, w, b):
    breathe = math.sin(p) * 0.7
    stagger = 4 * b - 2 * w

    def t(pts):
        return rot(mv(pts, stagger, breathe + 1.5 * w - stagger * 0.5), (48, 90), 4 * b)

    def part(colour, shape, *details, **kw):
        f.part(colour, t(shape), *[(c, t(s)) for c, s in details], **kw)

    def line(points, colour):
        f.line(t(points), colour)

    # the violet burst behind, turning slowly, pink toward the floor
    c = A(40, 38)[0]
    turn = p * 180 / math.pi / 14
    f.part("back1", E(40, 40, 40, 40), vol=0, line=False)
    for i in range(14):
        a = i * 360 / 14 + 8 + turn
        f.part("back%d" % (0 if i % 2 else 2),
               [c, polar(c, a - 8, 52), polar(c, a + 8, 52)], vol=0, line=False)
    f.soft("back2", S(4, 52, 40, 60, 76, 50, 70, 80, 10, 80), "back1")
    f.grain("back2", "back0", E(40, 40, 40, 40), 30, 40, 7, 2)
    f.grain("ink", "back0", E(40, 40, 40, 40), 16, 135, 5, 4)
    # the dark under the figure
    part("blue0", S(24, 30, 40, 22, 54, 30, 66, 50, 58, 64, 40, 62, 24, 58),
         vol=0, line=False)

    def blade(a, c, tip, col="blue2"):
        """One long curved plate, lit along its ridge."""
        part(col, C(a, c, tip, 7, 0.6))
        line(Q(a[0], a[1], c[0] - 0.8, c[1] - 0.8, tip[0], tip[1]), "blue3")
        line(Q(a[0] + 2.4, a[1] + 1, c[0] + 1.8, c[1] + 1, tip[0] + 0.6, tip[1]), "blue0")

    # the arm at the left: shoulder, segmented forearm, claws
    part("blue2", S(18, 30, 27, 33, 26, 43, 19, 52, 11, 58, 8, 52, 12, 42),
         ("blue1", A(22, 36, 27, 34, 26, 44, 14, 58)))
    for y in (38, 44, 50):
        line(Q(12, y + 2, 18, y - 1, 26, y), "blue0")
        line(Q(12, y + 3, 18, y, 25, y + 1), "white1")
    blade((12, 52), (6, 60), (7, 73), "blue2")
    blade((18, 54), (14, 63), (16, 74), "blue3")
    blade((24, 55), (24, 63), (22, 70), "blue2")
    # hips, tassets and legs
    part("blue1", S(26, 52, 46, 50, 48, 66, 40, 74, 30, 66),
         ("blue0", A(36, 56, 46, 52, 46, 66, 40, 72)))
    part("blue2", S(44, 52, 62, 50, 70, 62, 72, 72, 58, 74, 48, 66),
         ("blue1", A(56, 54, 70, 62, 72, 74, 60, 72)))
    blade((34, 52), (30, 64), (24, 77), "blue3")
    blade((40, 53), (41, 66), (36, 76), "white0")
    blade((46, 54), (52, 64), (52, 76), "blue2")
    blade((58, 62), (64, 70), (60, 78), "blue3")
    part("white0", S(47, 66, 54, 64, 58, 70, 52, 74),
         ("white1", A(48, 66, 53, 65, 52, 70)))
    part("red0", A(9, 72, 17, 70, 14, 75), vol=0)
    # the breastplate, ribbed, and the belt
    part("blue2", S(24, 26, 38, 24, 52, 24, 54, 40, 46, 56, 30, 54, 24, 42),
         ("blue1", A(24, 30, 31, 34, 30, 54, 24, 44)),
         ("blue3", A(36, 29, 50, 29, 45, 44, 38, 39)))
    part("white0", S(37, 27, 49, 27, 46, 37, 40, 34),
         ("white1", A(39, 28, 46, 28, 44, 33)))
    for y in (41, 45, 49):
        line(Q(30, y, 39, y + 4, 49, y - 1), "blue0")
        line(Q(31, y - 1, 39, y + 3, 48, y - 2), "blue3")
    part("blue1", S(29, 52, 40, 55, 50, 51, 49, 56, 40, 59, 30, 56))
    part("gold1", E(40, 56.5, 2.6, 2.2))
    # the left pauldron and its collar
    part("blue2", S(18, 12, 26, 8, 31, 14, 30, 25, 20, 25, 14, 18),
         ("blue1", A(14, 18, 24, 14, 26, 25, 18, 24)),
         ("blue3", S(20, 12, 26, 10, 28, 14, 22, 16)))
    line(Q(15, 21, 22, 19, 30, 21), "blue0")
    part("red1", S(15, 24, 22, 21, 27, 27, 24, 34, 17, 33),
         ("red0", A(18, 28, 27, 27, 24, 35, 17, 34)))
    # the red scarf under the chin
    part("red1", S(29, 20, 37, 24, 45, 19, 49, 23, 41, 30, 30, 27),
         ("red0", S(30, 25, 40, 29, 48, 24, 40, 31, 31, 29)))
    part("red1", C((27, 24), (22, 29 + math.sin(p * 2) * 2), (19, 38), 4, 1))
    # the helmet: blue dome with a ridge, white cheek, black visor, chin
    part("skin0", S(34, 15, 43, 13, 43.5, 21, 39, 25, 34, 21))
    line(A(37, 22, 41, 21), "red0")
    line(A(42, 14, 41, 19), "red0")
    part("blue2", S(27, 9, 29, 2, 36, -0.5, 43, 1, 46, 7, 40, 10, 33, 11, 29, 19),
         ("blue1", A(26, 8, 31, 4, 32, 16, 28, 19)),
         ("blue3", S(31, 3, 37, 1, 39, 3, 33, 6)))
    line(Q(29, 9, 36, 7, 44, 5), "blue0")
    line(Q(30, 6, 36, 2, 42, 2), "white1")
    part("white1", S(41, 2, 47, 8, 48, 19, 44, 24, 42, 14, 38, 9),
         ("white0", A(45, 8, 49, 10, 48, 22, 45, 22)))
    part("ink", A(30, 12, 36, 10, 44, 9.5, 43, 15, 36, 16.5, 31.5, 18), vol=0)
    line(A(33, 13, 40, 11.5), "blue2")
    f.dot(*t(A(37.5, 17.5))[0], "ink")
    f.dot(*t(A(40.5, 16.5))[0], "ink")
    # the white pauldron, the rod and the round shield on the arm
    part("white1", S(46, 24, 55, 18, 65, 19, 72, 32, 74, 43, 62, 41, 54, 33, 48, 35),
         ("white0", A(58, 30, 70, 34, 74, 43, 62, 40)))
    line(Q(50, 28, 62, 24, 70, 34), "white0")
    line(Q(52, 32, 62, 30, 72, 40), "blue2")
    part("blue2", S(52, 36, 68, 38, 72, 52, 66, 64, 52, 56, 46, 44),
         ("blue1", A(62, 40, 74, 42, 70, 62, 60, 58)))
    blade((62, 56), (70, 66), (74, 76), "blue2")
    blade((56, 58), (58, 68), (54, 74), "blue3")
    part("gold0", A(56.5, 25, 59.5, 25, 59.5, 68, 56.5, 68))
    line(A(57, 26, 57, 66), "gold1")
    part("gold1", E(58, 27, 2.2, 3.4))
    part("gold1", E(57, 43.5, 10.4, 10.4), ("gold0", E(58, 45, 9, 9)))
    part("white1", E(57, 43.5, 8.6, 8.6))
    part("blue2", E(57, 43.5, 7.4, 7.4), ("blue1", E(58, 45, 5.5, 5.5)),
         ("blue3", S(51, 41, 55, 37.5, 58, 38, 53, 42)))
    part("blue0", E(57, 43.5, 4.2, 4.2), vol=0)
    part("gold1", E(57, 43.5, 2.8, 2.8))
    f.dot(*t(A(56, 42.5))[0], "white1")
    part("gold1", A(65.5, 42.5, 71, 43.5, 65.5, 45))
    # the white cross struck over everything, edged and bright
    grow = 1 + 0.02 * math.sin(p * 2) + 0.07 * b - 0.05 * w

    def bar(x0, y0, x1, y1):
        pts = [(40 + (x - 40) * grow, 39 + (y - 39) * grow)
               for x, y in ((x0, y0), (x1, y1))]
        f.part("white1", Z(4.6, 4.6, *pts[0], *pts[1]), vol=0)
        (ax, ay), (bx, by) = pts
        f.line(A(ax - 1, ay + 1, bx - 1, by + 1), "white0")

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
    # the brushwork of the wind, streaming round the eye
    for n in range(150):
        r = 9 + (n * 17) % 34
        a = n * 137.5 + p * 180 / math.pi * (1 + (n % 3 == 0))
        k = 3 + (n * 7) % 5
        pts = [polar(A(*centre)[0], a + i * 5.5 * 20 / r, r * ART * swell + i * 0.5)
               for i in range(k)]
        col = "wind3" if r < 17 else ("wind2", "wind0", "wind1", "wind3")[n % 4]
        if r > 30 and n % 3 == 0:
            col = "ink"
        f.line(pts, col)
    for n in range(46):
        r = 29 + (n * 7) % 11
        a = n * 97 + p * 180 / math.pi
        for k in (0, 1):
            f.line([polar(A(*centre)[0], a + i * 4, r * ART * swell + i * 0.9 + k)
                    for i in range(6)], "ink" if n % 2 else "wind0")
    f.soft("wind3", E(centre[0], centre[1], 12, 11), "wind2")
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
        dx, dy = x - centre[0], y - centre[1]
        a = math.sin(p + n) * 7 + 22 * b - 10 * w
        qx, qy = rot([(x, y)], centre, a)[0]
        f.line(Q(qx - r * 0.8, qy - r * 0.1, qx - r * 0.2, qy - r * 0.7, qx + r * 0.7, qy - r * 0.5),
               "rock2")
        f.line(A(qx - r * 0.3, qy, qx + r * 0.1, qy + r * 0.5), "ink")
        f.line(A(qx, qy - r * 0.2, qx + r * 0.5, qy + r * 0.1), "ink")
    for i in range(16):
        a = i * 83 + p * 180 / math.pi
        q = polar(A(*centre)[0], a, (14 + (i * 13) % 24) * ART)
        f.part("rock%d" % (i % 2), ell(q[0], q[1], 1.8, 1.3, a), vol=0, line=False)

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
    for v, c_, d_ in (((49, 38, 52, 46, 49, 58), "coat2", "coat0"), ((57, 36, 60, 46, 58, 58), "coat2", "coat0"),
                      ((57, 36, 63, 30, 69, 30), "coat2", "coat0"), ((60, 46, 68, 44, 74, 50), "coat2", "coat0"),
                      ((62, 34, 70, 28, 77, 32), "coat2", "coat0"), ((49, 54, 46, 62, 48, 70), "coat2", "coat0")):
        f.line(t(Q(*v)), c_)
        f.line(t(Q(v[0] + 2, v[1] + 1, v[2] + 2, v[3] + 1, v[4] + 1.4, v[5] + 1)), d_)
    f.line(t(A(52, 40, 54, 44, 52, 50)), "ink")
    f.part("rock2", t(E(55, 52, 2, 2)))
    f.line(t(Q(54, 65, 56.5, 66, 59, 64)), "coat0")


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
    for col, over, box_, n, seed in (
            ("red0", "sky0", (0, 4, 80, 30), 70, 91), ("red1", "red0", (0, 18, 80, 36), 70, 92),
            ("sky0", "red0", (0, 18, 80, 36), 40, 93), ("glow0", "red1", (0, 34, 80, 50), 60, 94),
            ("red0", "red1", (0, 34, 80, 50), 50, 95), ("glow1", "glow0", (0, 46, 80, 60), 70, 96),
            ("earth2", "earth1", (0, 58, 80, 80), 90, 97), ("earth0", "earth1", (0, 58, 80, 80), 80, 98),
            ("ink", "earth0", (0, 64, 80, 80), 40, 99)):
        x0, y0, x1, y1 = box_
        f.grain(col, over, A(x0, y0, x1, y0, x1, y1, x0, y1), n, 8, 4, seed)
    for i in range(14):
        a = 188 + i * 12.6
        f.line([polar(A(41, 60)[0], a, (10 + 4 * b) * ART), polar(A(41, 60)[0], a, (24 + (i * 5) % 14 + 16 * b) * ART)],
               "glow2" if i % 2 else "glow1")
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
    for x, lean_ in ((38, -2), (41, 0), (44, 2), (46, 4)):
        f.line(g(x, 14, x - 0.6, 32, x + lean_, 50), "ash0" if x > 42 else "ash2")
    f.grain("ash0", "ash1", g(34, 12, 50, 12, 52, 48, 31, 48), 30, 92, 4, 101)
    f.grain("glow1", "ash1", g(34, 30, 50, 30, 56, 52, 28, 52), 20, 95, 3, 102)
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
    cap = g(6, 0, 76, 0, 76, 20, 6, 20)
    f.grain("ash2", "ash1", cap, 60, 30, 3, 103)
    f.grain("ash0", "ash1", cap, 50, 150, 3, 104)
    f.grain("ash3", "ash2", cap, 40, 20, 2, 105)
    f.grain("glow0", "ash1", cap, 24, 90, 2, 106)
    for i in range(26):
        x, y = 4 + (i * 31) % 72, 62 + (i * 11) % 15
        f.part("earth%d" % (i % 3), E(x, y, 1.8 + i % 2, 1.2), vol=1)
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
    sea = S(6, 6, 40, 0, 72, 6, 80, 40, 76, 72, 40, 80, 8, 74, 0, 38)
    for n in range(4):
        f.grain("sea1", "sea0", A(0, n * 20, 80, n * 20, 80, n * 20 + 22, 0, n * 20 + 22),
                44, 14 + n * 6, 8, 61 + n)
        f.grain("ink", "sea0", A(0, n * 20, 80, n * 20, 80, n * 20 + 22, 0, n * 20 + 22),
                16, 14 + n * 6, 9, 65 + n)
    f.grain("zap0", "sea1", sea, 40, 24, 4, 69)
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
    f.line(t(Q(28, 73, 41, 65, 60, 61)), "gold1")
    f.line(t(Q(33, 77, 48, 70, 80, 62)), "red0")
    f.line(t(Q(34, 78, 49, 71, 80, 64)), "red2")
    for x, y in ((36, 72), (46, 68), (68, 62), (76, 60)):
        f.part("iron2", t(E(x, y, 1.6, 1.6)))
    for v in ((34, 55, 42, 50, 52, 45), (44, 62, 52, 58, 64, 58), (50, 40, 58, 46, 66, 48)):
        f.line(t(Q(*v)), "iron2")
        f.line(t(Q(v[0] + 1, v[1] + 2, v[2] + 1, v[3] + 2, v[4] + 1, v[5] + 2)), "ink")
    for y in (64, 67, 70, 73):
        f.line(t(A(51, y - 1, 57, y)), "iron0")
    # electricity looping off the coils
    reach = 1 + 0.03 * math.sin(p * 2) + 0.12 * b - 0.14 * w
    base = (60, 56)

    def arc(wide, *v):
        pts = []
        for i in range(0, len(v), 2):
            j = ((step * 3 + i) % 5 - 2) * 0.7
            pts += [base[0] + (v[i] - base[0]) * reach + j,
                    base[1] + (v[i + 1] - base[1]) * reach - j]
        # knot it: a kink halfway along every run
        knot = pts[:2]
        for i in range(2, len(pts), 2):
            k = 2.4 if (i // 2 + step) % 2 else -2.4
            knot += [(pts[i - 2] + pts[i]) / 2 + k, (pts[i - 1] + pts[i + 1]) / 2 + k * 0.6]
            knot += pts[i:i + 2]
        pts = knot
        f.part("zap1", t(Z(wide + 2, wide + 1, *pts)), vol=0, line=False)
        f.flat("zap2", t(Z(wide, wide * 0.8, *pts)))
        f.flat("zap3", t(Z(wide * 0.4, wide * 0.3, *pts)))

    arc(3.4, 40, 58, 22, 56, 8, 50, 4, 42, 12, 40, 18, 46, 26, 50, 34, 56)
    arc(3.2, 36, 52, 24, 48, 16, 40, 17, 34, 24, 37, 28, 44, 38, 44, 46, 48)
    arc(3.4, 44, 46, 36, 38, 30, 28, 33, 23, 40, 28, 40, 36, 48, 38, 56, 42)
    arc(3.2, 50, 42, 46, 30, 44, 17, 49, 15, 52, 22, 58, 24, 56, 34, 62, 38)
    arc(3, 56, 40, 56, 28, 66, 24, 70, 28, 68, 36, 76, 42, 78, 50, 70, 46)
    arc(2.4, 66, 44, 74, 40, 72, 52, 64, 50, 56, 56, 46, 52, 36, 62, 30, 58)
    for i in range(34):
        x, y = 8 + (i * 29) % 66, 16 + (i * 17) % 48
        if x + y < 60:
            continue
        x += ((step + i) % 3 - 1) * 1.4
        f.line(t(A(x, y, x + 2.4, y + ((i + step) % 3 - 1) * 2.4, x + 5, y - 1)),
               "zap%d" % (1 + i % 3))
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
    f.part("water0", S(6, 6, 24, 0, 58, 0, 74, 6, 80, 30, 78, 72, 60, 80, 20, 80, 2, 72, 0, 30),
           vol=0, line=False)
    f.soft("dusk0", S(0, 10, 40, 0, 80, 10, 80, 60, 56, 34, 40, 26, 24, 34, 0, 60), "water0")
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
    for n in range(150):
        a = 186 + (n * 37) % 168
        k = ((n * 0.618) + p / (2 * math.pi)) % 1
        r0 = (10 + 62 * k) * ART * tall
        start = polar(A(*root)[0], a, r0)
        end = polar(A(*root)[0], a, r0 + (3 + n % 6) * ART)
        col = ("water3", "water2", "water0", "water1")[n % 4]
        if 0 <= start[0] < 96 and 0 <= start[1] < 96 and f.px[int(start[1]), int(start[0])]:
            f.line([start, end], col)
    f.grain("dusk1", "dusk0", S(0, 8, 14, 2, 24, 14, 18, 34, 0, 44), 14, 60, 4, 71)
    f.grain("dusk0", "dusk1", S(52, 6, 72, 2, 80, 20, 78, 46, 62, 30), 14, 120, 4, 72)
    for i in range(30):
        x = 6 + (i * 31) % 70
        y = 74 - ((i * 13 + p * 40 / (2 * math.pi)) % 40)
        f.dot(*A(x, y)[0], "water3" if i % 3 else "water2")
        d = polar(A(*root)[0], 190 + i * 12.5, (30 + 44 * k) * ART * tall)
        f.twinkle(d, "water3" if i % 2 else "water2", 1)


BOLT = [(200, 64, 40), (248, 144, 32), (255, 216, 72), (255, 255, 232)]

FIGURES = {
    "Raigeki": (Palette(bolt=BOLT, sky=[(24, 16, 40), (48, 32, 112), (112, 48, 144)]),
                raigeki_draw),
    "StopDefense": (Palette(back=[(120, 24, 176), (176, 24, 184), (232, 24, 168)],
                            blue=[(16, 40, 104), (16, 104, 192), (40, 160, 240),
                                  (152, 220, 255)],
                            white=[(168, 192, 232), (248, 248, 255)],
                            red=[(136, 8, 48), (224, 32, 64)],
                            skin=[(232, 176, 136)],
                            gold=[(152, 128, 40), (248, 224, 96)]), stop_defense_draw),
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
