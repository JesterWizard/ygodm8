#include "global.h"
#include "mods.h"
#include "card.h"
#include "duel.h"
#include "gfx_reg_buffers.h"
#include "compression.h"
#include "card_anim.h"

/*
 * Plays a sprite animation over the duel board.
 *
 * It borrows OAM entries 4..51, the sprite tiles in columns 0-15 of rows
 * 0-11 (the cursors live there) and sprite palettes 13-15. Nothing else uses
 * them while a card effect is being activated, and redrawing the duel screen
 * afterwards reloads all of them from the game's own buffers. The card art is
 * unpacked into the far end of the shared scratch buffer, which only holds
 * the AI's finished list of candidate actions at this point.
 *
 * It keeps no static variables: the mods sections only take code and
 * constants.
 */

#define OAM_FIRST 4
#define OAM_CURSOR_ENTRIES 4
#define EFFECT_PALETTE 13 /* the first of CARD_ANIM_PALETTES */
#define SPRITE_OFF 0x200

/* The first matrices past the ones the field cards use (0-4). */
#define MATRIX_FIRST 8

/* the field cards' sprites */
#define OAM_CARDS_FIRST 102
#define OAM_CARDS 25

#define ART_BYTES (CARD_ANIM_ART_SIZE * CARD_ANIM_ART_SIZE)
#define SCRATCH_ART (gSharedMem + 0x2000)
#define SCRATCH_TILES (SCRATCH_ART + ART_BYTES)
#define ART_COLORS 64
/* the current screen shake, kept in scratch memory */
#define SHAKE_STATE ((s16 *)(SCRATCH_TILES + 32 * 64 / 2))
#define PACE_STATE ((u16 *)(SCRATCH_TILES + 32 * 64 / 2) + 1)
/* the activating card's sprite, which stays until the animation ends */
#define SOURCE_STATE ((u16 *)(SCRATCH_TILES + 32 * 64 / 2) + 3)
/* whether a tint in TINT_BUFFER is waiting for the next vertical blank */
#define TINT_PENDING ((u16 *)(SCRATCH_TILES + 32 * 64 / 2) + 2)

struct TileCopy {
  const u8 *source;
  u16 tile;
  u8 width;
  u8 rows;
};
/* tiles waiting for the next vertical blank; rows is 0 when there are none */
#define TILE_QUEUE ((struct TileCopy *)(SCRATCH_TILES + 32 * 64 / 2 + 8))
/* Script frames shown per screen frame, in quarters: x1, x1.5 and x2. */
#define SPEEDS 3
/* 4 KB for a script's sprites that are cut ahead of time */
#define SCRATCH_FRAMES (gSharedMem + 0x1000)
/* room for a script to keep things between preparing and playing */
#define SCRATCH_WORK (SCRATCH_TILES + 32 * 64 / 2 + 16)

/* whether new life points wait for the next vertical blank */
#define LIFE_PENDING ((u16 *)(SCRATCH_WORK + 1024))

#define FADE_STEPS 4
#define TINT 9
#define TINT_COLOR CARD_ANIM_RGB(1, 5, 8) /* a deep teal */

extern u16 gOamBuffer[]; /* four halfwords per entry; the fourth is affine */
extern const s16 sin_cos_table[];
/* The speed, chosen in the duel B menu, with SPEED_OFF set while animations are
   off. Kept in the save (extra_save.c). */
extern u8 gCardAnimSpeed;
#define SPEED_OFF 0x80
extern u8 gSharedMem[];
extern const u8 *gCardArts[];
extern const u16 *gCardArtPalettes[];
int GetFieldCardXCoord(unsigned char col, unsigned char row);
int GetFieldCardScrolledYCoord(unsigned char col, unsigned char row);
void PlayMusic(int);
void UpdateDuelGfxExceptField(void);
void RefreshAllFieldMiniCardsAndOam(void);
extern u16 gMiniCardTileOffsets[];

void RenderBoardLifePoints(u8 player, u16 value); /* duel_hud.c */
void LoadBoardLifePoints(void);

struct CardAnimEntry {
  u16 cardId;
  void (*prepare)(const struct CardAnimContext *);
  void (*play)(const struct CardAnimContext *);
  u8 ownDusk; /* it darkens the board itself, from its first frame on, and
                 gives it back as it was */
};

