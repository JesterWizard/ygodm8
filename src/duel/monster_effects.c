#include "global.h"
#include "mods.h"
#include "card_anim.h"

// TODO: macroize if (!HideEffectText) statement? same in other effect files.

static void EffectRelinquished(void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    {
        u8 zone = HighestAtkMonInRowExceptGodCards(gTurnZones[1]);

        CopyCard(gTurnZones[gMonEffect.row][gMonEffect.zone], gTurnZones[1][zone]);

        gTurnZones[gMonEffect.row][gMonEffect.zone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->isLocked = FALSE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->reservedFlag2 = 0;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->specialSummon = 0;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->willChangeSides = FALSE;

        ClearZone(gTurnZones[1][zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = RELINQUISHED;
        ActivateCardEffectText();
    }
}

static void EffectThousandEyesRestrict(void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    {
        u8 zone = HighestAtkMonInRowExceptGodCards(gTurnZones[1]);

        CopyCard(gTurnZones[gMonEffect.row][gMonEffect.zone], gTurnZones[1][zone]);

        gTurnZones[gMonEffect.row][gMonEffect.zone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->isLocked = FALSE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->reservedFlag2 = 0;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->specialSummon = 0;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->willChangeSides = FALSE;
        IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
        IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);

        ClearZone(gTurnZones[1][zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = THOUSAND_EYES_RESTRICT;
        ActivateCardEffectText();
    }
}

static void EffectTimeWizard(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        if (gTurnZones[2][i]->id == BABY_DRAGON)
            gTurnZones[2][i]->id = THOUSAND_DRAGON;

        if (gTurnZones[2][i]->id == DARK_MAGICIAN)
            gTurnZones[2][i]->id = DARK_SAGE;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = TIME_WIZARD;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectCastleOfDarkIllusions(void)
{
    u8 i;

    gDuel.field = FIELD_YAMI;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id != CARD_NONE)
            gTurnZones[2][i]->isFaceUp = FALSE;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == CASTLE_OF_DARK_ILLUSIONS)
            gTurnZones[2][i]->isFaceUp = TRUE;

    if (!gHideEffectText)
    {
        SetDuelFieldGfx(gDuel.field);
        gCardEffectTextData.cardId = CASTLE_OF_DARK_ILLUSIONS;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectPumpkingTheKingOfGhosts(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        if (gTurnZones[2][i]->id == ARMORED_ZOMBIE)
            IncrementPermStage(gTurnZones[2][i]);
        if (gTurnZones[2][i]->id == DRAGON_ZOMBIE)
            IncrementPermStage(gTurnZones[2][i]);
        if (gTurnZones[2][i]->id == CLOWN_ZOMBIE)
            IncrementPermStage(gTurnZones[2][i]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = PUMPKING_THE_KING_OF_GHOSTS;
        ActivateCardEffectText();
    }
}

static void EffectCatapultTurtle(void)
{
    u8 i;
    u16 totalAtk = 0;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        if (gMonEffect.zone != i && gTurnZones[2][i]->id != CARD_NONE && !gTurnZones[2][i]->isLocked)
        {
            gStatMod.card = gTurnZones[2][i]->id;
            gStatMod.field = gDuel.field;
            gStatMod.stage = GetFinalStage(gTurnZones[2][i]);
            SetFinalStat(&gStatMod);
            totalAtk += gCardInfo.atk;
            ClearZoneAndSendMonToGraveyard(gTurnZones[2][i], ACTIVE_DUELIST);
        }
    }
    if (WhoseTurn() == DUEL_PLAYER)
        SetOpponentLifePointsToSubtract(totalAtk);
    else
        SetPlayerLifePointsToSubtract(totalAtk);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = CATAPULT_TURTLE;
        ActivateCardEffectText();
    }
}

static void EffectTrapMaster(void)
{
    if (NumEmptyZonesInRow(gTurnZones[3])) //num of empty zones
    {
        u8 zone = FirstEmptyZoneInRow(gTurnZones[3]); //return empty zone
        gTurnZones[3][zone]->id = ACID_TRAP_HOLE;
        gTurnZones[3][zone]->isFaceUp = FALSE;
        gTurnZones[3][zone]->isLocked = FALSE;
        gTurnZones[3][zone]->isDefending = FALSE;
        gTurnZones[3][zone]->reservedFlag2 = 0;
        gTurnZones[3][zone]->specialSummon = 0;
        ResetPermStage(gTurnZones[3][zone]);
        ResetTempStage(gTurnZones[3][zone]);
        gTurnZones[3][zone]->willChangeSides = FALSE;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = TRAP_MASTER;
        gCardEffectTextData.cardId2 = ACID_TRAP_HOLE;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectDarkMagicianGirl(void)
{
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == DARK_MAGICIAN)
        IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == DARK_MAGICIAN)
        IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = DARK_MAGICIAN_GIRL;
        gCardEffectTextData.cardId2 = DARK_MAGICIAN;
        ActivateCardEffectText();
    }
}

static void EffectGyakutennoMegami(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        if (gTurnZones[2][i]->id != CARD_NONE)
        {
            gStatMod.card = gTurnZones[2][i]->id;
            gStatMod.field = gDuel.field;
            gStatMod.stage = GetFinalStage(gTurnZones[2][i]);
            SetFinalStat(&gStatMod);
            if (gCardInfo.atk <= 500)
                IncrementPermStage(gTurnZones[2][i]);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = GYAKUTENNO_MEGAMI;
        ActivateCardEffectText();
    }
}

static void EffectDoron(void)
{
    if (NumEmptyZonesInRow(gTurnZones[2]))
    {
        u8 zone = FirstEmptyZoneInRow(gTurnZones[2]);

        CopyCard(gTurnZones[2][zone], gTurnZones[gMonEffect.row][gMonEffect.zone]);
        gTurnZones[2][zone]->willChangeSides = FALSE;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = DORON;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectLabyrinthTank(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == LABYRINTH_WALL)
           IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = LABYRINTH_TANK;
        gCardEffectTextData.cardId2 = LABYRINTH_WALL;
        ActivateCardEffectText();
    }
}

static void EffectSpiritOfTheBooks(void)
{
    if (NumEmptyZonesInRow(gTurnZones[2]))
    {
        u8 zone = FirstEmptyZoneInRow(gTurnZones[2]);

        gTurnZones[gMonEffect.row][zone]->id = BOO_KOO;
        gTurnZones[gMonEffect.row][zone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][zone]->isLocked = FALSE;
        gTurnZones[gMonEffect.row][zone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][zone]->reservedFlag2 = 0;
        gTurnZones[gMonEffect.row][zone]->specialSummon = 0;
        ResetPermStage(gTurnZones[gMonEffect.row][zone]);
        ResetTempStage(gTurnZones[gMonEffect.row][zone]);
        gTurnZones[gMonEffect.row][zone]->willChangeSides = FALSE;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = SPIRIT_OF_THE_BOOKS;
        gCardEffectTextData.cardId2 = BOO_KOO;
        ActivateCardEffectText();
    }
}

static void EffectBeastKingOfTheSwamps(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (IsGodCard(gTurnZones[1][i]->id) != TRUE)
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][i], INACTIVE_DUELIST);

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (IsGodCard(gTurnZones[2][i]->id) != TRUE)
            ClearZoneAndSendMonToGraveyard(gTurnZones[2][i], ACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = BEASTKING_OF_THE_SWAMPS;
        ActivateCardEffectText();
    }
}

static void EffectNemuriko(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[1][i]->id != CARD_NONE)
            gTurnZones[1][i]->isLocked = TRUE;

    //unintended behavior?
    //description says it locks enemy monsters
    //while this locks all monsters on the field
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id != CARD_NONE)
            gTurnZones[2][i]->isLocked = TRUE;

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = NEMURIKO;
        ActivateCardEffectText();
    }
}

