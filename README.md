# ygodm8 mods

Optional mods for *Yu-Gi-Oh! Reshef of Destruction* (Game Boy Advance, US),
built on a matching decompilation. You are on the `mods` branch.

## Building

You need your own dump of the US ROM, saved as `baserom.gba` in the repository
root (sha1 `dad3aa7dd470c9b475236fed2ea867b04ab1b089`). [SETUP.md](SETUP.md)
lists the toolchain.

```bash
make MODS=1     # mods on: ygodm8.gba (32 MiB, overwrites the retail image)
make            # mods off: ygodm8.gba, byte-identical to retail
make compare    # clean rebuild and checksum of the retail build; must print OK
```

## What the mods change

[docs/mods.md](docs/mods.md) lists every mod, its switch and what is not ported
yet. The kinds of change so far:

- **Duels:** animated card effects, surrender, retry after a loss, life points
  and turn count on the board, a larger graveyard, summon animations and a
  faster opponent.
- **Shop and deck:** card packs, prices by deck cost, level discounts, selling
  your last copy, no ban list and deck viewers.
- **Overworld and screens:** faster walking, skipping the opening, a new title
  screen and intro video, duel icons and card pickups.
- **Audio:** new opponent voice lines and extra music tracks.
- **Testing shortcuts:** maxed starting stats, three copies of every card,
  START to win a duel and a debug menu on R in the overworld.

A mods build turns all of them on, **including the testing shortcuts**. To leave
one out, set its switch in [include/mods.h](include/mods.h) to 0.

The mods are being ported from the `old-mods` branch. The pages in
`documentation/` were copied from there and describe that branch unless they say
otherwise.

## Branches

| Branch | What it holds |
|---|---|
| [`master`](https://github.com/JesterWizard/ygodm8/tree/master) | The matching decompilation. No gameplay changes. |
| [`mods`](https://github.com/JesterWizard/ygodm8/tree/mods) | The decompilation plus optional mods, built with `make MODS=1`. |
| [`old-mods`](https://github.com/JesterWizard/ygodm8/tree/old-mods) | The earlier ROM hack (LynJump, `src_custom/`), kept as the source for porting mods. |

## Decompilation status

| | |
|---|---|
| `make compare` | Byte-identical to retail |
| Functions still to decompile | 0. Only the SDK's hand-written assembly (startup code, sound driver, BIOS calls) stays as assembly. |
| Unnamed `sub_XXXXXXXX` functions in `src/` | None |
| ROM data | Mostly `.incbin` blobs in `data/`. Turning them into typed C data is future work. |
| Moving code and data | Functions and data can change size and the ROM relinks. Duels, the card shop, trade and link play have not been tested after a size change ([details](docs/shiftable-rom.md)). |

`python3 tools/decomp/remaining_functions.py` lists any remaining assembly
(needs a built `ygodm8.elf`).

## Layout

| Path | Contents |
|---|---|
| `src/` | C source, grouped by subsystem |
| `src/mods/`, `include/mods.h` | Mod code and switches |
| `tools/mods/` | Build and preview scripts for mod assets |
| `documentation/` | Feature notes, mostly from `old-mods` |
| `asm/` | Remaining hand-written assembly and RAM map markers |
| `data/` | ROM data, mostly `.incbin` from `baserom.gba` |
| `include/` | Headers |
| `ldscript.ld` | Object order and RAM/ROM symbols |
| `graphics/`, `events/vanilla/` | Extracted card art and event scripts |
| `tools/` | Build tools and decompilation scripts |
| `docs/` | [Mods](docs/mods.md), [Decomp pipeline](docs/decomp-pipeline.md), [shiftable ROM](docs/shiftable-rom.md), [RAM map](docs/ram-map.md), [matching tricks](docs/lessons/agbcc-matching-tricks.md) and [workflow](docs/lessons/workflow.md) |

## Credits

The workflow and the lessons in `docs/lessons/` come from
[gba-decomp-template](https://github.com/JesterWizard/gba-decomp-template)
(MIT). The ROM, `baserom.gba`, is never committed. Agent notes are in
[CLAUDE.md](CLAUDE.md).
