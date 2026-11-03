#include "global.h"
#include "effect.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "spell_effects.h"
#include "the_dark_door.h"

/* The Dark Door's text is the ONE_ATTACK_PER_BATTLE_PHASE global rule (effect_global_rules.c). IsTheDarkDoorActiveOnField stays
 * for the cards that read the Dark Door's presence on the field themselves (Tyrant Wing, Chimeratech Overdragon, ...). */
u8 IsActivatedTheDarkDoorZone(const struct DuelCard *zone)
{
  return zone != NULL && zone->id == THE_DARK_DOOR && zone->isFaceUp == TRUE;
}

u8 IsTheDarkDoorActiveOnField(void)
{
  u8 row;
  u8 i;

  if ((GetTypeGroup(THE_DARK_DOOR) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)))
    return FALSE;

  for (row = OPPONENT_BACKROW; row <= PLAYER_BACKROW; row++) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gFixedZones[row][i]->id == THE_DARK_DOOR)
        return TRUE;
    }
  }

  return FALSE;
}

APPEND_TEXT void EffectTheDarkDoor(void)
{
  struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ActivateContinuousZone(zone);
  Duel_ShowEffectText(THE_DARK_DOOR);
}
