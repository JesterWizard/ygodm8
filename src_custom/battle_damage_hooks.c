#include "global.h"
#include "common-chax.h"
#include "configs/runtime.h"
#include "card_passives.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_events.h"
#include "card.h"
#include "elemental_hero_flash.h"
#include "graveyard_effects.h"
#include "the_unhappy_maiden.h"
#include "yata_garasu.h"
#include "vampire_baby.h"
#include "light_barrier.h"
#include "neo_spacian_grand_mole.h"
#include "neo_spacian_glow_moss.h"
#include "neo_spacian_twinkle_moss.h"
#include "reptilianne_gorgon.h"
#include "red_dragon_archfiend.h"
#include "reptilianne_scylla.h"
#include "continuous_destruction_punch.h"
#include "arcana_force_0_the_fool.h"
#include "arcana_force_vii_the_chariot.h"
#include "aroma_jar.h"
#include "amazoness_heirloom.h"
#include "amazoness_queen.h"
#include "harpie_conductor.h"
#include "amazoness_empress.h"
#include "ancient_gear_golem.h"
#include "amazoness_trainee.h"
#include "charm_of_shabti.h"
#include "el_shaddoll_apkallone.h"
#include "el_shaddoll_wendigo.h"
#include "el_shaddoll_construct.h"
#include "ancient_gear_fist.h"
#include "double_tool_c_and_d.h"
#include "dragon_s_rage.h"
#include "meteorain.h"
#include "armed_dragon_lv5.h"
#include "armed_dragon_lv7.h"
#include "horus_end_phase.h"
#include "destiny_hero_dusktopia.h"
#include "aromage_marjoram.h"
#include "aromage_jasmine.h"
#include "aromaseraphy_jasmine.h"
#include "majesty_hyperion.h"
#include "morphtronic_boarden.h"
#include "morphtronic_lantron.h"
#include "orichalcos_shunoros.h"
#include "evil_hero_inferno_wing.h"
#include "mucus_yolk.h"
#include "beast_machine_king_barbaros_ur.h"
#include "neos_wiseman.h"
#include "elemental_hero_brave_neos.h"
#include "destiny_hero_dreamer.h"
#include "destiny_hero_dynatag.h"
#include "destiny_hero_dreadmaster.h"
#include "evil_hero_dark_gaia.h"
#include "knight_of_pentacles.h"
#include "blue_eyes_protect.h"
#include "vennominon_the_king_of_poisonous_snakes.h"
#include "helios_duo_megistus.h"
#include "crimson_blader.h"
#include "attack_pheromones.h"
#include "backup_squad.h"
#include "berserker_soul.h"
#include "chicken_game.h"
#include "clock_tower_prison.h"
#include "tornado_wall.h"
#include "arcana_force_xiv_temperance.h"
#include "h_heated_heart.h"
#include "elemental_hero_plasma_vice.h"
#include "elemental_hero_knospe.h"
#include "elemental_hero_poison_rose.h"
#include "elemental_hero_voltic.h"
#include "elemental_hero_core.h"
#include "the_supremacy_sun.h"
#include "elemental_hero_ice_edge.h"
#include "harpie_lady_2.h"
#include "hamon_lord_of_striking_thunder.h"
#include "constants/card_ids.h"
#include "spell_effects.h"
#include "serpent_suppression.h"
#include "simple_piercers.h"
#include "ancient_gear_engineer_battle.h"
#include "gladiator_beast_battled.h"
#include "substitoad.h"
#include "turbo_rocket.h"
#include "yubel.h"
#include "armed_neos.h"
#include "evil_hero_inferno_wing_backfire.h"
#include "custom_field_spell.h"
#include "constants/custom_field_spells.h"

#define FLAG_GRAVEYARD_PLAYER 1
#define FLAG_GRAVEYARD_OPPONENT 2

#define FLAG_LOSER_PLAYER 4
#define FLAG_LOSER_OPPONENT 16

void SetCardInfo(u16 id);

