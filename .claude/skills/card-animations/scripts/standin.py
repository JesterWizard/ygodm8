"""Writes kit/base.json with plain stand-ins, so that every tool here runs from Git alone: flat fields with a grid, small cards as framed, coloured rectangles.
Limits, motion and the scenes' own drawings come out the same; only the board under them looks plain. An existing base.json is kept unless --force is given.
Put your own names in CARDS and FIELDS."""
import base64, colorsys, json, os, sys, zlib
import numpy as np
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'base.json')
CARDS = 'oak owl hound smith knight witch golem fox hail hail_d spell spell_d trap trap_d back'.split()
FIELDS = dict(arena=(9, 13, 9), sogen=(12, 17, 8), yami=(8, 6, 13), forest=(6, 13, 7), mountain=(13, 11, 9), wasteland=(16, 13, 8), umi=(6, 10, 17))
pack = lambda a: base64.b64encode(zlib.compress(a.astype(np.uint8).tobytes(), 9)).decode()
def field(c):
    a = np.ones((304, 248), int); a[::8] = a[:, ::8] = 2; a[::40] = 3; a[:, 4::40] = 3; return dict(pal=[[0, 0, 0], list(c)]+[[min(31, v+k) for v in c] for k in (1, 4)], z=pack(a), y0=0, h=304)
def card(i, name):
    """24 of 32 dots wide with a frame, its own colour, a lighter half on top so that one sees which way it lies; 'back' and the Set side (_d) have a light band."""
    a = np.zeros((32, 32), int); a[:, 4:28] = 1; a[1:31, 5:27] = 3+2*(i % 78); a[2:15, 6:26] = 4+2*(i % 78)
    if name == 'back' or name.endswith('_d'): a[17:21, 6:26] = 2
    return pack(a)
if __name__ == '__main__':
    if os.path.exists(P) and '--force' not in sys.argv: sys.exit('kit/base.json is there already; --force writes over it')
    pal = [[0, 0, 0], [3, 3, 4], [26, 26, 24]]
    for i in range(78): pal += [[int(31*v) for v in colorsys.hsv_to_rgb(i*.381966 % 1, .55, k)] for k in (.55, .75)]
    json.dump(dict(fields={n: field(c) for n, c in FIELDS.items()}, cardpal=(pal+[[0, 0, 0]]*160)[:160], cards={n: card(i, n) for i, n in enumerate(CARDS)}, font={chr(c): [0]*4+[0, 24, 36, 36, 36, 24]+[0]*6 if c > 32 else [0]*16 for c in range(32, 127)}), open(P, 'w'))
    print('stand-ins written to', P)
