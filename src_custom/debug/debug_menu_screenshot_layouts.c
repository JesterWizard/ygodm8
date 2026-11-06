#include "global.h"
#include "configs/runtime.h"
#include "timed_duel.h"
#include "constants/card_ids.h"
#include "constants/duel_fields.h"
#include "debug_menu_timed_duel_macros.h"

/* Screenshot boards for tools/emu_shot (see documentation/screenshot-harness.md).
 * Board rows: opponent backrow, opponent monsters, player monsters, player backrow
 * (see MechanicsTutorial layouts and FixedRow in include/duel.h).
 * hands[0] = player, hands[1] = opponent. Layout index = position in the mechanics table + 1 for skip_to_duel_layout. */

/* SHOT_SMOKE: player GRAVEKEEPERS_GUARD (ATK) vs opponent KURIBOH (ATK), empty hands, 8000 LP each. */

const struct TimedDuelLayout sScreenshotLayout_Smoke APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GRAVEKEEPERS_GUARD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Blue-Eyes Shining Dragon: face-up on the player's row. Two Dragons (BEWD, Red-Eyes) and one non-Dragon (Kaibaman) in the player's GY. Stage overlay should read 4000/3500 with no input. */
const struct TimedDuelLayout sScreenshotLayout_ShiningDragon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_SHINING_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, KAIBAMAN, RED_EYES_B_DRAGON, CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Spear Dragon attacks a Defense Position Kuriboh (DEF 200). Piercing: 1900 - 200 = 1700 to the opponent. Input: press A on Spear Dragon, Attack, then A on the opponent's Kuriboh. */
const struct TimedDuelLayout sScreenshotLayout_SpearDragon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SPEAR_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Kaiser Glider (ATK 2400) attacks Blue-Eyes White Dragon (ATK 3000) and is destroyed. The on-destroy target cursor then opens over both sides (Kuriboh is a legal target). Input: A on Kaiser Glider, Attack, A on the opponent's Blue-Eyes; then move the cursor and A to return a monster. */
const struct TimedDuelLayout sScreenshotLayout_KaiserGlider APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KAISER_GLIDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Mefist (ATK 1800) attacks a Defense Position Kuriboh (DEF 200). Piercing: 1600 to the opponent. Input: A on Mefist, Attack, then A on the opponent's Kuriboh. Opponent LP should read 6400. */
const struct TimedDuelLayout sScreenshotLayout_Mefist APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MEFIST_THE_INFERNAL_GENERAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Airknight Parshath (ATK 1900) attacks a Defense Position Kuriboh (DEF 200). Piercing: 1700 to the opponent. Input: A on Airknight, Attack, then A on the opponent's Kuriboh. Opponent LP should read 6300. */
const struct TimedDuelLayout sScreenshotLayout_Airknight APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(AIRKNIGHT_PARSHATH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Mataza (ATK 1300) and a face-up Kuriboh (ATK 300). First attack destroys Kuriboh (1000 battle damage). The second attack is a direct attack on the empty row. Input: A on Mataza, Attack, A on Kuriboh; then A on Mataza, Attack (no target: direct). Opponent LP should end at 5700. */
const struct TimedDuelLayout sScreenshotLayout_Mataza APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MATAZA_THE_ZAPPER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Goblin King on the player's row with one opposing Fiend (Kuriboh). Two Fiends on the field, so the stat overlay should read 1000/1000 with no input. */
const struct TimedDuelLayout sScreenshotLayout_GoblinKing APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GOBLIN_KING), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Opponent's face-up Granadora (ATK 1900) is attacked by Blue-Eyes White Dragon (ATK 3000). It is destroyed; its owner (the opponent) takes 2000 damage on top of the 1100 battle damage. Input: A on Blue-Eyes White Dragon, Attack, A on the opponent's Granadora. */
const struct TimedDuelLayout sScreenshotLayout_Granadora APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GRANADORA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Gyaku-Gire Panda (ATK 800) attacks a Defense Position Kuriboh (DEF 200). Piercing: 600 to the opponent. Input: A on Gyaku-Gire Panda, Attack, then A on the opponent's Kuriboh. Opponent LP should read 7400. */
const struct TimedDuelLayout sScreenshotLayout_GyakuGirePanda APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GYAKU_GIRE_PANDA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Black Luster Soldier - Envoy of the Beginning (ATK 3000) on the player's row. Opponent: Blue-Eyes White Dragon (column 0) and Kuriboh (column 1). Effect: target 1 monster on the field and banish it; this card cannot attack that turn. Input: A on Black Luster Soldier, Effect, then A on the opponent's Blue-Eyes (the cursor opens on the opponent's row). Expect: Blue-Eyes banished, Kuriboh left on the field. */
const struct TimedDuelLayout sScreenshotLayout_BlackLusterSoldier APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Silent Swordsman LV7 (ATK 2800) on the opponent's row. The player holds Pot of Greed. Input: A on Pot of Greed in hand, then activate it. LV7 negates it and destroys it, so the player does not draw 2. */
const struct TimedDuelLayout sScreenshotLayout_SilentSwordsmanLv7 APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SILENT_SWORDSMAN_LV7), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Blue-Eyes White Dragon (ATK 3000) is ready to attack. The opponent has Kuriboh (ATK 300) in column 0 and Attack Guidance Armor Set in its backrow. Input: A on Blue-Eyes, Attack, then A on the opponent's Kuriboh. The Armor flips face-up ("Attack Guidance Armor was activated.") and destroys Blue-Eyes, which ends the attack: no battle, no damage. Expect Blue-Eyes gone and the Armor in the graveyard. */
const struct TimedDuelLayout sScreenshotLayout_AttackGuidanceArmor APPEND_RODATA = {
  {
    { TD_SET(ATTACK_GUIDANCE_ARMOR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Gravekeeper's Guard (ATK 1000) attacks an empty opposing field, so the attack is direct. The player has Robbin' Goblin Set in its backrow; the opponent holds one card (Kuriboh). Input: A on Gravekeeper's Guard, Attack. Robbin' Goblin flips face-up ("Robbin' Goblin was activated.") and stays; the opponent discards Kuriboh (1 random card) and its LP reads 7000. */
const struct TimedDuelLayout sScreenshotLayout_RobbinGoblin APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GRAVEKEEPERS_GUARD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(ROBBIN_GOBLIN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Des Counterblow is Set in the opponent's backrow (the trap reacts to the player's attack). The player's Gravekeeper's Guard (ATK 1000) attacks the empty opposing field, so the attack is direct. Input: A on Gravekeeper's Guard, Attack. The opponent takes the 1000 battle damage (LP 7000), then Des Counterblow flips face-up, stays face-up, and destroys the Guard. Expect the Guard in the player's Graveyard and Des Counterblow still face-up in the opponent's backrow. */
const struct TimedDuelLayout sScreenshotLayout_DesCounterblow APPEND_RODATA = {
  {
    { TD_SET(DES_COUNTERBLOW), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GRAVEKEEPERS_GUARD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Damage Polarizer is Set in the opponent's backrow (the trap reacts to the player's Spell). The player holds Pot of Greed. Input: A on Pot of Greed in hand, then activate it. Damage Polarizer flips face-up, negates the activation and destroys Pot of Greed; each player draws 1 card, so the player draws 1 instead of 2. Expect Pot of Greed in the player's Graveyard and Damage Polarizer in the opponent's Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_DamagePolarizer APPEND_RODATA = {
  {
    { TD_SET(DAMAGE_POLARIZER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Raigeki Break is Set in the player's backrow (col 0) and flips face-up at the start of the opponent's turn. The player
 * controls Gravekeeper's Guard (col 0). The opponent controls Blue-Eyes White Dragon (col 0) and Dark Magician (col 1), both in
 * Attack Position. The player holds Pot of Greed (col 0), Kuriboh (col 1) and Kaibaman (col 2). Input: wait 900, A (start
 * banner), B then DOWN then A (Turn end). On the AI's turn press A four times to clear the banner and the activation text, then RIGHT
 * to Kuriboh and A to discard it (the automatic choice would be Pot of Greed). The field cursor then opens on Dark Magician;
 * RIGHT moves it to Blue-Eyes and LEFT back, and A destroys Dark Magician (the automatic choice would be Blue-Eyes).
 * Expect Kuriboh and Raigeki Break in the player's Graveyard, Dark Magician gone from the opponent's monster row. */
const struct TimedDuelLayout sScreenshotLayout_RaigekiBreak APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GRAVEKEEPERS_GUARD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(RAIGEKI_BREAK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(POT_OF_GREED), TD_FACEUP(KURIBOH), TD_FACEUP(KAIBAMAN), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Dark Dust Spirit is in the player's hand (hand col 0). The player's monster row has Gravekeeper's Guard (col 0, the tribute)
 * and Kuriboh (col 1). The opponent's monster row has Blue-Eyes White Dragon (col 0) and Dark Magician (col 1), both in Attack
 * Position. Input: wait 300 for the board, A on Dark Dust Spirit in hand, then pick the summon in the menu (Normal / Tribute
 * Summon). The tribute cursor opens: it starts on Gravekeeper's Guard (col 0); press A to tribute it. Dark Dust Spirit is then
 * Summoned, and its On-Summon destroys the other face-up monsters (the opponent's two and Kuriboh).
 * Expect Dark Dust Spirit face-up in the player's monster row (col 0), both opponent monsters and Kuriboh in their Graveyards,
 * and Gravekeeper's Guard in the player's Graveyard (the tribute). Dark Dust Spirit itself is not destroyed. */
const struct TimedDuelLayout sScreenshotLayout_DarkDustSpirit APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GRAVEKEEPERS_GUARD), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DARK_DUST_SPIRIT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Royal Magical Library is face-up in the player's monster row (col 0). The player holds three Normal Spells that need no
 * target: Pot of Greed, Mooyan Curry and Ookazi. The opponent has one monster (Blue-Eyes White Dragon, col 0).
 * Input: wait 300 for the board. Then, for each spell in turn: A on the spell in hand, then activate it from the menu. Each
 * activation places 1 Spell Counter on the Library (3 in total). Then A on Royal Magical Library, RIGHT, DOWN, A to use its
 * Effect (remove 3 Spell Counters, draw 1 card).
 * Expect 3 Spell Counters removed from the Library, 1 card drawn (on top of Pot of Greed's 2), the three spells in the
 * player's Graveyard, and the opponent at 7200 LP (Ookazi). The Library stays face-up. */
const struct TimedDuelLayout sScreenshotLayout_RoyalMagicalLibrary APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(ROYAL_MAGICAL_LIBRARY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(POT_OF_GREED), TD_FACEUP(MOOYAN_CURRY), TD_FACEUP(OOKAZI), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Silent Swordsman LV5 is face-up in the player's monster row (col 0), nothing else on the board. The player's Deck top
 * is set by playerDeckTop: KURIBOH on top, then SILENT_SWORDSMAN_LV7 (index 1), so the LV7 summon has a card to take.
 * Duel start: the player's Draw Phase is skipped in a layout (MechanicsTutorial_ShouldSkipDrawPhase), so KURIBOH stays on
 * top; the draw in RunDuelTurnLoop runs before the turn-start Standby in this engine, so a draw would take KURIBOH first.
 * The Standby runs at the start of the player's first turn (PlayerTurnMain -> TryActivatingTurnEffects), with no input:
 * LV5 goes to the GY and LV7 is Special Summoned from the Deck into col 0 before any input is taken. The screenshot is
 * therefore the board after that summon. (Code-derived; not checked on the emulator.)
 * Expect LV7 face-up in the player's row, LV5 in the player's GY, KURIBOH still in the Deck, and 8000 LP for both. */
const struct TimedDuelLayout sScreenshotLayout_SilentSwordsmanLv5 APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SILENT_SWORDSMAN_LV5), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { KURIBOH, SILENT_SWORDSMAN_LV7, CARD_NONE },
};

/* Theinen the Great Sphinx (Level 10) is in the player's hand. Three face-up vanilla monsters on the player's row (cols
 * 0, 1, 2) are the three tributes its Normal Summon needs in this build (two were refused: "A single tribute is
 * required"). KURIBOH, BABY_DRAGON and KAIBAMAN are the tributes; KAIBAMAN's effect only runs when it is Summoned. The
 * opponent has one face-up Blue-Eyes White Dragon (3000 ATK, col 0): a vanilla monster with no duel-start popup.
 * Input: wait 300 for the board. A on Theinen in hand, then Summon. Pick the three tributes (A on each, cols 0, 1, 2),
 * then confirm. The summon runs its trigger: 500 LP is paid and the card gains 3000 ATK and DEF.
 * Expect Theinen face-up at 6500 ATK / 6000 DEF, the player at 7500 LP, and the three tributes in the player's GY. */
const struct TimedDuelLayout sScreenshotLayout_TheinenTheGreatSphinx APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_ATK(KAIBAMAN), TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(THEINEN_THE_GREAT_SPHINX), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Ryu-Kishin Clown (Level 2, no tribute) is in the player's hand (hand col 0). The opponent has one face-up monster in
 * Attack Position: Blue-Eyes White Dragon (3000 ATK, col 0), a vanilla monster with no duel-start popup. The player's row is
 * empty, so the Clown is the only monster the player can pick for its summon trigger, and the opponent's dragon is the target.
 * Input: wait 300 for the board. A on Ryu-Kishin Clown in hand, then Normal Summon from the menu. The Clown's On-Summon
 * opens the pick cursor, which lists the face-up monsters on both sides. Move the cursor to the opponent's dragon (opponent
 * row, col 0) and press A.
 * Expect the Clown face-up in the player's monster row (col 0) and the opponent's Blue-Eyes White Dragon turned to Defense
 * Position (its card sideways), still face-up at 3000 ATK. The Clown is not turned. */
const struct TimedDuelLayout sScreenshotLayout_RyuKishinClown APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(RYU_KISHIN_CLOWN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Ojama Trio is Set in the player's backrow (col 0). Both monster rows are empty, so the Trio's three tokens have room on the
 * opponent's side. Input: wait 300 for the board. B opens the menu; choose Turn End. The AI's turn starts: the Trio's
 * trap text appears at the start of the opponent's turn. Press A through the trap text.
 * Expect three Ojama tokens (Moon Token stand-ins, Defense Position, locked) on the opponent's monster row, cols 0, 1, 2, and
 * the Trio gone from the player's backrow (it resolved). */
const struct TimedDuelLayout sScreenshotLayout_OjamaTrio APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(OJAMA_TRIO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Horus the Black Flame Dragon LV6 is face-up in attack position in the player's monster row (col 0). The opponent has one
 * Baby Dragon (Normal, ATK 1200) in attack position (col 0). The player's Deck top is set by playerDeckTop: Horus LV8 on top.
 * Input: wait 300 for the board. UP, UP to the monster row, A on Horus, A to attack, then A on the Baby Dragon.
 * Expect the Baby Dragon destroyed by battle (the opponent takes 1100 damage: 8000 -> 6900), then Horus LV6 sent from the
 * player's monster row to the Graveyard (ON_BATTLE_DESTROYS), and Horus LV8 Special Summoned from the Deck into col 0. The
 * player stays at 8000 LP. The Deck top is then empty of Horus LV8. */
const struct TimedDuelLayout sScreenshotLayout_HorusTheBlackFlameDragonLv6 APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(HORUS_THE_BLACK_FLAME_DRAGON_LV6), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { HORUS_THE_BLACK_FLAME_DRAGON_LV8, CARD_NONE, CARD_NONE },
};

/* Ring of Destruction is Set in the player's backrow. The opponent's Blue-Eyes White Dragon (ATK 3000) is in column 0 of its
 * monster row; both players are at 8000 LP, so its ATK is at or below the opponent's LP and it is the only candidate. The
 * Ring triggers at the start of the opponent's turn, so the layout starts on the player's turn (turnNumber 2) with no popup.
 * Input: B, DOWN, A (Turn end), then A through the AI's turn start; the pick cursor opens on the opponent's monster, then A.
 * Expect Blue-Eyes White Dragon destroyed, the Ring in the player's Graveyard, and both players at 5000 LP (each takes the
 * destroyed monster's original ATK, 3000). */
const struct TimedDuelLayout sScreenshotLayout_RingOfDestruction APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(RING_OF_DESTRUCTION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Limiter Removal is in the player's hand (hand col 0). The player has two face-up Normal Machine monsters in Attack Position:
 * Cyber Falcon (1400 ATK, col 0) and Mechanical Spider (400 ATK, col 1). The opponent has one vanilla monster, Blue-Eyes White
 * Dragon (3000 ATK, col 0), with no duel-start popup. Input: wait 300 for the board, A on Limiter Removal in hand, then activate
 * it from the menu. Expect both Machines at double ATK (Cyber Falcon 2800, Mechanical Spider 800), Limiter Removal in the
 * player's Graveyard, and both Machines still on the field until the End Phase (they are destroyed then). */
const struct TimedDuelLayout sScreenshotLayout_LimiterRemoval APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(CYBER_FALCON), TD_ATK(MECHANICAL_SPIDER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(LIMITER_REMOVAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Gravity Bind is face-up in the player's backrow (board row 3, col 0), so its RULE grant (sEffectGrantRows) is active from
 * the start. The player has Blue-Eyes White Dragon (Level 8, 3000 ATK, col 0) in the monster row; the opponent has Kuriboh
 * (Level 1, 300 ATK, col 0). turnNumber 2: the player's turn, so attacks are allowed. Input: select Blue-Eyes White Dragon,
 * then try to attack Kuriboh (or the opponent's side) with it. Expect the attack to be refused (the cursor does not go to
 * the battle, no damage). Kuriboh is Level 1, so the grant does not reach it. */
const struct TimedDuelLayout sScreenshotLayout_GravityBind APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(GRAVITY_BIND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Mirror Wall is Set in the player's backrow (board row 3, col 0). The player has Baby Dragon (1200 ATK, col 0) in the
 * monster row; the opponent has Blue-Eyes White Dragon (3000 ATK, col 0). turnNumber 2. Input: B, DOWN, A (Turn end), then
 * wait through the AI's turn. The AI attacks Baby Dragon with Blue-Eyes. Mirror Wall halves the attacker's ATK when the attack
 * is declared, so Blue-Eyes attacks at 1500 (it stays halved while Mirror Wall stays face-up). Expect Baby Dragon (1200 ATK)
 * destroyed, the player at 7700 LP (1500 - 1200 = 300 battle damage), the opponent at 8000 LP, and Mirror Wall still face-up. */
const struct TimedDuelLayout sScreenshotLayout_MirrorWall APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(MIRROR_WALL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Paladin of White Dragon (Level 4, face-up in attack position) is in the player's monster row (board row 2, col 0). The
 * opponent's Baby Dragon is face-down in Defense Position (board row 1, col 0). turnNumber 2. Inputs: UP UP, A, A (attack),
 * A on the target. Expect the face-down Baby Dragon destroyed before damage calculation (its trigger), no battle damage (both
 * LP at 8000), and Paladin still face-up on the player's side. */
const struct TimedDuelLayout sScreenshotLayout_PaladinOfWhiteDragon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET_DEF(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(PALADIN_OF_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* White-Horned Dragon (Level 6) is in the player's hand: it needs 1 tribute. Baby Dragon is face-up in the player's monster row
 * (board row 2, col 0) for that. The opponent's Kuriboh is face-up in its monster row (board row 1, col 0). The opponent's
 * Graveyard holds 3 Spells (graveyard[1]: Pot of Greed, Dark Hole, Mooyan Curry). turnNumber 2. Inputs: Baby Dragon's menu (A,
 * RIGHT = Tribute, A), then A on White-Horned Dragon in the hand to summon it. Expect the ON_SUMMON row to banish the 3 Spells
 * from the opponent's Graveyard and give White-Horned Dragon +1500 ATK and DEF (2200 / 1400 -> 3700 / 2900). */
const struct TimedDuelLayout sScreenshotLayout_WhiteHornedDragon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(WHITE_HORNED_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { POT_OF_GREED, DARK_HOLE, MOOYAN_CURRY },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Wild Nature's Release (Spell) is in the player's hand. Prevent Rat (Beast, Normal, Level 4: ATK 500 / DEF 2000) is face-up in
 * attack position in the player's monster row (board row 2, col 0). The opponent's Kuriboh is face-up in its monster row (board
 * row 1, col 0). turnNumber 2. Inputs: A on Wild Nature's Release in the hand, activate it, then A on Prevent Rat. Expect Prevent
 * Rat to show ATK 2500 (500 + DEF 2000) until the End Phase, when it is destroyed. */
const struct TimedDuelLayout sScreenshotLayout_WildNaturesRelease APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(PREVENT_RAT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(WILD_NATURES_RELEASE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* Tornado Bird is Set face-down in Defense Position in the player's monster row (board row 2, col 0). Its ON_FLIP trigger
 * returns 2 Spell or Trap cards on the field to their owners' hands. The player's backrow (board row 3, col 0) has Morale
 * Boost face-up (a Continuous Spell that does nothing without an Equip Spell). The opponent's backrow (board row 0, col 0)
 * has Solar Ray Set (a Trap that does nothing with no LIGHT monster on its side). The opponent's monster row is empty, so
 * the attack is direct. Both hands are empty. turnNumber 2. Inputs: UP UP to Tornado Bird, A, then A on Attack. Expect the
 * flip, then the ON_FLIP pick cursors (one card each; the opponent side first for the AI, then the human picks), A, A; both
 * backrow cards return to their owners' hands; the direct attack then continues for 1100 damage (opponent LP 6900). */
const struct TimedDuelLayout sScreenshotLayout_TornadoBird APPEND_RODATA = {
  {
    { TD_SET(SOLAR_RAY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET_DEF(TORNADO_BIRD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MYSTICAL_SPACE_TYPHOON: opponent backrow has Solemn Judgment (col 0) and Mirror Wall (col 1, the Spell target). Opponent
 * monster row: Kuriboh (ATK) in col 0. Player monster row: Baby Dragon (ATK) in col 0. Player backrow empty. Player hand
 * (hands[0]): Mystical Space Typhoon first. Expect Solemn Judgment to negate the Typhoon and destroy it in the player's
 * Spell zone, with Mirror Wall still face-up. turnNumber 2. */
const struct TimedDuelLayout sScreenshotLayout_MysticalSpaceTyphoon APPEND_RODATA = {
  {
    { TD_SET(SOLEMN_JUDGMENT), TD_SET(MIRROR_WALL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* KAIBAMAN: opponent monster row has Kuriboh (ATK) in col 0. Player monster row has Kaibaman (ATK) in col 0. Player hand
 * (hands[0]): Blue-Eyes White Dragon first. Everything else empty. Expect Kaibaman's effect to send itself to the GY as the
 * tribute and Special Summon Blue-Eyes White Dragon from the hand. turnNumber 2. */
const struct TimedDuelLayout sScreenshotLayout_Kaibaman APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KAIBAMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* DRAGON'S MIRROR: Dragon's Mirror is in the player's hand (hands[0]). Blue-Eyes White Dragon is face-up in the player's monster
 * row (board row 2, cols 0-1) and one more is in the player's Graveyard (graveyard[0]): the three materials of Blue-Eyes
 * Ultimate Dragon, split between the field and the GY. The opponent's Kuriboh is face-up in its monster row (board row 1, col 0).
 * turnNumber 2. Inputs: A on Dragon's Mirror in the hand, activate it, then pick Blue-Eyes Ultimate Dragon from the list. Expect
 * the two field and one GY Blue-Eyes White Dragon to be banished, Blue-Eyes Ultimate Dragon to be Fusion Summoned to the player's
 * monster row, and Dragon's Mirror in the GY. The player's Extra Deck must hold Blue-Eyes Ultimate Dragon (the layout does not set
 * the Extra Deck; with enable_extra_deck and no such card the Spell's gate refuses the activation). */
const struct TimedDuelLayout sScreenshotLayout_DragonsMirror APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DRAGONS_MIRROR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* GLADIATOR BEAST'S BATTLE GLADIUS (--layout 38): Battle Gladius is face-down in the player's hand (hands[0]), as a real hand
 * card is (duel_helpers.c: hand slots have isFaceUp FALSE). A face-up hand copy would land face-up in the Spell zone, and a
 * face-up stays_on_field Spell counts as already activated (duel_activated_backrow.c), so it could never be activated. Gladiator Beast Andal
 * (ATK 1900 / DEF 1500) is face-up in the player's monster row (board row 2, col 0). The opponent's Kuriboh (ATK 300 / DEF 200)
 * is face-up in its monster row (board row 1, col 0). turnNumber 2. Inputs: A on Battle Gladius in the hand, then A on Andal
 * when the cursor opens (Kuriboh is not a Gladiator Beast, so it is not a target). A on Battle Gladius in the hand places it
 * face-down; A on it in the Spell zone activates it. Expect: Battle Gladius is face-up in the
 * player's Spell zone and Andal gets 500 ATK and DEF (2400 / 2000). */
const struct TimedDuelLayout sScreenshotLayout_GladiatorBeastsBattleGladius APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GLADIATOR_BEAST_ANDAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(GLADIATOR_BEASTS_BATTLE_GLADIUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* ICARUS ATTACK (--layout 39): Icarus Attack is face-down (Set) in the player's backrow, column 0 (board row 3, col 0).
 * Harpie Lady (ATK 1300 / DEF 1400, TYPE_WINGED_BEAST) is face-up in the player's monster row (board row 2, col 0): the one
 * Winged Beast the tribute can pick. The opponent has two face-up monsters, Kuriboh (board row 1, col 0) and Gravekeeper's
 * Guard (board row 1, col 1), and no backrow. turnNumber 2. Inputs: move the cursor to the player's backrow (col 0) and press
 * A on the Set Icarus Attack to activate it; then pick Harpie Lady for the tribute, then pick one card on the field for each
 * of the two destroys. Expect: Harpie Lady goes to the Graveyard as the tribute, the two picked cards are destroyed, and
 * Icarus Attack goes to the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_IcarusAttack APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_ATK(GRAVEKEEPERS_GUARD), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(HARPIE_LADY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(ICARUS_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* ICARUS ATTACK (AI) (--layout 40): the opponent's mirror of layout 39. Icarus Attack is face-down (Set) in the opponent's
 * backrow (board row 0, col 0), and Harpie Lady (the one Winged Beast) is face-up in the opponent's monster row (board row 1,
 * col 0). The player has Kuriboh and Gravekeeper's Guard face-up in its monster row (board row 2, cols 0 and 1), and no
 * backrow. turnNumber 2: the layout starts on the player's turn. Inputs: wait 900, A (start banner), wait 400, B, DOWN, A (turn
 * end), then A about every 80 frames through the AI's turn (each A clears the "It's my turn." banner and the activation text).
 * The AI activates its Set Icarus Attack from the backrow through the forced set-spell path (AiForceSetNormalSpellActivation),
 * tributes Harpie Lady and destroys the two cards it targets. Expect: "Icarus Attack was activated.", Harpie Lady in the
 * opponent's Graveyard as the tribute, Kuriboh and Gravekeeper's Guard destroyed, Icarus Attack in the opponent's Graveyard,
 * and turn 004 with both players at 8000 LP. */
const struct TimedDuelLayout sScreenshotLayout_IcarusAttackAi APPEND_RODATA = {
  {
    { TD_SET(ICARUS_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(HARPIE_LADY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_ATK(GRAVEKEEPERS_GUARD), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* SURFACE (--layout 41): Surface is face-down in the player's hand (hands[0]), as a real hand card. The player's Graveyard
 * (graveyard[0]) holds Monsturtle (Level 3, Aqua, ATK 800 / DEF 1000, no effect): the one eligible target. Both monster
 * rows are empty. turnNumber 2. Inputs: A on Surface in the hand, place it in the Spell zone, then A on it in the Spell zone
 * to activate it (the same flow as Battle Gladius, layout 38). Expect Monsturtle back on the player's side in Defense
 * Position, face-up (DEF 1000 shown, not ATK 800), Surface in the Graveyard, and no Monsturtle left in the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_Surface APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(SURFACE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { MONSTURTLE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PHOTON GENERATOR UNIT (--layout 42): Photon Generator Unit is face-down in the player's hand (hands[0]), as a real hand card
 * is. Two Cyber Dragons are face-up in attack position in the player's monster row (board row 2, cols 0 and 1). Cyber Laser
 * Dragon is on top of the player's Deck (playerDeckTop), not in the hand or the Graveyard, so the summon takes the Deck zone of
 * the multi-zone "from" list (HAND, DECK, GRAVEYARD). turnNumber 2. Inputs: A on Photon Generator Unit in the hand places it
 * face-down in the Spell zone; A on it in the Spell zone activates it. The Tribute is automatic (no cursor). Expect both Cyber
 * Dragons gone from the player's monster row, and Cyber Laser Dragon face-up on the player's side from the Deck. */
const struct TimedDuelLayout sScreenshotLayout_PhotonGeneratorUnit APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(CYBER_DRAGON), TD_FACEUP(CYBER_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(PHOTON_GENERATOR_UNIT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { CYBER_LASER_DRAGON },
};

/* MIRROR FORCE (AI) (--layout 43): Mirror Force is Set in the player's backrow (board row 3, col 0). The opponent (the AI) has
 * two face-up Attack Position monsters in its monster row, Summoned Skull (ATK 2500) and Gaia the Fierce Knight (ATK 2300), and
 * one face-up Defense Position monster, Mystical Elf (DEF 2000), in column 2. The player has no monster, so the AI's attacks are
 * direct attacks. turnNumber 2: the layout starts on the player's turn. Inputs: wait 900, A (start banner), wait 400, B, DOWN, A
 * (turn end), then A about every 80 frames through the AI's turn (layout 40's pattern). Expect: the AI's first attack declaration
 * opens Mirror Force's attack window; Mirror Force is activated, destroys Summoned Skull and Gaia the Fierce Knight (both Attack
 * Position), leaves Mystical Elf face-up in Defense Position, and negates the attack, so the player's LP stays at 8000. */
const struct TimedDuelLayout sScreenshotLayout_MirrorForceAi APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SUMMONED_SKULL), TD_ATK(GAIA_THE_FIERCE_KNIGHT), TD_DEF(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(MIRROR_FORCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* BOOK OF MOON (--layout 44): Book of Moon is face-down in the player's hand (hands[0]), as a real hand card is. The opponent's
 * Man-Eater Bug (ATK 450 / DEF 600) is face-up in Attack Position in its monster row (board row 1, col 0).
 * The player has no monster. turnNumber 2. Inputs: A (banner), A on Book of Moon in the hand (placed face-down in the Spell zone),
 * A on it in the Spell zone (activates; the popup shows the activation text), then A while the popup is up until the cursor
 * opens over the face-up monsters on Man-Eater Bug (three A presses in the captured run), then A on Man-Eater Bug. Expect Man-Eater Bug face-down (a Set, the card back, in Defense Position) in the opponent's monster
 * row, and Book of Moon gone from the Spell zone. */
const struct TimedDuelLayout sScreenshotLayout_BookOfMoon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MAN_EATER_BUG), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(BOOK_OF_MOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* FIRE PRINCESS (--layout 45): Fire Princess is face-up in Attack Position in the player's monster row (board row 2, col 0).
 * Dark Room of Nightmare (continuous Spell) is already face-up in the player's backrow (board row 3, col 0). Red Medicine
 * (Spell: the player gains 500 LP on the player's turn) is in the player's hand (hands[0]). The opponent has no monster.
 * turnNumber 2: the layout starts on the player's turn. Inputs: A (banner), A on Red Medicine in the hand, activate it.
 * Expect, in order: the player's LP 8000 -> 8500 (Red Medicine); Fire Princess's trigger inflicts 500 on the opponent
 * (8000 -> 7500); Dark Room answers that effect damage with 300 (7500 -> 7200). Dark Room does not answer its own 300.
 * Final LP: player 8500, opponent 7200. */
const struct TimedDuelLayout sScreenshotLayout_FirePrincess APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(FIRE_PRINCESS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(DARK_ROOM_OF_NIGHTMARE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(RED_MEDICINE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* INVADER OF THE THRONE (--layout 46): Invader of the Throne is Set face-down in Defense Position in the player's monster row
 * (board row 2, col 0). Its FLIP effect (ON_FLIP) switches control of it with one opponent monster. The opponent's Summoned Skull
 * (ATK 2500, face-up, Attack Position) is in its monster row (board row 1, col 0), so the swap is worth seeing: Summoned Skull
 * should end on the player's side. Book of Taiyou is in the player's hand (hands[0]). turnNumber 2. Inputs: A (banner), A on Book
 * of Taiyou in the hand (placed face-down in the Spell zone), A on it in the Spell zone (activates; the popup shows), A (close the
 * popup; the cursor opens over the face-down monster, which is the only candidate: Invader), A (pick Invader). Book of Taiyou turns
 * Invader face-up in Attack Position (ON_FLIP fires), then the FLIP pick cursor opens on the opponent's side: A (pick Summoned Skull).
 * Expect Invader face-up on the opponent's side and Summoned Skull face-up on the player's side, both in their monster rows. */
const struct TimedDuelLayout sScreenshotLayout_InvaderOfTheThrone APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET_DEF(INVADER_OF_THE_THRONE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(BOOK_OF_TAIYOU), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* FENRIR (--layout 47): Fenrir is face-up in Attack Position in the player's monster row (board row 2, col 0), ATK 1400. The
 * opponent has a weaker face-up Kuriboh (ATK 300) in Attack Position in its monster row (board row 1, col 0). Both hands are
 * empty, and both Decks keep their cards (the layout does not set playerDeckTop). turnNumber 2: the layout starts on the
 * player's turn. Inputs: wait 900, A (banner), UP UP to the player's monster row, A on Fenrir, A (Attack), A on Kuriboh (battle:
 * Fenrir destroys it). Fenrir's ON_BATTLE_DESTROYS trigger sets the opponent's next Draw Phase to be skipped (SK_SKIP_DRAW_PHASE
 * OPP 1). Then B, DOWN, A (turn end) and A through the AI's turn. Expect the opponent at 6900 LP (1400 - 300 = 1100 battle
 * damage), Kuriboh gone, and the AI's Draw Phase skipped (its hand and Deck count do not change on its turn). */
const struct TimedDuelLayout sScreenshotLayout_Fenrir APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(FENRIR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* DARKLORD MARIE (--layout 48): Darklord Marie is in the player's Graveyard under Kuriboh (graveyard[0] holds Marie, then Kuriboh
 * on top), so Marie is not the top card. Both boards and hands are empty; both Decks keep their cards. turnNumber 2: the layout
 * starts on the player's turn, and that turn's Standby runs at the start (TryActivatingTurnEffects in PlayerTurnMain), so Marie
 * heals once right away: "Darklord Marie was activated" then "Gain 200 LP ...", the player goes 8000 -> 8200. Inputs: wait 900,
 * A (banner), A to step through the two popups, B, DOWN, A (turn end), then A through the AI's turn; the next player Standby
 * heals again (+200). The AI's own turn can change the player's LP (its random draw), so read the LP just before and after the
 * Standby popups. Check the Standby runs although the layout skips the player's Draw Phase. */

const struct TimedDuelLayout sScreenshotLayout_DarklordMarie APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DARKLORD_MARIE, KURIBOH, CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* DESTINY HERO - MALICIOUS (--layout 49): Malicious is in the player's Graveyard (graveyard[0]), the only card there, and a second
 * Malicious is the top card of the player's Deck (playerDeckTop, as layout 42 sets it). Both boards and hands are empty, so the
 * monster row has free zones. turnNumber 2: the layout starts on the player's turn. Inputs: wait 900, A (banner), B, DOWN x3 (the
 * B menu starts on DETAILS; three DOWNs reach GRAVEYARD of the player), A (open the GY viewer), A (on the Malicious: GY_IGNITION).
 * Expect: "Destiny HERO - Malicious was activated"; the Graveyard Malicious is banished; a Malicious is Special Summoned from the
 * Deck's top card to the player's monster row (the Deck loses that card). */
const struct TimedDuelLayout sScreenshotLayout_DestinyHeroMalicious APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DESTINY_HERO_MALICIOUS },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { DESTINY_HERO_MALICIOUS },
};

/* SANGAN (--layout 50): Sangan is face-up in Attack Position in the player's monster row (board row 2, col 0), ATK 1000. The
 * opponent has Dark Magician (ATK 2500, no effect) face-up in Attack Position (board row 1, col 0). Both hands are empty and
 * both graveyards are empty. playerDeckTop: Dark Magician on top, then Kuriboh (index 0 is the top card). The Sangan override
 * (graveyard_draw_on_destroy.c) draws the top card; the card text asks for a monster with 1500 or less ATK, so a draw of Dark
 * Magician would show the override has no ATK filter. turnNumber 2: the layout starts on the player's turn. Inputs: wait 900,
 * A (banner), UP UP to the player's monster row, A on Sangan, A (Attack), A on Dark Magician (battle: Sangan is destroyed,
 * the player takes 1500: 8000 -> 6500). The Sangan draw resolves after the battle (A through the popups). Expect Sangan in the
 * player's Graveyard and one card in the player's hand (hand count 0 -> 1). */
const struct TimedDuelLayout sScreenshotLayout_Sangan APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SANGAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { DARK_MAGICIAN, KURIBOH },
};

/* YOWIE (--layout 51): Yowie (Level 3, no tribute, ATK 500) is face-up in the player's hand (hand col 0; TD_FACEUP, so
 * placing it on a monster zone Summons it face-up). Both boards are empty, so Yowie is the only monster the player controls.
 * turnNumber 2: the layout starts on the player's turn. Inputs: wait 900, A (banner), A on Yowie in the hand (the cursor moves to
 * the player's monster row), A on that zone (col 0): Yowie is Summoned face-up. Yowie's Summon effect (ShouldActivateYOWIE, only monster on the row) sets the
 * opponent's next Draw Phase to be skipped. Then B, DOWN, A (Turn end) and A through the AI's turn. Expect the AI's Draw Phase
 * skipped: "Yowie was activated" and "...next Draw Phase" popups at the AI's draw step, and its Deck still 35 (35 -> 35) at the
 * player's next turn (without Yowie the AI Deck drops to 34). The player's own draws are skipped by the mechanics layout. */
const struct TimedDuelLayout sScreenshotLayout_Yowie APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(YOWIE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* ARCANA FORCE I (--layout 52): Arcana Force I - The Magician (Level 4, no tribute, ATK 1100) is face-up in the player's hand (hand
 * col 0, TD_FACEUP). Both boards are empty. turnNumber 2: the layout starts on the player's turn. Inputs: wait 900, A (banner), A on
 * Arcana Force I in the hand, then A on the monster zone (col 0): Summoned face-up. Its summon coin toss
 * (arcana_force_i_the_magician.c, run from
 * TryArcanaForceOnSummonCoinHooks). Heads: the card gets one temp stage (+500 ATK and DEF: 1100 -> 1600). Tails: the opponent
 * gains 500 LP (8000 -> 8500). The result comes from the RNG; every run tried (about 12 idle-time and input variants) gave Heads,
 * so Tails was not reached. No coin popup text was visible in the frames at summon time. */
const struct TimedDuelLayout sScreenshotLayout_ArcanaForceI APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ARCANA_FORCE_I_THE_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* GIANT RAT (--layout 53): Giant Rat (EARTH, Level 4, ATK 1400) is face-up in Attack Position in the player's monster row (board
 * row 2, col 0). The opponent has Dark Magician (ATK 2500, no effect) face-up in Attack Position (board row 1, col 0). Both hands
 * and both graveyards are empty. playerDeckTop: Dark Magician on top (not EARTH), then Giant Rat (EARTH, ATK 1400 <= 1500); index 0
 * is the top card. The new skeleton entry (ON_BATTLE_DESTROYED, SK_SPECIAL_SUMMON from the Deck, EARTH, atk_max 1500, Attack
 * Position) skips the Dark Magician and takes the Giant Rat. turnNumber 2: the layout starts on the player's turn. Inputs: wait
 * 900, A (banner), UP UP to the player's monster row, A on Giant Rat, A (Attack), A on Dark Magician (battle: Giant Rat is destroyed,
 * the player takes 1100: 8000 -> 6900). The summon resolves after the battle (A through the popups). Expect Giant Rat in the
 * player's Graveyard, a second Giant Rat Special Summoned in Attack Position in the player's monster row, and the Deck 35 -> 34. */
const struct TimedDuelLayout sScreenshotLayout_GiantRat APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GIANT_RAT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { DARK_MAGICIAN, GIANT_RAT },
};

/* PETEN THE DARK CLOWN (--layout 54): Peten (SHADOW Spellcaster, Level 4, ATK 500 / DEF 1200) is face-up in Attack Position in the
 * player's monster row (board row 2, col 0). The opponent has Dark Magician (ATK 2500, no effect) face-up in Attack Position (board
 * row 1, col 0). Both hands and both graveyards are empty. playerDeckTop: Peten on top, then Kuriboh. The new skeleton entry
 * (ON_SENT_TO_GY) banishes the Peten from the Graveyard as its cost (SK_BANISH zone GRAVEYARD, exact) and then Special Summons a Peten
 * from the hand or the Deck. turnNumber 2: the layout starts on the player's turn. Inputs: wait 900, A (banner), UP UP to the
 * player's monster row, A on Peten, A (Attack), A on Dark Magician (battle: Peten is destroyed, the player takes 2000: 8000 ->
 * 6000). The effect resolves after the battle (A through the popups). Expect Peten banished from the player's Graveyard (the
 * Graveyard stays empty), a Peten Special Summoned from the Deck in Attack Position, and the Deck 35 -> 34. */
const struct TimedDuelLayout sScreenshotLayout_PetenTheDarkClown APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(PETEN_THE_DARK_CLOWN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { PETEN_THE_DARK_CLOWN, KURIBOH },
};

/* DARK MAGICIAN KNIGHT (--layout 55): Knight's Title (Normal Spell) and Dark Magician Knight are in the player's hand (hands[0]),
 * both face-up. Dark Magician (ATK 2500, no effect) is face-up in Attack Position in the player's monster row (board row 2, col 0).
 * The opponent has Kuriboh face-up in Attack Position (board row 1, col 0) and a face-down Mirror Force in its backrow (board row 0,
 * col 0; the opponent's side is drawn mirrored). turnNumber 2: the layout starts on the player's turn. Inputs (scripts
 * dmk55_final): wait 900, A (banner), A on Knight's Title in the hand, A to activate it, then A through the popups (about eight
 * presses). Knight's Title tributes the face-up Dark Magician and Special Summons Dark Magician Knight from the hand into the freed
 * zone (col 0). The Knight's summon trigger (ON_SUMMON, SPECIAL) then opens the target cursor, which starts on the opponent's
 * backrow (Mirror Force): DOWN to Kuriboh, then A. Expect Kuriboh destroyed (the opponent's monster row empty), Dark Magician
 * Knight face-up on the player's monster row, the opponent's Mirror Force still face-down, and the hand empty. */
const struct TimedDuelLayout sScreenshotLayout_DarkMagicianKnight APPEND_RODATA = {
  {
    { TD_SET(MIRROR_FORCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(KNIGHTS_TITLE), TD_FACEUP(DARK_MAGICIAN_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MOBIUS THE FROST MONARCH (--layout 56): Mobius (Level 6, so one Tribute, as the game asks: "A single tribute is required.") is
 * face-up in the player's hand (hands[0]). Kuriboh (the Tribute) is face-up in Attack Position in the player's monster row (board
 * row 2, col 0). The opponent has two face-down Spell/Traps in its backrow (board row 0, cols 0 and 1): Mirror Force (Trap) and
 * Monster Reborn (Spell); the opponent's side is drawn mirrored. The opponent has no monster. turnNumber 2: the layout starts on the
 * player's turn. Inputs (scripts mob56_final): wait 900, A (banner), UP, UP (to Kuriboh), A (its menu), RIGHT (Tribute), A (Kuriboh
 * is tributed to the Graveyard), DOWN, DOWN (to the hand), A on Mobius (summoned into the zone Kuriboh left, col 0), then A through the
 * popups. Mobius's Tribute Summon trigger (ON_SUMMON, TRIBUTE) picks the two opponent Spell/Traps in turn: the first cursor
 * (Monster Reborn), A; the second (Mirror Force), A. Expect both opponent Spell/Traps destroyed (the opponent backrow empty) and
 * Mobius face-up on the player's monster row. */
const struct TimedDuelLayout sScreenshotLayout_MobiusTheFrostMonarch APPEND_RODATA = {
  {
    { TD_SET(MIRROR_FORCE), TD_SET(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MOBIUS_THE_FROST_MONARCH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MILUS RADIANT (--layout 57): Milus Radiant (ATK 300, DEF 250, ATTRIBUTE_FOREST in the card data, so it is not an EARTH
 * monster) is face-up in Attack Position in the player's monster row (board row 2, col 0). The player's The Wicked Worm Beast
 * (EARTH, ATK 1400, col 1) and Harpie Lady (WIND, ATK 1300, col 2) are face-up in Attack Position. The opponent has The Wicked
 * Worm Beast (EARTH, ATK 1400, board row 1, col 0), face-up in Attack Position. turnNumber 2: the layout starts on the player's
 * turn. Expected with Milus present: the EARTH monsters (both Worm Beasts) gain 500 (1900), Harpie Lady loses 400 (900), Milus
 * stays 300 and DEF is unchanged everywhere. Inputs (scripts milus57): wait 900, A (banner), A on Milus, A (its menu) to
 * Attack, A on the opponent's Worm Beast. Milus (300) is destroyed by the 1900 Worm Beast; the aura ends. Expected after: the
 * Worm Beasts and Harpie Lady back to base (1400 / 1400 / 1300). */
const struct TimedDuelLayout sScreenshotLayout_MilusRadiant APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(THE_WICKED_WORM_BEAST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MILUS_RADIANT), TD_ATK(THE_WICKED_WORM_BEAST), TD_ATK(HARPIE_LADY), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MUKA MUKA (--layout 58): Muka Muka (ATK 600, DEF 300, EARTH) is face-up in Attack Position in the player's monster row (board
 * row 2, col 0). Three cards are in the player's hand (hand row 0, cols 0 to 2): Kuriboh, Harpie Lady and Mountain Warrior, all
 * face-up, so the hand holds 3 cards. The opponent has no monster. turnNumber 2: the layout starts on the player's turn. Expected
 * with 3 cards in hand: Muka Muka 600 + 3 x 300 = 1500 ATK and 300 + 3 x 300 = 1200 DEF. Inputs (scripts muka58): wait 900, A
 * (banner), then summon a hand monster to free a card (see the script). After the next scan, Muka Muka drops by 300 for the
 * card that left the hand. */
const struct TimedDuelLayout sScreenshotLayout_MukaMuka APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MUKA_MUKA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(KURIBOH), TD_FACEUP(HARPIE_LADY), TD_FACEUP(MOUNTAIN_WARRIOR), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MOISTER CREATURE, 3 TRIBUTES (--layout 59): Moister (Level 8, so 2 Tributes are needed) is face-up in the player's hand (hands[0]).
 * Three monsters are face-up in the player's monster row (board row 2, cols 0 to 2): Kuriboh, Harpie Lady and Mountain Warrior. The
 * opponent has two Spell/Traps in its backrow (board row 0, cols 0 and 1): Swords of Revealing Light and Spellbinding Circle, both
 * face-up, so the AI has nothing to chain with. The opponent has no monster. turnNumber 2: the layout starts on the player's turn.
 * Inputs (scripts moister59): wait 900, A (banner), UP, UP (to the monster row), then tribute all three (A, RIGHT, A on each monster,
 * the cursor moving one column right after each), DOWN, DOWN, LEFT (to Moister in the hand), A, A (place it in the freed zone), A (its
 * Attack menu), then A through the popups. Expect: the three monsters in the Graveyard, Moister face-up in the zone Kuriboh left, and
 * the Tribute count 3 destroying both opponent Spell/Traps (the opponent backrow empty). */
const struct TimedDuelLayout sScreenshotLayout_MoisterCreatureThreeTributes APPEND_RODATA = {
  {
    { TD_FACEUP(SWORDS_OF_REVEALING_LIGHT), TD_FACEUP(SPELLBINDING_CIRCLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_ATK(HARPIE_LADY), TD_ATK(MOUNTAIN_WARRIOR), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MOISTER_CREATURE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MOISTER CREATURE, 2 TRIBUTES (--layout 60): the same board and hand as layout 59. The player tributes two monsters (Kuriboh and
 * Harpie Lady, A, RIGHT, A on each, then DOWN, DOWN, LEFT to Moister), so the summon has exactly 2 Tributes and the 3-Tribute trigger
 * does not fire. Expect: Moister face-up on the player's monster row, Mountain Warrior still face-up beside it, and the opponent's
 * Swords of Revealing Light and Spellbinding Circle still on the field (not destroyed). Inputs (scripts moister60): as layout 59, with
 * two tributes. */
const struct TimedDuelLayout sScreenshotLayout_MoisterCreatureTwoTributes APPEND_RODATA = {
  {
    { TD_FACEUP(SWORDS_OF_REVEALING_LIGHT), TD_FACEUP(SPELLBINDING_CIRCLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_ATK(HARPIE_LADY), TD_ATK(MOUNTAIN_WARRIOR), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MOISTER_CREATURE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* CELESTIA, LIGHTSWORN ANGEL, LIGHTSWORN TRIBUTE (--layout 61): Celestia (Level 5, so 1 Tribute is needed) is face-up in the player's
 * hand (hands[0]). Aurkus, Lightsworn Druid (a Lightsworn monster, the Tribute) is face-up in the player's monster row (board row 2,
 * col 0). The opponent has Kuriboh face-up in its monster row (board row 1, col 0) and two face-up Spell/Traps in its backrow (board
 * row 0, cols 0 and 1): Swords of Revealing Light and Spellbinding Circle. turnNumber 2: the layout starts on the player's turn. The
 * player's Deck is the default 35 cards (the B menu's DETAILS shows "Deck 35cards"). Inputs (scripts celestia61): wait 900, A
 * (banner), UP, UP (to Aurkus), A, RIGHT, A (tribute Aurkus), DOWN, DOWN, LEFT (to Celestia in the hand), A, A (place it), then A
 * through the popups and the two picks (A on the first target, A on the second). Expect: Celestia's trigger (tributed_filter
 * Lightsworn) mills 4 (the Deck 35 to 31), then the two picked opponent cards are destroyed. */
const struct TimedDuelLayout sScreenshotLayout_CelestiaLightswornTribute APPEND_RODATA = {
  {
    { TD_FACEUP(SWORDS_OF_REVEALING_LIGHT), TD_FACEUP(SPELLBINDING_CIRCLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(AURKUS_LIGHTSWORN_DRUID), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(CELESTIA_LIGHTSWORN_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* CELESTIA, LIGHTSWORN ANGEL, NON-LIGHTSWORN TRIBUTE (--layout 62): the same board and hand as layout 61, with Harpie Lady (not a
 * Lightsworn monster) in place of Aurkus as the Tribute. The tributed_filter does not match, so Celestia's trigger does not fire.
 * Expect: no mill (the Deck stays at 35), and the opponent's Kuriboh, Swords of Revealing Light and Spellbinding Circle all stay.
 * Inputs (scripts celestia62): as layout 61, tributing Harpie Lady (the monster at board row 2, col 0). */
const struct TimedDuelLayout sScreenshotLayout_CelestiaNonLightswornTribute APPEND_RODATA = {
  {
    { TD_FACEUP(SWORDS_OF_REVEALING_LIGHT), TD_FACEUP(SPELLBINDING_CIRCLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(HARPIE_LADY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(CELESTIA_LIGHTSWORN_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* CELESTIA, LIGHTSWORN ANGEL, LIGHTSWORN TRIBUTE, DECLINED (--layout 63): the same board and hand as layout 61. The only
 * difference is the answer: the optional prompt ("Activate effect?", Yes / No) is answered No. Expect: no mill (the Deck stays
 * at 35), no destroy (the opponent's Kuriboh, Swords of Revealing Light and Spellbinding Circle all stay), and Celestia's
 * effect is not marked used (Celestia has no OPT, so it is still offered at the next summon). Inputs (scripts celestia63): as
 * layout 61, then B on the prompt (B is the second option, No). */
const struct TimedDuelLayout sScreenshotLayout_CelestiaLightswornTributeDeclined APPEND_RODATA = {
  {
    { TD_FACEUP(SWORDS_OF_REVEALING_LIGHT), TD_FACEUP(SPELLBINDING_CIRCLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(AURKUS_LIGHTSWORN_DRUID), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(CELESTIA_LIGHTSWORN_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* ARCANA FORCE IV, NO LIGHT BARRIER (--layout 64): Arcana Force EX - The Dark Ruler (Level 10, ATK 4000) is face-up on the
 * player's monster zone (col 0); placed face-up by the layout, so it has no summon event and no coin. Arcana Force IV - The
 * Emperor (Level 4, ATK 1400) is face-up in the player's hand (hand col 0). Both boards otherwise empty; turnNumber 2: the
 * layout starts on the player's turn. Inputs (scripts lb1/layout64.txt): A on IV in the hand, RIGHT to col 1, A: Summoned
 * face-up. Its ON_SUMMON row toss (SK_COIN) gives every Arcana Force monster you control +500 ATK (Heads) or -500 ATK (Tails);
 * DEF is unchanged. No Light Barrier, so the coin is a plain toss and the result popup shows. */
const struct TimedDuelLayout sScreenshotLayout_ArcanaForceIvLightBarrierNone APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(ARCANA_FORCE_EX_THE_DARK_RULER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ARCANA_FORCE_IV_THE_EMPEROR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* ARCANA FORCE IV WITH LIGHT BARRIER (--layout 65): as layout 64, and Light Barrier is face-up in the player's Spell & Trap
 * zone (board row 3, col 0). Not negated (no Standby toss has run), so IV's summon coin is a choice: a prompt "Light Barrier:
 * choose the result." with Heads and Tails. Scripts lb1/layout65_tails.txt: Tails (DOWN, A). */
const struct TimedDuelLayout sScreenshotLayout_ArcanaForceIvLightBarrier APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(ARCANA_FORCE_EX_THE_DARK_RULER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(LIGHT_BARRIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ARCANA_FORCE_IV_THE_EMPEROR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* ARCANA FORCE IV WITH LIGHT BARRIER, HEADS (--layout 66): the same board as layout 65, kept as its own entry so the Heads
 * answer runs from a separate layout. Scripts lb1/layout66_heads.txt: A (Heads). */
const struct TimedDuelLayout sScreenshotLayout_ArcanaForceIvLightBarrierHeads APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(ARCANA_FORCE_EX_THE_DARK_RULER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(LIGHT_BARRIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ARCANA_FORCE_IV_THE_EMPEROR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* ARCANA FORCE I WITH LIGHT BARRIER (--layout 67): the layout 52 board (Arcana Force I in the player's hand, both monster
 * zones empty) plus Light Barrier face-up in the player's Spell & Trap zone. Its summon coin is the legacy permanent
 * (arcana_force_i_the_magician.c) through ArcanaForce_SummonCoinHeads: a prompt instead of a toss. Compare with layout 52
 * (no Light Barrier, a plain toss). Inputs (scripts lb1/layout67): as layout 52, then the prompt. */
const struct TimedDuelLayout sScreenshotLayout_ArcanaForceILightBarrier APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(LIGHT_BARRIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ARCANA_FORCE_I_THE_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* RED GADGET, OPTIONAL SUMMON (--layout 68): Red Gadget is face-up in the player's hand (hands[0]). Its ON_SUMMON row is
 * "You can add 1 Yellow Gadget from your Deck to your hand", so it is optional. Yellow Gadget is on top of the player's Deck
 * (playerDeckTop), so a Yes visibly adds it. No monsters on either side; turnNumber 2, the layout starts on the player's turn.
 * Inputs (scripts lb1/layout68_no.txt, layout68_yes.txt): UP to the hand, A on Red Gadget, A (Normal Summon), then the prompt
 * "Activate effect?" with Yes and No. DOWN then A is No; A is Yes. Expect the prompt on the summon; No leaves Yellow Gadget on
 * the Deck (hand count unchanged), Yes adds it to the hand. */
const struct TimedDuelLayout sScreenshotLayout_RedGadgetOptional APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(RED_GADGET), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { YELLOW_GADGET },
};

/* CYBER PHOENIX, OPTIONAL ON AN AI ATTACK (--layout 69): Cyber Phoenix (ATK 1200) is face-up in attack position in the player's
 * monster row (board row 2, col 0). The opponent has Summoned Skull (ATK 2500) face-up in attack position (board row 1, col 0).
 * Its ON_BATTLE_DESTROYED row is "When this card is destroyed by battle and sent to the Graveyard: You can draw 1 card", so the
 * prompt comes on the AI's turn, for the player's card. turnNumber 2: the layout starts on the player's turn; the player ends the
 * turn (scripts lb1/layout69_no.txt, layout69_yes.txt: wait 900, A, wait 400, B, DOWN, A, then A through the AI's turn).
 * Expect: the AI attacks Cyber Phoenix, it is destroyed by battle, and the prompt "Activate effect?" appears during the AI's
 * turn. No: no card is drawn. Yes: one card is drawn. */
const struct TimedDuelLayout sScreenshotLayout_CyberPhoenixOptionalAi APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(CYBER_PHOENIX), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MAD SWORD BEAST, PIERCING (--layout 70): Mad Sword Beast (ATK 1400, DEF 1200, EARTH Beast) is face-up in Attack Position in the
 * player's monster row (board row 2, col 0). The opponent's Kuriboh (ATK 300, DEF 200) is face-up in Defense Position (board row 1,
 * col 0). Its piercing is the PIERCING RULE row (tools/effect_scripts_manifest.json), read by ApplySimplePiercersBattleEffect on the
 * defending-monster attack only. Expect: the attack destroys Kuriboh and the opponent takes 1400 - 200 = 1200 once, so the opponent's
 * LP reads 6800 (not 5600). Input: wait 900, A (start banner), wait 400, B, B (the duel menu opens and closes), UP, UP (the cursor
 * reaches Mad Sword Beast in the monster row), A on it, A on Attack (the top entry), then A on the opponent's Kuriboh. */
const struct TimedDuelLayout sScreenshotLayout_MadSwordBeastPiercing APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MAD_SWORD_BEAST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* AMAZONESS ARCHER TRIBUTE (--layout 71): Archer (ATK 1400, Level 4) is face-up in the player's monster row (col 0) with
 * Kuriboh (col 1) and Summoned Skull (col 2). Nothing in either Graveyard or hand. Input: A on the Archer, the Ignition
 * effect, then the cursor picks two tributes (Kuriboh, then Summoned Skull). Expect both tributes in the player's GY,
 * the Archer still face-up, and the opponent at 6800 LP (8000 - 1200). */
const struct TimedDuelLayout sScreenshotLayout_AmazonessArcherTribute APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(AMAZONESS_ARCHER), TD_ATK(KURIBOH), TD_ATK(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* AMAZONESS ARCHER ALONE (--layout 75): the Archer is the only monster the player controls, so it cannot be activated: the
 * Tribute gate needs two monsters and the Archer may not be its own second tribute if it is the only one. Expect the
 * Ignition effect to be refused (no cursor, no damage, 8000 LP for both). */
const struct TimedDuelLayout sScreenshotLayout_AmazonessArcherAlone APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(AMAZONESS_ARCHER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* KNIGHT'S TITLE (--layout 72): Knight's Title is face-up in the player's hand. A face-up Dark Magician is in the player's
 * monster row (col 0); Dark Magician Knight is on top of the player's Deck (playerDeckTop). Kuriboh (opponent, col 0) is a
 * target for the Dark Magician Knight's ON_SUMMON. Input: A on Knight's Title, Activate. Expect Dark Magician sent to the GY
 * (the tribute), Dark Magician Knight Special Summoned from the Deck into col 0, then its own ON_SUMMON destroy pick (cursor
 * on the field: Kuriboh or the Knight itself). */
const struct TimedDuelLayout sScreenshotLayout_KnightsTitleDarkMagicianKnight APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(KNIGHTS_TITLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { DARK_MAGICIAN_KNIGHT, CARD_NONE, CARD_NONE },
};

/* BLASTING THE RUINS, 30 cards (--layout 73): Blasting the Ruins is Set in the player's backrow (col 0). The player's
 * Graveyard holds 30 cards (graveyard[0], Kuriboh filler), which meets "30 or more cards in your Graveyard". Input: A on the
 * Set card, Activate. Expect the opponent at 5000 LP (8000 - 3000). */
const struct TimedDuelLayout sScreenshotLayout_BlastingTheRuinsGy30 APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(BLASTING_THE_RUINS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    {
    KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH,
    KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH,
    KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH,
    },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* BLASTING THE RUINS, 29 cards (--layout 74): the same board as layout 73 with one card fewer in the player's Graveyard
 * (29). The activation gate refuses (Blasting cannot be activated with fewer than 30 cards in your GY): expect no LP change. */
const struct TimedDuelLayout sScreenshotLayout_BlastingTheRuinsGy29 APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(BLASTING_THE_RUINS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    {
    KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH,
    KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH,
    KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH, KURIBOH,
    },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};


/* TORPEDO FISH WITH UMI (--layout 76): Umi is the field spell. Torpedo Fish is the opponent's monster (row 1, col 0) with
 * Kuriboh beside it. The player (row 2) has Dark Magician Girl, which Dark Burning Attack needs; the card is in the player's
 * hand. Input: A on the hand card, Activate. Expect Kuriboh destroyed and Torpedo Fish kept (unaffected by Spell Cards while
 * Umi is face-up). */
const struct TimedDuelLayout sScreenshotLayout_TorpedoFishUmi APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(TORPEDO_FISH), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DARK_BURNING_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_UMI,
  0,
  2,
  CARD_NONE,
};

/* TORPEDO FISH WITHOUT UMI (--layout 77): the board of layout 76 with no field spell. Torpedo Fish is not protected, so Dark
 * Burning Attack destroys it along with Kuriboh. Input: A on the hand card, Activate. */
const struct TimedDuelLayout sScreenshotLayout_TorpedoFishNoUmi APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(TORPEDO_FISH), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DARK_BURNING_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* SILENT MAGICIAN LV8 AGAINST THE OPPONENT'S SPELL (--layout 78): Silent Magician LV8 is the player's monster (row 2, col 0),
 * with Kuriboh beside it. The opponent (row 1) has Dark Magician Girl, and Dark Burning Attack is in the opponent's hand. Input:
 * end the turn and let the AI act. Expect the AI to cast Dark Burning Attack for Kuriboh, and Silent Magician LV8 kept (unaffected
 * by the opponent's Spell effects). */
const struct TimedDuelLayout sScreenshotLayout_SilentMagicianLv8OppSpell APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SILENT_MAGICIAN_LV8), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(DARK_BURNING_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* TORPEDO FISH WITH UMI, LEGACY DARK HOLE (--layout 79): Umi is the field spell. Torpedo Fish is the opponent's monster (row 1,
 * col 0) with Kuriboh beside it. Dark Hole (legacy destroy-all, not a skeleton row) is in the player's hand. Input: A on the hand
 * card, Activate. Expect Kuriboh destroyed and Torpedo Fish kept (unaffected by Spell effects while Umi is face-up). */
const struct TimedDuelLayout sScreenshotLayout_TorpedoFishUmiDarkHole APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(TORPEDO_FISH), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_UMI,
  0,
  2,
  CARD_NONE,
};

/* SILENT MAGICIAN LV8 AGAINST THE AI'S RAIGEKI (--layout 80): Silent Magician LV8 is the player's monster (row 2, col 0), with
 * Kuriboh beside it. Raigeki (legacy, destroys the opponent's monsters through Traps) is in the AI's hand. Input: end the turn and
 * let the AI act. Expect the AI to cast Raigeki for Kuriboh, and Silent Magician LV8 kept (unaffected by the opponent's Spells). */
const struct TimedDuelLayout sScreenshotLayout_SilentMagicianLv8Raigeki APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(SILENT_MAGICIAN_LV8), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(RAIGEKI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* VENGEFUL BOG SPIRIT, SUMMON TURN (--layout 81): Vengeful Bog Spirit is face-up in the player's backrow (col 0). Dark Magician Girl
 * (ATK 2000) is an older monster in the player's monster row (col 0), free to attack. The opponent has Kuriboh (col 0) as a target.
 * Kuriboh is in the player's hand. Inputs: A on Kuriboh, Summon; then A on Kuriboh, Attack (refused: no attack on the summon turn);
 * then A on Dark Magician Girl, Attack (allowed). Expect the summoned Kuriboh refused and Dark Magician Girl to attack. */
const struct TimedDuelLayout sScreenshotLayout_VengefulBogSpiritSummonTurn APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(VENGEFUL_BOG_SPIRIT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* THE DARK DOOR, TWO ATTACKERS (--layout 82): The Dark Door is face-up in the player's backrow (col 0). Dark Magician Girl (ATK
 * 2000, col 0) and Kuriboh (ATK 300, col 1) are face-up in the player's monster row, both able to attack. The opponent has
 * Mystical Elf (DEF 2000) as a target. Inputs: A on Dark Magician Girl, Attack, target Mystical Elf; then A on Kuriboh, Attack
 * (refused: only one monster can attack each Battle Phase). Expect the second attack refused. */
const struct TimedDuelLayout sScreenshotLayout_TheDarkDoorTwoAttackers APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_DEF(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN_GIRL), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(THE_DARK_DOOR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MASK OF RESTRICT, TRIBUTE SUMMON REFUSED (--layout 83): Mask of Restrict is face-up in the player's backrow (col 0). Kuriboh is
 * face-up in the player's monster row (col 0) as the only possible tribute. Summoned Skull (Level 6, one Tribute) is face-up in
 * the player's hand. Inputs: A on Summoned Skull, Summon, then the cursor on Kuriboh. Expect the Tribute Summon refused (the
 * forbidden sound and no Summoned Skull on the field). */
const struct TimedDuelLayout sScreenshotLayout_MaskOfRestrictSummon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(MASK_OF_RESTRICT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MASK OF RESTRICT, SKELETON TRIBUTE COST REFUSED (--layout 84): The layout 71 board (Amazoness Archer at col 0 with Kuriboh and
 * Summoned Skull beside it) with Mask of Restrict face-up in the player's backrow. Inputs: A on the Archer, the Ignition effect.
 * Expect the Ignition effect refused: no tribute is sent, the opponent stays at 8000 LP, and the Archer stays on the field. */
const struct TimedDuelLayout sScreenshotLayout_MaskOfRestrictArcherTribute APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(AMAZONESS_ARCHER), TD_ATK(KURIBOH), TD_ATK(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(MASK_OF_RESTRICT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* MIRAGE DRAGON VERSUS THE AI'S MIRROR FORCE (--layout 85): Mirage Dragon (ATK 1600) is face-up in the player's monster row (col 0),
 * so the opponent cannot activate Trap Cards in the Battle Phase. The AI has Mirror Force Set in its backrow (col 0) and Kuriboh
 * (ATK 300) in its monster row (col 0). Inputs: A on Mirage Dragon, Attack, target Kuriboh. Expect Kuriboh destroyed, Mirror Force
 * still Set (the AI does not activate it), and Mirage Dragon face-up. */
const struct TimedDuelLayout sScreenshotLayout_MirageDragonAiMirrorForce APPEND_RODATA = {
  {
    { TD_SET(MIRROR_FORCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MIRAGE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG5 control (--layout 86): layout 85 with no Trap on the AI side. */
const struct TimedDuelLayout sScreenshotLayout_MirageDragonNoTrap APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MIRAGE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG6 Solemn Wishes (--layout 87): Solemn Wishes is Set in the player's backrow (board row 3, col 0). Pot of Greed is in the
 * player's hand (hands[0], col 0). The player's Deck top is KURIBOH, then DARK_MAGICIAN (playerDeckTop). The player's Draw Phase
 * is skipped in a layout, so Pot of Greed's two cards are the only draw. Both players at 8000 LP.
 * Inputs: wait for the board; A closes the turn text; UP selects Solemn Wishes, A activates it at once (it stays face-up; A closes
 * its text); DOWN to Pot of Greed, A activates it; A closes the texts. Expect Solemn Wishes face-up, the two cards (KURIBOH and
 * DARK_MAGICIAN) in the hand, and 8000 -> 8500 once: Pot of Greed draws 2 cards in one draw action, so the gain is 500 once. */
const struct TimedDuelLayout sScreenshotLayout_SolemnWishesPotOfGreed APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(SOLEMN_WISHES), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { KURIBOH, DARK_MAGICIAN, CARD_NONE },
};

/* PG6 Appropriate, player side (--layout 88): Appropriate is Set in the player's backrow (board row 3, col 0). The AI has two Pot of
 * Greed in its hand (hands[1], cols 0 and 1), no monsters, both players at 8000 LP. The player's Deck top is KURIBOH, then
 * DARK_MAGICIAN (playerDeckTop), so an Appropriate draw shows in the player's hand. The player's Draw Phase is skipped in a layout.
 * Inputs: end the turn (the keys the AI layouts use), then A through the AI turn. The AI's first Pot of Greed is an opponent's draw
 * outside a Draw Phase: the player is asked "Activate effect?" (A on Yes) and Appropriate turns face-up without drawing ("Appropriate
 * was activated."). The AI's second Pot of Greed is another such draw: Appropriate (face-up) draws the player 2 cards, KURIBOH and
 * DARK_MAGICIAN, which are in the hand on the player's next turn. The AI's own Ameba then attacks for 300 (the player 8000 -> 7700),
 * which the AI does on its own turn in every run. Declining the first prompt (DOWN, A) keeps Appropriate Set; the next draw asks again. */
const struct TimedDuelLayout sScreenshotLayout_AppropriatePlayerSetAiPot APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(APPROPRIATE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(POT_OF_GREED), TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { KURIBOH, DARK_MAGICIAN, CARD_NONE },
};

/* PG6 hand-refill freeze check (--layout 89), updated for the approved Card of Sanctity text (PG26): Protector of the Sanctuary is
 * face-up in the player's monster row (board row 2, col 0). The player's hand holds only Card of Sanctity, the AI has one card
 * (KURIBOH). Both at 8000 LP. The approved text banishes the other cards you control and in your hand (min. 1 from each) and draws
 * until you have 2, so with no other card in the player's hand the activation is refused by its gate: nothing is banished and no
 * one draws. Inputs: A on Card of Sanctity in hand. Expect the activation to be refused (forbidden sound), the player's hand to keep
 * Card of Sanctity alone, the field to keep Protector, and the AI to keep its single card. The old freeze (the AI's refill refused by
 * OPP_DRAW_ONLY_IN_DRAW_PHASE) is no longer reached through this layout. */
const struct TimedDuelLayout sScreenshotLayout_CardOfSanctityProtectorFreeze APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(PROTECTOR_OF_THE_SANCTUARY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(CARD_OF_SANCTITY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};


/* PG7 GHOST KNIGHT OF JACKAL (--layout 90): Ghost Knight of Jackal (EARTH, ATK 1700) is face-up in Attack Position in the
 * player's monster row (board row 2, col 0). The opponent has Kuriboh (ATK 300) face-up in Attack Position (board row 1, col 0).
 * Both hands and both graveyards are empty. turnNumber 2: the layout starts on the player's turn. Inputs: wait 900, A (banner),
 * UP to the player's monster row, A on Ghost Knight, A (Attack), A on Kuriboh (battle: Kuriboh is destroyed, the opponent takes
 * 1400: 8000 -> 6600). The ON_BATTLE_DESTROYS prompt is optional: Yes Special Summons Kuriboh from the opponent's Graveyard into
 * the player's monster row in Defense Position; No summons nothing. Expect, on Yes: Kuriboh face-up in Defense Position in the
 * player's row, the opponent's Graveyard empty, the opponent's row empty. On No: the Graveyard keeps Kuriboh and the player's row
 * keeps only Ghost Knight. */
const struct TimedDuelLayout sScreenshotLayout_GhostKnightOfJackal APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GHOST_KNIGHT_OF_JACKAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG7 GOYO GUARDIAN (--layout 91): Goyo Guardian (EARTH Synchro, ATK 2800) is face-up in Attack Position in the player's monster
 * row (board row 2, col 0). The opponent has Kuriboh (ATK 300) face-up in Attack Position (board row 1, col 0). Both hands and both
 * graveyards are empty. turnNumber 2: the layout starts on the player's turn. Inputs as layout 90 (A on Goyo Guardian, A (Attack),
 * A on Kuriboh). The ON_BATTLE_DESTROYS prompt is optional: Yes Special Summons Kuriboh from the opponent's Graveyard into the
 * player's monster row in Defense Position; No summons nothing. Its row has the same shape as Ghost Knight's (ON_BATTLE_DESTROYS,
 * optional, event_card). */
const struct TimedDuelLayout sScreenshotLayout_GoyoGuardian APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GOYO_GUARDIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG8 CONFISCATION (--layout 92): Confiscation is in the player's hand (hands[0], col 0). The opponent's hand (hands[1]) holds
 * Baby Dragon, Kuriboh and Mirror Force (cols 0-2), face-up in the layout, hidden in the duel. The boards are empty, both LP 8000,
 * both graveyards empty. turnNumber 2: the layout starts on the player's turn. Inputs: wait 900, A (banner), A on Confiscation in
 * the hand, A (Activate). The reveal shows the opponent's hand: RIGHT once to Kuriboh (the second card, not the first), A to
 * choose it. Expect: the player pays 1000 LP (8000 -> 7000), Kuriboh goes to the opponent's Graveyard, the opponent's hand keeps
 * Baby Dragon and Mirror Force, and the result screen shows, A to close. */
const struct TimedDuelLayout sScreenshotLayout_Confiscation APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(CONFISCATION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(BABY_DRAGON), TD_FACEUP(KURIBOH), TD_FACEUP(MIRROR_FORCE), TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG8 THE FORCEFUL SENTRY (--layout 93): The Forceful Sentry is in the player's hand (hands[0], col 0). The opponent's hand is as
 * layout 92 (Baby Dragon, Kuriboh, Mirror Force). Boards empty, both LP 8000, turnNumber 2. Inputs as layout 92: A (banner), A on
 * the Sentry, A (Activate), RIGHT once to Kuriboh, A to choose it. Expect: Kuriboh leaves the opponent's hand for the top of the
 * opponent's Deck, which is then shuffled; the opponent's hand keeps Baby Dragon and Mirror Force; LP unchanged (8000). */
const struct TimedDuelLayout sScreenshotLayout_TheForcefulSentry APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(THE_FORCEFUL_SENTRY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(BABY_DRAGON), TD_FACEUP(KURIBOH), TD_FACEUP(MIRROR_FORCE), TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG8 DELINQUENT DUO (--layout 94): Delinquent Duo is in the player's hand (hands[0], col 0). The opponent's hand (hands[1]) holds
 * Baby Dragon, Kuriboh and Mirror Force (3 cards). Boards empty, both LP 8000, turnNumber 2. Inputs: A (banner), A on Delinquent
 * Duo, A (Activate). Expect: the player pays 1000 LP (8000 -> 7000); the opponent discards 1 random card, then (2 left) the AI
 * discards its least valuable card (AutoDiscardZone: the first non-monster by column, else the lowest ATK monster), so the
 * opponent's hand ends with 1 card. Which card the random step takes is not fixed. Both cards leave to the opponent's Graveyard; the result screen shows, A to close. */
const struct TimedDuelLayout sScreenshotLayout_DelinquentDuo APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DELINQUENT_DUO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(BABY_DRAGON), TD_FACEUP(KURIBOH), TD_FACEUP(MIRROR_FORCE), TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG9 SPELL ECONOMICS + CONFISCATION (--layout 95): Spell Economics is face-up in the player's Spell & Trap row (board row 3,
 * col 0, PLAYER_BACKROW). Confiscation is in the player's hand (hands[0], col 0); the opponent's hand (hands[1]) is as layout 92
 * (Baby Dragon, Kuriboh, Mirror Force). Boards otherwise empty, both LP 8000, turnNumber 2. Inputs as layout 92: wait 900, A
 * (banner), A on Confiscation, A (Activate), RIGHT once to Kuriboh, A to choose it. Expect: the player keeps 8000 LP (the cost
 * is waived), Kuriboh goes to the opponent's Graveyard, and the opponent's hand keeps Baby Dragon and Mirror Force. Layout 92
 * (no Spell Economics) is the control: 8000 -> 7000. */
const struct TimedDuelLayout sScreenshotLayout_SpellEconomicsConfiscation APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(SPELL_ECONOMICS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(CONFISCATION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(BABY_DRAGON), TD_FACEUP(KURIBOH), TD_FACEUP(MIRROR_FORCE), TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG9 SPELL ECONOMICS + FINAL COUNTDOWN (--layout 96): the legacy LP-cost Spell path. Spell Economics is face-up in the player's
 * Spell & Trap row (board row 3, col 0). Final Countdown is in the player's hand (hands[0], col 0). The opponent's hand is empty.
 * Boards otherwise empty, both LP 8000, turnNumber 2. Inputs: wait 900, A (banner), A on Final Countdown, A (Activate), then A
 * through the text. Expect: the player keeps 8000 LP (the legacy 2000 LP cost is waived through the same rule), and Final
 * Countdown is set on the player's Spell & Trap row. Without Spell Economics the cost is 8000 -> 6000. */
const struct TimedDuelLayout sScreenshotLayout_SpellEconomicsFinalCountdown APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(SPELL_ECONOMICS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(FINAL_COUNTDOWN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

const struct TimedDuelLayout sScreenshotLayout_PG10BurdenOfTheMighty APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(GEARFRIED_THE_IRON_KNIGHT), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(BURDEN_OF_THE_MIGHTY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

const struct TimedDuelLayout sScreenshotLayout_PG10UnitedWeStand APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(MYSTICAL_ELF), TD_FACEUP(BATTLE_OX), TD_FACEUP(GEARFRIED_THE_IRON_KNIGHT), TD_SET_DEF(DARK_MAGICIAN), TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(UNITED_WE_STAND), TD_FACEUP(BATTLE_OX), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

const struct TimedDuelLayout sScreenshotLayout_PG10MagePower APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(POT_OF_GREED), TD_SET(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(MAGE_POWER), TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

const struct TimedDuelLayout sScreenshotLayout_PG10MagePowerFour APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(POT_OF_GREED), TD_SET(MONSTER_REBORN), TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(MAGE_POWER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

const struct TimedDuelLayout sScreenshotLayout_PG10UnitedWeStandTwo APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(MYSTICAL_ELF), TD_FACEUP(GEARFRIED_THE_IRON_KNIGHT), TD_SET_DEF(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(UNITED_WE_STAND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG11 Shield and Sword (layout 102): Dark Magician (ATK 2500, DEF 2100) on the player's row, Gearfried (1800 / 1600) opposite. Shield and Sword and Mystical Elf are in hand. Expected after the Spell: Dark Magician 2100 ATK, Gearfried 1600 ATK. A Mystical Elf summoned after it stays 800 / 2000. */
const struct TimedDuelLayout sScreenshotLayout_PG11ShieldAndSword APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(GEARFRIED_THE_IRON_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(SHIELD_AND_SWORD), TD_FACEUP(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  4,
  CARD_NONE,
};

/* PG11 Amazoness Spellcaster (layout 103): Amazoness Archer (1400 / 1000) on the player's row, Gearfried (1800 / 1600) opposite. Amazoness Spellcaster is in hand. Expected after the Spell: Archer 1800 ATK, Gearfried 1400 ATK (the original ATKs switch). */
const struct TimedDuelLayout sScreenshotLayout_PG11AmazonessSpellcaster APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(GEARFRIED_THE_IRON_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(AMAZONESS_ARCHER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(AMAZONESS_SPELLCASTER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  4,
  CARD_NONE,
};

/* PG11 Riryoku (layout 104): Curse of Dragon (2000 / 1500) on the player's row, Mystical Elf (800 / 2000) opposite. Riryoku is in hand. Expected after the Spell: the first pick (Curse of Dragon) 1000 ATK, Mystical Elf 1800 ATK. */
const struct TimedDuelLayout sScreenshotLayout_PG11Riryoku APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(CURSE_OF_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(RIRYOKU), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  4,
  CARD_NONE,
};

/* PG11 Copycat (layout 105): Dark Magician (2500 / 2100) face-up opposite; Copycat (Level 1) is in hand. Summon it: expected 2500 / 2100 on Copycat, and it keeps those values into the next turn. */
const struct TimedDuelLayout sScreenshotLayout_PG11Copycat APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(COPYCAT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  4,
  CARD_NONE,
};

/* PG12 OBNOXIOUS CELTIC GUARDIAN (--layout 106): the opponent's Celtic Guardian (1400 ATK, row 1) is attacked by the player's
 * Dark Magician (2500, row 2). The 1900+ rule keeps the Celtic on the field. The battle damage is still 2500 - 1400 = 1100, so the
 * opponent's LP is 6900. Input: cursor on Dark Magician, A (attack menu), A (attack), A (target). */
const struct TimedDuelLayout sScreenshotLayout_PG12CelticGuardianAttacked APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(OBNOXIOUS_CELTIC_GUARDIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG12 KISHIDO SPIRIT (--layout 107): the player's Continuous Spell Kishido Spirit (row 3) is face-up. Both Celtic Guardians are
 * 1400 ATK. The player's Celtic (row 2) attacks the opponent's (row 1): the equal-ATK battle destroys only the opponent's
 * Celtic, and the player's Celtic survives. No battle damage (equal ATK). Input: as layout 106, attacking the Celtic in row 1. */
const struct TimedDuelLayout sScreenshotLayout_PG12KishidoSpiritEqualAtk APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(OBNOXIOUS_CELTIC_GUARDIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(OBNOXIOUS_CELTIC_GUARDIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(KISHIDO_SPIRIT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG12 PIRANHA ARMY (--layout 108): the player's Piranha Army (800 ATK, row 2) attacks directly into an empty opponent field.
 * The direct damage is doubled: 1600, so the opponent's LP is 6400 (8000 without the rule). Input: attack directly. */
const struct TimedDuelLayout sScreenshotLayout_PG12PiranhaArmyDirect APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(PIRANHA_ARMY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG12 THE SANCTUARY IN THE SKY (--layout 109): the player has The Sanctuary in the Sky in hand (A on it, Activate). Dark Magician
 * (2500, player row 2) attacks the opponent's Happy Lover (800 ATK, a FAIRY, row 1). Without the Sanctuary the opponent takes 1700
 * (LP 6300). With it, the Fairy's controller takes 0: the opponent's LP stays 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG12SanctuaryFairyBattle APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(HAPPY_LOVER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(THE_SANCTUARY_IN_THE_SKY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG12 GRAVEKEEPER'S VASSAL (--layout 110): the player's Vassal (700 ATK, row 2) attacks directly. Its battle damage is effect
 * damage: the opponent's LP falls by 700 (7300). Robbin Goblin is set in the player's backrow (row 3): a battle-damage trap would
 * prompt on battle damage, and a prompt does not come up here (the trap does not fire). The opponent holds one card (Kuriboh) to
 * show a discard would happen. */
const struct TimedDuelLayout sScreenshotLayout_PG12GravekeepersVassalDirect APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GRAVEKEEPERS_VASSAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(ROBBIN_GOBLIN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG12 BARRIER STATUE OF THE STORMWINDS, NON-WIND (--layout 111): Barrier Statue (WIND, 1000 ATK, row 2) is face-up. Monster Reborn
 * (hand) can revive the opponent's graveyard Dark Magician (DARK, not WIND; Monster Reborn revives from the inactive duelist's graveyard): the
 * Special Summon is refused, so no monster appears in the player's row. Input: A on Monster Reborn, Activate; pick the only target. */
const struct TimedDuelLayout sScreenshotLayout_PG12BarrierStatueNonWind APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BARRIER_STATUE_OF_THE_STORMWINDS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { DARK_MAGICIAN },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG12 BARRIER STATUE OF THE STORMWINDS, WIND (--layout 112): as layout 111, but the opponent's graveyard holds Harpie Lady (WIND).
 * The Special Summon is allowed: Harpie Lady appears in the player's monster row. */
const struct TimedDuelLayout sScreenshotLayout_PG12BarrierStatueWind APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BARRIER_STATUE_OF_THE_STORMWINDS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { HARPIE_LADY },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG13 MOLTEN ZOMBIE, REVIVED (--layout 113): Monster Reborn in the player's hand revives Molten Zombie from the opponent's Graveyard. A Special Summon from the Graveyard: it draws 1. */
const struct TimedDuelLayout sScreenshotLayout_PG13MoltenZombieRevive APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { MOLTEN_ZOMBIE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG13 MOLTEN ZOMBIE, NORMAL SUMMON (--layout 114): Molten Zombie in the player's hand, Normal Summoned: no draw. */
const struct TimedDuelLayout sScreenshotLayout_PG13MoltenZombieNormal APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MOLTEN_ZOMBIE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG13 PRECIOUS CARDS, TWO TRIBUTES (--layout 115): Precious Cards face-up in the player's backrow; Blue-Eyes (2 tributes) is Tribute Summoned with 2 monsters: draws 2. */
const struct TimedDuelLayout sScreenshotLayout_PG13PreciousTwoTributes APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(CHARUBIN_THE_FIRE_KNIGHT), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(PRECIOUS_CARDS_FROM_BEYOND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG13 PRECIOUS CARDS, ONE TRIBUTE (--layout 116): Precious Cards face-up; Summoned Skull (1 tribute) is Tribute Summoned: no draw. */
const struct TimedDuelLayout sScreenshotLayout_PG13PreciousOneTribute APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(PRECIOUS_CARDS_FROM_BEYOND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG13 MAN-THRO TRO, NORMAL MONSTER (--layout 117): Man-Thro' Tro' face-up with a Normal Monster beside it: the effect tributes the Normal Monster and does 800 to the opponent (LP 8000 -> 7200). */
const struct TimedDuelLayout sScreenshotLayout_PG13ManThroNormal APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MAN_THRO_TRO), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG13 MAN-THRO TRO, TOKEN ONLY (--layout 118): Man-Thro' Tro' face-up with a Token beside it: the Token is not a Normal Monster for the tribute, so no activation. */
const struct TimedDuelLayout sScreenshotLayout_PG13ManThroToken APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(MAN_THRO_TRO), TD_ATK(MOON_TOKEN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG13 RELOAD (--layout 119): Reload in the player's hand with 3 other cards: the 3 go to the Deck, shuffle, and 3 are drawn (the Deck keeps its size). */
const struct TimedDuelLayout sScreenshotLayout_PG13Reload APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(RELOAD), TD_FACEUP(KURIBOH), TD_FACEUP(CHARUBIN_THE_FIRE_KNIGHT), TD_FACEUP(MOLTEN_ZOMBIE), TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG13 DOUBLE SUMMON (--layout 120): Double Summon in the player's hand, then two Normal Summons this turn (KURIBOH, CHARUBIN) both succeed. */
const struct TimedDuelLayout sScreenshotLayout_PG13DoubleSummon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DOUBLE_SUMMON), TD_FACEUP(KURIBOH), TD_FACEUP(CHARUBIN_THE_FIRE_KNIGHT), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG15 WARRIOR OF ATLANTIS, OCEAN IN DECK (--layout 121): Warrior of Atlantis in the player's hand, A Legendary Ocean on top of the
 * player's Deck. A press on the Warrior discards it and adds the Ocean to the hand (the HAND_IGNITION row). */
const struct TimedDuelLayout sScreenshotLayout_PG15WarriorOcean APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(WARRIOR_OF_ATLANTIS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { A_LEGENDARY_OCEAN, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG15 WARRIOR OF ATLANTIS, NO OCEAN (--layout 122): Warrior of Atlantis in the player's hand and no A Legendary Ocean in the
 * player's Deck (the Deck is the default one). The Warrior is not offered: the gate fails. */
const struct TimedDuelLayout sScreenshotLayout_PG15WarriorNoOcean APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(WARRIOR_OF_ATLANTIS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG15 WARRIOR OF ATLANTIS, OPPONENT (--layout 123): Warrior of Atlantis in the opponent's hand, A Legendary Ocean in the opponent's
 * Deck (second from the top: its Draw Phase takes Kuriboh). The player ends the turn; the AI's turn runs the HAND_IGNITION row. */
const struct TimedDuelLayout sScreenshotLayout_PG15WarriorOpponent APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(WARRIOR_OF_ATLANTIS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { KURIBOH, A_LEGENDARY_OCEAN, CARD_NONE },
};

/* PG16 TOLL, DEFENSE TARGET (--layout 124): Toll is face-up in the player's backrow (board row 3). The player's Baby Dragon
 * (1200 ATK) is in its monster row (board row 2); the opponent's Baby Dragon is face-down in Defense Position (board row 1, DEF
 * 700), so the attack destroys it and does no battle damage. Expect the player at 7500 (the Toll cost), the opponent at 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG16TollDefense APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET_DEF(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(TOLL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG16 TOLL, DIRECT ATTACK (--layout 125): Toll face-up in the player's backrow, the player's Baby Dragon (1200 ATK) and no
 * opposing monster. The attack is direct: Toll takes 500 from the player, then 1200 battle damage goes to the opponent. Expect
 * the player at 7500 and the opponent at 6800. */
const struct TimedDuelLayout sScreenshotLayout_PG16TollDirect APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(TOLL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG16 GRAVEKEEPER'S SERVANT, OPPONENT'S CARD (--layout 126): the opponent's Gravekeeper's Servant is face-up in its backrow
 * (board row 0). The player's Baby Dragon (1200 ATK) attacks directly. The attack mills 1 card from the top of the player's
 * Deck to the Graveyard first, then 1200 battle damage goes to the opponent (8000 to 6800). */
const struct TimedDuelLayout sScreenshotLayout_PG16ServantOpponent APPEND_RODATA = {
  {
    { TD_FACEUP(GRAVEKEEPERS_SERVANT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG16 CHAIN ENERGY, SUMMON FROM HAND (--layout 127): Chain Energy is face-up in the player's backrow. Baby Dragon (Level 3) is in
 * the player's hand, so its Normal Summon needs no Tribute. Expect the summon to cost 500 LP: the player at 7500. */
const struct TimedDuelLayout sScreenshotLayout_PG16ChainEnergySummon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(CHAIN_ENERGY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG16 TOLL NEGATED BY IMPERIAL ORDER (--layout 128): the layout of 124, plus Imperial Order face-up in the opponent's backrow.
 * Imperial Order negates Spell effects, so Toll gives no rule: the attack into the face-down Baby Dragon costs nothing. Expect
 * both players at 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG16TollImperialOrder APPEND_RODATA = {
  {
    { TD_FACEUP(IMPERIAL_ORDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET_DEF(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(TOLL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG18 SALVAGE, TWO MATCHES (--layout 129): Salvage in the player's hand, and the player's Graveyard holds ROOT_WATER and DORON
 * (WATER, 1500 or less ATK) with FLAME_MANIPULATOR (FIRE) between them. Boards empty, both LP 8000. Expect: the player picks two
 * (the menu lists ROOT_WATER and DORON only); both go to the hand, the Salvage goes to the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_PG18SalvageTwo APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FLAME_MANIPULATOR, ROOT_WATER, DORON, CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG18 SALVAGE, ONE MATCH (--layout 130): as --layout 129, but the Graveyard holds one WATER monster of 1500 or less ATK
 * (ROOT_WATER) and KURIBOH (SHADOW). Expect: Salvage cannot be activated (the forbidden sound, nothing moves). */
const struct TimedDuelLayout sScreenshotLayout_PG18SalvageOne APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { KURIBOH, ROOT_WATER, CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG18 NEGATE ATTACK (--layout 131): Negate Attack set in the player's backrow (column 0), no monsters on the player's side. The
 * opponent has BABY_DRAGON (1200 ATK) in column 0 and KURIBOH (300 ATK) in column 1. Both LP 8000, turnNumber 2. Inputs: end the
 * player's turn; the AI attacks with its monsters. Expect: the first attack is negated (the Trap goes to the Graveyard), the AI's
 * Battle Phase ends and KURIBOH does not attack: the player stays at 8000 LP. */
const struct TimedDuelLayout sScreenshotLayout_PG18NegateAttack APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(BABY_DRAGON), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(NEGATE_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG18 WATAPON (--layout 132): SANGAN face-up in the player's monster row, DARK_HOLE in the player's hand, WATAPON on top of the
 * player's Deck. Boards otherwise empty, both LP 8000, turnNumber 2. Inputs: activate Dark Hole. Sangan is sent from the field, so
 * its search (optional, "Activate effect?" yes) adds WATAPON and locks the name for the turn. Expect: WATAPON in the player's hand,
 * and no prompt for WATAPON's own effect (the Sangan name lock refuses it, as the approved Sangan text says). */
const struct TimedDuelLayout sScreenshotLayout_PG18Watapon APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(SANGAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
  { WATAPON, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG18 FINAL COUNTDOWN (--layout 133): FINAL_COUNTDOWN in the player's hand, both boards empty, LP 8000, turnNumber 2. Inputs: A on
 * Final Countdown, Activate. Expect: LP 8000 -> 6000 (the cost), and the countdown slot (gEffectCountdownTurns) reads 20; each turn
 * start takes one off. */
const struct TimedDuelLayout sScreenshotLayout_PG18FinalCountdown APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(FINAL_COUNTDOWN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG18 INFERNO FIRE BLAST (--layout 134): RED_EYES_B_DRAGON (2400 ATK) face-up in the player's monster row (column 0), INFERNO_FIRE_BLAST
 * in the player's hand, both LP 8000, turnNumber 2. Inputs: A on Inferno, Activate, then the cursor on the Red-Eyes. Expect: the
 * opponent goes 8000 -> 5600 (the original ATK), and Red-Eyes cannot attack this turn. */
const struct TimedDuelLayout sScreenshotLayout_PG18Inferno APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(RED_EYES_B_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(INFERNO_FIRE_BLAST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG18 FINAL COUNTDOWN, LONG (--layout 135): as --layout 133, but the player has 30000 LP, so the 20 turns can run out without
 * the duel ending on LP. Both boards empty, turnNumber 2. Inputs: A on Final Countdown, Activate; then end turns. Expect: the
 * countdown slot reads 20 on activation and goes down by one each turn start; at the 20th turn start after activation (the
 * start of the 21st turn) the opponent loses the Duel. */
const struct TimedDuelLayout sScreenshotLayout_PG18FinalCountdownLong APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(FINAL_COUNTDOWN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  30000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG20 CardDestruction: both hands discarded (3 / 2), then each draws the same count.
 * Inputs: A on Card Destruction, Activate. Expect: player hand 3 -> 0 then 3 new, opponent hand 2 -> 0 then 2 new. */
const struct TimedDuelLayout sScreenshotLayout_PG20CardDestruction APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(CARD_DESTRUCTION), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(SALVAGE), TD_FACEUP(NEGATE_ATTACK), TD_EMPTY },
    { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG20 RoyalTribute: monsters leave both hands (Necrovalley face-up).
 * Inputs: A on Royal Tribute, Activate. Expect: Blue-Eyes and Red-Eyes leave their hands, Salvage and Dark Hole stay. */
const struct TimedDuelLayout sScreenshotLayout_PG20RoyalTribute APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(NECROVALLEY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ROYAL_TRIBUTE), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(RED_EYES_B_DRAGON), TD_FACEUP(SALVAGE), TD_FACEUP(DARK_HOLE), TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG20 RoyalTributeNone: refused, no Necrovalley on your side (the Field Spell is face-up when it is on the field).
 * Inputs: A on Royal Tribute, then A. Expect: no activation (forbidden sound), both hands unchanged. */
const struct TimedDuelLayout sScreenshotLayout_PG20RoyalTributeNone APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ROYAL_TRIBUTE), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(RED_EYES_B_DRAGON), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG20 RoyalTributeSet: refused, Necrovalley only Set (face-down) in your Spell & Trap row.
 * Inputs: A on Royal Tribute, then A. Expect: no activation (forbidden sound), both hands unchanged. */
const struct TimedDuelLayout sScreenshotLayout_PG20RoyalTributeSet APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(NECROVALLEY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ROYAL_TRIBUTE), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(RED_EYES_B_DRAGON), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG20 DustTornado: opponent Spell/Trap destroyed, then a Spell set from hand.
 * Inputs: A on the set Dust Tornado, Activate, pick the opponent Trap, then A on Salvage (or B to decline). Expect: the opponent Trap goes to its Graveyard, Salvage is Set face-down; a monster is not offered. */
const struct TimedDuelLayout sScreenshotLayout_PG20DustTornado APPEND_RODATA = {
  {
      { TD_SET(NEGATE_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(DUST_TORNADO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG20 Exchange: one card swapped each way.
 * Inputs: A on Exchange, Activate, then pick a card of the revealed opponent hand. Expect: the AI takes Blue-Eyes (its best monster), you take the card you picked. */
const struct TimedDuelLayout sScreenshotLayout_PG20Exchange APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(EXCHANGE), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(RED_EYES_B_DRAGON), TD_FACEUP(NEGATE_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG20 PainfulChoice: five Deck cards, one to hand, four to the Graveyard.
 * Inputs: A on Painful Choice, Activate, pick five Deck cards, the AI keeps one. Expect: hand +1, Graveyard +4, Deck -5. */
const struct TimedDuelLayout sScreenshotLayout_PG20PainfulChoice APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(PAINFUL_CHOICE), TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  2,
  CARD_NONE,
};

/* PG21 GracefulDice: two face-up monsters of yours (Dark Magician 2500 / 2100, Mystical Elf 800 / 2000) and Graceful Dice in hand.
 * Inputs: A on Graceful Dice, Activate. Expect: each monster +roll x 100 ATK and DEF (gEffectEotAtkDelta / gEffectEotDefDelta), gone after the turn boundary. */
const struct TimedDuelLayout sScreenshotLayout_PG21GracefulDice APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_ATK(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(GRACEFUL_DICE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG21 DiceJar: your face-down Dice Jar (Defense Position) and the AI's Dark Magician (Attack Position, 2500).
 * Inputs: end your turn; the AI attacks the Set Dice Jar, which flips (ON_FLIP). Expect: both roll (ties again); the loser takes the
 * winner's roll x 500, or 6000 when the winner rolled a 6; the Dark Magician then destroys the flipped Dice Jar (no battle damage). */
const struct TimedDuelLayout sScreenshotLayout_PG21DiceJar APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(DICE_JAR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG21 Ectoplasmer: Ectoplasmer in your hand, your Dark Magician (2500) and the AI's Kuriboh (300, Defense Position).
 * Inputs: activate Ectoplasmer on turn 1 (it is then face-up), end your turn: pick the Dark Magician for the tribute (you tribute it, the AI
 * takes 1250); the AI's End Phase: it tributes Kuriboh, you take 150. The layout starts without Ectoplasmer on the field, so the duel's first
 * turn boundary (which has no End Phase) does not fire it. */
const struct TimedDuelLayout sScreenshotLayout_PG21Ectoplasmer APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(ECTOPLASMER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG21 Sasuke Samurai #2: your Sasuke (200 / 300, Defense Position so the AI's summons cannot kill it) and Dark Magician (2500, the attacker),
 * and the AI's Mirror Force set in its Spell & Trap row. Turn 1 is your first turn (no attacks): end it, then on turn 2 pay Sasuke's
 * Effect (800), and attack the AI with the Dark Magician. Expect: Mirror Force does not activate; the AI takes 2500 (no monster to stop it).
 * gEffectTimedRuleLocks holds NO_SPELLS | NO_TRAPS until the turn boundary, then 0. */
const struct TimedDuelLayout sScreenshotLayout_PG21Sasuke APPEND_RODATA = {
  {
      { TD_SET(MIRROR_FORCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(SASUKE_SAMURAI_2), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG21 Andro Sphinx: your Andro Sphinx (3000 / 2500, Attack Position) and the AI's Dark Magician in Defense Position (2100 DEF).
 * Inputs: attack the Dark Magician. Expect: it is destroyed and the AI loses half its ATK (1250). */
const struct TimedDuelLayout sScreenshotLayout_PG21AndroDefense APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ANDRO_SPHINX), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG21 Andro Sphinx (attack): your Andro Sphinx (3000 / 2500) and the AI's Kuriboh (300 / 200) in Attack Position.
 * Inputs: attack the Kuriboh. Expect: it is destroyed and the AI takes no burn (LP unchanged apart from nothing). */
const struct TimedDuelLayout sScreenshotLayout_PG21AndroAttack APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ANDRO_SPHINX), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG23 D.D. Warrior: your D.D. Warrior (1200 / 1000, Attack Position) and the AI's Kuriboh (300 / 200, Attack Position).
 * Inputs: attack the Kuriboh. Expect: it is destroyed; after damage calculation both monsters are banished (the Graveyard's top
 * entry is banished too, so the Graveyard is empty). */
const struct TimedDuelLayout sScreenshotLayout_PG23DDWarrior APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(D_D_WARRIOR), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG23 Des Kangaroo: your Des Kangaroo (1500 / 1700, face-down in Defense Position) and the AI's Kuriboh (300 / 200, Attack Position).
 * Inputs: the AI's turn; the Kuriboh attacks the set Kangaroo. Expect: the Kangaroo's effect destroys the attacking Kuriboh (its ATK 300
 * is below the Kangaroo's DEF 1700); the Kangaroo stays. Attributes: SHADOW against DARK (no matrix advantage). */
const struct TimedDuelLayout sScreenshotLayout_PG23DesKangaroo APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(DES_KANGAROO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG23 Hyper Hammerhead: your Hyper Hammerhead (1500 / 1200, face-down in Defense Position) and the AI's Kuriboh (300 / 200, Attack
 * Position). Inputs: the AI's turn; the Kuriboh attacks the set Hammerhead. Expect: the Kuriboh survives (300 < 1200) and, at the end of
 * the Damage Step, returns to the AI's hand (the AI's hand gains one card; its row loses the Kuriboh). Attributes: EARTH against DARK. */
const struct TimedDuelLayout sScreenshotLayout_PG23HyperHammerhead APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(HYPER_HAMMERHEAD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG23 Harpie Lady #3: your Harpie Lady 3 (1300 / 1400, face-down in Defense Position) and the AI's Kuriboh (300 / 200, Attack
 * Position). Inputs: the AI's turn; the Kuriboh attacks the set Harpie. Expect: the Kuriboh survives (300 < 1400) and cannot attack during
 * the AI's next two turns (gEffectMonsterLocks: 2 after its first turn, 1 after the next, cleared after the one after that). Attributes: WIND
 * against DARK. */
const struct TimedDuelLayout sScreenshotLayout_PG23HarpieLady3 APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(HARPIE_LADY_3), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};


/* PG24 Stealth Bird: face-up Attack Position on your side (700 / 1700). Inputs: its IGNITION (Effect menu) turns it face-down in Defense. Next turn, Flip Summon it from the Monster menu: the opponent takes 1000. An attack flip deals nothing. */
const struct TimedDuelLayout sScreenshotLayout_PG24StealthBird APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(STEALTH_BIRD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Arsenal Bug alone: no other Insect on your side. Expect: 1000 ATK and 1000 DEF (printed 2000 / 2000). */
const struct TimedDuelLayout sScreenshotLayout_PG24ArsenalBugAlone APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ARSENAL_BUG), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Arsenal Bug with a Basic Insect (500 / 700) on your side. Expect: the printed 2000 / 2000 (no set). */
const struct TimedDuelLayout sScreenshotLayout_PG24ArsenalBugInsect APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ARSENAL_BUG), TD_ATK(BASIC_INSECT), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Berserk Gorilla in face-up Defense Position (2000 / 1000). Expect: destroyed by the next permanent scan. */
const struct TimedDuelLayout sScreenshotLayout_PG24BerserkDefense APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(BERSERK_GORILLA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Berserk Gorilla on the AI side in Attack Position, the player side empty. Inputs: end your turn. Expect: the AI attacks with the Gorilla (must attack) and deals 2000 to you. */
const struct TimedDuelLayout sScreenshotLayout_PG24BerserkAttacks APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BERSERK_GORILLA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Yata-Garasu in your hand. Inputs: Normal Summon it, then end your turn. Expect: it returns to your hand in the End Phase. */
const struct TimedDuelLayout sScreenshotLayout_PG24YataSummon APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(YATA_GARASU), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Yata-Garasu on your side, the AI side empty. Inputs: attack. Expect: 200 battle damage; the AI skips its next Draw Phase (peek its cardsDrawn). */
const struct TimedDuelLayout sScreenshotLayout_PG24YataBattle APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(YATA_GARASU), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Spirit of the Pot of Greed in face-up Attack Position, Pot of Greed in your hand. Inputs: activate Pot of Greed, answer Yes to the prompt. Expect: 3 cards drawn (2 + 1). */
const struct TimedDuelLayout sScreenshotLayout_PG24SpiritAttack APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SPIRIT_OF_THE_POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Spirit of the Pot of Greed in face-up Defense Position, Pot of Greed in your hand. Inputs: activate Pot of Greed. Expect: no prompt, 2 cards drawn. */
const struct TimedDuelLayout sScreenshotLayout_PG24SpiritDefense APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(SPIRIT_OF_THE_POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Stealth Bird Set: a face-down Stealth Bird in Defense Position (not changed this turn, so it can be Flip Summoned).
 * Inputs: Monster menu on it, then Flip. Expect: the opponent takes 1000 (8000 -> 7000). */
const struct TimedDuelLayout sScreenshotLayout_PG24StealthBirdSet APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(STEALTH_BIRD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Stealth Bird (face-down Defense) attacked by a Kuriboh (300 ATK) on the AI side. Inputs: end your turn; the AI attacks. Expect: the bird is flipped by the attack and takes no damage (LP stays 8000). */
const struct TimedDuelLayout sScreenshotLayout_PG24StealthBirdAttacked APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(STEALTH_BIRD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 probe: a Kuriboh (no rule) on the AI side, the player side empty (control for the Berserk Gorilla AI attack). */
const struct TimedDuelLayout sScreenshotLayout_PG24KuribohDirectProbe APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Berserk Gorilla (AI side, Attack Position) and your Kuriboh (300 / 200, Attack Position). Inputs: end your turn; the AI must attack with the Gorilla. Expect: the Gorilla attacks the Kuriboh, 1700 damage to you (LP 8000 -> 6300). */
const struct TimedDuelLayout sScreenshotLayout_PG24BerserkAttacksMonster APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BERSERK_GORILLA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Berserk Gorilla (AI, Attack Position, 2000 ATK) and your Blue-Eyes White Dragon in face-up Defense (DEF 2500). The AI would not attack this; the Gorilla must. Expect: the AI declares an attack (gMonstersDeclaredAttackThisTurn bit set), no LP change. */
const struct TimedDuelLayout sScreenshotLayout_PG24BerserkVsDefense APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BERSERK_GORILLA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 control: a Kuriboh (300 ATK, no rule) on the AI side and your Blue-Eyes White Dragon in face-up Defense. Expect: no attack declared. */
const struct TimedDuelLayout sScreenshotLayout_PG24KuribohVsDefense APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Berserk Gorilla on your side (Attack Position, can attack), the AI side empty. Inputs: B menu, Turn end. Expect: refused (forbidden sound), still your turn. */
const struct TimedDuelLayout sScreenshotLayout_PG24BerserkPlayerTurnEnd APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BERSERK_GORILLA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
};

/* PG24 Yata-Garasu (Attack Position) on your side, the AI side empty; the AI Deck top is Blue-Eyes (2 Tributes, so the AI cannot summon it). Inputs: end turn, pass the AI turn, attack. Peek gEffectSkipDrawCount right after the damage and the AI cardsDrawn around its Draw Phase. */
const struct TimedDuelLayout sScreenshotLayout_PG24YataAttackClean APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(YATA_GARASU), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE },
  { BLUE_EYES_WHITE_DRAGON },
};

/* PG24 AI Berserk Gorilla (2000 / 1000, EARTH, Attack Position) vs your Summoned Skull (2500 / 1200, FIEND, Attack Position). Expect: the AI must attack; the Gorilla attacks the Skull and is destroyed; LP unchanged. */
const struct TimedDuelLayout sScreenshotLayout_PG24MustAttackGorilla APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BERSERK_GORILLA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE },
  { BLUE_EYES_WHITE_DRAGON },
};

/* PG24 control: AI Boar Soldier (2000 / 500, EARTH, Attack Position, no rule) vs your Summoned Skull (2500 / 1200). Expect: the AI does not attack; the Boar stays on the field. */
const struct TimedDuelLayout sScreenshotLayout_PG24MustAttackControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BOAR_SOLDIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE },
  { BLUE_EYES_WHITE_DRAGON },
};

/* PG25 Magical Merchant (Set, our side) vs AI Kuriboh (300 ATK). The Deck top is Boar Soldier, Kuriboh, then Dark Hole. The AI attacks
 * the face-down Merchant on its turn: the battle turns it up (ON_FLIP), so Dark Hole goes to the hand and the two monsters to the GY. */
const struct TimedDuelLayout sScreenshotLayout_PG25MagicalMerchant APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(MAGICAL_MERCHANT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BOAR_SOLDIER, KURIBOH, DARK_HOLE },
  { KURIBOH, KURIBOH, KURIBOH },
};

/* PG25 Monster Gate: Monster Gate in hand, Boar Soldier (Level 4) on your side to Tribute. The Deck top is Divine Serpent Geh (cannot be
 * Normal Summoned), Blue-Eyes Ultimate Dragon (Fusion), Summoned Skull (Normal). Expect: Summoned Skull on the field; the other two in the GY. */
const struct TimedDuelLayout sScreenshotLayout_PG25MonsterGate APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BOAR_SOLDIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_ATK(MONSTER_GATE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { DIVINE_SERPENT_GEH, BLUE_EYES_ULTIMATE_DRAGON, SUMMONED_SKULL },
  { CARD_NONE },
};

/* PG25 Insect Imitation: Insect Imitation in hand, Giant Soldier of Stone (Level 3, not an Insect) on your side to Tribute. The Deck top is
 * Hunter Spider (Insect, Level 5), Soldier Ari (Insect, Level 3), Killer Needle (Insect, Level 4). Expect: Killer Needle on the field. */
const struct TimedDuelLayout sScreenshotLayout_PG25InsectImitation APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GIANT_SOLDIER_OF_STONE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_ATK(INSECT_IMITATION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { HUNTER_SPIDER, SOLDIER_ARI, KILLER_NEEDLE },
  { CARD_NONE },
};

/* PG25 Tribute Doll: Tribute Doll in hand, Boar Soldier (Level 4) on your side to Tribute, Dark Magician (Level 7, Normal) in hand. Expect:
 * Dark Magician on the field, bound CANNOT_ATTACK until the End Phase. */
const struct TimedDuelLayout sScreenshotLayout_PG25TributeDoll APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BOAR_SOLDIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_ATK(TRIBUTE_DOLL), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG25 Jowls of Dark Demise (Set, our side) vs AI Boar Soldier and AI Kuriboh, both in Defense. The AI turn flips the Set Jowls (the
 * Jowls effect runs: the pick takes the AI Kuriboh, which returns at the End Phase of that turn). A direct attack by the taken monster
 * needs a turn of its own, which this layout does not reach (the AI attacks the Jowls on its turn). */
const struct TimedDuelLayout sScreenshotLayout_PG25JowlsFlip APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(BOAR_SOLDIER), TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(JOWLS_OF_DARK_DEMISE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG25 Jowls direct attack on the player's turn (layout 177). Your Set Jowls (face-down Defense) and a Set Negate Attack. The AI has Boar
 * Soldier (2000) and Kuriboh (300), both face-up Attack Position, an empty hand, and Blue-Eyes Ultimate Dragon (Fusion) on top of its Deck,
 * which it cannot Summon. Turn 1: pass. Turn 2: the AI attacks the Set Jowls, Negate Attack negates it. Turn 3: Flip Summon Jowls, take Boar
 * Soldier, and attack the AI directly with it while the AI still has Kuriboh. */
const struct TimedDuelLayout sScreenshotLayout_PG25JowlsDirect APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BOAR_SOLDIER), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(JOWLS_OF_DARK_DEMISE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(NEGATE_ATTACK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG25 Jowls direct attack on the player's turn (layout 178, Ojama Trio variant). Your Set Jowls (face-down Defense). The AI has Boar Soldier
 * (2000) and Ojama Trio (0 ATK), face-up Attack Position, an empty hand, and Blue-Eyes Ultimate Dragon (Fusion) on top of its Deck. Turn 3:
 * Flip Summon Jowls, take Boar Soldier, and attack directly while the AI still has Ojama Trio. */
const struct TimedDuelLayout sScreenshotLayout_PG25JowlsDirectSwords APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BOAR_SOLDIER), TD_ATK(OJAMA_TRIO), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(JOWLS_OF_DARK_DEMISE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG26 layouts (179-181). Each is a timer-mode duel (turnNumber 0), so the player's Main Phase comes first. */

/* PG26 Card of Sanctity (layout 179). Your Set Card of Sanctity; two own monsters on the field; two other cards in hand (Dark Magician,
 * Monster Reborn). Your Deck's top three: Blue-Eyes White Dragon, Kuriboh, Boar Soldier. Expect: the two monsters and the two hand
 * cards banished, then two cards drawn (Blue-Eyes, Kuriboh), hand size 2. */
const struct TimedDuelLayout sScreenshotLayout_PG26CardOfSanctity APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_ATK(BOAR_SOLDIER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(CARD_OF_SANCTITY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_ATK(DARK_MAGICIAN), TD_ATK(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG26 Monster Recovery (layout 180). Your Set Monster Recovery; Kuriboh face-up on your field; three other cards in hand (Dark Magician,
 * Boar Soldier, Monster Reborn). Your Deck's top four: Blue-Eyes White Dragon, Kuriboh, Boar Soldier, Monster Reborn. Expect: Kuriboh and
 * the three hand cards shuffled into the Deck (Deck +4), then three cards drawn, the hand size 3, Kuriboh gone from the field. */
const struct TimedDuelLayout sScreenshotLayout_PG26MonsterRecovery APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MONSTER_RECOVERY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_ATK(DARK_MAGICIAN), TD_ATK(BOAR_SOLDIER), TD_ATK(MONSTER_REBORN), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG26 Mystik Wok (layout 181). Your Dark Magician (ATK 2500, DEF 2100) on the field and a Set-up Mystik Wok in hand. Expect: the
 * tribute, then the player's ATK / DEF prompt; DEF gives 8000 + 2100 = 10100 LP (ATK would give 10500). */
const struct TimedDuelLayout sScreenshotLayout_PG26MystikWok APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_ATK(MYSTIK_WOK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG28 Drop Off (layout 182). Your Set Drop Off (board row 3, col 0). The AI's Deck top is Blue-Eyes White Dragon. Expect: on the AI's Draw Phase normal draw, Blue-Eyes is discarded to the AI's Graveyard and the trap leaves your backrow. */
const struct TimedDuelLayout sScreenshotLayout_PG28DropOff APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(DROP_OFF), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_ATK(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
};

/* PG28 Drop Off control (layout 183). The same board and AI Deck top as layout 182, without the Set Drop Off. Expect: the AI keeps Blue-Eyes White Dragon (hand or field), nothing in its Graveyard from the draw. */
const struct TimedDuelLayout sScreenshotLayout_PG28DropOffControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_ATK(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
};

/* PG28 Reasoning, you activate (layout 184). Your hand: Reasoning. Your Deck's top: Monster Reborn, Dark Magician (Level 7), Kuriboh. The AI declares a Level at random (the RNG; see the test). Expect: Dark Magician Special Summoned (unless the AI declared 7), Monster Reborn and the rest to the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_PG28Reasoning APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_ATK(REASONING), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { MONSTER_REBORN, DARK_MAGICIAN, KURIBOH },
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
};

/* PG28 Reasoning, AI activates (layout 185). The AI's hand: Reasoning. The AI's Deck top: Monster Reborn, Boar Soldier (Level 4), Kuriboh. You declare the Level: the picker starts at 4; A confirms. Expect: with 4 declared, Boar Soldier matches, so Monster Reborn, Boar Soldier go to the Graveyard (Kuriboh stays in the Deck). The AI may or may not activate Reasoning on its turn (see the test). */
const struct TimedDuelLayout sScreenshotLayout_PG28ReasoningAiActs APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(REASONING), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
  { MONSTER_REBORN, BOAR_SOLDIER, KURIBOH },
};

/* PG28 Reasoning, AI activates, mismatch (layout 186). As 185, but the AI's Deck top is Monster Reborn, Dark Magician (Level 7), Kuriboh. With 4 declared, Dark Magician does not match: it is Special Summoned to the AI's field; Monster Reborn goes to the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_PG28ReasoningAiActsDM APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(REASONING), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
  { MONSTER_REBORN, DARK_MAGICIAN, KURIBOH },
};

/* PG28 Vampire Baby (layouts 187 and 188). The player's Vampire Baby (187) or Boar Soldier (188, the control: no effect) is face-up on
 * its monster row; the AI's Kuriboh is face-up on its row. The player attacks Kuriboh on its second turn (layout-placed monsters
 * cannot attack on turn 1). The Baby destroys Kuriboh by battle, and the Battle Phase end (Turn end) offers the summon. */
/* PG28 Vampire Baby (layout 187). */
const struct TimedDuelLayout sScreenshotLayout_PG28VampireBaby APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(VAMPIRE_BABY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
};

/* PG28 Vampire Baby control: Boar Soldier attacks, no effect (layout 188). */
const struct TimedDuelLayout sScreenshotLayout_PG28VampireBabyControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BOAR_SOLDIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_WHITE_DRAGON, KURIBOH, BOAR_SOLDIER },
};

/* PG29 Magical Dimension, you activate (layout 189). Your field: Dark Magician (Spellcaster) and Kuriboh; your hand: Magical Dimension, Dark Magician Girl. The AI has Blue-Eyes White Dragon. Expect: Kuriboh tributed, Dark Magician Girl Special Summoned, then the prompt destroys Blue-Eyes. */
const struct TimedDuelLayout sScreenshotLayout_PG29MagicalDimension APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MAGICAL_DIMENSION), TD_FACEUP(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG29 Magical Dimension, the decline path (layout 190). Same board as 189. Expect: Kuriboh tributed and Dark Magician Girl Special Summoned; the 'Destroy 1 monster?' prompt answered No, so Blue-Eyes stays. */
const struct TimedDuelLayout sScreenshotLayout_PG29MagicalDimensionDecline APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MAGICAL_DIMENSION), TD_FACEUP(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG29 An Owl of Luck (layout 191). Your Set Owl (Defense) is attacked by the AI's Blue-Eyes on the AI's turn: the flip picks a Field Spell from your Deck (the menu) and places it on top. Deck top: Monster Reborn, Dragon Ravine, Seal of Orichalcos. */
const struct TimedDuelLayout sScreenshotLayout_PG29AnOwl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(AN_OWL_OF_LUCK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { MONSTER_REBORN, DRAGON_RAVINE, SEAL_OF_ORICHALCOS },
  { CARD_NONE },
};

/* PG29 An Owl of Luck with Necrovalley face-up on your side (layout 192). Same flip; the prompt Add to hand instead? (Yes) puts the chosen Field Spell in your hand. */
const struct TimedDuelLayout sScreenshotLayout_PG29AnOwlNecro APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(AN_OWL_OF_LUCK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(NECROVALLEY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { MONSTER_REBORN, DRAGON_RAVINE, SEAL_OF_ORICHALCOS },
  { CARD_NONE },
};

/* PG29 A Cat of Ill Omen (layout 193). Your Set Cat (Defense) is attacked by the AI's Blue-Eyes on the AI's turn: the flip picks a Trap from your Deck (the menu) and places it on top. Deck top: Monster Reborn, Mirror Force, Tornado Wall. */
const struct TimedDuelLayout sScreenshotLayout_PG29ACat APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(A_CAT_OF_ILL_OMEN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { MONSTER_REBORN, MIRROR_FORCE, TORNADO_WALL },
  { CARD_NONE },
};

/* PG29 A Cat of Ill Omen with Necrovalley face-up on your side (layout 194). The prompt Add to hand instead? (Yes) puts the chosen Trap in your hand. */
const struct TimedDuelLayout sScreenshotLayout_PG29ACatNecro APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(A_CAT_OF_ILL_OMEN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(NECROVALLEY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { MONSTER_REBORN, MIRROR_FORCE, TORNADO_WALL },
  { CARD_NONE },
};

/* PG29 Weapon Change (layout 195). Your face-up Weapon Change; your Gaia the Fierce Knight (Warrior) and Cyber Dragon (Machine); the AI's Blue-Eyes. Your Standby: the prompt Yes, pay 700 LP, pick Gaia: ATK and DEF switched until the end of the AI's next turn. */
const struct TimedDuelLayout sScreenshotLayout_PG29WeaponChange APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GAIA_THE_FIERCE_KNIGHT), TD_ATK(CYBER_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(WEAPON_CHANGE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG29 Weapon Change, the decline path (layout 196). Same board as 195; the Standby prompt is answered No: no LP paid, no swap. */
const struct TimedDuelLayout sScreenshotLayout_PG29WeaponChangeDecline APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GAIA_THE_FIERCE_KNIGHT), TD_ATK(CYBER_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(WEAPON_CHANGE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG29 Weapon Change, the AI's card (layout 197). The AI's face-up Weapon Change (its backrow); the AI's Gaia (Warrior) and Cyber Dragon (Machine) on its row. At the AI's Standby the AI pays 700 and swaps the first Warrior or Machine by fixed column (Cyber Dragon). Until your opponent's End Phase. */
const struct TimedDuelLayout sScreenshotLayout_PG29WeaponChangeAi APPEND_RODATA = {
  {
      { TD_FACEUP(WEAPON_CHANGE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GAIA_THE_FIERCE_KNIGHT), TD_EMPTY, TD_ATK(CYBER_DRAGON), TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Tornado Wall (layout 198). FIELD_UMI. Your Set Tornado Wall; the AI's Blue-Eyes (ATK 3000) face-up on its row. Turn 1 is yours: End Turn. The AI's turn starts: the Wall activates (Umi on the field); its Blue-Eyes attacks you directly. Expect: no LP loss. */
const struct TimedDuelLayout sScreenshotLayout_PG30TornadoWall APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(TORNADO_WALL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_UMI,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Tornado Wall control (layout 199). Same board as 198 with no Wall. Expect: the AI's Blue-Eyes attack takes 3000 from your 8000 LP. */
const struct TimedDuelLayout sScreenshotLayout_PG30TornadoWallControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_UMI,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Tornado Wall, Umi leaves the field (layout 200). FIELD_UMI; a face-up Tornado Wall in your backrow; the AI's Blue-Eyes on its row.
 * Your hand: Forest (a Field Spell that sets the field to Forest and goes to the Graveyard). Umi leaves the field when the field
 * changes (gDuel.field is not reset by the Umi card leaving: legacy FieldHasUmi reads the field). Expect: the Wall is destroyed. */
const struct TimedDuelLayout sScreenshotLayout_PG30TornadoWallUmiLeaves APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(TORNADO_WALL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(FOREST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_UMI,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Morale Boost (layout 201). Your face-up Morale Boost; your Elemental HERO Bubbleman (ATK, row 2). Your hand: Bubble Blaster (Equip Spell) and Mystical Space Typhoon. Equip Bubble Blaster to Bubbleman: +1000 LP (9000). Then MST on Bubble Blaster: the Equip leaves, -1000 LP (8000). */
const struct TimedDuelLayout sScreenshotLayout_PG30MoraleBoost APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_BUBBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(BUBBLE_BLASTER), TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Coffin Seller, the AI's monster (layout 202). Your Set Coffin Seller; your Blue-Eyes (row 2); the AI's Set Defense Kuriboh. Turn 1 is yours: End Turn. On your next turn, Blue-Eyes attacks the Kuriboh: it is destroyed (no battle damage) and goes to the AI's Graveyard: Coffin Seller inflicts 300 to the AI. Expect AI LP 7700. Coffin Seller is DEFERRED: this layout now runs the legacy trap (trap_effects/coffin_seller.c), not the PG30 row. */
const struct TimedDuelLayout sScreenshotLayout_PG30CoffinSellerAiMonster APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(COFFIN_SELLER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Coffin Seller, your monster (layout 203). Your Set Coffin Seller; your Set Defense Gaia the Fierce Knight (DEF 2100, row 2); the AI's Blue-Eyes (3000). The AI's turn: the Blue-Eyes attacks your Set Gaia: Gaia goes to YOUR Graveyard, no battle damage. Expect: LP 8000 / 8000, no Coffin Seller damage. Coffin Seller is DEFERRED: this layout now runs the legacy trap (trap_effects/coffin_seller.c), not the PG30 row. */
const struct TimedDuelLayout sScreenshotLayout_PG30CoffinSellerOwnMonster APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(GAIA_THE_FIERCE_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(COFFIN_SELLER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Charm of Shabti (layout 204). Your hand: Charm of Shabti. Your face-up Gravekeeper's Vassal (row 2); the AI's Blue-Eyes (ATK 3000, row 1). Discard the Charm in your Main Phase: until the End Phase your Gravekeeper's monsters cannot be destroyed by battle. */
const struct TimedDuelLayout sScreenshotLayout_PG30CharmOfShabti APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GRAVEKEEPERS_VASSAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(CHARM_OF_SHABTI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Tornado Wall, no Umi anywhere (layout 205). FIELD_NONE; your face-up Wall in the backrow; the Wall's PERMANENT destroy row must fire at the first scan (Umi is off the field). */
const struct TimedDuelLayout sScreenshotLayout_PG30TornadoWallNoUmi APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(TORNADO_WALL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Morale Boost, Set equip (layout 206). Your face-up Morale Boost and your Set Bubble Blaster (backrow); your Bubbleman (row 2). Activate the Set Bubble Blaster on the backrow: equip Bubbleman, +1000 LP (9000). */
const struct TimedDuelLayout sScreenshotLayout_PG30MoraleBoostSet APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_BUBBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORALE_BOOST), TD_SET(BUBBLE_BLASTER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Morale Boost, Gladius check (layout 207). Your face-up Morale Boost and Set Battle Gladius (backrow); your Gladiator Beast Andal (row 2). Used to check that an Equip Spell is reachable (the Gladius pilot). */
const struct TimedDuelLayout sScreenshotLayout_PG30MoraleBoostGladius APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_ANDAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORALE_BOOST), TD_SET(GLADIATOR_BEASTS_BATTLE_GLADIUS), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 equip check without Morale Boost (layout 208): your Bubbleman (row 2) and a Set Bubble Blaster (backrow). Checks that the Equip Spell's activation reaches its target picker. */
const struct TimedDuelLayout sScreenshotLayout_PG30EquipOnly APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_BUBBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_SET(BUBBLE_BLASTER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Morale Boost, the AI's equip (layout 209). The AI's face-up Morale Boost (its backrow) and its Bubbleman (its row); the AI holds Bubble Blaster. Your turn: End Turn. On the AI's turn it equips Bubble Blaster: the AI's controller gains 1000 (9000). */
const struct TimedDuelLayout sScreenshotLayout_PG30MoraleBoostAi APPEND_RODATA = {
  {
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_BUBBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(BUBBLE_BLASTER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Morale Boost, Battle Gladius from hand (layout 210). Your face-up Morale Boost (backrow); your Gladiator Beast Andal (ATK, row 2); Battle Gladius set in your hand (the screenshot-harness layout 38 set-up). Activating it and picking Andal: +1000 LP (9000). */
const struct TimedDuelLayout sScreenshotLayout_PG30MoraleBoostGladiusHand APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_ANDAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(GLADIATOR_BEASTS_BATTLE_GLADIUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Morale Boost, the Equip leaves (layout 211). As layout 210, plus Dark Hole in your hand (hand: Dark Hole, Gladius). Gladius equips Andal (+1000, 9000); then Dark Hole destroys Andal: the equip ends and the Gladius leaves the field (-1000, 8000). */
const struct TimedDuelLayout sScreenshotLayout_PG30MoraleBoostGladiusLeave APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_ANDAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(GLADIATOR_BEASTS_BATTLE_GLADIUS), TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Morale Boost, the equipped monster dies (layout 212). As layout 210: Battle Gladius from hand equips your Andal (+1000). Your turn ends; the AI's Blue-Eyes (ATK 3000, its row) attacks Andal (2400 with the Gladius) and destroys it: the Equip ends and the Gladius leaves (-1000). Battle damage to you is 600. */
const struct TimedDuelLayout sScreenshotLayout_PG30MoraleBoostGladiusKill APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_ANDAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(GLADIATOR_BEASTS_BATTLE_GLADIUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Coffin Seller control (layout 213): the board of layout 203 with no Coffin Seller. The AI's turn only. Used to check whether the AI's Blue-Eyes dies by itself on the AI's turn. Coffin Seller is DEFERRED: this layout now runs the legacy trap (trap_effects/coffin_seller.c), not the PG30 row. */
const struct TimedDuelLayout sScreenshotLayout_PG30CoffinSellerControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(GAIA_THE_FIERCE_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG30 Charm of Shabti, the AI's hand (layout 215). The AI holds Charm of Shabti and has a Gravekeeper's Vassal (its row 1). Legacy: the AI never used the card. Expect: the Charm stays in the AI's hand through its turn (no grant for the AI). */
const struct TimedDuelLayout sScreenshotLayout_PG30CharmAiHand APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GRAVEKEEPERS_VASSAL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(CHARM_OF_SHABTI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG31 Jar Robber (layout 215). Your Set Jar Robber (row 3). The AI's hand: Pot of Greed; its Deck top is Blue-Eyes Ultimate Dragon (no summon). Your Deck top is Blue-Eyes White Dragon. Turn 1 is yours: End Turn. The AI's turn: its Pot of Greed is negated by the Robber, the Robber goes to your Graveyard and you draw Blue-Eyes White Dragon. Expect: your hand 1 card; the AI draws only its Blue-Eyes Ultimate Dragon (hand 1) and its Pot is in its Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_PG31JarRobber APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(JAR_ROBBER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG31 Jar Robber control (layout 216). The same board with no Jar Robber. The AI's Pot of Greed resolves: the AI draws 2 (its Blue-Eyes Ultimate Dragon first). Expect: your hand stays empty. */
const struct TimedDuelLayout sScreenshotLayout_PG31JarRobberControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG31 Seven Tools of the Bandit (layout 217). The AI's Set Seven Tools (row 0). Your Set Dust Tornado (row 3) targets the AI's only Spell/Trap, the Seven Tools. Your turn 1: A on Dust Tornado (manual Trap). The Seven Tools pays 1000 LP and negates the activation; the Dust Tornado goes to your Graveyard and the Seven Tools to the AI's Graveyard. Expect: AI LP 7000, your LP 8000, the AI's backrow empty. */
const struct TimedDuelLayout sScreenshotLayout_PG31SevenTools APPEND_RODATA = {
  {
      { TD_SET(SEVEN_TOOLS_OF_THE_BANDIT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(DUST_TORNADO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG31 Seven Tools control (layout 218). The AI's Set Solemn Judgment (row 0) instead of Seven Tools. Your Set Dust Tornado targets it: the Dust Tornado resolves, Solemn Judgment goes to the AI's Graveyard. Expect: AI LP 8000 (no payment). */
const struct TimedDuelLayout sScreenshotLayout_PG31SevenToolsControl APPEND_RODATA = {
  {
      { TD_SET(SOLEMN_JUDGMENT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(DUST_TORNADO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG31 Exchange of the Spirit (layout 219). Both Graveyards hold 15 cards (yours: Blue-Eyes White Dragon x15, the AI's: Dark Magician x15). Your Set Exchange of the Spirit x2 (row 3). Your turn 1: A on the first copy: you pay 1000 (LP 7000); each Graveyard becomes the Deck (15 cards each). Then A on the second copy: refused (once per Duel). */
const struct TimedDuelLayout sScreenshotLayout_PG31Exchange APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(EXCHANGE_OF_THE_SPIRIT), TD_SET(EXCHANGE_OF_THE_SPIRIT), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG31 Exchange of the Spirit control (layout 220). Your Graveyard holds 14 cards (the AI's 15). Your Set Exchange of the Spirit (row 3). A on it: refused. Expect: LP 8000, both Decks and Graveyards unchanged. */
const struct TimedDuelLayout sScreenshotLayout_PG31ExchangeLowGy APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(EXCHANGE_OF_THE_SPIRIT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG31 Wave-Motion Cannon (layout 221). Your Set Wave-Motion Cannon (row 3). The AI's hand and Deck top are empty of summons (Blue-Eyes Ultimate Dragon). Your turn 1: A on the Cannon (placed, charged). End Turn; the AI's turn; your Standby (1); End; the AI's turn; your Standby (2). In your Main Phase A on the Cannon again: it is sent to your Graveyard and 2000 goes to the AI. Expect: AI LP 6000 after the fire. */
const struct TimedDuelLayout sScreenshotLayout_PG31WaveMotionCannon APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(WAVE_MOTION_CANNON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG31 Wave-Motion Cannon control (layout 222). The same board as 221. Your turn 1: A on the Cannon (placed), then A again in the same Main Phase: no Standby has passed, so 0 damage; the Cannon is sent to your Graveyard. Expect: AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG31WaveMotionCannonNoStandby APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(WAVE_MOTION_CANNON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG31 Wave-Motion Cannon, the AI's (layout 223). The AI's Set Cannon (row 0). Your turn 1: End Turn. The AI's turns: it places the Cannon (charged), then its own Standbys count it; the AI decides when to fire it. The AI's Deck top is Blue-Eyes Ultimate Dragon x3 (no summon). */
const struct TimedDuelLayout sScreenshotLayout_PG31WaveMotionCannonAi APPEND_RODATA = {
  {
      { TD_SET(WAVE_MOTION_CANNON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG31 Wave-Motion Cannon, placed from the hand face-up but not activated (layout 224). Your face-up Cannon (row 3, not charged). Your
 * Standby Phases do not count it (its counter stays 0, as the legacy). Then A on it places it (charged); the next Standby counts 1. */
const struct TimedDuelLayout sScreenshotLayout_PG31WaveMotionCannonUncharged APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(WAVE_MOTION_CANNON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG31 Seven Tools, the player's (layout 225). Your Set Seven Tools (row 3). The AI's Set Dust Tornado (row 0); its only target is your
 * Seven Tools. The AI's Deck top is Blue-Eyes Ultimate Dragon x3 (no summon). Expect: the AI activates Dust Tornado through the
 * ActivateSpellEffect path; your Seven Tools pays 1000 LP and negates it; the Dust Tornado goes to the AI Graveyard, its effect (destroy
 * your Seven Tools) does not resolve, and your Seven Tools goes to your Graveyard. Your LP 7000, the AI's 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG31SevenToolsPlayer APPEND_RODATA = {
  {
      { TD_SET(DUST_TORNADO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(SEVEN_TOOLS_OF_THE_BANDIT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Coffin Seller control for layout 202 (layout 226). The board of layout 202 with NO Coffin Seller: your Blue-Eyes (row 2) attacks the AI's Set Defense Kuriboh (row 1). Same script as 202. Used to find the source of the 300 that layout 202 showed. */
const struct TimedDuelLayout sScreenshotLayout_PG32CoffinAiMonsterControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG32 Coffin Seller quiet control (layout 227). Layout 226's board (no Coffin Seller); the AI's Deck top is Blue-Eyes Ultimate Dragon (unsummonable) and its hand is empty, so the AI's turn is quiet. Expect: no LP change on the AI's turn. */
const struct TimedDuelLayout sScreenshotLayout_PG32CoffinAiMonsterQuietControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Coffin Seller, the AI's monster, quiet (layout 228). Your Set Coffin Seller (row 3) over layout 226's board; the AI's Deck top is Blue-Eyes Ultimate Dragon and its hand is empty. Expect: the AI's Kuriboh is the only AI monster change, see the script. */
const struct TimedDuelLayout sScreenshotLayout_PG32CoffinAiMonsterQuiet APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(COFFIN_SELLER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Coffin Seller control with Dark Hole (layout 229). Your Blue-Eyes (row 2) and the AI's Set Defense Kuriboh (row 1); your Set Dark Hole (row 3, col 1). No Coffin Seller. Turn 1 is yours: Dark Hole destroys both monsters. Expect: AI LP 8000, your LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG32CoffinDarkHoleControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Coffin Seller with Dark Hole (layout 230). As layout 229 with the Coffin Seller added (row 3, col 0). Turn 1: Dark Hole destroys the AI's Kuriboh (to the AI's Graveyard: the AI loses 300) and your Blue-Eyes (to your Graveyard: no change). Expect: AI LP 7700, your LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG32CoffinDarkHole APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(COFFIN_SELLER), TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Coffin Seller quiet control, both Deck tops set (layout 231). As layout 227, plus your Deck top is Blue-Eyes Ultimate Dragon. Used to check a turn-2 loss of your Blue-Eyes. */
const struct TimedDuelLayout sScreenshotLayout_PG32CoffinAiMonsterQuietPlayerTop APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Blue-Eyes alone (layout 232). Your Blue-Eyes (row 2) and nothing else; the AI's Deck top is Blue-Eyes Ultimate Dragon, its hand empty. Used to check a turn-2 loss of your Blue-Eyes. */
const struct TimedDuelLayout sScreenshotLayout_PG32BlueEyesAloneQuiet APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Coffin Seller, the AI's face-up Kuriboh (layout 233). Your Blue-Eyes (row 2), the AI's face-up Kuriboh (row 1, ATK 300), your Set Coffin Seller (row 3); the AI's Deck top is Blue-Eyes Ultimate Dragon, hand empty. Used to find out whether your Blue-Eyes survives the AI's turn. */
const struct TimedDuelLayout sScreenshotLayout_PG32CoffinAiKuribohFaceUp APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(COFFIN_SELLER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Mask of Dispel control (layout 234). The AI's face-up Morale Boost (row 0, col 0) and your hand: Mystical Space Typhoon; no Mask. The AI's Deck top is Blue-Eyes Ultimate Dragon, its hand empty. Expect: AI LP 8000 at every Standby. */
const struct TimedDuelLayout sScreenshotLayout_PG32MaskControl APPEND_RODATA = {
  {
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Mask of Dispel (layout 235). The AI's face-up Morale Boost (row 0, col 0, a Continuous Spell); your Set Mask of Dispel (row 3, col 0); your hand: Mystical Space Typhoon. Turn 1: the Mask picks the AI's Morale Boost. The AI loses 500 at each of your Standby Phases (LP 7500, then 7000). MST on the Morale Boost destroys it and the Mask goes too. The AI's Deck top is Blue-Eyes Ultimate Dragon, its hand empty. */
const struct TimedDuelLayout sScreenshotLayout_PG32Mask APPEND_RODATA = {
  {
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MASK_OF_DISPEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Mask of Dispel with the AI's face-up Toll (layout 236). Stall check: the AI's face-up Morale Boost is re-activated by the AI on its turn (no end). Your Set Mask (row 3, col 0); your Set Mystical Space Typhoon (row 3, col 1); the AI's Toll (row 0, col 0). */
const struct TimedDuelLayout sScreenshotLayout_PG32MaskTollTest APPEND_RODATA = {
  {
      { TD_FACEUP(TOLL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MASK_OF_DISPEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Mask of Dispel test with the AI's face-up CHAIN_ENERGY (a continuous Spell). Same board as layout 235. */
const struct TimedDuelLayout sScreenshotLayout_PG32MaskChainEnergy APPEND_RODATA = {
  {
      { TD_FACEUP(CHAIN_ENERGY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MASK_OF_DISPEL), TD_SET(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Mask of Dispel test with the AI's face-up BURNING_LAND (a continuous Spell). Same board as layout 235. */
const struct TimedDuelLayout sScreenshotLayout_PG32MaskBurningLand APPEND_RODATA = {
  {
      { TD_FACEUP(BURNING_LAND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MASK_OF_DISPEL), TD_SET(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Mask of Dispel test, the AI holds a Trap (layout 239). The AI's face-up Morale Boost (row 0, col 0), your Set Mask (row 3, col 0) and Mystical Space Typhoon (row 3, col 1); the AI's hand: Mirror Force (so its turn ends after it sets the Trap). */
const struct TimedDuelLayout sScreenshotLayout_PG32MaskMoraleAiTrap APPEND_RODATA = {
  {
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MASK_OF_DISPEL), TD_SET(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(MIRROR_FORCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG32 Mask of Dispel, your Morale Boost target, control (layout 240). Your face-up Morale Boost (row 3, col 2) and Set Mystical Space Typhoon (row 3, col 1); no Mask. Expect: your LP 8000 at every Standby. */
const struct TimedDuelLayout sScreenshotLayout_PG32MaskOwnTargetControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_SET(MYSTICAL_SPACE_TYPHOON), TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Mask of Dispel, your Morale Boost target (layout 241). Your Set Mask (row 3, col 0), Set Mystical Space Typhoon (row 3, col 1) and your face-up Morale Boost (row 3, col 2). Turn 1: the Mask marks the Morale Boost. You lose 500 at each of your Standbys (LP 7500, 7000). MST on the Morale Boost destroys it and the Mask goes too. */
const struct TimedDuelLayout sScreenshotLayout_PG32MaskOwnTarget APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MASK_OF_DISPEL), TD_SET(MYSTICAL_SPACE_TYPHOON), TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Kaiser Colosseum control (layout 242). Your Blue-Eyes (row 2) and the AI's Set Defense Kuriboh (row 1); the AI's hand: Kuriboh; no Colosseum. Expect: the AI summons its Kuriboh (2 monsters) on its turn. */
const struct TimedDuelLayout sScreenshotLayout_PG32KaiserControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Kaiser Colosseum (layout 243). Your Blue-Eyes (row 2, your 1 monster) and your face-up Kaiser Colosseum (row 3, col 0); the AI's Set Defense Kuriboh (row 1); the AI's hand: Kuriboh. The AI may not place a second monster (2 > your 1). Expect: the AI keeps 1 monster over its turns. */
const struct TimedDuelLayout sScreenshotLayout_PG32Kaiser APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KAISER_COLOSSEUM), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Kaiser Colosseum control with your Set Gaia (layout 244). Your Set Defense Gaia (row 2, 1 monster); the AI's Set Defense Kuriboh; the AI's hand: Kuriboh; no Colosseum. Expect: the AI summons a second monster. */
const struct TimedDuelLayout sScreenshotLayout_PG32KaiserGaiaControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(GAIA_THE_FIERCE_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Kaiser Colosseum with your Set Gaia (layout 245). Your Set Defense Gaia (row 2) and your face-up Kaiser Colosseum (row 3); the AI's Set Kuriboh; the AI's hand: Kuriboh. Expect: the AI keeps 1 monster. */
const struct TimedDuelLayout sScreenshotLayout_PG32KaiserGaia APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(GAIA_THE_FIERCE_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KAISER_COLOSSEUM), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Ground Collapse control (layout 246). The same board with no Ground Collapse: the AI's hand is Kuriboh x2. Expect: the AI's first summon goes to its column 0 (the first empty zone). */
const struct TimedDuelLayout sScreenshotLayout_PG32GroundCollapseControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Ground Collapse (layout 247). Your Set Ground Collapse (row 3, col 0). Turn 1: A on it, then pick two empty Main Monster Zones: the AI's column 0 (row 1) and your column 0 (row 2). The AI's hand: Kuriboh x2. Expect: the two cells stay empty; the AI summons into column 1, never column 0. */
const struct TimedDuelLayout sScreenshotLayout_PG32GroundCollapse APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(GROUND_COLLAPSE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 AI face-up Morale Boost alone (layout 248). The AI's face-up Morale Boost (row 0, col 0); nothing else. The AI's turn must end (the AI must not re-offer it). */
const struct TimedDuelLayout sScreenshotLayout_PG32AiMorale APPEND_RODATA = {
  {
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};


/* PG32 AI face-up Kaiser Colosseum (layout 249). The AI's face-up Kaiser Colosseum (row 0, col 0); nothing else. The AI's turn must end. */
const struct TimedDuelLayout sScreenshotLayout_PG32AiKaiser APPEND_RODATA = {
  {
      { TD_FACEUP(KAISER_COLOSSEUM), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};


/* PG32 AI face-up Ground Collapse (layout 250). The AI's face-up Ground Collapse (row 0, col 0); nothing else. The AI's turn must end. */
const struct TimedDuelLayout sScreenshotLayout_PG32AiGroundCollapse APPEND_RODATA = {
  {
      { TD_FACEUP(GROUND_COLLAPSE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};


/* PG32 AI face-up Mask of Dispel (layout 251). The AI's face-up Mask of Dispel (row 0, col 0) and your face-up Morale Boost (row 3, col 0). The AI's turn must end. */
const struct TimedDuelLayout sScreenshotLayout_PG32AiMask APPEND_RODATA = {
  {
      { TD_FACEUP(MASK_OF_DISPEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG32 Executor Makyura plays Coffin Seller (layout 252). Your face-up Executor Makyura (row 2, col 0); your Set Coffin Seller (row 3, col 0), Set Dark Hole (row 3, col 1) and a second Set Dark Hole (row 3, col 2); the AI's hand: Kuriboh (its turn 1 summons it). Turn 1: Dark Hole destroys Makyura (armed), then A on the Coffin plays it face-up. Turn 2: the second Dark Hole destroys the AI's Kuriboh: the AI takes 300. */
const struct TimedDuelLayout sScreenshotLayout_PG32MakyuraCoffin APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(EXECUTOR_MAKYURA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(COFFIN_SELLER), TD_SET(DARK_HOLE), TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};


/* PG32 Executor Makyura control (layout 253): layout 252 with no Coffin Seller. The AI's Kuriboh is destroyed the same way and the AI takes nothing. */
const struct TimedDuelLayout sScreenshotLayout_PG32MakyuraCoffinControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(EXECUTOR_MAKYURA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_SET(DARK_HOLE), TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG33 Cat's Ear Tribe (layout 254). The AI's Blue-Eyes (row 1, col 0, Attack) attacks your Cat's Ear Tribe (row 2, col 0, Attack, ATK 200) on the AI's turn. Rule: the Blue-Eyes counts as ATK 200 in the damage step, so both are 200 and both are destroyed. Expect: both monster rows empty, LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG33CatsEarAiTurn APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(CATS_EAR_TRIBE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG33 Cost Down (layout 255). Your hand: Cost Down, Summoned Skull (Level 6) and Kuriboh; the field is empty. Step 1 (control, same run): Normal Summon Summoned Skull before Cost Down is activated: refused (one Tribute needed, none). Step 2: activate Cost Down, discarding Kuriboh; then Normal Summon Summoned Skull with no Tribute: it is summoned to your row 2. */
const struct TimedDuelLayout sScreenshotLayout_PG33CostDown APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(COST_DOWN), TD_SET(SUMMONED_SKULL), TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG34 layout cap probe (layout 256, table index 255): a copy of the PG33 Cost Down board, to show that
 * skip_to_duel_layout (u16) and the mechanics table can run past 255 entries. */
const struct TimedDuelLayout sScreenshotLayout_PG34LayoutCapProbe APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(COST_DOWN), TD_SET(SUMMONED_SKULL), TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG35 Call of the Mummy (layout 257). Your hand: Call of the Mummy, Skull Servant x2 (Zombie), Dark Hole; the field is empty. Activate the Mummy, ignite it (Skull Servant is summoned), then Dark Hole (destroys it), then ignite again: refused (once per turn). Expect: after ignition 1 your row 2 holds Skull Servant; after Dark Hole row 2 is empty and the hand still holds a Skull Servant; the second ignition summons nothing. */
const struct TimedDuelLayout sScreenshotLayout_PG35MummyIgnition APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(CALL_OF_THE_MUMMY), TD_SET(SKULL_SERVANT), TD_SET(SKULL_SERVANT), TD_SET(DARK_HOLE), TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG35 Call of the Mummy control (layout 258). Your Kuriboh (row 2) is on the field; your hand: Call of the Mummy and Skull Servant. Expect: the Mummy is refused (you control a monster); nothing is summoned; Kuriboh stays. */
const struct TimedDuelLayout sScreenshotLayout_PG35MummyMonsterControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(CALL_OF_THE_MUMMY), TD_SET(SKULL_SERVANT), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG35 Call of the Mummy AI turn (layout 259). Turn 1 is yours: end it. The AI's hand: Call of the Mummy and Skull Servant; its field is empty; its Deck top is Blue-Eyes Ultimate Dragon (unsummonable). Expect: on the AI's turn the Mummy is placed and used, and a Skull Servant appears in the AI's row 1. */
const struct TimedDuelLayout sScreenshotLayout_PG35MummyAiTurn APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(CALL_OF_THE_MUMMY), TD_SET(SKULL_SERVANT), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG35 Call of the Mummy AI control (layout 260). As layout 259 with the AI's hand holding only Skull Servant (no Mummy). Turn 1 is yours: end it. Expect: no Mummy on the AI's side; any player LP change in the same run is not the Mummy's. */
const struct TimedDuelLayout sScreenshotLayout_PG35MummyAiControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(SKULL_SERVANT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG36 Wall of Revealing Light legacy baseline (layout 261, kept as the record of the Wall deferral). Turn 1 is yours: end it. Player backrow col 0: Set Wall. AI row 1 col 0: Flame Swordsman (1800 ATK). Observed on the legacy build: the Wall activates without asking, the player pays 4000 (half of 8000), and the Flame Swordsman's attack is stopped (no battle damage). The B key did not stop the activation. */
const struct TimedDuelLayout sScreenshotLayout_PG36WallLegacyAi APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(WALL_OF_REVEALING_LIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG36 Wall legacy control (layout 262). As layout 261 without the Wall. Expect: Flame Swordsman attacks the player directly: LP 8000 -> 6200. */
const struct TimedDuelLayout sScreenshotLayout_PG36WallLegacyControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG36 Blast legacy probe (layout 263). Turn 1 is yours: end it. AI row 1 col 0: Kuriboh; AI hand: Jinzo; player backrow col 0: Set Blast Held by a Tribute. Observed: Jinzo is Tribute Summoned and does not attack on that turn (no Blast trigger, LP unchanged). Kept as a negative probe. */
const struct TimedDuelLayout sScreenshotLayout_PG36BlastLegacyAi APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(BLAST_HELD_BY_A_TRIBUTE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(JINZO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG36 Blast control (layout 264). AI row 1 col 0: Flame Swordsman (not Tribute Summoned); player: Set Blast. Turn 1 is yours: end it. Expect: no Blast trigger, the attack goes on, player LP 8000 -> 6200, Flame Swordsman and the Blast stay. */
const struct TimedDuelLayout sScreenshotLayout_PG36BlastLegacyControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(BLAST_HELD_BY_A_TRIBUTE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG36 probe (layout 265). AI row 1 col 0: Jinzo (2400 ATK, face-up). Turn 1 is yours: end it. Observed: Jinzo does not attack the player on the AI's turn (LP stays 8000); Blue-Eyes White Dragon (layout 266) does. Kept as a negative probe. */
const struct TimedDuelLayout sScreenshotLayout_PG36JinzoFaceUpAi APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(JINZO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG36 probe (layout 266). AI row 1 col 0: Blue-Eyes White Dragon (3000 ATK, face-up). Turn 1 is yours: end it. Observed: the AI attacks the player directly: LP 8000 -> 5000. */
const struct TimedDuelLayout sScreenshotLayout_PG36BewdFaceUpAi APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG36 Blast Held by a Tribute proof (layout 267). AI row 1: Kuriboh and Flame Swordsman (the two tributes); AI hand: Blue-Eyes White Dragon (level 8); player backrow col 0: Set Blast Held by a Tribute. Turn 1 is yours: end it (blast_long script). Expect: the AI Tribute Summons Blue-Eyes White Dragon and attacks; the Blast window opens (no prompt); the AI's face-up monsters are destroyed; the AI takes 1000 (LP 8000 -> 7000); the Blast goes to the Graveyard; the player's LP stays 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG36BlastTributeAi APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(BLAST_HELD_BY_A_TRIBUTE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG37 Armed Dragon LV5 ignition (layout 268). Player row 2 col 0: Armed Dragon LV5 (face-up); player hand: Dark Magician Girl (2000 ATK, a monster). AI row 1 col 0: Flame Swordsman (1800). Turn 1 is yours: use the LV5 effect. Expect: Dark Magician Girl is sent to the GY and the Flame Swordsman is destroyed; no LP change. */
const struct TimedDuelLayout sScreenshotLayout_PG37ArmedIgnitionYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ARMED_DRAGON_LV5), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG37 Armed Dragon LV5 ignition refused (layout 269). Player row 2 col 0: Armed Dragon LV5; player hand: Dark Magician Girl (2000). AI row 1: Jinzo (2400) and Blue-Eyes White Dragon (3000), both stronger than 2000. Turn 1 is yours. Expect: the LV5 effect is refused; nothing is sent or destroyed. */
const struct TimedDuelLayout sScreenshotLayout_PG37ArmedIgnitionRefused APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(JINZO), TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ARMED_DRAGON_LV5), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG37 Armed Dragon LV5 End Phase (layout 270). Player row 2 col 0: Armed Dragon LV5 (face-up); AI row 1 col 0: Flame Swordsman (1800, face-up). Player Deck: Blue-Eyes Ultimate Dragon on top, then Armed Dragon LV7. Turn 1: end it. Turn 3 (yours): attack the Flame Swordsman with LV5. Expect: the Flame Swordsman is destroyed; at the End Phase the prompt appears; Yes sends LV5 to the GY and Special Summons LV7 from the Deck. */
const struct TimedDuelLayout sScreenshotLayout_PG37ArmedEndPhaseYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ARMED_DRAGON_LV5), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, ARMED_DRAGON_LV7, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG37 Armed Dragon LV5 End Phase control (layout 271). As layout 270, but the player never attacks. Expect: no battle kill, so no End Phase prompt; LV5 and the Flame Swordsman stay on the field. */
const struct TimedDuelLayout sScreenshotLayout_PG37ArmedEndPhaseControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ARMED_DRAGON_LV5), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, ARMED_DRAGON_LV7, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG37 Horus LV4 End Phase (layout 272). Player row 2 col 0: Horus LV4 (face-up); AI row 1 col 0: Kuriboh (300). Player Deck: Blue-Eyes Ultimate Dragon, then Horus LV6. Turn 1: end it. Turn 3 (yours): attack with Horus LV4 (1600) and destroy the Kuriboh. Expect: at the End Phase the prompt appears; Yes sends Horus LV4 to the GY and Special Summons Horus LV6 from the Deck. */
const struct TimedDuelLayout sScreenshotLayout_PG37HorusEndPhaseYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(HORUS_THE_BLACK_FLAME_DRAGON_LV4), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, HORUS_THE_BLACK_FLAME_DRAGON_LV6, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG37 Horus LV4 End Phase control (layout 273). As layout 272 (Kuriboh) with no attack. Expect: no prompt; Horus LV4 stays on the field. */
const struct TimedDuelLayout sScreenshotLayout_PG37HorusEndPhaseControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(HORUS_THE_BLACK_FLAME_DRAGON_LV4), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, HORUS_THE_BLACK_FLAME_DRAGON_LV6, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
};

/* PG37 Horus LV4 control refused (layout 274). AI row 1 col 0: Horus LV4 (face-up, the only AI monster). Player hand: Change of Heart. Turn 1 is yours: place Change of Heart and activate it. Expect: Horus LV4 is not taken; the card is refused or does nothing; the AI keeps Horus LV4. */
const struct TimedDuelLayout sScreenshotLayout_PG37HorusChangeOfHeartRefused APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(HORUS_THE_BLACK_FLAME_DRAGON_LV4), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(CHANGE_OF_HEART), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG37 Change of Heart control (layout 275). AI row 1 col 0: Flame Swordsman (no Horus). Player hand: Change of Heart. Turn 1 is yours. Expect: Change of Heart takes the Flame Swordsman for the player. */
const struct TimedDuelLayout sScreenshotLayout_PG37HorusChangeOfHeartControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(CHANGE_OF_HEART), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG37 Levia-Dragon - Daedalus (layout 276). Player row 2 col 0: Levia-Dragon - Daedalus (face-up); player backrow col 0: Umi (face-up, Umi field); player row 2 col 1: Kuriboh; AI row 1 col 0: Flame Swordsman; AI backrow col 0: Set Monster Reborn. Turn 1 is yours: use the Levia effect. Expect: Umi goes to the GY, the field reverts to the Arena, and every other card on the field is destroyed (both sides); Levia stays. No LP change. */
const struct TimedDuelLayout sScreenshotLayout_PG37LeviaUmiYes APPEND_RODATA = {
  {
      { TD_SET(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(LEVIA_DRAGON_DAEDALUS), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(UMI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_UMI,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG37 Levia refused (layout 277). Player row 2 col 0: Levia-Dragon - Daedalus; player row 2 col 1: Kuriboh; AI row 1 col 0: Flame Swordsman; no Umi anywhere. Turn 1 is yours. Expect: the Levia effect is refused; nothing is destroyed. */
const struct TimedDuelLayout sScreenshotLayout_PG37LeviaNoUmiRefused APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(LEVIA_DRAGON_DAEDALUS), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG37 Maju Garzett Tribute Summon (layout 278). Player row 2: Flame Swordsman (1800) col 0, Hitotsu-Me Giant (1200) col 1; player hand: Maju Garzett (face-up in the hand). Turn 1 is yours: Tribute Summon Maju with both monsters. Expect: Maju's ATK becomes 3000 (1800 + 1200, the original ATK of its two Tributes). */
const struct TimedDuelLayout sScreenshotLayout_PG37MajuTribute APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_ATK(HITOTSU_ME_GIANT), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_ATK(MAJU_GARZETT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG37 Maju Garzett control (layout 279). Player row 2 col 0: Maju Garzett (face-up, placed without a Tribute Summon). Expect: no ATK change; Maju keeps its printed ATK. */
const struct TimedDuelLayout sScreenshotLayout_PG37MajuNoTributeControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(MAJU_GARZETT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG38 Chaos Emperor Dragon wipe (layout 280). Player row 2: CED col 0 (face-up), Kuriboh col 1; player backrow col 0: Set Monster Reborn; player hand: Dark Magician Girl. AI row 1 col 0: Flame Swordsman; AI backrow col 0: Set Monster Reborn; AI hand: Kuriboh. Turn 1 is yours: use the CED effect (pay 1000). Expect: every hand and field card except CED is sent; AI LP 8000 -> 7100 (3 AI-owned cards sent x 300); player LP 8000 -> 7000; CED stays face-up. */
const struct TimedDuelLayout sScreenshotLayout_PG38CedWipeYes APPEND_RODATA = {
  {
      { TD_SET(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { GOBLIN_FAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG38 Chaos Emperor Dragon wipe control (layout 281). As layout 280, with Armed Ninja (ATK 300) in row 2 col 0 instead of CED. Expect: no effect; every card stays; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG38CedWipeControl APPEND_RODATA = {
  {
      { TD_SET(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ARMED_NINJA), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_MAGICIAN_GIRL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { GOBLIN_FAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG38 Gilasaurus from hand (layout 282). Player hand: Gilasaurus. AI Graveyard: Flame Swordsman (the only monster). Turn 1 is yours: Special Summon Gilasaurus from the hand. Expect: Gilasaurus is on your field; the AI Special Summons Flame Swordsman in Defense Position from its Graveyard (AI decides, no prompt). */
const struct TimedDuelLayout sScreenshotLayout_PG38GilasaurusHandYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(GILASAURUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG38 Gilasaurus control (layout 283). Gilasaurus is placed face-up on your field by the layout (no summon: no ON_SUMMON). AI Graveyard: Flame Swordsman. Expect: no summon for the AI; Flame Swordsman stays in the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_PG38GilasaurusNormalControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GILASAURUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG38 Chaos Emperor lock (layout 284). Player row 2 col 0: CED (face-up). Player Graveyard: Destiny HERO - Malicious. Player Deck top: Destiny HERO - Malicious. Turn 1: activate CED (1000 LP), then open the Graveyard viewer (B menu) and activate Malicious from the Graveyard. Expect: Malicious is refused; no copy is Special Summoned; the 1000 LP is paid. */
const struct TimedDuelLayout sScreenshotLayout_PG38CedLockYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DESTINY_HERO_MALICIOUS, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { DESTINY_HERO_MALICIOUS, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG38 Chaos Emperor lock control (layout 285). Player row 2 col 0: Armed Ninja (face-up, no effect). Player Graveyard: Destiny HERO - Malicious. Player Deck top: Destiny HERO - Malicious. Turn 1: open the Graveyard viewer (B menu) and activate Malicious. Expect: the Graveyard ignition works; a copy is Special Summoned from the Deck. */
const struct TimedDuelLayout sScreenshotLayout_PG38CedLockControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ARMED_NINJA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DESTINY_HERO_MALICIOUS, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { DESTINY_HERO_MALICIOUS, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG38 Gilasaurus, the AI summons it (layout 286). AI hand: Gilasaurus. Your Graveyard: Flame Swordsman. Turn 1 is yours: end it (B menu, Turn end). On the AI's turn it may Special Summon Gilasaurus; then you are asked whether your opponent's Gilasaurus effect activates (Yes / No). Expect: a prompt for you; Yes summons Flame Swordsman from your Graveyard to your field in Defense Position. */
const struct TimedDuelLayout sScreenshotLayout_PG38GilasaurusAiPrompt APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(GILASAURUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG38 Graveyard ignition probe (layout 287). Player Graveyard: Skull Servant (bottom), Mezuki (top). Turn 1 is yours: open the Graveyard viewer and activate Mezuki. Expect: Mezuki is banished and Skull Servant is Special Summoned to your field. */
const struct TimedDuelLayout sScreenshotLayout_PG38GyProbeMezuki APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { SKULL_SERVANT, MEZUKI, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
};

/* PG39 Dimension Fusion (layout 288). Player hand: Dimension Fusion. Your removed-from-play list: Kuriboh, then Flame Swordsman. AI removed-from-play list: Dark Magician Girl, then Armed Ninja. Your LP 8000. Turn 1 is yours. Expect: LP 8000 -> 6000 (you pay 2000, the AI pays nothing); Kuriboh and Flame Swordsman are Special Summoned to your row 2 (cols 0-1); Dark Magician Girl and Armed Ninja to the AI's row 1 (cols 0-1); all four leave the removed-from-play lists; Dimension Fusion goes to your Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_PG39DfYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DIMENSION_FUSION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { KURIBOH, FLAME_SWORDSMAN, CARD_NONE, CARD_NONE }, { DARK_MAGICIAN_GIRL, ARMED_NINJA, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG39 Dimension Fusion control (layout 289). As layout 288 with Pot of Greed in your hand instead of Dimension Fusion, and the same removed-from-play lists. The same key script. Expect: no LP change (8000 / 8000), no summons, the removed-from-play lists unchanged; Pot of Greed draws 2. */
const struct TimedDuelLayout sScreenshotLayout_PG39DfControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { KURIBOH, FLAME_SWORDSMAN, CARD_NONE, CARD_NONE }, { DARK_MAGICIAN_GIRL, ARMED_NINJA, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG39 Dimension Fusion LP gate (layout 290). As layout 288 with your LP 1500 (under the 2000 cost). Expect: Dimension Fusion is refused; LP 1500 / 8000; no summons; the removed-from-play lists unchanged. */
const struct TimedDuelLayout sScreenshotLayout_PG39DfLowLp APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DIMENSION_FUSION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  1500,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { KURIBOH, FLAME_SWORDSMAN, CARD_NONE, CARD_NONE }, { DARK_MAGICIAN_GIRL, ARMED_NINJA, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG39 Metamorphosis (layout 291). Player row 2 col 0: Barox (Level 5, Normal). Player hand: Metamorphosis. Turn 1 is yours. Expect: Barox is tributed (your Graveyard), and Flame Swordsman (Fusion, Level 5) is Special Summoned from your Extra Deck to row 2 col 0; it leaves the Extra Deck. */
const struct TimedDuelLayout sScreenshotLayout_PG39MetaYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BAROX), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(METAMORPHOSIS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG39 Metamorphosis control (layout 292). As layout 291 with Pot of Greed in your hand instead of Metamorphosis. The same key script. Expect: Barox stays on the field; no Fusion Summon; Pot of Greed draws 2. */
const struct TimedDuelLayout sScreenshotLayout_PG39MetaControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BAROX), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG39 Metamorphosis no Level match (layout 293). Player row 2 col 0: Giant Rat (Level 4, Effect). Player hand: Metamorphosis. Turn 1 is yours. Expect: Metamorphosis is refused (no Level 4 Fusion in the Extra Deck); Giant Rat stays; nothing is summoned. */
const struct TimedDuelLayout sScreenshotLayout_PG39MetaNoLevel APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GIANT_RAT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(METAMORPHOSIS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG40 De-Fusion (layout 294). Your row 2 col 0: Flame Swordsman (Fusion; recipe Flame Manipulator + Masaki the Legendary Swordsman). Player hand: De-Fusion. Your Graveyard: Flame Manipulator, Masaki the Legendary Swordsman. Turn 1 is yours. Expect: Flame Swordsman goes to your Extra Deck (peek e_xdeck shows it); the prompt, answered Yes (A), Special Summons Flame Manipulator and Masaki into your row 2 (cols 1-2) and both leave your Graveyard; no LP change (8000 / 8000); De-Fusion goes to your Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_PG40DfYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DE_FUSION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FLAME_MANIPULATOR, MASAKI_THE_LEGENDARY_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG40 De-Fusion control (layout 295). As layout 294 with only Flame Manipulator in your Graveyard (Masaki missing). Expect: Flame Swordsman still returns to your Extra Deck; no materials are summoned (row 2 has no new monster); Flame Manipulator stays in your Graveyard; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG40DfControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DE_FUSION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FLAME_MANIPULATOR, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG40 Magical Scientist (layout 296). Your row 2 col 0: Magical Scientist (face-up, can use its effect). Your Extra Deck: Elemental HERO Gaia (Fusion, Level 6). Your LP 8000. Turn 1 is yours. Use the Magical Scientist IGNITION and answer the position prompt with Attack (A). Expect: LP 8000 -> 7000; Elemental HERO Gaia is Special Summoned Attack Position to your row 2 col 1 and leaves your Extra Deck; a direct attack by it is refused; at the End Phase it returns to your Extra Deck. */
const struct TimedDuelLayout sScreenshotLayout_PG40MsYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(MAGICAL_SCIENTIST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { ELEMENTAL_HERO_GAIA, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG40 Magical Scientist Defense (layout 297). As layout 296; the position prompt is answered with Defense (Down, then A). Expect: LP 7000; Elemental HERO Gaia is Special Summoned face-up in Defense Position in row 2 col 1; it leaves your Extra Deck. */
const struct TimedDuelLayout sScreenshotLayout_PG40MsDefense APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(MAGICAL_SCIENTIST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { ELEMENTAL_HERO_GAIA, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG40 Magical Scientist LP gate (layout 298). As layout 296 with your LP 900 (under the 1000 cost). Expect: the IGNITION is refused; LP 900 / 8000; no summon; Elemental HERO Gaia stays in your Extra Deck. */
const struct TimedDuelLayout sScreenshotLayout_PG40MsLowLp APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(MAGICAL_SCIENTIST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  900,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { ELEMENTAL_HERO_GAIA, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG40 Magical Scientist direct-attack control (layout 299). Your row 2 col 1: Elemental HERO Gaia placed by the layout (no Magical Scientist, no record). Turn 1 is yours: end it (the layout monsters cannot attack on turn 1). On your turn 2 Gaia attacks the opponent directly. Expect: the direct attack hits: opponent LP 8000 -> 5800 (2200 ATK). */
const struct TimedDuelLayout sScreenshotLayout_PG40MsDirectControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_ATK(ELEMENTAL_HERO_GAIA), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG40 Magical Scientist on turn 2 (layout 300). Your row 2 col 0: Magical Scientist (placed by the layout). Your Extra Deck: Elemental HERO Gaia (Fusion, Level 6). Your LP 8000. Turn 1 is yours: end it. On your turn 2: use the Magical Scientist IGNITION, answer the position prompt with Attack, then try to attack the opponent directly with Gaia. Expect: LP 8000 -> 7000 (the cost); Gaia Special Summoned Attack Position to row 2 col 1; the direct attack is refused (opponent LP stays 8000); at the End Phase Gaia returns to your Extra Deck. */
const struct TimedDuelLayout sScreenshotLayout_PG40MsTurn2 APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(MAGICAL_SCIENTIST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { ELEMENTAL_HERO_GAIA, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG41 AI Set Exchange of the Spirit (layout 301). The AI's Set Exchange of the Spirit is in its backrow (row 0 col 0). Both Graveyards hold 15 cards (yours Blue-Eyes White Dragon x15, the AI's Dark Magician x15); LP 8000 / 8000. The AI's Deck top is Blue-Eyes Ultimate Dragon and its hand is empty (a quiet turn). Your hand and row are empty. Turn 1 is yours: end it (B, DOWN, A). Expect on the AI turn: the AI activates its Set Exchange (AI LP 8000 -> 7000; its Deck becomes its Graveyard's 15 cards, and the Exchange goes to its Graveyard); your Deck and Graveyard swap too. */
const struct TimedDuelLayout sScreenshotLayout_PG41ExAi APPEND_RODATA = {
  {
      { TD_SET(EXCHANGE_OF_THE_SPIRIT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG41 AI Set Exchange control (layout 302). As layout 301 with no card in the AI backrow. Expect: no activation on the AI turn; LP 8000 / 8000; the AI Deck and Graveyard unchanged (the AI draws Blue-Eyes Ultimate Dragon). */
const struct TimedDuelLayout sScreenshotLayout_PG41ExAiControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, DARK_MAGICIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG41 legacy Call of the Haunted timing (layout 303, legacy build, not converted). Your Set Call of the Haunted (row 3 col 0); your Graveyard holds Blue-Eyes White Dragon. The AI's Kuriboh (ATK 300) is in its row 1 col 0 and attacks you directly on the AI turn. Expect (legacy): the Call activates in the attack window: Blue-Eyes is Special Summoned from your Graveyard to your row 2, and the Call goes to your Graveyard; LP stays 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG41CothTiming APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(CALL_OF_THE_HAUNTED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG41 legacy Call of the Haunted timing control (layout 304). As layout 303 with no Call. Expect: the Kuriboh attack hits you directly: LP 8000 -> 7700; your Graveyard keeps Blue-Eyes White Dragon; no monster on your row 2. */
const struct TimedDuelLayout sScreenshotLayout_PG41CothTimingControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG42 Forced Requisition (layout 305). Your Set Forced Requisition (row 3 col 0). Your hand: Cost Down x3, Kuriboh x2. The AI hand: three Kuriboh. Turn 1 is yours. Activate a Cost Down (its discard takes another Cost Down), then the third one (its discard takes a Kuriboh). Each discard makes the AI discard 1. Expect: the first discard activates Forced Requisition, which makes the AI discard 1 (AI hand 2, AI GY 1); the second discard makes the AI discard 1 more (AI hand 1, AI GY 2); LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG42FrYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(FORCED_REQUISITION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(COST_DOWN), TD_SET(COST_DOWN), TD_SET(COST_DOWN), TD_SET(KURIBOH), TD_SET(KURIBOH) },
    { TD_SET(KURIBOH), TD_SET(KURIBOH), TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG42 Forced Requisition control (layout 306). As layout 305 with no Forced Requisition on your row 3. Expect: the two Cost Downs discard two cards from your hand; the AI discards nothing (AI hand 3, AI GY 0); LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG42FrControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(COST_DOWN), TD_SET(COST_DOWN), TD_SET(COST_DOWN), TD_SET(KURIBOH), TD_SET(KURIBOH) },
    { TD_SET(KURIBOH), TD_SET(KURIBOH), TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG42 Guardian Eatos (layout 307). Your row 2 col 0: Guardian Eatos (face-up). Your hand: United We Stand (Equip Spell; any monster). The AI Graveyard: Blue-Eyes White Dragon, Kuriboh. Turn 1 is yours. Equip United We Stand to Guardian Eatos, then use Guardian Eatos's IGNITION and pick the two AI Graveyard monsters. Expect: United We Stand goes to your Graveyard as the cost; both AI monsters are banished (AI GY empty); Guardian Eatos gets ATK +1000 this turn (EOT ATK store 1000); LP 8000 / 8000. At the End Phase the +1000 is gone. */
const struct TimedDuelLayout sScreenshotLayout_PG42GeYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GUARDIAN_EATOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(UNITED_WE_STAND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { BLUE_EYES_WHITE_DRAGON, KURIBOH, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG42 Guardian Eatos control (layout 308). As layout 307 with no Equip Spell on Guardian Eatos (United We Stand is not in your hand). Expect: Guardian Eatos has no IGNITION to use (no linked Equip); the AI Graveyard keeps Blue-Eyes White Dragon and Kuriboh; no ATK change (EOT ATK store 0); LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG42GeControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GUARDIAN_EATOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { BLUE_EYES_WHITE_DRAGON, KURIBOH, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG42 Deck Destruction Virus (layout 309). Your row 2 col 0: Dark Magician (DARK, 2500 ATK). Your row 3 col 0: Set Deck Destruction Virus. AI row 1: Kuriboh (300) col 0 (its only monster, so it cannot attack on the AI turn). AI hand: Kuriboh, Blue-Eyes White Dragon (in hand only). AI Deck top: Kuriboh. Turn 1 is yours. Activate the Set Virus, tribute Dark Magician. Expect: the AI Kuriboh (field) and the AI hand Kuriboh are destroyed (AI GY 2); Blue-Eyes White Dragon (3000, above 1500) stays in the AI hand; your Dark Magician goes to your Graveyard; LP 8000 / 8000. On the AI turn it draws Kuriboh (Deck top) and that Kuriboh goes to the AI Graveyard as it reaches the hand (AI GY 3); the AI hand keeps Blue-Eyes White Dragon. */
const struct TimedDuelLayout sScreenshotLayout_PG42DdvYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(DECK_DESTRUCTION_VIRUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_SET(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { KURIBOH, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG42 Deck Destruction Virus control (layout 310). As layout 309 with no Set Virus on your row 3. Expect: no tribute and no destruction: the AI Kuriboh (field) and the AI hand Kuriboh stay (AI GY 0); your Dark Magician stays on your row 2; LP 8000 / 8000. On the AI turn it draws Kuriboh into its hand (no destruction). */
const struct TimedDuelLayout sScreenshotLayout_PG42DdvControl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(KURIBOH), TD_SET(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { KURIBOH, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 Imperial Order negates Morale Boost (layout 311). Your row 3: Imperial Order (face-up col 0), Morale Boost (face-up col 1). Your row 2 col 0: Kuriboh. Your hand: United We Stand (Equip Spell). Turn 1 is yours. Imperial Order's Standby upkeep at turn 1 takes 700 LP. Activate United We Stand: refused while Imperial Order negates Spells (the card stays Set in your row 3), so there is no equip and Morale Boost gives nothing. Expect: LP 7300 / 8000 (peek gDuelLifePoints 0 4 = 1c84 1f40); Kuriboh has no equip. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoEquipYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(IMPERIAL_ORDER), TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(UNITED_WE_STAND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 Morale Boost control (layout 312). As layout 311 with no Imperial Order. Expect: United We Stand is activated and equips Kuriboh; Morale Boost gives your controller +1000: LP 9000 / 8000 (peek 28 23 = 9000). */
const struct TimedDuelLayout sScreenshotLayout_PG43IoEquipCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_FACEUP(MORALE_BOOST), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(UNITED_WE_STAND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 Imperial Order refuses Dark Hole (layout 313). Your row 3 col 0: Imperial Order (face-up). AI row 1 col 0 and your row 2 col 0: Kuriboh. Your hand: Dark Hole. Turn 1 is yours; the turn-1 Standby upkeep takes 700. Activate Dark Hole: refused while Imperial Order stands (Dark Hole stays Set in your row 3 col 1). Expect: both Kuriboh stay on the field (player GY 0, AI GY 0); LP 7300 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoDhYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(IMPERIAL_ORDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 Dark Hole control (layout 314). As layout 313 with no Imperial Order. Expect: Dark Hole is activated and destroys both Kuriboh: the player GY holds Kuriboh and Dark Hole, the AI GY holds Kuriboh; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoDhCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 AI Set Imperial Order responds to your Spell (layout 315). AI row 0 col 0: Imperial Order (Set). AI row 1 col 0: Kuriboh. Your hand: Dark Hole. Turn 1 is yours. Activate Dark Hole: the AI's Imperial Order turns face-up in response (TRAP_ON_OPP_SPELL), and then the activation is refused. Expect: the AI Imperial Order is face-up (AI backrow, peek index 4 = 0396 because the AI columns are mirrored); the AI Kuriboh stays; Dark Hole stays Set in your row 3 (player GY 0, AI GY 0); LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoAiYes APPEND_RODATA = {
  {
      { TD_SET(IMPERIAL_ORDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 AI responds control (layout 316). As layout 315 with an empty AI backrow. Expect: Dark Hole is activated and destroys the AI Kuriboh (AI GY holds Kuriboh; the player GY holds Dark Hole); LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoAiCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 Imperial Order Standby upkeep (layout 317). Your row 3 col 0: Imperial Order (face-up). Hands empty. Turn 1 is yours: the Standby upkeep runs at the start (700). End the turn (B menu, Turn end); the AI turn is quiet; at your Standby Phase (turn 2) Imperial Order makes you pay 700 again. Expect: LP 7300 at turn 1 (1c84), then 6600 at turn 2 (19c8); Imperial Order still in row 3 (id 0396). */
const struct TimedDuelLayout sScreenshotLayout_PG43IoStbYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(IMPERIAL_ORDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 Standby control (layout 318). As layout 317 with no Imperial Order. Expect: LP 8000 (1f40) at turn 1 and at turn 2. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoStbCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 Imperial Order cannot pay (layout 319). Your row 3 col 0: Imperial Order (face-up). Your LP 500. Hands empty. The turn-1 Standby upkeep cannot pay 700, so Imperial Order is destroyed at once. Expect: LP 500 (01f4 1f40); the player GY holds Imperial Order (0396); row 3 empty. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoPoorYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(IMPERIAL_ORDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  500,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 Standby control at 500 LP (layout 320). As layout 319 with no Imperial Order. Expect: LP 500 (01f4); the player GY and row 3 empty. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoPoorCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  500,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 AI Imperial Order upkeep (layout 321). AI row 0 col 0: Imperial Order (Set). No AI monster. Your hand: Dark Hole. Turn 1 is yours: activate Dark Hole (refused after the AI Imperial Order turns face-up), then end the turn. Expect: at the AI's Standby Phase the AI pays 700: AI LP 7300 (peek gDuelLifePoints 2 2 = 1c84); your LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG43IoAiTurnYes APPEND_RODATA = {
  {
      { TD_SET(IMPERIAL_ORDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG43 AI upkeep control (layout 322). As layout 321 with no Dark Hole activation: the AI Imperial Order stays Set. Expect: no payment at the AI's Standby: AI LP 8000 (1f40). */
const struct TimedDuelLayout sScreenshotLayout_PG43IoAiTurnCtl APPEND_RODATA = {
  {
      { TD_SET(IMPERIAL_ORDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium search after an effect destruction (layout 323). Your row 2 col 0: Red Dragon Archfiend (Level 8). Your row 3 col 0: Pandemonium (face-up). Your hand: Dark Hole. Your Deck top: Weiss, Lightsworn Archfiend (Level 4). Turn 1 is yours. Dark Hole destroys the Archfiend; the search prompt comes (optional, decider = the owner); answer yes: Weiss goes to your hand. Expect: Weiss (06EC) in your hand row, Red Dragon Archfiend (0603) and Dark Hole (0150) in your Graveyard, LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdSearchYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(RED_DRAGON_ARCHFIEND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(PANDEMONIUM), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium search control (layout 324). As layout 323 with no Pandemonium. Expect: no prompt; Red Dragon Archfiend and Dark Hole in your Graveyard; your hand has no Weiss (no 06EC in the hand row); LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdSearchCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(RED_DRAGON_ARCHFIEND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium: a battle destruction gives no search (layout 325). AI row 1 col 0: Blue-Eyes Ultimate Dragon (ATK 4500). Your row 2 col 0: Red Dragon Archfiend (ATK 3000). Your row 3 col 0: Pandemonium (face-up). Turn 1 is yours: end it at once; the AI's turn 2 attacks the Archfiend. Expect: the Archfiend is destroyed by battle (player GY holds 0603), no prompt, your hand has no Weiss, Weiss still on your Deck top; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdBattleYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_ULTIMATE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(RED_DRAGON_ARCHFIEND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(PANDEMONIUM), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium battle control (layout 326). As layout 325 with no Pandemonium. Expect: the same battle destruction of the Archfiend (player GY holds 0603); no search; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdBattleCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(BLUE_EYES_ULTIMATE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(RED_DRAGON_ARCHFIEND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Double Spell copies Dark Hole from the AI Graveyard (layout 327). AI row 1 col 0: Kuriboh. Your row 2 col 0: Kuriboh. Your hand: Double Spell, United We Stand (discard). The AI Graveyard holds Dark Hole. Turn 1 is yours. Activate Double Spell: discard United We Stand, take Dark Hole from the AI Graveyard, and its effect runs as yours. Expect: both Kuriboh destroyed; your Graveyard holds Double Spell (04CB), United We Stand (0331), Dark Hole (0150) and Kuriboh (003A); the AI Graveyard holds Kuriboh only; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG44DsCopy APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DOUBLE_SPELL), TD_SET(UNITED_WE_STAND), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { DARK_HOLE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Double Spell control (layout 328). As layout 327 with no Double Spell in hand. Expect: nothing is copied: both Kuriboh stay on the field; your Graveyard is empty; the AI Graveyard keeps Dark Hole; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG44DsCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(UNITED_WE_STAND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { DARK_HOLE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium search on the AI's turn (layout 329). Your row 2 col 0: Red Dragon Archfiend (Level 8). Your row 3 col 0: Pandemonium (face-up). AI hand: Dark Hole. Your Deck top: Weiss (Level 4); AI Deck top: Blue-Eyes. Turn 1 is yours: end it at once. On the AI's turn 2 the AI may activate Dark Hole, which destroys your Archfiend; the search asks you (optional). Expect: after the AI's Dark Hole the prompt (Activate effect?) for you; yes: Weiss in your hand (06EC); no: Weiss stays on your Deck top. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdAiDh APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(RED_DRAGON_ARCHFIEND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(PANDEMONIUM), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium search control on the AI's turn (layout 330). As layout 329 with no Pandemonium. Expect: the AI's Dark Hole destroys your Red Dragon Archfiend (player Graveyard 0603), no prompt, no Weiss in your hand; Weiss stays on your Deck top; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdAiDhCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(RED_DRAGON_ARCHFIEND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium ACTIVATE over a face-up Field Spell (layout 331). Your row 3 col 0: Umi (face-up, the other Field Spell). Your row 2 col 0: Red Dragon Archfiend. Your hand: Pandemonium, Dark Hole. Your Deck top: Weiss (Level 4). Turn 1 is yours. Activate Pandemonium: Umi goes to your Graveyard; the field byte (gDuel offset 0xF0) goes to FIELD_ARENA (0); Pandemonium stays face-up. Then Dark Hole destroys the Archfiend and the owner is offered the search. Expect: Umi (014E) in your Graveyard; Pandemonium (0521) face-up on your backrow; field byte 0 after; Dark Hole (0150) and the Archfiend (0603) in your Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdActYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(RED_DRAGON_ARCHFIEND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(UMI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(PANDEMONIUM), TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium ACTIVATE control (layout 332). As layout 331 with no Pandemonium in hand (Dark Hole only). Expect: Umi stays face-up on your backrow and the field byte stays at its start value (0xFF, the layout does not set the field); Dark Hole destroys the Archfiend with no search; your hand has no Weiss. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdActCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(RED_DRAGON_ARCHFIEND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(UMI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* PG44 Pandemonium ACTIVATE with no other Field Spell (layout 333). Your hand: Pandemonium. No Field Spell on the board. Turn 1 is yours. Activate Pandemonium: nothing is destroyed; the field byte goes to FIELD_ARENA (0); Pandemonium stays face-up. Expect: Pandemonium (0521) face-up on your backrow (flag byte 0x11 in gDuel offset 128+5); field byte 0. */
const struct TimedDuelLayout sScreenshotLayout_PG44PdNoField APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(PANDEMONIUM), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { WEISS_LIGHTSWORN_ARCHFIEND, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Dedication: Tribute Dark Magician, Special Summon Dark Magician of Chaos from the Graveyard (layout 334). Your row 2 col 0: Dark Magician (face-up ATK). Your hand: Dedication (Spell). Your Graveyard: Dark Magician of Chaos. Turn 1 is yours. Expect: player GY holds Dark Magician and Dedication; row 2 col 0 holds Dark Magician of Chaos; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_E1DedYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DEDICATION_THROUGH_LIGHT_AND_DARKNESS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DARK_MAGICIAN_OF_CHAOS, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Dedication control (layout 335). As layout 334 with no Dedication in hand. Expect: Dark Magician stays face-up in row 2 col 0; no Dark Magician of Chaos; player GY holds only Dark Magician of Chaos; LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_E1DedCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DARK_MAGICIAN_OF_CHAOS, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Divine Sanctuary: battle damage to a Fairy's controller is 0 (layout 336). Your row 2 col 0: Hecatrice (Fairy, ATK 1500). Opponent row 1 col 0: Dark Magician (ATK 2500). Your hand: Divine Sanctuary (Field Spell). Turn 1 is yours: activate Divine Sanctuary, end the turn. The AI's Dark Magician attacks Hecatrice; the 1000 difference is battle damage to you, and it is 0 under Divine Sanctuary. Expect: LP 8000 / 8000 after the AI's battle (peek gDuelLifePoints 0 4 = 40 1f 40 1f); Hecatrice in your GY. */
const struct TimedDuelLayout sScreenshotLayout_E1DivYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(HECATRICE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(DIVINE_SANCTUARY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Divine Sanctuary control (layout 337). As layout 336 with no Field Spell in hand. Expect: the AI's Dark Magician destroys Hecatrice and 1000 battle damage reaches you: LP 7000 (58 1b 40 1f). */
const struct TimedDuelLayout sScreenshotLayout_E1DivCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(HECATRICE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Elemental HERO Voltic: battle damage to the opponent, then Special Summon the banished Elemental HERO (layout 338). Your row 2 col 0: Elemental HERO Voltic (ATK 1000). Your banished list: Elemental HERO Stratos. The opponent side is empty. Turn 1 ends with no attack (layout monsters cannot attack on turn 1); attack directly on turn 3. Expect: opponent LP 7000 (58 1b); the 'Activate effect?' prompt (A = Yes); Elemental HERO Stratos on your row 2 and the banished list empty. */
const struct TimedDuelLayout sScreenshotLayout_E1VoltYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_VOLTIC), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { ELEMENTAL_HERO_STRATOS, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Elemental HERO Voltic control (layout 339). As layout 338 with Kuriboh (ATK 300) in Voltic's place. Expect: the direct attack deals 300: opponent LP 7700 (14 1e); no prompt; Stratos stays banished (removed list holds it). */
const struct TimedDuelLayout sScreenshotLayout_E1VoltCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { ELEMENTAL_HERO_STRATOS, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Gravekeeper's Commandant: discard it to add Necrovalley from the Deck (layout 340). Your hand: Gravekeeper's Commandant. Your Deck top: Necrovalley. Boards empty. Turn 1 is yours. Expect: the Commandant is in your GY, Necrovalley in your hand (peek gFixedZones 80 5 = hand row). */
const struct TimedDuelLayout sScreenshotLayout_E1GkYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(GRAVEKEEPERS_COMMANDANT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { NECROVALLEY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Gravekeeper's Commandant control (layout 341). As layout 340 with no Commandant in hand. Expect: the hand stays empty, your GY is empty and Necrovalley stays on the Deck top. */
const struct TimedDuelLayout sScreenshotLayout_E1GkCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { NECROVALLEY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Hecatrice: discard it to add Valhalla, Hall of the Fallen from the Deck (layout 342). Your hand: Hecatrice. Your Deck top: Valhalla. Boards empty. Turn 1 is yours. Expect: Hecatrice in your GY, Valhalla in your hand. */
const struct TimedDuelLayout sScreenshotLayout_E1HecYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(HECATRICE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { VALHALLA_HALL_OF_THE_FALLEN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Hecatrice control (layout 343). As layout 342 with no Hecatrice in hand. Expect: the hand stays empty, your GY is empty and Valhalla stays on the Deck top. */
const struct TimedDuelLayout sScreenshotLayout_E1HecCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { VALHALLA_HALL_OF_THE_FALLEN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Herald of Creation: discard 1 card, then add a Level 7+ monster from your GY (layout 344). Your row 2 col 0: Herald of Creation (face-up). Your hand: Kuriboh. Your GY: Blue-Eyes White Dragon (Level 8). Turn 1 is yours. Expect: Kuriboh in your GY, Blue-Eyes White Dragon in your hand (peek gFixedZones 80 5 = hand; gExpandedGraveyard 0 80). */
const struct TimedDuelLayout sScreenshotLayout_E1HeraldYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(HERALD_OF_CREATION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E1 Herald of Creation control (layout 345). As layout 344 with Kuriboh (no effect) in row 2 col 0 and no Herald. Expect: no ignition; Kuriboh stays in the hand; Blue-Eyes White Dragon stays in your GY. */
const struct TimedDuelLayout sScreenshotLayout_E1HeraldCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Neo-Spacian Flare Scarab: two AI Spell/Trap, ATK 1300. AI Dark Magician attacks it on the AI turn; battle damage 1200. Expect LP 6800 (yes) / 6000 (control). */
const struct TimedDuelLayout sScreenshotLayout_E2ScarYes APPEND_RODATA = {
  {
      { TD_SET(MAGIC_JAMMER), TD_SET(MAGIC_JAMMER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(NEO_SPACIAN_FLARE_SCARAB), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(MAGIC_JAMMER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Neo-Spacian Flare Scarab control: no AI Spell/Trap, ATK 500. Same attack; battle damage 2000. Expect LP 6000. */
const struct TimedDuelLayout sScreenshotLayout_E2ScarCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(NEO_SPACIAN_FLARE_SCARAB), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(MAGIC_JAMMER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Solar Recharge: discard Ehren, Lightsworn Monk; draw Happy Lover and Kuriboh; mill Jellyfish and the next card. Expect hand Happy Lover + Kuriboh, GY Ehren + Jellyfish + one more. */
const struct TimedDuelLayout sScreenshotLayout_E2SolYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(SOLAR_RECHARGE), TD_SET(EHREN_LIGHTSWORN_MONK), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { HAPPY_LOVER, KURIBOH, JELLYFISH },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Solar Recharge control: hand Happy Lover (no Lightsworn monster). Solar Recharge cannot be activated; hand and GY unchanged. */
const struct TimedDuelLayout sScreenshotLayout_E2SolCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(SOLAR_RECHARGE), TD_SET(HAPPY_LOVER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { HAPPY_LOVER, KURIBOH, JELLYFISH },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Terraforming: Deck top Kuriboh, Forest, Jellyfish. Terraforming adds Forest (the first Field Spell from the top). Expect hand Forest; GY Terraforming. */
const struct TimedDuelLayout sScreenshotLayout_E2TerYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(TERRAFORMING), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { KURIBOH, FOREST, JELLYFISH },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Terraforming control: empty hand (no Terraforming). Same Deck top; nothing is added and the GY stays empty. */
const struct TimedDuelLayout sScreenshotLayout_E2TerCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { KURIBOH, FOREST, JELLYFISH },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Trade-In: discard Blue-Eyes Chaos Dragon (Level 8); draw Happy Lover and Kuriboh. Expect hand Happy Lover + Kuriboh; GY Blue-Eyes Chaos Dragon. */
const struct TimedDuelLayout sScreenshotLayout_E2TraYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(TRADE_IN), TD_SET(BLUE_EYES_CHAOS_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { HAPPY_LOVER, KURIBOH, JELLYFISH },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Trade-In control: hand Dark Magician (Level 7, not 8). Trade-In cannot be activated; hand and GY unchanged. */
const struct TimedDuelLayout sScreenshotLayout_E2TraCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(TRADE_IN), TD_SET(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { HAPPY_LOVER, KURIBOH, JELLYFISH },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Valhalla: face-up Valhalla on your backrow (not charged), Happy Lover (Fairy) in your hand, no monsters you control. A on Valhalla places it (charged), the next A is its ignition, which Special Summons Happy Lover. Expect Happy Lover in your monster zone, hand empty. */
const struct TimedDuelLayout sScreenshotLayout_E2ValYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VALHALLA_HALL_OF_THE_FALLEN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(HAPPY_LOVER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Valhalla control: as the yes layout with Kuriboh on your field. The no-monsters requirement fails; Happy Lover stays in hand. */
const struct TimedDuelLayout sScreenshotLayout_E2ValCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VALHALLA_HALL_OF_THE_FALLEN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(HAPPY_LOVER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Waterhazard: face-up Waterhazard on your backrow (not charged), Jellyfish (WATER, Level 4) in your hand, no monsters you control. A places it (charged); the next A is its ignition, which Special Summons Jellyfish. Expect Jellyfish in your monster zone. */
const struct TimedDuelLayout sScreenshotLayout_E2WatYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(WATERHAZARD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(JELLYFISH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Waterhazard control: as the yes layout with Kuriboh on your field. The no-monsters requirement fails; Jellyfish stays in hand. */
const struct TimedDuelLayout sScreenshotLayout_E2WatCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(WATERHAZARD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(JELLYFISH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Wetlands: face-up Wetlands, your Penguin Soldier (Aqua-Type, WATER, Level 2, 750 ATK) gains 1200 ATK (1950). AI Dark Magician attacks it; battle damage 550. Expect LP 7450. */
const struct TimedDuelLayout sScreenshotLayout_E2WetYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(PENGUIN_SOLDIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(WETLANDS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Wetlands control: no Wetlands. Penguin Soldier stays at 750 ATK; battle damage 1750. Expect LP 6250. */
const struct TimedDuelLayout sScreenshotLayout_E2WetCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(PENGUIN_SOLDIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Spined Gillman: Gillman (1300) gets its own +400 (1700). AI Dark Magician attacks it; battle damage 800. Expect LP 7200. */
const struct TimedDuelLayout sScreenshotLayout_E2GilYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SPINED_GILLMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Spined Gillman control: Grappler (Fish, 1300, no effect) in place of Gillman. Battle damage 1200. Expect LP 6800. */
const struct TimedDuelLayout sScreenshotLayout_E2GilCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GRAPPLER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Wetlands negative: face-up Wetlands, your Kuriboh (FIEND, Level 1, 300 ATK) gets no bonus (not Aqua-Type or WATER). AI Dark Magician attacks it; battle damage 2200. Expect LP 5800. */
const struct TimedDuelLayout sScreenshotLayout_E2WetNeg APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(WETLANDS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Valhalla AI turn: face-up Valhalla on the AI backrow (not charged), no AI monsters; the AI's Deck top is Dark Witch (Fairy, Level 5: no tributes on an empty field, so only the ignition can summon it). Expect Dark Witch in the AI monster zone. */
const struct TimedDuelLayout sScreenshotLayout_E2ValAi APPEND_RODATA = {
  {
      { TD_FACEUP(VALHALLA_HALL_OF_THE_FALLEN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { DARK_WITCH, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Valhalla AI control: no Valhalla. Dark Witch (Level 5) stays in the AI hand; no AI monster. Expect the AI monster zone empty. Same layout as E2ValAi without the card. */
const struct TimedDuelLayout sScreenshotLayout_E2ValAiCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { DARK_WITCH, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Wetlands activation: Wetlands in hand; a face-up Forest (vanilla Field Spell) on the AI backrow. Activating Wetlands destroys the AI Forest and reverts the field. Expect AI backrow empty, Wetlands on the player backrow. */
const struct TimedDuelLayout sScreenshotLayout_E2WetAct APPEND_RODATA = {
  {
      { TD_FACEUP(FOREST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_SET(WETLANDS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* E2 Wetlands activation control: no Wetlands in hand; the AI Forest stays on the AI backrow. */
const struct TimedDuelLayout sScreenshotLayout_E2WetActCtl APPEND_RODATA = {
  {
      { TD_FACEUP(FOREST), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB1 Laquari tag-out (layout 367). Your row 2 col 0: Laquari (ATK 1800). AI row 1 col 0: Kuriboh (face-up Defense). Your Deck: Blue-Eyes Ultimate Dragon on top, then Hoplomus. Turn 1 is yours: end it. The AI's turn 2 is quiet. Turn 3: Laquari attacks the Kuriboh; at the end of your Battle Phase the prompt comes; answer yes. Expect: Laquari (GLADIATOR_BEAST_LAQUARI) back in your Deck, Hoplomus summoned to your row 2 by the effect, its DEF 2400 (stat delta +300 on its cell), LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_GB1LaqYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_HOPLOMUS, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB1 Laquari control (layout 368). As layout 367 with no attack: Laquari stays on your row 2 col 0 and the end of your Battle Phase gives no prompt. Expect: no prompt; Laquari on the field; Hoplomus still in your Deck (not summoned). */
const struct TimedDuelLayout sScreenshotLayout_GB1LaqCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_HOPLOMUS, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB1 Laquari decline (layout 369). As layout 367. Expect: the prompt comes; answer No: Laquari stays on your row 2 col 0; Hoplomus still in your Deck; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_GB1LaqNo APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_HOPLOMUS, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB1 Murmillo on-summon after a tag-out (layout 370). Your row 2 col 0: Laquari (ATK 1800). AI row 1 col 0: Kuriboh (face-up Defense); AI row 1 col 1: Armed Ninja (ATK 300). Your Deck: Blue-Eyes Ultimate Dragon on top, then Murmillo. Turn 3: Laquari attacks the Kuriboh; answer yes at the end of your Battle Phase. Murmillo is summoned by the effect: target the Armed Ninja with the cursor and destroy it. Expect: Murmillo on your row 2; the Armed Ninja in the AI Graveyard; AI row 1 col 1 empty. */
const struct TimedDuelLayout sScreenshotLayout_GB1MurYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_MURMILLO, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB1 Bestiari on-summon after a tag-out (layout 371). Your row 2 col 0: Laquari. AI row 1 col 0: Kuriboh (face-up Defense). AI row 0 col 0: Dark Hole (Set). Your Deck: Blue-Eyes Ultimate Dragon on top, then Bestiari. Turn 3: Laquari attacks the Kuriboh; answer yes at the end of your Battle Phase. Bestiari is summoned by the effect: target the Set Spell with the cursor and destroy it. Expect: Bestiari on your row 2; the AI's Dark Hole in the AI Graveyard; AI row 0 col 0 empty. */
const struct TimedDuelLayout sScreenshotLayout_GB1BesYes APPEND_RODATA = {
  {
      { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_BESTIARI, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB1 Equeste on-summon after a tag-out (layout 372). Your row 2 col 0: Laquari. AI row 1 col 0: Kuriboh (face-up Defense). Your Graveyard: Gladiator Beast Retiari. Your Deck: Blue-Eyes Ultimate Dragon on top, then Equeste. Turn 3: Laquari attacks the Kuriboh; answer yes. Equeste is summoned by the effect: pick Retiari in the Graveyard menu. Expect: Retiari in your hand row, Equeste on your row 2, your Graveyard empty. */
const struct TimedDuelLayout sScreenshotLayout_GB1EqYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { GLADIATOR_BEAST_RETIARI, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_EQUESTE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB1 AI Laquari tag-out (layout 373). AI row 1 col 0: Laquari (ATK 1800). Your row 2 col 0: Kuriboh set face-down in Defense. The AI's Deck: Blue-Eyes Ultimate Dragon on top, then Hoplomus. Turn 1 is yours: end it. The AI's turn 2: its Laquari attacks the set Kuriboh; at the end of its Battle Phase the AI accepts. Expect: AI Laquari back in the AI Deck; AI Hoplomus on AI row 1 col 0 (DEF 2400); the Kuriboh destroyed; LP 8000 / 8000. */
const struct TimedDuelLayout sScreenshotLayout_GB1AiLaq APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_HOPLOMUS, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB1 Hoplomus stat control (layout 374). Your row 2 col 0: Hoplomus, placed by the layout (no Gladiator Beast summon). Expect: no change: its DEF stays at the printed 2100 (no stat delta on its cell). */
const struct TimedDuelLayout sScreenshotLayout_GB1HopCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(GLADIATOR_BEAST_HOPLOMUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Retiari on-summon after a tag-out (layout 375). Your row 2 col 0: Laquari (ATK 1800). AI row 1 col 0: Kuriboh (face-up Defense). AI Graveyard: Dark Hole. Your Deck: Blue-Eyes Ultimate Dragon on top, then Retiari. Turn 3: Laquari attacks the Kuriboh (AI LP 6500, the attack's 1500); yes at the end-of-Battle-Phase prompt (Laquari to the Deck, Retiari summoned by the effect); yes at the on-summon prompt. Expect: Retiari on your row 2 col 0; the newest AI Graveyard card (the Kuriboh) is banished; AI Graveyard holds only Dark Hole; LP 8000 / 6500. */
const struct TimedDuelLayout sScreenshotLayout_GB2RetYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { DARK_HOLE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_RETIARI, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Retiari control (layout 376). Your row 2 col 0: Retiari, placed by the layout (no Gladiator Beast summon, so no on-summon prompt). AI Graveyard: Dark Hole. The head script attacks the empty AI row with Retiari (direct, 1200): the AI LP change is that attack, not the effect. Expect: no on-summon prompt; the AI Graveyard still holds Dark Hole only; nothing is banished. */
const struct TimedDuelLayout sScreenshotLayout_GB2RetCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_RETIARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { DARK_HOLE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Sagittarii on-summon after a tag-out (layout 377). Your row 2 col 0: Laquari. AI row 1 col 0: Kuriboh (face-up Defense). Your hand: Hoplomus. Your Deck: Blue-Eyes Ultimate Dragon on top, then Sagittarii, then one Blue-Eyes. Turn 3: Laquari attacks the Kuriboh (AI LP 6500); yes at the end-of-Battle-Phase prompt; the on-summon prompt: yes, discard Hoplomus, draw 2 (the shuffle after the tag-out decides the two cards). Expect: Sagittarii on row 2 col 0; Hoplomus in your Graveyard; your hand holds 2 cards; AI LP 6500. */
const struct TimedDuelLayout sScreenshotLayout_GB2SagYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(GLADIATOR_BEAST_HOPLOMUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_SAGITTARII, BLUE_EYES_ULTIMATE_DRAGON },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Sagittarii control (layout 378). Your row 2 col 0: Sagittarii, placed by the layout. Your hand: Hoplomus. The head script attacks the empty AI row with Sagittarii (direct, 1400): that is the AI LP change, not the effect. Expect: no on-summon prompt; your hand still holds Hoplomus only; your Graveyard is empty. */
const struct TimedDuelLayout sScreenshotLayout_GB2SagCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_SAGITTARII), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(GLADIATOR_BEAST_HOPLOMUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Dimacari two attacks after a GB summon (layout 379). Turn 3: Laquari attacks the Kuriboh on AI col 0 (AI LP 6500); yes at the prompt: Dimacari (the only other Gladiator Beast in your Deck) is summoned by the effect. Turn 5: Dimacari attacks the AI row (empty) directly, then attacks again in the same Battle Phase. Expect: after turn 5 AI LP 3300 (two 1600 attacks: 6500 - 1600 - 1600). The second attack comes from the EXTRA_ATTACK RULE (while summoned by a Gladiator Beast); the layout-placed control (layout 380) shows one attack per Battle Phase. */
const struct TimedDuelLayout sScreenshotLayout_GB2DimYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_DIMACARI, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Dimacari control (layout 380). Your row 2 col 0: Dimacari, placed by the layout (no Gladiator Beast summon). AI row empty. The head script attacks directly with Dimacari (1600) in one Battle Phase and again in a later one. Expect: AI LP 4800 after two separate Battle Phases (one attack each); no two attacks in one Battle Phase. */
const struct TimedDuelLayout sScreenshotLayout_GB2DimCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_DIMACARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Tygerius on-summon after a tag-out (layout 381). Your row 2 col 0: Laquari. AI row 1 col 0: Kuriboh. Your hand: Hoplomus. Your Deck: Blue-Eyes on top, then two Tygerius. Turn 3: Laquari attacks the Kuriboh (AI LP 6500); yes at the prompt; the on-summon prompt: yes, discard Hoplomus, then search one Gladiator Beast monster from the Deck. Expect: Tygerius on row 2 col 0; Hoplomus in your Graveyard; your hand holds one Gladiator Beast monster (Laquari: the shuffle put it in the Deck); AI LP 6500. */
const struct TimedDuelLayout sScreenshotLayout_GB2TygYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(GLADIATOR_BEAST_HOPLOMUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_TYGERIUS, GLADIATOR_BEAST_TYGERIUS },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Secutor end-of-Battle-Phase (layout 382). Turn 3: Laquari attacks the Kuriboh on AI col 0 (AI LP 6500); yes; Secutor is summoned by the effect to row 2 col 0 (Deck: Secutor only). Turn 5: Secutor attacks directly (AI LP 6100); one attack only (BUG1: a Special Summon no longer gets a second attack from unk4). Press B, DOWN, A (Turn end): the end-of-turn prompt comes; yes: Secutor returns to the Deck and Special Summons Laquari (the only other Gladiator Beast in the Deck; count 2, one candidate). Expect: Secutor in the Deck; Laquari on row 2 col 0; AI LP 6100. Two Special Summons are NOT shown (one candidate). */
const struct TimedDuelLayout sScreenshotLayout_GB2SecYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_SECUTOR, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Alexander control (layout 383). Your row 2 col 0: Alexander, placed by the layout (not Special Summoned). AI row 1 col 0: Kuriboh. Your Spell & Trap row col 0: Dark Hole, set face-down. Turn 3 (the layout's first turn): your Dark Hole is activated from the backrow. Expect: Dark Hole destroys Alexander AND the Kuriboh: both in their Graveyards; row 2 and row 1 empty. */
const struct TimedDuelLayout sScreenshotLayout_GB2AlxCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_ALEXANDER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Alexander immune after a tag-out (layout 384). Your row 2 col 0: Laquari. AI row 1: two Kurobohs. Your hand: Dark Hole. Turn 3: Laquari attacks the Kuriboh on col 0; yes: Alexander is summoned by the effect. Expect: Alexander stays on row 2 col 0 when Dark Hole is activated and the Kuriboh on col 1 is destroyed. NOT RUN to the end in the emulator: the key path to place Dark Hole from the hand after the tag-out is not found (the head's keys activate the hand Dark Hole early). */
const struct TimedDuelLayout sScreenshotLayout_GB2AlxYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(DARK_HOLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_ALEXANDER, GLADIATOR_BEAST_ALEXANDER },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Torax end-of-Battle-Phase (layout 385). Turn 3: Laquari attacks the Kuriboh on AI col 0 (AI LP 6500); yes; Torax is summoned by the effect (Deck: one Torax). Turn 5: Torax attacks directly; B, DOWN, A (Turn end): yes at the prompt: Torax returns to the Deck and you draw 1. Expect: Torax in the Deck; your hand holds 1 card (the drawn card); AI LP 5100. */
const struct TimedDuelLayout sScreenshotLayout_GB2TorYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_LAQUARI), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, GLADIATOR_BEAST_TORAX, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* GB2 Torax control (layout 386). Your row 2 col 0: Torax, placed by the layout (no Gladiator Beast summon). AI row empty. The head script attacks directly with Torax (1400). Expect: no end-of-Battle-Phase prompt; Torax stays on row 2 col 0; your hand is empty. */
const struct TimedDuelLayout sScreenshotLayout_GB2TorCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(GLADIATOR_BEAST_TORAX), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* BUG1 plain Special Summon (layout 387): Monster Reborn in your hand revives Flame Swordsman (1800 / 1600) from the AI Graveyard on
 * turn 1 (a vanilla Special Summon: InitMonsterZone marks it unk4 = 2). The AI Deck top is Blue-Eyes x3 (cannot be summoned) and its
 * hand is empty, so the AI turn is quiet. Turn 3: Flame Swordsman attacks the empty AI row directly. Expect: one attack per Battle
 * Phase (AI LP 8000 -> 6200), and no second attack in that Battle Phase (AI LP stays 6200). */
const struct TimedDuelLayout sScreenshotLayout_BUG1PlainSummonYes APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MONSTER_REBORN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { FLAME_SWORDSMAN },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* BUG1 control (layout 388): Flame Swordsman placed by the layout on your row 2 col 0 (no Special Summon, unk4 = 0). Same AI
 * Deck top and empty hand as layout 387. Turn 3: it attacks the empty AI row directly. Expect: one attack per Battle Phase (AI
 * LP 8000 -> 6200), no second attack. */
const struct TimedDuelLayout sScreenshotLayout_BUG1PlainSummonCtl APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 (layouts 389-396): Forbidden Lance, Reptilianne Medusa, Viper and Ancient Gear Soldier proofs; see each comment. */
/* B1 Forbidden Lance (layout 389): your hand holds Forbidden Lance (face-up in the hand). The AI Kuriboh (ATK 300, row 1 col 0) is the only monster on the field. Turn 1: place the Lance (A), then activate it (A) and pick Kuriboh. Expect: the Kuriboh ATK 300 -> 0 until the End Phase (gEffectEotAtkDelta[1][0] = -300, the stat store, read as ATK 0) and the IMMUNE_TO_SPELLS bind on its cell (gEffectBindings); your Graveyard holds the Lance. AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_B1LanceYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(FORBIDDEN_LANCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Forbidden Lance control (layout 390): the same board and keys, but the hand holds Mystical Space Typhoon (no Spell or Trap on the AI side to target, so it cannot be activated). Expect: no UNTIL_EOT change and no bind on Kuriboh (gEffectEotAtkDelta stays 0, gEffectBindings empty); AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_B1LanceCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Reptilianne Medusa (layout 391): Medusa on your row 2 col 0 (ATK 2200); your hand holds Kuriboh (the discard); the AI Kuriboh (ATK 300) on row 1 col 0. Turn 1: open the Effect menu on Medusa, discard the Kuriboh, pick the AI Kuriboh. Expect: the AI Kuriboh reads ATK 0 (gEffectAtkScaleDelta[1][0] = -300) and cannot change position (gEffectMonsterLocks[1][0], CANNOT_CHANGE_POSITION, until it leaves its cell); your Graveyard holds the discarded Kuriboh; AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_B1MedYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(REPTILIANNE_MEDUSA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Reptilianne Medusa control (layout 392): the same hand and AI board, no Medusa on your field. Expect: no effect (the AI Kuriboh keeps ATK 300, no monster lock, no discard); AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_B1MedCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Reptilianne Viper (layout 393): Viper in your hand; the AI Kuriboh on row 1 col 0 at ATK 0 (a stage of -1 on its 300). Turn 1: Normal Summon Viper (A on the card, then A on the row) and pick the AI Kuriboh. Expect: Kuriboh moves to your row 2 (gFixedZones row 2 col 1 holds KURIBOH, face-up); the AI row 1 is empty; AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_B1VipYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK_STAGE(KURIBOH, -1), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(REPTILIANNE_VIPER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Reptilianne Viper control (layout 394): the same hand, the AI Kuriboh at ATK 300 (no stage). Expect: Viper is summoned, but nothing is taken: the AI Kuriboh stays on row 1 col 0 and your row 2 holds only Viper; AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_B1VipCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(REPTILIANNE_VIPER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Ancient Gear Soldier (layout 395): your row 2 col 0 holds Ancient Gear Soldier (ATK 1300); the AI row 0 col 0 holds Mirror Force Set; the AI monster row is empty, so the attack is direct. Turn 3 (after the AI turn 2, quiet: its hand is empty and its Deck top is Blue-Eyes Ultimate Dragon): the Soldier attacks directly. Expect: the AI Mirror Force stays Set on row 0 col 0 (the lock, no activation, no Graveyard entry); AI LP 8000 -> 6700 (the Soldier ATK 1300 as direct damage). */
const struct TimedDuelLayout sScreenshotLayout_B1AgsYes APPEND_RODATA = {
  {
      { TD_SET(MIRROR_FORCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ANCIENT_GEAR_SOLDIER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Ancient Gear Soldier control (layout 396): your row 2 col 0 holds Flame Swordsman (ATK 1800, no attack lock); the same AI Set Mirror Force, empty AI monster row. Turn 3: Flame Swordsman attacks directly. Expect: the AI Mirror Force activates (its card leaves row 0 col 0 for the AI Graveyard) and destroys the Flame Swordsman; AI LP 8000 (no damage). */
const struct TimedDuelLayout sScreenshotLayout_B1AgsCtl APPEND_RODATA = {
  {
      { TD_SET(MIRROR_FORCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Reptilianne Hydra (layouts 397-398): the Synchro Summon proof (Hydra is a Synchro: the procedure stays in C). */
/* B1 Reptilianne Hydra (layout 397): your Extra Deck holds Reptilianne Hydra (Level 6 Synchro); your row 2 holds Formula Synchron (Tuner, Level 2) on col 0 and Mystical Elf (Level 4) on col 1, so the Synchro Summon is available. The AI row 1 holds two face-up 0-ATK monsters (Kuriboh with a stage of -1, on cols 0 and 2) and a Kuriboh at ATK 300 (col 1, not 0 ATK). Your Deck top is Blue-Eyes Ultimate Dragon x2. Turn 1: A on Formula Synchron, the Synchro option, pick Hydra, confirm. Expect: Hydra on your row 2; the two 0-ATK AI monsters destroyed (the 300-ATK Kuriboh stays); your hand holds 2 cards (one for each destroyed monster); AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_B1HydYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK_STAGE(KURIBOH, -1), TD_ATK(KURIBOH), TD_ATK_STAGE(KURIBOH, -1), TD_EMPTY, TD_EMPTY },
      { TD_ATK(FORMULA_SYNCHRON), TD_ATK(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { REPTILIANNE_HYDRA, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B1 Reptilianne Hydra control (layout 398): the same Extra Deck and row 2 (Formula Synchron, Mystical Elf), but the AI row 1 holds three Kuriboh at ATK 300 (none at 0 ATK). Turn 1: the same Synchro Summon. Expect: Hydra on your row 2; no AI monster destroyed; your hand stays empty; AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_B1HydCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_ATK(KURIBOH), TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY },
      { TD_ATK(FORMULA_SYNCHRON), TD_ATK(MYSTICAL_ELF), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { REPTILIANNE_HYDRA, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B2 (layouts 399-406): Aromage Cananga and Bergamot proofs; see each comment. Aromage Jasmine is DEFERRED (no layout). */
/* B2 Cananga (layout 399): your LP 8000 > AI LP 6000, Aromage Cananga face-up on your row 2 col 0; the AI Flame Swordsman (ATK 1800 / DEF 1600) on its row 1 col 0. Turn 1, no keys. Expect: gEffectScanAtkDelta[1][0] = -500 and gEffectScanDefDelta[1][0] = -500 (the AI monster reads 1300 / 1100 in the stat overlay). */
const struct TimedDuelLayout sScreenshotLayout_B2CanYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(AROMAGE_CANANGA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  6000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B2 Cananga control (layout 400): the layout 399 board with your LP 6000 and AI LP 8000 (your LP is not higher). Expect: gEffectScanAtkDelta[1][0] = 0 and gEffectScanDefDelta[1][0] = 0; the AI monster reads 1800 / 1600. */
const struct TimedDuelLayout sScreenshotLayout_B2CanCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(AROMAGE_CANANGA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  6000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B2 Cananga LP gain (layout 401): your LP 8000 > AI LP 6000; Cananga on your row 2 col 0; Spell Absorption face-up in your hand; the AI Mystical Space Typhoon face-up on its row 0 col 0. Turn 1: place Spell Absorption (A), activate it from the backrow (A). It gains 500 LP; Cananga's ON_LP_GAIN targets the AI Spell (pick with A). Expect: the AI backrow empty and the AI hand holds Mystical Space Typhoon (gTurnHands[1] during your turn). */
const struct TimedDuelLayout sScreenshotLayout_B2CanLpYes APPEND_RODATA = {
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(AROMAGE_CANANGA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(SPELL_ABSORPTION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  6000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B2 Cananga LP gain control (layout 402): the layout 401 board without Cananga, same keys. Expect: your LP 8500, the AI Mystical Space Typhoon stays face-up on its row 0 col 0, the AI hand stays empty. */
const struct TimedDuelLayout sScreenshotLayout_B2CanLpCtl APPEND_RODATA = {
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(SPELL_ABSORPTION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  6000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B2 Bergamot LP gain (layout 403): your LP 8000 > AI LP 6000; Bergamot (ATK 2400 / DEF 1800) on your row 2 col 0; Spell Absorption face-up in your hand. Turn 1: place and activate Spell Absorption. Expect: gEffectOppEndAtkDelta[0][0] = 1000 (bytes e8 03), Bergamot reads 3400 / 2800. Press through the AI turn: still 1000 during it, 0 after its End Phase. */
const struct TimedDuelLayout sScreenshotLayout_B2BergLpYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(AROMAGE_BERGAMOT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(SPELL_ABSORPTION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  6000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B2 Bergamot LP gain control (layout 404): the layout 403 keys with no Bergamot on the field. Expect: your LP 8500 and gEffectOppEndAtkDelta all zero. */
const struct TimedDuelLayout sScreenshotLayout_B2BergLpCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_FACEUP(SPELL_ABSORPTION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  6000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B2 Bergamot piercing (layout 405): your LP 8000 > AI LP 6000; Bergamot (ATK 2400) on your row 2 col 0; the AI Kuriboh (DEF 200) face-down in Defense Position on its row 1 col 0 (TD_SET_DEF; a face-up TD_DEF one was in Attack Position in the first run). Turn 1: end the turn; the AI passes; turn 3: attack the Kuriboh with Bergamot. Expect: the AI LP 6000 -> 3800 (2400 - 200 piercing). */
const struct TimedDuelLayout sScreenshotLayout_B2PierceYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(AROMAGE_BERGAMOT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  6000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B2 Bergamot piercing control (layout 406): the layout 405 board with your LP 6000 and AI LP 8000 (not higher), same keys. Expect: the AI LP stays 8000 (the Kuriboh is destroyed, no piercing damage). */
const struct TimedDuelLayout sScreenshotLayout_B2PierceCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(AROMAGE_BERGAMOT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  6000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_ULTIMATE_DRAGON },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
};

/* B3 (layouts 407-413): Flare / Air Neos (legacy stat proofs, both DEFERRED), Thunder End Dragon (Xyz Material cost, converted). Heated Heart, Snake Rain and Level Tuning have no B3 layout (see the B3 notes). */
/* B3 Flare Neos (layout 407): your Flare Neos (base ATK 2500) on your row 2 col 0; Mystical Space Typhoon face-up on the AI backrow row 0 col 0 and on your backrow row 3 col 0 (two Spell/Traps). LP 8000 each. Turn 1. Expect: Flare Neos reads 3300 (legacy dynamic stat, two Spell/Traps). Press through your End Phase: Flare Neos is returned to the Extra Deck (legacy End Phase return). */
const struct TimedDuelLayout sScreenshotLayout_B3FlareYes APPEND_RODATA = {
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_FLARE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* B3 Flare Neos control (layout 408): the layout 407 board with no Spell/Traps. Expect: Flare Neos reads 2500 (no Spell/Traps). */
const struct TimedDuelLayout sScreenshotLayout_B3FlareCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_FLARE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* B3 Air Neos (layout 409): your LP 4000, AI LP 8000; Air Neos (base ATK 2500) on your row 2 col 0. Turn 1. Expect: Air Neos reads 6500 (legacy LP-gap stat). Press through your End Phase: Air Neos returns to your Extra Deck (legacy). */
const struct TimedDuelLayout sScreenshotLayout_B3AirYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_AIR_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  4000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* B3 Air Neos control, LP lower, no Air Neos (layout 410): your LP 4000, AI LP 8000; Flame Swordsman (ATK 1800) on your row 2 col 0. Expect: Flame Swordsman reads 1800 (no Air Neos). */
const struct TimedDuelLayout sScreenshotLayout_B3AirCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  4000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* B3 Air Neos control, LP higher (layout 411): your LP 8000, AI LP 4000; Air Neos on your row 2 col 0. Expect: Air Neos reads 2500 (LP not lower). */
const struct TimedDuelLayout sScreenshotLayout_B3AirHigherCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(ELEMENTAL_HERO_AIR_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  4000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* B3 Thunder End Dragon (layout 412): your Thunder End Dragon on row 2 col 0 with one Xyz Material (Kuriboh, gXyzOverlayIds[0][0][0]); your Reptilianne Gorgon on row 2 col 1; the AI Flame Swordsman on its row 1 col 0. Turn 1. Expect before: gXyzOverlayCount[0][0] = 1 (gXyzOverlayIds[0][0] holds the Kuriboh). Activate its effect (once per turn): the material goes to your Graveyard, and the Flame Swordsman and the Gorgon are destroyed (Thunder End Dragon stays). Expect after: gXyzOverlayCount[0][0] = 0; the AI row 1 and your row 2 col 1 are empty. */
const struct TimedDuelLayout sScreenshotLayout_B3ThunderYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(THUNDER_END_DRAGON), TD_ATK(REPTILIANNE_GORGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { KURIBOH, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* B3 Thunder End Dragon control, no Xyz Material (layout 413): the layout 412 board with no material. Expect: gXyzOverlayCount[0][0] = 0; the effect is not offered (the gate needs one material); the Flame Swordsman and the Gorgon stay. */
const struct TimedDuelLayout sScreenshotLayout_B3ThunderCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(THUNDER_END_DRAGON), TD_ATK(REPTILIANNE_GORGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF2 BEGIN (layouts 414+) */
/* INF2 Heated Heart (layout 414): your Flame Swordsman (ATK 1800) on row 2 col 0; the AI Kuriboh face-up in Defense Position (DEF 200) on its row 1 col 0; H - Heated Heart face-up in your hand. LP 8000 each. Turn 1: place it, activate it, and target the Flame Swordsman. Expect: gEffectEotAtkDelta[0][0] = 500 (the Flame Swordsman reads 2300); gEffectBindings holds the PIERCING bind on it until the End Phase. */
const struct TimedDuelLayout sScreenshotLayout_INF2HeatYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(H_HEATED_HEART), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF2 Heated Heart control, no card in hand (layout 415): the layout 414 board with no Heated Heart. Expect: gEffectEotAtkDelta stays 0; the Flame Swordsman reads 1800; no bind. */
const struct TimedDuelLayout sScreenshotLayout_INF2HeatCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 BEGIN (layouts 416+) */
/* INF3 Test Tiger (layout 416): Test Tiger on your row 2 col 0 (ATK 600), Gladiator Beast Hoplomus on row 2 col 1 (ATK 700), Gladiator Beast Murmillo on top of your Deck. Turn 1: Test Tiger IGNITION: pick Hoplomus. Expect: Test Tiger and nothing else of yours in the GY except Test Tiger; Hoplomus back in the Deck; Murmillo summoned to row 2. */
const struct TimedDuelLayout sScreenshotLayout_INF3TigerYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(TEST_TIGER), TD_ATK(GLADIATOR_BEAST_HOPLOMUS), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { GLADIATOR_BEAST_MURMILLO, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Test Tiger control (layout 417): the layout 416 board with no other Gladiator Beast on your field. Expect: no IGNITION offered; Test Tiger stays on row 2; no Deck summon. */
const struct TimedDuelLayout sScreenshotLayout_INF3TigerCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(TEST_TIGER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { GLADIATOR_BEAST_MURMILLO, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Dark Grepher (layout 418): Dark Grepher on row 2 col 0 (ATK 1700); Dark Magician in your hand (the discard); Dark Magician on top of your Deck (the send). Turn 1: IGNITION, pick the hand card and the Deck card. Expect: the hand Dark Magician and the Deck Dark Magician both in the GY; Dark Grepher stays on row 2. */
const struct TimedDuelLayout sScreenshotLayout_INF3GrepherYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_GREPHER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { DARK_MAGICIAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Dark Grepher control (layout 419): the layout 418 board with no DARK monster in your hand. Expect: no IGNITION offered; the Deck Dark Magician stays on top; the GY is empty. */
const struct TimedDuelLayout sScreenshotLayout_INF3GrepherCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_GREPHER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { DARK_MAGICIAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Convert Contact (layout 420): no monsters on your field; Convert Contact and Neo-Spacian Aqua Dolphin in your hand; Neo-Spacian Grand Mole on top of your Deck. Turn 1: place Convert Contact, activate it, pick the hand and Deck Neo-Spacians. Expect: both Neo-Spacians in the GY; you draw 2 (hand size 2 after the Spell leaves). */
const struct TimedDuelLayout sScreenshotLayout_INF3ContactYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(CONVERT_CONTACT), TD_FACEUP(NEO_SPACIAN_AQUA_DOLPHIN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { NEO_SPACIAN_GRAND_MOLE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Convert Contact control (layout 421): the layout 420 hand and Deck with a monster on your row 2 col 0 (Kuriboh, ATK 300). Expect: Convert Contact cannot be activated (you control a monster); the hand and Deck do not change. */
const struct TimedDuelLayout sScreenshotLayout_INF3ContactCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(CONVERT_CONTACT), TD_FACEUP(NEO_SPACIAN_AQUA_DOLPHIN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { NEO_SPACIAN_GRAND_MOLE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Seraphim Blaster (layout 422): BLOCK PROOF (the card is DEFERRED, legacy; the SCAN block is what runs here). Seraphim Blaster on your row 2 col 0 (ATK 1800); your Tiny Angel on row 2 col 1; an AI Tiny Angel on its row 1 col 0; Mystical Space Typhoon in your hand (the action that runs the scan). Expect: gEffectScanAtkDelta[0][0] = 600 (two other Fairies on the field, your Tiny Angel and the AI Tiny Angel, x 300; the Blaster itself is not counted); the Blaster reads 2400. */
const struct TimedDuelLayout sScreenshotLayout_INF3SeraphimYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SERAPHIM_BLASTER), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Seraphim Blaster control (layout 423): BLOCK PROOF (the card is DEFERRED, legacy; the SCAN block is what runs here). the layout 422 board with a Kuriboh in place of the Blaster. Expect: gEffectScanAtkDelta stays 0 on your row (no Blaster). */
const struct TimedDuelLayout sScreenshotLayout_INF3SeraphimCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Shatiel (layout 424): BLOCK PROOF (the card is DEFERRED, legacy; the SCAN block is what runs here). Shatiel on your row 2 col 0 (ATK 500, DEF 2000); your Tiny Angel on row 2 col 1; an AI Kuriboh on its row 1 col 0; Mystical Space Typhoon in your hand. Expect: gEffectScanAtkDelta[0][0..1] = 400 and gEffectScanDefDelta[0][0..1] = 400 (one other Fairy on your side); the AI Kuriboh unchanged. */
const struct TimedDuelLayout sScreenshotLayout_INF3ShatielYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SHATIEL), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Shatiel control (layout 425): BLOCK PROOF (the card is DEFERRED, legacy; the SCAN block is what runs here). the layout 424 board with a Kuriboh in place of Shatiel. Expect: gEffectScanAtkDelta and gEffectScanDefDelta stay 0 on your row (no Fairy boost). */
const struct TimedDuelLayout sScreenshotLayout_INF3ShatielCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 The A. Forces (layout 426): BLOCK PROOF (the card is DEFERRED, legacy; the SCAN block is what runs here). your Dark Grepher (Warrior, ATK 1700) on row 2 col 0 and Dark Magician (Spellcaster) on row 2 col 1; The A. Forces in your hand. Expect: gEffectScanAtkDelta[0][0] = 400 (Warrior or Spellcaster count 2 x 200); [0][1] = 0 (Dark Magician is not a Warrior); the Grepher reads 2100. */
const struct TimedDuelLayout sScreenshotLayout_INF3AForcesYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_GREPHER), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(THE_A_FORCES), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 The A. Forces control (layout 427): BLOCK PROOF (the card is DEFERRED, legacy; the SCAN block is what runs here). the layout 426 board with Mystical Space Typhoon in your hand instead. Expect: gEffectScanAtkDelta stays 0; the Grepher reads 1700. */
const struct TimedDuelLayout sScreenshotLayout_INF3AForcesCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_GREPHER), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Viper's Rebirth (layout 428): Viper's Rebirth in your hand; your Graveyard holds Reptilianne Viper and Reptilianne Medusa (all Reptile monsters). Turn 1: place and activate it, pick a Graveyard monster on the GY menu. Expect: the picked Reptile is Special Summoned to row 2 and destroyed at your End Phase (peek before and after Turn end). */
const struct TimedDuelLayout sScreenshotLayout_INF3ViperYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(VIPERS_REBIRTH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { REPTILIANNE_VIPER, REPTILIANNE_MEDUSA, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF3 Viper's Rebirth control (layout 429): the layout 428 hand, with Kuriboh (not Reptile) in your Graveyard as well. Expect: the gate refuses (not all monsters in the GY are Reptile-Type): no GY pick, no summon, nothing destroyed. */
const struct TimedDuelLayout sScreenshotLayout_INF3ViperCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(VIPERS_REBIRTH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { REPTILIANNE_VIPER, KURIBOH, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 BEGIN (layouts 430+) */
/* INF4 Gillman stale (layout 430): Spined Gillman on your row 2 col 0 (ATK 1300, Fish: +400) and Serpent Marauder (Fish, ATK 700) on row 2 col 1. AI Dark Magician (ATK 2500) on its row 1 col 0. Turn 1 end; the AI attacks. Expect: the AI destroys Gillman (1700 < 2500); Serpent Marauder reads 700 at once (its +400 is gone). Before the fix the scan row keeps it at +400 (reads 1100) until the next action. */
const struct TimedDuelLayout sScreenshotLayout_INF4GillStaleYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SPINED_GILLMAN), TD_ATK(SERPENT_MARAUDER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Gillman stale control (layout 431): the layout 430 board with Kuriboh (not Fish) in place of Gillman. Expect: the scan row for Serpent Marauder stays 0 at all times (no Gillman, no boost). */
const struct TimedDuelLayout sScreenshotLayout_INF4GillStaleCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_ATK(SERPENT_MARAUDER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Skill Drain vs Gillman (layout 432): the layout 430 board with a face-up Skill Drain on your backrow col 0. Expect: Gillman does not boost Serpent Marauder (scan row 0 at col 1 stays 0; it reads 700). The control is layout 430 (no Skill Drain). */
const struct TimedDuelLayout sScreenshotLayout_INF4SkillDrainGillYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SPINED_GILLMAN), TD_ATK(SERPENT_MARAUDER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(SKILL_DRAIN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Skill Drain vs Green Gadget summon (layout 433): face-up Skill Drain on your backrow col 0; Green Gadget in your hand; Red Gadget on top of your Deck. Turn 1: Normal Summon Green Gadget, answer Yes to the optional trigger. Expect: Red Gadget stays on top of the Deck (not added to hand). */
const struct TimedDuelLayout sScreenshotLayout_INF4SkillDrainGadgetYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(SKILL_DRAIN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(GREEN_GADGET), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { RED_GADGET, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Green Gadget summon control (layout 434): the layout 434 board and hand with no Skill Drain. Expect: Red Gadget is added to your hand from the Deck. */
const struct TimedDuelLayout sScreenshotLayout_INF4GadgetCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(GREEN_GADGET), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { RED_GADGET, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Armageddon Knight (layout 435): Armageddon Knight in your hand (Level 4, no Tribute); Dark Magician (DARK) on top of your Deck. Turn 1: Normal Summon it, answer Yes to the optional trigger, pick Dark Magician. Expect: Dark Magician in your Graveyard; the Deck top is gone. */
const struct TimedDuelLayout sScreenshotLayout_INF4ArmaYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(ARMAGEDDON_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { DARK_MAGICIAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Armageddon Knight control (layout 436): the layout 435 hand with Kuriboh (not DARK) on top of your Deck. Expect: no trigger offered; Kuriboh stays on the Deck top; your Graveyard is empty. */
const struct TimedDuelLayout sScreenshotLayout_INF4ArmaCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(ARMAGEDDON_KNIGHT), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { KURIBOH, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Iofiel (layout 437): Iofiel in your hand; Tiny Angel (Level 1 Fairy) on top of your Deck. Turn 1: Normal Summon Iofiel, pick Tiny Angel from the Deck menu. Expect: Tiny Angel in your Graveyard; Iofiel reads 2000 ATK (1000 + 1000). */
const struct TimedDuelLayout sScreenshotLayout_INF4IofielYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(IOFIEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { TINY_ANGEL, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Iofiel control (layout 438): no Iofiel. Kuriboh (no trigger) in your hand, run with the layout 437 keys. Expect: no Deck send (the Deck is unchanged, the Graveyard empty), no +1000 anywhere (LASTING store and scan row stay 0). Note: the default Deck holds Dancing Elf (Level 1 Fairy), so a Kuriboh-top control would still send Dancing Elf; this control removes Iofiel instead. */
const struct TimedDuelLayout sScreenshotLayout_INF4IofielCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Seraphim Blaster battle (layout 439): Seraphim Blaster (1800) on your row 2 col 0; your Tiny Angel on row 2 col 1; an AI Tiny Angel on its row 1 col 0. The AI attacks with its Tiny Angel (ATK 200 into 200: both Fairies are destroyed, no damage). Expect: scan [0][0] = 600 before the battle (two other Fairies); after the battle it drops to 0 (both counted Fairies destroyed by battle). */
const struct TimedDuelLayout sScreenshotLayout_INF4SeraphimYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SERAPHIM_BLASTER), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Seraphim Blaster control (layout 440): the layout 439 board with Kuriboh (not a Fairy) in place of Seraphim Blaster. Expect: scan [0][0] stays 0 on your row, before and after the battle (the AI Tiny Angel attacks the same way; no Seraphim, no boost). */
const struct TimedDuelLayout sScreenshotLayout_INF4SeraphimCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(KURIBOH), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Shatiel battle (layout 441): Shatiel (500/2000, face-up Defense so the AI cannot destroy it) on your row 2 col 0; your Tiny Angel on row 2 col 1; an AI Happy Lover (Fairy, ATK 800, no effect) on its row 1 col 0 (it cannot destroy Shatiel). The AI attacks your Tiny Angel (600 with the boost). Expect: scan [0][0] = 400 and [0][1] = 400 (ATK and DEF) before the battle; after the battle [0][0] = 0 (the counted Fairy is destroyed by battle). */
const struct TimedDuelLayout sScreenshotLayout_INF4ShatielYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(HAPPY_LOVER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(SHATIEL), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Shatiel control (layout 442): the layout 441 board with Kuriboh (Defense) in place of Shatiel. Expect: scan [0][0] and [0][1] stay 0 before and after the battle (no Fairy boost). */
const struct TimedDuelLayout sScreenshotLayout_INF4ShatielCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(HAPPY_LOVER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(KURIBOH), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 The A. Forces (layout 443): The A. Forces face-up on your backrow col 0; Dark Grepher (Warrior, 1700) on row 2 col 0; Dark Magician (Spellcaster) on row 2 col 1. Expect: scan [0][0] = 400 (Warrior or Spellcaster count 2 x 200); [0][1] = 0 (Dark Magician is not a Warrior); Dark Grepher reads 2100. */
const struct TimedDuelLayout sScreenshotLayout_INF4AForcesYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_GREPHER), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(THE_A_FORCES), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 The A. Forces control (layout 444): the layout 443 board with no Spell on your backrow. Expect: scan [0][0] = 0; Dark Grepher reads 1700. */
const struct TimedDuelLayout sScreenshotLayout_INF4AForcesCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(DARK_GREPHER), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Seraphim Blaster both sides (layout 445): Seraphim Blaster on your row 2 col 0; your Tiny Angel on row 2 col 1; an AI Tiny Angel on its row 1 col 0 (no attack target for the AI Elf). Expect: scan [0][0] = 600 (two other Fairies: your Tiny Angel and the AI one, both sides count). */
const struct TimedDuelLayout sScreenshotLayout_INF4SeraphimBoth APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_ATK(SERAPHIM_BLASTER), TD_ATK(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF4 Iofiel, no Level 1 Fairy (layout 446): Iofiel in your hand; no deck top. Run with --deck-card KURIBOH (the 40 cards are Kuriboh, a Level 1 Fiend), so no Level 1 Fairy is in the Deck. Expect: no Deck send, the Graveyard unchanged, and no +1000 (the LASTING store stays 0; Iofiel reads 1000). */
const struct TimedDuelLayout sScreenshotLayout_INF4IofielNoFairy APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(IOFIEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF5 BEGIN (layouts 447+) */
/* INF5 Pot of Avarice (layout 447): Pot of Avarice in your hand; five monsters in your Graveyard (Dark Magician, Kuriboh, Dancing Elf, Tiny Angel, Armed Ninja). Activate it. Expect: the five monsters are picked and shuffled into your Deck (Deck +5 cards, Graveyard 0 monsters), then you draw 2 (hand +2 net of the Pot). */
const struct TimedDuelLayout sScreenshotLayout_INF5PotYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(POT_OF_AVARICE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DARK_MAGICIAN, KURIBOH, DANCING_ELF, TINY_ANGEL, ARMED_NINJA, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF5 Pot of Avarice control (layout 448): as layout 447 with only four monsters in your Graveyard (the fifth, Armed Ninja, removed). Expect: Pot of Avarice cannot be activated; the Deck, the hand and the Graveyard do not change. */
const struct TimedDuelLayout sScreenshotLayout_INF5PotCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(POT_OF_AVARICE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DARK_MAGICIAN, KURIBOH, DANCING_ELF, TINY_ANGEL, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF5 Pot of Avarice under Necrovalley (layout 449): as layout 447 (Pot in hand; five monsters in your Graveyard) with Necrovalley face-up on your backrow col 0. Expect: Pot of Avarice cannot be activated (its gate refuses while Necrovalley blocks Graveyard moves); GY unchanged, cardsDrawn unchanged, hand unchanged. */
const struct TimedDuelLayout sScreenshotLayout_INF5PotNecro APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(NECROVALLEY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(POT_OF_AVARICE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { DARK_MAGICIAN, KURIBOH, DANCING_ELF, TINY_ANGEL, ARMED_NINJA, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};


/* INF6 BEGIN (layouts 450+) */
/* INF6 Elemental HERO Heat (layout 450): Heat on your row 2 col 0; Elemental HERO Bubbleman on col 1 and Elemental HERO Avian on col 2 (both face-up); Dark Magician on col 3 (not a HERO). Turn 1, no keys. Expect: gEffectScanAtkDelta[0][0] = 600 (3 HEROs x 200, Heat counted); Heat reads 2200. */
const struct TimedDuelLayout sScreenshotLayout_INF6HeatYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_HEAT), TD_FACEUP(ELEMENTAL_HERO_BUBBLEMAN), TD_FACEUP(ELEMENTAL_HERO_AVIAN), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF6 Elemental HERO Heat control (layout 451): Heat alone on your row 2 col 0 with Dark Magician on col 1. Expect: gEffectScanAtkDelta[0][0] = 200 (Heat counts itself only); Heat reads 1800. */
const struct TimedDuelLayout sScreenshotLayout_INF6HeatCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_HEAT), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF6 Golden Homunculus (layout 452): Golden Homunculus face-up on your row 2 col 0 (printed 1500/1500); three of your cards removed from play (Dark Magician, Kuriboh, Tiny Angel). Turn 1, no keys. Expect: gEffectScanAtkDelta[0][0] = 900 and gEffectScanDefDelta[0][0] = 900; the Homunculus reads 2400 / 2400. */
const struct TimedDuelLayout sScreenshotLayout_INF6GoldenYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(GOLDEN_HOMUNCULUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { DARK_MAGICIAN, KURIBOH, TINY_ANGEL, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF6 Golden Homunculus control (layout 453): as layout 462 with nothing removed from play. Expect: both deltas 0; the Homunculus reads its printed 1500 / 1500. */
const struct TimedDuelLayout sScreenshotLayout_INF6GoldenCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(GOLDEN_HOMUNCULUS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF6 Helios - The Primordial Sun (layout 454): Helios face-up on your row 2 col 0; removed from play: your Dark Magician and Kuriboh, the AI Tiny Angel, and your Graveyard card-free. Turn 1, no keys. Expect: gEffectScanAtkDelta[0][0] = 300 and gEffectScanDefDelta[0][0] = 300 (3 monsters x 100); Helios reads 300 / 300. */
const struct TimedDuelLayout sScreenshotLayout_INF6HeliosYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(HELIOS_THE_PRIMORDIAL_SUN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { DARK_MAGICIAN, KURIBOH, CARD_NONE, CARD_NONE }, { TINY_ANGEL, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF6 Helios control (layout 455): as layout 464 with nothing removed from play. Expect: both deltas 0; Helios reads 0 / 0. */
const struct TimedDuelLayout sScreenshotLayout_INF6HeliosCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(HELIOS_THE_PRIMORDIAL_SUN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  0,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};
/* INF6 END */
/* INF7 BEGIN (layouts 456+) */
/* INF7 Victoria IGNITION (layout 456): Victoria face-up on your row 2 col 0; Blue-Eyes White Dragon in the AI Graveyard. Turn 2 (yours). Inputs: wait 900, A, UP UP, A, DOWN RIGHT, A (Effect), then A through the texts and the pick. Expect: Blue-Eyes White Dragon leaves the AI Graveyard and is Special Summoned to your row 2 col 1. */
const struct TimedDuelLayout sScreenshotLayout_INF7VictoriaYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VICTORIA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Victoria control (layout 457): as layout 456 with Kuriboh (not a Dragon) in the AI Graveyard. Expect: no monster is summoned; Victoria stays alone. */
const struct TimedDuelLayout sScreenshotLayout_INF7VictoriaCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VICTORIA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { KURIBOH, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Substitoad IGNITION (layout 458): Substitoad face-up on your row 2 col 0, Dark Magician (the Tribute) on col 1; Treeborn Frog is the top card of your Deck. Turn 2. Expect: Dark Magician is tributed to your Graveyard and Treeborn Frog is Special Summoned from the Deck. */
const struct TimedDuelLayout sScreenshotLayout_INF7SubstitoadYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(SUBSTITOAD), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { TREEBORN_FROG, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Substitoad control (layout 459): as layout 458 with Kuriboh in place of Substitoad (no effect to activate). Expect: no Frog is summoned; Dark Magician stays; nothing is Tributed. */
const struct TimedDuelLayout sScreenshotLayout_INF7SubstitoadCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KURIBOH), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { TREEBORN_FROG, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Substitoad battle (layout 460): Treeborn Frog (ATK 100) face-up on your row 2 col 0 and Substitoad face-up on col 1; AI Summoned Skull (ATK 2500) face-up on its row 1. Turn 2 (yours). Input: wait 900, A (banner), UP UP, A (Frog), A (Attack), A (on the Skull). Expect: the Frog attacks the Skull and is NOT destroyed by battle (Substitoad grants the protection); your LP falls by the ATK difference, same as the control. */
const struct TimedDuelLayout sScreenshotLayout_INF7SubstitoadBattleYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(TREEBORN_FROG), TD_FACEUP(SUBSTITOAD), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Substitoad battle control (layout 461): as layout 460 with Kuriboh in place of Substitoad (col 1). Same input. Expect: the Frog is destroyed by the Skull in battle. */
const struct TimedDuelLayout sScreenshotLayout_INF7SubstitoadBattleCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(TREEBORN_FROG), TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 DEFERRED (legacy) Brave Neos scan (layout 462): Brave Neos face-up on your row 2 col 0; Elemental HERO Bubbleman and Elemental HERO Avian in your Graveyard; Mystical Space Typhoon in your hand. Input: wait 900, A (banner), A (place the Typhoon: the placement is the scan point; a bare layout does not scan). Expect: gEffectScanAtkDelta[0][0] = 200 (2 HEROs x 100); Brave Neos reads 2700. */
const struct TimedDuelLayout sScreenshotLayout_INF7BraveNeosScanYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_BRAVE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { ELEMENTAL_HERO_BUBBLEMAN, ELEMENTAL_HERO_AVIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 DEFERRED (legacy) Brave Neos scan control (layout 463): as layout 462 with Kuriboh and Dark Magician (not HEROs or Neo-Spacians) in your Graveyard. Same input. Expect: gEffectScanAtkDelta[0][0] = 0; Brave Neos reads 2500. */
const struct TimedDuelLayout sScreenshotLayout_INF7BraveNeosScanCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_BRAVE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { KURIBOH, DARK_MAGICIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 DEFERRED (legacy) Brave Neos search (layout 464): Brave Neos face-up on your row 2 col 0 (attacks on turn 2); AI Kuriboh face-up on its row 1 col 0; Neo Space on top of your Deck. Input: wait 900, A, UP UP, A (Attack), A on Kuriboh. Expect: Kuriboh is destroyed by battle; the optional search prompt; Yes adds Neo Space to your hand. */
const struct TimedDuelLayout sScreenshotLayout_INF7BraveNeosSearchYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_BRAVE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { NEO_SPACE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 DEFERRED (legacy) Brave Neos search control (layout 465): as layout 464 with no AI monster, so Brave Neos attacks directly and destroys nothing. Expect: the AI takes 2500 (8000 to 5500); no search prompt; the hand stays empty. */
const struct TimedDuelLayout sScreenshotLayout_INF7BraveNeosSearchCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_BRAVE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { NEO_SPACE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Reaper Scythe equip (layout 466): Guardian Dreadscythe face-up on your row 2 col 0; Reaper Scythe in your hand; three monsters in the Graveyards (two in yours, one in the AI). Turn 1, no keys; place and activate the Scythe. Expect: the Scythe equips to Guardian Dreadscythe; gEffectScanAtkDelta[0][0] = 1500 (3 x 500); Dreadscythe reads 4000. */
const struct TimedDuelLayout sScreenshotLayout_INF7ScytheYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(GUARDIAN_DREADSCYTHE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_SET(REAPER_SCYTHE_DREADSCYTHE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { KURIBOH, DARK_MAGICIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { KURIBOH, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Reaper Scythe control (layout 467): as layout 466 with both Graveyards empty. Expect: gEffectScanAtkDelta[0][0] = 0; Dreadscythe reads its printed 2500. */
const struct TimedDuelLayout sScreenshotLayout_INF7ScytheCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(GUARDIAN_DREADSCYTHE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_SET(REAPER_SCYTHE_DREADSCYTHE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Guardian Dreadscythe IGNITION (layout 468): Guardian Dreadscythe face-up; Reaper Scythe on top of your Deck; three monsters in the Graveyards. Expect: Dreadscythe fetches the Scythe and equips it; the delta is 1500 once (no static stage count on top of the scan). */
const struct TimedDuelLayout sScreenshotLayout_INF7ScytheIgnitionYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(GUARDIAN_DREADSCYTHE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { KURIBOH, DARK_MAGICIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { KURIBOH, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { REAPER_SCYTHE_DREADSCYTHE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 DEFERRED (legacy) Instant Fusion (layout 469): empty monster rows; Instant Fusion in your hand; Flame Swordsman (Level 5 Fusion) in your Extra Deck; 8000 LP. Input: wait 900, A, A (place), A (activate), then A through the texts and the pick. Expect: LP 8000 to 7000; Flame Swordsman Special Summoned to your row 2; it cannot attack; it is destroyed in the End Phase. */
const struct TimedDuelLayout sScreenshotLayout_INF7InstantFusionYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_SET(INSTANT_FUSION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 DEFERRED (legacy) Instant Fusion control (layout 470): as layout 469 with 500 LP. Expect: the card cannot be activated (1000 LP needed); LP stays 500; no monster summoned. */
const struct TimedDuelLayout sScreenshotLayout_INF7InstantFusionCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_SET(INSTANT_FUSION), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  500,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 DEFERRED (no row) Summoner of Illusions FLIP (layout 471): your Summoner of Illusions Set face-down on row 2 col 0 with Dark Magician face-up on col 1 (the tribute, the AI tributes its only candidate); Flame Swordsman in your Extra Deck; the AI Summoned Skull (ATK 2500) on its row 1 col 0. Turn 2: end your turn; the AI attacks. Expect: if the Skull attacks the Summoner, the FLIP triggers; Dark Magician is tributed and Flame Swordsman is Special Summoned, and is destroyed at the End Phase of this turn. */
const struct TimedDuelLayout sScreenshotLayout_INF7SummonerYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(SUMMONER_OF_ILLUSIONS), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 DEFERRED (no row) Summoner of Illusions control (layout 472): as layout 471 with no Dark Magician (no tribute). Expect: the FLIP has no tribute to pick; no Fusion is summoned. */
const struct TimedDuelLayout sScreenshotLayout_INF7SummonerCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(SUMMONER_OF_ILLUSIONS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { FLAME_SWORDSMAN, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Victoria AI path (layout 473): Victoria face-up on the AI row 1 col 0; Blue-Eyes White Dragon in your Graveyard. Input: wait 900, A (banner), B, DOWN, A (turn end), then A through the AI turn. Expect: the AI activates Victoria and Special Summons Blue-Eyes White Dragon from your Graveyard to its row 1. */
const struct TimedDuelLayout sScreenshotLayout_INF7VictoriaAi APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VICTORIA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { BLUE_EYES_WHITE_DRAGON, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Victoria grant (layout 474): the AI controls face-up Victoria (row 1 col 0) and a face-up Tiny Angel (Fairy, row 1 col 1); your Dark Magician (row 2 col 0) can attack on turn 2. Input: wait 900, A (banner), UP UP, A (Dark Magician), A (Attack), RIGHT (cursor to the Tiny Angel), shot, A. Expect: the cursor cannot take the Tiny Angel as a target while Victoria is face-up (its grant), so no attack resolves on it; the AI LP stays 8000. */
const struct TimedDuelLayout sScreenshotLayout_INF7VictoriaGrantYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VICTORIA), TD_FACEUP(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Victoria grant, Victoria as target (layout 475): as layout 474. Input: as 474 but A on Victoria (cursor on col 0). Expect: Victoria can be selected; Dark Magician attacks it (ATK 2500 against 1800), Victoria is destroyed, the AI takes 700 (8000 to 7300). */
const struct TimedDuelLayout sScreenshotLayout_INF7VictoriaGrantVictoria APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VICTORIA), TD_FACEUP(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF7 Victoria grant control (layout 476): as layout 474 with Victoria removed (the AI has only the Tiny Angel). Input: wait 900, A, UP UP, A, A (Attack), then A on the cursor target. Expect: the Tiny Angel is the target (no grant) and is destroyed by Dark Magician (ATK 2500 against 200); the AI takes 2300 (8000 to 5700). */
const struct TimedDuelLayout sScreenshotLayout_INF7VictoriaGrantCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF7 END */
/* INF8 BEGIN (layouts 477+) */
/* INF8 Brave Neos scan (layout 477): Brave Neos face-up on your row 2 col 0; Elemental HERO Bubbleman and Avian in your Graveyard; Mystical Space Typhoon in your hand. Turn 2 (as 462). Input: wait 900, A x5, then A on the Typhoon placement. Expect: Brave Neos stays on the field; gEffectScanAtkDelta[0][0] = 200; Brave Neos reads 2700. */
const struct TimedDuelLayout sScreenshotLayout_INF8BraveNeosScanYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_BRAVE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { ELEMENTAL_HERO_BUBBLEMAN, ELEMENTAL_HERO_AVIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 Brave Neos scan control (layout 478): as layout 477 with Kuriboh and Dark Magician (no HEROs or Neo-Spacians) in your Graveyard. Same input. Expect: gEffectScanAtkDelta[0][0] = 0; Brave Neos reads 2500. */
const struct TimedDuelLayout sScreenshotLayout_INF8BraveNeosScanCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_BRAVE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { KURIBOH, DARK_MAGICIAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 contact return control (layout 479): Elemental HERO Air Neos face-up on your row 2 col 0 (the End Phase return clause); Mystical Space Typhoon in your hand. Turn 2. Expect: Air Neos returns to the Extra Deck at the first turn boundary (its clause). */
const struct TimedDuelLayout sScreenshotLayout_INF8AirNeosReturnCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_AIR_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 Brave Neos battle search (layout 480): Brave Neos face-up on your row 2 col 0 (turn 2, yours); AI Tiny Angel (ATK 200) face-up on its row 1 col 0; Neo Space on top of your Deck. Input: wait 900, A, UP UP, A (Attack), A on Tiny Angel, A (Yes on the prompt). Expect: Tiny Angel is destroyed; the AI takes 2300 (8000 to 5700); the optional search prompt; Yes adds Neo Space to your hand. */
const struct TimedDuelLayout sScreenshotLayout_INF8BraveNeosSearchYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(TINY_ANGEL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_BRAVE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { NEO_SPACE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 Brave Neos battle search control (layout 481): as layout 480 with no AI monster, so Brave Neos attacks directly and destroys nothing. Expect: the AI takes 2500 (8000 to 5500; the GY has no HERO, so ATK 2500); no search prompt; the hand stays empty. */
const struct TimedDuelLayout sScreenshotLayout_INF8BraveNeosSearchCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_BRAVE_NEOS), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { NEO_SPACE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 A Hero Lives (layout 482): A Hero Lives in your hand; no monster on your field; Elemental HERO Bubbleman (Level 4) on top of your Deck. Input: wait 900, then the Spell recipe (scratchpad/inf8/s_ahl_yes.txt). Expect: your LP 8000 to 4000; Bubbleman is Special Summoned to your row 2 col 0. */
const struct TimedDuelLayout sScreenshotLayout_INF8AHeroLivesYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(A_HERO_LIVES), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { ELEMENTAL_HERO_BUBBLEMAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 A Hero Lives control (layout 483): as 482 with Dark Magician face-up on your row 2 col 0. Same input. Expect: no activation; your LP stays 8000; Bubbleman stays in the Deck. */
const struct TimedDuelLayout sScreenshotLayout_INF8AHeroLivesFaceUpCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(A_HERO_LIVES), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { ELEMENTAL_HERO_BUBBLEMAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 A Hero Lives Set control (layout 484): as 482 with a Set Kuriboh (TD_SET: isFaceUp 0, isDefending 0 on the layout) on your row 2 col 0. Same input. Expect: no activation (the Set monster counts as face-up for effects, both in the legacy MonsterIsFaceUp and in EffectZone_IsFaceUpForEffects); your LP stays 8000; the Spell stays on the backrow. */
const struct TimedDuelLayout sScreenshotLayout_INF8AHeroLivesSetCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(A_HERO_LIVES), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { ELEMENTAL_HERO_BUBBLEMAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 Elemental HERO Mariner direct attack (layout 485): Mariner face-up on your row 2 col 0 (Fusion placed by the layout); a face-down Spell (Mirror Force, Set) on your backrow col 0; Kuriboh face-up on the AI row 1 col 0. Turn 2 (yours). Input: wait 900, A, UP UP, A (Mariner), A (Attack), RIGHT (to the empty AI zone), A. Expect: the attack is a direct attack (the AI row 1 col 1 is empty); the AI takes 1400 (8000 to 6600). */
const struct TimedDuelLayout sScreenshotLayout_INF8MarinerDirectYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_MARINER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MIRROR_FORCE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 Elemental HERO Mariner control (layout 486): as 485 with no card on your backrow. Same input. Expect: no direct attack is allowed (the AI has a monster); the RIGHT target is refused, and the AI LP stays 8000. */
const struct TimedDuelLayout sScreenshotLayout_INF8MarinerDirectCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_MARINER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 Boot Up Soldier Dread Dynamo (layout 487): Boot Up Soldier face-up on your row 2 col 0; Green Gadget face-up on col 1; Mystical Space Typhoon in your hand. Turn 2. Input: as 462 (wait 900, A x4 to place the Typhoon, then read). Expect: gEffectScanAtkDelta[0][0] = 2000; Boot Up reads its printed ATK + 2000. */
const struct TimedDuelLayout sScreenshotLayout_INF8BootUpGadgetYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BOOT_UP_SOLDIER_DREAD_DYNAMO), TD_FACEUP(GREEN_GADGET), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 Boot Up Soldier control (layout 488): as 487 with Dark Magician (not a Gadget) in place of Green Gadget. Same input. Expect: gEffectScanAtkDelta[0][0] = 0. */
const struct TimedDuelLayout sScreenshotLayout_INF8BootUpGadgetCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BOOT_UP_SOLDIER_DREAD_DYNAMO), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF8 Boot Up Soldier alone (layout 489): Boot Up face-up on your row 2 col 0 and nothing else on your field; Mystical Space Typhoon in your hand. Same input. Expect: gEffectScanAtkDelta[0][0] = 0 (the card does not count itself). */
const struct TimedDuelLayout sScreenshotLayout_INF8BootUpAloneCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BOOT_UP_SOLDIER_DREAD_DYNAMO), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF8 END */

/* INF9 BEGIN (layouts 490+) */
/* INF9 Atlantean Attack Squad (layout 490): Atlantean Attack Squad face-up on your row 2 col 0; Atlantean Marksman (Sea Serpent, WATER) face-up on col 1; Mystical Space Typhoon in your hand. Turn 2 (yours). Input: wait 900, A x4 (place the Typhoon, the scan runs). Expect: gEffectScanAtkDelta[0][0] = 800 (0x320); the Squad reads 1400 + 800 = 2200. */
const struct TimedDuelLayout sScreenshotLayout_INF9AtlanteanYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ATLANTEAN_ATTACK_SQUAD), TD_FACEUP(ATLANTEAN_MARKSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Atlantean Attack Squad control (layout 491): as 490 with Kuriboh (not a Fish, Sea Serpent or Aqua) in place of the Marksman. Same input. Expect: gEffectScanAtkDelta[0][0] = 0; the Squad reads 1400. */
const struct TimedDuelLayout sScreenshotLayout_INF9AtlanteanCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ATLANTEAN_ATTACK_SQUAD), TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Morphtronic Bind (layout 492): your Morphtronic Celfon (Level 1, ATK 100) face-up on row 2 col 0; Morphtronic Bind Set on your backrow col 0; AI Blue-Eyes White Dragon (Level 8, ATK 3000) face-up on its row 1 col 0. Turn 2 (yours). Input: wait 900, then End Turn (B, DOWN, A), then read the AI turn. Expect: the Bind flips at the AI turn start and the Level 8 Dragon cannot attack: your Celfon stays on row 2 col 0. */
const struct TimedDuelLayout sScreenshotLayout_INF9BindYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORPHTRONIC_CELFON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(MORPHTRONIC_BIND), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Morphtronic Bind control (layout 493): as 492 with no Bind on your backrow. Same input. Expect: the AI Dragon attacks and destroys your Celfon (row 2 col 0 becomes empty). */
const struct TimedDuelLayout sScreenshotLayout_INF9BindCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(MORPHTRONIC_CELFON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Captain Gold hand (layout 494): Elemental HERO Captain Gold in your hand; Skyscraper on top of your Deck; no field card. Turn 2 (yours). Input: as the Charm hand ignition (wait 900, A on the hand card, then the Yes prompt). Expect: Captain Gold goes to your Graveyard; Skyscraper is in your hand (hand slot 0). */
const struct TimedDuelLayout sScreenshotLayout_INF9CaptainHandYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(ELEMENTAL_HERO_CAPTAIN_GOLD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { SKYSCRAPER, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Captain Gold hand control (layout 495): as 494 with Dark Magician on top of your Deck (no Skyscraper in the Deck). Same input. Expect: no activation; Captain Gold stays in hand; the Deck top stays Dark Magician. */
const struct TimedDuelLayout sScreenshotLayout_INF9CaptainHandCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(ELEMENTAL_HERO_CAPTAIN_GOLD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { DARK_MAGICIAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Captain Gold field destroy (layout 496): Captain Gold face-up on your row 2 col 0; Mystical Space Typhoon in your hand (the scan action); no Skyscraper active. Turn 2. Input: wait 900, A x4 (place the Typhoon). Expect: Captain Gold is destroyed (row 2 col 0 empty; Graveyard holds it). */
const struct TimedDuelLayout sScreenshotLayout_INF9CaptainFieldYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_CAPTAIN_GOLD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Captain Gold field control (layout 497): as 496 with the Skyscraper field active (gDuel.field = FIELD_CUSTOM_SKYSCRAPER). Same input. Expect: Captain Gold stays face-up on row 2 col 0. */
const struct TimedDuelLayout sScreenshotLayout_INF9CaptainFieldCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(ELEMENTAL_HERO_CAPTAIN_GOLD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_CUSTOM_SKYSCRAPER,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Captain Gold Set control (layout 498): as 496 with Captain Gold Set face-down in Defense Position (TD_SET_DEF: isFaceUp 0, isDefending 1) on row 2 col 0. Same input. Expect: no destroy (the PERMANENT row needs a face-up card, as the legacy); Captain Gold stays on row 2 col 0. */
const struct TimedDuelLayout sScreenshotLayout_INF9CaptainSetCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(ELEMENTAL_HERO_CAPTAIN_GOLD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Cybernetic Magician (layout 499): Cybernetic Magician face-up on your row 2 col 0 (ATK 2400); AI Blue-Eyes White Dragon (ATK 3000) face-up on its row 1 col 0; Mystical Space Typhoon in your hand (the discard). Turn 2. Input: as the monster IGNITION (scratchpad/inf9/cyber_yes.txt). Expect: the discard, then the Dragon is the target: its ATK is 2000 until the End Phase (gEffectEotAtkDelta[1][0] = -1000, 0xFC18). */
const struct TimedDuelLayout sScreenshotLayout_INF9CyberneticYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(CYBERNETIC_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MYSTICAL_SPACE_TYPHOON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Cybernetic Magician control (layout 500): as 499 with an empty hand (no discard). Same input. Expect: no IGNITION offered; gEffectEotAtkDelta stays 0; the Dragon keeps 3000. */
const struct TimedDuelLayout sScreenshotLayout_INF9CyberneticCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(CYBERNETIC_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Moray of Greed (layout 501): Moray of Greed in your hand; Neo-Spacian Aqua Dolphin and Atlantean Marksman (both WATER monsters) in your hand; Dark Magician, Kuriboh and Mystical Space Typhoon on top of your Deck. Turn 2. Input: as the Spell from hand (scratchpad/inf9/moray_yes.txt). Expect: the two WATER monsters go into the Deck, you draw 3 (Dark Magician, Kuriboh, Typhoon in hand), Moray of Greed is in the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_INF9MorayYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MORAY_OF_GREED), TD_FACEUP(NEO_SPACIAN_AQUA_DOLPHIN), TD_FACEUP(ATLANTEAN_MARKSMAN), TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { DARK_MAGICIAN, KURIBOH, MYSTICAL_SPACE_TYPHOON },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 Moray of Greed control (layout 502): as 501 with Kuriboh (not WATER) in place of the Atlantean Marksman, so one WATER monster. Same input. Expect: Moray of Greed cannot be activated; the hand and Deck stay as placed. */
const struct TimedDuelLayout sScreenshotLayout_INF9MorayCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(MORAY_OF_GREED), TD_FACEUP(NEO_SPACIAN_AQUA_DOLPHIN), TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { DARK_MAGICIAN, MYSTICAL_SPACE_TYPHOON, BLUE_EYES_WHITE_DRAGON },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  {
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
    { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  },
};

/* INF9 END */







/* INF10 BEGIN (layouts 503+) */
/* INF10 Evil HERO Adusted Gold search (layout 503): Adusted Gold in your hand; Dark Calling and Dark Fusion on top of your Deck (Dark Calling first). Turn 2 (yours). Input: as the hand ignition (scratchpad/inf10/ag_yes.txt). Expect: Adusted Gold discarded (Graveyard); the menu lists Dark Fusion first; Dark Fusion is in your hand (slot 0). */
const struct TimedDuelLayout sScreenshotLayout_INF10AdustedSearchYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(EVIL_HERO_ADUSTED_GOLD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { DARK_CALLING, DARK_FUSION, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Evil HERO Adusted Gold search control (layout 504): as 503 with Dark Magician and Kuriboh on top of your Deck (no Dark Fusion or related card). Same input. Expect: no activation; Adusted Gold stays in hand; Deck top unchanged. */
const struct TimedDuelLayout sScreenshotLayout_INF10AdustedSearchCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(EVIL_HERO_ADUSTED_GOLD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { DARK_MAGICIAN, KURIBOH, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Evil HERO Adusted Gold attack (layout 505): Adusted Gold face-up on your row 2 col 0; AI row empty; you control no Fusion Monster. Turn 2 (yours). Input: the attack cursor (scratchpad/inf10/ag_atk.txt). Expect: no attack offered for Adusted Gold; AI LP stays 8000. */
const struct TimedDuelLayout sScreenshotLayout_INF10AdustedAtkNoFusion APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(EVIL_HERO_ADUSTED_GOLD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Evil HERO Adusted Gold attack control (layout 506): as 505 with Flame Swordsman (a Fusion Monster) face-up on your row 2 col 1. Same input. Expect: Adusted Gold can attack; the AI takes 2100 (LP 8000 to 5900). */
const struct TimedDuelLayout sScreenshotLayout_INF10AdustedAtkFusion APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(EVIL_HERO_ADUSTED_GOLD), TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Backfire (layout 507): Backfire face-up on your backrow col 0; Flame Swordsman (FIRE, ATK 1800) face-up on your row 2 col 0; Blue-Eyes White Dragon (ATK 3000) face-up on the AI row 1 col 0. Turn 2 (yours). Input: the attack cursor (scratchpad/inf10/atk_yes.txt). Expect: Flame Swordsman attacks and is destroyed by battle (a destroyed FIRE monster you control); Backfire fires: AI LP 8000 to 7500 (the AI's Dragon only takes no damage); your LP falls by the battle damage 1200 (6800). */
const struct TimedDuelLayout sScreenshotLayout_INF10BackfireBattleYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BACKFIRE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Backfire tribute control (layout 508): as 507 with Summoned Skull (Level 6, one tribute) in your hand, no AI monster, and no attack. Input: the monster summon from hand (Summoned Skull, tribute Flame Swordsman; scratchpad/inf10/tribute_yes.txt). Expect: Flame Swordsman is tributed (not destroyed) and goes to your Graveyard; Backfire does not fire; AI LP stays 8000. */
const struct TimedDuelLayout sScreenshotLayout_INF10BackfireTributeCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BACKFIRE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Backfire AI FIRE control (layout 509): Backfire face-up on your backrow col 0; your Blue-Eyes White Dragon (ATK 3000) face-up on your row 2 col 0; the AI's Flame Swordsman (FIRE, ATK 1800) face-up on the AI row 1 col 0. Same attack input as 507. Expect: the AI's Flame Swordsman is destroyed by battle; your Backfire does not fire (it reads only your own FIRE monsters); AI LP 8000 to 6800 (the battle damage only). */
const struct TimedDuelLayout sScreenshotLayout_INF10BackfireAiFireCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BACKFIRE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Snake Whistle (layout 510): Snake Whistle Set on your backrow col 0; Venom Cobra (Level 4 Reptile, ATK 100) face-up on your row 2 col 0; Blue-Eyes White Dragon (ATK 3000) face-up on the AI row 1 col 0; Reptilianne Viper (Level 2 Reptile) on top of your Deck. Turn 2 (yours). Input: the attack cursor (scratchpad/inf10/atk_yes.txt), then the Snake Whistle prompt (Yes). Expect: Venom Cobra is destroyed by battle; the optional prompt; Yes Special Summons Reptilianne Viper to your row 2; Snake Whistle is in your Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_INF10SnakeWhistleYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VENOM_COBRA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(SNAKE_WHISTLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { REPTILIANNE_VIPER, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Snake Whistle AI Reptile control (layout 511): Snake Whistle Set on your backrow col 0; your Blue-Eyes White Dragon (ATK 3000) face-up on your row 2 col 0; the AI's Venom Cobra (Reptile, ATK 100) face-up on the AI row 1 col 0; Reptilianne Viper on top of your Deck. Same attack input as 510. Expect: the AI's Venom Cobra is destroyed; no Snake Whistle prompt; your Deck top stays Reptilianne Viper; Snake Whistle stays Set. */
const struct TimedDuelLayout sScreenshotLayout_INF10SnakeWhistleAiCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VENOM_COBRA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(SNAKE_WHISTLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { REPTILIANNE_VIPER, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Snake Whistle tribute control (layout 512): Snake Whistle Set on your backrow col 0; Venom Cobra face-up on your row 2 col 0; Summoned Skull in your hand; Reptilianne Viper on top of your Deck. Input: the monster summon from hand (Summoned Skull, tribute Venom Cobra; scratchpad/inf10/tribute_yes.txt). Expect: Venom Cobra is tributed (not destroyed); no Snake Whistle prompt; Reptilianne Viper stays on your Deck top. */
const struct TimedDuelLayout sScreenshotLayout_INF10SnakeWhistleTributeCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(VENOM_COBRA), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(SNAKE_WHISTLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(SUMMONED_SKULL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { REPTILIANNE_VIPER, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Gravekeeper's Nobleman defender (layout 513): your Gravekeeper's Nobleman face-down in Defense Position (TD_SET_DEF) on your row 2 col 0; the AI's Blue-Eyes White Dragon (ATK 3000) face-up on the AI row 1 col 0; Gravekeeper's Spy on top of your Deck. Turn 2 (yours). Input: as 493 (End Turn: B, B, DOWN, A; then A presses through the AI turn; the AI attacks face-down Defense monsters). Expect: the Dragon attacks the Nobleman; the Nobleman is destroyed as the defender and sent to your Graveyard; the optional prompt (A = Yes) Special Summons Gravekeeper's Spy face-down in Defense on your row 2. */
const struct TimedDuelLayout sScreenshotLayout_INF10NobleDefenderYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(GRAVEKEEPERS_NOBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF10 Gravekeeper's Nobleman attacker (layout 514): as 513 with no AI turn: your Nobleman attacks the AI's Blue-Eyes White Dragon in your turn and is destroyed as the attacker. Input: the attack cursor (scratchpad/inf10/atk_yes2.txt). Expect: the Nobleman is destroyed (sent to your Graveyard), and no Special Summon: Gravekeeper's Spy stays on your Deck top (the text says only when attacked, so the attacker's loss does not fire; the legacy fired here). */
const struct TimedDuelLayout sScreenshotLayout_INF10NobleAttackerCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(GRAVEKEEPERS_NOBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF10 END */

/* INF11 BEGIN (layouts 515+) */
/* INF11 Backfire Set control (layout 515): Backfire is Set (face-down) on your backrow col 0; Flame Swordsman (FIRE, ATK 1800) face-up on your row 2 col 0; the AI Blue-Eyes White Dragon (ATK 3000) face-up on the AI row 1 col 0. Turn 2 (yours). Input: the attack cursor (scratchpad/inf10/atk_yes.txt, extended: the Backfire prompt needs six more A presses after the battle; scratchpad/inf11/bf_yes.txt). Expect: Flame Swordsman is destroyed by battle; a face-down Backfire does not fire: AI LP stays 8000; your LP falls by 1200 (6800). */
const struct TimedDuelLayout sScreenshotLayout_INF11BackfireSetCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(BACKFIRE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF11 Snake Whistle non-Reptile control (layout 516): Snake Whistle is Set on your backrow col 0; Flame Swordsman (FIRE, not a Reptile, ATK 1800) face-up on your row 2 col 0; the AI Blue-Eyes White Dragon (ATK 3000) face-up on the AI row 1 col 0; Reptilianne Viper (Level 2 Reptile) on top of your Deck. Turn 2 (yours). Input: the attack cursor, then the same extended presses as layout 515 (scratchpad/inf11/bf_yes.txt). Expect: Flame Swordsman is destroyed; no Snake Whistle prompt; Reptilianne Viper stays on your Deck top; Snake Whistle stays Set. */
const struct TimedDuelLayout sScreenshotLayout_INF11SnakeWhistleFsCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(SNAKE_WHISTLE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { REPTILIANNE_VIPER, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF11 Backfire Set flip (layout 517): Backfire is Set on your backrow col 0; no monsters on either side; Blue-Eyes Ultimate Dragon on top of the AI Deck (the AI draws it; it cannot be summoned), AI hand empty. Turn 2 (yours). Input: End Turn (B, B, DOWN, A), then A through the AI turn (scratchpad/inf11/flip_yes.txt). Expect: at the AI turn start Backfire turns face-up (a continuous trap, flipped as the legacy did); AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_INF11BackfireFlip APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(BACKFIRE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF11 END */

/* INF12 BEGIN (layouts 518+) */
/* INF12 Poison of the Old Man, human 1st effect (layout 518): Poison of the Old Man is Set on your backrow col 0; no monsters on either side; Blue-Eyes Ultimate Dragon on top of the AI Deck (the AI cannot summon it). Turn 2 (yours). Input: A on the Set card, A (Activate), then A at the prompt (1st effect). Expect: your LP 9200 (+1200), AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_INF12PoisonYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(POISON_OF_THE_OLD_MAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF12 Poison of the Old Man, human 2nd effect (layout 519): as layout 518. Input: A on the Set card, A (Activate), DOWN, A at the prompt (2nd effect). Expect: AI LP 7200 (-800), your LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_INF12PoisonSecond APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(POISON_OF_THE_OLD_MAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF12 Poison of the Old Man no-activation control (layout 520): as layout 518. Input: none on the card (B to leave the menu). Expect: both LP 8000; Poison of the Old Man stays Set. */
const struct TimedDuelLayout sScreenshotLayout_INF12PoisonCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(POISON_OF_THE_OLD_MAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF12 Poison of the Old Man, AI turn (layout 521): Poison of the Old Man is Set on the AI backrow col 0; no monsters on either side; Blue-Eyes Ultimate Dragon on top of the AI Deck, AI hand empty. Turn 1 is yours (End Turn). Input: End Turn (B, B, DOWN, A), then A through the AI turn. Expect: the AI activates Poison of the Old Man and takes branch 2: your LP 7200 (-800); AI LP 8000. */
const struct TimedDuelLayout sScreenshotLayout_INF12PoisonAi APPEND_RODATA = {
  {
      { TD_SET(POISON_OF_THE_OLD_MAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF12 Gravekeeper's Nobleman face-up Defense probe (layout 522): your Nobleman face-up in Defense Position (TD_DEF) on your row 2 col 0; the AI Blue-Eyes White Dragon (ATK 3000) face-up on the AI row 1 col 0; Blue-Eyes Ultimate Dragon on top of the AI Deck. Turn 1 is yours (End Turn). Input: as layout 513 (B, B, DOWN, A, then A presses through the AI turn). Expect: the AI turn attack outcome, to tell whether the face-up Defense Nobleman is destroyed by the Dragon (ATK 3000). */
const struct TimedDuelLayout sScreenshotLayout_INF12NobleFaceUpDef APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_DEF(GRAVEKEEPERS_NOBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF12 Kuriboh face-down Defense control (layout 523): as layout 513, but your Kuriboh (DEF 300) is face-down in Defense Position (TD_SET_DEF) on your row 2 col 0 instead of the Nobleman. Turn 1 is yours (End Turn). Input: as layout 513. Expect: the AI Dragon attacks the face-down Kuriboh; compare the outcome with layout 513 (the Nobleman case). */
const struct TimedDuelLayout sScreenshotLayout_INF12KuribohSetDef APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF12 Gravekeeper's Nobleman Attack Position probe (layout 524): your Nobleman face-up in Attack Position (ATK 1000) on your row 2 col 0; the AI Blue-Eyes White Dragon (ATK 3000) face-up on the AI row 1 col 0; Gravekeeper's Spy on top of your Deck. Turn 1 is yours (End Turn). Input: as layout 513. Expect: the AI Dragon attacks the Nobleman; the Nobleman is destroyed as the defender (sent to your Graveyard); then the optional prompt (A = Yes) for the Spy. */
const struct TimedDuelLayout sScreenshotLayout_INF12NobleAtkPos APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(GRAVEKEEPERS_NOBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF12 END */

/* INF13 BEGIN (layouts 525+) */
/* INF13 Gravekeeper's Nobleman defender, Yes (layout 525): your Nobleman is face-down in Defense Position (TD_SET_DEF) on your row 2 col 0; the AI Flame Swordsman (FIRE, ATK 1800, not LIGHT) face-up on the AI row 1 col 0; Gravekeeper's Spy on top of your Deck; the AI hand is empty and Blue-Eyes Ultimate Dragon is on top of the AI Deck. Observed: the layout starts in the AI turn (the banner shows no name), then your turn follows. Input: A presses through the AI turn; at the Spy prompt A (Yes) (the Deck menu did not open: one candidate). Expect: the Flame Swordsman destroys the Nobleman; the prompt appears; Yes Special Summons Gravekeeper's Spy face-down in Defense Position on your row 2. */
const struct TimedDuelLayout sScreenshotLayout_INF13NobleDefYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(GRAVEKEEPERS_NOBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Gravekeeper's Nobleman defender, No (layout 526): as layout 525. Input: as layout 525, but at the prompt DOWN, A (No). Expect: the Nobleman is destroyed; no prompt is answered yes; Gravekeeper's Spy stays on your Deck top; no Special Summon. */
const struct TimedDuelLayout sScreenshotLayout_INF13NobleDefNo APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(GRAVEKEEPERS_NOBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Gravekeeper's Nobleman attacker control (layout 527): your Nobleman is face-up in Attack Position (ATK 1000) on your row 2 col 0 and attacks the AI Flame Swordsman (ATK 1800, face-up on the AI row 1 col 0) in your turn; Gravekeeper's Spy on top of your Deck. Input: the attack cursor (scratchpad/inf11/bf_yes.txt, the same A and UP presses). Expect: the Nobleman is destroyed as the attacker; no prompt; Gravekeeper's Spy stays on your Deck top (the text needs the defender case). */
const struct TimedDuelLayout sScreenshotLayout_INF13NobleAttackerCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(GRAVEKEEPERS_NOBLEMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Non-Gravekeeper defender control (layout 528): your Kuriboh (DEF 300) is face-down in Defense Position (TD_SET_DEF) on your row 2 col 0 instead of the Nobleman; the AI Flame Swordsman (ATK 1800) face-up on the AI row 1 col 0; Gravekeeper's Spy on top of your Deck. Input: as layout 525 (A presses through the AI turn). Expect: the Kuriboh is destroyed by the Flame Swordsman; no prompt; Gravekeeper's Spy stays on your Deck top. */
const struct TimedDuelLayout sScreenshotLayout_INF13NobleNonGkCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { GRAVEKEEPERS_SPY, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Overflowing Treasure, both hands (layout 529): Overflowing Treasure face-up in your hand (index 0) with Kuriboh and Dark Magician; the AI hand holds Kuriboh and Dark Magician; your Flame Swordsman (ATK 1800, FIRE) face-up on your row 2 col 0; no AI monsters. Turn 1 is yours. Input: place (A), activate (A), then pick the Flame Swordsman with the cursor (A). Expect: the Spell is not counted: 4 hand cards (2 + 2) give +2000 ATK until the End Phase (gEffectEotAtkDelta[0][0] = 2000, gEffectEotDefDelta all 0). */
const struct TimedDuelLayout sScreenshotLayout_INF13OverflowYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(OVERFLOWING_TREASURE), TD_FACEUP(KURIBOH), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KURIBOH), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Overflowing Treasure, our hand only (layout 530): as layout 529, but your hand holds Overflowing Treasure and Kuriboh and the AI hand is empty. Input: as layout 529. Expect: 1 card in hand gives +500 ATK (gEffectEotAtkDelta[0][0] = 500). */
const struct TimedDuelLayout sScreenshotLayout_INF13OverflowOurOnly APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(OVERFLOWING_TREASURE), TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Overflowing Treasure, AI hand only (layout 531): as layout 529, but your hand holds only Overflowing Treasure and the AI hand holds Kuriboh and Dark Magician. Input: as layout 529. Expect: the AI hand counts (2 cards, +1000 ATK), the Spell does not (gEffectEotAtkDelta[0][0] = 1000). */
const struct TimedDuelLayout sScreenshotLayout_INF13OverflowAiOnly APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(OVERFLOWING_TREASURE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KURIBOH), TD_FACEUP(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Overflowing Treasure, face-down monster (layout 532): your Flame Swordsman is face-down in Defense Position (TD_SET_DEF) on your row 2 col 0; your hand holds Overflowing Treasure and Kuriboh; the AI hand is empty. Input: as layout 529. Expect: the face-down monster is a valid pick (the legacy allowed it); gEffectEotAtkDelta[0][0] = 500 and gEffectEotDefDelta[0][0] = 0. */
const struct TimedDuelLayout sScreenshotLayout_INF13OverflowFaceDown APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET_DEF(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(OVERFLOWING_TREASURE), TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Overflowing Treasure, no monster control (layout 533): no monsters on either side; your hand holds Overflowing Treasure; the AI hand holds Kuriboh. Input: place (A), then A on the card. Expect: the Spell cannot be activated (it stays in your hand); gEffectEotAtkDelta stays all 0. */
const struct TimedDuelLayout sScreenshotLayout_INF13OverflowNoTarget APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(OVERFLOWING_TREASURE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 Overflowing Treasure, AI activates (layout 534): the AI hand holds Overflowing Treasure and Kuriboh; the AI Flame Swordsman (ATK 1800) face-up on the AI row 1 col 0; your hand holds Kuriboh; no monsters of yours. Turn order as the layout starts. Input: End Turn, then A presses through the AI turn. Result (parity probe, not a proof): the AI summoned its Kuriboh and never activated Overflowing Treasure in 20 presses; the legacy build gave the same result (no AI activation, Spell stays in the AI hand). */
const struct TimedDuelLayout sScreenshotLayout_INF13OverflowAi APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(OVERFLOWING_TREASURE), TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF13 END */

/* INF14 BEGIN (layouts 535+) */
/* INF14 Destiny Draw, human discard choice (layout 535): Destiny Draw face-up in hand col 0; Destiny HERO - Defender in hand col 1; Destiny HERO - Disk Commander in hand col 2; no monsters on either side. Deck top: Dark Magician, Kuriboh, Flame Swordsman. Turn 2 (yours). Input: A on Destiny Draw, A (activate), then DOWN, A at the discard menu (Disk Commander). Expect: Disk Commander to the Graveyard; Defender stays in hand; Dark Magician and Kuriboh drawn; Destiny Draw to the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_INF14DestinyDrawYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(DESTINY_DRAW), TD_FACEUP(DESTINY_HERO_DEFENDER), TD_FACEUP(DESTINY_HERO_DISK_COMMANDER), TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { DARK_MAGICIAN, KURIBOH, FLAME_SWORDSMAN },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Destiny Draw no-target control (layout 536): Destiny Draw face-up in hand col 0; Kuriboh in hand col 1; no monsters. Deck top: Dark Magician, Kuriboh, Flame Swordsman. Turn 2 (yours). Input: A on Destiny Draw, then A (activate). Expect: no activation (the Spell stays in hand, no discard, no draw). */
const struct TimedDuelLayout sScreenshotLayout_INF14DestinyDrawCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(DESTINY_DRAW), TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { DARK_MAGICIAN, KURIBOH, FLAME_SWORDSMAN },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Destiny HERO - Dunker (layout 537): Dunker face-up Attack on your row 2 col 0; Destiny HERO - Defender in hand col 0; Kuriboh in hand col 1. Turn 2 (yours). Input: A on the Dunker, A (monster menu), DOWN, RIGHT (Effect), A (the hand pick). Expect: Defender to the Graveyard; AI LP 8000 to 7500. */
const struct TimedDuelLayout sScreenshotLayout_INF14DunkerYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(DESTINY_HERO_DUNKER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(DESTINY_HERO_DEFENDER), TD_FACEUP(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Destiny HERO - Dunker once per turn (layout 538): as layout 537, but Destiny HERO - Disk Commander is in hand col 1 too. Input: as layout 537, then the Effect a second time. Expect: the first use takes 500 LP (AI LP 7500); the second use is refused (no second discard, LP unchanged). */
const struct TimedDuelLayout sScreenshotLayout_INF14DunkerOnce APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(DESTINY_HERO_DUNKER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(DESTINY_HERO_DEFENDER), TD_FACEUP(DESTINY_HERO_DISK_COMMANDER), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Cyber Laser Dragon (layout 539): Cyber Laser Dragon face-up Attack on your row 2 col 0; Blue-Eyes White Dragon (ATK 3000) face-up Attack on the AI row 1 col 0. Turn 2 (yours). Input: A on the Laser, A (monster menu), DOWN, RIGHT (Effect), A (confirm the target). Expect: Blue-Eyes White Dragon destroyed (AI Graveyard). */
const struct TimedDuelLayout sScreenshotLayout_INF14LaserYes APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(CYBER_LASER_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Cyber Laser Dragon monsters-only control (layout 540): Cyber Laser Dragon face-up on your row 2 col 0; the AI Flame Swordsman (ATK 1800) face-up on the AI row 1 col 0; the AI face-up Pot of Greed on its backrow col 0. Turn 2 (yours). Input: as layout 539. Expect: no Effect target: the Laser cannot destroy the Flame Swordsman (ATK 1800) and the face-up Spell is not a target; both AI cards stay. */
const struct TimedDuelLayout sScreenshotLayout_INF14LaserCtl APPEND_RODATA = {
  {
      { TD_FACEUP(POT_OF_GREED), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(FLAME_SWORDSMAN), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(CYBER_LASER_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Gravekeeper's Stele under Necrovalley (layout 541): Necrovalley face-up on your backrow col 0; Gravekeeper's Stele in hand col 0; Gravekeeper's Spy and Gravekeeper's Nobleman in your Graveyard. Turn 2 (yours). Input: A on the Stele, A (activate). Expect: Spy and Nobleman both added to your hand; the Stele to the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_INF14SteleNecro APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(NECROVALLEY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(GRAVEKEEPERS_STELE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { GRAVEKEEPERS_SPY, GRAVEKEEPERS_NOBLEMAN, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Salvage under Necrovalley (layout 542): as layout 541, but Salvage is in hand instead of the Stele; the Graveyard holds Jellyfish and Toad Master (WATER, ATK 1200 and 1000; Salvage adds AQUA monsters of ATK 1500 or less). Input: A on Salvage, A (activate). Expect: the Graveyard add is blocked by Necrovalley: nothing is added to the hand; both monsters stay in the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_INF14SalvageNecroCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(NECROVALLEY), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { JELLYFISH, TOAD_MASTER, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Oil, two same-name candidates (layout 543): Oil face-up in hand col 0; two FIRE Level 2 Fire Eyes in your Graveyard (one name). Turn 2 (yours). Input: A on Oil, A (activate), A (pick the first Fire Eye). Expect: one Fire Eye added to the hand, the other stays in the Graveyard; the second pick is not offered (no second menu). */
const struct TimedDuelLayout sScreenshotLayout_INF14OilSameName APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(OIL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FIRE_EYE, FIRE_EYE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Oil, two different names control (layout 544): as layout 543, but the Graveyard holds Fire Eye and Hinotama Soul. Input: as layout 543, then A on the first pick and A on the second. Expect: both added to the hand. */
const struct TimedDuelLayout sScreenshotLayout_INF14OilDistinct APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(OIL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FIRE_EYE, HINOTAMA_SOUL, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Oil, second pick menu (layout 545): Oil face-up in hand col 0; Graveyard holds Hinotama Soul, Fire Eye and Fire Eye (the menu lists the newest first, so the top entry is a Fire Eye). Input: A on Oil, A (activate), A (open the top card), DOWN, A (Select This Card). Expect: the first pick is a Fire Eye; the second pick offers only Hinotama Soul (no second menu: one candidate is taken), so Fire Eye and Hinotama Soul are added and one Fire Eye stays in the Graveyard. */
const struct TimedDuelLayout sScreenshotLayout_INF14OilMenu APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(OIL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { HINOTAMA_SOUL, FIRE_EYE, FIRE_EYE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Salvage without Necrovalley control (layout 546): as layout 542, but no Necrovalley on the backrow. Input: as layout 542. Expect: Salvage activates and adds Jellyfish and Toad Master (the normal Graveyard add), so the nothing-added result of layout 542 comes from Necrovalley. */
const struct TimedDuelLayout sScreenshotLayout_INF14SalvageNoNecro APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(SALVAGE), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { JELLYFISH, TOAD_MASTER, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Cyber Laser Dragon once per turn (layout 547): Cyber Laser Dragon face-up Attack on your row 2 col 0; two Blue-Eyes White Dragons (ATK 3000) face-up on the AI row 1 cols 0 and 1. Turn 2 (yours). Input: as layout 539 (the first use destroys the Dragon, confirming the target with A), then the Effect a second time. Expect: the first use destroys one Dragon (AI Graveyard); the second use is refused: the other Dragon, a valid target, stays. */
const struct TimedDuelLayout sScreenshotLayout_INF14LaserOnce APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_FACEUP(CYBER_LASER_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Oil under Necrovalley (layout 548): Oil Set on your backrow col 0; Necrovalley face-up on your backrow col 1; Fire Eye and Hinotama Soul in your Graveyard; hand empty. Turn 2 (yours). Input: A on the Set Oil, A (Activate). Expect: Oil is not activatable: no pick menu, nothing moves (hand empty, Graveyard unchanged, Oil stays on the backrow). */
const struct TimedDuelLayout sScreenshotLayout_INF14OilNecroRefused APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(OIL), TD_FACEUP(NECROVALLEY), TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FIRE_EYE, HINOTAMA_SOUL, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Oil with a full hand (layout 549): Oil Set on your backrow col 0; five cards in hand (Kuriboh, Dark Magician, Flame Swordsman, Blue-Eyes White Dragon, Gravekeeper's Spy); Fire Eye and Hinotama Soul in your Graveyard. Turn 2 (yours). Input: A on the Set Oil, A (Activate). Expect: Oil is not activatable: no pick menu, nothing moves (hand of five unchanged, Graveyard unchanged). */
const struct TimedDuelLayout sScreenshotLayout_INF14OilFullHand APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(OIL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(KURIBOH), TD_FACEUP(DARK_MAGICIAN), TD_FACEUP(FLAME_SWORDSMAN), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(GRAVEKEEPERS_SPY) },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FIRE_EYE, HINOTAMA_SOUL, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 Oil with one empty hand slot (layout 550): as layout 549, but four cards in hand (Gravekeeper's Spy is left out), so one slot is empty. Input: as layout 549. Expect: Oil activates (the activation text and the pick menu appear), the same key sequence that is refused in layout 549. */
const struct TimedDuelLayout sScreenshotLayout_INF14OilFourHandCtl APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(OIL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(KURIBOH), TD_FACEUP(DARK_MAGICIAN), TD_FACEUP(FLAME_SWORDSMAN), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { FIRE_EYE, HINOTAMA_SOUL, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { CARD_NONE, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};
/* INF14 E - Emergency Call with room (layout 551): E - Emergency Call Set on your backrow col 0; four cards in hand (Kuriboh, Dark Magician, Flame Swordsman, Blue-Eyes White Dragon), hand col 4 empty; Elemental HERO Blaze Man on top of your Deck. Turn 2 (yours). Input: A on the Set E - Emergency Call, A (Activate). Expect: the search works with room: the Set card activates, Blaze Man is added to hand (hand of five), Deck count drops by one. */
const struct TimedDuelLayout sScreenshotLayout_INF14EmergencyCallRoom APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(E_EMERGENCY_CALL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(KURIBOH), TD_FACEUP(DARK_MAGICIAN), TD_FACEUP(FLAME_SWORDSMAN), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { ELEMENTAL_HERO_BLAZEMAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF14 E - Emergency Call with a full hand (layout 552): E - Emergency Call Set on your backrow col 0; five cards in hand (Kuriboh, Dark Magician, Flame Swordsman, Blue-Eyes White Dragon, Gravekeeper's Spy); Elemental HERO Blaze Man on top of your Deck. Turn 2 (yours). Input: A on the Set E - Emergency Call, A (Activate). Expect: no search: nothing is lost (hand of five unchanged, Deck count unchanged, Blaze Man stays on top of the Deck). */
const struct TimedDuelLayout sScreenshotLayout_INF14EmergencyCallFullHand APPEND_RODATA = {
  {
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
      { TD_SET(E_EMERGENCY_CALL), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
      { TD_FACEUP(KURIBOH), TD_FACEUP(DARK_MAGICIAN), TD_FACEUP(FLAME_SWORDSMAN), TD_FACEUP(BLUE_EYES_WHITE_DRAGON), TD_FACEUP(GRAVEKEEPERS_SPY) },
      { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
    { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  999,
  2,
  CARD_NONE,
  { ELEMENTAL_HERO_BLAZEMAN, CARD_NONE, CARD_NONE },
  { BLUE_EYES_ULTIMATE_DRAGON, CARD_NONE, CARD_NONE },
  { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } },
  { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE },
  { { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } }, { { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE }, { CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE } } },
};

/* INF14 END */
















