"""The figures of the six burn cards. Each draw(f, p, w, b) paints one frame:
p is the loop's phase in radians, w how far it has wound up and b how far it
has let go, both 0..1."""
import math

from figlib import (Palette, add, band, bez, ell, flame, flip, lerp, mix, mv,
                    polar, rot, smooth, star)

FIRE = [(120, 16, 24), (208, 40, 24), (248, 120, 16), (255, 200, 40),
        (255, 250, 180)]


def fire(f, base, tip, width, wave, hot=True):
    """A tongue of fire with a brighter heart."""
    f.part("fire1", flame(base, tip, width, wave),
           ("fire2", flame(base, mix(base, tip, 0.82), width * 0.7, wave + 0.3)),
           vol=0)
    f.flat("fire3", flame(mix(base, tip, 0.04), mix(base, tip, 0.6), width * 0.42,
                          wave + 0.6))
    if hot:
        f.flat("fire4", flame(mix(base, tip, 0.08), mix(base, tip, 0.34),
                              width * 0.2, wave + 0.9))


def ball(f, c, r, wave, to=(1, -1), tail=2.6):
    """A fireball with its tail streaming towards 'to'."""
    end = add(c, (to[0] * r * tail, to[1] * r * tail))
    f.part("fire1", flame(c, end, r * 2, wave), vol=0)
    f.flat("fire2", flame(c, mix(c, end, 0.72), r * 1.5, wave + 0.5))
    f.part("fire2", ell(c[0], c[1], r, r), vol=0, line=False)
    f.flat("fire3", ell(c[0] - r * 0.15, c[1] + r * 0.15, r * 0.75, r * 0.75))
    f.flat("fire4", ell(c[0] - r * 0.25, c[1] + r * 0.25, r * 0.42, r * 0.42))


def embers(f, p, n=10, lift=40):
    for i in range(n):
        k = (p / (2 * math.pi) + i * 0.37) % 1
        x = 12 + (i * 29) % 74 + math.sin(p + i) * 3
        f.dot(x, 82 - k * lift - (i * 17) % 30, "fire3" if k < 0.6 else "fire1")


def sparks_draw(f, p, w, b):
    # a ring of flame curling up from a bed of fire, as on the card
    cx, cy = 48, 44 - 4 * w + 3 * b
    r = 24 + 3 * w + 5 * b
    turn = p * 180 / math.pi * 0.25 + 200 * w + 120 * b
    for i in range(14):
        a = turn + i * 21
        inner = polar((cx, cy), a, r - 2)
        outer = polar((cx, cy), a + 30 + 8 * math.sin(p + i), r + 3 + i % 3 * 2)
        fire(f, inner, outer, 4 + i * 0.75, p * 2 + i, hot=i > 7)
    head = polar((cx, cy), turn + 14 * 21, r)
    ball(f, head, 6 + 3 * w, p * 2, to=(math.cos(math.radians(turn + 200)),
                                        math.sin(math.radians(turn + 200))),
         tail=2)
    if w > 0.3:
        ball(f, (cx, cy), 3 + 8 * w * (1 - b), p * 3, to=(0, -1), tail=1.6)
    if b > 0:
        for i in range(8):
            a = i * 45 + 20
            fire(f, polar((cx, cy), a, 6), polar((cx, cy), a, 8 + 32 * b), 8, p + i)
    for i in range(9):
        x = 8 + i * 10
        high = 18 + 10 * math.sin(p + i * 2.1) + 14 * w - 6 * b
        fire(f, (x, 92), (x + 5 * math.sin(p + i), 92 - high), 15, p + i * 1.7)
    embers(f, p)


def hinotama_draw(f, p, w, b):
    # three falling fireballs, big one in front, as on the card
    spots = (((66, 24), 8, 0.0), ((28, 36), 11, 2.1), ((56, 62), 17, 4.2))
    for i, (c, r, off) in enumerate(spots):
        back = (6 * w, -7 * w)
        go = (-10 * b * (i + 1) / 2, 9 * b * (i + 1) / 2)
        q = (c[0] + back[0] + go[0] + math.sin(p + off) * 2,
             c[1] + back[1] + go[1] + math.cos(p + off) * 2)
        ball(f, q, r + 2 * w + math.sin(p * 2 + off), p * 2 + off,
             to=(0.8, -0.75), tail=2.2 + 0.8 * w + b)
    for i in range(7):
        k = (p / (2 * math.pi) + i / 7) % 1
        a = (14 + i * 13, 90 - (i * 31) % 80)
        f.line([a, add(a, (6, -6))], "fire1" if k < 0.5 else "fire2", on=False)
    embers(f, p, 8, 20)


