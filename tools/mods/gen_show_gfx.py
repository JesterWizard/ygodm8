#!/usr/bin/env python3
"""Write the data for the card "shows": the effects built from card_anim_show.c.

PARTS are outlines traced on each card's own art, in art pixels; the pixels are
cut from the art while the game runs. The effect sprites are drawn here.

Usage: gen_show_gfx.py [preview.png [art.png]]   (run from the repository
root; tools/mods/dump_card_art.py makes art.png)
"""
import math

from card_anim_gfx import canvas, disc, generate, inside


def P(*v):
    return [(v[i], v[i + 1]) for i in range(0, len(v), 2)]


def part(left, top, height, *polys):
    return (left, top, height, "solid", list(polys))


def two(name, poly, left, right, top, height=64):
    """A subject wider than a sprite, in two overlapping halves."""
    return {name + "L": part(left, top, height, poly),
            name + "R": part(right, top, height, poly)}


KNIGHT = P(22,0, 44,0, 52,12, 64,14, 72,24, 74,40, 66,44, 70,68, 60,74, 48,70,
           30,74, 14,72, 8,66, 12,44, 18,30, 14,22, 24,16)
JAR = P(24,22, 32,20, 56,20, 62,24, 60,30, 67,40, 66,52, 58,62, 56,72, 54,79,
        31,79, 28,70, 22,60, 19,50, 20,40, 26,30)
LID = P(8,10, 12,1, 21,1, 29,11, 30,0, 50,0, 49,12, 56,3, 66,4, 67,20, 56,22,
        30,22, 20,16, 15,9)
NECRO = P(36,2, 46,2, 50,16, 52,28, 58,26, 56,36, 56,50, 59,58, 54,72, 52,80,
          26,80, 22,70, 21,56, 26,44, 24,38, 30,24, 32,14)
CLOAK = P(30,26, 36,20, 42,17, 50,24, 54,28, 62,30, 70,28, 72,44, 76,48, 78,58,
          66,58, 62,70, 52,74, 50,80, 44,74, 34,72, 30,60, 36,52, 32,40, 30,34)
CASTLE = P(8,14, 12,14, 12,36, 20,34, 22,16, 26,32, 30,30, 33,0, 38,14, 46,14,
           48,0, 52,16, 56,24, 60,1, 64,26, 68,28, 76,36, 74,44, 60,46, 60,60,
           72,62, 62,68, 50,72, 46,80, 32,80, 28,72, 18,68, 12,62, 14,52, 6,46,
           7,30)
POT = P(12,40, 22,24, 28,20, 26,8, 28,2, 60,2, 62,16, 68,22, 72,30, 80,44,
        76,56, 60,68, 62,78, 30,78, 30,68, 14,58, 10,48)
CLAW = P(16,24, 20,14, 30,6, 44,8, 56,6, 66,12, 74,30, 70,44, 60,52, 52,56,
         46,48, 56,38, 58,26, 50,16, 40,16, 32,22, 28,34, 22,44, 14,52, 10,46,
         18,36)
HOUSE = P(20,3, 30,1, 34,14, 42,16, 50,8, 56,10, 62,22, 68,34, 68,58, 56,56,
          50,50, 14,56, 16,40, 12,40, 18,28, 24,14)
WORMS = P(6,34, 14,28, 30,16, 40,20, 46,12, 58,18, 62,26, 56,34, 68,36, 70,52,
          62,66, 44,70, 20,66, 10,54, 6,44)
WIRED = P(24,4, 34,0, 46,8, 50,22, 50,32, 62,42, 56,46, 50,44, 56,56, 56,60,
          64,62, 68,74, 62,74, 58,64, 46,58, 40,60, 32,58, 28,66, 20,62, 20,52,
          26,44, 28,34, 20,28, 20,18)
FALLER = P(28,20, 50,16, 58,20, 56,36, 68,54, 58,52, 46,44, 40,56, 34,70, 14,62,
           16,56, 26,56, 22,42, 28,40, 24,36)
POOL = P(12,30, 24,30, 40,40, 60,26, 70,34, 72,56, 66,72, 48,80, 24,74, 10,56,
         10,40)
CLOUD = P(8,34, 12,20, 24,8, 36,2, 52,6, 64,12, 68,24, 74,32, 78,48, 80,64,
          70,76, 52,80, 20,80, 10,68, 4,56)
