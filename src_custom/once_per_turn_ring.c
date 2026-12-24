#include "global.h"
#include "common-chax.h"
#include "card.h"
#include "duel.h"
#include "monster_effect_usage.h"
#include "once_per_turn_ring.h"

/* The mini-card art uses all of OBJ palette banks 0-9, so the outline gets the last colour of bank 11, which is empty
 * during duels. */
#define RING_INDEX 0xBF
#define RING_PERIOD 64 /* frames per pulse */

extern const u16 g89A781C[]; /* mini-card palette */
extern u8 gOncePerTurnRingFrame;

/* A mini card is 4x4 8bpp tiles in 2D OBJ mapping. */
static u8 *RingPixel(u8 *tilePtr, int x, int y)
{
  return tilePtr + (y >> 3) * 0x400 + (x >> 3) * 0x40 + (y & 7) * 8 + (x & 7);
}

/* Field rows 0 and 1 are the opponent's; every other card that gets here is the player's. */
static u8 IsOpponentCard(const struct DuelCard *card)
{
  int row;
  int col;

  for (row = 0; row < 2; row++)
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      if (gFixedZones[row][col] == card)
        return TRUE;
  return FALSE;
}

/* Call after every other stamp: recolours the outermost opaque pixels of the composed card. */
void OncePerTurnRing_Apply(u8 *tilePtr, const struct DuelCard *card)
{
  int x;
  int y;

  u16 cardId = card->id;

  /* A locked card has used its effect, so the outline goes out until it unlocks. */
  if (cardId == CARD_NONE || card->isLocked || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER
      || !MonsterEffectIsOncePerTurn(cardId))
    return;

  /* Only the cards of whoever's turn it is can be activated. */
  if (IsOpponentCard(card) != (WhoseTurn() == DUEL_OPPONENT))
    return;

  for (y = 0; y < 32; y++) {
    for (x = 0; x < 32; x++) {
      u8 *pixel = RingPixel(tilePtr, x, y);

      if (*pixel == 0)
        continue;
      if (x == 0 || x == 31 || y == 0 || y == 31 || *RingPixel(tilePtr, x - 1, y) == 0
          || *RingPixel(tilePtr, x + 1, y) == 0 || *RingPixel(tilePtr, x, y - 1) == 0
          || *RingPixel(tilePtr, x, y + 1) == 0)
        *pixel = RING_INDEX;
    }
  }
}

void OncePerTurnRing_OnVBlank(void)
{
  u16 *objPalette = (u16 *)OBJ_PLTT;
  int step;
  u16 colour;
  int i;

  /* Only while the mini-card palette is loaded and bank 11 is otherwise unused. */
  for (i = 1; i < 4; i++)
    if (objPalette[i] != g89A781C[i])
      return;
  for (i = RING_INDEX - 15; i < RING_INDEX; i++)
    if (objPalette[i] != 0)
      return;

  gOncePerTurnRingFrame++;
  step = gOncePerTurnRingFrame % RING_PERIOD;
  if (step > RING_PERIOD / 2)
    step = RING_PERIOD - step;

  /* dark outline (5,5,5) to bright cyan (20,31,31) */
  colour = (5 + 15 * step / (RING_PERIOD / 2)) | ((5 + 26 * step / (RING_PERIOD / 2)) << 5)
      | ((5 + 26 * step / (RING_PERIOD / 2)) << 10);
  gPaletteBuffer[256 + RING_INDEX] = colour;
  objPalette[RING_INDEX] = colour;
}
