#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "jenis_lightsworn_mender.h"

#define JENIS_BURN_HEAL 500

extern u8 gJenisDeckMilledThisTurn[2];

void JenisLightswornMender_NoteDeckMill(u8 fixedDuelist)
{
  if (fixedDuelist <= DUEL_OPPONENT)
    gJenisDeckMilledThisTurn[fixedDuelist] = TRUE;
}

void JenisLightswornMender_ClearTurnState(void)
{
  gJenisDeckMilledThisTurn[0] = FALSE;
  gJenisDeckMilledThisTurn[1] = FALSE;
}

void TryApplyJenisEndPhase(void)
{
  u8 fixed;
  u8 col;

  for (fixed = DUEL_PLAYER; fixed <= DUEL_OPPONENT; fixed++) {
    u8 row = Duel_FixedMonsterRowForDuelist(fixed);
    u8 burnTarget = fixed == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER;

    if (!gJenisDeckMilledThisTurn[fixed])
      continue;

    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      struct DuelCard *zone = gFixedZones[row][col];

      if (zone == NULL || zone->id != JENIS_LIGHTSWORN_MENDER || !zone->isFaceUp)
        continue;

      Duel_ShowEffectTextTyped(JENIS_LIGHTSWORN_MENDER, 8);
      if (Duel_ChangeLp(burnTarget, -(s32)JENIS_BURN_HEAL, TRUE) == DUEL_ACTION_DUEL_OVER)
        return;
      if (Duel_ChangeLp(fixed, JENIS_BURN_HEAL, TRUE) == DUEL_ACTION_DUEL_OVER)
        return;
      return;
    }
  }
}

unsigned char ShouldActivateJENIS_LIGHTSWORN_MENDER(void)
{
  /* Printed remainder omitted by this ruleset.
   * EP burn/heal via TryApplyJenisEndPhase. */
  return FALSE;
}

void ActivateJENIS_LIGHTSWORN_MENDER(void)
{
}
