#include "global.h"

struct Unk8DF8114_6C60 {
  s8 unk0;
  s8 unk1;
  u8 unk2;
  u8 unk3;
  u8 filler4[3];
  u8 unk7;
  u8 unk9;
  u8 filler9[41];
  u16 unk32;
  u8 filler34[310];
  u16 unk16A;
};
struct Unk8DF7FD4Data_6C60 {
  u16 unk0;
  u16 unk2;
  u16 unk4;
};
struct Unk8DF7FD4_6C60 {
  u8 unk0;
  u8 unk1;
  u8 filler2[2];
  struct Unk8DF7FD4Data_6C60 *unk4;
};

extern struct Unk8DF8114_6C60 *gUnk_8DF8114;
extern struct Unk8DF7FD4_6C60 *gUnk_8DF7FD4[];
extern u16 gOamBuffer[];
extern const char *g8DF8030[];
u32 strlen(const char *);

// The inline (t = gUnk_8DF8114) assignment in the first loop2 store is
// load-bearing: it makes the &gUnk_8DF8114 load happen inside that
// store's rhs expansion (after the dest address and table-base loads),
// so the loop2 address pseudo dies there, conflicts with r4-r7, spills
// across strlen from r2, and the S temp lands in r3 with no reload, as
// in retail. A plain t assignment before the stores is scheduled first
// and allocates r5 with no spill.
__attribute__((section(".text_8006C60")))
void DrawNamingScreenScrollIndicators (void)
{
  struct Unk8DF8114_6C60 *s;
  struct Unk8DF8114_6C60 *t;
  u16 ip;
  u16 i;

  ip = 0x15;
  if (gUnk_8DF8114->unk7 == gUnk_8DF7FD4[12][gUnk_8DF8114->unk9].unk0) {
    gUnk_8DF8114->unk7 = 0;
    gUnk_8DF8114->unk9++;
  } else {
    gUnk_8DF8114->unk7++;
  }
  if (gUnk_8DF7FD4[12][gUnk_8DF8114->unk9].unk0 == 0)
    gUnk_8DF8114->unk9 = 0;
  for (i = 0; i < gUnk_8DF7FD4[12][gUnk_8DF8114->unk9].unk1; i++, ip++) {
    s = gUnk_8DF8114;
    if (s->unk16A && s->unk32 != 5) {
      ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[12][s->unk9].unk4[i].unk0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[12][s->unk9].unk4[i].unk2;
      ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[12][s->unk9].unk4[i].unk4 | 0x400;
    } else {
      ((u16 (*)[4])gOamBuffer)[ip][0] = 0xA0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = 0xF0;
      ((u16 (*)[4])gOamBuffer)[ip][2] = 0xC00;
    }
  }
  for (i = 0; i < gUnk_8DF7FD4[13][gUnk_8DF8114->unk9].unk1; i++, ip++) {
    if (gUnk_8DF8114->unk16A + 154 < strlen(g8DF8030[gUnk_8DF8114->unk32]) / 2) {
      ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[13][(t = gUnk_8DF8114)->unk9].unk4[i].unk0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[13][t->unk9].unk4[i].unk2;
      ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[13][t->unk9].unk4[i].unk4 | 0x400;
    } else {
      ((u16 (*)[4])gOamBuffer)[ip][0] = 0xA0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = 0xF0;
      ((u16 (*)[4])gOamBuffer)[ip][2] = 0xC00;
    }
  }
}
