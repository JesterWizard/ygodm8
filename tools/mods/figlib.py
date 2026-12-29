"""A small pixel painter for the drawn card figures: 96 pixel square frames in
15 colours, with volume shading and coloured outlines."""
import math

import numpy as np
from PIL import Image, ImageDraw

SIZE = 96
SS = 4  # shapes are drawn this many times larger, then sampled down
TAU = 2 * math.pi


class Palette:
    """Ramps of colours from dark to light. Index 0 is clear and 1 is ink."""

    def __init__(self, **ramps):
        self.colours = [(255, 0, 255), (12, 8, 16)]
        self.ramps = {}
        for name, ramp in ramps.items():
            first = len(self.colours)
            self.colours += ramp
            self.ramps[name] = list(range(first, len(self.colours)))
        assert len(self.colours) <= 16, "too many colours"
        self.colours += [(0, 0, 0)] * (16 - len(self.colours))
        self.tables = {}
        for steps in range(-4, 5):
            table = np.arange(16, dtype=np.uint8)
            for ramp in self.ramps.values():
                for i, c in enumerate(ramp):
                    table[c] = ramp[min(max(i + steps, 0), len(ramp) - 1)]
            self.tables[steps] = table

    def __getitem__(self, key):
        """'name3' is the fourth colour of the ramp name; 'ink' is ink."""
        if key == "ink":
            return 1
        name, level = key.rstrip("0123456789"), key[len(key.rstrip("0123456789")):]
        ramp = self.ramps[name]
        return ramp[min(int(level or 0), len(ramp) - 1)]


def add(a, b):
    return (a[0] + b[0], a[1] + b[1])


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1])


def mul(a, k):
    return (a[0] * k, a[1] * k)


def mix(a, b, t):
    return (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t)


def lerp(a, b, t):
    return a + (b - a) * t


def unit(a):
    n = math.hypot(*a) or 1
    return (a[0] / n, a[1] / n)


def side(a):
    return (a[1], -a[0])


def polar(c, degrees, r):
    a = math.radians(degrees)
    return (c[0] + math.cos(a) * r, c[1] + math.sin(a) * r)


def rot(points, pivot, degrees):
    a = math.radians(degrees)
    c, s = math.cos(a), math.sin(a)
    return [(pivot[0] + (x - pivot[0]) * c - (y - pivot[1]) * s,
             pivot[1] + (x - pivot[0]) * s + (y - pivot[1]) * c)
            for x, y in points]


def mv(points, dx, dy):
    return [(x + dx, y + dy) for x, y in points]


def flip(points, axis=48):
    return [(2 * axis - x, y) for x, y in points]


def ell(cx, cy, rx, ry, tilt=0, n=28):
    pts = [(cx + math.cos(TAU * i / n) * rx, cy + math.sin(TAU * i / n) * ry)
           for i in range(n)]
    return rot(pts, (cx, cy), tilt) if tilt else pts


def bez(p0, p1, p2, steps=12):
    return [add(add(mul(p0, (1 - t) ** 2), mul(p1, 2 * t * (1 - t))),
                mul(p2, t * t))
            for t in (i / steps for i in range(steps + 1))]


def smooth(points, steps=5):
    """A closed curve through the points."""
    out = []
    n = len(points)
    for i in range(n):
        p0, p1, p2, p3 = (points[(i + k - 1) % n] for k in range(4))
        for s in range(steps):
            t = s / steps
            out.append(tuple(
                0.5 * (2 * p1[k] + (p2[k] - p0[k]) * t
                       + (2 * p0[k] - 5 * p1[k] + 4 * p2[k] - p3[k]) * t * t
                       + (3 * p1[k] - p0[k] - 3 * p2[k] + p3[k]) * t ** 3)
                for k in (0, 1)))
    return out


def band(points, w0, w1):
    """A tapering band along the points."""
    left, right = [], []
    n = len(points) - 1
    for i, p in enumerate(points):
        d = unit(sub(points[min(i + 1, n)], points[max(i - 1, 0)]))
        w = (w0 + (w1 - w0) * i / n) / 2
        left.append(add(p, mul(side(d), w)))
        right.append(sub(p, mul(side(d), w)))
    return left + right[::-1]


def flame(base, tip, width, wave):
    """A tongue of fire from base to tip that wavers with wave (radians)."""
    d = sub(tip, base)
    n = side(unit(d))
    left, right = [], []
    for i in range(11):
        t = i / 10
        sway = math.sin(wave + t * 5) * width * 0.35 * t * (1 - t * 0.3)
        w = width / 2 * math.sin(math.pi * (0.22 + 0.78 * t)) if t < 1 else 0
        p = add(add(base, mul(d, t)), mul(n, sway))
        left.append(add(p, mul(n, w)))
        right.append(sub(p, mul(n, w)))
    return left + right[::-1]


def star(c, outer, inner, points, turn=0):
    return [polar(c, turn + i * 180 / points, outer if i % 2 == 0 else inner)
            for i in range(points * 2)]


