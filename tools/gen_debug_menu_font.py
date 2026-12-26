#!/usr/bin/env python3
"""Generate build/data/debug_menu_font.h from the pixel art below.

Adapted from sigma_star_saga's tools/gen_debug_menu_font.py (same project
lineage, reuse is intended): the L+R debug menu in src/ram_display.c renders
a proportional font into its panel bitmap. Each glyph is up to 8 pixels wide
and 9 rows tall: rows 0-6 are the cap height, rows 7-8 the descender. In the
output every row is already a 4bpp nibble mask (0xF per lit pixel, pixel 0 in
the low nibble), so the renderer can AND/OR it straight into a tile row.

Codes below 0x20 are UI icons (button discs, chevrons, scroll arrows);
0x08 (dot) is unused by gx but kept for table compatibility.

    python3 tools/gen_debug_menu_font.py <output.h>
"""
from __future__ import annotations

from pathlib import Path

ROWS = 9
OUT = Path("build/data/debug_menu_font.h")

# Icons. Button discs are drawn as a filled disc plus a cut-out letter.
ICON_DISC = 0x01
ICON_LETTER_A = 0x02
ICON_LETTER_B = 0x03
ICON_CHEVRON = 0x04
ICON_CURSOR = 0x05
ICON_ARROW_UP = 0x06
ICON_ARROW_DOWN = 0x07
ICON_DOT = 0x08
ICON_LETTER_L = 0x09
ICON_LETTER_R = 0x0A
ICON_CHEVRON_LEFT = 0x0B

