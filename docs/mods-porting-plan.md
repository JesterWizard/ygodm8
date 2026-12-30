# Porting plan — the rest of `old-mods`

Everything not yet on `mods` (see "Not ported yet" in [mods.md](mods.md)),
sequenced by dependency. On `old-mods` the mods were LynJump hooks in
`src_custom/` plus generators in `tools/`; here each piece becomes an edit to
the vanilla C source gated by a `MOD_*` switch in `include/mods.h`, with new
code in `src/mods/` (see "Writing a mod" in [mods.md](mods.md)).

Hard rules for every phase: `make compare` stays green (retail off by
default), `make MODS=1` builds, and the shift checks pass
(`tools/decomp/shiftable/gap_test.py`, `pointer_audit.py`). No numeric ROM
addresses; RAM goes through `asm/ram_map*.s`.

Ported since this was written: the HQ mixer, return home after defeat, the
starting deck in the trunk, thought bubbles, boot screens, the player portrait,
the graveyard map, three decks and the casino. See [mods.md](mods.md).

## Phase 0 — Foundations, no behaviour change

1. **Manifests in, inert.** Bring over the data sources as references under
   `tools/mods/`: `card_data_manifest.json` (2,088 cards: 801 retail +
   1,287 custom from ID 801), `card_release_dates.json`,
   `custom_card_keep_list.json`, `effect_scripts_manifest.json` (+ notes),
   `duelist_deck_manifest.json`, `custom_map_manifest.json`. Add a validator
   that cross-checks them against the retail tables in this tree. Nothing
   reads them yet.
2. **RAM/save budget.** Custom quantity arrays are sized by
   `NUM_CUSTOM_CARDS` and their SRAM mirrors were padded to only 200 cards on
   `old-mods` — 1,287 cards means the stride must grow from the start, which
   breaks old-mods saves (acceptable: this branch has its own versioned
   layout in `src/mods/extra_save.c`). Reserve space for multiple decks and
   the removed-from-play list in the same audit (`documentation/
   custom-card-memory.md`, `iwram-free-space.md`).
3. **Test harness.** Port the headless screenshot runner (`tools/emu_shot`,
   `documentation/screenshot-harness.md`: boot straight into a duel, run a
   key script, dump PNGs) and the manifest/host tests from `old-mods:tests/`
   that Phase 1+ needs. This is the verification tool for every duel phase.

## Phase 1 — Custom card data, no effects yet

Cards exist as data and can be owned/shopped/viewed; playing one that needs
an effect is Phase 2.

1. **Generated tables under a gate.** Add `MOD_CUSTOM_CARDS`; under it,
   extend `gCardData` (stats, costs, passwords, descriptions) from ID 801 to
   2,088. The retail build must not see the extra rows.
2. **Art pipeline.** Import `src_custom/assets/cards/` (2,579 files) to
   `graphics/mods/cards/`: 512×512 sources → 80×80 big art, derived 24×24
   minis. Re-run the palette validation old-mods left as a TODO
   (`TODO.txt`: mini/big art palette indexes exceeding the allotment).
3. **Card sets.** `retail` / `launch` / `all` (release-date cutoff in
   `card_release_dates.json`): a card outside the set is blank in the trunk,
   shop, drops and password terminal; tokens always count. Expose as a
   Runtime Config row (appended in `mod_settings.h` order) plus the debug
   menu Card Set entry (`documentation/card-sets.md`).
4. **Collection wiring.** Trunk/shop lists, shop-list buffer sized from
   `NUM_CUSTOM_CARDS`, password terminal, and the new-game mods already
   ported (`MOD_THREE_COPIES`, owned-first sort, pack lists) extended to the
   custom count.

## Phase 2 — Duel engine: helpers, dispatch, then effect bodies

The translation layer: every `*_hooks.c` LynJump replacement becomes a
direct, gated edit of the vanilla function. Work in this order:

1. **`duel_helpers` API** — `Duel_ChangeLp`, draw, destroy, special summon,
   stat overlays (`src_custom/duel_helpers.c` on old-mods). Every effect body
   calls these; nothing ports cleanly without them.
2. **Dispatch** — extend the monster/spell/trap effect tables past the
   retail range; permanent/continuous, turn (standby/end), battle/flip,
   hand/GY ignition, and passive hooks (`src_custom/effect_system/`, ~55
   files: once-per-turn, negation immunity, …).
3. **Effect bodies in waves**, simplest surface first: plain spells/traps
   (draw/burn/stat) → activated monster effects → permanents → battle/damage-
   step effects last (timing-sensitive). Prefer the already-converted
   data-driven scripts (`effect_scripts_manifest.json`) over the legacy
   one-file-per-card handlers where they exist (`documentation/
   effect-data-system.md`: freeze opcode churn before more JSON authoring).
   Track the ~874 known "partial" ceilings (`PARTIAL_EFFECTS.md`) as porting
   debt per wave — fix the shared engine piece or carry the ceiling
   explicitly, don't silently stub.
4. **Minimal AI for new effects** as each wave lands (the AI must be able to
   play and respond to the cards), deferring the smarter-AI layer to Phase 6.

