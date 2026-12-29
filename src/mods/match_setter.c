/* Puts a duelist of your choice in the yard outside your house, with the talk
 * and duel scripts they have where the story puts them. */
#include "global.h"
#include "mods.h"
#include "debug_tools.h"
#include "overworld.h"

#if MOD_DEBUG_MENU

#define SPAWN_X 72
#define SPAWN_Y 54
/* 0 is the player, and 13 and 14 the followers. */
#define FIRST_SLOT 1
#define SLOTS_END  13
#define NO_SLOT    0
#define STANDING_FRAME 19

extern u8 gMatchSetterSlot;

void UpdateObjectElevation(u8 object);
void UpdateObjectSpriteAnimationFrame(u8 object);

extern struct Script gDataPtr_08E5F84C;
extern struct Script gDataPtr_08E5F858;
extern struct Script gDataPtr_08EF2FF0;
extern struct Script gDataPtr_08EF2FFC;
extern struct Script gDataPtr_08EF3038;
extern struct Script gDataPtr_08EF3044;
extern struct Script gDataPtr_08E5F870;
extern struct Script gDataPtr_08E5F87C;
extern struct Script gDataPtr_08EF305C;
extern struct Script gDataPtr_08EF3068;
extern struct Script gDataPtr_08E478FC;
extern struct Script gDataPtr_08E4792C;
extern struct Script gDataPtr_08E5F8B8;
extern struct Script gDataPtr_08E5F8DC;
extern struct Script gDataPtr_08E5CBB8;
extern struct Script gDataPtr_08E5CBC4;
extern struct Script gDataPtr_08E6F198;
extern struct Script gDataPtr_08E6F1A4;
extern struct Script gDataPtr_08E4AA48;
extern struct Script gDataPtr_08E4AA78;
extern struct Script gDataPtr_08E50FBC;
extern struct Script gDataPtr_08E50FEC;
extern struct Script gDataPtr_08E427E4;
extern struct Script gDataPtr_08E42814;
extern struct Script gDataPtr_08E4D12C;
extern struct Script gDataPtr_08E4D15C;
extern struct Script gDataPtr_08EF30A4;
extern struct Script gDataPtr_08EF30B0;
extern struct Script gDataPtr_08EB4288;
extern struct Script gDataPtr_08EB42D0;
extern struct Script gDataPtr_08EA3C80;
extern struct Script gDataPtr_08EA3C8C;
extern struct Script gDataPtr_08E5CBDC;
extern struct Script gDataPtr_08E5CBE8;
extern struct Script gDataPtr_08E5CC54;
extern struct Script gDataPtr_08E5CC60;
extern struct Script gDataPtr_08EF2FA8;
extern struct Script gDataPtr_08EF2FB4;
extern struct Script gDataPtr_08EF2FCC;
extern struct Script gDataPtr_08EF2FD8;
extern struct Script gDataPtr_08EF3080;
extern struct Script gDataPtr_08EF308C;
extern struct Script gDataPtr_08EF2F84;
extern struct Script gDataPtr_08EF2F90;
extern struct Script gDataPtr_08EF3014;
extern struct Script gDataPtr_08EF3020;
extern struct Script gDataPtr_08E5F984;
extern struct Script gDataPtr_08E5F990;
extern struct Script gDataPtr_08E952F4;
extern struct Script gDataPtr_08E95300;
extern struct Script gDataPtr_08F03A38;
extern struct Script gDataPtr_08F03A44;
extern struct Script gDataPtr_08E4A988;
extern struct Script gDataPtr_08E4A994;
extern struct Script gDataPtr_08EFDAAC;
extern struct Script gDataPtr_08EFDAB8;

