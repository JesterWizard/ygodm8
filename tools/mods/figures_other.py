"""Dragon Capture Jar, Dark Necrofear, Castle of Dark Illusions, Pot of Greed
and Beckon to Darkness, traced over their card art (all coordinates are art
pixels). See figures_fire.py for what draw(f, p, w, b) takes."""
import math

from figlib import ART, A, C, E, Q, S, Palette, ell, mv, polar, rot


def jar_draw(f, p, w, b):
    rattle = math.sin(p * 4) * 1.6 * w * (1 - b)

    def t(pts):
        return rot(mv(pts, rattle, 0), (48, 90), 2 * math.sin(p) - 6 * b)

    # the blue light the jar stands in
    f.part("blue0", t(S(30, 20, 56, 20, 70, 34, 70, 52, 60, 66, 60, 79, 28, 79,
                        26, 66, 16, 52, 16, 34)), vol=0, line=False)
    f.part("blue1", t(S(30, 23, 56, 23, 68, 35, 68, 50, 58, 64, 58, 78, 30, 78,
                        28, 64, 18, 50, 18, 36)), vol=0, line=False)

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
    f.flat("fire2", lick(t(S(33, 22, 32, 15, 24, 14, 29, 13, 36, 16, 37, 9, 35,
                             3, 40, 7, 44, 3, 47, 8, 47, 16, 53, 16, 57, 12, 56,
                             7, 62, 7, 65, 11, 63, 17, 61, 14, 58, 17, 52, 21))))
    f.flat("fire3", lick(t(S(38, 22, 37, 14, 40, 11, 43, 13, 45, 10, 46, 17, 50,
                             22))))
    for x, y in ((14, 16), (17, 13), (72, 7), (70, 12)):
        q = lick(t(A(x, y + math.sin(p + x) * 2)))[0]
        f.part("fire1", ell(q[0], q[1], 1.8, 1.8), vol=0)
    # the jar: dark bronze, narrowing to its foot
    f.part("bronze1",
           t(S(27, 28, 44, 27, 60, 28, 66, 34, 68, 44, 66, 53, 59, 62, 56, 72,
               55, 76, 32, 76, 30, 70, 23, 60, 19, 50, 20, 40, 23, 33)),
           ("bronze0", t(S(58, 30, 70, 44, 62, 60, 56, 76, 52, 68, 58, 50))),
           ("bronze2", t(S(24, 36, 30, 34, 27, 46, 29, 56, 24, 52))))
    for c in ((25, 40, 23, 52, 33, 66), (63, 40, 64, 52, 54, 66),
              (31, 56, 33, 66, 36, 74), (55, 56, 54, 66, 50, 74)):
        f.line(t(Q(*c)), "bronze2")
    f.part("bronze0", t(S(25, 22, 34, 21, 54, 21, 62, 22, 60, 29, 27, 29)))
    f.part("bronze3", t(A(40, 22.5, 55, 22.5, 54, 26, 41, 26)), vol=0)
    f.part("ink", t(E(43.5, 21.5, 13, 1.8)), vol=0)
    f.part("bronze1", t(A(31, 72, 56, 72, 58, 77, 29, 77)))
    # the dragon's face: crest, brows that meet in a V, long snout, fangs
    f.part("bronze3", t(S(39, 30, 45, 29, 47, 34, 43, 41, 39, 36)))
    for brow in (A(26, 33, 33, 37, 42, 45, 40, 48, 31, 43, 27, 38),
                 A(61, 33, 54, 37, 45, 45, 47, 48, 56, 43, 60, 38)):
        f.part("bronze3", t(brow))
    for horn in (((33, 39), (27, 34), (22, 34)), ((54, 39), (60, 34), (65, 34)),
                 ((31, 46), (25, 46), (22, 52)), ((56, 46), (62, 46), (65, 52))):
        f.part("bronze2", t(C(*horn, 3, 0.6)))
    eye = "fire3" if (w > 0.5 or b > 0.2) else "fire1"
    f.part(eye, t(A(31, 45, 38, 48, 36, 51, 32, 49)), vol=0)
    f.part(eye, t(A(56, 45, 49, 48, 51, 51, 55, 49)), vol=0)
    f.part("bronze2", t(A(41, 45, 46, 45, 47, 56, 49, 60, 43.5, 63, 38, 60, 40, 56)))
    f.line(t(A(43.5, 46, 43.5, 59)), "bronze3")
    f.dot(*t(A(40.5, 60))[0], "ink")
    f.dot(*t(A(46.5, 60))[0], "ink")
    gape = 3 * w + 2 * b
    f.part("ink", t(S(34, 63, 43.5, 65, 53, 63, 50, 70 + gape, 43.5, 72 + gape,
                      37, 70 + gape)), vol=0)
    f.part("red0", t(E(43.5, 69 + gape * 0.6, 4, 1.8)), vol=0, line=False)
    for x in (36, 39.5, 47.5, 51):
        f.part("bronze3", t(A(x - 1.1, 63.5, x + 1.1, 64, x, 68)), vol=0, line=False)
    for x in (40, 47):
        f.part("bronze3", t(A(x - 1, 71.5 + gape, x + 1, 71.5 + gape, x, 67.5 + gape)),
               vol=0, line=False)


