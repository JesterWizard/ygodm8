"""Dragon Capture Jar, Dark Necrofear, Castle of Dark Illusions, Pot of Greed
and Beckon to Darkness. See figures_fire.py for what draw(f, p, w, b) takes."""
import math

from figlib import (Palette, add, band, bez, ell, flame, flip, mix, mv, polar,
                    rot, smooth, star)


def jar_draw(f, p, w, b):
    rattle = math.sin(p * 4) * 2 * w * (1 - b)

    def t(pts):
        return rot(mv(pts, rattle, 0), (48, 90), 3 * math.sin(p) + rattle * 2 - 8 * b)

    # what pours out of the mouth
    reach = 14 + 8 * w + 26 * b
    for i, lean in enumerate((-1.0, -0.4, 0.3, 0.9)):
        base = t([(48 + lean * 8, 34)])[0]
        tip = (base[0] + lean * (10 + 14 * b) + 4 * math.sin(p + i),
               base[1] - reach * (1 - 0.25 * abs(lean)) - 2 * math.sin(p * 2 + i))
        f.part("soul1", flame(base, tip, 12, p * 2 + i * 2), vol=0)
        f.flat("soul2", flame(base, mix(base, tip, 0.7), 7, p * 2 + i * 2 + 0.6))
        f.flat("soul3", flame(base, mix(base, tip, 0.4), 3.5, p * 2 + i * 2 + 1.2))
    for sgn in (-1, 1):  # handles
        f.part("clay1", t(band(bez((48 + sgn * 14, 40), (48 + sgn * 36, 42),
                                   (48 + sgn * 24, 62), 12), 6, 4.5)))
    f.part("clay1", t(smooth([(33, 40), (48, 37), (63, 40), (76, 54), (72, 70),
                              (62, 80), (58, 88), (38, 88), (34, 80), (24, 70),
                              (20, 54)])), ("clay2", t(ell(36, 54, 10, 14, 20))),
           ("clay0", t([(60, 40), (80, 52), (72, 74), (58, 90), (56, 76), (68, 58)])))
    f.part("clay2", t([(32, 34), (64, 34), (66, 41), (30, 41)]))
    f.part("ink", t(ell(48, 34, 14, 3.6)), vol=0)
    f.part("clay2", t([(36, 86), (60, 86), (64, 92), (32, 92)]))
    # the dragon's face on its belly
    glow = "soul3" if w > 0.5 or b > 0.2 else "soul2"
    for sgn in (-1, 1):
        f.part("clay2", t([(48 + sgn * 3, 55), (48 + sgn * 22, 44), (48 + sgn * 17, 54),
                           (48 + sgn * 10, 60)]))
        f.part(glow, t([(48 + sgn * 5, 58), (48 + sgn * 15, 54), (48 + sgn * 9, 62)]), vol=0)
        f.dot(*t([(48 + sgn * 9, 58)])[0], "ink")
    f.part("clay2", t([(44, 56), (52, 56), (54, 72), (48, 76), (42, 72)]))
    f.dot(*t([(45, 71)])[0], "ink")
    f.dot(*t([(51, 71)])[0], "ink")
    gape = 2 + 4 * w + 2 * b
    f.part("ink", t([(39, 75), (57, 75), (54, 77 + gape), (42, 77 + gape)]), vol=0)
    for x in (41, 45, 51, 55):
        f.part("clay3", t([(x - 1.5, 75), (x + 1.5, 75), (x, 79)]), vol=0, line=False)


