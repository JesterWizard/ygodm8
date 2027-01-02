# Mods

The mods from `old-mods` (the former `master`) are being ported here one group at a time. On `old-mods`
they were injected with LynJump. Here they are edits to the C source, gated by
a switch.

```bash
make            # retail, byte-identical (ygodm8.gba)
make MODS=1     # mods on (ygodm8.gba, 32 MiB; overwrites the retail image)
```

## Writing a mod

- Add a `MOD_*` switch to `include/mods.h` (1 under `MODS`, 0 otherwise) and
  gate the change with it. `make compare` must stay green.
- Edit the vanilla source directly. Functions and tables may change size; the
  linker moves everything after them and fixes the references.
- New files go in `src/mods/`.
- A mod the player can turn off gets a row in `include/mod_settings.h` and
  `src/mods/mod_settings.c`, and its code asks `MOD_ON(NAME)` as well. The debug
  menu's Runtime Config lists every row.
- Never write a ROM address as a number. Use the symbol. Where retail
  codegen needs the number, also list it in
  `tools/decomp/shiftable/symbolize_literals.py`.

## Placement

The mods ROM is 32 MiB. `ldscript.ld` decides what goes where:

- The retail objects keep their order from `0x08000000`, and grow in place.
- `src/mods/` follows them.
- `src/mods/upper/` starts at `0x09000000`, or right after the lower half if
  that has grown past 16 MiB.

Move an object's line in `ldscript.ld` to place it somewhere else. The `0x09`
mirror of retail does not exist in a 32 MiB ROM; no data word relies on it.

## Packed data

`PACK_DATA` (on with `MODS`) repacks bulky data to free about 2.4 MiB of ROM.
`tools/mods/pack_rom_data.py` writes it at build time, and the code that reads
it is gated by `#ifdef PACK_DATA`.

| Data | Stored as |
|---|---|
| Overworld sprite sheets | Each distinct 8x8 tile and 32x32 frame once, with 18 frames listed per sheet. |
| Map collision | Each distinct 4x4 block once, with 30x20 block ids per map. |
| Low and high map tilemaps | LZ77, unpacked straight to VRAM. |

To edit a sprite, change its PNG as before. Collision maps and tilemaps are
still read from `baserom.gba`, so a mod that changes them has to change the
script's input. A new sprite sheet needs an `INCBIN` in `entities.c` and an
entry in `gOverworldEntitySprites`. `make MODS=1 PACK_DATA=0` builds without
packing (run `make MODS=1 clean` when switching).

## Checking that it still moves

```bash
python3 tools/decomp/shiftable/gap_test.py     # padding between every block
python3 tools/decomp/shiftable/pointer_audit.py  # sound data pointers
```

`gap_test.py` compares a padded mods build with an unpadded one, frame by frame,
under random input. It only covers what the input reaches: new games, menus,
dialogue and the overworld, but no duel unless the build starts one, and no
card shop, trade or link play. Sound pointers are checked structure by
structure by `pointer_audit.py`. Pointers in other data were typed by hand and
by value, so an untested screen can still hold a missed one: it shows up as
wrong graphics or text in a mods build and not in retail.

## Ported

