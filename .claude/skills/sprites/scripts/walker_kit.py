"""Draw a new character's overworld walker as a text spec and compose the game's sheet from it, for the sprite skill
(SKILL.md; craft.md, "A new walker").

A spec is a plain-text drawing in role letters: one head per view and one body per walking frame, with a role table
mapping each letter to an index of the chosen palette bank. The kit builds the sheet the way the natives are built
(style-guide.md, Rules): each step frame is its view's head one row lower than in the standing frame, laid over that
frame's body, and the right-facing frames 9-11 are the left-facing frames 3-5 mirrored. A new character starts from a
template body in kit/ (drawn new to the natives' median proportions and their shared face, hands and feet), never from
another character's sheet (a new walker is a brand-new sprite).

  python3 scripts/walker_kit.py new OUT.txt --template teen-boy --name hero --sprite 153 --bank 3
  python3 scripts/walker_kit.py build SPEC OUT.png
  python3 scripts/walker_kit.py preview SPEC|PNG OUT.png [--like 49,3] [--before OLD.png]
                                                           [--gif OUT.gif]

Spec format. `#` starts a comment line. Header lines: `name:`, `sprite:`, `bank:` (0-6, or an added bank
that banks.json lists) and optionally `height:`
(192 or 256, the sheet's height). `role X N what` maps the letter X to bank index N (hex 1-f); `.` is transparent
(index 0). Blocks: `head VIEW ROW:` is the head as it sits in the standing frame, its first row at ROW; `body VIEW STEP
ROW:` is the body of step STEP (0 standing, 1 and 2 the steps), its first row at ROW. VIEW is down, side (facing left)
or up. A block's rows follow its header, every row exactly 32 characters (a frame's width), until a blank line. The
head is laid over the body, so a head's `.` shows the body under it.

build needs the extract (SKILL.md, Set up) for the colours of a bank of 0-6; an added bank's come from banks.json,
so its sheet builds without a ROM. preview draws the frames at 4x, the standing
frames beside the previous round's (--before) and the --like natives', all of them at 1x and 2x, and --gif writes the
four directions walking side by side: the pictures a round shows the owner.
"""
import argparse, json, re, sys
from pathlib import Path
from PIL import Image, ImageDraw

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import sprite_codec as sc
import validate_sprites as vs
KIT = HERE / 'kit'
DEFAULT_MANIFEST = Path('extract/manifest.json')

FRAME = 32
SPRITE_BANKS = 7                    # sprites use banks 0-6 (formats.md), as fit_art.py ranks,
BANKS_FILE = vs.DEFAULT_BANKS       # and new sprites also the added banks this file lists
VIEWS = ('down', 'side', 'up')      # frames 0-2, 3-5, 6-8; 9-11 are 3-5 mirrored (style-guide.md, Rules)
BOB = (0, 1, 1)                     # rows a step frame's head sits lower than the standing frame's (94 of 97 natives)
WALK_ORDER = (0, 1, 0, 2)           # stand, step, stand, other step: the preview's walk
BACKDROP = (104, 160, 96)           # a grass green, to judge the art on something like the game's maps


class SpecError(SystemExit):
    pass


