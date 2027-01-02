#ifndef GUARD_UI_MODS_H
#define GUARD_UI_MODS_H

/* MOD_DUEL_ICON */
void DrawDuelIcons(void);

/* MOD_PASSWORD_FEEDBACK */
void ShowPasswordResult(bool8 accepted);

/* MOD_CUSTOM_CARDS: seed the first custom card into an existing save's
   trunk, once (extra_save.c). */
void CustomCards_SeedTrunk(void);

/* MOD_CARD_DETAIL_NAV: the list the card detail view was opened from. */
#define CARD_NAV_NONE 0
#define CARD_NAV_DECK 1
#define CARD_NAV_TRUNK 2

extern u8 gCardDetailNav;

bool8 StepCardDetailNav(void);

/* MOD_SHOP_DROP_TEXT: cards the last win added to the shop. */
extern u16 gShopDrops[3];

void AddRecordedCardDrop(u32 slot, u16 cardId);
void DisplayShopDropText(void);

/* MOD_OWNED_FIRST_SORT */
void SortOwnedCardsFirst(void);

/* MOD_SHINY_ZONES */
extern u8 gShinyZoneFlags[16];
extern u8 gShinySparkleTimer;

bool8 TryShinyZone(u8 x, u8 y);
void DrawShinySparkles(void);

/* MOD_MILLENNIUM_TRACKER: puzzle, ring, key, scale, rod, eye, necklace. */
#define MILLENNIUM_ITEM_COUNT 7

extern u8 gMillenniumItemsOwned[8];

void SetMillenniumItemOwned(u8 item, u8 owned);
void DrawMillenniumTracker(void);

/* MOD_DECK_VIEWER and MOD_ANTE_VIEWER: FALSE if no duelist is faced. */
bool8 TryDeckViewer(void);
bool8 TryAnteViewer(void);

/* MOD_OPPONENT_HAND_SCROLL: a cursor row above the opponent's back row. */
#define OPPONENT_HAND_ROW  5
#define OPPONENT_HAND_VOFS 16

struct DuelCard;

struct DuelCard *OpponentHandCard(u32 column);
struct DuelCard *CardAtCursor(u32 row, u32 column);
void DrawOpponentHand(void);
void ScrollForOpponentHand(u32 from, u32 to);

/* src/mods/return_home.c */
struct Script;
void StartDuelScriptReturningHome(struct Script *script);
/* src/trunk.c */
void AddStarterDeckToTrunk(void);

/* src/mods/thought_bubbles.c */
bool8 ThoughtBubbleInput(void);
void DrawThoughtBubble(void);

/* src/mods/boot_screens.c, player_portrait.c */
void ShowBootScreens(void);
void LoadPlayerPortrait(void);

/* MOD_SKIP_TO_DUEL: src/mods/skip_to_duel.c. TRUE (and never returns
   in practice) when it took the boot into a duel. */
bool8 TrySkipToDuel(void);

/* src/mods/new_maps.c */
bool8 TryNewMapExit(u16 slot);
void SetUpNewMapEntry(void);
void SetMapIdAndState(u16 id, u16 state, u16 connection);

/* src/mods/player_decks.c */
#define MOD_DECK_COUNT 3
extern u16 gModDecks[MOD_DECK_COUNT][40];
extern u8 gModActiveDeck;
void SelectPlayerDeck(u32 deck);
extern const u8 gModDeckNames[MOD_DECK_COUNT][7];
void ResetPlayerDecks(void);

/* State that mods keep in SRAM; copy is 0 or 1. */
#define MOD_EXTRA_SAVE \
  (MOD_SHINY_ZONES || MOD_MILLENNIUM_TRACKER || MOD_CARD_ANIMATIONS || MOD_DEBUG_MENU \
   || MOD_MULTIPLE_DECKS || MOD_RANDOMIZE_CARD_COSTS)
void ResetModSaveData(void);
void SaveModData(u32 copy);
void LoadModData(u32 copy);

/* MOD_SHOW_PIXEL_COORDS: src/mods/pixel_coords.c */
#if MOD_SHOW_PIXEL_COORDS
void UpdatePixelCoordsOverlay(void);
#endif

/* MOD_BIG_CARD_ART_PALETTE_EXTENSION: src/mods/big_card_art.c */
#if MOD_BIG_CARD_ART_PALETTE_EXTENSION
unsigned char CardUsesExtendedBigCardPalette(unsigned short cardId);
void ApplyCardDetailPaletteExtension(void);
#endif

/* MOD_BGM_TEMPO_THRESHOLD != 0: src/mods/duel_bgm_tempo.c */
#if MOD_BGM_TEMPO_THRESHOLD != 0
void UpdateDuelBgmTempoForLifePoints(void);
#endif

/* MOD_VOICE_PORTRAITS: top left, until the board is next redrawn. */
void ShowVoicePortrait(void); /* the opponent's */
void ShowDuelPortrait(u8 portrait);

#endif
