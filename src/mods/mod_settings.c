/* The mods' in-game switches; see include/mod_settings.h. The duel ruleset and
 * the menu cursor are kept beside them. */
#include "global.h"
#include "mod_settings.h"
#include "debug_tools.h"

#ifdef MODS

/* Past both save copies and what extra_save.c adds to them. */
#define SETTINGS_ADDRESS 0x0E007F00
#define SETTINGS_MARK    0x5C

struct SavedSettings {
  u8 mark;
  u8 count;
  u8 ruleset;
  u8 menuCursor;
  u8 on[SETTING_COUNT];
};

int WriteBytesToSramVerified(u8 *, int, int);
extern void (*gSaveAccessFunc)(int, u8 *, int);

#define ROW(mod, label, desc) {label, desc, SETTING_##mod, MOD_##mod}

const struct ModSettingRow gModSettingRows[SETTING_COUNT] = {
  ROW(BOARD_HUD, "Board LP and Turn", "Life points and turn on the board"),
  ROW(DUEL_RETRY, "Duel Retry", "Offers a lost duel again"),
  ROW(SURRENDER, "Surrender", "In the duel B menu"),
  ROW(START_TO_WIN, "START Wins Duel", "START on the board wins at once"),
  ROW(NO_TRIBUTES, "No Tributes", "Summon anything without tributes"),
  ROW(RETURN_HOME, "Return Home", "A lost duel sends you home"),
  ROW(THOUGHT_BUBBLES, "Thought Bubbles", "L shows what you are thinking"),
  ROW(EXPANDED_GRAVEYARD, "Full Graveyards", "Graveyards keep every monster"),
  ROW(OPPONENT_HAND_SCROLL, "Opponent's Hand", "Scroll up to the opponent's hand"),
  ROW(NO_VISUAL_SCANNER, "No Scanner", "No effect scanner, faster scrolling"),
  ROW(FAST_AI, "Fast AI", "The opponent thinks faster"),
  ROW(SUMMON_ANIMATIONS, "Summon Animations", "Full art for signature monsters"),
  ROW(CUSTOM_VOICES, "Custom Voices", "New duel lines for opponents"),
  ROW(VOICE_PORTRAITS, "Voice Portraits", "A face beside the turn-start line"),
  ROW(BIGGER_WIN_REWARDS, "Bigger Rewards", "More capacity and money per win"),
  ROW(SHOP_DROP_TEXT, "Shop Drop List", "Lists what a win adds to the shop"),
  ROW(KEEP_LP_ABOVE_8000, "Keep High LP", "Keeps LP over 8000 after a duel"),
  ROW(NO_BAN_LIST, "No Ban List", "No forbidden or limited cards"),
  ROW(FASTER_WALKING, "Faster Walking", "Double walking speed"),
  ROW(DUEL_ICON, "Duel Icons", "Marks people you can duel"),
  ROW(SHINY_ZONES, "Shiny Zones", "Sparkling cards on the ground"),
  ROW(MULTIPLE_DECKS, "Three Decks", "Deck 1, 2 and 3 in the menu"),
  ROW(SKIP_TO_DUEL, "Skip to Duel", "Boot straight into a duel"),
  ROW(SKIP_TO_DUEL_TITLE, "Duel, Then Title", "After Skip to Duel, go to the main screen"),
  ROW(CAP_LIFE_POINTS, "No LP Cap", "No 8000 cap on life points after a duel"),
  ROW(MAX_MONEY_AT_START, "Max Money at Start", "For the next new game"),
  ROW(HIDE_UNOWNED_TRUNK, "Hide Unowned Cards", "Trunk lists only cards you own"),
  ROW(START_SHOP_ONE_COPY, "Full Shop at Start", "For the next new game"),
  ROW(RANDOMIZE_CARD_COSTS, "Random Card Costs", "For the next new game"),
  ROW(DISABLE_ELEMENT_SYSTEM, "No Element System", "Attribute advantage is always neutral"),
  ROW(MOVE_CURSOR_TO_HAND_ON_DRAW, "Cursor to Hand", "After the draw, cursor goes to your hand"),
  ROW(SHOW_PIXEL_COORDS, "Pixel Coords", "Show player screen X/Y on the overworld"),
  ROW(BIG_CARD_ART_PALETTE_EXTENSION, "Big Art Palettes", "112-colour big card art in card detail"),
  ROW(EXPANDED_CARD_HAND, "Expanded Hand", "Hands may exceed five cards; discard to six at turn end"),
  ROW(CUSTOM_DECKS, "Custom Decks", "Tea's card shop deck and rewards"),
  ROW(CUSTOM_EVENTS, "Custom Events", "Old-mods overworld event scripts (English)"),
  ROW(CASINO, "Casino", "Card games on the Domino Boat"),
  ROW(NEW_MAPS, "Graveyard Map", "North of the Maiden's Garden"),
  ROW(DECK_VIEWER, "Deck Viewer", "START facing a duelist"),
  ROW(ANTE_VIEWER, "Ante Viewer", "SELECT facing a duelist"),
  ROW(ANTE_LAST_COPY, "Ante Last Copy", "Lets your only copy be the ante"),
  ROW(MILLENNIUM_TRACKER, "Item Tracker", "Millennium Items on the status page"),
  ROW(CARD_DETAIL_NAV, "Card Detail Paging", "Left and right change the card"),
  ROW(NARROW_FONT, "Narrow Font", "Used for card descriptions"),
  ROW(OWNED_FIRST_SORT, "Owned Cards First", "In shop and trunk sorting"),
  ROW(DYNAMIC_SHOP_PRICES, "Prices by Cost", "Shop prices follow deck cost"),
  ROW(SHOP_LEVEL_DISCOUNT, "Level Discount", "Cheaper cards at higher levels"),
  ROW(SELL_LAST_COPY, "Sell Last Copy", "The shop buys your only copy"),
  ROW(SHOP_PACKS, "Shop Packs", "R in the shop shows card packs"),
  ROW(PASSWORD_FEEDBACK, "Password Popup", "Wrong passwords cost nothing"),
  ROW(BOOT_SCREENS, "Boot Screens", "New pictures at power on"),
  ROW(CUSTOM_TITLE, "Custom Title", "The new title screen picture"),
  ROW(TITLE_VIDEO, "Title Video", "Plays when the title is left idle"),
  ROW(SKIP_OPENING, "Skip Opening", "For the next new game"),
  ROW(MAX_DUELIST_LEVEL, "Max Level", "For the next new game"),
  ROW(MAX_DECK_CAPACITY, "Max Capacity", "For the next new game"),
  ROW(THREE_COPIES, "3 of Every Card", "For the next new game"),
  ROW(DECK_TO_TRUNK, "Deck in Trunk", "For the next new game"),
};

