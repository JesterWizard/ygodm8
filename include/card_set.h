#ifndef GUARD_CARD_SET_H
#define GUARD_CARD_SET_H

#include "gba/types.h"
#include "constants/card_sets.h"

// Whether the player can collect the card under gRuntimeConfig.card_set.
u8 Card_IsCollectible(u16 cardId);
// Collectible cards plus tokens, which effects create under every set.
u8 Card_IsInActiveSet(u16 cardId);

// The custom cards obtainable under gRuntimeConfig.card_set, in card id order.
u16 CardSet_CustomCount(void);
const u16 *CardSet_CustomCards(void);

#endif // GUARD_CARD_SET_H
