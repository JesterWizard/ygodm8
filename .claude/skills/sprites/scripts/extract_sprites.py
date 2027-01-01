"""Dump every character portrait and overworld sprite sheet of the original ROM to indexed PNGs, with a manifest and
contact sheets (formats in formats.md).

    python3 scripts/extract_sprites.py YOUR_ROM.gba [--out extract]

It reads the original game's ROM, checks its SHA-1, and writes only under --out. The dumped art is the original
game's: keep it to yourself and out of any repository. It never writes a ROM.

- portraits/cNN-<name>-eM-<expression>.png: 64x64, 256-entry palette; a pixel's index is its byte in the ROM, entries
  192-255 are the character's 64 colours, entry 0 is transparent and entries 1-191 are magenta filler. A face that
  reuses another face's image gets no file of its own; the manifest names the face it shares.
- overworld/sNNN-<name>.png: 128 pixels wide, 16-entry palette (the OBJ bank it is drawn with; entry 0 transparent);
  a pixel's index is its 4-bit value.
- manifest.json: every table, address, file offset, compressed size and palette the files came from.
- contact-portraits.png, contact-overworld.png: everything at 1x on a grey ground, labelled, for a quick look.

The ROM holds no names: names.json has those of the public decompilation, and lists the nine unused sheets whose
colours fit no palette of this game (decomp_check in the manifest), which the style guide leaves out.
"""
import argparse, hashlib, json, sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
import sprite_codec as sc

FILLER = (255, 0, 255)          # palette entries the format never uses: magenta, so a stray index shows at once
GROUND, INK = (96, 96, 96), (255, 255, 255)


def h(value): return f'0x{value:08X}' if value >= sc.ROM_BASE else f'0x{value:06X}'
def slug(name): return name.lower().replace('_', '-')


def indexed(width, height, pixels, colours):
    """An indexed PNG image whose entry 0 is transparent; `colours` is the RGB list, padded to its length."""
    image = Image.new('P', (width, height))
    image.putdata(pixels)
    image.putpalette([c for rgb in colours for c in rgb])
    image.info['transparency'] = 0
    return image


def portraits(rom, out, names, expressions):
    entries, images = [], {}
    for c, character in enumerate(sc.portrait_characters(rom)):
        pal_at = sc.portrait_palette_address(rom, c)
        colours = sc.palette(rom, pal_at, sc.PORTRAIT_COLOURS)
        full = [FILLER] * sc.PORTRAIT_PALETTE_BASE + [sc.rgb(v) for v in colours]
        full[0] = (0, 0, 0)
        faces = []
        for e, address in enumerate(character['faces']):
            face = {'face': e, 'expression': expressions[e], 'slot': h(character['array'] + 4 * e),
                    'address': h(address)}
            if address in images:
                faces.append({**face, 'same_image_as': images[address]})
                continue
            raw, size = sc.lz77_decode(rom, sc.offset(address))
            assert len(raw) == sc.PORTRAIT_SIZE ** 2, (c, e, len(raw))
            pixels = sc.untile(raw, sc.PORTRAIT_SIZE, sc.PORTRAIT_SIZE, 8)
            name = f'portraits/c{c:02d}-{slug(names[c])}-e{e}-{slug(expressions[e])}.png'
            if out: indexed(sc.PORTRAIT_SIZE, sc.PORTRAIT_SIZE, pixels, full).save(out / name)
            images[address] = {'face': e, 'file': name}
            faces.append({**face, 'rom_offset': h(sc.offset(address)), 'compressed_size': size,
                          'stored_size': (size + 3) // 4 * 4, 'file': name, 'transparent_pixels': pixels.count(0),
                          'colours_used': len({v for v in pixels if v}),
                          'stray_values': sorted({v for v in pixels if 0 < v <= sc.PORTRAIT_PALETTE_BASE})})
        entries.append({'character': c, 'name': names[c], 'face_array': h(character['array']),
                        'face_count': len(faces), 'palette': {'id': c, 'address': h(pal_at),
                        'rom_offset': h(sc.offset(pal_at)), 'bgr555': [f'{v:04X}' for v in colours]},
                        'faces': faces})
    return entries


