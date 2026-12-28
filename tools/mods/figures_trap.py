"""House of Adhesive Tape, Eatgaboon, Invisible Wire, Acid Trap Hole and
Widespread Ruin, traced over their card art (all coordinates are art pixels).
See figures_fire.py for what draw(f, p, w, b) takes."""
import math

from figlib import ART, A, C, E, Q, S, Z, Palette, mv, polar, rot


def adhesive_draw(f, p, w, b):
    squash = 1 + 0.02 * math.sin(p) - 0.1 * w + 0.09 * b

    def t(pts):
        return [(48 + (x - 48) / squash ** 0.5, 84 - (84 - y) * squash) for x, y in pts]

    # chimney, then the walls of the little house
    f.part("wall1", t(S(20, 3, 27, 1, 30, 8, 34, 13, 31, 20, 25, 19, 23, 10)),
           ("wall0", t(A(30, 5, 36, 14, 32, 22, 29, 12))))
    f.part("wall2", t(E(23.5, 2.6, 3.8, 2)))
    for y in (8, 13):
        f.line(t(Q(23, y, 27, y + 3, 33, y)), "wall0")
    f.part("wall1", t(A(14, 36, 40, 34, 54, 16, 66, 34, 69, 56, 40, 58, 15, 56)),
           ("wall2", t(A(40, 34, 54, 18, 65, 34, 62, 44, 44, 42))),
           ("wall0", t(A(14, 36, 24, 36, 22, 56, 15, 56))))
    # the scaly red roof, two slopes
    f.part("roof1", t(S(12, 37, 18, 24, 30, 14, 42, 9, 54, 8, 56, 14, 48, 20, 42,
                        32, 38, 40, 24, 39, 13, 39)),
           ("roof2", t(A(30, 14, 46, 9, 50, 14, 34, 24))))
    f.part("roof1", t(S(48, 8, 55, 9, 62, 20, 68, 32, 68, 38, 64, 36, 58, 24, 52,
                        18, 46, 22)), ("roof0", t(A(56, 12, 68, 32, 68, 38, 58, 22))))
    for row in range(7):
        y = 13 + row * 4
        x = 36 - row * 4
        while x < 50 - row * 1.4:
            f.line(t(Q(x - 2, y, x, y + 3, x + 2, y)), "roof0")
            x += 4.6
    # the round gable ornament
    f.part("wall1", t(E(53, 22, 5.6, 6)), ("wall2", t(E(52, 20.5, 3.4, 3.4))))
    f.line(t(Q(49, 25, 53, 28, 58, 24)), "wall0")
    # window and door, dark, with the little blue people stuck inside
    f.part("ink", t(A(15, 39, 34, 38.5, 34, 47, 16, 48)), vol=0)
    f.part("ink", t(S(45, 56, 45, 44, 49, 37, 56, 35, 63, 39, 65, 46, 65, 57)), vol=0)
    f.part("wall2", t(S(42, 56, 42, 44, 47, 36, 56, 32.5, 65, 37, 68, 46, 68, 56, 65,
                        56, 65, 46, 62, 39, 56, 35.5, 49, 37.5, 45.5, 44, 45, 56)),
           vol=1)

    def person(x, y, s, lean):
        def q(*v):
            return t(rot(A(*[x + dx * s if i % 2 == 0 else y + dx * s
                             for i, dx in enumerate(v)]), A(x, y)[0], lean))

        f.part("blue1", q(-2, -1, 2, -1, 2.6, 5, -2.6, 5))
        f.part("blue2", q(-1.6, -5, 1.6, -5, 1.6, -1.6, -1.6, -1.6))
        f.part("blue1", q(-2, 0, -6, -3, -7, -1.4, -2, 2), line=False)
        f.part("blue1", q(2, 0, 6, -3, 7, -1.4, 2, 2), line=False)
        f.part("blue0", q(-2.6, 5, -1, 5, -3, 10, -4.6, 9), line=False)
        f.part("blue0", q(1, 5, 2.6, 5, 4.6, 9, 3, 10), line=False)

    wig = math.sin(p * 2) * 12
    person(55, 44, 1.25, wig)
    person(28, 42, 0.8, 70 + wig)
    # the green hill in front
    f.part("grass1", t(S(0, 68, 8, 60, 24, 54, 40, 52.5, 56, 53, 72, 57, 80, 61,
                         80, 76, 60, 82, 20, 82, 0, 76)),
           ("grass2", t(S(10, 62, 28, 54, 44, 54, 58, 62, 40, 68, 20, 68))),
           ("grass0", t(A(0, 74, 20, 72, 30, 80, 0, 80))))
    for i in range(26):
        x, y = 4 + (i * 29) % 72, 58 + (i * 13) % 20
        f.line(t(A(x, y, x + 1.5, y - 1.5)), "grass0" if i % 2 else "grass2")
    # the yellow glue running out of the door and down to the hole
    ooze = math.sin(p) * 1.2 + 4 * b
    f.part("glue1", t(S(48, 52, 56, 52, 58, 49, 62, 50, 60, 57, 66, 61, 70, 66, 71,
                        70 + ooze * 0.4, 66, 73, 56, 72, 46, 74, 40, 80, 33, 82,
                        26, 81, 27, 75, 36, 71, 46, 67, 58, 64, 52, 59)),
           ("glue2", t(A(49, 53, 57, 52, 60, 58, 68, 66, 60, 68, 58, 60))),
           ("glue0", t(A(30, 78, 46, 72, 40, 80, 30, 82))))
    f.part("ink", t(S(36, 70, 42, 69, 46, 72, 52, 76, 40, 77, 36, 75)), vol=0)
    person(61, 57, 0.95, -wig - 14)
    if b > 0:
        # the glue leaps out to grab
        for i, (x, y) in enumerate(((4, 46), (14, 16), (70, 12), (78, 46))):
            q = (48 + (x - 48) * b, 66 + (y - 66) * b)
            top = ((48 + q[0]) / 2, min(q[1], 66) - 14 * b)
            f.part("glue1", t(C((52 + i * 3, 66), top, q, 6, 2)))
            f.part("glue1", t(E(q[0], q[1] + 1, 3, 4)), ("glue2", t(E(q[0] - 1, q[1], 1.4, 2))))