def necrofear_draw(f, p, w, b):
    bob = math.sin(p) * 1.8 - 3 * w + 2 * b

    def t(pts):
        return mv(pts, 0, bob)

    # the tall white light she stands in
    swell = 1 + 0.06 * math.sin(p * 2) + 0.2 * b - 0.08 * w
    for k, col in ((1.0, "aura0"), (0.86, "aura1")):
        f.part(col, t([(48 + (x - 48) * swell * k, 48 + (y - 48) * (1 + (k - 1) * 0.3))
                       for x, y in S(33, 2, 45, 2, 56, 14, 61, 34, 59, 60, 54, 80,
                                     26, 80, 21, 60, 20, 34, 24, 14)]),
               vol=0, line=False)
    # the purple blades at her back and feet
    wave = math.sin(p) * 1.5 + 4 * b
    for blade in (S(46, 36, 55 + wave, 26, 59 + wave, 22, 58 + wave, 34, 52, 46),
                  S(30, 58, 22 - wave, 55, 23 - wave, 68, 31, 80, 36, 76, 29, 66),
                  S(50, 66, 59 + wave, 57, 58 + wave, 70, 50, 80, 44, 78),
                  S(33, 66, 27 - wave, 70, 34, 80, 39, 80),
                  S(50, 40, 60 + wave, 36, 54, 46, 48, 48)):
        f.part("dress1", t(blade))
    # hips, the white keel and the blue thighs
    f.part("aura2", t(S(31, 50, 48, 50, 50, 62, 43, 80, 37, 80, 30, 62)),
           ("dress1", t(A(40, 52, 44, 52, 41, 80, 39, 80))))
    f.part("shell1", t(S(31, 58, 38, 60, 37, 66, 30, 68, 29, 63)))
    f.part("shell1", t(S(42, 63, 50, 58, 53, 62, 44, 70)))
    f.part("shell0", t(S(33, 66, 37, 68, 37, 76, 34, 72)))
    # ribbed pale torso
    f.part("aura2", t(S(31, 24, 46, 24, 48, 34, 46, 44, 48, 52, 32, 52, 29, 42)),
           ("aura1", t(A(40, 40, 47, 40, 47, 52, 40, 52))))
    for y in (41, 45, 49):
        f.line(t(A(33, y, 38, y + 1, 45, y - 1)), "aura0")
    # the doll in the crook of her arm
    rock = math.sin(p) * 1.2
    f.part("aura1", t(E(49 + rock, 45, 8, 6.5, 15)),
           ("aura2", t(E(47 + rock, 43, 5, 3.6, 15))))
    f.dot(*t(A(47 + rock, 45))[0], "ink")
    f.dot(*t(A(52 + rock, 46))[0], "ink")
    f.line(t(Q(47 + rock, 49, 50 + rock, 47.5, 53 + rock, 49)), "dress0")
    f.part("shell2", t(C((30, 36), (20, 46), (27, 49), 5, 4.5)))
    f.part("shell1", t(C((27, 49), (38, 55), (46, 49), 4.5, 3)))
    f.part("shell2", t(S(43, 47, 50, 49, 48, 53, 42, 51)))
    f.part("dress0", t(S(36, 50, 52, 50, 56, 56, 46, 58, 38, 56)))
    # head: round orange eyes over a pale face, and the long blue crest
    f.part("aura2", t(S(31, 27, 34, 22, 42, 22, 46, 28, 46, 36, 42, 40, 34, 40,
                        30, 35)), ("aura1", t(A(40, 22, 47, 28, 46, 38, 41, 40))))
    f.part("shell1", t(S(36.5, 8, 40.5, 8, 41.5, 20, 40.5, 32, 38.5, 36, 36.5, 32,
                         35.5, 20)),
           ("shell2", t(A(36.5, 10, 38.5, 9, 38.5, 30, 36.8, 28))))
    f.part("shell2", t(E(38.5, 8.5, 4.2, 4)), ("shell3", t(E(37.5, 7, 2, 1.8))))
    for horn in (((37, 16), (31, 16), (32, 11)), ((40, 16), (46, 16), (45, 11))):
        f.part("shell1", t(C(*horn, 2.8, 0.8)))
    for x in (33.5, 43):
        f.part("eye0", t(E(x, 33.5, 3.4, 3.4)))
        f.part("eye1", t(E(x, 33, 2.3, 2.3)), vol=0, line=False)
        f.dot(*t(A(x - 0.8, 32))[0], "eye2")
        if w > 0.6 or b > 0.3:
            f.twinkle(t(A(x, 33))[0], "eye2", int(2 + 2 * b))
    f.line(t(A(36, 38.5, 41, 38.5)), "aura0")


