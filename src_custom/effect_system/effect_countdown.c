#include "global.h"
#include "effect.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "duel_status.h"
#include "effect_countdown.h"

/* SK_WIN_COUNTDOWN and its turn-start tick (see effect_countdown.h). Slots are EWRAM (asm/ram_map_ewram.s). */

extern u8 gEffectCountdownTurns[EFFECT_COUNTDOWN_SLOTS];
extern u8 gEffectCountdownOwners[EFFECT_COUNTDOWN_SLOTS];
extern void DeclareLoser(unsigned char);

u8 EffectCountdown_Start(u8 fixedDuelist, u8 turns)
{
  u8 i;

  if (fixedDuelist > DUEL_OPPONENT || turns == 0)
    return FALSE;

  for (i = 0; i < EFFECT_COUNTDOWN_SLOTS; i++) {
    if (gEffectCountdownTurns[i] != 0)
      continue;
    gEffectCountdownTurns[i] = turns;
    gEffectCountdownOwners[i] = fixedDuelist;
    return TRUE;
  }
  return FALSE;
}

void EffectCountdown_TurnStart(void)
{
  u8 i;

  if ((GetTypeGroup(FINAL_COUNTDOWN) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)))
    return;

  for (i = 0; i < EFFECT_COUNTDOWN_SLOTS; i++) {
    u8 loser;

    if (gEffectCountdownTurns[i] == 0)
      continue;
    gEffectCountdownTurns[i]--;
    if (gEffectCountdownTurns[i] != 0)
      continue;

    loser = gEffectCountdownOwners[i] == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER;
    gEffectCountdownOwners[i] = 0xFF;
    DeclareLoser(loser);
    if (IsDuelOver())
      return;
  }
}

void EffectCountdown_ResetAll(void)
{
  u8 i;

  for (i = 0; i < EFFECT_COUNTDOWN_SLOTS; i++) {
    gEffectCountdownTurns[i] = 0;
    gEffectCountdownOwners[i] = 0xFF;
  }
}