def necrofear_draw(f, p, w, b):
    bob = math.sin(p) * 2 - 4 * w + 2 * b

    def t(pts):
        return mv(pts, 0, bob)

    # the pale light around it
    for k, col in ((1.0, "aura0"), (0.78, "aura1")):
        f.part(col, ell(48, 48 + bob, (26 + 3 * math.sin(p) + 10 * b) * k,
                        (44 + 3 * w) * k), vol=0, line=False)
    for i in range(7):
        a = -90 + (i - 3) * 34
        root = polar((48, 50 + bob), a, 24)
        tip = polar((48, 50 + bob), a, 40 + 6 * math.sin(p * 2 + i) + 10 * b)
        f.part("aura1", flame(root, tip, 9, p * 2 + i), vol=0, line=False)
    # skirt
    sway = math.sin(p) * 3
    f.part("dress1", t(smooth([(40, 54), (56, 54), (66 + sway, 78), (58, 74),
                               (52 + sway, 92), (46, 76), (36 + sway, 86),
                               (30 + sway, 76)])),
           ("dress0", t([(50, 54), (68, 78), (52, 90), (50, 70)])))
    f.part("shell1", t(smooth([(40, 36), (56, 36), (53, 48), (56, 58), (40, 58),
                               (43, 48)])), ("shell0", t([(49, 36), (58, 38), (56, 60),
                                                            (49, 60)])))
    f.line(t([(48, 40), (48, 56)]), "dress0")
    f.line(t([(43, 46), (53, 46)]), "dress0")
    # the doll in its arms
    rock = math.sin(p) * 2
    f.part("aura2", t(ell(56 + rock, 47, 7, 8, 30)))
    f.part("aura2", t(ell(60 + rock, 39, 5.5, 5.5)))
    f.part("ink", t(ell(58.5 + rock, 39, 1.2, 1.6)), vol=0, line=False)
    f.part("ink", t(ell(62.5 + rock, 39.5, 1.2, 1.6)), vol=0, line=False)
    # arms around the doll, flung wide as it lets go
    for sgn, hand in ((-1, (54 - 42 * b, 52 - 18 * b - 6 * w)),
                      (1, (62 + 24 * b, 52 - 18 * b - 6 * w))):
        sh = (48 + sgn * 10, 38)
        el = (48 + sgn * (19 + 6 * b), 50 - 10 * b)
        f.part("shell1", t(band([sh, el], 6, 4.5)))
        f.part("shell2", t(band([el, hand], 5, 3.2)))
        for k in (-1, 0, 1):
            f.line(t([hand, polar(hand, (0 if sgn < 0 else 180) * (1 - b) + (180 if sgn < 0 else 0) * b + k * 28, 6)]),
                   "shell3", on=False)
        f.part("dress2", t(ell(sh[0], sh[1], 6, 4.5, sgn * 25)))
    # head: a bald blue crest and red lenses
    f.part("shell2", t(smooth([(39, 20), (44, 12), (48, 3), (52, 12), (57, 20),
                               (55, 30), (48, 35), (41, 30)])),
           ("shell1", t([(50, 8), (59, 20), (55, 33), (50, 34)])))
    f.part("shell3", t([(46, 8), (48, 3), (50, 8), (48, 18)]), vol=0)
    for x in (43.5, 52.5):
        f.part("eye1", t(ell(x, 24, 3.6, 3.2)))
        f.dot(*t([(x - 1, 23)])[0], "eye2")
        if w > 0.6 or b > 0.3:
            f.twinkle(t([(x - 1, 23)])[0], "eye2", int(1 + max(w, b)))
    f.line(t([(45, 31), (51, 31)]), "ink")