static void EffectToadMaster(void)
{
    if (NumEmptyZonesInRow(gTurnZones[2]))
    {
        u8 zone = FirstEmptyZoneInRow(gTurnZones[2]);

        gTurnZones[gMonEffect.row][zone]->id = FROG_THE_JAM;
        gTurnZones[gMonEffect.row][zone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][zone]->isLocked = FALSE;
        gTurnZones[gMonEffect.row][zone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][zone]->reservedFlag2 = 0;
        gTurnZones[gMonEffect.row][zone]->specialSummon = 0;
        ResetPermStage(gTurnZones[gMonEffect.row][zone]);
        ResetTempStage(gTurnZones[gMonEffect.row][zone]);
        gTurnZones[gMonEffect.row][zone]->willChangeSides = FALSE;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = TOAD_MASTER;
        gCardEffectTextData.cardId2 = FROG_THE_JAM;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectHoshiningen(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[2][i]->id);
        if (gCardInfo.attribute == ATTRIBUTE_SHADOW)
            DecrementPermStage(gTurnZones[2][i]);
        if (gCardInfo.attribute == ATTRIBUTE_LIGHT)
            IncrementPermStage(gTurnZones[2][i]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = HOSHININGEN;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectWitchsApprentice(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[2][i]->id);
        if (gCardInfo.attribute == ATTRIBUTE_LIGHT)
            DecrementPermStage(gTurnZones[2][i]);
        if (gCardInfo.attribute == ATTRIBUTE_SHADOW)
            IncrementPermStage(gTurnZones[2][i]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = WITCHS_APPRENTICE;
        ActivateCardEffectText();
    }
}

static void EffectMysticLamp(void)
{
    gStatMod.card = gTurnZones[gMonEffect.row][gMonEffect.zone]->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    SetFinalStat(&gStatMod);

    if (WhoseTurn() == DUEL_PLAYER)
        SetOpponentLifePointsToSubtract(gCardInfo.atk);
    else
        SetPlayerLifePointsToSubtract(gCardInfo.atk);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = MYSTIC_LAMP;
        ActivateCardEffectText();
    }
}

static void EffectLeghul(void)
{
    gStatMod.card = gTurnZones[gMonEffect.row][gMonEffect.zone]->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    SetFinalStat(&gStatMod);

    if (WhoseTurn() == DUEL_PLAYER)
        SetOpponentLifePointsToSubtract(gCardInfo.atk);
    else
        SetPlayerLifePointsToSubtract(gCardInfo.atk);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = LEGHUL;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectInsectQueen(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[2][i]->id);
        if (gCardInfo.type == TYPE_INSECT)
            IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    }

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[1][i]->id);
        if (gCardInfo.type == TYPE_INSECT)
            IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = INSECT_QUEEN;
        ActivateCardEffectText();
    }
}

static void EffectObeliskTheTormentor(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (IsWingedDragonOfRa(gTurnZones[1][i]->id) != TRUE)
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][i], INACTIVE_DUELIST);

    if (WhoseTurn() == DUEL_PLAYER)
        SetOpponentLifePointsToSubtract(4000);
    else
        SetPlayerLifePointsToSubtract(4000);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectSliferTheSkyDragon(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        if (gTurnZones[4][i]->id != CARD_NONE)
        {
            IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
            IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
            IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectDarkMagicianGirl2(void)
{
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == DARK_MAGICIAN)
        IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == DARK_MAGICIAN)
        IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        gCardEffectTextData.cardId2 = DARK_MAGICIAN;
        ActivateCardEffectText();
    }
}

