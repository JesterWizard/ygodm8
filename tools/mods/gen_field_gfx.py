#!/usr/bin/env python3
"""Write the data for the Hoshiningen and Witch's Apprentice effects.

Both figures are cut out of their cards' own art at run time (outlines in art
pixels); the stars, lights and arrows are drawn here.

Usage: gen_field_gfx.py [preview.png [art.png]]   (run from the repository
root; tools/mods/dump_card_art.py makes art.png)
"""
import math

from card_anim_gfx import canvas, disc, generate, inside

STAR = [(22, 2), (25, 3), (34, 9), (40, 7), (54, 6), (54, 10), (50, 22), (51, 28),
        (55, 36), (57, 44), (56, 48), (50, 49), (42, 46), (36, 46), (31, 51),
        (27, 58), (24, 61), (20, 60), (18, 52), (16, 42), (10, 37), (5, 31),
        (9, 26), (16, 20), (18, 14), (20, 6)]

GIRL = [(30, 9), (38, 7), (48, 7), (53, 14), (52, 22), (48, 26), (47, 33), (45, 38),
        (50, 44), (48, 50), (52, 50), (56, 40), (62, 41), (66, 48), (61, 55),
        (59, 58), (62, 63), (61, 70), (56, 72), (51, 71), (50, 72), (30, 72),
        (34, 68), (30, 64), (24, 54), (23, 44), (25, 37), (19, 30), (18, 24),
        (16, 20), (22, 18), (26, 10)]

BROOM = [(50, 0), (77, 0), (72, 12), (70, 22), (66, 28), (69, 27), (68, 33),
         (65, 40), (58, 41), (54, 39), (54, 28), (51, 14)]

PARTS = {
    "StarL": (5, 2, 64, "solid", [STAR]),
    "StarR": (26, 2, 64, "solid", [STAR]),
    "RibbonTop": (48, 9, 32, "solid", [[
        (51, 11), (59, 14), (70, 18), (80, 24), (80, 39), (72, 33), (62, 25),
        (52, 21)]]),
    "RibbonLow": (23, 55, 32, "solid", [[
        (25, 61), (36, 64), (46, 68), (51, 76), (53, 82), (40, 82), (35, 72),
        (26, 68)]]),
    "RibbonSide": (0, 39, 32, "solid", [[
        (0, 40), (5, 42), (7, 50), (12, 60), (19, 63), (16, 67), (8, 66),
        (2, 58), (0, 52)]]),
    "LegL": (5, 56, 32, "solid", [[
        (18, 57), (26, 58), (27, 63), (24, 68), (21, 74), (18, 79), (13, 80),
        (11, 77), (12, 71), (16, 66)]]),
    "LegR": (45, 40, 32, "solid", [[
        (52, 45), (58, 43), (61, 49), (67, 51), (73, 55), (74, 59), (70, 61),
        (63, 59), (58, 55), (52, 49)]]),
    # one wing, mirrored for the other side (the broom hides much of the right);
    # its outer edge is scalloped where the art's border cuts it off
    "WingL": (0, 6, 64, "solid", [[
        (3, 8), (8, 2), (15, 7), (18, 16), (17, 24), (20, 30), (24, 36),
        (23, 44), (26, 56), (30, 66), (28, 70), (14, 70), (6, 62), (3, 52),
        (7, 46), (2, 38), (6, 31), (1, 23), (5, 16)]]),
    "GirlL": (15, 7, 64, "solid", [GIRL]),
    "GirlR": (35, 7, 64, "solid", [GIRL]),
    "BroomTop": (46, 0, 32, "solid", [BROOM]),
    "BroomLow": (46, 24, 32, "solid", [BROOM]),
}

PALETTE = [
    (0, 0, 0),        # 0 transparent
    (32, 16, 8),      # 1 outline
    (255, 255, 255),  # 2 white
    (255, 248, 144),  # 3 pale gold
    (255, 208, 40),   # 4 gold
    (240, 128, 24),   # 5 orange
    (216, 40, 32),    # 6 red
    (176, 232, 255),  # 7 pale blue
    (72, 136, 232),   # 8 blue
    (40, 56, 144),    # 9 deep blue
    (232, 176, 255),  # 10 pale violet
    (168, 72, 224),   # 11 violet
    (88, 24, 128),    # 12 deep violet
    (24, 8, 48),      # 13 night
    (0, 0, 0),
    (0, 0, 0),
]


def outlined(img, ink):
    body = [row[:] for row in img]
    for y in range(len(img)):
        for x in range(len(img[0])):
            if not body[y][x] and any(
                    0 <= y + j < len(img) and 0 <= x + i < len(img[0])
                    and body[y + j][x + i]
                    for i in (-1, 0, 1) for j in (-1, 0, 1)):
                img[y][x] = ink
    return img


def star(core, fill, edge):
    points = []
    for n in range(10):
        a = math.pi * n / 5 - math.pi / 2
        r = 7.4 if n % 2 == 0 else 3.4
        points.append((8 + r * math.cos(a), 8.4 + r * math.sin(a)))
    img = canvas(16, 16)
    for y in range(16):
        for x in range(16):
            if inside(x + 0.5, y + 0.5, points):
                r = math.hypot(x - 7.5, y - 8)
                img[y][x] = core if r < 2.5 else fill
    return outlined(img, edge)


def arrow(up, light, dark):
    points = [(8, 1), (15, 8), (11, 8), (11, 15), (5, 15), (5, 8), (1, 8)]
    img = canvas(16, 16)
    for y in range(16):
        for x in range(16):
            if inside(x + 0.5, y + 0.5, points):
                img[y][x] = light if x < 8 else dark
    img = outlined(img, 2)
    return img if up else img[::-1]


def orb(w, colors):
    img = canvas(w, w)
    for step, color in zip((0.95, 0.72, 0.52, 0.32), colors):
        disc(img, w / 2 - 0.5, w / 2 - 0.5, w / 2 * step, w / 2 * step, color)
    return img


GRAPHICS = [
    ("GoldGlow", orb(32, (5, 4, 3, 2))),
    ("VioletGlow", orb(32, (12, 11, 10, 2))),
    ("GoldStar", star(2, 4, 5)),
    ("DimStar", star(7, 8, 9)),
    ("VioletOrb", orb(16, (12, 11, 10, 2))),
    ("NightOrb", orb(16, (9, 12, 13, 13))),
    ("Up", arrow(True, 5, 6)),
    ("Down", arrow(False, 8, 9)),
]


if __name__ == "__main__":
    generate("tools/mods/gen_field_gfx.py", "card_anim_field", "FieldAnim",
             PALETTE, GRAPHICS, PARTS)
