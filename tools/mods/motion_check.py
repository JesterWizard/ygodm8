#!/usr/bin/env python3
"""Hold a preview video of a card animation against Lucy's reference reel.

    tools/mods/motion_check.py VIDEO...

Prints how long it runs, how fast and how far the field darkens, and every
stretch where the picture stands still. What the numbers mean, and where the
reel's come from: .claude/skills/card-animations/motion-guide.md
"""
import subprocess
import sys

import numpy as np

REEL = "reel, middle of 37: 73 frames, dark by 8, field at 36%, still 0%, longest still 0 (worst 3)"
QUIET = 12  # this many still frames in a row end a scene


def load(path):
    raw = subprocess.run(
        ["ffmpeg", "-v", "error", "-i", path, "-vf", "scale=240:160:flags=area",
         "-pix_fmt", "rgb24", "-f", "rawvideo", "-"],
        stdout=subprocess.PIPE, check=True).stdout
    return np.frombuffer(raw, np.uint8).reshape(-1, 160, 240, 3).astype(np.int16)


def stretches(flags):
    """(start, length) of every run of True."""
    edges = np.flatnonzero(np.diff(np.concatenate(([0], flags.astype(int), [0]))))
    return [(int(a), int(b - a)) for a, b in zip(edges[::2], edges[1::2])]


def scenes(change):
    """Spans of movement with no more than QUIET still frames inside."""
    spans = []
    for start, length in stretches(change > 0.15):
        if spans and start - spans[-1][1] <= QUIET:
            spans[-1][1] = start + length
        else:
            spans.append([start, start + length])
    return [s for s in spans if s[1] - s[0] > 20]


def report(path):
    film = load(path)
    # share of dots that change by more than video compression does, in percent
    change = (np.abs(np.diff(film, axis=0)).max(3) > 12).mean((1, 2)) * 100
    print(path)
    for start, end in scenes(change):
        field = np.median(film[start:end + 1].mean(3).reshape(end + 1 - start, -1), 1)
        low = field.min()
        dark = int(np.argmax(field <= low + 0.15 * (field[0] - low)))
        still = change[start:end] < 0.3
        holds = [(start + a, n) for a, n in stretches(still) if n >= 3]
        print(f"  from {start}: {end - start + 1} frames, dark by {dark}, "
              f"field at {100 * low / field[0]:.0f}%, still {100 * still.mean():.0f}%, "
              f"longest still {max([n for _, n in stretches(still)], default=0)}")
        if holds:
            print("    stands still:", ", ".join(f"{a}-{a + n}" for a, n in holds))


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    for video in sys.argv[1:]:
        report(video)
    print(REEL)