/* To animate another card, add its script here. */
static const struct CardAnimEntry sCardAnims[] = {
  {REAPER_OF_THE_CARDS, CardAnim_PrepareReaper, CardAnim_Reaper},
  {HOURGLASS_OF_LIFE, CardAnim_PrepareHourglassOfLife, CardAnim_HourglassOfLife},
  {JINZO, CardAnim_PrepareJinzo, CardAnim_Jinzo},
  {CRUSH_CARD, CardAnim_PrepareCrushCard, CardAnim_CrushCard},
  {OBELISK_THE_TORMENTOR, CardAnim_PrepareObelisk, CardAnim_Obelisk},
  {HOSHININGEN, CardAnim_PrepareHoshiningen, CardAnim_Hoshiningen},
  {WITCHS_APPRENTICE, CardAnim_PrepareWitchsApprentice, CardAnim_WitchsApprentice},
  {SWORDS_OF_REVEALING_LIGHT, CardAnim_PrepareSwords, CardAnim_Swords},
  {SPELLBINDING_CIRCLE, CardAnim_PrepareBinding, CardAnim_Binding},
  {POT_OF_GREED, CardAnim_PreparePot, CardAnim_Pot},
  {FINAL_DESTINY, CardAnim_PrepareDestiny, CardAnim_Destiny},
  {DIAN_KETO_THE_CURE_MASTER, CardAnim_PrepareKeto, CardAnim_Keto},
  {DARK_HOLE, CardAnim_PrepareHole, CardAnim_Hole},
  {MONSTER_REBORN, CardAnim_PrepareReborn, CardAnim_Reborn},
  {TIME_WIZARD, CardAnim_PrepareTimeWizard, CardAnim_TimeWizard, TRUE},
  {BRAIN_CONTROL, CardAnim_PrepareBrain, CardAnim_Brain},
  {THE_INEXPERIENCED_SPY, CardAnim_PrepareSpy, CardAnim_Spy},
  {SPARKS, CardAnim_PrepareBurn, CardAnim_Burn},
  {HINOTAMA, CardAnim_PrepareBurn, CardAnim_Burn},
  {FINAL_FLAME, CardAnim_PrepareBurn, CardAnim_Burn},
  {OOKAZI, CardAnim_PrepareBurn, CardAnim_Burn},
  {TREMENDOUS_FIRE, CardAnim_PrepareBurn, CardAnim_Burn},
  {RESTRUCTER_REVOLUTION, CardAnim_PrepareBurn, CardAnim_Burn},
  {HOUSE_OF_ADHESIVE_TAPE, CardAnim_PrepareTrap, CardAnim_Trap},
  {EATGABOON, CardAnim_PrepareTrap, CardAnim_Trap},
  {INVISIBLE_WIRE, CardAnim_PrepareTrap, CardAnim_Trap},
  {ACID_TRAP_HOLE, CardAnim_PrepareTrap, CardAnim_Trap},
  {WIDESPREAD_RUIN, CardAnim_PrepareTrap, CardAnim_Trap},
  {TORRENTIAL_TRIBUTE, CardAnim_PrepareTrap, CardAnim_Trap},
  {RAIGEKI, CardAnim_PrepareRaigeki, CardAnim_Raigeki, TRUE},
  {STOP_DEFENSE, CardAnim_PrepareSpell, CardAnim_Spell},
  {HEAVY_STORM, CardAnim_PrepareSpell, CardAnim_Spell},
  {CYCLON_LASER, CardAnim_PrepareSpell, CardAnim_Spell},
  {BECKON_TO_DARKNESS, CardAnim_PrepareSpell, CardAnim_Spell},
  {DRAGON_CAPTURE_JAR, CardAnim_PrepareSpell, CardAnim_Spell},
  {DARK_NECROFEAR, CardAnim_PrepareSpell, CardAnim_Spell},
  {CASTLE_OF_DARK_ILLUSIONS, CardAnim_PrepareSpell, CardAnim_Spell},
};

s16 CardAnim_Sin(u8 angle) {
  return sin_cos_table[angle];
}

s16 CardAnim_Cos(u8 angle) {
  return sin_cos_table[angle + 64];
}

s16 CardAnim_Lerp(s16 from, s16 to, u16 t, u16 total) {
  if (t >= total)
    return to;
  return from + (to - from) * t / total;
}

void CardAnim_SetPalette(u8 palette, const u16 *colors) {
  CpuCopy16(colors, (u16 *)OBJ_PLTT + (EFFECT_PALETTE + palette) * 16, 32);
}

void CardAnim_Upload(const struct CardAnimGfx *gfx, u16 tile) {
  u8 row;

  for (row = 0; row < gfx->height; row++)
    CpuCopy32(gfx->tiles + row * gfx->width * TILE_SIZE_4BPP,
              (u8 *)OBJ_VRAM0 + (tile + row * 32) * TILE_SIZE_4BPP,
              gfx->width * TILE_SIZE_4BPP);
}

/* The shape and size bits of attribute 0 and 1. */
static u16 ShapeBits(u8 width, u8 height) {
  if (width > height)
    return 0x4000; /* wide */
  if (height > width)
    return 0x8000; /* tall */
  return 0;
}

static u16 SizeBits(u8 width, u8 height) {
  u8 longest = width > height ? width : height;

  if (width != height) /* 8x16 is size 0, 32x16 size 2, 32x64 size 3 */
    return longest >= 64 ? 3 : longest >= 32 ? 2 : 0;
  if (longest >= 64)
    return 3;
  if (longest >= 32)
    return 2;
  if (longest >= 16)
    return 1;
  return 0;
}

static void WriteSprite(u8 id, u16 attr0, u16 attr1, u16 attr2) {
  u16 *oam = gOamBuffer + (OAM_FIRST + id) * 4;

  oam[0] = attr0;
  oam[1] = attr1;
  oam[2] = attr2;
}

void CardAnim_Hide(u8 id) {
  WriteSprite(id, SPRITE_OFF, 0, 0);
}

/* Sprite coordinates wrap around, so one that is wholly off the screen has
   to be hidden. */
static u32 OffScreen(s16 x, s16 y, s16 halfWidth, s16 halfHeight) {
  return x + halfWidth <= 0 || x - halfWidth >= DISPLAY_WIDTH ||
         y + halfHeight <= 0 || y - halfHeight >= DISPLAY_HEIGHT;
}

void CardAnim_Sprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                     u8 palette, u8 flags) {
  u16 attr0;

  if (OffScreen(x, y, width / 2, height / 2)) {
    CardAnim_Hide(id);
    return;
  }
  attr0 = ((y - height / 2) & 0xFF) | ShapeBits(width, height);
  if (flags & CARD_ANIM_BLEND)
    attr0 |= 0x400;
  WriteSprite(id, attr0,
              ((x - width / 2) & 0x1FF) | (SizeBits(width, height) << 14),
              tile | ((EFFECT_PALETTE + palette) << 12));
}

