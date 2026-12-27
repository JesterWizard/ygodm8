#include "global.h"

// Unreferenced empty callback stub (twin of HandleLinkDuelDefaultState, which is used as
// the default entry in the duel callback table at 0x08E010A4 in data5.s).
// Retail body is a lone `bx lr` in a 4-byte slot at 0x08024328..0x0802432B
// (zero padding after it, as for HandleLinkDuelDefaultState at 0x08024324).
void EmptyFunc_8024328(void)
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
void UnpackReceivedLinkDuelTurnEndPacket(void)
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
extern u8 g3000C78[];

void InitializeLinkTransferState(void);
void PerformLinkHandshakeWithRetries(void);
u16 ComputeLinkDataChecksum(u8 *data, u32 len);
void ExchangeLinkDataForLinkRoles(void);

// Placed in .text right after EmptyFunc_8024328, landing at 0x0802432C between
// EmptyFunc_8024328 and ExchangeLinkDuelPacketWithChecksum.
void StartZeroLengthLinkTransfer(void)
{
    InitializeLinkTransferState();
    g3000C38.sendBufferBase = g3000C78;
    g3000C38.recvBufferBase = g3001078;
    g3000C38.transferWordLimit = 0;
    PerformLinkHandshakeWithRetries();
}

// Sets up the checksum state at g3000C38 over the 0x200-byte buffer at
// g3000C78, stores its checksum, then runs ExchangeLinkDataForLinkRoles. Placed in .text
// right after StartZeroLengthLinkTransfer, landing at 0x08024354.
void ExchangeLinkDuelPacketWithChecksum(void)
{
    g3000C38.sendBufferBase = g3000C78;
    g3000C38.recvBufferBase = g3001078;
    g3000C38.transferWordLimit = 0x200;
    g3000C38.dataChecksum = ComputeLinkDataChecksum(g3000C78, 0x200);
    ExchangeLinkDataForLinkRoles();
}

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
void PrepareLinkDuelAttackPacket(void)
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

struct Unk80C1BC8Entry {
  u8 *data;
  u32 size;
};

extern struct Unk80C1BC8Entry g80C1BC8[];

// Copies each entry's bytes from the ROM table at 0x080C1BC8 into the
// IWRAM buffer at 0x03000C78, stopping at the first entry with a NULL
// data pointer. Placed in its own section so it lands at 0x080244B8
// between the still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text2_80244B8")))
void PrepareLinkDuelEffectTextPacket(void)
{
  u8 *dst = g3000C78;
  s32 i;
  for (i = 0; g80C1BC8[i].data != 0; i++) {
    u8 *src = g80C1BC8[i].data;
    u32 len = g80C1BC8[i].size;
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

extern struct UnkChunk g80C1948[];

__attribute__((section(".text2sub8024384")))
void PrepareLinkDuelTurnEndPacket(void)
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

struct Unk080C1B18Entry {
    u8 *ptr;
    u32 len;
};

extern struct Unk080C1B18Entry g80C1B18[];
void MirrorBattleResultCode(void);
void MirrorDuelCursorCoordinates(void);
void SetCursorToDestForBattleResultCodes(u8 arg);

__attribute__((section(".text2_802445C")))
void UnpackReceivedLinkDuelAttackPacket(void)
{
    u8 *src = g3001078;
    s32 i;
    u8 *dst;
    u32 len;
    for (i = 0; g80C1B18[i].ptr != 0; i++) {
        dst = g80C1B18[i].ptr;
        len = g80C1B18[i].len;
        while (len != 0) {
            *dst++ = *src++;
            len--;
        }
    }
    MirrorBattleResultCode();
    MirrorDuelCursorCoordinates();
    SetCursorToDestForBattleResultCodes(gUnk2023EA0.resultCode);
}

extern struct Unk080C19D8Entry g80C1C60[];

__attribute__((section(".text2sub8024500")))
void UnpackReceivedLinkDuelEffectTextPacket(void)
{
    u8 *src = g3001078;
    s32 i;
    u8 *dst;
    u32 len;
    for (i = 0; g80C1C60[i].ptr != 0; i++) {
        dst = g80C1C60[i].ptr;
        len = g80C1C60[i].len;
        while (len != 0) {
            *dst++ = *src++;
            len--;
        }
    }
}

extern void (*gUnk_8E010A4[])(void);

// Dispatches through the link-duel state table at 0x08E010A4 using the
// state byte g2021D98. Placed in its own section so it lands at 0x08024548
// between the still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".text2sub8024548")))
void DispatchLinkDuelSendHandler(void)
{
    gUnk_8E010A4[g2021D98]();
}

__attribute__((section(".text2sub8024568")))
void DispatchReceivedLinkDuelPacketHandler(void)
{
    void (**tbl)(void) = &gUnk_8E010A4[10];
    tbl[g3001078[0]]();
}
