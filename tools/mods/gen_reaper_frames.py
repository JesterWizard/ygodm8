#!/usr/bin/env python3
"""Draws the reaper animation: an original pixel figure in the card art's
colours, posed frame by frame from a small rig, and writes the frames as LZ77
compressed sprite tiles.

usage: tools/mods/gen_reaper_frames.py [--sheet preview.png]
"""
import math
import sys

from PIL import Image, ImageDraw

SIZE = 96
SS = 6  # drawn this many times larger, then sampled down

PALETTE = [
    (255, 0, 255), (12, 6, 18),
    # robe, darkest to rim light
    (34, 17, 44), (56, 28, 64), (84, 43, 88), (120, 66, 118), (170, 108, 158),
    # bone and leather
    (84, 56, 48), (148, 116, 88), (204, 180, 136), (244, 232, 194),
    # steel
    (78, 88, 120), (146, 164, 196), (246, 250, 255),
    # the eyes and the light off the blade
    (80, 232, 255), (182, 112, 255),
]
(CLEAR, INK, ROBE0, ROBE1, ROBE2, ROBE3, ROBE4, BONE0, BONE1, BONE2, BONE3,
 STEEL0, STEEL1, WHITE, EYE, GLOW) = range(16)
WOOD0, WOOD1 = ROBE0, BONE0

# each material from dark to light, for the shading that gives parts volume
RAMPS = ((ROBE0, ROBE1, ROBE2, ROBE3, ROBE4), (BONE0, BONE1, BONE2, BONE3),
         (STEEL0, STEEL1, WHITE))


def shade(colour, steps):
    for ramp in RAMPS:
        if colour in ramp:
            i = ramp.index(colour) + steps
            return ramp[min(max(i, 0), len(ramp) - 1)]
    return colour


class Frame:
    def __init__(self):
        self.px = [[CLEAR] * SIZE for _ in range(SIZE)]

    def paint(self, shapes, outline=True, volume=1, ink=False):
        """One part: shapes are (colour, polygon) drawn in order; all but the
        first are clipped to the first. Light falls from the upper left: with
        volume the edges facing it brighten and those away from it darken. The
        outline is near black against the background and only a shade darker
        where the part crosses the figure itself."""
        big = SIZE * SS
        base = Image.new("L", (big, big), 0)
        ImageDraw.Draw(base).polygon([(x * SS, y * SS) for x, y in shapes[0][1]],
                                     fill=255)
        colour = Image.new("L", (big, big), shapes[0][0])
        d = ImageDraw.Draw(colour)
        for c, poly in shapes[1:]:
            d.polygon([(x * SS, y * SS) for x, y in poly], fill=c)
        solid = {}
        mask, col = base.load(), colour.load()
        box = base.getbbox()
        if not box:
            return
        for y in range(box[1] // SS, min(box[3] // SS + 1, SIZE)):
            for x in range(box[0] // SS, min(box[2] // SS + 1, SIZE)):
                hits = [col[x * SS + i, y * SS + j]
                        for i in range(SS) for j in range(SS)
                        if mask[x * SS + i, y * SS + j]]
                if len(hits) >= SS * SS * 0.45:
                    solid[x, y] = max(set(hits), key=hits.count)
        for (x, y), c in solid.items():
            if volume:
                if (x - 1, y - 1) not in solid or (x, y - 1) not in solid:
                    c = shade(c, volume)
                elif (x + 1, y + 1) not in solid or (x + 2, y + 1) not in solid:
                    c = shade(c, -volume)
                elif (x + 3, y + 2) not in solid and (x + y) & 1:
                    c = shade(c, -volume)  # a soft edge to the shadow
            self.px[y][x] = c
        if not outline:
            return
        for (x, y), c in solid.items():
            for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if 0 <= nx < SIZE and 0 <= ny < SIZE and (nx, ny) not in solid:
                    under = self.px[ny][nx]
                    if ink:
                        self.px[ny][nx] = INK
                    elif under == CLEAR:
                        # lit edges get a coloured line rather than a black one
                        lit = nx < x or ny < y
                        self.px[ny][nx] = shade(c, -2) if lit else INK
                    else:
                        self.px[ny][nx] = shade(under, -2) if under != INK else INK

    def dot(self, x, y, c):
        x, y = int(round(x)), int(round(y))
        if 0 <= x < SIZE and 0 <= y < SIZE:
            self.px[y][x] = c

    def line(self, points, c, only=None):
        """A one pixel line, on the figure only."""
        for a, b in zip(points, points[1:]):
            n = int(max(abs(b[0] - a[0]), abs(b[1] - a[1]))) + 1
            for i in range(n + 1):
                x = int(round(a[0] + (b[0] - a[0]) * i / n))
                y = int(round(a[1] + (b[1] - a[1]) * i / n))
                if (0 <= x < SIZE and 0 <= y < SIZE and self.px[y][x] != CLEAR
                        and (only is None or self.px[y][x] in only)):
                    self.px[y][x] = c


def add(a, b):
    return (a[0] + b[0], a[1] + b[1])


def mul(a, k):
    return (a[0] * k, a[1] * k)


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1])