static void EffectAlphaTheMagnetWarrior(void)
{
    if (NumCardMatchesInRow(gTurnZones[2], BETA_THE_MAGNET_WARRIOR) > 0)
    {
        if (NumCardMatchesInRow(gTurnZones[2], GAMMA_THE_MAGNET_WARRIOR) > 0)
        {
           gTurnZones[gMonEffect.row][gMonEffect.zone]->id = VALKYRION_THE_MAGNA_WARRIOR;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isFaceUp = TRUE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isLocked = TRUE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isDefending = FALSE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->reservedFlag2 = 0;
           ResetPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
           ResetTempStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
           gTurnZones[gMonEffect.row][gMonEffect.zone]->willChangeSides = FALSE;
           ClearZone(gTurnZones[gMonEffect.row][GetFirstCardMatchZoneId(gTurnZones[gMonEffect.row], BETA_THE_MAGNET_WARRIOR)]);
           ClearZone(gTurnZones[gMonEffect.row][GetFirstCardMatchZoneId(gTurnZones[gMonEffect.row], GAMMA_THE_MAGNET_WARRIOR)]);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        gCardEffectTextData.cardId2 = VALKYRION_THE_MAGNA_WARRIOR;
        ActivateCardEffectText();
    }
}

static void EffectBetaTheMagnetWarrior(void)
{
    if (NumCardMatchesInRow(gTurnZones[2], ALPHA_THE_MAGNET_WARRIOR) > 0)
    {
        if (NumCardMatchesInRow(gTurnZones[2], GAMMA_THE_MAGNET_WARRIOR) > 0)
        {
           gTurnZones[gMonEffect.row][gMonEffect.zone]->id = VALKYRION_THE_MAGNA_WARRIOR;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isFaceUp = TRUE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isLocked = TRUE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isDefending = FALSE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->reservedFlag2 = 0;
           ResetPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
           ResetTempStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
           gTurnZones[gMonEffect.row][gMonEffect.zone]->willChangeSides = FALSE;
           ClearZone(gTurnZones[gMonEffect.row][GetFirstCardMatchZoneId(gTurnZones[gMonEffect.row], ALPHA_THE_MAGNET_WARRIOR)]);
           ClearZone(gTurnZones[gMonEffect.row][GetFirstCardMatchZoneId(gTurnZones[gMonEffect.row], GAMMA_THE_MAGNET_WARRIOR)]);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        gCardEffectTextData.cardId2 = VALKYRION_THE_MAGNA_WARRIOR;
        ActivateCardEffectText();
    }
}

static void EffectGammaTheMagnetWarrior(void)
{
    if (NumCardMatchesInRow(gTurnZones[2], ALPHA_THE_MAGNET_WARRIOR) > 0)
    {
        if (NumCardMatchesInRow(gTurnZones[2], BETA_THE_MAGNET_WARRIOR) > 0)
        {
           gTurnZones[gMonEffect.row][gMonEffect.zone]->id = VALKYRION_THE_MAGNA_WARRIOR;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isFaceUp = TRUE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isLocked = TRUE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->isDefending = FALSE;
           gTurnZones[gMonEffect.row][gMonEffect.zone]->reservedFlag2 = 0;
           ResetPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
           ResetTempStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
           gTurnZones[gMonEffect.row][gMonEffect.zone]->willChangeSides = FALSE;
           ClearZone(gTurnZones[gMonEffect.row][GetFirstCardMatchZoneId(gTurnZones[gMonEffect.row], ALPHA_THE_MAGNET_WARRIOR)]);
           ClearZone(gTurnZones[gMonEffect.row][GetFirstCardMatchZoneId(gTurnZones[gMonEffect.row], BETA_THE_MAGNET_WARRIOR)]);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        gCardEffectTextData.cardId2 = VALKYRION_THE_MAGNA_WARRIOR;
        ActivateCardEffectText();
    }
}

static void EffectValkyrionTheMagnaWarrior(void)
{
    if (NumEmptyZonesInRow(gTurnZones[2]) > 1)
    {
        u8 zone;

        gTurnZones[gMonEffect.row][gMonEffect.zone]->id = ALPHA_THE_MAGNET_WARRIOR;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->isLocked = TRUE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][gMonEffect.zone]->reservedFlag2 = 0;
        ResetPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
        ResetTempStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
        gTurnZones[gMonEffect.row][gMonEffect.zone]->willChangeSides = FALSE;

        zone = GetFirstCardMatchZoneId(gTurnZones[gMonEffect.row], CARD_NONE);
        gTurnZones[gMonEffect.row][zone]->id = BETA_THE_MAGNET_WARRIOR;
        gTurnZones[gMonEffect.row][zone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][zone]->isLocked = TRUE;
        gTurnZones[gMonEffect.row][zone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][zone]->reservedFlag2 = 0;
        ResetPermStage(gTurnZones[gMonEffect.row][zone]);
        ResetTempStage(gTurnZones[gMonEffect.row][zone]);
        gTurnZones[gMonEffect.row][zone]->willChangeSides = FALSE;

        zone = GetFirstCardMatchZoneId(gTurnZones[gMonEffect.row], CARD_NONE);
        gTurnZones[gMonEffect.row][zone]->id = GAMMA_THE_MAGNET_WARRIOR;
        gTurnZones[gMonEffect.row][zone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][zone]->isLocked = TRUE;
        gTurnZones[gMonEffect.row][zone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][zone]->reservedFlag2 = 0;
        ResetPermStage(gTurnZones[gMonEffect.row][zone]);
        ResetTempStage(gTurnZones[gMonEffect.row][zone]);
        gTurnZones[gMonEffect.row][zone]->willChangeSides = FALSE;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EffectBeastOfGilfer(void)
{
    if (NumEmptyZonesInRow(gTurnZones[1]) < MAX_ZONES_IN_ROW)
    {
        u8 i;

        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
            if (gTurnZones[1][i]->id != CARD_NONE)
                DecrementPermStage(gTurnZones[1][i]);
    }
    ClearZoneAndSendMonToGraveyard(gTurnZones[gMonEffect.row][gMonEffect.zone], ACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = BEAST_OF_GILFER;
        ActivateCardEffectText();
    }
}

static void EffectDarkNecrofear(void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW && NumEmptyZonesInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    {
        u8 highestAtkZone = HighestAtkMonInRowExceptGodCards(gTurnZones[1]);
        u8 emptyZone = GetFirstCardMatchZoneId(gTurnZones[2], CARD_NONE);

        CopyCard(gTurnZones[gMonEffect.row][emptyZone], gTurnZones[1][highestAtkZone]);
        gTurnZones[gMonEffect.row][emptyZone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][emptyZone]->isLocked = FALSE;
        gTurnZones[gMonEffect.row][emptyZone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][emptyZone]->reservedFlag2 = 0;
        gTurnZones[gMonEffect.row][emptyZone]->specialSummon = 0;
        gTurnZones[gMonEffect.row][emptyZone]->willChangeSides = FALSE;

        ClearZone(gTurnZones[1][highestAtkZone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

// TSC BusterBlader? power up perm stage for each dragon on opponent field
static void TSC_EffectBusterBlader(void)
{
    if (NumEmptyZonesInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    {
        u8 i;

        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            SetCardInfo(gTurnZones[1][i]->id);
            if (gCardInfo.type == TYPE_DRAGON)
                IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EffectReflectBounder(void)
{
    if (NumEmptyZonesInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    {
        u8 zone = HighestAtkMonInRow(gTurnZones[1]);

        gStatMod.card = gTurnZones[1][zone]->id;
        gStatMod.field = gDuel.field;
        gStatMod.stage = GetFinalStage(gTurnZones[1][zone]);
        SetFinalStat(&gStatMod);

        if (WhoseTurn() == DUEL_PLAYER)
            SetOpponentLifePointsToSubtract(gCardInfo.atk);
        else
            SetPlayerLifePointsToSubtract(gCardInfo.atk);

        HandleAtkAndLifePointsAction();
        CheckLoserFlags();
    }

    ClearZoneAndSendMonToGraveyard(gTurnZones[gMonEffect.row][gMonEffect.zone], ACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = REFLECT_BOUNDER;
        ActivateCardEffectText();
    }
}

static void EffectParasiteParacide(void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    {
        u8 zone = HighestAtkMonInRowExceptGodCards(gTurnZones[1]);

        CopyCard(gTurnZones[1][zone], gTurnZones[gMonEffect.row][gMonEffect.zone]);
        gTurnZones[1][zone]->isFaceUp = TRUE;
        gTurnZones[1][zone]->isLocked = FALSE;
        gTurnZones[1][zone]->isDefending = FALSE;
        gTurnZones[1][zone]->reservedFlag2 = 0;
        gTurnZones[1][zone]->specialSummon = 0;
        gTurnZones[1][zone]->willChangeSides = FALSE;

        ClearZone(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = PARASITE_PARACIDE;
        ActivateCardEffectText();
    }
}

static void EffectPinchHopper(void)
{
    ClearZoneAndSendMonToGraveyard(gTurnZones[gMonEffect.row][gMonEffect.zone], ACTIVE_DUELIST);

    if (NumCardsOfTypeInRow(gTurnZones[4], 10) > 0)
    {
        u8 zone = HighestAtkMonOfTypeInRow(gTurnZones[4], TYPE_INSECT);

        if (zone != MAX_ZONES_IN_ROW)
        {
            CopyCard(gTurnZones[gMonEffect.row][gMonEffect.zone], gTurnZones[4][zone]);
            gTurnZones[gMonEffect.row][gMonEffect.zone]->isFaceUp = TRUE;
            gTurnZones[gMonEffect.row][gMonEffect.zone]->isLocked = FALSE;
            gTurnZones[gMonEffect.row][gMonEffect.zone]->isDefending = FALSE;
            gTurnZones[gMonEffect.row][gMonEffect.zone]->reservedFlag2 = 0;
            gTurnZones[gMonEffect.row][gMonEffect.zone]->specialSummon = 0;
            gTurnZones[gMonEffect.row][gMonEffect.zone]->willChangeSides = FALSE;
            ClearZone(gTurnZones[4][zone]);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = PINCH_HOPPER;
        ActivateCardEffectText();
    }
}

static void EffectRevivalJam(void)
{
     if (NumEmptyZonesInRow(gTurnZones[2]) > 0)
     {
        u8 zone = FirstEmptyZoneInRow(gTurnZones[2]);

        CopyCard(gTurnZones[2][zone], gTurnZones[gMonEffect.row][gMonEffect.zone]);
        gTurnZones[2][zone]->willChangeSides = FALSE;
     }

     if (!gHideEffectText)
     {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
     }
}

static void EffectAncientLamp(void)
{
    if (NumEmptyZonesInRow(gTurnZones[2]) != 0)
    {
        u8 zone = FirstEmptyZoneInRow(gTurnZones[2]);

        gTurnZones[gMonEffect.row][zone]->id = LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP;
        gTurnZones[gMonEffect.row][zone]->isFaceUp = TRUE;
        gTurnZones[gMonEffect.row][zone]->isLocked = FALSE;
        gTurnZones[gMonEffect.row][zone]->isDefending = FALSE;
        gTurnZones[gMonEffect.row][zone]->reservedFlag2 = 0;
        gTurnZones[gMonEffect.row][zone]->specialSummon = 0;
        ResetPermStage(gTurnZones[gMonEffect.row][zone]);
        ResetTempStage(gTurnZones[gMonEffect.row][zone]);
        gTurnZones[gMonEffect.row][zone]->willChangeSides = FALSE;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        gCardEffectTextData.cardId2 = LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP;
        ActivateCardEffectText();
    }
}

static void EffectExarionUniverse (void)
{
    gStatMod.card = gTurnZones[gMonEffect.row][gMonEffect.zone]->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    SetFinalStat(&gStatMod);

    if (WhoseTurn() == DUEL_PLAYER)
        SetOpponentLifePointsToSubtract(gCardInfo.atk);
    else
        SetPlayerLifePointsToSubtract(gCardInfo.atk);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    DecrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}
/*
static inline u32 RemoveSpellCard(struct DuelCard* zone)
{
    if (zone->id != CARD_NONE)
    {
        SetCardInfo(zone->id);
        if (gCardInfo.type == TYPE_SPELL)
        {
            ClearZoneAndSendMonToGraveyard(zone, INACTIVE_DUELIST);
            return 1;
        }

    }
    return 0;
}

static void EffectDarkPaladin(void)
{
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < MAX_ZONES_IN_ROW && NumMatchingTypeInRow(0, TYPE_SPELL) > 0)
    {
        u8 i;
        ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(u8)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
        for (i = 0; i < MAX_ZONES_IN_ROW &&?; i++)
        {
            if (gTurnZones[0][i]->id != CARD_NONE)
            {
                SetCardInfo(gTurnZones[0][i]->id);
                if (gCardInfo.type == TYPE_SPELL)
                {
                    ClearZoneAndSendMonToGraveyard(gTurnZones[0][i], INACTIVE_DUELIST);
                    break;
                }
            }
        }
    }
    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = DARK_PALADIN;
        ActivateCardEffectText();
    }
}
*/

static void EffectDarkPaladin(void)
{
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < MAX_ZONES_IN_ROW && NumMatchingTypeInRow(0, TYPE_SPELL) > 0)
    {
        u8 i;
        u16 id;
        ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(u8)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            id = gTurnZones[0][i]->id;
            if (id != CARD_NONE)
            {
                SetCardInfo(id);
                if (gCardInfo.type == TYPE_SPELL)
                {
                    ClearZoneAndSendMonToGraveyard(gTurnZones[0][i], INACTIVE_DUELIST);
                    break;
                }
            }
        }
    }
    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = DARK_PALADIN;
        ActivateCardEffectText();
    }
}

static void ReturnFaceDownCardsToHand(struct DuelCard* fieldZone, struct DuelCard* handZone)
{
    u8 i = 0;
    u8 j = 0;
    u16 id;

    while (i < MAX_ZONES_IN_ROW && j < MAX_ZONES_IN_ROW)
    {
        if (fieldZone->id == CARD_NONE || IsCardFaceUp(fieldZone) || fieldZone->willChangeSides)
        {
            // The do-while wrappers only adjust register allocation priority.
            do {
              do {
                do {
                  do {
                    i++;
                  } while (0);
                } while (0);
              } while (0);
            } while (0);
            do {
              do {
                do {
                  do {
                    do {
                      do {
                        do {
                          do {
                            fieldZone++;
                          } while (0);
                        } while (0);
                      } while (0);
                    } while (0);
                  } while (0);
                } while (0);
              } while (0);
            } while (0);
        }
        else
        {
            while (j < MAX_ZONES_IN_ROW)
            {
                do {
                  do {
                    do {
                      do {
                        do {
                          do {
                            id = handZone->id;
                          } while (0);
                        } while (0);
                      } while (0);
                    } while (0);
                  } while (0);
                } while (0);
                if (id == CARD_NONE)
                {
                    CopyCard(handZone, fieldZone);
                    ClearZone(fieldZone);
                    ResetPermStage(handZone);
                    ResetTempStage(handZone);
                    handZone->isDefending = FALSE;
                    handZone->specialSummon = 0;
                    handZone->reservedFlag2 = 0;
                    i++;
                    fieldZone++;
                    j++;
                    handZone++;
                    break;
                }
                j++;
                handZone++;
            }
        }
    }
}

static void EffectKingsKnight(void)
{
    if (NumCardMatchesInRow(gTurnZones[2], QUEENS_KNIGHT) != 0 && NumEmptyZonesInRow(gTurnZones[2]) != 0)
    {
        u8 zone = FirstEmptyZoneInRow(gTurnZones[2]);

        gTurnZones[2][zone]->id = JACKS_KNIGHT;
        FlipCardFaceUp(gTurnZones[2][zone]);
        UnlockCard(gTurnZones[2][zone]);
        gTurnZones[2][zone]->isDefending = FALSE;
        gTurnZones[2][zone]->reservedFlag2 = 0;
        gTurnZones[2][zone]->reservedFlag3 = 0;
        ResetPermStage(gTurnZones[2][zone]);
        ResetTempStage(gTurnZones[2][zone]);
        gTurnZones[2][zone]->specialSummon = 0;
        gTurnZones[2][zone]->willChangeSides = FALSE;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = KINGS_KNIGHT;
        ActivateCardEffectText();
    }
}

/*
static void EffectXHeadCannon(void)
{
    u8 yQty = NumCardMatchesInRow(gTurnZones[2], Y_DRAGON_HEAD);
    u8 zQty = NumCardMatchesInRow(gTurnZones[2], Z_METAL_TANK);
    u16 clearZone;
    u16 newMon;

    if (yQty != 0) //_08047538
    {
        if (zQty != 0)
        {
            newMon = XZ_TANK_CANNON;
            clearZone = Z_METAL_TANK;
            a:
            ClearZone(gTurnZones[2][GetFirstCardMatchZoneId(gTurnZones[2], clearZone)]);
            gTurnZones[2][gMonEffect.zone]->id = newMon;
            FlipCardFaceUp(gTurnZones[2][gMonEffect.zone]);
            LockCard(gTurnZones[2][gMonEffect.zone]);
            gTurnZones[2][gMonEffect.zone]->isDefending = FALSE;
            gTurnZones[2][gMonEffect.zone]->unkTwo = 0;
            gTurnZones[2][gMonEffect.zone]->unkThree = 0;
            ResetPermStage(gTurnZones[2][gMonEffect.zone]);
            ResetTempStage(gTurnZones[2][gMonEffect.zone]);
            gTurnZones[2][gMonEffect.zone]->specialSummon = 0;
            gTurnZones[2][gMonEffect.zone]->willChangeSides = FALSE;
        }
    }
    else if (zQty == 0) //_08047528
    {
        newMon = XY_DRAGON_CANNON;
        clearZone = Y_DRAGON_HEAD;
        goto a;
    }
    else //_080474F0
    {
        newMon = XYZ_DRAGON_CANNON;
        ClearZone(gTurnZones[2][GetFirstCardMatchZoneId(gTurnZones[2], Y_DRAGON_HEAD)]);
        clearZone = Z_METAL_TANK;
        goto a;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = X_HEAD_CANNON;
        ActivateCardEffectText();
    }
} */

static void EffectXHeadCannon(void)
{
    u8 yQty = NumCardMatchesInRow(gTurnZones[2], Y_DRAGON_HEAD);
    u8 zQty = NumCardMatchesInRow(gTurnZones[2], Z_METAL_TANK);
    u16 newMon;
    struct DuelCard *card;
    u16 zone;

    while (yQty != 0 ? (zQty != 0 ? (newMon = XYZ_DRAGON_CANNON, zone = GetFirstCardMatchZoneId(gTurnZones[2], Y_DRAGON_HEAD), ClearZone(gTurnZones[2][(u8)zone]), ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], Z_METAL_TANK)]), TRUE) : (newMon = XY_DRAGON_CANNON, ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], Y_DRAGON_HEAD)]), TRUE)) : (zQty != 0 ? (newMon = XZ_TANK_CANNON, ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], Z_METAL_TANK)]), TRUE) : FALSE))
    {
        card = gTurnZones[2][gMonEffect.zone];
        card->id = newMon;
        FlipCardFaceUp(card);
        LockCard(card);
        card->isDefending = FALSE;
        card->reservedFlag2 = 0;
        card->reservedFlag3 = 0;
        ResetPermStage(card);
        ResetTempStage(card);
        card->specialSummon = 0;
        card->willChangeSides = FALSE;
        break;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = X_HEAD_CANNON;
        ActivateCardEffectText();
    }
}

