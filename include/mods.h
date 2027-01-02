#ifndef GUARD_MODS_H
#define GUARD_MODS_H

/*
 * Every mod is gated here. `make MODS=1` defines MODS; without it every
 * switch is 0 and the ROM is byte-identical to retail. To leave one mod out of
 * a mods build, set its value to 0 below. See docs/mods.md.
 */
#ifdef MODS
#define MOD_FASTER_WALKING 1         /* walking speed in steps per input; 1 is retail */
#define MOD_SKIP_OPENING 1           /* no intro cutscene */
#define MOD_NO_BAN_LIST 1            /* no forbidden or limited cards */
#define MOD_KEEP_LP_ABOVE_8000 1     /* LP over 8000 carries over; under 8000 is restored */
#define MOD_SELL_LAST_COPY 1         /* the shop buys your only copy */
#define MOD_ANTE_LAST_COPY 1         /* your only copy can be the ante */
#define MOD_MAX_DUELIST_LEVEL        1 /* new games start at duelist level 999 */
#define MOD_MAX_DECK_CAPACITY        1 /* new games start at deck capacity 65000 */
#define MOD_THREE_COPIES             1 /* new games start with three of every card */
#define MOD_SHOP_LEVEL_DISCOUNT      1 /* 5% off per 100 duelist levels, up to 50% */
#define MOD_BIGGER_WIN_REWARDS       1 /* more capacity per win, triple for other wins */
#define MOD_START_TO_WIN             1 /* START on the duel board wins the duel */
#define MOD_NO_VISUAL_SCANNER        1 /* no effect scanner, instant board scroll */
#define MOD_CARD_ANIMATIONS          1 /* animated card effects, src/mods/card_anim*.c */
#define MOD_DYNAMIC_SHOP_PRICES      1 /* shop prices follow each card's deck cost */
#define MOD_SURRENDER                1 /* Surrender in the duel B menu */
#define MOD_DUEL_RETRY               1 /* a lost duel can be replayed at once */
#define MOD_BOARD_HUD                1 /* life points and turn number on the duel board */
#define MOD_DUEL_ICON                1 /* an icon over NPCs you can duel */
#define MOD_PASSWORD_FEEDBACK        1 /* password result popup; no charge for a wrong one */
#define MOD_CARD_DETAIL_NAV          1 /* left and right change card in the detail view */
#define MOD_SHOP_DROP_TEXT           1 /* lists what a win added to the card shop */
#define MOD_OWNED_FIRST_SORT         1 /* owned cards first in shop and trunk sorts */
#define MOD_SHINY_ZONES              1 /* one-time card pickups on the overworld */
#define MOD_MILLENNIUM_TRACKER       1 /* the seven Millennium Items on the status screen */
#define MOD_DECK_VIEWER              1 /* START facing a duelist shows their deck */
#define MOD_ANTE_VIEWER              1 /* SELECT facing a duelist shows their ante pools */
#define MOD_OPPONENT_HAND_SCROLL     1 /* scroll up to the opponent's hand in a duel */
#define MOD_FAST_AI                  1 /* the opponent thinks faster */
#define MOD_VOICE_PORTRAITS          1 /* the opponent's face beside their turn-start line */
#define MOD_NARROW_FONT              1 /* card descriptions in a narrower font */
#define MOD_SHOP_PACKS               1 /* R in the buy shop: card packs */
#define MOD_CUSTOM_TITLE             1 /* a new title screen picture */
#define MOD_TITLE_VIDEO              1 /* a video after 5 idle seconds on the title */
#define MOD_SUMMON_ANIMATIONS        1 /* full art when a signature monster is summoned */
#define MOD_EXPANDED_GRAVEYARD       1 /* graveyards keep every monster; SELECT/START in the duel B menu */
#define MOD_HQ_MIXER                 1 /* ipatix mixer, run from IWRAM */
#define MOD_CUSTOM_VOICES            1 /* opponents speak the old mods' duel clips */
#define MOD_CUSTOM_MUSIC             1 /* extra music tracks */
#define MOD_DEBUG_MENU               1 /* R on the overworld */
#define MOD_NO_TRIBUTES              1 /* summon without tributes; off until chosen in the debug menu */
#define MOD_RETURN_HOME              1 /* losing an overworld duel sends you home */
#define MOD_THOUGHT_BUBBLES          1 /* L on the overworld shows the player's thought */
#define MOD_BOOT_SCREENS             1 /* our own pictures in place of the boot splashes */
#define MOD_PLAYER_PORTRAIT          1 /* PORTRAIT_PLAYER for dialogue scripts */
#define MOD_MULTIPLE_DECKS           1 /* three decks in the start menu */
#define MOD_DECK_TO_TRUNK            1 /* new games also put the starting deck in the trunk */
#define MOD_CASINO                   1 /* blackjack and Concentration on the Domino Boat */
#define MOD_SKIP_TO_DUEL             1 /* boot straight into a duel, when chosen */
#define MOD_SKIP_TO_DUEL_TITLE       1 /* after that duel, go to the main screen */
#define MOD_CAP_LIFE_POINTS          1 /* no 8000 cap on LP after a duel */
#define MOD_MAX_MONEY_AT_START       1 /* new games start at max money */
#define MOD_HIDE_UNOWNED_TRUNK       1 /* trunk lists only owned cards */
#define MOD_START_SHOP_ONE_COPY      1 /* shop starts with one of every card */
#define MOD_RANDOMIZE_CARD_COSTS     1 /* card costs rolled at new game */
#define MOD_DISABLE_ELEMENT_SYSTEM   1 /* attribute advantage always neutral */
#define MOD_MOVE_CURSOR_TO_HAND_ON_DRAW 1 /* cursor to hand after the draw */
#define MOD_SHOW_PIXEL_COORDS        1 /* player screen X/Y on the overworld */
#define MOD_SET_LIFE_POINTS_AFTER_DUEL 0 /* nonzero: LP at new game and after duels */
#define MOD_DUEL_START_FIELD         255 /* FIELD_NONE: each duelist's own field */
#define MOD_FIELD_STAT_CHANGE_PERCENT 30 /* field ATK/DEF boost/penalty percent */
#define MOD_BGM_TEMPO_THRESHOLD      0 /* low-LP tempo boost at/below this LP; 0 off */
#define MOD_BGM_TEMPO_PERCENT        125 /* boosted tempo, percent */
#define MOD_BIG_CARD_ART_PALETTE_EXTENSION 1 /* 112-colour big art in card detail */
#define MOD_EXPANDED_CARD_HAND       1 /* hands may hold more than five cards */
#define MOD_CUSTOM_DECKS             1 /* Tea's card shop deck and rewards */
#define MOD_EMU_SHOT_CONFIG          1 /* ROM config the emu_shot wrapper patches */
#define MOD_CUSTOM_EVENTS            1 /* old-mods overworld event scripts */
#define MOD_CUSTOM_CARDS             1 /* cards past the retail set, src/mods/custom_cards.c */
#else
#define MOD_FASTER_WALKING 0
#define MOD_SKIP_OPENING 0
#define MOD_NO_BAN_LIST 0
#define MOD_KEEP_LP_ABOVE_8000 0
#define MOD_SELL_LAST_COPY 0
#define MOD_ANTE_LAST_COPY 0
#define MOD_MAX_DUELIST_LEVEL 0
#define MOD_MAX_DECK_CAPACITY 0
#define MOD_THREE_COPIES 0
#define MOD_SHOP_LEVEL_DISCOUNT 0
#define MOD_BIGGER_WIN_REWARDS 0
#define MOD_START_TO_WIN 0
#define MOD_NO_VISUAL_SCANNER 0
#define MOD_CARD_ANIMATIONS 0
#define MOD_DYNAMIC_SHOP_PRICES 0
#define MOD_SURRENDER 0
#define MOD_DUEL_RETRY 0
#define MOD_BOARD_HUD 0
#define MOD_DUEL_ICON 0
#define MOD_PASSWORD_FEEDBACK 0
#define MOD_CARD_DETAIL_NAV 0
#define MOD_SHOP_DROP_TEXT 0
#define MOD_OWNED_FIRST_SORT 0
#define MOD_SHINY_ZONES 0
#define MOD_MILLENNIUM_TRACKER 0
#define MOD_DECK_VIEWER 0
#define MOD_ANTE_VIEWER 0
#define MOD_OPPONENT_HAND_SCROLL 0
#define MOD_FAST_AI 0
#define MOD_VOICE_PORTRAITS 0
#define MOD_NARROW_FONT 0
#define MOD_SHOP_PACKS 0
#define MOD_CUSTOM_TITLE 0
#define MOD_TITLE_VIDEO 0
#define MOD_SUMMON_ANIMATIONS 0
#define MOD_EXPANDED_GRAVEYARD 0
#define MOD_HQ_MIXER 0
#define MOD_CUSTOM_VOICES 0
#define MOD_CUSTOM_MUSIC 0
#define MOD_DEBUG_MENU 0
#define MOD_NO_TRIBUTES 0
#define MOD_RETURN_HOME 0
#define MOD_DECK_TO_TRUNK 0
#define MOD_MULTIPLE_DECKS 0
#define MOD_CASINO 0
#define MOD_BOOT_SCREENS 0
#define MOD_PLAYER_PORTRAIT 0
#define MOD_THOUGHT_BUBBLES 0
#define MOD_SKIP_TO_DUEL 0
#define MOD_SKIP_TO_DUEL_TITLE 0
#define MOD_CAP_LIFE_POINTS 0
#define MOD_MAX_MONEY_AT_START 0
#define MOD_HIDE_UNOWNED_TRUNK 0
#define MOD_START_SHOP_ONE_COPY 0
#define MOD_RANDOMIZE_CARD_COSTS 0
#define MOD_DISABLE_ELEMENT_SYSTEM 0
#define MOD_MOVE_CURSOR_TO_HAND_ON_DRAW 0
#define MOD_SHOW_PIXEL_COORDS 0
#define MOD_SET_LIFE_POINTS_AFTER_DUEL 0
#define MOD_DUEL_START_FIELD 255
#define MOD_FIELD_STAT_CHANGE_PERCENT 30
#define MOD_BGM_TEMPO_THRESHOLD 0
#define MOD_BGM_TEMPO_PERCENT 125
#define MOD_BIG_CARD_ART_PALETTE_EXTENSION 0
#define MOD_EXPANDED_CARD_HAND 0
#define MOD_CUSTOM_DECKS 0
#define MOD_EMU_SHOT_CONFIG 0
#define MOD_CUSTOM_EVENTS 0
#define MOD_CUSTOM_CARDS 0
#endif

/* New maps are stored in the packed tables, so they need PACK_DATA. */
#if defined(MODS) && defined(PACK_DATA)
#define MOD_NEW_MAPS 1               /* the graveyard north of the back alley */
#else
#define MOD_NEW_MAPS 0
#endif

#define MOD_WALK_STEPS 2

/* Capacity for beating a repeatable (retail 1) or story (retail 3) opponent. */
#define MOD_REPEATABLE_CAPACITY_REWARD 5
#define MOD_STORY_CAPACITY_REWARD 15
/* Applied to capacity and money when the opponent still has LP left. */
#define MOD_ALTERNATE_WIN_MULTIPLIER 3

#endif