class Frame:
    def __init__(self, palette):
        self.pal = palette
        self.px = np.zeros((SIZE, SIZE), np.uint8)

    def part(self, colour, shape, *details, vol=1, line=True):
        """Paints one part. details are (colour, polygon) drawn over it and
        clipped to it. Light falls from the upper left."""
        big = SIZE * SS
        mask = Image.new("L", (big, big), 0)
        ImageDraw.Draw(mask).polygon([(x * SS, y * SS) for x, y in shape], fill=1)
        col = Image.new("L", (big, big), self.pal[colour])
        d = ImageDraw.Draw(col)
        for c, poly in details:
            d.polygon([(x * SS, y * SS) for x, y in poly], fill=self.pal[c])
        cover = np.asarray(mask).reshape(SIZE, SS, SIZE, SS).sum((1, 3))
        solid = cover >= SS * SS * 0.45
        if not solid.any():
            return
        col = np.asarray(col)
        c = col[SS // 2::SS, SS // 2::SS].copy()
        inside = np.pad(solid, 4)

        def at(dy, dx):
            return inside[4 + dy:4 + dy + SIZE, 4 + dx:4 + dx + SIZE]

        if vol:
            lit = solid & (~at(-1, -1) | ~at(-1, 0))
            dark = solid & ~lit & (~at(1, 1) | ~at(1, 2))
            yy, xx = np.indices(c.shape)
            soft = solid & ~lit & ~dark & ~at(2, 3) & ((xx + yy) % 2 == 1)
            c[lit] = self.pal.tables[vol][c[lit]]
            c[dark | soft] = self.pal.tables[-vol][c[dark | soft]]
        under = self.px.copy()
        self.px[solid] = c[solid]
        if not line:
            return
        own = np.pad(c * solid, 1)
        ring = np.zeros_like(solid)
        value = np.zeros_like(c)
        lit_side = np.zeros_like(solid)
        for dy, dx in ((0, 1), (1, 0), (0, -1), (-1, 0)):
            near = np.pad(solid, 1)[1 + dy:1 + dy + SIZE, 1 + dx:1 + dx + SIZE]
            hit = near & ~solid
            ring |= hit
            value[hit] = own[1 + dy:1 + dy + SIZE, 1 + dx:1 + dx + SIZE][hit]
            if dy > 0 or dx > 0:
                lit_side |= hit
        empty = ring & (under == 0)
        self.px[empty] = 1
        rim = empty & lit_side
        self.px[rim] = self.pal.tables[-3][value[rim]]
        over = ring & (under != 0)
        self.px[over] = self.pal.tables[-2][under[over]]

    # ---- the shared hand painted style -------------------------------------
    # One light, from the upper left, for every solid; flat clusters of tone,
    # never dither; ink round the outside; each solid casts a shadow on what
    # lies under it; texture is tapered brush strokes.

    def form(self, colour, shape, *details, bevel=5, cast=2, line=True):
        """A rounded solid. colour is the middle tone of its ramp: the light
        picks two tones either side of it. details are flat colours laid on
        first and lit with it."""
        solid = self.inside(shape)
        if not solid.any():
            return
        flat = Image.new("L", (SIZE, SIZE), self.pal[colour])
        d = ImageDraw.Draw(flat)
        for c, poly in details:
            d.polygon(poly, fill=self.pal[c])
        c = np.asarray(flat).copy()
        # how deep in from the edge each pixel is gives a rounded height
        depth = np.zeros((SIZE, SIZE))
        left = solid.copy()
        while left.any() and depth.max() < bevel:
            depth += left
            pad = np.pad(left, 1)
            left = (left & pad[:-2, 1:-1] & pad[2:, 1:-1]
                    & pad[1:-1, :-2] & pad[1:-1, 2:])
        height = bevel * np.sqrt(np.clip(1 - (1 - depth / bevel) ** 2, 0, 1))
        pad = np.pad(height, 1, mode="edge")
        height = (pad[1:-1, 1:-1] * 2 + pad[:-2, 1:-1] + pad[2:, 1:-1]
                  + pad[1:-1, :-2] + pad[1:-1, 2:]) / 6
        gy, gx = np.gradient(height)
        normal = np.sqrt(gx * gx + gy * gy + 1)
        light = (0.55 * gx + 0.70 * gy + 0.60) / normal / 1.0712
        step = np.select([light < 0.12, light < 0.38, light < 0.74, light < 0.92],
                         [-2, -1, 0, 1], 2)
        out = c.copy()
        for k in (-2, -1, 1, 2):
            out[step == k] = self.pal.tables[k][c[step == k]]
        if cast:
            shadow = np.zeros_like(solid)
            shadow[cast:, cast:] = solid[:-cast, :-cast]
            shadow &= ~solid & (self.px > 1)
            self.px[shadow] = self.pal.tables[-2][self.px[shadow]]
        self.px[solid] = out[solid]
        if line:
            pad = np.pad(solid, 1)
            ring = (pad[:-2, 1:-1] | pad[2:, 1:-1] | pad[1:-1, :-2]
                    | pad[1:-1, 2:]) & ~solid
            self.px[ring] = 1

    def stroke(self, points, colour, width, on=True):
        """A brush stroke that swells from nothing and tapers away; with on,
        only over what is already painted."""
        n = len(points) - 1
        left, right = [], []
        for i, p in enumerate(points):
            d = unit(sub(points[min(i + 1, n)], points[max(i - 1, 0)]))
            w = width / 2 * math.sin(math.pi * (0.06 + 0.88 * i / n))
            left.append(add(p, mul(side(d), w)))
            right.append(sub(p, mul(side(d), w)))
        hit = self.inside(left + right[::-1])
        if on:
            hit &= self.px > 1
        self.px[hit] = self.pal[colour]

    def flat(self, colour, shape, line=False):
        self.part(colour, shape, vol=0, line=line)

    def glow(self, colour, shape):
        """Light behind the figure: fills only what is still clear, dithered."""
        big = Image.new("L", (SIZE, SIZE), 0)
        ImageDraw.Draw(big).polygon(shape, fill=1)
        yy, xx = np.indices((SIZE, SIZE))
        hit = (np.asarray(big) == 1) & (self.px == 0) & ((xx + yy) % 2 == 0)
        self.px[hit] = self.pal[colour]

    def inside(self, shape):
        mask = Image.new("L", (SIZE, SIZE), 0)
        ImageDraw.Draw(mask).polygon(shape, fill=1)
        return np.asarray(mask) == 1

    def soft(self, colour, shape, over):
        """Dithers colour into the pixels of the colour over that lie in shape,
        for a soft edge between two shades."""
        yy, xx = np.indices((SIZE, SIZE))
        hit = self.inside(shape) & (self.px == self.pal[over]) & ((xx + yy) % 2 == 0)
        self.px[hit] = self.pal[colour]

    def grain(self, colour, over, shape, n, angle, length, seed=1):
        """Short strokes scattered over the pixels of the colour over that lie
        in shape: the brushwork of cloud, flame, water and stone. The same seed
        gives the same strokes every frame."""
        where = self.inside(shape) & (self.px == self.pal[over])
        xs, ys = zip(*shape)
        lo, hi = (min(xs), min(ys)), (max(xs), max(ys))
        rng = np.random.default_rng(seed)
        dx, dy = polar((0, 0), angle, 1)
        for x, y, k in rng.random((n, 3)):
            x, y = lo[0] + x * (hi[0] - lo[0]), lo[1] + y * (hi[1] - lo[1])
            for i in range(int(length * (0.6 + 0.8 * k)) + 1):
                px, py = int(round(x + dx * i)), int(round(y + dy * i))
                if 0 <= px < SIZE and 0 <= py < SIZE and where[py, px]:
                    self.px[py, px] = self.pal[colour]

    def dot(self, x, y, colour):
        x, y = int(round(x)), int(round(y))
        if 0 <= x < SIZE and 0 <= y < SIZE:
            self.px[y, x] = self.pal[colour]

    def line(self, points, colour, on=True):
        """One pixel wide; with on, only where the figure already is."""
        c = self.pal[colour]
        for a, b in zip(points, points[1:]):
            n = int(max(abs(b[0] - a[0]), abs(b[1] - a[1]))) + 1
            for i in range(n + 1):
                x = int(round(a[0] + (b[0] - a[0]) * i / n))
                y = int(round(a[1] + (b[1] - a[1]) * i / n))
                if 0 <= x < SIZE and 0 <= y < SIZE and (self.px[y, x] or not on):
                    self.px[y, x] = c

    def twinkle(self, p, colour, r=3):
        for k in range(-r, r + 1):
            self.dot(p[0] + k, p[1], colour)
            self.dot(p[0], p[1] + k, colour)

    def image(self):
        rgb = np.array(self.pal.colours, np.uint8)[self.px]
        rgb[self.px == 0] = (70, 60, 50)
        return Image.fromarray(rgb, "RGB")

    def tiles(self):
        t = self.px.reshape(SIZE // 8, 8, SIZE // 8, 8).transpose(0, 2, 1, 3)
        t = t.reshape(-1, 2)
        return (t[:, 0] | t[:, 1] << 4).astype(np.uint8).tobytes()


ART = SIZE / 80  # the card art is 80 pixels square


def A(*v):
    """Points traced on the card art, x1, y1, x2, y2, ..."""
    return [(v[i] * ART, v[i + 1] * ART) for i in range(0, len(v), 2)]


def E(x, y, rx, ry, tilt=0):
    """An ellipse in art coordinates."""
    return ell(x * ART, y * ART, rx * ART, ry * ART, tilt)


def S(*v):
    """A smooth closed shape through points on the art."""
    return smooth(A(*v))


def C(a, m, b, w0, w1):
    """A tapering curve on the art, widths in art pixels."""
    return band(bez(*A(*a, *m, *b), steps=14), w0 * ART, w1 * ART)


def Q(*v):
    """A curve through three points on the art, for lines."""
    return bez(*A(*v), steps=14)


def Z(w0, w1, *v):
    """A jagged band along points on the art: lightning, rays."""
    return band(A(*v), w0 * ART, w1 * ART)
