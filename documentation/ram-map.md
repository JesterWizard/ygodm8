# RAM Map

## Index

- [Introduction](#introduction)
- [Plan](#plan)
- [Per-zone marker bits](#per-zone-marker-bits)
- [Code Locations](#code-locations)
- [TODO](#todo)
- [Limitations & Bugs](#limitations--bugs)

## Introduction

`asm/ram_map.s` is the central address registry for the project. It `.include`s three region sources that assemble into a single `ram_map.o`:

| File | Region |
|------|--------|
| `asm/ram_map_iwram.s` | IWRAM (`0x03001678`–`0x03007E00`) |
| `asm/ram_map_ewram.s` | EWRAM (`0x02025840`–`0x02040000`) |
| `asm/ram_map_sram.s` | Flash/SRAM (`0x0E000000`–`0x0E008000`) |

The fragments are not compiled as separate objects; they are included so bump-allocator cursors stay consistent across regions.

It exists so custom code can refer to concrete IWRAM, EWRAM, and Flash/SRAM locations by symbol instead of hard-coding addresses throughout the C code. That keeps the memory layout readable, keeps symbol names stable, and makes it easier to move allocations later without touching every call site.

The file does not contain runtime logic. It defines linker-visible symbols and helper macros that describe where each region begins, where free space starts, and how custom persistent data is laid out.

The current layout is organized by memory region:

| Region | Purpose | Notes |
|--------|---------|-------|
| IWRAM | Fast runtime state and small scratch buffers | Used for hot paths and transient data |
| EWRAM | Larger runtime arrays and slower state | Used when size matters more than access speed |
| Flash/SRAM | Persistent save data | Only the lower `0x8000` bytes are currently used |

## Plan

Use `ram_map.s` as a single source of truth for memory placement.

### Region model

| Region | How it is allocated | Typical use |
|--------|---------------------|-------------|
| IWRAM | Direct `SET_DATA` symbols or `_kernel_malloc` downward from `UsedFreeRamSpaceTop` | Small, performance-sensitive state |
| EWRAM | Direct `SET_DATA` symbols or `_kernel_malloc_ewram` downward from `UsedFreeEwramSpaceTop` | Larger mutable buffers |
| Flash/SRAM | Direct `SET_DATA`/`SET_ARRAY` symbols, `_kernel_malloc_flash` for mirrored save pairs, `_kernel_malloc_flash_free` for downward free-space allocations | Save data and mirrored persistent state |

### Macro usage

`SET_DATA`

- Use for a single absolute symbol.
- Use when the address is fixed and no `End` symbol is needed.

`SET_ARRAY`

- Use for a contiguous block.
- Emits both `name` and `nameEnd`.
- Use when the code treats the symbol as a byte range rather than a single pointer.

`_kernel_malloc`, `_kernel_malloc_ewram`, `_kernel_malloc_flash`, `_kernel_malloc_flash_free`

- Use for free-space allocations that should grow downward from the region’s free-space ceiling.
- `_kernel_malloc_flash` is special here: it allocates both flash mirrors for a named block and advances the primary/backup cursors together.
- `_kernel_malloc_flash_free` is the downward allocator for flash free space if you need an absolute scratch allocation.
- These are best for scratch buffers or internal runtime allocations that do not need a hard-coded absolute start.

### Practical rules

1. Put shared macros in `asm/ram_map.s` (before the `.include` lines).
2. Add symbols to the matching region file (`ram_map_iwram.s`, `ram_map_ewram.s`, or `ram_map_sram.s`).
3. Use `SET_DATA` for fixed addresses and `SET_ARRAY` for spans.
4. Prefer cursor-based placement only when a region contains a sequence of adjacent arrays.
5. Do not assume the whole nominal GBA SRAM window is available; this project only uses the lower `0x8000` bytes for save storage.

### Example

```asm
SET_DATA FreeFlashSpaceTop,    0x0E000000
SET_DATA FreeFlashSpaceBottom, 0x0E008000
SET_DATA UsedFreeFlashSpaceTop, FreeFlashSpaceBottom

SET_ARRAY gSaveSlotPrimary, 0x0E000040, 0x747
SET_ARRAY gSaveSlotBackup,   0x0E004020, 0x747

SET_DATA gCustomCardQtyFlashPrimaryStart, 0x0E000788
SET_DATA gCustomCardQtyFlashBackupStart,  0x0E004768
```

This layout means:

- the save slots are fixed at known flash offsets
- the custom mirrored arrays start from a defined point and advance in order
- the free-space boundary still reflects the portion of flash the game actually uses

## Per-zone marker bits

`struct DuelCard.unk4` is a **value field**. The base game writes `2` on a face-up Special Summon. Custom cards keep values in it: the Arcana Force coin (`1` heads, `3` tails), Venom and Spell Counters, Mucus Yolk stacks, the extra-attack count, and on Spell/Trap cells linked columns, counters and declared Attributes. Marker bits used to share this byte. One card's bit then read as another card's value or bit. For example, an Alector or Ancient Gear Duel mark looked like a Norden or Darius companion, Infinite Impermanence made Venom Snake unable to attack, and Aegis set the bit that means "cannot change battle position".

Now each marker has its own bit in **`gZoneMarks[4][5]`** (u32 per fixed board cell, rows `OPPONENT_BACKROW`..`PLAYER_BACKROW`, EWRAM, `asm/ram_map_ewram.s`). The API is in `include/zone_marks.h` (`ZoneMarks_Set/Has/Clear/ClearEverywhere`), and that header is the source of truth for the table below.

Lifecycle:

- `ClearZone` (after the leave hooks) and `InitMonsterZone` reset the cell. `InitBoard` resets every cell.
- The hand placement in `code_8043EF4_hooks.c` carries the marks when a monster moves between cells.
- The AI simulation saves and restores the marks with `gDuel` (`gAiSimSavedZoneMarks*`).
- A vanilla `CopyCard` (control switch) does not carry them, the same as `gEffectSpecialSummoned`.

### Kept in unk4

| Bit | Constant | Meaning | Owners |
|-----|----------|---------|--------|
| `0x80` | `DUEL_UNK4_EFFECTS_NEGATED` | Effects negated (monster cells only). It stays in `unk4` because the many on-summon gates `if (zone->unk4 != 0) return FALSE;` must fail for a negated monster. Write it only through `ZoneMarks_NegateUntilTurnEnd` / `ZoneMarks_NegatePermanently`. | See the two lifetime bits below. |

### gZoneMarks bits

| Bit | Constant | Owners | Read / cleared by |
|-----|----------|--------|-------------------|
| 0 | `ZONE_MARK_CANNOT_CHANGE_POSITION` | Amazoness Willpower, Reptilianne Medusa | `Duel_ZoneCannotChangeBattlePosition` |
| 1 | `ZONE_MARK_MUST_ATTACK` | Gladiator Naumachia, Amazoness Willpower | no reader yet |
| 2 | `ZONE_MARK_CANNOT_ATTACK_THIS_TURN` | BEAUD, Venom Snake, Venom Boa | `cannot_attack_this_turn.c` (End Phase clear) |
| 3 | `ZONE_MARK_DOOM_LORD_CANNOT_ATTACK` | Destiny HERO - Doom Lord | `destiny_hero_doom_lord_attack.c` |
| 4 | `ZONE_MARK_GLOW_NEOS_CANNOT_ATTACK` | Elemental HERO Glow Neos | `elemental_hero_glow_neos_attack.c` |
| 5 | `ZONE_MARK_GLOW_NEOS_DIRECT_ATTACK` | Elemental HERO Glow Neos | `elemental_hero_glow_neos_attack.c` |
| 6 | `ZONE_MARK_MAGNEN_BAR_NO_ATTACK` | Morphtronic Magnen Bar | `morphtronic_magnen_bar.c` |
| 7 | `ZONE_MARK_ANDRO_SPHINX_NO_ATTACK` | Andro Sphinx | no reader yet |
| 8 | `ZONE_MARK_LIGER_KING_NO_ATTACK` | Amazoness Pet Liger King | no reader (`isLocked` enforces it) |
| 9 | `ZONE_MARK_MALICIOUS_BANE_ATTACK_LOCK` | Evil HERO Malicious Bane | no reader yet |
| 10 | `ZONE_MARK_NO_BATTLE_PHASE` | Destiny End Dragoon, Ancient Fairy Dragon | no reader yet |
| 11 | `ZONE_MARK_SCHISM_NO_DIRECT_ATTACK` | Shaddoll Schism | no reader yet |
| 12 | `ZONE_MARK_AG_PIERCE` | Ancient Gear Tanker | `AncientGearMonsterHasPierceMark` |
| 13 | `ZONE_MARK_AEGIS_PROTECT` | Aegis of the Ocean Dragon Lord | no reader yet |
| 14 | `ZONE_MARK_DUSKTOPIA_PROTECT` | Destiny HERO - Dusktopia | `destiny_hero_dusktopia_hooks.c` |
| 15 | `ZONE_MARK_WENDIGO_BATTLE_PROTECT` | El Shaddoll Wendigo | `el_shaddoll_wendigo.c` |
| 16 | `ZONE_MARK_AZURE_EYES_PROTECT` | Azure-Eyes Silver Dragon | `azure_eyes_silver_dragon.c` (End Phase clear) |
| 17 | `ZONE_MARK_AG_DUEL_PROTECT` | Ancient Gear Duel (Golem protection) | no reader yet |
| 18 | `ZONE_MARK_MEDUSA_SHIELD_PROTECT` | Gladiator Beast's Medusa Shield | `gladiator_beasts_medusa_shield.c` |
| 19 | `ZONE_MARK_AG_DUEL_MENTIONER` | Ancient Gear Duel | no reader yet |
| 20 | `ZONE_MARK_GB_BATTLED` | Gladiator Beasts | `gladiator_beast_battled.c` |
| 21 | `ZONE_MARK_GB_TAG_SUMMONED` | Gladiator Beasts | `gladiator_beast_battled.c` |
| 22 | `ZONE_MARK_WICKED_AVATAR_LOCK_ARMED` | The Wicked Avatar | `the_wicked_avatar.c` |
| 23 | `ZONE_MARK_TUNER_STAND_IN` | Morphtronic Earfon, Aromage Laurel | no reader yet |
| 24 | `ZONE_MARK_DREAMER_LEAVE_BANISH` | Destiny HERO - Dreamer | `destiny_hero_dreamer.c` (leave event) |
| 25 | `ZONE_MARK_RESCUE_END_PHASE` | `rescue_end_phase.c` summons | `TryApplyRescueEndPhaseDestroy` |
| 26 | `ZONE_MARK_NORDEN_COMPANION` | Elder Entity Norden | `BanishNegatedCompanions` |
| 27 | `ZONE_MARK_DARIUS_COMPANION` | Gladiator Beast Darius (both its summon paths) | `ShuffleNegatedCompanions` |
| 28 | `ZONE_MARK_MUCUS_YOLK_PENDING` | Mucus Yolk (stacks stay a value in `unk4` bits 0-6) | `mucus_yolk.c` |
| 29 | `ZONE_MARK_NEGATED_UNTIL_TURN_END` | Alector, Nehshaddoll Genius, Aromaseraphy Rosemary, Infinite Impermanence, Dark Supremacy, Nebula Neos, Dark Neos, Blue-Eyes Solid Dragon | `ZoneMarks_ClearTurnNegations` (turn boundary) |
| 30 | `ZONE_MARK_NEGATED_PERMANENT` | Norden, Darius, Junk Synchron (both files), Cross Keeper, Fossil Excavation, El Shaddoll Apkallone, Rescue End Phase summons | not cleared until the monster leaves |
| 31 | — | free | |

`gZoneMarkCols[4][5]` (u8) holds Ojama King's locked opponent columns (bits 0-4) on the King's own cell. It has the same lifecycle.

Notes:

- A Spell/Trap target of a negation (Alector) gets only the lifetime bit. Its `unk4` holds counters and links.
- The turn-boundary clear used to strip `0x80` from every board cell, Spell/Trap counters included, and Azure-Eyes cleared it at every End Phase. Now only until-turn-end negations end there. A permanent negation on the same monster keeps the `unk4` bit.
- The Wicked Avatar's armed mark used to be bit 1, which is also the Special Summon value. To keep the old behaviour, a Special Summoned Avatar still does not arm the lock.
- Reversal of Fate now swaps the coin value (1 ↔ 3) instead of XOR 1, which used to give 0 (coin pending) or 2 (the Special Summon value).
- Known overlap that remains: values in `unk4` can still meet the base game's Special Summon `2` (for example Venom Counters or Mucus Yolk stacks on a Special Summoned monster). A negated Arcana Force monster reads its coin as pending until the negation ends.
- New markers: take bit 31 or widen the storage, list the owner in `include/zone_marks.h` and in this table, and never write a marker into `unk4`.

## Code Locations

| Feature | Location | Description |
|--------|----------|-------------|
| Core memory map | `asm/ram_map.s` + `asm/ram_map_{iwram,ewram,sram}.s` | Defines the IWRAM, EWRAM, and Flash/SRAM symbols used across the build |
| IWRAM free-space allocation | `ram_map_iwram.s` | Reserves fast runtime memory from the top of free IWRAM downward |
| EWRAM free-space allocation | `ram_map_ewram.s` | Reserves larger runtime buffers from the top of free EWRAM downward |
| Flash free-space and save slots | `ram_map_sram.s` | Defines the persistent save areas, usable flash window, and mirrored flash pairs |
| Custom flash mirrors | `ram_map_sram.s` | Places the custom trunk/shop/player-temp card quantity mirrors in flash |
| Symbol consumers | `src_custom/card_hooks.c`, `src_custom/code_800AC64_hooks.c`, `src_custom/card_shop_hooks.c` | Read and write the symbols defined in the map |
| Expanded graveyard buffers | `gExpandedGraveyard*`, `gAiSimSaved*`, `gAiBatchCheckpoint*` in `asm/ram_map_ewram.s` | Three EWRAM layers for live GY stacks and AI sim bookkeeping; see [expanded-graveyard.md](expanded-graveyard.md) |
| Per-zone marker bits | `gZoneMarks`, `gZoneMarkCols`, `gAiSimSavedZoneMark*` in `asm/ram_map_ewram.s`; `src_custom/zone_marks.c`, `include/zone_marks.h` | One bit per marker meaning per board cell; see [Per-zone marker bits](#per-zone-marker-bits) |
| Removed-from-play buffers | `gRemovedFromPlay` in `asm/ram_map_ewram.s` | Two 40-card banish lists (80 bytes per duelist); see [removed-from-play.md](removed-from-play.md) |

## TODO

- Consider renaming the save-slot symbols to make the primary/backup relationship more explicit.
- Add a short comment near each region boundary explaining why that boundary is safe.
- If more persistent data is added, split the flash section into subgroups for save blocks, mirrored arrays, and one-off records.

## Limitations & Bugs

- `ram_map.s` is only a declaration file; it does not enforce bounds at runtime.
- If a symbol is assigned the wrong address, the compiler and linker will usually not catch the logic error.
- The flash region only reserves the lower `0x8000` bytes because that is the portion the current save code actually uses.
- Cursor-based placement is only safe when the sequence length is updated consistently with the backing storage and all consumers.
