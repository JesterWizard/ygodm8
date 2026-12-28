#!/usr/bin/env python3
"""Draw the Hourglass of Life effect sprites and write them as C data.

Usage: gen_hourglass_gfx.py [preview.png]   (run from the repository root;
the preview needs Pillow, the C output does not)
"""
import math
import sys

PALETTE = [
    (0, 0, 0),        # 0 transparent
    (24, 16, 40),     # 1 outline
    (144, 88, 24),    # 2 gold dark
    (232, 168, 40),   # 3 gold
    (255, 232, 120),  # 4 gold light
    (255, 255, 255),  # 5 white
    (56, 80, 144),    # 6 glass dark
    (112, 168, 224),  # 7 glass mid
    (200, 232, 255),  # 8 glass light
    (192, 112, 32),   # 9 sand dark
    (248, 184, 56),   # 10 sand
    (255, 232, 144),  # 11 sand light
    (216, 40, 64),    # 12 gem
    (255, 144, 160),  # 13 gem light
    (144, 248, 232),  # 14 cyan
    (255, 248, 192),  # 15 pale ray
]
OUT = "src/mods/card_anim_hourglass_gfx.c"


def canvas(w, h):
    return [[0] * w for _ in range(h)]


def put(img, x, y, c):
    if 0 <= y < len(img) and 0 <= x < len(img[0]):
        img[y][x] = c


def rect(img, x0, y0, x1, y1, c):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            put(img, x, y, c)


