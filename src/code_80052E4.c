#include "global.h"

extern u16 gOamBuffer[];
extern u16 gUnk_8DF79F8[];

struct SprData {
  u16 a;
  u16 b;
  u16 c;
};

struct SprEntry {
  unsigned char unk0;
  unsigned char unk1;
  u16 unk2;
  struct SprData *unk4;
};

extern struct SprEntry *gUnk_8DF7940[];

extern struct Unk_8DF7A28_52E4 {
  u16 unk0;
  unsigned char unk2;
  unsigned char unk3[13];
  unsigned char filler10[3];
  unsigned char unk13[16];
  unsigned char unk23;
  unsigned char unk24;
} *gUnk_8DF7A28;

// The *(gOamBuffer + oamIndex * 4 + k) dereference forms (rather than
// subscripting) are load-bearing: they make loop.c create the
// oamIndex*8 / gOamBuffer giv pseudos that land in r9 (sb), and the
// spilled first-entry pointer at [sp, #8], matching retail.
__attribute__((section(".text_80052E4")))
void sub_80052E4 (unsigned char arg0) {
  unsigned char oamIndex;
  unsigned char i;
  unsigned char j;

  oamIndex = 4;
  for (i = 0; i <= 12; i++) {
    if (gUnk_8DF7A28->unk3[i] == gUnk_8DF7940[i][gUnk_8DF7A28->unk13[i]].unk0) {
      gUnk_8DF7A28->unk3[i] = 0;
      gUnk_8DF7A28->unk13[i]++;
      if (gUnk_8DF7A28->unk13[i] > 6)
        gUnk_8DF7A28->unk13[i] = 0;
    } else {
      gUnk_8DF7A28->unk3[i]++;
    }
    if ((gUnk_8DF79F8[arg0] >> i) & 1) {
      for (j = 0; j < gUnk_8DF7940[i][gUnk_8DF7A28->unk13[i]].unk1; j++, oamIndex++) {
        *(gOamBuffer + oamIndex * 4) = gUnk_8DF7940[i][gUnk_8DF7A28->unk13[i]].unk4[j].a | 0x400;
        *(gOamBuffer + oamIndex * 4 + 1) = gUnk_8DF7940[i][gUnk_8DF7A28->unk13[i]].unk4[j].b;
        *(gOamBuffer + oamIndex * 4 + 2) = gUnk_8DF7940[i][gUnk_8DF7A28->unk13[i]].unk4[j].c | 0x9610;
      }
    } else {
      for (j = 0; j < gUnk_8DF7940[i][gUnk_8DF7A28->unk13[i]].unk1; j++, oamIndex++) {
        *(gOamBuffer + oamIndex * 4) = 0xA0;
        *(gOamBuffer + oamIndex * 4 + 1) = 0xF0;
        *(gOamBuffer + oamIndex * 4 + 2) = 0xC00;
      }
    }
  }
}