static s32 Abs(s32 value) {
  return value < 0 ? -value : value;
}

/* As CardAnim_AffineSprite, with the rotation given as its cosine and sine
   (256 is 1). */
static void TurnedSprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                         u8 palette, u8 flags, u8 matrix, s16 scaleX,
                         s16 scaleY, s32 cosine, s32 sine) {
  u8 index = MATRIX_FIRST + matrix;
  u16 *params = gOamBuffer + index * 16 + 3;
  s32 extentX;
  s32 extentY;
  s16 boxX = width / 2;
  s16 boxY = height / 2;
  u16 attr0 = ShapeBits(width, height) | 0x100;

  if (Abs(scaleX) < 8 || Abs(scaleY) < 8) {
    CardAnim_Hide(id);
    return;
  }
  /* A double size box costs more drawing time, so only use it when the
     stretched sprite would be clipped without it. */
  extentX = (Abs(cosine * scaleX) * boxX + Abs(sine * scaleY) * boxY) >> 16;
  extentY = (Abs(sine * scaleX) * boxX + Abs(cosine * scaleY) * boxY) >> 16;
  if (extentX > boxX || extentY > boxY) {
    boxX = width;
    boxY = height;
    attr0 |= 0x200;
  }
  if (OffScreen(x, y, boxX, boxY)) {
    CardAnim_Hide(id);
    return;
  }
  params[0] = cosine * 256 / scaleX;
  params[4] = sine * 256 / scaleX;
  params[8] = -sine * 256 / scaleY;
  params[12] = cosine * 256 / scaleY;

  attr0 |= (y - boxY) & 0xFF;
  if (flags & CARD_ANIM_BLEND)
    attr0 |= 0x400;
  WriteSprite(id, attr0,
              ((x - boxX) & 0x1FF) | (index << 9) | (SizeBits(width, height) << 14),
              tile | ((EFFECT_PALETTE + palette) << 12));
}

void CardAnim_AffineSprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                           u8 palette, u8 flags, u8 matrix, s16 scaleX,
                           s16 scaleY, u8 angle) {
  TurnedSprite(id, x, y, width, height, tile, palette, flags, matrix, scaleX,
               scaleY, CardAnim_Cos(angle), CardAnim_Sin(angle));
}

/* A round thing lying on the board, seen from in front: turned in its own
   plane first and only then pressed flat. */
void CardAnim_FlatSprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                         u8 palette, u8 flags, u8 matrix, s16 scaleX, s16 scaleY,
                         u8 angle) {
  u8 index = MATRIX_FIRST + matrix;
  u16 *params = gOamBuffer + index * 16 + 3;
  s32 cosine = CardAnim_Cos(angle);
  s32 sine = CardAnim_Sin(angle);

  if (scaleX < 8 || scaleY < 8 || OffScreen(x, y, width / 2, height / 2)) {
    CardAnim_Hide(id);
    return;
  }
  params[0] = cosine * 256 / scaleX;
  params[4] = sine * 256 / scaleY;
  params[8] = -sine * 256 / scaleX;
  params[12] = cosine * 256 / scaleY;
  WriteSprite(id,
              ((y - height / 2) & 0xFF) | ShapeBits(width, height) | 0x100 |
                (flags & CARD_ANIM_BLEND ? 0x400 : 0),
              ((x - width / 2) & 0x1FF) | (index << 9) | (SizeBits(width, height) << 14),
              tile | ((EFFECT_PALETTE + palette) << 12));
}

/* Rounded down. */
static s32 Root(s32 value) {
  s32 root = 0;
  s32 bit;

  for (bit = 0x200; bit != 0; bit >>= 1)
    if ((root + bit) * (root + bit) <= value)
      root += bit;
  return root;
}

void CardAnim_Line(u8 id, u8 pieces, s16 x0, s16 y0, s16 x1, s16 y1, u16 tile,
                   u8 palette, u8 matrix, s16 thickness) {
  s32 dx = x1 - x0;
  s32 dy = y1 - y0;
  s32 length = Root(dx * dx + dy * dy);
  s32 scale;
  u8 i;

  if (length < 2) {
    for (i = 0; i < pieces; i++)
      CardAnim_Hide(id + i);
    return;
  }
  scale = length * 256 / (pieces * 32);
  if (scale > 512)
    scale = 512;
  for (i = 0; i < pieces; i++)
    TurnedSprite(id + i, x0 + dx * (2 * i + 1) / (2 * pieces),
                 y0 + dy * (2 * i + 1) / (2 * pieces), 32, 32, tile, palette, 0,
                 matrix, scale, thickness, dx * 256 / length, dy * 256 / length);
}

u8 *CardAnim_ArtPixel(u8 *art, u8 x, u8 y) {
  return art + ((y / 8) * (CARD_ANIM_ART_SIZE / 8) + x / 8) * 64 + (y % 8) * 8 + x % 8;
}

u8 *CardAnim_LoadArt(u16 cardId) {
  HuffUnCompAndBlockDeltaDecode((void *)gCardArts[cardId], SCRATCH_ART);
  return SCRATCH_ART;
}

/* What each art colour becomes under a layer's background test: itself, or
   0 for background. */
