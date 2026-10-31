#include "global.h"
#include "common-chax.h"
#include "amazoness_queen.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "dynamic_equip.h"
#include "monster_effect_usage.h"

/* Amazoness Queen's own battle protection is its RULE entry (CANNOT_BE_DESTROYED_BY_BATTLE grant).
 * This file keeps only Amazoness Empress's battle protection of other Amazoness, which was
 * routed through the same check; Empress's card is not converted here. */
static u8 ControllerHasFaceUpEmpress(u8 controller)
{
  u8 row = Duel_FixedMonsterRowForDuelist(controller);
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gFixedZones[row][col];

    if (zone != NULL && zone->isFaceUp && zone->id == AMAZONESS_EMPRESS)
      return TRUE;
  }

  return FALSE;
}

u8 AmazonessEmpress_PreventsBattleDestroy(const struct DuelCard *zone)
{
  u8 controller;

  if (zone == NULL || zone->id == CARD_NONE || !Duel_IsAmazonessCard(zone->id))
    return FALSE;

  controller = GetDuelistForZone((struct DuelCard *)zone);
  if (controller > DUEL_OPPONENT)
    return FALSE;

  /* Empress protects other Amazoness only. */
  if (zone->id != AMAZONESS_EMPRESS && zone->id != AMAZONESS_AUGUSTA
      && ControllerHasFaceUpEmpress(controller))
    return TRUE;

  return FALSE;
}
