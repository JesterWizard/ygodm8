#ifndef GUARD_ARCANA_FORCE_COIN_H
#define GUARD_ARCANA_FORCE_COIN_H

#include "global.h"

struct DuelCard;

/* Heads=1. Tails must not be 2 — InitMonsterZone marks Special Summons with unk4=2. */
#define ARCANA_FORCE_COIN_HEADS 1
#define ARCANA_FORCE_COIN_TAILS 3

static inline u8 ArcanaForce_CoinPending(const struct DuelCard *zone)
{
  if (zone == NULL)
    return FALSE;
  return zone->unk4 != ARCANA_FORCE_COIN_HEADS
      && zone->unk4 != ARCANA_FORCE_COIN_TAILS;
}

/* Stores coin on zone and shows a Heads/Tails duel popup (skipped when gHideEffectText). */
void ArcanaForce_SetCoin(struct DuelCard *zone, u8 heads);

/* The result of an Arcana Force "When this card is Summoned, toss a coin" coin (TRUE = heads). controllerFixed is the summoned
 * card's fixed duelist, cardId the card. With an active, not negated Light Barrier on controllerFixed the result is chosen, not
 * tossed: the player on a prompt, the AI (or a hidden prompt) with the side that favours that card. Otherwise one RandRangeU8
 * toss. Shows no popup: the caller announces. */
u8 ArcanaForce_SummonCoinHeads(u8 controllerFixed, u16 cardId);

/* TRUE when cardId's name contains "Arcana Force" (the Light Barrier summon-coin rule covers these cards). */
u8 ArcanaForce_IsArcanaForceCard(u16 cardId);

/* SK_COIN of an ON_SUMMON row (effect_scripts.c): ArcanaForce_SummonCoinHeads, then the popup. TRUE = heads. */
u8 ArcanaForce_SkeletonSummonCoinHeads(u8 controllerFixed, u16 cardId);

/* Popup only — for flips that do not store on the zone. */
void ArcanaForce_AnnounceCoinResult(u16 cardId, u8 heads);

/* Sets gActiveEffect to zone, then Activate*() — for on-summon when permanent scan
 * did not run (Special Summon helper) or as a no-op backup after NS permanent. */
void ArcanaForce_RunSummonCoinIfPending(struct DuelCard *zone, u16 cardId,
                                        void (*activate)(void));

void TryArcanaForceOnSummonCoinHooks(struct DuelCard *zone);

#endif /* GUARD_ARCANA_FORCE_COIN_H */