static void KeyColors(const u16 *colors, u8 key, u8 *map) {
  u8 i;

  for (i = 0; i < ART_COLORS; i++) {
    u16 c = colors[i];
    s16 r = c & 31;
    s16 g = (c >> 5) & 31;
    s16 b = (c >> 10) & 31;

    map[i] = i;
    if (key == CARD_ANIM_KEY_BLUE && (g > b + 1 || r > b + 2))
      map[i] = 0;
    if (key == CARD_ANIM_KEY_NOT_GREEN && g > b + 2)
      map[i] = 0;
    if (key == CARD_ANIM_KEY_NOT_PINK && r > g + 2 && b >= g)
      map[i] = 0;
    if (key == CARD_ANIM_KEY_NOT_WARM && r > b + 2)
      map[i] = 0;
  }
  map[0] = 0;
}

/* The art colours of one row of a layer's box, 0 where it is empty. This is
   the slow part of cutting a card up, so it does as little as it can per
   pixel. */
static void LayerRow(const u8 *art, const struct CardAnimLayer *layer,
                     const u8 *map, u8 y, u8 *out) {
  u8 artY = layer->top + y;
  u32 bits = 0;
  const u8 *row;
  u32 artX;
  u32 x;

  if (y < layer->height && artY < CARD_ANIM_ART_SIZE)
    bits = layer->mask[y];
  row = art + (artY / 8) * (CARD_ANIM_ART_SIZE / 8) * 64 + (artY % 8) * 8;
  artX = layer->left;
  for (x = 0; x < 32; x++, artX++, bits >>= 1) {
    if ((bits & 1) && artX < CARD_ANIM_ART_SIZE)
      out[x] = map[row[(artX >> 3) * 64 + (artX & 7)] & (ART_COLORS - 1)];
    else
      out[x] = 0;
  }
}

static u32 Distance(u16 a, u16 b) {
  s32 r = (a & 31) - (b & 31);
  s32 g = ((a >> 5) & 31) - ((b >> 5) & 31);
  s32 bl = ((a >> 10) & 31) - ((b >> 10) & 31);

  return r * r + g * g + bl * bl;
}

/* The colour that would be cheapest to merge with colour i, and the cost. */
static u8 NearestColor(const u16 *colors, const u16 *count, u8 i, u32 *cost) {
  u8 nearest = 0;
  u8 j;

  *cost = 0xFFFFFFFF;
  for (j = 1; j < ART_COLORS; j++) {
    u32 c;

    if (j == i || !count[j])
      continue;
    c = Distance(colors[i], colors[j]) * (count[i] < count[j] ? count[i] : count[j]);
    if (c < *cost) {
      *cost = c;
      nearest = j;
    }
  }
  return nearest;
}

/* Sprites get 15 colours and the art has 64: keep merging the two colours
   whose loss shows least until what the layers use fits. */
void CardAnim_ArtPalette(u16 cardId, const u8 *art,
                         const struct CardAnimLayer *const *layers,
                         u8 layerCount, u8 palette, u8 *lut) {
  const u16 *colors = gCardArtPalettes[cardId];
  u16 count[ART_COLORS];
  u32 cost[ART_COLORS];
  u8 nearest[ART_COLORS];
  u8 mergedInto[ART_COLORS];
  u8 map[ART_COLORS];
  u8 row[32];
  u16 out[16];
  u8 used = 0;
  u8 n;
  u8 x;
  u8 y;
  u8 i;
  u8 j;

  for (i = 0; i < ART_COLORS; i++) {
    count[i] = 0;
    mergedInto[i] = i;
  }
  for (n = 0; n < layerCount; n++) {
    KeyColors(colors, layers[n]->key, map);
    for (y = 0; y < layers[n]->height; y++) {
      LayerRow(art, layers[n], map, y, row);
      for (x = 0; x < 32; x++) {
        i = row[x];
        if (i && !count[i]++)
          used++;
      }
    }
  }

  /* Merging only makes colours heavier, so a colour's cheapest partner stays
     the cheapest unless it was one of the two just merged. */
  for (i = 1; i < ART_COLORS; i++)
    if (count[i])
      nearest[i] = NearestColor(colors, count, i, &cost[i]);
  while (used > 15) {
    u32 best = 0xFFFFFFFF;
    u8 from = 0;
    u8 to;

    for (i = 1; i < ART_COLORS; i++) {
      if (count[i] && cost[i] < best) {
        best = cost[i];
        from = i;
      }
    }
    to = nearest[from];
    if (count[from] > count[to]) {
      j = from;
      from = to;
      to = j;
    }
    count[to] += count[from];
    count[from] = 0;
    mergedInto[from] = to;
    used--;
    for (i = 1; i < ART_COLORS; i++)
      if (count[i] && (i == to || nearest[i] == from || nearest[i] == to))
        nearest[i] = NearestColor(colors, count, i, &cost[i]);
  }

  for (i = 0; i < 16; i++)
    out[i] = 0;
  n = 1;
  for (i = 0; i < ART_COLORS; i++) {
    lut[i] = 0;
    if (count[i]) {
      lut[i] = n;
      out[n++] = colors[i];
    }
  }
  for (i = 1; i < ART_COLORS; i++) {
    for (j = i; mergedInto[j] != j; j = mergedInto[j])
      ;
    lut[i] = lut[j];
  }
  CardAnim_SetPalette(palette, out);
}

