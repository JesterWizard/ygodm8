#!/usr/bin/env python3
"""Save a card's 80x80 art as a PNG, to trace animation parts on.

Usage: dump_card_art.py CARD_ID out.png [rom] (needs Pillow and a built
ygodm8.gba with its .elf, run from the repository root)
"""
import struct
import subprocess
import sys

from PIL import Image


def symbols(elf):
    out = subprocess.run(["arm-none-eabi-nm", elf], check=True,
                         capture_output=True, text=True).stdout
    return {f[2]: int(f[0], 16) for f in map(str.split, out.splitlines())
            if len(f) == 3}


def huffman(rom, at):
    """The GBA BIOS HuffUnComp format."""
    header = struct.unpack_from("<I", rom, at)[0]
    bits, size = header & 0xF, header >> 8
    root = at + 5
    stream = at + 4 + (rom[at + 4] + 1) * 2
    out, half, node = [], [], root
    while len(out) < size:
        word = struct.unpack_from("<I", rom, stream)[0]
        stream += 4
        for shift in range(31, -1, -1):
            side = word >> shift & 1
            value = rom[node]
            child = (node & ~1) + (value & 0x3F) * 2 + 2 + side
            if value & (0x40 if side else 0x80):
                if bits == 8:
                    out.append(rom[child])
                else:
                    half.append(rom[child])
                    if len(half) == 2:
                        out.append(half[0] | half[1] << 4)
                        half = []
                node = root
                if len(out) >= size:
                    break
            else:
                node = child
    return out


def main():
    card, path = int(sys.argv[1], 0), sys.argv[2]
    rom = open(sys.argv[3] if len(sys.argv) > 3 else "ygodm8.gba", "rb").read()
    table = symbols("ygodm8.elf")
    art, palette = (struct.unpack_from("<I", rom, table[name] - 0x08000000 + card * 4)[0]
                    - 0x08000000 for name in ("gCardArts", "gCardArtPalettes"))
    data = huffman(rom, art)
    colors = [struct.unpack_from("<H", rom, palette + i * 2)[0] for i in range(64)]

    def at(x, y):
        return (y // 8 * 10 + x // 8) * 64 + y % 8 * 8 + x % 8

    image = Image.new("RGB", (80, 80))
    for y in range(80):
        value = 0
        for x in range(80):
            value = (value + data[at(x, y)]) & 0xFF
            c = colors[value % 64]
            image.putpixel((x, y), tuple((c >> s & 31) * 8 for s in (0, 5, 10)))
    image.save(path)


if __name__ == "__main__":
    main()
