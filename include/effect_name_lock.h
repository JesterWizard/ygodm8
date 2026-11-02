#ifndef GUARD_EFFECT_NAME_LOCK_H
#define GUARD_EFFECT_NAME_LOCK_H

#include "gba/types.h"

/* Per-turn name lock: "you cannot activate cards, or the effects of cards, with that name for the rest of this turn"
 * (Sangan, Witch of the Black Forest; SK_SEARCH "lock_name"). gNameLockCardId holds one card id per fixed duelist
 * (DUEL_PLAYER, DUEL_OPPONENT); a second Set for the same duelist overwrites the first. Storage is in asm/ram_map_ewram.s;
 * the module is src_custom/effect_system/effect_name_lock.c. */

/* Locks cardId for fixedDuelist until the turn boundary. */
void NameLock_Set(u8 fixedDuelist, u16 cardId);
/* The card id locked for fixedDuelist (CARD_NONE when none). Used to restore a lock a failed search must not have changed. */
u16 NameLock_LockedCardId(u8 fixedDuelist);
/* TRUE while fixedDuelist cannot activate cardId. FALSE for CARD_NONE or a fixedDuelist above DUEL_OPPONENT. */
u8 NameLock_IsLocked(u8 fixedDuelist, u16 cardId);
/* Turn boundary (TryActivatingTurnEffects): clears both duelists' locks. */
void NameLock_OnTurnBoundary(void);
/* Duel start (InitBoard): clears both duelists' locks. */
void NameLock_ResetDuelState(void);

#endif // GUARD_EFFECT_NAME_LOCK_H