static void SetDefaults(void) {
  u32 i;

  for (i = 0; i < SETTING_COUNT; i++)
    gModSettings[i] = i != SETTING_NO_TRIBUTES
                      && i != SETTING_NO_VISUAL_SCANNER
                      && i != SETTING_SKIP_TO_DUEL
                      && i != SETTING_SKIP_TO_DUEL_TITLE
                      && i != SETTING_CAP_LIFE_POINTS
                      && i != SETTING_MAX_MONEY_AT_START
                      && i != SETTING_HIDE_UNOWNED_TRUNK
                      && i != SETTING_START_SHOP_ONE_COPY
                      && i != SETTING_RANDOMIZE_CARD_COSTS
                      && i != SETTING_DISABLE_ELEMENT_SYSTEM
                      && i != SETTING_MOVE_CURSOR_TO_HAND_ON_DRAW
                      && i != SETTING_SHOW_PIXEL_COORDS
                      && i != SETTING_BIG_CARD_ART_PALETTE_EXTENSION
                      && i != SETTING_EXPANDED_CARD_HAND;
}

void LoadModSettings(void) {
  struct SavedSettings saved;
  u32 i;

  SetDefaults();
  gRuleset = RULESET_DEFAULT;
  gMenuCursor = MENU_CURSOR_ORIGINAL;
  gSaveAccessFunc(SETTINGS_ADDRESS, (u8 *)&saved, sizeof(saved));
  if (saved.mark != SETTINGS_MARK)
    return;
  for (i = 0; i < SETTING_COUNT && i < saved.count; i++)
    gModSettings[i] = saved.on[i] != 0;
  if (saved.ruleset < RULESET_COUNT)
    gRuleset = saved.ruleset;
  if (saved.menuCursor < MENU_CURSOR_COUNT)
    gMenuCursor = saved.menuCursor;
}

void SaveModSettings(void) {
  struct SavedSettings saved;
  u32 i;

  saved.mark = SETTINGS_MARK;
  saved.count = SETTING_COUNT;
  saved.ruleset = gRuleset;
  saved.menuCursor = gMenuCursor;
  for (i = 0; i < SETTING_COUNT; i++)
    saved.on[i] = gModSettings[i];
  WriteBytesToSramVerified((u8 *)&saved, SETTINGS_ADDRESS, sizeof(saved));
}

void ResetModSettings(void) {
  SetDefaults();
  SaveModSettings();
}

#endif
