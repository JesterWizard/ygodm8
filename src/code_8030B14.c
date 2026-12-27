#include "global.h"

void StopLinkTimerOnTimerInterrupt(void);

//link_duel.c
u32 GetLinkSerialInterruptFlag (void);
void SendLinkWord (void);
void LatchLinkRecvWordsFromSerialRegister (void);
void EnableLinkSerialInterrupt (void);
void HandleLinkSerialErrorInterrupt (void);
void SetSerialInterruptCallback (void (*func)(void));
void SetTimer3InterruptCallback (void (*func)(void));
void ClearSerialInterruptFlag (void);
extern vu16 gSerialStatus;
extern u16 gSerialSiocntCopy;
int WaitForLinkSerialTransferComplete (void);
void ClearTimer3InterruptFlag (void);
void InvalidateLinkRoleAndStatus (void);
void ResetLinkTransferPointersAndCounters (void);
void DetectAndStoreLinkRole (void);
void PerformLinkSyncHandshakeByMode (void);
void SynchronizeLinkTimingMode0 (void);
void SynchronizeLinkTimingMode1 (void);
u32 GetLinkSerialModeBits (void);
void RunLinkHandshakeStep2ByMode (void);
void DisableLinkSerialInterrupt (void);
void ExchangeLinkHandshakeStep2Mode0 (void);
void ExchangeLinkHandshakeStep2Mode1 (void);
void ExchangeLinkDataAsInitiator (void);
void ExchangeLinkDataAsResponder (void);
void ReceiveLinkHandshakeModeB (void);
void SendLinkHandshakeMode1 (void);
void ExchangeLinkHandshakeStep13Mode0 (void);
void ReceiveLinkDataByPolling (void);
void ExchangeLinkHandshakeStep9Mode0 (void);
void ExchangeLinkHandshakeStep9Mode1 (void);
void ExchangeLinkHandshakeStep13Mode1 (void);
void SendLinkChecksumVerdictMode0 (void);
void ReceiveLinkChecksumVerdictMode1 (void);
void SetAllLinkTransferWordsToEEEE (void);
void DisableLinkTimerInterrupt (void);


void HandleLinkSendInterrupt (void) {
  if (GetLinkSerialInterruptFlag() == 1)
    gLinkState.status = 0xFF;
  switch (gLinkState.status) {
    default:
      gLinkState.status = 6;
      gLinkState.sendWord = 0x14FE;
      SendLinkWord();
      break;
    case 0:
      LatchLinkRecvWordsFromSerialRegister();
      if (gLinkState.transferCounter >= gLinkState.transferWordLimit) {
        gLinkState.sendWord = 0x14FD;
        SendLinkWord();
      }
      else if (gLinkState.recvWord1 != 0x24FD) {
        gLinkState.status = 6;
        gLinkState.sendWord = 0x14FE;
        SendLinkWord();
      }
      else {
        gLinkState.transferCounter++;
        gLinkState.sendPtr++;
        gLinkState.sendWord = *gLinkState.sendPtr | 0x1300;
        SendLinkWord();
      }
      break;
  }
}

void HandleLinkReceiveInterrupt (void) {
  if (GetLinkSerialInterruptFlag() == 1)
    gLinkState.status = 0xFF;
  switch (gLinkState.status) {
    default:
      gLinkState.status = 5;
      gLinkState.sendWord = 0x14FE;
      SendLinkWord();
      break;
    case 0:
      LatchLinkRecvWordsFromSerialRegister();
      if (gLinkState.transferCounter >= gLinkState.transferWordLimit) {
        gLinkState.sendWord = 0x14FD;
        SendLinkWord();
      }
      else if ((gLinkState.recvWord1 & 0xFF00) != 0x2300) {
        gLinkState.status = 5;
        gLinkState.sendWord = 0x14FE;
        SendLinkWord();
      }
      else {
        gLinkState.recvChecksum += *gLinkState.recvPtr = gLinkState.recvWord1;
        gLinkState.transferCounter++;
        gLinkState.recvPtr++;
        gLinkState.sendWord = 0x14FD;
        SendLinkWord();
      }
      break;
  }
}
/*
void HandleLinkSendInterruptInline (void) {
  if (REG_SIOCNT & 0x40 == 1)
    gLinkState.status = 0xFF;
  switch (gLinkState.status) {
    default:
      gLinkState.status = 6;
      gLinkState.sendWord = 0x14FE;
      REG_SIOMLT_SEND = 0x14FE; //SendLinkWord inline?();
      break;
    case 0:
      // LatchLinkRecvWordsFromSerialRegister() inline;
      REG_SIOMLT_RECV;
      if (gLinkState.transferCounter >= gLinkState.transferWordLimit) {
        gLinkState.sendWord = 0x14FD;
        // SendLinkWord() inline;
      }
      else if (gLinkState.recvWord1 != 0x24FD) {
        gLinkState.status = 6;
        gLinkState.sendWord = 0x14FE;
        // SendLinkWord() inline;
      }
      else {
        gLinkState.transferCounter++;
        gLinkState.sendPtr++;
        gLinkState.sendWord = *gLinkState.sendPtr | 0x1300;
        // SendLinkWord() inline;
      }
      break;
  }
}*/

void HandleLinkSendInterruptInline (void) {
  if ((REG_SIOCNT & 0x40) == 1)
    gLinkState.status = 0xFF;
  switch (gLinkState.status) {
    default:
      gLinkState.status = 6;
      gLinkState.sendWord = 0x14FE;
      REG_SIOMLT_SEND = gLinkState.sendWord;
      break;
    case 0:
      *(u64 *)&gLinkState.recvWord1 = REG_SIOMLT_RECV;
      if (gLinkState.transferCounter >= gLinkState.transferWordLimit) {
        gLinkState.sendWord = 0x14FD;
        REG_SIOMLT_SEND = gLinkState.sendWord;
      }
      else if (gLinkState.recvWord1 != 0x24FD) {
        gLinkState.status = 6;
        gLinkState.sendWord = 0x14FE;
        REG_SIOMLT_SEND = gLinkState.sendWord;
      }
      else {
        gLinkState.transferCounter++;
        gLinkState.sendPtr++;
        gLinkState.sendWord = *gLinkState.sendPtr | 0x1300;
        REG_SIOMLT_SEND = gLinkState.sendWord;
      }
      break;
  }
}

__attribute__((section(".text4_803269C")))
void SetLinkSendWordToEEEE (void) {
  int i = 0;
  struct LinkState *g = &gLinkState;
  u16 v = 0xEEEE;
  u16 *p = (u16 *)&g->sendWord;
  while (i == 0) {
    *p++ = v;
    i++;
  }
}


__attribute__((section(".text4sub80326B8")))
void SetLinkRecvWordsToEEEE (void) {
  unsigned int i = 0;
  struct LinkState *s = &gLinkState;
  u16 v = 0xEEEE;
  u16 *p = &s->recvWord1;
  for (; i < 4; i++)
    *p++ = v;
}

