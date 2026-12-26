#include "global.h"

// Unreferenced empty callback stub (twin of sub_8024324, which is used as
// the default entry in the duel callback table at 0x08E010A4 in data5.s).
// Retail body is a lone `bx lr` in a 4-byte slot at 0x08024328..0x0802432B
// (zero padding after it, as for sub_8024324 at 0x08024324).
void sub_8024328(void)
{
}

// One entry of the chunk tables in ROM at 0x080C18BC+ (data4.s blob
// gC18BC): a source buffer and its byte length. Tables end with a
// NULL data pointer. sub_8024384's table is at 0x080C1948 (g80C1948
// in ldscript.ld, inside the gC18BC blob).
struct UnkChunk
{
    u8 *data;
    u32 len;
};

extern u8 g3000C78[];
extern struct UnkChunk g80C1948[];

// Concatenates every chunk of the table at 0x080C1948, in order, into
// the IWRAM buffer at g3000C78 (0x03000C78). Duel callback table entry
// (data5.s gUnk_8E010A4[3]); sibling helpers scatter/gather between
// the same buffers with neighbouring tables (sub_80243CC etc.).
// Placed in its own section so it lands at 0x08024384 between the
// still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text2sub8024384")))
void sub_8024384(void)
{
    u8 *dst = g3000C78;
    s32 i;

    for (i = 0; g80C1948[i].data != NULL; i++) {
        u8 *src = g80C1948[i].data;
        u32 len = g80C1948[i].len;

        while (len != 0) {
            *dst++ = *src++;
            len--;
        }
    }
}
