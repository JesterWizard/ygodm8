"""Raigeki, Stop Defense, Heavy Storm, Final Destiny, Cyclon Laser and
Torrential Tribute. See figures_fire.py for what draw(f, p, w, b) takes."""
import math

from figlib import (Palette, add, band, bez, ell, flip, mix, mv, polar, rot,
                    smooth, star)


def jag(a, b, n, amp, seed):
    """A zig-zag from a to b."""
    pts = [a]
    for i in range(1, n):
        t = i / n
        k = ((seed * 7 + i * 13) % 9 - 4) / 4
        side_ = (i % 2 * 2 - 1) * amp * (0.6 + 0.4 * k)
        q = mix(a, b, t)
        pts.append((q[0] + side_, q[1] + k * 2))
    return pts + [b]


def raigeki_draw(f, p, w, b):
    step = int(p * 8 / (2 * math.pi) + 0.5)
    hit = (48, 80)
    # the storm it falls from
    for i, (x, y, r) in enumerate(((20, 14, 12), (40, 9, 14), (62, 11, 15),
                                   (80, 17, 11), (30, 19, 11), (52, 20, 13),
                                   (71, 22, 10))):
        f.part("cloud1", ell(x + math.sin(p + i) * 1.5, y, r, r * 0.66),
               ("cloud2", ell(x - 2, y - 3, r * 0.6, r * 0.35)))
    charge = w * (1 - b)
    if charge > 0.2:
        f.part("bolt1", ell(48, 22, 5 + 6 * charge, 4 + 5 * charge), vol=0)
        f.flat("bolt3", ell(48, 22, 3 + 3 * charge, 2 + 3 * charge))
    wide = 0.7 + 0.2 * math.sin(p * 2) + 0.9 * b - 0.18 * w
    for n, (end, amp, thick) in enumerate((((16, 66), 4, 5), ((82, 62), 4, 5),
                                           (hit, 6, 11))):
        path = jag((48 + (n - 2 if n < 2 else 0) * 0, 20), end, 7, amp,
                   step + n * 3)
        t = thick * wide
        f.part("bolt0", band(path, t * 1.5, t * 0.7), vol=0, line=False)
        f.flat("bolt1", band(path, t, t * 0.45))
        f.flat("bolt3", band(path, t * 0.45, 1.2))
    # where it strikes
    r = 12 + 5 * math.sin(p * 2) + 16 * b - 6 * w
    f.part("bolt1", star(hit, r * 1.5, r * 0.45, 9, p * 12), vol=0)
    f.flat("bolt2", star(hit, r, r * 0.4, 9, p * 12 + 20))
    f.flat("bolt3", ell(hit[0], hit[1], r * 0.45, r * 0.32))
    for i in range(6):
        k = (p / (2 * math.pi) + i / 6) % 1
        a = 190 + i * 32
        q = polar(hit, a, 8 + k * 34)
        f.line([polar(hit, a, 4 + k * 30), q], "bolt2", on=False)


