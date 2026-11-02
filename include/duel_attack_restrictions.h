#ifndef GUARD_DUEL_ATTACK_RESTRICTIONS_H
#define GUARD_DUEL_ATTACK_RESTRICTIONS_H

#include "gba/types.h"
#include "duel.h"

enum DuelAttackRestrictionBit {
  DUEL_ATTACK_RESTRICT_SORL = 1 << 0,
  /* bit 1 was Gravity Bind; it is a RULE grant now (effect_scripts.c) */
  DUEL_ATTACK_RESTRICT_LEVEL_LIMIT_AREA_B = 1 << 2,
  DUEL_ATTACK_RESTRICT_NO_ATTACK_ON_SUMMON_TURN = 1 << 3, /* NO_ATTACK_ON_SUMMON_TURN global rule (Vengeful Bog Spirit) */
  DUEL_ATTACK_RESTRICT_WALL_OF_REVEALING_LIGHT = 1 << 4,
};

extern u8 gDuelAttackRestrictionsActive;

void Duel_ResetAttackRestrictions(void);
void Duel_RefreshAttackRestrictions(void);
u8 Duel_CanMonsterDeclareAttack(const struct DuelCard *zone);
u8 Duel_CanMonsterDeclareAttackWithCachedRestrictions(const struct DuelCard *zone);

#endif // GUARD_DUEL_ATTACK_RESTRICTIONS_H
