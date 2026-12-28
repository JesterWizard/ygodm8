"""The figures of the six burn cards, traced over their card art (all
coordinates are art pixels). Each draw(f, p, w, b) paints one frame: p is the
loop's phase in radians, w how far it has wound up and b how far it has let go,
both 0..1."""
import math

from figlib import ART, A, C, E, Q, S, Z, Palette, ell, mv, polar, rot


def licks(p, n, *v):
    """The points of a traced flame shape, wavering."""
    out = []
    for i in range(0, len(v), 2):
        x, y = v[i], v[i + 1]
        if 1 < x < 79 and 1 < y < 79:
            x += math.sin(p * 2 + i * 1.3 + n) * 1.1
            y += math.cos(p * 2 + i * 0.9 + n) * 1.1
        out += [x, y]
    return A(*out)


def sparks_draw(f, p, w, b):
    grow = 1 + 0.02 * math.sin(p * 2) - 0.07 * w + 0.06 * b

    def g(pts):
        return [(48 + (x - 48) * grow, 48 + (y - 48) * grow) for x, y in pts]

    f.part("night0", S(2, 8, 20, 0, 60, 0, 78, 10, 80, 50, 70, 70, 10, 70, 0, 44),
           vol=0, line=False)
    f.part("night1", E(36, 34, 30, 24), vol=0, line=False)
    f.part("night0", E(46, 22, 12, 9), vol=0, line=False)
    for n in range(4):
        band_ = A(2, n * 18, 78, n * 18, 78, n * 18 + 20, 2, n * 18 + 20)
        f.grain("night1", "night0", band_, 24, 100 + n * 30, 4, 111 + n)
        f.grain("night0", "night1", band_, 24, 130 - n * 20, 4, 115 + n)
        f.grain("ink", "night0", band_, 8, 40 + n * 40, 3, 119 + n)
    # the great curl of flame at the upper left
    f.part("cool0", g(licks(p, 0, 9, 30, 12, 18, 20, 8, 32, 4, 44, 0, 52, 4, 57, 11,
                            65, 14, 70, 22, 64, 24, 58, 17, 50, 14, 45, 6, 36, 13,
                            33, 22, 30, 32, 21, 37, 12, 34)), vol=0, line=False)
    f.part("fire1", g(licks(p, 0, 11, 29, 14, 18, 22, 9, 33, 5, 44, 2, 50, 5, 56, 12,
                            64, 15, 68, 21, 62, 20, 56, 15, 49, 13, 44, 5, 36, 11,
                            31, 21, 29, 30, 21, 35, 13, 33)), vol=0)
    f.flat("fire2", g(licks(p, 1, 13, 28, 16, 18, 24, 10, 36, 5, 43, 3, 40, 8, 30, 13,
                            24, 20, 25, 27, 30, 24, 28, 31, 20, 33, 14, 31)))
    f.flat("fire3", g(licks(p, 2, 14, 27, 17, 19, 21, 13, 19, 21, 22, 28, 18, 30)))
    f.flat("fire0", g(licks(p, 3, 23, 26, 27, 16, 36, 10, 31, 19, 28, 27)))
    # the flame running down the right side into the blaze
    f.part("fire1", g(licks(p, 4, 58, 13, 66, 18, 72, 26, 71, 36, 66, 44, 68, 50, 62,
                            58, 54, 62, 56, 52, 52, 50, 57, 40, 63, 34, 65, 26, 63, 18)),
           vol=0)
    f.flat("fire0", g(licks(p, 5, 62, 34, 62, 44, 53, 50, 56, 40)))
    f.flat("fire2", g(licks(p, 6, 64, 20, 70, 28, 68, 38, 64, 40, 66, 30)))
    for n, (x, y, x1, y1) in enumerate(((3, 22, 8, 25), (35, 31, 43, 28), (70, 8, 73, 14),
                                        (72, 18, 75, 26))):
        d = math.sin(p * 2 + n) * 2
        f.part("fire2", g(Z(2.2, 0.6, x, y + d, x1, y1 + d)), vol=0, line=False)
    # the blaze along the bottom
    lift = 2 * math.sin(p * 2) + 9 * w - 3 * b

    def bed(col, n, *v):
        v = [y - lift * (y < 70) * (i % 2) if i % 2 else y for i, y in enumerate(v)]
        f.part(col, licks(p, n, *v), vol=0, line=False)

    bed("fire1", 7, 0, 52, 8, 50, 13, 45, 18, 58, 26, 62, 34, 58, 40, 56, 44, 50, 52, 52,
        56, 62, 66, 54, 72, 56, 76, 42, 80, 44, 80, 80, 0, 80)
    bed("fire2", 8, 0, 54, 10, 52, 14, 50, 18, 66, 28, 68, 36, 60, 42, 66, 47, 54, 52, 66,
        58, 70, 68, 60, 74, 64, 78, 50, 80, 52, 80, 80, 0, 80)
    bed("fire3", 9, 0, 58, 8, 55, 13, 60, 16, 76, 26, 72, 34, 66, 38, 76, 46, 66, 50, 78,
        30, 80, 0, 80)
    bed("fire0", 10, 48, 80, 52, 66, 56, 58, 60, 72, 68, 66, 74, 52, 78, 60, 76, 74, 66, 80)
    bed("fire3", 11, 62, 80, 70, 72, 80, 68, 80, 80)
    flow = math.sin(p * 2) * 10
    low = A(0, 44, 80, 40, 80, 80, 0, 80)
    for col, over, n, seed, a in (("fire0", "fire1", 60, 121, 285), ("fire1", "fire2", 80, 122, 280),
                                  ("fire2", "fire3", 40, 123, 290), ("fire3", "fire2", 50, 124, 275),
                                  ("fire2", "fire0", 30, 125, 280)):
        f.grain(col, over, low, n, a + flow, 5, seed)
    curl = A(6, 4, 70, 4, 70, 46, 6, 46)
    f.grain("fire0", "fire1", curl, 24, 320 + flow, 5, 126)
    f.grain("fire3", "fire2", curl, 24, 310 + flow, 4, 127)
    f.grain("fire2", "fire1", curl, 30, 330 + flow, 4, 128)
    for n, (x, y) in enumerate(((9, 66), (30, 62), (50, 66), (61, 74), (70, 62), (22, 52))):
        y += math.sin(p * 2 + n) * 1.4
        f.line(Q(x - 2, y - 3, x + 2.4, y, x - 1, y + 4), "cool0")
        f.line(Q(x - 0.6, y - 2.6, x + 3.4, y, x + 0.4, y + 3.4), "night1")
    for x, y, r in ((18, 70, 1.6), (39, 58, 1.4), (58, 71, 3), (75, 52, 1.8)):
        k = (p / (2 * math.pi) + x * 0.11) % 1
        f.part("cool0", E(x, y - 4 * k, r, r * 1.5), vol=0, line=False)
    if b > 0:
        for i in range(10):
            q = polar((48, 44), i * 36 + p * 20, 18 + 26 * b)
            f.part("fire2", E(q[0] / ART, q[1] / ART, 2, 2), vol=0)