struct StoneUnk2023E80 {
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

extern struct StoneUnk2023E80 sActionData;

void ApplyShinatoKingOfAHigherPlaneBattleEffect(void);

/* PG12 BATTLE_DAMAGE_ZERO_FOR_TYPE (both players; param = TYPE_*): battle damage to the controller of a monster of the
 * param type, from a battle involving that monster, becomes 0. The source is any active global row (The Sanctuary in the
 * Sky is a Field Spell, read through effect_global_rules.c). Restores the LP the battle took. */
static void ApplyBattleDamageZeroForTypeProtection(void)
{
  u16 playerDamage;
  u16 opponentDamage;

  if (!Effect_GlobalRuleActive(EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE))
    return;
  if (sActionData.id != 1 && sActionData.id != 2 && sActionData.id != 5 && sActionData.id != 6)
    return;

  playerDamage = gUnk2023EA0.unk0[0].initialLifePoints - gDuelLifePoints[DUEL_PLAYER];
  opponentDamage = gUnk2023EA0.unk0[1].initialLifePoints - gDuelLifePoints[DUEL_OPPONENT];

  if (playerDamage > 0 && sActionData.playerCardId != CARD_NONE) {
    SetCardInfo(sActionData.playerCardId);
    if (Effect_GlobalRuleParamMatch(EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE, gCardInfo.type)) {
      gDuelLifePoints[DUEL_PLAYER] = gUnk2023EA0.unk0[0].initialLifePoints;
      gUnk2023EA0.unk0[0].lifePointsAfterDamage = gDuelLifePoints[DUEL_PLAYER];
      if (opponentDamage == 0 && playerDamage >= gDuelLifePoints[DUEL_OPPONENT])
        sActionData.flags &= ~FLAG_LOSER_PLAYER;
    }
  }

  if (opponentDamage > 0 && sActionData.opponentCardId != CARD_NONE) {
    SetCardInfo(sActionData.opponentCardId);
    if (Effect_GlobalRuleParamMatch(EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE, gCardInfo.type)) {
      gDuelLifePoints[DUEL_OPPONENT] = gUnk2023EA0.unk0[1].initialLifePoints;
      gUnk2023EA0.unk0[1].lifePointsAfterDamage = gDuelLifePoints[DUEL_OPPONENT];
      if (playerDamage == 0 && opponentDamage >= gDuelLifePoints[DUEL_PLAYER])
        sActionData.flags &= ~FLAG_LOSER_OPPONENT;
    }
  }

  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

/* PG12 BATTLE_IMMUNE_VS_ATK_MIN (self; param = ATK): a monster with the rule is not destroyed by battle when the opposing
 * battle monster's ATK (its final ATK in this battle) is at least the param. Clears the destroy flag of that side. */
static void ApplyBattleImmuneVsAtkMinProtection(void)
{
  struct DuelCard *zone;

  if (sActionData.flags & FLAG_GRAVEYARD_PLAYER) {
    zone = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];
    if (zone != NULL && zone->id != CARD_NONE
        && Effect_ZoneHasRule(zone, EFFECT_RULE_BATTLE_IMMUNE_VS_ATK_MIN)
        && sActionData.opponentCardAtkOrLifePointsMod >= Effect_CardRuleParam(zone->id))
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
  }

  if (sActionData.flags & FLAG_GRAVEYARD_OPPONENT) {
    zone = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];
    if (zone != NULL && zone->id != CARD_NONE
        && Effect_ZoneHasRule(zone, EFFECT_RULE_BATTLE_IMMUNE_VS_ATK_MIN)
        && sActionData.playerCardAtkOrLifePointsMod >= Effect_CardRuleParam(zone->id))
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
  }
}

