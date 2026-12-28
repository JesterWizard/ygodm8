"""House of Adhesive Tape, Eatgaboon, Invisible Wire, Acid Trap Hole and
Widespread Ruin. See figures_fire.py for what draw(f, p, w, b) takes."""
import math

from figlib import (Palette, add, band, bez, ell, flip, mix, mv, polar, rot,
                    smooth, star)


def adhesive_draw(f, p, w, b):
    squash = 1 + 0.03 * math.sin(p) - 0.14 * w + 0.16 * b

    def t(pts):
        return [(48 + (x - 48) / squash ** 0.5, 80 - (80 - y) * squash) for x, y in pts]

    f.part("grass1", ell(48, 92, 46, 18),
           ("grass2", ell(40, 86, 30, 9)))
    f.part("wall1", t([(26, 42), (70, 40), (71, 78), (25, 78)]),
           ("wall0", t([(58, 40), (72, 40), (72, 79), (58, 79)])))
    f.part("wall1", t([(60, 18), (68, 16), (70, 32), (62, 32)]))
    f.part("wall2", t(ell(64, 16, 6, 3)))
    f.part("roof1", t([(14, 45), (40, 16), (62, 20), (82, 46), (68, 48), (52, 30),
                       (30, 47)]), ("roof0", t([(56, 26), (86, 46), (66, 50)])))
    f.part("roof1", t([(20, 44), (42, 20), (52, 30), (30, 46)]))
    for row in range(5):
        for k in range(row + 1):
            x = 42 - row * 5 + k * 9
            f.line(t([(x - 3, 21 + row * 5), (x, 24 + row * 5), (x + 3, 21 + row * 5)]), "roof0")
    # round window and door, both gummed up
    f.part("wall2", t(ell(52, 38, 7, 7)))
    f.part("goo0", t(ell(52, 38, 4.5, 4.5)))
    door = 9 + 11 * b - 2 * w
    f.part("ink", t([(38, 78), (38, 62), (41, 55), (48, 52), (55, 55), (58, 62), (58, 78)]))
    for x, y in ((43, 62), (53, 62)):
        f.flat("wall2", t(ell(x, y, 2.5, 2 + 2 * w)))
        f.dot(*t([(x, y)])[0], "ink")
    f.part("goo1", t(smooth([(36, 62), (42, 58), (44, 68), (48, 62), (52, 70),
                             (56, 60), (59, 64), (52, 58), (44, 56)])))
    f.part("wall1", t([(29, 55), (35, 55), (35, 66), (29, 66)]))
    # the glue pouring out over the step
    drip = math.sin(p) * 3
    f.part("glue1", smooth([(38, 76), (58, 76), (66 + door * 0.6, 83 + drip * 0.3),
                            (80 + door, 82), (74 + door * 0.5, 93), (52, 90 + drip),
                            (36, 95), (30 - door, 91), (16 - door * 0.6, 93), (24, 82),
                            (34, 83)]),
           ("glue2", ell(44, 82, 14, 4)))
    f.flat("glue3", ell(40, 80, 5, 2))
    f.flat("glue3", ell(70 + door * 0.5, 86, 3, 1.5))
    if b > 0:
        # ropes of glue flung up, sagging under their own weight
        for i, (x, y) in enumerate(((6, 56), (20, 26), (78, 24), (90, 58))):
            q = mix((48, 80), (x, y), 0.35 + 0.65 * b)
            top = (q[0] * 0.55 + 48 * 0.45, q[1] - 24 * b)
            path = bez((48 + (i - 1.5) * 7, 80), top, q, 14)
            f.part("glue1", band(path, 8, 3), vol=1)
            f.line(path[2:-2], "glue3")
            f.part("glue1", ell(q[0], q[1] + 2, 3.6, 5))
            f.part("glue2", ell(q[0] - 3, q[1] + 11, 1.6, 2.4), vol=0)


