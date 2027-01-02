#ifndef GUARD_CUSTOM_EVENTS_H
#define GUARD_CUSTOM_EVENTS_H

#include "gba/types.h"

struct Script;

typedef struct {
  const struct Script *vanilla;
  const struct Script *replacement;
} EventScriptReplacement;

extern const EventScriptReplacement gEventScriptReplacements[];
extern const unsigned gEventScriptReplacementCount;

struct Script *ResolveCustomEventScript(struct Script *script);

#endif
