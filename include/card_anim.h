#ifndef GUARD_CARD_ANIM_H
#define GUARD_CARD_ANIM_H

#include "global.h"

/* Animated card effects (mods build). See documentation/duel-card-animations.md. */

struct DuelCard;
struct CardAnimContext;

/* Plays the animation registered for this card, if any, and says whether it
   did. Call it when the card's effect is activated, before the effect changes
   the board; source is the zone holding the card and targets the zones the
   effect will act on (at most CARD_ANIM_TARGETS; empty ones are skipped). apply carries out the
   effect: an animation calls it itself, so that the script can reveal the
   result at the right moment. It must only change the duel's state (no text
   or screens of its own). */
u8 PlayCardAnimation(u16 cardId, struct DuelCard *source,
                     struct DuelCard *const *targets, u8 targetCount,
                     void (*apply)(void));

/* Whether this card's animation would play now: it has one, animations are on,
   the effect isn't only being tried out by the AI, and this isn't a link duel. */
u8 CardAnim_Has(u16 cardId);

/* The player can turn the animations off: the effects then happen with their
   text boxes, as in the retail game. */
u8 CardAnim_Enabled(void);
void CardAnim_Toggle(void);
/* The player's choice of animation speed: 0, 1 or 2. Next goes through these,
   then off, then back to the first. */
u8 CardAnim_Speed(void);
void CardAnim_NextSpeed(void);

/* ---- for animation scripts ------------------------------------------- */

#define CARD_ANIM_TARGETS (2 * MAX_ZONES_IN_ROW) /* both monster rows */
#define CARD_ANIM_SPRITES 48  /* sprite ids 0..47; a lower id is drawn on top */
#define CARD_ANIM_MATRICES 24
#define CARD_ANIM_FULL_SCALE 256
#define CARD_ANIM_ART_SIZE 80
#define CARD_ANIM_RGB(r, g, b) ((r) | ((g) << 5) | ((b) << 10))

struct CardAnimPoint {
  s16 x;
  s16 y;
};

struct CardAnimContext {
  u16 cardId;
  u16 damage; /* life points the effect took from a player */
  u16 healed; /* and gave to one: to healedPlayer, who had lifeBefore */
  u16 lifeBefore;
  u8 healedPlayer;
  struct CardAnimPoint source;                  /* centre of the activating card */
  struct CardAnimPoint targets[CARD_ANIM_TARGETS]; /* centres of the targets */
  u8 targetCards[CARD_ANIM_TARGETS];             /* for the CardAnim_*Card calls */
  u8 targetCount;
  struct CardAnimPoint drawn[2]; /* the player's hand slots the effect filled */
  u8 drawnCards[2];
  u8 drawnCount;
  u8 gone[25]; /* sprites of the field and hand cards the effect removed, */
  u8 goneCount; /* other than the activating card's */
  u8 raisedCard; /* sprite of a field zone the effect filled */
  u8 raisedCount;
  u8 sourceCard;
  void *work; /* 1 KB of the script's own, from preparing to the end */
  u8 *frames; /* and 4 KB, word aligned, for sprites cut ahead of time */
  u8 *large; /* 6 KB that hold the card art until preparing is over */
};

/* A graphic is 4bpp, width x height tiles, tiles in row-major order. */
struct CardAnimGfx {
  const u8 *tiles;
  u8 width;
  u8 height;
};

/* Which pixels of the art inside a layer's mask are background. */
enum CardAnimKey {
  CARD_ANIM_KEY_NONE,      /* keep everything in the mask */
  CARD_ANIM_KEY_BLUE,      /* drop greens and yellows */
  CARD_ANIM_KEY_NOT_GREEN, /* drop greens */
  CARD_ANIM_KEY_NOT_PINK,  /* drop pinks and purples */
  CARD_ANIM_KEY_NOT_WARM,  /* drop reds, oranges and browns */
};

/* A part cut out of the card art: a box 32 pixels wide at left,top with one
   mask word per row (bit 0 is the leftmost pixel). */
struct CardAnimLayer {
  const u32 *mask;
  u8 left;
  u8 top;
  u8 height;
  u8 key;
};

enum CardAnimFlags {
  CARD_ANIM_BLEND = 1,  /* half transparent */
};

/* The sprite palettes a script has to itself. */
enum CardAnimPalette {
  CARD_ANIM_PAL_A,
  CARD_ANIM_PAL_B,
  CARD_ANIM_PAL_C,
  CARD_ANIM_PALETTES,
};

/* Where a graphic lives in the sprite tile area: columns 0-15, rows 0-11. */
#define CARD_ANIM_TILE(col, row) ((row) * 32 + (col))

void CardAnim_SetPalette(u8 palette, const u16 *colors);
void CardAnim_Upload(const struct CardAnimGfx *gfx, u16 tile);
/* x,y is the sprite's centre. Sizes are 8, 16, 32 and 64, plus 8x16, 32x16
   and 32x64. */