def eatgaboon_draw(f, p, w, b):
    # the flytrap: two toothed jaws around a knot of worms
    gape = 13 + 2 * math.sin(p) + 12 * w - 15 * b

    def jaw(sgn, hinge):
        cy = 48 + sgn * (18 + gape * 0.7)
        lip = smooth([(14, cy + sgn * -4), (22, cy + sgn * 10), (40, cy + sgn * 17),
                      (62, cy + sgn * 15), (78, cy + sgn * 3), (82, cy - sgn * 8),
                      (68, cy - sgn * 4), (48, cy - sgn * 1), (28, cy - sgn * 6)])
        f.part("leaf1", lip, ("leaf2", ell(38, cy + sgn * 7, 20, 7)),
               ("leaf0", [(16, cy - sgn * 6), (48, cy - sgn * 1), (82, cy - sgn * 9),
                          (80, cy + sgn * 1), (48, cy + sgn * 6), (20, cy + sgn * 1)]))
        for i in range(7):
            x = 19 + i * 9.6
            root = cy - sgn * (5 - 4 * math.sin(math.pi * i / 6))
            tip = (x + (i - 3) * 0.8, root - sgn * (10 + 2 * (i % 2)))
            f.part("fang1", [(x - 3.4, root + sgn * 1), tip, (x + 3.4, root + sgn * 1)])

    f.part("leaf0", band(bez((76, 48), (94, 50), (90, 96), 12), 10, 6))
    jaw(-1, 0)
    jaw(1, 0)
    # the worms writhing between them
    for i, (a, b_, c) in enumerate((((16, 46), (32, 30), (52, 46)),
                                    ((24, 62), (40, 72), (60, 54)),
                                    ((40, 40), (62, 34), (78, 52)),
                                    ((20, 54), (48, 66), (76, 44)),
                                    ((34, 52), (40, 34), (64, 40)),
                                    ((46, 60), (66, 70), (80, 58)))):
        wig = math.sin(p + i * 1.4) * 6
        mid = (b_[0] + wig, b_[1] + wig * (1 if i % 2 else -1))
        path = bez(a, mid, (c[0] + wig * 0.4, c[1] - wig * 0.4), 14)
        f.part("worm1", band(path, 8, 6), vol=1)
        f.line(path[2:-2], "worm2")
        head = path[-1]
        f.part("worm1", ell(head[0], head[1], 3.6, 3.6))
        f.dot(head[0], head[1], "ink")
    # the creature caught in the middle
    c = (50 + math.sin(p * 2) * 1.5, 46 - 3 * w + 2 * b)
    f.part("prey1", ell(c[0], c[1], 11, 8, 12), ("prey0", ell(c[0] + 4, c[1] + 4, 8, 5)))
    f.part("prey1", ell(c[0] + 11, c[1] - 6, 7, 6, -10))
    f.part("prey1", [(c[0] + 8, c[1] - 11), (c[0] + 9, c[1] - 17), (c[0] + 13, c[1] - 11)])
    f.flat("fang1", ell(c[0] + 12, c[1] - 7, 2.4, 2.4))
    f.dot(c[0] + 12.5, c[1] - 7, "ink")


def wire_draw(f, p, w, b):
    pull = b
    sway = math.sin(p) * 2
    c = (48 + 3 * math.sin(p * 2) * w, 48)

    def t(pts):
        return rot(mv(pts, sway, 0), c, -12 * w + 16 * b + 3 * math.sin(p))

    wires = (((0, 8), (96, 70)), ((0, 46), (96, 30)), ((4, 90), (90, 8)),
             ((20, 0), (78, 96)), ((0, 66), (96, 52)), ((66, 0), (20, 96)))
    for i, (a, bb) in enumerate(wires[:3]):
        f.line([a, (c[0], c[1] + (i - 1) * 14 * (1 - pull)), bb], "wire0", on=False)
    # a soldier in white, held fast
    for hip, knee, foot in (((43, 60), (36, 72), (32 - 4 * w, 86)),
                            ((53, 60), (64 + 5 * w, 68), (70, 82 - 6 * w))):
        f.part("armor1", t(band([hip, knee], 11, 8)))
        f.part("armor2", t(band([knee, foot], 9, 6)))
        f.part("armor1", t(ell(knee[0], knee[1], 5, 5)))
        f.part("armor0", t(ell(foot[0], foot[1] + 1, 6, 3.6)))
    f.part("armor2", t(smooth([(34, 30), (48, 26), (62, 30), (56, 46), (57, 62),
                               (39, 62), (41, 46)])),
           ("armor1", t([(49, 26), (64, 30), (57, 63), (49, 63)])))
    f.part("armor0", t([(40, 50), (56, 50), (56, 55), (40, 55)]))
    f.flat("red1", t([(46, 36), (52, 36), (49, 42)]))
    lift = 16 * w - 6 * b
    for sh, el, hand in (((37, 33), (22, 40 - lift * 0.5), (30 - 8 * w, 52 - lift)),
                         ((59, 33), (74, 36 - lift * 0.7), (68 + 10 * w, 20 - lift * 0.3))):
        f.part("armor1", t(band([sh, el], 9, 7)))
        f.part("armor2", t(band([el, hand], 8, 6)))
        f.part("armor0", t(ell(hand[0], hand[1], 4.2, 4.2)))
        f.part("armor2", t(ell(sh[0], sh[1], 7.5, 6)))
    f.part("armor2", t(smooth([(40, 14), (48, 8), (58, 13), (58, 24), (49, 28),
                               (41, 23)])), ("armor1", t([(50, 8), (60, 14), (58, 26),
                                                            (51, 26)])))
    f.part("red1", t([(41, 17), (53, 18), (52, 21), (42, 21)]), vol=0)
    f.line(t([(44, 24), (50, 25)]), "ink")
    # the wires across the front, drawing tight
    tight = (t([(49, 34)])[0], t([(48, 50)])[0], t([(50, 66)])[0])
    for i, (a, bb) in enumerate(wires[3:]):
        m = mix((c[0] + (i - 1) * 16, c[1] + (i - 1) * 8), tight[i], 0.4 + 0.6 * max(pull, w * 0.6))
        f.line([a, m, bb], "wire1", on=False)
        k = (p / (2 * math.pi) + i * 0.33) % 1
        f.twinkle(mix(a, m, k), "wire2", 2)
        if b > 0.5:
            f.twinkle(m, "wire2", 4)