__attribute__((section(".text4_80326D4")))
void ResetLinkTransferPointersAndCounters (void) {
  struct LinkState *g = &gLinkState;

  g->recvChecksum = 0;
  g->transferCounter = 0;
  *(u32 *)g->transferAccumulator = 0;
  g->sendPtr = g->sendBufferBase;
  g->recvPtr = g->recvBufferBase;
}

__attribute__((section(".text4_80326EC")))
void InvalidateLinkRoleAndStatus (void) {
  gLinkState.serialMode = 4;
  gLinkState.handshakeMode = 4;
  gLinkState.protocolStage = 0;
  gLinkState.status = 0xFF;
  gLinkState.reservedByte = 0;
}

__attribute__((section(".text4_803268C")))
void SetAllLinkTransferWordsToEEEE (void) {
  SetLinkSendWordToEEEE();
  SetLinkRecvWordsToEEEE();
}

/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following function
   with a Thumb NOP (c0 46) instead. */
asm(".section .text4_803268C\n\t.byte 0, 0\n");

__attribute__((section(".text4_80327FC")))
void SendLinkWordAndStartTransfer (void) {
  /* Address-of form: retail folds &gLinkState.sendWord (0x03000C5C) into one literal. */
  REG_SIOMLT_SEND = *(u16 *)&gLinkState.sendWord;
  REG_SIOCNT |= 0x80;
}

__attribute__((section(".text4_803281C")))
void SendLinkWord (void) {
  /* Address-of form: retail folds &gLinkState.sendWord (0x03000C5C) into one literal. */
  REG_SIOMLT_SEND = *(u16 *)&gLinkState.sendWord;
}

__attribute__((section(".text4_8032830")))
void LatchLinkRecvWordsFromSerialRegister (void) {
  /* Address-of form: retail folds &gLinkState.recvWord1 (0x03000C54) into one literal. */
  *(vu64 *)&gLinkState.recvWord1 = REG_SIOMLT_RECV;
}

__attribute__((section(".text4_8030D54")))
void HandleLinkSerialErrorInterrupt (void) {
  if (GetLinkSerialInterruptFlag() == 1)
    gLinkState.status = 0xFF;
}

__attribute__((section(".text4_8030D84")))
void EnableLinkSerialInterrupt (void) {
  SetSerialInterruptCallback(HandleLinkSerialErrorInterrupt);
  REG_IME = 0;
  REG_IE |= 128;
  REG_IME = 1;
}

__attribute__((section(".text4_8030DB0")))
void DisableLinkSerialInterrupt (void) {
  REG_IME = 0;
  REG_IE &= 0xFF7F;
  REG_IME = 1;
  SetSerialInterruptCallback(0);
}
/* The g/status locals and the direct gLinkState accesses in the success
   arm are load-bearing: they give retail's three base registers (direct
   base, g, &status). Each arm reads sendWord back for the send so agbcc
   cross-jumps the send stores into one shared tail. */
void HandleLinkReceiveInterruptInline (void) {
  struct LinkState *g;
  u8 *status;

  if ((REG_SIOCNT & 0x40) == 1)
    gLinkState.status = 0xFF;
  g = &gLinkState;
  status = &g->status;
  if (*status) {
    *status = 5;
    g->sendWord = 0x14FE;
    REG_SIOMLT_SEND = g->sendWord;
  }
  else {
    *(vu64 *)&g->recvWord1 = REG_SIOMLT_RECV;
    if (g->transferCounter >= g->transferWordLimit) {
      g->sendWord = 0x14FD;
      REG_SIOMLT_SEND = g->sendWord;
    }
    else if ((g->recvWord1 & 0xFF00) != 0x2300) {
      *status = 5;
      g->sendWord = 0x14FE;
      REG_SIOMLT_SEND = g->sendWord;
    }
    else {
      gLinkState.recvChecksum += *gLinkState.recvPtr = gLinkState.recvWord1;
      gLinkState.transferCounter++;
      gLinkState.recvPtr++;
      gLinkState.sendWord = 0x14FD;
      REG_SIOMLT_SEND = gLinkState.sendWord;
    }
  }
}

extern u8 gLinkSendBuffer[];
extern u8 gLinkRecvBuffer[];

__attribute__((section(".text4_80325D4")))
void InitializeLinkTransferState (void) {
  u32 i;
  u16 *p;

  SetLinkSendWordToEEEE();
  SetLinkRecvWordsToEEEE();
  InvalidateLinkRoleAndStatus();
  ResetLinkTransferPointersAndCounters();
  gLinkState.transferWordLimit = 0;
  gLinkState.sendBufferBase = 0;
  gLinkState.recvBufferBase = 0;
  gLinkState.sendPtr = 0;
  gLinkState.recvPtr = 0;
  gLinkState.dataChecksum = 0x1111;
  i = 0;
  p = &gLinkState.handshakeRecvWord1;
  for (; i <= 2; i++)
    *p++ = i;
  for (i = 0; i <= 0x3FF; i++)
    gLinkSendBuffer[i] = 0;
  for (i = 0; i <= 0x3FF; i++)
    gLinkRecvBuffer[i] = 0;
}

__attribute__((section(".text4_8032644")))
u16 ComputeLinkDataChecksum (u8 *data, u32 len) {
  u8 *p = data;
  u32 sum = 0;

  while (len != 0) {
    sum += *p;
    p++;
    len--;
  }
  return (u16)sum;
}

/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following asm function
   with a Thumb NOP (c0 46) instead. */
asm(".section .text4_8032644\n\t.byte 0, 0\n");

__attribute__((section(".text4_8032660")))
u32 CheckLinkChecksumWordsMatch (void) {
  int ret = 0;
  unsigned int i = 0;
  struct LinkState *g = &gLinkState;
  u16 *p = &g->handshakeRecvWord1;

  while (1) {
    p++;
    i++;
    if (i > 2)
      break;
    if (g->handshakeRecvWord1 != *p) {
      ret = 1;
      break;
    }
  }
  return ret;
}

__attribute__((section(".text4")))
void SendLinkDataViaInterrupt (void) {
  void (*handler)(void);
  struct LinkState *g;
  struct LinkState *g2;
  int ok;
  int cont;
  u8 *status;

  handler = (void (*)(void))0x03001479;
  g2 = &gLinkState;
  g2->protocolStage = 3;
  REG_IME = 0;
  g2->sendWord = *g2->sendPtr | 0x1300;
  SendLinkWord();
  SetSerialInterruptCallback(handler);
  REG_IME = 1;
  ok = 1;
  cont = 1;
  status = &g2->status;
  /* Retail keeps &status across the loop, reloads the base after
     disabling IME, then re-enables IME before the status/count reads. */
  do {
    if (WaitForLinkSerialTransferComplete() != 0)
      cont = 0;
    REG_IME = 0;
    g = &gLinkState;
    REG_IME = 1;
    if (*status != 0)
      cont = 0;
    if (g->transferCounter >= g->transferWordLimit) {
      ok = 0;
      cont = 0;
    }
  } while (cont == 1);
  REG_IME = 0;
  SetSerialInterruptCallback(HandleLinkSerialErrorInterrupt);
  REG_IME = 1;
  if (ok != 0)
    g->status = 6;
}