static void ApplyAmazonessSwordsWomanBattleDamageRedirect(void) {
  u16 playerDamage;
  u16 opponentDamage;

  if (sActionData.id != 1 && sActionData.id != 2 && sActionData.id != 5 && sActionData.id != 6)
    return;

  playerDamage = gUnk2023EA0.unk0[0].initialLifePoints - gDuelLifePoints[DUEL_PLAYER];
  opponentDamage = gUnk2023EA0.unk0[1].initialLifePoints - gDuelLifePoints[DUEL_OPPONENT];

  if (sActionData.playerCardId == AMAZON_SWORD_WOMAN && playerDamage > 0) {
    gDuelLifePoints[DUEL_PLAYER] = gUnk2023EA0.unk0[0].initialLifePoints;
    gUnk2023EA0.unk0[0].lifePointsAfterDamage = gDuelLifePoints[DUEL_PLAYER];

    if (gDuelLifePoints[DUEL_OPPONENT] <= playerDamage) {
      gDuelLifePoints[DUEL_OPPONENT] = 0;
      sActionData.flags |= FLAG_LOSER_OPPONENT;
    }
    else {
      gDuelLifePoints[DUEL_OPPONENT] -= playerDamage;
    }
    gUnk2023EA0.unk0[1].lifePointsAfterDamage = gDuelLifePoints[DUEL_OPPONENT];
    sActionData.flags &= ~FLAG_LOSER_PLAYER;
  }
  else if (sActionData.opponentCardId == AMAZON_SWORD_WOMAN && opponentDamage > 0) {
    gDuelLifePoints[DUEL_OPPONENT] = gUnk2023EA0.unk0[1].initialLifePoints;
    gUnk2023EA0.unk0[1].lifePointsAfterDamage = gDuelLifePoints[DUEL_OPPONENT];

    if (gDuelLifePoints[DUEL_PLAYER] <= opponentDamage) {
      gDuelLifePoints[DUEL_PLAYER] = 0;
      sActionData.flags |= FLAG_LOSER_PLAYER;
    }
    else {
      gDuelLifePoints[DUEL_PLAYER] -= opponentDamage;
    }
    gUnk2023EA0.unk0[0].lifePointsAfterDamage = gDuelLifePoints[DUEL_PLAYER];
    sActionData.flags &= ~FLAG_LOSER_OPPONENT;
  }

  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

/* PG12 DOUBLE_DIRECT_BATTLE_DAMAGE (self): the direct attack of a monster with the rule deals its damage twice. The second
 * application is made here, so the one event (ON_BATTLE_DAMAGE) and the LP loss both see the doubled amount. */
static void ApplyDirectDamageToOpponent(u16 damage)
{
  if (damage == 0)
    return;

  if (gDuelLifePoints[DUEL_OPPONENT] <= damage) {
    gDuelLifePoints[DUEL_OPPONENT] = 0;
    sActionData.flags |= FLAG_LOSER_OPPONENT;
  } else {
    gDuelLifePoints[DUEL_OPPONENT] -= damage;
  }

  gUnk2023EA0.unk0[1].lifePointsAfterDamage = gDuelLifePoints[DUEL_OPPONENT];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

static void ApplyDirectDamageToPlayer(u16 damage)
{
  if (damage == 0)
    return;

  if (gDuelLifePoints[DUEL_PLAYER] <= damage) {
    gDuelLifePoints[DUEL_PLAYER] = 0;
    sActionData.flags |= FLAG_LOSER_PLAYER;
  } else {
    gDuelLifePoints[DUEL_PLAYER] -= damage;
  }

  gUnk2023EA0.unk0[0].lifePointsAfterDamage = gDuelLifePoints[DUEL_PLAYER];
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
}

static void ApplyDoubleDirectBattleDamage(void)
{
  struct DuelCard *zone;
  u16 damage;

  if (sActionData.id == 4) {
    zone = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];
    if (zone == NULL || zone->id != sActionData.playerCardId
        || !Effect_ZoneHasRule(zone, EFFECT_RULE_DOUBLE_DIRECT_BATTLE_DAMAGE))
      return;
    damage = gUnk2023EA0.unk0[1].initialLifePoints - gDuelLifePoints[DUEL_OPPONENT];
    if (damage > 0)
      ApplyDirectDamageToOpponent(sActionData.playerCardAtkOrLifePointsMod);
    return;
  }

  if (sActionData.id == 6) {
    zone = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];
    if (zone == NULL || zone->id != sActionData.opponentCardId
        || !Effect_ZoneHasRule(zone, EFFECT_RULE_DOUBLE_DIRECT_BATTLE_DAMAGE))
      return;
    damage = gUnk2023EA0.unk0[0].initialLifePoints - gDuelLifePoints[DUEL_PLAYER];
    if (damage > 0)
      ApplyDirectDamageToPlayer(sActionData.opponentCardAtkOrLifePointsMod);
  }
}

