#ifndef GUARD_EFFECT_TIMED_WATCH_H
#define GUARD_EFFECT_TIMED_WATCH_H

#include "global.h"

/* SK_TIMED_WATCH (PG42, Deck Destruction Virus): for the watched (opponent) duelist's next turns, every card it draws that is a
 * monster with ATK at or below atkMax is sent to its Graveyard as it reaches the hand (EffectTimedWatch_OnCardDrawn, from
 * TryDrawingCard__Replacement). The watch ends at the End Phase of the watched duelist's last turn (EffectTimedWatch_OnEndPhase,
 * from TryActivatingTurnEffects__Replacement), so turns counts the watched duelist's End Phases still to come.
 * Storage: gEffectDrawWatch (asm/ram_map_ewram.s), reset at duel start and kept in the AI simulation's backup. */

#define EFFECT_DRAW_WATCH_SLOTS 3

struct EffectDrawWatch {
  u8 fixedDuelist;  /* the duelist whose draws the watch sees */
  u8 turns;         /* End Phases of fixedDuelist still to come (0 = empty slot) */
  u16 atkMax;       /* a drawn monster with ATK <= atkMax is sent to the Graveyard */
  u16 cardId;       /* the card that started the watch (named in its popup) */
};

extern struct EffectDrawWatch gEffectDrawWatch[EFFECT_DRAW_WATCH_SLOTS];

/* Starts a watch for fixedDuelist for turns End Phases. A full table replaces the slot with the fewest turns left. */
void EffectTimedWatch_Start(u8 fixedDuelist, u8 turns, u16 atkMax, u16 cardId);
/* A card reached the hand of fixedDuelist (zone is its hand zone): a matching monster is sent to the Graveyard. */
void EffectTimedWatch_OnCardDrawn(u8 fixedDuelist, struct DuelCard *zone);
/* The End Phase of endedFixedDuelist: its watches lose a turn, and a watch with none left ends. */
void EffectTimedWatch_OnEndPhase(u8 endedFixedDuelist);
/* Clears every slot (duel start). */
void EffectTimedWatch_ResetAll(void);

#endif // GUARD_EFFECT_TIMED_WATCH_H