def eatgaboon_draw(f, p, w, b):
    open_ = 2 * math.sin(p) + 8 * w - 10 * b

    def up(pts):
        return rot(pts, A(62, 40)[0], 0.9 * open_)

    def down(pts):
        return rot(pts, A(30, 56)[0], 0.9 * open_)

    # red feelers round the edge
    for i, (a, m, c) in enumerate((((48, 16), (58, -1), (66, 14)), ((64, 28), (72, 8), (72, 20)),
                                   ((68, 50), (78, 44), (77, 30)), ((20, 62), (2, 64), (6, 76)),
                                   ((16, 48), (2, 46), (5, 58)), ((24, 70), (18, 82), (8, 74)))):
        wig = math.sin(p * 2 + i) * 2.4
        f.part("red1", C(a, (m[0] + wig, m[1]), (c[0], c[1] + wig), 2.4, 0.8), line=False)
    # the upper jaw: an orange gum curling over the top left, with its teeth
    f.part("gum1", up(S(3, 22, 8, 10, 18, 2, 32, 0, 45, 6, 49, 16, 44, 20, 38, 12,
                        28, 9, 17, 13, 12, 22, 13, 30, 17, 36, 10, 36, 4, 30)),
           ("gum2", up(S(8, 12, 18, 4, 30, 2, 22, 8, 14, 14, 8, 22))),
           ("gum0", up(S(44, 8, 50, 16, 44, 20, 38, 12))))
    f.part("red0", up(S(13, 24, 18, 14, 28, 10, 38, 13, 42, 20, 34, 24, 24, 30, 16, 32)),
           vol=0)
    for x0, y0, x1, y1 in ((10, 14, 17, 20), (17, 8, 22, 17), (27, 6, 29, 16),
                           (36, 7, 35, 17), (44, 10, 40, 18), (7, 22, 16, 24),
                           (7, 29, 16, 29)):
        dx, dy = x1 - x0, y1 - y0
        f.part("fang1", up(A(x0 - dy * 0.3, y0 + dx * 0.3, x1, y1, x0 + dy * 0.3,
                             y0 - dx * 0.3)))
    # the lower jaw at the bottom right
    f.part("gum1", down(S(74, 52, 76, 62, 70, 72, 56, 79, 42, 80, 30, 74, 27, 66,
                          34, 68, 44, 73, 56, 70, 64, 62, 66, 52)),
           ("gum0", down(S(72, 60, 70, 72, 56, 79, 42, 80, 56, 73, 66, 66))))
    f.part("red0", down(S(34, 66, 44, 71, 56, 68, 62, 60, 66, 52, 56, 58, 44, 64)), vol=0)
    # the knot of red coils, each writhing
    def coil(n, wide, *v):
        pts = []
        for i in range(0, len(v), 2):
            k = i // 2
            pts += [v[i] + math.sin(p + n * 1.7 + k * 1.9) * 1.6,
                    v[i + 1] + math.cos(p + n + k * 2.3) * 1.4]
        curve = []
        ctrl = [(pts[i], pts[i + 1]) for i in range(0, len(pts), 2)]
        for i in range(len(ctrl) - 1):
            p0, p1 = ctrl[max(i - 1, 0)], ctrl[i]
            p2, p3 = ctrl[i + 1], ctrl[min(i + 2, len(ctrl) - 1)]
            for s in range(6):
                u = s / 6
                curve += [0.5 * (2 * p1[j] + (p2[j] - p0[j]) * u
                                 + (2 * p0[j] - 5 * p1[j] + 4 * p2[j] - p3[j]) * u * u
                                 + (3 * p1[j] - p0[j] - 3 * p2[j] + p3[j]) * u ** 3)
                          for j in (0, 1)]
        curve += list(ctrl[-1])
        f.part("red1", Z(wide, wide, *curve))
        f.line(A(*curve[4:-4]), "red2")
        f.part("red1", E(pts[-2], pts[-1], wide / 2, wide / 2))

    coil(0, 9, 22, 34, 34, 34, 44, 40, 58, 36, 68, 32)
    coil(1, 9, 14, 44, 20, 54, 14, 62, 20, 68)
    coil(2, 9, 60, 42, 70, 46, 62, 56, 68, 62, 58, 66)
    coil(3, 10, 30, 36, 18, 40, 24, 50, 30, 58, 22, 66, 30, 70)
    coil(4, 10, 36, 46, 46, 50, 38, 58, 44, 66, 36, 74)
    coil(5, 10, 42, 42, 56, 46, 48, 54, 54, 62, 56, 72, 46, 74)
    # the lower teeth close over the coils
    for x0, y0, x1, y1 in ((73, 57, 64, 56), (70, 66, 63, 62), (61, 75, 57, 66),
                           (50, 79, 48, 70), (38, 78, 42, 69)):
        dx, dy = x1 - x0, y1 - y0
        f.part("fang1", down(A(x0 - dy * 0.3, y0 + dx * 0.3, x1, y1, x0 + dy * 0.3,
                               y0 - dx * 0.3)))
    # the blue rat caught among them
    bob = math.sin(p * 2) * 0.8 - 2 * w + 2 * b

    def t(pts):
        return mv(pts, 0, bob)

    f.part("rat1", t(S(25, 24, 33, 22, 42, 26, 48, 34, 50, 44, 47, 45, 44, 38, 36,
                       37, 28, 33)), ("rat0", t(A(34, 34, 46, 34, 49, 44, 44, 40))))
    f.part("rat1", t(S(36, 20, 42, 15, 48, 17, 54, 19, 61, 22, 63, 26, 57, 27, 55,
                       30, 46, 31, 40, 28)), ("rat2", t(A(40, 19, 52, 19, 56, 23, 44, 22))))
    f.part("rat1", t(S(36, 20, 37, 15, 42, 16, 41, 21)))
    f.part("rat2", t(S(41, 16, 43, 13, 47, 16, 44, 19)))
    f.part("eye1", t(E(48.5, 22, 2.6, 2.6)), vol=0)
    f.dot(*t(A(48.5, 22))[0], "ink")
    f.line(t(A(55, 28, 62, 26.5)), "ink")
    f.dot(*t(A(61.5, 24))[0], "ink")


