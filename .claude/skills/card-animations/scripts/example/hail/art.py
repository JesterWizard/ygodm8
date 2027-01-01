"""Hailstone, the kit's worked example: how the parts fit together, not a mark to aim for."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'kit'))
import numpy as np
from ink import *

ice = Pal(ice=['#0c1a34', '#183560', '#2b5c8c', '#4a8cb4', '#7cbcd0', '#b4e4e8', '#eefcff'], ink='#060c1c')
glow = Pal.light('#02060c', '#0c2c50', '#3c84ac', '#d8f8ff')
sheet = Sheet('hail', dict(ice=ice, glow=glow))
R = 19


def stone(x, y, z):
    """A ball with flat faces cut into it. Three solids that overlap would do as well: any distance field works."""
    d = ball(x, y, z, 0, 0, 0, R)
    for i in range(14):                                     # planes spread evenly round the ball
        h = 1-2*(i+.5)/14; a = i*2.39996; r = np.sqrt(1-h*h)
        d = np.maximum(d, x*r*np.cos(a)+y*h+z*r*np.sin(a)-R+3.5-1.3*(i % 3))
    return d


def broken(gap, size, rot):
    """The same stone in five wedges, each one `gap` dots out from the middle and shrunk to `size`."""
    M = rotm(*rot).T

    def f(x, y, z):
        d = 99.
        for i in range(5):
            a = np.radians(72*i+15*(i % 2)-100); c, s = np.cos(a), np.sin(a); g = gap*(1+.35*(i % 3))
            p = np.stack([x-g*c, y-g*s, z])/size; q = np.tensordot(M, p, 1); u, v = p[0]*c+p[1]*s, p[1]*c-p[0]*s
            d = np.minimum(d, np.maximum(stone(*q), abs(v)*.8-u*.6)*size)
        return d
    return f


def draw(cel, f, rot):
    art = Art(64, 64, ss=4)
    hit, n, p = march(f, 64, 64, rot=rot, ss=4)
    art.lay(hit, 'ice', np.clip(phong(n, amb=.12, dif=.75, spec=.6, shin=18)+.35*(fbm(p[0]/7, p[1]/7, p[2]/7, seed=3)-.5), 0, .999))
    sheet.put('stone', 0, 0, art.done(ice, outline='soft', ink='ink'), 'ice', cel=cel)


for k in range(8):                                          # eight real drawings of the turning stone, one a cel
    draw(k, stone, (k*14, k*8, 20))
for k, (gap, size) in enumerate([(.6, 1), (4, .9), (9, .7), (12, .46), (15, .24)]):       # it cracks, opens, flies apart in smaller and smaller lumps: cels 8 to 12
    draw(8+k, broken(gap, size, (98, 56, 20)), (0, 0, 0))

for i, (w, h, pts) in enumerate([(8, 16, [(1, 9), (4, 1), (7, 7), (4, 14)]), (8, 8, [(1, 5), (5, 1), (7, 5), (3, 7)]), (8, 8, [(2, 5), (4, 2), (6, 4), (4, 6)])]):
    art = Art(w, h); d = poly(art.x, art.y, pts)            # splinters of ice, the same on every cel
    sheet.put('chip%d' % i, 64+8*i, 0, art.lay(d, 'ice', .25+.75*puff(d, 3)).done(ice, outline='soft', ink='ink'), 'ice', cel='all')

art = Art(64, 64); r = np.hypot(art.x-32, art.y-32); w = np.arctan2(art.y-32, art.x-32)
v = np.clip(1-r/(20+11*fbm(3*np.cos(w)+5, 3*np.sin(w)+5, seed=8)), 0, 1)**1.3
sheet.put('burst', 64, 32, art.lay(v > .05, 'light', v).done(glow), 'glow', cel='all')
sheet.save()