__attribute__((section(".text4")))
void ReceiveLinkDataViaInterrupt (void) {
  void (*handler)(void);
  struct LinkState *g;
  struct LinkState *g2;
  int ok;
  int cont;
  u8 *status;
  u8 st;
  u32 k;

  handler = (void (*)(void))0x03001579;
  g2 = &gLinkState;
  g2->protocolStage = 5;
  REG_IME = 0;
  g2->sendWord = 0x14FD;
  SendLinkWord();
  SetSerialInterruptCallback(handler);
  REG_IME = 1;
  ok = 1;
  cont = 1;
  /* Separate g/g2 pointers and the st/k reads before re-enabling IME
     give retail's r1 base reload and load order. */
  do {
    if (WaitForLinkSerialTransferComplete() != 0)
      cont = 0;
    REG_IME = 0;
    g = &gLinkState;
    status = &g->status;
    st = *status;
    k = g->transferCounter;
    REG_IME = 1;
    if (st != 0)
      cont = 0;
    if (k >= g->transferWordLimit) {
      ok = 0;
      cont = 0;
    }
  } while (cont == 1);
  REG_IME = 0;
  SetSerialInterruptCallback(HandleLinkSerialErrorInterrupt);
  REG_IME = 1;
  if (ok != 0)
    *status = 5;
}

__attribute__((section(".text4")))
void PerformLinkHandshakeWithRetries (void) {
  int i;

  EnableLinkSerialInterrupt();
  i = 10;
retry:
  if (i == 0)
    goto exhausted;
  InvalidateLinkRoleAndStatus();
  ResetLinkTransferPointersAndCounters();
  DetectAndStoreLinkRole();
  if (gLinkState.status == 0) {
    PerformLinkSyncHandshakeByMode();
    if (gLinkState.status == 0)
      goto success;
  }
  i--;
  goto retry;
exhausted:
  if (gLinkState.status != 0)
    goto final;
success:
  RunLinkHandshakeStep2ByMode();
final:
  DisableLinkSerialInterrupt();
}

__attribute__((section(".text4")))
void RunLinkHandshakeStep2ByMode (void) {
  int i;
  for (i = 1; i != 0; i--) {
    switch (gLinkState.handshakeMode) {
      case 0:
        ExchangeLinkHandshakeStep2Mode0();
        break;
      case 1:
        ExchangeLinkHandshakeStep2Mode1();
        break;
      default:
        gLinkState.status = 2;
        break;
    }
    if (gLinkState.status == 0)
      break;
  }
}
__attribute__((section(".text4_8030EE0")))
void SetLinkPollingTimerReload (u32 value) {
  u16 v = value;
  REG_TM3CNT_L = v;
}

__attribute__((section(".text4_8030EF0")))
void ExchangeLinkDataTryingBothFlows (void) {
  int outer;
  u8 *p;
  int i;
  u8 *q;
  u8 *q2;

  EnableLinkSerialInterrupt();
  outer = 6;
  p = &gLinkSyncByte;
  while (1) {
    for (i = 10; i != 0; i--) {
      InvalidateLinkRoleAndStatus();
      ResetLinkTransferPointersAndCounters();
      DetectAndStoreLinkRole();
      if (*p == 0) {
        PerformLinkSyncHandshakeByMode();
        if (*p == 0)
          break;
      }
    }
    if (*p == 0) {
      for (i = 2; i != 0; i--) {
        q = &gLinkSyncByte;
        ResetLinkTransferPointersAndCounters();
        SetAllLinkTransferWordsToEEEE();
        ExchangeLinkDataAsInitiator();
        if (*q == 0)
          break;
      }
      if (*p == 0) {
        for (i = 2; i != 0; i--) {
          q2 = &gLinkSyncByte;
          ResetLinkTransferPointersAndCounters();
          SetAllLinkTransferWordsToEEEE();
          ExchangeLinkDataAsResponder();
          if (*q2 == 0)
            break;
        }
        if (*p == 0)
          break;
      }
    }
    /* The nested loops are load-bearing: they raise outer's allocation
       priority so it takes r6 ahead of p (r7), as in retail. */
    do { do { do { do { outer--; } while (0); } while (0); } while (0); } while (0);
    if (outer == 0)
      break;
  }
  DisableLinkSerialInterrupt();
}

/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following asm function
   with a Thumb NOP (c0 46) instead. */
asm(".section .text4_8030EF0\n\t.byte 0, 0\n");

__attribute__((section(".text4_8030F90")))
void ExchangeLinkDataForLinkRoles (void) {
  int outer;
  int j;
  int k;

  EnableLinkSerialInterrupt();
  for (outer = 6; outer != 0; outer--) {
    for (j = 10; j != 0; j--) {
      InvalidateLinkRoleAndStatus();
      ResetLinkTransferPointersAndCounters();
      DetectAndStoreLinkRole();
      if (gLinkSyncByte == 0) {
        PerformLinkSyncHandshakeByMode();
        if (gLinkSyncByte == 0)
          break;
      }
    }
    {
      struct LinkState *g = &gLinkState;

      if (gLinkSyncByte == 0) {
        /* The do-while(0) wrappers around each retry loop are load-bearing:
           without them agbcc cross-jumps the identical loop bodies together. */
        if (g->handshakeMode == 0) {
          if (g->turnFlag == 0) {
            do {
              for (k = 2; k != 0; k--) {
                ResetLinkTransferPointersAndCounters();
                SetAllLinkTransferWordsToEEEE();
                ExchangeLinkDataAsInitiator();
                if (g->status == 0)
                  break;
              }
            } while (0);
          } else {
            do {
              for (k = 2; k != 0; k--) {
                ResetLinkTransferPointersAndCounters();
                SetAllLinkTransferWordsToEEEE();
                ExchangeLinkDataAsResponder();
                if (g->status == 0)
                  break;
              }
            } while (0);
          }
        } else {
          if (g->turnFlag == 0) {
            do {
              for (k = 2; k != 0; k--) {
                ResetLinkTransferPointersAndCounters();
                SetAllLinkTransferWordsToEEEE();
                ExchangeLinkDataAsResponder();
                if (g->status == 0)
                  break;
              }
            } while (0);
          } else {
            do {
              for (k = 2; k != 0; k--) {
                ResetLinkTransferPointersAndCounters();
                SetAllLinkTransferWordsToEEEE();
                ExchangeLinkDataAsInitiator();
                if (g->status == 0)
                  break;
              }
            } while (0);
          }
        }
      }
    }
    if (gLinkSyncByte == 0)
      break;
  }
  DisableLinkSerialInterrupt();
}

/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following asm function
   with a Thumb NOP (c0 46) instead. */
asm(".section .text4_8030F90\n\t.byte 0, 0\n");

/* Polls the serial-interrupt flag (bit 0x80 of gSerialStatus, cleared by
   ClearSerialInterruptFlag) up to 0x752F times. Returns 0 when the flag is set,
   1 on timeout. The label-structured loop is load-bearing: agbcc's
   loop transformations on a while/do-while spelling hoist the flag
   address, mask and limit out of the loop and duplicate the flag
   test, neither of which retail does. */
