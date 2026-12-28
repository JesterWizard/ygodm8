#!/usr/bin/env python3
"""Point the numeric ROM addresses in compiled assembly at their symbols.

A few functions only match retail when their C writes a data address as a
number, and a number does not follow the data when the ROM changes size.
This rewrites the literal pool word the compiler emitted, after compiling:
the retail bytes are the same, and the linker now moves the word.

Usage: symbolize_literals.py <source.c> <compiled.s>
Exits with an error if a listed address is missing, or if the file has a new
numeric ROM address that is not listed.
"""
import re
import sys

LITERALS = {
    "src/trade_menu.c": {
        0x080DDF7C: "gRomPtr_36+0x30",
        0x080DDB6C: "gTradeTextTilesJ+0x190",
        0x080DDDD8: "gTradeTextTilesJ+0x3FC",
        0x08A396EC: "gTitleBgRowsG+0x960",
        0x08A3C184: "gTitleBlobA+0x4B0",
    },
    "src/duel/duel_main.c": {
        0x080C184B: "gLinkDuelSpriteGroupIndices",
        0x080C1844: "gLinkDuelItemIndexTable",
    },
}


def main():
    source, path = sys.argv[1:3]
    table = LITERALS[source]
    found = set()

    def replace(m):
        value = int(m[2], 0) & 0xFFFFFFFF
        if value in table:
            found.add(value)
            return m[1] + table[value]
        if 0x08001000 <= value < 0x0A000000:
            sys.exit(f"{source}: ROM address {value:#010x} has no symbol in {__file__}")
        return m[0]

    text = open(path).read()
    text = re.sub(r"(\.word[ \t]+)(-?(?:0x[0-9a-fA-F]+|\d+))\b", replace, text)
    missing = [f"{v:#010x}" for v in table if v not in found]
    if missing:
        sys.exit(f"{source}: not in the compiled code: {', '.join(missing)}")
    open(path, "w").write(text)


if __name__ == "__main__":
    main()
