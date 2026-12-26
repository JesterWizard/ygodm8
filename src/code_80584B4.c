#include "global.h"

void sub_8058760 (void);
void sub_80587E0 (void);
void sub_805882C (void);

// Copies len bytes from src to dst after setting the WAITCNT
// SRAM access bits (bits 0-1) to 3. Placed in its own section so
// it lands at 0x080587A0 between the still-asm helpers in
// asm/code_80584B4.s (see ldscript.ld).
__attribute__((section(".text_80587A0")))
void sub_80587A0 (u8 *src, u8 *dst, int len)
{
  *(u16 *)0x04000204 = (*(u16 *)0x04000204 & 0xFFFC) | 3;
  while (len--)
    *dst++ = *src++;
}

// Copies the two small RAM-resident sound helpers (sub_8058760 and
// sub_80587E0) into EWRAM and installs their Thumb pointers at
// 0x020245AC / 0x020245B0, then sets WAITCNT SRAM/ROM access bits.
// Function addresses carry the Thumb bit, so ^ 1 gives the even
// address to copy from. This TU is built at -O1 (see Makefile).
void sub_805882C (void) {
  u16 *src;
  u16 *dst;
  u16 i;

  src = (u16 *)sub_8058760;
  src = (u16 *)((u32)src ^ 1);
  dst = (u16 *)0x0201F0D0;
  i = ((u32)sub_80587A0 - (u32)sub_8058760) >> 1;
  while (i) {
    *dst++ = *src++;
    i--;
  }
  *(u32 *)0x020245AC = 0x0201F0D1;

  src = (u16 *)sub_80587E0;
  src = (u16 *)((u32)src ^ 1);
  dst = (u16 *)0x0201F030;
  i = ((u32)sub_805882C - (u32)sub_80587E0) >> 1;
  while (i) {
    *dst++ = *src++;
    i--;
  }
  *(u32 *)0x020245B0 = 0x0201F031;

  *(u16 *)0x04000204 = (*(u16 *)0x04000204 & 0xFFFC) | 3;
}
