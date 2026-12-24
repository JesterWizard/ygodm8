#ifndef GUARD_CONSTANTS_EFFECT_USAGE_H
#define GUARD_CONSTANTS_EFFECT_USAGE_H

enum CardEffectUsage {
  EFFECT_USAGE_NONE,
  EFFECT_USAGE_ONCE,
  EFFECT_USAGE_ONCE_PER_TURN,
  EFFECT_USAGE_MULTIPLE_PER_TURN,
  EFFECT_USAGE_CONTINUOUS,
  EFFECT_USAGE_TURN, /* once per turn, face-down or face-up (shows the field badge) */
  EFFECT_USAGE_FLIP, /* once per flip: only activatable from face-down */
};

#endif // GUARD_CONSTANTS_EFFECT_USAGE_H