def hinotama_draw(f, p, w, b):
    f.part("night0", S(6, 4, 74, 0, 80, 40, 74, 76, 30, 80, 4, 70, 0, 30),
           vol=0, line=False)
    for i in range(20):
        x, y = 6 + (i * 37) % 66, 8 + (i * 23) % 62
        k = (p / (2 * math.pi) + i * 0.17) % 1
        x, y = x + 8 * (1 - k), y - 7 * (1 - k)
        f.part("night%d" % (1 + i % 2), Z(3.6, 0.6, x, y, x + 9, y - 8), vol=0, line=False)
    sky = S(6, 4, 74, 0, 80, 40, 74, 76, 30, 80, 4, 70, 0, 30)
    for n in range(4):
        band_ = A(n * 20, 0, n * 20 + 22, 0, n * 20 + 22, 80, n * 20, 80)
        f.grain("night1", "night0", band_, 30, 319, 8, 131 + n)
        f.grain("night2", "night1", band_, 16, 319, 5, 135 + n)
        f.grain("ink", "night0", band_, 16, 319, 7, 139 + n)

    # the four meteors where the art has them, trails up and to the right
    def ball(x, y, r, long, n):
        go = 5 * b - 3 * w
        x += -go + math.sin(p + n) * 0.8
        y += go * 0.9 + math.cos(p + n) * 0.8
        r *= 1 + 0.05 * math.sin(p * 2 + n) + 0.12 * w
        for col, k, wide in (("fire0", 1.0, 2.1), ("fire1", 0.78, 1.8), ("fire2", 0.52, 1.6)):
            end = (x + r * long * k, y - r * long * 0.85 * k)
            flick = math.sin(p * 2 + n + k * 4) * r * 0.16
            f.part(col, C((x, y), ((x + end[0]) / 2 + flick, (y + end[1]) / 2 + flick),
                          end, r * wide, 0.5), vol=0, line=False)
        f.part("fire2", E(x, y, r, r), vol=0, line=col == "fire0")
        f.part("fire3", E(x - r * 0.12, y + r * 0.1, r * 0.78, r * 0.78), vol=0, line=False)
        f.part("fire4", E(x - r * 0.24, y + r * 0.2, r * 0.45, r * 0.45), vol=0, line=False)
        trail = A(x, y - r, x + r * 0.6, y - r * long * 0.9, x + r * long, y - r * long * 0.85,
                  x + r * 1.4, y)
        for col, over, k, seed in (("fire2", "fire1", 2.2, 141), ("fire0", "fire1", 1.8, 142),
                                   ("fire1", "fire0", 1.6, 143), ("fire3", "fire2", 1.0, 144),
                                   ("night0", "fire0", 1.2, 145)):
            f.grain(col, over, trail, int(r * k * 3), 320, r * 0.7 + 3, seed + int(r))
        for i in range(6):
            k = ((p / (2 * math.pi)) * 2 + i * 0.17 + n) % 1
            q = (x + r * long * k + (i % 3 - 1) * r * 0.5, y - r * long * 0.8 * k + (i % 2) * r * 0.4)
            f.dot(*A(*q)[0], "fire2" if i % 2 else "fire3")
        ring = ell((x - r * 0.1) * ART, (y + r * 0.08) * ART, r * 0.9 * ART, r * 0.9 * ART)
        turn = int(p * 6) % len(ring)
        f.line((ring + ring)[turn:turn + 9], "fire4")

    ball(58, 8, 4.6, 3.6, 0)
    ball(11, 17, 7, 3.2, 1.7)
    ball(15, 57, 9, 3.4, 3.1)
    ball(53, 76, 17, 2.2, 4.4)


