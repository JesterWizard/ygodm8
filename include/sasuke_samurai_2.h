#ifndef GUARD_SASUKE_SAMURAI_2_H
#define GUARD_SASUKE_SAMURAI_2_H

#include "global.h"

/* PG21: the Trap lock check the activation paths read (the timed NO_TRAPS lock, effect_timed_locks.c). */
u8 SasukeSamurai2_AreInactiveBackrowTrapsBlocked(void);

#endif // GUARD_SASUKE_SAMURAI_2_H
