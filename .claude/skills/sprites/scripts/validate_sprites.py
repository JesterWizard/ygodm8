"""Check edited portrait and overworld sprite PNGs against what the game reads, before anything writes them into a ROM (the
rules are in formats.md).

    python3 scripts/validate_sprites.py [--manifest MANIFEST] [--banks BANKS] [PNG or folder ...]

The manifest defaults to the extractor's, extract/manifest.json in the folder you are in. With no paths it checks the
extractor's own output beside the manifest, which must all pass. A folder means its portraits/ and overworld/
subfolders when it has them, else the PNGs in it. A file is placed by its extractor name:
cNN-<name>-eM-<expression>.png is character NN's face M and sNNN-<name>.png is sprite NNN; an id past the manifest's
is new. It reads only the manifest and the PNGs, never a ROM, and exits 1 if any file fails.

The game draws palette indices, so it reads indices and never matches pixels by RGB. A palette entry is compared as
BGR555, each 8-bit channel taken back with v >> 3 (the inverse of sprite_codec.rgb).

- Portraits: 64x64, indexed, 256 palette entries, every pixel 0 (transparent) or 193-255. Entries 192-255 are the
  character's 64 colours in the manifest, each at its own index, so an editor that merges or moves entries fails. A
  new character (id 52 and up) brings its own colours, the same in each of its faces. A face is an expression, 0-9.
- Overworld sheets: indexed, 16 palette entries, 128 wide at the sheet's manifest height. Entries 1-15 are the bank
  the sheet is drawn with; other sprites share it, so a recolour fails. A new sprite (id 153 and up) is 128x192 or
  128x256, has the colours of one of banks 0-6 or of an added bank, and draws something in each walking frame, 0-11.
- Added banks: banks 10 and 11 are empty in the original ROM, and --banks (default banks.json beside this file, when
  it exists) gives them 16 colours each that new sprites share:
  {"banks": [{"bank": 10, "name": ..., "bgr555": ["03E0", 15 more], "note": ...}]}. Entry 0 is 03E0 as in banks 0-8,
  and entries 1-15 must differ from every bank of 0-6, since a sheet's colours say which bank it takes.
- Both: index 0 is the only transparent one (a PNG marking another fails), and ids top out at 255, one script byte.
"""
import argparse, json, re, sys
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import sprite_codec as sc

DEFAULT_MANIFEST = Path('extract/manifest.json')
PORTRAIT_NAME = re.compile(r'c(\d+)-(?:.*-)?e(\d+)(?:-.*)?\.png', re.I)
SHEET_NAME = re.compile(r's(\d+)(?:-.*)?\.png', re.I)
MAX_ID = 255                     # a script's portrait and sprite arguments are one byte
EXPRESSIONS = 10                 # PortraitExpression 0 (neutral) to 9 (closed eyes)
SPRITE_BANKS = range(7)          # g82AD20C names banks 0-6 only
ADDED_BANKS = (10, 11)           # all zero in the original ROM and outside effect type 7's reach
DEFAULT_BANKS = Path(__file__).resolve().parent / 'banks.json'
TRANSPARENT = 0x03E0             # entry 0 of banks 0-8, never drawn
NEW_SHEET_HEIGHTS = (192, 256)   # 0x3000 and 0x4000: the sizes that hold the walking frames
WALKING_FRAMES = 12              # direction x 3 + step
SHOWN = 4                        # palette mismatches listed before "and N more"


@dataclass
class Result:
    path: Path
    kind: str = ''               # 'portrait' or 'sheet'
    slot: tuple = ()             # (character, face) or (sprite,)
    problems: list = field(default_factory=list)
    notes: list = field(default_factory=list)
    bank: int = None             # a new sprite's: the bank (0-6 or an added one) whose colours it has, for the inserter


def load_manifest(path):
    if not Path(path).is_file(): raise SystemExit(f'No manifest at {path}: run extract_sprites.py first')
    manifest = json.loads(Path(path).read_text())
    if manifest['rom']['sha1'] != sc.BASE_ROM_SHA1:
        raise SystemExit(f'{path} was extracted from another ROM (SHA-1 {manifest["rom"]["sha1"]})')
    return manifest


