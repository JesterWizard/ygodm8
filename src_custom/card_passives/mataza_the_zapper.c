#include "global.h"
#include "constants/card_ids.h"
#include "card_passives.h"
#include "effect.h"

u8 IsImmuneToControlSwitch(u16 cardId) {
  return cardId == LYRILUSC_INDEPENDENT_NIGHTINGALE;
}

/* PG37: TRUE when the row holds a monster that a control switch may take (not a god, not immune). Brain Control and Change of Heart
 * pick the highest-ATK one and fall back to column 0 when none qualifies, so they must check this first. */
u8 RowHasControlSwitchableMonster(struct DuelCard **zonePtr) {
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    struct DuelCard *zone = zonePtr[i];

    if (zone == NULL || zone->id == CARD_NONE || GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
      continue;
    if (!IsGodCard(zone->id) && !IsZoneImmuneToControlSwitch(zone))
      return TRUE;
  }
  return FALSE;
}

/* PG37 (RULE CANNOT_SWITCH_CONTROL, Horus LV4): the zone's control cannot switch while its face-up card has the rule. Zone-aware,
 * so the face-down and empty zones are never refused for it (Effect_ZoneHasRule is FALSE for those). */
u8 IsZoneImmuneToControlSwitch(struct DuelCard *zone) {
  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (IsImmuneToControlSwitch(zone->id))
    return TRUE;
  return Effect_ZoneHasRule(zone, EFFECT_RULE_CANNOT_SWITCH_CONTROL);
}
