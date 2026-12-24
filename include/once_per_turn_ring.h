#ifndef GUARD_ONCE_PER_TURN_RING_H
#define GUARD_ONCE_PER_TURN_RING_H

/* Pulsing outline on field and hand cards whose monster effect works once per turn. */
struct DuelCard;

void OncePerTurnRing_Apply(u8 *tilePtr, const struct DuelCard *card);
void OncePerTurnRing_OnVBlank(void);

#endif // GUARD_ONCE_PER_TURN_RING_H
