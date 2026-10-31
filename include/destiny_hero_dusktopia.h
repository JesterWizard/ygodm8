#ifndef GUARD_DESTINY_HERO_DUSKTOPIA_H
#define GUARD_DESTINY_HERO_DUSKTOPIA_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define DESTINY_HERO_DUSKTOPIA_PROTECT_MARK ZONE_MARK_DUSKTOPIA_PROTECT

u8 DestinyHeroDusktopia_PreventsBattleDestroy(const struct DuelCard *zone);
void ApplyDestinyHeroDusktopiaNoBattleDamage(void);
void TryClearDestinyHeroDusktopiaProtectionEndPhase(void);

#endif /* GUARD_DESTINY_HERO_DUSKTOPIA_H */
