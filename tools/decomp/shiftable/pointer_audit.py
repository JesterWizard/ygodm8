#!/usr/bin/env python3
"""Decide which data words are pointers from the structures that own them.

Parses the sound data (song table, tracks, voicegroups, samples) and the
LZ77 blocks in baserom.gba, then compares that with the `.4byte` words in
data/*.s:

  false   a symbolic word inside a sample or a compressed block. It is data,
          and an insertion before its "target" would corrupt it.
  missed  a pointer the structures contain that is still a plain number or
          part of an .incbin.

Run after `make` at the retail origin. `--list` prints examples.
"""
import bisect
import collections
import glob
import re
import struct
import subprocess
import sys

BASE = 0x08000000
END = 0x09000000
ROM = open("baserom.gba", "rb").read()

# Words found by hand to be data that reads like a pointer.
KNOWN_DATA = {
    0xAE68CC, 0xAE6A0C, 0xAE79AC, 0xAE7CCC, 0xAE7D6C,  # palette colours
    0xE0F624, 0xE0F628, 0xE0F644, 0xE0F648,            # tile map entries
}


def symbols():
    out = subprocess.check_output(["arm-none-eabi-nm", "ygodm8.elf"], text=True)
    return {p[2]: int(p[0], 16) for p in (l.split() for l in out.splitlines()) if len(p) == 3}


def u32(off):
    return struct.unpack_from("<I", ROM, off)[0]


def rom_off(value):
    """Offset of a ROM (or 0x09 mirror) pointer, else None."""
    if BASE <= value < 0x0A000000:
        return value & 0x00FFFFFF
    return None


class Audit:
    def __init__(self):
        self.pointers = {}   # offset of pointer word -> what owns it
        self.blobs = []      # (start, end, kind) ranges that hold no pointers
        self.seen = set()

    def pointer(self, off, owner):
        if rom_off(u32(off)) is None:
            return None
        self.pointers[off] = owner
        return rom_off(u32(off))

    def sample(self, off):
        if off in self.seen or off + 16 > len(ROM):
            return
        self.seen.add(off)
        kind, flags, _freq, loop, size = struct.unpack_from("<HHIII", ROM, off)
        if kind in (0, 1) and flags in (0, 0x4000) and loop <= size < 0x200000:
            self.blobs.append((off + 16, off + 16 + size, "sample"))

    def voice(self, off):
        kind = ROM[off]
        target = rom_off(u32(off + 4))
        if target is None:
            return False
        if kind in (0x00, 0x08, 0x10, 0x18, 0x20, 0x30):
            self.pointer(off + 4, "voice sample")
            self.sample(target)
        elif kind in (0x03, 0x0B):
            self.pointer(off + 4, "voice wave")
            self.blobs.append((target, target + 16, "wave"))
        elif kind == 0x40:
            self.pointer(off + 4, "keysplit")
            self.voicegroup(target)
            self.pointer(off + 8, "keysplit table")
        elif kind == 0x80:
            self.pointer(off + 4, "rhythm")
            self.voicegroup(target)
        else:
            return False
        return True

    def voicegroup(self, off):
        if ("vg", off) in self.seen:
            return
        self.seen.add(("vg", off))
        for i in range(128):
            entry = off + 12 * i
            kind = ROM[entry]
            if kind in (1, 2, 4, 9, 10, 12):  # PSG voices have no pointer
                continue
            if not self.voice(entry):
                break

    def track(self, off):
        while off < len(ROM) and off not in self.seen:
            self.seen.add(off)
            cmd = ROM[off]
            if cmd == 0xB1:
                return
            if cmd in (0xB2, 0xB3):
                target = self.pointer(off + 1, "track jump")
                if target is not None:
                    self.track(target)
                off += 5
            elif cmd == 0xB5:
                target = self.pointer(off + 2, "track repeat")
                if target is not None:
                    self.track(target)
                off += 6
            else:
                off += 1

    def songs(self, table):
        index = 0
        while True:
            entry = table + 8 * index
            header = rom_off(u32(entry))
            if header is None or ROM[header] > 16 or ROM[entry + 5] or ROM[entry + 7]:
                return index
            self.pointer(entry, "song table")
            count = ROM[header]
            if count:
                group = self.pointer(header + 4, "song voicegroup")
                if group is not None:
                    self.voicegroup(group)
                for t in range(count):
                    target = self.pointer(header + 8 + 4 * t, "song track")
                    if target is not None:
                        self.track(target)
            index += 1

    def lz77(self, off):
        """Compressed length of a BIOS LZ77 stream at off, or None."""
        if off & 3 or ROM[off] != 0x10:
            return None
        size = u32(off) >> 8
        if not 32 <= size <= 0x40000:
            return None
        pos, out = off + 4, 0
        while out < size:
            flags = ROM[pos]
            pos += 1
            for bit in range(7, -1, -1):
                if out >= size:
                    break
                if flags >> bit & 1:
                    length = (ROM[pos] >> 4) + 3
                    disp = ((ROM[pos] & 0xF) << 8 | ROM[pos + 1]) + 1
                    if disp > out:
                        return None
                    pos += 2
                    out += length
                else:
                    pos += 1
                    out += 1
        return pos - off if out <= size + 18 else None