def final_flame_draw(f, p, w, b):
    flare = 2 * math.sin(p * 2) + 5 * w + 5 * b

    # the wall of fire behind, ragged at its edge
    def burst(col, n, rx, ry, spike):
        pts = []
        for i in range(26):
            a = i * 2 * math.pi / 26
            k = 1 + (spike + flare * 0.012) * (1 if i % 2 else -1) + 0.05 * math.sin(p * 2 + i + n)
            pts += [min(max(40 + math.cos(a) * rx * k, 1), 79),
                    min(max(40 + math.sin(a) * ry * k, 1), 79)]
        f.part(col, A(*pts), vol=0, line=False)

    burst("fire0", 0, 40, 40, 0.09)
    burst("fire1", 2, 33, 34, 0.1)
    for n, (x, y, rx, ry, col) in enumerate((
            (12, 30, 7, 10, "fire2"), (62, 18, 11, 13, "fire2"), (20, 52, 9, 8, "fire2"),
            (70, 50, 8, 12, "fire2"), (34, 70, 12, 6, "fire2"), (50, 46, 7, 9, "fire0"),
            (64, 34, 8, 9, "fire0"), (12, 62, 9, 9, "fire0"), (34, 22, 6, 9, "fire0"),
            (56, 10, 5, 8, "fire3"), (16, 16, 6, 7, "fire1"))):
        # a ragged patch with tongues licking upward
        sway = math.sin(p * 2 + n) * 2
        f.part(col, licks(p, n, x - rx, y + ry * 0.3, x - rx * 0.6, y - ry * 0.4,
                          x - rx * 0.7 + sway, y - ry * 1.3, x - rx * 0.1, y - ry * 0.5,
                          x + rx * 0.3 + sway, y - ry * 1.5, x + rx * 0.5, y - ry * 0.3,
                          x + rx + sway, y - ry * 0.8, x + rx * 0.8, y + ry * 0.4,
                          x + rx * 0.2, y + ry, x - rx * 0.5, y + ry * 0.8),
               vol=0, line=False)
    wall = A(2, 2, 78, 2, 78, 78, 2, 78)
    for col, over, n, seed, a in (("fire0", "fire1", 80, 151, 250), ("fire1", "fire0", 60, 152, 290),
                                  ("fire2", "fire1", 70, 153, 260), ("fire1", "fire2", 70, 154, 280),
                                  ("fire3", "fire2", 40, 155, 270), ("ink", "fire0", 24, 156, 265)):
        f.grain(col, over, wall, n, a + math.sin(p * 2 + seed) * 14, 3, seed)
    jerk = math.sin(p * 2) * 1.2

    def t(pts):
        return rot(mv(pts, 0, math.sin(p) * 1.5 - 3 * w), A(42, 42)[0],
                   -9 * w + 12 * b + 2 * math.sin(p))

    def line(points, colour):
        f.line(t(points), colour)

    def part(colour, shape, *details, **kw):
        f.part(colour, t(shape), *[(c, t(q)) for c, q in details], **kw)

    def limb(a, m, c, w0, w1):
        """Dark green plate, lit in a long streak along its upper side."""
        part("ink", C(a, m, c, w0 + 2.6, w1 + 2.6), vol=0, line=False)
        part("skin1", C(a, m, c, w0, w1))
        part("skin2", C((a[0] + 0.6, a[1] - 0.8), (m[0] + 1, m[1] - 1.2), c, w0 * 0.42, w1 * 0.3),
             vol=0, line=False)
        line(Q(a[0] + 1, a[1] - 1.6, m[0] + 1.4, m[1] - 2, c[0], c[1] - 0.6), "skin3")

    def joint(x, y, r):
        part("skin1", E(x, y, r, r), ("skin2", E(x - 0.6, y - 0.8, r * 0.6, r * 0.5)))
        f.dot(*t(A(x - 1, y - 1.2))[0], "skin3")

    # legs trailing to the lower right
    limb((41, 45), (37, 57), (43, 63 + jerk), 9, 7)
    limb((43, 63 + jerk), (52, 62), (61, 70), 6.6, 2.6)
    joint(43, 61 + jerk, 3.2)
    limb((47, 41), (58, 44), (60, 55), 11, 7.4)
    limb((60, 55), (65, 62), (63 + jerk, 68), 7.4, 5)
    limb((63 + jerk, 68), (66, 72), (70 + jerk, 74), 4.6, 1.6)
    joint(60, 55, 3.6)
    # the arm thrown over the head, its fist at the upper left
    limb((35, 25), (40, 14), (35, 8 - jerk), 8, 6)
    limb((35, 8 - jerk), (28, 5), (20, 8 - jerk), 6, 4.4)
    joint(36, 9 - jerk, 3.4)
    # chest, belly and hips, dark at the shoulders and golden at the ribs
    body = S(22, 22, 30, 17, 38, 22, 42, 30, 50, 38, 50, 45, 42, 51, 36, 46, 33, 38, 24, 34)
    part("ink", S(20, 21, 30, 15, 40, 21, 44, 29, 52, 37, 52, 46, 42, 53, 34, 47, 31, 40,
                  22, 35), vol=0, line=False)
    part("skin1", body, ("skin2", S(33, 29, 42, 31, 48, 38, 46, 44, 38, 42, 34, 36)))
    f.soft("skin3", t(S(36, 31, 42, 33, 45, 39, 40, 41)), "skin2")
    f.grain("skin3", "skin2", t(body), 26, 30, 1, 157)
    f.grain("skin0", "skin2", t(body), 22, 100, 1, 158)
    for v in ((32, 30, 37, 34, 40, 41), (35, 37, 41, 35, 47, 37), (37, 42, 42, 40, 48, 41),
              (38, 46, 43, 45, 47, 44)):
        line(Q(*v), "skin0")
    part("skin2", E(35, 23, 3, 5.4, 15), ("skin3", E(34.4, 21.6, 1.4, 2.8, 15)))
    # the head, bowed away, dark with a lit brow and cheek
    part("ink", E(27, 24, 7.6, 8.2, -30), vol=0, line=False)
    part("skin0", E(27, 24, 6.2, 6.8, -30))
    part("skin1", E(26, 22.6, 4.4, 4, -30), vol=0, line=False)
    line(Q(22, 22, 25, 18.6, 30, 19), "skin3")
    line(Q(23, 27, 26, 25, 29, 25.6), "skin2")
    line(A(24, 24.6, 27, 24), "fire3")
    part("ink", E(27, 28.6, 1.8, 1 + 1.4 * max(w, b)), vol=0, line=False)
    # the near arm, crooked in front with its hand raised
    limb((28, 33), (19, 41), (14, 35), 9, 7)
    limb((14, 35), (10, 26), (14, 18 + jerk), 6.6, 4.4)
    joint(14, 36, 3.6)
    for x, y, rx, ry in ((15.5, 17 + jerk, 3.4, 3.8), (18.5, 8 - jerk, 4.2, 4)):
        part("ink", E(x, y, rx + 1.2, ry + 1.2), vol=0, line=False)
        part("skin1", E(x, y, rx, ry), ("skin2", E(x - 0.8, y - 1, rx * 0.6, ry * 0.55)))
        for k in (-1.4, 0.4, 2.2):
            line(A(x + k, y - 0.4, x + k - 0.6, y + 2.4), "skin0")
        f.dot(*t(A(x - 1.4, y - 2))[0], "skin3")


