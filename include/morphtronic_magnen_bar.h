#ifndef GUARD_MORPHTRONIC_MAGNEN_BAR_H
#define GUARD_MORPHTRONIC_MAGNEN_BAR_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define MORPHTRONIC_MAGNEN_BAR_NO_ATTACK_MARK ZONE_MARK_MAGNEN_BAR_NO_ATTACK

u8 MorphtronicMagnenBar_CanDeclareAttack(const struct DuelCard *zone);
void MorphtronicMagnenBar_ClearAttackMarksAtEndPhase(void);

#endif /* GUARD_MORPHTRONIC_MAGNEN_BAR_H */
