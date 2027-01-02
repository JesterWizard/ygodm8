#!/usr/bin/env python3
"""Run a headless libmgba key script against ygodm8.gba and save PNG screenshots.

Example:
  python3 tools/emu_shot.py --layout 1 --script tools/emu_shot/examples/smoke.txt --out /tmp/shots

What it does:
  1. Copies the mods ROM to a temp file (the repo ROM is never modified).
  2. Finds gEmuShotConfigRom in ygodm8_mods.elf (arm-none-eabi-nm) and turns its ROM
     address into a file offset (base 0x08000000).
  3. Gets the byte offsets of the EmuShotConfig fields it patches from a tiny host C
     program compiled against include/emu_shot_config.h, so the struct layout is never
     hand-copied. The program's sizeof is checked against the ELF symbol size.
  4. Patches the copy: enabled=1, layout=--layout (shifted past the built-in
     tutorials), suppressInstantWin=1, and optionally the opponent, player deck card
     and opening hand.
  5. Builds tools/emu_shot (make -s -C tools/emu_shot), runs it on the copy with
     --script, and converts every .ppm written to --out into a .png.

Memory peeks: a script line `peek SYMBOL OFFSET LEN NAME` writes <out>/NAME.txt with LEN bytes of an ELF data symbol,
and `peekcards SYMBOL OFFSET COUNT NAME` writes the card ids behind COUNT DuelCard pointers. Symbols are resolved against
--elf before the run; the examples are in tools/emu_shot/examples/peek.txt. Scripts without peek lines run unchanged.

--layout is 0 = plain skip-to-duel duel (uses --opponent/--hand/--deck-card),
or N >= 1 = the Nth emu shot board in src/mods/puzzle_duel_data.inc (retail
cards only). A layout entry sets its own opponent and opening hand, so
--opponent and --hand are overridden for N >= 1.
"""

import argparse
import os
import re
import struct
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROM_BASE = 0x08000000
CONFIG_H = os.path.join(REPO, "include", "emu_shot_config.h")
CARD_IDS_H = os.path.join(REPO, "include", "constants", "card_ids.h")
OVERWORLD_H = os.path.join(REPO, "include", "overworld.h")
PUZZLE_DATA = os.path.join(REPO, "src/mods", "puzzle_duel_data.inc")
HARNESS_DIR = os.path.join(REPO, "tools", "emu_shot")
HARNESS = os.path.join(HARNESS_DIR, "emu_shot")
CARD_NONE = 0
MAX_HAND = 5

# Fields patched by this tool (names as declared in include/emu_shot_config.h).
FIELDS = [
    "enabled",
    "suppressInstantWin",
    "opponent",
    "layout",
    "deckCard",
    "hand",
]


def fail(msg):
    print(f"emu_shot.py: error: {msg}", file=sys.stderr)
    sys.exit(2)


def nm_symbol(elf, name, nm_tool):
    """Return (address, size) of a data symbol from the ELF."""
    try:
        out = subprocess.run([nm_tool, "-S", elf], check=True, capture_output=True, text=True).stdout
    except FileNotFoundError:
        fail(f"'{nm_tool}' not found (install arm-none-eabi binutils or pass --nm)")
    except subprocess.CalledProcessError as exc:
        fail(f"{nm_tool} failed on {elf}: {exc.stderr.strip()}")
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 4 and parts[3] == name:
            return int(parts[0], 16), int(parts[1], 16)
    fail(f"symbol {name} not found in {elf} (rebuild ygodm8 first)")


PEEK_COMMANDS = ("peek", "peekcards")


def resolve_symbol(elf, name, nm_tool):
    """(address, size) of an ELF data symbol. The size is None when nm records none (for example gTurnHands), so the
    caller cannot bounds-check it; the address is still exact."""
    try:
        out = subprocess.run([nm_tool, "-S", elf], check=True, capture_output=True, text=True).stdout
    except FileNotFoundError:
        fail(f"'{nm_tool}' not found (install arm-none-eabi binutils or pass --nm)")
    except subprocess.CalledProcessError as exc:
        fail(f"{nm_tool} failed on {elf}: {exc.stderr.strip()}")
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 4 and parts[3] == name:
            return int(parts[0], 16), int(parts[1], 16)
        if len(parts) == 3 and parts[2] == name:
            return int(parts[0], 16), None
    fail(f"symbol {name} not found in {elf} (rebuild ygodm8 first)")