def added_bank_problems(data, native):
    """({bank: its 16 BGR555 colours}, problems) for a banks file's parsed JSON; `native` is the manifest's banks, each
    a list of 16 colours, or None to skip the comparison with them (a tool with no extract). Nothing is returned for
    a file with problems."""
    entries = data.get('banks') if isinstance(data, dict) else None
    if not isinstance(entries, list): return {}, ['needs {"banks": [...]}']
    added, problems = {}, []
    for entry in entries:
        bank = entry.get('bank') if isinstance(entry, dict) else None
        if bank not in ADDED_BANKS or isinstance(bank, bool):
            problems.append(f'bank {bank!r}: only bank {" and ".join(map(str, ADDED_BANKS))} can be added (0-6 are '
                            "the game's, effect type 7 rewrites 7-9, the portraits own 12-15)")
            continue
        if bank in added: problems.append(f'bank {bank} is listed twice'); continue
        try:
            colours = [int(v, 16) for v in entry.get('bgr555', '')]
        except (TypeError, ValueError):
            colours = []
        if len(colours) != 16 or any(not 0 <= c <= 0x7FFF for c in colours):
            problems.append(f'bank {bank}: bgr555 needs 16 hex colours, each 0000-7FFF')
            continue
        if not str(entry.get('name', '')).strip(): problems.append(f'bank {bank}: needs a name')
        if colours[0] != TRANSPARENT:
            problems.append(f'bank {bank}: entry 0 is {colours[0]:04X}, not {TRANSPARENT:04X} as in banks 0-8')
        same = [b for b in SPRITE_BANKS if native and native[b][1:] == colours[1:]] + \
            [b for b in added if added[b][1:] == colours[1:]]
        if same: problems.append(f"bank {bank}: entries 1-15 are bank {same[0]}'s, so a sheet could not say which it takes")
        added[bank] = colours
    return ({} if problems else added), problems


def load_added_banks(path, manifest=None):
    """The added banks in the file at `path`, {} when there is no such file; stops on a file with problems. With no
    manifest the colours are not compared with banks 0-6 (the build and the validator always pass one)."""
    if path is None or not Path(path).is_file(): return {}
    try:
        data = json.loads(Path(path).read_text(encoding='utf-8'))
    except ValueError as error:
        raise SystemExit(f'{path}: not JSON ({error})')
    native = manifest and [[int(v, 16) for v in b['bgr555']] for b in manifest['overworld']['banks']]
    added, problems = added_bank_problems(data, native)
    if problems: raise SystemExit(f'{path}: ' + '; '.join(problems))
    return added


def baseline_files(folder):
    return sorted((Path(folder) / 'portraits').glob('*.png')) + sorted((Path(folder) / 'overworld').glob('*.png'))


def collect(paths):
    """PNG files from files and folders: a folder's portraits/ and overworld/ when it has them, else its own PNGs."""
    files = []
    for path in map(Path, paths):
        if not path.is_dir(): files.append(path)
        elif (path / 'portraits').is_dir() or (path / 'overworld').is_dir(): files += baseline_files(path)
        else: files += sorted(path.glob('*.png'))
    return files


def bgr555(rgb): return rgb[0] >> 3 | (rgb[1] >> 3) << 5 | (rgb[2] >> 3) << 10


def colours(image):
    palette = image.getpalette() or []
    return [bgr555(palette[i:i + 3]) for i in range(0, len(palette), 3)]


