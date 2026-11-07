#ifndef GUARD_EFFECT_COPY_SPELL_H
#define GUARD_EFFECT_COPY_SPELL_H

struct EffectRunCtx;

/* PG44 SK_COPY_SPELL_FROM_OPP_GY (Double Spell): the gate (a Spell in the opponent's Graveyard) and the op. */
u8 EffectSkeleton_CopySpellFromOppGyHolds(const struct EffectRunCtx *run);
enum DuelActionResult EffectSkeleton_CopySpellFromOppGy(const struct EffectRunCtx *run);

#endif /* GUARD_EFFECT_COPY_SPELL_H */
