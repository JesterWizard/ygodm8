#!/usr/bin/env python3
"""List every function that is not yet matching C, sorted by size.

Assembly hides in three places, and all three are reported:
  1. labelled functions in asm/*.s;
  2. unlabelled code in asm/*.s, mostly raw `.byte` blocks, found by decoding
     the bytes each asm object contributes to the ROM;
  3. functions in src/*.c whose body is assembly (NAKED, or a large asm block).

Hand-written SDK assembly (startup, BIOS calls, the MP2K mixer in m4a_1.s) has
no C source to match, so it is listed separately from the C targets.

Sizes are whole functions including literal pools, taken from the linked ROM.

Usage:
  make                      # build first (needs ygodm8.elf and ygodm8.map)
  python3 tools/decomp/remaining_functions.py            # markdown report
  python3 tools/decomp/remaining_functions.py --c-subs   # also list unnamed C functions
"""
import pathlib
import re
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
ROM_BASE = 0x08000000
# pokeemerald's m4a_1.s: hand-written in the SDK.  m4a.c starts right after it.
M4A_1 = (0x08058904, 0x08059584)
# A non-NAKED C function with at least this many asm instructions counts as asm.
INLINE_ASM_MIN = 8


def run(*cmd):
    return subprocess.run(cmd, capture_output=True, text=True, check=True).stdout


def map_sections():
    """(address, size, section, object) for every input section in the map."""
    text = (ROOT / "ygodm8.map").read_text()
    text = text[text.index("Linker script and memory map"):]
    rows = re.findall(r"^ (\.[\w.]+)[ \t]*\n?[ \t]+(0x0*8[0-9a-f]{6})[ \t]+(0x[0-9a-f]+)[ \t]+(\S+?\.o)\b",
                      text, re.M)
    return sorted((int(a, 16), int(s, 16), sec, obj) for sec, a, s, obj in rows if int(s, 16))


def elf_addresses():
    out = run("arm-none-eabi-nm", "--defined-only", str(ROOT / "ygodm8.elf"))
    return {p[2]: int(p[0], 16) for p in (l.split() for l in out.splitlines()) if len(p) == 3}


# ---------------------------------------------------------------- asm/*.s ----

def asm_labels():
    """Function names declared in asm/*.s (macro-declared or sub_ labels)."""
    names = set()
    for f in (ROOT / "asm").glob("*.s"):
        if "ram_map" in f.name or f.name == "macro.inc":
            continue
        text = f.read_text(errors="ignore")
        names |= set(re.findall(r"(?:FUNC_START|func_start)[ \t]+(\w+)", text))
        names |= set(re.findall(r"\b(sub_[0-9A-Fa-f]+)[ \t]*:", text))
    return names


def trace(rom, start, lo, hi, others):
    """Follow Thumb control flow from start.  Returns the end address of the
    code and literal pools reached, or None if this does not decode as code."""
    half = lambda a: struct.unpack_from("<H", rom, a - ROM_BASE)[0]
    word = lambda a: struct.unpack_from("<I", rom, a - ROM_BASE)[0]
    todo, seen, pools, end, stops = [start], set(), [], start, 0
    while todo:
        a = todo.pop()
        while a not in seen:
            if not lo <= a <= hi - 2 or (a != start and a in others):
                break
            seen.add(a)
            h = half(a)
            size, targets, falls = 2, [], True
            if 0xD000 <= h < 0xE000:
                cond = (h >> 8) & 0xF
                if cond == 0xE:
                    return None
                if cond != 0xF:
                    off = h & 0xFF
                    targets = [a + 4 + (off - 0x100 if off & 0x80 else off) * 2]
            elif 0xE000 <= h < 0xE800:
                off = h & 0x7FF
                targets = [a + 4 + (off - 0x800 if off & 0x400 else off) * 2]
                falls, stops = False, stops + 1
            elif 0xE800 <= h < 0xF000 or h >= 0xF800:
                return None
            elif 0xF000 <= h < 0xF800:
                if a + 4 > hi or half(a + 2) < 0xF800:
                    return None
                size = 4
            elif h & 0xFF87 == 0x4700:  # bx; "mov lr, pc; bx rN" is a call
                if not (a - 2 >= lo and half(a - 2) == 0x46FE):
                    falls, stops = False, stops + 1
            elif h & 0xFF00 == 0xBD00:
                falls, stops = False, stops + 1
            elif h & 0xFF87 == 0x4687:  # mov pc, rN: switch jump table
                falls, stops = False, stops + 1
                for p in pools:
                    t = word(p)
                    while lo <= t <= hi - 4 and lo <= word(t) < hi and not word(t) & 1:
                        targets.append(word(t))
                        end = max(end, t + 4)
                        t += 4
            elif h & 0xF800 == 0x4800:
                p = ((a + 4) & ~3) + (h & 0xFF) * 4
                if p + 4 > hi:
                    return None
                pools.append(p)
                end = max(end, p + 4)
            end = max(end, a + size)
            todo.extend(t for t in targets if lo <= t < hi)
            if not falls:
                break
            a += size
    return end if stops else None