void CardAnim_RenderLayer(u16 cardId, u8 *art, const struct CardAnimLayer *layer,
                          const u8 *lut, u8 spriteHeight, void *tiles) {
  u32 *out = tiles;
  u8 map[ART_COLORS];
  u8 row[32];
  u8 y;
  u8 x;

  KeyColors(gCardArtPalettes[cardId], layer->key, map);
  for (x = 0; x < ART_COLORS; x++)
    map[x] = lut[map[x]];
  /* 4 tiles to a row of tiles, a word to each row of a tile */
  for (y = 0; y < spriteHeight; y++) {
    u32 *dest = out + (y / 8) * 32 + y % 8;

    LayerRow(art, layer, map, y, row);
    for (x = 0; x < 32; x += 8, dest += 8)
      *dest = row[x] | (row[x + 1] << 4) | (row[x + 2] << 8) | (row[x + 3] << 12) |
              (row[x + 4] << 16) | (row[x + 5] << 20) | (row[x + 6] << 24) |
              (row[x + 7] << 28);
  }
}

void CardAnim_UploadLayer(u16 cardId, u8 *art, const struct CardAnimLayer *layer,
                          const u8 *lut, u8 spriteHeight, u16 tile) {
  struct CardAnimGfx gfx;

  CardAnim_RenderLayer(cardId, art, layer, lut, spriteHeight, SCRATCH_TILES);
  gfx.tiles = SCRATCH_TILES;
  gfx.width = 4;
  gfx.height = spriteHeight / 8;
  CardAnim_Upload(&gfx, tile);
}

/* A colour's three parts pulled apart, with room between them, so that one sum
   does for all three. */
#define SPREAD(c) (((c) | ((c) << 16)) & 0x03E07C1F)

static void TintColors(const u16 *src, u16 *dest, u16 count, u16 color, u8 amount) {
  u32 add = SPREAD((u32)color) * amount;
  u32 keep = 16 - amount;
  const u16 *end = src + count;

  while (src < end) {
    u32 c = *src++;

    c = ((SPREAD(c) * keep + add) >> 4) & 0x03E07C1F;
    *dest++ = c | (c >> 16);
  }
}

/* The background palettes, then every sprite palette but ours. */
#define TINT_BUFFER ((u16 *)SCRATCH_TILES) /* art is only cut while preparing */
#define TINT_OBJ_COLORS (EFFECT_PALETTE * 16)

/* Palette memory written while the screen is drawn tears it, and working the
   colors out takes longer than the blank: they are made ready here and copied
   by the next frame. */
void CardAnim_TintApart(u16 color, u8 board, u8 sprites) {
  TintColors(gPaletteBuffer, TINT_BUFFER, 256, color, board);
  TintColors(gPaletteBuffer + 256, TINT_BUFFER + 256, TINT_OBJ_COLORS, color,
             sprites);
  *TINT_PENDING = 1;
}

void CardAnim_TintBoard(u16 color, u8 amount) {
  CardAnim_TintApart(color, amount, amount);
}

/* Run by the interrupt as the blank starts: by the time WaitForVBlank returns,
   the sound has been mixed and the screen is being drawn again. */
static void ShowFrame(void) {
  LoadOam();
  REG_BG2VOFS = gBG2VOFS - *SHAKE_STATE;
  if (TILE_QUEUE->rows) {
    const u8 *source = TILE_QUEUE->source;
    u8 row;

    for (row = 0; row < TILE_QUEUE->rows; row++) {
      DmaCopy32(3, source,
                (u8 *)OBJ_VRAM0 +
                  (TILE_QUEUE->tile + row * 32) * TILE_SIZE_4BPP,
                TILE_QUEUE->width * TILE_SIZE_4BPP);
      source += TILE_QUEUE->width * TILE_SIZE_4BPP;
    }
    TILE_QUEUE->rows = 0;
  }
#if MOD_BOARD_HUD
  if (*LIFE_PENDING) {
    *LIFE_PENDING = 0;
    LoadBoardLifePoints();
  }
#endif
  if (*TINT_PENDING == 0)
    return;
  *TINT_PENDING = 0;
  DmaCopy16(3, TINT_BUFFER, (u16 *)BG_PLTT, 256 * 2);
  DmaCopy16(3, TINT_BUFFER + 256, (u16 *)OBJ_PLTT, TINT_OBJ_COLORS * 2);
}

/* The life points lie on the board's map, in its row 19, in the board's
   fourth palette, which nothing else there uses. */
#define LIFE_MAP_Y (19 * 8 + 4)
#define LIFE_PALETTE (3 * 16)

struct CardAnimPoint CardAnim_LifePoints(u8 player) {
  struct CardAnimPoint point;

  point.x = player == DUEL_PLAYER ? 24 : 208;
  point.y = LIFE_MAP_Y - gBG2VOFS;
  return point;
}

void CardAnim_ShowLifePoints(u8 player, u16 value) {
#if MOD_BOARD_HUD
  RenderBoardLifePoints(player, value);
  *LIFE_PENDING = 1;
#endif
}

void CardAnim_TintLifePoints(u16 color, u8 amount) {
  TintColors(gPaletteBuffer + LIFE_PALETTE, TINT_BUFFER + LIFE_PALETTE, 16,
             color, amount);
}

void CardAnim_CardSprite(u8 id, s16 x, s16 y, u8 card, u8 matrix, s16 scaleX,
                         s16 scaleY, s16 angle) {
  u16 *oam = gOamBuffer + (OAM_FIRST + id) * 4;

  CardAnim_AffineSprite(id, x, y, 32, 32, 0, 0, 0, matrix, scaleX, scaleY,
                        angle);
  if (oam[0] == SPRITE_OFF)
    return;
  oam[0] |= 0x2000; /* 256 colours */
  oam[2] = gOamBuffer[(OAM_CARDS_FIRST + card) * 4 + 2] & 0x3FF;
}

