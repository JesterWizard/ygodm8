#ifndef GUARD_THE_DARK_DOOR_H
#define GUARD_THE_DARK_DOOR_H

#include "global.h"

u8 IsTheDarkDoorActiveOnField(void);
u8 IsActivatedTheDarkDoorZone(const struct DuelCard *zone);
void EffectTheDarkDoor(void);

#endif // GUARD_THE_DARK_DOOR_H