def wire_draw(f, p, w, b):
    sway = math.sin(p) * 1.4

    def t(pts):
        return rot(mv(pts, sway, 0), A(42, 40)[0], 7 * b - 6 * w + 2 * math.sin(p))

    wires = ((0, 14, 80, 46), (0, 32, 80, 24), (0, 52, 80, 14), (6, 0, 70, 76),
             (80, 4, 4, 62), (30, 0, 80, 64), (0, 42, 80, 50))
    # the dim cell behind the figure
    f.part("back0", S(10, 4, 70, 4, 78, 40, 70, 74, 12, 74, 2, 40), vol=0, line=False)
    f.part("back1", E(56, 14, 11, 9), vol=0, line=False)
    f.part("back1", E(16, 56, 9, 10), vol=0, line=False)
    for x0, y0, x1, y1 in wires[4:]:
        f.line(A(x0, y0, x1, y1), "wire0", on=False)
    flail = math.sin(p * 2) * 2 * (1 - b)
    # the standing leg and the kicked-back one
    f.part("ink", t(Z(7, 6, 35, 58, 36, 80)), vol=0)
    f.part("armor1", t(C((46, 52), (58, 56), (62 + flail, 64), 8, 6)))
    f.part("armor0", t(C((60 + flail, 62), (66, 66), (65 + flail, 74), 5, 4)))
    f.part("armor2", t(S(60, 62, 66, 62, 68, 70, 64, 73, 62, 68)))
    # skirt plates
    f.part("armor2", t(S(30, 42, 46, 40, 50, 52, 46, 60, 40, 56, 36, 58, 28, 52)),
           ("armor3", t(A(31, 44, 38, 44, 36, 56, 30, 52))),
           ("armor1", t(A(42, 42, 50, 52, 46, 60, 42, 56))))
    for x in (35, 41):
        f.line(t(A(x, 43, x - 1, 57)), "armor0")
    # the arm flung down and forward, clawed hand
    f.part("armor1", t(C((30, 30), (20, 42), (24, 54), 8, 6)))
    f.part("armor2", t(C((24, 46), (20, 54), (23, 60 + flail), 7, 5)))
    for dx, dy in ((-3, 8), (0, 9), (3, 8)):
        f.part("armor3", t(Z(2, 0.8, 23, 58 + flail, 23 + dx, 58 + dy + flail)))
    # chest, red seam and the folded arm across it
    f.part("armor1", t(S(28, 20, 40, 18, 50, 24, 48, 36, 44, 42, 30, 42, 26, 30)),
           ("armor0", t(A(40, 30, 50, 28, 44, 42, 36, 42))))
    f.part("red1", t(A(28, 37, 46, 36, 45, 40, 30, 41)))
    f.part("armor2", t(C((48, 24), (50, 40), (40, 30), 8, 7)))
    f.part("armor2", t(C((46, 36), (54, 40), (61 - flail, 43), 6, 4)))
    f.part("ink", t(E(62 - flail, 44, 3.2, 2.6)), vol=0)
    f.part("armor3", t(E(46, 22, 8, 7, 15)), ("armor2", t(E(48, 24, 6, 5, 15))))
    f.part("armor3", t(E(26, 22, 8, 7, -15)), ("armor2", t(E(28, 25, 6, 5, -15))))
    # helmeted head, bowed
    f.part("armor2", t(S(32, 6, 38, 2, 45, 5, 46, 14, 40, 20, 33, 16)),
           ("armor3", t(A(34, 6, 39, 3, 38, 10, 33, 12))))
    f.part("armor3", t(E(43, 9, 4.6, 5.4)), ("armor2", t(E(44, 11, 3, 3.4))))
    f.line(t(A(33, 13, 39, 14)), "ink")
    f.line(t(A(34, 11, 37, 11)), "red1")
    # the wires across the figure, biting tighter
    pull = max(b, 0.4 * w)
    for n, (x0, y0, x1, y1) in enumerate(wires[:4]):
        anchor = ((42, 24), (36, 34), (42, 40), (40, 52))[n]
        mid = ((x0 + x1) / 2 + (anchor[0] - (x0 + x1) / 2) * pull,
               (y0 + y1) / 2 + (anchor[1] - (y0 + y1) / 2) * pull)
        f.line(A(x0, y0, *mid, x1, y1), "wire1", on=False)
        k = (p / (2 * math.pi) + n * 0.27) % 1
        f.twinkle(A(x0 + (mid[0] - x0) * k, y0 + (mid[1] - y0) * k)[0], "wire2", 2)
        if b > 0.5:
            f.twinkle(A(*mid)[0], "wire2", 4)


