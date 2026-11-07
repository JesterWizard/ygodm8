#ifndef GUARD_TRIBUTE_SUMMON_MARKS_H
#define GUARD_TRIBUTE_SUMMON_MARKS_H

#include "global.h"

extern u8 gTributeSummonedMonsterMaskOpponentRow;
extern u8 gTributeSummonedMonsterMaskPlayerRow;

/* Tribute-Summoned mark per fixed monster zone (src_custom/tribute_summon_marks.c). */
void TributeMark_ClearAll(void);
void TributeMark_ClearZone(struct DuelCard *zone);
void TributeMark_TransferZone(struct DuelCard *dst, struct DuelCard *src);
void TributeMark_OnMonsterPlacement(struct DuelCard *zone);
void TributeMark_MarkTributeSummonedMonster(u16 cardId);
u8 TributeMark_WasTributeSummoned(struct DuelCard *zone);
/* The trap window's attacker (gTrapEffectData origin) was Tribute Summoned: the attack-window gate of EFFECT_FLAG_ATTACKER_TRIBUTE. */
u8 TributeMark_AttackerIsTributeSummoned(void);

#endif // GUARD_TRIBUTE_SUMMON_MARKS_H