def final_flame_draw(f, p, w, b):
    # a green figure thrown about in the blaze
    for i in range(11):
        a = -90 + (i - 5) * 30
        base = polar((48, 56), a, 10)
        fire(f, base, polar((48, 56), a, 30 + 7 * math.sin(p + i * 2) + 8 * w
                            + 10 * b), 20, p * 1.5 + i)
    lean = -10 * w + 16 * b + 3 * math.sin(p)
    lift = -3 * math.sin(p) - 4 * w + 2 * b

    def t(pts):
        return mv(rot(pts, (48, 52), lean), 0, lift)

    def limb(a, b_, c, wide):
        f.part("skin2", t(band(bez(a, mix(a, b_, 1.0), b_, 8), wide, wide * 0.7)))
        f.part("skin2", t(band(bez(b_, mix(b_, c, 0.5), c, 8), wide * 0.75,
                               wide * 0.45)))
        f.part("skin2", t(ell(c[0], c[1], wide * 0.36, wide * 0.36)))

    swing = math.sin(p) * 4
    # far limbs, then the body, then the near ones
    limb((55, 40), (68, 32 - 8 * w), (66 + swing, 18 - 6 * w), 8)
    limb((52, 60), (66, 66), (64 - swing, 82), 10)
    f.part("skin2", t(smooth([(38, 36), (50, 33), (59, 39), (54, 52), (56, 62),
                              (46, 66), (42, 54), (36, 45)])),
           ("skin1", t([(48, 38), (58, 40), (52, 52), (55, 62), (48, 64)])))
    f.line(t([(47, 39), (47, 60)]), "skin0")
    for y in (46, 51, 56):
        f.line(t([(43, y), (52, y - 1)]), "skin0")
    limb((40, 39), (26 - 3 * w, 34 - 10 * w), (30 + swing - 6 * b, 18 - 4 * w + 10 * b), 9)
    limb((45, 63), (32, 70 - 5 * w), (40 + swing, 86 - 4 * w), 11)
    head = t([(47, 27)])[0]
    f.part("skin2", ell(head[0], head[1], 7, 8, lean - 15))
    f.line(t([(43, 27), (46, 28)]), "fire4")
    f.line(t([(49, 28), (52, 27)]), "fire4")
    f.flat("ink", ell(*t([(48, 32)])[0], 2.5, 1 + 2 * (w + b)))
    for i in range(5):
        x = 14 + i * 17
        fire(f, (x, 96), (x + 4 * math.sin(p + i), 76 - 8 * math.sin(p + i * 2)
                          - 6 * w), 14, p * 2 + i * 2)
    embers(f, p)


def ookazi_draw(f, p, w, b):
    # a temple going up in flames
    grow = w * 10 + b * 16
    for i, x in enumerate((10, 24, 40, 56, 72, 86)):
        fire(f, (x, 72), (x + 7 * math.sin(p + i), 34 - 12 * math.sin(p + i * 2.3)
                          - grow - (10 if i in (2, 3) else 0)), 22, p * 1.5 + i * 2)
    f.part("stone1", [(12, 76), (84, 76), (88, 84), (8, 84)],
           ("stone0", [(12, 80), (88, 80), (88, 84), (8, 84)]))
    f.part("stone2", [(22, 48), (74, 48), (74, 77), (22, 77)],
           ("stone1", [(62, 48), (74, 48), (74, 77), (62, 77)]))
    for x in (26, 38, 55, 67):
        f.part("stone3", [(x, 51), (x + 5, 51), (x + 5, 76), (x, 76)],
               ("stone2", [(x + 3, 51), (x + 5, 51), (x + 5, 76), (x + 3, 76)]))
    f.part("fire2", [(44, 77), (44, 60), (48, 56), (52, 60), (52, 77)],
           ("fire3", [(46, 77), (46, 64), (50, 64), (50, 77)]), vol=0)
    f.part("stone1", [(14, 50), (48, 26), (82, 50)],
           ("stone0", [(48, 30), (78, 49), (48, 49)]))
    f.part("stone2", [(12, 47), (84, 47), (84, 52), (12, 52)])
    f.flat("fire3", ell(48, 41, 4, 4))
    f.line([(30, 52), (34, 60), (31, 66)], "ink")
    f.line([(66, 56), (60, 62), (64, 70)], "ink")
    for i, (x, y) in enumerate(((20, 50), (70, 44), (48, 28), (33, 76), (64, 77))):
        fire(f, (x, y), (x + 4 * math.sin(p + i), y - 12 - 5 * math.sin(p * 2 + i)
                         - grow * 0.6), 9, p * 2 + i)
    for i in range(3):
        k = (p / (2 * math.pi) + i / 3) % 1
        c = (20 + i * 28 + 20 * b * (i - 1), 24 - k * 16 - b * 8)
        f.part("stone1", rot([(c[0] - 3, c[1] - 2), (c[0] + 3, c[1] - 1),
                              (c[0], c[1] + 3)], c, k * 360))
    embers(f, p)