static void EffectYDragonHead(void)
{
    u8 xQty = NumCardMatchesInRow(gTurnZones[2], X_HEAD_CANNON);
    u8 zQty = NumCardMatchesInRow(gTurnZones[2], Z_METAL_TANK);
    u16 newMon;
    struct DuelCard *card;
    u16 zone;

    while (xQty != 0 ? (zQty != 0 ? (newMon = XYZ_DRAGON_CANNON, zone = GetFirstCardMatchZoneId(gTurnZones[2], X_HEAD_CANNON), ClearZone(gTurnZones[2][(u8)zone]), ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], Z_METAL_TANK)]), TRUE) : (newMon = XY_DRAGON_CANNON, ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], X_HEAD_CANNON)]), TRUE)) : (zQty != 0 ? (newMon = YZ_TANK_DRAGON, ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], Z_METAL_TANK)]), TRUE) : FALSE))
    {
        card = gTurnZones[2][gMonEffect.zone];
        card->id = newMon;
        FlipCardFaceUp(card);
        LockCard(card);
        card->isDefending = FALSE;
        card->reservedFlag2 = 0;
        card->reservedFlag3 = 0;
        ResetPermStage(card);
        ResetTempStage(card);
        card->specialSummon = 0;
        card->willChangeSides = FALSE;
        break;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = Y_DRAGON_HEAD;
        ActivateCardEffectText();
    }
}

static void EffectZMetalTank(void)
{
    u8 xQty = NumCardMatchesInRow(gTurnZones[2], X_HEAD_CANNON);
    u8 yQty = NumCardMatchesInRow(gTurnZones[2], Y_DRAGON_HEAD);
    u16 newMon;
    struct DuelCard *card;
    u16 zone;

    while (xQty != 0 ? (yQty != 0 ? (newMon = XYZ_DRAGON_CANNON, zone = GetFirstCardMatchZoneId(gTurnZones[2], X_HEAD_CANNON), ClearZone(gTurnZones[2][(u8)zone]), ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], Y_DRAGON_HEAD)]), TRUE) : (newMon = XZ_TANK_CANNON, ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], X_HEAD_CANNON)]), TRUE)) : (yQty != 0 ? (newMon = YZ_TANK_DRAGON, ClearZone(gTurnZones[2][(u8)GetFirstCardMatchZoneId(gTurnZones[2], Y_DRAGON_HEAD)]), TRUE) : FALSE))
    {
        card = gTurnZones[2][gMonEffect.zone];
        card->id = newMon;
        FlipCardFaceUp(card);
        LockCard(card);
        card->isDefending = FALSE;
        card->reservedFlag2 = 0;
        card->reservedFlag3 = 0;
        ResetPermStage(card);
        ResetTempStage(card);
        card->specialSummon = 0;
        card->willChangeSides = FALSE;
        break;
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = Z_METAL_TANK;
        ActivateCardEffectText();
    }
}

