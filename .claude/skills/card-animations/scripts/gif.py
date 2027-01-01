"""python3 gif.py <raw 240x160 RGB frames, 50 a second> <out.gif> [scale=3]. gif.js calls it.
Dot for dot: each GIF frame stores only the dots that changed, with its own colors, because the usual GIF writers share one
palette over the whole film and dither. It reads the file back and says how far any dot is off."""
import struct
import sys

import numpy as np
from PIL import Image, GifImagePlugin

W, H, TICK, HOLD = 240, 160, 2, 80      # TICK: hundredths of a second a frame; HOLD: extra time on the last frame


def rgb(c):
    return np.stack([c >> 16, c >> 8 & 255, c & 255], -1).astype(int)


def encode(raw, scale):
    code = (raw[..., 0].astype(np.uint32) << 16) | (raw[..., 1].astype(np.uint32) << 8) | raw[..., 2]
    out = [b'GIF89a' + struct.pack('<HHBBB', W * scale, H * scale, 0x70, 0, 0), b'\x21\xff\x0bNETSCAPE2.0\x03\x01\x00\x00\x00']
    prev, items = None, []
    for f in code:
        if prev is not None and (f == prev).all():
            items[-1][0] += TICK
            continue
        changed = np.ones_like(f, bool) if prev is None else f != prev
        ys, xs = np.where(changed)
        y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
        part, m = f[y0:y1, x0:x1].copy(), changed[y0:y1, x0:x1]
        cols, n = np.unique(part[m], return_counts=True)
        if len(cols) > 255:             # only on full redraws: the rarest colors take their nearest neighbor
            order = np.argsort(-n)
            keep, rare = np.sort(cols[order[:255]]), cols[order[255:]]
            near = keep[((rgb(rare)[:, None] - rgb(keep)[None]) ** 2).sum(-1).argmin(1)]
            for a, b in zip(rare, near):
                part[part == a] = b
            cols = keep
        clear = 255 if len(cols) > 127 else len(cols)
        idx = np.where(m, np.minimum(np.searchsorted(cols, part), len(cols) - 1), clear).astype(np.uint8)
        pal = np.zeros((256, 3), np.uint8)
        pal[:len(cols)] = rgb(cols)
        im = Image.fromarray(np.repeat(np.repeat(idx, scale, 0), scale, 1))
        im.putpalette(pal[:max(clear + 1, 2)].tobytes())
        data = GifImagePlugin.getdata(im, (int(x0) * scale, int(y0) * scale), include_color_table=True, optimize=False)
        items.append([TICK, clear, b''.join(data)])
        shown = f.copy()
        shown[y0:y1, x0:x1][m] = part[m]
        prev = f
    items[-1][0] += HOLD
    for delay, clear, data in items:
        out += [b'\x21\xf9\x04' + struct.pack('<BHB', 0x05, delay, clear) + b'\x00', data]
    return b''.join(out + [b'\x3b'])


def main():
    raw = np.fromfile(sys.argv[1], np.uint8).reshape(-1, H, W, 3)
    path, scale = sys.argv[2], int(sys.argv[3]) if len(sys.argv) > 3 else 3
    data = encode(raw, scale)
    with open(path, 'wb') as f:
        f.write(data)
    im, t, worst = Image.open(path), 0, 0
    for i in range(im.n_frames):
        im.seek(i)
        shown = np.asarray(im.convert('RGB'))[scale // 2::scale, scale // 2::scale].astype(int)
        worst = max(worst, int(abs(shown - raw[min(round(t / (10 * TICK)), len(raw) - 1)]).max()))
        t += im.info['duration']
    print(f'{path}: {len(data) / 1e6:.1f} MB, {t / 1000:.1f} s, worst dot off by {worst} of 255')


if __name__ == '__main__':
    main()