def ookazi_draw(f, p, w, b):
    lift = 2.5 * math.sin(p * 2) + 6 * w + 10 * b
    # the dusk sky over the burning town
    f.part("sky0", S(2, 6, 20, 0, 60, 0, 78, 6, 80, 40, 74, 72, 6, 72, 0, 40),
           vol=0, line=False)
    f.part("sky1", A(0, 16, 20, 20, 44, 14, 62, 20, 80, 18, 80, 40, 0, 40), vol=0, line=False)

    def tongue(n, x, y, tx, ty, wide, col="fire2"):
        sway = math.sin(p * 2 + n) * 2
        ty -= lift * 0.5
        f.part(col, C((x, y), ((x + tx) / 2 - sway, (y + ty) / 2), (tx + sway, ty), wide, 0.6),
               vol=0)
        f.flat("fire3", C((x, y), ((x + tx) / 2 - sway, (y + ty) / 2 + 1),
                          ((x + tx * 2) / 3 + sway, (y + ty * 2) / 3), wide * 0.45, 0.4))

    # flames rising into the sky
    tongue(0, 31, 24, 21, 0, 6)
    tongue(1, 68, 30, 63, 0, 8)
    tongue(2, 70, 20, 75, 2, 4)
    tongue(3, 44, 22, 41, 4, 4, "fire1")
    for n, (x, y, tx, ty, wd) in enumerate((
            (6, 34, 2, 14, 10), (16, 36, 13, 16, 9), (26, 34, 30, 18, 10),
            (38, 30, 44, 12, 9), (48, 30, 46, 16, 10), (58, 30, 56, 18, 8))):
        tongue(n + 4, x, y, tx, ty, wd, "fire1")
    # the temple: pale wall and arched door, broken roof, columns
    f.part("stone2", S(24, 60, 24, 40, 32, 31, 42, 30, 52, 40, 52, 66, 24, 66),
           ("stone3", S(27, 58, 28, 42, 36, 35, 44, 42, 46, 60)))
    for y in (44, 51, 58):
        f.line(A(26, y, 50, y), "stone2")
    f.grain("stone1", "stone3", A(24, 30, 52, 30, 52, 66, 24, 66), 40, 90, 1, 161)
    f.grain("fire2", "stone3", A(24, 30, 52, 30, 52, 66, 24, 66), 16, 270, 2, 162)
    for x, y in ((30, 46), (36, 48), (42, 46), (31, 55), (43, 56)):
        f.part("stone1", A(x, y, x + 2.6, y, x + 2.6, y + 3.6, x, y + 3.6), vol=0, line=False)
        f.dot(*A(x + 1, y + 1.4)[0], "fire3" if int(p * 4 + x) % 3 else "fire2")
    f.part("stone0", S(35, 66, 35, 58, 38, 55, 41, 58, 41, 66), vol=0)
    f.part("stone1", A(32, 30, 42, 17, 46, 22, 50, 14, 55, 24, 66, 28, 66, 33, 34, 33))
    f.part("stone0", A(48, 29, 78, 30, 78, 36, 62, 38, 50, 37), vol=1)
    f.part("ink", A(52, 31, 56, 31, 58, 36, 53, 36), vol=0, line=False)
    for x in (54, 61, 69):
        f.part("stone2", A(x, 36, x + 3.6, 36, x + 3.6, 68, x, 68),
               ("stone1", A(x + 2, 36, x + 3.6, 36, x + 3.6, 68, x + 2, 68)))
        f.line(A(x + 0.8, 37, x + 0.8, 67), "stone3")
        f.part("stone1", A(x - 1, 35, x + 4.6, 35, x + 4.6, 37.6, x - 1, 37.6))
        for y in (44, 54, 62):
            f.line(Q(x, y, x + 2, y + 1.6, x + 3.6, y), "ink")
    f.part("stone1", A(20, 66, 56, 66, 58, 72, 18, 72))
    f.part("stone0", A(40, 58, 46, 57, 49, 66, 39, 66), vol=1)
    # bare burnt trunks at both sides
    for trunk in ((12, 70, 8, 48, 2, 32), (8, 48, 14, 40, 17, 32), (68, 74, 76, 52, 77, 24),
                  (75, 42, 70, 36, 66, 26)):
        f.part("ink", C(trunk[:2], trunk[2:4], trunk[4:], 3.2, 0.8), vol=0)
    # the blaze that fills the left and the foreground
    for n, (x, y, tx, ty, wd, col) in enumerate((
            (8, 56, 2, 30, 14, "fire1"), (18, 52, 16, 26, 15, "fire2"),
            (26, 56, 32, 36, 12, "fire1"), (16, 72, 10, 48, 17, "fire2"),
            (30, 74, 27, 58, 14, "fire1"), (6, 78, 2, 60, 12, "fire2"),
            (44, 78, 42, 66, 14, "fire2"), (58, 78, 55, 62, 13, "fire1"),
            (70, 76, 74, 60, 12, "fire2"), (36, 78, 34, 70, 10, "fire1"))):
        tongue(n + 11, x, y, tx, ty, wd, col)
    for n, (x, y, r) in enumerate(((6, 40, 6), (15, 46, 7), (9, 55, 8), (20, 62, 7), (5, 70, 8),
                                   (16, 74, 8), (29, 76, 7), (60, 74, 7), (72, 70, 8), (47, 77, 6))):
        x, y = x + math.sin(p * 2 + n) * 1.1, y - 1.2 * (w + b) + math.cos(p * 2 + n) * 0.8

        def puff(dx, dy, k):
            pts = []
            for i in range(18):
                a = i * math.pi / 9
                q = r * k * (1 if i % 2 else 0.74)
                pts += [x + dx + math.cos(a) * q, y + dy + math.sin(a) * q]
            return A(*pts)

        f.part("fire0", puff(0, 0, 1.08), vol=0)
        f.part("fire1", puff(-0.4, -1, 0.82), vol=0, line=False)
        f.part("fire2", puff(-1, -1.8, 0.54), vol=0, line=False)
        f.part("fire3", puff(-1.6, -2.4, 0.24), vol=0, line=False)
        f.line(Q(x - r * 0.6, y + r * 0.4, x, y + r * 0.1, x + r * 0.6, y + r * 0.5), "stone0")
    town = A(0, 26, 24, 26, 24, 66, 80, 62, 80, 80, 0, 80)
    flow = math.sin(p * 2) * 12
    for col, over, n, seed, a in (("fire0", "fire1", 80, 163, 285), ("fire3", "fire2", 80, 164, 275),
                                  ("fire1", "fire2", 70, 165, 280), ("stone0", "fire1", 60, 166, 250),
                                  ("fire2", "stone2", 30, 167, 270), ("ink", "fire0", 30, 168, 240)):
        f.grain(col, over, town, n, a + flow, 2, seed)
    f.grain("sky1", "sky0", A(0, 0, 80, 0, 80, 26, 0, 26), 60, 5, 6, 169)
    f.grain("stone0", "sky0", A(0, 14, 40, 14, 40, 30, 0, 30), 40, 100, 3, 170)
    for i in range(70):
        x, y = (i * 37) % 78 + 1, 50 + (i * 23) % 29
        if 22 < x < 54 and y < 68:
            continue
        sway = math.sin(p * 2 + i) * 0.8
        f.part("fire%d" % (i % 3), Z(2.2, 0.4, x, y, x + 1.6 + sway, y - 3.4), vol=0, line=i % 2 == 0)
    for x, y, r in ((10, 62, 5), (22, 66, 6), (34, 76, 5), (62, 74, 5)):
        f.part("stone0", E(x, y + math.sin(p + x), r, r * 0.6), vol=1)
        f.line(Q(x - r, y - 2, x, y - 5, x + r, y - 2), "fire3", on=False)
    for i in range(10):
        k = (p / (2 * math.pi) + i * 0.31) % 1
        f.dot(*A(8 + (i * 29) % 64, 60 - 46 * k - 8 * b)[0], "fire3")


