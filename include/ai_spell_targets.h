#ifndef GUARD_AI_SPELL_TARGETS_H
#define GUARD_AI_SPELL_TARGETS_H

#include "gba/types.h"

struct DuelCard;

u8 AiNormalSpellHasActivationTargets(u16 cardId);
u8 AiIsManualTrapReady(struct DuelCard *zone);
u8 AiActivateZoneHasTargets(struct DuelCard *zone);
/* PG31: a Spell zone's own activation gate (SPELL_IGNITION cards) or the vanilla target check. */
u8 AiSpellZoneCanActivate(struct DuelCard *zone);

#endif // GUARD_AI_SPELL_TARGETS_H
