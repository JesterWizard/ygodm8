#!/usr/bin/env python3
"""Emit retail-format C byte arrays for a custom card's texts.

Ported from the old-mods template: name/description/activation texts are
$0-$4 language segments in the retail text encoding (ASCII-mapped glyphs,
#0 line break, #2/#3 card-name tokens in activation texts). Unlike a raw
long sentence, lines are wrapped at word boundaries (28 columns, the
textbox width) and padded with spaces to the full width, as retail texts
are, so the renderer never splits a word and no remnant of the previous
textbox content shows. The activation text ends with a blank padded line
for the same reason.

Usage: build_card_text.py <name> <description> <activation-sentence>
Prints the three C arrays for src/mods/custom_cards.c.
"""
import sys
import textwrap

WIDTH = 28


def wrap_words(text: str, width: int = WIDTH) -> list[str]:
    return textwrap.wrap(text, width=width, break_long_words=False, break_on_hyphens=False)


def pad(line: str) -> str:
    return line.ljust(WIDTH)


def fmt_bytes(data: bytes) -> str:
    lines = []
    for i in range(0, len(data), 16):
        lines.append("    " + ",".join(f"0x{b:02X}" for b in data[i:i + 16]) + ",")
    return "\n".join(lines)


def name_blob(name: str) -> bytes:
    out = bytearray()
    for lang in range(5):
        out += f"${lang}{name}".encode()
    out.append(0)
    return bytes(out)


def description_blob(text: str) -> bytes:
    # The detail renderer splits the text into pages at '^' (the digit after
    # the first '^' is the page count), inserts a separator after the 12th
    # source char of a page, and wraps visually at the panel width. Lay the
    # text out as alternating 12/8-char word-wrapped lines (padded), two
    # lines per page: the separator lands in the first line's padding, and
    # the pair fills exactly one visual row, so breaks always land after a
    # complete word, never mid-word.
    words = text.split(" ")
    lines: list[str] = []
    idx = 0
    while idx < len(words):
        width = 12 if len(lines) % 2 == 0 else 8
        if len(words[idx]) > width:
            if width == 8:
                lines.append("".ljust(8))
                continue
            lines.append(words[idx].ljust(12))
            idx += 1
            continue
        line = ""
        while idx < len(words) and (not line or len(line) + 1 + len(words[idx]) <= width):
            if line and len(words[idx]) > width:
                break
            line = words[idx] if not line else line + " " + words[idx]
            idx += 1
        lines.append(line.ljust(width))
    pages = ["".join(lines[i:i + 2]) for i in range(0, len(lines), 2)]
    body = f"^{len(pages)}" + "^".join(pages) + "^"
    out = bytearray([0x81, 0x40])
    for lang in range(5):
        out += f"${lang}{body}".encode()
    out.append(0)
    return bytes(out)


def activation_blob(sentence: str) -> bytes:
    # Retail trap-activation shape: "The trap was" / <trap>.<attacker> /
    # wrapped effect sentence, waits (#1) after the trap name sentence and
    # at the end. Lines are padded to full width so no remnant of the
    # previous textbox content survives on the lines we use, plus one
    # trailing blank padded line for the line below.
    lines = wrap_words(sentence)
    out = bytearray()
    for lang in range(6):
        out += f"${lang}".encode()
        out += pad("The trap was").encode() + b"#0"
        out += b"#2.#1#3#0"
        for line in lines:
            out += pad(line).encode() + b"#0"
        out += pad("").encode()
    # Retail activation texts end with a $6 terminator segment and a final
    # wait token; without them the language scan at the $1 segment marches
    # past the terminating NUL forever and the textbox never closes.
    out += b"$6#1"
    out.append(0)
    return bytes(out)


def main() -> None:
    if len(sys.argv) != 4:
        sys.exit("usage: build_card_text.py <name> <description> <activation-sentence>")
    name, desc, sentence = sys.argv[1:4]
    print("const u8 gMagicCylinderName[] =")
    print("{")
    print(fmt_bytes(name_blob(name)))
    print("};\n")
    print("const u8 gMagicCylinderDescription[] =")
    print("{")
    print(fmt_bytes(description_blob(desc)))
    print("};\n")
    print("const u8 gMagicCylinderActivationText[] =")
    print("{")
    print(fmt_bytes(activation_blob(sentence)))
    print("};")


if __name__ == "__main__":
    main()