def tremendous_draw(f, p, w, b):
    f.part("fire1", S(4, 4, 24, 0, 58, 0, 76, 4, 80, 40, 76, 76, 40, 80, 4, 76, 0, 40),
           vol=0, line=False)
    rise = (p / (2 * math.pi))
    for i in range(22):
        x = 8 + (i * 31) % 66
        y = 8 + ((i * 17 - rise * 34 * (1 + w + b)) % 66)
        wd = 3 + (i % 3) * 1.6
        sway = math.sin(p + i) * 2
        f.part("fire%d" % (2 if i % 3 else 0),
               C((x, y + 9), (x - 3 + sway, y + 3), (x + 1, max(y - 6, 2)), wd, 0.5),
               vol=0, line=False)

    pit = A(2, 2, 78, 2, 78, 78, 2, 78)
    for col, over, n, seed, a in (("fire0", "fire1", 130, 171, 268), ("fire2", "fire1", 90, 172, 276),
                                  ("fire1", "fire0", 40, 173, 272), ("fire1", "fire2", 30, 174, 264)):
        f.grain(col, over, pit, n, a + math.sin(p * 2 + seed) * 10, 5, seed)

    # three women falling, each with long dark red hair streaming upward
    def person(n, pivot, hair, head, torso, legs, arms):
        dy = math.sin(p + n * 1.6) * 1.6 - 2 * w + 3 * b
        turn = 6 * math.sin(p + n) + (14 * b - 7 * w) * (1 if n % 2 else -1)

        def t(pts):
            return rot(mv(pts, 0, dy * ART), A(*pivot)[0], turn)

        f.part("hair0", t(S(*hair)))
        for i, (x, y) in enumerate(list(zip(hair[::2], hair[1::2]))[:3]):
            wave = math.sin(p * 2 + n + i) * 1.8
            f.part("hair1" if i else "hair0",
                   t(C(head, ((head[0] + x) / 2 + wave, (head[1] + y) / 2),
                       (x + wave, y), 5 - i, 1.2)))
        for a, m, c in legs:
            f.part("skin0", t(C(a, m, c, 4.6, 3)))
        f.part("cloth1", t(S(*torso)))
        for i, (x, y) in enumerate(list(zip(hair[::2], hair[1::2]))[:5]):
            wave = math.sin(p * 2 + n + i) * 1.8
            f.line(t(Q(head[0] - 1, head[1] - 2, (head[0] + x) / 2 + wave, (head[1] + y) / 2 - 1,
                       x + wave * 0.6, y + 1)), "hair1" if i % 2 else "ink")
        f.part("cloth1", t(S(*torso)))
        pts = list(zip(torso[::2], torso[1::2]))
        cx = sum(x for x, _ in pts) / len(pts)
        cy = sum(y for _, y in pts) / len(pts)
        f.line(t(Q(cx - 3, cy - 3, cx + 0.6, cy, cx - 1, cy + 4)), "cloth0")
        f.line(t(Q(cx + 1, cy - 4, cx + 3, cy - 1, cx + 2.4, cy + 3)), "cloth0")
        f.line(t(Q(cx - 4, cy - 1, cx - 2, cy + 2, cx - 3, cy + 4)), "ink")
        for a, m, c in arms:
            f.part("skin1", t(C(a, m, c, 4, 2.6)))
            f.part("skin1", t(E(c[0], c[1], 1.8, 1.8)))
        f.part("skin1", t(E(head[0], head[1], 3.8, 4.2)))
        f.line(t(Q(head[0] - 3.6, head[1] - 1, head[0] - 1, head[1] - 4.6, head[0] + 3, head[1] - 3)), "hair0")
        f.line(t(A(head[0] - 2, head[1], head[0] - 0.6, head[1] + 0.3)), "ink")
        f.line(t(A(head[0] + 0.8, head[1] + 0.3, head[0] + 2.2, head[1])), "ink")
        f.dot(*t(A(head[0], head[1] + 2.4))[0], "skin0")

    person(0, (22, 24), (1, 1, 19, 1, 26, 10, 30, 14, 22, 20, 12, 17, 1, 13),
           (26, 17), (30, 13, 32, 20, 27, 27, 19, 28, 14, 26, 16, 20, 23, 21),
           (((19, 27), (18, 34), (8, 39)), ((22, 29), (21, 37), (12, 47))),
           (((20, 23), (19, 27), (16, 30)),))
    person(1, (58, 24), (71, 1, 60, 1, 50, 10, 51, 18, 57, 13, 64, 8),
           (53, 16), (55, 12, 60, 15, 57, 24, 60, 28, 66, 30, 63, 35, 55, 32, 51, 25, 52, 18),
           (((60, 32), (55, 39), (60, 48)), ((55, 32), (53, 38), (52, 44))),
           (((58, 14), (71, 15), (57, 26)), ((53, 20), (46, 23), (50, 29))))
    person(2, (66, 62), (80, 34, 80, 50, 70, 52, 68, 57, 61, 55, 60, 49, 68, 41),
           (63, 53), (67, 56, 72, 58, 71, 67, 72, 75, 63, 75, 63, 67, 62, 59),
           (((66, 74), (65, 77), (66, 80)), ((70, 74), (71, 77), (71, 80))),
           (((70, 61), (76, 66), (71, 72)), ((63, 62), (60, 70), (49, 73))))