void CardAnim_CardPiece(u8 id, s16 x, s16 y, u8 card, u8 left, u8 top, u8 size,
                        u8 flags, u8 matrix, s16 scale, s16 angle) {
  u16 *oam = gOamBuffer + (OAM_FIRST + id) * 4;

  CardAnim_AffineSprite(id, x, y, size, size, 0, 0, flags, matrix, scale, scale,
                        angle);
  if (oam[0] == SPRITE_OFF)
    return;
  oam[0] |= 0x2000; /* 256 colours: a tile takes two places */
  oam[2] = (gOamBuffer[(OAM_CARDS_FIRST + card) * 4 + 2] & 0x3FF) + top / 8 * 32 +
           left / 8 * 2;
}

void CardAnim_CutCard(u8 card, const u32 *gaps) {
  u16 *tiles = (u16 *)((u8 *)OBJ_VRAM0 +
                       (gOamBuffer[(OAM_CARDS_FIRST + card) * 4 + 2] & 0x3FF) *
                         TILE_SIZE_4BPP);
  u8 x;
  u8 y;

  /* sprite memory takes no single bytes: two pixels at a time */
  for (y = 0; y < 32; y++) {
    u16 *row = tiles + y / 8 * (32 * TILE_SIZE_4BPP / 2) + y % 8 * 4;
    u32 bits = gaps[y];

    for (x = 0; bits; x += 2, bits >>= 2)
      if (bits & 3)
        row[x / 8 * 32 + x % 8 / 2] &= (bits & 1 ? 0 : 0xFF) | (bits & 2 ? 0 : 0xFF00);
  }
}

void CardAnim_SlotSprite(u8 id, s16 x, s16 y, u8 slot, u8 matrix, s16 scaleX,
                         s16 scaleY) {
  u16 *oam = gOamBuffer + (OAM_FIRST + id) * 4;

  CardAnim_AffineSprite(id, x, y, 32, 32, 0, 0, 0, matrix, scaleX, scaleY, 0);
  if (oam[0] == SPRITE_OFF)
    return;
  oam[0] |= 0x2000; /* 256 colours */
  oam[2] = gMiniCardTileOffsets[slot] & 0x3FF;
}

void CardAnim_LoadSlot(u8 slot) {
  u32 offset = gMiniCardTileOffsets[slot] * TILE_SIZE_4BPP;
  u8 row;

  for (row = 0; row < 4; row++)
    CpuCopy32(gBgVram.cbb4 + offset + row * 32 * TILE_SIZE_4BPP,
              (u8 *)OBJ_VRAM0 + offset + row * 32 * TILE_SIZE_4BPP,
              8 * TILE_SIZE_4BPP);
}

s16 CardAnim_CardAngle(u8 card) {
  /* by the matrix the game gave the card's sprite, 1 to 4 */
  static const s16 sAngles[] = {0, 0, 64, 128, -64};
  u8 matrix = (gOamBuffer[(OAM_CARDS_FIRST + card) * 4 + 1] >> 9) & 31;

  return matrix < ARRAY_COUNT(sAngles) ? sAngles[matrix] : 0;
}

u16 CardAnim_TakeCard(u8 card) {
  u16 taken = gOamBuffer[(OAM_CARDS_FIRST + card) * 4];

  CardAnim_HideCard(card);
  return taken;
}

void CardAnim_ReturnCard(u8 card, u16 taken, s16 offset) {
  gOamBuffer[(OAM_CARDS_FIRST + card) * 4] =
    (taken & 0xFF00) | ((taken + offset) & 0xFF);
}

void CardAnim_HideCard(u8 card) {
  gOamBuffer[(OAM_CARDS_FIRST + card) * 4] = SPRITE_OFF;
}

void CardAnim_JitterCard(u8 card, s8 dx) {
  u16 *attr1 = gOamBuffer + (OAM_CARDS_FIRST + card) * 4 + 1;
  s16 x = GetFieldCardXCoord(card % MAX_ZONES_IN_ROW, card / MAX_ZONES_IN_ROW);

  *attr1 = (*attr1 & ~0x1FF) | ((x + dx) & 0x1FF);
}

/* The cards were redrawn into the buffers when the effect ran; copy their
   tiles (32x32, 8bpp, 2D mapping) to sprite memory. */
void CardAnim_RevealBoard(void) {
  u8 i;
  u8 row;

  for (i = 0; i < OAM_CARDS; i++) {
    u32 offset;

    if (gFixedZones[i / MAX_ZONES_IN_ROW][i % MAX_ZONES_IN_ROW]->id == CARD_NONE) {
      if (i != *SOURCE_STATE) /* it goes back into this one */
        CardAnim_HideCard(i); /* the effect removed it */
      continue;
    }
    offset = gMiniCardTileOffsets[i] * TILE_SIZE_4BPP;
    for (row = 0; row < 4; row++)
      CpuCopy32(gBgVram.cbb4 + offset + row * 32 * TILE_SIZE_4BPP,
                (u8 *)OBJ_VRAM0 + offset + row * 32 * TILE_SIZE_4BPP,
                8 * TILE_SIZE_4BPP);
  }
}

/* The duel screen keeps the field cards' rows in gOamBuffer, so they are
   moved by the change from the last offset. */
static void MoveCards(s16 delta) {
  u8 i;

  for (i = 0; i < OAM_CARDS; i++) {
    u16 *oam = gOamBuffer + (OAM_CARDS_FIRST + i) * 4;

    oam[0] = (oam[0] & 0xFF00) | ((oam[0] + delta) & 0xFF);
  }
}