def resolve_peek_script(script, elf, nm_tool, out_path):
    """Write a copy of `script` to out_path with each memory-peek line resolved to a GBA address.

    `peek SYMBOL OFFSET LEN NAME`      -> `dump ADDR LEN NAME [SYMBOL+OFFSET]`   (raw bytes, <out>/NAME.txt)
    `peekcards SYMBOL OFFSET COUNT NAME` -> `cards ADDR COUNT NAME [SYMBOL+OFFSET]` (DuelCard pointer row, <out>/NAME.txt)
    SYMBOL is an ELF data symbol (nm -S); OFFSET is in bytes from its start. Other lines are copied unchanged, with the
    same line numbers, so the harness error messages still point at the right line. Returns the number of peeks."""
    try:
        with open(script, encoding="utf-8") as f:
            lines = f.read().splitlines()
    except OSError as exc:
        fail(f"cannot read script {script}: {exc}")
    out = []
    peeks = 0
    for lineno, raw in enumerate(lines, 1):
        body = raw.split("#", 1)[0].split()
        if not body or body[0].lower() not in PEEK_COMMANDS:
            out.append(raw)
            continue
        cmd = body[0].lower()
        if len(body) != 5:
            fail(f"{script}:{lineno}: usage: {cmd} SYMBOL OFFSET {'COUNT' if cmd == 'peekcards' else 'LEN'} NAME")
        symbol, off_text, size_text, name = body[1], body[2], body[3], body[4]
        try:
            offset = int(off_text, 0)
            size = int(size_text, 0)
        except ValueError:
            fail(f"{script}:{lineno}: OFFSET and {'COUNT' if cmd == 'peekcards' else 'LEN'} must be numbers")
        if offset < 0 or size <= 0:
            fail(f"{script}:{lineno}: OFFSET must be >= 0 and the size positive")
        base, sym_size = resolve_symbol(elf, symbol, nm_tool)
        span = size * 4 if cmd == "peekcards" else size
        if sym_size is not None and offset + span > sym_size:
            fail(f"{script}:{lineno}: {symbol}+0x{offset:x} with {span} bytes lies outside the {sym_size}-byte symbol")
        label = f"{symbol}+0x{offset:x}"
        if cmd == "peekcards":
            out.append(f"cards 0x{base + offset:08x} {size} {name} {label}")
        else:
            out.append(f"dump 0x{base + offset:08x} {size} {name} {label}")
        peeks += 1
    with open(out_path, "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")
    return peeks


def host_field_offsets(cc):
    """Compile a tiny host program against configs/runtime.h and return sizeof and offsets."""
    src = ["#include <stdio.h>", "#include <stddef.h>", '#include "emu_shot_config.h"', "int main(void) {"]
    src.append('  printf("sizeof %zu\\n", sizeof(struct EmuShotConfig));')
    for field in FIELDS:
        src.append(f'  printf("{field} %zu\\n", offsetof(struct EmuShotConfig, {field}));')
    src.append("  return 0;\n}")
    with tempfile.TemporaryDirectory(prefix="emu_shot_offsets_") as tmp:
        c_path = os.path.join(tmp, "offsets.c")
        exe_path = os.path.join(tmp, "offsets")
        with open(c_path, "w") as f:
            f.write("\n".join(src) + "\n")
        try:
            subprocess.run(
                [cc, "-std=gnu11", "-w", "-I", os.path.join(REPO, "include"), "-I", REPO, "-o", exe_path, c_path],
                check=True,
                capture_output=True,
                text=True,
            )
        except FileNotFoundError:
            fail(f"'{cc}' not found (needed to compile the offset probe)")
        except subprocess.CalledProcessError as exc:
            fail(f"offset probe failed to compile: {exc.stderr.strip()}")
        out = subprocess.run([exe_path], check=True, capture_output=True, text=True).stdout
    values = {}
    for line in out.splitlines():
        key, value = line.split()
        values[key] = int(value)
    return values