def castle_draw(f, p, w, b):
    bob = math.sin(p) * 2.5 - 3 * w + 2 * b
    wide = 1 + 0.08 * b

    def t(pts):
        return [(48 + (x - 48) * wide, y + bob) for x, y in pts]

    # darkness pouring off the rock beneath
    for i in range(7):
        base = (22 + i * 9, 68 + bob)
        tip = (base[0] + 4 * math.sin(p + i), 86 + 8 * math.sin(p * 2 + i) + 10 * b)
        f.part("mist1", flame(base, tip, 10, p * 2 + i * 2), vol=0, line=False)
    f.part("rock1", t([(12, 56), (84, 56), (74, 66), (70, 64), (64, 76), (58, 70),
                       (50, 88), (44, 72), (36, 80), (30, 66), (22, 68)]),
           ("rock0", t([(48, 56), (84, 56), (74, 66), (64, 76), (58, 70), (50, 88)])))
    for x, y in ((24, 60), (38, 66), (56, 62), (68, 58)):
        f.line(t([(x, y), (x + 4, y + 6), (x + 2, y + 11)]), "rock0")

    def tower(x, top, base, r):
        f.part("stone1", t([(x - r, top + 12), (x + r, top + 12), (x + r, base), (x - r, base)]),
               ("stone0", t([(x + 1, top + 12), (x + r, top + 12), (x + r, base), (x + 1, base)])))
        f.part("stone2", t([(x - r - 2, top + 10), (x + r + 2, top + 10), (x + r + 2, top + 14),
                            (x - r - 2, top + 14)]))
        f.part("stone2", t([(x - r - 1, top + 11), (x, top - 4), (x + r + 1, top + 11)]),
               ("stone0", t([(x, top - 4), (x + r + 1, top + 11), (x + 1, top + 11)])))
        f.flat("glow1" if (w > 0.4 or b > 0) else "stone0",
               t([(x - 1, top + 17), (x + 1, top + 17), (x + 1, top + 22), (x - 1, top + 22)]))

    tower(33, 12, 56, 4)
    tower(63, 12, 56, 4)
    tower(18, 24, 58, 4)
    tower(78, 24, 58, 4)
    tower(48, 4, 40, 3)
    f.part("stone2", t([(8, 46), (88, 46), (90, 52), (6, 52)]),
           ("stone0", t([(48, 49), (90, 49), (90, 52), (48, 52)])))
    f.part("stone1", t([(12, 52), (84, 52), (82, 58), (14, 58)]))
    for i in range(9):
        f.part("stone1", t([(11 + i * 9, 43), (15 + i * 9, 43), (15 + i * 9, 47), (11 + i * 9, 47)]))
    # the seal in the middle
    c = t([(48, 40)])[0]
    r = 15 + 2 * w + 3 * b
    f.part("stone2", ell(c[0], c[1], r, r))
    f.part("stone0", ell(c[0], c[1], r - 3, r - 3))
    f.part("ink", ell(c[0], c[1], r - 5, r - 5), vol=0)
    col = "glow2" if (w > 0.4 or b > 0) else "glow1"
    # an eye that opens in the seal
    open_ = 1.5 + 4.5 * max(w, b) + 0.5 * math.sin(p)
    f.part(col, smooth([(c[0] - 9, c[1]), (c[0], c[1] - open_), (c[0] + 9, c[1]),
                        (c[0], c[1] + open_)]), vol=0)
    f.part("ink", ell(c[0], c[1], 1.8, min(open_, 4)), vol=0, line=False)
    if b > 0:
        for i in range(8):
            a = i * 45 + 22
            f.line([polar(c, a, r + 2), polar(c, a, r + 4 + 20 * b)], "glow1", on=False)