def castle_draw(f, p, w, b):
    bob = math.sin(p) * 2 - 3 * w + 2 * b
    wide = 1 + 0.07 * b

    def t(pts):
        return [(48 + (x - 48) * wide, y + bob) for x, y in pts]

    # the crag the castle floats on, ragged underneath
    f.part("rock1", t(A(15, 47, 63, 47, 60, 56, 55, 58, 57, 65, 50, 64, 48, 72,
                        43, 68, 40, 78, 36, 68, 31, 73, 29, 63, 22, 66, 23, 58,
                        14, 56)),
           ("rock0", t(A(39, 50, 63, 47, 55, 58, 57, 65, 50, 64, 40, 78))))
    for x in (20, 27, 34, 45, 52):
        drip = 5 + 3 * math.sin(p * 2 + x) + 5 * b
        f.part("rock1", t(A(x - 1.5, 62, x + 1.5, 62, x + math.sin(p + x), 68 + drip)))
    for x, y in ((20, 54), (30, 58), (44, 56), (52, 54)):
        f.line(t(A(x, y, x + 3, y + 5, x + 2, y + 9)), "rock0")
    # the rings of the platform
    f.part("gold1", t(E(39, 47, 27, 4.6)), ("gold0", t(E(39, 48.5, 22, 2.8))))
    f.part("gold1", t(E(39, 43, 19, 3.2)), ("gold0", t(E(39, 44, 15, 1.8))))
    f.part("gold2", t(A(17, 50, 61, 50, 62, 52.5, 16, 52.5)))

    def spire(x, top, foot):
        f.part("gold1", t(A(x - 1.8, top + 11, x + 1.8, top + 11, x + 1.8, foot,
                            x - 1.8, foot)),
               ("gold0", t(A(x + 0.3, top + 11, x + 2, top + 11, x + 2, foot,
                             x + 0.3, foot))))
        f.part("gold2", t(A(x, top, x + 3.6, top + 11, x, top + 13, x - 3.6, top + 11)),
               ("gold0", t(A(x, top, x + 3.6, top + 11, x, top + 13))))
        f.part("gold2", t(E(x, top + 15, 3, 1.3)))

    spire(9, 14, 52)
    spire(23, 12, 36)
    spire(34, 1, 26)
    spire(46, 2, 26)
    spire(60, 1, 50)
    # the arms that hold the seal
    f.part("gold2", t(A(7, 37, 16, 33, 28, 30, 31, 36, 18, 39, 11, 43, 7, 42)),
           ("gold1", t(A(7, 40, 30, 35, 31, 36, 11, 43))))
    f.part("gold2", t(A(49, 29, 62, 30, 72, 35, 73, 40, 66, 40, 60, 37, 48, 36)),
           ("gold1", t(A(48, 34, 66, 37, 73, 40, 66, 40))))
    f.part("gold1", t(A(25, 22, 53, 21, 56, 25, 23, 26)))
    f.part("gold1", t(A(58, 30, 62, 30, 61, 50, 59.5, 50)))
    # the seal and its character
    c = t(A(39, 33))[0]
    r = (12 + 1.2 * w + 2.4 * b) * ART
    f.part("gold2", ell(c[0], c[1], r, r))
    f.part("gold0", ell(c[0], c[1], r - 2.2, r - 2.2))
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
    squash = 1 + 0.018 * laugh - 0.1 * w + 0.03 * b

    def t(pts):
        return [(48 + (x - 48) / squash ** 0.6, 94 - (94 - y) * squash) for x, y in pts]

    swing = math.sin(p) * 1.5 + 3 * b
    # the one handle, curled like a wave at the left
    f.part("blue1", t(C((27, 17), (16 - swing, 1), (7 - swing, 4), 6, 5)))
    f.part("blue1", t(C((7 - swing, 4), (-1 - swing, 10), (5 - swing, 22), 5, 4.5)))
    f.part("blue1", t(C((5 - swing, 22), (12, 31), (6 - swing, 42), 4.5, 5)))
    f.part("blue1", t(C((6 - swing, 42), (10, 47), (17, 42), 5, 1.5)))
    f.part("blue2", t(C((12 - swing, 12), (16, 16), (18, 24), 4, 1)))
    # neck and lips of the pot
    f.part("green1", t(A(29, 6, 62, 6, 66, 19, 25, 19)),
           ("green2", t(A(32, 8, 46, 8, 45, 17, 31, 17))))
    for x in range(34, 62, 5):
        f.line(t(A(x, 9, x - 1, 15)), "tooth0")
    f.line(t(A(28, 16, 63, 16)), "tooth0")
    f.part("blue2", t(S(28, 1.5, 45, 1, 63, 1.5, 63, 5.5, 45, 6, 28, 5.5)))
    # the body
    f.part("green1", t(S(25, 21, 45, 20.5, 66, 21, 69, 29, 72, 40, 74, 49, 68, 56,
                         64, 64, 60, 71, 45, 73, 31, 71, 25, 63, 17, 56, 15, 46,
                         19, 36, 22, 28)),
           ("green2", t(S(22, 40, 28, 34, 32, 40, 24, 50))),
           ("green0", t(S(66, 30, 76, 46, 64, 66, 56, 72, 62, 54))))
    f.part("blue2", t(S(24, 18.5, 45, 18, 67, 18.5, 67, 22, 45, 23, 24, 22)))
    # its collar of blue curls
    for sgn in (-1, 1):
        for a, m, c, wide in (((45, 70), (24, 72), (18, 56), 5),
                              ((18, 56), (15, 48), (22, 46), 4),
                              ((43, 68), (44, 58), (35, 60), 4),
                              ((35, 60), (30, 63), (35, 66), 3),
                              ((30, 70), (16, 68), (14, 60), 3.5),
                              ((20, 40), (17, 36), (23, 30), 3)):
            a, m, c = ((45 - sgn * (45 - x), y) for x, y in (a, m, c))
            f.part("blue1", t(C(a, m, c, wide, 1.6)))
    f.part("blue2", t(S(31, 72.5, 45, 71.5, 60, 72.5, 61, 76, 45, 78, 30, 76)))
    # the great round eyes, shut with glee until it strikes
    for ex in (30, 60):
        sgn = -1 if ex < 45 else 1
        f.part("ink", t(E(ex, 31, 9.6, 8.6)), vol=0)
        f.part("green1", t(E(ex, 31.5, 8, 7)), ("green2", t(E(ex - 2, 29, 4, 3))))
        if b > 0.3 or w > 0.7:
            f.part("tooth1", t(E(ex, 33, 6.6, 4.2, sgn * -10)))
            f.part("lip1", t(E(ex - sgn, 33, 2.4, 2.6)), vol=0)
            f.dot(*t(A(ex - sgn, 33))[0], "ink")
        else:
            for dy in (0, 0.8, 1.6):
                f.line(t(Q(ex - 6.5, 33 + dy, ex, 26.5 + dy, ex + 6.5, 33 + dy)), "ink")
            f.line(t(Q(ex - 5.5, 37, ex, 33.5, ex + 5.5, 37)), "lip1")
        f.part("green2", t(C((ex - sgn * 8, 26), (ex, 17 - 2 * w),
                             (ex + sgn * 10, 25 - 2 * w), 4, 1.5)))
    f.part("green2", t(S(42, 30, 45, 28, 48, 30, 50, 37, 45, 40, 40, 37)))
    f.part("blue1", t(S(41, 36, 45, 37.5, 49, 36, 48, 39, 45, 38.5, 42, 39)),
           vol=0, line=False)
    # the grin, nearly the width of the pot
    gape = 1.2 * laugh + 5 * b + 1.5 * w
    f.part("lip1", t(S(24, 41, 34, 43.5, 45, 44.5, 56, 43.5, 67, 40,
                       63, 52 + gape * 0.5, 55, 59 + gape, 45, 61 + gape,
                       35, 59 + gape, 28, 52 + gape * 0.5)),
           ("lip0", t(A(25, 43, 29, 52, 36, 59, 30, 58))))
    f.part("ink", t(S(28, 44, 45, 47, 63, 43.5, 58, 53 + gape * 0.6,
                      45, 57 + gape * 0.8, 33, 53 + gape * 0.6)), vol=0)
    f.part("tooth1", t(A(29, 44.5, 37, 46.5, 45, 47, 54, 46.5, 62, 44, 59, 50,
                         45, 51.5, 32, 50)), vol=0)
    f.part("tooth1", t(A(34, 52 + gape * 0.6, 45, 53 + gape * 0.7, 57, 51 + gape * 0.6,
                         52, 55 + gape * 0.8, 45, 56.5 + gape * 0.8,
                         38, 55 + gape * 0.8)), vol=0)
    for x in (33, 37, 41, 45, 49, 53, 57):
        f.line(t(A(x, 45, x, 51)), "tooth0")
    for x in (39, 43, 47, 51):
        f.line(t(A(x, 52.5 + gape * 0.7, x, 56 + gape * 0.8)), "tooth0")
    if b > 0:
        for i in range(7):
            q = polar(A(45, 3)[0], 200 + i * 23, 6 + 18 * b)
            f.twinkle(q, "tooth1", 2)


