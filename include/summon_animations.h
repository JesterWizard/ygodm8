#ifndef GUARD_SUMMON_ANIMATIONS_H
#define GUARD_SUMMON_ANIMATIONS_H

/* Does nothing for a card without full art. */
void PlaySummonAnimation(u16 cardId);
bool8 HasSummonAnimation(u16 cardId);

#endif
