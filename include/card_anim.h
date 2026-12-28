#ifndef GUARD_CARD_ANIM_H
#define GUARD_CARD_ANIM_H

#include "global.h"

/* Animated card effects (mods build). See documentation/duel-card-animations.md. */

struct DuelCard;

/* Plays the animation registered for this card, if any. Call it when the
   card's effect is activated, before the effect changes the board; source is
   the zone holding the card. */
void PlayCardAnimation(u16 cardId, struct DuelCard *source);

/* ---- for animation scripts ------------------------------------------- */

#define CARD_ANIM_SPRITES 32  /* sprite ids 0..31; a lower id is drawn on top */
#define CARD_ANIM_FULL_SCALE 256

struct CardAnimPoint {
  s16 x;
  s16 y;
};

struct CardAnimContext {
  struct CardAnimPoint source;                  /* centre of the activating card */
  struct CardAnimPoint targets[MAX_ZONES_IN_ROW]; /* centres of the owner's monsters */
  u8 targetCount;
};

/* A graphic is 4bpp, width x height tiles, tiles in row-major order. */
struct CardAnimGfx {
  const u8 *tiles;
  u8 width;
  u8 height;
};

enum CardAnimFlags {
  CARD_ANIM_BLEND = 1,  /* half transparent */
};

/* Where a graphic lives in the sprite tile area: columns 0-15, rows 0-11. */
#define CARD_ANIM_TILE(col, row) ((row) * 32 + (col))

void CardAnim_SetPalette(const u16 *palette);
void CardAnim_Upload(const struct CardAnimGfx *gfx, u16 tile);
/* x,y is the sprite's centre. */
void CardAnim_Sprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile, u8 flags);
/* As above, scaled and rotated (256 is full size; a full turn is 256).
   matrix is 0-3. */
void CardAnim_AffineSprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                           u8 flags, u8 matrix, u16 scale, u8 angle);
void CardAnim_Hide(u8 id);
/* 16 is the board's normal brightness, 0 is black. */
void CardAnim_SetBoardBrightness(u8 level);
void CardAnim_Frame(void);
/* Goes from 'from' to 'to' as t goes from 0 to total. */
s16 CardAnim_Lerp(s16 from, s16 to, u16 t, u16 total);
s16 CardAnim_Sin(u8 angle); /* -256..256 */
s16 CardAnim_Cos(u8 angle);

/* ---- animation scripts ----------------------------------------------- */

void CardAnim_HourglassOfLife(const struct CardAnimContext *ctx);

#endif // GUARD_CARD_ANIM_H
