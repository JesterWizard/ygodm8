/*
 * The timed duels and the tutorials. To add one, write a layout and add an
 * entry to sTimedDuels or sTutorials; the menu lists them in that order.
 *
 * Rows go opponent's back row, opponent's monsters, player's monsters,
 * player's back row; then the player's hand and the opponent's. Text is a
 * plain string: #0 starts a new line, #1 waits for A, % is a comma.
 */
#define NONE        {CARD_NONE, FALSE, FALSE, 0}
#define NONES       {NONE, NONE, NONE, NONE, NONE}
#define ATK(card)   {card, TRUE, FALSE, 0}
#define DEF(card)   {card, TRUE, TRUE, 0}
#define SET(card)   {card, FALSE, FALSE, 0}
#define HAND(card)  {card, FALSE, FALSE, 0}
#define STAGE(card, stage) {card, TRUE, FALSE, stage}

/* ---- Timed duels ---- */

/* Three attacks for exactly the LP. */
static const struct PuzzleLayout sThreeDragons = {
  {
    NONES,
    NONES,
    {ATK(BLUE_EYES_WHITE_DRAGON), ATK(BLUE_EYES_WHITE_DRAGON), ATK(BLUE_EYES_WHITE_DRAGON), NONE, NONE},
    NONES,
  },
  {NONES, NONES},
  {{CARD_NONE}, {CARD_NONE}},
  3000, 9000, FIELD_ARENA
};

/* Exodia Necross can't be destroyed while Exodia lies in its graveyard. */
static const struct PuzzleLayout sNecross = {
  {
    NONES,
    {STAGE(EXODIA_NECROSS, 4), NONE, NONE, NONE, NONE},
    NONES,
    NONES,
  },
  {{HAND(MONSTER_REBORN), NONE, NONE, NONE, NONE}, NONES},
  {{CARD_NONE}, {EXODIA_THE_FORBIDDEN_ONE}},
  1000, 1000, FIELD_ARENA
};

/* Take the Summoned Skull, clear the wall out of its way and attack for exactly
 * the LP. The old mods' player had no answer to the wall. */
static const struct PuzzleLayout sSkull = {
  {
    NONES,
    {ATK(SUMMONED_SKULL), DEF(LABYRINTH_WALL), NONE, NONE, NONE},
    NONES,
    NONES,
  },
  {{HAND(CHANGE_OF_HEART), HAND(RAIGEKI), NONE, NONE, NONE}, NONES},
  {{CARD_NONE}, {CARD_NONE}},
  2000, 2500, FIELD_ARENA
};

/* Clear the back row before the attack. The old mods had A Wingbeat of Giant
 * Dragon here, a custom card. */
static const struct PuzzleLayout sBackRow = {
  {
    {SET(WIDESPREAD_RUIN), SET(ACID_TRAP_HOLE), SET(INVISIBLE_WIRE), SET(BEAR_TRAP), SET(EATGABOON)},
    NONES,
    {ATK(BLUE_EYES_WHITE_DRAGON), NONE, NONE, NONE, NONE},
    NONES,
  },
  {{HAND(HARPIES_FEATHER_DUSTER), NONE, NONE, NONE, NONE}, NONES},
  {{CARD_NONE}, {CARD_NONE}},
  8000, 3000, FIELD_ARENA
};

/* name, layout, opponent, reward, seconds, turns (0: against the clock) */
static const struct TimedDuel sTimedDuels[] = {
  {"Timed Duel 1", &sThreeDragons, DUELIST_TRISTAN_092, BLUE_EYES_ULTIMATE_DRAGON, 60, 0},
  {"Timed Duel 2", &sNecross, DUELIST_TRISTAN_092, EXODIA_NECROSS, 90, 0},
  {"Timed Duel 3", &sSkull, DUELIST_TRISTAN_092, MAGICIAN_OF_BLACK_CHAOS, 45, 0},
  {"Timed Duel 4", &sBackRow, DUELIST_TRISTAN_092, BLUE_EYES_TOON_DRAGON, 180, 0},
};

/* ---- Tutorials ---- */

static const struct PuzzleLayout sBossLayout = {
  {
    NONES,
    {ATK(KURIBOH), NONE, NONE, NONE, NONE},
    {ATK(MYSTICAL_ELF), ATK(MYSTICAL_ELF), ATK(MYSTICAL_ELF), NONE, NONE},
    NONES,
  },
  {{HAND(BLUE_EYES_WHITE_DRAGON), NONE, NONE, NONE, NONE}, NONES},
  {{CARD_NONE}, {CARD_NONE}},
  8000, 1000, FIELD_ARENA
};

static const struct TutorialLine sBossIntro[] = {
  {PORTRAIT_YUGI, "Some boss monsters#0show a full-art cut-in#0when you summon them.#1"},
  {PORTRAIT_YUGI, "Tribute Summon#0Blue-Eyes from your hand#0and watch it play!#1"},
  {PORTRAIT_NONE, NULL}
};

static const struct TutorialLine sBossOutro[] = {
  {PORTRAIT_YUGI, "That was the cut-in.#0Any boss with one will#0do the same on summon.#1"},
  {PORTRAIT_NONE, NULL}
};

static const struct PuzzleLayout sElementLayout = {
  {
    NONES,
    {ATK(BLUE_EYES_WHITE_DRAGON), NONE, NONE, NONE, NONE},
    {ATK(KURIBOH), NONE, NONE, NONE, NONE},
    NONES,
  },
  {{HAND(CELTIC_GUARDIAN), NONE, NONE, NONE, NONE}, NONES},
  {{CARD_NONE}, {CARD_NONE}},
  8000, 300, FIELD_ARENA
};

static const struct TutorialLine sElementIntro[] = {
  {PORTRAIT_YUGI, "Monsters have elements.#0In battle they work like#0rock-paper-scissors.#1"},
  {PORTRAIT_YUGI, "If yours beats theirs%#0you destroy them even#0if your ATK is lower!#1"},
  {PORTRAIT_YUGI, "Shadow beats Light.#0Attack Blue-Eyes with#0Kuriboh to see it.#1"},
  {PORTRAIT_YUGI, "Then summon another#0monster and attack#0directly to win.#1"},
  {PORTRAIT_NONE, NULL}
};

static const struct TutorialLine sElementOutro[] = {
  {PORTRAIT_YUGI, "That is the element#0system. Matchups matter#0as much as raw ATK.#1"},
  {PORTRAIT_YUGI, "Light beats Fiend.#0Fiend beats Dream.#0Dream beats Shadow.#1"},
  {PORTRAIT_YUGI, "Fire beats Forest.#0Forest beats Wind.#0Wind beats Earth.#1"},
  {PORTRAIT_YUGI, "Earth beats Thunder.#0Thunder beats Water.#0Water beats Fire.#1"},
  {PORTRAIT_YUGI, "Divine is immune.#0Use the right elements#0to beat your opponent!#1"},
  {PORTRAIT_NONE, NULL}
};

/* title, layout, opponent, first turn (no attacks on turn 1), the card whose
 * summon ends it, intro, outro */
static const struct Tutorial sTutorials[] = {
  {"Boss Cut-Ins", &sBossLayout, DUELIST_TRISTAN_092, 1, BLUE_EYES_WHITE_DRAGON, sBossIntro, sBossOutro},
  {"Type Elements", &sElementLayout, DUELIST_TRISTAN_092, 2, CARD_NONE, sElementIntro, sElementOutro},
};