def unit(a):
    n = math.hypot(*a) or 1
    return (a[0] / n, a[1] / n)


def perp(a):
    return (a[1], -a[0])


def bezier(p0, p1, p2, steps=10):
    return [add(add(mul(p0, (1 - t) ** 2), mul(p1, 2 * t * (1 - t))),
                mul(p2, t * t))
            for t in (i / steps for i in range(steps + 1))]


def stroke(points, w0, w1):
    """A tapering band along the points, as one polygon."""
    left, right = [], []
    n = len(points) - 1
    for i, p in enumerate(points):
        d = unit(sub(points[min(i + 1, n)], points[max(i - 1, 0)]))
        w = (w0 + (w1 - w0) * i / n) / 2
        left.append(add(p, mul(perp(d), w)))
        right.append(sub(p, mul(perp(d), w)))
    return left + right[::-1]


def elbow(shoulder, hand, upper, fore, bend):
    """Two bone reach: where the elbow goes."""
    d = sub(hand, shoulder)
    n = min(max(math.hypot(*d), 0.1), upper + fore - 0.1)
    along = (upper * upper - fore * fore + n * n) / (2 * n)
    out = math.sqrt(max(upper * upper - along * along, 0))
    u = unit(d)
    return add(add(shoulder, mul(u, along)), mul(perp(u), out * bend))


def tail(f, root, tip, sway, width, colour, light):
    """A ragged strip of robe that trails from the body, forked at the end."""
    d = sub(tip, root)
    n = perp(unit(d))
    mid = add(add(root, mul(d, 0.5)), mul(n, sway))
    end = add(tip, mul(n, -sway * 0.8))
    path = bezier(root, mid, end, 16)
    fork = add(add(path[11], mul(n, width * 0.55)), mul(unit(d), 4))
    f.paint([(colour, stroke(path[8:13] + [fork], width * 0.45, 0.6))])
    f.paint([(colour, stroke(path, width, 0.6)),
             (light, stroke(path[1:11], width * 0.34, 0.4))])
    f.line(path[3:13], shade(colour, -1), only=(colour, light))


ROBE_ROWS = (ROBE0, ROBE1, ROBE2, ROBE3, ROBE4)


