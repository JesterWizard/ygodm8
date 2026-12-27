#include "global.h"

extern unsigned short g89DC020[]; // sound effect to play after spell card is activated
extern unsigned short g89DC14C[]; // sound effect to play after monster effect is activated
extern unsigned short g89DC23C[];
extern unsigned short g89DC2DC[];
extern void (*gE00AA4[])(void);

void ActivateCardEffectText (void) {
  struct DuelText duelText;
  if (gDuelType == DUEL_TYPE_LINK) {
    ResetLinkDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_LINKING;
    DisplayLinkingDuelText(&duelText);
    g2021D98 = 5;
    DispatchLinkDuelSendHandler();
    do {
      ExchangeLinkDuelPacketWithChecksum();
    } while (g3000C6C);
  }
  DispatchCardEffectText();
}

void DispatchCardEffectText (void) {
  if (gCardEffectTextData.unkA < 11) { //TODO: replace 11 with NUM_SOMETHING
    gE00AA4[gCardEffectTextData.unkA]();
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
  PlayMusic(g89DC020[gCardInfo.spellEffect]);
}

static void ShowMonsterEffectText (void) {
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  ShowCardEffectTextForCard(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(g89DC14C[gCardInfo.monsterEffect]);
}

static void ShowTrapCardEffectText (void) {
  PlayMusic(SFX_ATTACK_REBUFFED);
  ShowCardEffectTextForCard(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(g89DC020[gCardInfo.spellEffect]);
}

static void ShowTrapHadNoEffectText (void) {
  PlayMusic(SFX_ATTACK_REBUFFED);
  DisplayTrapHadNoEffectText(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
}

static void ShowExodiaEffectText (void) {
  FadeOutMusic(4);
  PlayMusic(MUSIC_82);
  DisplayDuelTextStringWithCards(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.unk4, gCardEffectTextData.unk6, 0);
}

static void ShowDestinyBoardEffectText (void) {
  FadeOutMusic(4);
  PlayMusic(MUSIC_82);
  DisplayDuelTextStringWithCards(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.unk4, gCardEffectTextData.unk6, 0);
}

static void ShowDuelTextEffect (void) {
  DisplayDuelTextStringWithCards(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.unk4, gCardEffectTextData.unk6, 0);
}

static void ShowPermanentEffectText (void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  DisplayDuelTextStringWithCards(g8F9E35C[gCardEffectTextData.cardId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(g89DC23C[gCardInfo.unk1E]);
}

static void ShowTurnEffectText (void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  DisplayDuelTextStringWithCards(g8FA0964[gCardEffectTextData.cardId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(g89DC2DC[gCardInfo.unk1E]);
}

static void ShowMothEvolutionEffectText (void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  DisplayDuelTextStringWithCards(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  PlayMusic(SFX_DESTROY_MON_WITH_BACKROW);
}

void SetCardEffectTextType (unsigned char type) {
  if (type < 11) //TODO: replace 11 with NUM_SOMETHING (same as DispatchCardEffectText)
    gCardEffectTextData.unkA = type;
  else
    gCardEffectTextData.unkA = 0;
}

void ResetCardEffectTextData (void) {
  gCardEffectTextData.cardId = 0;
  gCardEffectTextData.cardId2 = 0;
  gCardEffectTextData.unk4 = 0;
  gCardEffectTextData.unk6 = 0;
  gCardEffectTextData.textId = 0;
  gCardEffectTextData.unkA = 0;
}

void (*gE00AA4[])(void) = {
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
