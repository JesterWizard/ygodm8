#!/usr/bin/env python3
"""Rewrite `.4byte ROM_BASE+off` as `.4byte symbol+delta`.

A ROM_BASE-relative word follows the ROM origin but not an insertion before
its target. A symbol-relative word follows both. A word whose target is inside
no data section is not a pointer (stat bytes that read like one), so it is
written back as a plain number.

Run after `make` at the retail origin (needs ygodm8.elf and ygodm8.map), then
`make compare`.
"""
import bisect
import glob
import re
import subprocess
import sys

BASE = 0x08000000
WORD = re.compile(r"\.4byte\s+(ROM_BASE)\+(0x[0-9A-Fa-f]+)")


def input_sections(path):
    """(start, end) for every input section placed in the ROM."""
    text = open(path).read()
    text = text[text.index("Linker script and memory map"):]
    pat = re.compile(r"^ (\.\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)$", re.M)
    out = []
    for m in pat.finditer(text):
        start, size = int(m[2], 16), int(m[3], 16)
        if size and BASE <= start < BASE + 0x1000000:
            out.append((start, start + size))
    return sorted(out)


def symbols(path):
    out = subprocess.check_output(["arm-none-eabi-nm", "-n", path], text=True)
    syms = []
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "TDRGW":
            syms.append((int(parts[0], 16), parts[2]))
    return syms


def main():
    sections = input_sections("ygodm8.map")
    starts = [s[0] for s in sections]
    syms = symbols("ygodm8.elf")
    addrs = [s[0] for s in syms]
    total = plain = 0
    for path in sorted(glob.glob("data/*.s")):
        def repl(m):
            nonlocal total, plain
            off = int(m[2], 16)
            if off == 0:  # the ROM header itself, which never moves
                return m[0]
            target = BASE + off
            start, end = sections[bisect.bisect_right(starts, target) - 1]
            i = bisect.bisect_right(addrs, target) - 1
            if not (start <= target < end) or addrs[i] < start or target < BASE + 0x5D2B0:
                plain += 1
                return f".4byte 0x{target:08X}"
            addr, name = syms[i]
            expr = name if target == addr else f"{name}+0x{target - addr:X}"
            total += 1
            return f".4byte {expr}"

        old = open(path).read()
        new = WORD.sub(repl, old)
        if new != old:
            open(path, "w").write(new)
    print(f"symbolized {total}, plain data {plain}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
