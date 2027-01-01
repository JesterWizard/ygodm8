"""Start a new character's portrait from its official art, for the sprite skill (SKILL.md step 3, "A new character").

Native portraits are close crops shaded in many small steps (style-guide.md: 54 to 63 colours, one-colour regions of
about two pixels) inside a gold frame that is part of each 64x64 picture, with a transparent edge outside it. This
crops the art to --box, shrinks it by area averaging into the frame's inside (x 4-59, y 5-58) so its shading survives,
darkens the pixels the art's own black lines cover, and lays the frame and the transparent edge of a native portrait
(--frame) around it. The result is full colour: put it on 63 colours with `fit_art.py fit OUT <any extracted face>
c52-<name>-e0-neutral.png --new`, then do the hand pass (eyes, outline) and `style_check.py check`. Official art and
the owner's pictures stay out of the repository (craft.md, Sources).

  python3 scripts/portrait_kit.py ART --box X,Y,W,H OUT.png [--frame 9] [--line 70] [--ink 0.2]
                                                      [--like 9,3 --sheet LOOK.png]

Choosing --box: the natives fill the frame with the face, the eyes about row 27 of 64 and the chin about row 52, the
hair cut by the frame's top; so the box runs from the bangs to just under the chin, as wide as the cheeks plus a
quarter, in the inside's shape (56 wide by 54 tall).
"""
import argparse
from pathlib import Path
from PIL import Image, ImageDraw

DEFAULT_MANIFEST = Path('extract/manifest.json')
INNER = (4, 5, 59, 58)              # the picture inside the frame (style-guide.md, Portraits)
INK = (24, 16, 24)                  # the darkest line colour, as native portraits ink


def face(character, manifest_path):
    folder = Path(manifest_path).parent / 'portraits'
    found = sorted(folder.glob(f'c{character:02d}-*-e0-*.png'))
    if not found:
        raise SystemExit(f'no extracted face 0 for character {character} in {folder}')
    return Image.open(found[0])


def pixels(image): return list(image.get_flattened_data() if hasattr(image, 'get_flattened_data') else image.getdata())


def compose(art_path, box, frame, line, ink):
    x, y, w, h = box
    art = Image.open(art_path).convert('RGBA')
    white = Image.new('RGBA', art.size, (255, 255, 255, 255))
    white.alpha_composite(art)
    crop = white.convert('RGB').crop((x, y, x + w, y + h))
    iw, ih = INNER[2] - INNER[0] + 1, INNER[3] - INNER[1] + 1
    inside = crop.resize((iw, ih), Image.BOX)
    cover = crop.convert('L').point(lambda v: 255 if v < line else 0).resize((iw, ih), Image.BOX)
    ip, cp = inside.load(), cover.load()
    for yy in range(ih):
        for xx in range(iw):
            k = min(1.0, max(0.0, (cp[xx, yy] / 255 - ink) / (1 - ink) * 2))
            c = ip[xx, yy]
            ip[xx, yy] = tuple(round(c[i] * (1 - k) + INK[i] * k) for i in range(3))
    native = frame.convert('RGBA')
    index = pixels(frame)
    out = Image.new('RGBA', (64, 64))
    op, npx = out.load(), native.load()
    for yy in range(64):
        for xx in range(64):
            if index[yy * 64 + xx] == 0:
                op[xx, yy] = (0, 0, 0, 0)
            elif INNER[0] <= xx <= INNER[2] and INNER[1] <= yy <= INNER[3]:
                op[xx, yy] = ip[xx - INNER[0], yy - INNER[1]] + (255,)
            else:
                op[xx, yy] = npx[xx, yy]
    return out


def sheet(draft, like, manifest_path, out):
    faces = [('draft', draft)] + [(str(c), face(c, manifest_path)) for c in like]
    s = 5
    image = Image.new('RGB', (len(faces) * (64 * s + 8) + 8, 64 * s + 30), (40, 40, 44))
    d = ImageDraw.Draw(image)
    for k, (label, f) in enumerate(faces):
        rgba = f.convert('RGBA')
        if f.mode == 'P':
            rgba.putdata([(255, 0, 255, 255) if i == 0 else c for i, c in zip(pixels(f), pixels(rgba))])
        x = 8 + k * (64 * s + 8)
        d.text((x, 4), label, fill=(230, 230, 230))
        image.paste(rgba.convert('RGB').resize((64 * s, 64 * s), Image.NEAREST), (x, 22))
    image.save(out)
    print(out)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('art')
    ap.add_argument('--box', required=True, help='X,Y,W,H of the crop in the art')
    ap.add_argument('out')
    ap.add_argument('--frame', type=int, default=9, help='the native character whose frame and edge to use')
    ap.add_argument('--line', type=int, default=70, help='art luminance under which a pixel is a black line')
    ap.add_argument('--ink', type=float, default=0.2, help='line cover over which a pixel darkens toward ink')
    ap.add_argument('--like', default='')
    ap.add_argument('--sheet')
    ap.add_argument('--manifest', default=DEFAULT_MANIFEST)
    a = ap.parse_args(argv)
    if not 0 <= a.ink < 1:          # compose divides by 1 - ink
        ap.error(f'--ink {a.ink}: the line cover a pixel darkens over is a share from 0 up to, not including, 1')
    box = tuple(int(v) for v in a.box.split(','))
    out = compose(a.art, box, face(a.frame, a.manifest), a.line, a.ink)
    out.save(a.out)
    print(f'{a.out}: {len({c for c in pixels(out) if c[3]})} colours before the fit')
    if a.sheet:
        sheet(out, [int(c) for c in a.like.split(',') if c.strip()], a.manifest, a.sheet)


if __name__ == '__main__':
    main()
