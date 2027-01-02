#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "debug_menu.h"
#include "debug_tools.h"
#include "ui_mods.h"

/*
 * Mod state kept beside each save copy, in SRAM past the retail data, which
 * ends at 0x787 and 0x4767.
 */
#define FIRST_EXTRA   0x0E000790
#define SECOND_EXTRA  0x0E004770

#if MOD_EXTRA_SAVE

/* The card animation setting follows the two arrays: this mark and then the
 * setting, so that an older save without one keeps the default. */
#define SETTING_OFFSET (sizeof(gShinyZoneFlags) + sizeof(gMillenniumItemsOwned))
#define SETTING_MARK   0xA5
#define SPOT_OFFSET    (SETTING_OFFSET + 2)
/* The timed duels won and the deck that a preset replaced, after a mark. */
#define TOOLS_OFFSET   (SPOT_OFFSET + sizeof(gSavedSpot))
#define TOOLS_MARK     0xA7
/* The decks not in use, after a mark and the number of the one in use. */
#define DECKS_OFFSET   (TOOLS_OFFSET + 1 + sizeof(gTimedDuelsDone) + sizeof(gDeckBackup))
#define DECKS_MARK     0xD3
/* The randomized card cost seed, after a mark. */
#define COSTS_OFFSET   (DECKS_OFFSET + 2 + sizeof(gModDecks))
#define COSTS_MARK     0xC5
/* The one-time custom-card trunk seed, after a mark and a done byte. */
#define SEED_OFFSET    (COSTS_OFFSET + 5)
#define SEED_MARK      0x5F

extern u8 gCardAnimSpeed;
#if MOD_RANDOMIZE_CARD_COSTS
extern u32 gRandomizedCardCostSeed;
void GenerateRandomizedCardCosts(u32 seed);
#endif

int WriteBytesToSramVerified(u8 *, int, int);
extern void (*gSaveAccessFunc)(int, u8 *, int);

#if MOD_DEBUG_MENU
static void ResetTools(void) {
  CpuFill16(0, &gDeckBackup, sizeof(gDeckBackup));
  CpuFill16(0, gTimedDuelsDone, sizeof(gTimedDuelsDone));
}

static void SaveTools(int address) {
  u8 mark = TOOLS_MARK;

  WriteBytesToSramVerified(&mark, address, 1);
  WriteBytesToSramVerified(gTimedDuelsDone, address + 1, sizeof(gTimedDuelsDone));
  WriteBytesToSramVerified((u8 *)&gDeckBackup, address + 1 + sizeof(gTimedDuelsDone),
                           sizeof(gDeckBackup));
}

static void LoadTools(int address) {
  u8 mark;

  gSaveAccessFunc(address, &mark, 1);
  if (mark != TOOLS_MARK) { /* a save from before them */
    ResetTools();
    return;
  }
  gSaveAccessFunc(address + 1, gTimedDuelsDone, sizeof(gTimedDuelsDone));
  gSaveAccessFunc(address + 1 + sizeof(gTimedDuelsDone), (u8 *)&gDeckBackup, sizeof(gDeckBackup));
}
#endif

#if MOD_MULTIPLE_DECKS
static void SaveDecks(int address) {
  u8 head[2];

  head[0] = DECKS_MARK;
  head[1] = gModActiveDeck;
  WriteBytesToSramVerified(head, address, sizeof(head));
  WriteBytesToSramVerified((u8 *)gModDecks, address + sizeof(head), sizeof(gModDecks));
}

static void LoadDecks(int address) {
  u8 head[2];

  gSaveAccessFunc(address, head, sizeof(head));
  if (head[0] != DECKS_MARK || head[1] >= MOD_DECK_COUNT) { /* a save from before them */
    ResetPlayerDecks();
    return;
  }
  gModActiveDeck = head[1];
  gSaveAccessFunc(address + sizeof(head), (u8 *)gModDecks, sizeof(gModDecks));
}
#endif