def pot_draw(f, p, w, b):
    laugh = math.sin(p * 2)
    squash = 1 + 0.025 * laugh - 0.12 * w + 0.14 * b

    def t(pts):
        return [(48 + (x - 48) / squash ** 0.6, 92 - (92 - y) * squash) for x, y in pts]

    for sgn in (-1, 1):
        f.part("trim1", t(band(bez((48 + sgn * 22, 30), (48 + sgn * 46, 18 + 3 * laugh),
                                   (48 + sgn * 34, 56), 14), 8, 5)))
        f.part("trim1", t(band(bez((48 + sgn * 34, 56), (48 + sgn * 26, 64),
                                   (48 + sgn * 38, 62), 8), 4, 2)))
    f.part("pot1", t(smooth([(34, 20), (62, 20), (64, 28), (78, 42), (80, 58),
                             (70, 74), (62, 82), (34, 82), (26, 74), (16, 58),
                             (18, 42), (32, 28)])),
           ("pot2", t(ell(34, 44, 13, 17, 30))),
           ("pot0", t([(70, 30), (90, 50), (74, 80), (60, 86), (64, 74), (76, 56)])))
    f.part("trim1", t([(30, 13), (66, 13), (68, 21), (28, 21)]))
    f.part("pot2", t([(33, 8), (63, 8), (65, 13), (31, 13)]))
    f.part("ink", t(ell(48, 9, 14, 2.5)), vol=0)
    f.part("trim1", t([(36, 82), (60, 82), (66, 91), (30, 91)]))
    for sgn in (-1, 1):  # curls on the belly
        f.line(t(bez((48 + sgn * 6, 79), (48 + sgn * 30, 80), (48 + sgn * 24, 66), 10)), "trim1")
        f.line(t(bez((48 + sgn * 6, 80), (48 + sgn * 30, 81), (48 + sgn * 25, 67), 10)), "trim2")
    # brows, shut laughing eyes that snap open, nose, huge grin
    for sgn in (-1, 1):
        f.part("pot2", t(band(bez((48 + sgn * 5, 40), (48 + sgn * 16, 28 - 3 * w),
                                  (48 + sgn * 29, 34 - 4 * w), 10), 7, 3)))
        ex = 48 + sgn * 13
        if b > 0.3 or w > 0.7:
            f.part("tooth1", t(ell(ex, 42, 7, 5, sgn * -12)))
            f.part("lip1", t(ell(ex - sgn, 42, 3, 3.4)), vol=0)
            f.dot(*t([(ex - sgn, 42)])[0], "ink")
        else:
            for dy in (0, 1):
                f.line(t(bez((ex - 8, 43 + dy - sgn * 0), (ex, 36 + dy), (ex + 8, 43 + dy), 10)), "ink")
    f.part("pot2", t(smooth([(44, 44), (48, 40), (52, 44), (56, 52), (48, 55), (40, 52)])))
    f.dot(*t([(45, 52)])[0], "ink")
    f.dot(*t([(51, 52)])[0], "ink")
    gape = 5 + 2.5 * laugh + 8 * b + 2 * w
    mouth = smooth([(22, 53), (34, 58), (48, 60), (62, 58), (74, 53), (68, 66 + gape * 0.6),
                    (48, 70 + gape), (28, 66 + gape * 0.6)])
    f.part("lip1", t(mouth))
    f.part("ink", t(smooth([(26, 57), (48, 63), (70, 57), (64, 66 + gape * 0.5),
                            (48, 68 + gape * 0.8), (32, 66 + gape * 0.5)])), vol=0)
    f.part("tooth1", t([(27, 57), (37, 60), (48, 62), (59, 60), (69, 57), (66, 63),
                        (48, 67), (30, 63)]), vol=0)
    f.part("tooth1", t([(33, 66 + gape * 0.45), (48, 68 + gape * 0.6), (63, 66 + gape * 0.45),
                        (58, 68 + gape * 0.7), (48, 69 + gape * 0.8), (38, 68 + gape * 0.7)]), vol=0)
    for x in (33, 39, 45, 51, 57, 63):
        f.line(t([(x, 59), (x, 66)]), "pot0", on=True)
    if b > 0:
        for i in range(7):
            q = polar((48, 8), 200 + i * 23, 6 + 20 * b)
            f.twinkle(q, "tooth1", 2)


