#include "global.h"

// MPlayContinue (MP2K MPlayContinue) matches only in its own TU under
// old_agbcc -O2 (see the per-file rule in the Makefile); the rest of
// the code_80584B4 TU is built with agbcc -O1, where clearing the
// PAUSE bit folds to a shift pair instead of the pooled mask load.
//
// Retail keeps ident in r3 across the compare (cf. MPlayFadeOut,
// where r1 holds the second argument); agbcc and old_agbcc both
// allocate the ident temporary to r1, so pin it to r3. The remaining
// allocation (this in r2, ID_NUMBER in r0, mask in r1) then follows
// naturally, as it does for the register-pinned locals in
// ply_pend in code_80584B4.c.
__attribute__((section(".text_8059588")))
void MPlayContinue (struct MusicPlayerInfo *mplayInfo)
{
  register u32 ident asm("r3");

  ident = mplayInfo->ident;
  if (ident == ID_NUMBER)
    mplayInfo->status &= ~MUSICPLAYER_STATUS_PAUSE;
}

