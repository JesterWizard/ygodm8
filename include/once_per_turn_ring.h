#ifndef GUARD_ONCE_PER_TURN_RING_H
#define GUARD_ONCE_PER_TURN_RING_H

/* Pulsing outline on field and hand cards whose monster effect works once per turn. */
void OncePerTurnRing_Apply(u8 *tilePtr, u16 cardId);
void OncePerTurnRing_OnVBlank(void);

#endif // GUARD_ONCE_PER_TURN_RING_H
