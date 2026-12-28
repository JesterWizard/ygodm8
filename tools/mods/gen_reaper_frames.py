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
SS = 4  # drawn this many times larger, then sampled down

PALETTE = [
    (255, 0, 255), (16, 8, 18), (40, 22, 46), (68, 38, 70), (102, 62, 98),
    (150, 104, 140), (112, 92, 72), (178, 156, 118), (232, 218, 176),
    (62, 30, 16), (128, 70, 32), (92, 106, 132), (164, 184, 204),
    (244, 250, 255), (96, 236, 255), (184, 128, 255),
]
(CLEAR, INK, ROBE0, ROBE1, ROBE2, ROBE3, BONE0, BONE1, BONE2, WOOD0, WOOD1,
 STEEL0, STEEL1, WHITE, EYE, GLOW) = range(16)


class Frame:
    def __init__(self):
        self.px = [[CLEAR] * SIZE for _ in range(SIZE)]

    def paint(self, shapes, outline=INK):
        """One part: shapes are (colour, polygon) drawn in order; all but the
        first are clipped to the first. The part gets a one pixel outline."""
        big = SIZE * SS
        base = Image.new("L", (big, big), 0)
        ImageDraw.Draw(base).polygon([(x * SS, y * SS) for x, y in shapes[0][1]],
                                     fill=255)
        colour = Image.new("L", (big, big), shapes[0][0])
        d = ImageDraw.Draw(colour)
        for c, poly in shapes[1:]:
            d.polygon([(x * SS, y * SS) for x, y in poly], fill=c)
        solid = set()
        mask, col = base.load(), colour.load()
        for y in range(SIZE):
            for x in range(SIZE):
                hits = [col[x * SS + i, y * SS + j]
                        for i in range(SS) for j in range(SS)
                        if mask[x * SS + i, y * SS + j]]
                if len(hits) >= SS * SS * 0.45:
                    solid.add((x, y))
                    self.px[y][x] = max(set(hits), key=hits.count)
        if outline is not None:
            for x, y in solid:
                for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= nx < SIZE and 0 <= ny < SIZE and (nx, ny) not in solid:
                        self.px[ny][nx] = outline

    def dot(self, x, y, c):
        x, y = int(round(x)), int(round(y))
        if 0 <= x < SIZE and 0 <= y < SIZE:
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
    """A ragged strip of robe that trails from the body."""
    d = sub(tip, root)
    n = perp(unit(d))
    mid = add(add(root, mul(d, 0.5)), mul(n, sway))
    end = add(tip, mul(n, -sway * 0.8))
    path = bezier(root, mid, end)
    f.paint([(colour, stroke(path, width, 0.6)),
             (light, stroke(path[1:8], width * 0.3, 0.4))])


def robe(f, c, lean, phase):
    """c is the middle of the chest."""
    def at(x, y):
        return (c[0] + x + lean * max(0, -y) / 20, c[1] + y)

    wave = lambda i, a: a * math.sin(phase + i * 1.3)
    # trailing strips, behind the body
    for i, (rx, ry, tx, ty, w) in enumerate((
            (10, -4, 34, -8, 11), (12, 6, 38, 14, 12), (8, 12, 30, 30, 13),
            (2, 14, 14, 40, 12), (-6, 14, -6, 40, 11), (-10, 10, -20, 32, 9))):
        tail(f, at(rx, ry), at(tx + wave(i, 2), ty + wave(i + 2, 2.5)),
             wave(i, 6), w, ROBE0 if i % 2 else ROBE1, ROBE1 if i % 2 else ROBE2)
    body = [at(-13, -10), at(-4, -15), at(10, -13), at(17, -4), at(16, 8),
            at(20 + wave(1, 2), 20), at(11, 17), at(9 + wave(2, 2), 30),
            at(3, 20), at(-2 + wave(3, 2), 32), at(-6, 19),
            at(-14 + wave(4, 2), 25), at(-11, 10), at(-16, 1)]
    f.paint([
        (ROBE1, body),
        (ROBE0, [at(2, -6), at(18, -2), at(22, 34), at(4, 34), at(7, 8)]),
        (ROBE0, [at(-8, 6), at(-4, 14), at(-8, 30), at(-12, 24)]),
        (ROBE2, [at(-13, -10), at(-4, -14), at(-7, -2), at(-9, 16), at(-13, 3)]),
        (ROBE2, [at(0, 4), at(4, 8), at(0, 26), at(-2, 12)]),
        (ROBE3, [at(-13, -9), at(-6, -13), at(-11, -3), at(-13, 2)]),
    ])


