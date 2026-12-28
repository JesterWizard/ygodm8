#include "global.h"
#include "gba/syscall.h"
#include "packed_data.h"

#ifdef PACK_DATA

#define FRAME_KINDS 18

extern const u32 gPackedSpriteTiles[][8];
extern const u16 gPackedSpriteFrames[][16];
extern const u16 gPackedSpriteSheets[][FRAME_KINDS];

void CopyPackedSpriteFrame(unsigned spriteId, u8 frame, u8 *dest) {
  const u16 *tiles = gPackedSpriteFrames[gPackedSpriteSheets[spriteId][frame]];
  u32 row, col, i;

  /* A row of the frame is 4 tiles; object VRAM rows are 32 tiles apart. */
  for (row = 0; row < 4; row++, dest += 0x400) {
    u32 *out = (u32 *)dest;
    for (col = 0; col < 4; col++) {
      const u32 *tile = gPackedSpriteTiles[*tiles++];
      for (i = 0; i < 8; i++)
        *out++ = tile[i];
    }
  }
}

/* Retail never unpacks straight to VRAM, so it has no stub for this call. */
asm("\t.text\n"
    "\t.align 2\n"
    "\t.global LZ77UnCompVram\n"
    "\t.thumb_func\n"
    "LZ77UnCompVram:\n"
    "\tswi 0x12\n"
    "\tbx lr\n");

#endif