def robe(f, c, lean, phase):
    """c is the middle of the chest."""
    def at(x, y):
        return (c[0] + x + lean * max(0, -y) / 20, c[1] + y)

    wave = lambda i, a: a * math.sin(phase + i * 1.3)
    # trailing strips, behind the body
    for i, (rx, ry, tx, ty, w) in enumerate((
            (10, -4, 35, -10, 11), (12, 6, 39, 12, 12), (8, 12, 32, 29, 13),
            (2, 14, 15, 39, 12), (-6, 14, -5, 39, 11), (-10, 10, -21, 31, 9))):
        tail(f, at(rx, ry), at(tx + wave(i, 2.5), ty + wave(i + 2, 3)),
             wave(i, 7), w, ROBE0 if i % 2 else ROBE1, ROBE1 if i % 2 else ROBE2)
    body = [at(-13, -10), at(-4, -15), at(10, -13), at(17, -4), at(16, 8),
            at(20 + wave(1, 2), 20), at(11, 17), at(9 + wave(2, 2), 31),
            at(5, 22), at(2 + wave(5, 2), 27), at(1, 20),
            at(-3 + wave(3, 2), 33), at(-6, 19),
            at(-14 + wave(4, 2), 26), at(-11, 10), at(-16, 1)]
    f.paint([
        (ROBE2, body),
        (ROBE1, [at(1, -6), at(18, -2), at(22, 34), at(5, 34), at(7, 8)]),
        (ROBE0, [at(9, 0), at(18, 2), at(21, 24), at(11, 30), at(12, 10)]),
    ])
    # folds that run down from the chest: a dark trough and a lit ridge
    for i, (x0, y0, x1, y1, w) in enumerate(((-7, -2, -12, 22, 4), (-1, 2, -3, 29, 5),
                                             (5, 4, 9, 27, 4), (10, -2, 17, 18, 3))):
        path = bezier(at(x0, y0), at(x0 + wave(i, 2.5), (y0 + y1) / 2),
                      at(x1 + wave(i + 1, 2), y1), 10)
        f.paint([(ROBE1, stroke(path, 0.8, w))], outline=False, volume=0)
        ridge = [add(p, (-w * 0.55 - 0.6, 0)) for p in path[1:9]]
        f.paint([(ROBE3, stroke(ridge, 0.6, 1.8))], outline=False, volume=0)
        f.line(path[2:], ROBE0, only=ROBE_ROWS)
    # a torn mantle over the shoulders and its bone clasp
    mantle = [at(-15, -8), at(-6, -15), at(8, -14), at(18, -6), at(16, 3),
              at(12, -2), at(9, 5 + wave(0, 1)), at(5, -3), at(1, 4 + wave(2, 1)),
              at(-3, -3), at(-8, 3 + wave(4, 1)), at(-10, -3), at(-14, 0)]
    f.paint([(ROBE2, mantle),
             (ROBE3, [at(-13, -8), at(-6, -13), at(3, -12), at(-4, -8), at(-12, -3)])])
    clasp = at(-3, -5)
    f.paint([(BONE2, [add(clasp, p) for p in ((-2.5, -2), (2.5, -2), (3, 1),
                                              (0, 3.5), (-3, 1))])])
    f.dot(clasp[0] - 1, clasp[1], INK)
    f.dot(clasp[0] + 1, clasp[1], INK)
    for k in range(1, 6):
        f.dot(clasp[0] + 2 + k * 2, clasp[1] + 1 + math.sin(k * 0.8) * 2 + k * 0.3,
              BONE1 if k & 1 else BONE2)


def hood(f, c, tilt, flare, phase):
    """c is the middle of the face."""
    a = math.radians(tilt)

    def at(x, y):
        return (c[0] + x * math.cos(a) - y * math.sin(a),
                c[1] + x * math.sin(a) + y * math.cos(a))

    tip = 1.5 * math.sin(phase)
    f.paint([
        (ROBE2, [at(-12, 7), at(-13, -4), at(-7, -13), at(3, -16), at(13, -11),
                 at(20, -4 + tip), at(30, -2 + tip), at(21, 0), at(17, 4),
                 at(14, 11), at(3, 15), at(-7, 14)]),
        (ROBE1, [at(6, -16), at(32, -4), at(16, 15), at(6, 15), at(11, 0)]),
        (ROBE0, [at(9, -2), at(16, 1), at(11, 12), at(7, 9)]),
        (ROBE3, [at(-11, -5), at(-6, -13), at(4, -15), at(10, -12), at(0, -11),
                 at(-7, -6), at(-9, 3)]),
    ])
    for path in (bezier(at(-6, -12), at(8, -13), at(18, -3 + tip)),
                 bezier(at(1, -10), at(10, -7), at(10, 6))):
        f.line(path, ROBE1, only=(ROBE2, ROBE3))
        f.line([add(p, (0, -1)) for p in path], ROBE3, only=(ROBE2,))
    # the hood's rolled edge and the dark inside it
    f.paint([(ROBE3, [at(-11, -1), at(-6, -10), at(3, -10), at(8, -2), at(6, 10),
                      at(-4, 13), at(-10, 8)])])
    f.paint([(INK, [at(-9, -1), at(-5, -8), at(2, -8), at(6, -1), at(4, 9),
                    at(-4, 11), at(-8, 7)])], outline=False, volume=0)
    # the skull
    f.paint([
        (BONE2, [at(-8, -3), at(-5, -6), at(0, -7), at(4, -3), at(4, 2),
                 at(2, 4), at(2, 6), at(-5, 6), at(-6, 3), at(-8, 2)]),
        (BONE3, [at(-7, -4), at(-4, -6), at(0, -6), at(1, -4), at(-3, -3), at(-7, -1)]),
        (BONE1, [at(2, -5), at(5, -2), at(4, 3), at(1, 4), at(2, 0)]),
    ], outline=False)
    f.paint([(BONE1, [at(-5, 6), at(2, 6), at(1, 9), at(-1, 10), at(-4, 9)])],
            volume=0)
    f.line([at(-5, 6), at(2, 6)], INK)
    for x in (-4, -2, 0):
        f.dot(*at(x, 7), BONE3)
        f.dot(*at(x + 1, 7), INK)
    f.line([at(-7, -2.5), at(-3, -2)], BONE0)
    f.line([at(0, -2), at(3, -3)], BONE0)
    for x in (-5, 1.5):
        f.paint([(INK, [at(x - 2.2, -2), at(x + 1.8, -2), at(x + 1.4, 1.8),
                        at(x - 1.4, 2.2)])], outline=False, volume=0)
        p = at(x - 0.3, 0)
        f.dot(*p, EYE)
        f.dot(p[0] + 1, p[1], WHITE if flare > 0.3 else EYE)
        if flare > 0.6:
            for dx, dy in ((-1, 0), (2, 0), (0, -1), (1, -1), (0, 1)):
                f.dot(p[0] + dx, p[1] + dy, EYE)
            for k in range(2, 2 + int(flare * 5)):
                f.dot(p[0] + 1 + k, p[1] - k * 0.45, EYE if k < 4 else GLOW)
    f.dot(*at(-2, 3), INK)
    f.dot(*at(-2.8, 3.8), INK)
    f.line([at(3, -6), at(2, -4), at(3, -2)], BONE0)