def revolution_draw(f, p, w, b):
    # the blaze of banners and light behind the army
    f.part("sun1", S(4, 6, 22, 0, 60, 0, 76, 8, 80, 40, 76, 66, 4, 66, 0, 34),
           vol=0, line=False)
    for x0 in (6, 30, 44, 68):
        f.part("sun0", Z(6, 3, x0, 2, x0 + 14, 46), vol=0, line=False)

    def star_(x, y, r, n):
        r *= 1 + 0.08 * math.sin(p * 2 + n) + 0.3 * b
        for a in range(8):
            q = polar((x * ART, y * ART), a * 45 + 12 * math.sin(p + n), r * ART * (1 if a % 2 else 0.66))
            q = (min(max(q[0], 3), 93) / ART, min(max(q[1], 3), 93) / ART)
            f.part("sun2", Z(4, 0.4, x, y, *q), vol=0, line=False)
        f.part("sun3", E(x, y, r * 0.22, r * 0.22), vol=0, line=False)

    star_(21, 12, 22, 0)
    star_(54, 10, 20, 2)
    back = A(2, 2, 78, 2, 78, 60, 2, 60)
    for col, over, n, seed, a in (("sun0", "sun1", 70, 181, 66), ("sun2", "sun1", 40, 182, 70),
                                  ("sun1", "sun0", 30, 183, 60), ("ink", "sun0", 24, 184, 66),
                                  ("horse0", "sun1", 30, 185, 110)):
        f.grain(col, over, back, n, a, 5, seed)
    for n, (x, y, x1, y1) in enumerate(((2, 16, 24, 34), (6, 34, 22, 52), (58, 26, 76, 8),
                                        (62, 46, 78, 30), (16, 56, 28, 34), (48, 36, 58, 24))):
        d = math.sin(p * 2 + n) * 1.4
        f.part("steel1", C((x, y), ((x + x1) / 2 + d, (y + y1) / 2 - 2), (x1, y1), 1.4, 0.6), vol=0)
        f.line(Q(x, y - 1, (x + x1) / 2 + d, (y + y1) / 2 - 3, x1, y1 - 1), "cool0")
    # raised blades
    bob = math.sin(p) * 1.2

    def sword(x0, y0, x1, y1, n):
        d = math.sin(p + n) * 1.2 - 3 * w
        f.part("steel1", Z(2.4, 0.6, x0, y0 + d, x1, y1 + d), vol=1)

    sword(68, 14, 77, 32, 1)
    sword(8, 30, 12, 54, 2)
    # the general on foot-soldiers' shoulders: green cloak, raised long sword
    rise = bob - 3 * w - 1.5 * b

    def m(pts):
        return mv(pts, 0, rise * ART)

    tipx, tipy = 56 + 4 * w - 8 * b, 3 - 1 * b + 6 * w
    hand = (37, 27 + 3 * w - 3 * b)
    f.part("steel1", m(Z(3.2, 0.8, *hand, tipx, tipy)), vol=0)
    f.line(m(A(*hand, tipx, tipy)), "steel2")
    f.part("green0", m(S(32, 30, 42, 30, 44, 44, 40, 56, 30, 52, 28, 40)))
    f.part("green1", m(C((34, 34), (22, 42 + bob), (26, 52), 7, 3)))
    f.part("steel1", m(S(34, 32, 42, 32, 43, 44, 35, 46)),
           ("steel0", m(A(39, 32, 43, 32, 43, 46, 40, 46))))
    f.part("steel0", m(C((35, 34), (32, 32), hand, 4, 3.4)))
    f.part("skin1", m(E(hand[0], hand[1], 2.2, 2.2)))
    f.part("skin1", m(E(40, 27, 3.6, 4.2)))
    f.part("steel2", m(S(35.5, 25, 36, 20, 41, 18.5, 45, 22, 44.5, 27, 40.5, 23.5)))
    f.dot(*m(A(39, 27))[0], "ink")
    f.dot(*m(A(42, 27))[0], "ink")
    f.line(m(A(38, 25.4, 40, 26)), "horse0")
    f.line(m(A(41.4, 26, 43.4, 25.4)), "horse0")
    f.line(m(A(39.4, 29.6, 41.6, 29.6)), "horse0")
    for k in range(3):
        sway = math.sin(p * 2 + k) * 1.4
        f.part("sun2", m(C((37, 22 + k), (32 - k, 24 + k * 2 + sway), (30 - k + sway, 30 + k * 2), 2.4, 0.4)),
               vol=0)
    f.part("steel1", m(C((40, 40), (41, 46), (40, 52), 5, 2)))
    for y in (36, 39, 42):
        f.line(m(Q(34, y, 38, y + 2, 42, y)), "steel0")
        f.line(m(Q(34, y - 1, 38, y + 1, 42, y - 1)), "steel2")
    f.line(m(Q(31, 33, 24, 42 + bob, 26, 51)), "green0")
    f.line(m(Q(33, 34, 27, 43 + bob, 29, 50)), "green1")
    f.part("sun2", m(E(34, 33, 2.6, 2.6)))
    f.line(m(A(36, 27, 41, 29.4)), "skin0")
    f.twinkle(m(A(tipx, tipy))[0], "steel2", int(2 + 3 * max(w, b)))

    # the war horse at the right, rearing its head
    def h(pts):
        return rot(mv(pts, 0, bob), A(58, 64)[0], -7 * w + 5 * b)

    f.part("horse1", h(S(48, 46, 58, 40, 68, 46, 72, 60, 64, 74, 52, 72, 46, 58)),
           ("horse0", h(A(62, 46, 72, 52, 72, 66, 62, 70))))
    f.part("horse1", h(C((54, 52), (54, 34), (62, 27), 14, 9)))
    f.part("horse2", h(S(56, 24, 63, 21, 70, 28, 75, 40, 71, 45, 66, 38, 58, 32)))
    f.part("horse1", h(A(58, 24, 57, 17, 62, 22)))
    f.part("horse1", h(A(65, 22, 68, 16, 69, 25)))
    for k in range(5):
        f.part("horse0", h(Z(3, 0.6, 60 - k * 2.4, 25 + k * 5, 52 - k * 2.6, 27 + k * 6 + bob)))
    f.line(h(A(68, 40, 62, 32, 66, 27)), "ink")
    f.line(h(Q(72, 40, 60, 46, 52, 54)), "ink")
    f.dot(*h(A(64, 29))[0], "ink")
    f.part("steel1", h(A(60, 26, 67, 24, 70, 32, 66, 34)))
    f.line(h(Q(56, 30, 52, 40, 54, 52)), "horse1")
    f.line(h(Q(70, 30, 74, 36, 73, 43)), "sun3")
    f.line(h(Q(52, 48, 60, 56, 68, 58)), "horse0")
    f.line(h(Q(50, 62, 56, 68, 62, 70)), "ink")
    for x, y in ((54, 46), (58, 50), (62, 52), (66, 30), (68, 36)):
        f.part("sun2", h(E(x, y, 1.4, 1.4)))
    f.part("sun2", h(S(46, 58, 58, 60, 60, 74, 52, 80, 42, 78, 44, 66)),
           ("horse1", h(A(54, 60, 60, 62, 60, 76, 54, 80))))
    # the soldiers crowding the foreground
    for n, (x, y, col, helm) in enumerate((
            (8, 60, "green1", "steel2"), (22, 70, "steel0", "steel1"),
            (38, 62, "green0", "steel1"), (38, 76, "green1", "green1"),
            (68, 74, "steel0", "steel0"), (74, 58, "horse0", "steel1"))):
        d = math.sin(p + n * 1.3) * 1.2 - 3 * b * (n % 2)
        y += d
        f.part(col, S(x - 10, 82, x - 8, y + 7, x, y + 3, x + 8, y + 7, x + 10, 82))
        f.part(helm, E(x, y, 6, 6.6), ("skin0", E(x, y + 2.4, 3.4, 3)) if n != 1 else
               ("steel1", E(x - 1.5, y - 1.5, 3, 3)))
        f.line(Q(x - 5, y - 1, x - 3, y - 5, x + 1, y - 5.6), "steel2")
        f.line(Q(x - 5.6, y + 1, x, y + 3 if n == 1 else y - 0.4, x + 5.6, y + 1), "ink")
        for dx in (-4, 0, 4):
            f.line(A(x + dx, y + 9, x + dx * 1.3, 79), "ink")
            f.line(A(x + dx + 1, y + 9, x + dx * 1.3 + 1, 79), "skin0" if n % 2 else "steel2")
    f.part("steel0", E(22, 74 + math.sin(p) * 0.8, 9, 10), ("steel1", E(20, 71, 5, 6)))
    f.part("cool0", E(67, 72, 7, 8), ("cool0", E(66, 70, 4, 4)))