/*
static void EffectXYDragonCannon(void)
{
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < MAX_ZONES_IN_ROW)
    {
        u8 i;
        bool32 found = FALSE;

        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            if (gTurnZones[0][i]->id != CARD_NONE && IsCardFaceUp(gTurnZones[0][i]) == TRUE)
            {
                found = TRUE;
                break;
            }
        }

        if (found)
        {
            ClearZoneAndSendMonToGraveyard(gTurnZones[0][i], INACTIVE_DUELIST);
            ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(u8)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = XY_DRAGON_CANNON;
        ActivateCardEffectText();
    }
}*/

static void EffectXYDragonCannon(void)
{
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < MAX_ZONES_IN_ROW)
    {
        u8 i;
        u8 found = FALSE;
        struct DuelCard *zone;

        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            // The do-while wrappers only adjust register allocation priority.
            do { zone = gTurnZones[0][i]; } while (0);
            if (zone->id != CARD_NONE && IsCardFaceUp(zone) == TRUE)
            {
                do { found = TRUE; } while (0);
                break;
            }
        }
        if (found)
        {
            ClearZoneAndSendMonToGraveyard(zone, INACTIVE_DUELIST);
            ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(u8)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
        }
    }
    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = XY_DRAGON_CANNON;
        ActivateCardEffectText();
    }
}


static void EffectXZTankCannon(void)
{
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < MAX_ZONES_IN_ROW)
    {
        u8 i;
        u8 found = FALSE;
        struct DuelCard *zone;

        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            // The do-while wrappers only adjust register allocation priority.
            do { zone = gTurnZones[0][i]; } while (0);
            if (zone->id != CARD_NONE && IsCardFaceUp(zone) == FALSE)
            {
                do { found = TRUE; } while (0);
                break;
            }
        }

        if (found)
        {
            ClearZoneAndSendMonToGraveyard(zone, INACTIVE_DUELIST);
            ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(u8)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = XZ_TANK_CANNON;
        ActivateCardEffectText();
    }
}

/*
static void EffectYZTankDragon(void)
{
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < MAX_ZONES_IN_ROW)
    {
        u8 i, i2, r8;
        u16 r7 = 0;
        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            if (gTurnZones[1][i]->id != CARD_NONE && IsGodCard(gTurnZones[1][i]->id) != TRUE && IsCardFaceUp(gTurnZones[1][i]) == FACE_DOWN)
            {
                gStatMod.card = gTurnZones[1][i]->id;
                gStatMod.field = gDuel.field;
                gStatMod.stage = GetFinalStage(gTurnZones[1][i]);
                SetFinalStat(&gStatMod);
                if (gCardInfo.atk >= r7)
                {
                    r7 = gCardInfo.atk;
                    i2 = i;
                }
                r8 = 1;
            }
        }

        if (r8)
        {
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][i2], INACTIVE_DUELIST);
            ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(u8)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = YZ_TANK_DRAGON;
        ActivateCardEffectText();
    }
}
*/

static void EffectYZTankDragon(void)
{
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < MAX_ZONES_IN_ROW)
    {
        u8 i;
        u16 maxAtk = 0;
        u8 bestZone = 0;
        u8 found = FALSE;
        struct DuelCard *zone;

        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            zone = gTurnZones[1][i];
            if (zone->id != CARD_NONE && IsGodCard(zone->id) != TRUE && IsCardFaceUp(zone) == FALSE)
            {
                gStatMod.card = zone->id;
                gStatMod.field = gDuel.field;
                gStatMod.stage = GetFinalStage(zone);
                SetFinalStat(&gStatMod);
                // The do-while wrapper only adjusts register allocation priority.
                do {
                if (maxAtk <= gCardInfo.atk)
                {
                    maxAtk = gCardInfo.atk;
                    bestZone = i;
                }
                } while (0);
                found = TRUE;
            }
        }

        if (found)
        {
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][bestZone], INACTIVE_DUELIST);
            ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(u8)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = YZ_TANK_DRAGON;
        ActivateCardEffectText();
    }
}


static void EffectXYZDragonCannon(void)
{
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < MAX_ZONES_IN_ROW)
    {
        if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) < MAX_ZONES_IN_ROW)
        {
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][(u8)HighestAtkMonInRowExceptGodCards(gTurnZones[1])], INACTIVE_DUELIST);
            ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(u8)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = XYZ_DRAGON_CANNON;
        ActivateCardEffectText();
    }
}