void CardAnim_Sprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                     u8 palette, u8 flags);
/* As above, stretched (256 is full size, negative mirrors) and rotated (a
   full turn is 256, clockwise). matrix is 0..CARD_ANIM_MATRICES-1. */
void CardAnim_AffineSprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                           u8 palette, u8 flags, u8 matrix, s16 scaleX,
                           s16 scaleY, u8 angle);
/* Turned in its own plane and then pressed flat, for what lies on the board:
   CardAnim_AffineSprite presses first. It must stay within width by height. */
void CardAnim_FlatSprite(u8 id, s16 x, s16 y, u8 width, u8 height, u16 tile,
                         u8 palette, u8 flags, u8 matrix, s16 scaleX, s16 scaleY,
                         u8 angle);
void CardAnim_Hide(u8 id);

/* ---- card art -------------------------------------------------------- */

/* Unpacks the card's art: CARD_ANIM_ART_SIZE squared bytes, in 8x8 tiles.
   The script may repaint it before uploading layers. */
u8 *CardAnim_LoadArt(u16 cardId);
u8 *CardAnim_ArtPixel(u8 *art, u8 x, u8 y);
/* Makes a 16 colour palette for these layers and loads it; lut receives the
   new index of each of the art's 64 colours. */
void CardAnim_ArtPalette(u16 cardId, const u8 *art,
                         const struct CardAnimLayer *const *layers,
                         u8 layerCount, u8 palette, u8 *lut);
/* Cuts a layer out of the art into a 32 pixel wide sprite of the given
   height. Rendering keeps the tiles in memory, to be uploaded later. */
void CardAnim_RenderLayer(u16 cardId, u8 *art, const struct CardAnimLayer *layer,
                          const u8 *lut, u8 spriteHeight, void *tiles);
void CardAnim_UploadLayer(u16 cardId, u8 *art, const struct CardAnimLayer *layer,
                          const u8 *lut, u8 spriteHeight, u16 tile);

/* ---- screen ---------------------------------------------------------- */

/* A field card (from targetCards) pushed sideways by dx pixels, or taken off
   the screen. */
void CardAnim_JitterCard(u8 card, s8 dx);
void CardAnim_HideCard(u8 card);
/* A line from one point to another, drawn as 1 or more stretched pieces of a
   32x32 graphic that runs left to right. Each piece covers at most 64 pixels
   and uses one sprite id from id up. thickness is a scale, 256 as drawn. */
void CardAnim_Line(u8 id, u8 pieces, s16 x0, s16 y0, s16 x1, s16 y1, u16 tile,
                   u8 palette, u8 matrix, s16 thickness);
/* Shows the field cards as the effect left them. */
void CardAnim_RevealBoard(void);
/* Blends the board towards a colour: 0 is untouched, 16 is that colour. */
void CardAnim_TintBoard(u16 color, u8 amount);
/* Moves the board and its cards down by this many pixels, to shake them or to
   bring a far row into view. */
void CardAnim_Shake(s8 offset);
/* A player's life points on the board: the middle of the figures on screen
   with the board where the game has it, other figures in their place (from the
   next frame on), and a tint of their own, given after the board's. Where the
   player has them turned off only the place is left. */
struct CardAnimPoint CardAnim_LifePoints(u8 player);
void CardAnim_ShowLifePoints(u8 player, u16 value);
void CardAnim_TintLifePoints(u16 color, u8 amount);
void CardAnim_Frame(void);
/* Copies a block of tiles, its rows one after another, into the sprite area in
   the same blank that next shows the sprites. source must stay as it is. */
void CardAnim_QueueTiles(const void *source, u16 tile, u8 width, u8 rows);
/* Whether a copy still waits: a second one would take its place. */
u8 CardAnim_TilesQueued(void);

/* ---- maths ----------------------------------------------------------- */

/* Goes from 'from' to 'to' as t goes from 0 to total. */
s16 CardAnim_Lerp(s16 from, s16 to, u16 t, u16 total);
s16 CardAnim_Sin(u8 angle); /* -256..256 */
s16 CardAnim_Cos(u8 angle);

/* ---- animation scripts ----------------------------------------------- */

/* Each card has a prepare step (load graphics; the board is still) and a
   play step (the motion). */
/* Motion. t runs from 0 to total and the result from 0 to 256: fast at first,
   or slow at both ends. CardAnim_Mix moves that far from one value to another. */
s32 CardAnim_EaseOut(s16 t, u16 total);
s32 CardAnim_EaseInOut(s16 t, u16 total);
s16 CardAnim_Mix(s16 from, s16 to, s32 amount);
void CardAnim_HideRange(u8 first, u8 count);
/* A card sprite's place on screen with the board where the game has it. */
struct CardAnimPoint CardAnim_CardCenter(u8 card);
/* A field or hand card's own picture as an effect sprite, turned and scaled
   like CardAnim_AffineSprite. */
