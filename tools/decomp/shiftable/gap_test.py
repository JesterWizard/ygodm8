#!/usr/bin/env python3
"""Check that code and data can change size.

Builds the ROM twice (with the mods on, where the tree has them): as is, and with random padding between every data
block and before the code. Both run the same random input in mGBA, and every
video frame must match. A frame that differs points to a pointer that did not
follow its target, or to a table split across two objects.

Needs libmgba-dev. Run from the repo root:
  python3 tools/decomp/shiftable/gap_test.py [--seeds 4] [--frames 20000]
"""
import argparse
import os
import random
import re
import shutil
import subprocess
import sys

WORK = "shiftable-work"
MODS = os.path.exists("include/mods.h")
MAKE = ["make"] + (["MODS=1"] if MODS else [])
ROM = "ygodm8_mods.gba" if MODS else "ygodm8.gba"
BLOCK = re.compile(r"^([ \t]+)(?:data|src|\*lib)\S*\(\S+\);", re.M)


def sh(*cmd):
    return subprocess.run(cmd, check=True, capture_output=True, text=True).stdout


def gapped_script(seed):
    rng = random.Random(seed)
    text = open("ldscript.ld").read()
    start = text.index("        /*.rodata*/")
    end = text.index("    __append_end = .;")
    data = BLOCK.sub(lambda m: f"{m[1]}. = . + {rng.randrange(1, 200) * 4:#x};\n{m[0]}", text[start:end])
    head = text[:start].replace("        asm/crt0.o(.text);\n",
                                "        asm/crt0.o(.text);\n        . = . + 0x1204;\n")
    return head + data + text[end:]


def build(name, script):
    sh(*MAKE, f"LDSCRIPT={script}")
    rom = f"{WORK}/{name}.gba"
    shutil.copy(ROM, rom)
    return rom


def input_script(seed, frames):
    rng = random.Random(seed)
    keys = [0x1] * 8 + [0x2, 0x8, 0x10, 0x20, 0x40, 0x40, 0x80, 0x80, 0x4, 0x100, 0x200]
    path = f"{WORK}/input{seed}.txt"
    with open(path, "w") as f:
        frame = 60
        while frame < frames:
            key = 0x8 if frame < 900 and rng.random() < 0.5 else rng.choice(keys)
            hold = rng.randint(2, 40) if key & 0xF0 else 3
            f.write(f"{frame} {key:04x}\n{frame + hold} 0000\n")
            frame += hold + rng.randint(4, 30)
    return path


def video(rom, frames, script):
    out = sh(f"{WORK}/mgba_frames", rom, str(frames), script)
    return [line.split()[1] for line in out.splitlines() if line[:1].isdigit()]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--seeds", type=int, default=4)
    ap.add_argument("--frames", type=int, default=20000)
    args = ap.parse_args()
    os.makedirs(WORK, exist_ok=True)
    sh("cc", "-O2", "-o", f"{WORK}/mgba_frames", "tools/decomp/shiftable/mgba_frames.c", "-lmgba")
    with open(f"{WORK}/gap.ld", "w") as f:
        f.write(gapped_script(1))
    gapped = build("gapped", f"{WORK}/gap.ld")
    # The generated script has to be remade when LDSCRIPT changes back.
    os.utime("ldscript.ld")
    plain = build("plain", "ldscript.ld")
    failed = 0
    for seed in range(1, args.seeds + 1):
        script = input_script(seed, args.frames)
        a, b = video(plain, args.frames, script), video(gapped, args.frames, script)
        diff = [i for i in range(args.frames) if a[i] != b[i]]
        failed += bool(diff)
        print(f"seed {seed}: {len(diff)} differing frames" + (f", first {diff[0]}" if diff else ""))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