/*
static void EffectPuppetMaster(void)
{
    if (NumEmptyZonesInRow(gTurnZones[2]) > 0 && gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == GERNIA)
    {
        u8 zone;

        if (WhoseTurn() == DUEL_PLAYER)
        {
            SetPlayerLifePointsToSubtract(1000);
            HandleAtkAndLifePointsAction();
        }
        else
        {
            SetOpponentLifePointsToSubtract(1000);
            HandleAtkAndLifePointsAction();
        }
        CheckLoserFlags();
        GetGraveCardAndClearGrave(ACTIVE_DUELIST);  //this returns something

        zone = FirstEmptyZoneInRow(gTurnZones[2]);

        gTurnZones[2][zone]->id = DARK_NECROFEAR;
        FlipCardFaceUp(gTurnZones[2][zone]);
        UnlockCard(gTurnZones[2][zone]);
        gTurnZones[2][zone]->isDefending = FALSE;
        gTurnZones[2][zone]->unkTwo = 0;
        gTurnZones[2][zone]->specialSummon = 2;
        ResetPermStage(gTurnZones[2][zone]);
        ResetTempStage(gTurnZones[2][zone]);
        gTurnZones[2][zone]->willChangeSides = FALSE;

        if (NumEmptyZonesInRow(gTurnZones[2]) != 0)
        {
            zone = FirstEmptyZoneInRow(gTurnZones[2]);

            gTurnZones[2][zone]->id = HEADLESS_KNIGHT;
            FlipCardFaceUp(gTurnZones[2][zone]);
            UnlockCard(gTurnZones[2][zone]);
            gTurnZones[2][zone]->isDefending = FALSE;
            gTurnZones[2][zone]->unkTwo = 0;
            gTurnZones[2][zone]->specialSummon = 2;
            ResetPermStage(gTurnZones[2][zone]);
            ResetTempStage(gTurnZones[2][zone]);
            gTurnZones[2][zone]->willChangeSides = FALSE;

            if (NumEmptyZonesInRow(gTurnZones[2]) != 0)
            {
                zone = FirstEmptyZoneInRow(gTurnZones[2]);

                gTurnZones[2][zone]->id = GERNIA;
                FlipCardFaceUp(gTurnZones[2][zone]);
                UnlockCard(gTurnZones[2][zone]);
                gTurnZones[2][zone]->isDefending = FALSE;
                gTurnZones[2][zone]->unkTwo = 0;
                gTurnZones[2][zone]->specialSummon = 2;
                ResetPermStage(gTurnZones[2][zone]);
                ResetTempStage(gTurnZones[2][zone]);
                gTurnZones[2][zone]->willChangeSides = FALSE;
            }
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}
*/
static void EffectPuppetMaster(void)
{
    if (NumEmptyZonesInRow(gTurnZones[2]) > 0 && gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == GERNIA)
    {
        struct DuelCard *card;
        u8 zone;

        if (WhoseTurn() == DUEL_PLAYER)
        {
            SetPlayerLifePointsToSubtract(1000);
            HandleAtkAndLifePointsAction();
        }
        else
        {
            SetOpponentLifePointsToSubtract(1000);
            HandleAtkAndLifePointsAction();
        }
        CheckLoserFlags();
        GetGraveCardAndClearGrave(ACTIVE_DUELIST);

        zone = FirstEmptyZoneInRow(gTurnZones[2]);
        card = gTurnZones[2][zone];
        card->id = DARK_NECROFEAR;
        FlipCardFaceUp(card);
        UnlockCard(card);
        card->isDefending = FALSE;
        card->reservedFlag2 = 0;
        card->specialSummon = 2;
        ResetPermStage(card);
        ResetTempStage(card);
        card->willChangeSides = FALSE;

        if (NumEmptyZonesInRow(gTurnZones[2]) != 0)
        {
            // The do-while wrapper only adjusts register allocation priority.
            do {
                zone = FirstEmptyZoneInRow(gTurnZones[2]);
                card = gTurnZones[2][zone];
                card->id = HEADLESS_KNIGHT;
                FlipCardFaceUp(card);
                UnlockCard(card);
                card->isDefending = FALSE;
                card->reservedFlag2 = 0;
                card->specialSummon = 2;
                ResetPermStage(card);
                ResetTempStage(card);
                card->willChangeSides = FALSE;

                if (NumEmptyZonesInRow(gTurnZones[2]) != 0)
                {
                    zone = FirstEmptyZoneInRow(gTurnZones[2]);
                    card = gTurnZones[2][zone];
                    card->id = GERNIA;
                    FlipCardFaceUp(card);
                    UnlockCard(card);
                    card->isDefending = FALSE;
                    card->reservedFlag2 = 0;
                    card->specialSummon = 2;
                    ResetPermStage(card);
                    ResetTempStage(card);
                    card->willChangeSides = FALSE;
                }
            } while (0);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EffectPenguinTorpedo(void)
{
    struct DuelCard* zone = gTurnZones[2][gMonEffect.zone];

    gStatMod.card = zone->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(zone);
    SetFinalStat(&gStatMod);

    if (WhoseTurn() == DUEL_PLAYER)
        SetOpponentLifePointsToSubtract(gCardInfo.atk);
    else
        SetPlayerLifePointsToSubtract(gCardInfo.atk);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = PENGUIN_TORPEDO;
        ActivateCardEffectText();
    }
}

static void EffectBerserkDragon_AttackAll(void)
{
    u8 i, turn = WhoseTurn();

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        if (IsDuelOver() == 1 || gTurnZones[2][gMonEffect.zone]->id == CARD_NONE)
            break;

        if (gTurnZones[1][i]->id != CARD_NONE)
        {
            FlipCardFaceUp(gTurnZones[1][i]);
            if (turn == DUEL_PLAYER)
                SetAttackAction(gMonEffect.zone, 4 - i);
            else
                SetAttackAction(i, 4 - gMonEffect.zone);

            HandleAtkAndLifePointsAction();
            CheckGraveyardAndLoserFlags();
            if (turn != DUEL_PLAYER)
                gBattleResultData.resultCode = 0;
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = BERSERK_DRAGON;
        ActivateCardEffectText();
    }
}

static void EffectFGD(void)
{
    u8 i;
    struct DuelCard* zone;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        zone = gTurnZones[0][i];
        if (zone->id != CARD_NONE)
            ClearZoneAndSendMonToGraveyard(zone, INACTIVE_DUELIST);
    }

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        zone = gTurnZones[1][i];
        if (zone->id != CARD_NONE && IsGodCard(zone->id) != TRUE)
            ClearZoneAndSendMonToGraveyard(zone, INACTIVE_DUELIST);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

#if MOD_CARD_ANIMATIONS
/* An animated effect speaks for itself: no text box. */
static void ApplyAnimatedEffect (void)
{
    SetCardEffectTextType(0);
    SetCardInfo(gMonEffect.id); /* drawing the board looks up other cards */
    gMonEffects[gCardInfo.monsterEffect]();
}

/* The zones an animated effect acts on: the owner's monsters, or for Obelisk
   the other player's, all but Ra. */
static u8 PlayMonsterAnimation (void)
{
    struct DuelCard *targets[MAX_ZONES_IN_ROW];
    u8 i;
    u8 count = 0;

    if (gMonEffect.id == REAPER_OF_THE_CARDS)
    {
        for (i = 0; i < MAX_ZONES_IN_ROW && !count; i++)
        {
            SetCardInfo(gTurnZones[0][i]->id);
            if (gCardInfo.trapEffect)
                targets[count++] = gTurnZones[0][i];
        }
    }
    else if (gMonEffect.id == DARK_NECROFEAR)
    {
        if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
            targets[count++] = gTurnZones[1][(u8)HighestAtkMonInRowExceptGodCards(gTurnZones[1])];
    }
    else if (gMonEffect.id == TIME_WIZARD)
    {
        /* the ones that will age, but not what the other player keeps hidden */
        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
            if ((gTurnZones[2][i]->id == BABY_DRAGON || gTurnZones[2][i]->id == DARK_MAGICIAN) &&
                (gTurnZones[2][i]->isFaceUp || WhoseTurn() == DUEL_PLAYER))
                targets[count++] = gTurnZones[2][i];
    }
    else for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        if (gMonEffect.id != OBELISK_THE_TORMENTOR)
            targets[count++] = gTurnZones[2][i];
        else if (IsWingedDragonOfRa(gTurnZones[1][i]->id) != TRUE)
            targets[count++] = gTurnZones[1][i];
    }
    return PlayCardAnimation(gMonEffect.id, gTurnZones[gMonEffect.row][gMonEffect.zone],
                             targets, count, ApplyAnimatedEffect);
}

#endif
void ActivateMonsterEffect (void)
{
    ResetCardEffectTextData();
    SetCardEffectTextType(2);
    SetCardInfo(gMonEffect.id);
#if MOD_CARD_ANIMATIONS
    if (PlayMonsterAnimation())
        return;
    SetCardInfo(gMonEffect.id);
#endif
    gMonEffects[gCardInfo.monsterEffect]();
}

//unused?
static void EmptyFunc_8047D5C (void) {
}

static void EmptyFunc_8047D60 (void) {
}

static void EffectReaperOfTheCards(void)
{
    if (NumEmptyZonesInRow(gTurnZones[0]) < MAX_ZONES_IN_ROW)
    {
        u8 i;

        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            SetCardInfo(gTurnZones[0][i]->id);
            if (gCardInfo.trapEffect)
            {
                ClearZoneAndSendMonToGraveyard(gTurnZones[0][i], INACTIVE_DUELIST);
                break;
            }
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = REAPER_OF_THE_CARDS;
        ActivateCardEffectText();
    }
}

static void EffectFairysGift(void)
{
    if (WhoseTurn() == DUEL_PLAYER)
        SetPlayerLifePointsToAdd(1000);
    else
        SetOpponentLifePointsToAdd(1000);

    HandleAtkAndLifePointsAction();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = FAIRYS_GIFT;
        ActivateCardEffectText();
    }
}

static void EffectSkelengel(void)
{
    TryDrawingCard(WhoseTurn());

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = SKELENGEL;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectHarpieLady(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == HARPIES_PET_DRAGON)
            IncrementPermStage(gTurnZones[2][i]);


    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = HARPIE_LADY;
        gCardEffectTextData.cardId2 = HARPIES_PET_DRAGON;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectHarpieLadySisters(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == HARPIES_PET_DRAGON)
            IncreasePermStageByAmount(gTurnZones[2][i], 2);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = HARPIE_LADY_SISTERS;
        gCardEffectTextData.cardId2 = HARPIES_PET_DRAGON;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectMysticalElf(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == BLUE_EYES_WHITE_DRAGON)
            IncrementPermStage(gTurnZones[2][i]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = MYSTICAL_ELF;
        gCardEffectTextData.cardId2 = BLUE_EYES_WHITE_DRAGON;
        ActivateCardEffectText();
    }
}

static void EffectCurseOfDragon(void)
{
    gDuel.field = FIELD_WASTELAND;

    if (!gHideEffectText)
    {
        SetDuelFieldGfx(FIELD_WASTELAND);
        gCardEffectTextData.cardId = CURSE_OF_DRAGON;
        ActivateCardEffectText();
    }
}

static void EffectFlameSwordsman(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[1][i]->id);
        if (gCardInfo.type == TYPE_DINOSAUR)
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][i], INACTIVE_DUELIST);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = FLAME_SWORDSMAN;
        ActivateCardEffectText();
    }
}

static void EffectGiantSoldierOfStone(void)
{
    gDuel.field = FIELD_ARENA;

    if (!gHideEffectText)
    {
        SetDuelFieldGfx(FIELD_ARENA);
        gCardEffectTextData.cardId = GIANT_SOLDIER_OF_STONE;
        ActivateCardEffectText();
    }
}

static void EffectBattleOx(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[1][i]->id);
        if (gCardInfo.attribute == ATTRIBUTE_PYRO)
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][i], INACTIVE_DUELIST);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = BATTLE_OX;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectMonsterTamer(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        if (gTurnZones[2][i]->id == DUNGEON_WORM)
            IncrementPermStage(gTurnZones[2][i]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = MONSTER_TAMER;
        gCardEffectTextData.cardId2 = DUNGEON_WORM;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectMammothGraveyard(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[1][i]->id != CARD_NONE)
            DecrementPermStage(gTurnZones[1][i]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = MAMMOTH_GRAVEYARD;
        ActivateCardEffectText();
    }
}

static void EffectGoddessOfWhim(void)
{
    TryDrawingCard(WhoseTurn());
    ClearZoneAndSendMonToGraveyard(gTurnZones[2][gMonEffect.zone], ACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = GODDESS_OF_WHIM;
        ActivateCardEffectText();
    }
}

static void EffectSpiritOfTheMountain(void)
{
    gDuel.field = FIELD_MOUNTAIN;

    if (!gHideEffectText)
    {
        SetDuelFieldGfx(FIELD_MOUNTAIN);
        gCardEffectTextData.cardId = SPIRIT_OF_THE_MOUNTAIN;
        ActivateCardEffectText();
    }
}

static void EffectDragonSeeker(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[1][i]->id);
        if (!IsGodCard(gCardInfo.id) && gCardInfo.type == TYPE_DRAGON)
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][i], INACTIVE_DUELIST);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = DRAGON_SEEKER;
        ActivateCardEffectText();
    }
}