SPRAY = P(4,80, 12,44, 24,10, 31,32, 40,0, 46,28, 58,8, 58,40, 72,24, 70,60,
          80,80)
FLAIL = P(14,6, 22,4, 36,6, 38,20, 40,30, 50,38, 60,46, 66,62, 70,72, 62,72,
          50,58, 46,62, 36,62, 36,44, 28,38, 16,38, 10,26, 12,16, 20,12)
SWIRL = P(14,14, 24,6, 42,2, 54,6, 66,16, 72,30, 68,44, 58,50, 54,46, 62,32,
          60,20, 50,10, 44,14, 36,30, 24,36, 14,28)
BLAZE = P(0,56, 12,46, 18,62, 30,58, 44,50, 56,60, 66,48, 80,44, 80,80, 0,80)
ARMY = P(0,80, 0,56, 14,40, 30,36, 38,18, 44,34, 60,22, 70,40, 80,50, 80,80)
MAN = P(50,34, 58,32, 62,44, 70,42, 78,50, 76,62, 70,52, 64,50, 62,60, 58,66,
        56,78, 48,78, 48,60, 46,46)

PARTS = {}
PARTS.update({
    "Bolt": part(22, 2, 64, P(26,0, 48,0, 46,14, 49,32, 44,48, 46,60, 38,66,
                              29,58, 33,42, 29,24, 30,12)),
    "BoltBase": part(22, 48, 32, P(10,68, 28,60, 36,64, 46,64, 58,56, 56,68,
                                   70,66, 50,76, 38,79, 24,74)),
    "BoltL": part(0, 0, 64, P(0,2, 5,6, 10,20, 18,34, 25,50, 19,50, 12,40,
                              8,34, 0,14)),
    "BoltR": part(48, 0, 64, P(60,0, 67,0, 66,16, 73,24, 67,32, 66,42, 58,46,
                               55,56, 53,50, 60,38, 62,30, 67,24, 60,20)),
})
PARTS.update(two("Knight", KNIGHT, 10, 42, 6))
PARTS.update(two("Jar", JAR, 18, 37, 16))
PARTS.update({"LidL": part(8, 0, 32, LID), "LidR": part(37, 0, 32, LID)})
PARTS.update({
    "Man": part(47, 24, 64, MAN),
    "RockA": part(0, 22, 32, P(10,36, 17,35, 22,40, 20,47, 12,47)),
    "RockB": part(6, 38, 32, P(18,50, 24,49, 26,55, 23,59, 18,57)),
    "RockC": part(40, 2, 32, P(47,14, 58,13, 60,20, 55,24, 49,21)),
    "RockD": part(0, 0, 32, P(5,13, 12,10, 17,13, 13,18, 5,18)),
})
PARTS.update({
    "LaserL": part(0, 8, 64, P(2,40, 16,32, 32,42, 34,66, 20,60, 6,52)),
    "LaserM": part(28, 8, 64, P(30,22, 42,12, 60,22, 62,52, 46,64, 34,66, 28,44)),
    "LaserR": part(48, 14, 64, P(48,18, 66,24, 80,44, 80,56, 60,58, 50,50)),
    "GunL": part(16, 48, 32, P(12,80, 30,72, 49,64, 80,56, 80,80)),
    "GunR": part(48, 48, 32, P(12,80, 30,72, 49,64, 80,56, 80,80)),
})
PARTS.update({"NecroHead": part(24, 0, 32, NECRO)})
PARTS.update(two("Necro", NECRO, 20, 29, 16))
PARTS.update({
    "Scythe": part(5, 0, 64, P(6,3, 22,1, 36,6, 36,12, 30,12, 26,28, 22,34,
                               27,38, 26,46, 36,51, 34,58, 26,56, 28,70, 23,74,
                               18,68, 18,56, 14,50, 17,40, 20,30, 24,18, 29,8,
                               20,6)),
})
PARTS.update(two("Cloak", CLOAK, 30, 48, 16))
PARTS.update(two("Keep", CASTLE, 7, 39, 0))
PARTS.update({"KeepRock": part(24, 48, 32, CASTLE)})
PARTS.update(two("Pot", POT, 10, 41, 8))
PARTS.update({"Handle": part(0, 0, 64, P(2,8, 8,2, 16,4, 20,12, 27,12, 25,19,
                                         14,15, 8,11, 9,30, 15,36, 10,46, 4,44,
                                         6,34, 0,24))})
