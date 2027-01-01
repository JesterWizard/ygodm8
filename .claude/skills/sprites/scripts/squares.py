"""Cuts art into enlarged squares, so that a checker looks at every part of it. references/squares.md says how to check.

  python3 squares.py PICTURE.png ... --out DIR                     each picture in squares of 32 dots
  python3 squares.py FACE.png --size 16 --out DIR                  characters and other small sprites: squares of 16
  python3 squares.py SHEET.png --size 16 --frame 32x32 --out DIR   a sheet of frames, three neighbors side by side
  python3 squares.py OLD.png NEW.png --side 2 --changed --out DIR  two versions side by side, only what differs
  python3 kit/squares.py --scene ID --at 12,30,48 --out DIR        frames of a scene of the kit, each between the frame
                                                                   before it and the one after it

DIR gets page-1.png and so on, the squares enlarged, and one map-*.png for each picture or frame: the whole of it, with
the letters and numbers that name the squares (b3 is the second column, third row). The squares lie on the console's
8-dot blocks. Each is shown with 4 dots of its neighbors on every side; the white ticks around it mark where it ends.
Grey is outside the picture, green is see-through. Squares with nothing in them are left out.

Of a scene's frame it shows the squares that changed since the frame checked before (for the first one, since the board
before the scene). A square that only got darker, changed its tint or shook along with the whole field is left out, and
its map has a small cross there: look at the map, in case something was left out that should not have been."""
import argparse
import json
import subprocess
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

RIM, GAP, LABEL = 4, 8, 14                      # dots of the neighbors; pixels between pictures; pixels for a name
APART = 28                                      # pixels between one square and the next one on the page
PAGE_W, PAGE_H, ACROSS = 1560, 1050, 4
OUTSIDE, CLEAR, PAPER, INK = (96, 96, 96), (104, 160, 96), (24, 24, 28), (255, 255, 255)
DUMP = """const K=require(process.argv[1]),id=process.argv[2];
if(!K.SCENES[id]){console.error('no scene '+id+'; there are '+Object.keys(K.SCENES).join(' '));process.exit(1)}
const at=JSON.parse(process.argv[3]),L=K.lengthOf(id),a=new Uint8Array(K.W*K.H*4),out=[];
const bad=at.filter(t=>t+K.LEAD<0||t+K.LEAD>=L);
if(bad.length){console.error(`the scene has the frames ${-K.LEAD} to ${L-K.LEAD-1}, not ${bad}`);process.exit(1)}
const still={dx:0,dy:0,dim:0,dimCards:0,white:0,lit:0,black:0,tint:null,bar:false};     // no shake, the field's own light
for(const t of at)for(const plain of [{},still]){
  K.render(Object.assign(K.play(id,t+K.LEAD),plain),a);out.push(Buffer.from(a))}
require('fs').writeFileSync(1,JSON.stringify([K.W,K.H])+'\\n');for(const b of out)require('fs').writeFileSync(1,b)"""