def load_constant_table(path, pattern):
    table = {}
    with open(path) as f:
        for line in f:
            m = pattern.search(line)
            if m:
                table[m.group(1)] = int(m.group(2), 0)
    return table


def resolve_card(text, cards):
    if text.upper() == "CARD_NONE":
        return CARD_NONE
    if text in cards:
        return cards[text]
    try:
        value = int(text, 0)
    except ValueError:
        fail(f"unknown card constant '{text}' (see include/constants/card_ids.h)")
    if not 0 <= value <= 0xFFFF:
        fail(f"card id out of range: {text}")
    return value


def resolve_duelist(text, duelists):
    if text in duelists:
        value = duelists[text]
    else:
        try:
            value = int(text, 0)
        except ValueError:
            fail(f"unknown duelist constant '{text}' (see include/overworld.h)")
    if not 0 <= value <= 0xFFFF:
        fail(f"duelist id out of range: {text}")
    return value


def count_emu_layouts(path):
    """(number of emu shot boards, tutorial index of the first one)."""
    with open(path) as f:
        text = f.read()
    boards = text.count("static const struct PuzzleLayout sEmuShotLayout_")
    tut = text.index("static const struct Tutorial sTutorials[]")
    emu_entry = text.index("&sEmuShotLayout_", tut)
    base = text[tut:emu_entry].count("\n  {")
    return boards, base


def build_harness(make_tool):
    try:
        subprocess.run([make_tool, "-s", "-C", HARNESS_DIR], check=True)
    except FileNotFoundError:
        fail(f"'{make_tool}' not found; run `make -C tools/emu_shot` by hand (needs libmgba-dev)")
    except subprocess.CalledProcessError:
        fail("building tools/emu_shot failed (install libmgba-dev)")


def convert_ppms(out_dir):
    try:
        from PIL import Image
    except ImportError:
        fail("PIL (Pillow) is required to convert screenshots to PNG")
    written = []
    for name in sorted(os.listdir(out_dir)):
        if not name.endswith(".ppm"):
            continue
        ppm = os.path.join(out_dir, name)
        png = os.path.splitext(ppm)[0] + ".png"
        with Image.open(ppm) as img:
            img.convert("RGB").save(png)
        os.remove(ppm)
        written.append(png)
    return written


def parse_args(argv):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--layout", type=int, default=0,
                   help="0 = plain duel, N = emu shot board N (default 0)")
    p.add_argument("--opponent", default=None,
                   help="duelist id or DUELIST_* name for plain duels (layout 0); overridden by a layout")
    p.add_argument("--deck-card", default=None, help="card id or CARD_* name for every player deck card")
    p.add_argument("--hand", default=None,
                   help="comma-separated card ids/names for the opening hand (max 5); overridden by a layout")
    p.add_argument("--script", required=True, help="key script file (see tools/emu_shot/examples/)")
    p.add_argument("--out", required=True, help="output directory for PNG screenshots")
    p.add_argument("--rom", default=os.path.join(REPO, "ygodm8_mods.gba"), help="mods ROM to copy and patch")
    p.add_argument("--elf", default=os.path.join(REPO, "ygodm8_mods.elf"), help="linked mods ELF for symbol lookup")
    p.add_argument("--nm", default="arm-none-eabi-nm", help="nm tool for the ELF")
    p.add_argument("--cc", default="cc", help="host C compiler for the offset probe")
    p.add_argument("--make", default="make", help="make used to build tools/emu_shot")
    return p.parse_args(argv)


