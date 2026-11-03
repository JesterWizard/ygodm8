#include "global.h"
#include "common-chax.h"
#include "configs/runtime.h"
#include "constants/duel_fields.h"
#include "custom_field_spell.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_opp_battler_atk.h"

/* PG33 Cat's Ear Tribe (RULE OPP_BATTLER_ORIGINAL_ATK_200, include/effect.h). Replaces the legacy battle_effects/cats_ear_tribe.c.
 * The carrier is a face-up monster with the rule. While the battle is in the opponent's turn (the turn duelist is not the
 * carrier's controller), the opposing battle monster's ATK is recomputed from a base of 200 plus its stages and the field
 * modifier. Legacy applied this in either turn; the approved text says "during his/her turn", so this follows the text. */

extern u8 gUnk8094FE4[NUM_FIELDS][NUM_CARD_TYPES];

struct OppBattlerAtkActionData {
  unsigned short playerCardId;
  unsigned short playerCardAtkOrLifePointsMod;
  unsigned short playerCardDefense;
  unsigned short playerLifePoints;
  unsigned char playerCardAttribute;
  unsigned char playerMonsterRow;
  unsigned char unkA;
  unsigned short opponentCardId;
  unsigned short opponentCardAtkOrLifePointsMod;
  unsigned short opponentCardDefense;
  unsigned short opponentLifePoints;
  unsigned char opponentCardAttribute;
  unsigned char opponentMonsterRow;
  unsigned char unk16;
  unsigned char filler17;
  unsigned char id;
  unsigned char flags;
  unsigned char unk1A;
  unsigned char unk1B;
};

extern struct OppBattlerAtkActionData sActionData;

static u8 IsMonsterAttackAction(void)
{
  return sActionData.id == 1 || sActionData.id == 2 || sActionData.id == 4
      || sActionData.id == 5 || sActionData.id == 6;
}

static u16 ComputeAtkWith200Base(struct DuelCard *zone, u16 cardId)
{
  u8 fieldMod;
  s8 stage;
  u32 finalAtk;
  u8 percent;

  stage = GetFinalStage(zone);
  SetCardInfo(cardId);
#if NUM_CUSTOM_FIELDS > 0
  if (IsCustomField(gDuel.field))
    fieldMod = gCustomFieldStatMods[gDuel.field - FIRST_CUSTOM_FIELD][gCardInfo.type];
  else
#endif
    fieldMod = gUnk8094FE4[gDuel.field][gCardInfo.type];
  percent = gRuntimeConfig.field_stat_change_percent;

  /* Apply field modifier on base 200 */
  finalAtk = 200;
  switch (fieldMod) {
    case 0:
    case 2:
    case 4:
      break;
    case 1:
      finalAtk = 200 * (100 - percent) / 100;
      break;
    case 3:
      finalAtk = 200 * (100 + percent) / 100;
      break;
  }

  /* Apply stage modifier (stage * 500) */
  finalAtk = (u32)(stage * 500) + finalAtk;

  return (u16)Duel_ClampStat(finalAtk);
}

/* The carrier's zone holds a face-up monster with the rule, and the battle is in the opponent's turn: the turn duelist is not
 * the carrier's controller (fixed row carrierRow). */
static u8 OppBattlerAtk200CarrierActive(struct DuelCard *carrierZone, u8 carrierRow)
{
  if (carrierZone == NULL || carrierZone->id == CARD_NONE)
    return FALSE;

  if (!Effect_ZoneHasRule(carrierZone, EFFECT_RULE_OPP_BATTLER_ORIGINAL_ATK_200))
    return FALSE;

  return WhoseTurn() != Duel_FixedDuelistForMonsterRow(carrierRow);
}

void TryApplyOppBattlerOriginalAtk200ToPendingAction(void)
{
  struct DuelCard *playerZone;
  struct DuelCard *opponentZone;

  if (!IsMonsterAttackAction())
    return;

  playerZone = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];
  opponentZone = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];

  if (OppBattlerAtk200CarrierActive(playerZone, sActionData.playerMonsterRow)
      && opponentZone != NULL && opponentZone->id != CARD_NONE)
    sActionData.opponentCardAtkOrLifePointsMod =
        ComputeAtkWith200Base(opponentZone, sActionData.opponentCardId);

  if (OppBattlerAtk200CarrierActive(opponentZone, sActionData.opponentMonsterRow)
      && playerZone != NULL && playerZone->id != CARD_NONE)
    sActionData.playerCardAtkOrLifePointsMod =
        ComputeAtkWith200Base(playerZone, sActionData.playerCardId);
}
