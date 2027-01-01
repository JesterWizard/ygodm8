"""Character portraits and overworld sprites in the original ROM: where they are and how they decode.

The format facts, with their sources, are in formats.md; the names are the decompilation's
(include/overworld.h, src/overworld/). extract_sprites.py uses this module.

The table readers derive counts and sizes from the BASE ROM's layout (face arrays and sheets packed back to back,
fixed table addresses), which a hacked ROM with moved or appended tables no longer has. Later stages (the
validator, your own inserter) should take addresses, face counts and sheet sizes from the extractor's manifest, and reuse only
the codecs from here.

Portraits: 52 characters, each with its own array of face pointers (1 to 10 faces; a repeated face points back to the
character's face 0). A face is LZ77 type 0x10, 4096 bytes once decompressed: 64x64 at 8bpp as 8x8 tiles in row-major
order. Its pixel values index the whole OBJ palette, where the character's 64 colours sit at 192-255 (OBJ banks
12-15); value 0 is transparent and 192 (colour 0) is never used.

Overworld sprites: 153 uncompressed 4bpp sheets, 128 pixels (16 tiles) wide, tiles in row-major order, frames 32x32
(frame f is cell (f % 4, f // 4)). Each sprite takes one 16-colour OBJ bank from a per-sprite byte table; several
sprites share each bank.
"""
import bisect, struct

ROM_BASE = 0x08000000
BASE_ROM_SHA1 = 'dad3aa7dd470c9b475236fed2ea867b04ab1b089'

PORTRAITS = 0x08FA31C0               # u8 **gPortraits[52]: each character's face array; one code reference, 0x080526B4
PORTRAIT_PALETTE_ARRAYS = 0x08FA3290  # the 52 one-pointer sXxxPalettes arrays, back to back
PORTRAIT_PALETTES = 0x08FA3360       # u16 **gPortraitPalettes[52] -> PORTRAIT_PALETTE_ARRAYS; one reference, 0x080526C4
PORTRAIT_CHARACTERS = 52
PORTRAIT_SIZE = 64
PORTRAIT_COLOURS = 64
PORTRAIT_PALETTE_BASE = 192          # OBJ palette slot of a character's colour 0

SHEET_TABLE = 0x08E11790             # u8 *gOverworldEntitySprites[153]; gMapTilesets follows at once
SHEET_COUNT = 153
SHEET_WIDTH = 128
SHEETS_END = 0x082A8E4C              # the sheets are back to back in id order; ShadowTiles follows the last
SHEET_BANKS = 0x082AD20C             # u8 g82AD20C[153]: each sprite's OBJ bank (OAM attr2 bits 12-15)
OVERWORLD_PALETTES = 0x082AD06C      # u16 gOverworldEntityPalettes[12][16]: loaded into OBJ banks 0-11
OVERWORLD_BANKS = 12
FRAME_TILES = 0x081032D2             # u16 g81032D2[18]: a frame's first tile in its sheet
FRAME_COUNT = 18
FRAME_SIZE = 32
# Running swaps tiles, not the sprite: sub_804E050 draws a walking sprite's running sheet in the walking sprite's
# OBJ bank. Retail only ever runs the player (25); Yugi's and Joey's running sheets are never shown.
RUNNING_SHEETS = {25: 89, 1: 90, 4: 9}   # walking sprite -> its running sheet


def offset(address):
    """ROM file offset of a GBA cartridge address."""
    assert ROM_BASE <= address < ROM_BASE + 0x2000000, hex(address)
    return address - ROM_BASE


def u32(rom, address): return struct.unpack_from('<I', rom, offset(address))[0]
def u16(rom, address): return struct.unpack_from('<H', rom, offset(address))[0]


def lz77_decode(rom, at):
    """GBA BIOS LZ77 type 0x10 at file offset `at`: (decompressed bytes, compressed size including the 4-byte header)."""
    header = int.from_bytes(rom[at:at + 4], 'little')
    assert header & 0xFF == 0x10, ('not LZ77 type 0x10', hex(at))
    size, out, i = header >> 8, bytearray(), at + 4
    while len(out) < size:
        flags = rom[i]; i += 1
        for bit in range(7, -1, -1):
            if len(out) >= size: break
            if flags >> bit & 1:
                a, b = rom[i], rom[i + 1]; i += 2
                back = ((a & 15) << 8 | b) + 1
                assert back <= len(out), ('LZ77 reference before the start', hex(at))
                for _ in range((a >> 4) + 3): out.append(out[-back])
            else:
                out.append(rom[i]); i += 1
    assert len(out) == size, ('LZ77 overran its size', hex(at))
    return bytes(out), i - at


