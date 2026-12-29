"""Shared painting for the effects drawn in the reference video's style: looping
turbulence, fire and light as fields of heat, shaded figure parts, and the C
writer for card_anim_fx.h scenes."""
import math

import numpy as np
from PIL import Image

from figlib import SIZE, TAU, Palette  # noqa: F401
from fxrender import BIG, SS, Canvas  # noqa: F401
from gen_reaper_frames import lz77

YY, XX = (np.indices((BIG, BIG)) + 0.5) / SS
_GRIDS = [np.random.default_rng(s).random((64, 64)) for s in (3, 8, 21)]


def noise(scale, dx, dy, grid=0, xx=None, yy=None):
    """Smooth noise, -1 to 1, of blobs about scale pixels wide."""
    g = _GRIDS[grid]
    x = ((XX if xx is None else xx) + dx) / scale
    y = ((YY if yy is None else yy) + dy) / scale
    ix, iy = np.floor(x).astype(int), np.floor(y).astype(int)
    fx, fy = x - ix, y - iy
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b = g[iy % 64, ix % 64], g[iy % 64, (ix + 1) % 64]
    c, d = g[(iy + 1) % 64, ix % 64], g[(iy + 1) % 64, (ix + 1) % 64]
    return ((a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy) * 2 - 1


class Churn:
    """Turbulence carried round a small circle, so a full turn loops."""

    def __init__(self, phase, size=1.0, radius=3.0):
        dx, dy = radius * math.cos(phase), radius * math.sin(phase)
        self.coarse = noise(8 * size, dx, dy)
        self.fine = noise(3.4 * size, -dy, dx + 2 * dy, 1)


def colour(pal, name):
    return np.array(pal.colours[pal[name]], float)


def ramp(pal, names, value):
    """A field of values, 0 to 1, as the colours of these names."""
    stops = [colour(pal, n) for n in names]
    pos = np.linspace(0, 1, len(stops))
    value = np.clip(value, 0, 1)
    return np.stack([np.interp(value, pos, [s[i] for s in stops]) for i in range(3)], -1)


def paint(c, pal, names, heat, floor=0.12, soft=0.12, alpha=1.0):
    """Lays a field of heat: clear below floor, coloured by how hot."""
    a = np.clip((heat - floor) / soft, 0, 1) * alpha
    c.over(ramp(pal, names, (heat - floor) / (1 - floor)), a)


def tongue(points, w0, w1=0.0):
    """Heat round a line that thins from w0 to w1: 1 on it, 0 at the edge."""
    best = np.full((BIG, BIG), 1e9)
    n = len(points) - 1
    for i, (p, q) in enumerate(zip(points, points[1:])):
        dx, dy = q[0] - p[0], q[1] - p[1]
        k = dx * dx + dy * dy or 1
        t = np.clip(((XX - p[0]) * dx + (YY - p[1]) * dy) / k, 0, 1)
        d = np.hypot(XX - p[0] - t * dx, YY - p[1] - t * dy)
        w = np.maximum(w0 + (w1 - w0) * (i + t) / n, 0.3)
        best = np.minimum(best, d / w)
    return np.clip(1 - best, 0, 1)


def blob(x, y, rx, ry=None, tilt=0.0):
    ry = rx if ry is None else ry
    co, si = math.cos(tilt), math.sin(tilt)
    u = (XX - x) * co + (YY - y) * si
    v = (YY - y) * co - (XX - x) * si
    return np.clip(1 - np.hypot(u / rx, v / ry), 0, 1)


def glow(c, pal, name, x, y, rx, ry=None, strength=1.0):
    c.over(colour(pal, name), np.clip(blob(x, y, rx, ry) * 1.7, 0, 1) * strength)


def spline(points, n=8):
    """A smooth open line through the points."""
    pts = [points[0]] + list(points) + [points[-1]]
    out = []
    for i in range(1, len(pts) - 2):
        p0, p1, p2, p3 = pts[i - 1:i + 3]
        for s in range(n):
            t = s / n
            out.append(tuple(0.5 * (2 * p1[d] + (p2[d] - p0[d]) * t +
                                    (2 * p0[d] - 5 * p1[d] + 4 * p2[d] - p3[d]) * t * t +
                                    (3 * p1[d] - p0[d] - 3 * p2[d] + p3[d]) * t ** 3)
                             for d in (0, 1)))
    out.append(pts[-2])
    return out


def closed(points, n=8):
    """A smooth outline through the points."""
    out = []
    m = len(points)
    for i in range(m):
        p0, p1, p2, p3 = (points[(i + k - 1) % m] for k in range(4))
        for s in range(n):
            t = s / n
            out.append(tuple(0.5 * (2 * p1[d] + (p2[d] - p0[d]) * t +
                                    (2 * p0[d] - 5 * p1[d] + 4 * p2[d] - p3[d]) * t * t +
                                    (3 * p1[d] - p0[d] - 3 * p2[d] + p3[d]) * t ** 3)
                             for d in (0, 1)))
    return out


def part(c, pal, points, name, edge=1.2, smooth=True):
    """A shape with a dark rim round it, as the reference draws its figures."""
    pts = closed(points) if smooth else points
    c.streak(list(pts) + [pts[0]], 0.1, colour(pal, "ink"))
    cx = sum(p[0] for p in pts) / len(pts)
    cy = sum(p[1] for p in pts) / len(pts)
    grown = []
    for x, y in pts:
        d = math.hypot(x - cx, y - cy) or 1
        grown.append((x + (x - cx) / d * edge, y + (y - cy) / d * edge))
    c.poly(grown, colour(pal, "ink"))
    c.poly(pts, colour(pal, name))


def limb(c, pal, points, widths, name, light=None, edge=1.1):
    """A jointed shape, each piece tapering from one width to the next, with a
    lit line down it."""
    for grow, col in ((edge, "ink"), (0, name)):
        for (p, q), (w0, w1) in zip(zip(points, points[1:]), zip(widths, widths[1:])):
            d = (q[0] - p[0], q[1] - p[1])
            k = math.hypot(*d) or 1
            n = (-d[1] / k, d[0] / k)
            a, b = w0 / 2 + grow, w1 / 2 + grow
            c.poly([(p[0] + n[0] * a, p[1] + n[1] * a), (q[0] + n[0] * b, q[1] + n[1] * b),
                    (q[0] - n[0] * b, q[1] - n[1] * b), (p[0] - n[0] * a, p[1] - n[1] * a)],
                   colour(pal, col))
        for p, w in zip(points, widths):
            r = w / 2 + grow
            c.poly([(p[0] + math.cos(i * TAU / 12) * r, p[1] + math.sin(i * TAU / 12) * r)
                    for i in range(12)], colour(pal, col))
    if light:
        c.streak(spline([(x - 0.8, y - 0.8) for x, y in points], 4), min(widths) * 0.55 + 0.5,
                 colour(pal, light))


def poly(c, pal, points, name, alpha=1.0):
    c.poly(points, colour(pal, name), alpha)


def line(c, pal, points, width, name, alpha=1.0):
    c.streak(points, width, colour(pal, name), alpha)


def oval(x, y, rx, ry, n=24):
    return [(x + math.cos(i * TAU / n) * rx, y + math.sin(i * TAU / n) * ry) for i in range(n)]


def rgb555(c):
    return c[0] >> 3 | (c[1] >> 3) << 5 | (c[2] >> 3) << 10


def small(canvas, pal, size, cover=0.4):
    """A stamp of size pixels square, painted in the middle of a canvas at
    96 / size the scale."""
    f = canvas.frame(pal, cover)
    im = Image.fromarray(f.px, "L").resize((size, size), Image.NEAREST)
    return np.array(im)


def stamp(pal, size, paint_fn, cover=0.4):
    """paint_fn draws on a canvas in 0..96 coordinates; the result is shrunk to
    size pixels (averaging, so it stays soft)."""
    c = Canvas()
    paint_fn(c)
    a = c.a.reshape(size, BIG // size, size, BIG // size)
    rgb = (c.rgb * c.a[..., None]).reshape(size, BIG // size, size, BIG // size, 3)
    total = a.sum((1, 3))
    mean = rgb.sum((1, 3)) / np.maximum(total, 1e-6)[..., None]
    alpha = total / (BIG // size) ** 2
    mean = mean * np.clip(alpha * 1.25, 0, 1)[..., None]
    colours = np.array(pal.colours[1:], float)
    weight = np.array([0.30, 0.59, 0.11])
    near = (((mean[..., None, :] - colours) ** 2) * weight).sum(-1).argmin(-1)
    return np.where(alpha >= cover, near + 1, 0).astype(np.uint8)


def tiles(px):
    """4bpp tiles in row order."""
    h, w = px.shape
    out = bytearray()
    for ty in range(0, h, 8):
        for tx in range(0, w, 8):
            for y in range(8):
                for x in range(0, 8, 2):
                    out.append(int(px[ty + y, tx + x]) | int(px[ty + y, tx + x + 1]) << 4)
    return bytes(out)


def _array(f, name, data):
    f.write("static const u8 %s[] __attribute__((aligned(4))) = {\n" % name)
    for i in range(0, len(data), 16):
        f.write("  %s,\n" % ", ".join("0x%02X" % b for b in data[i:i + 16]))
    f.write("};\n\n")


def write(group, tool, scenes, stamps, stamp_pal=None):
    """scenes: {Name: (palette, [Frame])}; stamps: {Name: (size, [pixels])},
    in the palette of the scene named by stamp_palette."""
    total = 0
    src = "src/mods/card_anim_%s_frames" % group
    externs = []
    with open(src + ".c", "w") as f:
        f.write('/* Generated by tools/mods/%s. */\n#include "global.h"\n'
                '#include "card_anim_%s_frames.h"\n\n' % (tool, group))
        for name, (pal, frames) in scenes.items():
            for n, frame in enumerate(frames):
                data = lz77(frame.tiles())
                total += len(data)
                _array(f, "s%s%d" % (name, n), data)
            f.write("static const u16 s%sPalette[16] = {%s};\n"
                    % (name, ", ".join("0x%04X" % rgb555(c) for c in pal.colours)))
            f.write("static const u8 *const s%sFrames[] = {%s};\n"
                    % (name, ", ".join("s%s%d" % (name, n) for n in range(len(frames)))))
            f.write("const struct FxScene gFx%s = {s%sPalette, s%sFrames, %d};\n\n"
                    % (name, name, name, len(frames)))
            externs.append("extern const struct FxScene gFx%s;" % name)
        for name, (size, pics) in stamps.items():
            data = b"".join(tiles(p) for p in pics)
            total += len(data)
            _array(f, "s%sTiles" % name, data)
            f.write("const struct CardAnimGfx gFx%s = {s%sTiles, %d, %d};\n\n"
                    % (name, name, size // 8, size // 8 * len(pics)))
            externs.append("extern const struct CardAnimGfx gFx%s;" % name)
        if stamp_pal:
            title = group.title()
            f.write("const u16 gFx%sStampPalette[16] = {%s};\n"
                    % (title, ", ".join("0x%04X" % rgb555(c) for c in stamp_pal.colours)))
            externs.append("extern const u16 gFx%sStampPalette[16];" % title)
    with open(src + ".h", "w") as f:
        guard = "GUARD_CARD_ANIM_%s_FRAMES_H" % group.upper()
        f.write('/* Generated by tools/mods/%s. */\n#ifndef %s\n#define %s\n\n'
                '#include "card_anim_fx.h"\n\n%s\n\n#endif\n'
                % (tool, guard, guard, "\n".join(externs)))
    print(group, total, "bytes")


def preview(scenes, stamps, stamp_pal, path):
    """A sheet of every frame over the dimmed board's colour."""
    rows = list(scenes.items())
    cols = max(len(v[1]) for _, v in rows)
    extra = 1 if stamps else 0
    sheet = Image.new("RGB", (cols * 194, (len(rows) + extra) * 194), (10, 26, 38))

    def put(px, pal, at, scale):
        rgb = np.array(pal.colours, np.uint8)[px]
        rgb[px == 0] = (10, 26, 38)
        im = Image.fromarray(rgb)
        sheet.paste(im.resize((im.width * scale, im.height * scale), Image.NEAREST), at)

    for row, (_, (pal, frames)) in enumerate(rows):
        for col, f in enumerate(frames):
            put(f.px, pal, (col * 194, row * 194), 2)
    x = 0
    for size, pics in (stamps or {}).values():
        for p in pics:
            put(p, stamp_pal, (x, len(rows) * 194), 4)
            x += size * 4 + 4
    sheet.save(path)
