#!/usr/bin/env python3
"""Check that the ROM still works when its origin moves.

Builds the ROM with ROM_BASE = retail + SHIFT (default 0x00800000), then
compares it word by word with the retail ROM. Because the shifted image
starts at ROM_BASE, retail offset o lives at offset o in the shifted image,
and every absolute ROM address R in retail should now read R + SHIFT.

Each 32-bit word that differs from retail falls into one of these classes:
  relocated     shifted == retail + SHIFT  (correct: a pointer the linker moved)
  fixed-symbol  shifted == retail, and retail holds a symbol address (a ROM
                pointer that did not move: needs a relocation fix)
  fixed-other   shifted == retail, ROM-range value that is not a symbol
                address (usually instruction bytes or data; review, not a bug
                by itself)
  other         anything else              (bytes changed by the shift: a bug)

Words are attributed to the object file that owns them via ygodm8.map, so
data blobs (data/*.o) and code (everything else) are reported separately.

Reviewed residue: tools/decomp/shiftable/reviewed_residue.txt lists the
fixed-symbol and fixed-other words that were reviewed as data (value-based,
task 6a). A listed word is counted as reviewed-<class>, not as <class>. Any
word of those classes that is not listed is unreviewed and fails the check,
so new unreviewed residue is visible. Regenerate the list with
tools/decomp/shiftable/write_reviewed_residue.py.

Usage:
  python3 tools/decomp/shift_check.py [--shift 0x00800000] [--no-build]
                                      [--list N]

The script rebuilds the default ROM at the end, so ygodm8.gba is retail again.
"""
import argparse
import os
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
RETAIL_BASE = 0x08000000
ROM_LEN = 0x01000000  # 16 MiB image window used by the build


def run(cmd):
    return subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True)


def build_shifted(shift):
    rom_base = RETAIL_BASE + shift
    r = run(f"make clean >/dev/null 2>&1; make ROM_BASE=0x{rom_base:08X}")
    if r.returncode != 0:
        sys.exit("shifted build failed:\n" + r.stdout[-2000:] + r.stderr[-2000:])


def parse_map_owners():
    """Return sorted (start, end, object) for every input section with a
    non-zero size in ygodm8.map. Long section names put the address and the
    object on the line after the name, so both layouts are handled."""
    owners = []
    pending_name = False
    cur_obj = None
    full = re.compile(r"^\s(\.\S+|\*fill\*)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)\s*$")
    cont = re.compile(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)\s*$")
    short = re.compile(r"^\s(\.\S+)\s*$")
    with open(os.path.join(ROOT, "ygodm8.map")) as f:
        for line in f:
            line = line.rstrip("\n")
            m = full.match(line)
            if m:
                name, addr, size, obj = m.group(1), int(m.group(2), 16), int(m.group(3), 16), m.group(4)
                pending_name = False
            elif short.match(line):
                pending_name = True
                continue
            elif pending_name and (cm := cont.match(line)):
                addr, size, obj = int(cm.group(1), 16), int(cm.group(2), 16), cm.group(3)
                name = "?"
                pending_name = False
            else:
                pending_name = False
                continue
            if name == "*fill*" or not size:
                continue
            owners.append((addr, addr + size, obj))
    owners.sort()
    return owners


def owner_of(owners, starts, addr):
    import bisect
    i = bisect.bisect_right(starts, addr) - 1
    if i >= 0 and owners[i][0] <= addr < owners[i][1]:
        return owners[i][2]
    return "?"


REVIEWED_PATH = os.path.join(ROOT, "tools", "decomp", "shiftable", "reviewed_residue.txt")


def load_reviewed(path=REVIEWED_PATH):
    """Return {class: set(retail addresses)} from the reviewed-residue list.
    A missing file means nothing is reviewed."""
    reviewed = {"fixed-symbol": set(), "fixed-other": set()}
    if not os.path.exists(path):
        return reviewed
    tags = {"fs": "fixed-symbol", "fo": "fixed-other"}
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            tag, addr = line.split()[:2]
            reviewed[tags[tag]].add(int(addr, 16))
    return reviewed


