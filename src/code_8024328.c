#include "global.h"

// Unreferenced empty callback stub (twin of sub_8024324, which is used as
// the default entry in the duel callback table at 0x08E010A4 in data5.s).
// Retail body is a lone `bx lr` in a 4-byte slot at 0x08024328..0x0802432B
// (zero padding after it, as for sub_8024324 at 0x08024324).
void sub_8024328(void)
{
}

extern u8 g3000C78[];

struct Unk80C1A68Entry {
  u8 *data;
  u32 size;
};

extern struct Unk80C1A68Entry g80C1A68[];

// Copies each entry's bytes from the ROM table at 0x080C1A68 into the
// IWRAM buffer at 0x03000C78, stopping at the first entry with a NULL
// data pointer. Placed in its own section so it lands at 0x08024414
// between the still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text2_8024414")))
void sub_8024414(void)
{
  u8 *dst = g3000C78;
  s32 i;
  for (i = 0; g80C1A68[i].data != 0; i++) {
    u8 *src = g80C1A68[i].data;
    u32 len = g80C1A68[i].size;
    while (len != 0) {
      *dst++ = *src++;
      len--;
    }
  }
}