GLYPHS: dict[int | str, str] = {
    ICON_DISC: """
        ..###..
        .#####.
        #######
        #######
        #######
        .#####.
        ..###..
    """,
    ICON_LETTER_A: """
        .#.
        #.#
        ###
        #.#
        #.#
    """,
    ICON_LETTER_B: """
        ##.
        #.#
        ##.
        #.#
        ##.
    """,
    ICON_LETTER_L: """
        #..
        #..
        #..
        #..
        ###
    """,
    ICON_LETTER_R: """
        ##.
        #.#
        ##.
        #.#
        #.#
    """,
    ICON_CHEVRON: """
        ....
        #...
        ##..
        .##.
        ..##
        .##.
        ##..
        #...
    """,
    ICON_CHEVRON_LEFT: """
        ....
        ...#
        ..##
        .##.
        ##..
        .##.
        ..##
        ...#
    """,
    ICON_CURSOR: """
        ....
        #...
        ##..
        ###.
        ####
        ###.
        ##..
        #...
    """,
    ICON_ARROW_UP: """
        ..#..
        .###.
        #####
    """,
    ICON_ARROW_DOWN: """
        #####
        .###.
        ..#..
    """,
    ICON_DOT: """
        ..
        ..
        ..
        ##
        ##
    """,
    " ": """
        ...
    """,
    "A": """
        .###.
        #...#
        #...#
        #####
        #...#
        #...#
        #...#
    """,
    "B": """
        ####.
        #...#
        #...#
        ####.
        #...#
        #...#
        ####.
    """,
    "C": """
        .###.
        #...#
        #....
        #....
        #....
        #...#
        .###.
    """,
    "D": """
        ####.
        #...#
        #...#
        #...#
        #...#
        #...#
        ####.
    """,
    "E": """
        #####
        #....
        #....
        ####.
        #....
        #....
        #####
    """,
    "F": """
        #####
        #....
        #....
        ####.
        #....
        #....
        #....
    """,
    "G": """
        .###.
        #...#
        #....
        #.###
        #...#
        #...#
        .####
    """,
    "H": """
        #...#
        #...#
        #...#
        #####
        #...#
        #...#
        #...#
    """,
    "I": """
        ###
        .#.
        .#.
        .#.
        .#.
        .#.
        ###
    """,
    "J": """
        ..###
        ...#.
        ...#.
        ...#.
        #..#.
        #..#.
        .##..
    """,
    "K": """
        #...#
        #..#.
        #.#..
        ##...
        #.#..
        #..#.
        #...#
    """,
    "L": """
        #....
        #....
        #....
        #....
        #....
        #....
        #####
    """,
    "M": """
        #.....#
        ##...##
        #.#.#.#
        #..#..#
        #.....#
        #.....#
        #.....#
    """,
    "N": """
        #...#
        ##..#
        #.#.#
        #..##
        #...#
        #...#
        #...#
    """,
    "O": """
        .###.
        #...#
        #...#
        #...#
        #...#
        #...#
        .###.
    """,
    "P": """
        ####.
        #...#
        #...#
        ####.
        #....
        #....
        #....
    """,
    "Q": """
        .###.
        #...#
        #...#
        #...#
        #.#.#
        #..#.
        .##.#
    """,
    "R": """
        ####.
        #...#
        #...#
        ####.
        #.#..
        #..#.
        #...#
    """,
    "S": """
        .###.
        #...#
        #....
        .###.
        ....#
        #...#
        .###.
    """,
    "T": """
        #####
        ..#..
        ..#..
        ..#..
        ..#..
        ..#..
        ..#..
    """,
    "U": """
        #...#
        #...#
        #...#
        #...#
        #...#
        #...#
        .###.
    """,
    "V": """
        #...#
        #...#
        #...#
        #...#
        .#.#.
        .#.#.
        ..#..
    """,
    "W": """
        #.....#
        #.....#
        #.....#
        #..#..#
        #.#.#.#
        ##...##
        #.....#
    """,
    "X": """
        #...#
        #...#
        .#.#.
        ..#..
        .#.#.
        #...#
        #...#
    """,
    "Y": """
        #...#
        #...#
        .#.#.
        ..#..
        ..#..
        ..#..
        ..#..
    """,
    "Z": """
        #####
        ....#
        ...#.
        ..#..
        .#...
        #....
        #####
    """,
    "a": """
        .....
        .....
        .###.
        ....#
        .####
        #...#
        .####
    """,
    "b": """
        #....
        #....
        ####.
        #...#
        #...#
        #...#
        ####.
    """,
    "c": """
        ....
        ....
        .###
        #...
        #...
        #...
        .###
    """,
    "d": """
        ....#
        ....#
        .####
        #...#
        #...#
        #...#
        .####
    """,
    "e": """
        .....
        .....
        .###.
        #...#
        #####
        #....
        .###.
    """,
    "f": """
        ..##
        .#..
        ####
        .#..
        .#..
        .#..
        .#..
    """,
    "g": """
        .....
        .....
        .####
        #...#
        #...#
        #...#
        .####
        ....#
        .###.
    """,
    "h": """
        #....
        #....
        ####.
        #...#
        #...#
        #...#
        #...#
    """,
    "i": """
        #
        .
        #
        #
        #
        #
        #
    """,
    "j": """
        ..#
        ...
        ..#
        ..#
        ..#
        ..#
        ..#
        ..#
        ##.
    """,
    "k": """
        #...
        #...
        #..#
        #.#.
        ##..
        #.#.
        #..#
    """,
    "l": """
        #.
        #.
        #.
        #.
        #.
        #.
        .#
    """,
    "m": """
        .......
        .......
        ###.##.
        #..#..#
        #..#..#
        #..#..#
        #..#..#
    """,
    "n": """
        .....
        .....
        ####.
        #...#
        #...#
        #...#
        #...#
    """,
    "o": """
        .....
        .....
        .###.
        #...#
        #...#
        #...#
        .###.
    """,
    "p": """
        .....
        .....
        ####.
        #...#
        #...#
        #...#
        ####.
        #....
        #....
    """,
    "q": """
        .....
        .....
        .####
        #...#
        #...#
        #...#
        .####
        ....#
        ....#
    """,
    "r": """
        ....
        ....
        #.##
        ##..
        #...
        #...
        #...
    """,
    "s": """
        .....
        .....
        .####
        #....
        .###.
        ....#
        ####.
    """,
    "t": """
        .#..
        .#..
        ####
        .#..
        .#..
        .#..
        ..##
    """,
    "u": """
        .....
        .....
        #...#
        #...#
        #...#
        #...#
        .####
    """,
    "v": """
        .....
        .....
        #...#
        #...#
        #...#
        .#.#.
        ..#..
    """,
    "w": """
        .......
        .......
        #.....#
        #..#..#
        #..#..#
        #..#..#
        .##.##.
    """,
    "x": """
        .....
        .....
        #...#
        .#.#.
        ..#..
        .#.#.
        #...#
    """,
    "y": """
        .....
        .....
        #...#
        #...#
        #...#
        #...#
        .####
        ....#
        .###.
    """,
    "z": """
        .....
        .....
        #####
        ...#.
        ..#..
        .#...
        #####
    """,
    "0": """
        .###.
        #...#
        #..##
        #.#.#
        ##..#
        #...#
        .###.
    """,
    "1": """
        .#.
        ##.
        .#.
        .#.
        .#.
        .#.
        ###
    """,
    "2": """
        .###.
        #...#
        ....#
        ..##.
        .#...
        #....
        #####
    """,
    "3": """
        .###.
        #...#
        ....#
        ..##.
        ....#
        #...#
        .###.
    """,
    "4": """
        ...#.
        ..##.
        .#.#.
        #..#.
        #####
        ...#.
        ...#.
    """,
    "5": """
        #####
        #....
        ####.
        ....#
        ....#
        #...#
        .###.
    """,
    "6": """
        .###.
        #....
        #....
        ####.
        #...#
        #...#
        .###.
    """,
    "7": """
        #####
        ....#
        ...#.
        ..#..
        ..#..
        ..#..
        ..#..
    """,
    "8": """
        .###.
        #...#
        #...#
        .###.
        #...#
        #...#
        .###.
    """,
    "9": """
        .###.
        #...#
        #...#
        .####
        ....#
        ....#
        .###.
    """,
    ".": """
        .
        .
        .
        .
        .
        .
        #
    """,
    ",": """
        ..
        ..
        ..
        ..
        ..
        .#
        .#
        #.
    """,
    ":": """
        .
        .
        #
        .
        .
        .
        #
    """,
    "!": """
        #
        #
        #
        #
        #
        .
        #
    """,
    "?": """
        .###.
        #...#
        ....#
        ..##.
        ..#..
        .....
        ..#..
    """,
    "-": """
        ...
        ...
        ...
        ###
    """,
    "+": """
        .....
        ..#..
        ..#..
        #####
        ..#..
        ..#..
    """,
    "/": """
        ..#
        ..#
        .#.
        .#.
        .#.
        #..
        #..
    """,
    "'": """
        #
        #
    """,
    "(": """
        .#
        #.
        #.
        #.
        #.
        #.
        .#
    """,
    ")": """
        #.
        .#
        .#
        .#
        .#
        .#
        #.
    """,
    "&": """
        .##..
        #..#.
        #.#..
        .#...
        #.#.#
        #..#.
        .##.#
    """,
    "#": """
        .#.#.
        .#.#.
        #####
        .#.#.
        #####
        .#.#.
        .#.#.
    """,
    "%": """
        ##..#
        ##.#.
        ..#..
        .#...
        #..##
        ...##
    """,
    "=": """
        ....
        ....
        ####
        ....
        ####
    """,
    "<": """
        ....
        ..##
        .#..
        #...
        .#..
        ..##
    """,
    ">": """
        ....
        ##..
        ..#.
        ...#
        ..#.
        ##..
    """,
    "_": """
        ....
        ....
        ....
        ....
        ....
        ....
        ....
        ####
    """,
}


