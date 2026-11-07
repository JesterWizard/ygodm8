#ifndef GUARD_GY_IGNITION_H
#define GUARD_GY_IGNITION_H

#include "global.h"

/* Thin GY ignition dispatch. Own-GY viewer calls TryAt on A when legal.
 * Resolves by cardId (viewer may sort), first matching activatable GY copy.
 * Returns TRUE if an effect activated (caller should close the viewer). */
u8 GyIgnition_TryAt(u8 fixedDuelist, u16 cardId);

/* AI Graveyard ignition: one GY_IGNITION activation of the turn duelist's own Graveyard (bottom to top), TRUE if one ran.
 * Called once per decision step from AI_Main (ai_main_hooks.c). Not in the AI batch simulation. */
u8 GyIgnition_AiTryOne(void);

#endif /* GUARD_GY_IGNITION_H */
