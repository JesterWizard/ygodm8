#ifndef GUARD_EFFECT_SKELETON_H
#define GUARD_EFFECT_SKELETON_H

#include "global.h"
#include "duel_helpers.h"

/* Skeleton step ops (EFFECT_SCRIPT_SK_*): targets are relative to the controller of the
 * card that owns the effect, never to fixed rows. See src_custom/effect_system/effect_skeleton_ops.c.
 */

/* a0 of SK ops: which duelist(s), relative to the controller. */
enum EffectWho {
  EFFECT_WHO_SELF = 0,
  EFFECT_WHO_OPP = 1,
  EFFECT_WHO_BOTH = 2 /* controller, then opponent */
};

/* a1 of zone-taking SK ops (and a1 of SK_SPECIAL_SUMMON as "from"). */
enum EffectZone {
  EFFECT_ZONE_MONSTERS = 0,
  EFFECT_ZONE_SPELL_TRAP,
  EFFECT_ZONE_FIELD, /* both rows */
  EFFECT_ZONE_HAND,
  EFFECT_ZONE_DECK,
  EFFECT_ZONE_GRAVEYARD
};

/* a2 "count": every matching card. */
#define EFFECT_COUNT_ALL 0xFF

enum EffectFilterKind {
  EFFECT_FILTER_KIND_ANY = 0,
  EFFECT_FILTER_KIND_MONSTER,
  EFFECT_FILTER_KIND_SPELL,
  EFFECT_FILTER_KIND_TRAP,
  EFFECT_FILTER_KIND_SPELL_OR_TRAP
};

#define EFFECT_FILTER_FACE_UP_ONLY  0x01
#define EFFECT_FILTER_EXCLUDE_SELF  0x02
#define EFFECT_FILTER_HAS_TYPE      0x04
#define EFFECT_FILTER_HAS_ATTRIBUTE 0x08

/* One row of sEffectFilters (generated). Index 0 always matches any non-empty card. */
struct EffectFilter {
  u8 cardKind;   /* EFFECT_FILTER_KIND_* */
  u8 flags;      /* EFFECT_FILTER_* */
  u8 type;       /* TYPE_* when HAS_TYPE */
  u8 attribute;  /* ATTRIBUTE_* when HAS_ATTRIBUTE */
  u8 levelMin;   /* 0 = no min */
  u8 levelMax;   /* 0xFF = no max */
  u16 atkMin;    /* base ATK from card data; 0 = no min */
  u16 atkMax;    /* 0xFFFF = no max */
  u16 defMin;    /* base DEF; 0 = no min */
  u16 defMax;    /* 0xFFFF = no max */
  u16 cardId;    /* CARD_NONE = any */
  const char *nameContains; /* NULL = any; matched with Duel_CardNameContains */
};

/* Run context for one script execution (stack only — no RAM globals). */
struct EffectRunCtx {
  u8 controller;            /* turn-relative duelist: ACTIVE_DUELIST / INACTIVE_DUELIST */
  u16 cardId;               /* card that owns the effect */
  struct DuelCard *source;  /* zone of the owning card, may be NULL */
};

struct EffectScriptStep;

/* Const row of sEffectFilters, or NULL when out of range (effect_scripts.c). */
const struct EffectFilter *EffectFilter_Get(u8 index);

/* TRUE when cardId (in zone, may be NULL for deck/graveyard entries) matches filter index. */
u8 EffectFilter_MatchCard(u8 filterIndex, u16 cardId, const struct DuelCard *zone,
                          const struct EffectRunCtx *run);

enum DuelActionResult EffectSkeleton_RunStep(const struct EffectScriptStep *step,
                                             const struct EffectRunCtx *run);
u8 EffectSkeleton_IsSkeletonOp(u8 op);

#endif /* GUARD_EFFECT_SKELETON_H */
