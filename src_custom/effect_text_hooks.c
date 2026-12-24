#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "card_passives.h"
#include "duel_main.h"

extern unsigned char* gDuelTextStrings[];
extern unsigned char g2021D98;
extern u8 g3000C6C;
extern void sub_8024548(void);
extern void sub_8024354(void);
extern void sub_8022080(void);
extern void sub_801CF08(void);
extern unsigned char* g8F9E35C[];
extern unsigned char* g8FA0964[];
extern unsigned short g89DC020[];
extern unsigned short g89DC14C[];
extern unsigned short g89DC23C[];
extern unsigned short g89DC2DC[];
extern unsigned char* g8F1B80C[];
#include "generated/card_activation_text_generated.inc"
#include "generated/card_activation_text_lookup_generated.inc"
static void EmptyCardEffectText(void) {}
static void PlayActivationDescriptionText(const u8 *text);
static void PlayActivationEndSfx(u16 soundId);
static void PlaySpellEffectText(void);
static void PlayMonsterEffectText(void);
static void PlaySpellRebuffText(void);
static void ShowUnusedCardEffectText(void) {}
static void ShowDuelTextWithFade(void);
static void ShowDuelTextWithFadeAlt(void);
static void ShowDuelText(void);
static void ShowCardEffectNameText(void);
static void ShowCardEffectNameTextAlt(void);
static void ShowDestroyWithBackrowText(void);

#define LAST_RETAIL_TEXT_CARD 800

/* Retail cards keep the retail ROM's own line in the table the caller would show; the manifest
 * description only fills in where retail has none. */
static bool8 HasRetailEffectText(unsigned char *const *table, u16 cardId)
{
  return cardId <= LAST_RETAIL_TEXT_CARD && table[cardId][0] != 0;
}

void ActivatePermanentEffectCardText(u16 cardId);

static void (*const sCardEffectTextHandlers[])(void) APPEND_RODATA = {
  EmptyCardEffectText,
  PlaySpellEffectText,
  PlayMonsterEffectText,
  PlaySpellRebuffText,
  ShowUnusedCardEffectText,
  ShowDuelTextWithFade,
  ShowDuelTextWithFadeAlt,
  ShowDuelText,
  ShowCardEffectNameText,
  ShowCardEffectNameTextAlt,
  ShowDestroyWithBackrowText,
  EmptyCardEffectText,
};

LYN_REPLACE_CHECK(ActivateCardEffectText);
void ActivateCardEffectText__Replacement(void)
{
  struct DuelText duelText;

  if (gDuelType == DUEL_TYPE_LINK) {
    sub_80240BC(&duelText);
    duelText.textId = DUEL_TEXT_LINKING;
    sub_802408C(&duelText);
    g2021D98 = 5;
    sub_8024548();
    do {
      sub_8024354();
    } while (g3000C6C);
  }

  sub_801CF08();
}

LYN_REPLACE_CHECK(sub_801CF08);
void sub_801CF08__Replacement(void)
{
  u16 cardId = gCardEffectTextData.cardId;
  const u8 *activationText = GetCardActivationText(cardId);

  switch (gCardEffectTextData.unkA) {
  case 1:
  case 2:
  case 3:
    if (HasRetailEffectText(g8F1B80C, cardId))
      activationText = NULL;
    break;
  case 8:
    if (HasRetailEffectText(g8F9E35C, cardId))
      activationText = NULL;
    break;
  case 9:
    if (HasRetailEffectText(g8FA0964, cardId))
      activationText = NULL;
    break;
  }

  /* ponytail: envoy monsters show activation text only from field-effect handlers. */
  if (activationText != NULL
      && gCardEffectTextData.cardId != ELEMENTAL_HERO_ABSOLUTE_ZERO) {
    PlayActivationDescriptionText(activationText);
    sub_8022080();
    return;
  }

  if (gCardEffectTextData.unkA < 11) {
    sCardEffectTextHandlers[gCardEffectTextData.unkA]();
    sub_8022080();
  }
}

static void PlayActivationDescriptionText(const u8 *text) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041C94((unsigned char *)text, gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayActivationEndSfx(g89DC020[gCardInfo.spellEffect]);
}

static void ShowCardEffectTextPayload(u16 cardId, const u8 *text, u8 usePermanentSfx)
{
  if (gHideEffectText)
    return;

  gCardEffectTextData.cardId = cardId;
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  if (text != NULL)
    sub_8041C94((unsigned char *)text, cardId, gCardEffectTextData.cardId2, 0, 0);
  else
    sub_8041C94(g8F9E35C[cardId], cardId, gCardEffectTextData.cardId2, 0, 0);
  SetCardInfo(cardId);
  /* Permanent effects use unk1E SFX; multi-effect popups use spell-activation end
   * (custom cards have unk1E=0 — g89DC23C[0] can hang in battle/AI resolve). */
  if (usePermanentSfx)
    PlayMusic(g89DC23C[gCardInfo.unk1E]);
  else
    PlayActivationEndSfx(g89DC020[gCardInfo.spellEffect]);
  sub_8022080();
}

void Duel_ShowCardEffectText(u16 cardId, u16 effectTextId)
{
  ShowCardEffectTextPayload(cardId, GetCardEffectText(effectTextId), FALSE);
}

void ActivatePermanentEffectCardText(u16 cardId) {
  /* NULL makes the payload show the retail permanent-effect line. */
  ShowCardEffectTextPayload(cardId,
      HasRetailEffectText(g8F9E35C, cardId) ? NULL : GetCardActivationText(cardId), TRUE);
}

static void PlayActivationEndSfx(u16 soundId) {
  if (soundId == SOUND_NONE)
    soundId = SFX_SPELL_ACTIVATION_END;
  PlayMusic(soundId);
}

static void PlaySpellEffectText(void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041CCC(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayActivationEndSfx(g89DC020[gCardInfo.spellEffect]);
}

static void PlayMonsterEffectText(void) {
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  sub_8041CCC(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayActivationEndSfx(g89DC14C[gCardInfo.monsterEffect]);
}

static void PlaySpellRebuffText(void) {
  PlayMusic(SFX_ATTACK_REBUFFED);
  sub_8041CCC(gCardEffectTextData.cardId, gCardEffectTextData.cardId2);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayActivationEndSfx(g89DC020[gCardInfo.spellEffect]);
}

static void ShowDuelTextWithFade(void) {
  FadeOutMusic(4);
  PlayMusic(MUSIC_82);
  sub_8041C94(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.unk4, gCardEffectTextData.unk6, 0);
}

static void ShowDuelTextWithFadeAlt(void) {
  FadeOutMusic(4);
  PlayMusic(MUSIC_82);
  sub_8041C94(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.unk4, gCardEffectTextData.unk6, 0);
}

static void ShowDuelText(void) {
  sub_8041C94(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId2, gCardEffectTextData.unk4, gCardEffectTextData.unk6, 0);
}

static void ShowCardEffectNameText(void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041C94(g8F9E35C[gCardEffectTextData.cardId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(g89DC23C[gCardInfo.unk1E]);
}

static void ShowCardEffectNameTextAlt(void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041C94(g8FA0964[gCardEffectTextData.cardId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  SetCardInfo(gCardEffectTextData.cardId);
  PlayMusic(g89DC2DC[gCardInfo.unk1E]);
}

static void ShowDestroyWithBackrowText(void) {
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041C94(gDuelTextStrings[gCardEffectTextData.textId], gCardEffectTextData.cardId, gCardEffectTextData.cardId2, 0, 0);
  PlayMusic(SFX_DESTROY_MON_WITH_BACKROW);
}
