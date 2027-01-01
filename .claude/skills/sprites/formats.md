# Portraits and overworld sprites: how the game stores and draws them

Facts about the original *Yu-Gi-Oh! Reshef of Destruction* ROM (SHA-1 `dad3aa7dd470c9b475236fed2ea867b04ab1b089`), read
from its bytes and the public decompilation, [shinny4/ygodm8](https://github.com/shinny4/ygodm8). `gName` and `sub_…` are
that project's names. Addresses are GBA addresses; the file offset is the address minus `0x08000000`.

## What a PNG must be

`scripts/validate_sprites.py` checks all of this. It reads palette indices, never RGB, and compares colours as the
console's 5-bit channels (`v >> 3`).

| Rule | Portraits | Overworld sheets |
| --- | --- | --- |
| Name | `cNN-<name>-eM-<expression>.png` | `sNNN-<name>.png` |
| Size | 64x64 | 128 wide, at the original's height; a new sprite (153 and up) 128x192 or 128x256 |
| Palette | Indexed, 256 entries; 192-255 are the character's colours, each at its own index; a new character (52 and up) brings its own, the same in all its faces | Indexed, 16 entries; 1-15 are the colours of the bank the sheet is drawn with (shared, so no recolour); a new sprite has the colours of one of banks 0-6 or of an added bank |
| Pixels | 0 or 193-255 | 0-15; a new sprite draws something in each walking frame, 0-11 |
| Transparency | Index 0 only | Index 0 only |
| Ids | Character 0-255; a face is an expression, 0-9 | Sprite 0-255 |

An editor that merges equal palette entries moves indices and breaks the picture, so keep a finished PNG out of it.

## Portraits

**Tables.** `gPortraits` (0x08FA31C0) holds 52 pointers, one per `enum Portrait` value (0 is `NONE`), each to that
character's array of face pointers. The arrays sit back to back in character order at 0x08FA2EA4-0x08FA31BF (199
slots) and the ROM stores no count: a character's face count is the distance to the next array. Faces per character
0-51: 1, 7, 3, 7, 8, 7, 8, 8, 1, 7, 9, 7, 8, 2, 10, 1, 7, 1, 5, 5, 9, 1, 5, 7, 5, 5, 5, 1, 1, 4, 1, 6, 7, 1, 1, 1, 1,
1, 7, 6, then 1 for 40-51. A face index is a `PortraitExpression` (0 neutral to 9 closed eyes). There are 118
distinct images; every repeated slot points back to the character's face 0, and no image is shared between
characters. `gPortraitPalettes` (0x08FA3360) holds 52 pointers into 52 one-pointer arrays at 0x08FA3290, which point
to 64 BGR555 colours per character at 0x08A30524 + 0x80 x character.

**Format.** Each face is LZ77 type 0x10 that decodes to 4096 bytes: 64x64 at 8bpp, 8x8 tiles in row-major order. A
pixel is 0 (transparent) or 193-255: value 192, the palette's colour 0 (0x0000 for every character), is never used.
`c00` (`NONE`) is fully transparent; scripts show it to clear the portrait. The compressed faces are packed in
first-use order from 0x089DDAA8, each 4-byte aligned with zero padding; the last ends at 0x08A30521 and the palettes
follow at 0x08A30524. gbagfx's LZ compressor with `-search 1` (the decompilation's setting) reproduces
all 118 byte for byte. Those faces use distance-1 back-references, so they may only be decompressed into WRAM.

**Display.** `DisplayPortrait` (0x080525B4, `src/overworld/script.c:64`) decompresses with `LZ77UnCompWram` into
`gSharedMem`, copies 8 rows of 512 bytes to OBJ VRAM with a 1024-byte stride, and copies the 64 colours to OBJ palette
192-255 (banks 12-15). `sub_804EB04` places one 64x64 256-colour OAM at (8, 48) or (168, 48). Neither index is
bounds-checked: an expression past a character's array reads the next character's faces. When flag 0xF3 is set, the
portrait's colours are turned sepia after loading, so screenshots of those scenes don't match the PNG colours.

