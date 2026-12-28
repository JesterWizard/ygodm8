"""Gives the traced figures the card art's own fine detail.

The traces say which part of the art each shape is and how it moves. Frame by
frame, each shape takes the pixels of the art it was traced over, carried along
with it, and the card's frames are then reduced to 15 colours of their own.
Pixels a shape never showed at rest get its average colour; shapes and marks
that are not in the art keep their painted colours."""
import difflib
import os
import re
import struct
import tempfile

import numpy as np
from PIL import Image

from dump_card_art import huffman, symbols
from figlib import SIZE

INK = (12, 8, 16)


def card_art(name):
    """The 80x80 art of the card with this constant name, read from the built
    retail ROM."""
    ids = dict(re.findall(r"#define\s+(\w+)\s+(0x[0-9A-Fa-f]+|\d+)",
                          open("include/constants/card_ids.h").read()))
    card = int(ids[name], 0)
    rom = open("ygodm8.gba", "rb").read()
    table = symbols("ygodm8.elf")
    art, palette = (struct.unpack_from("<I", rom, table[s] - 0x08000000 + card * 4)[0]
                    - 0x08000000 for s in ("gCardArts", "gCardArtPalettes"))
    data = huffman(rom, art)
    colours = [struct.unpack_from("<H", rom, palette + i * 2)[0] for i in range(64)]
    out = np.zeros((80, 80, 3), np.uint8)
    for y in range(80):
        value = 0
        for x in range(80):
            value = (value + data[(y // 8 * 10 + x // 8) * 64 + y % 8 * 8 + x % 8]) & 0xFF
            c = colours[value % 64]
            out[y, x] = [(c >> s & 31) * 8 for s in (0, 5, 10)]
    return Image.fromarray(out)


def fit(now, rest):
    """The affine map that best takes a shape's points back to where they were
    at rest."""
    a = np.column_stack([np.array(now), np.ones(len(now))])
    return np.linalg.lstsq(a, np.array(rest), rcond=None)[0]


def box(values, r=5):
    """The sum of values over the square of radius r around each pixel."""
    pad = [(r + 1, r), (r + 1, r)] + [(0, 0)] * (values.ndim - 2)
    total = np.pad(values.astype(float), pad).cumsum(0).cumsum(1)
    n = 2 * r + 1
    return total[n:, n:] - total[:-n, n:] - total[n:, :-n] + total[:-n, :-n]


def grow(mask):
    near = np.pad(mask, 1)
    out = np.zeros_like(mask)
    for dy in (0, 1, 2):
        for dx in (0, 1, 2):
            out |= near[dy:dy + SIZE, dx:dx + SIZE]
    return out


def spill(rest, art):
    """Edge pixels where a trace ran over into the art's background: more like
    what is just outside the figure than what is inside it."""
    inside = rest.owner >= 0
    edge = inside & grow(grow(~inside))
    mean = []
    for where in (~inside, inside & ~edge):
        count = box(where)
        mean.append((box(art * where[:, :, None]) / np.maximum(count, 1)[:, :, None],
                     count > 0))
    out, core = (np.abs(art - m).sum(2) for m, _ in mean)
    return edge & mean[0][1] & mean[1][1] & (out < core * 0.7)


def halo(rest, art, i, mine):
    """Pixels of shape i beside the shapes over it that look more like them than
    like it: bits of them the trace missed, which would stay behind as ghosts."""
    above = rest.owner > i
    ring = mine & grow(grow(grow(above)))
    off = []
    for where in (mine & ~ring, above):
        count = box(where)
        mean = box(art * where[:, :, None]) / np.maximum(count, 1)[:, :, None]
        off.append(np.where(count > 0, np.abs(art - mean).sum(2), np.inf))
    return ring & np.isfinite(off[0]) & (off[1] < off[0])


def skins(rest, art):
    """For each shape of the rest pose, the art over its whole area: what shows
    of it, carried on into what other shapes hide."""
    bad = spill(rest, art)
    out = []
    for i, (_, _, solid) in enumerate(rest.layers):
        mine = rest.owner == i
        known = mine & ~bad & ~halo(rest, art, i, mine)
        if not known.any():
            known = rest.owner == i
        if not known.any():
            out.append(None)
            continue
        skin = art * known[:, :, None]
        want = grow(solid)
        for _ in range(SIZE):
            todo = want & ~known & grow(known)
            if not todo.any():
                break
            count = box(known, 1)
            near = box(skin * known[:, :, None], 1) / np.maximum(count, 1)[:, :, None]
            skin = np.where(todo[:, :, None], near, skin)
            known = known | todo
        out.append((skin.astype(np.uint8), known))
    return out


def compose(frame, rest, skin):
    """The frame in full colour, and which pixels are clear."""
    hand = np.array(frame.pal.colours, np.uint8)
    out = hand[frame.px]
    clear = frame.px == 0
    match = difflib.SequenceMatcher(None, [layer[0] for layer in rest.layers],
                                    [layer[0] for layer in frame.layers], autojunk=False)
    for block in match.get_matching_blocks():
        for k in range(block.size):
            i, j = block.a + k, block.b + k
            mine = (frame.owner == j) & ~frame.keep
            if not mine.any():
                continue
            if skin[i] is None:
                continue
            m = fit(frame.layers[j][1], rest.layers[i][1])
            yy, xx = np.nonzero(mine)
            q = np.column_stack([xx + 0.5, yy + 0.5, np.ones(len(xx))]) @ m
            qx = np.clip(q[:, 0].astype(int), 0, SIZE - 1)
            qy = np.clip(q[:, 1].astype(int), 0, SIZE - 1)
            colours, known = skin[i]
            ok = known[qy, qx]
            out[yy[ok], xx[ok]] = colours[qy[ok], qx[ok]]
    return out, clear


def texture(frames, rest, name):
    """Repaints the frames from the art; returns their 16 colours."""
    big = card_art(name).resize((SIZE, SIZE), Image.BICUBIC)
    skin = skins(rest, np.asarray(big).astype(float))
    drawn = [compose(f, rest, skin) for f in frames]
    pool = np.concatenate([rgb[~clear] for rgb, clear in drawn])
    pool = pool[~(pool == np.array(INK)).all(1)]
    side = int(np.ceil(len(pool) ** 0.5))
    sheet = np.resize(pool, (side, side, 3))
    chosen = Image.fromarray(sheet).quantize(14, method=Image.MEDIANCUT, kmeans=6,
                                             dither=Image.Dither.NONE)
    colours = np.array(chosen.getpalette()[:14 * 3]).reshape(-1, 3)
    colours = np.vstack([[(255, 0, 255), INK], colours])
    for f, (rgb, clear) in zip(frames, drawn):
        d = rgb[:, :, None, :].astype(int) - colours[None, None, 1:, :]
        # weighted as the eye sees it
        best = (d * d * np.array((3, 4, 2))).sum(3).argmin(2) + 1
        f.px = np.where(clear, 0, best).astype(np.uint8)
    out = [tuple(int(v) for v in c) for c in colours]
    out += [(0, 0, 0)] * (16 - len(out))
    for f in frames:
        f.colours = out
    return out
