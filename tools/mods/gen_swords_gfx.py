#!/usr/bin/env python3
"""Write the data for the Swords of Revealing Light effect.

The seal and the swords are cut out of the card's own art at run time (outlines
in art pixels); the lights are drawn here.

Usage: gen_swords_gfx.py [preview.png [art.png]]   (run from the repository
root; tools/mods/dump_card_art.py makes art.png)
"""
import math

from card_anim_gfx import canvas, disc, generate

SEAL = [(40 + 16 * math.cos(a * math.pi / 12), 19.5 + 16 * math.sin(a * math.pi / 12))
        for a in range(24)]

PARTS = {
    "Seal": (24, 4, 32, "solid", [SEAL]),
    # the middle sword, and the left one (mirrored for the right)
    "Sword": (24, 16, 64, "solid", [[
        (40, 36), (41.5, 44), (46, 47), (42.5, 49.5), (43, 60), (42.5, 72),
        (40.5, 79), (39, 79), (37.5, 72), (37, 60), (37.5, 49.5), (34, 47),
        (38.5, 45), (39, 40)]]),
    "SwordSide": (0, 16, 64, "solid", [[
        (12, 22), (19, 25), (24, 21), (24, 27), (30, 31), (24, 31), (21, 32),
        (18, 41), (13, 51), (8, 60), (1, 68), (2, 62), (7, 50), (12, 39),
        (16, 31), (16, 28)]]),
}

PALETTE = [
    (0, 0, 0),        # 0 transparent
    (24, 40, 24),     # 1 outline
    (255, 255, 255),  # 2 white
    (232, 255, 208),  # 3 pale light
    (168, 240, 128),  # 4 green light
    (88, 176, 80),    # 5 green
    (255, 216, 240),  # 6 pale pink
    (232, 152, 208),  # 7 pink
    (160, 88, 144),   # 8 plum
    (255, 248, 160),  # 9 gold
    (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0),
]


def burst():
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            dx, dy = x - 15.5, y - 15.5
            r = math.hypot(dx, dy)
            spike = 7 + 9 * abs(math.cos(math.atan2(dy, dx) * 2)) ** 8
            if r < 4:
                img[y][x] = 2
            elif r < spike * 0.65:
                img[y][x] = 3
            elif r < spike * 0.85:
                img[y][x] = 4
            elif r < spike:
                img[y][x] = 5
    return img


def beam():
    """A bar of light running left to right, for CardAnim_Line."""
    img = canvas(32, 32)
    for y in range(32):
        d = abs(y - 15.5)
        c = 2 if d < 1 else 3 if d < 2 else 4 if d < 3 else 5 if d < 4 else 0
        for x in range(32):
            img[y][x] = c
    return img


def glow():
    img = canvas(32, 32)
    for radius, color in ((15, 8), (12, 7), (8, 6), (4, 2)):
        disc(img, 15.5, 15.5, radius, radius, color)
    return img


def spark():
    img = canvas(16, 16)
    for d in range(-6, 7):
        c = 2 if abs(d) < 3 else 4
        img[8][8 + d] = c
        img[8 + d][8] = c
    disc(img, 8, 8, 2.2, 2.2, 2)
    return img


GRAPHICS = [("Burst", burst()), ("Beam", beam()), ("Glow", glow()), ("Spark", spark())]


if __name__ == "__main__":
    generate("tools/mods/gen_swords_gfx.py", "card_anim_swords", "SwordsAnim",
             PALETTE, GRAPHICS, PARTS)