PARTS.update(two("Claw", CLAW, 10, 42, 0))
PARTS.update(two("House", HOUSE, 12, 39, 0))
PARTS.update({"Glue": part(38, 48, 32, P(48,50, 58,54, 64,64, 72,72, 68,79,
                                         52,77, 42,70, 28,80, 30,72, 44,66,
                                         54,62))})
JAWTOP = P(1,34, 1,18, 10,5, 22,0, 36,0, 47,8, 52,17, 44,18, 38,14, 28,13,
           18,19, 13,27, 13,35, 6,37)
JAWLOW = P(30,65, 48,70, 61,63, 65,53, 74,59, 73,72, 60,80, 40,80, 30,74)
PARTS.update({
    "JawTopL": part(0, 0, 32, JAWTOP), "JawTopR": part(22, 0, 32, JAWTOP),
    "JawLowL": part(30, 48, 32, JAWLOW), "JawLowR": part(46, 48, 32, JAWLOW),
})
PARTS.update(two("Worms", WORMS, 6, 38, 10))
PARTS.update(two("Wired", WIRED, 18, 40, 8))
PARTS.update(two("Faller", FALLER, 14, 40, 10))
PARTS.update(two("Pool", POOL, 9, 41, 16))
PARTS.update(two("Cloud", CLOUD, 9, 40, 0))
PARTS.update({"CloudBL": part(9, 48, 32, CLOUD), "CloudBR": part(40, 48, 32, CLOUD)})
PARTS.update({"SprayL": part(2, 14, 64, SPRAY), "SprayM": part(26, 0, 64, SPRAY),
              "SprayR": part(49, 8, 64, SPRAY)})
PARTS.update({
    "CapL": part(9, 0, 32, P(8,4, 20,0, 41,0, 41,17, 33,16, 20,18, 10,12)),
    "CapR": part(40, 0, 32, P(39,0, 60,0, 76,4, 74,14, 60,19, 48,16, 39,17)),
    "Stem": part(24, 14, 64, P(34,15, 47,15, 49,44, 56,58, 56,66, 24,66, 24,58,
                               33,44)),
})
PARTS.update(two("Swirl", SWIRL, 12, 42, 0, 64))
PARTS.update({"BlazeL": part(0, 46, 32, BLAZE), "BlazeM": part(24, 46, 32, BLAZE),
              "BlazeR": part(48, 46, 32, BLAZE)})
PARTS.update({
    "MeteorA": part(1, 0, 32, P(4,13, 10,7, 23,2, 29,8, 18,20, 10,24, 5,20)),
    "MeteorB": part(5, 37, 32, P(6,56, 11,49, 24,39, 37,41, 23,62, 14,67, 8,64)),
    "MeteorC": part(42, 48, 32, P(36,74, 44,60, 62,50, 80,48, 72,80, 40,80)),
    "MeteorD": part(50, 0, 32, P(54,8, 57,3, 68,0, 67,7, 61,12, 55,12)),
})
PARTS.update(two("Flail", FLAIL, 10, 39, 6))
PARTS.update({
    "Temple": part(24, 16, 64, P(24,40, 34,30, 44,29, 52,38, 62,24, 74,30,
                                 70,40, 56,40, 55,66, 24,66)),
    "FireL": part(0, 16, 64, P(0,30, 10,40, 18,28, 24,38, 22,60, 32,78, 0,80)),
    "FireR": part(48, 16, 64, P(56,66, 62,44, 70,36, 80,28, 80,80, 52,80)),
    "FallerA": part(5, 2, 64, P(10,8, 30,11, 32,22, 26,28, 25,40, 12,48, 14,36,
                                14,26)),
    "FallerB": part(40, 4, 64, P(50,11, 70,16, 62,22, 59,30, 62,36, 50,48,
                                 46,40, 50,30, 46,28, 48,18)),
    "FallerC": part(48, 46, 32, P(56,50, 78,47, 80,60, 71,78, 62,78, 59,72,
                                  48,74, 60,64)),
    "ArmyL": part(0, 16, 64, ARMY), "ArmyM": part(24, 16, 64, ARMY),
    "ArmyR": part(48, 16, 64, ARMY),
})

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
    ("GlowGold", orb((5, 4, 3, 2))), ("GlowBlue", orb((9, 8, 7, 2))),
    ("GlowViolet", orb((1, 11, 10, 2))), ("GlowGreen", orb((1, 13, 12, 2))),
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
             PALETTE, GRAPHICS, PARTS)
