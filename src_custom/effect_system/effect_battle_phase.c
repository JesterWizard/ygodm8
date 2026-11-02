#include "global.h"
#include "effect_battle_phase.h"

/* The turn duelist's Battle Phase ended flag (see effect_battle_phase.h). EWRAM in asm/ram_map_ewram.s. */
extern u8 gEffectBattlePhaseEnded;

void EffectBattlePhase_End(void)
{
  gEffectBattlePhaseEnded = TRUE;
}

u8 EffectBattlePhase_HasEnded(void)
{
  return gEffectBattlePhaseEnded != FALSE;
}

void EffectBattlePhase_ClearTurn(void)
{
  gEffectBattlePhaseEnded = FALSE;
}