def parse(path):
    """The spec as {'name', 'sprite', 'bank', 'height', 'roles': {letter: index}, 'heads': {view: (row, rows)},
    'bodies': {(view, step): (row, rows)}}; a malformed line stops with its line number."""
    spec = dict(name=None, sprite=None, bank=None, height=192, roles={}, notes={}, heads={}, bodies={})
    lines = Path(path).read_text(encoding='utf-8').splitlines()
    block, n = None, 0

    def fail(msg): raise SpecError(f'{path}:{n}: {msg}')

    for n, line in enumerate(lines, 1):
        if block is not None:
            if not line.strip():
                block = None
                continue
            if len(line) != FRAME:
                fail(f'a drawing row is {len(line)} characters; every row is {FRAME}')
            block.append(line)
            continue
        if not line.strip() or line.startswith('#'):
            continue
        if m := re.fullmatch(r'(name|sprite|bank|height):\s*(\S+)\s*', line):
            key, value = m.groups()
            if key != 'name' and not value.isdecimal():
                fail(f'`{key}:` takes a whole number, not {value!r}')
            spec[key] = value if key == 'name' else int(value)
        elif m := re.fullmatch(r'role (\S) ([0-9a-fA-F])\s*(.*)', line):
            letter, index, note = m.groups()
            if letter == '.' or int(index, 16) == 0:
                fail('`.` and index 0 are the transparent pixel; a role maps a letter to 1-f')
            spec['roles'][letter], spec['notes'][letter] = int(index, 16), note
        elif m := re.fullmatch(r'head (down|side|up) (\d+):\s*', line):
            view, row = m.group(1), int(m.group(2))
            block = []
            spec['heads'][view] = (row, block)
        elif m := re.fullmatch(r'body (down|side|up) ([012]) (\d+):\s*', line):
            view, step, row = m.group(1), int(m.group(2)), int(m.group(3))
            block = []
            spec['bodies'][(view, step)] = (row, block)
        else:
            fail(f'not a header, role or block line: {line!r}')
    for key in ('name', 'sprite', 'bank'):
        if spec[key] is None:
            raise SpecError(f'{path}: no `{key}:` line')
    if spec['height'] not in (192, 256):
        raise SpecError(f'{path}: height {spec["height"]}; a sheet is 128x192 or 128x256 (formats.md)')
    missing = [v for v in VIEWS if v not in spec['heads']] + [f'{v} {k}' for v in VIEWS for k in range(3)
                                                              if (v, k) not in spec['bodies']]
    if missing:
        raise SpecError(f'{path}: no block for {", ".join(missing)}')
    return spec


def lay(grid, row, rows, where):
    for dy, line in enumerate(rows):
        y = row + dy
        if not 0 <= y < FRAME:
            if line.strip('.'):
                raise SpecError(f'{where}: row {y} is outside the frame')
            continue
        for x, ch in enumerate(line):
            if ch != '.':
                grid[y][x] = ch


def compose(spec):
    """The twelve walking frames as letter grids, in frame order (direction x 3 + step)."""
    out = []
    for view in VIEWS:
        head_row, head = spec['heads'][view]
        for step in range(3):
            grid = [['.'] * FRAME for _ in range(FRAME)]
            body_row, body = spec['bodies'][(view, step)]
            lay(grid, body_row, body, f'body {view} {step}')
            lay(grid, head_row + BOB[step], head, f'head {view} (step {step})')
            out.append(grid)
    out += [[row[::-1] for row in out[3 + k]] for k in range(3)]
    return out


def added_banks(banks_path=None):
    """{bank: its 16 BGR555 colours} from the added-banks file (validate_sprites checks it against banks 0-6)."""
    return vs.load_added_banks(banks_path or BANKS_FILE)


def bank_palette(bank, manifest_path, banks_path=None):
    """The bank's colours as the extractor writes them: an added bank's from the banks file, another's from its first
    extracted sheet drawn with that bank."""
    added = added_banks(banks_path)
    if bank in added:
        return [v for c in added[bank] for v in sc.rgb(c)], 0, f'{Path(banks_path or BANKS_FILE).name} (added bank {bank})'
    if bank not in range(SPRITE_BANKS):
        raise SpecError(f'bank {bank}: sprites use banks 0-{SPRITE_BANKS - 1} and the added banks in '
                        f'{Path(banks_path or BANKS_FILE).name} ({", ".join(map(str, sorted(added))) or "none yet"})')
    if not Path(manifest_path).is_file():
        raise SpecError(f'{manifest_path}: no extract; bank {bank}\'s colours come from it (SKILL.md, Set up)')
    manifest = json.loads(Path(manifest_path).read_text())
    for sheet in manifest['overworld']['sheets']:
        if sheet.get('drawn_with_bank') == bank:
            image = Image.open(Path(manifest_path).parent / sheet['file'])
            return image.getpalette(), image.info.get('transparency'), sheet['file']
    raise SpecError(f'no extracted sheet is drawn with bank {bank}')


