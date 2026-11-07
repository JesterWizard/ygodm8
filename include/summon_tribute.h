#ifndef GUARD_SUMMON_TRIBUTE_H
#define GUARD_SUMMON_TRIBUTE_H

extern u8 gPendingSummonTributeCount;
extern u16 gPendingTributeSummonCardId;
extern u8 gDoubleCostonDarkBonusPaid;

/* The tribute summon record (asm/ram_map_ewram.s): the cards paid for the current Tribute Summon and the units paid. */
#define TRIBUTE_SUMMON_RECORD_MAX 3
extern u16 gTributeSummonTributedIds[TRIBUTE_SUMMON_RECORD_MAX];
extern u8 gTributeSummonTributedCount;

void RecordPendingSummonTributeCount(void);
void SetPendingSummonTributeCount(u8 tributeCount);
void ClearPendingSummonTributeCount(void);
u8 GetPendingSummonTributeCount(void);
void SetPendingTributeSummonCardId(u16 cardId);
void ClearPendingTributeSummonCardId(void);
u16 GetPendingTributeSummonCardId(void);
u8 PendingTributeSummonStillUnpaid(void);
u16 ResolveTributeSummonTarget(void);
void ClearDoubleCostonDarkBonusPaid(void);
void RecordDoubleCostonDarkBonusPaid(u8 bonusPaid);
u8 GetDoubleCostonDarkBonusPaid(void);
void TributeSummonRecord_Reset(void);
void TributeSummonRecord_Add(u16 cardId, u8 units);
u8 TributeSummonRecord_Count(void);
u16 TributeSummonRecord_CardId(u8 index);

#endif // GUARD_SUMMON_TRIBUTE_H
