#!/usr/bin/env python3
"""Write the data for the Spellbinding Circle effect.

The circle is cut out of the card's own art at run time in nine pieces (four
jewels, the four arcs of the band between them, and the middle); the ring that
binds a monster, the lights and the arrow are drawn here.

Usage: gen_binding_gfx.py [preview.png [art.png]]   (run from the repository
root; tools/mods/dump_card_art.py makes art.png)
"""
import math

from card_anim_gfx import canvas, disc, generate, inside

CX, CY = 40, 39.5  # the middle of the circle on the art


def ellipse(x, y, rx, ry):
    return [(x + rx * math.cos(a * math.pi / 12), y + ry * math.sin(a * math.pi / 12))
            for a in range(24)]


def arc(start):
    """A quarter of the band, between two jewels."""
    angles = [math.radians(start + a) for a in range(12, 79, 6)]
    return ([(CX + 39 * math.cos(a), CY + 39 * math.sin(a)) for a in angles]
            + [(CX + 31 * math.cos(a), CY + 31 * math.sin(a)) for a in angles[::-1]])


PARTS = {
    "JewelTop": (24, 0, 32, "solid", [ellipse(40, 13, 13, 12.5)]),
    "JewelRight": (47, 24, 32, "solid", [ellipse(68, 39.5, 10.5, 14)]),
    "JewelBottom": (24, 49, 32, "solid", [ellipse(40, 66, 13, 12.5)]),
    "JewelLeft": (1, 24, 32, "solid", [ellipse(12, 39.5, 10.5, 14)]),
    "ArcSE": (46, 46, 32, "solid", [arc(0)]),
    "ArcSW": (2, 46, 32, "solid", [arc(90)]),
    "ArcNW": (2, 1, 32, "solid", [arc(180)]),
    "ArcNE": (46, 1, 32, "solid", [arc(270)]),
    "Middle": (24, 23, 32, "solid", [ellipse(40, 39, 15.5, 15.5)]),
}

PALETTE = [
    (0, 0, 0),        # 0 transparent
    (8, 40, 24),      # 1 dark green
    (0, 144, 56),     # 2 green
    (0, 240, 200),    # 3 cyan
    (216, 255, 240),  # 4 pale cyan
    (255, 255, 255),  # 5 white
    (232, 104, 48),   # 6 orange
    (248, 176, 96),   # 7 light orange
    (216, 232, 168),  # 8 jewel
    (216, 40, 32),    # 9 red
    (72, 136, 232),   # 10 blue
    (40, 56, 144),    # 11 deep blue
    (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0),
]


def binding():
    """The circle in small, open in the middle, to close around a card."""
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            r = math.hypot(x - 15.5, y - 15.5)
            a = math.atan2(y - 15.5, x - 15.5)
            if 14.2 <= r < 15.8 or 10.6 <= r < 12:
                img[y][x] = 3
            elif 12 <= r < 14.2:
                img[y][x] = 1 if math.cos(a * 12) > 0.3 else 2
    for cx, cy in ((15.5, 3), (28, 15.5), (15.5, 28), (3, 15.5)):
        disc(img, cx, cy, 3.4, 3.4, 6)
        disc(img, cx, cy, 2.2, 2.2, 8)
        disc(img, cx, cy, 0.9, 0.9, 5)
    return img


def glow():
    img = canvas(32, 32)
    for radius, color in ((15, 2), (12, 3), (8, 4), (4, 5)):
        disc(img, 15.5, 15.5, radius, radius, color)
    return img


def down():
    points = [(8, 15), (15, 8), (11, 8), (11, 1), (5, 1), (5, 8), (1, 8)]
    img = canvas(16, 16)
    for y in range(16):
        for x in range(16):
            if inside(x + 0.5, y + 0.5, points):
                img[y][x] = 10 if x < 8 else 11
    ink = [row[:] for row in img]
    for y in range(16):
        for x in range(16):
            if not ink[y][x] and any(
                    0 <= y + j < 16 and 0 <= x + i < 16 and ink[y + j][x + i]
                    for i in (-1, 0, 1) for j in (-1, 0, 1)):
                img[y][x] = 5
    return img


def spark():
    img = canvas(16, 16)
    for d in range(-6, 7):
        c = 4 if abs(d) < 3 else 3
        img[8][8 + d] = c
        img[8 + d][8] = c
    disc(img, 8, 8, 2.2, 2.2, 5)
    return img


GRAPHICS = [("Binding", binding()), ("Glow", glow()), ("Down", down()),
            ("Spark", spark())]


if __name__ == "__main__":
    generate("tools/mods/gen_binding_gfx.py", "card_anim_binding", "BindingAnim",
             PALETTE, GRAPHICS, PARTS)
