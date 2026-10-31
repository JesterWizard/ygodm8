#include "global.h"
#include "common-chax.h"
#include "ancient_gear_tanker.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"

static u8 IsAncientGearMonsterId(u16 cardId)
{
  static const char sAncientGearName[] APPEND_RODATA = "Ancient Gear";

  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  return Duel_CardNameContains(cardId, sAncientGearName);
}

/* Shared Ancient Gear helper (read by ancient_gear_golem.c). Nothing sets the mark now that
 * Ancient Gear Tanker's destroy effect is gone. */
u8 AncientGearMonsterHasPierceMark(const struct DuelCard *zone)
{
  if (zone == NULL || !IsAncientGearMonsterId(zone->id))
    return FALSE;

  return (zone->unk4 & ANCIENT_GEAR_PIERCE_MARK) != 0;
}
