#ifndef GUARD_EFFECT_ONCE_PER_DUEL_H
#define GUARD_EFFECT_ONCE_PER_DUEL_H

#include "global.h"

/* PG31 / INF20: "once per Duel" marks of skeleton rows (manifest "once_per_duel": true, EFFECT_FLAG_ONCE_PER_DUEL, on any
 * trigger or activation entry). The mark is keyed like the OPT marks: one entry per script entry (EffectOptKey in effect.c,
 * 0x8000 | scriptIndex, or the card id for a hand-written row), with one bit per FIXED duelist (bit 0 the player, bit 1 the
 * opponent). Two different entries never share a mark, so Exchange of the Spirit and Destiny HERO - Disk Commander are
 * independent. The table lives in asm/ram_map_ewram.s (AI backed, so a simulated activation is undone) and is cleared at
 * duel start (InitBoard__Replacement). EFFECT_ONCE_PER_DUEL_MAX entries (the host test counts the once_per_duel entries against
 * it); a full table drops a new mark. */
#define EFFECT_ONCE_PER_DUEL_MAX 8

extern u16 gEffectOncePerDuelKeys[EFFECT_ONCE_PER_DUEL_MAX];
extern u8 gEffectOncePerDuelMask[EFFECT_ONCE_PER_DUEL_MAX];
extern u8 gEffectOncePerDuelCount;

u8 EffectOncePerDuel_IsUsed(u16 key, u8 fixedDuelist);
void EffectOncePerDuel_MarkUsed(u16 key, u8 fixedDuelist);
void EffectOncePerDuel_ResetDuelState(void);

#endif // GUARD_EFFECT_ONCE_PER_DUEL_H
