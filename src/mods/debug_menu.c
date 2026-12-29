/* R on the overworld, facing no one: a cut-down port of the old mods' debug menu. */
#include "global.h"
#include "mods.h"
#include "card_anim.h"
#include "constants/music_ids.h"
#include "debug_menu.h"
#include "duel.h"
#include "gfx_reg_buffers.h"
#include "list_screen.h"
#include "mods_audio.h"
#include "overworld.h"
#include "text.h"

#if MOD_DEBUG_MENU

#define PORTRAIT_BYTES      0x1000
#define PORTRAIT_X          164
/* Characters of a name that fit beside a portrait. */
#define PORTRAIT_CHARS      15
#define PICTURE_OAM_SLOT    1

struct Entry {
  u16 id;
  const char *name;
};

#include "debug_menu_tables.inc"

extern u8 **gPortraitTileTable[];
extern u16 **gPortraitPaletteTable[];
extern u8 gSharedMem[];
extern struct OamData gOamBuffer[];
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;

s8 GetObjectIdInFrontOfPlayer(u8 x, u8 y, u8 playerDirection);
void RunScriptGfxEffect(struct ScriptCtx *script, unsigned char effect);
void OverworldLoadGraphics(void);
void DuelMain(void);
void LZ77UnCompWram(const void *src, void *dest);

enum { PAGE_ROOT, PAGE_DUEL, PAGE_WARP, PAGE_MUSIC, PAGE_VOICES, PAGE_PORTRAITS, PAGE_ART, PAGE_COUNT };

/* The pages in order, then the settings. */
static const char *const sRoot[] = {
  "Duel", "Warp", "Music", "Voices", "Portraits", "Full art",
#if MOD_CARD_ANIMATIONS
  "Card animations: On",
#endif
};
#define ROOT_CARD_ANIMATIONS (PAGE_COUNT - 1)

static u32 PageCount(u32 page) {
  switch (page) {
  case PAGE_DUEL:
    return ARRAY_COUNT(sDuelists);
  case PAGE_WARP:
    return ARRAY_COUNT(sMaps);
  case PAGE_MUSIC:
    return ARRAY_COUNT(sMusic) + ModMusicCount();
  case PAGE_VOICES:
    return ModVoiceCount();
  case PAGE_PORTRAITS:
    return ARRAY_COUNT(sPortraits);
  case PAGE_ART:
    return ARRAY_COUNT(sArt);
  default:
    return ARRAY_COUNT(sRoot);
  }
}

static const char *PageName(u32 page, u32 index) {
  switch (page) {
  case PAGE_DUEL:
    return sDuelists[index].name;
  case PAGE_WARP:
    return sMaps[index].name;
  case PAGE_MUSIC:
    if (index < ARRAY_COUNT(sMusic))
      return sMusic[index].name;
    return ModMusicTitle(index - ARRAY_COUNT(sMusic));
  case PAGE_VOICES:
    return ModVoiceTitle(index);
  case PAGE_PORTRAITS:
    return sPortraits[index].name;
  case PAGE_ART:
    return sArt[index].name;
  default:
#if MOD_CARD_ANIMATIONS
    if (index == ROOT_CARD_ANIMATIONS && !CardAnim_Enabled())
      return "Card animations: Off";
#endif
    return sRoot[index];
  }
}

static void DrawPage(u32 page, u32 top) {
  const u8 *names[LIST_ROWS];
  u32 row;

  for (row = 0; row < LIST_ROWS; row++)
    names[row] = top + row < PageCount(page) ? (const u8 *)PageName(page, top + row) : NULL;
  DrawListRows(names, 0, page == PAGE_PORTRAITS ? PORTRAIT_CHARS : LIST_CHARS);
}

static void LoadPortrait(u32 portrait) {
  u32 row;

  LZ77UnCompWram(gPortraitTileTable[portrait][0], gSharedMem);
  for (row = 0; row < 8; row++)
    CpuCopy16(gSharedMem + row * (PORTRAIT_BYTES / 8),
              gBgVram.cbb4 + LIST_PICTURE_OFFSET + row * 0x400, PORTRAIT_BYTES / 8);
  CpuCopy16(*gPortraitPaletteTable[portrait], gPaletteBuffer + 256 + 0xC0, 128);
  ListPictureChanged();
}

static void PlacePortrait(void) {
  struct OamData *oam = &gOamBuffer[PICTURE_OAM_SLOT];

  HideOamSprite(oam);
  oam->affineMode = ST_OAM_AFFINE_OFF;
  oam->bpp = 1;
  oam->shape = ST_OAM_SQUARE;
  oam->size = 3; /* 64x64 */
  oam->tileNum = LIST_PICTURE_OFFSET / 32;
  oam->x = PORTRAIT_X;
  oam->y = 48;
  oam->paletteNum = 12;
}

