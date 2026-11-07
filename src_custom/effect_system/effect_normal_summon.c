#include "global.h"
#include "duel.h"
#include "effect_normal_summon.h"

/* DT8a: the per-duelist Normal Summon record. The storage is gNormalSummonedThisTurn (asm/ram_map_ewram.s). The callers are the
 * two Normal Summon commits: PlaceCursorCardOnField (code_8043EF4_hooks.c, a hand placement on the monster row) and
 * EmitAiSummonOnSummon (ai_tribute_hooks.c, the AI summon action). Both are the points that emit EFFECT_SUMMON_NORMAL. */

void EffectNormalSummon_Mark(void)
{
  gNormalSummonedThisTurn[WhoseTurn()] = TRUE;
}

u8 EffectNormalSummon_Done(u8 fixedDuelist)
{
  if (fixedDuelist > DUEL_OPPONENT)
    return FALSE;
  return gNormalSummonedThisTurn[fixedDuelist] != FALSE;
}

void EffectNormalSummon_ClearTurn(void)
{
  gNormalSummonedThisTurn[DUEL_PLAYER] = FALSE;
  gNormalSummonedThisTurn[DUEL_OPPONENT] = FALSE;
}
