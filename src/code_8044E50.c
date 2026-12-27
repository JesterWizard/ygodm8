#include "global.h"

//palette effects (palette_util.c)?
//see ProcessGodCardsTurnToStoneScene
// Retail callers here pass/return full-width values: there is no s16
// narrowing around the fix_mul/fix_div calls in this TU.
int fix_mul (int, int);
int fix_div (int, int);


void ConvertPaletteRangeToTintedGrayscale (unsigned short* arg0, unsigned short arg1, unsigned short arg2) {
  unsigned short b = arg2;
  unsigned short c = arg1;
  arg0 += c;
  for (; c <= b; arg0++, c++) {
    unsigned char r1 = *arg0 & 31;
    unsigned char r3 = (*arg0 & 0x3E0) >> 5;
    unsigned char r2 = (*arg0 & 0x7C00) >> 10;
    unsigned short a = (unsigned)(r1 * 77 + r3 * 151 + r2 * 28) / 256;
    *arg0 = (a * 15 >> 4) | (a * 200 >> 8) << 5 | (a * 145 >> 8) << 10;
  }
}
// Darkens each palette entry in arg1..arg2 (inclusive) by arg3/16
// per component. Declaration order is load-bearing: it puts the
// spilled copies at [sp] (b) and [sp, #4] (fade) as in retail.
// Placed in its own section so it lands at 0x08044EC8 after
// ConvertPaletteRangeToTintedGrayscale's .text and before the still-asm helpers in
// asm/code_803F02C.s (see ldscript.ld).
__attribute__((section(".text_8044EC8")))
void DarkenPaletteRange (unsigned short* arg0, unsigned short arg1, unsigned short arg2, int arg3) {
  unsigned short b = arg2;
  unsigned char fade = arg3;
  unsigned short c = arg1;
  arg0 += c;
  for (; c <= b; arg0++, c++) {
    unsigned char r5 = *arg0 & 31;
    unsigned char r6 = (*arg0 & 0x3E0) >> 5;
    unsigned char r4 = (*arg0 & 0x7C00) >> 10;
    *arg0 = (unsigned char)(r5 - fix_mul(r5, fix_div(fade, 16))) | (unsigned char)(r6 - fix_mul(r6, fix_div(fade, 16))) << 5 | (unsigned char)(r4 - fix_mul(r4, fix_div(fade, 16))) << 10;
  }
}

/* Retail pads this function to the next 4-byte boundary with 0x0000
   rather than the assembler's default Thumb nop padding. */
__attribute__((section(".text_8044EC8")))
const unsigned short sub_8044EC8_padding = 0;
__attribute__((section(".text_804505C")))
unsigned short GetRgbLuminance (unsigned char arg0, unsigned char arg1, unsigned char arg2) {
  return (unsigned)(arg0 * 77 + arg1 * 151 + arg2 * 28) / 256;
}
__attribute__((section(".text_8045080")))
unsigned short GetGrayscaleColorFromRgb (unsigned char arg0, unsigned char arg1, unsigned char arg2) {
  unsigned short a = (unsigned)(arg0 * 77 + arg1 * 151 + arg2 * 28) / 256;
  return a |
         a << 5 |
         a << 10;
}

__attribute__((section(".text2_80451D8")))
unsigned short GetTintedGrayscaleColor (unsigned char arg0, unsigned char arg1, unsigned char arg2) {
  unsigned short a = (unsigned)(arg0 * 77 + arg1 * 151 + arg2 * 28) / 256;
  return (a * 15 >> 4) | (a * 200 >> 8) << 5 | (a * 145 >> 8) << 10;
}

/* Retail pads this function to the next 4-byte boundary with 0x0000
   rather than the assembler's default Thumb nop padding. */
__attribute__((section(".text2_80451D8")))
const unsigned short sub_80451D8_padding = 0;

