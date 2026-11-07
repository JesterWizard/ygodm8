#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_attack_target.h"

/* INF20 (Lightsworn Barrier): the defending monster of the current attack, for the TRAP_ON_ATTACK rows with an event_filter. The
 * attack paths call EffectAttackTarget_Set* before the attack window (code_8043EF4_hooks.c, ai_attack_hooks.c). Read only inside the
 * window, so a stale record is never read: every window call sets it first. */

void EffectAttackTarget_SetNone(void)
{
  gEffectAttackTargetId = CARD_NONE;
  gEffectAttackTargetRow = 0;
  gEffectAttackTargetCol = 0;
}

void EffectAttackTarget_SetZone(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE || !Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &fixedCol)) {
    EffectAttackTarget_SetNone();
    return;
  }
  gEffectAttackTargetId = zone->id;
  gEffectAttackTargetRow = fixedRow;
  gEffectAttackTargetCol = fixedCol;
}

u8 EffectAttackTarget_Zone(struct DuelCard **outZone)
{
  struct DuelCard *zone;

  if (outZone != NULL)
    *outZone = NULL;
  if (gEffectAttackTargetId == CARD_NONE || !Duel_IsFixedMonsterRow(gEffectAttackTargetRow) || gEffectAttackTargetCol >= MAX_ZONES_IN_ROW)
    return FALSE;
  zone = gFixedZones[gEffectAttackTargetRow][gEffectAttackTargetCol];
  if (zone == NULL || zone->id != gEffectAttackTargetId)
    return FALSE;
  if (outZone != NULL)
    *outZone = zone;
  return TRUE;
}
