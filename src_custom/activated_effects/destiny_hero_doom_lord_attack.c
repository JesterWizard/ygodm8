#include "global.h"
#include "zone_marks.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "destiny_hero_doom_lord.h"
#include "duel_helpers.h"

u8 DestinyHeroDoomLord_CanDeclareAttack(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id != DESTINY_HERO_DOOM_LORD)
    return TRUE;

  return !ZoneMarks_Has(zone, DESTINY_HERO_DOOM_LORD_CANNOT_ATTACK_MARK);
}

void DestinyHeroDoomLord_ClearAttackLockAtEndPhase(void)
{
  u8 fixedRow;
  u8 col;

  for (fixedRow = OPPONENT_MONSTER_ROW; fixedRow <= PLAYER_MONSTER_ROW; fixedRow++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      struct DuelCard *zone = gFixedZones[fixedRow][col];

      if (zone == NULL || zone->id != DESTINY_HERO_DOOM_LORD)
        continue;

      ZoneMarks_Clear(zone, DESTINY_HERO_DOOM_LORD_CANNOT_ATTACK_MARK);
    }
  }
}

#if defined(DUEL_HELPERS_SELF_CHECK)
void DestinyHeroDoomLord_SelfCheck(void)
{
  /* Marks live in gZoneMarks, so the check uses a real board cell and restores it. */
  struct DuelCard *zone = gFixedZones[PLAYER_MONSTER_ROW][0];
  struct DuelCard saved = *zone;
  u32 savedMarks = ZoneMarks_GetRaw(zone);
  u8 savedCols = ZoneMarks_GetColsRaw(zone);

  zone->id = DESTINY_HERO_DOOM_LORD;
  ZoneMarks_Put(zone, DESTINY_HERO_DOOM_LORD_CANNOT_ATTACK_MARK, 0);
  if (DestinyHeroDoomLord_CanDeclareAttack(zone) != FALSE)
    __builtin_trap();
  ZoneMarks_Put(zone, 0, 0);
  if (DestinyHeroDoomLord_CanDeclareAttack(zone) == FALSE)
    __builtin_trap();

  *zone = saved;
  ZoneMarks_Put(zone, savedMarks, savedCols);
}
#endif
