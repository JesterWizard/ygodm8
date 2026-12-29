#include "global.h"
#include "mods.h"
#include "card.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "list_screen.h"
#include "mini_card.h"
#include "overworld.h"
#include "text.h"
#include "ui_mods.h"

#if MOD_DECK_VIEWER || MOD_ANTE_VIEWER

u32 CheckFlag(u32);
s8 GetObjectIdInFrontOfPlayer(u8 x, u8 y, u8 playerDirection);
extern struct Duelist *gDuelistTable[];

/* The DUEL command's duelist, or -1. */
static s32 DuelistInScript(const struct Script *script) {
  const u8 *text;
  u32 i;

  if (script == NULL || script->start == NULL)
    return -1;
  text = script->start;
  /* A story duelist's script branches on a flag first. */
  if (text[0] == '#' && text[1] == '7') {
    if (CheckFlag(text[2]))
      return -1;
    if (script->scriptFlagClear != NULL && script->scriptFlagClear->start != NULL)
      text = script->scriptFlagClear->start;
  }
  for (i = 0; i < 511 && text[i] != ']'; i++)
    if (text[i] == '@' && text[i + 1] == '0')
      return text[i + 2];
  return -1;
}

static struct Duelist *FacedDuelist(void) {
  static const s8 sStepX[] = {0, -1, 0, 1};
  static const s8 sStepY[] = {1, 0, -1, 0};
  const struct Object *player = &gOverworld.objects[0];
  u8 x = player->x + sStepX[player->direction];
  u8 y = player->y + sStepY[player->direction];
  s32 object = GetObjectIdInFrontOfPlayer(x, y, player->direction);
  s32 duelist;

  if (object == -1 || gOverworld.objects[object].scriptR == gOverworld.objects[object].scriptA)
    return NULL;
  duelist = DuelistInScript(gOverworld.objects[object].scriptR);
  if (duelist < 0)
    return NULL;
  return gDuelistTable[duelist];
}

#if MOD_DECK_VIEWER

void DeckMenuMainReadOnly(void);
void InitDeckData(void);
void InitTrunkData(void);
void ClearGraphicsBuffers(void);
void LoadVRAM(void);
void LoadOam(void);
void LoadPalettes(void);
void DisableDisplay(void);

bool8 TryDeckViewer(void) {
  struct Duelist *duelist = FacedDuelist();
  u8 saved[sizeof(gDeckMenu)];
  u32 i;

  if (duelist == NULL || duelist->deck == NULL)
    return FALSE;

  /* The screen works on gDeckMenu, so the player's deck is set aside. */
  for (i = 0; i < sizeof(gDeckMenu); i++)
    saved[i] = ((u8 *)&gDeckMenu)[i];
  for (i = 0; i < 40; i++)
    gDeckMenu.cards[i] = duelist->deck[i];
  InitDeckData();

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  InitTrunkData();
  PlayMusic(SFX_SELECT);
  DisableDisplay();
  DeckMenuMainReadOnly();
  DisableDisplay();

  for (i = 0; i < sizeof(gDeckMenu); i++)
    ((u8 *)&gDeckMenu)[i] = saved[i];
  InitDeckData();
  return TRUE;
}

#endif

#if MOD_ANTE_VIEWER

/*
 * The ante list: the start menu's background with five rows of names, gold for
 * the good pool and white for the other, and the selected card beside them.
 */
#define MAX_CARDS    128
#define MINI_TILE    0x180
#define MINI_BYTES   0x1000

extern struct OamData gOamBuffer[];
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;

void CopyMiniCardTiles(void *, u16);
void ClearGraphicsBuffers(void);
void LoadVRAM(void);
void LoadObjVRAM(void);
void LoadPalettes(void);
void LoadOam(void);
void DisableDisplay(void);
void WaitForVBlank(void);
void ShowCardDetailView(void);

struct AnteList {
  u16 cards[MAX_CARDS];
  u8 good[MAX_CARDS];
  u32 count;
};

static void AddDrops(struct AnteList *list, const struct CardDrop *drop, bool8 good) {
  u32 i;

  if (drop == NULL)
    return;
  for (; drop->card != CARD_NONE; drop++) {
    for (i = 0; i < list->count; i++)
      if (list->cards[i] == drop->card)
        break;
    if (i == list->count && list->count < MAX_CARDS) {
      list->cards[i] = drop->card;
      list->good[i] = good;
      list->count++;
    }
  }
}

static void LoadMiniCard(u16 cardId) {
  CpuFill16(0, gBgVram.cbb4 + MINI_TILE * 32, MINI_BYTES);
  CopyMiniCardTiles(gBgVram.cbb4 + MINI_TILE * 32, cardId);
  CopyMiniCardPalette(gPaletteBuffer + 256);
  LoadListCursorPalette();
  LoadObjVRAM();
  LoadPalettes();
}

static void DrawRows(const struct AnteList *list, u32 top) {
  const u8 *names[LIST_ROWS];
  u32 gold = 0;
  u32 row;

  for (row = 0; row < LIST_ROWS; row++) {
    names[row] = NULL;
    if (top + row < list->count) {
      SetCardInfo(list->cards[top + row]);
      names[row] = GetCurrentLanguageString(gCardInfo.name);
      if (list->good[top + row])
        gold |= 1 << row;
    }
  }
  DrawListRows(names, gold);
}

static void PlaceSprites(u32 row) {
  u32 *oam = (u32 *)gOamBuffer;

  PlaceListCursor(row);
  /* 8bpp 32x32 mini card at (180, 64) */
  oam[2] = 0x2000 | 64 | (180 << 16) | 0x80000000;
  oam[3] = MINI_TILE | 0x800;
}

static void OpenScreen(const struct AnteList *list, u32 cursor, u32 top) {
  OpenListScreen();
  DrawRows(list, top);
  LoadMiniCard(list->cards[cursor]);
}

static void RunAnteList(const struct AnteList *list) {
  u32 cursor = 0;
  u32 top = 0;

  OpenScreen(list, cursor, top);
  while (1) {
    bool32 moved = FALSE;

    if (gNewButtons & B_BUTTON)
      break;
    if (gRepeatedOrNewButtons & DPAD_UP && cursor != 0) {
      if (--cursor < top)
        top = cursor;
      moved = TRUE;
    }
    if (gRepeatedOrNewButtons & DPAD_DOWN && cursor + 1 < list->count) {
      if (++cursor >= top + LIST_ROWS)
        top = cursor - (LIST_ROWS - 1);
      moved = TRUE;
    }
    if (moved) {
      PlayMusic(SFX_MOVE_CURSOR);
      DrawRows(list, top);
      LoadMiniCard(list->cards[cursor]);
    }
    if (gNewButtons & A_BUTTON) {
      PlayMusic(SFX_SELECT);
      SetCardInfo(list->cards[cursor]);
      ShowCardDetailView();
      OpenScreen(list, cursor, top);
    }
    PlaceSprites(cursor - top);
    LoadOam();
    WaitForVBlank();
  }

  PlayMusic(SFX_CANCEL);
  CloseListScreen(B_BUTTON);
}

bool8 TryAnteViewer(void) {
  struct Duelist *duelist = FacedDuelist();
  struct AnteList list;

  if (duelist == NULL)
    return FALSE;
  list.count = 0;
  AddDrops(&list, duelist->goodDrops, TRUE);
  AddDrops(&list, duelist->badDrops, FALSE);
  if (list.count == 0)
    return FALSE;
  PlayMusic(SFX_SELECT);
  RunAnteList(&list);
  return TRUE;
}

#endif
#endif
