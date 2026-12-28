#!/usr/bin/env python3
"""Write the data for the Obelisk the Tormentor effect.

The god is cut out of the card's own art at run time (its outline, in art
pixels; the warm sky behind it is keyed out); the lights and the
damage figures are drawn here.

Usage: gen_obelisk_gfx.py [preview.png [art.png]]   (run from the repository
root; tools/mods/dump_card_art.py makes art.png)
"""
import math

from card_anim_gfx import canvas, disc, generate

# the outline, traced on the art enlarged eight times
OUTLINE = [(x / 8, y / 8) for x, y in (
    (20, 55), (110, 65), (180, 105), (235, 85), (235, 35), (300, 0), (340, 0),
    (400, 40), (460, 90), (520, 65), (615, 50), (570, 120), (632, 125),
    (600, 200), (640, 260), (615, 300), (590, 330), (640, 400), (625, 480),
    (560, 512), (470, 490), (400, 512), (320, 495), (230, 512), (160, 490),
    (60, 512), (25, 440), (30, 400), (0, 320), (40, 250), (15, 180), (0, 110),
    (80, 140))]

def traced(*points):
    return [(x / 8, y / 8) for x, y in points]


# the parts that move on their own, traced the same way
# (the forearm runs well into the fist, so the two never come apart)
ARM = ((20, 55), (110, 65), (180, 105), (232, 110), (232, 210), (200, 320),
       (200, 455), (215, 512), (60, 512), (35, 480), (40, 420), (0, 320),
       (40, 250), (15, 180), (0, 110), (80, 140))
BODY = traced((182, 105), (235, 85), (235, 35), (300, 0), (340, 0), (400, 40),
              (458, 90), (452, 300), (450, 505), (400, 512), (320, 495),
              (230, 512), (190, 505), (190, 300))

PARTS = {
    "Body": (24, 0, 64, "cold", [BODY]),
    "ArmL": (0, 0, 64, "cold", [traced(*ARM)]),
    "ArmR": (48, 0, 64, "cold", [traced(*[(640 - x, y) for x, y in ARM])]),
    "FistL": (1, 48, 32, "cold", [traced(
        (40, 395), (120, 385), (200, 455), (215, 530), (205, 640), (60, 640),
        (35, 480))]),
    "FistR": (49, 46, 32, "cold", [traced(
        (545, 375), (615, 368), (640, 460), (632, 640), (520, 640), (505, 470))]),
}

PALETTE = [
    (0, 0, 0),        # 0 transparent
    (8, 16, 32),      # 1 near black
    (24, 56, 112),    # 2 deep blue
    (40, 112, 184),   # 3 blue
    (80, 184, 232),   # 4 light blue
    (176, 240, 255),  # 5 pale blue
    (255, 255, 255),  # 6 white
    (96, 16, 8),      # 7 blood
    (200, 32, 24),    # 8 red
    (248, 112, 32),   # 9 orange
    (255, 208, 64),   # 10 gold
    (255, 248, 176),  # 11 gold light
    (24, 8, 8),       # 12 outline
    (0, 0, 0),
    (0, 0, 0),
    (0, 0, 0),
]


def burst():
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            dx, dy = x - 15.5, y - 15.5
            r = math.hypot(dx, dy)
            spike = 8 + 8 * abs(math.cos(math.atan2(dy, dx) * 4)) ** 5
            if r < 5:
                img[y][x] = 6
            elif r < spike * 0.6:
                img[y][x] = 11
            elif r < spike * 0.85:
                img[y][x] = 9
            elif r < spike:
                img[y][x] = 8
    return img


def glow():
    img = canvas(32, 32)
    for radius, color in ((12, 2), (9, 3), (7, 4), (4.5, 5), (2.5, 6)):
        disc(img, 15.5, 15.5, radius, radius, color)
    return img


# the damage figures, 2 pixels to a dot, outlined and shaded
GLYPHS = {
    "-": ("....", "....", "....", "####", "....", "....", "...."),
    "4": ("...#", "..##", ".#.#", "#..#", "####", "...#", "...#"),
    "0": (".##.", "#..#", "#..#", "#..#", "#..#", "#..#", ".##."),
}


def glyph(name):
    img = canvas(16, 16)
    for y, row in enumerate(GLYPHS[name]):
        for x, dot in enumerate(row):
            if dot == "#":
                for py in range(2):
                    for px in range(2):
                        yy = 1 + y * 2 + py
                        img[yy][4 + x * 2 + px] = (
                            11 if yy < 4 else 10 if yy < 8 else 9 if yy < 12 else 8)
    ink = [row[:] for row in img]
    for y in range(16):
        for x in range(16):
            if not ink[y][x] and any(
                    0 <= y + j < 16 and 0 <= x + i < 16 and ink[y + j][x + i]
                    for i in (-1, 0, 1) for j in (-1, 0, 1)):
                img[y][x] = 12
    return img


GRAPHICS = [("Burst", burst()), ("Glow", glow()), ("Minus", glyph("-")),
            ("Four", glyph("4")), ("Zero", glyph("0"))]


if __name__ == "__main__":
    generate("tools/mods/gen_obelisk_gfx.py", "card_anim_obelisk",
             "ObeliskAnim", PALETTE, GRAPHICS, PARTS)