def beckon_draw(f, p, w, b):
    # out of the dark, a great clawed hand
    pit = (58, 30)
    for i in range(12):
        a = i * 30 + p * 30
        f.part("dusk%d" % (i % 2), flame(pit, polar(pit, a + 24, 34 + 6 * math.sin(p * 2 + i) + 8 * b),
                                         18, p * 2 + i), vol=0, line=False)
    f.part("ink", ell(pit[0], pit[1], 22 + 2 * math.sin(p), 18), vol=0)
    reach = 0.96 - 0.14 * w + 0.1 * b
    clench = max(0.0, b) - 0.7 * w
    wrist = (pit[0] - 4, pit[1] + 2)
    palm = (pit[0] - 24 * reach, pit[1] + 24 * reach)
    f.part("red1", band(bez(wrist, mix(wrist, palm, 0.4), palm, 8), 14, 19))
    for i in range(3):
        q = mix(wrist, palm, 0.2 + i * 0.27)
        f.part("bone2", band([add(q, (-8, -5)), add(q, (7, 8))], 4, 4))
    for i, (a, long) in enumerate(((62, 22), (112, 28), (158, 29), (212, 24))):
        a += 6 * math.sin(p + i * 1.3) + (135 - a) * 0.3 * clench
        root = polar(palm, a, 7)
        knuckle = polar(root, a - 16, long * 0.55 * reach)
        tip = polar(knuckle, a + 24 + 40 * clench, long * 0.55 * reach)
        f.part("red1", band([palm, root, knuckle], 11, 8))
        f.part("red1", band([knuckle, mix(knuckle, tip, 0.55)], 8, 6.5))
        f.part("bone2", ell(knuckle[0], knuckle[1], 4.6, 4.6))
        nail = polar(tip, a + 55 + 45 * clench, 9)
        f.part("bone3", band(bez(mix(knuckle, tip, 0.45), tip, nail, 10), 6.5, 0.6))
    f.part("red2", ell(palm[0], palm[1], 11, 10))
    for k in (-1, 0, 1):
        f.line([add(palm, (-7, k * 5 - 2)), add(palm, (6, k * 5 + 3))], "red0")
    for i in range(9):
        k = (p / (2 * math.pi) + i / 9) % 1
        a = 100 + i * 17
        f.line([polar(pit, a, 54 - k * 30), polar(pit, a, 60 - k * 30)], "dusk3", on=False)


FIGURES = {
    "Jar": (Palette(clay=[(72, 32, 24), (144, 80, 48), (208, 136, 88), (255, 216, 168)],
                    soul=[(192, 64, 48), (248, 128, 72), (255, 192, 144),
                          (255, 248, 232)]), jar_draw),
    "Necrofear": (Palette(aura=[(120, 80, 168), (184, 152, 224), (240, 232, 255)],
                          shell=[(32, 72, 136), (64, 136, 200), (136, 200, 240),
                                 (232, 248, 255)],
                          dress=[(80, 24, 112), (144, 48, 168), (208, 112, 216)],
                          eye=[(144, 24, 24), (232, 64, 48), (255, 224, 128)]),
                  necrofear_draw),
    "Castle": (Palette(stone=[(56, 56, 24), (112, 112, 48), (176, 176, 88)],
                       rock=[(24, 32, 16), (64, 72, 32)],
                       mist=[(56, 24, 64), (96, 48, 96)],
                       glow=[(48, 96, 168), (112, 192, 240), (232, 252, 255)]),
               castle_draw),
    "Pot": (Palette(pot=[(32, 112, 40), (80, 192, 56), (168, 240, 96)],
                    trim=[(40, 40, 128), (72, 88, 208), (144, 176, 255)],
                    lip=[(152, 24, 72), (232, 72, 120)],
                    tooth=[(200, 184, 88), (255, 248, 168)]), pot_draw),
    "Beckon": (Palette(dusk=[(48, 24, 112), (104, 56, 160), (176, 112, 176),
                             (240, 176, 192)],
                       red=[(80, 16, 24), (160, 32, 40), (224, 72, 56)],
                       bone=[(96, 80, 96), (160, 144, 152), (216, 200, 200),
                             (255, 248, 240)]), beckon_draw),
}
