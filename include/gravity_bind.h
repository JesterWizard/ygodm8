#ifndef GUARD_GRAVITY_BIND_H
#define GUARD_GRAVITY_BIND_H

#define TRAP_GRAVITY_BIND 27

u8 IsActivatedGravityBindZone(const struct DuelCard *zone);
u8 GravityBind_ShouldActivateTrapOnAttack(const struct DuelCard *trapZone, u16 attackerCardId);
void EffectGravityBind(void);

#endif // GUARD_GRAVITY_BIND_H
