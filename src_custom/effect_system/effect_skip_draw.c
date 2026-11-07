#include "global.h"
#include "duel.h"
#include "effect_skip_draw.h"

/* Generic Draw Phase skip counters (see effect_skip_draw.h). Index = fixed duelist. EWRAM in asm/ram_map_ewram.s. */
extern u8 gEffectSkipDrawCount[2];

void EffectSkipDraw_Add(u8 fixedDuelist, u8 n)
{
  u16 total;

  if (fixedDuelist > DUEL_OPPONENT)
    return;

  total = (u16)gEffectSkipDrawCount[fixedDuelist] + n;
  if (total > EFFECT_SKIP_DRAW_MAX)
    total = EFFECT_SKIP_DRAW_MAX;
  gEffectSkipDrawCount[fixedDuelist] = (u8)total;
}

u8 EffectSkipDraw_ShouldSkip(u8 fixedDuelist)
{
  if (fixedDuelist > DUEL_OPPONENT)
    return FALSE;

  return gEffectSkipDrawCount[fixedDuelist] > 0;
}

void EffectSkipDraw_Consume(u8 fixedDuelist)
{
  if (!EffectSkipDraw_ShouldSkip(fixedDuelist))
    return;

  gEffectSkipDrawCount[fixedDuelist]--;
}

void EffectSkipDraw_Reset(void)
{
  gEffectSkipDrawCount[DUEL_PLAYER] = 0;
  gEffectSkipDrawCount[DUEL_OPPONENT] = 0;
}