def section_starts(path="ygodm8.map"):
    """ROM offset of every data section, keyed by (object, section)."""
    text = open(path).read()
    text = text[text.index("Linker script and memory map"):]
    pat = re.compile(r"^ (\.\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+data/(\w+)\.o$", re.M)
    return {(m[4], m[1]): int(m[2], 16) - BASE for m in pat.finditer(text) if int(m[3], 16)}


def data_words(syms):
    """offset -> (file, expression) for every word written as an expression."""
    starts = section_starts()
    words = {}
    for path in sorted(glob.glob("data/*.s")):
        name = path[5:-2]
        off = None
        for line in open(path):
            line = line.split("@")[0].strip()
            if line.startswith(".section"):
                off = starts.get((name, line.split()[1].rstrip(",")))
                continue
            if off is None:
                continue
            if line.startswith(".incbin"):
                off += int(line.split(",")[2], 0)
            elif line.startswith(".2byte"):
                off += 2 * len(line[6:].split(","))
            elif line.startswith(".4byte"):
                for expr in line[6:].split("//")[0].split(","):
                    words[off] = (path, expr.strip())
                    off += 4
    return words


def is_symbolic(expr):
    return not re.fullmatch(r"(0x[0-9A-Fa-f]+|\d+)", expr)


def build(syms):
    audit = Audit()
    table = syms["gSongInfoTable"] - BASE
    songs = audit.songs(table)
    words = data_words(syms)
    for off, (_path, expr) in words.items():
        if not is_symbolic(expr):
            continue
        target = rom_off(u32(off))
        if target is not None and ("lz", target) not in audit.seen:
            audit.seen.add(("lz", target))
            length = audit.lz77(target)
            if length:
                audit.blobs.append((target + 4, target + length, "lz77"))
    return audit, words, songs


def main():
    syms = symbols()
    audit, words, songs = build(syms)
    blobs = sorted(audit.blobs)
    starts = [b[0] for b in blobs]

    def inside(off):
        i = bisect.bisect_right(starts, off) - 1
        while i >= 0 and off - starts[i] < 0x200000:
            start, end, kind = blobs[i]
            if start <= off and off + 4 <= end:
                return kind
            i -= 1
        return None

    false = {o: inside(o) for o, (_p, e) in words.items()
             if is_symbolic(e) and o not in audit.pointers and inside(o)}
    for off, (_path, expr) in words.items():
        if is_symbolic(expr) and off in KNOWN_DATA:
            false[off] = "reviewed"
        # No data word points at the header: these are bytes 00 00 00 08/09.
        elif expr == "ROM_MIRROR_BASE+0x0":
            false[off] = "header"
    missed = {o: k for o, k in audit.pointers.items()
              if o not in words or not is_symbolic(words[o][1])}
    print(f"songs={songs} structural pointers={len(audit.pointers)} blobs={len(blobs)}")
    print("false:", len(false), dict(collections.Counter(false.values())))
    print("missed:", len(missed), dict(collections.Counter(missed.values())))
    if "--list" in sys.argv:
        for off in sorted(false)[:15]:
            print(f"false {off:#x} {false[off]} {words[off][1]}")
        for off in sorted(missed)[:15]:
            print(f"missed {off:#x} {missed[off]} {u32(off):#x} {off % 4}")
    return audit, words, false, missed


if __name__ == "__main__":
    main()
