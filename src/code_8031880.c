#include "global.h"

/* Split into its own TU from code_8030B14.c (fn5): pseudo renumbering in
   the home TU broke sibling allocation (sub_8009A94/8006C60/80052E4 class
   issue); a single-function TU renumbers pseudos from scratch. */
void sub_80327FC (void);
void sub_8032830 (void);
int sub_8030DDC (void);

/* BLOCKED-PROVEN (fn5 split TU, ~1100 variants): in own TU the fn4 source
   scores 448B / 16 insn-diff lines (4 hunks) vs retail 452B:
   (1) entry AND dest: retail `movs r1,#255; ands r0,r1; str r0,[sp,#4]`,
       ours `movs r1,#255; ands r1,r0; str r1,[sp,#4]`. RTL (debug agbcc):
       combine merges AND+ashift16+lshr16 into dest=sendLo var; regmove
       forward tie to saved-temp operand fails (dest re-set by narrowing
       before death), backward pass ties to mask operand (const setter
       adjacent; saved setter blocked by intervening [sp] store).
       volatile u32 sendLo flips the tie but swaps spill slots
       ([sp]=sendLo) and adds reload+narrowing insns; struct/array/mem
       forms flip tie but add addressing insns. 700-variant random sweep
       never below 16.
   (2) loop-head copy `mov r0,sb` missing: loop.c keeps hoisted
       `sendLo2 |= z` at head label (sendLo2 written in-loop), store uses
       orr temp in r0 directly. End-of-body placement restores copy but
       orr seq lands at loop end; prologue placement folds |0 and spills
       sendLo2; expression form folds/spills.
   (3) status addr scratch r0 (ours) vs r1 (retail), first stage only.
   (4) stage2 missing `mov r1,sl` copy before base orr (z-or scratch
       follows). (3)/(4) are reload-scratch rotation knock-ons of (1)/(2).
   Allocation otherwise exact (hi r4, sendHi r5, i r6, g r7, status r8,
   sendLo2 r9, base sl; saved/sendLo spilled [sp]/[sp+4]).
   Asm/ldscript untouched (unwired, duplicate symbol at link as in fn4). */

__attribute__((section(".text4_8031880")))
void sub_8031880 (void) {
  int i;
  struct Unk3000C38 * g;
  u8 * status;
  int ok = 1;
  u16 sendLo2;
  u32 saved;
  u16 sendLo;
  u32 sendHi;
  u32 hi;
  u32 base;
  u32 z;

  g3000C38.unk33 = 10;
  saved = g3000C38.unk28;
  i = 3;
  g = &g3000C38;
  hi = saved & 0xFF;
  sendLo = hi;
  sendLo |= 0x2700;
  z = 0;
  sendLo2 = sendLo;
  do {
    sendLo2 |= z;
    g->unk24 = sendLo2;
    WaitForVBlank();
          sub_80327FC();
    if (sub_8030DDC() == 0) {
      sub_8032830();
      status = &g->unk34;
      if (*status == 0) {
        if (g->unk1E == 0x190D) {
          hi = (*(volatile u32 *)&saved) >> 8;
          sendHi = hi & 0xFF;
          base = 0xA0 << 6;
          sendHi |= z;
          sendHi |= base;
          g->unk24 = sendHi;
          WaitForVBlank();
          sub_80327FC();
          if (sub_8030DDC() == 0) {
            sub_8032830();
            if (*status == 0) {
              if (g->unk1E == 0x1910) {
                do { do { do { do { do { do { do { g->unk24 = sendLo2; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                WaitForVBlank();
          sub_80327FC();
                if (sub_8030DDC() == 0) {
                  sub_8032830();
                  if (*status == 0) {
                    if (g->unk1E == 0x190E) {
                      g->unk24 = sendHi;
                      WaitForVBlank();
          sub_80327FC();
                      if (sub_8030DDC() == 0) {
                        sub_8032830();
                        if (*status == 0) {
                          if (g->unk1E == 0x1911) {
                            g->unk24 = sendLo;
                            WaitForVBlank();
          sub_80327FC();
                            if (sub_8030DDC() == 0) {
                              sub_8032830();
                              if (*status == 0) {
                                if (g->unk1E == 0x190F) {
                                  do { do { do { do { do { do { do { do { do { do { hi = (hi & 0xFF) | base; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); g->unk24 = hi; } while (0);
                                  WaitForVBlank();
          sub_80327FC();
                                  if (sub_8030DDC() == 0) {
                                    sub_8032830();
                                    if (*status == 0) {
                                      if (g->unk1E == 0x1912) {
                                        g->unk24 = 0x2913;
                                        WaitForVBlank();
          sub_80327FC();
                                        if (sub_8030DDC() == 0) {
                                          sub_8032830();
                                          if (*status == 0) {
                                            if (g->unk1E == 0x1913)
                                              return;
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok)
    g3000C38.unk34 = 8;
}
