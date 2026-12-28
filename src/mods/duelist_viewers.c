#include "global.h"
#include "mods.h"
#include "card.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel.h"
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
#define ROWS         5
#define CHARS        16
#define TEXT_BLOCKS  (CHARS / 2)
#define TEXT_TILE    0x81
#define TEXT_PAL     15
#define GOLD_PAL     14
#define MINI_TILE    0x180
#define MINI_BYTES   0x1000
#define CURSOR_PAL   15
#define BG_ROWS      20

extern u8 gStartMenuBgTiles[];
extern u16 gStartMenuBgPalette[];
extern u16 gRomPalette_005[];
extern u16 gRomTileRows_003[][30];
extern u16 gRomTileRows_004[][30];
extern u16 gRomTileRows_005[][30];
extern u16 gRomTileRows_006[][30];
extern struct OamData gOamBuffer[];
extern u16 gPressedButtons;
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;

void StartMenuWindowsVBlank(void);
void CopyCharTilesToVRAMBuffer(void *, u16, u16);
void CopyMiniCardTiles(void *, u16);
void ClearGraphicsBuffers(void);
void LoadBgVRAM(void);
void LoadVRAM(void);
void LoadCharblock2(void);
void LoadCharblock3(void);
void LoadCharblock4(void);
void LoadObjVRAM(void);
void LoadPalettes(void);
void LoadBgOffsets(void);
void LoadOam(void);
void DisableDisplay(void);
void SetVBlankCallback(void (*)(void));
void WaitForVBlank(void);
void ShowCardDetailView(void);
void LZ77UnCompWram(const void *src, void *dest);

/* From the old mods' cursor_eye.png. */
static const u8 sCursorTiles[] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11,
  0x00, 0x00, 0x11, 0x22, 0x10, 0x11, 0x26, 0x77, 0x51, 0x27, 0x32, 0x62,
  0x21, 0x33, 0x56, 0x35, 0x14, 0x56, 0x11, 0x72, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00, 0x22, 0x11, 0x00, 0x00,
  0x33, 0x62, 0x11, 0x01, 0x26, 0x23, 0x72, 0x15, 0x53, 0x65, 0x33, 0x12,
  0x23, 0x11, 0x65, 0x41, 0x21, 0x33, 0x56, 0x35, 0x51, 0x27, 0x32, 0x62,
  0x14, 0x11, 0x25, 0x77, 0x40, 0x44, 0x11, 0x26, 0x00, 0x00, 0x44, 0x11,
  0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x53, 0x65, 0x33, 0x12, 0x26, 0x23, 0x72, 0x15, 0x33, 0x52, 0x11, 0x41,
  0x62, 0x11, 0x44, 0x04, 0x11, 0x44, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u16 sCursorPalette[] = {
  0x0000, 0x110C, 0x133E, 0x27BF, 0x08A7, 0x0DB1, 0x1278, 0x67BE,
};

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

static void FrameVBlank(void) {
  StartMenuWindowsVBlank();
  gBG2HOFS = 0xFFB0 + 28;
  gBG2VOFS = 0xFFD4;
  LoadBgOffsets();
  REG_WIN0H = 0x20D8;
}

static void LoadScreen(void) {
  u32 i;

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();
  LZ77UnCompWram(gStartMenuBgTiles, gBgVram.cbb0);
  for (i = 0; i < BG_ROWS; i++)
    CpuCopy16(gRomTileRows_003[i], gBgVram.sbb1E[i], 60);
  CpuCopy16(gRomPalette_005, gPaletteBuffer + TEXT_PAL * 16, 32);
  CpuCopy16(gRomPalette_005, gPaletteBuffer + GOLD_PAL * 16, 32);
  gPaletteBuffer[GOLD_PAL * 16 + 1] = 0x031F;

  /* The cursor is 16x16 in 2D-mapped OBJ memory. */
  CpuFill16(0, gBgVram.cbb4, 34 * 32);
  CpuCopy16(sCursorTiles, gBgVram.cbb4, 64);
  CpuCopy16(sCursorTiles + 64, gBgVram.cbb4 + 32 * 32, 64);
  for (i = 0; i < BG_ROWS; i++) {
    CpuCopy16(gRomTileRows_004[i], gBgVram.sbb1F[i], 60);
    CpuCopy16(gRomTileRows_005[i], gBgVram.sbb1D[i], 60);
    CpuCopy16(gRomTileRows_006[i], gBgVram.sbb1C[i], 60);
  }
  CpuCopy16(gStartMenuBgPalette, gPaletteBuffer, 32);
  CpuCopy16(sCursorPalette, gPaletteBuffer + 256, sizeof(sCursorPalette));
}

