#include "global.h"
#include "mods.h"
#include "card.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "overworld.h"
#include "text.h"
#include "ui_mods.h"

#if MOD_SHINY_ZONES

/* OBJ tiles and palette bank the overworld leaves free. */
#define SPARKLE_TILE     0x3FB
#define SPARKLE_PALETTE  10
#define SPARKLE_FRAMES   4
#define SPARKLE_PERIOD   60
/* A shadow's OAM entry is reused where the object in that slot casts none. */
#define SHADOW_OAM_BASE  112

struct ShinyZone {
  u16 map;
  u8 state;
  u8 x; /* BG tile; the eight around it count too */
  u8 y;
  u8 flag; /* 0-127, one per zone */
  u16 cardId;
};

#define ANY_STATE 0xFF

static const struct ShinyZone sZones[] = {
  /* map 9 is the player's house */
  {9, ANY_STATE, 22, 13, 0, BLUE_EYES_WHITE_DRAGON},
  {9, ANY_STATE, 12, 12, 1, DARK_MAGICIAN},
  {9, ANY_STATE, 20, 15, 2, RED_EYES_B_DRAGON},
};

/* 8x8 4bpp frames; from the old mods' sheet_sparkle.png. */
static const u8 sSparkleTiles[] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x34, 0x04, 0x00,
  0x40, 0x13, 0x43, 0x00, 0x00, 0x34, 0x04, 0x00, 0x00, 0x40, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x30, 0x00, 0x00, 0x00, 0x13, 0x03, 0x00, 0x30, 0x21, 0x31, 0x00,
  0x00, 0x13, 0x03, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
  0x00, 0x21, 0x01, 0x00, 0x10, 0x02, 0x12, 0x00, 0x00, 0x21, 0x01, 0x00,
  0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x02, 0x02, 0x00,
  0x20, 0x00, 0x20, 0x00, 0x00, 0x02, 0x02, 0x00, 0x00, 0x20, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u16 sSparklePalette[] = {
  0x0264, 0x57DF, 0x5FDF, 0x439F, 0x1B3F, 0x0000, 0x0000, 0x0000,
  0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

extern struct OamData gOamBuffer[];
extern const u32 gEmptyTextboxTiles[];
extern u8 gVramBuffer[];

u32 CheckFlag(u32);
void HidePortrait(void);
void HidePortraitWindow(void);
void OverworldSetRegDispcnt(void);
void AddCardQtyToTrunk(unsigned, unsigned);
void ShowCardDetailView(void);
void LZ77UnCompWram(const void *src, void *dest);

static bool32 IsTaken(const struct ShinyZone *zone) {
  return gShinyZoneFlags[zone->flag / 8] & (1 << (zone->flag % 8));
}

static bool32 IsPresent(const struct ShinyZone *zone) {
  return zone->map == gOverworld.map.id
      && (zone->state == ANY_STATE || zone->state == gOverworld.map.state)
      && !IsTaken(zone);
}

/* "Obtained <name>", using the script engine's textbox. */
static void ShowObtainedText(u16 cardId) {
  static const u8 sEndScript[] = "]";
  u8 text[64];
  struct Script end, script;
  const u8 *name;
  u32 i, length = 0;

  SetCardInfo(cardId);
  name = GetCurrentLanguageString(gCardInfo.name);
  for (i = 0; "Obtained#0"[i]; i++)
    text[length++] = "Obtained#0"[i];
  for (i = 0; name[i] && name[i] != '$' && length < sizeof(text) - 4; i++)
    text[length++] = name[i];
  text[length++] = '#';
  text[length++] = '1';
  text[length] = 0;

  end.start = (u8 *)sEndScript;
  end.scriptFlagClear = &end;
  end.scriptFlagSet = &end;
  script.start = text;
  script.scriptFlagClear = &end;
  script.scriptFlagSet = &end;
  InitiateScript(&script);
}

static void CloseTextbox(void) {
  LZ77UnCompWram(gEmptyTextboxTiles, gVramBuffer + 0xD800);
}

bool8 TryShinyZone(u8 x, u8 y) {
  u32 i;

  for (i = 0; i < ARRAY_COUNT(sZones); i++) {
    const struct ShinyZone *zone = &sZones[i];
    s32 dx = x / 4 - zone->x;
    s32 dy = y / 4 - zone->y;

    if (!IsPresent(zone) || dx < -1 || dx > 1 || dy < -1 || dy > 1)
      continue;

    PlayMusic(SFX_DIALOGUE);
    ShowObtainedText(zone->cardId);
    CloseTextbox();
    HidePortrait();
    REG_WINOUT = 0x3D3E;
    OverworldSetRegDispcnt();
    REG_BLDCNT = 0;
    HidePortraitWindow();
    SetCardInfo(zone->cardId);
    ShowCardDetailView();
    AddCardQtyToTrunk(zone->cardId, 1);
    gShinyZoneFlags[zone->flag / 8] |= 1 << (zone->flag % 8);
    OverworldLoadGraphics();
    CloseTextbox();
    HidePortraitWindow();
    return TRUE;
  }
  return FALSE;
}

void DrawShinySparkles(void) {
  u32 i, slot = 0;
  u32 frame;

  gShinySparkleTimer++;
  if (gShinySparkleTimer >= SPARKLE_PERIOD)
    gShinySparkleTimer = 0;
  frame = gShinySparkleTimer / (SPARKLE_PERIOD / SPARKLE_FRAMES);

  for (i = 0; i < ARRAY_COUNT(sZones); i++) {
    const struct ShinyZone *zone = &sZones[i];
    s32 x = zone->x * 8 + gOverworld.shakeOffsetX;
    s32 y = zone->y * 8 + gOverworld.shakeOffsetY;
    u16 *oam = NULL;

    if (!IsPresent(zone) || x < 0 || x >= 240 || y < 0 || y >= 160)
      continue;
    while (slot < 15 && oam == NULL) {
      s32 id = gOverworld.objectSortOrder[slot];

      if (id >= 0 && id < 15
          && (gOverworld.objects[id].spriteId == -1 || !gOverworld.objects[id].hasShadow))
        oam = (u16 *)gOamBuffer + (SHADOW_OAM_BASE + slot) * 4;
      slot++;
    }
    if (oam == NULL)
      break;
    CpuCopy16(sSparkleTiles, (void *)(0x06010000 + SPARKLE_TILE * 32), sizeof(sSparkleTiles));
    CpuCopy16(sSparklePalette, gPaletteBuffer + 0x100 + SPARKLE_PALETTE * 16, sizeof(sSparklePalette));
    CpuCopy16(sSparklePalette, (void *)(OBJ_PLTT + SPARKLE_PALETTE * 32), sizeof(sSparklePalette));
    oam[0] = y;
    oam[1] = x;
    oam[2] = (SPARKLE_TILE + frame) | (2 << 10) | (SPARKLE_PALETTE << 12);
    oam[3] = 0;
  }
}

#endif
