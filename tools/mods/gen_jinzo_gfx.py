#!/usr/bin/env python3
"""Write the data for the Jinzo card effect.

The figure is cut out of the card's own art at run time (trace of its parts
below, in art pixels); the sights, beam, shards and lights are drawn here.

Usage: gen_jinzo_gfx.py [preview.png [art.png]]   (run from the repository
root; tools/mods/dump_card_art.py makes art.png)
"""
import math

from card_anim_gfx import canvas, disc, generate


def mirrored(poly):
    return [(80 - x, y) for x, y in poly]


ARM = [(8, 42), (15, 40.5), (16, 42.5), (27, 47.5), (34, 52.5), (36, 58),
       (31, 63), (24, 61.5), (23, 80), (13.5, 80), (12.5, 60), (11, 49)]

PARTS = {
    "Head": (24, 0, 30, "figure", [[
        (33.8, 7.5), (36, 3.8), (38, 2.2), (41.2, 2.2), (43.8, 4.4),
        (46.2, 7.5), (47.2, 12.5), (46.5, 16), (48, 23), (48, 27), (43.8, 29.4),
        (36, 29.4), (32.2, 26), (31.2, 19), (32.8, 12.5)]]),
    "Torso": (24, 26, 34, "figure", [[
        (31, 27), (49, 27), (50, 32.5), (55.6, 36), (52.5, 41), (54, 50),
        (55, 59), (25, 59), (26, 50), (27.5, 41), (24.4, 36), (30, 32.5)]]),
    "Legs": (24, 56, 24, "figure", [[(24.4, 57), (56, 57), (56, 80), (24, 80)]]),
    "ArmL": (6, 38, 42, "figure", [ARM]),
    "ArmR": (42, 38, 42, "figure", [mirrored(ARM)]),
}

PALETTE = [
    (0, 0, 0),        # 0 transparent
    (24, 8, 40),      # 1 shadow
    (96, 24, 128),    # 2 violet dark
    (168, 56, 200),   # 3 violet
    (232, 144, 248),  # 4 violet light
    (255, 255, 255),  # 5 white
    (200, 16, 56),    # 6 red dark
    (248, 56, 72),    # 7 red
    (255, 168, 144),  # 8 red light
    (24, 128, 112),   # 9 teal dark
    (64, 232, 184),   # 10 teal
    (192, 255, 232),  # 11 teal light
    (112, 104, 120),  # 12 stone
    (184, 176, 192),  # 13 stone light
    (232, 184, 40),   # 14 gold
    (255, 240, 160),  # 15 gold light
]


def beam():
    """A bar of light along the whole width: white core, violet edge."""
    img = canvas(32, 32)
    for x in range(32):
        wave = 1 if (x // 4) % 2 else 0
        for y in range(32):
            d = abs(y - 15.5)
            if d < 1.5:
                img[y][x] = 5
            elif d < 2.5 + wave:
                img[y][x] = 4
            elif d < 4 + wave:
                img[y][x] = 3
    return img


def sight():
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            dx, dy = x - 15.5, y - 15.5
            r = math.hypot(dx, dy)
            if 11 <= r < 13 and min(abs(dx), abs(dy)) > 3:
                img[y][x] = 7
            elif min(abs(dx), abs(dy)) < 1 and 8 <= r < 16:
                img[y][x] = 8
    return img


def burst():
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            dx, dy = x - 15.5, y - 15.5
            r = math.hypot(dx, dy)
            spike = 7 + 9 * abs(math.cos(math.atan2(dy, dx) * 4)) ** 4
            if r < 5:
                img[y][x] = 5
            elif r < spike * 0.7:
                img[y][x] = 4
            elif r < spike:
                img[y][x] = 3
    return img


def eye():
    img = canvas(16, 16)
    disc(img, 7.5, 7.5, 4.5, 3, 6)
    disc(img, 7.5, 7.5, 3, 2, 7)
    disc(img, 7.5, 7.5, 1.2, 1, 5)
    for x in range(1, 15):
        if not img[7][x]:
            img[7][x] = 6
    return img


def shard(points, light, dark):
    img = canvas(16, 16)
    for y in range(16):
        for x in range(16):
            sides = []
            for (x0, y0), (x1, y1) in zip(points, points[1:] + points[:1]):
                sides.append((x1 - x0) * (y - y0) - (y1 - y0) * (x - x0))
            if all(v >= 0 for v in sides):
                img[y][x] = light if x + y < 15 else dark
    return img


def mote():
    img = canvas(16, 16)
    disc(img, 7.5, 7.5, 2.5, 2.5, 3)
    disc(img, 7.5, 7.5, 1.2, 1.2, 5)
    return img


GRAPHICS = [
    ("Beam", beam()), ("Sight", sight()), ("Burst", burst()), ("Eye", eye()),
    ("ShardA", shard([(3, 4), (13, 6), (7, 13)], 15, 14)),
    ("ShardB", shard([(8, 2), (12, 11), (4, 10)], 4, 2)),
    ("Mote", mote()),
]


if __name__ == "__main__":
    generate("tools/mods/gen_jinzo_gfx.py", "card_anim_jinzo", "JinzoAnim",
             PALETTE, GRAPHICS, PARTS)