def stop_defense_draw(f, p, w, b):
    # a knight in blue, shield up, flung open
    breathe = math.sin(p) * 1.2
    open_ = b

    def t(pts, dy=0.0):
        return mv(pts, -4 * open_ + 2 * w, breathe * 0.5 + 3 * w - 3 * open_ + dy)

    f.part("red1", t(smooth([(40, 36), (60, 32), (78 + 3 * math.sin(p), 48),
                             (86 + 4 * math.sin(p + 1), 74), (64, 68), (48, 60)])))
    for hip, knee, foot in (((44, 62), (34 - 4 * open_, 72), (30 - 7 * open_, 86)),
                            ((54, 62), (64 + 4 * open_, 74), (68 + 7 * open_, 87))):
        f.part("blue1", t(band([hip, knee], 12, 9)))
        f.part("blue1", t(band([knee, foot], 10, 7)))
        f.part("steel1", t(ell(knee[0], knee[1], 6, 6)))
        f.part("steel1", t(smooth([(foot[0] - 7, foot[1] + 4), (foot[0] - 3, foot[1] - 4),
                                   (foot[0] + 4, foot[1] - 3), (foot[0] + 5, foot[1] + 4)])))
    f.part("blue2", t(smooth([(36, 34), (48, 30), (62, 34), (58, 50), (57, 63),
                              (41, 64), (41, 50)])),
           ("blue1", t([(49, 30), (64, 34), (58, 64), (49, 64)])))
    f.line(t([(49, 36), (49, 56)]), "steel2")
    f.part("steel1", t([(39, 58), (59, 58), (60, 64), (38, 64)]))
    f.flat("gold1", t(ell(49, 61, 3, 3)))
    # sword arm, behind the shield when at rest
    sh = (61, 37)
    el = (70 + 6 * open_, 48 - 20 * open_ + 4 * w)
    hand = (66 + 16 * open_, 60 - 40 * open_ + 4 * w)
    f.part("blue1", t(band([sh, el], 10, 8)))
    f.part("steel1", t(band([el, hand], 9, 7)))
    tip = polar(hand, -60 - 20 * open_ + 100 * w, 30)
    f.part("steel2", t(band([hand, mix(hand, tip, 0.85), tip], 5, 1)), vol=0)
    f.line(t([hand, tip]), "steel1")
    f.part("gold1", t(band([polar(hand, 30, 6), polar(hand, 210, 6)], 3, 3)))
    f.part("steel1", t(ell(hand[0], hand[1], 4, 4)))
    f.part("steel2", t(ell(62, 34, 9, 7, 20)), ("steel1", t(ell(64, 37, 7, 4, 20))))
    # head
    f.part("blue2", t(smooth([(40, 17), (47, 10), (57, 14), (59, 27), (51, 32),
                              (41, 28)])), ("blue1", t([(51, 10), (60, 14),
                                                          (59, 30), (52, 30)])))
    f.part("skin1", t([(42, 22), (50, 22), (49, 30), (44, 29)]))
    f.part("blue3", t([(40, 18), (55, 19), (54, 23), (40, 22)]))
    f.dot(*t([(44, 26)])[0], "ink")
    f.dot(*t([(48, 26)])[0], "ink")
    f.part("red1", t([(52, 11), (68 + 3 * math.sin(p), 6), (62, 16), (57, 19)]))
    f.part("steel2", t(ell(38, 36, 9, 7, -20)), ("steel1", t(ell(40, 39, 7, 4, -20))))
    # shield arm
    el = (26 - 3 * open_, 46 - 6 * open_)
    hand = (38 - 17 * open_, 52 - 10 * open_ + 8 * w)
    f.part("blue1", t(band([(36, 38), el], 10, 8)))
    f.part("steel1", t(band([el, hand], 9, 7)))
    c = (hand[0] - 1, hand[1])
    turn = -50 * open_ + 4 * math.sin(p)
    f.part("steel2", t(rot(smooth([(c[0] - 15, c[1] - 17), (c[0], c[1] - 21),
                                   (c[0] + 15, c[1] - 17), (c[0] + 12, c[1] + 8),
                                   (c[0], c[1] + 21), (c[0] - 12, c[1] + 8)]), c, turn)),
           ("steel1", t(rot([(c[0], c[1] - 24), (c[0] + 18, c[1] - 18),
                             (c[0] + 12, c[1] + 12), (c[0], c[1] + 24)], c, turn))))
    f.part("blue2", t(ell(c[0], c[1] - 1, 8, 9, turn)))
    f.part("gold1", t(ell(c[0], c[1] - 1, 4.5, 4.5)))
    f.flat("gold2", t(ell(c[0] - 1, c[1] - 2, 1.8, 1.8)))


