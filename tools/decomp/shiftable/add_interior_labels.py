#!/usr/bin/env python3
"""Make global labels at interior ROM addresses inside data/*.s incbin items.

Used for interior pointers (task 4/6): a ROM word that points into the middle
of a data blob is not a symbol address, so the converter cannot label it. This
splits the incbin piece that contains the address and adds
`.global gDataPtr_XXXXXXXX` there, so a `.4byte` reference can use it.

The address must lie in an incbin item of data/*.s with a known start (the
item must start after a label). The label is named gDataPtr_<addr:08X>, the
same as the converter's naming. Byte-identical by construction: incbin
pieces are split, not changed.

Usage: add_interior_labels.py 0x08C91976 0x0849C601 ...
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
ROM_LEN = os.path.getsize(os.path.join(ROOT, "baserom.gba"))
simple = re.compile(r'^(\s*)\.incbin\s+"baserom\.gba"\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*$')
label_re = re.compile(r'^([A-Za-z_][\w.]*):\s*$')


def find_item(lines, addr):
    """Return (line index, rom_off, size, ind) for the incbin containing addr."""
    base = addr - 0x08000000
    for i, l in enumerate(lines):
        m = simple.match(l)
        if not m:
            continue
        off, size = int(m.group(2), 0), int(m.group(3), 0)
        if off <= base < off + size:
            return i, off, size, m.group(1)
    return None


def main(argv):
    addrs = sorted({int(a, 16) for a in argv})
    for addr in addrs:
        if not (0x08000000 <= addr < 0x08000000 + ROM_LEN):
            sys.exit(f"0x{addr:08X} is outside the retail ROM window")
        done = False
        for path in sorted(glob.glob(os.path.join(ROOT, "data", "*.s"))):
            lines = open(path).read().split("\n")
            if f"gDataPtr_{addr:08X}:" in "\n".join(lines):
                print(f"0x{addr:08X}: label already in {os.path.basename(path)}")
                done = True
                break
            hit = find_item(lines, addr)
            if hit is None:
                continue
            i, off, size, ind = hit
            name = f"gDataPtr_{addr:08X}"
            base = addr - 0x08000000
            if base == off:
                # Item already starts here: label before it.
                lines[i:i] = [f"{ind}.global {name}", f"{name}:"]
            else:
                head = base - off
                tail = size - head
                lines[i:i + 1] = [
                    f'{ind}.incbin "baserom.gba", 0x{off:X}, 0x{head:X}',
                    f"{ind}.global {name}",
                    f"{name}:",
                    f'{ind}.incbin "baserom.gba", 0x{base:X}, 0x{tail:X}',
                ]
            open(path, "w").write("\n".join(lines))
            print(f"0x{addr:08X}: label {name} in {os.path.basename(path)}")
            done = True
            break
        if not done:
            print(f"0x{addr:08X}: no incbin item in data/*.s covers this address (not labelled)")


if __name__ == "__main__":
    main(sys.argv[1:])