def build(spec, manifest_path, banks_path=None):
    grids = compose(spec)
    used = {ch for g in grids for row in g for ch in row if ch != '.'}
    unknown = sorted(used - set(spec['roles']))
    if unknown:
        raise SpecError(f'letters with no role line: {" ".join(unknown)}')
    palette, transparency, source = bank_palette(spec['bank'], manifest_path, banks_path)
    image = Image.new('P', (4 * FRAME, spec['height']), 0)
    image.putpalette(palette)
    for f, g in enumerate(grids):
        x0, y0 = (f % 4) * FRAME, (f // 4) * FRAME
        for y, row in enumerate(g):
            for x, ch in enumerate(row):
                if ch != '.':
                    image.putpixel((x0 + x, y0 + y), spec['roles'][ch])
    if transparency is not None:
        image.info['transparency'] = transparency
    return image, source


def tile(image, f):
    return image.crop(((f % 4) * FRAME, (f // 4) * FRAME, (f % 4 + 1) * FRAME, (f // 4 + 1) * FRAME))


def pixels(image): return list(image.get_flattened_data() if hasattr(image, 'get_flattened_data') else image.getdata())


def rgba(image, f, scale):
    t = tile(image, f).convert('RGBA')
    t.putdata([(0, 0, 0, 0) if i == 0 else c for i, c in zip(pixels(tile(image, f)), pixels(t))])
    return t.resize((FRAME * scale, FRAME * scale), Image.NEAREST)


def native(sprite, manifest_path):
    manifest = json.loads(Path(manifest_path).read_text())
    for sheet in manifest['overworld']['sheets']:
        if sheet['sprite'] == sprite:
            return Image.open(Path(manifest_path).parent / sheet['file']), sheet['name'].lower()
    raise SpecError(f'no extracted sheet {sprite}')


def load(path, manifest_path):
    if str(path).endswith('.txt'):
        spec = parse(path)
        return build(spec, manifest_path)[0], spec['name']
    return Image.open(path), Path(path).stem


def preview(draft, name, like, manifest_path, out, gif, before=None):
    """Frames 0-11 at 4x; the standing frames at 4x beside the previous round (--before) and the --like natives;
    then all of them at 1x and 2x on grass, the sizes the game shows."""
    groups = [(name, draft)] + ([('before', before)] if before is not None else [])
    groups += [(f'{s} {n}', im) for s, (im, n) in zip(like, [native(s, manifest_path) for s in like])]
    s4, pad = 4, 6
    cell = FRAME * s4 + pad
    group_w = 3 * cell + 2 * pad
    width = 12 * cell + pad
    per_row = max(1, (width - pad) // group_w)
    rows = -(-len(groups) // per_row)
    height = 22 + cell + 22 + rows * (cell + 18) + 22 + FRAME * 2 + 16
    sheet = Image.new('RGB', (width, height), (40, 40, 44))
    d = ImageDraw.Draw(sheet)

    def put(image, f, scale, x, y):
        t = rgba(image, f, scale)
        d.rectangle([x, y, x + t.width - 1, y + t.height - 1], fill=BACKDROP)
        sheet.paste(t, (x, y), t)

    y = 4
    d.text((pad, y), f'{name}: frames 0-11 at 4x (down, left, up, right; stand, step, step)', fill=(230, 230, 230))
    y += 18
    for f in range(12):
        put(draft, f, s4, pad + f * cell, y)
    y += cell + 4
    d.text((pad, y), 'standing frames at 4x', fill=(230, 230, 230))
    y += 18
    for k, (label, image) in enumerate(groups):
        x, gy = pad + (k % per_row) * group_w, y + (k // per_row) * (cell + 18)
        d.text((x, gy), label, fill=(230, 230, 230))
        for c, f in enumerate((0, 3, 6)):
            put(image, f, s4, x + c * cell, gy + 14)
    y += rows * (cell + 18)
    d.text((pad, y), 'at 1x and 2x, as the game shows them', fill=(230, 230, 230))
    y += 18
    d.rectangle([pad, y, width - pad, y + FRAME * 2 + 4], fill=BACKDROP)
    x = pad + 4
    for scale in (1, 2):
        for label, image in groups:
            for f in (0, 3, 6):
                if x + FRAME * scale < width - pad:
                    sheet.paste(rgba(image, f, scale), (x, y + 2), rgba(image, f, scale))
                x += FRAME * scale
            x += 6 * scale
        x += 16
    sheet.save(out)
    print(out)
    if gif:
        scale, frames = 4, []
        for t in range(8):
            panel = Image.new('RGB', (4 * FRAME * scale + 5 * pad, FRAME * scale + 2 * pad), (40, 40, 44))
            for direction in range(4):
                x = pad + direction * (FRAME * scale + pad)
                ImageDraw.Draw(panel).rectangle([x, pad, x + FRAME * scale - 1, pad + FRAME * scale - 1],
                                                fill=BACKDROP)
                t_img = rgba(draft, direction * 3 + WALK_ORDER[t % 4], scale)
                panel.paste(t_img, (x, pad), t_img)
            frames.append(panel)
        frames[0].save(gif, save_all=True, append_images=frames[1:], duration=160, loop=0)
        print(gif)


def new(out, template, name, sprite, bank, banks_path=None):
    src = KIT / f'template-{template}.txt'
    if not src.exists():
        raise SpecError(f'no template {src.name}; kit/ holds ' + ', '.join(p.name for p in KIT.glob('template-*.txt')))
    if Path(out).exists():
        raise SpecError(f'{out} exists; new never overwrites a drawing')
    if bank not in range(SPRITE_BANKS) and bank not in added_banks(banks_path):
        raise SpecError(f'bank {bank}: sprites use banks 0-{SPRITE_BANKS - 1} and the added banks in '
                        f'{Path(banks_path or BANKS_FILE).name} (fit_art.py banks ranks them for a drawing)')
    text = src.read_text(encoding='utf-8')
    text = re.sub(r'(?m)^name:.*$', f'name: {name}', text)
    text = re.sub(r'(?m)^sprite:.*$', f'sprite: {sprite}', text)
    text = re.sub(r'(?m)^bank:.*$', f'bank: {bank}', text)
    Path(out).write_text(text, encoding='utf-8')
    print(f'{out}: from {src.name}; map each role to bank {bank} (fit_art.py banks lists its colours), then draw')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('new', help='start a character spec from a template body')
    p.add_argument('out')
    p.add_argument('--template', default='teen-boy')
    p.add_argument('--name', required=True)
    p.add_argument('--sprite', type=int, required=True)
    p.add_argument('--bank', type=int, required=True)
    p = sub.add_parser('build', help='compose the sheet PNG from a spec')
    p.add_argument('spec')
    p.add_argument('out')
    p.add_argument('--manifest', default=DEFAULT_MANIFEST)
    p = sub.add_parser('preview', help='draw a spec or sheet beside native walkers, and its walk')
    p.add_argument('draft')
    p.add_argument('out')
    p.add_argument('--like', default='')
    p.add_argument('--before', help='the previous round\'s sheet, drawn beside the draft')
    p.add_argument('--gif')
    p.add_argument('--manifest', default=DEFAULT_MANIFEST)
    a = ap.parse_args(argv)
    if a.cmd == 'new':
        new(a.out, a.template, a.name, a.sprite, a.bank)
    elif a.cmd == 'build':
        image, source = build(parse(a.spec), a.manifest)
        image.save(a.out)
        print(f'{a.out}: 12 walking frames, the bank\'s colours from {source}')
    else:
        draft, name = load(a.draft, a.manifest)
        like = [int(s) for s in a.like.split(',') if s.strip()]
        before = load(a.before, a.manifest)[0] if a.before else None
        preview(draft, name, like, a.manifest, a.out, a.gif, before)


if __name__ == '__main__':
    main()
