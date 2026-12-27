#include "global.h"

unsigned char g2020DC8; //where the player came from
unsigned char g2020DCC; //where the player is going
unsigned char g2020DD0; //world map state (how many places are unlocked)

static void LoadWorldMapGfx (unsigned char, unsigned char);
extern unsigned char gWorldMapTiles[];
extern unsigned short gWorldMapPalette[];


extern struct Unk8DF76F8 {
  unsigned char unk0;
  struct {u16 a, b, c;}* unk4; // (cursor sprites)
} * gUnk_8DF76F8[];

extern u16 gOamBuffer[];
void sub_80055D8 (void);
void sub_8005590 (void);


extern u16 gPressedButtons;
extern u16 gNewButtons;

extern u16 gUnk_8DF79F8[];
extern unsigned char gUnk_8DF7A18[];

extern struct Unk_8DF7A28 {
  u16 unk0;
  unsigned char unk2;
  unsigned char filler3[0x20];
  unsigned char unk23;
  unsigned char unk24;
} * gUnk_8DF7A28;

extern unsigned char gSharedMem[];

extern u32 gUnk_80746F8[];
extern u16 gWorldMapTilemap[][30];
extern u16 gUnk_8073BA0[][30];
extern u16 gUnk_8066BA0[][320];
extern unsigned char sText_ClockTowerSquare[];
extern unsigned char sText_DominoStation[];
extern unsigned char sText_EgyptExhibition[];
extern unsigned char sText_DominoPier[];
extern unsigned char sText_Italy[];
extern unsigned char sText_China[];
extern unsigned char sText_Canada[];
extern unsigned char sText_Galapagos[];
extern unsigned char sText_PegasusIsland[];
extern unsigned char sText_Dungeon[];
extern unsigned char sText_PegasusCastle[];
extern unsigned char sText_HallOfEternity[];

extern unsigned char *gUnk_8DF79B8[];
extern unsigned char *gUnk_8DF7978[];
extern u16 gUnk_80741B8[];
extern u16 gUnk_8072EA0[];
extern u16 gUnk_80741D8[];
extern u16 gUnk_8074400[];

unsigned char sub_80056CC(unsigned char);
void sub_80054C4(unsigned char);
void sub_80056AC (void);
void sub_80052E4 (unsigned char);
void sub_800521C (unsigned char);
void sub_80056F8 (void);
void ClearGraphicsBuffers (void);


void WorldMapMain (void) {
  unsigned char cursor = sub_80056CC(g2020DC8);
  unsigned char state = g2020DD0 & 0xF;
  unsigned char *tbl;
  u16 *avail;
  LoadWorldMapGfx(cursor, state);
  PlayMusic(MUSIC_WORLD_MAP);
  // Form tbl addresses as cursor + tbl: retail adds the index first.
  tbl = gUnk_8DF7A18;
  avail = gUnk_8DF79F8;
  while (!(gNewButtons & 3)) {
    if (gPressedButtons & 0xF0) {
      if (gUnk_8DF7A28->unk0 & 0x60)
        do {
          if (cursor)
            cursor--;
          else
            cursor = 12;
          PlayMusic(SFX_MOVE_CURSOR);
        } while (!((avail[state] >> *(unsigned char *)(cursor + (u32)tbl)) & 1));
      else if (gUnk_8DF7A28->unk0 & 0x90)
        do {
          if (cursor < 12)
            cursor++;
          else
            cursor = 0;
          PlayMusic(SFX_MOVE_CURSOR);
        } while (!((avail[state] >> *(unsigned char *)(cursor + (u32)tbl)) & 1));
      sub_80054C4(*(unsigned char *)(cursor + (u32)tbl));
    }
    sub_80056AC();
    sub_800521C(*(unsigned char *)(cursor + (u32)tbl));
    sub_80052E4(state);
    LoadOam();
    LoadPalettes();
    WaitForVBlank();
    sub_8005590();
  }
  PlayMusic(SFX_SELECT);
  sub_80056F8();
  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();
  g2020DCC = *(unsigned char *)(cursor + (u32)tbl);
}