static void EffectFiendsHand(void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
        ClearZoneAndSendMonToGraveyard(gTurnZones[1][(u8)HighestAtkMonInRowExceptGodCards(gTurnZones[1])], INACTIVE_DUELIST);

    ClearZoneAndSendMonToGraveyard(gTurnZones[gMonEffect.row][gMonEffect.zone], ACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = FIENDS_HAND;
        ActivateCardEffectText();
    }
}

static void EffectIllusionistFacelessMage(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[1][i]->id != CARD_NONE)
            gTurnZones[1][i]->isLocked = TRUE;

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = ILLUSIONIST_FACELESS_MAGE;
        ActivateCardEffectText();
    }
}

static void EffectElectricLizard(void)
{
    if (NumUnlockedCardsInRow(gTurnZones[1]))
        gTurnZones[1][(u8)HighestAtkUnlockedMonInRow(gTurnZones[1])]->isLocked = TRUE;


    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = ELECTRIC_LIZARD;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectWodanTheResidentOfTheForest(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[2][i]->id);
        if (gCardInfo.type == TYPE_PLANT)
            IncrementPermStage(gTurnZones[2][gMonEffect.zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = WODAN_THE_RESIDENT_OF_THE_FOREST;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectMWarrior1(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == M_WARRIOR_2)
            IncrementPermStage(gTurnZones[2][i]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = M_WARRIOR_1;
        gCardEffectTextData.cardId2 = M_WARRIOR_2;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectMWarrior2(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == M_WARRIOR_1)
            IncrementPermStage(gTurnZones[2][i]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = M_WARRIOR_2;
        gCardEffectTextData.cardId2 = M_WARRIOR_1;
        ActivateCardEffectText();
    }
}

static void EffectRedArcheryGirl(void)
{
    if (NumUnlockedCardsInRow(gTurnZones[1]))
    {
        u8 zone = HighestAtkUnlockedMonInRow(gTurnZones[1]);
        gTurnZones[1][zone]->isLocked = TRUE;
        DecrementPermStage(gTurnZones[1][zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = RED_ARCHERY_GIRL;
        ActivateCardEffectText();
    }
}

static void EffectLadyOfFaith(void)
{
    if (WhoseTurn() == DUEL_PLAYER)
        SetPlayerLifePointsToAdd(500);
    else
        SetOpponentLifePointsToAdd(500);

    HandleAtkAndLifePointsAction();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = LADY_OF_FAITH;
        ActivateCardEffectText();
    }
}

static void EffectFireReaper(void)
{
    if (WhoseTurn() == DUEL_PLAYER)
        SetOpponentLifePointsToSubtract(50);
    else
        SetPlayerLifePointsToSubtract(50);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = FIRE_REAPER;
        ActivateCardEffectText();
    }
}

static void EffectKairyuShin(void)
{
    gDuel.field = FIELD_UMI;

    if (!gHideEffectText)
    {
        SetDuelFieldGfx(FIELD_UMI);
        gCardEffectTextData.cardId = KAIRYU_SHIN;
        ActivateCardEffectText();
    }
}

static void EffectMonsterEye(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnHands[INACTIVE_DUELIST][i]->id != CARD_NONE)
            gTurnHands[INACTIVE_DUELIST][i]->isFaceUp = TRUE;

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = MONSTER_EYE;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectSwampBattleGuard(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == LAVA_BATTLEGUARD)
            IncrementPermStage(gTurnZones[2][i]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = SWAMP_BATTLEGUARD;
        gCardEffectTextData.cardId2 = LAVA_BATTLEGUARD;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectLavaBattleGuard(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == SWAMP_BATTLEGUARD)
            IncrementPermStage(gTurnZones[2][i]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = LAVA_BATTLEGUARD;
        gCardEffectTextData.cardId2 = SWAMP_BATTLEGUARD;
        ActivateCardEffectText();
    }
}

static void EffectTrent(void)
{
    gDuel.field = FIELD_FOREST;

    if (!gHideEffectText)
    {
        SetDuelFieldGfx(FIELD_FOREST);
        gCardEffectTextData.cardId = TRENT;
        ActivateCardEffectText();
    }
}

static void EffectHourglassOfLife(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id != CARD_NONE)
            IncrementPermStage(gTurnZones[2][i]);

    if (WhoseTurn() == DUEL_PLAYER)
        SetPlayerLifePointsToSubtract(1000);
    else
        SetOpponentLifePointsToSubtract(1000);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = HOURGLASS_OF_LIFE;
        ActivateCardEffectText();
    }
}

static void EffectInvitationToADarkSleep(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[1][i]->id != CARD_NONE)
            gTurnZones[1][i]->isLocked = TRUE;

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = INVITATION_TO_A_DARK_SLEEP;
        ActivateCardEffectText();
    }
}