Sizes: `activated_effects/` 336 files, `spell_effects/` 163, `trap_effects/`
86, `permanent_effects/` 86, `battle_effects/` 28, plus ~120 loose hooks.

## Phase 3 — Mechanics the custom cards need

- **Removed-from-play zone** (`MOD_REMOVED_FROM_PLAY`, was on by default):
  40-card FIFO per duelist fed by the banish paths from Phase 2 step 1,
  L/R viewer in the B menu falling back to vanilla when off
  (`documentation/removed-from-play.md`). Unblocks the banish-counting cards
  and is the named blocker in `mods.md`.
- **Extra Deck + new summon types.** Extra deck storage (15 cards) first,
  then Synchro (tuner flag in generated data, level-sum materials, 5th
  monster-menu action), then XYZ on the same chassis (`synchro_duel.c`,
  `xyz_duel.c`). Fusion recipes extend with custom materials.
  `documentation/synchro-summoning.md`.
- **New card colors** (Synchro/XYZ/Pendulum/Link frames) once the types
  exist in Phase 1 data. The big-art palette extension is separate and was
  corrupting art on old-mods — schedule last or drop.
- **Custom field spells** (`field_spell_table.inc` framework: BG2 art
  248×304, stat table, revert to `FIELD_ARENA`): Legendary Ocean, Skyscraper,
  Sanctuary in the Sky, Seal of Orichalcos assets are already in the tree.
- **Expanded hand** (>6 mid-turn, discard to 6 at end) — small, but touches
  AI sim save/restore, so after the graveyard work already ported.
- Yubel's summon-animation popup, once her card/effect exists (Phase 2).

## Phase 4 — Save & deck systems (parallel track with Phase 2)

Independent of effects; do the save-layout reservation in Phase 0, the rest
whenever:

- **Multiple decks** (`MOD_MULTIPLE_DECKS`, on by default): Deck 2/3 in
  `extra_save.c` past the retail arrays, Deck 1 mirrored into the vanilla
  blob, start-menu rows (`documentation/multiple-decks.md`).
- **Custom decks** (`enable_custom_decks`): character decks (Tea, …) and
  opponent lists from `duelist_deck_manifest.json` — opponent decks using
  custom cards wait for Phase 1.
- Quick wins: `return_home_after_defeat` (was on),
  `add_all_cards_in_deck_to_trunk` (was on).

## Phase 5 — Overworld content

- **Custom events** (`MOD_CUSTOM_EVENTS`, on by default): port
  `events/scripts/map_*_state_*.c` (247 files) map by map, gated. Scripts
  that award Millennium Items (tracker UI already ported), run the casino or
  show custom portraits come after those systems.
- **Custom portraits** (player 64×64 OBJ art) and world-map thought bubbles
  (default off on old-mods).
- **Custom maps** (`MOD_CUSTOM_MAPS`): manifest graphic/collision overrides
  first, brand-new maps second. Note `PACK_DATA` still reads collision/
  tilemaps from `baserom.gba` (`mods.md` "Packed data") — the pack script's
  input must change for overridden maps to pack correctly.
- **Opening screens**: custom boot splashes (title screen already ported).
- **Casino minigames** (Domino Pier blackjack + concentration, `SPECIAL`
  36/37, map-25 NPC dialogue): money stakes work standalone; ante-card
  prizes want Phase 1 (`documentation/domino-boat-casino.md`).

## Phase 6 — AI layer and debug completion

- **Smarter AI** (`ai_decision/` modifier pipeline: variance picker, LP mood,
  duel memory, targeting): a gated edit at vanilla action selection. It was
  default-off on old-mods and its author doubted it — port it default-off as
  a Runtime Config row, after Phase 2/3 so the sim covers the new effects.
- **Debug leftovers**: the 15 custom-card deck presets and the screenshot
  test boards (`debug_menu_screenshot_layouts.c`) — both built on the
  Phase 0 harness. Replace old-mods' `skip_to_duel`/`card_in_hand_*` config
  rigging with debug-menu equivalents rather than porting the fields.

## Phase 7 — Dormant toggles (any time, no dependencies)

Port as individual `MOD_*` switches, default off, only if wanted — all were
off (or vanilla-valued) on old-mods: `cap_life_points_after_duel`,
`set_life_points_after_duel`, `max_money_at_start`,
`hide_unowned_trunk_cards`, `start_shop_with_one_copy_of_every_card`,
`randomize_card_costs_at_start`, `disable_element_system`,
`duel_start_field`/`field_stat_change_percent`, `move_cursor_to_hand_on_draw`,
`show_player_screen_pixel_coords`, low-LP BGM tempo boost.

## Dependency sketch

```
0 foundations ──► 1 card data ──► 2 dispatch+effects ──► 3 mechanics ──► 6 AI/debug
                      │                │                    │
                      └────► 4 decks/save (parallel)        ├─► 5 events/maps/casino
Phase 7 toggles: independent, any time
```

Cross-cutting risks: ROM size (1,287 cards of big art — watch the 32 MiB
budget and `src/mods/upper/` placement; `PACK_DATA` frees ~2.4 MiB), save
layout versioning from Phase 0, partial-effect ceilings imported from
old-mods, and palette-index overflow in converted art.
