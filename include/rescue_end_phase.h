#ifndef GUARD_RESCUE_END_PHASE_H
#define GUARD_RESCUE_END_PHASE_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define RESCUE_SUMMON_END_PHASE_MARK ZONE_MARK_RESCUE_END_PHASE

void RescueEndPhase_StampSummonedMonster(struct DuelCard *zone);
void TryApplyRescueEndPhaseDestroy(void);

#endif /* GUARD_RESCUE_END_PHASE_H */