def heavy_storm_draw(f, p, w, b):
    # the funnel, and the man it has caught
    spin = p * 180 / math.pi
    for i in range(10, -1, -1):
        k = i / 10
        y = 88 - 76 * k
        rx = 5 + 33 * k + 4 * w - 2 * b + 4 * b * k
        x = 48 + math.sin(p + i * 0.8) * (2 + 3 * (1 - k))
        col = "wind%d" % (1 + i % 2)
        f.part(col, ell(x, y, rx, 5 + 4 * k),
               ("wind0", ell(x + rx * 0.2, y - 1, rx * 0.66, 2.5 + 2 * k)))
        a = spin * 2 + i * 67
        f.line([polar((x, y), a + d * 14, 1) if False else
                (x + math.cos(math.radians(a + d * 14)) * rx * 0.86,
                 y + math.sin(math.radians(a + d * 14)) * (4 + 3 * k))
                for d in range(6)], "wind3")
    reach = 1 + 0.25 * b - 0.12 * w
    for i in range(6):
        a = spin + i * 60
        c = (48 + math.cos(math.radians(a)) * (33 + i % 2 * 9) * reach,
             42 + math.sin(math.radians(a)) * (24 + i % 3 * 7) * reach)
        r = 3.5 + i % 3 * 1.6
        f.part("rock1", rot([(c[0] - r, c[1]), (c[0] - r * 0.3, c[1] - r),
                             (c[0] + r, c[1] - r * 0.4), (c[0] + r * 0.6, c[1] + r),
                             (c[0] - r * 0.5, c[1] + r * 0.8)], c, a * 2))
    c = (62 + math.cos(p) * 5 + 8 * b, 52 + math.sin(p) * 6 - 6 * w - 8 * b)
    turn = -25 + 25 * math.sin(p) + 90 * b - 30 * w

    def t(pts):
        return rot(mv(pts, *c), c, turn)

    flail = math.sin(p * 2) * 4
    f.part("coat0", t(band([(-2, 6), (-10, 12), (-12 - flail, 23)], 7, 4.5)))
    f.part("coat1", t(band([(4, 6), (13, 11), (12 + flail, 23)], 7, 4.5)))
    f.part("coat2", t(smooth([(-8, -9), (6, -11), (8, 2), (5, 9), (-4, 9), (-8, 0)])),
           ("coat1", t([(1, -12), (10, -10), (8, 10), (1, 10)])))
    f.part("coat1", t(band([(-6, -7), (-15, -6 - flail), (-21, -14 - flail)], 6, 3.5)))
    f.part("coat2", t(band([(6, -8), (14, -13 + flail), (13, -22 + flail)], 6, 3.5)))
    for hand in ((-22, -16 - flail), (13, -24 + flail)):
        f.part("skin1", t(ell(hand[0], hand[1], 2.6, 2.6)))
    f.part("skin1", t(ell(-1, -16, 5.5, 6)))
    f.part("rock0", t(smooth([(-7, -19), (-1, -24), (7, -21), (11, -26), (8, -16),
                              (2, -18), (-4, -17)])))
    f.flat("ink", t(ell(-2, -13.5, 1.5, 2)))


def destiny_draw(f, p, w, b):
    grow = 0.82 + 0.1 * math.sin(p) * 0.3 - 0.14 * w + 0.17 * b
    foot = 80

    def y(v):
        return foot - (foot - v) * grow

    def puff(x, v, r, i, base="ash"):
        r *= 0.85 + 0.25 * grow
        x = 48 + (x - 48) * (0.75 + 0.3 * grow) + math.sin(p + i) * 1.4
        v = y(v) + math.cos(p + i) * 1.2
        f.part(base + "1", ell(x, v, r, r * 0.86),
               (base + "2", ell(x - r * 0.22, v - r * 0.25, r * 0.6, r * 0.45)),
               (base + "3", ell(x - r * 0.3, v - r * 0.34, r * 0.3, r * 0.2)))

    # the shock ring along the ground
    f.part("red1", ell(48, 82, 30 + 12 * b + 3 * math.sin(p), 7),
           ("red2", ell(48, 82, 22 + 10 * b, 4.5)))
    f.part("ash1", [(41, foot), (44, y(56)), (41, y(36)), (55, y(36)), (52, y(56)),
                    (55, foot)], ("ash0", [(50, y(36)), (55, y(36)), (52, y(56)),
                                             (55, foot), (50, foot)]))
    f.line([(46, foot - 2), (47, y(56)), (45, y(40))], "ash3")
    for i, (x, v, r) in enumerate(((38, 78, 7), (58, 78, 8), (48, 79, 8),
                                   (42, 52, 6), (55, 56, 6))):
        puff(x, v, r, i)
    for i, (x, v, r) in enumerate(((22, 34, 10), (74, 34, 10), (32, 22, 13),
                                   (64, 22, 13), (48, 15, 15), (33, 36, 10),
                                   (63, 36, 10), (48, 32, 12), (48, 24, 11))):
        puff(x, v, r, i + 3, "ash" if i < 7 else "glow")
    for i in range(8):
        k = (p / (2 * math.pi) + i / 8) % 1
        side_ = 1 if i % 2 else -1
        f.dot(48 + side_ * (8 + k * 36 + 6 * b), 84 - (i % 4) * 2, "glow3")
    f.part("dark0", [(0, 86), (30, 84), (66, 85), (96, 83), (96, 92), (0, 92)],
           ("dark1", [(0, 86), (30, 84), (66, 85), (96, 83), (96, 86), (0, 88)]))
    f.part("dark0", ell(24, 76, 2, 2.4))
    f.part("dark0", band([(24, 78), (24, 85)], 3, 4))


