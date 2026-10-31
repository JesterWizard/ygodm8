#ifndef GUARD_CANNOT_ATTACK_THIS_TURN_H
#define GUARD_CANNOT_ATTACK_THIS_TURN_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define DUEL_CANNOT_ATTACK_THIS_TURN_MARK ZONE_MARK_CANNOT_ATTACK_THIS_TURN

u8 CannotAttackThisTurn_CanDeclareAttack(const struct DuelCard *zone);
void CannotAttackThisTurn_ClearMarksAtEndPhase(void);

#endif /* GUARD_CANNOT_ATTACK_THIS_TURN_H */
