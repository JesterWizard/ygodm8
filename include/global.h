#ifndef GUARD_GLOBAL_H
#define GUARD_GLOBAL_H

#define CONST_DATA

#include "gba/types.h"
#include "gba/io_reg.h"
#include "gba/macro.h"
#include "gba/defines.h"
#include "gba/syscall.h"
#include "gba/m4a_internal.h"


#include "cutscene.h"
#include "world_map.h"
#include "start_menu.h"
#include "naming_screen.h"
#include "card.h"
#include "digit.h"
#include "compression.h"
#include "deck_menu.h"
#include "text.h"
#include "duel_textbox.h"
#include "duel_main.h"

#include "duel.h"

#include "game_menu.h"
#include "duel_status.h"
#include "ante.h"
#include "password_terminal.h"
#include "god_card.h"
#include "return_monster.h"
#include "print_card.h"
#include "copyright_screens.h"
#include "money.h"
#include "permanent_effect.h"
#include "turn_effect.h"
#include "card_shop.h"
#include "tribute.h"
#include "gfx_reg_buffers.h"
#include "monster_effect.h"
#include "life_points.h"
#include "spell_effect.h"
#include "overworld.h"
#include "mini_card.h"

#include "FINAL_effect.h"
#include "player.h"

#include "constants/card_ids.h"
#include "constants/card_counts.h"
#include "constants/music_ids.h"
#include "constants/duel_text_ids.h"

extern unsigned char UNK12[];
extern unsigned char UNK2C5[];
extern unsigned char gVramBuffer[];

enum Language
{
    ENGLISH,
    FRENCH,
    GERMAN,
    ITALIAN,
    SPANISH,
    NUM_LANGUAGES
};

extern u8 gLanguage;

void FadeOutMusic (unsigned);
void StopSongByNumber (unsigned);
void AddCardQtyToTrunk (unsigned, unsigned);
void RemoveCardQtyFromTrunk (unsigned, unsigned);
extern const u8 *gCharWidthTable[];
void RemoveCardFromTrunkOrDeck(unsigned);
extern u8 gDigitBufferA[];
extern u8 gDigitBufferB[];
extern u8 gDigitMergedBuffer[];
extern u8 gDigitBufferU64[];
void HuffUnComp (const void *src, void*);

//TODO: use this enum for gOamBuffer index too (in UpdateBoardCursorOam)?
enum CursorCorner {
  BOARD_CURSOR_TOP_LEFT,
  BOARD_CURSOR_TOP_RIGHT,
  BOARD_CURSOR_BOTTOM_LEFT,
  BOARD_CURSOR_BOTTOM_RIGHT
};

enum {
  TRUNK_CURSOR_DETAILS,
  TRUNK_CURSOR_MOVE_TO_DECK,
  TRUNK_CURSOR_MOVE_TO_TRUNK,
  TRUNK_CURSOR_CUSTOM_START,
  TRUNK_CURSOR_MAX = 7  /* 3 vanilla + up to 5 custom */
};

enum {
  DUEL_TRUNK_CURSOR_DETAILS,
  DUEL_TRUNK_CURSOR_ANTE,
  DUEL_TRUNK_CURSOR_EXIT
};

enum {
  DUEL_TRUNK_ANTE_NO,
  DUEL_TRUNK_ANTE_YES
};

// the same numbers are used for trunk, deck, and card shop sorting
enum {
  CARD_SORT_NUMBER,
  CARD_SORT_NAME,
  CARD_SORT_ATTACK,
  CARD_SORT_DEFENSE,
  CARD_SORT_TYPE,
  CARD_SORT_SUMMON, //TODO: attribute?
  CARD_SORT_QTY,
  CARD_SORT_COST,
  CARD_SORT_STARS,
  CARD_SORT_EFFECT,
  CARD_SORT_EXIT
};

#define TRUNK_CARD_LIMIT 250
#define DECK_SIZE 40
#define EXTRA_DECK_SIZE 15
//^TODO: change to MAX_DECK_SIZE, DECK_MAX_SIZE, or _COUNT? (or MIN? in vanilla it has to be exactly 40)

struct TrunkMenu
{
    s16 currentPos; //current card position in trunk?
    u8 sortMode;
    u8 displayMode;    //show: nothing, atk/def, attribute(summon), cost,
    u8 cursorState;
    u8 filler5[7];
    u16 cards[NUM_CARDS]; // must not grow past ldscript gTotalCardQty (0x02021460)
};

extern struct TrunkMenu gTrunkMenu;

struct CardSortContext
{
    u16* cards;
    u32 reservedWord;
    u16 cardCount;
    u8 sortMode;
};

// used to determine behaviour reaching end of list?
// trunk wraps around, deck just stops further scrolling
struct UnkStruct_2021AB4
{
    u16 currentPos;
    u16 lastValidIndex;
};

