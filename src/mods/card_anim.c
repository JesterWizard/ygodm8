#include "global.h"
#include "card.h"
#include "duel.h"
#include "gfx_reg_buffers.h"
#include "card_anim.h"

/*
 * Plays a sprite animation over the duel board.
 *
 * It borrows OAM entries 4..35, the sprite tiles in columns 0-15 of rows
 * 0-11 (the cursors live there) and sprite palette 15. Nothing else uses
 * them while a card effect is being activated, and redrawing the duel screen
 * afterwards reloads all of them from the game's own buffers.
 *
 * It keeps no static variables: the mods sections only take code and
 * constants.
 */

#define OAM_FIRST 4
#define OAM_CURSOR_ENTRIES 4
#define EFFECT_PALETTE 15
#define SPRITE_OFF 0x200

/* The first matrices past the ones the field cards use (0-4). */
#define MATRIX_FIRST 8

#define FADE_STEPS 16
#define DIMMED 6

extern u16 gOamBuffer[]; /* four halfwords per entry; the fourth is affine */
extern const s16 sin_cos_table[];
int GetFieldCardXCoord(unsigned char col, unsigned char row);
int GetFieldCardScrolledYCoord(unsigned char col, unsigned char row);
void PlayMusic(int);
void UpdateDuelGfxExceptField(void);

struct CardAnimEntry {
  u16 cardId;
  void (*play)(const struct CardAnimContext *);
};

/* To animate another card, add its script here. */
static const struct CardAnimEntry sCardAnims[] = {
  {HOURGLASS_OF_LIFE, CardAnim_HourglassOfLife},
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

void CardAnim_SetPalette(const u16 *palette) {
  CpuCopy16(palette, (u16 *)OBJ_PLTT + EFFECT_PALETTE * 16, 32);
}

void CardAnim_Upload(const struct CardAnimGfx *gfx, u16 tile) {
  u8 row;

  for (row = 0; row < gfx->height; row++)
    CpuCopy32(gfx->tiles + row * gfx->width * TILE_SIZE_4BPP,
              (u8 *)OBJ_VRAM0 + (tile + row * 32) * TILE_SIZE_4BPP,
              gfx->width * TILE_SIZE_4BPP);
}

/* Square sprites only: 8, 16, 32 or 64 pixels. */
static u16 SizeBits(u8 width) {
  if (width >= 64)
    return 3;
  if (width >= 32)
    return 2;
  if (width >= 16)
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

void CardAnim_Sprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile, u8 flags) {
  u16 attr0 = (y - height / 2) & 0xFF;

  if (flags & CARD_ANIM_BLEND)
    attr0 |= 0x400;
  WriteSprite(id, attr0,
              ((x - width / 2) & 0x1FF) | (SizeBits(width) << 14),
              tile | (EFFECT_PALETTE << 12));
}

void CardAnim_AffineSprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                           u8 flags, u8 matrix, u16 scale, u8 angle) {
  u8 index = MATRIX_FIRST + matrix;
  u16 *params = gOamBuffer + index * 16 + 3;
  s16 sine = CardAnim_Sin(angle);
  s16 cosine = CardAnim_Cos(angle);
  u16 attr0;

  if (scale < 8) {
    CardAnim_Hide(id);
    return;
  }
  params[0] = cosine * 256 / scale;
  params[4] = sine * 256 / scale;
  params[8] = -sine * 256 / scale;
  params[12] = cosine * 256 / scale;

  /* affine, with a double size box so that scaling up is not clipped */
  attr0 = ((y - height) & 0xFF) | 0x300;
  if (flags & CARD_ANIM_BLEND)
    attr0 |= 0x400;
  WriteSprite(id, attr0,
              ((x - width) & 0x1FF) | (index << 9) | (SizeBits(width) << 14),
              tile | (EFFECT_PALETTE << 12));
}

static void DimColors(const u16 *src, u16 *dest, u16 count, u8 level) {
  u16 i;

  for (i = 0; i < count; i++) {
    u16 c = src[i];
    u16 r = (c & 31) * level / 16;
    u16 g = ((c >> 5) & 31) * level / 16;
    u16 b = ((c >> 10) & 31) * level / 16;

    dest[i] = r | (g << 5) | (b << 10);
  }
}

void CardAnim_SetBoardBrightness(u8 level) {
  DimColors(gPaletteBuffer, (u16 *)BG_PLTT, 256, level);
  /* every sprite palette but ours */
  DimColors(gPaletteBuffer + 256, (u16 *)OBJ_PLTT, EFFECT_PALETTE * 16, level);
}

void CardAnim_Frame(void) {
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

static struct CardAnimPoint CardCenter(struct DuelCard *zone) {
  struct CardAnimPoint point;
  u8 row;
  u8 col;

  point.x = DISPLAY_WIDTH / 2;
  point.y = DISPLAY_HEIGHT / 2;
  for (row = 0; row < 5; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gFixedZones[row][col] == zone) {
        point.x = GetFieldCardXCoord(col, row) + 16;
        point.y = GetFieldCardScrolledYCoord(col, row) + 16;
      }
    }
  }
  return point;
}

static void Play(void (*play)(const struct CardAnimContext *), struct DuelCard *source) {
  struct CardAnimContext ctx;
  u16 saved[CARD_ANIM_SPRITES * 3];
  u16 cursor[OAM_CURSOR_ENTRIES];
  u8 i;

  /* The card was just turned face up: show it before anything else. */
  UpdateDuelGfxExceptField();

  ctx.source = CardCenter(source);
  ctx.targetCount = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[2][i]->id != CARD_NONE)
      ctx.targets[ctx.targetCount++] = CardCenter(gTurnZones[2][i]);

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

  CardAnim_Frame();
  /* The board and the sprites only: the info bar and its window are off. */
  REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
  REG_BLDCNT = 0x2400; /* what half transparent sprites show: BG2, backdrop */
  REG_BLDALPHA = 0x0808;
  for (i = 0; i <= FADE_STEPS; i++) {
    CardAnim_Frame();
    CardAnim_SetBoardBrightness(CardAnim_Lerp(16, DIMMED, i, FADE_STEPS));
  }

  play(&ctx);

  for (i = 0; i < CARD_ANIM_SPRITES; i++)
    CardAnim_Hide(i);
  for (i = 0; i <= FADE_STEPS; i++) {
    CardAnim_Frame();
    CardAnim_SetBoardBrightness(CardAnim_Lerp(DIMMED, 16, i, FADE_STEPS));
  }

  for (i = 0; i < CARD_ANIM_SPRITES; i++)
    WriteSprite(i, saved[i * 3], saved[i * 3 + 1], saved[i * 3 + 2]);
  for (i = 0; i < OAM_CURSOR_ENTRIES; i++)
    gOamBuffer[i * 4] = cursor[i];
  UpdateDuelGfxExceptField();
}

void PlayCardAnimation(u16 cardId, struct DuelCard *source) {
  u8 i;

  /* The AI runs effects with text hidden to see what they would do. A link
     duel has two consoles that must stay in step. */
  if (gHideEffectText || gDuelType != DUEL_TYPE_INGAME)
    return;
  for (i = 0; i < ARRAY_COUNT(sCardAnims); i++) {
    if (sCardAnims[i].cardId == cardId) {
      Play(sCardAnims[i].play, source);
      return;
    }
  }
}
