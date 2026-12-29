"""A soft renderer for glowing effects: shapes are painted with transparency at
four times the size, then averaged down and matched to a 15 colour palette. No
ink outlines and no dither; the soft edges come from the averaging."""
import math

import numpy as np
from PIL import Image, ImageDraw

from figlib import SIZE, TAU, Frame

SS = 4
BIG = SIZE * SS


class Canvas:
    def __init__(self):
        self.rgb = np.zeros((BIG, BIG, 3))
        self.a = np.zeros((BIG, BIG))

    def over(self, colour, alpha):
        """Lays colour over the canvas; alpha is a value or an array."""
        alpha = np.broadcast_to(alpha, (BIG, BIG))[..., None]
        below = self.a[..., None] * (1 - alpha)
        out = alpha + below
        colour = np.broadcast_to(colour, (BIG, BIG, 3))
        self.rgb = (colour * alpha + self.rgb * below) / np.maximum(out, 1e-6)
        self.a = out[..., 0]

    def poly(self, points, colour, alpha=1.0):
        mask = Image.new("L", (BIG, BIG), 0)
        ImageDraw.Draw(mask).polygon([(x * SS, y * SS) for x, y in points], fill=255)
        self.over(colour, np.asarray(mask) / 255 * alpha)

    def streak(self, points, width, colour, alpha=1.0):
        """A tapering thread along the points, sharp at both ends."""
        n = len(points) - 1
        left, right = [], []
        for i, p in enumerate(points):
            a, b = points[max(i - 1, 0)], points[min(i + 1, n)]
            d = (b[0] - a[0], b[1] - a[1])
            k = math.hypot(*d) or 1
            w = width / 2 * math.sin(math.pi * i / n) ** 0.7
            left.append((p[0] - d[1] / k * w, p[1] + d[0] / k * w))
            right.append((p[0] + d[1] / k * w, p[1] - d[0] / k * w))
        self.poly(left + right[::-1], colour, alpha)

    def frame(self, pal, cover=0.4):
        a = self.a.reshape(SIZE, SS, SIZE, SS)
        rgb = (self.rgb * self.a[..., None]).reshape(SIZE, SS, SIZE, SS, 3)
        total = a.sum((1, 3))
        mean = rgb.sum((1, 3)) / np.maximum(total, 1e-6)[..., None]
        colours = np.array(pal.colours[1:], float)
        # how thin a pixel is darkens it, as it would over the dimmed board
        alpha = total / (SS * SS)
        mean = mean * np.clip(alpha * 1.25, 0, 1)[..., None]
        weight = np.array([0.30, 0.59, 0.11])
        near = (((mean[..., None, :] - colours) ** 2) * weight).sum(-1).argmin(-1)
        f = Frame(pal)
        f.px = np.where(alpha >= cover, near + 1, 0).astype(np.uint8)
        return f