def acid_draw(f, p, w, b):
    # the hole, its acid, and someone going under
    f.part("earth1", ell(48, 66, 46, 25), ("earth2", ell(48, 60, 42, 17)))
    for i in range(16):
        a = i * 22.5
        f.line([polar((48, 66), a, 24), (48 + math.cos(math.radians(a)) * 45,
                                          66 + math.sin(math.radians(a)) * 24)], "earth0")
    f.part("ink", ell(48, 66, 36, 18), vol=0)
    f.part("acid1", ell(48, 68, 33, 15), ("acid2", ell(42, 65, 22, 8)))
    sink = 6 * w + 22 * b
    bob = math.sin(p) * 2

    def t(pts):
        return rot(mv(pts, 0, sink + bob), (48, 56), -16 + 6 * math.sin(p))

    flail = math.sin(p * 2) * 4
    f.part("armor0", t(band([(52, 52), (68, 50), (72, 34 - flail)], 9, 6)))
    f.part("armor1", t(smooth([(34, 36), (52, 32), (64, 44), (58, 62), (40, 64),
                               (32, 50)])), ("armor0", t([(48, 34), (68, 44),
                                                            (58, 66), (48, 62)])))
    for k in range(3):
        f.line(t([(39 + k * 2, 44 + k * 6), (54 + k * 2, 41 + k * 6)]), "armor0")
    f.part("armor1", t(band([(36, 42), (20, 40 + flail), (16, 22 + flail)], 9, 6)))
    f.part("armor2", t(ell(16, 20 + flail, 5, 5)))
    f.part("armor2", t(ell(73, 32 - flail, 5, 5)))
    f.part("armor2", t(ell(60, 40, 8, 7, 25)))
    f.part("armor2", t(ell(35, 37, 8, 7, -25)))
    f.part("armor2", t(ell(44, 27, 8, 9, -10)), ("armor1", t(ell(47, 30, 6, 7, -10))))
    f.part("armor0", t([(38, 24), (50, 23), (49, 28), (39, 29)]), vol=0)
    f.dot(*t([(42, 26)])[0], "acid3")
    f.dot(*t([(47, 26)])[0], "acid3")
    # the surface in front of the figure
    front = smooth([(15, 70), (30, 66 + 2 * math.sin(p)), (48, 70 - 2 * math.sin(p)),
                    (66, 66 + 2 * math.cos(p)), (81, 68), (70, 80), (48, 83), (26, 80)])
    f.part("acid1", front, ("acid0", ell(56, 80, 24, 6)))
    f.line([(17, 70), (30, 66 + 2 * math.sin(p)), (48, 70 - 2 * math.sin(p)),
            (66, 66 + 2 * math.cos(p)), (79, 68)], "acid3")
    for i in range(9):
        k = (p / (2 * math.pi) + i * 0.23) % 1
        x = 20 + (i * 23) % 58
        r = 1.5 + 3 * k + (2 * b if i % 2 else 0)
        f.part("acid2", ell(x, 76 - k * (10 + 30 * b) - i % 3 * 2, r, r), vol=1)
    if b > 0.3:
        for i in range(7):
            q = polar((48, 66), 200 + i * 23, 20 + 24 * b)
            f.part("acid2", ell(q[0], q[1], 3, 5, 200 + i * 23 + 90), vol=0)