void CardAnim_CardSprite(u8 id, s16 x, s16 y, u8 card, u8 matrix, s16 scaleX,
                         s16 scaleY, s16 angle);
/* A square piece of that picture, 8 or 16 pixels wide, from left, top of its
   32. */
void CardAnim_CardPiece(u8 id, s16 x, s16 y, u8 card, u8 left, u8 top, u8 size,
                        u8 flags, u8 matrix, s16 scale, s16 angle);
/* Takes pixels out of a card's picture for good (32 rows, bit 0 on the left):
   only for a card the effect removed. */
void CardAnim_CutCard(u8 card, const u32 *gaps);
/* Takes a card's own sprite off the board, and puts it back; offset is what
   CardAnim_Shake was last given. */
/* As CardAnim_TintBoard with an amount of its own for the sprites, so cards
   in flight can stay brighter than the board. */
void CardAnim_TintApart(u16 color, u8 board, u8 sprites);
u16 CardAnim_TakeCard(u8 card);
/* The 32x32 picture in a card sprite's tiles, whatever is in them. */
void CardAnim_SlotSprite(u8 id, s16 x, s16 y, u8 slot, u8 matrix, s16 scaleX,
                         s16 scaleY);
/* Copies a card sprite's tiles from the game's buffer to sprite memory. */
void CardAnim_LoadSlot(u8 slot);
/* How a card lies on the board, as an angle for CardAnim_CardSprite: the other
   player's are upside down and a defender is on its side. */
s16 CardAnim_CardAngle(u8 card);
void CardAnim_ReturnCard(u8 card, u16 taken, s16 offset);
/* How far to slide the board (with CardAnim_Shake) so that targets in a row
   near or past the edge of the screen come into view. */
s16 CardAnim_Pan(const struct CardAnimContext *ctx);

void CardAnim_PrepareHourglassOfLife(const struct CardAnimContext *ctx);
void CardAnim_HourglassOfLife(const struct CardAnimContext *ctx);
void CardAnim_PrepareJinzo(const struct CardAnimContext *ctx);
void CardAnim_Jinzo(const struct CardAnimContext *ctx);
void CardAnim_PrepareCrushCard(const struct CardAnimContext *ctx);
void CardAnim_CrushCard(const struct CardAnimContext *ctx);
void CardAnim_PrepareObelisk(const struct CardAnimContext *ctx);
void CardAnim_Obelisk(const struct CardAnimContext *ctx);
void CardAnim_PrepareHoshiningen(const struct CardAnimContext *ctx);
void CardAnim_Hoshiningen(const struct CardAnimContext *ctx);
void CardAnim_PrepareWitchsApprentice(const struct CardAnimContext *ctx);
void CardAnim_WitchsApprentice(const struct CardAnimContext *ctx);
void CardAnim_PrepareSwords(const struct CardAnimContext *ctx);
void CardAnim_Swords(const struct CardAnimContext *ctx);
void CardAnim_PrepareReaper(const struct CardAnimContext *ctx);
void CardAnim_Reaper(const struct CardAnimContext *ctx);
void CardAnim_PrepareBinding(const struct CardAnimContext *ctx);
void CardAnim_Binding(const struct CardAnimContext *ctx);
void CardAnim_PreparePot(const struct CardAnimContext *ctx);
void CardAnim_Pot(const struct CardAnimContext *ctx);
void CardAnim_PrepareDestiny(const struct CardAnimContext *ctx);
void CardAnim_Destiny(const struct CardAnimContext *ctx);
void CardAnim_PrepareReborn(const struct CardAnimContext *ctx);
void CardAnim_Reborn(const struct CardAnimContext *ctx);
void CardAnim_PrepareSpy(const struct CardAnimContext *ctx);
void CardAnim_Spy(const struct CardAnimContext *ctx);
void CardAnim_PrepareBrain(const struct CardAnimContext *ctx);
void CardAnim_Brain(const struct CardAnimContext *ctx);
void CardAnim_PrepareBurn(const struct CardAnimContext *ctx);
void CardAnim_Burn(const struct CardAnimContext *ctx);
void CardAnim_PrepareTrap(const struct CardAnimContext *ctx);
void CardAnim_Trap(const struct CardAnimContext *ctx);
void CardAnim_PrepareSpell(const struct CardAnimContext *ctx);
void CardAnim_Spell(const struct CardAnimContext *ctx);
void CardAnim_PrepareKeto(const struct CardAnimContext *ctx);
void CardAnim_Keto(const struct CardAnimContext *ctx);
void CardAnim_PrepareRaigeki(const struct CardAnimContext *ctx);
void CardAnim_Raigeki(const struct CardAnimContext *ctx);
void CardAnim_PrepareTimeWizard(const struct CardAnimContext *ctx);
void CardAnim_TimeWizard(const struct CardAnimContext *ctx);
void CardAnim_PrepareHole(const struct CardAnimContext *ctx);
void CardAnim_Hole(const struct CardAnimContext *ctx);

#endif // GUARD_CARD_ANIM_H