/* ON_BATTLE_DAMAGE for one duelist that lost LP in this battle, with the final loss (after the damage blocks). The dealer
 * is the other side's monster. DIRECT when the damaged side had no monster. Skipped when the loss ends the duel (as
 * Duel_ChangeLp does for effect damage). */
static void EmitBattleDamageFor(u8 damagedDuelist)
{
  s32 loss;
  u8 flags = 0;
  struct DuelCard *dealer;

  if (damagedDuelist == DUEL_PLAYER) {
    loss = (s32)gUnk2023EA0.unk0[0].initialLifePoints - (s32)gDuelLifePoints[DUEL_PLAYER];
    dealer = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];
    if (sActionData.playerCardId == CARD_NONE)
      flags |= EFFECT_EVENT_BATTLE_DIRECT;
  } else {
    loss = (s32)gUnk2023EA0.unk0[1].initialLifePoints - (s32)gDuelLifePoints[DUEL_OPPONENT];
    dealer = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];
    if (sActionData.opponentCardId == CARD_NONE)
      flags |= EFFECT_EVENT_BATTLE_DIRECT;
  }

  if (loss <= 0 || gDuelLifePoints[damagedDuelist] == 0)
    return;
  /* PG12 BATTLE_DAMAGE_AS_EFFECT (Gravekeeper's Vassal): this damage is effect damage. No ON_BATTLE_DAMAGE (so no battle-damage
   * trigger); the LP loss goes out as an effect loss (ON_LP_LOSS with EFFECT_EVENT_LP_EFFECT, TRAP_ON_DAMAGE_TAKEN). */
  if (dealer != NULL && dealer->id != CARD_NONE
      && Effect_ZoneHasRule(dealer, EFFECT_RULE_BATTLE_DAMAGE_AS_EFFECT)) {
    EffectEvent_EmitLpChange(damagedDuelist, -loss, EFFECT_EVENT_LP_EFFECT);
    return;
  }
  if (dealer == NULL || dealer->id == CARD_NONE)
    EffectEvent_EmitBattleDamage(damagedDuelist, loss, CARD_NONE, NULL, flags);
  else
    EffectEvent_EmitBattleDamage(damagedDuelist, loss, dealer->id, dealer, flags);
}

/* ON_BATTLE_DESTROYS for the monster that survived a battle which destroyed the other one. The loser's card id and
 * fixed duelist go in the event (the loser is cleared from the field before the event, so the id is read first). */
static void EmitBattleDestroysFor(u8 winnerDuelist, struct DuelCard *winner, u16 loserCardId, u8 loserDuelist,
                                  u8 loserDefense)
{
  if (winner == NULL || winner->id == CARD_NONE)
    return;
  EffectEvent_EmitBattleDestroys(winnerDuelist, winner->id, winner, loserCardId, loserDuelist, loserDefense);
}

/* ON_BATTLED (PG23): after damage calculation, for each monster of a monster-against-monster battle that is still on the field.
 * The other monster is the event card (zone NULL when the battle destroyed it). Flags and the other monster's ATK are read
 * from the battle record: id 2 is the player attacking a Defense monster, 5 the opponent attacking a Defense monster, 1 an
 * attack against an attack (the turn duelist attacks). Not emitted when the duel has ended. */
