#ifndef GUARD_EFFECT_SKIP_DRAW_H
#define GUARD_EFFECT_SKIP_DRAW_H

#include "gba/types.h"

/* Generic Draw Phase skips (SK_SKIP_DRAW_PHASE). gEffectSkipDrawCount holds one counter per fixed duelist
 * (DUEL_PLAYER, DUEL_OPPONENT): the number of that duelist's next Draw Phases that are skipped. Storage is in
 * asm/ram_map_ewram.s; the module is src_custom/effect_system/effect_skip_draw.c. */

#define EFFECT_SKIP_DRAW_MAX 3

/* Adds n skips for fixedDuelist, capped at EFFECT_SKIP_DRAW_MAX. */
void EffectSkipDraw_Add(u8 fixedDuelist, u8 n);
/* TRUE while fixedDuelist has a skip waiting (turn is a fixed duelist, DUEL_PLAYER or DUEL_OPPONENT). */
u8 EffectSkipDraw_ShouldSkip(u8 fixedDuelist);
/* Uses one skip of fixedDuelist, if it has one. */
void EffectSkipDraw_Consume(u8 fixedDuelist);
/* Duel start: clears both counters. */
void EffectSkipDraw_Reset(void);

#endif // GUARD_EFFECT_SKIP_DRAW_H
