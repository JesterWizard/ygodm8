#include "global.h"

// Unreferenced empty callback stub (twin of sub_8024324, which is used as
// the default entry in the duel callback table at 0x08E010A4 in data5.s).
// Retail body is a lone `bx lr` in a 4-byte slot at 0x08024328..0x0802432B
// (zero padding after it, as for sub_8024324 at 0x08024324).
void sub_8024328(void)
{
}

extern u8 g3001078[];

struct Unk080C19D8Entry {
    u8 *ptr;
    u32 len;
};
extern struct Unk080C19D8Entry g80C19D8[];

// Copies bytes from the sequential IWRAM buffer at g3001078 out through
// each destination pointer in the NULL-terminated segment table at
// 0x080C19D8, advancing through the buffer by each segment's length.
// Placed in its own section so it lands at 0x080243CC between the
// still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text_80243CC")))
void sub_80243CC(void)
{
    u8 *src = g3001078;
    s32 i;
    u8 *dst;
    u32 len;
    for (i = 0; g80C19D8[i].ptr != 0; i++) {
        dst = g80C19D8[i].ptr;
        len = g80C19D8[i].len;
        while (len != 0) {
            *dst++ = *src++;
            len--;
        }
    }
}