static void EmitBattledEvents(void)
{
  struct DuelCard *playerZone;
  struct DuelCard *opponentZone;
  u8 playerAttacked;
  u8 opponentAttacked;
  u8 playerDefense;
  u8 opponentDefense;
  u8 playerSurvives;
  u8 opponentSurvives;
  u8 flags;

  if (sActionData.playerCardId == CARD_NONE || sActionData.opponentCardId == CARD_NONE)
    return;
  if (sActionData.id != 1 && sActionData.id != 2 && sActionData.id != 5)
    return;
  if (gDuelLifePoints[DUEL_PLAYER] == 0 || gDuelLifePoints[DUEL_OPPONENT] == 0)
    return;

  playerZone = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];
  opponentZone = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];
  playerSurvives = playerZone != NULL && playerZone->id == sActionData.playerCardId;
  opponentSurvives = opponentZone != NULL && opponentZone->id == sActionData.opponentCardId;

  playerDefense = sActionData.id == 5;
  opponentDefense = sActionData.id == 2;
  playerAttacked = sActionData.id == 5 || (sActionData.id == 1 && WhoseTurn() == DUEL_OPPONENT);
  opponentAttacked = sActionData.id == 2 || (sActionData.id == 1 && WhoseTurn() == DUEL_PLAYER);

  if (playerSurvives) {
    flags = 0;
    if (playerAttacked)
      flags |= EFFECT_EVENT_BATTLED_SELF_ATTACKED;
    if (playerDefense)
      flags |= EFFECT_EVENT_BATTLED_SELF_DEFENSE;
    if (!opponentSurvives)
      flags |= EFFECT_EVENT_BATTLED_OPP_DESTROYED;
    if (sActionData.opponentCardAtkOrLifePointsMod < sActionData.playerCardDefense)
      flags |= EFFECT_EVENT_BATTLED_OPP_ATK_LT_SELF_DEF;
    EffectEvent_EmitBattled(sActionData.opponentCardId, opponentSurvives ? opponentZone : NULL,
                            sActionData.opponentMonsterRow, sActionData.unk16, sActionData.playerMonsterRow,
                            sActionData.unkA, flags, sActionData.opponentCardAtkOrLifePointsMod);
  }
  if (opponentSurvives) {
    flags = 0;
    if (opponentAttacked)
      flags |= EFFECT_EVENT_BATTLED_SELF_ATTACKED;
    if (opponentDefense)
      flags |= EFFECT_EVENT_BATTLED_SELF_DEFENSE;
    if (!playerSurvives)
      flags |= EFFECT_EVENT_BATTLED_OPP_DESTROYED;
    if (sActionData.playerCardAtkOrLifePointsMod < sActionData.opponentCardDefense)
      flags |= EFFECT_EVENT_BATTLED_OPP_ATK_LT_SELF_DEF;
    EffectEvent_EmitBattled(sActionData.playerCardId, playerSurvives ? playerZone : NULL,
                            sActionData.playerMonsterRow, sActionData.unkA, sActionData.opponentMonsterRow,
                            sActionData.unk16, flags, sActionData.playerCardAtkOrLifePointsMod);
  }
}

