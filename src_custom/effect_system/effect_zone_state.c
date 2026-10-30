#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

u8 EffectZone_IsFaceUpForEffects(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (zone->isFaceUp)
    return TRUE;
  /* Attack-position monsters keep isFaceUp 0 until the End Phase flip (session logs 2026-07-05, 2026-07-19).
   * Only a fixed monster zone counts: a backrow card may also have isDefending 0. */
  return !zone->isDefending && Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &col);
}
