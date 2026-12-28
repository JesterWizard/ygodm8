# Mods

The mods from `master` are being ported here one group at a time. On `master`
they were injected with LynJump. Here they are edits to the C source, gated by
a switch.

```bash
make            # retail, byte-identical (ygodm8.gba)
make MODS=1     # mods on (ygodm8_mods.gba, 32 MiB)
```

## Writing a mod

- Add a `MOD_*` switch to `include/mods.h` (1 under `MODS`, 0 otherwise) and
  gate the change with it. `make compare` must stay green.
- Small changes go in the vanilla function. Functions may grow.
- New code and every new constant table go in `src/mods/`.

## Why data does not move

The ROM can be relocated as a whole, but data still holds words that are not
safe to move individually: thousands are written as `ROM_BASE+offset`, and
some are plain data that was labelled as a pointer. Inserting code before the
data would silently corrupt them.

So the `MODS=1` link keeps all data at its retail address and links the code
(everything after `crt0`) at `ROM_BASE + 16 MiB`, where it can grow. The old
code slot is zero-filled. Code pointers in data are symbols, so they follow.
The `0x09` mirror does not exist in a 32 MiB ROM, so `ROM_MIRROR` is 0.

The link fails with "retail data moved" if a mod adds `.rodata` to a vanilla
file. Put the table in `src/mods/`.

With no mods switched on, this layout matched retail frame for frame (video,
and IWRAM apart from the unused tail of the interrupt handler copy) over four
random 20,000-frame input runs.

## Ported

| Switch | What it does | `master` setting |
|---|---|---|
| `MOD_FASTER_WALKING` | Walking moves two steps per input. | `faster_walking_speed` |
| `MOD_SKIP_OPENING` | No intro cutscene or opening scene. | `skip_opening_sequence` |
| `MOD_NO_BAN_LIST` | No forbidden or limited cards. | `disable_ban_list` |
| `MOD_KEEP_LP_ABOVE_8000` | LP over 8000 carries over; lower LP is restored. | `restore_life_points_after_duel`, `preserve_life_points_above_8000_after_duel` |
| `MOD_SELL_LAST_COPY` | The shop buys your only copy. | `allow_sell_one_copy_of_card` |
| `MOD_ANTE_LAST_COPY` | Your only copy can be the ante. | `allow_ante_with_one_copy_of_card` |

## Not ported yet

Everything else on `master`: the rest of `configs/runtime.c`, custom cards and
card effects, AI changes, custom events, maps, art, music, voices and the debug
menu. Saves are unchanged by the mods above.
