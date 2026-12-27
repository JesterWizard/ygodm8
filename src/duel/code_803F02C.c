#include "global.h"
#define FLAG_GRAVEYARD_PLAYER 1
#define FLAG_GRAVEYARD_OPPONENT 2
#define FLAG_LOSER_PLAYER 4
#define FLAG_LOSER_OPPONENT 16
/*
enum {
  ATK_ACTION_ATTACK = 1,
  ATK_
};
*/

struct BattleActionData {
  unsigned short playerCardId;
  unsigned short playerCardAtkOrLifePointsMod;
  unsigned short playerCardDefense;
  unsigned short playerLifePoints;
  unsigned char playerCardAttribute;
  unsigned char playerMonsterRow;
  unsigned char playerMonsterCol; //playerMonsterCol/Zone
  unsigned short opponentCardId;
  unsigned short opponentCardAtkOrLifePointsMod;
  unsigned short opponentCardDefense;
  unsigned short opponentLifePoints;
  unsigned char opponentCardAttribute;
  unsigned char opponentMonsterRow;
  unsigned char opponentMonsterCol;
  unsigned char filler17;
//--------------
  unsigned char id;
  unsigned char flags;
  unsigned char playerIndex;
  unsigned char opponentIndex;
};
extern struct BattleActionData sActionData;

/*
unsigned char g8E0CFC0[] = {
  [DUEL_PLAYER] = FLAG_LOSER_PLAYER,
  [DUEL_OPPONENT] = FLAG_LOSER_OPPONENT
};
*/

static void DoNothingForUnusedAttackAction3 (void);
static void PlayerDirectAttack (void);
static void OpponentDirectAttack (void);
static void IncreasePlayerLifePoints (void);
static void DecreasePlayerLifePoints (void);
static void IncreaseOpponentLifePoints (void);
static void DecreaseOpponentLifePoints (void);
static void SetFlagPlayerGraveyard (void);
static void SetFlagOpponentGraveyard (void);
static void UpdateLifePointsAfterAction (void);
static unsigned char ResolveAtkVsAtkAttributeAdvantage (void);
static unsigned char ResolvePlayerAttackDefendingAttributeAdvantage (void);
static unsigned char ResolveOpponentAttackDefendingAttributeAdvantage (void);
static unsigned char ApplyPlayerAttributeAdvantageWhenPlayerAttacksDefendingMonster (void);
unsigned char ApplyOpponentAttributeAdvantageWhenPlayerAttacksDefendingMonster (void);
unsigned char ApplyPlayerAttributeAdvantageWhenOpponentAttacksDefendingMonster (void);
static unsigned char ApplyOpponentAttributeAdvantageWhenOpponentAttacksDefendingMonster (void);


extern unsigned char* g8E0CEE0[]; // array of string literals?
extern unsigned char* g8E0CF40[];
extern u16 g8E0CFA0[];
extern unsigned char g8E0CFC0[];
void ResetBattleResultCode (void);





//might be non-const (.data)
static const unsigned char sAttributeAdvantages[NUM_ATTRIBUTES] = {
  [ATTRIBUTE_NONE] = ATTRIBUTE_NONE,
  [ATTRIBUTE_SHADOW] = ATTRIBUTE_LIGHT,
  [ATTRIBUTE_LIGHT] = ATTRIBUTE_FIEND,
  [ATTRIBUTE_FIEND] = ATTRIBUTE_DREAM,
  [ATTRIBUTE_DREAM] = ATTRIBUTE_SHADOW,
  [ATTRIBUTE_PYRO] = ATTRIBUTE_FOREST,
  [ATTRIBUTE_FOREST] = ATTRIBUTE_WIND,
  [ATTRIBUTE_WIND] = ATTRIBUTE_EARTH,
  [ATTRIBUTE_EARTH] = ATTRIBUTE_THUNDER,
  [ATTRIBUTE_THUNDER] = ATTRIBUTE_AQUA,
  [ATTRIBUTE_AQUA] = ATTRIBUTE_PYRO,
  [ATTRIBUTE_DIVINE] = ATTRIBUTE_NONE
};

static const unsigned char sAttributeWeaknesses[NUM_ATTRIBUTES] = {
  [ATTRIBUTE_NONE] = ATTRIBUTE_NONE,
  [ATTRIBUTE_SHADOW] = ATTRIBUTE_DREAM,
  [ATTRIBUTE_LIGHT] = ATTRIBUTE_SHADOW,
  [ATTRIBUTE_FIEND] = ATTRIBUTE_LIGHT,
  [ATTRIBUTE_DREAM] = ATTRIBUTE_FIEND,
  [ATTRIBUTE_PYRO] = ATTRIBUTE_AQUA,
  [ATTRIBUTE_FOREST] = ATTRIBUTE_PYRO,
  [ATTRIBUTE_WIND] = ATTRIBUTE_FOREST,
  [ATTRIBUTE_EARTH] = ATTRIBUTE_WIND,
  [ATTRIBUTE_THUNDER] = ATTRIBUTE_EARTH,
  [ATTRIBUTE_AQUA] = ATTRIBUTE_THUNDER,
  [ATTRIBUTE_DIVINE] = ATTRIBUTE_NONE
};

unsigned char* GetCardTypeString (unsigned char cardType) {
  return g8E0CEE0[cardType];
}

//unused?
static unsigned char* GetJapaneseCardTypeString (unsigned char arg0) {
  return g8E0CF40[arg0];
}

//bitmask for flags
u16 GetBitMask (unsigned char arg0) {
  return g8E0CFA0[arg0];
}




// split?
static inline void SetLoserFlag_inline (unsigned char arg0) {
  sActionData.flags |= g8E0CFC0[arg0];
}

static void AttackAtkPositionMonster (void) {
  ResetBattleResultCode();
  if (ResolveAtkVsAtkAttributeAdvantage() != 1)
    return;
  if (sActionData.playerCardAtkOrLifePointsMod >= sActionData.opponentCardAtkOrLifePointsMod) {
    if (sActionData.playerCardAtkOrLifePointsMod > sActionData.opponentCardAtkOrLifePointsMod) {
      SetFlagOpponentGraveyard();
      if (sActionData.opponentLifePoints <= sActionData.playerCardAtkOrLifePointsMod - sActionData.opponentCardAtkOrLifePointsMod) {
        sActionData.opponentLifePoints = 0;
        SetLoserFlag_inline(sActionData.opponentIndex);
      }
      else
        sActionData.opponentLifePoints -= sActionData.playerCardAtkOrLifePointsMod - sActionData.opponentCardAtkOrLifePointsMod;
      gUnk2023EA0.resultCode = 1;
    }
    else {
      SetFlagPlayerGraveyard();
      SetFlagOpponentGraveyard();
      gUnk2023EA0.resultCode = 2;
    }
  }
  else {
    SetFlagPlayerGraveyard();
    if (sActionData.playerLifePoints <= sActionData.opponentCardAtkOrLifePointsMod - sActionData.playerCardAtkOrLifePointsMod) {
      sActionData.playerLifePoints = 0;
      SetLoserFlag_inline(sActionData.playerIndex);
    }
    else
      sActionData.playerLifePoints -= sActionData.opponentCardAtkOrLifePointsMod - sActionData.playerCardAtkOrLifePointsMod;
    gUnk2023EA0.resultCode = 3;
  }
}