def asm_functions():
    """Functions in asm objects: [(address, size, name, file, labelled)] plus
    the byte ranges that are neither a function nor zero padding."""
    rom = (ROOT / "ygodm8.gba").read_bytes()
    addresses = elf_addresses()
    labels = {addresses[n]: n for n in sorted(asm_labels(), reverse=True) if n in addresses}
    funcs, unknown = [], []
    for lo, size, _sec, obj in map_sections():
        if not obj.startswith("asm/"):
            continue
        hi, fname = lo + size, obj[4:-2] + ".s"
        if fname == "crt0.s":  # ROM header plus ARM startup: one entry
            funcs.append((lo, size, "crt0", fname, True))
            continue
        known = sorted(a for a in labels if lo <= a < hi)
        starts = dict.fromkeys(known, True)
        gaps = []
        pos, i = lo, 0
        while pos < hi:
            nxt = known[i] if i < len(known) else hi
            if pos >= nxt:  # at a labelled function
                end = trace(rom, nxt, lo, hi, set(known)) or nxt + 2
                pos = max(end, nxt + 2)
                i += 1
                continue
            if pos & 3 or rom[pos - ROM_BASE:pos - ROM_BASE + 2] == b"\0\0":
                pos += 2
                continue
            # m4a_1.s mixes ARM and Thumb, so only its labels are trusted.
            in_mixer = M4A_1[0] <= pos < M4A_1[1]
            end = None if in_mixer else trace(rom, pos, lo, hi, set(known))
            if in_mixer:
                pos = nxt
            elif end is None:
                gaps.append((pos, nxt))
                pos = nxt
            else:
                starts[pos] = False
                pos = end
        unknown += [(a, b - a, fname) for a, b in gaps]
        cuts = sorted(set(starts) | {a for a, _ in gaps} | {hi})
        for a, b in zip(cuts, cuts[1:]):
            if a in starts:
                name = labels.get(a, f"sub_{a:08X}")
                funcs.append((a, b - a, name, fname, starts[a]))
    return funcs, unknown, rom


def is_handwritten(rom, addr, fname):
    if fname == "crt0.s" or M4A_1[0] <= addr < M4A_1[1]:
        return True
    return rom[addr - ROM_BASE + 1] == 0xDF  # starts with swi: BIOS call


# ---------------------------------------------------------------- src/*.c ----

def strip_comments(text):
    return re.sub(r"/\*.*?\*/|(?<![\"\\])//[^\n]*", " ", text, flags=re.S)


def c_functions(text):
    """(name, is_naked, body) for each function definition in a C file."""
    head = re.compile(r"(?m)^[A-Za-z_][\w \t\*]*?(?:\s*\n)?[\w \t\*]*?\b(\w+)\s*\([^;{}]*\)\s*\{")
    heads = list(head.finditer(text))
    for m, after in zip(heads, heads[1:] + [None]):
        # #if branches can unbalance braces, so never run into the next function.
        depth, i, stop = 1, m.end(), after.start() if after else len(text)
        while i < stop and depth:
            if text[i] == '"':
                i += 1
                while i < len(text) and text[i] != '"':
                    i += 2 if text[i] == "\\" else 1
            elif text[i] in "{}":
                depth += 1 if text[i] == "{" else -1
            i += 1
        prefix = text[max(0, m.start() - 120):m.end()]
        prefix = prefix[max(prefix.rfind("}", 0, -1), prefix.rfind(";", 0, -1)) + 1:]
        yield m.group(1), bool(re.search(r"\bNAKED\b|\bnaked\b", prefix)), text[m.end():i]


