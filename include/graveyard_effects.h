#ifndef GUARD_GRAVEYARD_EFFECTS_H
#define GUARD_GRAVEYARD_EFFECTS_H

#include "global.h"

#define PENDING_GRAVEYARD_DRAW_NONE 0xFF

extern u8 gDeferGraveyardDrawBattleResolve;
extern u8 gPendingGraveyardDrawFixedDuelist;
extern u8 gGraveyardSendWasFromField;

void NoteGraveyardMonsterSend(struct DuelCard *zone);
void MarkGraveyardSendFromField(void);
u8 CardDefersGraveyardEffectUntilBattleFinish(u16 cardId);
void FinishGraveyardDrawBattleResolve(void);

#endif