def open_png(result, sizes, entries):
    """The image when it is an indexed PNG, else None; records size, palette-length and transparency problems."""
    try:
        image = Image.open(result.path); image.load()
    except OSError as error:
        result.problems.append(f'not a readable PNG ({error})')
        return None
    if image.size not in sizes:
        result.problems.append(f'size {image.width}x{image.height}, needs ' +
                               ' or '.join(f'{w}x{h}' for w, h in sizes))
    if image.format != 'PNG' or image.mode != 'P':
        result.problems.append(f'not an indexed PNG ({image.format} {image.mode}): keep the palette, save indices')
        return None
    found = len(image.getpalette() or []) // 3
    if found != entries:
        result.problems.append(f'palette has {found} entries, needs {entries}: keep every entry in place, even '
                               'unused and repeated ones')
    marked = image.info.get('transparency')
    clear = [marked] if isinstance(marked, int) else [i for i, alpha in enumerate(marked or b'') if alpha < 255]
    if any(clear):
        result.problems.append(f'index {", ".join(str(i) for i in clear if i)} marked transparent: the game draws '
                               'only index 0 as transparent')
    return image


def stray_pixels(result, image, allowed, rule):
    counts = Counter(image.tobytes())                   # mode P: one byte, the index, per pixel
    stray = sorted(v for v in counts if v not in allowed)
    if stray:
        count = sum(counts[v] for v in stray)
        result.problems.append(f'{count} pixel{"s" * (count != 1)} on index {", ".join(map(str, stray[:8]))}'
                               f'{" ..." if len(stray) > 8 else ""}: {rule}')


def palette_problems(found, expected, first):
    """found[first + k] against expected[k]; a colour that belongs at another of the expected indices has moved."""
    home = {}
    for k, colour in enumerate(expected): home.setdefault(colour, first + k)
    wrong = [first + k for k, colour in enumerate(expected) if first + k < len(found) and found[first + k] != colour]
    lines = [f"entry {i} moved (it holds entry {home[found[i]]}'s colour)" if found[i] in home else
             f'entry {i} is {found[i]:04X}, not {expected[i - first]:04X}' for i in wrong[:SHOWN]]
    return lines + ([f'and {len(wrong) - SHOWN} more'] if len(wrong) > SHOWN else [])


def check_portrait(result, manifest, character, face, new_colours):
    if character > MAX_ID: result.problems.append(f'character {character}: ids top out at {MAX_ID}')
    if face >= EXPRESSIONS: result.problems.append(f'face {face}: a face is an expression, 0-{EXPRESSIONS - 1}')
    image = open_png(result, [(sc.PORTRAIT_SIZE, sc.PORTRAIT_SIZE)], 256)
    if image is None: return
    base = sc.PORTRAIT_PALETTE_BASE
    stray_pixels(result, image, {0, *range(base + 1, 256)}, f'a portrait pixel is 0 or {base + 1}-255')
    found, characters = colours(image), manifest['portraits']['characters']
    if character >= len(characters):
        result.notes.append(f'new character {character}: its colours are this file\'s entries {base}-255')
        first, theirs = new_colours.setdefault(character, (result.path, found[base:]))
        if theirs != found[base:]:
            result.problems.append(f"new character {character}'s faces must share one palette: entries {base}-255 "
                                   f'differ from {first.name}')
        return
    entry = characters[character]
    lines = palette_problems(found, [int(v, 16) for v in entry['palette']['bgr555']], base)
    if lines:
        result.problems.append(f"colours differ from character {character}'s palette, which all its faces share: " +
                               '; '.join(lines))
    if entry['face_count'] <= face < EXPRESSIONS:
        result.notes.append(f'new face {face} for character {character} (it has {entry["face_count"]})')
    elif face < entry['face_count'] and 'same_image_as' in entry['faces'][face]:
        result.notes.append(f'face {face} reuses face {entry["faces"][face]["same_image_as"]["face"]}\'s image in '
                            'the ROM; this file gives it one of its own')