| Switch | What it does | `old-mods` setting |
|---|---|---|
| `MOD_FASTER_WALKING` | Walking moves two steps per input. | `faster_walking_speed` |
| `MOD_SKIP_OPENING` | No intro cutscene or opening scene. | `skip_opening_sequence` |
| `MOD_SKIP_TO_DUEL` | Boot straight into a duel (opponent 2) from power on, when chosen in Runtime Config. Off by default. Its deck is all Magic Cylinders under `MOD_CUSTOM_CARDS`. | `skip_to_duel` |
| `MOD_SKIP_TO_DUEL_TITLE` | With Skip to Duel on, go to the main (title) screen after the duel instead of the overworld. Off by default. | new |
| `MOD_NO_BAN_LIST` | No forbidden or limited cards. | `disable_ban_list` |
| `MOD_KEEP_LP_ABOVE_8000` | LP over 8000 carries over; lower LP is restored. | `restore_life_points_after_duel`, `preserve_life_points_above_8000_after_duel` |
| `MOD_SELL_LAST_COPY` | The shop buys your only copy. | `allow_sell_one_copy_of_card` |
| `MOD_ANTE_LAST_COPY` | Your only copy can be the ante. | `allow_ante_with_one_copy_of_card` |
| `MOD_MAX_DUELIST_LEVEL` | New games start at duelist level 999. | `max_duelist_level_at_start` |
| `MOD_MAX_DECK_CAPACITY` | New games start at deck capacity 65000. | `max_deck_capacity_at_start` |
| `MOD_THREE_COPIES` | New games start with three of every card. | `start_with_three_copies_of_every_card` |
| `MOD_SHOP_LEVEL_DISCOUNT` | 5% off per 100 duelist levels, up to 50%. | `discount_shop_costs_by_duelist_level` |
| `MOD_BIGGER_WIN_REWARDS` | 5 or 15 capacity per win; triple capacity and money if the opponent has LP left. | `repeatable_opponent_capacity_reward`, `story_opponent_capacity_reward`, `alternate_win_reward_multiplier` |
| `MOD_START_TO_WIN` | START on the duel board wins the duel. | `instant_win_with_start_button` |
| `MOD_NO_VISUAL_SCANNER` | No effect scanner; the board scrolls instantly. Off by default (retail scanner on; the instant scroll flashes). | `turn_off_visual_scanner` |
| `MOD_CARD_ANIMATIONS` | [Animated card effects](../documentation/duel-card-animations.md). The player can turn them off in the debug menu or the duel B menu. | new |
| `MOD_DYNAMIC_SHOP_PRICES` | A card's shop price is 40 times its deck cost, scaled by stock as before. | `dynamic_card_shop_costs` |
| `MOD_SURRENDER` | Surrender in the duel B menu (not in link duels). With `MOD_CARD_ANIMATIONS`, R in that menu goes through the animation speeds and off. | `enable_surrender_in_duel_b_menu` |
| `MOD_DUEL_RETRY` | After a lost duel, "Retry duel?" replays it. Choosing No takes the ante as usual. | `offer_duel_retry_after_defeat` |
| `MOD_BOARD_HUD` | Both life points and the turn number on the duel board. | `show_duel_life_points_on_board`, `show_duel_turn_counter_on_board` |
| `MOD_DUEL_ICON` | A small icon over every NPC you can duel. | `enable_repeatable_duel_icon` |
| `MOD_PASSWORD_FEEDBACK` | "Password accepted." or "Password not found." popup; only an accepted password is charged. | `enable_password_terminal_feedback` |
| `MOD_CARD_DETAIL_NAV` | Left and right step through cards in the detail view opened from the trunk or deck. | `enable_card_detail_navigation` |
| `MOD_SHOP_DROP_TEXT` | After a win, a textbox lists the cards added to the shop. | `show_duel_shop_card_drops` |
| `MOD_OWNED_FIRST_SORT` | Every shop and trunk sort lists owned cards first. | `dynamic_card_shop_and_trunk_sorting` |
| `MOD_SHINY_ZONES` | One-time card pickups marked by a sparkle (three in the player's house). | `enable_shiny_zones` |
| `MOD_MILLENNIUM_TRACKER` | Seven Millennium Items on the status screen. The custom event scripts award them. | `enable_millennium_item_tracker` |
| `MOD_DECK_VIEWER` | START facing a duelist shows their deck. | `enable_duelist_deck_viewer` |
| `MOD_ANTE_VIEWER` | SELECT facing a duelist lists their ante cards, the good pool in gold. | `enable_ante_card_viewer` |
| `MOD_OPPONENT_HAND_SCROLL` | Up from the opponent's back row shows their hand (not in link duels). | `enable_opponent_hand_field_scroll` |
| `MOD_FAST_AI` | The opponent simulates fewer actions per decision: one destination zone, direct and face-down attacks scored without a simulation, at most 16 other simulations. | `fast_ai` |
| `MOD_VOICE_PORTRAITS` | The opponent's portrait shows with their turn-start line. | `show_duel_voice_portraits` |
| `MOD_NARROW_FONT` | Card descriptions use a narrower font, re-wrapped to fit more per page. | `card_description_font` |
| `MOD_SHOP_PACKS` | R in the buy shop swaps single cards for 16 packs; a pack gives five random cards from its list. Lists, names and prices are in `tools/mods/card_pack_manifest.json` (then run `tools/mods/build_card_packs.py`). | `enable_shop_card_pack_view` |
| `MOD_CUSTOM_TITLE` | A new title screen picture (`graphics/mods/title_screen.png`). | `enable_custom_title_screen` |
| `MOD_TITLE_VIDEO` | Five idle seconds on the title screen play the intro video; START skips it. The player and video are a 3.5 MB program in the upper half (`tools/mods/build_intro_video.py`). | `enable_title_screen_video` |
| `MOD_SUMMON_ANIMATIONS` | Summoning a signature monster from the hand (Blue-Eyes, Red-Eyes, Dark Magician, Jinzo, the god cards and a few more) slides its full art across the board. Not in link duels. Yubel's popup comes with custom cards. | `enable_summon_animations` |
| `MOD_EXPANDED_GRAVEYARD` | Each graveyard keeps up to 40 monsters instead of one, so taking the top card uncovers the next. In the duel B menu, SELECT lists yours and START the opponent's. | `expand_graveyard` |
| `MOD_CUSTOM_VOICES` | Many opponents speak a new line on their turn and some on an attack, with the line in the textbox. The music dips while they talk. Clips are in `tools/mods/voice_manifest.json`; `tools/mods/build_audio.py` turns the WAVs in `sound/mods/wav/` into the ROM data. | custom voices |
| `MOD_CUSTOM_MUSIC` | Extra tracks (`tools/mods/music_manifest.json`), heard from the debug menu. | custom music |
| `MOD_DEBUG_MENU` | R on the overworld, facing no one, opens the [glass-panel debug menu](../documentation/debug-menu.md): music, portrait, sprite, reaction, graphic and voice viewers, map teleport, scene viewer, match setter, cursor viewer, start a duel, AI both sides, rulesets, deck presets, timed duels, mechanics tutorials, card animations on or off, a switch for each mod (Runtime Config), save anywhere. A debug duel pays out like any other. | `enable_debug_menu` |
| `MOD_NO_TRIBUTES` | Summon any monster without tributes (not in link duels). Off until Runtime Config turns it on. | `ignore_tribute_requirements` |
| `MOD_HQ_MIXER` | [ipatix's sound mixer](../documentation/m4a-hq-mixer.md), run from IWRAM with its own buffer, for cleaner WAV playback. | HQ mixer |
| `MOD_RETURN_HOME` | Losing an overworld duel you would otherwise retry from the title screen sends you home instead. | `return_home_after_defeat` |
| `MOD_DECK_TO_TRUNK` | A new game also puts one copy of each starting deck card in the trunk. `old-mods` had the switch but no code for it. | `add_all_cards_in_deck_to_trunk` |
| `MOD_THOUGHT_BUBBLES` | L on the overworld shows a [thought bubble](../documentation/thought-bubbles.md) for the latest story event. | `enable_world_map_thought_bubbles` |
| `MOD_BOOT_SCREENS` | Our own [boot splashes](../documentation/opening-screens.md). | `enable_custom_opening_screens` |
| `MOD_PLAYER_PORTRAIT` | A [portrait](../documentation/custom-portraits.md) for the player in dialogue, used by the custom events. | custom portraits |
| `MOD_NEW_MAPS` | The [graveyard map](../documentation/custom-maps.md), north of the back alley. This also covers old-mods' manifest map overrides: the alley's north-end collision opening, its connection to the graveyard and the arrival spawn are the only non-identity entries, and they are built in here (`tools/mods/pack_rom_data.py`, `src/mods/new_maps.c`). | custom maps, `enable_manifest_map_overrides` |
| `MOD_MULTIPLE_DECKS` | [Three decks](../documentation/multiple-decks.md) in the start menu. | `enable_multiple_decks` |
| `MOD_CASINO` | [Blackjack and Concentration](../documentation/domino-boat-casino.md) with the dealer and patron on the Domino Boat. | `enable_casino_minigames` |
| `MOD_CAP_LIFE_POINTS` | No 8000 cap on life points after a duel (with Keep LP above 8000 off, over-8000 LP carries over instead of being capped). Off by default. The amount can also be fixed with the `MOD_SET_LIFE_POINTS_AFTER_DUEL` define in `include/mods.h`. | `cap_life_points_after_duel`, `set_life_points_after_duel` |
| `MOD_MAX_MONEY_AT_START` | New games start at max money. Off by default, for the next new game. | `max_money_at_start` |
| `MOD_HIDE_UNOWNED_TRUNK` | The trunk lists only cards owned in trunk or deck. Off by default. | `hide_unowned_trunk_cards` |
| `MOD_START_SHOP_ONE_COPY` | The shop starts with one copy of every card. Off by default, for the next new game. | `start_shop_with_one_copy_of_every_card` |
| `MOD_RANDOMIZE_CARD_COSTS` | Card costs are rolled (0–500) from a seed at new game, kept in the extra save, and drive the duelist-level gate, detail costs, shop prices and cost sorting. Off by default, for the next new game. | `randomize_card_costs_at_start` |
| `MOD_DISABLE_ELEMENT_SYSTEM` | Attribute advantage is always neutral, attribute icons and attribute-count effects see none. Off by default. | `disable_element_system` |
| `MOD_MOVE_CURSOR_TO_HAND_ON_DRAW` | After the draw phase the cursor snaps to the hand. Off by default. | `move_cursor_to_hand_on_draw` |
| `MOD_SHOW_PIXEL_COORDS` | The player's screen X/Y on the overworld, top-left. Off by default. | `show_player_screen_pixel_coords` |
| `MOD_BIG_CARD_ART_PALETTE_EXTENSION` | [112-colour big art](../documentation/big-card-art-palette-extension.md) in card detail (banks 0–6, frame palette at bank 7). No custom art exists yet, so nothing qualifies. Off by default. | `enable_big_card_art_palette_extension` |
| `MOD_EXPANDED_CARD_HAND` | Hands may hold up to ten cards mid-turn (side slots, packed to the front), discarded down to six at end of turn. Off by default. | `expanded_card_hand` |
| `MOD_CUSTOM_DECKS` | Tea in the card shop duels with her own retail deck, drops, capacity and domino range. Decks needing custom cards stay disabled. | `enable_custom_decks` |
| `MOD_CUSTOM_EVENTS` | The old-mods overworld event scripts (`events/scripts/`, compiled by `tools/vanilla_events.py` into `src/mods/event_replacements.inc`, resolved in `InitiateScript`). English only. | `enable_custom_events` |
| `MOD_CUSTOM_CARDS` | Compile-time gate for cards past the retail set (IDs from 801; retail build never sees them). First card: Magic Cylinder — when an opponent's monster declares an attack, negates the attack and inflicts damage equal to the attacker's ATK (God Cards excluded, as with the retail destroy traps). Obtainable by password `62231145` (and shop stock under `MOD_START_SHOP_ONE_COPY`), and in the skip-to-duel boot deck; not tradeable or linkable yet. Big and mini art both come from `graphics/mods/cards/magic_cylinder.png` (YGOProDeck API artwork), the mini via `tools/mods/build_mini_art.py`. | new |

Compile-time defines in `include/mods.h` port the numeric old-mods fields:
`MOD_SET_LIFE_POINTS_AFTER_DUEL` (0 = off), `MOD_DUEL_START_FIELD` (255 =
each duelist's own field), `MOD_FIELD_STAT_CHANGE_PERCENT` (30 = vanilla),
`MOD_BGM_TEMPO_THRESHOLD` (0 = off) and `MOD_BGM_TEMPO_PERCENT` (125).

`documentation/` and `.claude/` are copied from `old-mods` and describe it
except where a page says otherwise.

## Not ported yet

Sequenced in [mods-porting-plan.md](mods-porting-plan.md).

`enable_removed_from_play_zone` waits for the custom cards: no retail effect
banishes a card, so the zone would stay empty.

Everything else still on `old-mods` is custom-card territory: the card data
and effect bodies (Phases 1–2 of the plan), the mechanics they need (Extra
Deck, Synchro/XYZ, new card colours, custom field spells, the removed-from-play
zone), the 15 debug deck presets built on custom cards, and the ~680
screenshot boards that use custom cards (the 69 retail-only boards are ported
for `tools/emu_shot.py`). The smarter AI (`enable_smarter_ai`) is deliberately
not ported. The new-game mods apply only to a new save. The retail save data
is unchanged; `src/mods/extra_save.c` keeps some mod state after it, and
`src/mods/mod_settings.c` keeps the switches after that.