extern struct CardSortContext gCardSortContext;
extern struct UnkStruct_2021AB4 gTrunkMenuSnapshot;
extern unsigned char gTrunkCardQty[];
extern unsigned char gTotalCardQty[];
extern unsigned char gShopCardQty[];
extern unsigned char gShopTempCardQty[]; // local shop card qty list while shopping
extern unsigned char gPlayerTempCardQty[]; // local player card qty list while shopping
extern unsigned char gCustomTrunkCardQty[];
extern unsigned char gCustomShopCardQty[];
extern unsigned char gCustomPlayerTempCardQty[];
extern unsigned char gCustomTotalCardQty[];
extern u16 gTrunkMenuCustomCards[];
extern u16 gTrunkMenuSortCards[];
extern u16 gPlayerDeck1ExtraDeck[EXTRA_DECK_SIZE];
extern u16 gPlayerDeck2ExtraDeck[EXTRA_DECK_SIZE];
extern u16 gPlayerDeck3ExtraDeck[EXTRA_DECK_SIZE];
unsigned char GetTotalCardQtyForCard(unsigned short cardId);
void SetTotalCardQtyForCard(unsigned short cardId, unsigned char qty);
unsigned char GetShopCardQty(unsigned short cardId);
void SetShopCardQty(unsigned short cardId, unsigned char qty);
unsigned char GetShopTempCardQty(unsigned short cardId);
void SetShopTempCardQty(unsigned short cardId, unsigned char qty);
unsigned char GetPlayerTempCardQty(unsigned short cardId);
void SetPlayerTempCardQty(unsigned short cardId, unsigned char qty);
extern unsigned char gCustomShopTempCardQty[];
extern unsigned char gCustomTrunkCardQtyFlashPrimary[];
extern unsigned char gCustomShopCardQtyFlashPrimary[];
extern unsigned char gCustomPlayerTempCardQtyFlashPrimary[];
extern unsigned char gCustomTrunkCardQtyFlashBackup[];
extern unsigned char gCustomShopCardQtyFlashBackup[];
extern unsigned char gCustomPlayerTempCardQtyFlashBackup[];
extern unsigned short sRandomizedCardCosts[];
extern unsigned char sStoredCostSeedRecord[];
extern unsigned char gSaveFlashPrimaryBase[];
extern unsigned char gCostSeedFlashPrimary;
extern unsigned char gCostSeedFlashBackup;
extern unsigned char gSaveSlotPrimary[];
extern unsigned char gSaveSlotBackup[];
extern unsigned short gCardSortKeyTable[][801];
extern const unsigned short gCardAtks[];
extern const unsigned short gCardDefs[];
int GetNumRequiredTributes (unsigned short);

void ClearCbb0Buffer (void);
void ClearCbb1Buffer (void);
void ClearCbb3Buffer (void);
void CopyCardGfxForAttackScreen (u8);

extern const unsigned char gFieldArenaTileset[];
extern const unsigned char gFieldForestTileset[];
extern const unsigned char gFieldWastelandTileset[];
extern const unsigned char gFieldMountainTileset[];
extern const unsigned char gFieldSogenTileset[];
extern const unsigned char gFieldUmiTileset[];
extern const unsigned char gFieldYamiTileset[];

extern const unsigned short gFieldArenaTilemapRows[][31];
extern const unsigned short gFieldForestTilemapRows[][31];
extern const unsigned short gFieldWastelandTilemapRows[][31];
extern const unsigned short gFieldMountainTilemapRows[][31];
extern const unsigned short gFieldSogenTilemapRows[][31];
extern const unsigned short gFieldUmiTilemapRows[][31];
extern const unsigned short gFieldYamiTilemapRows[][31];

extern const unsigned short gFieldArenaBoardPalette[];
extern const unsigned short gFieldForestBoardPalette[];
extern const unsigned short gFieldWastelandBoardPalette[];
extern const unsigned short gFieldMountainBoardPalette[];
extern const unsigned short gFieldSogenBoardPalette[];
extern const unsigned short gFieldUmiBoardPalette[];
extern const unsigned short gFieldYamiBoardPalette[];



#define asm_comment(x) asm volatile("@ -- " x " -- ")
#define asm_unified(x) asm(".syntax unified\n" x "\n.syntax divided")
#define NAKED __attribute__((naked))

#define TRUE 1
#define FALSE 0

#define ARRAY_COUNT(array) (size_t)(sizeof(array) / sizeof((array)[0]))
#define NUM_BUTTONS 10

#define NEW_A_BUTTON A_BUTTON     
#define NEW_B_BUTTON B_BUTTON     
#define NEW_SELECT_BUTTON SELECT_BUTTON
#define NEW_START_BUTTON START_BUTTON 
#define NEW_DPAD_RIGHT DPAD_RIGHT   
#define NEW_DPAD_LEFT DPAD_LEFT    
#define NEW_DPAD_UP DPAD_UP      
#define NEW_DPAD_DOWN DPAD_DOWN    
#define NEW_R_BUTTON R_BUTTON     
#define NEW_L_BUTTON L_BUTTON  

#define REPEAT_A_BUTTON A_BUTTON     
#define REPEAT_B_BUTTON B_BUTTON     
#define REPEAT_SELECT_BUTTON SELECT_BUTTON
#define REPEAT_START_BUTTON START_BUTTON 
#define REPEAT_DPAD_RIGHT DPAD_RIGHT   
#define REPEAT_DPAD_LEFT DPAD_LEFT    
#define REPEAT_DPAD_UP DPAD_UP      
#define REPEAT_DPAD_DOWN DPAD_DOWN    
#define REPEAT_R_BUTTON R_BUTTON     
#define REPEAT_L_BUTTON L_BUTTON     

//TODO: "Init" can be ambiguous: Initialize vs Initiate

/*NOTES:
Card details:
CopyCardBorder - Draw card border;  08938384 - 0x214; 089361F8 - 0x2000
CopyCardArtDataToBuffers - Draw card art (and description?)
CopyAttributeIcon - Draw card type
CopyTypeIcon - Draw card attribute
CopyStarIcons - Draw card stars
CopyAtkDigits - Draw card atk
CopyDefDigits - Draw card def
CopyCardName - Draw card name
PrintCard - Call all functions above


overworld sprite palettes: 0x82AD06C
overworld sprite palette banks: 0x82AD20C u8 gPalBanks[];


each row is composed of 4 tiles == 0x80 bytes
player front: (each row is 0x200 bytes apart)
152E4C -first row
15304C -second row
15324C -third row
15344C -fourth row
*/

#endif // GUARD_GLOBAL_H
