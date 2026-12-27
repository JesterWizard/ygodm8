#include "global.h"

extern unsigned short gSpellSoundEffects[]; // sound effect to play after spell card is activated
extern unsigned short gMonsterEffectSounds[]; // sound effect to play after monster effect is activated
extern unsigned short gPermanentEffectSoundsB[];
extern unsigned short gPermanentEffectSoundsA[];
extern void (*gCardEffectTextFuncs[])(void);

void ActivateCardEffectText (void) {
  struct DuelText duelText;
  if (gDuelType == DUEL_TYPE_LINK) {
    ResetLinkDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_LINKING;
    DisplayLinkingDuelText(&duelText);
    gLinkSendState = 5;
    DispatchLinkDuelSendHandler();
    do {
      ExchangeLinkDuelPacketWithChecksum();
    } while (gLinkSyncByte);
  }
  DispatchCardEffectText();
}

void DispatchCardEffectText (void) {
  if (gCardEffectTextData.effectTextType < 11) { //TODO: replace 11 with NUM_SOMETHING
    gCardEffectTextFuncs[gCardEffectTextData.effectTextType]();
    WaitForLinkSync();
  }
}

static void EmptyFunc_801CF30 (void) {
}

static void EmptyEffectTextHandler (void) {
}

static void ShowSpellCardEffectText (void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  ShowCardEffectTextForCard(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(gSpellSoundEffects[gCardInfo.spellEffect]);
}

static void ShowMonsterEffectText (void) {
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  ShowCardEffectTextForCard(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(gMonsterEffectSounds[gCardInfo.monsterEffect]);
}

static void ShowTrapCardEffectText (void) {
  PlayMusic(SFX_ATTACK_REBUFFED);
  ShowCardEffectTextForCard(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(gSpellSoundEffects[gCardInfo.spellEffect]);
}

static void ShowTrapHadNoEffectText (void) {
  PlayMusic(SFX_ATTACK_REBUFFED);
  DisplayTrapHadNoEffectText(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
}

static void ShowExodiaEffectText (void) {
  FadeOutMusic(4);
  PlayMusic(MUSIC_82);
  DisplayDuelTextStringWithCards(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.displayCardId1, gCardEffectTextData.displayCardId2, 0);
}

static void ShowDestinyBoardEffectText (void) {
  FadeOutMusic(4);
  PlayMusic(MUSIC_82);
  DisplayDuelTextStringWithCards(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.displayCardId1, gCardEffectTextData.displayCardId2, 0);
}

static void ShowDuelTextEffect (void) {
  DisplayDuelTextStringWithCards(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.displayCardId1, gCardEffectTextData.displayCardId2, 0);
}

static void ShowPermanentEffectText (void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  DisplayDuelTextStringWithCards(gCardEffectTextB[gCardEffectTextData.cardId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(gPermanentEffectSoundsB[gCardInfo.permanentEffectId]);
}

static void ShowTurnEffectText (void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  DisplayDuelTextStringWithCards(gCardEffectTextA[gCardEffectTextData.cardId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(gPermanentEffectSoundsA[gCardInfo.permanentEffectId]);
}

static void ShowMothEvolutionEffectText (void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  DisplayDuelTextStringWithCards(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  PlayMusic(SFX_DESTROY_MON_WITH_BACKROW);
}

void SetCardEffectTextType (unsigned char type) {
  if (type < 11) //TODO: replace 11 with NUM_SOMETHING (same as DispatchCardEffectText)
    gCardEffectTextData.effectTextType = type;
  else
    gCardEffectTextData.effectTextType = 0;
}

void ResetCardEffectTextData (void) {
  gCardEffectTextData.cardId = 0;
  gCardEffectTextData.cardId2 = 0;
  gCardEffectTextData.displayCardId1 = 0;
  gCardEffectTextData.displayCardId2 = 0;
  gCardEffectTextData.textId = 0;
  gCardEffectTextData.effectTextType = 0;
}

void (*gCardEffectTextFuncs[])(void) = {
  EmptyEffectTextHandler,
  ShowSpellCardEffectText,
  ShowMonsterEffectText,
  ShowTrapCardEffectText,
  ShowTrapHadNoEffectText,
  ShowExodiaEffectText,
  ShowDestinyBoardEffectText,
  ShowDuelTextEffect,
  ShowPermanentEffectText,
  ShowTurnEffectText,
  ShowMothEvolutionEffectText,
  EmptyEffectTextHandler
};
