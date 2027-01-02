/*
 * Custom overworld event scripts, from old-mods. The replacement
 * scripts in events/scripts/ are compiled by tools/vanilla_events.py
 * (compile-c) into event_replacements.inc beside this file: byte
 * arrays and Script nodes per script, plus the table mapping each
 * vanilla node (by its gDataPtr symbol in data/data6.s, so it tracks
 * the shifted ROM) to its replacement. The casino scripts are not
 * generated here; src/mods/casino_scripts.c replaces those, and runs
 * first in InitiateScript. Custom scripts are English-only, as on
 * old-mods. Regenerate with:
 *   python3 tools/vanilla_events.py compile-c events/scripts/*.c \
 *       --out src/mods/event_replacements.inc
 * (map_25_state_01/02/03.c stay out of events/scripts for the casino.)
 */
#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "custom_events.h"

#if MOD_CUSTOM_EVENTS

#define APPEND_TEXT __attribute__((section(".rodata")))
#define APPEND_RODATA __attribute__((section(".rodata")))
#include "event_replacements.inc"

struct Script *ResolveCustomEventScript(struct Script *script) {
  unsigned i;

  if (!MOD_ON(CUSTOM_EVENTS))
    return script;
  for (i = 0; i < gEventScriptReplacementCount; i++) {
    if (gEventScriptReplacements[i].vanilla == script)
      return (struct Script *)gEventScriptReplacements[i].replacement;
  }
  return script;
}

#endif