void CardAnim_Shake(s8 offset) {
  /* BG2VOFS can't be read back: how far it is from the game's own value
     says where the cards are now. */
  s16 previous = (s16)(*SHAKE_STATE);

  MoveCards(offset - previous);
  *SHAKE_STATE = offset;
}

s32 CardAnim_EaseOut(s16 t, u16 total) {
  s32 left = 256 - (t >= total ? 256 : t <= 0 ? 0 : t * 256 / total);

  return 256 - left * left / 256;
}

s32 CardAnim_EaseInOut(s16 t, u16 total) {
  s32 u = t >= total ? 256 : t <= 0 ? 0 : t * 256 / total;

  return u * u / 256 * (768 - 2 * u) / 256;
}

s16 CardAnim_Mix(s16 from, s16 to, s32 amount) {
  return from + (to - from) * amount / 256;
}

void CardAnim_HideRange(u8 first, u8 count) {
  u8 i;

  for (i = 0; i < count; i++)
    CardAnim_Hide(first + i);
}

s16 CardAnim_Pan(const struct CardAnimContext *ctx) {
  s16 pan = 0;
  u8 i;

  for (i = 0; i < ctx->targetCount; i++) {
    if (28 - ctx->targets[i].y > pan)
      pan = 28 - ctx->targets[i].y;
    else if (132 - ctx->targets[i].y < pan)
      pan = 132 - ctx->targets[i].y;
  }
  return pan > 64 ? 64 : pan < -64 ? -64 : pan;
}

u8 CardAnim_Enabled(void) {
  return !(gCardAnimSpeed & SPEED_OFF);
}

void CardAnim_Toggle(void) {
  gCardAnimSpeed ^= SPEED_OFF;
}

u8 CardAnim_Speed(void) {
  u8 speed = gCardAnimSpeed & ~SPEED_OFF;

  return speed < SPEEDS ? speed : 0;
}

void CardAnim_NextSpeed(void) {
  if (!CardAnim_Enabled())
    gCardAnimSpeed = 0;
  else if (CardAnim_Speed() == SPEEDS - 1)
    gCardAnimSpeed = SPEED_OFF;
  else
    gCardAnimSpeed = CardAnim_Speed() + 1;
}

void CardAnim_QueueTiles(const void *source, u16 tile, u8 width, u8 rows) {
  TILE_QUEUE->source = source;
  TILE_QUEUE->tile = tile;
  TILE_QUEUE->width = width;
  TILE_QUEUE->rows = rows;
}

u8 CardAnim_TilesQueued(void) {
  return TILE_QUEUE->rows != 0;
}

/* A faster speed runs more of the script between the frames that are shown,
   so scripts don't need to know about it. */
void CardAnim_Frame(void) {
  static const u8 sQuarters[SPEEDS] = {4, 6, 8};
  u8 quarters = sQuarters[CardAnim_Speed()];

  *PACE_STATE += 4;
  if (*PACE_STATE < quarters)
    return;
  *PACE_STATE -= quarters;
  SetVBlankCallback(ShowFrame);
  WaitForVBlank();
}

/* The zone's place on screen, and its sprite's number. */
static struct CardAnimPoint CardCenter(struct DuelCard *zone, u8 *card) {
  struct CardAnimPoint point;
  u8 row;
  u8 col;

  /* The only zones that aren't on the board are the opponent's hand. */
  point.x = DISPLAY_WIDTH / 2;
  point.y = 0;
  *card = 0;
  for (row = 0; row < 5; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gFixedZones[row][col] == zone) {
        point.x = GetFieldCardXCoord(col, row) + 16;
        point.y = GetFieldCardScrolledYCoord(col, row) + 16;
        *card = row * MAX_ZONES_IN_ROW + col;
      }
    }
  }
  return point;
}

struct CardAnimPoint CardAnim_CardCenter(u8 card) {
  struct CardAnimPoint point;

  point.x = GetFieldCardXCoord(card % MAX_ZONES_IN_ROW, card / MAX_ZONES_IN_ROW) + 16;
  point.y = GetFieldCardScrolledYCoord(card % MAX_ZONES_IN_ROW,
                                       card / MAX_ZONES_IN_ROW) + 16;
  return point;
}

/* The board and the sprites only: the info bar and its window go. */
static void ClearScreen(void) {
  REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
  REG_BLDCNT = 0x2400; /* what half transparent sprites show: BG2, backdrop */
  REG_BLDALPHA = 0x0808;
}

