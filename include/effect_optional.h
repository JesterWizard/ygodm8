#ifndef GUARD_EFFECT_OPTIONAL_H
#define GUARD_EFFECT_OPTIONAL_H

#include "global.h"

struct EffectScript;
struct EffectScriptStep;

/* "optional" trigger rows (EFFECT_FLAG_OPTIONAL, src_custom/effect_system/effect_optional.c). Both answer TRUE to run the row
 * and FALSE to decline it. A decline runs no step and marks no OPT.
 *
 * The player's own row is asked with the labeled two-option prompt (Yes / No). cardId is the row's card. Returns TRUE for Yes. */
u8 EffectOptional_PlayerAccepts(u16 cardId);

/* The AI's answer for a row of script, owned by the fixed duelist controllerFixed (DUEL_PLAYER / DUEL_OPPONENT).
 * FALSE only when a step would badly hurt its own controller: a SELF mill of at least the controller's remaining Deck
 * size, or a SELF plain LP loss of at least its current LP. TRUE otherwise. */
u8 EffectOptional_AiAccepts(const struct EffectScript *script, u8 controllerFixed);

/* PG29: a step marked "optional_step" (SK_DESTROY, EFFECT_STEP_OPTIONAL). TRUE for such a step. */
u8 EffectStep_IsOptional(const struct EffectScriptStep *step);

/* PG29: the controller's answer for an optional step that has a target. The human controller is asked Yes / No (Yes is the
 * first option); an AI controller, or a controller in the AI simulation, accepts (the legacy card destroyed whenever it could). */
struct EffectRunCtx;
u8 EffectOptionalStep_Accepts(const struct EffectRunCtx *run);
/* PG40: the same answer for the step itself (its prompt text: the Destroy prompt, or the Materials prompt for SK_SPECIAL_SUMMON_MATERIALS). */
u8 EffectOptionalStep_AcceptsStep(const struct EffectScriptStep *step, const struct EffectRunCtx *run);

/* INF12 (SK_CHOICE): the branch (1 or 2) a choose-one row runs. The human controller picks with the two-option prompt; the
 * AI, a controller in the AI simulation, or a hidden text takes aiBranch (the row's "ai_branch"). */
u8 EffectChoice_PickBranch(const struct EffectRunCtx *run, u8 aiBranch);

#endif /* GUARD_EFFECT_OPTIONAL_H */