static void PlayerAttackDefendingMonster (void) {
  ResetBattleResultCode();
  if (ResolvePlayerAttackDefendingAttributeAdvantage() != 1)
    return;
  if (sActionData.playerCardAtkOrLifePointsMod >= sActionData.opponentCardDefense) {
    if (sActionData.playerCardAtkOrLifePointsMod > sActionData.opponentCardDefense) {
      SetFlagOpponentGraveyard();
      gUnk2023EA0.resultCode = 4;
    }
    else
      gUnk2023EA0.resultCode = 5;
  }
  else {
    if (sActionData.playerLifePoints <= sActionData.opponentCardDefense - sActionData.playerCardAtkOrLifePointsMod) {
      sActionData.playerLifePoints = 0;
      SetLoserFlag_inline(sActionData.playerIndex);
    }
    else
      sActionData.playerLifePoints -= sActionData.opponentCardDefense - sActionData.playerCardAtkOrLifePointsMod;
    gUnk2023EA0.resultCode = 6;
  }
}

static void OpponentAttackDefendingMonster (void) {
  ResetBattleResultCode();
  if (ResolveOpponentAttackDefendingAttributeAdvantage() != 1)
    return;
  if (sActionData.playerCardDefense >= sActionData.opponentCardAtkOrLifePointsMod) {
    if (sActionData.playerCardDefense > sActionData.opponentCardAtkOrLifePointsMod) {
      if (sActionData.opponentLifePoints <= sActionData.playerCardDefense - sActionData.opponentCardAtkOrLifePointsMod) {
        sActionData.opponentLifePoints = 0;
        SetLoserFlag_inline(sActionData.opponentIndex);
      }
      else
        sActionData.opponentLifePoints -= sActionData.playerCardDefense - sActionData.opponentCardAtkOrLifePointsMod;
      gUnk2023EA0.resultCode = 7;
    }
    else
      gUnk2023EA0.resultCode = 8;
  }
  else {
    SetFlagPlayerGraveyard();
    gUnk2023EA0.resultCode = 9;
  }
}

static void CopyActionCardsToBattleResultData (void) {
  gUnk2023EA0.duelists[0].cardId = sActionData.playerCardId;
  gUnk2023EA0.duelists[0].cardAttribute = sActionData.playerCardAttribute;
  gUnk2023EA0.duelists[0].cardAttack = sActionData.playerCardAtkOrLifePointsMod;
  gUnk2023EA0.duelists[0].cardDefense = sActionData.playerCardDefense;
  gUnk2023EA0.duelists[1].cardId = sActionData.opponentCardId;
  gUnk2023EA0.duelists[1].cardAttribute = sActionData.opponentCardAttribute;
  gUnk2023EA0.duelists[1].cardAttack = sActionData.opponentCardAtkOrLifePointsMod;
  gUnk2023EA0.duelists[1].cardDefense = sActionData.opponentCardDefense;
}

void CheckGraveyardAndLoserFlags (void) {
  if (sActionData.flags & FLAG_GRAVEYARD_PLAYER)
    ClearZoneAndSendMonToGraveyard2(gFixedZones[sActionData.playerMonsterRow][sActionData.playerMonsterCol], 0);
  if (sActionData.flags & FLAG_GRAVEYARD_OPPONENT)
    ClearZoneAndSendMonToGraveyard2(gFixedZones[sActionData.opponentMonsterRow][sActionData.opponentMonsterCol], 1);
  if (sActionData.flags & FLAG_LOSER_PLAYER)
    DeclareLoser(0);
  if (sActionData.flags & FLAG_LOSER_OPPONENT)
    DeclareLoser(1);
}

void HandleAtkAndLifePointsAction (void) {
  sActionData.flags = 0;
  switch (sActionData.id) {
    case 1:
      AttackAtkPositionMonster();
      break;
    case 2:
      PlayerAttackDefendingMonster();
      break;
    case 3:
      DoNothingForUnusedAttackAction3();
      break;
    case 4:
      PlayerDirectAttack();
      break;
    case 5:
      OpponentAttackDefendingMonster();
      break;
    case 6:
      OpponentDirectAttack();
      break;
    case 7:
      IncreasePlayerLifePoints();
      break;
    case 8:
      DecreasePlayerLifePoints();
      break;
    case 9:
      DecreaseOpponentLifePoints();
      break;
    case 10:
      IncreaseOpponentLifePoints();
      break;
  }
  UpdateLifePointsAfterAction();
  CopyActionCardsToBattleResultData();
}

static void DoNothingForUnusedAttackAction3 (void) {
}

static void PlayerDirectAttack (void) {
  ResetBattleResultCode();
  if (sActionData.opponentLifePoints <= sActionData.playerCardAtkOrLifePointsMod) {
    sActionData.opponentLifePoints = 0;
    SetLoserFlag_inline(sActionData.opponentIndex);
  }
  else
    sActionData.opponentLifePoints -= sActionData.playerCardAtkOrLifePointsMod;
  gUnk2023EA0.resultCode = 10;
}

static void OpponentDirectAttack (void) {
  ResetBattleResultCode();
  if (sActionData.playerLifePoints <= sActionData.opponentCardAtkOrLifePointsMod) {
    sActionData.playerLifePoints = 0;
    SetLoserFlag_inline(sActionData.playerIndex);
  }
  else
    sActionData.playerLifePoints-= sActionData.opponentCardAtkOrLifePointsMod;
  gUnk2023EA0.resultCode = 15;
}

static void IncreasePlayerLifePoints (void) {
  if (sActionData.playerLifePoints + sActionData.playerCardAtkOrLifePointsMod > 65000)
    sActionData.playerLifePoints = 65000;
  else
    sActionData.playerLifePoints += sActionData.playerCardAtkOrLifePointsMod;
}