FIRE = [(232, 24, 48), (248, 104, 24), (255, 208, 24), (255, 248, 168)]

FIGURES = {
    "Sparks": (Palette(fire=FIRE, night=[(32, 32, 72), (88, 32, 144)],
                       cool=[(72, 120, 216)]), sparks_draw),
    "Hinotama": (Palette(fire=[(152, 64, 48), (232, 128, 40), (255, 200, 40),
                               (255, 240, 96), (255, 255, 232)],
                         night=[(24, 16, 40), (56, 32, 120), (88, 56, 184)]),
                 hinotama_draw),
    "FinalFlame": (Palette(fire=[(224, 16, 8), (248, 96, 0), (255, 208, 8), (255, 248, 96)],
                           skin=[(24, 40, 8), (32, 88, 40), (104, 152, 56),
                                 (208, 232, 168)]), final_flame_draw),
    "Ookazi": (Palette(fire=[(200, 40, 48), (232, 80, 40), (255, 152, 48), (255, 240, 112)],
                       stone=[(72, 40, 56), (144, 80, 72), (232, 136, 88), (255, 208, 160)],
                       sky=[(80, 72, 104), (200, 48, 88)]), ookazi_draw),
    "Tremendous": (Palette(fire=[(224, 48, 24), (248, 88, 24), (255, 176, 24)],
                           hair=[(88, 8, 0), (136, 32, 16)],
                           skin=[(136, 56, 32), (216, 128, 80), (255, 208, 160)],
                           cloth=[(56, 88, 136), (16, 152, 224)]), tremendous_draw),
    "Revolution": (Palette(sun=[(136, 56, 24), (232, 104, 24), (255, 208, 64),
                                (255, 255, 200)],
                           steel=[(56, 72, 112), (128, 152, 184), (240, 248, 255)],
                           horse=[(120, 72, 32), (200, 136, 48)],
                           green=[(48, 104, 40), (112, 168, 72)],
                           skin=[(232, 176, 128)],
                           cool=[(32, 96, 128)]), revolution_draw),
}