def check_sheet(result, manifest, sprite, added):
    world = manifest['overworld']
    sheets, banks = world['sheets'], [[int(v, 16) for v in b['bgr555']] for b in world['banks']]
    if sprite > MAX_ID: result.problems.append(f'sprite {sprite}: ids top out at {MAX_ID}')
    known = sprite < len(sheets)
    sizes = [(sc.SHEET_WIDTH, sheets[sprite]['height'])] if known else [(sc.SHEET_WIDTH, h) for h in NEW_SHEET_HEIGHTS]
    image = open_png(result, sizes, 16)
    if image is None: return
    stray_pixels(result, image, range(16), 'a sheet pixel is 0-15')
    found = colours(image)
    if known:
        bank = sheets[sprite]['drawn_with_bank']
        lines = palette_problems(found, banks[bank][1:], 1)
        if lines:
            others = sum(1 for s in sheets if s['drawn_with_bank'] == bank) - 1
            result.problems.append(f'colours differ from bank {bank}, which it is drawn with and {others} other '
                                   'sprites share: ' + '; '.join(lines))
        return
    bank = next((b for b in SPRITE_BANKS if found[1:16] == banks[b][1:]), None)
    if bank is None: bank = next((b for b in sorted(added) if found[1:16] == added[b][1:]), None)
    if bank is None:
        also = f' or of added bank {" or ".join(map(str, sorted(added)))}' if added else ''
        result.problems.append(f'colours match none of banks 0-6{also}: a new sprite takes the palette of one of '
                               'them (colours no bank has go in an added bank: formats.md)')
    elif bank in added:
        result.bank = bank
        result.notes.append(f'new sprite {sprite}: colours of added bank {bank}, which only new sprites use (a '
                            'graphics effect in the same scene recolours it until the next reload)')
    else:
        result.bank = bank
        others = sum(1 for s in sheets if s['drawn_with_bank'] == bank)
        result.notes.append(f'new sprite {sprite}: colours of bank {bank}, which {others} sprites share')
    if image.size in sizes:
        def empty(tile):
            x, y = tile % (sc.SHEET_WIDTH // 8) * 8, tile // (sc.SHEET_WIDTH // 8) * 8
            return image.crop((x, y, x + sc.FRAME_SIZE, y + sc.FRAME_SIZE)).getbbox() is None
        blank = [f for f, tile in enumerate(world['frame_tiles'][:WALKING_FRAMES]) if empty(tile)]
        if blank:
            result.problems.append(', '.join(f'frame {f}' for f in blank) + ' empty: walking draws frames 0-11')


def validate(paths, manifest, added=None):
    """One Result per file, in order; a file is placed by its name. `added` is load_added_banks()'s {bank: colours}."""
    added = added or {}
    results, slots, new_colours = [], {}, {}
    for path in map(Path, paths):
        result = Result(path)
        results.append(result)
        portrait, sheet = PORTRAIT_NAME.fullmatch(path.name), SHEET_NAME.fullmatch(path.name)
        if portrait: result.kind, result.slot = 'portrait', (int(portrait[1]), int(portrait[2]))
        elif sheet: result.kind, result.slot = 'sheet', (int(sheet[1]),)
        else:
            result.problems.append("file name places it nowhere: keep the extractor's cNN-<name>-eM-<expression>.png "
                                   'or sNNN-<name>.png')
            continue
        first = slots.setdefault((result.kind, result.slot), path.resolve())
        if first != path.resolve(): result.problems.append(f'same slot as {first}')
        if portrait: check_portrait(result, manifest, *result.slot, new_colours)
        else: check_sheet(result, manifest, *result.slot, added)
    return results


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    parser.add_argument('paths', nargs='*', type=Path,
                        help='edited PNGs or folders (default: the extractor output beside the manifest)')
    parser.add_argument('--manifest', type=Path, default=DEFAULT_MANIFEST)
    parser.add_argument('--banks', type=Path, default=DEFAULT_BANKS,
                        help='the added banks (default: banks.json beside this file)')
    args = parser.parse_args(argv)
    manifest = load_manifest(args.manifest)
    added = load_added_banks(args.banks, manifest)
    files = collect(args.paths or [args.manifest.resolve().parent])
    if not files:
        print('No PNG files to check')
        return 1
    results = validate(files, manifest, added)
    for result in results:
        for line in result.problems: print(f'FAIL {result.path}: {line}')
        for line in result.notes: print(f'note {result.path}: {line}')
    failed = sum(1 for r in results if r.problems)
    print(f'{len(results)} files: {len(results) - failed} pass, {failed} fail')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