def overworld(rom, out, names):
    addresses, banks, frames = sc.sheet_addresses(rom), sc.sheet_banks(rom), sc.frame_tiles(rom)
    drawn, palettes = sc.drawn_banks(banks), sc.overworld_palettes(rom)
    sheets = []
    for s, (address, size) in enumerate(zip(addresses, sc.sheet_sizes(addresses))):
        height = size * 2 // sc.SHEET_WIDTH
        pixels = sc.untile(rom[sc.offset(address):sc.offset(address) + size], sc.SHEET_WIDTH, height, 4)
        name = f'overworld/s{s:03d}-{slug(names[s])}.png'
        if out: indexed(sc.SHEET_WIDTH, height, pixels, [sc.rgb(v) for v in palettes[drawn[s]]['bgr555']]).save(out / name)
        sheets.append({'sprite': s, 'name': names[s], 'slot': h(sc.SHEET_TABLE + 4 * s), 'address': h(address),
                       'rom_offset': h(sc.offset(address)), 'size': size, 'width': sc.SHEET_WIDTH, 'height': height,
                       'cells': (height // sc.FRAME_SIZE) * (sc.SHEET_WIDTH // sc.FRAME_SIZE),
                       'bank': banks[s], 'drawn_with_bank': drawn[s], 'file': name,
                       'colours_used': sorted({v for v in pixels if v})})
    users = {b: [s['sprite'] for s in sheets if s['bank'] == b] for b in range(sc.OVERWORLD_BANKS)}
    return {'sheets': sheets, 'frame_tiles': frames,
            'running_sheets': {str(k): v for k, v in sc.RUNNING_SHEETS.items()},
            'banks': [{'bank': p['bank'], 'address': h(p['address']), 'rom_offset': h(sc.offset(p['address'])),
                       'bgr555': [f'{v:04X}' for v in p['bgr555']], 'sprites': users[p['bank']]} for p in palettes]}


def label(draw, xy, text, font):
    draw.text(xy, text, fill=INK, font=font)


def contact_portraits(out, entries, font):
    """One row per character (two columns of characters), each face at 1x; a shared image shows again in place."""
    cell, pad, gutter = sc.PORTRAIT_SIZE, 4, 118
    per_column, faces_max = (len(entries) + 1) // 2, max(e['face_count'] for e in entries)
    width_one = gutter + faces_max * (cell + pad)
    sheet = Image.new('RGB', (2 * width_one + pad, 14 + per_column * (cell + pad + 12)), GROUND)
    draw = ImageDraw.Draw(sheet)
    label(draw, (pad, 1), 'Character id and name; columns are faces e0-e9; "=eK" reuses face K\'s image', font)
    for i, entry in enumerate(entries):
        x0, y0 = (i // per_column) * width_one + pad, 14 + (i % per_column) * (cell + pad + 12)
        label(draw, (x0, y0 + cell // 2 - 6), f'c{entry["character"]:02d}', font)
        label(draw, (x0, y0 + cell // 2 + 6), entry['name'][:19].lower(), font)
        for face in entry['faces']:
            shared = face.get('same_image_as')
            image = Image.open(out / (shared['file'] if shared else face['file'])).convert('RGBA')
            x = x0 + gutter + face['face'] * (cell + pad)
            sheet.paste(image, (x, y0 + 12), image)
            label(draw, (x, y0), f'e{face["face"]}' + (f'=e{shared["face"]}' if shared else ''), font)
    sheet.save(out / 'contact-portraits.png')


def contact_overworld(out, sheets, font):
    """Every sheet at 1x, twelve to a row, labelled with its sprite id, the bank it is drawn with, and its name."""
    across, pad = 12, 8
    rows = [sheets[i:i + across] for i in range(0, len(sheets), across)]
    heights = [max(s['height'] for s in row) + 14 + pad for row in rows]
    sheet = Image.new('RGB', (across * (sc.SHEET_WIDTH + pad) + pad, sum(heights) + pad), GROUND)
    draw = ImageDraw.Draw(sheet)
    y = pad
    for row, row_height in zip(rows, heights):
        for k, s in enumerate(row):
            x = pad + k * (sc.SHEET_WIDTH + pad)
            label(draw, (x, y), f's{s["sprite"]:03d} b{s["drawn_with_bank"]} {s["name"][:13].lower()}', font)
            image = Image.open(out / s['file']).convert('RGBA')
            sheet.paste(image, (x, y + 14), image)
        y += row_height
    sheet.save(out / 'contact-overworld.png')


def build_manifest(rom, out=None, names=None):
    """The manifest of the base ROM `rom`; with `out`, each PNG is also written under it. `names` (characters,
    expressions, sprites) come from names.json; without them, numbers stand in, which changes only
    names and file names."""
    names = names or ([str(c) for c in range(sc.PORTRAIT_CHARACTERS)], [str(e) for e in range(10)],
                      [str(s) for s in range(sc.SHEET_COUNT)])
    entries = portraits(rom, out, names[0], names[1])
    world = overworld(rom, out, names[2])
    return {
        'rom': {'sha1': hashlib.sha1(rom).hexdigest(), 'size': len(rom)},
        'tool': 'extract_sprites.py',
        'formats': 'formats.md',
        'portraits': {'table': h(sc.PORTRAITS), 'palette_table': h(sc.PORTRAIT_PALETTES),
                      'palette_arrays': h(sc.PORTRAIT_PALETTE_ARRAYS), 'characters': entries,
                      'slots': sum(e['face_count'] for e in entries),
                      'images': sum(1 for e in entries for f in e['faces'] if 'file' in f)},
        'overworld': {'sheet_table': h(sc.SHEET_TABLE), 'bank_table': h(sc.SHEET_BANKS),
                      'palette_table': h(sc.OVERWORLD_PALETTES), 'frame_table': h(sc.FRAME_TILES), **world},
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    parser.add_argument('rom', type=Path, help='your own copy of the original game')
    parser.add_argument('--out', type=Path, default=Path('extract'))
    args = parser.parse_args()
    rom = args.rom.read_bytes()
    sha1 = hashlib.sha1(rom).hexdigest()
    if sha1 != sc.BASE_ROM_SHA1:
        raise SystemExit(f'Wrong base ROM: SHA-1 {sha1}, expected {sc.BASE_ROM_SHA1} ({args.rom})')
    out = args.out.resolve()
    for folder in ('portraits', 'overworld'):
        (out / folder).mkdir(parents=True, exist_ok=True)
        for old in (out / folder).glob('*.png'): old.unlink()
    font = ImageFont.load_default()
    names = json.loads((Path(__file__).resolve().parent / 'names.json').read_text(encoding='utf-8'))
    manifest = build_manifest(rom, out, (names['characters'], names['expressions'], names['sprites']))
    manifest['decomp_check'] = {'sheets_with_other_decomp_colours': names['unused_colours']}
    (out / 'manifest.json').write_text(json.dumps(manifest, indent=1))
    entries, world = manifest['portraits']['characters'], manifest['overworld']
    contact_portraits(out, entries, font)
    contact_overworld(out, world['sheets'], font)
    print(f'{manifest["portraits"]["images"]} portrait images ({manifest["portraits"]["slots"]} face slots, '
          f'{len(entries)} characters), {len(world["sheets"])} overworld sheets, {len(world["banks"])} palette banks')
    print(out)


if __name__ == '__main__':
    main()
