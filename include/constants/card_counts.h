#ifndef GUARD_CONSTANTS_CARD_COUNTS_H
#define GUARD_CONSTANTS_CARD_COUNTS_H

#include "mods.h"

#if MOD_CUSTOM_CARDS
#define NUM_TOTAL_CARDS                         0x0322
#define NUM_CUSTOM_CARDS                        0x0001
#else
#define NUM_TOTAL_CARDS                         0x0321
#define NUM_CUSTOM_CARDS                        0x0000
#endif
#define CUSTOM_CARD_QTY_BYTES                   0x0200

#endif // GUARD_CONSTANTS_CARD_COUNTS_H