static void Play(u16 cardId, const struct CardAnimEntry *entry, struct DuelCard *source,
                 struct DuelCard *const *targets, u8 targetCount,
                 void (*apply)(void)) {
  struct CardAnimContext ctx;
  u16 held[MAX_ZONES_IN_ROW];
  u32 filled = 0;
  u16 saved[CARD_ANIM_SPRITES * 3];
  u16 cursor[OAM_CURSOR_ENTRIES];
  u8 i;

  /* The card was just turned face up: show it before anything else. */
  RefreshAllFieldMiniCardsAndOam();
  UpdateDuelGfxExceptField();

  ctx.cardId = cardId;
  ctx.work = SCRATCH_WORK;
  ctx.frames = SCRATCH_FRAMES;
  ctx.large = SCRATCH_ART;
  ctx.source = CardCenter(source, &i);
  *SOURCE_STATE = i;
  ctx.sourceCard = i;
  ctx.targetCount = 0;
  for (i = 0; i < targetCount; i++)
    if (targets[i]->id != CARD_NONE) {
      ctx.targets[ctx.targetCount] =
        CardCenter(targets[i], &ctx.targetCards[ctx.targetCount]);
      ctx.targetCount++;
    }

  for (i = 0; i < OAM_CURSOR_ENTRIES; i++) {
    cursor[i] = gOamBuffer[i * 4];
    gOamBuffer[i * 4] = SPRITE_OFF;
  }
  for (i = 0; i < CARD_ANIM_SPRITES; i++) {
    u16 *oam = gOamBuffer + (OAM_FIRST + i) * 4;

    saved[i * 3] = oam[0];
    saved[i * 3 + 1] = oam[1];
    saved[i * 3 + 2] = oam[2];
    CardAnim_Hide(i);
  }

  *SHAKE_STATE = 0;
  *PACE_STATE = 0;
  *TINT_PENDING = 0;
  *LIFE_PENDING = 0;
  TILE_QUEUE->rows = 0;
  CardAnim_RevealBoard();
  CardAnim_Frame();
  /* a script that starts at once keeps the info bar for the still moment */
  if (!entry->ownDusk)
    ClearScreen();
  /* anything slow happens while nothing is moving yet. The effect runs now
     too, but its result stays off the screen until the script reveals it. */
  {
    u16 before[2];

    before[0] = gDuelLifePoints[0];
    before[1] = gDuelLifePoints[1];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      held[i] = gFixedZones[4][i]->id;
    for (i = 0; i < OAM_CARDS; i++)
      if (gFixedZones[i / MAX_ZONES_IN_ROW][i % MAX_ZONES_IN_ROW]->id != CARD_NONE)
        filled |= 1 << i;
    apply();
    ctx.goneCount = 0;
    for (i = 0; i < OAM_CARDS; i++)
      if (i != ctx.sourceCard && filled & (1 << i) &&
          gFixedZones[i / MAX_ZONES_IN_ROW][i % MAX_ZONES_IN_ROW]->id == CARD_NONE)
        ctx.gone[ctx.goneCount++] = i;
    ctx.raisedCount = 0;
    for (i = 0; i < 4 * MAX_ZONES_IN_ROW; i++)
      if (!(filled & (1 << i)) &&
          gFixedZones[i / MAX_ZONES_IN_ROW][i % MAX_ZONES_IN_ROW]->id != CARD_NONE) {
        ctx.raisedCard = i;
        ctx.raisedCount++;
      }
    ctx.drawnCount = 0;
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      if (held[i] == CARD_NONE && gFixedZones[4][i]->id != CARD_NONE &&
          ctx.drawnCount < ARRAY_COUNT(ctx.drawn)) {
        ctx.drawn[ctx.drawnCount] =
          CardCenter(gFixedZones[4][i], &ctx.drawnCards[ctx.drawnCount]);
        ctx.drawnCount++;
      }
    ctx.damage = 0;
    ctx.healed = 0;
    ctx.healedPlayer = WhoseTurn();
    for (i = 0; i < 2; i++) {
      if (before[i] > gDuelLifePoints[i])
        ctx.damage = before[i] - gDuelLifePoints[i];
      if (before[i] < gDuelLifePoints[i]) {
        ctx.healed = gDuelLifePoints[i] - before[i];
        ctx.healedPlayer = i;
      }
    }
    ctx.lifeBefore = before[ctx.healedPlayer];
  }
  RefreshAllFieldMiniCardsAndOam();
  entry->prepare(&ctx);
  if (entry->ownDusk) {
    CardAnim_Frame();
    ClearScreen();
  }
  else
    for (i = 0; i <= FADE_STEPS; i++) {
      CardAnim_Frame();
      CardAnim_TintBoard(TINT_COLOR, CardAnim_Lerp(0, TINT, i, FADE_STEPS));
    }

  entry->play(&ctx);
  CardAnim_Shake(0);

  for (i = 0; i < CARD_ANIM_SPRITES; i++)
    CardAnim_Hide(i);
  if (!entry->ownDusk)
    for (i = 0; i <= FADE_STEPS; i++) {
      CardAnim_Frame();
      CardAnim_TintBoard(TINT_COLOR, CardAnim_Lerp(TINT, 0, i, FADE_STEPS));
    }
  SetVBlankCallback(ShowFrame); /* the last step of the fade */
  WaitForVBlank();

  for (i = 0; i < CARD_ANIM_SPRITES; i++)
    WriteSprite(i, saved[i * 3], saved[i * 3 + 1], saved[i * 3 + 2]);
  for (i = 0; i < OAM_CURSOR_ENTRIES; i++)
    gOamBuffer[i * 4] = cursor[i];
  UpdateDuelGfxExceptField();
}


static const struct CardAnimEntry *FindAnim(u16 cardId) {
  u8 i;

  /* The AI runs effects with text hidden to see what they would do. A link
     duel has two consoles that must stay in step. */
  if (!CardAnim_Enabled() || gHideEffectText || gDuelType != DUEL_TYPE_INGAME)
    return NULL;
  for (i = 0; i < ARRAY_COUNT(sCardAnims); i++)
    if (sCardAnims[i].cardId == cardId)
      return &sCardAnims[i];
  return NULL;
}

u8 CardAnim_Has(u16 cardId) {
  return FindAnim(cardId) != NULL;
}

u8 PlayCardAnimation(u16 cardId, struct DuelCard *source,
                     struct DuelCard *const *targets, u8 targetCount,
                     void (*apply)(void)) {
  const struct CardAnimEntry *entry = FindAnim(cardId);

  if (!entry)
    return FALSE;
  Play(cardId, entry, source, targets, targetCount, apply);
  return TRUE;
}
