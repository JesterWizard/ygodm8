#!/usr/bin/env python3
"""Write the effect sprites of the card "shows" (card_anim_show.c). The
figures themselves come from gen_show_figures.py.

Usage: gen_show_gfx.py [preview.png]   (run from the repository root)
"""
import math

from card_anim_gfx import canvas, disc, generate, inside


PALETTE = [
    (0, 0, 0),        # 0 transparent
    (24, 16, 32),     # 1 near black
    (255, 255, 255),  # 2 white
    (255, 248, 160),  # 3 pale yellow
    (255, 208, 40),   # 4 gold
    (240, 120, 24),   # 5 orange
    (208, 40, 32),    # 6 red
    (184, 232, 255),  # 7 pale blue
    (72, 160, 240),   # 8 blue
    (32, 64, 168),    # 9 deep blue
    (200, 128, 248),  # 10 violet
    (96, 32, 144),    # 11 deep violet
    (160, 248, 120),  # 12 pale green
    (40, 176, 96),    # 13 green
    (152, 104, 72),   # 14 brown
    (88, 56, 40),     # 15 dark brown
]


def outlined(img, ink=1):
    body = [row[:] for row in img]
    for y in range(len(img)):
        for x in range(len(img[0])):
            if not body[y][x] and any(
                    0 <= y + j < len(img) and 0 <= x + i < len(img[0])
                    and body[y + j][x + i]
                    for i in (-1, 0, 1) for j in (-1, 0, 1)):
                img[y][x] = ink
    return img


def orb(colors, w=32):
    img = canvas(w, w)
    for step, color in zip((0.95, 0.72, 0.5, 0.28), colors):
        disc(img, w / 2 - 0.5, w / 2 - 0.5, w / 2 * step, w / 2 * step, color)
    return img


def burst(edge, mid, core, points=8):
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            dx, dy = x - 15.5, y - 15.5
            r = math.hypot(dx, dy)
            spike = 8 + 8 * abs(math.cos(math.atan2(dy, dx) * points / 2)) ** 5
            if r < 5:
                img[y][x] = 2
            elif r < spike * 0.6:
                img[y][x] = core
            elif r < spike * 0.84:
                img[y][x] = mid
            elif r < spike:
                img[y][x] = edge
    return img


def bolt(edge, mid, core, jag):
    """A bar running left to right for CardAnim_Line; jag makes it lightning."""
    img = canvas(32, 32)
    for x in range(32):
        off = (0, 2, 4, 2, 0, -3, -1, -4)[(x // 2) % 8] if jag else 0
        for y in range(32):
            d = abs(y - 15.5 - off)
            img[y][x] = (2 if d < 1.5 else core if d < 3 else mid if d < 4.5
                         else edge if d < 6 else 0)
    return img


def ring(a, b):
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            r = math.hypot(x - 15.5, y - 15.5)
            if 10.5 <= r < 15.5:
                img[y][x] = a if r < 12 or r >= 14 else b
    return img


def drop(edge, mid, core):
    """A rounded column: water, goo."""
    img = canvas(32, 32)
    for y in range(32):
        half = 13 * math.sqrt(min(1, (y + 1) / 14)) if y < 26 else 13 - (y - 26)
        for x in range(32):
            d = abs(x - 15.5 + math.sin(y / 3) * 1.5)
            if d < half:
                img[y][x] = 2 if d < half * 0.2 else core if d < half * 0.45 else (
                    mid if d < half * 0.8 else edge)
    return img


def puddle():
    img = canvas(32, 32)
    for rx, c in ((15.5, 1), (14, 13), (10, 12), (6, 1)):
        disc(img, 15.5, 15.5, rx, rx * 0.6, c)
    for x, y in ((7, 12), (22, 18), (20, 10)):
        disc(img, x, y, 1.8, 1.8, 2)
    return img


def jaw():
    """A row of teeth on a red gum, biting downwards."""
    img = canvas(32, 32)
    disc(img, 15.5, 8, 15, 8, 6)
    disc(img, 15.5, 6, 11, 4, 5)
    for n in range(5):
        for y in range(12, 24):
            half = (24 - y) / 4
            for x in range(32):
                if abs(x - (4 + n * 6)) < half:
                    img[y][x] = 2
    return outlined(img)


def debris():
    img = canvas(16, 16)
    for y in range(16):
        for x in range(16):
            if inside(x + 0.5, y + 0.5, [(3, 5), (9, 2), (14, 7), (12, 13), (5, 14), (2, 10)]):
                img[y][x] = 14 if x + y < 16 else 15
    return outlined(img)


def spark(c):
    img = canvas(16, 16)
    for d in range(-6, 7):
        v = 2 if abs(d) < 3 else c
        img[8][8 + d] = v
        img[8 + d][8] = v
    disc(img, 8, 8, 2.2, 2.2, 2)
    return img


def up_arrow():
    img = canvas(16, 16)
    for y in range(16):
        for x in range(16):
            if inside(x + 0.5, y + 0.5, [(8, 1), (15, 8), (11, 8), (11, 15), (5, 15), (5, 8), (1, 8)]):
                img[y][x] = 5 if x < 8 else 6
    return outlined(img, 2)


def cardback():
    img = canvas(16, 16)
    for y in range(1, 15):
        for x in range(3, 13):
            img[y][x] = 1 if x in (3, 12) or y in (1, 14) else 14
    disc(img, 7.5, 7.5, 3, 4, 15)
    disc(img, 7.5, 7.5, 1.5, 2, 4)
    return img


DIGITS = ["111101101101111", "010110010010111", "111001111100111",
          "111001111001111", "101101111001001", "111100111001111",
          "111100111101111", "111001001001001", "111101111101111",
          "111101111001111", "000000111000000"]  # the last is the minus


def glyph(bits):
    img = canvas(16, 16)
    for y in range(5):
        for x in range(3):
            if bits[y * 3 + x] == "1":
                for py in range(2 if y < 4 else 2):
                    for px in range(3):
                        yy = 3 + y * 2 + py
                        img[yy][4 + x * 3 + px] = 3 if yy < 6 else 4 if yy < 9 else 5 if yy < 11 else 6
    return outlined(img)


GRAPHICS = [
    ("GlowViolet", orb((1, 11, 10, 2))),
    ("Fireball", orb((6, 5, 4, 3))),
    ("BurstFire", burst(6, 5, 4)), ("BurstIce", burst(9, 8, 7)),
    ("BurstViolet", burst(11, 10, 2)), ("BurstDirt", burst(15, 14, 3, 6)),
    ("Lightning", bolt(6, 5, 4, True)), ("Beam", bolt(9, 8, 7, False)),
    ("Wire", bolt(0, 0, 7, False)), ("Stroke", bolt(1, 2, 2, False)),
    ("RingViolet", ring(11, 10)), ("RingGold", ring(5, 4)),
    ("Water", drop(9, 8, 7)), ("Goo", drop(13, 12, 6)), ("Puddle", puddle()),
    ("Jaw", jaw()),
    ("Debris", debris()), ("SparkGold", spark(4)), ("SparkViolet", spark(10)),
    ("Up", up_arrow()), ("Card", cardback()),
] + [(f"Digit{i}", glyph(bits)) for i, bits in enumerate(DIGITS)]


if __name__ == "__main__":
    generate("tools/mods/gen_show_gfx.py", "card_anim_show", "ShowAnim",
             PALETTE, GRAPHICS, {})
