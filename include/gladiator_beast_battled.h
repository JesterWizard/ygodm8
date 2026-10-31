#ifndef GUARD_GLADIATOR_BEAST_BATTLED_H
#define GUARD_GLADIATOR_BEAST_BATTLED_H

#include "global.h"
#include "zone_marks.h"

/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define GLADIATOR_BEAST_BATTLED_MARK ZONE_MARK_GB_BATTLED
/* Marker bit in gZoneMarks (zone_marks.h), not in unk4. */
#define GLADIATOR_BEAST_TAG_SS_MARK ZONE_MARK_GB_TAG_SUMMONED

struct DuelCard;

u8 GladiatorBeast_InBattlePhase(void);
void GladiatorBeast_MarkBattlePhaseActive(void);
void GladiatorBeast_ClearBattlePhaseActive(void);
u8 GladiatorBeast_CanActivateTagOutEffect(const struct DuelCard *zone);
u8 GladiatorBeast_HasOtherMonsterInDeck(u16 excludeId);
u8 GladiatorBeast_CanActivateDeckTagOut(u16 cardId, struct DuelCard *zone);
u8 GladiatorBeast_CanActivateDeckTagOutTwo(u16 cardId, struct DuelCard *zone);
void GladiatorBeast_ActivateDeckTagOut(struct DuelCard *self, u16 selfCardId);
u8 GladiatorBeast_CanActivateTagOutDraw(u16 cardId, struct DuelCard *zone);
void GladiatorBeast_ActivateDeckTagOutDraw(struct DuelCard *self, u16 selfCardId);
void GladiatorBeast_ActivateDeckTagOutTwo(struct DuelCard *self, u16 selfCardId);
void GladiatorBeast_MarkTagSummonedZone(u16 cardId);
void GladiatorBeast_TryTagSummonTriggers(struct DuelCard *zone);
void ApplyGladiatorBeastTagOutStatBoostToCardInfo(const struct DuelCard *zone);
u8 GladiatorBeast_ZoneBattledThisBattlePhase(const struct DuelCard *zone);
void ApplyGladiatorBeastBattledMarks(void);
void ApplyGladiatorBeastPermanentBattleEffects(void);
u8 GladiatorBeast_DeckHasTwoDifferentGladiatorBeasts(u16 excludeId);
void GladiatorBeast_SpecialSummonTwoFromDeck(u16 excludeId);
void ClearGladiatorBeastBattledMarks(void);
u16 GladiatorBeast_GetCopiedEffectCardId(const struct DuelCard *zone);

#endif /* GUARD_GLADIATOR_BEAST_BATTLED_H */
