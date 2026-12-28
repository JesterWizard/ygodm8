#!/usr/bin/env python3
"""Make a bootable cartridge image from a shifted build (task 7).

The shifted ROM is linked at SHIFT_BASE (0x08800000). A cartridge maps file
offset 0 to 0x08000000, where the BIOS reads the header and enters. So the
shifted image must sit at file offset SHIFT (0x00800000), and the first
SHIFT bytes hold the header only:

  file 0x000000..0x0000BF  the shifted image's header (logo, title, checksum),
                           with the entry word changed to a branch straight
                           to the shifted entry at SHIFT_BASE + 0xC0
  file 0x000000..0x7FFFFF  otherwise 0xFF padding
  file 0x800000..          the shifted image, unchanged, to the end of the
                           32 MiB cartridge

No code stub is needed. The entry branch reaches the shifted crt0 directly, so
the boot path runs the same number of instructions as retail. A stub would add
cycles, and the game's VCOUNT waits would then exit at other iterations.

The complement checksum at 0xBD covers 0xA0..0xBC, and the logo is unchanged,
so the BIOS accepts the header.

Usage: make_boot_stub.py <shifted.gba> <out.gba> [--shift 0x00800000]
"""
import argparse
import struct
import sys

HEADER_LEN = 0xC0
CRT0_OFFSET = 0xC0  # the shifted image's entry code is at its start + 0xC0


def arm_branch(at: int, target: int) -> int:
    """ARM B instruction at address `at` that branches to `target`."""
    if target % 4 or at % 4:
        sys.exit("branch addresses must be word aligned")
    off = (target - (at + 8)) >> 2
    if not -(1 << 23) <= off < (1 << 23):
        sys.exit("branch out of range")
    return 0xEA000000 | (off & 0x00FFFFFF)


def build(shifted: bytes, shift: int) -> bytes:
    if len(shifted) < HEADER_LEN:
        sys.exit("shifted image is too short for a header")
    if shift % 0x10000:
        sys.exit("shift must be a multiple of 0x10000")
    base = 0x08000000 + shift
    head = bytearray(shifted[0:HEADER_LEN])
    # Entry word at 0x08000000 (file offset 0): branch into the shifted crt0.
    struct.pack_into("<I", head, 0, arm_branch(0x08000000, base + CRT0_OFFSET))
    out = bytearray(b"\xff") * shift
    out[0:HEADER_LEN] = head
    out += shifted
    # Pad to a power of two (32 MiB, the largest GBA cartridge) so every
    # address in the 0x08..0x09 window reads from the file, not open bus.
    size = 1
    while size < len(out):
        size <<= 1
    out += b"\xff" * (size - len(out))
    return bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("shifted")
    ap.add_argument("out")
    ap.add_argument("--shift", default="0x00800000")
    args = ap.parse_args()
    shift = int(args.shift, 0)
    data = open(args.shifted, "rb").read()
    open(args.out, "wb").write(build(data, shift))
    print(f"wrote {args.out}: header entry branches to 0x{0x08000000 + shift + CRT0_OFFSET:08X}; "
          f"image at file 0x{shift:X}")


if __name__ == "__main__":
    main()