def parse(art: str) -> tuple[int, list[int]]:
    lines = [ln.strip() for ln in art.strip("\n").splitlines()]
    lines = [ln for ln in lines if ln]
    if len(lines) > ROWS:
        raise ValueError(f"glyph has {len(lines)} rows, max {ROWS}")
    width = max(len(ln) for ln in lines)
    if width > 8:
        raise ValueError(f"glyph is {width} pixels wide, max 8")
    rows = []
    for ln in lines:
        bits = 0
        for x, ch in enumerate(ln):
            if ch == "#":
                bits |= 1 << x
            elif ch != ".":
                raise ValueError(f"bad pixel {ch!r}")
        rows.append(bits)
    rows += [0] * (ROWS - len(rows))
    return width, rows


def nibbles(bits: int) -> int:
    """Row bitmask (bit x = pixel x) -> 4bpp mask with 0xF in nibble x."""
    return sum(0xF << (4 * x) for x in range(8) if bits >> x & 1)


def main() -> None:
    import sys
    out_path = Path(sys.argv[1]) if len(sys.argv) > 1 else OUT
    table: dict[int, tuple[int, list[int]]] = {}
    for key, art in GLYPHS.items():
        code = key if isinstance(key, int) else ord(key)
        table[code] = parse(art)

    out = [
        "/* Generated by tools/gen_debug_menu_font.py -- do not edit. */",
        "/* Debug-menu proportional font, indexed by char code: { rows[9], width }.",
        " * Each row is a 4bpp nibble mask, pixel 0 in the low nibble. */",
        "",
    ]
    out.append("static const DebugGlyph sDebugFont[128] APPEND_RODATA = {")
    # Positional, not designated: src_custom/ is compiled by agbcc (C89).
    for code in range(128):
        width, rows = table.get(code, (0, [0] * ROWS))
        if code in table:
            label = repr(chr(code)) if 0x20 <= code < 0x7F else f"icon {code:#04x}"
        else:
            label = "unused"
        rowtxt = ", ".join(f"0x{nibbles(r):08X}" for r in rows)
        out.append(f"    {{ {{ {rowtxt} }}, {width} }}, /* 0x{code:02X} {label} */")
    out.append("};")
    out.append("")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(out) + "\n")
    print(f"wrote {out_path}")


if __name__ == "__main__":
    main()
