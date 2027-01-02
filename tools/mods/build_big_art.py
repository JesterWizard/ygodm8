#!/usr/bin/env python3
"""Build an 80x80 indexed big-card PNG from a full-size source image.

Ported from old-mods' tools/batch_80x80.py (which matched Mini Photoshop
defaults): bilinear stretch resize, selective (local-variance weighted)
median-cut palette of 63 colours plus a reserved transparent index 0,
nearest-colour mapping, palette padded to 64 entries. The result feeds
the normal gbagfx pipeline (png -> 8bpp -> Huff "-depth 8 -ygodm", and
png -> gbapal) in the Makefile.

Usage: build_big_art.py <source.png|jpg> <out.png>
"""
import sys
from dataclasses import dataclass
from pathlib import Path

from PIL import Image

TARGET_SIZE = (80, 80)
COLOR_COUNT = 64
TRANSPARENT_INDEX = 0


@dataclass
class ColorBucket:
    r: int
    g: int
    b: int
    count: int


def compute_local_variance(rgba: Image.Image) -> list[float]:
    w, h = rgba.size
    pixels = rgba.load()
    variance = [0.0] * (w * h)
    for y in range(h):
        for x in range(w):
            _, _, _, a = pixels[x, y]
            if a < 128:
                variance[y * w + x] = 0.5
                continue
            r0, g0, b0, _ = pixels[x, y]
            total = 0.0
            count = 0
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    if dx == 0 and dy == 0:
                        continue
                    nx, ny = x + dx, y + dy
                    if nx < 0 or ny < 0 or nx >= w or ny >= h:
                        continue
                    r1, g1, b1, na = pixels[nx, ny]
                    if na < 128:
                        continue
                    total += abs(r0 - r1) + abs(g0 - g1) + abs(b0 - b1)
                    count += 1
            variance[y * w + x] = 1.0 if count == 0 else 1.0 + total / (count * 3.0)
    return variance


def build_histogram(rgba: Image.Image, has_alpha: bool) -> list[ColorBucket]:
    w, h = rgba.size
    pixels = rgba.load()
    variance = compute_local_variance(rgba)
    buckets: dict[int, ColorBucket] = {}
    for y in range(h):
        for x in range(w):
            r, g, b, a = pixels[x, y]
            if has_alpha and a < 128:
                continue
            weight = max(1, round(variance[y * w + x]))
            key = (r << 16) | (g << 8) | b
            bucket = buckets.get(key)
            if bucket is None:
                buckets[key] = ColorBucket(r, g, b, weight)
            else:
                bucket.count += weight
    return list(buckets.values())


