#include "runtime.h"
#include "constants/card_ids.h"
#include "constants/custom_fields_generated.h"
#include "constants/duel_fields.h"
#include "constants/monster_effects.h"
#include "constants/spell_effects.h"
#include "overworld.h"

/* Set by the Makefile from CARD_SET. */
#ifndef CARD_SET_DEFAULT
#define CARD_SET_DEFAULT CARD_SET_ALL
#endif

/* Must fit the EWRAM mirror allocated in asm/ram_map_ewram.s (gRuntimeConfigEwram, 0x60 bytes). */
typedef char runtime_config_fits_ewram[(sizeof(RuntimeConfig) <= 0x60) ? 1 : -1];

const RuntimeConfig gRuntimeConfigRom __attribute__((section(".runtime_config"))) = {
    .restore_life_points_after_duel = TRUE,
    .cap_life_points_after_duel = FALSE,
    .preserve_life_points_above_8000_after_duel = TRUE,
    .set_life_points_after_duel = 0,
    .return_home_after_defeat = TRUE,
    .offer_duel_retry_after_defeat = TRUE,
    .max_duelist_level_at_start = TRUE,
    .max_deck_capacity_at_start = TRUE,
    .max_deck_cards = 40,
    .max_money_at_start = FALSE,
    .disable_ban_list = TRUE,
    .skip_opening_sequence = TRUE,
    .enable_custom_opening_screens = FALSE,
    .enable_custom_title_screen = TRUE,
    .turn_off_visual_scanner = TRUE,
    .disable_element_system = FALSE,
    .duel_start_field = FIELD_NONE,
    .field_stat_change_percent = 30,
    .dynamic_card_shop_and_trunk_sorting = TRUE,
    .hide_unowned_trunk_cards = FALSE,
    .dynamic_card_shop_costs = TRUE,
    .faster_walking_speed = 2,
    .start_shop_with_one_copy_of_every_card = FALSE,
    .start_with_three_copies_of_every_card = TRUE,
    .randomize_card_costs_at_start = FALSE,
    .card_set = CARD_SET_DEFAULT,
    .enable_custom_decks = TRUE,
    .enable_multiple_decks = TRUE,
    .enable_custom_events = TRUE,
    .allow_ante_with_one_copy_of_card = TRUE,
    .allow_sell_one_copy_of_card = TRUE,
    .add_all_cards_in_deck_to_trunk = TRUE,
    .repeatable_opponent_capacity_reward = 5,
    .story_opponent_capacity_reward = 15,
    .alternate_win_reward_multiplier = 3,
    .discount_shop_costs_by_duelist_level = TRUE,
    .instant_win_with_start_button = TRUE,
    .enable_surrender_in_duel_b_menu = TRUE,
    .expand_graveyard = TRUE,
    .enable_removed_from_play_zone = TRUE,
    .enable_world_map_thought_bubbles = FALSE,
    .enable_debug_menu = TRUE,
    .enable_ante_card_viewer = TRUE,
    .enable_duelist_deck_viewer = TRUE,
    .enable_password_terminal_feedback = TRUE,
    .enable_shiny_zones = TRUE,
    .enable_casino_minigames = FALSE,
    .enable_big_card_art_palette_extension = FALSE, // Needs more work, currently corrupts card art and border
    .enable_new_card_colors = TRUE,
    .show_player_screen_pixel_coords = FALSE,
    .show_duel_life_points_on_board = TRUE,
    .show_duel_turn_counter_on_board = TRUE,
    .increase_bgm_tempo_when_lp_at_or_below = 0,
    .increase_bgm_tempo_speed_percent = 125,
    .show_duel_shop_card_drops = TRUE,
    .enable_opponent_hand_field_scroll = TRUE,
    .enable_summon_animations = TRUE,
    .move_cursor_to_hand_on_draw = FALSE,
    .expanded_card_hand = FALSE,
    .enable_smarter_ai = FALSE, // I have my doubts about how much "smarter" it actually is.
    .fast_ai = TRUE,
    .ignore_tribute_requirements = FALSE,
    .card_in_hand_1 = CARD_NONE,
    .card_in_hand_2 = CARD_NONE,
    .card_in_hand_3 = CARD_NONE,
    .card_in_hand_4 = CARD_NONE,
    .card_in_hand_5 = CARD_NONE,
    .opponent_deck_card_id = CARD_NONE,
    .player_deck_card_id = CARD_NONE,
    .player_extra_deck_card_id = CARD_NONE,
    .skip_to_duel = FALSE,
    .skip_to_duel_opponent_id = DUELIST_REBECCA_130,
    .enable_title_screen_video = TRUE,
    .enable_repeatable_duel_icon = TRUE,
    .enable_card_detail_navigation = TRUE,
    .enable_manifest_map_overrides = TRUE,
    .enable_extra_deck = TRUE,
    .card_description_font = CARD_DESC_FONT_EMERALD_NARROW,
    .enable_millennium_item_tracker = TRUE,
    .show_duel_voice_portraits = TRUE,
    .duel_voice_bgm_volume_percent = 70,
    .enable_shop_card_pack_view = TRUE,
    .skip_to_duel_layout = 0,
};