**Scripts.** The portrait command is `#4`, bytes `23 34 <portrait> <expression> <position>` (position 0 left, 1
right, 8 auto). The original scripts hold 1973 of them; they use all 52 ids, never an expression beyond its
character's array, and every image except ARKANA e6 (surprised). Each argument is one byte, so ids top out at 255.
Keep a portrait command outside the per-language `$0`-`$5` text sections, where an argument byte of 0x24, or of 0x80
and up, would be misread as text.

## Overworld sprites

**Sheets.** `gOverworldEntitySprites` (0x08E11790) holds 153 pointers, one per `enum OverworldEntitySprite` value
(`SPRITE_NONE` is -1 and has none); `gMapTilesets` follows at once (0x08E119F4). The sheets are uncompressed 4bpp,
128 pixels (16 tiles) wide, tiles in row-major order, and back to back in id order from 0x08106E4C to 0x082A8E4C,
where `ShadowTiles` starts. The ROM stores no size: 122 sheets are 0x3000 bytes (128x192), seven are 0x4000
(128x256: ids 6, 29, 31, 63, 64, 83, 108) and 24 are 0x1000 (128x64: ids 115-121, 131-138, 140-148). Sheets 8 and 11
(Solomon) and 122 and 123 (Para and Dox flipping) are identical copies.

**Frames.** A frame is 32x32: the game copies 4 rows of 128 bytes, 0x200 apart, from the sheet plus
`g81032D2[frame]` x 32 (0x081032D2, 18 entries; frame f is cell (f mod 4, f div 4); the words after entry 17 are
other data). Walking draws direction x 3 + step (directions down, left, up, right; step 0-2 from the walk cycle
`gUnk8E0DA12`), frames 0-11. Directions 4-6 draw a special pose from `gE0DA4F`: frames 12, 13, 14. The script
commands `^0` and `@9` draw direction x 3 + a script byte, unchecked. In the shipped game only the 0x4000 sprites
ever draw frame 12 (direction 4) and nothing draws 13-17; every other sheet is empty past frame 11 (the Millennium
items 115-121 use frames 0-3, the other small sheets frame 0 only).

Nothing checks a frame against its sheet's size. An object with the face-player flag turns toward the player when
spoken to: from above it draws frame 6 (blank on a small sheet), from the left frame 3, and from the right frame 9,
which on a 0x1000 sheet reads the next sheet's frame 1 (121 then shows 122's art, 148 shows 149's). Running swaps
tiles, not the sprite: `sub_804E050` draws the player's (25) running sheet 89, Yugi's (1) 90 and Joey's (4) 9 in the
walker's bank; only the player runs in the shipped game. The walking path of sprites 122 and 123 reads past its table
and writes a wrong VRAM slot (an original bug); don't copy it for a new sprite.

`sub_804F054` reads the sprite id as u16, so an object slot with sprite -1 (an empty one) copies its frame tiles from
`gOverworldEntitySprites[0xFFFF]`: the word at 0x08E5178C in the base ROM, and once the table is moved, the word 0x3FFFC
past the copy, in whatever the build appended there (open bus while that is the 0xFF padding). Those slots are never
drawn, so only their VRAM changes.

**Never shown.** No map, script or reachable code puts sprites 8, 9, 36-38, 60, 61, 90, 91, 92 or 110 on screen
(static scan). 36-38, 60 and 61 are leftovers from *The Sacred Cards* whose colours fit no bank of this game; the
decompilation's PNGs of 8, 91, 92 and 110 also use other banks than the ROM's bytes.

**Code references** that a moved table must patch: the sheet table's 8 literal-pool words, each paired with one for
`g81032D2`: 0x0804DFDC and 0x0804E048 (`sub_804DF5C`), 0x0804E0D4, 0x0804E14C and 0x0804E1C0 (`sub_804E050`),
0x0804E5C4 (`sub_804E518`), 0x0804F09C (`sub_804F054`) and 0x0804F11C (the uncalled `sub_804F0A4`). The order must
stay, because code tests ids 89, 90, 9, 122 and 123 by number. Nothing compares a sprite id with a maximum: map data
stores it in 16 bits and the script command `|4` in one byte, so a script can set any id up to 255.