void ResetModSaveData(void) {
#if MOD_RANDOMIZE_CARD_COSTS
  gRandomizedCardCostSeed = 0;
#endif
#if MOD_MULTIPLE_DECKS
  ResetPlayerDecks();
#endif
  CpuFill16(0, gShinyZoneFlags, sizeof(gShinyZoneFlags));
  CpuFill16(0, gMillenniumItemsOwned, sizeof(gMillenniumItemsOwned));
#if MOD_DEBUG_MENU
  ForgetSavedSpot();
  ResetTools();
  gRuleset = RULESET_DEFAULT;
  gMenuCursor = MENU_CURSOR_ORIGINAL;
  SaveModSettings(); /* a new game wiped the SRAM */
#endif
}

void SaveModData(u32 copy) {
  int address = copy == 0 ? FIRST_EXTRA : SECOND_EXTRA;
  u8 setting[2];

  WriteBytesToSramVerified(gShinyZoneFlags, address, sizeof(gShinyZoneFlags));
  WriteBytesToSramVerified(gMillenniumItemsOwned, address + sizeof(gShinyZoneFlags),
                           sizeof(gMillenniumItemsOwned));
  setting[0] = SETTING_MARK;
  setting[1] = gCardAnimSpeed;
  WriteBytesToSramVerified(setting, address + SETTING_OFFSET, sizeof(setting));
#if MOD_DEBUG_MENU
  WriteBytesToSramVerified((u8 *)&gSavedSpot, address + SPOT_OFFSET, sizeof(gSavedSpot));
  SaveTools(address + TOOLS_OFFSET);
#endif
#if MOD_MULTIPLE_DECKS
  SaveDecks(address + DECKS_OFFSET);
#endif
#if MOD_RANDOMIZE_CARD_COSTS
  {
    u8 head = COSTS_MARK;
    WriteBytesToSramVerified(&head, address + COSTS_OFFSET, 1);
    WriteBytesToSramVerified((u8 *)&gRandomizedCardCostSeed, address + COSTS_OFFSET + 1, 4);
  }
#endif
}

void LoadModData(u32 copy) {
  int address = copy == 0 ? FIRST_EXTRA : SECOND_EXTRA;
  u8 setting[2];

  gSaveAccessFunc(address, gShinyZoneFlags, sizeof(gShinyZoneFlags));
  gSaveAccessFunc(address + sizeof(gShinyZoneFlags), gMillenniumItemsOwned,
                  sizeof(gMillenniumItemsOwned));
  gSaveAccessFunc(address + SETTING_OFFSET, setting, sizeof(setting));
  if (setting[0] == SETTING_MARK)
    gCardAnimSpeed = setting[1];
#if MOD_DEBUG_MENU
  gSaveAccessFunc(address + SPOT_OFFSET, (u8 *)&gSavedSpot, sizeof(gSavedSpot));
  LoadTools(address + TOOLS_OFFSET);
#endif
#if MOD_MULTIPLE_DECKS
  LoadDecks(address + DECKS_OFFSET);
#endif
#if MOD_RANDOMIZE_CARD_COSTS
  {
    u8 head;
    gSaveAccessFunc(address + COSTS_OFFSET, &head, 1);
    if (head == COSTS_MARK) {
      gSaveAccessFunc(address + COSTS_OFFSET + 1, (u8 *)&gRandomizedCardCostSeed, 4);
      GenerateRandomizedCardCosts(gRandomizedCardCostSeed);
    }
  }
#endif
}

#if MOD_CUSTOM_CARDS
/* Give the first custom card to a save that predates it, once: existing
   saves never went through InitTrunkCards, so without this the card would
   only exist on a new game. Seeded in both save copies' extra areas. */
void CustomCards_SeedTrunk(void) {
  u8 head[2];
  int c;

  for (c = 0; c < 2; c++) {
    int address = (c == 0 ? FIRST_EXTRA : SECOND_EXTRA) + SEED_OFFSET;
    gSaveAccessFunc(address, head, sizeof(head));
    if (head[0] == SEED_MARK && head[1] == 1)
      return;
  }
  if (gTrunkCardQty[MAGIC_CYLINDER] == 0)
    gTrunkCardQty[MAGIC_CYLINDER] = 1;
  head[0] = SEED_MARK;
  head[1] = 1;
  for (c = 0; c < 2; c++) {
    int address = (c == 0 ? FIRST_EXTRA : SECOND_EXTRA) + SEED_OFFSET;
    WriteBytesToSramVerified(head, address, sizeof(head));
  }
}
#endif

#endif
