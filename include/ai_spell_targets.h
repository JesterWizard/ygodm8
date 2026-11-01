#ifndef GUARD_AI_SPELL_TARGETS_H
#define GUARD_AI_SPELL_TARGETS_H

#include "gba/types.h"

struct DuelCard;

u8 AiNormalSpellHasActivationTargets(u16 cardId);
u8 AiIsManualTrapReady(struct DuelCard *zone);
u8 AiActivateZoneHasTargets(struct DuelCard *zone);

#endif // GUARD_AI_SPELL_TARGETS_H
