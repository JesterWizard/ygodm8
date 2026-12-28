#ifndef GUARD_TITLE_MODS_H
#define GUARD_TITLE_MODS_H

#include "gba/types.h"

/* The video sets this before restarting, so the splash screens are skipped.
 * tools/mods/build_intro_video.py has the same value. */
#define INTRO_VIDEO_MAGIC 0x31445649

extern u32 gIntroVideoMagic;
extern u8 gIntroVideoPlayed;

void LoadCustomTitleBackground(void);
void ResetTitleVideoTimer(void);
void TickTitleVideoTimer(void);

#endif
