#include "global.h"
#include "zone_marks.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "elemental_hero_glow_neos.h"

u8 ElementalHeroGlowNeos_CanDeclareAttack(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id != ELEMENTAL_HERO_GLOW_NEOS)
    return TRUE;

  return !ZoneMarks_Has(zone, ELEMENTAL_HERO_GLOW_NEOS_CANNOT_ATTACK_MARK);
}

u8 ElementalHeroGlowNeos_CanAttackDirectly(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id != ELEMENTAL_HERO_GLOW_NEOS)
    return FALSE;

  return ZoneMarks_Has(zone, ELEMENTAL_HERO_GLOW_NEOS_DIRECT_ATTACK_MARK);
}

void ElementalHeroGlowNeos_ClearTurnMarksAtEndPhase(void)
{
  u8 fixedRow;
  u8 col;
  u32 mask = ELEMENTAL_HERO_GLOW_NEOS_CANNOT_ATTACK_MARK
      | ELEMENTAL_HERO_GLOW_NEOS_DIRECT_ATTACK_MARK;

  for (fixedRow = OPPONENT_MONSTER_ROW; fixedRow <= PLAYER_MONSTER_ROW; fixedRow++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      struct DuelCard *zone = gFixedZones[fixedRow][col];

      if (zone != NULL && zone->id == ELEMENTAL_HERO_GLOW_NEOS)
        ZoneMarks_Clear(zone, mask);
    }
  }
}

#if defined(DUEL_HELPERS_SELF_CHECK)
void ElementalHeroGlowNeos_SelfCheck(void)
{
  /* Marks live in gZoneMarks, so the check uses a real board cell and restores it. */
  struct DuelCard *zone = gFixedZones[PLAYER_MONSTER_ROW][0];
  struct DuelCard saved = *zone;
  u32 savedMarks = ZoneMarks_GetRaw(zone);
  u8 savedCols = ZoneMarks_GetColsRaw(zone);

  zone->id = ELEMENTAL_HERO_GLOW_NEOS;
  ZoneMarks_Put(zone, ELEMENTAL_HERO_GLOW_NEOS_CANNOT_ATTACK_MARK, 0);
  if (ElementalHeroGlowNeos_CanDeclareAttack(zone) != FALSE)
    __builtin_trap();

  ZoneMarks_Put(zone, ELEMENTAL_HERO_GLOW_NEOS_DIRECT_ATTACK_MARK, 0);
  if (ElementalHeroGlowNeos_CanAttackDirectly(zone) == FALSE)
    __builtin_trap();

  *zone = saved;
  ZoneMarks_Put(zone, savedMarks, savedCols);
}
#endif