// Replaces each palette entry in arg1..arg2 (inclusive) with the
// grayscale colour computed from its own RGB components. Placed in
// its own section so it lands at 0x08045220 after the still-asm
// palette helpers in asm/code_803F02C.s (.text2), before
// ClearPaletteRange (see ldscript.ld).
__attribute__((section(".text2_8045220")))
void ConvertPaletteRangeToGrayscale (unsigned short* arg0, unsigned short arg1, unsigned short arg2) {
  unsigned short b = arg2;
  unsigned short c = arg1;
  arg0 += c;
  for (; c <= b; arg0++, c++) {
    unsigned char r1 = *arg0 & 31;
    unsigned char r3 = (*arg0 & 0x3E0) >> 5;
    unsigned char r2 = (*arg0 & 0x7C00) >> 10;
    unsigned short a = (unsigned)(r1 * 77 + r3 * 151 + r2 * 28) / 256;
    *arg0 = a | (a << 5) | (a << 10);
  }
}

/* Retail pads this function to the next 4-byte boundary with 0x0000
   rather than the assembler's default Thumb nop padding. */
__attribute__((section(".text2_8045220")))
const unsigned short sub_8045220_padding = 0;

// Placed in its own section so it lands at 0x0804513C between the
// still-asm palette helpers in asm/code_803F02C.s (see ldscript.ld).
__attribute__((section(".text2")))
unsigned short GetBlackColor (void) {
  return 0;
}

// Blends each 5-bit component toward 31 by arg3/16 (full white at
// arg3 == 16). Placed after GetBlackColor in .text2 (see ldscript.ld).
__attribute__((section(".text2")))
unsigned short BlendColorToWhite (unsigned char arg0, unsigned char arg1, unsigned char arg2, unsigned char arg3) {
  if (arg3 == 16)
    return 0x7FFF;
  return (unsigned char)(arg0 + fix_mul(31 - arg0, fix_div(arg3, 16))) |
         (unsigned char)(arg1 + fix_mul(31 - arg1, fix_div(arg3, 16))) << 5 |
         (unsigned char)(arg2 + fix_mul(31 - arg2, fix_div(arg3, 16))) << 10;
}

// Zeroes palette entries arg1..arg2 (inclusive) of arg0. Placed in its
// own section so it lands at 0x08045284 after the still-asm palette
// helpers in asm/code_803F02C.s (.text2), before src/duel/code_80452A8.o
// (see ldscript.ld).
__attribute__((section(".text2_8045284")))
void ClearPaletteRange (unsigned short* arg0, unsigned short arg1, unsigned short arg2) {
  unsigned short b = arg2;
  unsigned short c = arg1;
  arg0 += c;
  while (c <= b) {
    *arg0 = 0;
    arg0++;
    c++;
    if (c > b) break; // redundant with loop test; keeps the 0 in-loop
  }
}

__attribute__((section(".text_80450B0")))
unsigned short DarkenRgbColor (unsigned char arg0, unsigned char arg1, unsigned char arg2, unsigned char arg3) {
  return (unsigned char)(arg0 - fix_mul(arg0, fix_div(arg3, 16))) |
         (unsigned char)(arg1 - fix_mul(arg1, fix_div(arg3, 16))) << 5 |
         (unsigned char)(arg2 - fix_mul(arg2, fix_div(arg3, 16))) << 10;
}

/* Retail pads this function to the next 4-byte boundary with 0x0000
   rather than the assembler's default Thumb nop padding. */
__attribute__((section(".text_80450B0")))
const unsigned short sub_80450B0_padding = 0;

__attribute__((section(".text_8044F80")))
void BlendPaletteRangeToWhite (unsigned short* arg0, unsigned short arg1, unsigned short arg2, int arg3) {
  unsigned short b = arg2;
  unsigned char fade = arg3;
  unsigned short c = arg1;
  arg0 += c;
  for (; c <= b; arg0++, c++) {
    unsigned char r5 = *arg0 & 31;
    unsigned char r6 = (*arg0 & 0x3E0) >> 5;
    unsigned char r4 = (*arg0 & 0x7C00) >> 10;
    int a;
    if (fade == 16) {
      a = 0x7FFF;
    } else {
      int rr = fix_mul(31 - r5, fix_div(fade, 16));
      int gg = fix_mul(31 - r6, fix_div(fade, 16));
      int bb = fix_mul(31 - r4, fix_div(fade, 16));
      int t = (unsigned char)(r5 + rr) | (unsigned char)(r6 + gg) << 5;
      a = (r4 + bb) << 10 | t;
    }
    *arg0 = a;
  }
}
