#include "global.h"

// This MP2K sound-driver helper matches only under agbcc -O2 (the
// default for a standalone TU); the rest of the code_80584B4 TU is
// built with agbcc -O1, which drops the copy kept for the >2 check.
__attribute__((section(".text_805A0C4")))
void sub_805A0C4(u8 index)
{
  switch (index) {
    case 1:
      *(u8 *)0x04000063 = 8;
      *(u8 *)0x04000065 = 0x80;
      break;
    case 2:
      *(u8 *)0x04000069 = 8;
      *(u8 *)0x0400006D = 0x80;
      break;
    case 3:
      *(u8 *)0x04000070 = 0;
      break;
    default:
      *(u8 *)0x04000079 = 8;
      *(u8 *)0x0400007D = 0x80;
      break;
  }
}

