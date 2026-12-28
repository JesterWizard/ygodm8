#!/usr/bin/env python3
"""Write the data for the Hourglass of Life card effect.

The character is cut out of the card's own art at run time, so only the
outlines of its parts are stored here: they are traced below in art pixels
(the art is 80x80). The small effect sprites (glow, rings, sparks) are drawn
by this script.

Usage: gen_hourglass_gfx.py [preview.png [art.png]]   (run from the
repository root). The preview needs Pillow; give an 80x80 (or larger,
whole multiple) copy of the card art to see the cuts on it. The C output
needs neither.
"""
import math

from card_anim_gfx import canvas, disc, generate

# ---- parts of the card art -------------------------------------------
# name: (left, top, height, color key, polygons in art pixels).
# Every box is 32 wide, so a row of the mask fits one word.
PARTS = {
    "WingL": (1, 8, 56, "wing", [[
        (19, 9.5), (23, 10.5), (28, 17), (29, 27), (32, 32), (33, 36),
        (31, 39), (27, 41), (25, 47), (19, 48), (15.5, 51), (9, 53),
        (3, 60.5), (1, 58), (3, 48), (5.5, 36), (12, 19)]]),
    "WingR": (48, 8, 56, "wing", [[
        (61, 9.5), (66, 10.5), (70.5, 18), (75, 36), (78.5, 48),
        (79.5, 59.5), (76, 60), (72, 53), (65.5, 50.5), (60.5, 48),
        (54, 46), (50.5, 41), (48, 39), (48, 34), (53, 32), (55, 27),
        (56, 18)]]),
    "Glass": (25, 17, 52, "glass", [
        [(27.8, 17.5), (53, 17.5), (54, 25), (50.5, 31.5), (43.5, 35.5),
         (42, 37.5), (38, 37.5), (35.5, 35), (30.5, 31), (28, 25)],
        [(38, 36.5), (42, 36.5), (46, 40.5), (52.5, 46.5), (54.5, 55.5),
         (51, 62.5), (45.5, 66.5), (35.5, 66.8), (29.5, 63), (26.8, 56),
         (27.8, 48), (32.5, 41.5)]]),
    "Top": (25, 0, 20, "solid", [
        [(32.5, 3), (35.5, 7.5), (39, 6.5), (40.5, 0), (48, 0.5),
         (48, 5.5), (44.5, 12), (34.5, 12)],
        [(27, 12), (34, 10.5), (44, 9.5), (53, 10.5), (54, 15.5),
         (50.5, 18), (30.5, 18.3), (27, 15.5)]]),
    "Base": (21, 63, 18, "solid", [[
        (21.5, 66), (26, 63), (31, 64.5), (35.5, 67), (46, 66.8),
        (50.5, 63.5), (53, 68), (52, 81), (22, 81), (21, 73)]]),
}

# ---- effect sprites --------------------------------------------------
PALETTE = [
    (0, 0, 0),        # 0 transparent
    (24, 16, 40),     # 1 shadow
    (136, 80, 40),    # 2 brown
    (232, 168, 40),   # 3 gold
    (255, 232, 120),  # 4 gold light
    (255, 255, 255),  # 5 white
    (72, 112, 200),   # 6 blue dark
    (128, 184, 248),  # 7 blue
    (208, 232, 255),  # 8 blue light
    (216, 40, 80),    # 9 red
    (248, 104, 136),  # 10 pink
    (255, 184, 200),  # 11 pink light
    (168, 152, 136),  # 12 dust dark
    (216, 200, 176),  # 13 dust
    (144, 248, 216),  # 14 mint
    (255, 248, 192),  # 15 pale ray
]


def rays():
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            dx, dy = x - 15.5, y - 15.5
            r = math.hypot(dx, dy)
            wedge = int((math.atan2(dy, dx) + math.pi) / (math.pi / 8)) % 2
            if r < 7:
                img[y][x] = 5
            elif r < 9:
                img[y][x] = 15
            elif r < 16 and wedge == 0:
                img[y][x] = 15 if r < 13 else 14
    return img


def ring():
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            r = math.hypot(x - 15.5, y - 15.5)
            if 13 <= r < 14:
                img[y][x] = 15
            elif 14 <= r < 16:
                img[y][x] = 5
    return img


def shadow():
    img = canvas(32, 16)
    disc(img, 15.5, 7.5, 15.5, 6, 1)
    return img


def star(radius, color):
    img = canvas(16, 16)
    for y in range(16):
        for x in range(16):
            dx, dy = abs(x - 7.5), abs(y - 7.5)
            d = math.sqrt(dx) + math.sqrt(dy)  # a four pointed sparkle
            if d <= math.sqrt(radius):
                img[y][x] = 5 if dx + dy <= radius / 3 else color
            elif d <= math.sqrt(radius) + 0.35:
                img[y][x] = color
    return img


def feather():
    img = canvas(16, 16)
    for i in range(12):
        cx, cy = 2 + i, 13 - i * 0.9
        w = 3.2 * math.sin(math.pi * (i + 0.5) / 12)
        disc(img, cx, cy, max(w, 0.8), max(w, 0.8), 7)
    for i in range(12):
        x, y = 2 + i, round(13 - i * 0.9)
        img[y][x] = 8
        if i % 3 == 1:
            img[max(y - 2, 0)][x] = 6
    return img


def plus():
    img = canvas(16, 16)
    for c, grow in ((9, 1), (11, 0)):
        for y in range(16):
            for x in range(16):
                if (6 - grow <= x <= 9 + grow and 2 - grow <= y <= 13 + grow) or \
                   (2 - grow <= x <= 13 + grow and 6 - grow <= y <= 9 + grow):
                    img[y][x] = c
    for y in range(3, 8):
        img[y][7] = 5
    return img


GRAPHICS = [
    ("Rays", rays()), ("Ring", ring()), ("Shadow", shadow()),
    ("StarSmall", star(5, 4)), ("StarBig", star(8, 15)),
    ("Feather", feather()), ("Plus", plus()),
]


if __name__ == "__main__":
    generate("tools/mods/gen_hourglass_gfx.py", "card_anim_hourglass",
             "HourglassAnim", PALETTE, GRAPHICS, PARTS)
