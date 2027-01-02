#!/usr/bin/env python3
"""Build a card's 24x24 mini art (.8bpp, LZ77-ready) from its big art.

Adapted from old-mods' tools/add_card_art.py make_paletted_mini: vanilla
minis are 24x24 8bpp with a 1px outline of palette index 159 (the darkest
colour in the shared mini palette) and the art in the inner 22x22. The
160-colour palette is read from baserom.gba's gMiniCardPalette
(data/data4.s), the same table CopyMiniCardPalette loads at runtime, so
indices above 159 would read garbage and are remapped to 159. Palette
index 0 is forced transparent by trunk/shop, so opaque art pixels are
remapped off it to the nearest other colour.

Usage: build_mini_art.py <big.png> <out.8bpp> [baserom.gba]
"""
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from PIL import Image

MINI_PALETTE_OFFSET = 0x9A781C  # gMiniCardPalette in baserom.gba (data4.s)
MINI_PALETTE_COLORS = 160


def load_mini_palette(baserom: Path) -> list[tuple[int, int, int]]:
    data = baserom.read_bytes()
    raw = data[MINI_PALETTE_OFFSET:MINI_PALETTE_OFFSET + MINI_PALETTE_COLORS * 2]
    colors = []
    for i in range(MINI_PALETTE_COLORS):
        v = struct.unpack_from("<H", raw, i * 2)[0]
        colors.append(((v & 31) * 8, ((v >> 5) & 31) * 8, ((v >> 10) & 31) * 8))
    return colors


def make_paletted_mini(big_png: Path, palette: list[tuple[int, int, int]]) -> Image.Image:
    image = Image.open(big_png).convert("RGBA")
    image = image.resize((22, 22), Image.Resampling.LANCZOS).convert("RGBA")

    palette_data: list[int] = []
    for r, g, b in palette:
        palette_data.extend([r, g, b])
    palette_data.extend([0, 0, 0] * (256 - len(palette)))
    pal_img = Image.new("P", (1, 1))
    pal_img.putpalette(palette_data)

    quantized = image.convert("RGB").quantize(palette=pal_img, dither=Image.Dither.NONE)
    # Indices >=160 are the padded black entries; runtime only loads 0-159.
    lut = list(range(160)) + [159] * (256 - 160)
    quantized = quantized.point(lut)

    rgb_px = image.convert("RGB").load()
    art_px = quantized.load()
    for y in range(22):
        for x in range(22):
            if art_px[x, y] != 0:
                continue
            r, g, b = rgb_px[x, y]
            best_index, best_distance = 1, float("inf")
            for index in range(1, 160):
                pr, pg, pb = palette[index]
                distance = (r - pr) ** 2 + (g - pg) ** 2 + (b - pb) ** 2
                if distance < best_distance:
                    best_index, best_distance = index, distance
            art_px[x, y] = best_index

    mini = Image.new("P", (24, 24))
    mini.putpalette(palette_data)
    mini_px = mini.load()
    for y in range(24):
        for x in range(24):
            mini_px[x, y] = 159
    for y in range(22):
        for x in range(22):
            mini_px[x + 1, y + 1] = art_px[x, y]
    assert all(mini_px[x, 0] == 159 and mini_px[x, 23] == 159 for x in range(24))
    assert all(mini_px[0, y] == 159 and mini_px[23, y] == 159 for y in range(24))
    return mini


def main() -> None:
    if len(sys.argv) not in (3, 4):
        sys.exit("usage: build_mini_art.py <big.png> <out.8bpp> [baserom.gba]")
    big_png = Path(sys.argv[1])
    out_8bpp = Path(sys.argv[2])
    baserom = Path(sys.argv[3]) if len(sys.argv) == 4 else Path("baserom.gba")
    palette = load_mini_palette(baserom)
    mini = make_paletted_mini(big_png, palette)
    with tempfile.TemporaryDirectory(prefix="mini_build_") as tmp:
        mini_png = Path(tmp) / "mini.png"
        mini.save(mini_png)
        subprocess.run(["tools/gbagfx/gbagfx", str(mini_png), str(out_8bpp)], check=True)


if __name__ == "__main__":
    main()
