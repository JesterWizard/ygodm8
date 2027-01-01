"""Put a full-colour drawing on a sprite PNG's palette, for the sprites skill (SKILL.md).

The game draws palette indices, so art reaches the ROM only as an indexed PNG laid out like the extractor's
(formats.md). `fit` starts from an extracted PNG of the same kind, whose palette length and
transparent index 0 come with it, and writes indices into it. The palette stays as it was, except with --new, which
gives a new character (52 and up) 63 colours of its own in entries 193-255.

  python3 scripts/fit_art.py fit DRAWING TEMPLATE OUT [--new [OTHER_FACE ...]]
  python3 scripts/fit_art.py fit DRAWING bank:N OUT
  python3 scripts/fit_art.py banks DRAWING [--manifest PATH]

fit: DRAWING is at the template's size and layout (a portrait 64x64; a sheet 128 wide in 32x32 frames). Alpha
under 128 becomes index 0; every other pixel takes the nearest of the template's colours (a portrait's 193-255, a
sheet's 1-15), compared in BGR555 as the game shows them. --new (portraits only) first picks 63 colours from DRAWING
and the OTHER_FACE drawings named after it, by median cut and then, for the entries left free where picks share a
5-bit colour, the shades served worst, so a shaded drawing keeps up to 63 colours (natives use 54 to 63,
style-guide.md). A character's faces share one palette: fit face 0 with --new naming the
others, then each other face with face 0's PNG as its template and no --new. A TEMPLATE of bank:N (a new sprite's
sheet in added bank N, which no extracted sheet is drawn with) is an empty sheet of DRAWING's size in that bank's
colours, from banks.json.
banks: ranks banks 0-6 and the added banks that banks.json lists by how far the drawing's colours land from each bank's nearest colour, the evidence for
"if his colours fit" (formats.md). Neither validates: run validate_sprites.py on OUT before it goes anywhere.
"""
import argparse, json, sys
from collections import Counter
from pathlib import Path
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import sprite_codec as sc
import validate_sprites as vs

DEFAULT_MANIFEST = Path('extract/manifest.json')
OWN_COLOURS = range(193, 256)      # a portrait's drawable entries; 192 is black and never drawn
BANK_COLOURS = range(1, 16)        # a sheet's; 0 is transparent
SPRITE_BANKS = 7                   # sprites use banks 0-6


def five(colour): return tuple(v >> 3 for v in colour)      # the game's 5-bit channels, as the validator reads them


def game(colour): return sc.rgb(sum(v << 5 * k for k, v in enumerate(five(colour))))   # as the GBA shows it


def distance(a, b): return sum((x - y) ** 2 for x, y in zip(five(a), five(b))) ** 0.5


def nearest(colour, palette): return min(palette, key=lambda i: distance(colour, palette[i]))


def rgba(path):                    # a drawing's pixels as (r, g, b, alpha), in row order, and its size
    image = Image.open(path).convert('RGBA')
    data = image.tobytes()
    return [tuple(data[i:i + 4]) for i in range(0, len(data), 4)], image.size


def opaque(pixels): return Counter(p[:3] for p in pixels if p[3] >= 128)


def bank_template(name, size, banks_path=None):
    """An empty sheet of `size` in the colours of the added bank that `name` ('bank:10') names."""
    added = vs.load_added_banks(banks_path or vs.DEFAULT_BANKS)
    if not name[5:].isdigit() or int(name[5:]) not in added:
        raise SystemExit(f'{name}: not an added bank in {Path(banks_path or vs.DEFAULT_BANKS).name} '
                         f'({", ".join(f"bank:{b}" for b in sorted(added)) or "it lists none"}); for banks 0-6 the '
                         'template is an extracted sheet drawn with that bank')
    if size[0] != sc.SHEET_WIDTH or size[1] not in vs.NEW_SHEET_HEIGHTS:
        raise SystemExit(f'the drawing is {size}: a new sprite\'s sheet is {sc.SHEET_WIDTH} wide and '
                         f'{" or ".join(map(str, vs.NEW_SHEET_HEIGHTS))} high')
    template = Image.new('P', size, 0)
    template.putpalette([v for c in added[int(name[5:])] for v in sc.rgb(c)])
    template.info['transparency'] = 0
    return template