def hood(f, c, tilt, flare, phase):
    """c is the middle of the face."""
    a = math.radians(tilt)

    def at(x, y):
        return (c[0] + x * math.cos(a) - y * math.sin(a),
                c[1] + x * math.sin(a) + y * math.cos(a))

    tip = 1.5 * math.sin(phase)
    f.paint([
        (ROBE1, [at(-12, 6), at(-12, -5), at(-6, -13), at(4, -15), at(13, -10),
                 at(20, -3 + tip), at(29, -1 + tip), at(17, 3), at(14, 11),
                 at(3, 14), at(-7, 13)]),
        (ROBE0, [at(6, -16), at(30, -4), at(16, 14), at(6, 14), at(11, 0)]),
        (ROBE2, [at(-11, -5), at(-6, -12), at(4, -14), at(10, -11), at(0, -10),
                 at(-7, -5), at(-9, 3)]),
        (ROBE3, [at(-9, -6), at(-5, -11), at(2, -13), at(-4, -8), at(-8, -2)]),
    ])
    # the dark inside the hood, and a skull in it
    f.paint([(INK, [at(-10, -1), at(-5, -8), at(3, -8), at(7, -1), at(5, 9),
                    at(-4, 11), at(-9, 7)])], outline=ROBE2)
    f.paint([
        (BONE1, [at(-8, -2), at(-5, -6), at(1, -6), at(4, -2), at(3, 3),
                 at(0, 4), at(0, 8), at(-5, 8), at(-5, 4), at(-8, 3)]),
        (BONE2, [at(-7, -3), at(-4, -5), at(0, -5), at(-2, -2), at(-7, 0)]),
        (BONE0, [at(1, -5), at(5, -2), at(4, 4), at(0, 5), at(1, 9), at(-2, 9)]),
    ])
    for x in (-5, 1):
        f.paint([(INK, [at(x - 2.2, -2), at(x + 1.8, -2), at(x + 1.2, 2),
                        at(x - 1.6, 2)])], outline=None)
        p = at(x - 0.3, 0)
        f.dot(*p, EYE)
        f.dot(p[0] + 1, p[1], WHITE if flare > 0.3 else EYE)
        if flare > 0.6:
            for dx, dy in ((-1, 0), (2, 0), (0, -1), (1, -1), (0, 1)):
                f.dot(p[0] + dx, p[1] + dy, EYE)
            for k in range(2, 2 + int(flare * 4)):
                f.dot(p[0] + 1 + k, p[1] - k * 0.5, EYE if k < 4 else GLOW)
    f.dot(*at(-2.5, 3), INK)
    for x in (-4, -2):
        f.dot(*at(x, 6), INK)


def scythe(f, grip, angle, glint):
    d = (math.cos(math.radians(angle)), math.sin(math.radians(angle)))
    n = perp(d)
    butt = add(grip, mul(d, -17))
    head = add(grip, mul(d, 33))
    shaft = bezier(butt, add(add(grip, mul(d, 12)), mul(n, -4)), head, 14)
    f.paint([(WOOD0, stroke(shaft, 5, 4.2)),
             (WOOD1, stroke([add(p, mul(n, 0.9)) for p in shaft], 2, 1.6))])
    # the blade leads the swing
    def at(along, across):
        return add(add(head, mul(d, along * 0.8)), mul(n, across * 0.8))

    back = bezier(at(3, -5), at(11, 14), at(-10, 38))
    edge = bezier(at(-10, 38), at(1, 15), at(-6, 2))
    f.paint([(STEEL1, back + edge[1:]),
             (STEEL0, back[:-1] + bezier(at(-7, 34), at(5, 14), at(-1, -2))[::1][::-1]),
             (WHITE, stroke(edge, 0.5, 2.2))])
    f.paint([(ROBE3, [at(-6, -3), at(3, -5), at(5, 1), at(0, 4), at(-7, 3)])])
    if glint is not None:
        p = bezier(at(-10, 38), at(1, 15), at(-6, 2), 20)[glint]
        for k in range(-3, 4):
            f.dot(p[0] + k, p[1], WHITE)
            f.dot(p[0], p[1] + k, WHITE)
    return d


