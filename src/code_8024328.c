#include "global.h"

// Unreferenced empty callback stub (twin of HandleLinkDuelDefaultState, which is used as
// the default entry in the duel callback table at 0x08E010A4 in data5.s).
// Retail body is a lone `bx lr` in a 4-byte slot at 0x08024328..0x0802432B
// (zero padding after it, as for HandleLinkDuelDefaultState at 0x08024324).
void EmptyFunc_8024328(void)
{
}

extern u8 gLinkRecvBuffer[];

struct LinkPacketSegment {
    u8 *ptr;
    u32 len;
};
extern struct LinkPacketSegment gLinkPacketSegmentsA[];

// Copies bytes from the sequential IWRAM buffer at gLinkRecvBuffer out through
// each destination pointer in the NULL-terminated segment table at
// 0x080C19D8, advancing through the buffer by each segment's length.
// Placed in its own section so it lands at 0x080243CC between the
// still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text_80243CC")))
void UnpackReceivedLinkDuelTurnEndPacket(void)
{
    u8 *src = gLinkRecvBuffer;
    s32 i;
    u8 *dst;
    u32 len;
    for (i = 0; gLinkPacketSegmentsA[i].ptr != 0; i++) {
        dst = gLinkPacketSegmentsA[i].ptr;
        len = gLinkPacketSegmentsA[i].len;
        while (len != 0) {
            *dst++ = *src++;
            len--;
        }
    }
}
extern u8 gLinkSendBuffer[];

void InitializeLinkTransferState(void);
void PerformLinkHandshakeWithRetries(void);
u16 ComputeLinkDataChecksum(u8 *data, u32 len);
void ExchangeLinkDataForLinkRoles(void);

// Placed in .text right after EmptyFunc_8024328, landing at 0x0802432C between
// EmptyFunc_8024328 and ExchangeLinkDuelPacketWithChecksum.
void StartZeroLengthLinkTransfer(void)
{
    InitializeLinkTransferState();
    gLinkState.sendBufferBase = gLinkSendBuffer;
    gLinkState.recvBufferBase = gLinkRecvBuffer;
    gLinkState.transferWordLimit = 0;
    PerformLinkHandshakeWithRetries();
}

// Sets up the checksum state at gLinkState over the 0x200-byte buffer at
// gLinkSendBuffer, stores its checksum, then runs ExchangeLinkDataForLinkRoles. Placed in .text
// right after StartZeroLengthLinkTransfer, landing at 0x08024354.
void ExchangeLinkDuelPacketWithChecksum(void)
{
    gLinkState.sendBufferBase = gLinkSendBuffer;
    gLinkState.recvBufferBase = gLinkRecvBuffer;
    gLinkState.transferWordLimit = 0x200;
    gLinkState.dataChecksum = ComputeLinkDataChecksum(gLinkSendBuffer, 0x200);
    ExchangeLinkDataForLinkRoles();
}

struct LinkPacketChunk {
  u8 *data;
  u32 size;
};

extern struct LinkPacketChunk gLinkPacketChunksA[];

// Copies each entry's bytes from the ROM table at 0x080C1A68 into the
// IWRAM buffer at 0x03000C78, stopping at the first entry with a NULL
// data pointer. Placed in its own section so it lands at 0x08024414
// between the still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text2_8024414")))
void PrepareLinkDuelAttackPacket(void)
{
  u8 *dst = gLinkSendBuffer;
  s32 i;
  for (i = 0; gLinkPacketChunksA[i].data != 0; i++) {
    u8 *src = gLinkPacketChunksA[i].data;
    u32 len = gLinkPacketChunksA[i].size;
    while (len != 0) {
      *dst++ = *src++;
      len--;
    }
  }
}

extern struct LinkPacketChunk gLinkPacketChunksB[];

// Copies each entry's bytes from the ROM table at 0x080C1BC8 into the
// IWRAM buffer at 0x03000C78, stopping at the first entry with a NULL
// data pointer. Placed in its own section so it lands at 0x080244B8
// between the still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text2_80244B8")))
void PrepareLinkDuelEffectTextPacket(void)
{
  u8 *dst = gLinkSendBuffer;
  s32 i;
  for (i = 0; gLinkPacketChunksB[i].data != 0; i++) {
    u8 *src = gLinkPacketChunksB[i].data;
    u32 len = gLinkPacketChunksB[i].size;
    while (len != 0) {
      *dst++ = *src++;
      len--;
    }
  }
}

struct UnkChunk
{
    u8 *data;
    u32 len;
};

extern struct UnkChunk gLinkPacketChunksC[];

__attribute__((section(".text2sub8024384")))
void PrepareLinkDuelTurnEndPacket(void)
{
    u8 *dst = gLinkSendBuffer;
    s32 i;

    for (i = 0; gLinkPacketChunksC[i].data != NULL; i++) {
        u8 *src = gLinkPacketChunksC[i].data;
        u32 len = gLinkPacketChunksC[i].len;

        while (len != 0) {
            *dst++ = *src++;
            len--;
        }
    }
}

struct Unk080C1B18Entry {
    u8 *ptr;
    u32 len;
};

extern struct Unk080C1B18Entry gLinkPacketTableC[];
void MirrorBattleResultCode(void);
void MirrorDuelCursorCoordinates(void);
void SetCursorToDestForBattleResultCodes(u8 arg);

__attribute__((section(".text2_802445C")))
void UnpackReceivedLinkDuelAttackPacket(void)
{
    u8 *src = gLinkRecvBuffer;
    s32 i;
    u8 *dst;
    u32 len;
    for (i = 0; gLinkPacketTableC[i].ptr != 0; i++) {
        dst = gLinkPacketTableC[i].ptr;
        len = gLinkPacketTableC[i].len;
        while (len != 0) {
            *dst++ = *src++;
            len--;
        }
    }
    MirrorBattleResultCode();
    MirrorDuelCursorCoordinates();
    SetCursorToDestForBattleResultCodes(gBattleResultData.resultCode);
}

extern struct LinkPacketSegment gLinkPacketSegmentsB[];

__attribute__((section(".text2sub8024500")))
void UnpackReceivedLinkDuelEffectTextPacket(void)
{
    u8 *src = gLinkRecvBuffer;
    s32 i;
    u8 *dst;
    u32 len;
    for (i = 0; gLinkPacketSegmentsB[i].ptr != 0; i++) {
        dst = gLinkPacketSegmentsB[i].ptr;
        len = gLinkPacketSegmentsB[i].len;
        while (len != 0) {
            *dst++ = *src++;
            len--;
        }
    }
}

extern void (*gLinkDuelStateHandlers[])(void);

// Dispatches through the link-duel state table at 0x08E010A4 using the
// state byte gLinkSendState. Placed in its own section so it lands at 0x08024548
// between the still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text2sub8024548")))
void DispatchLinkDuelSendHandler(void)
{
    gLinkDuelStateHandlers[gLinkSendState]();
}

__attribute__((section(".text2sub8024568")))
void DispatchReceivedLinkDuelPacketHandler(void)
{
    void (**tbl)(void) = &gLinkDuelStateHandlers[10];
    tbl[gLinkRecvBuffer[0]]();
}
