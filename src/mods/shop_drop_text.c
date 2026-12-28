#include "global.h"
#include "mods.h"
#include "duel.h"
#include "text.h"
#include "ui_mods.h"

#if MOD_SHOP_DROP_TEXT

#define LINE_WIDTH 28
#define SUFFIX_WIDTH 3 /* " xN" */

static const u8 sText_Header[] = "Added to shop:";
/* The textbox draws digits only in their two-byte form. */
static const u8 sText_Counts[] = _("123");

void AddRecordedCardDrop(u32 slot, u16 cardId) {
  gShopDrops[slot] = cardId;
}

/* One name per line, cut to fit; characters above 127 take two bytes. */
static u8 *AppendName(u8 *dest, u16 cardId) {
  const u8 *name;
  u32 glyphs = 0;
  u32 i;

  SetCardInfo(cardId);
  name = GetCurrentLanguageString(gCardInfo.name);
  for (i = 0; name[i] && name[i] != '$' && glyphs < LINE_WIDTH - SUFFIX_WIDTH; glyphs++) {
    if (name[i] > 127)
      *dest++ = name[i++];
    *dest++ = name[i++];
  }
  return dest;
}

void DisplayShopDropText(void) {
  u8 buffer[192];
  u8 *write = buffer;
  u32 i, j;

  for (i = 0; sText_Header[i]; i++)
    *write++ = sText_Header[i];
  for (i = 0; i < 3; i++) {
    u32 count = 0;

    if (gShopDrops[i] == CARD_NONE)
      continue;
    for (j = 0; j < i; j++)
      if (gShopDrops[j] == gShopDrops[i])
        break;
    if (j < i)
      continue; /* already listed */
    for (j = i; j < 3; j++)
      if (gShopDrops[j] == gShopDrops[i])
        count++;
    *write++ = '#';
    *write++ = '0'; /* new line */
    write = AppendName(write, gShopDrops[i]);
    if (count > 1) {
      *write++ = ' ';
      *write++ = 'x';
      *write++ = sText_Counts[(count - 1) * 2];
      *write++ = sText_Counts[(count - 1) * 2 + 1];
    }
  }
  *write++ = '#';
  *write++ = '1'; /* wait for a button */
  *write = 0;
  DisplayDuelTextStringWithCards(buffer, 0, 0, 0, 0);
}

#endif
