#include "global.h"
#include "common-chax.h"
#include "burning_land.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "spell_effects.h"

u8 IsActivatedBurningLandZone(const struct DuelCard *zone)
{
  return zone != NULL && zone->id == BURNING_LAND && zone->isFaceUp == TRUE;
}

APPEND_TEXT void EffectBurningLand(void)
{
  struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ActivateContinuousZone(zone);

  Duel_ShowEffectText(BURNING_LAND);
}
