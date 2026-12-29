# Debug Menu

---

## Index

- [On the mods branch](#on-the-mods-branch)
- [Introduction](#introduction)
- [Related: Ante Card Viewer](#related-ante-card-viewer)
- [Related: Duelist Deck Viewer](#related-duelist-deck-viewer)
- [Related: Save Anywhere](#related-save-anywhere)
- [Source Layout](#source-layout)
- [Access](#access)
- [Menu Structure](#menu-structure)
- [Controls](#controls)
- [Presentation](#presentation)
- [Music Viewer](#music-viewer)
- [Adding Tracks](#adding-tracks)
- [Portrait Viewer](#portrait-viewer)
- [Adding Portraits](#adding-portraits)
- [Sprite Viewer](#sprite-viewer)
- [Adding Sprites](#adding-sprites)
- [Reaction Viewer](#reaction-viewer)
- [AI Mode](#ai-mode)
- [Viewer Text Layout](#viewer-text-layout)
- [Code Locations](#code-locations)
- [TODO](#todo)
- [Limitations & Bugs](#limitations--bugs)

## On the mods branch

This section describes `mods`; the rest of the page describes `old-mods`.

`MOD_DEBUG_MENU` in `include/mods.h` builds it. R on the overworld opens it when
the player faces no one.

| Page | Rows |
|------|------|
| Viewers | Music, Portrait, Sprite, Reaction, Graphic, Voice, Cursor |
| World | Map Teleport, Scene Viewer, Match Setter |
| Duel | Start a Duel, AI Both Sides, Ruleset, Deck Presets, Timed Duels, Mechanics |
| System | Card Animations, Animation Speed, Runtime Config, Save Anywhere |

A opens or chooses, B goes back or closes, Up and Down wrap, and L/R or
Left/Right move a page. Every list is drawn in the panel; there are no sidebar
screens as on `old-mods`. A tick marks the lists opened since power on.

| File | Role |
|------|------|
| `src/mods/debug_menu.c` | Pages, input and what each row does |
| `src/mods/debug_menu_tables.inc` | Names and ids for the lists |
| `src/mods/debug_panel.c` | Draws the panel |
| `src/mods/debug_panel_font.inc` | The font, from `tools/mods/gen_debug_panel_font.py` |
| `src/mods/save_anywhere.c` | The saved spot |
| `src/mods/menu_cursor.c` | The start menu cursors |
| `src/mods/match_setter.c` | The duelist outside the house |
| `src/mods/ruleset.c` | Duelist Kingdom rules |
| `src/mods/deck_presets.c` | The ready-made decks |
| `src/mods/puzzle_duel.c`, `puzzle_duel_data.inc` | Timed duels and tutorials |
| `src/mods/mod_settings.c` | Runtime Config |

The panel is BG0 over the running overworld. Its tiles go into any tiles that the
visible map does not use, and closing it puts back what was there, so the map is
never reloaded. Write video memory only in the VBlank callback: `WaitForVBlank`
returns in the middle of the screen.

To add a row, give it a target in the enum and a line in its page's row table. A
new list also needs an entry in `sPages`.

- **AI Both Sides** plays the player's turns too, and duel text advances by
  itself. It is off again after power off. It does nothing in link duels.
- **Save Anywhere** saves at once, without the house prompt. Continue then starts
  on that spot and skips the map's entry script. The next normal save goes back to
  starting at the house.
- **Scene Viewer** runs a map's entry script in a given story state, so it can
  change the story.
- **Cursor** picks the start menu's cursor. Original is the retail one.
- **Match Setter** puts a duelist in the yard outside the player's house, with
  the talk and duel scripts they have in the story. The choice is forgotten at
  power off.
- **Ruleset** offers Duelist Kingdom: 2000 LP, no tributes, one attack a turn, no
  direct attacks, and whoever ends their own turn without a monster loses. Link
  duels, timed duels and tutorials keep the game's own rules.
- **Deck Presets** swap the player's deck and keep the original until Original
  Deck brings it back. Decks hold retail cards only.
- **Timed Duels** are won once each, for a card. Ending the turn or running out of
  time loses, and a retry is offered. The clock keeps running in text boxes.
- **Mechanics** holds two lessons, Boss Cut-Ins and Type Elements.
- **Runtime Config** switches each mod on or off at once; the last row resets
  them all. The switches, the ruleset and the cursor save themselves. Finished
  timed duels and the original deck go with the normal save.

## Introduction

The debug menu is a developer-facing overlay for testing game systems outside normal story flow. Its root shell is a **translucent glass panel** (224×144 px, 28×18 tiles) centered on the overworld, ported from gx-duel-academy’s debug menu (`src/ram_display.c` there): it has its own proportional-font strip renderer, grouped screens, wrap/paging navigation, header/footer chrome, and a VBlank-burst publish step. See [Presentation](#presentation).

The panel is only the root shell. Opening a row tears the panel down to the legacy sidebar graphics and runs the existing viewer loop; on return the panel reloads. Viewer backends are unchanged:

- **Music Viewer** — scrollable OST list; preview a track with **A**.
- **Portrait Viewer** — scrollable dialogue-portrait list; the highlighted entry is drawn live on the right with neutral expression.
- **Sprite Viewer** — scrollable overworld sprites that have no dialogue portrait; the highlighted entry is drawn live on the right (down-facing idle frame).
- **Reaction Viewer** — scrollable overworld reactions; the highlighted entry animates on **SPRITE_PLAYER** with vanilla bubble sequences. See [reaction-viewer.md](reaction-viewer.md).
- **Graphic Viewer** — scrollable overworld animation graphics (Blue-Eyes, Slifer, etc.); play the full effect with **A**.
- **Voice Viewer** — preview duel voice clips (vanilla and custom).
- **Cursor Viewer** — preview menu cursor icons.
- **Match Setter** — spawn test duelists on the overworld field.
- **Map Teleport** — warp to preset maps.
- **Scene Viewer** — run preset map entry scripts.
- **AI Mode** — toggle **AI Both Sides** for fully automated duels. See [ai-both-sides-duel-mode.md](ai-both-sides-duel-mode.md).
- **Ruleset** — duel ruleset presets.
- **Deck Presets** — swap test deck loadouts.
- **Timed Duels** — timed-duel puzzle loader.
- **Mechanics** — mechanics tutorial scenes.
- **Runtime Config** — runtime feature toggles.
- **Save Anywhere** — exits the menu and opens the house save prompt from any overworld tile; **Continue** restores map and coordinates. See [save-anywhere.md](save-anywhere.md).

## Related: Ante Card Viewer

The **ante card viewer** (`src_custom/debug/ante_card_viewer.c`) shares this folder’s text and graphics helpers but is **not** part of the debug menu root. On the overworld, **SELECT** while facing a duelist opens a scrollable ante reward list with a mini card preview. It uses `DebugMenuCopyLine`, `DebugMenuSetLinePalette`, and `DebugMenuLoadGraphics`, but is gated by `enable_ante_card_viewer` instead of `enable_debug_menu`.

Full behavior, controls, data sources, and colored row text are documented in [ante-card-viewer.md](ante-card-viewer.md).

## Related: Duelist Deck Viewer

The **duelist deck viewer** (`src_custom/duelist_deck_viewer.c`) is a separate player-facing feature gated by `enable_duelist_deck_viewer`. On the overworld, **START** while facing a duelist opens a read-only copy of the status-menu deck list (sort and card details only; no trunk edits). It uses deck menu code in `src_custom/deck_menu_hooks.c`, not the debug menu root.

Full behavior, controls, and deck resolution are documented in [duelist-deck-viewer.md](duelist-deck-viewer.md).

## Related: Save Anywhere

**Save Anywhere** is the last row of the System group. Choosing it exits the menu and opens the house save prompt; it is documented in [save-anywhere.md](save-anywhere.md) (save prompt flow, flash-backed position data, Continue restore, and transition hooks).

## Source Layout

Debug-menu sources and data tables live in `src_custom/debug/`:

| File | Role |
|------|------|
| `debug_menu_panel.c` | Glass-panel root shell (`DebugMenuPanelMain`): screens, strip renderer, dedup burst, viewer dispatch/teardown |
| `debug_menu.c` | Entry/exit (`DebugMenuMain`, register save/restore), legacy sidebar graphics + text used by viewers, duel teardown/reinit |
| `debug_menu_internal.h` | Shared constants, structs, and cross-file declarations |
| `debug_menu_music.c` | Music viewer loop and `debug_menu_music_table.inc` |
| `debug_menu_portrait.c` | Portrait viewer, preview load/OAM, `debug_menu_portrait_table.inc` |
| `debug_menu_sprite.c` | Sprite viewer, preview load/OAM, `debug_menu_sprite_table.inc` |
| `debug_menu_reaction.c` | Reaction viewer, bubble animation/OAM, `debug_menu_reaction_table.inc` |
| `debug_menu_graphic.c` | Graphic viewer, plays `sub_80512E0` effects, `debug_menu_graphic_table.inc` |
| `debug_menu_*_table.inc` | Data-only entry lists (no C logic) |
| `overworld_debug_overlay_hooks.c` | Field coordinate overlay (separate from the menu UI) |
| `ante_card_viewer.c` | Overworld ante reward list (opened with **SELECT**, not from the panel) |
| `debug_menu_ai_mode.c` | AI Mode submenu (Off / AI Both Sides) |
| `tools/gen_debug_menu_font.py` → `src_custom/generated/debug_menu_font.h` | Panel proportional font (glyph nibble masks + button icons), generated at build time |

Public API remains in `include/debug_menu.h` (`DebugMenuMain`, `DebugMenuClearPortraitObjStash`).

To add a new root entry:

1. Add a legacy item id and a row (`label`, `desc`, `ROW_ACTION`, item id) to the matching group table in `debug_menu_panel.c`.
2. Implement `DebugYourFeatureViewer()` in a new `debug_menu_yourfeature.c` (or extend an existing feature file) using the legacy viewer helpers (`DebugMenuRedraw`, `DebugMenuCopyLine`), and declare it in `debug_menu_internal.h`.
3. Wire it into `PanelRunViewer`’s dispatch switch.

## Access

| Requirement | Detail |
|-------------|--------|
| Runtime toggle | `gRuntimeConfig.enable_debug_menu` in `configs/runtime.c` (default **on**) |
| Input | On the overworld field, press **R** alone (no D-Pad held) |
| Hook | `ProcessInput__Replacement` in `src_custom/overworld_hooks.c` |

After the menu closes, overworld state is restored via `OverworldRestoreAfterDebugMenu()` and field music resumes with `PlayOverworldMusic()`.

## Menu Structure

The root screen lists four groups; each group is a submenu screen:

| Screen | Header | Rows |
|--------|--------|------|
| Root | `Debug Menu` | Viewers, World, Duel, System |
| Viewers | `Debug > Viewers` | Music, Portrait, Sprite, Reaction, Graphic, Voice, Cursor |
| World | `Debug > World` | Match Setter, Map Teleport, Scene Viewer |
| Duel | `Debug > Duel` | AI Mode, Ruleset, Deck Presets, Timed Duels, Mechanics |
| System | `Debug > System` | Runtime Config, Save Anywhere |

Header right side shows a `c / n` position readout. The footer shows the highlighted row’s one-line description and button hints (A `Open`, B `Close`/`Back`, L/R `Page`). Action rows show a `>` chevron; a row whose viewer has been opened this boot shows a green tick (`appliedMask` in the panel state, until the game is reset). Save Anywhere is the only row that exits the menu instead of opening a viewer.

## Controls

| Input | Behavior |
|-------|----------|
| **Up** / **Down** | Move cursor with wrap-around; holding repeats through the vanilla input repeat (`DebugMenuButtons`) |
| **A** | Open the highlighted group, or open the highlighted viewer |
| **B** | Back to the root screen, or close the menu on the root screen |
| **L** / **R** | Page by a screenful (8 rows; all groups fit on one page today, so this clamps to the last/first row) |

Cursor-move and select play the vanilla menu sounds (`SFX_MOVE_CURSOR`, `SFX_SELECT`, `SFX_CANCEL`), as the old root did.

Opening a viewer: the panel saves nothing extra — `DebugMenuLoadGraphics()` reloads the legacy sidebar graphics (including saving the overworld OBJ tile subset), the viewer loop runs, and `PanelLoadGraphics()` then reloads the panel graphics and bursts the panel again. Save Anywhere sets `gDebugMenuPendingSaveAnywhere` and breaks the loop so the existing close path in `DebugMenuMain` runs.

## Presentation

The panel occupies BG0 tiles (1,1)–(28,18) of screenblock 19 over charbase 1 — layers the legacy menu already owned while open — so no tile/palette picking is needed:

- Header and footer are opaque; the list area is translucent. WIN0 covers only the list area (alpha blend, BG0 as 1st target over BG1–BG3/OBJ behind it); WIN1 covers the whole panel with BG0 as its only enabled layer, so header/footer render opaque while the game shows through the list. Outside both windows every layer stays enabled (`WINOUT` all-on).
- BG1 is disabled in DISPCNT while the panel is open: the backdrop color and BG2/BG3 show through the glass, and no backdrop screenblock has to be blanked (blanking screenblock 0 would erase the 8bpp BG2 layer's first tiles, which share charblock 0). BG2/BG3 enables are preserved from the overworld DISPCNT captured at first load. BG0 scroll is forced to (0,0) while the panel is open (the legacy viewers use −8 px for their text column).
- Rendering: a proprietary proportional font (up to 8 px wide, 9 rows; `tools/gen_debug_menu_font.py` → `src_custom/generated/debug_menu_font.h`, adapted from gx-duel-academy’s generator) is drawn strip-by-strip (8 px rows) into the EWRAM back buffer `gDebugPanelCanvas`. Tiles are de-duplicated (open-addressing hash) into a borrowed free run of cbb1 tiles (tile 0 stays the blank) picked by scanning the BG1–BG3 VRAM tilemaps for slots no visible layer uses (`PanelPickResources`, as in gx; fallback tile 256), with the map in `gDebugPanelCellmap`/`gDebugPanelReps`. Writing panel tiles over a shared charblock range instead speckled the layers behind the glass. Publishing — the borrowed palette bank, unique tiles, sbb19 cells in staging and VRAM, blend/window registers via the panel VBlank callback — happens in one burst started inside VBlank (`REG_VCOUNT` 160–175 spin), so a repaint never shows half-published. Until that first burst the overworld display is left exactly as vanilla set it (no palette, tile, staging-fill, or register writes at open), so opening never recolours the background for a few frames.
- A BG palette bank is borrowed while the panel is open (picked by scanning the BG1–BG3 VRAM tilemaps — for the 8bpp BG1/BG2 layers, by actual pixel usage per 16-color slice over the whole map — least-used bank first): its colors are saved on load and restored on close. Windows/blend are enabled only by the first burst publish, so no empty blended rectangle flashes at open. OBJ is enabled inside WIN0 and OAM is left alone, so overworld sprites remain visible (blended) behind the glass instead of disappearing.
- State (`struct PanelState`: screen, per-screen cursors, applied ticks, saved DISPCNT/palette) and the canvas/cellmap/reps live in EWRAM allocations `gDebugPanelState`, `gDebugPanelCanvas`, `gDebugPanelCellmap`, `gDebugPanelReps` in `asm/ram_map_ewram.s`. Scratch only — nothing persists.
- The panel VBlank callback (`DebugMenuPanelVBlank`) runs the vanilla overworld VBlank first, then reapplies the panel BG/window/blend registers every frame, so screen rebuilds underneath cannot stale the panel. While a viewer is open the callback reverts to the legacy `DebugMenuVBlank`.

## Music Viewer

The music viewer lists every entry in `src_custom/debug/debug_menu_music_table.inc`. Three rows are visible at a time; longer lists scroll.

| Input | Action |
|-------|--------|
| **Up** / **Down** | Move cursor; list scrolls when cursor passes top or bottom visible row |
| **A** | Play the highlighted track (`PlayMusic` with that entry’s `musicId`) |
| **B** | Return to root menu |

### On-screen formatting

Each visible row is built by `DebugMenuFormatTrack()` in `debug_menu_music.c`:

- Prefix: `$0` (English language tag for the text engine)
- Column 0: `>` when that row’s track is currently playing, otherwise space
- Columns 1–15: track title, space-padded to `DEBUG_CHARS` (16)

Example while **World Map** is playing:

```text
>World Map
```

Titles longer than 15 characters are truncated to fit the row buffer.

### Track table

Tracks are defined with the `DEBUG_MENU_MUSIC_ENTRY` macro in `debug_menu_music_table.inc`:

```c
DEBUG_MENU_MUSIC_ENTRY(MUSIC_WORLD_MAP, "World Map")
```

`musicId` must be a valid `MUSIC_*` constant from `include/constants/music_ids.h`. Display names are free-form ASCII (up to 23 characters plus terminator in `title[24]`).

## Adding Tracks

1. Confirm the song ID exists in `include/constants/music_ids.h`.
2. Add one line to `src_custom/debug/debug_menu_music_table.inc`:

   ```c
   DEBUG_MENU_MUSIC_ENTRY(MUSIC_YOUR_TRACK, "Your Label")
   ```

3. Rebuild the ROM (`make`).

No C changes are required unless you change row width, visible row count, or menu behavior.

## Portrait Viewer

The portrait viewer lists every entry in `src_custom/debug/debug_menu_portrait_table.inc`. Three rows are visible at a time; longer lists scroll. The highlighted portrait is shown on the right as soon as the cursor moves to that row (no **A** press).

| Input | Action |
|-------|--------|
| **Up** / **Down** | Move cursor; list scrolls when cursor passes top or bottom visible row |
| **B** | Return to root menu |

### On-screen formatting

Each visible row is built by `DebugMenuFormatTitleRow()` in `debug_menu_portrait.c` (no `>` cursor prefix; the OAM cursor shows selection):

- Prefix: `$0`
- Columns 0–15: portrait label, space-padded to `DEBUG_CHARS` (16)

Example:

```text
Player
```

Titles longer than 15 characters are truncated to fit the row buffer.

### Portrait preview

When the cursor changes, `DebugMenuLoadPortraitIfChanged()` loads tiles and palette through `LoadPortraitGfx(portraitId, EXPRESSION_NEUTRAL)` (same path as dialogue `PORTRAIT()`). OAM is reapplied every frame via `DebugMenuApplyPortraitOam()` because the start-menu VBlank path clears `gOamBuffer` each frame.

| Constant | Value | Role |
|----------|-------|------|
| `DEBUG_PORTRAIT_X_TILE` | 19 | OAM X in pixels (`× 8`) |
| `DEBUG_PORTRAIT_Y_TILE` | 6 | OAM Y in pixels (`× 8`) |
| `DEBUG_PORTRAIT_TILE_BYTES` | `0x1000` | OBJ tile stash at `gBgVram.cbb4 + 0x2000` |
| `DEBUG_PORTRAIT_PAL_BYTES` | `0x80` | OBJ palette stash at `gPaletteBuffer + 256 + 0xC0` |

The preview uses `PORTRAIT_POSITION_RIGHT`, OBJ palette slot 12, and a second OAM slot (index 1) so the list cursor (slot 0) and portrait do not fight.

On exit, `DebugMenuHidePortrait()` and `DebugMenuClearPortraitObjStash()` remove the preview and zero the portrait VRAM/palette scratch area.

### Portrait table

Portraits are defined with the `DEBUG_MENU_PORTRAIT_ENTRY` macro in `debug_menu_portrait_table.inc`:

```c
DEBUG_MENU_PORTRAIT_ENTRY(PORTRAIT_PLAYER, "Player")
```

`portraitId` must be a valid `PORTRAIT_*` constant from `enum Portrait` in `include/overworld.h`. Display names are free-form ASCII (up to 23 characters plus terminator in `title[24]`).

Custom portraits must be wired in `src_custom/portrait_hooks.c` before they will render here; see [custom-portraits.md](custom-portraits.md).

## Adding Portraits

1. Confirm the portrait id exists in `enum Portrait` in `include/overworld.h` and is loadable via `LoadPortraitGfx` / `portrait_hooks.c`.
2. Add one line to `src_custom/debug/debug_menu_portrait_table.inc`:

   ```c
   DEBUG_MENU_PORTRAIT_ENTRY(PORTRAIT_YOUR_FACE, "Your Label")
   ```

3. Rebuild the ROM (`make`).

No C changes are required unless you change preview position, expression, row layout, or menu behavior.

## Sprite Viewer

The sprite viewer lists overworld sprites that do **not** have a dialogue portrait (no overlap with the portrait viewer). Entries live in `src_custom/debug/debug_menu_sprite_table.inc`. Three rows are visible at a time; longer lists scroll. The highlighted sprite is shown on the right as soon as the cursor moves to that row (no **A** press).

| Input | Action |
|-------|--------|
| **Up** / **Down** | Move cursor; list scrolls when cursor passes top or bottom visible row |
| **B** | Return to root menu |

### On-screen formatting

Each visible row uses `DebugMenuFormatTitleRow()` in `debug_menu_sprite.c` (no `>` prefix; the OAM cursor shows selection). Labels start one character column left of the music viewer’s title text.

### Sprite preview

When the cursor changes, `DebugMenuLoadSpriteIfChanged()` loads tiles through `sub_804F054()` (same path as overworld object graphics) and copies the entity palette from `gOverworldEntityPalettes` via `g82AD20C`. OAM is reapplied every frame via `DebugMenuApplySpriteOam()` because the start-menu VBlank path clears `gOamBuffer` each frame.

| Constant | Value | Role |
|----------|-------|------|
| `DEBUG_SPRITE_X_TILE` | 22 | OAM X in pixels (`× 8`) |
| `DEBUG_SPRITE_Y_TILE` | 8 | OAM Y in pixels (`× 8`) |
| `DEBUG_SPRITE_TILE_OFFSET` | `0x3400` | OBJ tile stash in `gBgVram.cbb4` |
| `DEBUG_SPRITE_TILE_BYTES` | `0xE00` | Bytes reserved for one frame |
| `DEBUG_SPRITE_PAL_SLOT` | 13 | OBJ palette slot for preview |
| `DEBUG_SPRITE_PAL_OFFSET` | `DEBUG_SPRITE_PAL_SLOT * 16` | OBJ palette buffer offset in `u16` colors |
| `DEBUG_SPRITE_FRAME_DOWN_IDLE` | 0 | Down-facing idle frame index |
| `DEBUG_SPRITE_OAM_SLOT_CURSOR` | 0 | List cursor OAM slot |
| `DEBUG_SPRITE_OAM_SLOT` | 1 | 32×32 sprite preview OAM slot |

The preview uses one 32×32 OBJ. `sub_804F054()` lays out the frame in OBJ VRAM's 2D tile pattern, so a single square OBJ points at the preview stash. List redraws invalidate the cached sprite id so tiles reload after `DebugMenuLoadTilemaps()` refreshes charblock 4.

On exit, `DebugMenuHideSprite()` and `DebugMenuClearSpriteObjStash()` remove the preview and zero the sprite VRAM/palette scratch area.

### Sprite table

Sprites are defined with the `DEBUG_MENU_SPRITE_ENTRY` macro in `debug_menu_sprite_table.inc`:

```c
DEBUG_MENU_SPRITE_ENTRY(SPRITE_YUGI, "Yugi")
```

`spriteId` must be a valid `SPRITE_*` constant from `enum OverworldEntitySprite` in `include/overworld.h`. Only add sprites that have **no** dialogue portrait (characters already in `debug_menu_portrait_table.inc` belong in the portrait viewer instead). Display names are free-form ASCII (up to 23 characters plus terminator in `title[24]`).

## Adding Sprites

1. Confirm the sprite id exists in `enum OverworldEntitySprite` in `include/overworld.h` and has graphics in `gOverworldEntitySprites`.
2. Add one line to `src_custom/debug/debug_menu_sprite_table.inc`:

   ```c
   DEBUG_MENU_SPRITE_ENTRY(SPRITE_YOUR_NPC, "Your Label")
   ```

3. Rebuild the ROM (`make`).

No C changes are required unless you change preview position, frame index, row layout, or menu behavior.

## Reaction Viewer

The reaction viewer lists every `REACTION_*` entry in `debug_menu_reaction_table.inc`. Three rows are visible at a time; seven reactions scroll. The highlighted reaction plays automatically on **SPRITE_PLAYER** (down idle) with vanilla `g8105114` timing — no **A** press.

| Input | Action |
|-------|--------|
| **Up** / **Down** | Move cursor; list scrolls; animation restarts for the new reaction |
| **B** | Return to root menu |

Palette handling, animation tables, OBJ slot layout, and how to add rows are documented in [reaction-viewer.md](reaction-viewer.md).

## AI Mode

Opens a two-row submenu: **Off** and **AI Both Sides**. Choosing **A** on a row applies that mode and writes it to save flash (primary and backup) immediately.

Full duel behavior, persistence, auto-advance text, and bug-fix history are documented in [ai-both-sides-duel-mode.md](ai-both-sides-duel-mode.md).

## Viewer Text Layout

Menu text is **not** drawn with `CopyStringTilesToVRAMBuffer` for the full string. That API lays out `0x901` glyphs in the vanilla start-menu pattern (about 10 characters before wrapping in VRAM). The debug menu instead calls `sub_8020968()` once per character into fixed tile slots.

| Constant | Value | Role |
|----------|-------|------|
| `DEBUG_CHARS` | 16 | Characters per menu row |
| `DEBUG_ROWS` | 5 | Visible list rows |
| `DEBUG_TEXT_TILE_BASE` | 200 | First text glyph tile index in BG1 charblock (cbb1); sidebar art uses tiles 0-199 |
| `DEBUG_TEXT_STRIDE` | `DEBUG_TEXT_BLOCKS * 4 * 32` | Bytes between row buffers in char VRAM |
| `DEBUG_LINE0_TILE` | Same as `DEBUG_TEXT_TILE_BASE` | First tile index referenced by the tilemap |

Tilemap entries are written to **BG1** screenbase `sbb18` (screenblock 18), starting at screen **column 20**, rows `0/1`, `2/3`, `4/5`, etc. (two map rows per menu line). Each character uses one 2×2 tile block; two half-width glyphs share that block (standard `0x901` packing).

If you increase `DEBUG_CHARS`, `DEBUG_TEXT_STRIDE` must stay derived from `DEBUG_TEXT_BLOCKS` so row buffers do not overlap (otherwise trailing characters from one line bleed into the next).

## Code Locations

| Feature | Location | Description |
|--------|----------|-------------|
| Panel root loop | `DebugMenuPanelMain`, `PanelMove`, `PanelPage` in `src_custom/debug/debug_menu_panel.c` | Grouped screens, wrap/paging input, viewer dispatch and Save Anywhere exit |
| Panel screens/rows | `sRowsRoot`/`sRowsViewers`/`sRowsWorld`/`sRowsDuel`/`sRowsSystem`, `sScreenTitles` in `debug_menu_panel.c` | Group tables; `arg` is the legacy root item index |
| Strip renderer | `Strip_Span`, `Strip_Rect`, `Strip_TextPass`, `Strip_Text`, `Strip_Glyph`, `Strip_Tick`, `RenderStrip`, `BuildViewText` in `debug_menu_panel.c` | gx-style proportional text, selection bar, chevrons, button hints |
| Panel render/burst | `PanelRender`, `PanelBurst`, `PanelWaitVBlankSpin`, `PanelPickResources` in `debug_menu_panel.c` | Back-buffer render, hash dedup into a borrowed free cbb1 tile run (picked from BG1–BG3 VRAM tilemap scans), VBlank burst publish |
| Panel graphics/VBlank | `PanelLoadGraphics`, `DebugMenuPanelVBlank`, `PanelRestorePalette` in `debug_menu_panel.c` | BG0/BG1/window/blend setup per frame, borrowed BG palette bank save/restore (OBJ tiles saved/restored around the menu, OAM untouched) |
| Panel font | `tools/gen_debug_menu_font.py` → `src_custom/generated/debug_menu_font.h` | Glyph nibble masks + button icons (`sDebugFont`), generated by the `DEBUG_MENU_FONT_GENERATED` Makefile rule |
| Panel buffers | `gDebugPanelCanvas`, `gDebugPanelCellmap`, `gDebugPanelReps`, `gDebugPanelState` in `asm/ram_map_ewram.s` | EWRAM back buffer, dedup tables, panel state (declared in `debug_menu_panel.c`) |
| Entry/exit | `DebugMenuMain` in `src_custom/debug/debug_menu.c` | Register save/restore around `DebugMenuPanelMain`, OBJ tile/palette restore on close |
| Legacy viewer graphics | `DebugMenuLoadGraphics`, `DebugMenuVBlank`, `DebugMenuRedraw` in `debug_menu.c` | Sidebar-era graphics/text the viewers still run on; loaded on viewer open, unloaded by panel reload |
| Overworld hook | `ProcessInput__Replacement` in `src_custom/overworld_hooks.c` | Opens menu on **R** when `enable_debug_menu` is set |
| Runtime toggle | `enable_debug_menu` in `configs/runtime.h`, `configs/runtime.c` | Gates overworld access |
| AI mode | `DebugAiModeViewer` in `src_custom/debug/debug_menu_ai_mode.c` | Off / AI Both Sides; see [ai-both-sides-duel-mode.md](ai-both-sides-duel-mode.md) |
| Music viewer | `DebugMusicViewer` in `src_custom/debug/debug_menu_music.c` | Scrollable list, preview on **A** |
| Portrait viewer | `DebugPortraitViewer` in `src_custom/debug/debug_menu_portrait.c` | Scrollable list, live preview on cursor |
| Sprite viewer | `DebugSpriteViewer` in `src_custom/debug/debug_menu_sprite.c` | Scrollable list, live preview on cursor |
| Reaction viewer | `DebugReactionViewer` in `src_custom/debug/debug_menu_reaction.c` | Scrollable list, animated bubble on player |
| Graphic viewer | `DebugGraphicViewer` in `src_custom/debug/debug_menu_graphic.c` | Scrollable list, full effect on **A** via `sub_80512E0` |
| Graphic table | `src_custom/debug/debug_menu_graphic_table.inc` | `DEBUG_MENU_GRAPHIC_ENTRY` rows (`enum OverworldGraphics`) |
| Reaction table | `src_custom/debug/debug_menu_reaction_table.inc` | `DEBUG_MENU_REACTION_ENTRY` rows |
| Reaction OBJ palettes | `DebugMenuLoadReactionObjPalettes` in `debug_menu.c` | Entity OBJ 0–11 + cursor palette slot 15 |
| Track table | `src_custom/debug/debug_menu_music_table.inc` | `DEBUG_MENU_MUSIC_ENTRY` rows included into `sTracks[]` |
| Portrait table | `src_custom/debug/debug_menu_portrait_table.inc` | `DEBUG_MENU_PORTRAIT_ENTRY` rows included into `sPortraits[]` |
| Sprite table | `src_custom/debug/debug_menu_sprite_table.inc` | `DEBUG_MENU_SPRITE_ENTRY` rows included into `sSprites[]` |
| Sprite load | `DebugMenuLoadSpriteIfChanged`, `DebugMenuApplySpriteOam` in `debug_menu_sprite.c` | `sub_804F054` + OAM each frame |
| Sprite cleanup | `DebugMenuClearSpriteObjStash` in `debug_menu_sprite.c` | Clears OBJ tile/palette stash on exit |
| Sprite IDs | `enum OverworldEntitySprite` in `include/overworld.h` | Source of truth for `SPRITE_*` constants |
| Portrait load | `DebugMenuLoadPortraitIfChanged`, `DebugMenuApplyPortraitOam` in `debug_menu_portrait.c` | `LoadPortraitGfx` + OAM each frame |
| Portrait cleanup | `DebugMenuClearPortraitObjStash` in `debug_menu_portrait.c` | Clears OBJ tile/palette stash on exit |
| Portrait IDs | `enum Portrait` in `include/overworld.h` | Source of truth for `PORTRAIT_*` constants |
| Portrait loader | `LoadPortraitGfx` in `src_custom/portrait_hooks.c` | Shared with dialogue `PORTRAIT()` |
| Text draw | `DebugMenuCopyLine` in `debug_menu.c` | Per-glyph layout into BG0 charblock (cbb1), used by viewers |
| Row palette | `DebugMenuSetLinePalette` in `debug_menu.c` | Per-row BG palette bank on `sbb19` (used by ante card viewer) |
| Tilemap setup | `DebugMenuSetupTextRows` in `debug_menu.c` | Maps 2×2 blocks on `sbb19` (viewer text columns) |
| Graphics load | `DebugMenuLoadGraphics` in `debug_menu.c` | Legacy viewer graphics into cbb1, text rows, cursor tiles |
| Field overlay | `overworld_debug_overlay_hooks.c` in `src_custom/debug/` | Player tile/pixel coordinate HUD |
| Public API | `include/debug_menu.h` | Declares `DebugMenuMain`, `DebugMenuClearPortraitObjStash` |
| Music IDs | `include/constants/music_ids.h` | Source of truth for `MUSIC_*` constants |

## TODO

- Port the longest viewer lists (music/portraits) onto the panel strip renderer so viewers share the panel presentation instead of reloading legacy sidebar graphics.
- Optional search or category grouping when the track or portrait lists grow further.
- Document or automate sync between `music_ids.h` comments and `debug_menu_music_table.inc`.
- Portrait viewer: expression toggle or cycle (today locked to `EXPRESSION_NEUTRAL`).
- Sprite viewer: direction or walk-frame toggle (today locked to down-facing idle frame 0).
- Reaction viewer: preview sprite picker and animation freeze/step (see [reaction-viewer.md](reaction-viewer.md) TODO).

## Limitations & Bugs

- The panel is centered and covers most of the screen (tiles 1–28 × 1–18); the overworld behind the list area is only visible through the glass blend.
- A borrowed BG palette bank (least-used by BG1–BG3 pixel references over the whole map; every bank is referenced somewhere on DM8 overworld screens, so a few background pixels in that slice may still recolour) and a borrowed cbb1 tile run (picked free of BG1–BG3 use at load, palette saved/restored on close) hold the panel art; if the free run is shorter than the panel's unique tiles, overflow cells reuse the first unique tile and can look blank. BG0 scroll is forced to (0,0) for the panel, so the legacy −8 px text shift does not apply to the root shell.
- Opening a viewer reloads the legacy sidebar graphics and returning reloads the panel; there may be a brief transition frame where the viewer’s exit redraw of the old root list is replaced by the panel burst.
- Viewer loops still use the legacy sidebar presentation and input (cursor OAM, yellow highlight, vanilla glyph text) — only the root shell is the glass panel.
- Track and portrait titles truncate to 15 visible characters after the row prefix marker.
- The music viewer does not stop the previous track explicitly before starting a new one; behavior depends on vanilla `PlayMusic` handling.
- Exiting the music viewer restores root menu BGM (`MUSIC_DECK_ADJUSTMENT_MENU`), not the track that was previewed.
- The portrait viewer always uses `EXPRESSION_NEUTRAL`; other expressions are not selectable.
- Custom portraits only appear if `portrait_hooks.c` can load them; table entries alone are not enough.
- Portrait preview shares OBJ tile/palette scratch with dialogue portraits (`cbb4 + 0x2000`, palette `0xC0..0xFF`); leaving the menu clears this stash.
- Sprite preview uses a separate OBJ stash (`cbb4 + 0x3400`, palette slot 13); leaving the menu clears this stash.
- Reaction preview uses OBJ stash `cbb4 + 0x4200` and shares entity OBJ palettes 0–11; the eye cursor must use OBJ palette slot 15 in the reaction viewer (see [reaction-viewer.md](reaction-viewer.md)).
- Debug menu is only reachable from the overworld field input hook today, not from main menu or duel.