__attribute__((section(".text4sub8030DDC")))
int WaitForLinkSerialTransferComplete (void) {
  int result = 1;
  u32 counter = 0;

  ClearSerialInterruptFlag();
  goto checkFlag;
increment:
  counter++;
  if (counter > 0x752F)
    goto done;
checkFlag:
  if (!(gSerialStatus & 0x80))
    goto increment;
  result = 0;
done:
  return result;
}

__attribute__((section(".text4_8030E88")))
int WaitForLinkTimerOverflowFlag (void) {
  int result = 1;
  u32 i = 0;

  ClearTimer3InterruptFlag();
  goto check;
inc:
  i++;
  if (i > 0x2897F)
    goto done;
check:
  if ((gSerialStatus & 0x40) == 0)
    goto inc;
  result = 0;
done:
  return result;
}

__attribute__((section(".text4_8030E5C")))
void DisableLinkTimerInterrupt (void) {
  REG_IME = 0;
  REG_IE &= 0xFFBF;
  REG_IME = 1;
  SetTimer3InterruptCallback(0);
}

__attribute__((section(".text4_8030E10")))
void ResetLinkTimerCounter (void) {
  DisableLinkTimerInterrupt();
  REG_TM3CNT_H = 0;
  REG_TM3CNT_L = 0xD880;
}

__attribute__((section(".text4_8030E30")))
void EnableLinkTimerInterrupt (void) {
  SetTimer3InterruptCallback((void (*)(void))StopLinkTimerOnTimerInterrupt);
  REG_IME = 0;
  REG_IE |= 64;
  REG_IME = 1;
}

__attribute__((section(".text4_8030EBC")))
void StartLinkTimer (void) {
  REG_TM3CNT_H |= 0xC0;
}

__attribute__((section(".text4_8032714")))
int DetectLinkRole (void) {
  gSerialSiocntCopy = REG_SIOCNT;
  if ((gSerialSiocntCopy & 0x30) && gLinkState.transferCounter)
    return 1;
  if (((gSerialSiocntCopy & 8) == 0) || ((gSerialSiocntCopy & 0x80) == 1))
    return 2;
  if (gSerialSiocntCopy & 4)
    return 1;
  if (gLinkState.transferCounter)
    return 1;
  return 0;
}

__attribute__((section(".text4_after_8032714")))
void InitLinkSerialHardware (void) {
  DisableLinkSerialInterrupt();
  REG_RCNT = 0;
  REG_SIOCNT = 0x80 << 5;
  REG_RCNT = 0;
  REG_SIOCNT = 0x80 << 6;
  REG_SIOCNT |= 0x4003;
}

__attribute__((section(".text4_8031130")))
void ExchangeLinkDataAsResponder (void) {
  struct LinkState *g = &gLinkState;
  u8 *status;

  if (g->handshakeMode == 0) {
    ExchangeLinkHandshakeStep2Mode0();
    status = &g->status;
    if (*status != 0)
      return;
    ReceiveLinkHandshakeModeB();
    if (*status != 0)
      return;
    ResetLinkTimerCounter();
    EnableLinkTimerInterrupt();
    ReceiveLinkDataByPolling();
    DisableLinkTimerInterrupt();
    if (*status != 0)
      return;
    ExchangeLinkHandshakeStep13Mode0();
    if (*status != 0)
      return;
    SendLinkChecksumVerdictMode0();
    if (*status != 0)
      return;
    ExchangeLinkHandshakeStep9Mode0();
  } else if (g->handshakeMode == 1) {
    ExchangeLinkHandshakeStep2Mode1();
    status = &g->status;
    if (*status != 0)
      return;
    SendLinkHandshakeMode1();
    if (*status != 0)
      return;
    SendLinkDataViaInterrupt();
    if (*status != 0)
      return;
    ExchangeLinkHandshakeStep13Mode1();
    if (*status != 0)
      return;
    ReceiveLinkChecksumVerdictMode1();
    if (*status != 0)
      return;
    ExchangeLinkHandshakeStep9Mode1();
  }
}

/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following function
   with a Thumb NOP (c0 46) instead. */
asm(".section .text4_8031130\n\t.byte 0, 0\n");

__attribute__((section(".text4_80311CC")))
void DetectAndStoreLinkRole (void) {
  struct LinkState *g = &gLinkState;
  u8 v;

  g->protocolStage = 7;
  v = DetectLinkRole();
  if (v <= 1) {
    g->handshakeMode = v;
    g->status = 0;
  } else {
    g->handshakeMode = 4;
    g->status = 1;
  }
}

__attribute__((section(".text4_80327A8")))
u32 GetLinkSerialModeBits (void) {
  return (REG_SIOCNT & 0x30) >> 4;
}

__attribute__((section(".text4_8030ECC")))
void StopLinkTimer (void) {
  REG_TM3CNT_H &= 0xFF3F;
}

__attribute__((section(".text4_80327B8")))
u32 GetLinkSerialInterruptFlag (void) {
  return (REG_SIOCNT >> 6) & 1;
}

__attribute__((section(".text4_8031354")))
void SynchronizeLinkTimingMode1 (void) {
  int i = 5;
  int ok = 1;
  u32 prev;
  u32 prev2;
  u32 recv0;
  int minusOne;

  do {
    gLinkState.sendWord = 0x1D01;
    SendLinkWord();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      if (gLinkState.status == 0) {
        recv0 = *(u32 *)&gLinkState.recvWord1;
        minusOne = -1;
        if (recv0 == 0x1D012D01) {
          prev = gLinkState.recvWord3;
          if (prev == minusOne) {
            gLinkState.sendWord = 0x1D02;
            SendLinkWord();
            if (WaitForLinkSerialTransferComplete() == 0) {
              LatchLinkRecvWordsFromSerialRegister();
              if (gLinkState.status == 0 && *(u32 *)&gLinkState.recvWord1 == 0x1D022D02) {
                prev2 = gLinkState.recvWord3;
                if (prev2 == prev) {
                  gLinkState.sendWord = 0x1D03;
                  SendLinkWord();
                  if (WaitForLinkSerialTransferComplete() == 0) {
                    LatchLinkRecvWordsFromSerialRegister();
                    if (gLinkState.status == 0 && *(u32 *)&gLinkState.recvWord1 == 0x1D032D03 && gLinkState.recvWord3 == prev2)
                      return;
                  }
                }
              }
            }
          }
        }
      }
    }
    /* The do-while(0) nesting around i-- is load-bearing: it raises i's
       allocation priority so it takes r4 ahead of the link-state base
       pseudo (r5), as in retail. */
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok)
    gLinkState.status = 11;
}

