/*
 * Losing a duel you started on the overworld sends you home. The NPC's duel
 * script is run with its "duel lost" branch replaced by one that restores life
 * points and warps to the player's house.
 */
#include "global.h"
#include "mod_settings.h"
#include "overworld.h"
#include "text.h"
#include "ui_mods.h"

#if MOD_RETURN_HOME

/* "#9" restores life points; "|5 map state connection unused" warps. */
static const u8 sLossText[] = {'#', '9', '|', '5', LOCATION_PLAYER_HOUSE_INSIDE, 0, 0, 0, 0};
static const u8 sEndText[] = {0x5D};
static const struct Script sEndScript = {
  (u8 *)sEndText, (struct Script *)&sEndScript, (struct Script *)&sEndScript
};
static const struct Script sLossScript = {
  (u8 *)sLossText, (struct Script *)&sEndScript, (struct Script *)&sEndScript
};

/* Whether the script reaches a duel command ("@0") before it ends. */
static bool8 ScriptStartsDuel(const u8 *p) {
  u32 steps;

  for (steps = 0; steps < 512 && *p != 0 && *p != 0x5D; steps++) {
    switch (*p) {
    case '#':
      if (p[1] == '4')
        p += 6;
      else if (p[1] == '0' || p[1] == '2' || p[1] == '6' || p[1] == '7' || p[1] == '8')
        p += 3;
      else
        p += 2;
      break;
    case '$':
      p += GetCurrentLanguageStringOffset(p);
      break;
    case '@':
      if (p[1] == '0')
        return TRUE;
      if (p[1] == '7' || p[1] == '9')
        p += 6;
      else if (p[1] == '2' || p[1] == '8' || p[1] > '9' || p[1] < '0')
        p += 2;
      else
        p += 4;
      break;
    default:
      p++;
      break;
    }
  }
  return FALSE;
}

void StartDuelScriptReturningHome(struct Script *script) {
  struct Script duel = *script;

  if (ScriptStartsDuel(duel.start))
    duel.scriptFlagSet = (struct Script *)&sLossScript;
  InitiateScript(&duel);
}

#endif