def beckon_draw(f, p, w, b):
    drag = -4 * w + 6 * b
    clench = b - 0.6 * w

    def t(pts):
        # the hand reaches down and to the left out of the upper right
        return mv(pts, -drag, drag * 0.8)

    # the red glare it pulls toward, and the streaks of its rush
    for k, col in ((1.0, "glare0"), (0.7, "glare1"), (0.4, "glare2")):
        r = (26 + 3 * math.sin(p * 2) + 12 * b) * k
        f.part(col, E(8, 74, r, r * 0.8, -40), vol=0, line=False)
    for i in range(9):
        k = (p / (2 * math.pi) + i * 0.29) % 1
        x, y = 22 + i * 6, 78 - (i % 3) * 9
        sx, sy = x + 16 * (1 - k), y - 13 * (1 - k)
        f.part("glare%d" % (1 + i % 2),
               C((sx + 8, sy - 7), (sx + 4, sy - 3), (sx, sy), 2.4, 0.4),
               vol=0, line=False)
    # the arm from the top corner, banded red and bone
    f.part("red1", t(A(54, 4, 62, -2, 82, -2, 82, 14, 72, 28, 66, 22)),
           ("red0", t(A(70, 16, 82, 6, 82, 14, 72, 28))))
    for a, c in (((58, 1), (70, 20)), ((66, -2), (76, 16)), ((74, -2), (81, 8))):
        f.part("bone2", t(C(a, ((a[0] + c[0]) / 2 + 2, (a[1] + c[1]) / 2 - 2), c, 2, 2)))
    # the hole it holds open
    f.part("void0", t(E(50, 27, 16, 11.5, 8)), ("void1", t(E(46, 24, 10, 6, 8))), vol=0)

    def segment(a, c, width):
        dx, dy = c[0] - a[0], c[1] - a[1]
        n = math.hypot(dx, dy) or 1
        m = ((a[0] + c[0]) / 2 - dy / n * 2, (a[1] + c[1]) / 2 + dx / n * 2)
        f.part("red1", t(C(a, m, c, width, width * 0.8)),
               ("red2", t(C(a, (m[0], m[1] - 1), c, width * 0.35, width * 0.3))))
        f.part("bone2", t(E(c[0], c[1], width * 0.5, width * 0.5)),
               ("red1", t(E(c[0] + 0.4, c[1] + 0.4, width * 0.28, width * 0.28))))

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
        f.part("bone3", t(C(a, m, c, 4.2, 0.4)),
               ("bone1", t(C((a[0] + 1, a[1]), (m[0] + 1.4, m[1]), c, 1.4, 0.2))))


