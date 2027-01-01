#!/usr/bin/env python3
"""Play a card effect animation in the emulator, without a save or a hand-made
duel: build, drive the game, and write a video and a sheet of frames.

usage: tools/mods/preview_anim.py SCENE [--out DIR] [--walk]
--walk also writes every frame, enlarged and in order (SCENE-walk-1.png and on),
a list of what changes from each frame to the next (SCENE-walk.txt), and the
frames themselves (SCENE-frames/), for the card-animations skill's frame by
frame and square by square checks.
Scenes are in tools/mods/preview/scenes.py. The test build is made from a copy
of the tree in /tmp, so the sources here are never edited.
Needs libmgba-dev, ffmpeg and Pillow, and a tree that already builds with
MODS=1.
"""
import argparse
import glob
import os
import shutil
import subprocess
import sys

from PIL import Image, ImageChops, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WORK = os.environ.get("ANIM_PREVIEW", "/tmp/anim-preview")  # one each to run two at once
TREE = WORK + "/tree"
KEYS = {"A": 0x1, "B": 0x2, "SELECT": 0x4, "START": 0x8,
        "RIGHT": 0x10, "LEFT": 0x20, "UP": 0x40, "DOWN": 0x80}
LENGTH = 300  # frames looked at from the activation

sys.path.insert(0, os.path.join(ROOT, "tools/mods/preview"))
from scenes import SCENES  # noqa: E402


def run(*args, **kwargs):
    done = subprocess.run(args, capture_output=True, text=True, **kwargs)
    if done.returncode:
        sys.exit(done.stdout[-3000:] + done.stderr[-3000:])


def edit(path, old, new):
    with open(path) as f:
        text = f.read()
    if old not in text:
        sys.exit(f"{path}: can't find {old!r}")
    with open(path, "w") as f:
        f.write(text.replace(old, new, 1))


def copy_tree():
    """Copies what changed since the last run, keeping the copy's objects."""
    def newer(src, dst):
        if not os.path.exists(dst) or os.path.getmtime(src) > os.path.getmtime(dst):
            shutil.copy2(src, dst)

    shutil.copytree(ROOT, TREE, copy_function=newer, dirs_exist_ok=True,
                    symlinks=True, ignore=shutil.ignore_patterns(".git"))


def build(scene):
    copy_tree()
    # these two are edited below: always start from the real ones
    for name in ("src/code_800AC64.c", "src/duel/code_803F02C.c"):
        shutil.copyfile(os.path.join(ROOT, name), os.path.join(TREE, name))
    # a new game goes straight into a duel
    path = TREE + "/src/code_800AC64.c"
    edit(path, '#include "global.h"', '#include "global.h"\n#include "duel.h"')
    with open(path) as f:
        text = f.read()
    at = text.index("InitLifePoints();", text.index("InitNewGame")) + len("InitLifePoints();")
    with open(path, "w") as f:
        f.write(text[:at] + "\n  { extern void DuelMain(void); "
                "gDuelData.opponent = 2; DuelMain(); }" + text[at:])
    # the scene's cards, once
    edit(TREE + "/src/duel/code_803F02C.c", "\n  TryActivatingTurnEffects();", f"""
  {{
    extern u8 gPreviewPlaced;
    if (gPreviewPlaced != 0x5A) {{
      gPreviewPlaced = 0x5A;{SCENES[scene]["board"]}
      UpdateDuelGfxExceptField();
    }}
  }}
  TryActivatingTurnEffects();""")
    # the flag gets EWRAM of its own, so it can't land on a mod's variable
    name = "asm/ram_map_ewram.s"
    shutil.copyfile(os.path.join(ROOT, name), os.path.join(TREE, name))
    with open(os.path.join(TREE, name), "a") as f:
        f.write("_kernel_malloc_ewram gPreviewPlaced, 4\n")
    run("make", "-j4", "MODS=1", cwd=TREE)


def script(scene):
    presses = [(f, "START") for f in range(60, 286, 25)]
    # into a new game; an A later than the fade would reach the duel
    presses += [(f, "A") for f in (310, 340)]
    presses += SCENES[scene]["keys"]
    path = f"{WORK}/{scene}.keys"
    with open(path, "w") as f:
        for frame, key in sorted(presses):
            f.write(f"{frame} {KEYS[key]:04x}\n{frame + 3} 0000\n")
    return path


