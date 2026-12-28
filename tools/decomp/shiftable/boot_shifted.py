#!/usr/bin/env python3
"""Runtime check of a shifted, bootable image against retail (task 7).

Runs the retail ROM and the boot-stub shifted image through the same input
script for the same number of frames, using mgba_frames.c (libmgba C API),
and compares the per-frame video and IWRAM hashes. A pointer that the static
check missed shows up as a frame that differs.

Steps:
  1. make shifted-rom          (builds shiftable-work/ygodm8_shifted.gba)
  2. this script               (compiles mgba_frames, runs both ROMs)

Usage:
  python3 tools/decomp/shiftable/boot_shifted.py [--frames 900]
          [--retail ygodm8.gba] [--shifted shiftable-work/ygodm8_shifted.gba]

Exit 0 when every frame matches, 1 when any frame differs, 2 on a setup error.
The default input script presses Start and A at fixed frames so the title
screen, menus and a duel start are reached. Keep this separate from `make
compare`: it is a runtime check, not a byte check.
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
WORK = os.path.join(ROOT, "shiftable-work")
SRC = os.path.join(ROOT, "tools", "decomp", "shiftable", "mgba_frames.c")
BIN = os.path.join(WORK, "mgba_frames")
LINE = re.compile(r"^(\d+) ([0-9a-f]{8}) ([0-9a-f]{8})$")

# frame keymask (hex): 0008 Start, 0001 A, 0000 none. Repeats a press pattern.
DEFAULT_SCRIPT = [
    (0, 0x0000), (60, 0x0008), (62, 0x0000), (120, 0x0001), (122, 0x0000),
    (180, 0x0008), (182, 0x0000), (240, 0x0001), (242, 0x0000),
    (300, 0x0008), (302, 0x0000), (360, 0x0001), (362, 0x0000),
    (420, 0x0001), (422, 0x0000), (480, 0x0008), (482, 0x0000),
    (540, 0x0001), (542, 0x0000), (600, 0x0008), (602, 0x0000),
]


def compile_harness():
    if os.path.exists(BIN) and os.path.getmtime(BIN) >= os.path.getmtime(SRC):
        return
    cmd = ["cc", "-O2", "-o", BIN, SRC, "-I/usr/include", "-lmgba"]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit("cannot build mgba_frames:\n" + r.stderr)


def write_script(path):
    with open(path, "w") as f:
        for frame, keys in DEFAULT_SCRIPT:
            f.write(f"{frame} {keys:04x}\n")


def run(rom, frames, script, shift):
    # The harness hashes IWRAM with ROM-looking words unshifted. The SoundMainRAM
    # copy at 0x03000064 is code (two Thumb instructions), not a pointer, so it is
    # hashed raw. See mgba_frames.c (IWRAM_RAW).
    env = dict(os.environ, IWRAM_RAW="03000064")
    r = subprocess.run([BIN, rom, str(frames), script, hex(shift)], capture_output=True, text=True, env=env)
    rows = {}
    for line in r.stdout.splitlines():
        m = LINE.match(line)
        if m:
            rows[int(m.group(1))] = (m.group(2), m.group(3))
    if r.returncode != 0 or len(rows) != frames:
        sys.exit(f"run of {rom} stopped after {len(rows)} of {frames} frames (exit {r.returncode})")
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--frames", type=int, default=900)
    ap.add_argument("--retail", default=os.path.join(ROOT, "ygodm8.gba"))
    ap.add_argument("--shifted", default=os.path.join(WORK, "ygodm8_shifted.gba"))
    ap.add_argument("--shift", default="0x00800000")
    args = ap.parse_args()
    for p in (args.retail, args.shifted):
        if not os.path.exists(p):
            sys.exit(f"missing ROM: {p} (run make, or make shifted-rom)")
    os.makedirs(WORK, exist_ok=True)
    compile_harness()
    script = os.path.join(WORK, "boot_shifted_input.txt")
    write_script(script)

    shift = int(args.shift, 0)
    retail = run(args.retail, args.frames, script, 0)
    shifted = run(args.shifted, args.frames, script, shift)
    diff = [f for f in range(args.frames) if retail[f] != shifted[f]]
    print(f"frames={args.frames} differing={len(diff)}")
    if diff:
        f0 = diff[0]
        print(f"first difference at frame {f0}: retail video/iwram={retail[f0]} shifted={shifted[f0]}")
        return 1
    print("every frame matches (video and IWRAM hashes)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
