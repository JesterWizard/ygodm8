#ifndef GUARD_AMAZONESS_QUEEN_H
#define GUARD_AMAZONESS_QUEEN_H

#include "global.h"

/* Amazoness Empress: other Amazoness you control cannot be destroyed by battle.
 * (Amazoness Queen's own grant is a RULE entry, not this check.) */
u8 AmazonessEmpress_PreventsBattleDestroy(const struct DuelCard *zone);

#endif /* GUARD_AMAZONESS_QUEEN_H */