def walk(pictures, end, out, scene):
    """Every frame at double size, 3 by 3, and where each differs from the last."""
    singles = f"{out}/{scene}-frames"
    shutil.rmtree(singles, ignore_errors=True)
    os.makedirs(singles)
    for old in glob.glob(f"{out}/{scene}-walk-*.png"):
        os.remove(old)
    lines = []
    for page in range(0, end, 9):
        sheet = Image.new("RGB", (3 * 484, 3 * 334), (255, 0, 255))
        draw = ImageDraw.Draw(sheet)
        for i in range(page, min(page + 9, end)):
            x, y = (i - page) % 3 * 484, (i - page) // 3 * 334
            pictures[i].save(f"{singles}/{i:03}.png")
            sheet.paste(pictures[i].resize((480, 320), Image.NEAREST), (x, y + 12))
            draw.text((x + 2, y), str(i), fill=(255, 255, 0))
            if i:
                diff = ImageChops.difference(pictures[i - 1], pictures[i]).convert("L")
                box = diff.getbbox()
                if box:
                    dots = sum(diff.point(lambda v: v > 24).histogram()[1:])
                    lines.append(f"{i - 1}>{i}  {dots:5} dots  x {box[0]}-{box[2] - 1}"
                                 f" y {box[1]}-{box[3] - 1}  why:")
        sheet.save(f"{out}/{scene}-walk-{page // 9 + 1}.png")
    with open(f"{out}/{scene}-walk.txt", "w") as f:
        f.write("\n".join(lines) + "\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("scene", choices=sorted(SCENES))
    parser.add_argument("--out", default=WORK)
    parser.add_argument("--walk", action="store_true")
    args = parser.parse_args()
    os.makedirs(WORK, exist_ok=True)
    os.makedirs(args.out, exist_ok=True)

    shot = WORK + "/shot"
    if not os.path.exists(shot):
        run("cc", "-O2", "-o", shot, ROOT + "/tools/mods/preview/shot.c", "-lmgba")
    build(args.scene)
    frames = f"{WORK}/frames"
    shutil.rmtree(frames, ignore_errors=True)
    os.makedirs(frames)
    first = SCENES[args.scene]["activate"]
    run(shot, TREE + "/ygodm8_mods.gba", script(args.scene), str(first + LENGTH),
        frames + "/f", "1", str(first))

    pictures = [Image.open(p).convert("RGB") for p in sorted(glob.glob(frames + "/f_*.ppm"))]
    data = [p.tobytes() for p in pictures]
    moving = [i for i in range(1, len(data)) if data[i] != data[i - 1]]
    if not moving:
        sys.exit("nothing happened after the activation")
    end = min(moving[-1] + 20, len(data))

    video = f"{args.out}/{args.scene}.mp4"
    ffmpeg = subprocess.Popen(
        ["ffmpeg", "-y", "-loglevel", "error", "-f", "rawvideo", "-pix_fmt", "rgb24",
         "-s", "720x480", "-r", "60", "-i", "-", "-c:v", "libx264", "-crf", "18",
         "-pix_fmt", "yuv420p", video], stdin=subprocess.PIPE)
    for p in pictures[:end]:
        ffmpeg.stdin.write(p.resize((720, 480), Image.NEAREST).tobytes())
    ffmpeg.stdin.close()
    if ffmpeg.wait():
        sys.exit("ffmpeg failed")

    picks = list(range(0, end, 6))
    sheet = Image.new("RGB", (6 * 242, (len(picks) + 5) // 6 * 162), (255, 0, 255))
    draw = ImageDraw.Draw(sheet)
    for n, i in enumerate(picks):
        x, y = n % 6 * 242, n // 6 * 162
        sheet.paste(pictures[i], (x, y))
        draw.text((x + 2, y + 2), str(i), fill=(255, 255, 0))
    sheet.save(f"{args.out}/{args.scene}.png")

    if args.walk:
        walk(pictures, end, args.out, args.scene)

    # stretches where the picture stands still while the effect is running
    held = []
    start = moving[0]
    for a, b in zip(moving, moving[1:]):
        if b - a >= 4:
            held.append((a, b - a))
    print(f"{video}: {(end - start) / 60:.1f} s from the first change, "
          f"still stretches (frame, length): {held}")


if __name__ == "__main__":
    main()
