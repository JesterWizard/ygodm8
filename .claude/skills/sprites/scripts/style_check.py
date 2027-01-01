"""Measure new sprite art against the game's own, for the sprite skill (SKILL.md and craft.md).

Native walkers and portraits share a style: proportions, colour use, outlines and motion that new art keeps to belong
(craft.md, "Measure the native style"). `guide` measures every native walker and portrait in the extractor's output
(SKILL.md, Set up) into style-guide.json beside this file and style-guide.md beside SKILL.md. `check` measures a fitted draft (an
indexed PNG from fit_art.py) the same way and reports each number against the native range, so a draft reaches the owner
only once it passes. `check` needs only the guide, so it runs without a ROM; with the extract
present it also names the native walkers a draft is closest to and draws --sheet.

  python3 scripts/style_check.py guide [--manifest PATH]
  python3 scripts/style_check.py check DRAFT [--like 49,3] [--group full|all] [--sheet OUT.png]
  python3 scripts/style_check.py downscale ART DRAFT --box X,Y,W,H [--view down|side] [--out PNG]

check: a 128-wide sheet is measured as a walker, a 64x64 picture as a portrait. A number outside the group's native
range (min to max) is a FAIL, outside its middle 80% (p10 to p90) a note. A rule (right frames mirror the left ones,
the step bob, the feet rows, a portrait's transparent edge) is ok as most natives keep it, a note as a few do, and a
FAIL as none does. --like names the native sprites (walker) or characters (portrait) the draft should resemble in
build, such as the same age and hair length; their own values print beside the range, a number well outside all of
them is flagged LIKE (like_verdict), and for a walker each view's row-by-row widths are compared with theirs (for
a teenage boy, say, Tristan, 49, and Seto, 3). LIKE flags show where to look and never fail the run.
--sheet (a walker only) draws the draft beside the --like walkers at 4x with ticks at the rows the checker found (blue top, red chin,
orange crotch), so a wrong landmark shows. Exit status 1 on any FAIL. The numbers judge style, not likeness: being on model stays the model sheet's, the downscale test's and
the owner's call (craft.md).

downscale: craft.md's downscale test for a walker's head. ART is the character's official picture (transparent or on
a plain background) and --box its head from the hair's top to the chin; the head is shrunk by area averaging to the
draft's head rows in the chosen view, and each row's width and the pixels each head covers are printed side by side.
--out draws the art's head outline over the draft at 8x. Official art stays out of the repository (craft.md, Sources).
"""
import argparse, colorsys, json, statistics, sys
from collections import Counter
from pathlib import Path
from PIL import Image, ImageDraw

HERE = Path(__file__).resolve().parent
DEFAULT_MANIFEST = Path('extract/manifest.json')
GUIDE = HERE / 'style-guide.json'
GUIDE_MD = HERE.parent / 'style-guide.md'

FRAME = 32                          # a sheet's frames are 32x32, four to a row
WALK = range(12)                    # direction x 3 + step: down 0-2, left 3-5, up 6-8, right 9-11
VIEWS = {'down': 0, 'side': 3, 'up': 6}   # the standing frames; side is the left view, the right one mirrors it
SKIN = (1, 2, 3)                    # banks 0-6 all keep their skin ramp in entries 1-3 (`guide` checks it)
INNER = (4, 5, 59, 58)              # a portrait's picture inside its frame: x 4-59, y 5-58
# Tall sheets that aren't people: monsters, objects, effects, empty slots, cutscene props.
NOT_PEOPLE = {27, 28, 36, 37, 38, 41, 57, 60, 61, 91, 92, 99, 103, 104, 105, 106, 107, 108, 113, 114,
              122, 123, 124, 125, 126, 127, 130, 149}
# One character drawn more than once; the copy check never compares a character with itself.
SAME = [{0, 1, 2, 90, 152}, {4, 9}, {8, 11}, {23, 24}, {25, 89}, {17, 34, 35, 128}]
RECOLOUR = 0.9                      # natives sharing this much of their edges are one drawing recoloured (13 and 26)
FULL_HEIGHT = 28                    # the 'full' group stands 28-30 rows tall; shorter people are children
LIKE_SLACK = 1                      # pixels or rows a --like comparison forgives (shares and ratios: none)
LIKE_MARGIN = 0.25                  # and this share of the natives' p10-p90 spread (like_verdict)
DARK = 0.4                          # luma under which a colour outlines: black, or a material's darkest (Joey's blue)


# ---- pixels -------------------------------------------------------------------------------------------------------

def indices(image):                 # the picture's palette indices, row by row, never through RGB
    data = list(image.get_flattened_data() if hasattr(image, 'get_flattened_data') else image.getdata())
    return [data[y * image.width:(y + 1) * image.width] for y in range(image.height)]


def colours(image):
    flat = image.getpalette() or []
    return [tuple(flat[i:i + 3]) for i in range(0, len(flat), 3)]


def open_draft(path, rows=192):
    """A draft as (image, grid, palette, kind), kind 'portrait' (64x64) or 'walker' (128 wide, `rows` or taller: 192
    for check, as it always asked; 96, the twelve walking frames, for downscale, which reads no row past them). Any
    other picture stops with a plain message, and so does a palette too short for what is measured: a walker's
    outline is looked for in entries 1-15, and every drawn index is read as a colour."""
    image = Image.open(path)
    if image.mode != 'P':
        raise SystemExit(f'{path}: not an indexed PNG; put it on its palette with fit_art.py first')
    if image.size == (64, 64):
        kind = 'portrait'
    elif image.width == 128 and image.height >= rows:
        kind = 'walker'
    else:
        raise SystemExit(f'{path}: {image.size} is neither a 64x64 portrait nor a walker\'s sheet (128 wide, {rows} '
                         'or taller)')
    grid, palette = indices(image), colours(image)
    top = max(v for row in grid for v in row)
    if len(palette) <= top:
        raise SystemExit(f'{path}: its palette has {len(palette)} entries and the picture draws index {top}; save '
                         'it with its whole palette, as fit_art.py does')
    if kind == 'walker' and len(palette) < 16:
        raise SystemExit(f'{path}: its palette has {len(palette)} entries; a sheet has a bank\'s 16 (fit_art.py '
                         'writes them)')
    return image, grid, palette, kind