def arm(f, shoulder, hand, bend, near, phase):
    joint = elbow(shoulder, hand, 17, 16, bend)
    # sleeve to past the elbow, then bare bone to the hand
    cuff = add(joint, mul(sub(hand, joint), 0.35))
    f.paint([(ROBE1 if near else ROBE0,
              stroke([shoulder, joint, cuff], 9, 11)),
             (ROBE2 if near else ROBE1,
              stroke([add(p, (-1.5, -2)) for p in (shoulder, joint, cuff)], 3, 3))])
    # the ragged end of the sleeve hangs
    drop = add(cuff, (4 + 2 * math.sin(phase), 11))
    f.paint([(ROBE1 if near else ROBE0,
              [add(cuff, (-4, 1)), add(cuff, (5, -1)), drop,
               add(cuff, (0, 5)), add(cuff, (-3, 9))])])
    f.paint([(BONE1 if near else BONE0, stroke([cuff, hand], 3.6, 3))])


def fist(f, hand, d, near):
    """Bony fingers wrapped round the shaft."""
    n = perp(d)

    def at(along, across):
        return add(add(hand, mul(d, along)), mul(n, across))

    f.paint([(BONE1 if near else BONE0,
              [at(-4, -3), at(4, -3.5), at(5, 1), at(3, 4), at(-4, 3.5)]),
             (BONE2 if near else BONE1, [at(-3, -3), at(3, -3), at(2, 0), at(-3, 0)])])
    for along in (-1.5, 1.2):
        for k in range(1, 4):
            f.dot(*at(along, k), INK)


def smear(f, grip, a0, a1):
    """The arc the blade has just cut through."""
    if abs(a1 - a0) < 8:
        return
    outer, inner = [], []
    for i in range(17):
        t = i / 16
        a = math.radians(a0 + (a1 - a0) * t)
        d = (math.cos(a), math.sin(a))
        outer.append(add(grip, mul(d, 33 + 11 * t)))
        inner.append(add(grip, mul(d, 33 - 5 * t)))
    f.paint([(GLOW, outer + inner[::-1]),
             (EYE, outer[6:] + [add(p, mul(sub(q, p), 0.55))
                                for p, q in zip(outer[6:], inner[6:])][::-1]),
             (WHITE, outer[11:] + [add(p, mul(sub(q, p), 0.3))
                                   for p, q in zip(outer[11:], inner[11:])][::-1])],
            outline=None)


def draw(pose, phase):
    f = Frame()
    chest = (pose["x"], pose["y"])
    lean = pose["lean"]
    grip = (pose["gx"], pose["gy"])
    a = pose["angle"]
    d = (math.cos(math.radians(a)), math.sin(math.radians(a)))
    off = add(grip, mul(d, 15))
    near_shoulder = (chest[0] - 9 + lean * 0.5, chest[1] - 8)
    far_shoulder = (chest[0] + 10 + lean * 0.5, chest[1] - 9)
    behind = pose.get("behind", False)

    if pose.get("trail") is not None:
        smear(f, grip, pose["trail"], a)
    if behind:
        scythe(f, grip, a, pose.get("glint"))
    robe(f, chest, lean, phase)
    arm(f, far_shoulder, off, pose.get("bend2", 1), False, phase + 2)
    hood(f, (chest[0] - 1 + lean, chest[1] - 17 + pose.get("nod", 0)),
         pose.get("tilt", -8), pose.get("eyes", 0), phase)
    if not behind:
        scythe(f, grip, a, pose.get("glint"))
    fist(f, off, d, False)
    arm(f, near_shoulder, grip, pose.get("bend", -1), True, phase)
    fist(f, grip, d, True)
    return f