def acid_draw(f, p, w, b):
    sink = 3 * w + 14 * b
    bob = math.sin(p) * 1.2
    # the rock walls of the hole
    f.part("earth1", S(2, 14, 20, 4, 60, 4, 78, 14, 80, 50, 74, 70, 56, 80, 22, 80,
                       6, 70, 0, 40), vol=0)
    for i in range(22):
        a = i * 360 / 22
        q0, q1 = polar((40, 46), a, 30), polar((40, 46), a + 4, 44)
        q1 = (min(max(q1[0], 3), 77), min(max(q1[1], 7), 77))
        f.part("earth%d" % (0 if i % 2 else 2), Z(3.4, 1, *q0, *q1), vol=0, line=False)
    # red and blue streaks falling in from above
    fall = (p * 6 / (2 * math.pi)) % 3
    for x, col, wd in ((12, "streak1", 5), (19, "streak0", 6), (27, "blue1", 9),
                       (37, "streak0", 4), (43, "streak1", 3), (50, "streak1", 4)):
        f.part(col, Z(wd, 1.6, x, 2 + fall * 2, x + 10, 30), vol=1, line=False)
    pool = S(20, 28, 34, 33, 52, 26, 66, 29, 72, 42, 72, 60, 64, 72, 50, 79, 30, 77,
             14, 66, 9, 50, 14, 34)
    f.part("acid1", pool, ("acid2", S(52, 56, 68, 50, 68, 64, 52, 74, 36, 72)),
           ("acid0", S(10, 42, 22, 36, 16, 56, 22, 70, 12, 62)))

    def t(pts):
        return rot(mv(pts, 0, sink + bob), A(40, 40)[0], 4 * math.sin(p) + 10 * b)

    # the armoured one, falling back into it
    f.part("armor1", t(C((50, 40), (60, 48), (68, 54), 5, 3.4)), ("armor0", t(A(56, 46, 68, 52, 68, 56))))
    f.part("armor2", t(S(48, 20, 52, 16, 57, 17, 59, 26, 56, 36, 50, 38, 46, 30)),
           ("armor3", t(E(52, 23, 3, 6, 15))))
    f.part("armor1", t(S(26, 30, 36, 24, 48, 28, 56, 38, 52, 50, 42, 54, 32, 46, 24, 38)),
           ("armor0", t(A(40, 40, 56, 40, 50, 52, 40, 50))),
           ("armor2", t(E(38, 33, 6, 5, 30))))
    for k in range(4):
        f.line(t(A(40 + k * 3, 34 + k, 34 + k * 3, 48 + k)), "armor0")
    f.part("armor1", t(S(31, 24, 36, 20, 41, 22, 41, 30, 34, 31)),
           ("armor0", t(A(31, 24, 41, 22, 40, 25, 32, 27))))
    f.part("gold1", t(S(40, 16, 46, 12, 52, 11, 56, 14, 50, 16, 46, 19)))
    f.dot(*t(A(37, 26))[0], "gold1")
    f.part("armor1", t(C((28, 36), (22, 44), (27, 56), 6, 5)), ("armor2", t(A(25, 38, 29, 38, 28, 52, 26, 50))))
    f.part("armor2", t(C((38, 44), (30, 52), (28, 66), 11, 7)))
    f.part("armor2", t(S(15, 59, 20, 57, 30, 62, 34, 68, 30, 70, 20, 66)),
           ("armor1", t(A(16, 63, 33, 68, 30, 70, 20, 66))))
    for k in range(3):
        f.line(t(A(29 + k * 3, 48 + k * 2, 36 + k * 3, 54 + k * 2)), "armor0")
    # the lip of the acid closing over it as it goes under
    if sink > 1:
        f.part("acid1", S(12, 66 - sink * 0.6, 26, 64 - sink * 0.6, 40, 68 - sink * 0.6,
                          54, 63 - sink * 0.6, 70, 66 - sink * 0.6, 62, 74, 46, 80, 28, 77),
               vol=1)
    for i, (x, y) in enumerate(((15, 40), (16, 47), (25, 74), (33, 76), (45, 68), (56, 55),
                                (66, 62), (62, 36))):
        k = (p / (2 * math.pi) + i * 0.23) % 1
        r = 1 + 2 * k + 1.6 * b * (i % 2)
        f.part("acid2", E(x, y - 3 * k - 10 * b * (i % 3 == 0), r, r), vol=1)
    if b > 0.3:
        for i in range(8):
            q = polar((40, 60), 195 + i * 21, 20 + 18 * b)
            f.part("acid3" if i % 2 else "acid2", E(q[0], q[1], 2, 3.4, 195 + i * 21 + 90), vol=0)