LYN_REPLACE_CHECK(CheckGraveyardAndLoserFlags);
void CheckGraveyardAndLoserFlags__Replacement(void) {
  u16 damage;
  u8 playerGraveyardDestroy;
  u8 opponentGraveyardDestroy;

  ApplyBattleDamageZeroForTypeProtection();
  ApplyAmazonessSwordsWomanBattleDamageRedirect();
  ApplyYubelBattleEffects();
  ApplyBeastMachineKingBarbarosUrNoOppBattleDamage();
  ApplyAromageMarjoramNoPlantBattleDamage();
  ApplyMorphtronicLantronNoBattleDamage();
  ApplyDestinyHeroDynatagNoBattleDamage();
  ApplyDestinyHeroDusktopiaNoBattleDamage();
  ApplyDestinyHeroDreadmasterNoBattleDamage();
  ApplyMajestyHyperionBattleDamageShare();

  if (sActionData.playerCardId == STONE_STATUE_OF_THE_AZTECS && sActionData.id == 5) {
    damage = gUnk2023EA0.unk0[1].initialLifePoints - gDuelLifePoints[DUEL_OPPONENT];
    if (damage > 0) {
      if (gDuelLifePoints[DUEL_OPPONENT] <= damage) {
        gDuelLifePoints[DUEL_OPPONENT] = 0;
        sActionData.flags |= 16;
      } else {
        gDuelLifePoints[DUEL_OPPONENT] -= damage;
      }
      gUnk2023EA0.unk0[1].lifePointsAfterDamage = gDuelLifePoints[DUEL_OPPONENT];
    }
  }

  if (sActionData.opponentCardId == STONE_STATUE_OF_THE_AZTECS && sActionData.id == 2) {
    damage = gUnk2023EA0.unk0[0].initialLifePoints - gDuelLifePoints[DUEL_PLAYER];
    if (damage > 0) {
      if (gDuelLifePoints[DUEL_PLAYER] <= damage) {
        gDuelLifePoints[DUEL_PLAYER] = 0;
        sActionData.flags |= 4;
      } else {
        gDuelLifePoints[DUEL_PLAYER] -= damage;
      }
      gUnk2023EA0.unk0[0].lifePointsAfterDamage = gDuelLifePoints[DUEL_PLAYER];
    }
  }

  ApplyElShaddollConstructBattleEffect();
  ApplyShinatoKingOfAHigherPlaneBattleEffect();
  ApplyBattleImmuneVsAtkMinProtection();
  ApplyAmazonessHeirloomBattleProtection();
  Duel_ApplyBattleDestroyProtection();
  if (sActionData.flags & FLAG_GRAVEYARD_PLAYER) {
    struct DuelCard *zone = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];
    struct DuelCard *attacker = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];

    if (MoltingEscape_PreventsBattleDestruction(zone)) {
      MoltingEscape_ApplyBattleProtection(zone);
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (SerpentSuppression_PreventsBattleDestruction(zone, attacker)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (AmazonessEmpress_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (HarpieConductor_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (ArcanaForce0TheFool_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (ElShaddollApkallone_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (AromaJar_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (ElShaddollWendigo_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (Substitoad_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (CharmOfShabti_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (MorphtronicBoarden_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (AromageJasmine_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (AromaseraphyJasmine_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (DestinyHeroDreamer_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (DestinyHeroDreadmaster_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (DestinyHeroDusktopia_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (BlueEyesJetDragon_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    } else if (BlueEyesSolidDragon_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_PLAYER;
    }
  }
  if (sActionData.flags & FLAG_GRAVEYARD_OPPONENT) {
    struct DuelCard *zone = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];
    struct DuelCard *attacker = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];

    if (MoltingEscape_PreventsBattleDestruction(zone)) {
      MoltingEscape_ApplyBattleProtection(zone);
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (SerpentSuppression_PreventsBattleDestruction(zone, attacker)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (AmazonessEmpress_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (HarpieConductor_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (ArcanaForce0TheFool_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (ElShaddollApkallone_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (AromaJar_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (ElShaddollWendigo_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (Substitoad_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (CharmOfShabti_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (MorphtronicBoarden_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (AromageJasmine_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (AromaseraphyJasmine_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (DestinyHeroDreamer_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (DestinyHeroDreadmaster_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (DestinyHeroDusktopia_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (BlueEyesJetDragon_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    } else if (BlueEyesSolidDragon_PreventsBattleDestroy(zone)) {
      sActionData.flags &= (u8)~FLAG_GRAVEYARD_OPPONENT;
    }
  }
  ApplyKnightOfPentaclesTailsWhenAttacked();
  MorphtronicLantron_MarkDefDestroyed();
  playerGraveyardDestroy = (sActionData.flags & FLAG_GRAVEYARD_PLAYER) != 0;
  opponentGraveyardDestroy = (sActionData.flags & FLAG_GRAVEYARD_OPPONENT) != 0;
  ApplyDoubleDirectBattleDamage();
  ApplyBlueEyesChaosMaxDragonDoublePiercingDamage();
  ApplyAmazonessEmpressPiercingBattleEffect();
  ApplyAncientGearGolemPiercingBattleEffect();
  ApplySimplePiercersBattleEffect();
  ApplyElementalHeroPlasmaVicePiercingBattleEffect();
  ApplyHHeatedHeartPiercingBattleEffect();
  ApplyMeteorainPiercingBattleEffect();
  ApplyContinuousDestructionPunchBattleEffect();
  ApplyAmazonessHeirloomBattleEffect();
  ApplyAncientGearFistBattleEffect();
  ApplyDoubleToolCAndDBattleEffect();
  ApplyAttackPheromonesBattleEffect();
  ApplyAmazonessTraineeBattleEffect();
  ApplyTurboRocketBattleEffect();
  ApplyEvilHeroInfernoWingBattleEffect();
  ApplyMucusYolkBattleEffect();
  ApplyNeosWisemanBattleEffect();
  ApplyElementalHeroBraveNeosBattleEffect();
  ApplyCrimsonBladerBattleEffect();
  ApplyHeliosDuoMegistusBattleDestroyPending();
  ApplyArmedDragonLv5BattleDestroyPending();
  ApplyArmedDragonLv7BattleDestroyPending();
  ApplyHorusBattleDestroyPending();
  ApplyGladiatorBeastBattledMarks();
  ApplyArmedNeosBattleDestroyGrant();
  ApplyEvilHeroInfernoWingBackfireBattleBurn();

  {
    s32 playerDmg =
        (s32)gUnk2023EA0.unk0[0].initialLifePoints - (s32)gDuelLifePoints[DUEL_PLAYER];
    s32 opponentDmg =
        (s32)gUnk2023EA0.unk0[1].initialLifePoints - (s32)gDuelLifePoints[DUEL_OPPONENT];

    if (playerDmg > 0) {
      if (ChickenGame_ShouldBlockBattleDamage(DUEL_PLAYER)
          || ClockTowerPrison_ShouldBlockBattleDamage(DUEL_PLAYER)
          || TornadoWall_ShouldBlockBattleDamage(DUEL_PLAYER)
          || ArcanaForceXivTemperance_ShouldBlockBattleDamage(DUEL_PLAYER)) {
        gDuelLifePoints[DUEL_PLAYER] = gUnk2023EA0.unk0[0].initialLifePoints;
        gUnk2023EA0.unk0[0].lifePointsAfterDamage = gDuelLifePoints[DUEL_PLAYER];
        sActionData.flags &= (u8)~FLAG_LOSER_PLAYER;
      } else {
        ApplyBackupSquadAfterDamage(playerDmg, DUEL_PLAYER);
        if (sActionData.playerCardId == CARD_NONE) {
          BerserkerSoul_OnDirectDamage(playerDmg);
        }
      }
    }
    if (opponentDmg > 0) {
      if (ChickenGame_ShouldBlockBattleDamage(DUEL_OPPONENT)
          || ClockTowerPrison_ShouldBlockBattleDamage(DUEL_OPPONENT)
          || TornadoWall_ShouldBlockBattleDamage(DUEL_OPPONENT)
          || ArcanaForceXivTemperance_ShouldBlockBattleDamage(DUEL_OPPONENT)) {
        gDuelLifePoints[DUEL_OPPONENT] = gUnk2023EA0.unk0[1].initialLifePoints;
        gUnk2023EA0.unk0[1].lifePointsAfterDamage = gDuelLifePoints[DUEL_OPPONENT];
        sActionData.flags &= (u8)~FLAG_LOSER_OPPONENT;
      } else {
        ApplyBackupSquadAfterDamage(opponentDmg, DUEL_OPPONENT);
        if (sActionData.opponentCardId == CARD_NONE) {
          BerserkerSoul_OnDirectDamage(opponentDmg);
        }
      }
    }
  }

  Duel_RemapMutualDestroyBattleAnim(playerGraveyardDestroy, opponentGraveyardDestroy);

  {
    u8 fieldChanged = FALSE;

  if (sActionData.flags & 1) {
    struct DuelCard *zone = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];
    u16 destroyedId = CARD_NONE;

    /* ponytail: expanded graveyard keeps every push; skip if zone already cleared. */
    if (zone != NULL && zone->id != CARD_NONE) {
      /* PG21: the loser's position is read before it leaves the field (Defense Position, face-up or a Set). */
      u8 loserDefense = zone->isDefending ? TRUE : FALSE;

      destroyedId = zone->id;
      if (CardDefersGraveyardEffectUntilBattleFinish(zone->id))
        gDeferGraveyardDrawBattleResolve = TRUE;
      MarkElementalHeroFlashBattleDestruction(zone->id);
      MarkElementalHeroCoreDestroyedFromField(zone);
      MarkTheSupremacySunDestroyedFromField(zone);
      EffectEvent_EmitSimple(EFFECT_EVENT_ON_BATTLE_DESTROY, zone->id, zone);
      EffectEvent_EmitSimple(EFFECT_EVENT_ON_LEAVE_FIELD, zone->id, zone);
      EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_BATTLE);
      ClearZoneAndSendMonToGraveyard2(zone, 0);
      EffectEvent_SetSentToGyCause(0);
      if ((sActionData.flags & 2) == 0)
        EmitBattleDestroysFor(DUEL_OPPONENT, gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16],
                              destroyedId, DUEL_PLAYER, loserDefense);
      TryOrichalcosShunorosSsAfterNormalMonsterBd(DUEL_PLAYER, destroyedId);
      fieldChanged = TRUE;
    }
  }
  if (sActionData.flags & 2) {
    struct DuelCard *zone = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];
    u16 destroyedId = CARD_NONE;

    if (zone != NULL && zone->id != CARD_NONE) {
      /* PG21: the loser's position is read before it leaves the field (Defense Position, face-up or a Set). */
      u8 loserDefense = zone->isDefending ? TRUE : FALSE;

      destroyedId = zone->id;
      if (CardDefersGraveyardEffectUntilBattleFinish(zone->id))
        gDeferGraveyardDrawBattleResolve = TRUE;
      MarkElementalHeroFlashBattleDestruction(zone->id);
      MarkElementalHeroCoreDestroyedFromField(zone);
      MarkTheSupremacySunDestroyedFromField(zone);
      EffectEvent_EmitSimple(EFFECT_EVENT_ON_BATTLE_DESTROY, zone->id, zone);
      EffectEvent_EmitSimple(EFFECT_EVENT_ON_LEAVE_FIELD, zone->id, zone);
      EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_BATTLE);
      ClearZoneAndSendMonToGraveyard2(zone, 1);
      EffectEvent_SetSentToGyCause(0);
      if ((sActionData.flags & 1) == 0)
        EmitBattleDestroysFor(DUEL_PLAYER, gFixedZones[sActionData.playerMonsterRow][sActionData.unkA],
                              destroyedId, DUEL_OPPONENT, loserDefense);
      TryOrichalcosShunorosSsAfterNormalMonsterBd(DUEL_OPPONENT, destroyedId);
      fieldChanged = TRUE;
    }
  }

  if (fieldChanged)
    EffectEvent_EmitSimple(EFFECT_EVENT_ON_FIELD_CHANGE, CARD_NONE, NULL);
  }

  /* ON_BATTLE_DAMAGE: once per side that lost LP, after the field is settled and before any duel end (see
   * EmitBattleDamageFor). The AI simulation does not emit it. */
  if (!gHideEffectText) {
    EmitBattleDamageFor(DUEL_PLAYER);
    EmitBattleDamageFor(DUEL_OPPONENT);
    EmitBattledEvents();
  }

  MarkVampireBabyBattleDestruction(
      sActionData.playerCardId, sActionData.opponentCardId, sActionData.flags);
  if (sActionData.flags & 4)
    DeclareLoser(0);
  if (sActionData.flags & 16)
    DeclareLoser(1);

  ApplyTheUnhappyMaidenBattleEffect();
  ApplyLightBarrierBattleEffect();
  ApplyElementalHeroKnospeBattleEffect();
  ApplyElementalHeroPoisonRoseBattleEffect();
  ApplyElementalHeroVolticBattleEffect();
  ApplyElementalHeroCoreBattleEffect();
  ApplyElementalHeroIceEdgeBattleEffect();
  ApplyArcanaForceViiChariotBattleEffect();
  ApplyAncientGearEngineerBattleEffect();
  ApplyYataGarasuBattleEffect();
  ApplyNeoSpacianGrandMoleBattleEffect();
  ApplyNeoSpacianGlowMossBattleEffect();
  ApplyNeoSpacianTwinkleMossBattleEffect();
  ApplyReptilianneGorgonBattleEffect();
  ApplyVennominonBattleDestroySs();
  ApplyRedDragonArchfiendBattleEffect();
  ApplyReptilianneScyllaBattleEffect();
  ApplyHarpieLady2FlipNegation();

  if ((sActionData.flags & (FLAG_GRAVEYARD_PLAYER | FLAG_GRAVEYARD_OPPONENT)) != 0) {
    if (CardDefersGraveyardEffectUntilBattleFinish(gDuel.duelistbattleState[DUEL_PLAYER].graveyard)
        || CardDefersGraveyardEffectUntilBattleFinish(gDuel.duelistbattleState[DUEL_OPPONENT].graveyard))
      gDeferGraveyardDrawBattleResolve = TRUE;
  }
}