# ---- the performance -------------------------------------------------------

REST = dict(x=54, y=56, lean=0, gx=30, gy=58, angle=-78, nod=0, tilt=-8, eyes=0)


def key(**changes):
    return dict(REST, **changes)


WINDUP = key(x=50, y=57, lean=4, gx=70, gy=50, angle=-78, tilt=8, eyes=0.5,
             behind=True, bend=-1)
FULL = key(x=48, y=59, lean=6, gx=73, gy=45, angle=-62, tilt=12, eyes=1.0,
           behind=True, bend=-1)
STRIKE = key(x=55, y=55, lean=-4, gx=43, gy=55, angle=-118, tilt=-10, eyes=0.8)
THROUGH = key(x=59, y=57, lean=-9, gx=45, gy=60, angle=-182, nod=1, tilt=-14,
              eyes=0.6, bend=1)
SETTLE = key(x=60, y=58, lean=-10, gx=46, gy=61, angle=-193, nod=2, tilt=-16,
             eyes=0.3, bend=1)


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
    for i in range(8):
        bob = math.sin(turn * i / 8)
        frames.append((key(y=56 + 2 * bob, gy=58 + 2.5 * bob,
                           angle=-78 + 3 * bob,
                           glint=(4 + i * 5) if i < 4 else None),
                       turn * i / 8, 4))
    # drawing back
    for i, t in enumerate((0.12, 0.35, 0.65, 0.9, 1.0)):
        frames.append((tween(REST, WINDUP, ease(t)), 0.7 * i, 3))
    # the held beat before the blow, eyes alight
    for i, t in enumerate((0.5, 1.0, 0.85)):
        frames.append((tween(WINDUP, FULL, t), 3.5 + 0.9 * i, 4))
    # the blow: few frames, each with the arc it cut
    for pose, trail, ticks in ((tween(FULL, STRIKE, 0.55), -30, 2),
                               (STRIKE, -45, 2),
                               (tween(STRIKE, THROUGH, 0.6), -80, 2),
                               (THROUGH, -130, 3),
                               (SETTLE, -185, 4)):
        frames.append((dict(pose, trail=trail), 6 + len(frames) * 0.8, ticks))
    for i in range(3):
        frames.append((tween(SETTLE, THROUGH, 0.25 * i), 1 + 0.9 * i, 5))
    # coming back to rest
    for i, t in enumerate((0.15, 0.4, 0.65, 0.85, 1.0)):
        frames.append((tween(THROUGH, REST, ease(t)), 3 + 0.9 * i, 3))
    return frames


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


def write(frames):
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

struct ReaperFrame {
  const u8 *tiles;
  u8 ticks;
};

extern const u16 gReaperPalette[16];
extern const struct ReaperFrame gReaperFrames[];
extern const struct CardAnimGfx gReaperSlash; /* 32x32, in the same colours */

#endif
""" % (SIZE, SIZE, SIZE // 8, len(frames)))
    print(len(frames), "frames,", total, "bytes compressed")


def main():
    script = performance()
    frames = [(draw(pose, phase), ticks) for pose, phase, ticks in script]
    if "--sheet" in sys.argv:
        out = sys.argv[sys.argv.index("--sheet") + 1]
        sheet = Image.new("RGB", (6 * 290, (len(frames) + 5) // 6 * 290))
        for n, (f, _) in enumerate(frames):
            sheet.paste(picture(f, 3), (n % 6 * 290, n // 6 * 290))
            ImageDraw.Draw(sheet).text((n % 6 * 290 + 3, n // 6 * 290 + 3), str(n),
                                       fill=(255, 255, 0))
        sheet.save(out)
    write(frames)


if __name__ == "__main__":
    main()