def ruin_draw(f, p, w, b):
    size = 1 + 0.02 * math.sin(p * 2) - 0.26 * w + 0.07 * b
    cx, cy = 42, 50

    def m(x, y):
        return cx + (x - cx) * size, cy + (y - cy) * size

    # the blue sky it tears open
    f.part("sky0", S(2, 8, 20, 0, 62, 0, 78, 10, 80, 44, 76, 72, 52, 80, 14, 76, 0, 44),
           vol=0, line=False)
    for x, y, r in ((8, 24, 8), (66, 8, 9), (12, 6, 7)):
        f.part("sky1", E(x, y, r, r * 0.8), vol=0, line=False)
    for i in range(11):
        a = i * 33 + 8
        q = polar((cx, cy), a, 31 * size)
        e = polar((cx, cy), a, (44 + 4 * math.sin(p * 2 + i) + 6 * b) * size)
        e = (min(max(e[0], 2), 78), min(max(e[1], 2), 78))
        f.part("heat1", Z(7, 0.8, *q, *e), vol=0, line=False)

    def puff(x, y, r, n, deep):
        x, y = m(x + math.sin(p + n * 2) * 0.9, y + math.cos(p + n * 3) * 0.9)
        r *= size * (1 + 0.05 * math.sin(p * 2 + n))
        base = "heat1" if deep else "heat2"
        light = "heat2" if deep else "heat3"

        def lumps(x, y, r):
            # a cauliflower edge
            pts = []
            for k in range(28):
                a = k * 2 * math.pi / 28
                q = r * (0.9 + 0.17 * abs(math.sin(a * 3.5 + n * 1.3)))
                pts += [x + math.cos(a) * q, y + math.sin(a) * q]
            return A(*pts)

        f.part("edge0", lumps(x, y, r), vol=0, line=False)
        f.part(base, lumps(x - 0.5, y - 0.6, r - 1.1),
               (light, lumps(x - r * 0.18, y - r * 0.26, r * 0.58)), vol=0, line=False)
        f.line(Q(x - r * 0.5, y + r * 0.3, x, y + r * 0.62, x + r * 0.55, y + r * 0.2),
               "edge0")
        if not deep and r > 9:
            f.part("heat4", E(x - r * 0.25, y - r * 0.34, r * 0.3, r * 0.22), vol=0, line=False)

    # billows, placed as on the card: rim first, then towards the bright heart
    for n, (x, y, r) in enumerate((
            (34, 12, 7), (44, 7, 6), (54, 14, 8), (24, 24, 9), (62, 24, 9),
            (16, 40, 10), (70, 40, 8), (14, 58, 9), (72, 56, 9), (18, 70, 8),
            (66, 70, 9))):
        puff(x, y, r, n, True)
    for n, (x, y, r) in enumerate((
            (40, 18, 10), (30, 34, 11), (52, 28, 11), (24, 52, 12), (62, 46, 11),
            (28, 66, 11), (58, 68, 12), (44, 76, 10))):
        puff(x, y, r, n + 11, n % 3 == 0)
    for n, (x, y, r) in enumerate(((42, 36, 12), (32, 52, 11), (54, 52, 12), (42, 58, 17))):
        puff(x, y, r, n + 19, False)
    f.part("pink0", Z(6, 1, *m(54, 46), *m(68, 50)), vol=0, line=False)
    for x, y in ((38, 66), (44, 62), (48, 70), (40, 72), (44, 68)):
        f.dot(*A(*m(x, y))[0], "edge0")
    if w > 0.3 and b < 0.3:
        f.part("heat4", E(cx, cy, 10 * w, 9 * w), vol=0, line=False)
    for i in range(12):
        k = (p / (2 * math.pi) + i / 12) % 1
        q = polar((cx, cy), i * 30 + 12, (26 + 16 * k + 8 * b) * size)
        if 2 < q[0] < 78 and 2 < q[1] < 78:
            f.part("edge0" if i % 2 else "pink0", E(q[0], q[1], 1.6, 1.4), vol=0, line=False)


