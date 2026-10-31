#ifndef GUARD_ANCIENT_GEAR_TANKER_H
#define GUARD_ANCIENT_GEAR_TANKER_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define ANCIENT_GEAR_PIERCE_MARK ZONE_MARK_AG_PIERCE

void AncientGearTanker_MarkControllerPierce(u8 fixedDuelist);
u8 AncientGearMonsterHasPierceMark(const struct DuelCard *zone);

#endif /* GUARD_ANCIENT_GEAR_TANKER_H */