const struct MatchEntry gMatchEntries[] = {
  {"Yugi", &gDataPtr_08E5F84C, &gDataPtr_08E5F858, SPRITE_YUGI},
  {"Atem", &gDataPtr_08EF2FF0, &gDataPtr_08EF2FFC, SPRITE_ATEM},
  {"Seto", &gDataPtr_08EF3038, &gDataPtr_08EF3044, SPRITE_SETO},
  {"Joey", &gDataPtr_08E5F870, &gDataPtr_08E5F87C, SPRITE_JOEY},
  {"Sol Chevalsky", &gDataPtr_08EF305C, &gDataPtr_08EF3068, SPRITE_PEGASUS},
  {"Mai", &gDataPtr_08E478FC, &gDataPtr_08E4792C, SPRITE_MAI},
  {"Tea", &gDataPtr_08E5F8B8, &gDataPtr_08E5F8DC, SPRITE_TEA},
  {"Tristan", &gDataPtr_08E5CBB8, &gDataPtr_08E5CBC4, SPRITE_TRISTAN},
  {"Mokuba", &gDataPtr_08E6F198, &gDataPtr_08E6F1A4, SPRITE_MOKUBA},
  {"Rex", &gDataPtr_08E4AA48, &gDataPtr_08E4AA78, SPRITE_REX},
  {"Mako", &gDataPtr_08E50FBC, &gDataPtr_08E50FEC, SPRITE_MAKO},
  {"Weevil", &gDataPtr_08E427E4, &gDataPtr_08E42814, SPRITE_WEEVIL},
  {"Bonz", &gDataPtr_08E4D12C, &gDataPtr_08E4D15C, SPRITE_BONZ},
  {"Shadi", &gDataPtr_08EF30A4, &gDataPtr_08EF30B0, SPRITE_SHADI},
  {"Para", &gDataPtr_08EB4288, &gDataPtr_08EB42D0, SPRITE_PARA},
  {"J.C. Magnum", &gDataPtr_08EA3C80, &gDataPtr_08EA3C8C, SPRITE_JEAN_CLAUDE_MAGNUM},
  {"Duke", &gDataPtr_08E5CBDC, &gDataPtr_08E5CBE8, SPRITE_DUKE},
  {"Serenity", &gDataPtr_08E5CC54, &gDataPtr_08E5CC60, SPRITE_SERENITY},
  {"Dark Marik", &gDataPtr_08EF2FA8, &gDataPtr_08EF2FB4, SPRITE_MARIK},
  {"Dark Bakura", &gDataPtr_08EF2FCC, &gDataPtr_08EF2FD8, SPRITE_BAKURA},
  {"Paradox", &gDataPtr_08EF3080, &gDataPtr_08EF308C, SPRITE_PARADOX},
  {"Noah", &gDataPtr_08EF2F84, &gDataPtr_08EF2F90, SPRITE_NOAH},
  {"Dark Joey", &gDataPtr_08EF3014, &gDataPtr_08EF3020, SPRITE_JOEY},
  {"Monkey Robot", &gDataPtr_08E5F984, &gDataPtr_08E5F990, SPRITE_MONKEY_ROBOT},
  {"Mill. Guardian", &gDataPtr_08E952F4, &gDataPtr_08E95300, SPRITE_MILLENNIUM_GUARDIAN},
  {"Marik", &gDataPtr_08F03A38, &gDataPtr_08F03A44, SPRITE_MARIK},
  {"Neo Ghoul", &gDataPtr_08E4A988, &gDataPtr_08E4A994, SPRITE_NEO_GHOUL},
  {"Odion", &gDataPtr_08EFDAAC, &gDataPtr_08EFDAB8, SPRITE_ODION},
};
const u32 gMatchEntryCount = ARRAY_COUNT(gMatchEntries);

static u32 FreeSlot(void) {
  u32 slot;

  for (slot = FIRST_SLOT; slot < SLOTS_END; slot++)
    if (gOverworld.objects[slot].spriteId == -1)
      return slot;
  return NO_SLOT;
}

static void Place(u32 slot) {
  const struct MatchEntry *entry = &gMatchEntries[gMatchSetter - 1];
  struct Object *object = &gOverworld.objects[slot];

  object->spriteId = entry->sprite;
  object->direction = DIRECTION_DOWN;
  object->x = SPAWN_X;
  object->y = SPAWN_Y;
  object->scriptYOffset = 0;
  object->animFrame = STANDING_FRAME;
  object->scriptA = entry->scriptA;
  object->scriptR = entry->scriptR;
  object->motionState = MOTION_STATIONARY;
  object->wanderTimer = 0;
  object->reactionBubbleType = 0;
  object->hasShadow = TRUE;
  object->facePlayer = TRUE;
  object->wander = FALSE;
  object->isFollower = FALSE;
  object->enableBlending = FALSE;
  UpdateObjectElevation(slot);
}

void SpawnMatchDuelist(void) {
  gMatchSetterSlot = NO_SLOT;
  if (gMatchSetter == MATCH_SETTER_NONE || gOverworld.map.id != LOCATION_PLAYER_HOUSE_OUTSIDE)
    return;
  gMatchSetterSlot = FreeSlot();
  if (gMatchSetterSlot != NO_SLOT)
    Place(gMatchSetterSlot);
}

void RefreshMatchDuelist(void) {
  if (gOverworld.map.id != LOCATION_PLAYER_HOUSE_OUTSIDE)
    return;
  if (gMatchSetterSlot != NO_SLOT)
    gOverworld.objects[gMatchSetterSlot].spriteId = -1;
  SpawnMatchDuelist();
  if (gMatchSetterSlot != NO_SLOT)
    UpdateObjectSpriteAnimationFrame(gMatchSetterSlot);
}

#endif