FIGURES = {
    "Jar": (Palette(bronze=[(48, 16, 16), (112, 56, 40), (184, 112, 72),
                            (255, 224, 184)],
                    fire=[(224, 80, 32), (240, 112, 48), (255, 184, 136),
                          (255, 236, 232)],
                    blue=[(80, 88, 192), (120, 152, 232)],
                    red=[(184, 40, 56)]), jar_draw),
    "Necrofear": (Palette(aura=[(200, 152, 192), (200, 192, 232), (248, 244, 255)],
                          shell=[(16, 80, 152), (24, 128, 200), (80, 184, 240),
                                 (192, 240, 255)],
                          dress=[(72, 16, 112), (136, 40, 168)],
                          eye=[(184, 56, 120), (248, 144, 48), (255, 232, 144)]),
                  necrofear_draw),
    "Castle": (Palette(gold=[(64, 64, 24), (128, 128, 56), (208, 208, 104)],
                       rock=[(24, 24, 16), (56, 56, 32)],
                       glow=[(48, 104, 144), (104, 184, 216), (184, 240, 255)]),
               castle_draw),
    "Pot": (Palette(green=[(32, 112, 40), (80, 208, 72), (168, 248, 104)],
                    blue=[(48, 40, 128), (88, 80, 224), (128, 192, 255)],
                    lip=[(160, 48, 88), (240, 96, 144)],
                    tooth=[(160, 152, 48), (248, 248, 112)]), pot_draw),
    "Beckon": (Palette(red=[(120, 8, 16), (200, 24, 40), (248, 80, 80)],
                       bone=[(112, 88, 112), (152, 128, 152), (208, 192, 200),
                             (248, 236, 240)],
                       void=[(48, 36, 44), (72, 60, 64)],
                       glare=[(152, 64, 176), (240, 48, 56), (248, 112, 32)]),
               beckon_draw),
}