def tremendous_draw(f, p, w, b):
    # people tumbling down into the fire
    for i in range(7):
        x = 6 + i * 14
        fire(f, (x, 96), (x + 6 * math.sin(p + i), 52 - 14 * math.sin(p + i * 1.9)
                          - 16 * w - 14 * b), 19, p * 1.6 + i)

    def faller(c, turn, scale, kick):
        def t(pts):
            return rot(mv([(x * scale, y * scale) for x, y in pts], *c), c, turn)

        def limb(a, m, e, wide):
            f.part("skin1", t(band(bez(a, m, e, 8), wide, wide * 0.55)))

        limb((-3, -5), (-13, -8 - kick), (-15, -17 - kick), 4.6)
        limb((4, -5), (13, -4 + kick), (17, -13 + kick), 4.6)
        limb((-2, 8), (-9, 15), (-6 - kick, 24), 5.4)
        limb((3, 8), (11, 12 - kick), (10 + kick, 23), 5.4)
        f.part("cloth1", t(smooth([(-6, -7), (6, -7), (4, 3), (6, 11), (-6, 11),
                                   (-4, 3)])), ("cloth0", t([(1, -7), (6, -7),
                                                             (6, 11), (1, 11)])))
        f.part("hair1", t(smooth([(-6, -15), (0, -19), (6, -15), (12, -18),
                                  (8, -9), (-4, -8)])))
        f.part("skin1", t(ell(0, -12, 4.6, 5)))
        f.line(t([(-2.5, -13), (-1, -13)]), "ink")
        f.line(t([(1, -13), (2.5, -13)]), "ink")
        f.flat("ink", t(ell(0, -9.5, 1.3, 1.4)))

    for i, (c, turn, scale, off) in enumerate((((24, 30), 140, 0.95, 0),
                                               ((70, 28), -125, 0.9, 2),
                                               ((48, 62), 185, 1.1, 4))):
        bob = math.sin(p + off)
        faller((c[0] + 3 * bob, c[1] + 4 * math.cos(p + off) - 8 * w + 10 * b),
               turn + 16 * bob + 40 * w * (1 if i % 2 else -1) + 70 * b, scale,
               4 * math.sin(p * 2 + off))
    for i in range(5):
        x = 12 + i * 18
        fire(f, (x, 96), (x + 3 * math.sin(p + i), 80 - 7 * math.sin(p * 2 + i)),
             13, p * 2 + i * 3)
    embers(f, p)