class ColorNode:
    __slots__ = ("buckets", "range")

    def __init__(self, buckets: list[ColorBucket], range_: int) -> None:
        self.buckets = buckets
        self.range = range_

    @classmethod
    def from_buckets(cls, buckets: list[ColorBucket]) -> "ColorNode":
        min_r = min(b.r for b in buckets)
        max_r = max(b.r for b in buckets)
        min_g = min(b.g for b in buckets)
        max_g = max(b.g for b in buckets)
        min_b = min(b.b for b in buckets)
        max_b = max(b.b for b in buckets)
        return cls(buckets, max(max_r - min_r, max_g - min_g, max_b - min_b))

    def split(self) -> tuple["ColorNode", "ColorNode"]:
        min_r = min(b.r for b in self.buckets)
        max_r = max(b.r for b in self.buckets)
        min_g = min(b.g for b in self.buckets)
        max_g = max(b.g for b in self.buckets)
        min_b = min(b.b for b in self.buckets)
        max_b = max(b.b for b in self.buckets)
        r_range = max_r - min_r
        g_range = max_g - min_g
        b_range = max_b - min_b
        if r_range >= g_range and r_range >= b_range:
            axis = 0
        elif g_range >= b_range:
            axis = 1
        else:
            axis = 2
        key = (lambda b: b.r) if axis == 0 else ((lambda b: b.g) if axis == 1 else (lambda b: b.b))
        sorted_buckets = sorted(self.buckets, key=key)
        mid = len(sorted_buckets) // 2
        return (ColorNode.from_buckets(sorted_buckets[:mid]),
                ColorNode.from_buckets(sorted_buckets[mid:]))

    def average_color(self) -> tuple[int, int, int]:
        total_r = total_g = total_b = total_count = 0
        for bucket in self.buckets:
            total_r += bucket.r * bucket.count
            total_g += bucket.g * bucket.count
            total_b += bucket.b * bucket.count
            total_count += bucket.count
        if total_count == 0:
            return (0, 0, 0)
        return (total_r // total_count, total_g // total_count, total_b // total_count)


def median_cut(buckets: list[ColorBucket], max_colors: int) -> list[tuple[int, int, int]]:
    if not buckets:
        return [(0, 0, 0)]
    if len(buckets) <= max_colors:
        return [(b.r, b.g, b.b) for b in buckets]
    nodes = [ColorNode.from_buckets(buckets)]
    while len(nodes) < max_colors:
        nodes.sort(key=lambda n: n.range, reverse=True)
        node = nodes[0]
        if len(node.buckets) <= 1:
            break
        nodes.pop(0)
        left, right = node.split()
        nodes.extend((left, right))
    return [node.average_color() for node in nodes]


def build_selective_palette(rgba: Image.Image, color_count: int, has_alpha: bool) -> list[tuple[int, int, int, int]]:
    # GBA big art treats palette index 0 as transparent; reserve one slot for it.
    colors = median_cut(build_histogram(rgba, has_alpha), max(1, color_count - 1))
    palette = [(0, 0, 0, 0)]
    palette.extend((r, g, b, 255) for r, g, b in colors)
    return palette


def color_distance(a: tuple[int, int, int, int], b: tuple[int, int, int, int]) -> int:
    return (a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2 + (a[2] - b[2]) ** 2


def quantize_to_indexed(rgba: Image.Image, palette: list[tuple[int, int, int, int]], has_alpha: bool) -> Image.Image:
    w, h = rgba.size
    pixels = rgba.load()
    indexed = Image.new("P", (w, h))
    flat_palette: list[int] = []
    for r, g, b, _a in palette:
        flat_palette.extend((r, g, b))
    indexed.putpalette(flat_palette)
    index_pixels = indexed.load()
    for y in range(h):
        for x in range(w):
            r, g, b, a = pixels[x, y]
            if has_alpha and a < 128:
                index_pixels[x, y] = TRANSPARENT_INDEX
                continue
            pixel = (r, g, b, 255)
            best = 1
            best_dist = color_distance(pixel, palette[1])
            for i in range(2, len(palette)):
                dist = color_distance(pixel, palette[i])
                if dist < best_dist:
                    best_dist, best = dist, i
            index_pixels[x, y] = best
    return indexed


def process_image(source: Image.Image) -> Image.Image:
    rgba = source.convert("RGBA")
    resized = rgba.resize(TARGET_SIZE, Image.Resampling.BILINEAR)
    alpha = resized.split()[3].getextrema()[0] < 255
    palette = build_selective_palette(resized, COLOR_COUNT, alpha)
    indexed = quantize_to_indexed(resized, palette, alpha)
    # Palette index 0 to black; pad palette to 64 entries.
    pal = indexed.getpalette()
    pal[0:3] = [0, 0, 0]
    pal.extend([0] * (COLOR_COUNT * 3 - len(pal)))
    indexed.putpalette(pal[:COLOR_COUNT * 3])
    if alpha:
        indexed.info["transparency"] = TRANSPARENT_INDEX
    return indexed


def main() -> None:
    if len(sys.argv) != 3:
        sys.exit("usage: build_big_art.py <source.png|jpg> <out.png>")
    src = Image.open(sys.argv[1])
    out = process_image(src)
    Path(sys.argv[2]).parent.mkdir(parents=True, exist_ok=True)
    out.save(sys.argv[2])


if __name__ == "__main__":
    main()