def scythe(f, grip, angle, glint):
    d = (math.cos(math.radians(angle)), math.sin(math.radians(angle)))
    n = perp(d)
    butt = add(grip, mul(d, -13))
    head = add(grip, mul(d, 43))
    shaft = bezier(butt, add(add(grip, mul(d, 12)), mul(n, -4)), head, 24)
    f.paint([(WOOD1, stroke(shaft, 5, 4.2))], volume=0)
    f.line([add(p, mul(n, -0.8)) for p in shaft], WOOD0, only=(WOOD1,))
    for i in (1, 3, 18, 20):  # leather bindings
        f.line([add(shaft[i], mul(n, -2)), add(shaft[i + 1], mul(n, 2))], INK)
    f.paint([(STEEL1, stroke([butt, add(butt, mul(d, -5))], 4, 0.6))])

    def at(along, across):
        return add(add(head, mul(d, along * 0.72)), mul(n, across * 0.72))

    back = bezier(at(4, -5), at(12, 15), at(-10, 39), 20)
    edge = bezier(at(-10, 39), at(1, 15), at(-6, 2), 20)
    ridge = bezier(at(-1, -2), at(6, 14), at(-10, 39), 20)
    f.paint([(STEEL1, back + edge[1:]),
             (STEEL0, back + ridge[::-1])], volume=0)
    f.line(back[2:18], STEEL1, only=(STEEL0,))
    f.line(edge[1:], WHITE, only=(STEEL1, STEEL0))
    f.line(ridge[2:17], WHITE, only=(STEEL0, STEEL1))
    for i in (13, 16):  # nicks in the edge
        f.dot(*edge[i], INK)
    for i, p in enumerate(ridge[3:10]):  # runes
        if i % 2 == 0:
            q = add(p, mul(unit(sub(edge[10], ridge[10])), 2.5))
            f.dot(*q, GLOW)
    # the socket, with horns and a jewel
    f.paint([(BONE1, [at(-7, -3), at(2, -6), at(9, -10), at(6, -3), at(5, 2),
                      at(0, 4), at(-8, 3)]),
             (BONE2, [at(-7, -2), at(1, -5), at(4, -3), at(-3, 0)])])
    jewel = at(-1, -1)
    f.dot(*jewel, GLOW)
    f.dot(jewel[0] + 1, jewel[1], GLOW)
    f.dot(jewel[0], jewel[1] - 1, WHITE)
    if glint is not None:
        p = edge[glint]
        for k in range(-3, 4):
            f.dot(p[0] + k, p[1], WHITE)
            f.dot(p[0], p[1] + k, WHITE)
        for dx, dy in ((-1, -1), (1, 1), (-1, 1), (1, -1)):
            f.dot(p[0] + dx, p[1] + dy, EYE)
    return d