def lz77_encode(data, min_distance=1):
    """GBA BIOS LZ77 type 0x10, as gbagfx's LZCompress writes it, zero-padded to 4 bytes. min_distance 1 is the
    decompilation's `-search 1` (graphics.mk), which reproduces the original portraits byte for byte; a distance-1
    reference is safe only for LZ77UnCompWram, which is how DisplayPortrait decompresses.

    gbagfx tries every distance from min_distance to 0x1000, nearest first, and keeps the first longest block (at
    most 18 bytes); a block under 3 bytes is a literal. Only blocks of 3 or more count, so only distances whose next
    3 bytes match are tried here, which picks the same block."""
    size = len(data)
    assert 0 < size < 1 << 24, size
    starts = {}
    for p in range(size - 2): starts.setdefault(data[p:p + 3], []).append(p)
    out, pos = bytearray([0x10, size & 255, size >> 8 & 255, size >> 16]), 0
    while pos < size:
        flags_at = len(out); out.append(0)
        for bit in range(8):
            best, distance = 0, 0
            candidates = starts.get(data[pos:pos + 3], []) if pos + 3 <= size else []
            lo, hi = bisect.bisect_left(candidates, pos - 0x1000), bisect.bisect_right(candidates, pos - min_distance)
            for start in reversed(candidates[lo:hi]):
                length = 3
                while length < 18 and pos + length < size and data[start + length] == data[pos + length]: length += 1
                if length > best:
                    best, distance = length, pos - start
                    if length == 18: break
            if best >= 3:
                out[flags_at] |= 0x80 >> bit
                out += bytes([(best - 3) << 4 | (distance - 1) >> 8, (distance - 1) & 255])
                pos += best
            else:
                out.append(data[pos]); pos += 1
            if pos == size: break
    return bytes(out + bytes(-len(out) % 4))


def tile(pixels, width, height, bpp):
    """The inverse of untile: pixel values, row by row, as 8x8 tiles in row-major order (4bpp: left pixel low)."""
    assert len(pixels) == width * height, (len(pixels), width, height)
    tile_bytes, tiles_wide = 8 * bpp, width // 8
    raw = bytearray(width * height * bpp // 8)
    for y in range(height):
        row = (y // 8) * tiles_wide * tile_bytes + (y % 8) * bpp
        for x in range(width):
            at, value = row + (x // 8) * tile_bytes, pixels[y * width + x]
            if bpp == 8:
                raw[at + x % 8] = value
            else:
                assert value < 16, value
                raw[at + (x % 8) // 2] |= value << 4 if x & 1 else value
    return bytes(raw)


def untile(raw, width, height, bpp):
    """Pixel values, row by row, of 8x8 tiles stored in row-major order (4bpp: the left pixel in the low nibble)."""
    tile_bytes, tiles_wide = 8 * bpp, width // 8
    assert len(raw) == width * height * bpp // 8, (len(raw), width, height, bpp)
    pixels = []
    for y in range(height):
        row = (y // 8) * tiles_wide * tile_bytes + (y % 8) * bpp
        for x in range(width):
            at = row + (x // 8) * tile_bytes
            if bpp == 8:
                pixels.append(raw[at + x % 8])
            else:
                byte = raw[at + (x % 8) // 2]
                pixels.append(byte >> 4 if x & 1 else byte & 15)
    return pixels


def palette(rom, address, count):
    """`count` BGR555 colours at `address`."""
    return list(struct.unpack_from(f'<{count}H', rom, offset(address)))


def rgb(colour):
    """8-bit RGB of a BGR555 colour, each channel c * 255 // 31 (art_codec.rgb's rule). Back to 5 bits: v >> 3."""
    return ((colour & 31) * 255 // 31, (colour >> 5 & 31) * 255 // 31, (colour >> 10 & 31) * 255 // 31)


def portrait_characters(rom):
    """For each character: its face array's address and its face pointers (base ROM layout only).

    The arrays sit back to back in character order just before PORTRAITS and the ROM stores no count, so a
    character's face count is the distance to the next character's array (the last one ends at PORTRAITS itself)."""
    starts = [u32(rom, PORTRAITS + 4 * c) for c in range(PORTRAIT_CHARACTERS)]
    ends = starts[1:] + [PORTRAITS]
    assert all(a < b for a, b in zip(starts, ends)), 'face arrays are not back to back'
    return [{'array': start, 'faces': [u32(rom, a) for a in range(start, end, 4)]}
            for start, end in zip(starts, ends)]


def portrait_palette_address(rom, character):
    """The address DisplayPortrait copies a character's colours from (through gPortraitPalettes)."""
    return u32(rom, u32(rom, PORTRAIT_PALETTES + 4 * character))


def sheet_addresses(rom):
    return [u32(rom, SHEET_TABLE + 4 * s) for s in range(SHEET_COUNT)]


def sheet_sizes(addresses):
    """Byte size of each sheet (base ROM layout only): the distance to the next one, the last to SHEETS_END."""
    ends = addresses[1:] + [SHEETS_END]
    assert all(a < b for a, b in zip(addresses, ends)), 'overworld sheets are not back to back in id order'
    return [b - a for a, b in zip(addresses, ends)]


def sheet_banks(rom):
    return list(rom[offset(SHEET_BANKS):offset(SHEET_BANKS) + SHEET_COUNT])


def drawn_banks(banks):
    """The OBJ bank each sheet is drawn with: its own byte, except a running sheet, which takes its walker's."""
    drawn = list(banks)
    for walker, sheet in RUNNING_SHEETS.items(): drawn[sheet] = banks[walker]
    return drawn


def overworld_palettes(rom):
    """The 12 OBJ banks overworld sprites draw from, in bank order."""
    return [{'bank': b, 'address': OVERWORLD_PALETTES + 32 * b,
             'bgr555': palette(rom, OVERWORLD_PALETTES + 32 * b, 16)} for b in range(OVERWORLD_BANKS)]


def frame_tiles(rom):
    return [u16(rom, FRAME_TILES + 2 * f) for f in range(FRAME_COUNT)]