__attribute__((section(".text4_8031208")))
void PerformLinkSyncHandshakeByMode (void) {
  u8 *mode;
  u8 *status;
  int failed;
  int i;
  int v;
  struct LinkState *g;
  struct LinkState *g2;
  u32 ret;
  u8 st;

  /* The g reloads after the loop calls and after the final call (via g2,
     copied into g at err2) give retail's base-in-r1 at the error tail,
     reached with g holding the base from entry, from the loop, or from
     the final block. */
  g = &gLinkState;
  g->protocolStage = 14;
  if (g->handshakeMode <= 1) {
    failed = 1;
    i = 1;
    mode = &g->handshakeMode;
    status = &g->status;
    goto loop_top;
loop_bottom:
    i--;
    if (i == 0)
      goto post;
loop_top:
    if (*mode == 0)
      SynchronizeLinkTimingMode0();
    else
      SynchronizeLinkTimingMode1();
    st = *status;
    g = &gLinkState;
    if (st != 0)
      goto loop_bottom;
    failed = 0;
post:
    if (failed == 0) {
      ret = GetLinkSerialModeBits();
      g2 = &gLinkState;
      g2->serialMode = ret;
      v = g2->serialMode;
      if (v < 0)
        goto err2;
      if (v > 1)
        goto err2;
      return;
    }
  }
  goto err;
err2:
  g = g2;
err:
  g->status = 11;
}

__attribute__((section(".text4_8031278")))
void SynchronizeLinkTimingMode0 (void) {
  int i = 0x1E;
  struct LinkState *g = &gLinkState;
  u32 saved1;
  u32 saved2;
  u8 *status;
  int failed = 1;
  int expected;
  u32 recv;

  do {
    g->sendWord = 0x2D01;
    WaitForVBlank();
    SendLinkWordAndStartTransfer();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        recv = *(u32 *)&g->recvWord1;
        expected = -1;
        if (recv == 0x1D012D01) {
          /* The do-while(0) wrapper is load-bearing: it raises saved1's
             allocation priority so it takes r6 ahead of saved2 (r7) and
             status (r8), as in retail. */
          do {
            saved1 = *(u32 *)((u8 *)g + 0x20);
            if (saved1 == expected) {
              g->sendWord = 0x2D02;
              WaitForVBlank();
              SendLinkWordAndStartTransfer();
              if (WaitForLinkSerialTransferComplete() == 0) {
                LatchLinkRecvWordsFromSerialRegister();
                if (*status == 0) {
                  if (*(u32 *)&g->recvWord1 == 0x1D022D02) {
                    saved2 = *(u32 *)((u8 *)g + 0x20);
                    if (saved2 == saved1) {
                      g->sendWord = 0x2D03;
                      WaitForVBlank();
                      SendLinkWordAndStartTransfer();
                      if (WaitForLinkSerialTransferComplete() == 0) {
                        LatchLinkRecvWordsFromSerialRegister();
                        if (*status == 0) {
                          if (*(u32 *)&g->recvWord1 == 0x1D032D03) {
                            if (*(u32 *)((u8 *)g + 0x20) == saved2) {
                              failed = 0;
                              goto out;
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          } while (0);
        }
      }
    }
    /* The nested do-while(0) wrappers are load-bearing: they raise i's
       allocation priority so it takes r4 as in retail. */
    do {
      do {
        do {
          do {
            do {
              do {
                do {
                  do {
                    do {
                      do {
                        do {
                          do {
                            do {
                              do {
                                do {
                                  do {
                                    do {
                                      do {
                                        do {
                                          do {
                                            do {
                                              do {
                                                do {
                                                  do {
                                                    i--;
                                                  } while (0);
                                                } while (0);
                                              } while (0);
                                            } while (0);
                                          } while (0);
                                        } while (0);
                                      } while (0);
                                    } while (0);
                                  } while (0);
                                } while (0);
                              } while (0);
                            } while (0);
                          } while (0);
                        } while (0);
                      } while (0);
                    } while (0);
                  } while (0);
                } while (0);
              } while (0);
            } while (0);
          } while (0);
        } while (0);
      } while (0);
    } while (0);
  } while (i != 0);
  if (failed)
    gLinkState.status = 11;
out:
  ;
}

__attribute__((section(".text4_8031424")))
void ExchangeLinkHandshakeStep2Mode0 (void) {
  int i;
  struct LinkState *g;
  u8 *status;
  int ok = 1;
  int expected;
  u16 recv;

  gLinkState.protocolStage = 2;
  i = 1;
  g = &gLinkState;
  expected = 0x1204;
  do {
    g->sendWord = 0x2104;
    WaitForVBlank();
    SendLinkWordAndStartTransfer();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        if (g->recvWord2 == expected) {
          g->sendWord = 0x2105;
          WaitForVBlank();
          SendLinkWordAndStartTransfer();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              recv = g->recvWord2;
              if (recv == 0x1205) {
                g->sendWord = 0x2106;
                WaitForVBlank();
                SendLinkWordAndStartTransfer();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0) {
                    recv = g->recvWord2;
                    if (recv == 0x1206)
                      return;
                  }
                }
              }
            }
          }
        }
      }
    }
    /* The nested do-while(0) wrappers around i-- are load-bearing: they raise
       i's allocation priority so it takes r4 as in retail. */
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok)
    gLinkState.status = 2;
}

__attribute__((section(".text4_80314E8")))
void ExchangeLinkHandshakeStep2Mode1 (void) {
  int i;
  int ok = 1;

  gLinkState.protocolStage = 2;
  i = 1;
  do {
    gLinkState.sendWord = 0x1204;
    SendLinkWord();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      if (gLinkState.status == 0) {
        if (gLinkState.recvWord1 == 0x2104) {
          gLinkState.sendWord = 0x1205;
          SendLinkWord();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (gLinkState.status == 0) {
              if (gLinkState.recvWord1 == 0x2105) {
                gLinkState.sendWord = 0x1206;
                SendLinkWord();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (gLinkState.status == 0) {
                    if (gLinkState.recvWord1 == 0x2106)
                      return;
                  }
                }
              }
            }
          }
        }
      }
    }
    /* The do-while(0) nesting around i-- is load-bearing: it raises i's
       allocation priority so it takes r4 ahead of the link-state base
       and status pseudos (r5/r6), as in retail. */
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok)
    gLinkState.status = 2;
}

__attribute__((section(".text4_80315A0")))
void ExchangeLinkHandshakeStep9Mode0 (void) {
  int i;
  struct LinkState *g;
  u8 *status;
  int ok = 1;
  u32 expected;
  gLinkState.protocolStage = 9;
  i = 1;
  g = &gLinkState;
  expected = 0x160A;
  do {
    g->sendWord = 0x250A;
    WaitForVBlank();
    SendLinkWordAndStartTransfer();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        if (g->recvWord2 == expected) {
          g->sendWord = 0x250B;
          WaitForVBlank();
          SendLinkWordAndStartTransfer();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              /* Subtraction form: the == form lets loop.c hoist the
                 compare constant out of the loop into a callee-saved
                 register, which retail does not. */
              if (g->recvWord2 - 0x160B == 0) {
                g->sendWord = 0x250C;
                WaitForVBlank();
                SendLinkWordAndStartTransfer();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0) {
                    if (g->recvWord2 - 0x160C == 0)
                      goto out;
                  }
                }
              }
            }
          }
        }
      }
    }
    /* The nested do-while(0) wrappers are load-bearing: they raise i's
       allocation priority so it takes r4 as in retail. */
    do {
      do {
        do {
          do {
            do {
              do {
                do {
                  do {
                    do {
                      do {
                        do {
                          do {
                            do {
                              do {
                                do {
                                  do {
                                    do {
                                      do {
                                        do {
                                          do {
                                            i--;
                                          } while (0);
                                        } while (0);
                                      } while (0);
                                    } while (0);
                                  } while (0);
                                } while (0);
                              } while (0);
                            } while (0);
                          } while (0);
                        } while (0);
                      } while (0);
                    } while (0);
                  } while (0);
                } while (0);
              } while (0);
            } while (0);
          } while (0);
        } while (0);
      } while (0);
    } while (0);
  } while (i != 0);
  if (ok)
    gLinkState.status = 3;