static void DecreasePlayerLifePoints (void) {
  if (sActionData.playerLifePoints - sActionData.playerCardAtkOrLifePointsMod <= 0) {
    sActionData.playerLifePoints = 0;
    SetLoserFlag_inline(sActionData.playerIndex);
  }
  else
    sActionData.playerLifePoints -= sActionData.playerCardAtkOrLifePointsMod;
}

static void IncreaseOpponentLifePoints (void) {
  if (sActionData.opponentLifePoints + sActionData.opponentCardAtkOrLifePointsMod > 65000)
    sActionData.opponentLifePoints = 65000;
  else
    sActionData.opponentLifePoints += sActionData.opponentCardAtkOrLifePointsMod;
}

static void DecreaseOpponentLifePoints (void) {
  if (sActionData.opponentLifePoints - sActionData.opponentCardAtkOrLifePointsMod <= 0) {
    sActionData.opponentLifePoints = 0;
    SetLoserFlag_inline(sActionData.opponentIndex);
  }
  else
    sActionData.opponentLifePoints -= sActionData.opponentCardAtkOrLifePointsMod;
}

static void SetFlagPlayerGraveyard (void) {
  sActionData.flags |= FLAG_GRAVEYARD_PLAYER;
}

static void SetFlagOpponentGraveyard (void) {
  sActionData.flags |= FLAG_GRAVEYARD_OPPONENT;
}

static void UpdateLifePointsAfterAction (void) {
  gDuelLifePoints[sActionData.playerIndex] = sActionData.playerLifePoints;
  gUnk2023EA0.duelists[0].lifePointsAfterDamage = sActionData.playerLifePoints;
  gDuelLifePoints[sActionData.opponentIndex] = sActionData.opponentLifePoints;
  gUnk2023EA0.duelists[1].lifePointsAfterDamage = sActionData.opponentLifePoints;
}

static void SetLoserFlag (unsigned char arg0) {
  sActionData.flags |= g8E0CFC0[arg0];
}

void CheckLoserFlags (void) {
  if (sActionData.flags & FLAG_LOSER_PLAYER)
    DeclareLoser(DUEL_PLAYER);
  if (sActionData.flags & FLAG_LOSER_OPPONENT)
    DeclareLoser(DUEL_OPPONENT);
}

static void SetActionPlayerDirectAttack (unsigned char fixedZoneId) {
  sActionData.id = 4;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.playerCardId = gFixedZones[2][fixedZoneId]->id;
  gStatMod.card = gFixedZones[2][fixedZoneId]->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(gFixedZones[2][fixedZoneId]);
  SetFinalStat(&gStatMod);
  sActionData.playerCardAtkOrLifePointsMod = gCardInfo.atk;
  sActionData.playerCardDefense = gCardInfo.def;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  gUnk2023EA0.duelists[0].initialLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  gUnk2023EA0.duelists[1].initialLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  sActionData.playerMonsterCol = fixedZoneId;
  sActionData.playerMonsterRow = 2;
}

static void SetActionOpponentDirectAttack (unsigned char fixedZoneId) {
  sActionData.id = 6;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.opponentCardId = gFixedZones[1][fixedZoneId]->id;
  gStatMod.card = gFixedZones[1][fixedZoneId]->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(gFixedZones[1][fixedZoneId]);
  SetFinalStat(&gStatMod);
  sActionData.opponentCardAtkOrLifePointsMod = gCardInfo.atk;
  sActionData.opponentCardDefense = gCardInfo.def;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  gUnk2023EA0.duelists[0].initialLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  gUnk2023EA0.duelists[1].initialLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  sActionData.opponentMonsterCol = fixedZoneId;
  sActionData.opponentMonsterRow = 1;
}

static void SetActionAttackAtkPositionMonster (unsigned char playerFixedZoneId, unsigned char opponentFixedZoneId) {
  sActionData.id = 1;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.playerCardId = gFixedZones[2][playerFixedZoneId]->id;
  gStatMod.card = gFixedZones[2][playerFixedZoneId]->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(gFixedZones[2][playerFixedZoneId]);
  SetFinalStat(&gStatMod);
  sActionData.playerCardAtkOrLifePointsMod = gCardInfo.atk;
  sActionData.playerCardDefense = gCardInfo.def;
  sActionData.playerCardAttribute = gCardInfo.attribute;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  gUnk2023EA0.duelists[0].initialLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.playerMonsterCol = playerFixedZoneId;
  sActionData.playerMonsterRow = 2;
  sActionData.opponentCardId = gFixedZones[1][opponentFixedZoneId]->id;
  gStatMod.card = gFixedZones[1][opponentFixedZoneId]->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(gFixedZones[1][opponentFixedZoneId]);
  SetFinalStat(&gStatMod);
  sActionData.opponentCardAtkOrLifePointsMod = gCardInfo.atk;
  sActionData.opponentCardDefense = gCardInfo.def;
  sActionData.opponentCardAttribute = gCardInfo.attribute;
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  gUnk2023EA0.duelists[1].initialLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  sActionData.opponentMonsterCol = opponentFixedZoneId;
  sActionData.opponentMonsterRow = 1;
}

static void SetActionPlayerAttackDefendingMonster (unsigned char playerFixedZoneId, unsigned char opponentFixedZoneId) {
  sActionData.id = 2;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.playerCardId = gFixedZones[2][playerFixedZoneId]->id;
  gStatMod.card = gFixedZones[2][playerFixedZoneId]->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(gFixedZones[2][playerFixedZoneId]);
  SetFinalStat(&gStatMod);
  sActionData.playerCardAtkOrLifePointsMod = gCardInfo.atk;
  sActionData.playerCardDefense = gCardInfo.def;
  sActionData.playerCardAttribute = gCardInfo.attribute;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  gUnk2023EA0.duelists[0].initialLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.playerMonsterCol = playerFixedZoneId;
  sActionData.playerMonsterRow = 2;
  sActionData.opponentCardId = gFixedZones[1][opponentFixedZoneId]->id;
  gStatMod.card = gFixedZones[1][opponentFixedZoneId]->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(gFixedZones[1][opponentFixedZoneId]);
  SetFinalStat(&gStatMod);
  sActionData.opponentCardAtkOrLifePointsMod = gCardInfo.atk;
  sActionData.opponentCardDefense = gCardInfo.def;
  sActionData.opponentCardAttribute = gCardInfo.attribute;
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  gUnk2023EA0.duelists[1].initialLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  sActionData.opponentMonsterCol = opponentFixedZoneId;
  sActionData.opponentMonsterRow = 1;
}