static void LoadWorldMapGfx (unsigned char arg0, unsigned char arg1) {
  unsigned short i;
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();
  LZ77UnCompWram(gWorldMapTiles, gVramBuffer);
  for (i = 0; i < 20; i++)
    DmaCopy16(3, gWorldMapTilemap[i], gVramBuffer + 0x9800 + i * 64, 60);
  for (i = 0; i < 2; i++)
    DmaCopy16(3, gUnk_8073BA0[i], gVramBuffer + 0xA014 + i * 64, 60);
  for (i = 0; i < 6; i++)
    CpuCopy16(gUnk_8066BA0[i], gVramBuffer + 0x10000 + i * 0x400, 640);
  LZ77UnCompWram(gUnk_80746F8, gVramBuffer + 0x14000);

  // Location names
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xC020, sText_ClockTowerSquare, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xC520, sText_DominoStation, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xCA20, sText_EgyptExhibition, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xCF20, sText_DominoPier, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xD420, sText_Italy, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xD920, sText_China, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xDE20, sText_Canada, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xE320, sText_Galapagos, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xE820, sText_PegasusIsland, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xED20, sText_Dungeon, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xF220, sText_PegasusCastle, 0x901);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xF720, sText_HallOfEternity, 0x901);

  CpuCopy16(gWorldMapPalette, gPaletteBuffer, 0x180);
  CpuCopy16(gUnk_80741B8, gPaletteBuffer + 0xF0, 0x20);
  CpuCopy16(gUnk_8072EA0, gPaletteBuffer + 0x100, 0x100);
  CpuCopy16(gUnk_80741D8, gPaletteBuffer + 0x180, 0x20);
  CpuCopy16(gUnk_8074400, gPaletteBuffer + 0x190, 0x20);

  SetVBlankCallback(sub_80055D8);
  sub_80054C4(gUnk_8DF7A18[arg0]);
  sub_80056AC();
  sub_800521C(gUnk_8DF7A18[arg0]);
  sub_80052E4(arg1);
  LoadOam();
  LoadVRAM();
  LoadPalettes();
  WaitForVBlank();
}

//cursor sprites
void sub_800521C (unsigned char arg0) {
  if (gUnk_8DF7A28->unk23 == gUnk_8DF76F8[arg0][gUnk_8DF7A28->unk24].unk0) {
    gUnk_8DF7A28->unk23 = 0;
    gUnk_8DF7A28->unk24++;
    if (gUnk_8DF7A28->unk24 > 3)
      gUnk_8DF7A28->unk24 = 0;
  }
  else
    gUnk_8DF7A28->unk23++;

  ((u32*)(gOamBuffer + 8))[0] = ((gUnk_8DF76F8[arg0][gUnk_8DF7A28->unk24].unk4->b & 0x1FF) << 16) |
           (gUnk_8DF76F8[arg0][gUnk_8DF7A28->unk24].unk4->a & 0xFF) |
           0x80000000;
  ((u32*)(gOamBuffer + 8))[1] = gUnk_8DF76F8[arg0][gUnk_8DF7A28->unk24].unk4->c | 0x8200;
  ((u32*)(gOamBuffer + 8))[2] = ((gUnk_8DF76F8[arg0][gUnk_8DF7A28->unk24].unk4->b & 0x1FF) << 16) |
           (gUnk_8DF76F8[arg0][gUnk_8DF7A28->unk24].unk4->a & 0xFF) |
           0x80000800;
  ((u32*)(gOamBuffer + 8))[3] = gUnk_8DF76F8[arg0][gUnk_8DF7A28->unk24].unk4->c | 0x8200;
}

