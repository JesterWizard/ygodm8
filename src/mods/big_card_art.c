/*
 * Big card art palette extension, from old-mods. Retail big art has 64
 * colours (BG banks 0-3); a card whose art uses more loads 112 colours
 * (banks 0-6), the card-frame palette moves from bank 4 to bank 7, and
 * the detail view's tilemap nibbles are rewritten 4 -> 7. No custom
 * card art exists on this branch yet, so every flag below is 0 and
 * nothing qualifies; the wide copy in print_card.c and the remap here
 * become live when the art pipeline lands. Off by default until then,
 * as on old-mods, where it was known to corrupt art and border.
 * See documentation/big-card-art-palette-extension.md.
 */
#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "card.h"

#if MOD_BIG_CARD_ART_PALETTE_EXTENSION

const unsigned char gCardArtUsesExtendedPalette[NUM_CARDS] = {0};

unsigned char CardUsesExtendedBigCardPalette(unsigned short cardId) {
  return MOD_ON(BIG_CARD_ART_PALETTE_EXTENSION)
         && gCardArtUsesExtendedPalette[cardId] != 0;
}

void ApplyCardDetailPaletteExtension(void) {
  u16 *maps[3];
  u8 m;
  int row;
  int col;

  if (!CardUsesExtendedBigCardPalette(gCardInfo.id))
    return;
  CpuCopy16(gPaletteBuffer + 4 * 16, gPaletteBuffer + 7 * 16, 32);
  maps[0] = gBgVram.sbb1F[0];
  maps[1] = gBgVram.sbb1E[0];
  maps[2] = gBgVram.sbb1D[0];
  for (m = 0; m < 3; m++) {
    for (row = 0; row < 20; row++) {
      for (col = 0; col < 32; col++) {
        u16 *entry = &maps[m][row * 32 + col];

        if ((*entry >> 12) == 4)
          *entry = (*entry & 0x0FFF) | (7 << 12);
      }
    }
  }
}

#endif
