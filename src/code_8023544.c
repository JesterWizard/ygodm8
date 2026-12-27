#include "global.h"

// No-op default handler in the link-duel state table (gLinkDuelStateHandlers),
// dispatched via _call_via_r0 for states with no action.
void HandleLinkDuelDefaultState (void) {}
