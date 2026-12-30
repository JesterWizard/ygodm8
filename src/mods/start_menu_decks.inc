/*
 * The start menu with Deck 1, Deck 2 and Deck 3 rows, included by
 * src/start_menu.c. A on a deck makes it the one in use; A on the one in use
 * edits it. See documentation/multiple-decks.md.
 */

/* Two rows taller than retail's three-row menu, and one tile higher. */
#define DECKS_WINDOW   0x1890 /* window 0 from y 24 to 144 */
#define DECKS_TEXT_Y   0xFFD0 /* BG2 scrolled to start the text at y 48 */
#define TEXT_PALETTE   0xF000
#define ACTIVE_PALETTE 0xE000
#define ACTIVE_COLOR   0x27BF /* yellow */
#define DECK_ROWS      3


static void DecksMenuVBlank (void) {
  VBlankCbStartMenuDisplay();
  REG_WIN0V = DECKS_WINDOW;
  gBG2VOFS = DECKS_TEXT_Y;
  LoadBgOffsets();
}

/* The BG2 map of one "Deck n" label: six glyphs of 2x2 tiles from "tile". */
static void WriteDeckLabel (u32 row, u32 tile, u16 palette) {
  u32 i;
  u16 *top = gBgVram.sbb1F[4 + row * 2];
  u16 *bottom = gBgVram.sbb1F[5 + row * 2];

  for (i = 0; i < 30; i++)
    top[i] = bottom[i] = palette;
  for (i = 0; i < 6; i++, tile += 4) {
    top[i * 2] = palette | tile;
    top[i * 2 + 1] = palette | (tile + 1);
    bottom[i * 2] = palette | (tile + 2);
    bottom[i * 2 + 1] = palette | (tile + 3);
  }
}

static void ShowActiveDeck (void) {
  u32 i;

  for (i = 0; i < DECK_ROWS; i++)
    WriteDeckLabel(i, 0xA9 + i * 0x18, i == gModActiveDeck ? ACTIVE_PALETTE : TEXT_PALETTE);
}

static void DecksMenuInit (void) {
  u32 i;

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();
  LZ77UnCompWram(gStartMenuBgTiles, gBgVram.cbb0);
  LoadStartMenuCursorAndTextGraphics();
  for (i = 0; i < DECK_ROWS; i++)
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb2[0x5520 + i * 0x300], (u8 *)gModDeckNames[i], 0x901);
  ShowActiveDeck();
  /* Stretch the frame and the darkened panel down by the two extra rows. */
  for (i = 12; i <= 15; i++) {
    DmaCopy16(3, gRomTileRows_005[10 + (i & 1)], gBgVram.sbb1D[i], 60);
    DmaCopy16(3, gRomTileRows_006[10 + (i & 1)], gBgVram.sbb1C[i], 60);
  }
  for (i = 0; i < 20; i++)
    DmaCopy16(3, gRomTileRows_003[i], gBgVram.sbb1E[i], 60);
  DmaCopy16(3, gRomTileRows_003[13], gBgVram.sbb1E[16], 60);
  DmaCopy16(3, gRomTileRows_003[14], gBgVram.sbb1E[17], 60);
  CpuCopy16(gRomPalette_005, &gPaletteBuffer[0xF0], 32);
  CpuCopy16(gRomPalette_005, &gPaletteBuffer[0xE0], 32);
  gPaletteBuffer[0xE1] = ACTIVE_COLOR;
  SetVBlankCallback(DecksMenuVBlank);
  LoadBgVRAM();
  LoadCharblock4();
  LoadPalettes();
  WaitForVBlank();
  InitTrunkData();
  InitDeckData();
}

/* The messages hide some layers; keep the taller window while they show. */
static void ShowDecksMessage (void (*message)(void)) {
  message();
  DecksMenuInit();
}

static void DecksMenuMain (void) {
  u8 cursor = 0;

  while (1) {
    if (gNewButtons & B_BUTTON) {
      if (!IsPlayerDeckFull()) {
        PlayMusic(SFX_FORBIDDEN);
        ShowDecksMessage(DisplayIncompleteDeckMessage);
      }
      else if (!IsCostWithinCapacity()) {
        PlayMusic(SFX_FORBIDDEN);
        ShowDecksMessage(DisplayCostMessage);
      }
      else
        break;
    }
    if (gNewButtons & DPAD_UP && cursor != 0) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursor--;
    }
    if (gNewButtons & DPAD_DOWN && cursor < 1 + DECK_ROWS) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursor++;
    }
    if (gNewButtons & A_BUTTON) {
      if (cursor == 0) {
        PlayMusic(SFX_SELECT);
        StatusMenu();
        DecksMenuInit();
      }
      else if (cursor == 1) {
        PlayMusic(SFX_SELECT);
        TrunkMenuMain();
        DecksMenuInit();
      }
      else if (cursor - 2 != gModActiveDeck) {
        PlayMusic(SFX_SELECT);
        SelectPlayerDeck(cursor - 2);
        ShowActiveDeck();
        LoadBgVRAM();
      }
      else if (IsPlayerDeckNonempty() == 1) {
        PlayMusic(SFX_SELECT);
        DeckMenuMain();
        DecksMenuInit();
      }
      else
        PlayMusic(SFX_FORBIDDEN);
    }
    UpdateCursorPosition(cursor);
    ((u32 *)&gOamBuffer)[0] -= 8; /* the text sits a tile higher */
    LoadOam();
    WaitForVBlank();
  }
  PlayMusic(SFX_CANCEL);
  DisableDisplay();
}
