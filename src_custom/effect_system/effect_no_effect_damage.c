#include "global.h"
#include "duel.h"
#include "effect_no_effect_damage.h"

/* DT9: the no-effect-damage flags of Cyber Kirin (gNoEffectDamageThisTurn, turn serials; see the header). Set by
 * SK_NO_EFFECT_DAMAGE_THIS_TURN (Kirin's IGNITION); read by Duel_ChangeLp (duel_helpers.c) and by the vanilla life-point setters
 * (code_803F02C_hooks.c). The serial advances at each turn start (turn_effect_hooks.c) and resets at duel start. */

void EffectNoEffectDamage_AdvanceTurn(void)
{
  gEffectTurnSerial++;
}

void EffectNoEffectDamage_Set(u8 fixedDuelist)
{
  if (fixedDuelist > DUEL_OPPONENT)
    return;
  /* A serial of 0 means no flag, so the first turn is serial 1 (the duel start resets to 0, and the turn start adds one). */
  gNoEffectDamageThisTurn[fixedDuelist] = gEffectTurnSerial == 0 ? 1 : gEffectTurnSerial;
}

u8 EffectNoEffectDamage_Blocks(u8 fixedDuelist)
{
  u16 flagged;

  if (fixedDuelist > DUEL_OPPONENT)
    return FALSE;
  flagged = gNoEffectDamageThisTurn[fixedDuelist];
  if (flagged == 0)
    return FALSE;
  if (flagged == gEffectTurnSerial)
    return TRUE;
  /* The End Phase group runs at the start of the next turn: the turn that just ended is serial - 1. */
  return gLpEndPhaseMarker != 0 && (u16)(flagged + 1) == gEffectTurnSerial;
}

void EffectNoEffectDamage_ResetAll(void)
{
  gNoEffectDamageThisTurn[DUEL_PLAYER] = 0;
  gNoEffectDamageThisTurn[DUEL_OPPONENT] = 0;
  gEffectTurnSerial = 0;
  gLpEndPhaseMarker = 0;
}
