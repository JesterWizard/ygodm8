#include "global.h"

struct OamStuff {
  u16 attr0;
  u16 attr1;
  u16 attr2;
  u16 attr3;
};

struct SpriteAnimGroup {
  u8 duration;
  u8 spriteCount;
  struct OamStuff *sprites;
};

struct GameMenuData {
  u8 action;
  u8 cursorState;
  u8 textAnimationState;
  u8 textAnimationCounter;
  u8 cursorAnimationState;
  u8 cursorAnimationCounter;
};

extern unsigned short gOamBuffer[];
extern u8 gTabTableB[];
extern u8 gTabTableA[];
extern struct SpriteAnimGroup *gSpriteAnimGroupTable[];

// Split into its own TU so the pseudo numbering of this function alone
// decides the allocation (in src/main_menu.c the same body loses sl
// to the shared 0xC00 constant pseudo).
//
// Load-bearing forms:
// - c2 is initialized at entry and only used by the == branch's second
//   store. Its pseudo spills, so reload rematerializes 0xC00 into a
//   scratch register on every iteration, exactly as retail does; a
//   literal 0xC00 there is loop-hoisted into ip/sl and evicts the
//   table base. The == branch's first store (0x400) and the !=
//   branch's second store (0xC00) stay literals: loop.c hoists those
//   constant pseudos into ip in the branch preheaders.
// - tabA/tabB are entry-initialized u32 table addresses and the index
//   is added first (i + tabA). Both symbol expressions are then
//   available to gcse at both branch entries, producing the retail
//   pool-load temps in r2 and the reload-scratch rotation that
//   follows from them; the i-first add also matches retail's operand
//   order. Direct tabA[i] indexing loses both effects.
// - *oam++ = *oam in the != branch's first store reproduces retail's
//   double store (same idiom as DrawSelectedGameMenuCursorOam).
__attribute__((section(".text_8024B94")))
void CopyGameMenuOptionOamEntries (struct GameMenuData *menuData) {
  unsigned i;
  unsigned j;
  struct SpriteAnimGroup *temp;
  u32 *oam;
  u8 id;
  struct SpriteAnimGroup **tbl;
  u32 tabA = (u32)gTabTableA;
  u32 tabB = (u32)gTabTableB;
  u32 c2 = 0xC00;
  struct OamStuff *oam2 = ((struct OamStuff *)gOamBuffer) + 3;

  i = 0;
  tbl = gSpriteAnimGroupTable;
  do {
    if (i == menuData->cursorState) {
      id = *(u8 *)(i + tabA);
      temp = tbl[id];
      oam = (u32 *)oam2;
      for (j = 0; j < temp->spriteCount; j++) {
        *oam = ((temp->sprites[j].attr1 << 16) | temp->sprites[j].attr0) & 0xFFFFF3FF;
        *oam |= 0x400;
        oam++;
        *oam = temp->sprites[j].attr2 & 0xFFFFF3FF;
        *oam |= c2;
        oam++;
      }
    } else {
      id = *(u8 *)(i + tabB);
      temp = tbl[id];
      oam = (u32 *)oam2;
      for (j = 0; j < temp->spriteCount; j++) {
        *oam = ((temp->sprites[j].attr1 << 16) | temp->sprites[j].attr0) & 0xFFFFF3FF;
        *oam++ = *oam;
        *oam = temp->sprites[j].attr2 & 0xFFFFF3FF;
        *oam |= 0xC00;
        oam++;
      }
    }
    oam2 += tbl[id]->spriteCount;
  } while (++i <= 3);
}