## Palettes at runtime

| OBJ banks | What they hold in the overworld | Written by |
| --- | --- | --- |
| 0-11 | `gOverworldEntityPalettes` (0x082AD06C, 12 banks of 16 colours) | Four copies of all 12 banks: `sub_804F5D8` (0x0804F5E2, every map load), `sub_804F580` (0x0804F588) and `CopyOverworldBgGraphics` (0x0804DD8A, 0x0804DE06) |
| 7-11 | A graphics effect's colours (script `7C 38 <effect>`), until the next reload | `sub_804FA28` copies 80 colours from `g8FC452C[effect]`; effect type 7 also rewrites 7-9 |
| 12-15 | The speaking character's portrait colours; all zero after each script ends | `DisplayPortrait` |

Banks 0-11 come back on a map load, a warp, script `5E 35` with argument 0x19 or 0x20, and whenever the overworld
graphics reload (the Start menu; after a duel, the shop and password screens).
Sprites use banks 0-6 only, through `g82AD20C` (0x082AD20C, one byte per sprite, OAM attr2 bits 12-15, read once at
0x0804E7EC); 17 unused zero bytes follow it (0x082AD2A5-0x082AD2B5) before the reaction-bubble palette table. Colour 0
of banks 0-8 is 0x03E0, never drawn. Banks 7 and 8 equal bank 6 except colours 11-12, and banks 9-11 are all zero; no
sprite uses 7-11. Changing a bank recolours every sprite that uses it (`banks[].sprites` in the manifest). The block
cannot grow in place (an unused 16-colour filler at 0x082AD1EC and then `g82AD20C` follow), and a 13th bank would land
on portrait bank 12.

A new character's colours have three homes, none free in every state:

- one of banks 0-6, shared with the sprites already using it: no risk;
- bank 10 or 11 (7 or 8 also work but effect type 7 scrolls them), written into the 12-bank block, with the new
  sprite's `g82AD20C` byte set to it: no code change and the sepia and darken tints apply, but a graphics effect in the
  same scene recolours it until the next reload;
- banks 12-15: no, the portraits own them.

**Added banks.** `scripts/banks.json` lists them: `{"banks": [{"bank": 10, "name": ..., "bgr555": [16 hex colours]}]}`.
Entry 0 is 03E0, entries 1-3 a skin ramp as in banks 0-6 (the style checker reads skin there), with a white and a dark
outline colour among the rest. Entries 1-15 must differ from every bank of 0-6, because a sheet says by its colours
which bank it takes. Only new sprites use an added bank, and several can share it. The file's bank 10 is an example:
change it to what your character needs.

## Putting the art in a ROM

No inserter comes with this skill, because where new data goes depends on your hack. What one has to do:

- **An edited face:** compress it with `sprite_codec.lz77_encode`, append it 4-byte aligned in free space and repoint
  its slot. Other slots may show the same image (`same_image_as` in the manifest).
- **A new character, 52 and up:** append its faces, its 64 colours, a face array and a one-pointer palette array; copy
  `gPortraits` and `gPortraitPalettes` with the new entries to free space, and repoint their only literals, at
  0x080526B4 and 0x080526C4.
- **An edited sheet:** `sprite_codec.tile` at 4 bits a pixel, written over the old one at its own size.
- **A new sprite, 153 and up:** append the sheet; copy the 153-pointer sheet table with the new entry to free space and
  repoint its 8 literals (**Code references** above); write its bank into the free byte after `g82AD20C`. There are 17
  such bytes, so 17 new sprites at most.
- **An added bank:** write its 16 colours over that bank's 32 zero bytes in `gOverworldEntityPalettes`.

Number new ids in order, without gaps. Take addresses, face counts and sheet sizes from the manifest of the original
ROM: the readers in `sprite_codec.py` don't understand a ROM whose tables have moved. A new id shows only where a map or
a script names it.
