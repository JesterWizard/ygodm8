#ifndef GUARD_DESTINY_HERO_DOOM_LORD_H
#define GUARD_DESTINY_HERO_DOOM_LORD_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define DESTINY_HERO_DOOM_LORD_CANNOT_ATTACK_MARK ZONE_MARK_DOOM_LORD_CANNOT_ATTACK

u8 DestinyHeroDoomLord_CanDeclareAttack(const struct DuelCard *zone);
void DestinyHeroDoomLord_ClearAttackLockAtEndPhase(void);
void DestinyHeroDoomLord_OnBanishOpponentMonster(u16 cardId, u8 oppFixedDuelist);
void TryApplyDestinyHeroDoomLordStandbyReturn(void);

#endif /* GUARD_DESTINY_HERO_DOOM_LORD_H */
