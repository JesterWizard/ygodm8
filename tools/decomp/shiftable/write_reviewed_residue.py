#!/usr/bin/env python3
"""Write tools/decomp/shiftable/reviewed_residue.txt from the current tree.

Policy (docs/shiftable-rom-todo.md, task 6a): an isolated fixed-other word
(a run of one word) is accepted as data by its value. A fixed-symbol word
whose value equals a symbol by coincidence is accepted as data too. Words in
runs of two or more fixed-other words are NOT accepted: they need their owner
type (task 6b) and stay unreviewed, so shift_check.py fails on them.

Blocked fixed-symbol words are literal pool entries in code. Their values are
real ROM pointers, so they must be converted by a C change (the literal would
otherwise change codegen). They are never written to the list.

Run from the repo root after `make` (retail ELF) and after
residue_symbols.py has written shiftable-work/shift_built.gba.

  python3 tools/decomp/shiftable/write_reviewed_residue.py
"""
import os
import struct
import subprocess

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
RETAIL_BASE = 0x08000000
ROM_LEN = 0x01000000
SHIFT = 0x00800000

# Fixed-symbol words that are code literal pool entries pointing at ROM data
# or code. Converting them needs a C change first (task 4): not data.
BLOCKED = {
    0x0801C568: "gTargetedSlashState literal in src/monster_attack_screen.c",
    0x0801C5C0: "gTargetedSlashState literal in src/monster_attack_screen.c",
    0x080236A8: "gLinkDuelSpriteGroupIndices literal in src/duel/duel_main.c",
    0x08023718: "gLinkDuelItemIndexTable literal in src/duel/duel_main.c",
    0x080587E1: "non-global label in asm/code_80584B4.s (needs a .global)",
}


def retail_symbol_addresses():
    out = subprocess.run(["arm-none-eabi-nm", os.path.join(ROOT, "ygodm8.elf")],
                         capture_output=True, text=True).stdout
    addrs = set()
    for line in out.splitlines():
        p = line.split()
        if len(p) == 3 and p[1] != "A":
            a = int(p[0], 16) & ~1
            if a != 0x08000000:
                addrs.add(a)
    return addrs


def main():
    retail = open(os.path.join(ROOT, "baserom.gba"), "rb").read()
    shifted = open(os.path.join(ROOT, "shiftable-work", "shift_built.gba"), "rb").read()
    syms = retail_symbol_addresses()
    n = min(len(retail), len(shifted))
    fs, fo = [], []   # retail addresses
    for off in range(0, n - 3, 4):
        r = struct.unpack_from("<I", retail, off)[0]
        s = struct.unpack_from("<I", shifted, off)[0]
        if r != s or not (RETAIL_BASE <= r < RETAIL_BASE + ROM_LEN):
            continue
        addr = RETAIL_BASE + off
        if (r & ~1) in syms:
            fs.append(addr)
        else:
            fo.append(addr)
    fo_set = set(fo)
    singles = []
    runs_words = 0
    for a in fo:
        if (a - 4) not in fo_set and (a + 4) not in fo_set:
            singles.append(a)
        else:
            runs_words += 1
    blocked = [a for a in fs if a in BLOCKED]
    fs_ok = [a for a in fs if a not in BLOCKED]

    path = os.path.join(ROOT, "tools", "decomp", "shiftable", "reviewed_residue.txt")
    with open(path, "w") as f:
        f.write("# Reviewed residue for shift_check.py (task 6a: value-based data).\n")
        f.write("# fs 0xADDR: fixed-symbol word, value equals a symbol by coincidence; data.\n")
        f.write("# fo 0xADDR: isolated fixed-other word (run of one); data by value.\n")
        f.write("# Runs of two or more fixed-other words are NOT listed here: they\n")
        f.write("# need their owner type (task 6b). Addresses are retail addresses.\n")
        f.write("# Regenerate: python3 tools/decomp/shiftable/write_reviewed_residue.py\n")
        for a in fs_ok:
            f.write(f"fs 0x{a:08X}\n")
        for a in singles:
            f.write(f"fo 0x{a:08X}\n")
    print(f"fixed-symbol={len(fs)} reviewed-fs={len(fs_ok)} blocked-fs={len(blocked)}")
    print(f"fixed-other={len(fo)} reviewed-fo(isolated)={len(singles)} unreviewed-fo(runs)={runs_words}")
    for a in blocked:
        print(f"  blocked 0x{a:08X}: {BLOCKED[a]}")


if __name__ == "__main__":
    main()