static void ShowPreview(u32 page, u32 cursor) {
  if (page == PAGE_PORTRAITS)
    LoadPortrait(sPortraits[cursor].id);
}

static void Open(u32 page, u32 cursor, u32 top) {
  OpenListScreen();
  DrawPage(page, top);
  ShowPreview(page, cursor);
}

static void ShowArt(u32 effect) {
  struct ScriptCtx script;

  CloseListScreen(A_BUTTON);
  CpuFill16(0, &script, sizeof(script));
  OverworldLoadGraphics();
  RunScriptGfxEffect(&script, effect);
}

/* What A does. Returns TRUE if the menu's screen has to be drawn again. */
static bool8 Choose(u32 page, u32 index) {
  switch (page) {
  case PAGE_DUEL:
    WaitForListRelease(A_BUTTON); /* the duel fades the menu out itself */
    gDuelData.opponent = sDuelists[index].id;
    DuelMain();
    OverworldLoadGraphics();
    return TRUE;
  case PAGE_MUSIC:
    if (index < ARRAY_COUNT(sMusic))
      PlayMusic(sMusic[index].id);
    else
      PlayModMusic(index - ARRAY_COUNT(sMusic));
    return FALSE;
  case PAGE_VOICES:
    PlayModVoice(index);
    return FALSE;
  case PAGE_ART:
    ShowArt(sArt[index].id);
    return TRUE;
  }
  return FALSE;
}

static s32 RunMenu(void) {
  u32 page = PAGE_ROOT;
  u32 rootCursor = 0;
  u32 cursor = 0;
  u32 top = 0;

  Open(page, cursor, top);
  while (1) {
    u32 count = PageCount(page);
    u32 to = cursor;

    if (gNewButtons & B_BUTTON) {
      PlayMusic(SFX_CANCEL);
      if (page == PAGE_ROOT)
        break;
      page = PAGE_ROOT;
      cursor = to = rootCursor;
      top = cursor >= LIST_ROWS ? cursor - (LIST_ROWS - 1) : 0;
      HideOamSprite(&gOamBuffer[PICTURE_OAM_SLOT]);
      DrawPage(page, top);
    } else if (gNewButtons & A_BUTTON) {
      if (page == PAGE_ROOT && cursor >= ROOT_CARD_ANIMATIONS) {
        PlayMusic(SFX_SELECT);
        CardAnim_Toggle();
        DrawPage(page, top);
      } else if (page == PAGE_ROOT) {
        PlayMusic(SFX_SELECT);
        rootCursor = cursor;
        page = cursor + 1;
        cursor = to = top = 0;
        DrawPage(page, top);
        ShowPreview(page, cursor);
      } else if (page == PAGE_WARP) {
        PlayMusic(SFX_SELECT);
        RestoreModMusicVolume();
        CloseListScreen(A_BUTTON);
        return sMaps[cursor].id;
      } else if (Choose(page, cursor)) {
        Open(page, cursor, top);
      }
    } else if (gRepeatedOrNewButtons & DPAD_UP) {
      to = cursor != 0 ? cursor - 1 : count - 1;
    } else if (gRepeatedOrNewButtons & DPAD_DOWN) {
      to = cursor + 1 < count ? cursor + 1 : 0;
    } else if (gRepeatedOrNewButtons & DPAD_LEFT) {
      to = cursor >= LIST_ROWS ? cursor - LIST_ROWS : 0;
    } else if (gRepeatedOrNewButtons & DPAD_RIGHT) {
      to = cursor + LIST_ROWS < count ? cursor + LIST_ROWS : count - 1;
    }

    if (to != cursor) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursor = to;
      if (cursor < top)
        top = cursor;
      if (cursor >= top + LIST_ROWS)
        top = cursor - (LIST_ROWS - 1);
      DrawPage(page, top);
      ShowPreview(page, cursor);
    }
    UpdateModVoiceDuck();
    if (page == PAGE_PORTRAITS)
      PlacePortrait();
    ShowListFrame(cursor - top);
  }

  /* Nothing on the overworld would turn the music back up under a clip. */
  RestoreModMusicVolume();
  CloseListScreen(B_BUTTON);
  return DEBUG_MENU_CLOSED;
}

s32 TryDebugMenu(void) {
  static const s8 sStepX[] = {0, -1, 0, 1};
  static const s8 sStepY[] = {1, 0, -1, 0};
  const struct Object *player = &gOverworld.objects[0];
  u8 x = player->x + sStepX[player->direction];
  u8 y = player->y + sStepY[player->direction];

  if (GetObjectIdInFrontOfPlayer(x, y, player->direction) != -1)
    return DEBUG_MENU_NOT_OPENED;
  PlayMusic(SFX_SELECT);
  return RunMenu();
}

#endif