def outline(img, c=1):
    h, w = len(img), len(img[0])
    edge = [(x, y) for y in range(h) for x in range(w) if not img[y][x] and any(
        0 <= x + dx < w and 0 <= y + dy < h and img[y + dy][x + dx] not in (0, c)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
    for x, y in edge:
        img[y][x] = c


def half_width(y):
    """Inner half width of the glass at row y (13..50), narrowest in the middle."""
    d = abs(y - 31.5) / 18.5
    return max(1, round(1 + 14 * math.sin(min(1.0, d * 1.25) * math.pi / 2)))


def plate(img, y0):
    rect(img, 8, y0, 55, y0 + 7, 3)
    rect(img, 9, y0 + 1, 54, y0 + 1, 4)
    rect(img, 9, y0 + 5, 54, y0 + 6, 2)
    for x in range(12, 53, 8):
        rect(img, x, y0 + 3, x + 1, y0 + 4, 4)


def hourglass(sand):
    """sand: 0 = all in the top bulb, 3 = all in the bottom."""
    img = canvas(64, 64)
    for y in range(12, 52):
        w = half_width(y)
        for x in range(32 - w, 32 + w):
            img[y][x] = 6
        put(img, 32 - w, y, 7)
        put(img, 31 + w, y, 7)
        if w > 5:
            put(img, 34 - w, y, 8)
            put(img, 35 - w, y, 7)
    top_rows = (14, 10, 5, 0)[sand]
    bottom_rows = (0, 5, 10, 14)[sand]
    for y in range(31 - top_rows + 1, 32):
        w = half_width(y) - 1
        for x in range(32 - w, 32 + w):
            img[y][x] = 11 if y == 32 - top_rows else (9 if x > 32 + w // 2 else 10)
    for i in range(bottom_rows):
        y = 50 - i
        w = half_width(y) - 1
        # a heap: the upper rows are narrower
        w = min(w, max(2, round((bottom_rows - i) * 1.6) + 2))
        for x in range(32 - w, 32 + w):
            img[y][x] = 11 if i == bottom_rows - 1 else (9 if x > 32 + w // 2 else 10)
    if 0 < sand < 3:
        for y in range(32, 51 - bottom_rows):
            put(img, 31 + (y + sand) % 2, y, 11)
            put(img, 32 - (y + sand) % 2, y, 10 if y % 3 else 0)
    for x0 in (11, 49):
        rect(img, x0, 12, x0 + 3, 51, 3)
        rect(img, x0, 12, x0, 51, 4)
        rect(img, x0 + 3, 12, x0 + 3, 51, 2)
        for y in range(14, 50, 6):
            rect(img, x0, y, x0 + 3, y + 1, 2)
            rect(img, x0, y, x0 + 1, y, 4)
    plate(img, 4)
    plate(img, 52)
    for y0 in (6, 54):  # a red gem in each plate
        rect(img, 29, y0, 34, y0 + 3, 12)
        rect(img, 30, y0, 31, y0 + 1, 13)
    outline(img)
    return img


def halo():
    img = canvas(64, 64)
    for y in range(64):
        for x in range(64):
            dx, dy = x - 31.5, y - 31.5
            r = math.hypot(dx, dy)
            a = math.atan2(dy, dx)
            if 27 <= r < 29:
                img[y][x] = 4
            elif 23 <= r < 24:
                img[y][x] = 15
            elif 29 <= r < 32 and int((a + math.pi) / (math.pi / 12)) % 2 == 0:
                img[y][x] = 15
    return img


def star(radius, core):
    img = canvas(16, 16)
    for i in range(-radius, radius + 1):
        c = core if abs(i) <= radius // 2 else 4
        put(img, 8 + i, 8, c)
        put(img, 8, 8 + i, c)
    for i in range(-(radius // 2), radius // 2 + 1):
        put(img, 8 + i, 8 + i, 11)
        put(img, 8 + i, 8 - i, 11)
    rect(img, 7, 7, 9, 9, 5)
    return img


def arrow():
    img = canvas(16, 16)
    for y in range(2, 8):
        for x in range(8 - (y - 1), 8 + (y - 1)):
            img[y][x] = 4 if x < 8 else 3
    rect(img, 5, 8, 7, 13, 4)
    rect(img, 8, 8, 10, 13, 3)
    outline(img)
    return img


def ring(radius, thickness, c1, c2):
    img = canvas(32, 32)
    for y in range(32):
        for x in range(32):
            # flattened, so it reads as lying on the card
            r = math.hypot(x - 15.5, (y - 15.5) * 1.5)
            if radius - thickness <= r < radius:
                img[y][x] = c1 if (x + y) % 2 else c2
    return img


GRAPHICS = [
    ("Glass0", hourglass(0)), ("Glass1", hourglass(1)),
    ("Glass2", hourglass(2)), ("Glass3", hourglass(3)),
    ("Halo", halo()),
    ("StarSmall", star(3, 11)), ("StarMid", star(5, 4)), ("StarBig", star(7, 5)),
    ("Arrow", arrow()),
    ("RingSmall", ring(10, 4, 5, 4)), ("RingBig", ring(16, 3, 4, 15)),
]


def tiles(img):
    out = []
    for ty in range(len(img) // 8):
        for tx in range(len(img[0]) // 8):
            for y in range(8):
                row = img[ty * 8 + y][tx * 8:tx * 8 + 8]
                out += [row[i] | row[i + 1] << 4 for i in range(0, 8, 2)]
    return out


def main():
    lines = [
        "/* Generated by tools/mods/gen_hourglass_gfx.py. Do not edit. */",
        '#include "global.h"',
        '#include "card_anim.h"',
        '#include "card_anim_hourglass.h"',
        "",
        "const u16 gHourglassAnimPalette[16] = {",
        "  " + ", ".join(f"0x{(r >> 3) | (g >> 3) << 5 | (b >> 3) << 10:04X}"
                         for r, g, b in PALETTE) + ",",
        "};",
    ]
    for name, img in GRAPHICS:
        data = tiles(img)
        lines += ["", f"static const u8 __attribute__((aligned(4))) sTiles{name}[] = {{"]
        for i in range(0, len(data), 16):
            lines.append("  " + ", ".join(f"0x{v:02X}" for v in data[i:i + 16]) + ",")
        lines += ["};", f"const struct CardAnimGfx gHourglassAnim{name} = "
                  f"{{sTiles{name}, {len(img[0]) // 8}, {len(img) // 8}}};"]
    open(OUT, "w").write("\n".join(lines) + "\n")
    with open("src/mods/card_anim_hourglass.h", "w") as f:
        f.write("/* Generated by tools/mods/gen_hourglass_gfx.py. Do not edit. */\n")
        f.write('#include "card_anim.h"\n\n')
        f.write("extern const u16 gHourglassAnimPalette[16];\n")
        for name, _ in GRAPHICS:
            f.write(f"extern const struct CardAnimGfx gHourglassAnim{name};\n")

    if len(sys.argv) > 1:
        from PIL import Image
        sheet = Image.new("RGB", (66 * 6, 66 * 2), (60, 48, 40))
        for n, (_, img) in enumerate(GRAPHICS):
            for y, row in enumerate(img):
                for x, c in enumerate(row):
                    if c:
                        sheet.putpixel((n % 6 * 66 + x, n // 6 * 66 + y), PALETTE[c])
        sheet.resize((sheet.width * 4, sheet.height * 4), Image.NEAREST).save(sys.argv[1])


if __name__ == "__main__":
    main()