def hanging(shoulder, hand):
    """The bend that puts the elbow lower, clear of the face."""
    return max((1, -1), key=lambda b: elbow(shoulder, hand, 17, 16, b)[1])


def wrist_side(shoulder, hand, d, bend):
    """Which side of the shaft the wrist is on: the one the forearm comes from."""
    joint = elbow(shoulder, hand, 17, 16, bend)
    n = perp(d)
    towards = sub(joint, hand)
    return n if towards[0] * n[0] + towards[1] * n[1] >= 0 else mul(n, -1)


def arm(f, shoulder, hand, d, bend, near, phase):
    joint = elbow(shoulder, hand, 17, 16, bend)
    wrist = add(hand, mul(wrist_side(shoulder, hand, d, bend), 6))
    # sleeve to past the elbow, then bare bone to the wrist
    cuff = add(joint, mul(sub(wrist, joint), 0.08))
    cloth = ROBE3 if near else ROBE2
    f.paint([(cloth, stroke([shoulder, joint, cuff], 7, 8)),
             (shade(cloth, 1),
              stroke([add(p, (-1.5, -2.2)) for p in (shoulder, joint, cuff)], 2.5, 2.5))])
    f.line([add(shoulder, (1, 2)), add(joint, (0.5, 1.5))], shade(cloth, -1))
    f.line([add(joint, (-3, -1)), add(joint, (1, 3))], shade(cloth, -1))
    # the ragged end of the sleeve hangs
    drop = add(joint, (2 + 2 * math.sin(phase), 9))
    f.paint([(cloth, [add(joint, (-3, 1)), add(joint, (3, -1)), drop,
                      add(joint, (-1 + math.sin(phase + 2), 6))])])
    # the two bones of the forearm
    n = perp(unit(sub(wrist, cuff)))
    for side, c in ((1.3, BONE2 if near else BONE1), (-1.3, BONE1 if near else BONE0)):
        f.paint([(c, stroke([add(cuff, mul(n, side)), add(wrist, mul(n, side * 0.8))],
                            3, 2.4))], volume=0)


# A skeletal hand closed round an upright shaft, drawn pixel by pixel: the
# thumb over the top, four fingers side by side across the shaft, and the palm
# and wrist to the right. K is ink; H, M, S are bone from light to shade.
HAND = (
    "....KKKK.....",
    "...KHHHMKK...",
    "..KKKKKHHMK..",
    ".KHHHHMKHMMK.",
    ".KMMMMSKHMMMK",
    ".KKKKKKKHMMSK",
    ".KHHHHMKHMMSK",
    ".KMMMMSKHMMSK",
    ".KKKKKKKMMMSK",
    ".KHHHHMKMMSK.",
    ".KMMMMSKMSSK.",
    ".KKKKKKKSSK..",
    "..KHHMSKSK...",
    "..KKKKKKK....",
)
HAND_SHAFT = 4.5  # where the middle of the shaft runs, across the drawing
HAND_MIDDLE = 7.0


def fist(f, hand, d, u):
    """The drawn hand, turned to lie along the shaft: d runs to the blade and u
    to the side the wrist is on."""
    colours = {"K": INK, "H": BONE3, "M": BONE2, "S": BONE1}
    for y in range(int(hand[1]) - 10, int(hand[1]) + 11):
        for x in range(int(hand[0]) - 10, int(hand[0]) + 11):
            if not (0 <= x < SIZE and 0 <= y < SIZE):
                continue
            hits = []
            for i in range(4):
                for j in range(4):
                    q = (x + (i + 0.5) / 4 - hand[0] - 0.5,
                         y + (j + 0.5) / 4 - hand[1] - 0.5)
                    tx = HAND_SHAFT + q[0] * u[0] + q[1] * u[1]
                    ty = HAND_MIDDLE - (q[0] * d[0] + q[1] * d[1])
                    if 0 <= tx < len(HAND[0]) and 0 <= ty < len(HAND):
                        c = HAND[int(ty)][int(tx)]
                        if c != ".":
                            hits.append(c)
            if len(hits) >= 8:
                f.px[y][x] = colours[max(sorted(set(hits)), key=hits.count)]


