#!/usr/bin/env python3
"""Generate src/mods/debug_panel_font.inc from the pixel art below.

From the old mods' tools/gen_debug_menu_font.py. The debug menu's panel
(src/mods/debug_panel.c) draws with this proportional font. A glyph is up to 8
pixels wide and 9 rows tall: rows 0-6 are the cap height, rows 7-8 the
descender. In the output a row is a 4bpp nibble mask, 0xF per lit pixel with
pixel 0 in the low nibble, so it can be masked straight into a tile row.

Codes below 0x20 are icons: button discs, chevrons and arrows.

    python3 tools/mods/gen_debug_panel_font.py [output.inc]
"""
from __future__ import annotations

from pathlib import Path

ROWS = 9
OUT = Path("src/mods/debug_panel_font.inc")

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
        "/* Generated by tools/mods/gen_debug_panel_font.py; do not edit. */",
        "static const struct Glyph sFont[128] = {",
    ]
    for code in range(128):
        width, rows = table.get(code, (0, [0] * ROWS))
        if code not in table:
            label = "unused"
        elif 0x20 <= code < 0x7F:
            label = repr(chr(code))
        else:
            label = f"icon {code:#04x}"
        rowtxt = ", ".join(f"0x{nibbles(r):X}" for r in rows)
        out.append(f"  {{{{{rowtxt}}}, {width}}}, /* {label} */")
    out.append("};")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(out) + "\n")
    print(f"wrote {out_path}")


if __name__ == "__main__":
    main()