out:
  ;
}

__attribute__((section(".text4_8031664")))
void ExchangeLinkHandshakeStep9Mode1 (void) {
  int i;
  struct LinkState *g;
  u8 *status;
  int ok = 1;
  int expected;
  u16 recv;

  gLinkState.protocolStage = 9;
  i = 1;
  g = &gLinkState;
  expected = 0x250A;
  do {
    g->sendWord = 0x160A;
    SendLinkWord();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        if (g->recvWord1 == expected) {
          g->sendWord = 0x160B;
          SendLinkWord();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              recv = g->recvWord1;
              if (recv == 0x250B) {
                g->sendWord = 0x160C;
                SendLinkWord();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0) {
                    recv = g->recvWord1;
                    if (recv == 0x250C)
                      return;
                  }
                }
              }
            }
          }
        }
      }
    }
    /* The nested do-while(0) wrappers around i-- are load-bearing: they raise
       i's allocation priority so it takes r4 as in retail. */
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok)
    gLinkState.status = 3;
}

__attribute__((section(".text4_803229C")))
void ReceiveLinkDataByPolling (void) {
  struct LinkState *g;
  struct LinkState *g2;
  int failed;
  int counter;
  u16 expected;
  u16 recv;

  gLinkState.protocolStage = 5;
  failed = 0;
  if (gLinkState.transferCounter < gLinkState.transferWordLimit) {
    g2 = &gLinkState;
outer:
    counter = 12;
    WaitForVBlank();
    if (failed == 0 && g2->transferCounter < g2->transferWordLimit) {
      g = &gLinkState;
      expected = 0x98 << 5;
      /* The do-while(0) wrapper and the label-structured loops are
         load-bearing: they give retail's register allocation (counter
         ahead of the outer base, recv in r2, sb saved) and its
         bottom-only loop tests, which a compound-condition do-while
         spelling rotates into duplicated top tests. */
      do {
inner:
        g->sendWord = 0x24FD;
        SetLinkPollingTimerReload(0xD880);
        StartLinkTimer();
        if (WaitForLinkTimerOverflowFlag() != 0) {
          StopLinkTimer();
          failed = 1;
        }
        else {
          SendLinkWordAndStartTransfer();
          if (WaitForLinkSerialTransferComplete() != 0)
            failed = 1;
          else if (g->status != 0)
            failed = 1;
          else {
            LatchLinkRecvWordsFromSerialRegister();
            recv = g->recvWord2;
            if ((recv & 0xFF00) != expected)
              failed = 1;
            else {
              *g->recvPtr = recv;
              g->recvChecksum += (u8)recv;
              g->transferCounter++;
              g->recvPtr++;
              do { counter--; } while (0);
            }
          }
        }
innerTest:
        if (counter == 0)
          goto post;
        if (failed != 0)
          goto post;
        if (g->transferCounter < g->transferWordLimit)
          goto inner;
      } while (0);
    }
post:
    StopLinkTimer();
    if (failed != 0)
      goto err;
    if (g2->transferCounter < g2->transferWordLimit)
      goto outer;
  }
  if (failed == 0)
    goto done;
err:
  gLinkState.status = 7;
done:
  ;
}

__attribute__((section(".text4_803171C")))
void ExchangeLinkHandshakeStep13Mode0 (void) {
  int i;
  struct LinkState *g;
  u8 *status;
  u16 expected;

  gLinkState.protocolStage = 0xD;
  i = 1;
  g = &gLinkState;
  expected = 0x1F07;
  do {
    g->sendWord = 0x2E07;
    WaitForVBlank();
    SendLinkWordAndStartTransfer();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        if (g->recvWord2 == expected) {
          g->sendWord = 0x2E08;
          WaitForVBlank();
          SendLinkWordAndStartTransfer();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              /* The `- const == 0` form is load-bearing: it stops agbcc
                 hoisting the constant into a callee-saved register. */
              if (g->recvWord2 - 0x1F08 == 0) {
                g->sendWord = 0x2E09;
                WaitForVBlank();
                SendLinkWordAndStartTransfer();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0 && g->recvWord2 - 0x1F09 == 0)
                    return;
                }
              }
            }
          }
        }
      }
    }
    /* The nested do-while(0) wrappers are load-bearing: they raise i's
       allocation priority so it takes r4 as in retail. */
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
}

__attribute__((section(".text4_80317D4")))
void ExchangeLinkHandshakeStep13Mode1 (void) {
  int i;
  struct LinkState *g;
  u8 *status;
  u16 expected;

  gLinkState.protocolStage = 0xD;
  i = 1;
  g = &gLinkState;
  expected = 0x2E07;
  do {
    g->sendWord = 0x1F07;
    SendLinkWord();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        if (g->recvWord1 == expected) {
          g->sendWord = 0x1F08;
          SendLinkWord();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              /* The `- const == 0` form is load-bearing: it stops agbcc
                 hoisting the constant into a callee-saved register. */
              if (g->recvWord1 - 0x2E08 == 0) {
                g->sendWord = 0x1F09;
                SendLinkWord();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0 && g->recvWord1 - 0x2E09 == 0)
                    return;
                }
              }
            }
          }
        }
      }
    }
    /* The nested do-while(0) wrappers are load-bearing: they raise i's
       allocation priority so it takes r4 as in retail. */
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
}

