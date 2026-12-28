#!/usr/bin/env python3
"""Write the data for the Crush Card Virus effect.

The viruses are cut out of the card's own art at run time (a ring around each,
in art pixels; the orange behind them is keyed out); the bursts, spatter and
haze are drawn here.

Usage: gen_crush_gfx.py [preview.png [art.png]]   (run from the repository
root; tools/mods/dump_card_art.py makes art.png)
"""
import math

from card_anim_gfx import canvas, disc, generate


def ring(cx, cy, r):
    return [(cx + r * math.cos(a * math.pi / 12), cy + r * math.sin(a * math.pi / 12))
            for a in range(24)]


# the big virus is two halves that overlap, as a part is 32 pixels wide
BIG = ring(40, 36, 23)

PARTS = {
    "BigL": (12, 4, 64, "glass", [BIG]),
    "BigR": (36, 4, 64, "glass", [BIG]),
    "SmallA": (0, 0, 32, "glass", [ring(13.5, 11.5, 9)]),
    "SmallB": (57, 19, 32, "glass", [ring(73, 35, 9)]),
}

PALETTE = [
    (0, 0, 0),        # 0 transparent
    (24, 0, 32),      # 1 near black
    (72, 8, 64),      # 2 plum dark
    (128, 24, 104),   # 3 plum
    (192, 40, 160),   # 4 magenta
    (248, 96, 232),   # 5 magenta light
    (255, 184, 248),  # 6 pink
    (255, 255, 255),  # 7 white
    (96, 24, 48),     # 8 blood dark
    (168, 48, 80),    # 9 blood
    (224, 104, 128),  # 10 flesh
    (56, 72, 24),     # 11 sick dark
    (128, 160, 40),   # 12 sick
    (200, 232, 88),   # 13 sick light
    (96, 88, 104),    # 14 ash
    (168, 160, 176),  # 15 ash light
]


def burst():
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            dx, dy = x - 15.5, y - 15.5
            r = math.hypot(dx, dy)
            spike = 8 + 8 * abs(math.cos(math.atan2(dy, dx) * 5)) ** 6
            if r < 4:
                img[y][x] = 7
            elif r < spike * 0.6:
                img[y][x] = 5
            elif r < spike * 0.85:
                img[y][x] = 4
            elif r < spike:
                img[y][x] = 2
    return img


def haze():
    """A ragged cloud, drawn half transparent."""
    img = canvas(32, 32)
    for cx, cy, r, c in ((11, 12, 9, 2), (21, 11, 8, 3), (22, 20, 9, 2),
                         (11, 21, 8, 3), (16, 16, 10, 3), (15, 14, 6, 4)):
        disc(img, cx, cy, r, r, c)
    return img


def splat(seed):
    img = canvas(16, 16)
    blobs = (((7, 8, 3.5), (11, 5, 1.8), (4, 11, 1.4)),
             ((8, 7, 3), (4, 5, 1.8), (11, 11, 1.6)))[seed]
    for cx, cy, r in blobs:
        disc(img, cx, cy, r, r, 3)
        disc(img, cx - 0.6, cy - 0.6, r * 0.55, r * 0.55, 5)
    return img


def mote():
    img = canvas(16, 16)
    disc(img, 7.5, 7.5, 2.5, 2.5, 4)
    disc(img, 7.5, 7.5, 1.2, 1.2, 6)
    return img


GRAPHICS = [("Burst", burst()), ("Haze", haze()), ("SplatA", splat(0)),
            ("SplatB", splat(1)), ("Mote", mote())]


if __name__ == "__main__":
    generate("tools/mods/gen_crush_gfx.py", "card_anim_crush", "CrushAnim",
             PALETTE, GRAPHICS, PARTS)