def name(col, row):
    return (chr(97 + col) if col < 26 else chr(96 + col // 26) + chr(97 + col % 26)) + str(row + 1)


def grid(shape, size):
    """The squares of a picture of this shape, row by row, as (col, row)."""
    h, w = shape[:2]
    return [(c, r) for r in range(-(-h // size)) for c in range(-(-w // size))]


def cut(art, col, row, size, rim=RIM):
    """The square with its rim, as RGB; what lies outside the picture is grey."""
    side = size + 2 * rim
    out = np.empty((side, side, 3), np.uint8)
    out[:] = OUTSIDE
    x, y = col * size - rim, row * size - rim
    h, w = art.shape[:2]
    x0, y0, x1, y1 = max(x, 0), max(y, 0), min(x + side, w), min(y + side, h)
    part = art[y0:y1, x0:x1]
    out[y0 - y:y1 - y, x0 - x:x1 - x] = np.where(part[..., 3:] > 0, part[..., :3], np.array(CLEAR, np.uint8))
    return out


def core(mask, col, row, size):
    return mask[row * size:(row + 1) * size, col * size:(col + 1) * size]


def tile(arts, col, row, size, zoom, label):
    """One square of each picture side by side, enlarged, with its name above and ticks where the square ends."""
    side = (size + 2 * RIM) * zoom
    out = Image.new('RGB', (len(arts) * (side + GAP) + APART, LABEL + side + GAP), PAPER)
    draw = ImageDraw.Draw(out)
    draw.text((2, 1), label, fill=INK)
    for i, art in enumerate(arts):
        x0 = i * (side + GAP)
        out.paste(Image.fromarray(cut(art, col, row, size)).resize((side, side), Image.NEAREST), (x0, LABEL))
        for d in (RIM * zoom, side - RIM * zoom):
            draw.line([(x0 + d, LABEL + side), (x0 + d, LABEL + side + 4)], fill=INK)
            draw.line([(x0 + side, LABEL + d), (x0 + side + 4, LABEL + d)], fill=INK)
    return out


def pages(tiles, out):
    """Lays the tiles out in pages and returns how many there are."""
    if not tiles:
        return 0
    w, h = max(t.width for t in tiles), tiles[0].height
    across = max(1, min(ACROSS, PAGE_W // w))
    each = across * max(1, PAGE_H // h)
    for n in range(0, len(tiles), each):
        part = tiles[n:n + each]
        page = Image.new('RGB', (min(across, len(part)) * w, -(-len(part) // across) * h), PAPER)
        for i, t in enumerate(part):
            page.paste(t, (i % across * w, i // across * h))
        page.save(out / f'page-{n // each + 1}.png')
    return -(-len(tiles) // each)


def draw_map(art, size, shown, path):
    """The whole picture with the names of the columns and rows on its rim and a small cross on squares left out."""
    h, w = art.shape[:2]
    zoom = max(1, min(8, 960 // max(w, h)))
    out = Image.new('RGB', (w * zoom + 20, h * zoom + 20), PAPER)
    flat = np.where(art[..., 3:] > 0, art[..., :3], np.array(CLEAR, np.uint8))
    out.paste(Image.fromarray(flat).resize((w * zoom, h * zoom), Image.NEAREST), (20, 20))
    draw = ImageDraw.Draw(out)
    for c, r in grid(art.shape, size):
        x, y = 20 + c * size * zoom, 20 + r * size * zoom
        if r == 0:
            draw.line([(x, 14), (x, 20)], fill=INK)
            draw.text((x + size * zoom // 2 - 3, 4), name(c, 0)[:-1], fill=INK)
        if c == 0:
            draw.line([(14, y), (20, y)], fill=INK)
            draw.text((4, y + size * zoom // 2 - 6), str(r + 1), fill=INK)
        if (c, r) not in shown:
            m = size * zoom // 2
            draw.line([(x + m - 4, y + m - 4), (x + m + 4, y + m + 4)], fill=INK)
            draw.line([(x + m - 4, y + m + 4), (x + m + 4, y + m - 4)], fill=INK)
    out.save(path)


def frames_of(art, frame):
    """The frames of a sheet, left to right and top to bottom."""
    w, h = frame
    if art.shape[1] % w or art.shape[0] % h:
        sys.exit(f'a picture of {art.shape[1]}x{art.shape[0]} dots does not divide into frames of {w}x{h}')
    return [art[y:y + h, x:x + w] for y in range(0, art.shape[0], h) for x in range(0, art.shape[1], w)]


def scene_frames(scene, numbers):
    """Frames of a scene of the kit this file lies in: {number: (as seen, without shake and in the field's own light)}."""
    kit = Path(__file__).resolve().parent / 'load.js'
    if not kit.exists():
        sys.exit('--scene needs the kit: copy this file into the kit/ of your work folder and run it there')
    run = subprocess.run(['node', '-e', DUMP, str(kit), scene, json.dumps(numbers)], capture_output=True)
    if run.returncode:
        err = run.stderr.decode(errors='replace').strip().splitlines()
        sys.exit(next((line for line in err if line.startswith('Error:')), '\n'.join(err)))
    head, raw = run.stdout.split(b'\n', 1)
    w, h = json.loads(head)
    return dict(zip(numbers, np.frombuffer(raw, np.uint8).reshape(-1, 2, h, w, 4)))


def groups_of_pictures(args):
    """[(label, pictures side by side, squares to show)] for pictures and sheets."""
    arts = []
    for path in args.pictures:
        try:
            art = np.asarray(Image.open(path).convert('RGBA'))
        except OSError as e:
            sys.exit(f'{path}: {e}')
        if args.frame:
            arts += [(f'{Path(path).stem} {i}', f) for i, f in enumerate(frames_of(art, args.frame))]
        else:
            arts.append((Path(path).stem, art))
    side = args.side or (3 if args.frame else 1)
    groups = []
    for i in range(0, len(arts), side):
        names, part = zip(*arts[i:i + side])
        if len({a.shape for a in part}) > 1:
            sys.exit('pictures laid side by side must have the same size: ' + ', '.join(names))
        full = np.any([a[..., 3] > 0 for a in part], 0)
        if args.changed:
            full = np.any([np.any(a != part[0], -1) for a in part[1:]] or [np.zeros_like(full)], 0)
        shown = [s for s in grid(part[0].shape, args.size) if core(full, *s, args.size).any()]
        groups.append((' | '.join(names), part, shown))
    return [g for g in groups if g[2]]


def groups_of_scene(args):
    keys = sorted(set(args.at))
    frames = scene_frames(args.scene, sorted({-1, *(k + d for k in keys for d in (-1, 0, 1))}))
    groups, before = [], frames[-1]
    for k in keys:
        near = [frames[k + d] for d in (-1, 0, 1)]
        part, moved = [f[0] for f in near], np.any([np.any(f[1] != before[1], -1) for f in near], 0)
        shown = [s for s in grid(part[0].shape, args.size) if core(moved, *s, args.size).any()]
        groups.append((f'{args.scene} {k - 1} | {k} | {k + 1}', part, shown))
        before = frames[k]
    return groups


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('pictures', nargs='*')
    p.add_argument('--out', type=Path, required=True)
    p.add_argument('--size', type=int, choices=(16, 32), default=32)
    p.add_argument('--frame', type=lambda s: tuple(int(v) for v in s.split('x')), metavar='WxH')
    p.add_argument('--side', type=int, metavar='N', help='how many pictures or frames lie side by side')
    p.add_argument('--changed', action='store_true', help='only squares in which the pictures side by side differ')
    p.add_argument('--scene', metavar='ID')
    p.add_argument('--at', type=lambda s: [int(v) for v in s.split(',')], metavar='FRAMES')
    args = p.parse_args(argv)
    if bool(args.scene) == bool(args.pictures) or bool(args.scene) != bool(args.at):
        p.error('give either pictures, or --scene with --at')
    groups = groups_of_scene(args) if args.scene else groups_of_pictures(args)
    args.out.mkdir(parents=True, exist_ok=True)
    for old in [*args.out.glob('page-*.png'), *args.out.glob('map-*.png')]:
        old.unlink()
    zoom = 240 // (args.size + 2 * RIM)
    tiles = []
    for label, part, shown in groups:
        middle = 1 if args.scene else 0
        file = 'map-' + (label.split(' | ')[middle].replace(' ', '-')) + '.png'
        draw_map(part[middle], args.size, set(shown), args.out / file)
        tiles += [tile(part, *s, args.size, zoom, f'{name(*s)}   {label}') for s in shown]
        total = len(grid(part[0].shape, args.size))
        print(f'{label}: {len(shown)} of {total} squares: ' + ' '.join(name(*s) for s in shown))
    print(f'squares: {len(tiles)}, pages: {pages(tiles, args.out)}, in {args.out}')


if __name__ == '__main__':
    main()
