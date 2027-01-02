#include "global.h"
#include "mods.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "overworld.h"
#include "summon_animations.h"

#if MOD_SUMMON_ANIMATIONS

/* The overworld's effect descriptor (src/overworld/overworld_gfx_effects.c). */
struct GfxEffect {
  unsigned char effectId;
  unsigned char groupIndex;
  unsigned short xOffset;
  signed short yOffset;
  unsigned char mode : 2;
};

void PlayHorizontallySlidingFullArtEffect(struct GfxEffect *effect);
void PlayVerticalSlideEffectFrames(struct GfxEffect *effect);
void LoadOam(void);
void LoadPalettes(void);
void UpdateAllDuelGfx(void);
extern u8 gEffectTypeTable[];
extern struct OamData gOamBuffer[];

#define DIM_FRAMES 8

/* The full art the story scenes use for this card, or 0. */
static u8 SummonArt(u16 cardId) {
  switch (cardId) {
  case BLUE_EYES_WHITE_DRAGON:
    return GRAPHIC_BLUE_EYES_WHITE_DRAGON_FULL_ART;
  case RED_EYES_B_DRAGON:
    return GRAPHIC_RED_EYES_FULL_ART;
  case HARPIE_LADY_SISTERS:
    return GRAPHIC_HARPIE_LADY_SISTERS_FULL_ART;
  case DARK_MAGICIAN:
    return GRAPHIC_DARK_MAGICIAN_FULL_ART;
  case JINZO:
    return GRAPHIC_JINZO_FULL_ART;
  case MASTER_OF_DRAGON_SOLDIER:
    return GRAPHIC_DRAGON_MASTER_KNIGHT_FULL_ART;
  case SLIFER_THE_SKY_DRAGON:
    return GRAPHIC_SLIFER_FULL_ART;
  case OBELISK_THE_TORMENTOR:
    return GRAPHIC_OBELISK_FULL_ART;
  case THE_WINGED_DRAGON_OF_RA_SPHERE_MODE:
  case THE_WINGED_DRAGON_OF_RA_BATTLE_MODE:
    return GRAPHIC_RA_FULL_ART;
  case THE_WINGED_DRAGON_OF_RA_PHOENIX_MODE:
    return GRAPHIC_PHOENIX_RA_FULL_ART;
  default:
    return 0;
  }
}

/* Whether this card has a full-art summon animation. Callers check this
   so ordinary summons skip the pre-animation board reload (which blanks
   the display for several frames) entirely. */
bool8 HasSummonAnimation(u16 cardId) {
  return SummonArt(cardId) != 0;
}

/* Slides the card's full art over the dimmed board. */
void PlaySummonAnimation(u16 cardId) {
  struct GfxEffect effect;
  u32 frame;

  effect.effectId = SummonArt(cardId);
  if (effect.effectId == 0)
    return;
  effect.groupIndex = 0;
  effect.xOffset = 0;
  effect.yOffset = 0;
  effect.mode = 0;

  /* The board's sprites would share the effect's tiles and palettes. */
  CpuFill16(0, gOamBuffer, 0x400);
  LoadOam();
  for (frame = 0; frame < DIM_FRAMES; frame++) {
    DarkenPaletteRange(gPaletteBuffer, 0, 0x16F, 1);
    WaitForVBlank();
    LoadPalettes();
  }

  if (gEffectTypeTable[effect.effectId] == 3)
    PlayHorizontallySlidingFullArtEffect(&effect);
  else
    PlayVerticalSlideEffectFrames(&effect);

  CpuFill16(0, gOamBuffer, 0x400);
  LoadOam();
  UpdateAllDuelGfx();
}

#endif