def laser_draw(f, p, w, b):
    step = int(p * 8 / (2 * math.pi) + 0.5)
    kick = 9 * b - 3 * w

    def t(pts):
        return mv(pts, kick, kick * 0.7)

    muzzle = t([(42, 48)])[0]
    # the cannon, aimed up and to the left
    f.part("red1", t([(52, 56), (62, 46), (92, 70), (96, 80), (84, 92), (76, 86)]),
           ("red0", t([(66, 66), (96, 80), (84, 92), (76, 86)])))
    f.part("steel1", t([(44, 50), (54, 40), (66, 50), (56, 62)]),
           ("steel0", t([(56, 62), (66, 50), (62, 46), (52, 56)])))
    f.part("steel2", t(band([(44, 50), (54, 40)], 6, 6)))
    for k in (0, 1, 2):
        a = (58 + k * 9, 52 + k * 7.5)
        f.part("gold1", t(band([(a[0] - 5, a[1] + 6), (a[0] + 5, a[1] - 5)], 3.4, 3.4)))
    f.part("steel1", t(band([(70, 80), (64, 92)], 9, 8)))
    f.part("steel0", t(ell(70, 68, 5, 5)))
    f.flat("bolt2", t(ell(70, 68, 2 + w * 1.5, 2 + w * 1.5)))
    # the charge and the beam it throws off
    r = 5 + 9 * w * (1 - b) + 4 * b + math.sin(p * 2)
    reach = 26 + 8 * math.sin(p) + 30 * b
    end = (muzzle[0] - reach * 0.78, muzzle[1] - reach * 0.66)
    mid = mix(muzzle, end, 0.5)
    for n in range(3):
        off = (n - 1) * (7 + 3 * b)
        path = [muzzle]
        for i in range(1, 7):
            q = mix(muzzle, (end[0] - off * 0.66, end[1] + off * 0.78), i / 6)
            z = ((step * 5 + i * 7 + n * 3) % 7 - 3) * 1.8
            path.append((q[0] - z * 0.66, q[1] + z * 0.78))
        f.part("bolt1", band(path, 5.5, 1.5), vol=0)
        f.flat("bolt3", band(path, 2.2, 1))
    f.part("bolt0", band([muzzle, mid, end], 12 * (0.4 + b), 3), vol=0, line=False)
    f.flat("bolt2", band([muzzle, end], 7 * (0.4 + b), 1.5))
    f.part("bolt1", star(muzzle, r * 1.7, r * 0.7, 8, p * 20), vol=0)
    f.flat("bolt2", ell(muzzle[0], muzzle[1], r, r))
    f.flat("bolt3", ell(muzzle[0], muzzle[1], r * 0.55, r * 0.55))