FIGURES = {
    "Adhesive": (Palette(roof=[(152, 40, 32), (224, 72, 48), (248, 128, 88)],
                         wall=[(160, 136, 96), (216, 200, 160), (255, 248, 224)],
                         grass=[(64, 128, 40), (112, 208, 56), (176, 248, 88)],
                         glue=[(200, 152, 24), (248, 224, 48), (255, 248, 152)],
                         blue=[(24, 72, 160), (64, 168, 248)]), adhesive_draw),
    "Eatgaboon": (Palette(gum=[(176, 48, 24), (240, 112, 40), (255, 200, 88)],
                          red=[(120, 8, 24), (232, 40, 56), (255, 120, 104)],
                          fang=[(184, 192, 200), (255, 255, 255)],
                          rat=[(80, 80, 160), (136, 144, 224), (184, 192, 255)],
                          eye=[(72, 112, 24), (168, 232, 56)]), eatgaboon_draw),
    "Wire": (Palette(armor=[(56, 72, 80), (112, 128, 128), (176, 192, 184),
                            (240, 248, 232)],
                     red=[(80, 16, 24), (152, 32, 40)],
                     wire=[(88, 80, 88), (184, 136, 144), (248, 232, 232)],
                     back=[(8, 40, 56), (24, 80, 88)]), wire_draw),
    "AcidHole": (Palette(earth=[(56, 32, 24), (128, 80, 40), (200, 144, 88)],
                         acid=[(8, 120, 104), (16, 192, 144), (96, 248, 192)],
                         armor=[(32, 24, 72), (80, 80, 152), (136, 144, 224),
                                (216, 224, 255)],
                         streak=[(208, 48, 32), (255, 144, 104)],
                         blue=[(56, 168, 224)],
                         gold=[(216, 176, 112)]), acid_draw),
    "Ruin": (Palette(heat=[(200, 72, 32), (240, 128, 32), (255, 184, 56),
                           (255, 232, 88), (255, 255, 184)],
                     edge=[(104, 80, 24)],
                     pink=[(248, 80, 88)],
                     sky=[(16, 40, 104), (56, 104, 216)]), ruin_draw),
}
