#ifndef GUARD_ELEMENTAL_HERO_GLOW_NEOS_H
#define GUARD_ELEMENTAL_HERO_GLOW_NEOS_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define ELEMENTAL_HERO_GLOW_NEOS_CANNOT_ATTACK_MARK ZONE_MARK_GLOW_NEOS_CANNOT_ATTACK
/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define ELEMENTAL_HERO_GLOW_NEOS_DIRECT_ATTACK_MARK ZONE_MARK_GLOW_NEOS_DIRECT_ATTACK

u8 ElementalHeroGlowNeos_CanDeclareAttack(const struct DuelCard *zone);
u8 ElementalHeroGlowNeos_CanAttackDirectly(const struct DuelCard *zone);
void ElementalHeroGlowNeos_ClearTurnMarksAtEndPhase(void);

#endif /* GUARD_ELEMENTAL_HERO_GLOW_NEOS_H */