def frames(grid):                   # a sheet's 32x32 frames, in frame order
    return [[row[(f % 4) * FRAME:(f % 4 + 1) * FRAME] for row in grid[(f // 4) * FRAME:(f // 4 + 1) * FRAME]]
            for f in range(len(grid) // FRAME * 4)]


def tile_of(image, f): return image.crop(((f % 4) * FRAME, (f // 4) * FRAME, (f % 4 + 1) * FRAME, (f // 4 + 1) * FRAME))


def mirror(g): return [row[::-1] for row in g]


def luma(c): return (0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]) / 255


def hsv(c): return colorsys.rgb_to_hsv(*(v / 255 for v in c))


def skin_like(c):                   # a light skin tone: the banks' entries 1-3 and the portraits' faces
    h, s, v = hsv(c)
    return 0.03 <= h <= 0.13 and 0.12 <= s <= 0.75 and v >= 0.5


def opaque_rows(g): return [y for y, row in enumerate(g) if any(row)]


def span(row):
    xs = [x for x, v in enumerate(row) if v]
    return (xs[0], xs[-1]) if xs else None


def width(row):
    s = span(row)
    return s[1] - s[0] + 1 if s else 0


def runs(row): return sum(1 for x, v in enumerate(row) if v and (x == 0 or not row[x - 1]))


def regions(g, key, box=None):
    """4-connected regions of pixels with equal key(value) (None is no region), as pixel lists, inside box."""
    x0, y0, x1, y1 = box or (0, 0, len(g[0]) - 1, len(g) - 1)
    seen, out = set(), []
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            k = key(g[y][x])
            if k is None or (x, y) in seen:
                continue
            seen.add((x, y))
            stack, region = [(x, y)], []
            while stack:
                cx, cy = stack.pop()
                region.append((cx, cy))
                for nx, ny in ((cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)):
                    if x0 <= nx <= x1 and y0 <= ny <= y1 and (nx, ny) not in seen and key(g[ny][nx]) == k:
                        seen.add((nx, ny))
                        stack.append((nx, ny))
            out.append(region)
    return out


def stray(g, box=None, skip=()):
    """Pixels whose value no 4-neighbour shares (craft.md: noise unless the native art puts one there)."""
    x0, y0, x1, y1 = box or (0, 0, len(g[0]) - 1, len(g) - 1)
    count = 0
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            v = g[y][x]
            if v and v not in skip:
                count += v not in [g[ny][nx] for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1))
                                   if 0 <= nx < len(g[0]) and 0 <= ny < len(g)]
    return count


def ramps(palette, used, outline):
    """Each used colour's material ramp: the neutrals (white to grey) are one, chromatic colours split where hue jumps
    more than 25 degrees. The outline colour belongs to none."""
    chroma = sorted((hsv(palette[i])[0] * 360, i) for i in used if i != outline and hsv(palette[i])[1] >= 0.2)
    ramp, current = {i: 'neutral' for i in used if i != outline}, 0
    for k, (hue, i) in enumerate(chroma):
        if k and hue - chroma[k - 1][0] > 25:
            current += 1
        ramp[i] = current
    if len(chroma) > 1 and chroma[0][0] + 360 - chroma[-1][0] <= 25:   # reds wrap round 0 degrees
        for hue, i in chroma:
            if ramp[i] == current:
                ramp[i] = 0
    return ramp


def flatness(g, palette, outline, least=12):
    """The largest share one shade takes of a material region of `least` pixels or more: 1 is a garment in one flat
    colour."""
    ramp = ramps(palette, {v for row in g for v in row if v}, outline)
    shares = [Counter(g[y][x] for x, y in r).most_common(1)[0][1] / len(r)
              for r in regions(g, lambda v: ramp.get(v) if v else None) if len(r) >= least]
    return round(max(shares, default=0), 2)


def shades(g, palette, outline, least=12):
    """The fewest shades a material region of `least` pixels or more uses: 1 is a garment in one flat colour."""
    ramp = ramps(palette, {v for row in g for v in row if v}, outline)
    counts = [len({g[y][x] for x, y in r}) for r in regions(g, lambda v: ramp.get(v) if v else None)
              if len(r) >= least]
    return min(counts, default=0)


def edges(gs):                      # where a pixel differs from its right or lower neighbour: a recolour keeps them all
    out = set()
    for f, g in enumerate(gs):
        for y in range(len(g)):
            for x in range(len(g[0])):
                if x + 1 < len(g[0]) and g[y][x] != g[y][x + 1]:
                    out.add((f, x, y, 0))
                if y + 1 < len(g) and g[y][x] != g[y + 1][x]:
                    out.add((f, x, y, 1))
    return out


def overlap(a, b): return round(len(a & b) / len(a | b), 3) if a | b else 0.0


# ---- walkers ------------------------------------------------------------------------------------------------------

def landmarks(g, view):
    """A standing frame's rows: top, bottom, chin and hand (None where not found) and its columns. Skin is read in the
    top 60% of the figure, in the centre three columns for the front view and in every column for the side view; the
    chin ends the lowest run of rows with skin that starts in the top 45%. Hair drawn in the skin ramp makes a run
    above the face's or joins it, and a bare chest or arm below a collar starts too low to count; a bare chest that
    joins the neck does count (Mako). The back view has none. The hand is the lowest skin pixel more than three rows
    under the chin within three columns of either side of the body (front view)."""
    rows = opaque_rows(g)
    top, bottom = rows[0], rows[-1]
    left, right = min(span(g[y])[0] for y in rows), max(span(g[y])[1] for y in rows)
    centre = (left + right) // 2
    mk = dict(top=top, bottom=bottom, left=left, right=right, chin=None, hand=None)
    if view == 'up':
        return mk
    columns = range(left, right + 1) if view == 'side' else range(centre - 1, centre + 2)
    h = bottom - top + 1
    skin = [y for y in range(top, top + int(0.6 * h) + 1) if any(g[y][x] in SKIN for x in columns)]
    blocks = []                     # runs of consecutive rows with skin
    for y in skin:
        if blocks and blocks[-1][-1] == y - 1:
            blocks[-1].append(y)
        else:
            blocks.append([y])
    faces = [b for b in blocks if b[0] < top + 0.45 * h]
    if faces:
        mk['chin'] = faces[-1][-1]
    below = [y for y in range((mk['chin'] or bottom) + 4, bottom + 1) if span(g[y])]
    if view == 'down' and mk['chin'] is not None and below:
        body_left, body_right = min(span(g[y])[0] for y in below), max(span(g[y])[1] for y in below)
        mk['hand'] = max((y for y in below for x in range(body_left, body_right + 1)
                          if (x <= body_left + 3 or x >= body_right - 3) and g[y][x] in SKIN), default=None)
    return mk


def crotch(g):
    """The highest row of the block of two-legged rows (two runs or more) that reaches the feet; None if the legs
    never part (a robe)."""
    rows = opaque_rows(g)
    y = rows[-1]
    while y > rows[0] and runs(g[y]) < 2:
        y -= 1
    if y < rows[-1] - 2:
        return None
    while y > rows[0] and runs(g[y]) >= 2:
        y -= 1
    return y + 1


def white_like(c): return min(c) >= 0xd0 and max(c) - min(c) <= 0x30    # an eye's white: each bank keeps one


def solid_runs(row, outline):
    """Lengths of the runs of pixels that are neither empty nor the outline colour: a leg, a shoe, a hand."""
    out, n = [], 0
    for v in list(row) + [0]:
        if v and v != outline:
            n += 1
        elif n:
            out.append(n)
            n = 0
    return out


def anatomy(g, mk, palette, outline):
    """The front view's parts that natives draw alike (face shape, limb sizes), in pixels. The
    eyes are the white pixels inside the skin of the head's lowest six rows; the hand is the skin run at either side
    of the hand landmark's row or the row above it; a leg is the longest solid run (neither empty nor the outline) in
    the three rows above the feet's two, a foot that run in the row above the bottom outline."""
    m, chin, bottom = {}, mk['chin'], mk['bottom']
    eyes = []
    for y in range(max(chin - 5, 0), chin + 1):
        xs = [x for x, v in enumerate(g[y]) if v in SKIN]
        if xs and any(g[y][x] and white_like(palette[g[y][x]]) for x in range(xs[0], xs[-1] + 1)):
            eyes.append(y)
    if eyes:
        m['down.eye_rows'] = len(eyes)
        m['down.eye_drop'] = chin - eyes[-1]
    if mk['hand'] is not None:
        hands = []
        for y in (mk['hand'] - 1, mk['hand']):
            left, right = span(g[y])
            run = 0
            for x in range(left, right + 2):
                if x <= right and g[y][x] in SKIN:
                    run += 1
                    continue
                if run and (x - run <= left + 3 or x - 1 >= right - 3):
                    hands.append(run)
                run = 0
        if hands:
            m['down.hand_width'] = max(hands)
    legs = [max(solid_runs(g[y], outline), default=0) for y in range(bottom - 5, bottom - 2)]
    m['down.leg_width'] = statistics.median(legs)
    m['down.foot_width'] = max(solid_runs(g[bottom - 1], outline), default=0)
    return m


def walker(grid, palette):
    """A sheet's numbers, its rules, its landmarks and each view's row widths (frames 0-11)."""
    fs = frames(grid)
    empty = [f for f in WALK if not opaque_rows(fs[f])]
    if empty:
        raise SystemExit(f'walking frames {empty} are empty: a walker draws all of frames 0-11')
    outline = min(range(1, 16), key=lambda i: luma(palette[i]))
    m, marks, profile = {}, {}, {}
    for view, f in VIEWS.items():
        g = fs[f]
        mk = marks[view] = landmarks(g, view)
        profile[view] = [width(row) for row in g]
        h = mk['bottom'] - mk['top'] + 1
        m[f'{view}.height'] = h
        m[f'{view}.width'] = mk['right'] - mk['left'] + 1
        m[f'{view}.colours'] = len({v for row in g for v in row if v})
        m[f'{view}.detail'] = len(regions(g, lambda v: v if v and v != outline else None))
        m[f'{view}.stray'] = stray(g, skip=(outline,))
        m[f'{view}.flat'] = flatness(g, palette, outline)
        m[f'{view}.shades'] = shades(g, palette, outline)
        chin = mk['chin']
        if chin is None:
            continue
        head = range(mk['top'], chin + 1)
        m[f'{view}.head'] = len(head)
        m[f'{view}.head_share'] = round(len(head) / h, 2)
        m[f'{view}.head_width'] = max(profile[view][y] for y in head)
        m[f'{view}.head_area'] = sum(1 for y in head for v in g[y] if v)
        m[f'{view}.body'] = mk['bottom'] - chin
        if view == 'side':
            m['side.face_depth'] = max(profile['side'][y] for y in head[-6:])
        else:
            m['down.body_width'] = max(profile['down'][y] for y in range(chin + 1, mk['bottom'] + 1))
            if mk['hand'] is not None:
                m['down.arms'] = mk['hand'] - chin
            m.update(anatomy(g, mk, palette, outline))
    legs = [y for y in (crotch(fs[4]), crotch(fs[5])) if y is not None]
    if legs:
        marks['crotch'] = min(legs)
        m['side.legs'] = opaque_rows(fs[4])[-1] - min(legs) + 1
    m['sheet.colours'] = len({v for f in WALK for row in fs[f] for v in row if v})
    boundary = [fs[f][y][x] for f in WALK for y in range(FRAME) for x in range(FRAME)
                if fs[f][y][x] and any(not (0 <= nx < FRAME and 0 <= ny < FRAME) or not fs[f][ny][nx]
                                       for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))]
    m['sheet.outline'] = round(sum(luma(palette[v]) < DARK for v in boundary) / len(boundary), 3)
    rule = {'mirror': sum(fs[9 + k] == mirror(fs[3 + k]) for k in range(3)),
            'bob': [[opaque_rows(fs[d * 3 + k])[0] - opaque_rows(fs[d * 3])[0] for k in (1, 2)] for d in range(4)],
            'feet': sorted({opaque_rows(fs[f])[-1] for f in WALK})}
    return m, rule, marks, profile


# ---- portraits ----------------------------------------------------------------------------------------------------

def portrait(grid, palette):
    """A portrait's numbers, read by colour (a character's 63 entries may repeat a colour)."""
    x0, y0, x1, y1 = INNER
    rgb = [[palette[v] if v else None for v in row] for row in grid]
    inner = [rgb[y][x] for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    if not any(inner):
        raise SystemExit(f'nothing is drawn inside the frame (x {x0}-{x1}, y {y0}-{y1}): a portrait\'s picture goes '
                         'there, and there is nothing to measure')
    black = {c for c in inner if c and max(c) <= 0x30}
    m = {'colours': len({c for row in rgb for c in row if c}),
         'ink': round(sum(c in black for c in inner) / len(inner), 3),
         'stray': stray(rgb, INNER, skip=black),
         'region_size': round(len(inner) / len(regions(rgb, lambda c: c, INNER)), 1)}
    face = max(regions(rgb, lambda c: True if c and skin_like(c) else None, INNER), key=len, default=[])
    if len(face) >= 20:
        m['skin_width'] = max(x for x, y in face) - min(x for x, y in face) + 1
        m['skin_height'] = max(y for x, y in face) - min(y for x, y in face) + 1
        m['skin_share'] = round(len(face) / len(inner), 3)
    return m


def transparent_edge(grid):        # the index-0 pixels' positions, y * 64 + x, as one string
    return ' '.join(str(y * len(grid[0]) + x) for y, row in enumerate(grid) for x, v in enumerate(row) if not v)


# ---- the guide ----------------------------------------------------------------------------------------------------

def summary(values):
    vs = sorted(values)
    if not vs:
        return None
    q = statistics.quantiles(vs, n=10, method='inclusive') if len(vs) > 1 else [vs[0]] * 9
    return dict(n=len(vs), min=vs[0], p10=round(q[0], 2), median=statistics.median(vs), p90=round(q[-1], 2),
                max=vs[-1])


def named(sheet): return not sheet['name'].isdigit() and not sheet['name'].endswith(('_TODO', '_UNUSED'))


def same(a, b): return a == b or any(a in s and b in s for s in SAME)


def people(manifest):
    """The walkers the style is measured on: people, drawn in play (no UNUSED sheet), in the colours the game gives
    them (not a sheet whose decompilation PNG shows other colours, such as Arthur's, 110)."""
    doubtful = set(manifest['decomp_check']['sheets_with_other_decomp_colours'])
    return [s for s in manifest['overworld']['sheets'] if s['height'] >= 192 and s['sprite'] not in NOT_PEOPLE
            and s['sprite'] not in doubtful and 'UNUSED' not in s['name']]


def build_guide(manifest_path):
    manifest = json.loads(Path(manifest_path).read_text())
    base = Path(manifest_path).parent
    skin = {}
    for bank in manifest['overworld']['banks'][:7]:
        rgb = [tuple((int(v, 16) >> s & 31) * 255 // 31 for s in (0, 5, 10)) for v in bank['bgr555']]
        skin[bank['bank']] = all(skin_like(rgb[i]) for i in SKIN)
    walkers, rules, edge_sets = {}, {}, {}
    for sheet in people(manifest):
        image = Image.open(base / sheet['file'])
        m, rule, marks, profile = walker(indices(image), colours(image))
        walkers[sheet['sprite']] = dict(name=sheet['name'].lower(), bank=sheet['drawn_with_bank'], named=named(sheet),
                                        metrics=m, profile={v: ' '.join(map(str, p)) for v, p in profile.items()})
        rules[sheet['sprite']] = rule
        if named(sheet):
            edge_sets[sheet['sprite']] = edges(frames(indices(image))[:12])
    nearest = {a: max((overlap(edge_sets[a], edge_sets[b]), b) for b in edge_sets if not same(a, b)) for a in edge_sets}
    distinct = max((v, a, b) for a, (v, b) in nearest.items() if v < RECOLOUR)
    groups = {'all': sorted(walkers),
              'full': sorted(s for s, w in walkers.items() if w['metrics']['down.height'] >= FULL_HEIGHT)}
    keys = sorted({k for w in walkers.values() for k in w['metrics']})
    ranges = {g: {k: summary([walkers[s]['metrics'][k] for s in ids if k in walkers[s]['metrics']]) for k in keys}
              for g, ids in groups.items()}
    rule_counts = {k: Counter(json.dumps(r[k]) for r in rules.values()) for k in ('mirror', 'bob', 'feet')}
    portraits, edge_counts = {}, Counter()
    for path in sorted((base / 'portraits').glob('c*.png')):
        image = Image.open(path)
        grid = indices(image)
        if not any(v for row in grid for v in row):
            continue                # character 0's empty face
        portraits[path.stem] = portrait(grid, colours(image))
        edge_counts[transparent_edge(grid)] += 1
    pkeys = sorted({k for p in portraits.values() for k in p})
    return {
        'source': {'rom_sha1': manifest['rom']['sha1'], 'tool': 'style_check.py'},
        'skin_in_1_3': skin,
        'walker': {'groups': groups, 'ranges': ranges, 'sprites': walkers,
                   'rules': {k: dict(c.most_common()) for k, c in rule_counts.items()},
                   'copy': {'most_shared': distinct[0], 'between': [distinct[1], nearest[distinct[1]][1]],
                            'recolours': sorted([a, b] for a, (v, b) in nearest.items() if v >= RECOLOUR and a < b)}},
        'portrait': {'ranges': {k: summary([p[k] for p in portraits.values() if k in p]) for k in pkeys},
                     'images': portraits,
                     'transparent_edges': [e for e, n in edge_counts.most_common()],
                     'transparent_edge_counts': [n for e, n in edge_counts.most_common()]},
    }


# ---- reports ------------------------------------------------------------------------------------------------------

LABELS = {
    'height': 'standing height (rows)', 'width': 'widest row', 'head': 'head, top to chin (rows)',
    'head_share': 'head rows / height', 'head_width': 'head width, hair included', 'head_area': 'head pixels',
    'body': 'chin to feet (rows)', 'body_width': 'widest row under the chin', 'arms': 'chin to the hands (rows)',
    'face_depth': 'side head depth, 6 rows above the chin', 'legs': 'legs, crotch to feet in the side step',
    'colours': 'colours used', 'outline': 'edge pixels in a dark colour', 'detail': 'one-colour regions',
    'stray': 'stray pixels', 'flat': 'commonest shade in one material', 'ink': 'black line share',
    'shades': 'fewest shades in one material', 'eye_rows': 'rows holding an eye white',
    'eye_drop': 'rows from the eyes\' lowest to the chin', 'hand_width': 'hand width',
    'leg_width': 'one leg\'s width above the feet', 'foot_width': 'one foot\'s width',
    'region_size': 'mean one-colour region (pixels)', 'skin_width': 'largest skin-tone region: width',
    'skin_height': 'largest skin-tone region: height', 'skin_share': 'largest skin-tone region: share',
}


def label(key): return LABELS.get(key.split('.')[-1], key)


def fmt(v): return '-' if v is None else (f'{v:g}' if isinstance(v, (int, float)) else str(v))


def verdict(value, r):
    if r is None or value is None:
        return 'n/a'
    if value < r['min'] or value > r['max']:
        return 'FAIL ' + ('below' if value < r['min'] else 'above') + ' every native'
    if value < r['p10'] or value > r['p90']:
        return 'note: ' + ('low' if value < r['p10'] else 'high') + ' for a native'
    return 'ok'


def like_verdict(value, values, r):
    """A LIKE flag when value lies beyond all the --like values by more than LIKE_SLACK and LIKE_MARGIN of the
    natives' middle 80%: natives compared with two others of their build differ by less (Tristan with Seto and Duke)."""
    values = [v for v in values if v is not None]
    if value is None or not values:
        return ''
    margin = max(LIKE_SLACK if isinstance(value, int) else 0, LIKE_MARGIN * (r['p90'] - r['p10']))
    if value > max(values) + margin:
        return ', LIKE: above all'
    if value < min(values) - margin:
        return ', LIKE: below all'
    return ''


def rule_verdict(name, value, native):
    value = json.dumps(value)
    common = max(native, key=native.get)
    if value == common:
        return f'ok, as {native[value]} natives', 0
    if value in native:
        return f'note: as only {native[value]} natives ({native[common]} have {common})', 0
    return f'FAIL: no native has this ({native[common]} have {common})', 1


def by_count(counts): return sorted(counts.items(), key=lambda kv: (-kv[1], kv[0]))


def markdown(guide):
    """style-guide.md from the guide as style-guide.json holds it (string keys), so the page is the file's."""
    w, p = guide['walker'], guide['portrait']
    lines = ['# Native sprite style guide', '',
             'Generated by `style_check.py guide` from the base ROM\'s extracted art (ROM SHA-1 '
             f"`{guide['source']['rom_sha1']}`); regenerate it rather than edit it. [craft.md](craft.md) says how to "
             'use it, and `style_check.py check` compares a draft with these numbers. A range is the min, p10, median, '
             'p90 and max over the group: a draft outside min-max fails, outside p10-p90 gets a note.', '',
             '## Walkers', '',
             f"The `full` group is the {len(w['groups']['full'])} people standing {FULL_HEIGHT}-30 rows tall; `all` "
             f"adds the {len(w['groups']['all']) - len(w['groups']['full'])} shorter ones (children, the old). Monsters, "
             'objects, UNUSED sheets and sheets whose decompilation PNG shows other colours are left out. `down` is '
             'frame 0, the front view; `side` frame 3, facing left; `up` frame 6, the back; the legs are measured in '
             'the side step, frames 4 and 5. The chin is the head\'s lowest skin row and the head runs from the top '
             'row to it, hair included; a neck shown in skin counts as head.', '',
             '| Metric | What | min | p10 | median | p90 | max |', '| --- | --- | --- | --- | --- | --- | --- |']
    for key, r in w['ranges']['full'].items():
        if r:
            lines.append(f"| `{key}` | {label(key)} | {fmt(r['min'])} | {fmt(r['p10'])} | {fmt(r['median'])} | "
                         f"{fmt(r['p90'])} | {fmt(r['max'])} |")
    keys = ['down.head', 'down.head_width', 'down.head_area', 'side.face_depth', 'down.arms', 'side.legs',
            'down.detail', 'side.flat']
    lines += ['', '### Named characters', '',
              'Their own numbers, to pick `--like` references of the same build.', '',
              '| Sprite | ' + ' | '.join(f'`{k}`' for k in keys) + ' |', '| --- |' + ' --- |' * len(keys)]
    for s, x in sorted(w['sprites'].items(), key=lambda kv: int(kv[0])):
        if x['named'] and int(s) in w['groups']['full']:
            lines.append(f"| {s} {x['name']} | " + ' | '.join(fmt(x['metrics'].get(k)) for k in keys) + ' |')
    rules, copy = w['rules'], w['copy']
    lines += ['', '### Rules', '',
              'How many native sheets do each:', '',
              '- **Right mirrors left**, frames 9-11 equal to frames 3-5 mirrored: '
              + '; '.join(f'{k} of 3 in {n}' for k, n in by_count(rules['mirror'])) + '.',
              '- **Step bob**, how many rows lower each step frame\'s top sits than its standing frame\'s, per '
              'direction (down, left, up, right): ' + '; '.join(f'`{k}` in {n}' for k, n in by_count(rules['bob']))
              + '.',
              '- **Feet**, the bottom rows of frames 0-11 (the steps reach one row lower): '
              + '; '.join(f'`{k}` in {n}' for k, n in by_count(rules['feet'])) + '.',
              f'- **Outline**: an edge pixel is dark when its luma is under {DARK}: black, or a material\'s darkest '
              'shade (Joey\'s blue jacket).',
              f"- **Copy**: two different named characters share at most {copy['most_shared']} of their edges "
              f"(sprites {copy['between'][0]} and {copy['between'][1]}); a draft sharing more with one native is that "
              'sprite redrawn, not a new one. Recoloured natives, left out of that figure: '
              + ', '.join(f'{a} and {b}' for a, b in copy['recolours']) + '.',
              '- **Skin**: entries 1-3 are a skin ramp in banks '
              + ', '.join(str(b) for b, ok in guide['skin_in_1_3'].items() if ok) + '.',
              '', '## Portraits', '',
              f"{len(p['images'])} native pictures, read by colour. The picture inside the frame is x 4-59, y 5-58. "
              f"{p['transparent_edge_counts'][0]} share one transparent edge (index 0 on the corners and the outermost "
              f"columns and rows); {len(p['transparent_edges'])} edges occur in all. The largest skin-tone region is "
              'usually the face, and takes in hair drawn in skin tones (brown, orange).', '',
              '| Metric | What | min | p10 | median | p90 | max |', '| --- | --- | --- | --- | --- | --- | --- |']
    for key, r in p['ranges'].items():
        lines.append(f"| `{key}` | {label(key)} | {fmt(r['min'])} | {fmt(r['p10'])} | {fmt(r['median'])} | "
                     f"{fmt(r['p90'])} | {fmt(r['max'])} |")
    return '\n'.join(lines) + '\n'


def part(y, mk):
    if mk['chin'] is not None and y <= mk['chin']:
        return 'head'
    return 'legs' if mk.get('crotch') is not None and y >= mk['crotch'] else 'body'


def profiles(profile, marks, refs):
    """Rows where the draft is wider or narrower than every --like walker by more than LIKE_SLACK, per view, in runs
    of two rows or more, or one row by 3 pixels or more."""
    lines = []
    for view in VIEWS:
        theirs = [list(map(int, r['profile'][view].split())) for r in refs.values()]
        mk = dict(marks[view], chin=marks['down']['chin'] if view == 'up' else marks[view]['chin'],
                  crotch=marks.get('crotch'))   # the back of the head ends where the face does
        out = []
        for y, w in enumerate(profile[view]):
            low, high = min(t[y] for t in theirs), max(t[y] for t in theirs)
            if w > high + LIKE_SLACK or w < low - LIKE_SLACK:
                out.append((y, w, low, high))
        while out:                  # one line per run of rows in one body part that differ the same way
            first = out[0]
            run = [r for r in out if part(r[0], mk) == part(first[0], mk) and (r[1] > r[3]) == (first[1] > first[3])]
            run = [r for k, r in enumerate(run) if r[0] - first[0] == k]
            out = out[len(run):]
            wider = first[1] > first[3]
            by = sorted({(w - h) if wider else (lo - w) for y, w, lo, h in run})
            if len(run) == 1 and by[-1] < 3:
                continue
            lines.append(f"  {view} rows {run[0][0]}-{run[-1][0]} ({part(first[0], mk)}): "
                         f"{'wider' if wider else 'narrower'} by {by[0]}{'-' + str(by[-1]) if len(by) > 1 else ''} px "
                         f"(draft {'/'.join(str(r[1]) for r in run)}; like {first[2]}-{first[3]} on row {first[0]})")
    return lines


def check(draft, guide, like, group, manifest, sheet_out):
    image, grid, palette, kind = open_draft(draft)
    fails = likes = 0
    if kind == 'portrait':
        m, ranges = portrait(grid, palette), guide['portrait']['ranges']
        refs = {k[:12]: {'metrics': v} for k, v in guide['portrait']['images'].items()
                if any(k.startswith(f'c{c:02d}-') for c in like) and '-e0-' in k}   # each character's face 0
        print(f"{Path(draft).name}: portrait, against {len(guide['portrait']['images'])} native pictures")
    else:
        m, rule, marks, profile = walker(grid, palette)
        ranges = guide['walker']['ranges'][group]
        refs = {f"{s} {x['name']}": x for s, x in guide['walker']['sprites'].items() if int(s) in like}
        print(f"{Path(draft).name}: walker, against the {len(guide['walker']['groups'][group])} native people of "
              f"group '{group}'")
    if like and not refs:
        raise SystemExit(f'--like {like}: none of these is in the guide')
    print(f"{'metric':17} {'what':38} {'draft':>6} {'min':>5} {'p10':>5} {'med':>5} {'p90':>5} {'max':>5}"
          + ''.join(f' {n[:9]:>9}' for n in refs) + '  verdict')
    for key in sorted(ranges):
        r, v = ranges[key], m.get(key)
        if r is None:
            continue
        result = verdict(v, r) + like_verdict(v, [x['metrics'].get(key) for x in refs.values()], r)
        fails += result.startswith('FAIL')
        likes += 'LIKE' in result
        print(f"{key:17} {label(key)[:38]:38} {fmt(v):>6} {fmt(r['min']):>5} {fmt(r['p10']):>5} "
              f"{fmt(r['median']):>5} {fmt(r['p90']):>5} {fmt(r['max']):>5}"
              + ''.join(f" {fmt(x['metrics'].get(key)):>9}" for x in refs.values()) + f'  {result}')
    if kind == 'portrait':
        edge = transparent_edge(grid)
        native = guide['portrait']['transparent_edges']
        ok = edge in native
        fails += not ok
        print(f"rule transparent edge ({len(edge.split())} pixels of index 0): "
              + (f"ok, as {guide['portrait']['transparent_edge_counts'][native.index(edge)]} natives" if ok else
                 f"FAIL: no native has this ({guide['portrait']['transparent_edge_counts'][0]} have the "
                 f"{len(native[0].split())}-pixel edge: the corners, columns 0 and 63, rows 0 and 63)"))
        if sheet_out:
            print(f'(--sheet draws a walker beside the --like walkers: nothing is written to {sheet_out} for a portrait)')
    else:
        for name in ('mirror', 'bob', 'feet'):
            text, failed = rule_verdict(name, rule[name], guide['walker']['rules'][name])
            fails += failed
            print(f'rule {name} {json.dumps(rule[name])}: {text}')
        if refs:
            rows = profiles(profile, marks, refs)
            likes += len(rows)
            print(f"row widths against --like ({', '.join(refs)}):" + ('' if rows else ' within'))
            for row in rows:
                print(row)
        base = Path(manifest).parent
        if Path(manifest).exists():
            fails += report_copy(grid, guide, base)
            if sheet_out:
                draw_sheet(image, Path(draft).stem, marks, like, base, sheet_out)
        else:
            print(f'(no extract at {base}: copy check and --sheet skipped)')
    print(f"{fails} FAIL{'' if fails == 1 else 's'}, {likes} LIKE flag{'' if likes == 1 else 's'}")
    return fails


def report_copy(grid, guide, base):
    manifest = json.loads((base / 'manifest.json').read_text())
    mine = edges(frames(grid)[:12])
    scores = sorted(((overlap(mine, edges(frames(indices(Image.open(base / s['file'])))[:12])), s['sprite'],
                      s['name'].lower()) for s in people(manifest)), reverse=True)
    copy = guide['walker']['copy']
    top = scores[0]
    print('copy check, edges shared with the closest natives: ' + ', '.join(f'{n} {s} {v}' for v, s, n in scores[:3])
          + f"; different native characters share at most {copy['most_shared']}"
          + (f': FAIL, this is {top[2]} redrawn' if top[0] > copy['most_shared'] else ': ok'))
    return top[0] > copy['most_shared']


def draw_sheet(image, name, marks, like, base, out):
    """The draft's frames 0, 3, 4 and 6 above the --like walkers' at 4x, with ticks at the rows the checker found."""
    rows = [(name, image, marks)]
    manifest = json.loads((base / 'manifest.json').read_text())
    for s in people(manifest):
        if s['sprite'] in like:
            native = Image.open(base / s['file'])
            rows.append((s['name'].lower(), native, walker(indices(native), colours(native))[2]))
    scale, cell = 4, FRAME + 6
    canvas = Image.new('RGB', (cell * 4 * scale, cell * len(rows) * scale), (200, 200, 200))
    pen = ImageDraw.Draw(canvas)
    for r, (title, picture, mk) in enumerate(rows):
        rgba = picture.convert('RGBA')      # the extractor's and fit_art's PNGs mark index 0 transparent
        for k, (view, f) in enumerate((('down', 0), ('side', 3), ('step', 4), ('up', 6))):
            frame = tile_of(rgba, f)
            tile = Image.new('RGBA', (FRAME, FRAME), (120, 170, 120, 255))
            tile.alpha_composite(frame)
            x, y = (k * cell + 4) * scale, (r * cell + 3) * scale
            canvas.paste(tile.resize((FRAME * scale, FRAME * scale), Image.NEAREST), (x, y))
            at = mk['side'] if view == 'step' else mk[view]
            ticks = [(at['top'] if view != 'step' else None, (0, 0, 255)),
                     (at['chin'] if view != 'step' else None, (255, 0, 0)),
                     (mk.get('crotch') if view == 'step' else None, (255, 160, 0))]
            for row, colour in ticks:
                if row is not None:
                    pen.line([(x - 3 * scale, y + row * scale + scale // 2), (x - 1, y + row * scale + scale // 2)],
                             fill=colour, width=scale)
        pen.text(((4 * cell - 30) * scale, (r * cell + 1) * scale), title[:12], fill=(0, 0, 0))
    canvas.save(out)
    print(f'sheet: {out}')


def art_mask(path, box):
    """An official picture's figure inside box (x, y, w, h), cropped to it: its alpha, or else every pixel unlike the
    top-left corner's colour (a plain background)."""
    art = Image.open(path).convert('RGBA').crop((box[0], box[1], box[0] + box[2], box[1] + box[3]))
    pixels = list(art.get_flattened_data() if hasattr(art, 'get_flattened_data') else art.getdata())
    keyed = min(p[3] for p in pixels) >= 128
    corner = pixels[0]
    mask = Image.new('L', art.size)
    mask.putdata([0 if (sum(abs(a - b) for a, b in zip(p[:3], corner[:3])) < 60 if keyed else p[3] < 128) else 255
                  for p in pixels])
    return mask.crop(mask.getbbox())


def scaled(mask, height):
    """The mask shrunk to `height` rows by area averaging, not nearest neighbour (craft.md step 4), as rows of
    booleans: a pixel is in when the art covers half of it or more."""
    size = (max(1, round(mask.width * height / mask.height)), height)
    small = mask.resize(size, Image.BOX)
    return [[small.getpixel((x, y)) >= 128 for x in range(size[0])] for y in range(size[1])]


def downscale(art_path, box, draft_path, view, out):
    """craft.md's downscale test for a walker's head: the official art's head (box: hair top to chin) scaled by area
    averaging to the draft's head rows in one view, row by row, and the pixels each covers."""
    image, grid, palette, kind = open_draft(draft_path, rows=len(WALK) // 4 * FRAME)
    if kind != 'walker':
        raise SystemExit(f'{draft_path}: a portrait; downscale compares the head on a walker\'s sheet')
    m, rule, marks, profile = walker(grid, palette)
    mk = marks[view]
    if mk['chin'] is None:
        raise SystemExit(f'{draft_path}: no chin found in the {view} view')
    rows = list(range(mk['top'], mk['chin'] + 1))
    art = scaled(art_mask(art_path, box), len(rows))
    size = (len(art[0]), len(art))
    widths = [width(row) for row in art]
    area = sum(map(sum, art))
    print(f'{Path(draft_path).name} {view} head, rows {rows[0]}-{rows[-1]}, against the art\'s head box {box} scaled '
          f'to {size[0]}x{size[1]}')
    print(f"head pixels: draft {m[f'{view}.head_area']}, art {area}: {m[f'{view}.head_area'] / max(area, 1):.2f} times")
    for y, w in zip(rows, widths):
        d = profile[view][y]
        flag = '' if abs(d - w) <= LIKE_SLACK else ('  wider' if d > w else '  narrower')
        print(f'  row {y:2d}: draft {d:2d}, art {w:2d}{flag}')
    print('The game draws heads bigger than official art in proportion to the body, so this compares the head\'s shape '
          'and mass at the same height, not its size against the body (craft.md, steps 3 and 4).')
    if out:
        scale, f = 8, VIEWS[view]
        frame = tile_of(image.convert('RGBA'), f)
        tile = Image.new('RGBA', (FRAME, FRAME), (120, 170, 120, 255))
        tile.alpha_composite(frame)
        canvas = tile.resize((FRAME * scale, FRAME * scale), Image.NEAREST)
        pen = ImageDraw.Draw(canvas)
        g = frames(grid)[f]
        spans = [span(g[y]) for y in rows if span(g[y])]
        x0 = (min(s[0] for s in spans) + max(s[1] for s in spans) + 1 - size[0]) / 2   # centred on the draft's head
        for y in range(size[1]):
            for x in range(size[0]):
                edge = art[y][x] and any(not (0 <= nx < size[0] and 0 <= ny < size[1]) or not art[ny][nx]
                                         for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
                if edge:
                    px, py = (x0 + x) * scale, (rows[0] + y) * scale
                    pen.rectangle([px + 2, py + 2, px + scale - 3, py + scale - 3], outline=(255, 0, 255), width=2)
        canvas.save(out)
        print(f'overlay: {out} (magenta: the art\'s head outline)')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    sub = parser.add_subparsers(dest='action', required=True)
    make = sub.add_parser('guide', help='measure the native art into style-guide.json and style-guide.md')
    make.add_argument('--manifest', default=str(DEFAULT_MANIFEST))
    one = sub.add_parser('check', help='measure DRAFT against the guide')
    one.add_argument('draft')
    one.add_argument('--like', default='',
                     help='native sprite ids (walker) or character ids (portrait), comma separated')
    one.add_argument('--group', default='full', choices=('full', 'all'))
    one.add_argument('--guide', default=str(GUIDE))
    one.add_argument('--manifest', default=str(DEFAULT_MANIFEST), help='the extract: the copy check and --sheet use it')
    one.add_argument('--sheet', help='write the comparison picture here')
    shrink = sub.add_parser('downscale', help="compare a walker draft's head with official art scaled to it")
    shrink.add_argument('art'); shrink.add_argument('draft')
    shrink.add_argument('--box', required=True, help="X,Y,W,H of the art's head, hair top to chin")
    shrink.add_argument('--view', default='down', choices=('down', 'side'))
    shrink.add_argument('--out', help='write the overlay picture here')
    args = parser.parse_args()
    if args.action == 'downscale':
        downscale(args.art, [int(v) for v in args.box.split(',')], args.draft, args.view, args.out)
        sys.exit(0)
    if args.action == 'guide':
        if not Path(args.manifest).exists():
            raise SystemExit(f'{args.manifest}: no extract; run extract_sprites.py on your ROM first (SKILL.md, Set up)')
        text = json.dumps(build_guide(args.manifest), indent=1, sort_keys=True) + '\n'
        GUIDE.write_text(text, encoding='utf-8', newline='\n')
        GUIDE_MD.write_text(markdown(json.loads(text)), encoding='utf-8', newline='\n')
        print(f'{GUIDE}\n{GUIDE_MD}')
    else:
        guide = json.loads(Path(args.guide).read_text())
        like = [int(v) for v in args.like.split(',') if v.strip()]
        sys.exit(1 if check(args.draft, guide, like, args.group, args.manifest, args.sheet) else 0)