__attribute__((section(".text4_8031A44")))
void ReceiveLinkHandshakeMode1 (void) {
  int i;
  int ok = 1;
  int t;
  struct LinkState *g;
  u8 *status;
  int recv;
  int hi1;
  /* hi3 is declared before hi2 so it takes the earlier allocation
     slot (r7), leaving r8 for hi2, as in retail. */
  int hi3;
  int hi2;
  int hi4;
  gLinkState.protocolStage = 0xB;
  i = 3;
  g = &gLinkState;
  do {
    g->sendWord = 0x190D;
    SendLinkWord();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        recv = g->recvWord1;
        hi1 = recv & 0xFF00;
        if (hi1 == 0x9C << 6) {
          u16 m1;

          m1 = 0xFF;
          g->handshakeRecvWord1 = recv & m1;
          /* The dead m1 assignment is load-bearing: it stops CSE from
             merging the stage-2 constant below with m1's value. */
          m1 = recv;
          g->sendWord = 0x1910;
          SendLinkWord();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              recv = g->recvWord1;
              hi2 = recv & 0xFF00;
              if (hi2 == 0xA0 << 6) {
                g->handshakeRecvWord1 = (recv & 0xFF) << 8 | g->handshakeRecvWord1;
                g->sendWord = 0x190E;
                SendLinkWord();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0) {
                    recv = g->recvWord1;
                    hi3 = recv & 0xFF00;
                    if (hi3 == hi1) {
                      u16 mask;
                      do { do { do { do { do { do { mask = 0xFF; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                      g->handshakeRecvWord2 = recv & mask;
                      g->sendWord = 0x1911;
                      SendLinkWord();
                      if (WaitForLinkSerialTransferComplete() == 0) {
                        LatchLinkRecvWordsFromSerialRegister();
                        if (*status == 0) {
                          recv = g->recvWord1;
                          hi4 = recv & 0xFF00;
                          if (hi4 == hi2) {
                            recv &= mask;
                            recv <<= 8;
                            recv |= g->handshakeRecvWord2;
                            do { t = 0; } while (0);
                            g->handshakeRecvWord2 = recv;
                            g->sendWord = 0x190F;
                            SendLinkWord();
                            if (WaitForLinkSerialTransferComplete() == 0) {
                              LatchLinkRecvWordsFromSerialRegister();
                              if (*status == 0) {
                                recv = g->recvWord1;
                                if ((recv & 0xFF00) == hi3) {
                                  g->handshakeRecvWord3 = recv & mask;
                                  g->sendWord = 0x1912;
                                  SendLinkWord();
                                  if (WaitForLinkSerialTransferComplete() == 0) {
                                    LatchLinkRecvWordsFromSerialRegister();
                                    if (*status == 0) {
                                      recv = g->recvWord1;
                                      if ((recv & 0xFF00) == hi4) {
                                        g->handshakeRecvWord3 = (recv & mask) << 8 | g->handshakeRecvWord3;
                                        if (CheckLinkChecksumWordsMatch() == 0) {
                                          g->sendWord = 0x1913;
                                          SendLinkWord();
                                          if (WaitForLinkSerialTransferComplete() == 0) {
                                            LatchLinkRecvWordsFromSerialRegister();
                                            if (*status == 0 && g->recvWord1 == 0x2913)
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
    /* The nested do-while(0) wrappers are load-bearing: they raise i's
       allocation priority so it takes r4 as in retail. */
  do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok)
    gLinkState.status = 9;
}

__attribute__((section(".text4_8031FC4")))
void ReceiveLinkChecksumVerdictMode0 (void) {
  int i;
  int failed;
  int unequal;

  gLinkState.protocolStage = 0xC;
  gLinkState.sendWord = 0xA8 << 6;
  unequal = 1;
  failed = 1;
  for (i = 1; i != 0; i--) {
    WaitForVBlank();
    SendLinkWordAndStartTransfer();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      if (gLinkState.status == 0) {
        if (gLinkState.recvWord2 == 0x1B15) {
          unequal = 0;
          failed = 0;
          break;
        } else if (gLinkState.recvWord2 == 0x1B18) {
          unequal = 1;
          failed = 0;
          break;
        }
      }
    }
  }
  if (unequal != 0 || failed != 0)
    gLinkState.status = 0xA;
}

__attribute__((section(".text4_803204C")))
void SendLinkChecksumVerdictMode1 (void) {
  int i;
  int failed;
  int unequal;
  u16 expected;

  gLinkState.protocolStage = 0xC;
  if (gLinkState.recvChecksum == gLinkState.handshakeRecvWord1) {
    gLinkState.sendWord = 0x1B15;
    unequal = 0;
  } else {
    gLinkState.sendWord = 0x1B18;
    unequal = 1;
  }
  failed = 1;
  i = 1;
  expected = 0xA8 << 6;
  do {
    SendLinkWord();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      if (gLinkState.status == 0 && gLinkState.recvWord1 == expected) {
        failed = 0;
        break;
      }
    }
    i--;
  } while (i != 0);
  if (unequal != 0 || failed != 0)
    gLinkState.status = 0xA;
}

__attribute__((section(".text4_80321CC")))
void SendLinkDataByPolling (void) {
  struct LinkState *g;
  struct LinkState *g2;
  int failed;
  int counter;
  u16 expected;

  gLinkState.protocolStage = 3;
  failed = 0;
  if (gLinkState.transferCounter < gLinkState.transferWordLimit) {
    g2 = &gLinkState;
outer:
    counter = 12;
    WaitForVBlank();
    if (failed == 0 && g2->transferCounter < g2->transferWordLimit) {
      g = &gLinkState;
      expected = 0x14FD;
      do {
inner:
        g->sendWord = *g->sendPtr | (0x8C << 6);
        SetLinkPollingTimerReload(0xD880);
        StartLinkTimer();
        if (WaitForLinkTimerOverflowFlag() != 0) {
          StopLinkTimer();
          failed = 1;
        }
        else {
          SendLinkWordAndStartTransfer();
          if (WaitForLinkSerialTransferComplete() != 0)
            failed = 1;
          else if (g->status != 0)
            failed = 1;
          else {
            LatchLinkRecvWordsFromSerialRegister();
            if (g->recvWord2 != expected)
              failed = 1;
            else {
              g->transferCounter++;
              g->sendPtr++;
              do { counter--; } while (0);
            }
          }
        }
innerTest:
        if (counter == 0)
          goto post;
        if (failed != 0)
          goto post;
        if (g->transferCounter < g->transferWordLimit)
          goto inner;
      } while (0);
    }
post:
    StopLinkTimer();
    if (failed != 0)
      goto err;
    if (g2->transferCounter < g2->transferWordLimit)
      goto outer;
  }
  if (failed == 0)
    goto done;
err:
  gLinkState.status = 4;
done:
  ;
}

__attribute__((section(".text4_80320C8")))
void SendLinkChecksumVerdictMode0 (void) {
  int i;
  struct LinkState *g;
  int ok;
  int mode;
  u16 expected;

  g = &gLinkState;
  g->protocolStage = 0xC;
  if (g->recvChecksum == g->handshakeRecvWord1) {
    g->sendWord = 0x2B15;
    mode = 0;
  } else {
    g->sendWord = 0x2B18;
    mode = 1;
  }
  ok = 1;
  i = 1;
  expected = 0xD0 << 5;
  do {
    WaitForVBlank();
    SendLinkWordAndStartTransfer();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      if (gLinkState.status == 0) {
        if (gLinkState.recvWord2 == expected) {
          ok = 0;
          goto final;
        }
      }
    }
    /* The nested do-while(0) wrappers around i-- are load-bearing: they raise
       i's allocation priority so it takes r4 as in retail. */
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
final:
  if (mode != 0 || ok != 0)
    gLinkState.status = 10;
}

__attribute__((section(".text4_8032148")))
void ReceiveLinkChecksumVerdictMode1 (void) {
  int i;
  struct LinkState *g;
  int ok;
  int mode;
  u16 expected;
  u16 expected2;

  g = &gLinkState;
  g->protocolStage = 0xC;
  g->sendWord = 0xD0 << 5;
  mode = 0;
  ok = 1;
  i = 1;
  expected = 0x2B15;
  expected2 = 0x2B18;
  goto loop_top;
second:
  if (gLinkState.recvWord1 == expected2) {
    mode = 1;
    goto okc;
  }
dec:
  /* The nested do-while(0) wrappers around i-- are load-bearing: they raise
     i's allocation priority so it takes r4 as in retail. */
  do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  if (i == 0)
    goto final;
loop_top:
  SendLinkWord();
  if (WaitForLinkSerialTransferComplete() != 0)
    goto dec;
  LatchLinkRecvWordsFromSerialRegister();
  if (gLinkState.status != 0)
    goto dec;
  if (gLinkState.recvWord1 == expected) {
    mode = 0;
    goto okc;
  }
  goto second;
okc:
  /* The do-while(0) wrappers around ok = 0 are load-bearing: they raise
     ok's allocation priority so it takes r5 ahead of mode (r6), as in retail. */
  do { do { ok = 0; } while (0); } while (0);
final:
  if (mode != 0 || ok != 0)
    gLinkState.status = 10;
}

__attribute__((section(".text4_after_80327B8")))
void CopyLinkInterruptHandlersToIwram(void) {
  CpuSet((void *)HandleLinkSendInterruptInline, (void *)0x03001478, 0x04000040);
  CpuSet((void *)HandleLinkReceiveInterruptInline, (void *)0x03001578, 0x04000040);
}

void SendLinkHandshakeMode0 (void);
void ReceiveLinkHandshakeMode1 (void);

__attribute__((section(".text4_8031090")))
void ExchangeLinkDataAsInitiator (void) {
  struct LinkState *g = &gLinkState;

  if (g->handshakeMode == 0) {
    ExchangeLinkHandshakeStep2Mode0();
    if (g->status != 0)
      return;
    SendLinkHandshakeMode0();
    if (g->status != 0)
      return;
    ResetLinkTimerCounter();
    EnableLinkTimerInterrupt();
    SendLinkDataByPolling();
    DisableLinkTimerInterrupt();
    if (g->status != 0)
      return;
    WaitForVBlank();
    ExchangeLinkHandshakeStep13Mode0();
    if (g->status != 0)
      return;
    ReceiveLinkChecksumVerdictMode0();
    if (g->status != 0)
      return;
    ExchangeLinkHandshakeStep9Mode0();
  } else if (g->handshakeMode == 1) {
    ExchangeLinkHandshakeStep2Mode1();
    if (g->status != 0)
      return;
    ReceiveLinkHandshakeMode1();
    if (g->status != 0)
      return;
    ReceiveLinkDataViaInterrupt();
    if (g->status != 0)
      return;
    ExchangeLinkHandshakeStep13Mode1();
    if (g->status != 0)
      return;
    SendLinkChecksumVerdictMode1();
    if (g->status != 0)
      return;
    ExchangeLinkHandshakeStep9Mode1();
  }
}


/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following asm function
   with a Thumb NOP (c0 46) instead. */
asm(".section .text4_8031090\n\t.byte 0, 0\n");

__attribute__((section(".text_8030D70")))
void StopLinkTimerOnTimerInterrupt (void) {
  REG_TM3CNT_H &= 0xFF3F;
}
asm(".align 2, 0");

__attribute__((section(".text_8032558")))
void RunLinkHandshakeStep13ByMode (void) {
  int i;
  for (i = 1; i != 0; i--) {
    switch (gLinkState.handshakeMode) {
      case 0:
        ExchangeLinkHandshakeStep13Mode0();
        break;
      case 1:
        ExchangeLinkHandshakeStep13Mode1();
        break;
      default:
        gLinkState.status = 15;
        break;
    }
    if (gLinkState.status == 0)
      break;
  }
}
asm(".align 2, 0");

__attribute__((section(".text_8032598")))
void RunLinkHandshakeStep9ByMode (void) {
  int i;
  for (i = 1; i != 0; i--) {
    switch (gLinkState.handshakeMode) {
      case 0:
        ExchangeLinkHandshakeStep9Mode0();
        break;
      case 1:
        ExchangeLinkHandshakeStep9Mode1();
        break;
      default:
        gLinkState.status = 3;
        break;
    }
  }
}
asm(".align 2, 0");

/* Link handshake step (mode 1): send the two bytes of gLinkState.dataChecksum with
 * mode bits, expecting the 0x290D..0x2913 reply sequence.  Retries three
 * times; on final failure sets status = 8.  Master-side twin of SendLinkHandshakeMode0
 * (trade_menu.c).  The mask/z locals, z being assigned only after its first
 * use, the u16 types and the do-while(0) wrappers are all load-bearing for
 * register allocation: initialising z earlier does not match. */
__attribute__((section(".text4_8031E20")))
void SendLinkHandshakeMode1 (void) {
  int i; struct LinkState *g; u8 *status; int ok = 1;
  u16 saved; u16 lo; u32 sendLo; u32 sendHi; u32 hi;
  u32 z;
  u32 mask;
  gLinkState.protocolStage = 10;
  saved = gLinkState.dataChecksum;
  i = 3;
  g = &gLinkState;
  lo = saved & 0xFF;
  lo |= 0x1700;
  mask = 0xFF;
  sendLo = lo; do { sendLo |= z; } while (0);
  z = 0;
  do {
    g->sendWord = sendLo;
    SendLinkWord();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        if (g->recvWord1 == 0x290D) {
          hi = saved >> 8;
          sendHi = hi;
          sendHi &= mask;
          sendHi = (u16)(sendHi | 0x1800);
          sendHi |= z;
          g->sendWord = sendHi;
          SendLinkWord();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              if (g->recvWord1 == 0x2910) {
                g->sendWord = sendLo;
                SendLinkWord();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0) {
                    if (g->recvWord1 == 0x290E) {
                      g->sendWord = sendHi;
                      SendLinkWord();
                      if (WaitForLinkSerialTransferComplete() == 0) {
                        LatchLinkRecvWordsFromSerialRegister();
                        if (*status == 0) {
                          if (g->recvWord1 == 0x2911) {
                            g->sendWord = lo;
                            SendLinkWord();
                            if (WaitForLinkSerialTransferComplete() == 0) {
                              LatchLinkRecvWordsFromSerialRegister();
                              if (*status == 0) {
                                if (g->recvWord1 == 0x290F) {
                                  do { do { do { do { g->sendWord = (hi & mask) | 0x1800; } while (0); } while (0); } while (0); } while (0);
                                  SendLinkWord();
                                  if (WaitForLinkSerialTransferComplete() == 0) {
                                    LatchLinkRecvWordsFromSerialRegister();
                                    if (*status == 0) {
                                      if (g->recvWord1 == 0x2912) {
                                        g->sendWord = 0x1913;
                                        SendLinkWord();
                                        if (WaitForLinkSerialTransferComplete() == 0) {
                                          LatchLinkRecvWordsFromSerialRegister();
                                          if (*status == 0) {
                                            if (g->recvWord1 == 0x2913) return;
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
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok) gLinkState.status = 8;
}
