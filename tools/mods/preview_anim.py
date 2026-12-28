#!/usr/bin/env python3
"""Play a card effect animation in the emulator, without a save or a hand-made
duel: build, drive the game, and write a video and a sheet of frames.

usage: tools/mods/preview_anim.py SCENE [--out DIR]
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

from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WORK = "/tmp/anim-preview"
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
    if (!gPreviewPlaced) {{
      gPreviewPlaced = 1;{SCENES[scene]["board"]}
      UpdateDuelGfxExceptField();
    }}
  }}
  TryActivatingTurnEffects();""")
    # a spare byte of EWRAM for the flag, cleared at power on
    with open(TREE + "/src/duel/code_803F02C.c") as f:
        text = f.read()
    with open(TREE + "/src/duel/code_803F02C.c", "w") as f:
        f.write(text.replace("extern u8 gPreviewPlaced;",
                             "vu8 *flag = (vu8 *)0x0203FFF8;")
                .replace("if (!gPreviewPlaced)", "if (*flag != 1)")
                .replace("gPreviewPlaced = 1;", "*flag = 1;"))
    run("make", "-j4", "MODS=1", cwd=TREE)


def script(scene):
    presses = [(f, "START") for f in range(60, 286, 25)]
    presses += [(f, "A") for f in range(310, 761, 30)]
    presses += SCENES[scene]["keys"]
    path = f"{WORK}/{scene}.keys"
    with open(path, "w") as f:
        for frame, key in sorted(presses):
            f.write(f"{frame} {KEYS[key]:04x}\n{frame + 3} 0000\n")
    return path


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("scene", choices=sorted(SCENES))
    parser.add_argument("--out", default=WORK)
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