static void SetActionOpponentAttackDefendingMonster (unsigned char playerFixedZoneId, unsigned char opponentFixedZoneId) {
  sActionData.id = 5;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.playerCardId = gFixedZones[2][playerFixedZoneId]->id;
  gStatMod.card = gFixedZones[2][playerFixedZoneId]->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(gFixedZones[2][playerFixedZoneId]);
  SetFinalStat(&gStatMod);
  sActionData.playerCardAtkOrLifePointsMod = gCardInfo.atk;
  sActionData.playerCardDefense = gCardInfo.def;
  sActionData.playerCardAttribute = gCardInfo.attribute;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  gUnk2023EA0.duelists[0].initialLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.playerMonsterCol = playerFixedZoneId;
  sActionData.playerMonsterRow = 2;
  sActionData.opponentCardId = gFixedZones[1][opponentFixedZoneId]->id;
  gStatMod.card = gFixedZones[1][opponentFixedZoneId]->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(gFixedZones[1][opponentFixedZoneId]);
  SetFinalStat(&gStatMod);
  sActionData.opponentCardAtkOrLifePointsMod = gCardInfo.atk;
  sActionData.opponentCardDefense = gCardInfo.def;
  sActionData.opponentCardAttribute = gCardInfo.attribute;
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  gUnk2023EA0.duelists[1].initialLifePoints = gDuelLifePoints[DUEL_OPPONENT];
  sActionData.opponentMonsterCol = opponentFixedZoneId;
  sActionData.opponentMonsterRow = 1;
}

void SetAttackActionDirectAttack (int attackerFixedZoneId) {
  unsigned char attackerFixedZoneId_uchar = attackerFixedZoneId;
  switch (WhoseTurn()) {
    case 0:
      SetActionPlayerDirectAttack(attackerFixedZoneId_uchar);
      break;
    case 1:
      SetActionOpponentDirectAttack(attackerFixedZoneId_uchar);
      break;
  }
}

//TODO: this deals with attacking another monster card, not direct attack
void SetAttackAction (int arg0, int arg1) {
  unsigned char arg0_u8 = arg0;
  unsigned char arg1_u8 = arg1;
  switch (WhoseTurn()) {
    case DUEL_PLAYER:
      if (gFixedZones[1][arg1_u8]->isDefending)
        SetActionPlayerAttackDefendingMonster(arg0_u8, arg1_u8);
      else
        SetActionAttackAtkPositionMonster(arg0_u8, arg1_u8);
      break;
    case DUEL_OPPONENT:
      if (!gFixedZones[2][arg0_u8]->isDefending)
        SetActionAttackAtkPositionMonster(arg0_u8, arg1_u8);
      else
        SetActionOpponentAttackDefendingMonster(arg0_u8, arg1_u8);
      break;
  }
}