def torrential_draw(f, p, w, b):
    base = (48, 84)
    tall = 0.75 - 0.22 * w + 0.24 * b
    spikes = ((-64, 40, 9), (-42, 54, 11), (-23, 66, 12), (-6, 78, 14),
              (12, 70, 13), (30, 58, 11), (48, 48, 10), (68, 36, 8))
    for front in (0, 1):
        for i, (a, long, wide) in enumerate(spikes):
            if (i % 2 == 0) != (front == 0):
                continue
            n = long * tall * (1 + 0.14 * math.sin(p * 2 + i * 1.7))
            root = (48 + a * 0.3, 84)
            tip = polar(root, -90 + a * 0.75, n)
            m = polar(root, -90 + a * 0.55, n * 0.55)
            f.part("water1", band(bez(root, m, tip, 10), wide * 1.25, 0.8),
                   ("water0", band(bez(add(root, (3, 0)), add(m, (3, 1)), tip, 10),
                                   wide * 0.45, 0.6)), vol=0)
            f.flat("water2", band(bez(add(root, (-2, 0)), add(m, (-2, 0)), tip, 10),
                                  wide * 0.5, 0.6))
            f.line(bez(add(root, (-2, 0)), add(m, (-2, -1)), tip, 10), "water3")
            k = (p / (2 * math.pi) + i * 0.29) % 1
            drop = polar(root, -90 + a * 0.8, n * (0.9 + 0.35 * k))
            f.part("water2", ell(drop[0], drop[1] + 12 * k * k, 2.2, 2.8), vol=0)
    for i in range(9):
        x = 10 + i * 9.5
        f.part("water2", ell(x, 85 + 2 * math.sin(p + i), 8 + 2 * math.sin(p * 2 + i), 6 + 3 * b),
               ("water3", ell(x - 2, 83 + 2 * math.sin(p + i), 4, 2.5)))


BOLT = [(176, 56, 24), (248, 152, 24), (255, 224, 88), (255, 255, 224)]
BEAM = [(24, 64, 200), (32, 144, 248), (136, 224, 255), (255, 255, 255)]
STEEL = [(72, 80, 112), (152, 168, 200), (240, 244, 255)]

FIGURES = {
    "Raigeki": (Palette(bolt=BOLT, cloud=[(32, 24, 64), (64, 48, 112),
                                          (112, 88, 168)]), raigeki_draw),
    "StopDefense": (Palette(blue=[(16, 48, 112), (32, 96, 176), (56, 152, 232),
                                  (176, 232, 255)],
                            steel=STEEL, red=[(128, 24, 56), (200, 40, 72)],
                            gold=[(184, 128, 24), (248, 200, 56), (255, 248, 176)],
                            skin=[(168, 104, 80), (248, 200, 168)]),
                    stop_defense_draw),
    "HeavyStorm": (Palette(wind=[(24, 72, 128), (56, 136, 192), (112, 192, 232),
                                 (224, 248, 255)],
                           rock=[(48, 32, 32), (120, 88, 64), (184, 144, 96)],
                           coat=[(96, 24, 32), (168, 40, 40), (224, 72, 56)],
                           skin=[(168, 104, 72), (240, 184, 136)]),
                   heavy_storm_draw),
    "FinalDestiny": (Palette(ash=[(88, 56, 72), (144, 96, 96), (200, 152, 128),
                                  (240, 208, 176)],
                             glow=[(176, 64, 40), (232, 112, 48), (255, 176, 80),
                                   (255, 240, 184)],
                             red=[(104, 16, 48), (168, 32, 56), (232, 80, 72)],
                             dark=[(32, 16, 24), (72, 40, 40)]),
                     destiny_draw),
    "CyclonLaser": (Palette(bolt=BEAM, steel=STEEL,
                            red=[(128, 16, 24), (216, 40, 40), (255, 112, 88)],
                            gold=[(176, 120, 24), (248, 200, 48), (255, 248, 160)]),
                    laser_draw),
    "Torrential": (Palette(water=[(32, 80, 176), (48, 144, 224), (128, 216, 248),
                                  (248, 255, 255)]), torrential_draw),
}
