#!/usr/bin/env python3
"""Turn the mods' voice and music WAVs into ROM data.

    python3 tools/mods/build_audio.py

The WAVs are in sound/mods/wav/ (copied from old-mods).
Writes one m4a WaveData blob per clip under sound/mods/ (signed 8-bit mono at
21024 Hz), src/mods/upper/audio_data.c that places them, and
src/mods/audio_table.inc that says when each voice clip plays. The clips are
listed in voice_manifest.json and music_manifest.json beside this script.
"""
import json
import struct
import wave
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RATE = 21024
SILENCE = 8          # edge samples this quiet are trimmed from voice clips
VOICE_PEAK = 95
MUSIC_PEAK = 124
FRAMES_PER_SECOND = 59.7275


def read_wav(path):
    """Mono samples in -1..1 at RATE."""
    with wave.open(str(path), "rb") as wav:
        channels = wav.getnchannels()
        width = wav.getsampwidth()
        rate = wav.getframerate()
        raw = wav.readframes(wav.getnframes())
    if width == 1:
        values = [(b - 128) / 128 for b in raw]
    else:
        assert width == 2, f"{path}: 8 or 16 bit only"
        values = [v / 32768 for (v,) in struct.iter_unpack("<h", raw)]
    mono = [sum(values[i:i + channels]) / channels for i in range(0, len(values), channels)]
    if rate == RATE:
        return mono
    out = []
    for i in range(len(mono) * RATE // rate):
        at = i * rate / RATE
        low = int(at)
        high = min(low + 1, len(mono) - 1)
        out.append(mono[low] + (mono[high] - mono[low]) * (at - low))
    return out


def to_pcm8(samples, peak, trim):
    top = max((abs(s) for s in samples), default=0) or 1
    pcm = [round(s * peak / top) for s in samples]
    if trim:
        loud = [i for i, s in enumerate(pcm) if abs(s) > SILENCE]
        if loud:
            pcm = pcm[loud[0]:loud[-1] + 1]
    fade = min(48, len(pcm) // 2)
    for i in range(fade):
        pcm[i] = int(pcm[i] * (i + 1) / fade)
        pcm[-1 - i] = int(pcm[-1 - i] * (i + 1) / fade)
    return pcm


def wave_data(pcm, loop):
    """struct WaveData, with one extra sample for the mixer's interpolation."""
    blob = struct.pack("<HHIII", 0, 0x4000 if loop else 0, RATE * 1024, 0, len(pcm))
    blob += bytes(s & 0xFF for s in pcm)
    blob += bytes([(pcm[0] if loop else 0) & 0xFF])
    return blob + bytes(-len(blob) % 4)


def symbol(name):
    return "".join(part.capitalize() for part in name.split("_"))


def c_text(text):
    """A duel textbox string: the same line in all six languages, then wait for a button.

    Written without _(), which would turn the digits of the markers into glyphs:
    "#0" is a new line and "#1" waits, as in the game's own lines."""
    if any(c in text for c in "0123456789,#$") or not text.isascii():
        raise ValueError(f"needs the game's encoding: {text!r}")
    body = text.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "#0")
    return "".join(f"${language}{body}" for language in range(6)) + "$6#1"


def main():
    assets = ROOT / "sound/mods/wav"
    out = ROOT / "sound/mods"
    blobs = []
    rows = []
    texts = []

    voices = json.loads((ROOT / "tools/mods/voice_manifest.json").read_text())
    (out / "voices").mkdir(parents=True, exist_ok=True)
    for clip in voices["clips"]:
        name = "Voice" + symbol(clip["clip_id"])
        pcm = to_pcm8(read_wav(assets / "voices" / clip["wav"]), VOICE_PEAK, True)
        (out / "voices" / f"{clip['clip_id']}.bin").write_bytes(wave_data(pcm, False))
        blobs.append((f"g{name}", f"sound/mods/voices/{clip['clip_id']}.bin"))
        text = "NULL"
        if clip.get("turn_text"):
            text = f"sText{name}"
            texts.append(f'static const u8 {text}[] = "{c_text(clip["turn_text"])}";')
        ticks = int(len(pcm) / RATE * FRAMES_PER_SECOND) + 4
        duelists = clip["duelist"] if isinstance(clip["duelist"], list) else [clip["duelist"]]
        for duelist in duelists:
            if isinstance(duelist, str) and duelist.startswith("DUELIST_"):
                opponent, duelist_id = duelist, "0"
            else:
                opponent, duelist_id = "ANY_OPPONENT", str(duelist)
            cards = clip.get("card_id", "CARD_NONE")
            for card in cards if isinstance(cards, list) else [cards]:
                rows.append('  {%s, %s, %s, %d, VOICE_%s, %s, g%s, %d, "%s"},' % (
                    opponent, duelist_id, card, clip.get("lp_threshold", 0),
                    clip["trigger"].upper(), text, name, ticks, clip["title"]))

    music = json.loads((ROOT / "tools/mods/music_manifest.json").read_text())
    (out / "music").mkdir(parents=True, exist_ok=True)
    tracks = []
    for track in music["tracks"]:
        name = "gMusic" + symbol(track["track_id"])
        pcm = to_pcm8(read_wav(assets / "music" / track["wav"]), MUSIC_PEAK, False)
        (out / "music" / f"{track['track_id']}.bin").write_bytes(wave_data(pcm, True))
        blobs.append((name, f"sound/mods/music/{track['track_id']}.bin"))
        tracks.append('  {"%s", %s},' % (track["title"], name))

    data = ["/* Generated by tools/mods/build_audio.py. Do not edit. */",
            '#include "mods.h"', "", "#if MOD_CUSTOM_VOICES || MOD_CUSTOM_MUSIC", "", "asm(",
            '  ".section .rodata\\n"']
    for name, path in blobs:
        data.append(f'  ".balign 4\\n.global {name}\\n{name}:\\n.incbin \\"{path}\\"\\n"')
    data += ['  ".text\\n");', "", "#endif", ""]
    (ROOT / "src/mods/upper/audio_data.c").write_text("\n".join(data))

    table = ["/* Generated by tools/mods/build_audio.py. Do not edit. */"]
    table += [f"extern const u8 {name}[];" for name, _ in blobs]
    table += [""] + texts + ["", "static const struct VoiceClip sVoiceClips[] = {"] + rows + ["};"]
    table += ["", "#define MUSIC_TRACKS \\"] + [t + " \\" for t in tracks] + ["", ""]
    (ROOT / "src/mods/audio_table.inc").write_text("\n".join(table))
    print(f"{len(blobs)} blobs, {len(rows)} voice rows")


if __name__ == "__main__":
    main()
