#include "global.h"

__attribute__((section(".text_80595A4")))
void MPlayFadeOut(struct MusicPlayerInfo *mplayInfo, u16 speed)
{
    if (mplayInfo->ident == ID_NUMBER)
    {
        mplayInfo->ident++;
        mplayInfo->fadeOC = speed;
        mplayInfo->fadeOI = speed;
        mplayInfo->fadeOV = (64 << FADE_VOL_SHIFT);
        mplayInfo->ident = ID_NUMBER;
    }
}
asm(".align 2, 0");

__attribute__((section(".text_805963C")))
void m4aSoundMain(void) {
  SoundMain();
}
asm(".align 2, 0");

void sub_8059588(struct MusicPlayerInfo *);
__attribute__((section(".text_80597A8")))
void sub_80597A8(struct MusicPlayerInfo *p) {
  sub_8059588(p);
}
asm(".align 2, 0");