static void EffectTheWingedDragonOfRaBattleMode(void)
{
    if (WhoseTurn() == DUEL_PLAYER)
    {
        SetOpponentLifePointsToSubtract(gDuelLifePoints[DUEL_PLAYER] - 1);
        HandleAtkAndLifePointsAction();
        gDuelLifePoints[DUEL_PLAYER] = 1;
    }
    else
    {
        SetPlayerLifePointsToSubtract(gDuelLifePoints[DUEL_OPPONENT] - 1);
        HandleAtkAndLifePointsAction();
        gDuelLifePoints[DUEL_OPPONENT] = 1;
    }
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EmptyFunc_80486EC (void) {
}

static void EmptyFunc_80486F0 (void) {
}

static void EmptyFunc_80486F4 (void) {
}

static void EmptyFunc_80486F8 (void) {
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectCyberHarpie(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (gTurnZones[2][i]->id == HARPIES_PET_DRAGON)
            IncrementPermStage(gTurnZones[2][i]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        gCardEffectTextData.cardId2 = HARPIES_PET_DRAGON;
        ActivateCardEffectText();
    }
}

static void EffectZombyraTheDark (void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    {
        u8 zone = HighestAtkMonInRowExceptGodCards(gTurnZones[1]);
        ClearZoneAndSendMonToGraveyard(gTurnZones[1][zone], INACTIVE_DUELIST);
        DecrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EmptyFunc_80487BC (void) {
}

static void EffectGilfordTheLightning(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        if (!IsGodCard(gTurnZones[1][i]->id))
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][i], INACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EffectMysticalBeastSerket(void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    {
        u8 zone = HighestAtkMonInRowExceptGodCards(gTurnZones[1]);
        ClearZone(gTurnZones[1][zone]);
        IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

// Leftover from TSC; real version in permanent_effect
static void TSC_EffectJinzo(void)
{
    if (NumEmptyZonesInRow(gTurnZones[0]) != MAX_ZONES_IN_ROW)
    {
        u8 i;

        for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        {
            SetCardInfo(gTurnZones[0][i]->id);
            if (gCardInfo.trapEffect)
                ClearZoneAndSendMonToGraveyard(gTurnZones[0][i], INACTIVE_DUELIST);
        }
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = JINZO;
        ActivateCardEffectText();
    }
}

static void EffectBarrelDragon(void)
{
    u8 i;

    for (i = 0; i < 3; i++)
    {
        if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) == MAX_ZONES_IN_ROW)
            break;
        if (RandRangeU8(0, 1) == 1)
            ClearZoneAndSendMonToGraveyard(gTurnZones[1][(u8)HighestAtkMonInRowExceptGodCards(gTurnZones[1])], INACTIVE_DUELIST);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = BARREL_DRAGON;
        ActivateCardEffectText();
    }
}

static void EffectSkullMarkLadyBug(void)
{
    if (WhoseTurn() == DUEL_PLAYER)
        SetPlayerLifePointsToAdd(500);
    else
        SetOpponentLifePointsToAdd(500);

    HandleAtkAndLifePointsAction();

    ClearZoneAndSendMonToGraveyard(gTurnZones[gMonEffect.row][gMonEffect.zone], ACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = SKULL_MARK_LADY_BUG;
        ActivateCardEffectText();
    }
}

static void EffectRocketWarrior(void)
{
    if (NumEmptyZonesInRow(gTurnZones[1]) < MAX_ZONES_IN_ROW)
        DecrementPermStage(gTurnZones[1][(u8)HighestAtkMonInRow(gTurnZones[1])]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

// TSC master of dragon soldier?
static void TSC_EffectMasterOfDragonSoldier(void)
{
    u8 i;

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    {
        SetCardInfo(gTurnZones[2][i]->id);
        if (gCardInfo.type == TYPE_DRAGON)
            IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);
    }

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EffectLegendaryFiend(void)
{
    IncrementPermStage(gTurnZones[gMonEffect.row][gMonEffect.zone]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EffectDesVolstgalph(void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) < MAX_ZONES_IN_ROW)
        ClearZoneAndSendMonToGraveyard(gTurnZones[1][(u8)HighestAtkMonInRowExceptGodCards(gTurnZones[1])], INACTIVE_DUELIST);

    if (WhoseTurn() == DUEL_PLAYER)
        SetOpponentLifePointsToSubtract(500);
    else
        SetPlayerLifePointsToSubtract(500);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EmptyFunc_8048B10 (void) {
}

static void EffectByserShock(void)
{
    ReturnFaceDownCardsToHand(gTurnZones[1][0], gTurnHands[INACTIVE_DUELIST][0]);
    ReturnFaceDownCardsToHand(gTurnZones[0][0], gTurnHands[INACTIVE_DUELIST][0]);
    ReturnFaceDownCardsToHand(gTurnZones[2][0], gTurnHands[ACTIVE_DUELIST][0]);
    ReturnFaceDownCardsToHand(gTurnZones[3][0], gTurnHands[ACTIVE_DUELIST][0]);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = BYSER_SHOCK;
        ActivateCardEffectText();
    }
}

static void EffectTheWingedDragonOfRaPhoenixMode (void)
{
    u8 i;

    if (WhoseTurn() == DUEL_PLAYER)
        SetPlayerLifePointsToSubtract(1000);
    else
        SetOpponentLifePointsToSubtract(1000);

    HandleAtkAndLifePointsAction();
    CheckLoserFlags();

    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        ClearZoneAndSendMonToGraveyard(gTurnZones[1][i], INACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = THE_WINGED_DRAGON_OF_RA_PHOENIX_MODE;
        ActivateCardEffectText();
    }
}

static void EffectChironTheMage(void)
{
    if (NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) < MAX_ZONES_IN_ROW)
        ClearZoneAndSendMonToGraveyard(gTurnZones[1][(u8)HighestAtkMonInRowExceptGodCards(gTurnZones[1])], INACTIVE_DUELIST);

    if (!gHideEffectText)
    {
        gCardEffectTextData.cardId = gMonEffect.id;
        ActivateCardEffectText();
    }
}

static void EmptyFunc_8048C18 (void) {
}

static void EmptyFunc_8048C1C (void) {
}

static void EmptyFunc_8048C20 (void) {
}

static void EmptyFunc_8048C24 (void) {
}

static void EmptyFunc_8048C28 (void) {
}

static void EmptyFunc_8048C2C (void) {
}

static void EmptyFunc_8048C30 (void) {
}

static void EmptyFunc_8048C34 (void) {
}

static void EmptyFunc_8048C38 (void) {
}

static void EmptyFunc_8048C3C (void) {
}

static void EmptyFunc_8048C40 (void) {
}

static void EmptyFunc_8048C44 (void) {
}

static void EmptyFunc_8048C48 (void) {
}

static void EmptyFunc_8048C4C (void) {
}

static void EmptyFunc_8048C50 (void) {
}

static void EmptyFunc_8048C54 (void) {
}

static void EmptyFunc_8048C58 (void) {
}

static void EmptyFunc_8048C5C (void) {
}

//TODO: use monster_effect constants, rename to gMonsterEffects?
void (*const gMonEffects[])(void) = {
  EmptyFunc_8047D60,
  EffectReaperOfTheCards,
  EffectFairysGift,
  EffectRelinquished,
  EffectThousandEyesRestrict,
  EffectSkelengel,
  TSC_EffectHarpieLady,
  TSC_EffectHarpieLadySisters,
  EffectTimeWizard,
  TSC_EffectCastleOfDarkIllusions,
  TSC_EffectMysticalElf,
  EffectCurseOfDragon,
  EffectFlameSwordsman,
  EffectGiantSoldierOfStone,
  EffectBattleOx,
  TSC_EffectMonsterTamer,
  TSC_EffectPumpkingTheKingOfGhosts,
  TSC_EffectMammothGraveyard,
  EffectCatapultTurtle,
  EffectGoddessOfWhim,
  EffectSpiritOfTheMountain,
  EffectDragonSeeker,
  EffectTrapMaster,
  EffectFiendsHand,
  EffectIllusionistFacelessMage,
  EffectElectricLizard,
  TSC_EffectDarkMagicianGirl,
  TSC_EffectWodanTheResidentOfTheForest,
  TSC_EffectMWarrior1,
  TSC_EffectMWarrior2,
  EffectRedArcheryGirl,
  EffectLadyOfFaith,
  EffectFireReaper,
  EffectKairyuShin,
  EffectGyakutennoMegami,
  EffectMonsterEye,
  EffectDoron,
  TSC_EffectSwampBattleGuard,
  TSC_EffectLavaBattleGuard,
  EffectTrent,
  TSC_EffectLabyrinthTank,
  EffectSpiritOfTheBooks,
  EffectHourglassOfLife,
  EffectBeastKingOfTheSwamps,
  EffectNemuriko,
  EffectToadMaster,
  TSC_EffectHoshiningen,
  EffectInvitationToADarkSleep,
  TSC_EffectWitchsApprentice,
  EffectMysticLamp,
  EffectLeghul,
  TSC_EffectInsectQueen,
  EffectObeliskTheTormentor,
  TSC_EffectSliferTheSkyDragon,
  EffectTheWingedDragonOfRaBattleMode,
  EmptyFunc_80486EC,
  EmptyFunc_80486F0,
  EmptyFunc_80486F4,
  EmptyFunc_80486F8,
  TSC_EffectCyberHarpie,
  TSC_EffectDarkMagicianGirl2,
  EffectAlphaTheMagnetWarrior,
  EffectBetaTheMagnetWarrior,
  EffectGammaTheMagnetWarrior,
  EffectValkyrionTheMagnaWarrior,
  EffectBeastOfGilfer,
  EffectDarkNecrofear,
  EffectZombyraTheDark,
  EmptyFunc_80487BC,
  EffectGilfordTheLightning,
  EffectMysticalBeastSerket,
  TSC_EffectJinzo,
  TSC_EffectBusterBlader,
  EffectBarrelDragon,
  EffectReflectBounder,
  EffectParasiteParacide,
  EffectSkullMarkLadyBug,
  EffectPinchHopper,
  EffectRocketWarrior,
  EffectRevivalJam,
  TSC_EffectMasterOfDragonSoldier,
  EffectLegendaryFiend,
  EffectAncientLamp,
  EffectDesVolstgalph,
  EffectExarionUniverse,
  EffectDarkPaladin,
  EmptyFunc_8048B10,
  EffectByserShock,
  EffectKingsKnight,
  EffectXHeadCannon,
  EffectYDragonHead,
  EffectZMetalTank,
  EffectXYDragonCannon,
  EffectXZTankCannon,
  EffectYZTankDragon,
  EffectXYZDragonCannon,
  EffectPuppetMaster,
  EffectTheWingedDragonOfRaPhoenixMode,
  EffectPenguinTorpedo,
  EffectBerserkDragon_AttackAll,
  EffectFGD,
  EffectChironTheMage,
  EmptyFunc_8048C18,
  EmptyFunc_8048C1C,
  EmptyFunc_8048C20,
  EmptyFunc_8048C24,
  EmptyFunc_8048C28,
  EmptyFunc_8048C2C,
  EmptyFunc_8048C30,
  EmptyFunc_8048C34,
  EmptyFunc_8048C38,
  EmptyFunc_8048C3C,
  EmptyFunc_8048C40,
  EmptyFunc_8048C44,
  EmptyFunc_8048C48,
  EmptyFunc_8048C4C,
  EmptyFunc_8048C50,
  EmptyFunc_8048C54,
  EmptyFunc_8048C58,
  EmptyFunc_8048C5C
};