def ruin_draw(f, p, w, b):
    size = 0.78 + 0.05 * math.sin(p * 2) - 0.22 * w + 0.2 * b
    centre = (48, 50)

    def puff(x, y, r, i, col):
        x = 48 + (x - 48) * size + math.sin(p + i * 2) * 1.6
        y = 50 + (y - 50) * size + math.cos(p + i * 2) * 1.6
        r *= size * (1 + 0.06 * math.sin(p * 2 + i))
        f.part(col % 1, ell(x, y, r, r),
               (col % 2, ell(x - r * 0.2, y - r * 0.24, r * 0.66, r * 0.6)),
               (col % 3, ell(x - r * 0.3, y - r * 0.36, r * 0.32, r * 0.28)))

    f.part("fire0", star(centre, 44 * size, 30 * size, 13, p * 9), vol=0)
    for i, (x, y, r) in enumerate(((24, 30, 13), (48, 20, 15), (72, 30, 13),
                                   (18, 54, 13), (78, 56, 13), (30, 74, 14),
                                   (66, 74, 14), (50, 80, 12))):
        puff(x, y, r, i, "fire%d")
    for i, (x, y, r) in enumerate(((36, 38, 16), (62, 40, 16), (34, 60, 15),
                                   (62, 62, 15), (50, 50, 19))):
        puff(x, y, r, i + 8, "heat%d")
    if w > 0.3 and b < 0.3:
        f.part("heat3", star(centre, 14 * w, 5 * w, 8, p * 30), vol=0)
    for i in range(10):
        k = (p / (2 * math.pi) + i / 10) % 1
        a = i * 36 + 12
        q = polar(centre, a, 20 + k * 28 + 8 * b)
        f.part("rock1", rot([(q[0] - 3, q[1] - 2), (q[0] + 3, q[1] - 1), (q[0], q[1] + 3)],
                            q, k * 360 + i * 40))


ARMOR = [(64, 64, 120), (120, 120, 184), (192, 192, 240)]

FIGURES = {
    "Adhesive": (Palette(roof=[(128, 32, 32), (208, 64, 48)],
                         wall=[(128, 104, 80), (208, 192, 152), (255, 248, 216)],
                         grass=[(24, 80, 32), (64, 144, 48), (136, 208, 72)],
                         glue=[(176, 128, 16), (232, 192, 32), (255, 232, 88),
                               (255, 255, 208)],
                         goo=[(24, 80, 176), (48, 144, 232)]), adhesive_draw),
    "Eatgaboon": (Palette(leaf=[(120, 40, 24), (200, 96, 32), (248, 160, 56)],
                          worm=[(128, 16, 32), (208, 48, 48), (255, 128, 104)],
                          fang=[(184, 176, 160), (255, 255, 240)],
                          prey=[(72, 64, 144), (144, 136, 216), (200, 192, 255)]),
                  eatgaboon_draw),
    "Wire": (Palette(armor=[(72, 80, 88), (136, 144, 144), (200, 208, 200),
                            (248, 255, 240)],
                     red=[(112, 24, 24), (192, 40, 32)],
                     wire=[(120, 56, 56), (216, 120, 112), (255, 240, 232)]),
             wire_draw),
    "AcidHole": (Palette(earth=[(56, 32, 24), (112, 72, 40), (176, 128, 72)],
                         acid=[(16, 96, 88), (32, 168, 128), (88, 224, 168),
                               (216, 255, 232)],
                         armor=ARMOR), acid_draw),
    "Ruin": (Palette(fire=[(152, 40, 24), (208, 80, 24), (240, 128, 24),
                           (255, 184, 48)],
                     heat=[(224, 104, 24), (248, 160, 32), (255, 216, 64),
                           (255, 255, 200)],
                     rock=[(56, 32, 48), (120, 72, 64)]), ruin_draw),
}