def retail_symbol_addresses():
    """Addresses of every symbol in the retail (default-origin) ELF, with the
    Thumb bit cleared, so a Thumb function pointer and its symbol compare equal."""
    # Clean first: the Makefile does not track ROM_BASE, so an incremental
    # build could reuse a shifted ELF.
    r = run("make clean >/dev/null 2>&1; make >/dev/null 2>&1")
    if r.returncode != 0:
        sys.exit("default build failed; cannot read retail symbols")
    out = run("arm-none-eabi-nm ygodm8.elf").stdout
    addrs = set()
    for line in out.splitlines():
        parts = line.split()
        # Absolute symbols (type 'A', e.g. ROM_BASE from --defsym) are not
        # addresses in the image: skip them, or the value 0x08000000 would
        # count every data word equal to the ROM base as a symbol pointer.
        if len(parts) == 3 and parts[1] != "A":
            addr = int(parts[0], 16) & ~1
            # 0x08000000 is the ROM header entry (`Start`). Data words equal to
            # it are sentinels or bit patterns, not pointers to the header; a
            # shifted ROM must leave them alone, so they are not symbol pointers.
            if addr != 0x08000000:
                addrs.add(addr)
    return addrs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--shift", default="0x00800000")
    ap.add_argument("--no-build", action="store_true")
    ap.add_argument("--list", type=int, default=15, help="examples to print per class")
    args = ap.parse_args()
    shift = int(args.shift, 0)
    if shift % 0x10000:
        sys.exit("shift must be a multiple of 0x10000 so section alignment is unchanged")

    # Symbol addresses from the retail build: a true ROM pointer lands on one.
    sym_addrs = retail_symbol_addresses()
    reviewed = load_reviewed()
    if not args.no_build:
        build_shifted(shift)
    retail = open(os.path.join(ROOT, "baserom.gba"), "rb").read()
    shifted = open(os.path.join(ROOT, "ygodm8.gba"), "rb").read()
    owners = parse_map_owners()
    starts = [o[0] for o in owners]

    n = min(len(retail), len(shifted))
    classes = Counter()
    by_owner = defaultdict(Counter)
    examples = defaultdict(list)
    for off in range(0, n - 3, 4):
        r = struct.unpack_from("<I", retail, off)[0]
        s = struct.unpack_from("<I", shifted, off)[0]
        in_rom = RETAIL_BASE <= r < RETAIL_BASE + ROM_LEN
        if r == s:
            # Identical word: a ROM-range value here did not move, so it is a
            # candidate fixed pointer (code bytes can also match this range).
            if not in_rom:
                continue
            cls = "fixed-symbol" if (r & ~1) in sym_addrs else "fixed-other"
        elif in_rom and s == ((r + shift) & 0xFFFFFFFF):
            cls = "relocated"
        elif (r >> 24) == 0x09 and s == ((r - 0x01000000 + shift) & 0xFFFFFFFF):
            # A 0x09 mirror of ROM data, moved to its 0x08 alias: the same bytes
            # (ROM_MIRROR_BASE in the linker). Correct, counted separately.
            cls = "relocated-mirror"
        else:
            cls = "other"
        addr = RETAIL_BASE + off
        if cls in ("fixed-symbol", "fixed-other") and addr in reviewed[cls]:
            cls = "reviewed-" + cls
        # The map comes from the shifted build, so look up the shifted address.
        obj = owner_of(owners, starts, addr + shift)
        classes[cls] += 1
        by_owner[obj][cls] += 1
        if len(examples[cls]) < args.list:
            examples[cls].append((addr, r, s, obj))

    print(f"shift = 0x{shift:08X}  (ROM_BASE = 0x{RETAIL_BASE + shift:08X})")
    print(f"relocated={classes['relocated']}  fixed-symbol={classes['fixed-symbol']}  "
          f"fixed-other={classes['fixed-other']}  other={classes['other']}")
    print(f"relocated-mirror={classes['relocated-mirror']}  (0x09 mirror moved to its 0x08 alias)")
    print(f"reviewed-fixed-symbol={classes['reviewed-fixed-symbol']}  "
          f"reviewed-fixed-other={classes['reviewed-fixed-other']}  (unreviewed = the counts above)")
    print("\nby owning object:")
    for obj, c in sorted(by_owner.items(), key=lambda kv: -sum(kv[1].values())):
        if c.get("fixed-symbol") or c.get("fixed-other") or c.get("other"):
            print(f"  {obj:45s} fixed-symbol={c.get('fixed-symbol',0):5d} fixed-other={c.get('fixed-other',0):5d} "
                  f"other={c.get('other',0):5d} relocated={c.get('relocated',0):5d}")
    for cls in ("fixed-symbol", "fixed-other", "other"):
        if examples[cls]:
            print(f"\n{cls} examples:")
            for addr, r, s, obj in examples[cls]:
                print(f"  0x{addr:08X} retail=0x{r:08X} shifted=0x{s:08X}  {obj}")

    if not args.no_build:
        run("make clean >/dev/null 2>&1; make >/dev/null 2>&1")
        print("\ndefault ROM rebuilt (retail origin)")
    # Exit 0 only when every fixed-symbol and fixed-other word is reviewed, and
    # no word changed by the shift (other must be 0).
    return 0 if (classes["fixed-symbol"] == 0 and classes["fixed-other"] == 0
                 and classes["other"] == 0) else 1


if __name__ == "__main__":
    sys.exit(main())