def fit(drawing_path, template_path, out_path, new, banks_path=None):
    drawing, size = rgba(drawing_path)
    template = (bank_template(str(template_path), size, banks_path) if str(template_path).startswith('bank:')
                else Image.open(template_path))
    entries = len(template.getpalette() or []) // 3
    if template.mode != 'P' or entries not in (16, 256):
        raise SystemExit(f'{template_path}: not an extracted portrait or sheet (indexed, 256 or 16 entries)')
    if size != template.size:
        raise SystemExit(f'{drawing_path} is {size}, the template {template.size}: draw at the template\'s size')
    palette, portrait, was = template.getpalette(), entries == 256, template.tobytes()
    if new is not None:
        if not portrait: raise SystemExit("--new is for a new character's portrait: a sheet takes a bank's colours")
        drawn = sum((opaque(rgba(p)[0]) for p in new), opaque(drawing))
        if not drawn:
            raise SystemExit(f'{drawing_path}: every pixel is transparent (alpha under 128), so there are no colours '
                             'to pick')
        strip = Image.new('RGB', (sum(drawn.values()), 1))
        strip.putdata([c for c, n in sorted(drawn.items()) for _ in range(n)])
        found = strip.quantize(len(OWN_COLOURS), method=Image.Quantize.MEDIANCUT).getpalette()
        picked = list(dict.fromkeys(game(found[i:i + 3]) for i in range(0, min(len(found), 3 * len(OWN_COLOURS)), 3)))
        shades = Counter()
        for c, n in drawn.items():
            shades[game(c)] += n
        while len(picked) < len(OWN_COLOURS):   # picks that share a 5-bit colour leave entries free: each goes to
            gap = {c: min(distance(c, p) for p in picked) for c in shades}   # the shade served worst, by pixel count
            worst = max(shades, key=lambda c: shades[c] * gap[c])
            if not gap[worst]:
                break
            picked.append(worst)
        picked += [(0, 0, 0)] * (len(OWN_COLOURS) - len(picked))
        palette[3 * OWN_COLOURS[0]:3 * entries] = [v for c in picked for v in c]
        template.putpalette(palette)
    colours = {i: tuple(palette[3 * i:3 * i + 3]) for i in (OWN_COLOURS if portrait else BANK_COLOURS)}
    index = {c: nearest(c, colours) for c in opaque(drawing)}

    def pick(pixel, old):          # an unedited pixel keeps its index: a palette can hold one colour twice
        if pixel[3] < 128: return 0
        if new is None and old in colours and five(colours[old]) == five(pixel[:3]): return old
        return index[pixel[:3]]
    indices = bytes(pick(p, old) for p, old in zip(drawing, was))
    template.frombytes(indices)
    template.save(out_path)        # the template's palette and its transparency (index 0) are saved with it
    changed = sum(a != b for a, b in zip(indices, was))
    print(f'{out_path}: {len(index)} drawing colours on {len(set(index.values()))} of {len(colours)} entries; '
          f'{changed} pixels differ from the template')


def banks(drawing_path, manifest_path, banks_path=None):
    drawn = opaque(rgba(drawing_path)[0])
    if not drawn:
        raise SystemExit(f'{drawing_path}: every pixel is transparent (alpha under 128), so there are no colours to rank')
    total, ranked = sum(drawn.values()), []
    manifest = json.loads(Path(manifest_path).read_text())
    added = [{'bank': b, 'bgr555': [f'{c:04X}' for c in colours], 'sprites': [], 'added': True}
             for b, colours in sorted(vs.load_added_banks(banks_path or vs.DEFAULT_BANKS, manifest).items())]
    for bank in manifest['overworld']['banks'][:SPRITE_BANKS] + added:
        colours = {i: sc.rgb(int(v, 16)) for i, v in enumerate(bank['bgr555']) if i in BANK_COLOURS}
        far = {c: distance(c, colours[nearest(c, colours)]) for c in drawn}
        ranked.append((sum(far[c] * n for c, n in drawn.items()) / total, max(far.values()), bank))
    print('bank  mean  worst  (5-bit units, from the nearest colour)  sprites drawn with it')
    for mean, worst, bank in sorted(ranked, key=lambda r: r[0]):
        print(f"{bank['bank']:>4}  {mean:4.1f}  {worst:5.1f}  " + ('added bank (banks.json): new sprites only'
              if bank.get('added') else f"{len(bank['sprites'])}: "
              f"{', '.join(map(str, bank['sprites'][:12]))}{' ...' * (len(bank['sprites']) > 12)}"))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    sub = parser.add_subparsers(dest='action', required=True)
    one = sub.add_parser('fit', help='write DRAWING into TEMPLATE\'s palette as OUT')
    one.add_argument('drawing'); one.add_argument('template'); one.add_argument('out')
    one.add_argument('--new', nargs='*', metavar='OTHER_FACE',
                     help="a new character's portrait: 63 colours of its own, picked from DRAWING and OTHER_FACEs")
    rank = sub.add_parser('banks', help='rank banks 0-6 and the added bank for DRAWING')
    rank.add_argument('drawing'); rank.add_argument('--manifest', default=str(DEFAULT_MANIFEST))
    args = parser.parse_args()
    if args.action == 'fit': fit(args.drawing, args.template, args.out, args.new)
    else: banks(args.drawing, args.manifest)