def smear(f, grip, a0, a1):
    """The arc the blade has just cut through."""
    if abs(a1 - a0) < 8:
        return
    steps = 24

    def arc(radius, t0=0.0):
        out = []
        for i in range(steps + 1):
            t = t0 + (1 - t0) * i / steps
            a = math.radians(a0 + (a1 - a0) * t)
            out.append(add(grip, mul((math.cos(a), math.sin(a)), radius(t))))
        return out

    for colour, start, inner, outer in (
            (GLOW, 0.0, 8, 12), (EYE, 0.3, 5, 11), (WHITE, 0.6, 2, 10)):
        width = lambda t: (t - start) / (1 - start)
        hi = arc(lambda t: 43 + outer * t * 0.6, start)
        lo = arc(lambda t: 43 + outer * t * 0.6 - (outer + inner) * width(t) ** 1.4, start)
        f.paint([(colour, hi + lo[::-1])], outline=False, volume=0)
    for k, radius in enumerate((26, 21, 50)):
        line = arc(lambda t: radius + 8 + 3 * t, 0.25 + 0.12 * k)
        for i in range(0, steps - 2, 2):
            x, y = line[i]
            if 0 <= x < SIZE and 0 <= y < SIZE and f.px[int(y)][int(x)] == CLEAR:
                f.dot(x, y, GLOW if i < steps // 2 else EYE)


def mist(f, c, phase):
    """Wisps that rise round the hem, drawn only where the figure isn't."""
    for i in range(14):
        t = (phase / (2 * math.pi) + i * 0.37) % 1
        x = c[0] - 26 + (i * 17) % 56 + 3 * math.sin(phase + i)
        y = c[1] + 38 - 30 * t
        for k in range(3 if t < 0.6 else 1):
            px, py = int(x + math.sin(t * 9 + k)), int(y + k)
            if 0 <= px < SIZE and 0 <= py < SIZE and f.px[py][px] == CLEAR:
                f.px[py][px] = GLOW if t < 0.5 else ROBE3


def draw(pose, phase):
    f = Frame()
    chest = (pose["x"], pose["y"])
    lean = pose["lean"]
    grip = (pose["gx"], pose["gy"])
    a = pose["angle"]
    d = (math.cos(math.radians(a)), math.sin(math.radians(a)))
    off = add(grip, mul(d, 20))
    near_shoulder = (chest[0] - 12 + lean * 0.5, chest[1] - 7)
    far_shoulder = (chest[0] + 10 + lean * 0.5, chest[1] - 9)
    behind = pose.get("behind", False)

    if pose.get("trail") is not None:
        smear(f, grip, pose["trail"], a)
    if behind:
        scythe(f, grip, a, pose.get("glint"))
    bend2 = hanging(far_shoulder, grip)
    bend = hanging(near_shoulder, off)
    side_far = wrist_side(far_shoulder, grip, d, bend2)
    side_near = wrist_side(near_shoulder, off, d, bend)
    robe(f, chest, lean, phase)
    hood(f, (chest[0] - 1 + lean, chest[1] - 17 + pose.get("nod", 0)),
         pose.get("tilt", -8), pose.get("eyes", 0), phase)
    if behind:
        arm(f, far_shoulder, grip, d, bend2, False, phase + 2)
        arm(f, near_shoulder, off, d, bend, True, phase)
    else:
        arm(f, far_shoulder, grip, d, bend2, False, phase + 2)
        arm(f, near_shoulder, off, d, bend, True, phase)
        scythe(f, grip, a, pose.get("glint"))
    if behind:
        # the head of the scythe is behind the hood, but the stretch of shaft
        # the hands hold is in front of the body
        shaft = stroke([add(grip, mul(d, -13)), add(off, mul(d, 7))], 4.6, 4.4)
        f.paint([(WOOD1, shaft)], volume=0, ink=True)
        for k in (7, 10, 13):  # leather bindings between the hands
            p = add(grip, mul(d, k))
            f.line([add(p, mul(perp(d), -2)), add(add(p, mul(d, 1.5)), mul(perp(d), 2))],
                   INK)
    # hands last: a grip has to be seen
    fist(f, grip, d, side_far)
    fist(f, off, d, side_near)
    mist(f, chest, phase)
    return f


# ---- the performance -------------------------------------------------------

REST = dict(x=56, y=56, lean=0, gx=42, gy=70, angle=-104, nod=0, tilt=-8, eyes=0)


def key(**changes):
    return dict(REST, **changes)


WINDUP = key(x=52, y=57, lean=4, gx=55, gy=70, angle=-64, tilt=8, eyes=0.5,
             behind=True)
FULL = key(x=50, y=59, lean=6, gx=60, gy=69, angle=-55, tilt=12, eyes=1.0,
           behind=True)
STRIKE = key(x=57, y=55, lean=-4, gx=48, gy=68, angle=-124, tilt=-10, eyes=0.8)
THROUGH = key(x=61, y=57, lean=-9, gx=55, gy=66, angle=-182, nod=1, tilt=-14,
              eyes=0.6)
SETTLE = key(x=62, y=58, lean=-10, gx=56, gy=66, angle=-191, nod=2, tilt=-16,
             eyes=0.3)


def ease(t):
    return t * t * (3 - 2 * t)


def tween(a, b, t):
    out = dict(a if t < 0.5 else b)
    for k in ("x", "y", "lean", "gx", "gy", "angle", "nod", "tilt", "eyes"):
        out[k] = a[k] + (b[k] - a[k]) * t
    return out


def performance():
    """(pose, cloth phase, ticks to hold) for every frame."""
    frames = []
    turn = 2 * math.pi
    # hovering: one full flap of the cloth, the body rising and falling
    for i in range(12):
        bob = math.sin(turn * i / 12)
        frames.append((key(y=56 + 2 * bob, gy=70 + 2.5 * bob,
                           angle=-104 + 3 * bob,
                           glint=(2 + i * 3) if i < 6 else None),
                       turn * i / 12, 2))
    # drawing back
    for i, t in enumerate((0.06, 0.16, 0.3, 0.46, 0.62, 0.77, 0.9, 1.0)):
        frames.append((tween(REST, WINDUP, ease(t)), 0.45 * i, 2))
    # the held beat before the blow, eyes alight
    for i, t in enumerate((0.3, 0.65, 0.9, 1.0, 0.92, 0.8)):
        frames.append((tween(WINDUP, FULL, t), 3.5 + 0.6 * i, 2))
    blow = len(frames)
    # the blow: each frame with the arc it cut
    for pose, trail, ticks in ((tween(FULL, STRIKE, 0.35), -40, 1),
                               (tween(FULL, STRIKE, 0.7), -42, 1),
                               (STRIKE, -50, 2),
                               (tween(STRIKE, THROUGH, 0.35), -68, 1),
                               (tween(STRIKE, THROUGH, 0.7), -90, 2),
                               (THROUGH, -125, 2),
                               (tween(THROUGH, SETTLE, 0.6), -165, 2),
                               (SETTLE, -186, 2)):
        frames.append((dict(pose, trail=trail), 7 + (len(frames) - blow) * 0.6, ticks))
    for i, t in enumerate((0.15, 0.4, 0.55, 0.6)):
        frames.append((tween(SETTLE, THROUGH, t), 1 + 0.55 * i, 3))
    # coming back to rest
    for i, t in enumerate((0.07, 0.17, 0.3, 0.45, 0.6, 0.74, 0.87, 0.96, 1.0)):
        frames.append((tween(THROUGH, REST, ease(t)), 3 + 0.55 * i, 2))
    return frames, blow


# ---- output ------------------------------------------------------------------

def tile_bytes(px):
    out = bytearray()
    for ty in range(len(px) // 8):
        for tx in range(len(px[0]) // 8):
            for y in range(8):
                row = px[ty * 8 + y][tx * 8:tx * 8 + 8]
                out += bytes(row[i] | row[i + 1] << 4 for i in range(0, 8, 2))
    return bytes(out)


def lz77(data):
    """The GBA BIOS format (type 0x10)."""
    out = bytearray((0x10, len(data) & 255, len(data) >> 8 & 255, len(data) >> 16))
    i = 0
    seen = {}
    while i < len(data):
        flags, block = 0, bytearray()
        for bit in range(8):
            if i >= len(data):
                break
            best, dist = 0, 0
            for j in reversed(seen.get(data[i:i + 3], [])):
                if i - j > 4096:
                    break
                n = 0
                while n < 18 and i + n < len(data) and data[j + n] == data[i + n]:
                    n += 1
                if n > best:
                    best, dist = n, i - j
                    if n == 18:
                        break
            step = best if best >= 3 else 1
            if best >= 3:
                flags |= 0x80 >> bit
                block += bytes(((best - 3) << 4 | (dist - 1) >> 8, (dist - 1) & 255))
            else:
                block.append(data[i])
            for k in range(i, i + step):
                seen.setdefault(data[k:k + 3], []).append(k)
            i += step
        out.append(flags)
        out += block
    out += bytes(-len(out) % 4)
    return bytes(out)


def picture(f, scale=1):
    im = Image.new("RGB", (SIZE, SIZE), (70, 60, 50))
    for y in range(SIZE):
        for x in range(SIZE):
            if f.px[y][x]:
                im.putpixel((x, y), PALETTE[f.px[y][x]])
    return im.resize((SIZE * scale, SIZE * scale), Image.NEAREST)


def slash():
    """A crescent cut, 32 pixels square, thin at the ends."""
    px = [[CLEAR] * 32 for _ in range(32)]
    for y in range(32):
        for x in range(32):
            # inside one circle and outside another, shifted towards the top right
            outer = math.hypot(x - 17.5, y - 14.5) - 16
            inner = math.hypot(x - 23.5, y - 8.5) - 17
            if outer <= 0 and inner > 0:
                depth = inner / max(inner - outer, 0.01)
                px[y][x] = (GLOW if depth < 0.25 or outer > -0.7 else
                            EYE if depth < 0.5 else WHITE)
    return px


def rgb555(c):
    return c[0] >> 3 | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def write(frames, blow):
    with open("src/mods/card_anim_reaper_frames.c", "w") as f:
        f.write('/* Generated by tools/mods/gen_reaper_frames.py. */\n'
                '#include "global.h"\n#include "card_anim_reaper_frames.h"\n\n')
        f.write("const u16 gReaperPalette[16] = {\n  %s\n};\n\n"
                % ", ".join("0x%04X" % rgb555(c) for c in PALETTE))
        total = 0
        for n, (frame, _) in enumerate(frames):
            data = lz77(tile_bytes(frame.px))
            total += len(data)
            f.write("static const u8 sFrame%d[] __attribute__((aligned(4))) = {\n" % n)
            for i in range(0, len(data), 16):
                f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
            f.write("};\n\n")
        data = tile_bytes(slash())
        f.write("static const u8 sSlash[] __attribute__((aligned(4))) = {\n")
        for i in range(0, len(data), 16):
            f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
        f.write("};\n\nconst struct CardAnimGfx gReaperSlash = {sSlash, 4, 4};\n\n")
        f.write("const struct ReaperFrame gReaperFrames[] = {\n")
        for n, (_, ticks) in enumerate(frames):
            f.write("  {sFrame%d, %d},\n" % (n, ticks))
        f.write("};\n")
    with open("src/mods/card_anim_reaper_frames.h", "w") as f:
        f.write("""/* Generated by tools/mods/gen_reaper_frames.py. */
#ifndef GUARD_CARD_ANIM_REAPER_FRAMES_H
#define GUARD_CARD_ANIM_REAPER_FRAMES_H

#include "card_anim.h"

/* %d x %d pixel frames, LZ77 compressed 4bpp tiles in row order. */
#define REAPER_FRAME_TILES %d
#define REAPER_FRAMES %d
/* the first frame of the blow, and the one whose cut lands */
#define REAPER_BLOW %d
#define REAPER_HIT %d

struct ReaperFrame {
  const u8 *tiles;
  u8 ticks;
};

extern const u16 gReaperPalette[16];
extern const struct ReaperFrame gReaperFrames[];
extern const struct CardAnimGfx gReaperSlash; /* 32x32, in the same colours */

#endif
""" % (SIZE, SIZE, SIZE // 8, len(frames), blow, blow + 5))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    script, blow = performance()
    frames = [(draw(pose, phase), ticks) for pose, phase, ticks in script]
    if "--sheet" in sys.argv:
        out = sys.argv[sys.argv.index("--sheet") + 1]
        sheet = Image.new("RGB", (6 * 290, (len(frames) + 5) // 6 * 290))
        for n, (f, _) in enumerate(frames):
            sheet.paste(picture(f, 3), (n % 6 * 290, n // 6 * 290))
            ImageDraw.Draw(sheet).text((n % 6 * 290 + 3, n // 6 * 290 + 3), str(n),
                                       fill=(255, 255, 0))
        sheet.save(out)
    write(frames, blow)


if __name__ == "__main__":
    main()