def revolution_draw(f, p, w, b):
    # the mounted leader raising a sword over the army
    for i in range(9):
        a = -90 + (i - 4) * 22
        f.glow("fire3", [(48, 40), polar((48, 40), a - 4, 52 + 8 * w + 10 * b),
                         polar((48, 40), a + 4, 52 + 8 * w + 10 * b)])
    bob = math.sin(p) * 1.5
    rear = -14 * w + 8 * b

    def h(pts):
        return mv(rot(pts, (62, 70), rear), 0, bob)

    # horse
    f.part("horse0", h(band(bez((66, 62), (72, 74), (68, 86), 8), 8, 4)))
    f.part("horse1", h(band(bez((68, 58), (86, 60), (84, 80), 10), 9, 2)))
    f.part("horse1", h(smooth([(34, 54), (52, 50), (68, 54), (70, 66), (54, 70),
                               (36, 66)])))
    f.part("horse1", h(band(bez((38, 58), (30, 46), (22, 34), 10), 17, 10)))
    f.part("horse2", h(smooth([(25, 28), (31, 34), (20, 44), (12, 50), (10, 45),
                               (17, 36), (19, 29)])))
    f.part("horse1", h([(23, 29), (25, 21), (29, 30)]))
    f.line(h([(18, 37), (21, 38)]), "ink")
    f.part("horse0", h(band(bez((26, 28), (40, 36), (44, 52), 10), 6, 4)))
    f.line(h([(14, 46), (30, 52), (48, 50)]), "ink")
    for x, lift in ((40, 1), (48, 0)):
        f.part("horse1", h(band(bez((x, 66), (x - 8 * lift, 72),
                                    (x - 4 - 8 * w * lift, 85 - 6 * w * lift), 8),
                                7, 4)))
    # rider
    tip_a = -105 + 45 * w - 85 * b + 3 * math.sin(p)
    shoulder = h([(52, 38)])[0]
    hand = polar(shoulder, -110 + 40 * w - 70 * b, 15)
    f.part("cloth0", h(band(bez((55, 36), (74, 40 + 4 * math.sin(p * 2)),
                                (84, 52 + 5 * math.sin(p)), 10), 10, 3)))
    f.part("steel1", h(smooth([(46, 36), (58, 36), (57, 50), (58, 56), (46, 56),
                               (47, 48)])), ("cloth1", h([(50, 44), (56, 44),
                                                          (56, 56), (50, 56)])))
    f.part("steel0", h(band([(50, 54), (44, 62), (46, 72)], 6, 4)))
    head = h([(51, 29)])[0]
    f.part("skin1", ell(head[0], head[1], 5.5, 6.5, rear))
    f.part("steel2", h([(45, 28), (46, 21), (52, 19), (58, 23), (57, 29), (52, 25)]))
    f.part("fire2", h([(52, 19), (58, 14), (64, 18), (57, 23)]))
    f.dot(*h([(49, 29)])[0], "ink")
    f.part("steel1", band([shoulder, mix(shoulder, hand, 0.5), hand], 6, 4.5))
    end = polar(hand, tip_a, 30)
    f.part("steel2", band([hand, mix(hand, end, 0.9), end], 4.2, 0.8), vol=0)
    f.line([hand, end], "steel1")
    f.part("horse0", band([polar(hand, tip_a + 90, 4), polar(hand, tip_a - 90, 4)],
                          2.6, 2.6))
    f.part("skin1", ell(hand[0], hand[1], 3, 3))
    f.twinkle(end, "steel2", 2 + int(3 * max(w, b)))
    # the crowd at the rider's feet
    for i, (x, y, col) in enumerate(((10, 80, "cloth0"), (27, 85, "steel0"),
                                     (78, 82, "cloth1"), (92, 84, "cloth0"),
                                     (60, 89, "steel1"))):
        d = 2 * math.sin(p + i * 1.7) - 4 * b
        top = (x + 8 + 3 * b, y - 34 + d - 8 * w)
        f.part("horse1", band([(x + 5, y + 8), top], 2.6, 2.6))
        f.part("steel2", [add(top, (-3, 1)), add(top, (1, -9)), add(top, (3, 2))])
        f.part(col, smooth([(x - 8, 98), (x - 6, y + d + 3), (x, y + d), (x + 7, y + d + 4),
                            (x + 9, 98)]))
        f.part("steel1", ell(x, y - 4 + d, 5.5, 6),
               ("skin1", ell(x - 1, y - 2 + d, 3.2, 3.4)))


def _people(extra):
    return Palette(fire=FIRE, **extra)


FIGURES = {
    "Sparks": (Palette(fire=FIRE), sparks_draw),
    "Hinotama": (Palette(fire=FIRE), hinotama_draw),
    "FinalFlame": (Palette(fire=FIRE, skin=[(16, 40, 24), (40, 80, 40),
                                             (88, 136, 56), (176, 200, 80)]),
                   final_flame_draw),
    "Ookazi": (Palette(fire=FIRE, stone=[(56, 32, 40), (104, 64, 56),
                                         (168, 112, 80), (232, 184, 128)]),
               ookazi_draw),
    "Tremendous": (Palette(fire=FIRE,
                           skin=[(120, 56, 40), (216, 144, 96), (255, 208, 160)],
                           cloth=[(24, 80, 144), (48, 152, 216)],
                           hair=[(40, 16, 24), (96, 40, 32), (144, 72, 48)]),
                   tremendous_draw),
    "Revolution": (Palette(fire=[(208, 56, 24), (248, 120, 16), (255, 200, 40),
                                 (255, 250, 180)],
                           horse=[(96, 48, 24), (184, 112, 40), (240, 184, 80)],
                           steel=[(64, 80, 112), (128, 152, 184), (232, 240, 248)],
                           cloth=[(32, 72, 56), (64, 128, 80)],
                           skin=[(152, 88, 56), (240, 184, 136)]),
                   revolution_draw),
}
