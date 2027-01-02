#ifndef GUARD_MOD_SETTINGS_H
#define GUARD_MOD_SETTINGS_H

#include "gba/types.h"
#include "mods.h"

/*
 * The mods that can be switched in game (debug menu, System > Runtime Config).
 * Each has the name of its MOD_ switch. Add new ones at the end: the choices
 * are kept in SRAM in this order.
 */
enum ModSetting {
  SETTING_FASTER_WALKING,
  SETTING_SKIP_OPENING,
  SETTING_NO_BAN_LIST,
  SETTING_KEEP_LP_ABOVE_8000,
  SETTING_SELL_LAST_COPY,
  SETTING_ANTE_LAST_COPY,
  SETTING_MAX_DUELIST_LEVEL,
  SETTING_MAX_DECK_CAPACITY,
  SETTING_THREE_COPIES,
  SETTING_SHOP_LEVEL_DISCOUNT,
  SETTING_BIGGER_WIN_REWARDS,
  SETTING_START_TO_WIN,
  SETTING_NO_VISUAL_SCANNER,
  SETTING_DYNAMIC_SHOP_PRICES,
  SETTING_SURRENDER,
  SETTING_DUEL_RETRY,
  SETTING_BOARD_HUD,
  SETTING_DUEL_ICON,
  SETTING_PASSWORD_FEEDBACK,
  SETTING_CARD_DETAIL_NAV,
  SETTING_SHOP_DROP_TEXT,
  SETTING_OWNED_FIRST_SORT,
  SETTING_SHINY_ZONES,
  SETTING_MILLENNIUM_TRACKER,
  SETTING_DECK_VIEWER,
  SETTING_ANTE_VIEWER,
  SETTING_OPPONENT_HAND_SCROLL,
  SETTING_FAST_AI,
  SETTING_VOICE_PORTRAITS,
  SETTING_NARROW_FONT,
  SETTING_SHOP_PACKS,
  SETTING_CUSTOM_TITLE,
  SETTING_TITLE_VIDEO,
  SETTING_SUMMON_ANIMATIONS,
  SETTING_EXPANDED_GRAVEYARD,
  SETTING_CUSTOM_VOICES,
  SETTING_NO_TRIBUTES,
  SETTING_RETURN_HOME,
  SETTING_DECK_TO_TRUNK,
  SETTING_THOUGHT_BUBBLES,
  SETTING_BOOT_SCREENS,
  SETTING_NEW_MAPS,
  SETTING_MULTIPLE_DECKS,
  SETTING_CASINO,
  SETTING_SKIP_TO_DUEL,
  SETTING_COUNT
};

extern u8 gModSettings[SETTING_COUNT];

/* Built in and switched on. Always 0 in the retail build. */
#define MOD_ON(mod) (MOD_##mod && gModSettings[SETTING_##mod])

/* Reads the saved choices at power on; a mod without one gets its default. */
void LoadModSettings(void);
void SaveModSettings(void);
void ResetModSettings(void);

struct ModSettingRow {
  const char *label;
  const char *desc;
  u8 setting;
  u8 built;
};

extern const struct ModSettingRow gModSettingRows[SETTING_COUNT];

#endif
