#ifndef GUARD_PACK_SHOP_H
#define GUARD_PACK_SHOP_H

#include "gba/types.h"

#define NUM_CARD_PACKS 16

struct CardPack {
  const u8 *art;
  const u16 *cards;
  const u8 *name;
  u16 price;
  u8 numCards;
  u8 stock;
};

extern const struct CardPack gCardPacks[NUM_CARD_PACKS];

#endif