// Placed in its own section so it lands at 0x080054C4 between the
// still-asm helpers in asm/world_map.s (see ldscript.ld).
__attribute__((section(".text_80054C4")))
void sub_80054C4 (unsigned char arg0) {
  unsigned char i;
  for (i = 0; i <= 5; i++)
    CpuSet(gUnk_8DF79B8[arg0] + i * 640, gVramBuffer + 0x10000 + i * 0x400, 0x140);
  CpuSet(gUnk_8DF7978[arg0], (void *)0x02000200, 0x80);
  for (i = 0; i <= 1; i++)
    DmaCopy16(3, gUnk_8073BA0[i + arg0 * 2], gVramBuffer + 0xA014 + i * 64, 60);
  CpuSet(gVramBuffer + 0xA000, (void *)0x0600A000, 0x40);
  CpuSet(gVramBuffer + 0x10000, (void *)0x06010000, 0xC00);
}

// Placed in its own section so it lands at 0x08005590 between the
// still-asm helpers in asm/world_map.s (see ldscript.ld).
__attribute__((section(".text_8005590")))
void sub_8005590 (void) {
  if (gNewButtons & ANY_BUTTON) {
    gUnk_8DF7A28->unk0 = gNewButtons;
    gUnk_8DF7A28->unk2 = 10;
  } else if (gUnk_8DF7A28->unk2) {
    gUnk_8DF7A28->unk0 = gNewButtons & ANY_BUTTON;
    gUnk_8DF7A28->unk2--;
  } else {
    gUnk_8DF7A28->unk0 = gPressedButtons;
    gUnk_8DF7A28->unk2 = 5;
  }
}

// Placed in its own section so it lands at 0x080055D8 between the
// still-asm helpers in asm/world_map.s (see ldscript.ld). This is the
// world-map VBlank callback (registered by LoadWorldMapGfx): it hides
// every OAM entry, then sets up the BG2/BG3 display and blending regs.
__attribute__((section(".text_80055D8")))
void sub_80055D8 (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_BG3CNT = 0x1383;
  REG_BG2CNT = 0x140E;
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_DISPCNT = 0x1C00;
  gBLDCNT = 0xC10;
  gBLDALPHA = 0x1010;
  LoadBlendingRegs();
  gBG3HOFS = 0;
  gBG3VOFS = 0;
  gBG2HOFS = 0;
  gBG2VOFS = 0xFF70;
  LoadBgOffsets();
}

// Placed in its own section so it lands at 0x080056AC between the
// still-asm helpers in asm/world_map.s (see ldscript.ld). Writes the
// first four words (two OAM entries) of gOamBuffer.
__attribute__((section(".text_80056AC")))
void sub_80056AC (void) {
  u32 *oam = (u32 *)gOamBuffer;
  oam[0] = 0xC0002070;
  oam[1] = 0;
  oam[2] = 0xC0402070;
  oam[3] = 0x10;
}

// Placed in its own section so it lands at 0x080056CC between the
// still-asm helpers in asm/world_map.s (see ldscript.ld).
__attribute__((section(".text_80056CC")))
unsigned char sub_80056CC (unsigned char arg0) {
  unsigned char key = arg0;
  unsigned char i;
  for (i = 0; i <= 12; i++) {
    if (gUnk_8DF7A18[i] == key)
      return i;
  }
  // No return on this path: retail falls through with arg0 still in r0.
}

// Placed in its own section so it lands at 0x080056F8 after
// sub_80056CC in asm/world_map.s (see ldscript.ld). Called when a
// world-map destination is confirmed: enable brightness blending,
// fade the music out, darken the screen by stepping gBLDY to 0xF,
// then wait before the caller clears the graphics buffers.
__attribute__((section(".text_80056F8")))
void sub_80056F8 (void) {
  u16 i;
  u16 delay = 1;
  u16 interval = 1;
  gBLDCNT = 0xFC;
  gBLDY = 0;
  for (i = 0; i < 15; i++)
    WaitForVBlank();
  FadeOutMusic(4);
  while (gBLDY <= 0xF) {
    if (delay != 0) {
      delay--;
    } else {
      gBLDY++;
      LoadBlendingRegs();
      delay = interval;
    }
    WaitForVBlank();
  }
  for (i = 0; i < 15; i++)
    WaitForVBlank();
}