static u16 ReadGlyph(const u8 **text) {
  const u8 *c = *text;

  if (*c == 0 || *c == '$')
    return gCharWidthTable[0][1] << 8 | gCharWidthTable[0][0];
  if (*c <= 127) {
    *text = c + 1;
    return gCharWidthTable[*c - ' '][1] << 8 | gCharWidthTable[*c - ' '][0];
  }
  *text = c + 2;
  return c[1] << 8 | c[0];
}

static void DrawRows(const struct AnteList *list, u32 top) {
  u32 row, i;

  for (row = 0; row < ROWS; row++) {
    u8 *dest = (u8 *)gBgVram.sbb18 + (TEXT_TILE + row * TEXT_BLOCKS * 4) * 32;
    const u8 *name = (const u8 *)"";
    u32 palette = TEXT_PAL;

    if (top + row < list->count) {
      SetCardInfo(list->cards[top + row]);
      name = GetCurrentLanguageString(gCardInfo.name);
      if (list->good[top + row])
        palette = GOLD_PAL;
    }
    for (i = 0; i < CHARS; i++)
      CopyCharTilesToVRAMBuffer(dest + (i / 2 * 4 + (i & 1)) * 32, ReadGlyph(&name), 0x901);
    for (i = 0; i < TEXT_BLOCKS; i++) {
      u32 tile = TEXT_TILE + row * TEXT_BLOCKS * 4 + i * 4;
      u16 entry = (palette << 12) | tile;

      gBgVram.sbb1F[row * 2][i * 2] = entry;
      gBgVram.sbb1F[row * 2][i * 2 + 1] = entry + 1;
      gBgVram.sbb1F[row * 2 + 1][i * 2] = entry + 2;
      gBgVram.sbb1F[row * 2 + 1][i * 2 + 1] = entry + 3;
    }
  }
  LoadCharblock3();
  CpuCopy32(gBgVram.sbb1F, (void *)BG_SCREEN_ADDR(31), BG_ROWS * 64);
}

static void LoadMiniCard(u16 cardId) {
  CpuFill16(0, gBgVram.cbb4 + MINI_TILE * 32, MINI_BYTES);
  CopyMiniCardTiles(gBgVram.cbb4 + MINI_TILE * 32, cardId);
  CopyMiniCardPalette(gPaletteBuffer + 256);
  CpuCopy16(sCursorPalette, gPaletteBuffer + 256 + CURSOR_PAL * 16, sizeof(sCursorPalette));
  LoadObjVRAM();
  LoadPalettes();
}

static void PlaceSprites(u32 row) {
  u32 *oam = (u32 *)gOamBuffer;

  oam[0] = ((row << 4) + 40) | ((u32)(0x4040 - 28) << 16);
  oam[1] = 0x800 | (CURSOR_PAL << 12);
  /* 8bpp 32x32 mini card at (180, 64) */
  oam[2] = 0x2000 | 64 | (180 << 16) | 0x80000000;
  oam[3] = MINI_TILE | 0x800;
}

static void OpenScreen(const struct AnteList *list, u32 cursor, u32 top) {
  LoadScreen();
  SetVBlankCallback(FrameVBlank);
  LoadBgVRAM();
  LoadCharblock2();
  LoadCharblock3();
  LoadPalettes();
  CpuCopy32(gBgVram.sbb1D, (void *)0x0600E800, BG_ROWS * 64);
  LoadCharblock4();
  WaitForVBlank();
  DrawRows(list, top);
  LoadMiniCard(list->cards[cursor]);
  gPressedButtons = ~REG_KEYINPUT;
  gNewButtons = 0;
  gRepeatedOrNewButtons = 0;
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
      if (++cursor >= top + ROWS)
        top = cursor - (ROWS - 1);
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
  while (gPressedButtons & B_BUTTON)
    WaitForVBlank();
  HideOamSprite(gOamBuffer + 1);
  LoadOam();
  DisableDisplay();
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