def main(argv=None):
    args = parse_args(argv)

    if not os.path.isfile(args.script):
        fail(f"script not found: {args.script}")
    if not os.path.isfile(args.rom):
        fail(f"ROM not found: {args.rom} (run make first)")
    if not os.path.isfile(args.elf):
        fail(f"ELF not found: {args.elf} (run make first)")

    entries, layout_base = count_emu_layouts(PUZZLE_DATA)
    if not 0 <= args.layout <= entries:
        fail(f"--layout must be 0..{entries} (0 = plain duel, N = emu shot board N)")
    if args.layout > 0 and (args.opponent or args.hand):
        print(f"emu_shot.py: warning: layout {args.layout} sets its own opponent and hand; "
              "--opponent/--hand are overridden", file=sys.stderr)

    cards = load_constant_table(CARD_IDS_H, re.compile(r"^\s*#define\s+([A-Z0-9_]+)\s+(0x[0-9A-Fa-f]+|\d+)\b"))
    duelists = load_constant_table(OVERWORLD_H, re.compile(r"\b(DUELIST_\w+)\s*=\s*(\d+)"))

    hand = []
    if args.hand is not None:
        hand = [resolve_card(t.strip(), cards) for t in args.hand.split(",") if t.strip()]
        if len(hand) > MAX_HAND:
            fail(f"--hand takes at most {MAX_HAND} cards, got {len(hand)}")
    deck_card = resolve_card(args.deck_card, cards) if args.deck_card is not None else None
    opponent = resolve_duelist(args.opponent, duelists) if args.opponent is not None else None

    rom_addr, rom_size = nm_symbol(args.elf, "gEmuShotConfigRom", args.nm)
    rom_off = rom_addr - ROM_BASE
    with open(args.rom, "rb") as f:
        rom = f.read()
    if rom_off < 0 or rom_off + rom_size > len(rom):
        fail(f"gEmuShotConfigRom at file offset 0x{rom_off:x} is outside the ROM")

    offsets = host_field_offsets(args.cc)
    size = offsets.pop("sizeof")
    if size > rom_size:
        fail(f"host sizeof(EmuShotConfig)={size} exceeds ELF symbol size {rom_size}; "
             "the struct probe and the build disagree")
    # The GBA struct may carry trailing alignment padding (rom_size > size);
    # field offsets are unaffected, and every patch below is bounds-checked.
    field_offsets = {name: offsets[name] for name in FIELDS}

    # name -> (width in bytes, value). Field widths: u8 = 1, u16 = 2 (little-endian on GBA).
    values = {
        "enabled": (1, 1),
        "suppressInstantWin": (1, 1),
        "layout": (2, layout_base + args.layout - 1 if args.layout > 0 else 0),
    }
    if opponent is not None:
        values["opponent"] = (2, opponent)
    if deck_card is not None:
        values["deckCard"] = (2, deck_card)

    build_harness(args.make)

    os.makedirs(args.out, exist_ok=True)
    rc = 0
    with tempfile.TemporaryDirectory(prefix="emu_shot_rom_") as tmp:
        patched_rom = os.path.join(tmp, "ygodm8_screenshot.gba")
        patched = bytearray(rom)
        for name, (width, value) in values.items():
            at = rom_off + field_offsets[name]
            if at + width > rom_off + size:
                fail(f"field {name} lies outside EmuShotConfig")
            if width == 1:
                patched[at] = value & 0xFF
            else:
                struct.pack_into("<H", patched, at, value & 0xFFFF)
        if args.hand is not None:
            padded = hand + [CARD_NONE] * (MAX_HAND - len(hand))
            for i, card in enumerate(padded):
                at = rom_off + field_offsets["hand"] + 2 * i
                struct.pack_into("<H", patched, at, card & 0xFFFF)
        with open(patched_rom, "wb") as f:
            f.write(patched)

        print(f"emu_shot.py: layout={args.layout}, gEmuShotConfigRom at ROM offset 0x{rom_off:x}",
              file=sys.stderr)
        run_script = args.script
        peeks = resolve_peek_script(args.script, args.elf, args.nm, os.path.join(tmp, "resolved.txt"))
        if peeks:
            run_script = os.path.join(tmp, "resolved.txt")
            print(f"emu_shot.py: resolved {peeks} peek line(s) against {args.elf}", file=sys.stderr)
        rc = subprocess.run([HARNESS, patched_rom, run_script, args.out]).returncode

    for png in convert_ppms(args.out):
        print(png)
    if rc != 0:
        print(f"emu_shot.py: harness exited with status {rc}", file=sys.stderr)
    return rc


if __name__ == "__main__":
    sys.exit(main())