void SetPlayerLifePointsToAdd (unsigned lifePoints) {
  sActionData.id = 7;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.playerCardAtkOrLifePointsMod = lifePoints;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

void SetPlayerLifePointsToSubtract (unsigned lifePoints) {
  sActionData.id = 8;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.playerCardAtkOrLifePointsMod = lifePoints;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

void SetOpponentLifePointsToAdd (unsigned lifePoints) {
  sActionData.id = 10;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.opponentCardAtkOrLifePointsMod = lifePoints;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

void SetOpponentLifePointsToSubtract (unsigned lifePoints) {
  sActionData.id = 9;
  sActionData.playerIndex = 0;
  sActionData.opponentIndex = 1;
  sActionData.opponentCardAtkOrLifePointsMod = lifePoints;
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

// TODO: function doesn't return anything
static unsigned char ApplyPlayerAttributeAdvantageInAtkVsAtkBattle (void) {
  gUnk2023EA0.resultCode = 16;
  SetFlagOpponentGraveyard();
  if (sActionData.playerCardAtkOrLifePointsMod < sActionData.opponentCardAtkOrLifePointsMod)
    return;
  if (sActionData.playerCardAtkOrLifePointsMod <= sActionData.opponentCardAtkOrLifePointsMod)
    return;
  if (sActionData.opponentLifePoints <= sActionData.playerCardAtkOrLifePointsMod - sActionData.opponentCardAtkOrLifePointsMod) {
    sActionData.opponentLifePoints = 0;
    SetLoserFlag(sActionData.opponentIndex);
  }
  else
    sActionData.opponentLifePoints -= sActionData.playerCardAtkOrLifePointsMod - sActionData.opponentCardAtkOrLifePointsMod;
}

// TODO: function doesn't return anything
//(is it UB only if return val of the function is used?)
static unsigned char ApplyOpponentAttributeAdvantageInAtkVsAtkBattle (void) {
  gUnk2023EA0.resultCode = 17;
  SetFlagPlayerGraveyard();
  if (sActionData.playerCardAtkOrLifePointsMod > sActionData.opponentCardAtkOrLifePointsMod)
    return;
  if (sActionData.playerCardAtkOrLifePointsMod >= sActionData.opponentCardAtkOrLifePointsMod)
    return;
  if (sActionData.playerLifePoints <= sActionData.opponentCardAtkOrLifePointsMod - sActionData.playerCardAtkOrLifePointsMod) {
    sActionData.playerLifePoints = 0;
    SetLoserFlag(sActionData.playerIndex);
  }
  else
    sActionData.playerLifePoints -= sActionData.opponentCardAtkOrLifePointsMod - sActionData.playerCardAtkOrLifePointsMod;
}

//TODO: create constants: e.g. ATTACKER_ATTR_BEATS_DEFENDER
static inline unsigned char GetAttributeAdvantageResultInline (unsigned char a, unsigned char b) {
  if (a == ATTRIBUTE_DIVINE || b == ATTRIBUTE_DIVINE)
    return 1;
  if (sAttributeAdvantages[a] == b) //if a beats b
    return 0;
  else if (sAttributeWeaknesses[a] == b) //if b beats a
    return 2;
  return 1;
}

static unsigned char ResolveAtkVsAtkAttributeAdvantage (void) {
  unsigned char r4 = GetAttributeAdvantageResultInline(sActionData.playerCardAttribute, sActionData.opponentCardAttribute);
  switch (r4) {
    case 0:
      ApplyPlayerAttributeAdvantageInAtkVsAtkBattle();
      break;
    case 1:
      break;
    case 2:
      ApplyOpponentAttributeAdvantageInAtkVsAtkBattle();
      break;
  }
  return r4;
}

static unsigned char ResolvePlayerAttackDefendingAttributeAdvantage (void) {
  unsigned char r4 = GetAttributeAdvantageResultInline(sActionData.playerCardAttribute, sActionData.opponentCardAttribute);
  switch (r4) {
    case 0:
      ApplyPlayerAttributeAdvantageWhenPlayerAttacksDefendingMonster();
      break;
    case 1:
      break;
    case 2:
      ApplyOpponentAttributeAdvantageWhenPlayerAttacksDefendingMonster();
      break;
  }
  return r4;
}

static unsigned char ResolveOpponentAttackDefendingAttributeAdvantage (void) {
  unsigned char r4 = GetAttributeAdvantageResultInline(sActionData.playerCardAttribute, sActionData.opponentCardAttribute);
  switch (r4) {
    case 0:
      ApplyPlayerAttributeAdvantageWhenOpponentAttacksDefendingMonster();
      break;
    case 1:
      break;
    case 2:
      ApplyOpponentAttributeAdvantageWhenOpponentAttacksDefendingMonster();
      break;
  }
  return r4;
}

unsigned char GetAttributeAdvantageResult (unsigned char a, unsigned char b) {
  if (a == ATTRIBUTE_DIVINE)
    return 1;
  if (b == ATTRIBUTE_DIVINE)
    return 1;
  if (sAttributeAdvantages[a] == b)
    return 0;
  else if (sAttributeWeaknesses[a] == b)
    return 2;
  return 1;
}

// TODO: function returns nothing
static unsigned char ApplyPlayerAttributeAdvantageWhenPlayerAttacksDefendingMonster (void) {
  gUnk2023EA0.resultCode = 16;
  SetFlagOpponentGraveyard();
}
// ApplyOpponentAttributeAdvantageWhenPlayerAttacksDefendingMonster/64 only match if the flag setter is seen as returning a value
// at the call site (it keeps r0 reserved across the comparison that follows).
#define SET_GRAVEYARD_FLAG(setter) ((unsigned char (*)(void))setter)()

unsigned char ApplyOpponentAttributeAdvantageWhenPlayerAttacksDefendingMonster (void) {
  gUnk2023EA0.resultCode = 17;
  SET_GRAVEYARD_FLAG(SetFlagPlayerGraveyard);
  if (sActionData.playerCardAtkOrLifePointsMod < sActionData.opponentCardDefense) {
    if (sActionData.playerLifePoints <= sActionData.opponentCardDefense - sActionData.playerCardAtkOrLifePointsMod) {
      sActionData.playerLifePoints = 0;
      SetLoserFlag(sActionData.playerIndex);
    }
    else
      sActionData.playerLifePoints -= sActionData.opponentCardDefense - sActionData.playerCardAtkOrLifePointsMod;
  }
}

unsigned char ApplyPlayerAttributeAdvantageWhenOpponentAttacksDefendingMonster (void) {
  gUnk2023EA0.resultCode = 16;
  SET_GRAVEYARD_FLAG(SetFlagOpponentGraveyard);
  if (sActionData.playerCardDefense > sActionData.opponentCardAtkOrLifePointsMod) {
    if (sActionData.opponentLifePoints <= sActionData.playerCardDefense - sActionData.opponentCardAtkOrLifePointsMod) {
      sActionData.opponentLifePoints = 0;
      SetLoserFlag(sActionData.opponentIndex);
    }
    else
      sActionData.opponentLifePoints -= sActionData.playerCardDefense - sActionData.opponentCardAtkOrLifePointsMod;
  }
}

static unsigned char ApplyOpponentAttributeAdvantageWhenOpponentAttacksDefendingMonster (void) {
  gUnk2023EA0.resultCode = 17;
  SetFlagPlayerGraveyard();
}



// new file?
extern s8 gE0CFDC[];
extern s8 gE0CFF4[];
extern s8 g80DF790[];

int GetTypeGroup (u16 cardId) {
  if (cardId == CARD_NONE)
    return 0;
  SetCardInfo(cardId);
  return gE0CFDC[gCardInfo.type];
}

int GetSpellType (u16 cardId) {
  SetCardInfo(cardId);
  return gE0CFF4[gCardInfo.spellEffect];
}

static void DoNothingStub803FD10 (void) {
}

void ClearBattleResultData (void) {
  gUnk2023EA0.duelists[0].cardId = 0;
  gUnk2023EA0.duelists[0].initialLifePoints = 0;
  gUnk2023EA0.duelists[0].lifePointsAfterDamage = 0;
  gUnk2023EA0.duelists[0].cardAttack = 0;
  gUnk2023EA0.duelists[0].cardDefense = 0;
  gUnk2023EA0.duelists[0].cardAttribute = 0;
  gUnk2023EA0.duelists[1].cardId = 0;
  gUnk2023EA0.duelists[1].initialLifePoints = 0;
  gUnk2023EA0.duelists[1].lifePointsAfterDamage = 0;
  gUnk2023EA0.duelists[1].cardAttack = 0;
  gUnk2023EA0.duelists[1].cardDefense = 0;
  gUnk2023EA0.duelists[1].cardAttribute = 0;
  gUnk2023EA0.resultCode = 0;
}

void ResetBattleResultCode (void) {
  gUnk2023EA0.resultCode = 0;
}

void MirrorBattleResultCode (void) {
  gUnk2023EA0.resultCode = g80DF790[gUnk2023EA0.resultCode];
}




static CONST_DATA unsigned short g8E0D08C[][5] = {
  CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE,
  CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE,
  CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE,
  CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE,
  CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE, CARD_NONE
};

static CONST_DATA unsigned char g8E0D0BE[][5] = {
  FALSE, FALSE, FALSE, FALSE, FALSE,
  FALSE, FALSE, FALSE, FALSE, FALSE,
  FALSE, FALSE, FALSE, FALSE, FALSE,
  FALSE, FALSE, FALSE, FALSE, FALSE,
  FALSE, FALSE, FALSE, FALSE, FALSE
};

static CONST_DATA unsigned char g8E0D0D7[][5] = {
  FALSE, FALSE, FALSE, FALSE, FALSE,
  FALSE, FALSE, FALSE, FALSE, FALSE,
  FALSE, FALSE, FALSE, FALSE, FALSE,
  FALSE, FALSE, FALSE, FALSE, FALSE,
  FALSE, FALSE, FALSE, FALSE, FALSE
};

void InitBoard (void) {
  unsigned char i, j;
  InitDuelZonePtrs(2);
  for (i = 0; i < 4; i++)
    for (j = 0; j < 5; j++)
      ClearZone(&gDuel.board[i][j]);
  for (i = 0; i < 4; i++)
    for (j = 0; j < 5; j++) {
      gDuel.board[i][j].id = g8E0D08C[i][j];
      gDuel.board[i][j].isFaceUp = g8E0D0BE[i][j];
      gDuel.board[i][j].isDefending = g8E0D0D7[i][j];
    }
  for (i = 0; i < 2; i++)
    for (j = 0; j < 5; j++) {
      ClearZone(&gDuel.hands[i][j]);
      TryDrawingCard(i);
    }
  gDuel.field = gDuelData.duelist.field;
  for (i = 0; i < 2; i++) {
    gDuel.duelistbattleState[i].sorlTurns = 0;
    gDuel.duelistbattleState[i].defenseBlocked = 0;
    gDuel.duelistbattleState[i].graveyard = CARD_NONE;
    UnblockSummoning(i);
  }
}

void InitDuelZonePtrs (int unused) {
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gFixedZones[0][i] = &gDuel.board[0][4-i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gFixedZones[1][i] = &gDuel.board[1][4-i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gFixedZones[2][i] = &gDuel.board[2][i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gFixedZones[3][i] = &gDuel.board[3][i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gFixedZones[4][i] = &gDuel.hands[DUEL_PLAYER][i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gTurnZones[0][i] = &gDuel.board[0][i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gTurnZones[1][i] = &gDuel.board[1][i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gTurnZones[2][i] = &gDuel.board[2][i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gTurnZones[3][i] = &gDuel.board[3][i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gTurnZones[4][i] = &gDuel.hands[DUEL_PLAYER][i];
  gTurnDuelistBattleState[ACTIVE_DUELIST] = &gDuel.duelistbattleState[DUEL_PLAYER];
  gTurnDuelistBattleState[INACTIVE_DUELIST] = &gDuel.duelistbattleState[DUEL_OPPONENT];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gTurnHands[ACTIVE_DUELIST][i] = &gDuel.hands[DUEL_PLAYER][i];
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    gTurnHands[INACTIVE_DUELIST][i] = &gDuel.hands[DUEL_OPPONENT][i];
}

void UpdateDuelZonePtrs (unsigned char turn) {
  unsigned char i;
  if (turn == ACTIVE_DUELIST) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[0][i] = &gDuel.board[0][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[1][i] = &gDuel.board[1][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[2][i] = &gDuel.board[2][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[3][i] = &gDuel.board[3][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[4][i] = &gDuel.hands[DUEL_PLAYER][i];
    gTurnDuelistBattleState[ACTIVE_DUELIST] = &gDuel.duelistbattleState[DUEL_PLAYER];
    gTurnDuelistBattleState[INACTIVE_DUELIST] = &gDuel.duelistbattleState[DUEL_OPPONENT];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnHands[ACTIVE_DUELIST][i] = &gDuel.hands[DUEL_PLAYER][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnHands[INACTIVE_DUELIST][i] = &gDuel.hands[DUEL_OPPONENT][i];
  }
  else {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[0][i] = &gDuel.board[3][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[1][i] = &gDuel.board[2][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[2][i] = &gDuel.board[1][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[3][i] = &gDuel.board[0][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnZones[4][i] = &gDuel.hands[DUEL_OPPONENT][i];
    gTurnDuelistBattleState[ACTIVE_DUELIST] = &gDuel.duelistbattleState[DUEL_OPPONENT];
    gTurnDuelistBattleState[INACTIVE_DUELIST] = &gDuel.duelistbattleState[DUEL_PLAYER];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnHands[ACTIVE_DUELIST][i] = &gDuel.hands[DUEL_OPPONENT][i];
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      gTurnHands[INACTIVE_DUELIST][i] = &gDuel.hands[DUEL_PLAYER][i];
  }
}

//this could be a non-static inline (ResetTempStage a few functions below)
static inline void ResetTempStage_inline (struct DuelCard *zone) {
    zone->tempStage = 0;
}

void ResetTempStagesForAllCards (void) {
  unsigned char i, j;
  for (i = 0; i < 4; i++)
    for (j = 0; j < 5; j++)
      ResetTempStage_inline(&gDuel.board[i][j]);
  for (i = 0; i < 2; i++)
    for (j = 0; j < 5; j++)
      ResetTempStage_inline(&gDuel.hands[i][j]);
}

void ClearZone (struct DuelCard *zone) {
  zone->id = CARD_NONE;
  zone->isFaceUp = 0;
  zone->isLocked = 0;
  zone->isDefending = 0;
  zone->reservedFlag2 = 0;
  zone->reservedFlag3 = 0;
  ResetPermStage(zone);
  ResetTempStage(zone);
  zone->specialSummon = 0;
  zone->willChangeSides = 0;
}

void SetBoardZoneCardId (unsigned char col, unsigned char fixedRow, u16 cardId) {
  gDuel.board[fixedRow][col].id = cardId;
}

u16 GetBoardZoneCardId (unsigned char col, unsigned char fixedRow) {
  return gDuel.board[fixedRow][col].id;
}

void FlipCardFaceUp (struct DuelCard *zone) {
  zone->isFaceUp = 1;
}

void FlipCardFaceDown (struct DuelCard *zone) {
  zone->isFaceUp = 0;
}

bool8 IsCardFaceUp (struct DuelCard *zone) {
  return zone->isFaceUp;
}

void ResetPermStage (struct DuelCard *zone) {
  zone->permStage = 0;
}

void IncrementPermStage (struct DuelCard *zone) {
  if (zone->permStage < 127)
    zone->permStage++;
}

void DecrementPermStage (struct DuelCard *zone) {
  if (zone->permStage > -128)
    zone->permStage--;
}

void IncreasePermStageByAmount (struct DuelCard *zone, unsigned char amt) {
  for (; amt; amt--)
    if (zone->permStage < 127)
      zone->permStage++;
}

//unused?
void DecreasePermStageByAmount (struct DuelCard *zone, unsigned char amt) {
  for (; amt; amt--)
    if (zone->permStage > -128)
      zone->permStage--;
}

void ResetTempStage (struct DuelCard *zone) {
  zone->tempStage = 0;
}

void IncrementTempStage (struct DuelCard *zone) {
  if (zone->tempStage < 127)
    zone->tempStage++;
}

void DecrementTempStage (struct DuelCard *zone) {
  if (zone->tempStage > -128)
    zone->tempStage--;
}

// unused?
void IncreaseTempStageByAmount (struct DuelCard *zone, unsigned char amt) {
  for (; amt; amt--)
    if (zone->tempStage < 127)
      zone->tempStage++;
}

// unused?
void DecreaseTempStageByAmount (struct DuelCard *zone, unsigned char amt) {
  for (; amt; amt--)
    if (zone->tempStage > -128)
      zone->tempStage--;
}

// unused?
void SetBoardZoneFlagBit (unsigned char col, unsigned char row, unsigned char arg2) {
  gDuel.board[row][col].specialSummon |= GetBitMask(arg2);
}

// unused?
void ClearBoardZoneFlagBit (unsigned char col, unsigned char row, unsigned char arg2) {
  gDuel.board[row][col].specialSummon &= ~GetBitMask(arg2);
}

// unused?
void BlockSummoning (unsigned char player) {
  gDuel.duelistbattleState[player].summoningBlocked = 1;
}

void BlockTurnSummoning (unsigned char currPlayer) {
  gTurnDuelistBattleState[currPlayer]->summoningBlocked = 1;
}

void UnblockSummoning (unsigned char player) {
  gDuel.duelistbattleState[player].summoningBlocked = 0;
}

void UnblockTurnSummoning (unsigned char currPlayer) {
  gTurnDuelistBattleState[currPlayer]->summoningBlocked = 0;
}

void LockMonsterCardsInRow (unsigned char turnRow) {
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[turnRow][i]->id != CARD_NONE && GetTypeGroup(gTurnZones[turnRow][i]->id) == TYPE_GROUP_MONSTER)
      gTurnZones[turnRow][i]->isLocked = 1;
}

void UnlockCardsInRow (unsigned char turnRow) {
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[turnRow][i]->id != CARD_NONE)
      gTurnZones[turnRow][i]->isLocked = 0;
}

// unused?
void UnlockAllZones (void) {
  unsigned char i, j;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    for (j = 0; j < 5; j++)
      if (gTurnZones[i][j]->id != CARD_NONE)
        gTurnZones[i][j]->isLocked = 0;
}

void FlipAtkPosCardsFaceUp (unsigned char turnRow) {
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[turnRow][i]->id != CARD_NONE && !gTurnZones[turnRow][i]->isDefending)
      gTurnZones[turnRow][i]->isFaceUp = 1;
}

// unused?
void ToggleDefenseModeAtCoords (unsigned char col, unsigned char fixedRow) {
  if (!gDuel.board[fixedRow][col].isDefending)
    gDuel.board[fixedRow][col].isDefending = TRUE;
  else
    gDuel.board[fixedRow][col].isDefending = FALSE;
}

void SetPermStage (struct DuelCard *zone, int permStage) {
  zone->permStage = permStage;
}

int PermStage (struct DuelCard *zone) {
  return zone->permStage;
}

// unused?
void SetTempStage (struct DuelCard *zone, unsigned char tempStage) {
  zone->tempStage = tempStage;
}

// unused?
s8 GetTempStage (struct DuelCard *zone) {
  return zone->tempStage;
}

int GetFinalStage (struct DuelCard *zone) {
  int stage = zone->permStage + zone->tempStage;
  if (stage > 127)
    stage = 127;
  if (stage < -128)
    stage = -128;
  return (s8)stage;
}

//DuelLockCard, LockDuelCard?
void LockCard (struct DuelCard *zone) {
  zone->isLocked = 1;
}

void UnlockCard (struct DuelCard *zone) {
  zone->isLocked = 0;
}

bool32 IsCardLocked (struct DuelCard *zone) {
  return zone->isLocked;
}

// unused?
void ClearBoardZoneFlags (unsigned char col, unsigned char row) {
  gDuel.board[row][col].specialSummon = 0;
}

// unused?
void InitSorlTurnsForPlayerIndex (unsigned char arg0) {
  gDuel.duelistbattleState[arg0].sorlTurns = 3;
}

// unused?
void DecrementSorlTurnsForPlayerIndex (unsigned char arg0) {
  if (gDuel.duelistbattleState[arg0].sorlTurns)
    gDuel.duelistbattleState[arg0].sorlTurns--;
}

void InitSorlTurns (unsigned char currOpponent) {
  gTurnDuelistBattleState[currOpponent]->sorlTurns = 3;
}

void DecrementSorlTurns (unsigned char currPlayer) {
  if (gTurnDuelistBattleState[currPlayer]->sorlTurns)
    gTurnDuelistBattleState[currPlayer]->sorlTurns--;
}

struct {
  unsigned a;
  u16 b;
} extern gOamBuffer[];

// tile indexes, only the last one is used
static CONST_DATA unsigned short gE0D0F0[] = {
  0x200,
  0x208,
  0x280,
  0x180
};

extern u16 g80DFDA4[];


unsigned GetBoardCursorCornerYCoord (enum CursorCorner);
u16 GetBoardCursorCornerXCoord (enum CursorCorner);


// cursor oam data (same tile is used for all 4 corners, with HV flips)
void UpdateBoardCursorOam (void) {
  u16 ight;
  //top left
  gOamBuffer[0].a = ((GetBoardCursorCornerYCoord(BOARD_CURSOR_TOP_LEFT) & 0xFF) | ((GetBoardCursorCornerXCoord(BOARD_CURSOR_TOP_LEFT) << 16 & 0x01FF0000))) | 0x80000000;
  gOamBuffer[0].b = gE0D0F0[3] | 0xA800;

  // top right
  gOamBuffer[1].a = ((GetBoardCursorCornerYCoord(BOARD_CURSOR_TOP_RIGHT) & 0xFF) | ((GetBoardCursorCornerXCoord(BOARD_CURSOR_TOP_RIGHT) << 16 & 0x01FF0000))) | 0x90000000;
  gOamBuffer[1].b = gE0D0F0[3] | 0xA800;

  // bottom left
  gOamBuffer[2].a = ((GetBoardCursorCornerYCoord(BOARD_CURSOR_BOTTOM_LEFT) & 0xFF) | ((GetBoardCursorCornerXCoord(BOARD_CURSOR_BOTTOM_LEFT) << 16 & 0x01FF0000))) | 0xA0000000;
  gOamBuffer[2].b = gE0D0F0[3] | 0xA800;

  // bottom right
  gOamBuffer[3].a = ((GetBoardCursorCornerYCoord(BOARD_CURSOR_BOTTOM_RIGHT) & 0xFF) | ((GetBoardCursorCornerXCoord(BOARD_CURSOR_BOTTOM_RIGHT) << 16 & 0x01FF0000))) | 0xB0000000;
  ight = gE0D0F0[3];
  gOamBuffer[3].b = ight | 0xA800;
}

void CopySweepingCursorPalette (void) {
  CpuCopy16(g80DFDA4, gPaletteBuffer + 256 + 160, 32);
}

//copy tiles to obj vram in 2D mode, 4bpp
void CopyTilesToVram2D (unsigned char* dest, unsigned char* src) {
  unsigned char i, j, k;
  for (i = 0; i < 4; i++) {
    for (j = 0; j < 4; j++)
      for (k = 0; k < 32; k++)
        *dest++ = *src++;
    dest += 0x380;
  }
}

void HideBoardCursorOam (void) {
  u16* oam = (u16*)&gOamBuffer;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
}

extern unsigned char gDFBA4[];

// copy sprite data (tiles, oam, and palette) to buffers.
void CopyBoardCursorGfxToBuffers (void) {
  CopyTilesToVram2D(&gBgVram.cbb4[gE0D0F0[3] * 32], gDFBA4);
  CopySweepingCursorPalette();
  UpdateBoardCursorOam();
}

// CopyDuelCard? or DuelCopyCard?
void CopyCard (struct DuelCard *dst, struct DuelCard *src) {
  dst->id = src->id;
  SetPermStage(dst, PermStage(src));
  ResetTempStage(dst);
  dst->specialSummon = src->specialSummon;
  dst->isFaceUp = src->isFaceUp;
  dst->isLocked = src->isLocked;
  dst->isDefending = src->isDefending;
  dst->reservedFlag2 = src->reservedFlag2;
  dst->reservedFlag3 = src->reservedFlag3;
  dst->willChangeSides = src->willChangeSides;
}

extern struct DuelCard gSelectedCard;

void SelectZone (struct DuelCard *zone) {
  CopyCard(&gSelectedCard, zone);
}

void CopySelectedCardToZone (struct DuelCard *zone) {
  CopyCard(zone, &gSelectedCard);
}

extern u16 gRepeatedOrNewButtons;
extern u16 gNewButtons;

static unsigned char ProcessInput (void) {
  if (gRepeatedOrNewButtons & DPAD_UP)
    return 1;
  if (gRepeatedOrNewButtons & DPAD_DOWN)
    return 2;
  if (gRepeatedOrNewButtons & DPAD_LEFT)
    return 3;
  if (gRepeatedOrNewButtons & DPAD_RIGHT)
    return 4;
  if (gNewButtons & A_BUTTON)
    return 5;
  if (gNewButtons & L_BUTTON)
    return 6;
  if (gNewButtons & R_BUTTON)
    return 7;
  if (gNewButtons & B_BUTTON)
    return 8;
  if (gRepeatedOrNewButtons & START_BUTTON)
    return 0;
  if (gRepeatedOrNewButtons & SELECT_BUTTON)
    return 0;
  return 0;
}


void UpdateDuelGfxExceptField (void);
void InitButtonMaps (void);
void DisplayCardInfoBar (void);
void AdjustBackgroundForCursorRowChange (unsigned char, unsigned char);
void MoveCursorUp (void);
void MoveCursorDown (void);
void MoveCursorLeft (void);
void MoveCursorRight (void);
void HandleAButtonAction (void);
void ShowAtkDefStatScreenUntilLReleased (void);
void FlushDuelTextboxTiles (void);
void ShowOpponentHandScreen (void);
void UpdateAllDuelGfx (void);
void HandleBButtonAction (void);

extern unsigned char gIsPlayerTurnOver;

void PlayerTurnMain (void) {
  gIsPlayerTurnOver = 0;
  UpdateDuelGfxExceptField();
  TryActivatingTurnEffects();
  if (IsDuelOver() == TRUE)
    return;
  TryActivatingPermanentEffects();
  if (IsDuelOver() == TRUE)
    return;
  InitButtonMaps();
  while (IsDuelOver() != TRUE && gIsPlayerTurnOver != TRUE) {
    unsigned char y = gDuelCursor.currentY;
    switch (ProcessInput()) {
      case 1:
        MoveCursorUp();
        DisplayCardInfoBar();
        AdjustBackgroundForCursorRowChange(y, gDuelCursor.currentY);
        break;
      case 2:
        MoveCursorDown();
        DisplayCardInfoBar();
        AdjustBackgroundForCursorRowChange(y, gDuelCursor.currentY);
        break;
      case 3:
        MoveCursorLeft();
        DisplayCardInfoBar();
        AdjustBackgroundForCursorRowChange(y, gDuelCursor.currentY);
        break;
      case 4:
        MoveCursorRight();
        DisplayCardInfoBar();
        AdjustBackgroundForCursorRowChange(y, gDuelCursor.currentY);
        break;
      case 5:
        HandleAButtonAction();
        break;
      case 6:
        ShowAtkDefStatScreenUntilLReleased();
        WaitForVBlank();
        FlushDuelTextboxTiles();
        break;
      case 7:
        ShowOpponentHandScreen();
        UpdateAllDuelGfx();
        break;
      case 8:
        HandleBButtonAction();
        WaitForVBlank();
        break;
      case 9:
        DeclareLoser(0);
        break;
      case 10:
        DeclareLoser(1);
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

extern u16 g80F09D0[]; // black tile
extern u16 g80F0F00[];
extern u16 g80F3160[];
extern u16 g80F0A50[][30];

void SetTileInTileMapBuffer(unsigned char, unsigned char, u16, u16);
u16 GetTileFromTileMapBuffer(unsigned char, unsigned char, u16);
void CopyCardIconPalette (void * dest);



// init bg1 (bg1 is used for B button menu and card stats at the bottom, alpha blended)
// also used for duel text
void InitBg1InfoBarGfx (void) {
  u16 i;
  u16 r6, r5;
  REG_BG1CNT = 0x5D09;
  gBG1HOFS = 0;
  gBG1VOFS = 0;
  CpuCopy16(g80F09D0, gBgVram.cbb2, 64);
  CpuCopy16(g80F0F00, &gPaletteBuffer[0x30], 32);
  CopyCardIconPalette(&gPaletteBuffer[0x40]);
  CpuCopy16(g80F3160, &gPaletteBuffer[0x70], 32);
  for (i = 0; i < 20; i++)
    CpuCopy16(g80F0A50[i], gBgVram.sbb1D[i], 64);
  r6 = GetTileFromTileMapBuffer(17, 19, 0xE800);
  r5 = GetTileFromTileMapBuffer(18, 19, 0xE800) & 0xFF00;
  for (i = 0; i < 2; i++)
    SetTileInTileMapBuffer(i + 18, 19, 0xE800, r6);
  for (i = 0; i < 12; i++)
    SetTileInTileMapBuffer(i + 8, 18, 0xE800, r5 | (i + 48));
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x8EA0;
  *((vu8*)REG_ADDR_WININ) = 0x36;
  REG_WINOUT = 0x1F;
}
