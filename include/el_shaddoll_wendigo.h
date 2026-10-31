#ifndef GUARD_EL_SHADDOLL_WENDIGO_H
#define GUARD_EL_SHADDOLL_WENDIGO_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define EL_SHADDOLL_WENDIGO_BATTLE_PROTECT_MARK ZONE_MARK_WENDIGO_BATTLE_PROTECT

u8 ElShaddollWendigo_PreventsBattleDestroy(const struct DuelCard *zone);
void ElShaddollWendigo_ClearTurnMarks(void);
void ElShaddollWendigo_EnsureInit(void);

#endif /* GUARD_EL_SHADDOLL_WENDIGO_H */
