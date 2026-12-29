# ygodm8

A matching decompilation of *Yu-Gi-Oh! Reshef of Destruction* (Game Boy
Advance, US). The default build is byte-identical to the retail ROM.

## Branches

| Branch | What it holds |
|---|---|
| [`master`](https://github.com/JesterWizard/ygodm8/tree/master) | The matching decompilation. No gameplay changes. |
| [`mods`](https://github.com/JesterWizard/ygodm8/tree/mods) | The decompilation plus optional mods, built with `make MODS=1`. |
| [`old-mods`](https://github.com/JesterWizard/ygodm8/tree/old-mods) | The earlier ROM hack (LynJump, `src_custom/`), kept as the source for porting mods. |

## Building

You need your own dump of the US ROM, saved as `baserom.gba` in the repository
root (sha1 `dad3aa7dd470c9b475236fed2ea867b04ab1b089`). [SETUP.md](SETUP.md)
lists the toolchain.

```bash
make            # build ygodm8.gba
make compare    # clean rebuild and checksum; must print OK
```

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
| `asm/` | Remaining hand-written assembly and RAM map markers |
| `data/` | ROM data, mostly `.incbin` from `baserom.gba` |
| `include/` | Headers |
| `ldscript.ld` | Object order and RAM/ROM symbols |
| `graphics/`, `events/vanilla/` | Extracted card art and event scripts |
| `tools/` | Build tools and decompilation scripts |
| `docs/` | [Decomp pipeline](docs/decomp-pipeline.md), [shiftable ROM](docs/shiftable-rom.md), [RAM map](docs/ram-map.md), [matching tricks](docs/lessons/agbcc-matching-tricks.md) and [workflow](docs/lessons/workflow.md) |

## Credits

The workflow and the lessons in `docs/lessons/` come from
[gba-decomp-template](https://github.com/JesterWizard/gba-decomp-template)
(MIT). The ROM, `baserom.gba`, is never committed. Agent notes are in
[CLAUDE.md](CLAUDE.md).