def asm_instructions(body):
    count = 0
    for m in re.finditer(r"\b(?:asm|__asm__|asm_unified)\s*(?:volatile\s*)?\(((?:\s*\"(?:\\.|[^\"\\])*\")+)", body, re.S):
        for line in re.split(r"\\n", m.group(1).replace("\\\n", "")):
            line = line.replace("\\t", " ").strip(' \t\n"')
            if line and not line.startswith((".", "@")) and not line.endswith(":"):
                count += 1
    return count


def object_symbols(obj):
    """name -> (section, offset, size) for functions in a built object."""
    path = next(p for p in (ROOT / "build").rglob(pathlib.Path(obj).name)
                if str(p).endswith(obj))
    sections = dict(re.findall(r"\[\s*(\d+)\]\s+(\S+)", run("arm-none-eabi-readelf", "-SW", str(path))))
    res = {}
    for line in run("arm-none-eabi-readelf", "-sW", str(path)).splitlines():
        p = line.split()
        if len(p) == 8 and p[3] == "FUNC" and p[6] in sections:
            res[p[7]] = (sections[p[6]], int(p[1], 16) & ~1, int(p[2], 0))
    return res


def c_asm_and_subs():
    """(asm-bodied C functions, unnamed sub_ C functions) with addresses."""
    where = {(obj, sec): a for a, _s, sec, obj in map_sections()}
    asm_bodied, subs = [], []
    for f in sorted((ROOT / "src").rglob("*.c")):
        rel = str(f.relative_to(ROOT))
        obj = rel[:-2] + ".o"
        found = []
        for name, naked, body in c_functions(strip_comments(f.read_text(errors="ignore"))):
            is_asm = naked or asm_instructions(body) >= INLINE_ASM_MIN
            if is_asm or name.startswith("sub_"):
                found.append((name, naked, is_asm))
        if not any(obj == o for o, _ in where):
            continue
        symbols = object_symbols(obj)
        for name, naked, is_asm in found:
            if name not in symbols:
                continue
            section, offset, size = symbols[name]
            if (obj, section) not in where:
                continue
            row = (where[obj, section] + offset, size, name, rel)
            if is_asm:
                asm_bodied.append(row + ("NAKED" if naked else "inline asm",))
            else:
                subs.append(row + ("C (unnamed)",))
    return asm_bodied, subs


# ----------------------------------------------------------------- report ----

def table(rows):
    print("| # | Size (bytes) | Address | Function | File | Status |")
    print("|---|---|---|---|---|---|")
    for i, (addr, size, name, fname, kind) in enumerate(sorted(rows, key=lambda r: (-r[1], r[0])), 1):
        print(f"| {i} | {size} | {addr:#010x} | `{name}` | `{fname}` | {kind} |")


def main():
    funcs, unknown, rom = asm_functions()
    c_asm, c_subs = c_asm_and_subs()
    targets, handwritten = [], []
    for addr, size, name, fname, labelled in funcs:
        kind = "asm" if labelled else "asm, unlabelled"
        (handwritten if is_handwritten(rom, addr, fname) else targets).append((addr, size, name, fname, kind))
    targets += c_asm

    groups = [("Labelled in `asm/`", [r for r in targets if r[4] == "asm"]),
              ("Unlabelled code in `asm/`", [r for r in targets if r[4] == "asm, unlabelled"]),
              ("`NAKED` in `src/`", [r for r in targets if r[4] == "NAKED"]),
              ("Large inline asm in `src/`", [r for r in targets if r[4] == "inline asm"])]
    total = lambda rows: sum(r[1] for r in rows)

    print("<!-- GENERATED by tools/decomp/remaining_functions.py - do not edit by hand -->")
    print(f"Functions still to decompile: **{len(targets)}** ({total(targets)} bytes).")
    print()
    print("| Where the assembly is | Functions | Bytes |")
    print("|---|---|---|")
    for label, rows in groups:
        print(f"| {label} | {len(rows)} | {total(rows)} |")
    print(f"| Hand-written SDK assembly (not C targets) | {len(handwritten)} | {total(handwritten)} |")
    print()
    print("### To decompile, largest first")
    print()
    table(targets)
    print()
    print("### Hand-written SDK assembly (stays asm)")
    print()
    table(handwritten)
    if unknown:
        print()
        print("### Bytes in asm objects not identified as code")
        print()
        print("| Address | Bytes | File |")
        print("|---|---|---|")
        for addr, size, fname in unknown:
            print(f"| {addr:#010x} | {size} | `{fname}` |")
    if "--c-subs" in sys.argv:
        print()
        print("### Matching C, still unnamed")
        print()
        table(c_subs)


if __name__ == "__main__":
    main()
