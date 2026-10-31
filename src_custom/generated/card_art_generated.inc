#include "global.h"

static const unsigned char sSenjuOfTheThousandHandsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/senju_of_the_thousand_hands.huff");
static const unsigned short sSenjuOfTheThousandHandsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/senju_of_the_thousand_hands.gbapal");
static const unsigned char sSenjuOfTheThousandHandsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/senju_of_the_thousand_hands.lz");

static const unsigned char sBlackPendantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/black_pendant.huff");
static const unsigned short sBlackPendantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/black_pendant.gbapal");
static const unsigned char sBlackPendantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/black_pendant.lz");

static const unsigned char sTheBistroButcherBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_bistro_butcher.huff");
static const unsigned short sTheBistroButcherBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_bistro_butcher.gbapal");
static const unsigned char sTheBistroButcherMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_bistro_butcher.lz");

static const unsigned char sSorcererOfDarkMagicBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/sorcerer_of_dark_magic.huff");
static const unsigned short sSorcererOfDarkMagicBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/sorcerer_of_dark_magic.gbapal");
static const unsigned char sSorcererOfDarkMagicMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/sorcerer_of_dark_magic.lz");

static const unsigned char sDeckDestructionVirusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/deck_destruction_virus.huff");
static const unsigned short sDeckDestructionVirusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/deck_destruction_virus.gbapal");
static const unsigned char sDeckDestructionVirusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/deck_destruction_virus.lz");

static const unsigned char sMagiciansValkyriaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magicians_valkyria.huff");
static const unsigned short sMagiciansValkyriaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magicians_valkyria.gbapal");
static const unsigned char sMagiciansValkyriaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magicians_valkyria.lz");

static const unsigned char sBlueEyesShiningDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/blue_eyes_shining_dragon.huff");
static const unsigned short sBlueEyesShiningDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/blue_eyes_shining_dragon.gbapal");
static const unsigned char sBlueEyesShiningDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/blue_eyes_shining_dragon.lz");

static const unsigned char sPaladinOfWhiteDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/paladin_of_white_dragon.huff");
static const unsigned short sPaladinOfWhiteDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/paladin_of_white_dragon.gbapal");
static const unsigned char sPaladinOfWhiteDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/paladin_of_white_dragon.lz");

static const unsigned char sCardOfDemiseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/card_of_demise.huff");
static const unsigned short sCardOfDemiseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/card_of_demise.gbapal");
static const unsigned char sCardOfDemiseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/card_of_demise.lz");

static const unsigned char sCardOfSanctityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/card_of_sanctity.huff");
static const unsigned short sCardOfSanctityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/card_of_sanctity.gbapal");
static const unsigned char sCardOfSanctityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/card_of_sanctity.lz");

static const unsigned char sShieldAndSwordBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shield_and_sword.huff");
static const unsigned short sShieldAndSwordBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shield_and_sword.gbapal");
static const unsigned char sShieldAndSwordMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shield_and_sword.lz");

static const unsigned char sBlueEyesChaosMaxDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/blue_eyes_chaos_max_dragon.huff");
static const unsigned short sBlueEyesChaosMaxDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/blue_eyes_chaos_max_dragon.gbapal");
static const unsigned char sBlueEyesChaosMaxDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/blue_eyes_chaos_max_dragon.lz");

static const unsigned char sChainEnergyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chain_energy.huff");
static const unsigned short sChainEnergyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chain_energy.gbapal");
static const unsigned char sChainEnergyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chain_energy.lz");

static const unsigned char sSpellCancellerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spell_canceller.huff");
static const unsigned short sSpellCancellerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spell_canceller.gbapal");
static const unsigned char sSpellCancellerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spell_canceller.lz");

static const unsigned char sExchangeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/exchange.huff");
static const unsigned short sExchangeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/exchange.gbapal");
static const unsigned char sExchangeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/exchange.lz");

static const unsigned char sCopycatBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/copycat.huff");
static const unsigned short sCopycatBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/copycat.gbapal");
static const unsigned char sCopycatMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/copycat.lz");

static const unsigned char sMagePowerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mage_power.huff");
static const unsigned short sMagePowerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mage_power.gbapal");
static const unsigned char sMagePowerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mage_power.lz");

static const unsigned char sKaibamanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/kaibaman.huff");
static const unsigned short sKaibamanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/kaibaman.gbapal");
static const unsigned char sKaibamanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/kaibaman.lz");

static const unsigned char sUltimateOfferingBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ultimate_offering.huff");
static const unsigned short sUltimateOfferingBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ultimate_offering.gbapal");
static const unsigned char sUltimateOfferingMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ultimate_offering.lz");

static const unsigned char sUnitedWeStandBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/united_we_stand.huff");
static const unsigned short sUnitedWeStandBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/united_we_stand.gbapal");
static const unsigned char sUnitedWeStandMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/united_we_stand.lz");

static const unsigned char sWaveMotionCannonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/wave_motion_cannon.huff");
static const unsigned short sWaveMotionCannonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/wave_motion_cannon.gbapal");
static const unsigned char sWaveMotionCannonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/wave_motion_cannon.lz");

static const unsigned char sStJoanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/st_joan.huff");
static const unsigned short sStJoanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/st_joan.gbapal");
static const unsigned char sStJoanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/st_joan.lz");

static const unsigned char sPyramidOfLightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/pyramid_of_light.huff");
static const unsigned short sPyramidOfLightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/pyramid_of_light.gbapal");
static const unsigned char sPyramidOfLightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/pyramid_of_light.lz");

static const unsigned char sSoulExchangeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/soul_exchange.huff");
static const unsigned short sSoulExchangeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/soul_exchange.gbapal");
static const unsigned char sSoulExchangeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/soul_exchange.lz");

static const unsigned char sMysticalSpaceTyphoonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mystical_space_typhoon.huff");
static const unsigned short sMysticalSpaceTyphoonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mystical_space_typhoon.gbapal");
static const unsigned char sMysticalSpaceTyphoonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mystical_space_typhoon.lz");

static const unsigned char sRareMetalDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rare_metal_dragon.huff");
static const unsigned short sRareMetalDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rare_metal_dragon.gbapal");
static const unsigned char sRareMetalDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rare_metal_dragon.lz");

static const unsigned char sDoubleSummonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/double_summon.huff");
static const unsigned short sDoubleSummonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/double_summon.gbapal");
static const unsigned char sDoubleSummonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/double_summon.lz");

static const unsigned char sObnoxiousCelticGuardianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/obnoxious_celtic_guardian.huff");
static const unsigned short sObnoxiousCelticGuardianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/obnoxious_celtic_guardian.gbapal");
static const unsigned char sObnoxiousCelticGuardianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/obnoxious_celtic_guardian.lz");

static const unsigned char sMaskOfRestrictBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mask_of_restrict.huff");
static const unsigned short sMaskOfRestrictBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mask_of_restrict.gbapal");
static const unsigned char sMaskOfRestrictMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mask_of_restrict.lz");

static const unsigned char sFairyBoxBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fairy_box.huff");
static const unsigned short sFairyBoxBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fairy_box.gbapal");
static const unsigned char sFairyBoxMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fairy_box.lz");

static const unsigned char sCostDownBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cost_down.huff");
static const unsigned short sCostDownBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cost_down.gbapal");
static const unsigned char sCostDownMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cost_down.lz");

static const unsigned char sAncientRulesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_rules.huff");
static const unsigned short sAncientRulesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_rules.gbapal");
static const unsigned char sAncientRulesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_rules.lz");

static const unsigned char sMagicJammerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magic_jammer.huff");
static const unsigned short sMagicJammerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magic_jammer.gbapal");
static const unsigned char sMagicJammerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magic_jammer.lz");

static const unsigned char sSealOfOrichalcosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/seal_of_orichalcos.huff");
static const unsigned short sSealOfOrichalcosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/seal_of_orichalcos.gbapal");
static const unsigned char sSealOfOrichalcosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/seal_of_orichalcos.lz");

static const unsigned char sFamiliarKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/familiar_knight.huff");
static const unsigned short sFamiliarKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/familiar_knight.gbapal");
static const unsigned char sFamiliarKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/familiar_knight.lz");

static const unsigned char sRiryokuBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/riryoku.huff");
static const unsigned short sRiryokuBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/riryoku.gbapal");
static const unsigned char sRiryokuMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/riryoku.lz");

static const unsigned char sSpearDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spear_dragon.huff");
static const unsigned short sSpearDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spear_dragon.gbapal");
static const unsigned char sSpearDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spear_dragon.lz");

static const unsigned char sSagesStoneBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/sages_stone.huff");
static const unsigned short sSagesStoneBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/sages_stone.gbapal");
static const unsigned char sSagesStoneMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/sages_stone.lz");

static const unsigned char sBowganianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/bowganian.huff");
static const unsigned short sBowganianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/bowganian.gbapal");
static const unsigned char sBowganianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/bowganian.lz");

static const unsigned char sDarkMagicCurtainBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magic_curtain.huff");
static const unsigned short sDarkMagicCurtainBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magic_curtain.gbapal");
static const unsigned char sDarkMagicCurtainMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magic_curtain.lz");

static const unsigned char sCatsEarTribeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cats_ear_tribe.huff");
static const unsigned short sCatsEarTribeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cats_ear_tribe.gbapal");
static const unsigned char sCatsEarTribeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cats_ear_tribe.lz");

static const unsigned char sCureMermaidBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cure_mermaid.huff");
static const unsigned short sCureMermaidBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cure_mermaid.gbapal");
static const unsigned char sCureMermaidMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cure_mermaid.lz");

static const unsigned char sDesKoalaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/des_koala.huff");
static const unsigned short sDesKoalaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/des_koala.gbapal");
static const unsigned char sDesKoalaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/des_koala.lz");

static const unsigned char sSkillDrainBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/skill_drain.huff");
static const unsigned short sSkillDrainBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/skill_drain.gbapal");
static const unsigned char sSkillDrainMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/skill_drain.lz");

static const unsigned char sGuardianTreasureBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/guardian_treasure.huff");
static const unsigned short sGuardianTreasureBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/guardian_treasure.gbapal");
static const unsigned char sGuardianTreasureMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/guardian_treasure.lz");

static const unsigned char sJarOfGreedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/jar_of_greed.huff");
static const unsigned short sJarOfGreedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/jar_of_greed.gbapal");
static const unsigned char sJarOfGreedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/jar_of_greed.lz");

static const unsigned char sMadSwordBeastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mad_sword_beast.huff");
static const unsigned short sMadSwordBeastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mad_sword_beast.gbapal");
static const unsigned char sMadSwordBeastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mad_sword_beast.lz");

static const unsigned char sOjamaTrioBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ojama_trio.huff");
static const unsigned short sOjamaTrioBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ojama_trio.gbapal");
static const unsigned char sOjamaTrioMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ojama_trio.lz");

static const unsigned char sLusterDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/luster_dragon.huff");
static const unsigned short sLusterDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/luster_dragon.gbapal");
static const unsigned char sLusterDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/luster_dragon.lz");

static const unsigned char sMysticalShineBallBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mystical_shine_ball.huff");
static const unsigned short sMysticalShineBallBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mystical_shine_ball.gbapal");
static const unsigned char sMysticalShineBallMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mystical_shine_ball.lz");

static const unsigned char sGoblinThiefBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/goblin_thief.huff");
static const unsigned short sGoblinThiefBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/goblin_thief.gbapal");
static const unsigned char sGoblinThiefMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/goblin_thief.lz");

static const unsigned char sHayabusaKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hayabusa_knight.huff");
static const unsigned short sHayabusaKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hayabusa_knight.gbapal");
static const unsigned char sHayabusaKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hayabusa_knight.lz");

static const unsigned char sMagicCylinderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magic_cylinder.huff");
static const unsigned short sMagicCylinderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magic_cylinder.gbapal");
static const unsigned char sMagicCylinderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magic_cylinder.lz");

static const unsigned char sBlockAttackBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/block_attack.huff");
static const unsigned short sBlockAttackBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/block_attack.gbapal");
static const unsigned char sBlockAttackMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/block_attack.lz");

static const unsigned char sDelinquentDuoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/delinquent_duo.huff");
static const unsigned short sDelinquentDuoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/delinquent_duo.gbapal");
static const unsigned char sDelinquentDuoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/delinquent_duo.lz");

static const unsigned char sDrainingShieldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/draining_shield.huff");
static const unsigned short sDrainingShieldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/draining_shield.gbapal");
static const unsigned char sDrainingShieldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/draining_shield.lz");

static const unsigned char sMeteorOfDestructionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/meteor_of_destruction.huff");
static const unsigned short sMeteorOfDestructionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/meteor_of_destruction.gbapal");
static const unsigned char sMeteorOfDestructionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/meteor_of_destruction.lz");

static const unsigned char sTollBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/toll.huff");
static const unsigned short sTollBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/toll.gbapal");
static const unsigned char sTollMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/toll.lz");

static const unsigned char sRainOfMercyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rain_of_mercy.huff");
static const unsigned short sRainOfMercyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rain_of_mercy.gbapal");
static const unsigned char sRainOfMercyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rain_of_mercy.lz");

static const unsigned char sSolarFlareDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/solar_flare_dragon.huff");
static const unsigned short sSolarFlareDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/solar_flare_dragon.gbapal");
static const unsigned char sSolarFlareDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/solar_flare_dragon.lz");

static const unsigned char sYataGarasuBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/yata_garasu.huff");
static const unsigned short sYataGarasuBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/yata_garasu.gbapal");
static const unsigned char sYataGarasuMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/yata_garasu.lz");

static const unsigned char sUpstartGoblinBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/upstart_goblin.huff");
static const unsigned short sUpstartGoblinBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/upstart_goblin.gbapal");
static const unsigned char sUpstartGoblinMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/upstart_goblin.lz");

static const unsigned char sNegateAttackBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/negate_attack.huff");
static const unsigned short sNegateAttackBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/negate_attack.gbapal");
static const unsigned char sNegateAttackMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/negate_attack.lz");

static const unsigned char sReloadBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reload.huff");
static const unsigned short sReloadBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reload.gbapal");
static const unsigned char sReloadMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reload.lz");

static const unsigned char sMaraudingCaptainBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/marauding_captain.huff");
static const unsigned short sMaraudingCaptainBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/marauding_captain.gbapal");
static const unsigned char sMaraudingCaptainMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/marauding_captain.lz");

static const unsigned char sSecretBarrelBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/secret_barrel.huff");
static const unsigned short sSecretBarrelBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/secret_barrel.gbapal");
static const unsigned char sSecretBarrelMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/secret_barrel.lz");

static const unsigned char sRobbinGoblinBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/robbin_goblin.huff");
static const unsigned short sRobbinGoblinBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/robbin_goblin.gbapal");
static const unsigned char sRobbinGoblinMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/robbin_goblin.lz");

static const unsigned char sRobbinZombieBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/robbin_zombie.huff");
static const unsigned short sRobbinZombieBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/robbin_zombie.gbapal");
static const unsigned char sRobbinZombieMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/robbin_zombie.lz");

static const unsigned char sCallOfTheHauntedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/call_of_the_haunted.huff");
static const unsigned short sCallOfTheHauntedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/call_of_the_haunted.gbapal");
static const unsigned char sCallOfTheHauntedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/call_of_the_haunted.lz");

static const unsigned char sKaiserGliderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/kaiser_glider.huff");
static const unsigned short sKaiserGliderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/kaiser_glider.gbapal");
static const unsigned char sKaiserGliderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/kaiser_glider.lz");

static const unsigned char sPiranhaArmyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/piranha_army.huff");
static const unsigned short sPiranhaArmyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/piranha_army.gbapal");
static const unsigned char sPiranhaArmyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/piranha_army.lz");

static const unsigned char sMoisterCreatureBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/moister_creature.huff");
static const unsigned short sMoisterCreatureBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/moister_creature.gbapal");
static const unsigned char sMoisterCreatureMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/moister_creature.lz");

static const unsigned char sWhiteMagicianPikeruBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/white_magician_pikeru.huff");
static const unsigned short sWhiteMagicianPikeruBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/white_magician_pikeru.gbapal");
static const unsigned char sWhiteMagicianPikeruMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/white_magician_pikeru.lz");

static const unsigned char sEbonMagicianCurranBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ebon_magician_curran.huff");
static const unsigned short sEbonMagicianCurranBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ebon_magician_curran.gbapal");
static const unsigned char sEbonMagicianCurranMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ebon_magician_curran.lz");

static const unsigned char sWeatherReportBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/weather_report.huff");
static const unsigned short sWeatherReportBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/weather_report.gbapal");
static const unsigned char sWeatherReportMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/weather_report.lz");

static const unsigned char sWarriorOfZeraBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/warrior_of_zera.huff");
static const unsigned short sWarriorOfZeraBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/warrior_of_zera.gbapal");
static const unsigned char sWarriorOfZeraMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/warrior_of_zera.lz");

static const unsigned char sTimeSealBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/time_seal.huff");
static const unsigned short sTimeSealBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/time_seal.gbapal");
static const unsigned char sTimeSealMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/time_seal.lz");

static const unsigned char sThousandEnergyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/thousand_energy.huff");
static const unsigned short sThousandEnergyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/thousand_energy.gbapal");
static const unsigned char sThousandEnergyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/thousand_energy.lz");

static const unsigned char sTheDarkDoorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_dark_door.huff");
static const unsigned short sTheDarkDoorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_dark_door.gbapal");
static const unsigned char sTheDarkDoorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_dark_door.lz");

static const unsigned char sSwiftGaiaTheFierceKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/swift_gaia_the_fierce_knight.huff");
static const unsigned short sSwiftGaiaTheFierceKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/swift_gaia_the_fierce_knight.gbapal");
static const unsigned char sSwiftGaiaTheFierceKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/swift_gaia_the_fierce_knight.lz");

static const unsigned char sSelfDestructButtonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/self_destruct_button.huff");
static const unsigned short sSelfDestructButtonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/self_destruct_button.gbapal");
static const unsigned char sSelfDestructButtonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/self_destruct_button.lz");

static const unsigned char sSkullInvitationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/skull_invitation.huff");
static const unsigned short sSkullInvitationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/skull_invitation.gbapal");
static const unsigned char sSkullInvitationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/skull_invitation.lz");

static const unsigned char sNightmareHorseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/nightmare_horse.huff");
static const unsigned short sNightmareHorseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/nightmare_horse.gbapal");
static const unsigned char sNightmareHorseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/nightmare_horse.lz");

static const unsigned char sVampireBabyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vampire_baby.huff");
static const unsigned short sVampireBabyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vampire_baby.gbapal");
static const unsigned char sVampireBabyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vampire_baby.lz");

static const unsigned char sTheForcefulSentryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_forceful_sentry.huff");
static const unsigned short sTheForcefulSentryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_forceful_sentry.gbapal");
static const unsigned char sTheForcefulSentryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_forceful_sentry.lz");

static const unsigned char sTerrorkingSalmonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/terrorking_salmon.huff");
static const unsigned short sTerrorkingSalmonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/terrorking_salmon.gbapal");
static const unsigned char sTerrorkingSalmonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/terrorking_salmon.lz");

static const unsigned char sSasukeSamuraiBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/sasuke_samurai.huff");
static const unsigned short sSasukeSamuraiBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/sasuke_samurai.gbapal");
static const unsigned char sSasukeSamuraiMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/sasuke_samurai.lz");

static const unsigned char sMaryokutaiBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/maryokutai.huff");
static const unsigned short sMaryokutaiBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/maryokutai.gbapal");
static const unsigned char sMaryokutaiMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/maryokutai.lz");

static const unsigned char sMermaidKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mermaid_knight.huff");
static const unsigned short sMermaidKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mermaid_knight.gbapal");
static const unsigned char sMermaidKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mermaid_knight.lz");

static const unsigned char sMefistTheInfernalGeneralBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mefist_the_infernal_general.huff");
static const unsigned short sMefistTheInfernalGeneralBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mefist_the_infernal_general.gbapal");
static const unsigned char sMefistTheInfernalGeneralMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mefist_the_infernal_general.lz");

static const unsigned char sGuardianAngelJoanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/guardian_angel_joan.huff");
static const unsigned short sGuardianAngelJoanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/guardian_angel_joan.gbapal");
static const unsigned char sGuardianAngelJoanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/guardian_angel_joan.lz");

static const unsigned char sPetenTheDarkClownBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/peten_the_dark_clown.huff");
static const unsigned short sPetenTheDarkClownBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/peten_the_dark_clown.gbapal");
static const unsigned char sPetenTheDarkClownMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/peten_the_dark_clown.lz");

static const unsigned char sLimiterRemovalBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/limiter_removal.huff");
static const unsigned short sLimiterRemovalBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/limiter_removal.gbapal");
static const unsigned char sLimiterRemovalMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/limiter_removal.lz");

static const unsigned char sJustDesertsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/just_deserts.huff");
static const unsigned short sJustDesertsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/just_deserts.gbapal");
static const unsigned char sJustDesertsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/just_deserts.lz");

static const unsigned char sGilasaurusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gilasaurus.huff");
static const unsigned short sGilasaurusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gilasaurus.gbapal");
static const unsigned char sGilasaurusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gilasaurus.lz");

static const unsigned char sGravityBindBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravity_bind.huff");
static const unsigned short sGravityBindBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravity_bind.gbapal");
static const unsigned char sGravityBindMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravity_bind.lz");

static const unsigned char sGiftOfTheMysticalElfBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gift_of_the_mystical_elf.huff");
static const unsigned short sGiftOfTheMysticalElfBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gift_of_the_mystical_elf.gbapal");
static const unsigned char sGiftOfTheMysticalElfMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gift_of_the_mystical_elf.lz");

static const unsigned char sRecklessGreedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reckless_greed.huff");
static const unsigned short sRecklessGreedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reckless_greed.gbapal");
static const unsigned char sRecklessGreedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reckless_greed.lz");

static const unsigned char sAirknightParshathBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/airknight_parshath.huff");
static const unsigned short sAirknightParshathBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/airknight_parshath.gbapal");
static const unsigned char sAirknightParshathMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/airknight_parshath.lz");

static const unsigned char sAmphibiousBugrothMk3BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amphibious_bugroth_mk_3.huff");
static const unsigned short sAmphibiousBugrothMk3BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amphibious_bugroth_mk_3.gbapal");
static const unsigned char sAmphibiousBugrothMk3MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amphibious_bugroth_mk_3.lz");

static const unsigned char sBlackTyrannoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/black_tyranno.huff");
static const unsigned short sBlackTyrannoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/black_tyranno.gbapal");
static const unsigned char sBlackTyrannoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/black_tyranno.lz");

static const unsigned char sTheAgentOfCreationVenusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_agent_of_creation_venus.huff");
static const unsigned short sTheAgentOfCreationVenusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_agent_of_creation_venus.gbapal");
static const unsigned char sTheAgentOfCreationVenusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_agent_of_creation_venus.lz");

static const unsigned char sBlastingTheRuinsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/blasting_the_ruins.huff");
static const unsigned short sBlastingTheRuinsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/blasting_the_ruins.gbapal");
static const unsigned char sBlastingTheRuinsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/blasting_the_ruins.lz");

static const unsigned char sCurseOfDarknessBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/curse_of_darkness.huff");
static const unsigned short sCurseOfDarknessBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/curse_of_darkness.gbapal");
static const unsigned char sCurseOfDarknessMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/curse_of_darkness.lz");

static const unsigned char sCoffinSellerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/coffin_seller.huff");
static const unsigned short sCoffinSellerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/coffin_seller.gbapal");
static const unsigned char sCoffinSellerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/coffin_seller.lz");

static const unsigned char sCardDestructionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/card_destruction.huff");
static const unsigned short sCardDestructionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/card_destruction.gbapal");
static const unsigned char sCardDestructionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/card_destruction.lz");

static const unsigned char sDarkRoomOfNightmareBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_room_of_nightmare.huff");
static const unsigned short sDarkRoomOfNightmareBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_room_of_nightmare.gbapal");
static const unsigned char sDarkRoomOfNightmareMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_room_of_nightmare.lz");

static const unsigned char sDarkDriceratopsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_driceratops.huff");
static const unsigned short sDarkDriceratopsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_driceratops.gbapal");
static const unsigned char sDarkDriceratopsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_driceratops.lz");

static const unsigned char sGracefulCharityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/graceful_charity.huff");
static const unsigned short sGracefulCharityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/graceful_charity.gbapal");
static const unsigned char sGracefulCharityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/graceful_charity.lz");

static const unsigned char sGreatMajuGarzettBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/great_maju_garzett.huff");
static const unsigned short sGreatMajuGarzettBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/great_maju_garzett.gbapal");
static const unsigned char sGreatMajuGarzettMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/great_maju_garzett.lz");

static const unsigned char sTrianglePowerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/triangle_power.huff");
static const unsigned short sTrianglePowerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/triangle_power.gbapal");
static const unsigned char sTrianglePowerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/triangle_power.lz");

static const unsigned char sTwinSwordsOfFlashingLightTryceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/twin_swords_of_flashing_light_tryce.huff");
static const unsigned short sTwinSwordsOfFlashingLightTryceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/twin_swords_of_flashing_light_tryce.gbapal");
static const unsigned char sTwinSwordsOfFlashingLightTryceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/twin_swords_of_flashing_light_tryce.lz");

static const unsigned char sThousandKnivesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/thousand_knives.huff");
static const unsigned short sThousandKnivesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/thousand_knives.gbapal");
static const unsigned char sThousandKnivesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/thousand_knives.lz");

static const unsigned char sSoulTakerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/soul_taker.huff");
static const unsigned short sSoulTakerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/soul_taker.gbapal");
static const unsigned char sSoulTakerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/soul_taker.lz");

static const unsigned char sSolarRayBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/solar_ray.huff");
static const unsigned short sSolarRayBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/solar_ray.gbapal");
static const unsigned char sSolarRayMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/solar_ray.lz");

static const unsigned char sSolemnWishesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/solemn_wishes.huff");
static const unsigned short sSolemnWishesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/solemn_wishes.gbapal");
static const unsigned char sSolemnWishesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/solemn_wishes.lz");

static const unsigned char sStealthBirdBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/stealth_bird.huff");
static const unsigned short sStealthBirdBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/stealth_bird.gbapal");
static const unsigned char sStealthBirdMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/stealth_bird.lz");

static const unsigned char sNeedleBurrowerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/needle_burrower.huff");
static const unsigned short sNeedleBurrowerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/needle_burrower.gbapal");
static const unsigned char sNeedleBurrowerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/needle_burrower.lz");

static const unsigned char sKa2DesScissorsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ka_2_des_scissors.huff");
static const unsigned short sKa2DesScissorsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ka_2_des_scissors.gbapal");
static const unsigned char sKa2DesScissorsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ka_2_des_scissors.lz");

static const unsigned char sImperialOrderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/imperial_order.huff");
static const unsigned short sImperialOrderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/imperial_order.gbapal");
static const unsigned char sImperialOrderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/imperial_order.lz");

static const unsigned char sGrenMajuDaEizaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gren_maju_da_eiza.huff");
static const unsigned short sGrenMajuDaEizaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gren_maju_da_eiza.gbapal");
static const unsigned char sGrenMajuDaEizaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gren_maju_da_eiza.lz");

static const unsigned char sRoyalDecreeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/royal_decree.huff");
static const unsigned short sRoyalDecreeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/royal_decree.gbapal");
static const unsigned char sRoyalDecreeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/royal_decree.lz");

static const unsigned char sReaperOnTheNightmareBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reaper_on_the_nightmare.huff");
static const unsigned short sReaperOnTheNightmareBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reaper_on_the_nightmare.gbapal");
static const unsigned char sReaperOnTheNightmareMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reaper_on_the_nightmare.lz");

static const unsigned char sNegativeEnergyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/negative_energy.huff");
static const unsigned short sNegativeEnergyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/negative_energy.gbapal");
static const unsigned char sNegativeEnergyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/negative_energy.lz");

static const unsigned char sMatazaTheZapperBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mataza_the_zapper.huff");
static const unsigned short sMatazaTheZapperBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mataza_the_zapper.gbapal");
static const unsigned char sMatazaTheZapperMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mataza_the_zapper.lz");

static const unsigned char sDoubleCostonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/double_coston.huff");
static const unsigned short sDoubleCostonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/double_coston.gbapal");
static const unsigned char sDoubleCostonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/double_coston.lz");

static const unsigned char sPreciousCardsFromBeyondBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/precious_cards_from_beyond.huff");
static const unsigned short sPreciousCardsFromBeyondBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/precious_cards_from_beyond.gbapal");
static const unsigned char sPreciousCardsFromBeyondMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/precious_cards_from_beyond.lz");

static const unsigned char sTyrantDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tyrant_dragon.huff");
static const unsigned short sTyrantDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tyrant_dragon.gbapal");
static const unsigned char sTyrantDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tyrant_dragon.lz");

static const unsigned char sFinalCountdownBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/final_countdown.huff");
static const unsigned short sFinalCountdownBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/final_countdown.gbapal");
static const unsigned char sFinalCountdownMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/final_countdown.lz");

static const unsigned char sAbsorbingKidFromTheSkyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/absorbing_kid_from_the_sky.huff");
static const unsigned short sAbsorbingKidFromTheSkyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/absorbing_kid_from_the_sky.gbapal");
static const unsigned char sAbsorbingKidFromTheSkyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/absorbing_kid_from_the_sky.lz");

static const unsigned char sArsenalBugBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arsenal_bug.huff");
static const unsigned short sArsenalBugBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arsenal_bug.gbapal");
static const unsigned char sArsenalBugMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arsenal_bug.lz");

static const unsigned char sBurningLandBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/burning_land.huff");
static const unsigned short sBurningLandBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/burning_land.gbapal");
static const unsigned char sBurningLandMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/burning_land.lz");

static const unsigned char sBattleFootballerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/battle_footballer.huff");
static const unsigned short sBattleFootballerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/battle_footballer.gbapal");
static const unsigned char sBattleFootballerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/battle_footballer.lz");

static const unsigned char sDancingFairyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dancing_fairy.huff");
static const unsigned short sDancingFairyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dancing_fairy.gbapal");
static const unsigned char sDancingFairyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dancing_fairy.lz");

static const unsigned char sSpiritOfTheBreezeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spirit_of_the_breeze.huff");
static const unsigned short sSpiritOfTheBreezeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spirit_of_the_breeze.gbapal");
static const unsigned char sSpiritOfTheBreezeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spirit_of_the_breeze.lz");

static const unsigned char sDropOffBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/drop_off.huff");
static const unsigned short sDropOffBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/drop_off.gbapal");
static const unsigned char sDropOffMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/drop_off.lz");

static const unsigned char sGoblinKingBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/goblin_king.huff");
static const unsigned short sGoblinKingBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/goblin_king.gbapal");
static const unsigned char sGoblinKingMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/goblin_king.lz");

static const unsigned char sGranadoraBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/granadora.huff");
static const unsigned short sGranadoraBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/granadora.gbapal");
static const unsigned char sGranadoraMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/granadora.lz");

static const unsigned char sHyperHammerheadBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hyper_hammerhead.huff");
static const unsigned short sHyperHammerheadBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hyper_hammerhead.gbapal");
static const unsigned char sHyperHammerheadMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hyper_hammerhead.lz");

static const unsigned char sGyakuGirePandaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gyaku_gire_panda.huff");
static const unsigned short sGyakuGirePandaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gyaku_gire_panda.gbapal");
static const unsigned char sGyakuGirePandaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gyaku_gire_panda.lz");

static const unsigned char sGracefulDiceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/graceful_dice.huff");
static const unsigned short sGracefulDiceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/graceful_dice.gbapal");
static const unsigned char sGracefulDiceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/graceful_dice.lz");

static const unsigned char sBerserkGorillaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/berserk_gorilla.huff");
static const unsigned short sBerserkGorillaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/berserk_gorilla.gbapal");
static const unsigned char sBerserkGorillaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/berserk_gorilla.lz");

static const unsigned char sChaosGreedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chaos_greed.huff");
static const unsigned short sChaosGreedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chaos_greed.gbapal");
static const unsigned char sChaosGreedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chaos_greed.lz");

static const unsigned char sBookOfMoonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/book_of_moon.huff");
static const unsigned short sBookOfMoonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/book_of_moon.gbapal");
static const unsigned char sBookOfMoonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/book_of_moon.lz");

static const unsigned char sBurningAlgaeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/burning_algae.huff");
static const unsigned short sBurningAlgaeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/burning_algae.gbapal");
static const unsigned char sBurningAlgaeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/burning_algae.lz");

static const unsigned char sDarklordMarieBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/darklord_marie.huff");
static const unsigned short sDarklordMarieBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/darklord_marie.gbapal");
static const unsigned char sDarklordMarieMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/darklord_marie.lz");

static const unsigned char sFenrirBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fenrir.huff");
static const unsigned short sFenrirBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fenrir.gbapal");
static const unsigned char sFenrirMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fenrir.lz");

static const unsigned char sMagicalMerchantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magical_merchant.huff");
static const unsigned short sMagicalMerchantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magical_merchant.gbapal");
static const unsigned char sMagicalMerchantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magical_merchant.lz");

static const unsigned char sRaregoldArmorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/raregold_armor.huff");
static const unsigned short sRaregoldArmorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/raregold_armor.gbapal");
static const unsigned char sRaregoldArmorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/raregold_armor.lz");

static const unsigned char sSpiritReaperBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spirit_reaper.huff");
static const unsigned short sSpiritReaperBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spirit_reaper.gbapal");
static const unsigned char sSpiritReaperMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spirit_reaper.lz");

static const unsigned char sThunderCrashBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/thunder_crash.huff");
static const unsigned short sThunderCrashBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/thunder_crash.gbapal");
static const unsigned char sThunderCrashMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/thunder_crash.lz");

static const unsigned char sTorpedoFishBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/torpedo_fish.huff");
static const unsigned short sTorpedoFishBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/torpedo_fish.gbapal");
static const unsigned char sTorpedoFishMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/torpedo_fish.lz");

static const unsigned char sSevenToolsOfTheBanditBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/seven_tools_of_the_bandit.huff");
static const unsigned short sSevenToolsOfTheBanditBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/seven_tools_of_the_bandit.gbapal");
static const unsigned char sSevenToolsOfTheBanditMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/seven_tools_of_the_bandit.lz");

static const unsigned char sRivalryOfWarlordsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rivalry_of_warlords.huff");
static const unsigned short sRivalryOfWarlordsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rivalry_of_warlords.gbapal");
static const unsigned char sRivalryOfWarlordsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rivalry_of_warlords.lz");

static const unsigned char sRingOfDestructionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ring_of_destruction.huff");
static const unsigned short sRingOfDestructionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ring_of_destruction.gbapal");
static const unsigned char sRingOfDestructionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ring_of_destruction.lz");

static const unsigned char sSasukeSamurai2BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/sasuke_samurai_2.huff");
static const unsigned short sSasukeSamurai2BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/sasuke_samurai_2.gbapal");
static const unsigned char sSasukeSamurai2MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/sasuke_samurai_2.lz");

static const unsigned char sSasukeSamurai3BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/sasuke_samurai_3.huff");
static const unsigned short sSasukeSamurai3BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/sasuke_samurai_3.gbapal");
static const unsigned char sSasukeSamurai3MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/sasuke_samurai_3.lz");

static const unsigned char sServantOfCatabolismBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/servant_of_catabolism.huff");
static const unsigned short sServantOfCatabolismBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/servant_of_catabolism.gbapal");
static const unsigned char sServantOfCatabolismMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/servant_of_catabolism.lz");

static const unsigned char sManThroTroBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/man_thro_tro.huff");
static const unsigned short sManThroTroBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/man_thro_tro.gbapal");
static const unsigned char sManThroTroMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/man_thro_tro.lz");

static const unsigned char sLevelLimitAreaBBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/level_limit_area_b.huff");
static const unsigned short sLevelLimitAreaBBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/level_limit_area_b.gbapal");
static const unsigned char sLevelLimitAreaBMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/level_limit_area_b.lz");

static const unsigned char sSpiritRyuBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spirit_ryu.huff");
static const unsigned short sSpiritRyuBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spirit_ryu.gbapal");
static const unsigned char sSpiritRyuMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spirit_ryu.lz");

static const unsigned char sAmazonessTigerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_tiger.huff");
static const unsigned short sAmazonessTigerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_tiger.gbapal");
static const unsigned char sAmazonessTigerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_tiger.lz");

static const unsigned char sBlastHeldByATributeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/blast_held_by_a_tribute.huff");
static const unsigned short sBlastHeldByATributeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/blast_held_by_a_tribute.gbapal");
static const unsigned char sBlastHeldByATributeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/blast_held_by_a_tribute.lz");

static const unsigned char sDDWarriorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/d_d_warrior.huff");
static const unsigned short sDDWarriorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/d_d_warrior.gbapal");
static const unsigned char sDDWarriorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/d_d_warrior.lz");

static const unsigned char sConfiscationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/confiscation.huff");
static const unsigned short sConfiscationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/confiscation.gbapal");
static const unsigned char sConfiscationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/confiscation.lz");

static const unsigned char sBreakerTheMagicalWarriorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/breaker_the_magical_warrior.huff");
static const unsigned short sBreakerTheMagicalWarriorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/breaker_the_magical_warrior.gbapal");
static const unsigned char sBreakerTheMagicalWarriorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/breaker_the_magical_warrior.lz");

static const unsigned char sDesKangarooBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/des_kangaroo.huff");
static const unsigned short sDesKangarooBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/des_kangaroo.gbapal");
static const unsigned char sDesKangarooMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/des_kangaroo.lz");

static const unsigned char sDrillagoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/drillago.huff");
static const unsigned short sDrillagoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/drillago.gbapal");
static const unsigned char sDrillagoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/drillago.lz");

static const unsigned char sDarkSnakeSyndromeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_snake_syndrome.huff");
static const unsigned short sDarkSnakeSyndromeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_snake_syndrome.gbapal");
static const unsigned char sDarkSnakeSyndromeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_snake_syndrome.lz");

static const unsigned char sJarRobberBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/jar_robber.huff");
static const unsigned short sJarRobberBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/jar_robber.gbapal");
static const unsigned char sJarRobberMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/jar_robber.lz");

static const unsigned char sGravekeepersServantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_servant.huff");
static const unsigned short sGravekeepersServantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_servant.gbapal");
static const unsigned char sGravekeepersServantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_servant.lz");

static const unsigned char sDiceJarBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dice_jar.huff");
static const unsigned short sDiceJarBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dice_jar.gbapal");
static const unsigned char sDiceJarMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dice_jar.lz");

static const unsigned char sKnightsTitleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/knights_title.huff");
static const unsigned short sKnightsTitleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/knights_title.gbapal");
static const unsigned char sKnightsTitleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/knights_title.lz");

static const unsigned char sJowlsOfDarkDemiseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/jowls_of_dark_demise.huff");
static const unsigned short sJowlsOfDarkDemiseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/jowls_of_dark_demise.gbapal");
static const unsigned char sJowlsOfDarkDemiseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/jowls_of_dark_demise.lz");

static const unsigned char sKishidoSpiritBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/kishido_spirit.huff");
static const unsigned short sKishidoSpiritBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/kishido_spirit.gbapal");
static const unsigned char sKishidoSpiritMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/kishido_spirit.lz");

static const unsigned char sPossessedDarkSoulBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/possessed_dark_soul.huff");
static const unsigned short sPossessedDarkSoulBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/possessed_dark_soul.gbapal");
static const unsigned char sPossessedDarkSoulMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/possessed_dark_soul.lz");

static const unsigned char sRoyalKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/royal_knight.huff");
static const unsigned short sRoyalKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/royal_knight.gbapal");
static const unsigned char sRoyalKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/royal_knight.lz");

static const unsigned char sTheThingInTheCraterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_thing_in_the_crater.huff");
static const unsigned short sTheThingInTheCraterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_thing_in_the_crater.gbapal");
static const unsigned char sTheThingInTheCraterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_thing_in_the_crater.lz");

static const unsigned char sCreatureSwapBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/creature_swap.huff");
static const unsigned short sCreatureSwapBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/creature_swap.gbapal");
static const unsigned char sCreatureSwapMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/creature_swap.lz");

static const unsigned char sLesserFiendBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lesser_fiend.huff");
static const unsigned short sLesserFiendBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lesser_fiend.gbapal");
static const unsigned char sLesserFiendMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lesser_fiend.lz");

static const unsigned char sSpiritOfThePotOfGreedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spirit_of_the_pot_of_greed.huff");
static const unsigned short sSpiritOfThePotOfGreedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spirit_of_the_pot_of_greed.gbapal");
static const unsigned char sSpiritOfThePotOfGreedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spirit_of_the_pot_of_greed.lz");

static const unsigned char sZaborgTheThunderMonarchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/zaborg_the_thunder_monarch.huff");
static const unsigned short sZaborgTheThunderMonarchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/zaborg_the_thunder_monarch.gbapal");
static const unsigned char sZaborgTheThunderMonarchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/zaborg_the_thunder_monarch.lz");

static const unsigned char sBottomlessShiftingSandBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/bottomless_shifting_sand.huff");
static const unsigned short sBottomlessShiftingSandBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/bottomless_shifting_sand.gbapal");
static const unsigned char sBottomlessShiftingSandMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/bottomless_shifting_sand.lz");

static const unsigned char sFirePrincessBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fire_princess.huff");
static const unsigned short sFirePrincessBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fire_princess.gbapal");
static const unsigned char sFirePrincessMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fire_princess.lz");

static const unsigned char sInvaderOfTheThroneBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/invader_of_the_throne.huff");
static const unsigned short sInvaderOfTheThroneBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/invader_of_the_throne.gbapal");
static const unsigned char sInvaderOfTheThroneMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/invader_of_the_throne.lz");

static const unsigned char sTheFluteOfSummoningDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_flute_of_summoning_dragon.huff");
static const unsigned short sTheFluteOfSummoningDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_flute_of_summoning_dragon.gbapal");
static const unsigned char sTheFluteOfSummoningDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_flute_of_summoning_dragon.lz");

static const unsigned char sSpiritCallerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spirit_caller.huff");
static const unsigned short sSpiritCallerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spirit_caller.gbapal");
static const unsigned char sSpiritCallerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spirit_caller.lz");

static const unsigned char sVengefulBogSpiritBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vengeful_bog_spirit.huff");
static const unsigned short sVengefulBogSpiritBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vengeful_bog_spirit.gbapal");
static const unsigned char sVengefulBogSpiritMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vengeful_bog_spirit.lz");

static const unsigned char sWallOfRevealingLightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/wall_of_revealing_light.huff");
static const unsigned short sWallOfRevealingLightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/wall_of_revealing_light.gbapal");
static const unsigned char sWallOfRevealingLightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/wall_of_revealing_light.lz");

static const unsigned char sWorldSuppressionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/world_suppression.huff");
static const unsigned short sWorldSuppressionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/world_suppression.gbapal");
static const unsigned char sWorldSuppressionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/world_suppression.lz");

static const unsigned char sRyuKishinClownBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ryu_kishin_clown.huff");
static const unsigned short sRyuKishinClownBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ryu_kishin_clown.gbapal");
static const unsigned char sRyuKishinClownMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ryu_kishin_clown.lz");

static const unsigned char sDarkDustSpiritBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_dust_spirit.huff");
static const unsigned short sDarkDustSpiritBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_dust_spirit.gbapal");
static const unsigned char sDarkDustSpiritMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_dust_spirit.lz");

static const unsigned char sGhostKnightOfJackalBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ghost_knight_of_jackal.huff");
static const unsigned short sGhostKnightOfJackalBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ghost_knight_of_jackal.gbapal");
static const unsigned char sGhostKnightOfJackalMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ghost_knight_of_jackal.lz");

static const unsigned char sKaiserColosseumBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/kaiser_colosseum.huff");
static const unsigned short sKaiserColosseumBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/kaiser_colosseum.gbapal");
static const unsigned char sKaiserColosseumMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/kaiser_colosseum.lz");

static const unsigned char sNightmareWheelBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/nightmare_wheel.huff");
static const unsigned short sNightmareWheelBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/nightmare_wheel.gbapal");
static const unsigned char sNightmareWheelMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/nightmare_wheel.lz");

static const unsigned char sMirrorWallBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mirror_wall.huff");
static const unsigned short sMirrorWallBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mirror_wall.gbapal");
static const unsigned char sMirrorWallMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mirror_wall.lz");

static const unsigned char sMajuGarzettBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/maju_garzett.huff");
static const unsigned short sMajuGarzettBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/maju_garzett.gbapal");
static const unsigned char sMajuGarzettMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/maju_garzett.lz");

static const unsigned char sDustTornadoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dust_tornado.huff");
static const unsigned short sDustTornadoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dust_tornado.gbapal");
static const unsigned char sDustTornadoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dust_tornado.lz");

static const unsigned char sEctoplasmerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ectoplasmer.huff");
static const unsigned short sEctoplasmerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ectoplasmer.gbapal");
static const unsigned char sEctoplasmerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ectoplasmer.lz");

static const unsigned char sLeviaDragonDaedalusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/levia_dragon_daedalus.huff");
static const unsigned short sLeviaDragonDaedalusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/levia_dragon_daedalus.gbapal");
static const unsigned char sLeviaDragonDaedalusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/levia_dragon_daedalus.lz");

static const unsigned char sThebanNightmareBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/theban_nightmare.huff");
static const unsigned short sThebanNightmareBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/theban_nightmare.gbapal");
static const unsigned char sThebanNightmareMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/theban_nightmare.lz");

static const unsigned char sBigBangShotBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/big_bang_shot.huff");
static const unsigned short sBigBangShotBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/big_bang_shot.gbapal");
static const unsigned char sBigBangShotMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/big_bang_shot.lz");

static const unsigned char sPolymerizationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/polymerization.huff");
static const unsigned short sPolymerizationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/polymerization.gbapal");
static const unsigned char sPolymerizationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/polymerization.lz");

static const unsigned char sCyberDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_dragon.huff");
static const unsigned short sCyberDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_dragon.gbapal");
static const unsigned char sCyberDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_dragon.lz");

static const unsigned char sCyberTwinDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_twin_dragon.huff");
static const unsigned short sCyberTwinDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_twin_dragon.gbapal");
static const unsigned char sCyberTwinDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_twin_dragon.lz");

static const unsigned char sCyberEndDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_end_dragon.huff");
static const unsigned short sCyberEndDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_end_dragon.gbapal");
static const unsigned char sCyberEndDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_end_dragon.lz");

static const unsigned char sCaiusTheShadowMonarchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/caius_the_shadow_monarch.huff");
static const unsigned short sCaiusTheShadowMonarchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/caius_the_shadow_monarch.gbapal");
static const unsigned char sCaiusTheShadowMonarchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/caius_the_shadow_monarch.lz");

static const unsigned char sMobiusTheFrostMonarchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mobius_the_frost_monarch.huff");
static const unsigned short sMobiusTheFrostMonarchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mobius_the_frost_monarch.gbapal");
static const unsigned char sMobiusTheFrostMonarchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mobius_the_frost_monarch.lz");

static const unsigned char sProtoCyberDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/proto_cyber_dragon.huff");
static const unsigned short sProtoCyberDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/proto_cyber_dragon.gbapal");
static const unsigned char sProtoCyberDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/proto_cyber_dragon.lz");

static const unsigned char sAmazonessArcherBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_archer.huff");
static const unsigned short sAmazonessArcherBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_archer.gbapal");
static const unsigned char sAmazonessArcherMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_archer.lz");

static const unsigned char sElementalHeroAvianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_avian.huff");
static const unsigned short sElementalHeroAvianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_avian.gbapal");
static const unsigned char sElementalHeroAvianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_avian.lz");

static const unsigned char sElementalHeroBurstinatrixBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_burstinatrix.huff");
static const unsigned short sElementalHeroBurstinatrixBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_burstinatrix.gbapal");
static const unsigned char sElementalHeroBurstinatrixMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_burstinatrix.lz");

static const unsigned char sElementalHeroSparkmanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_sparkman.huff");
static const unsigned short sElementalHeroSparkmanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_sparkman.gbapal");
static const unsigned char sElementalHeroSparkmanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_sparkman.lz");

static const unsigned char sElementalHeroBubblemanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_bubbleman.huff");
static const unsigned short sElementalHeroBubblemanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_bubbleman.gbapal");
static const unsigned char sElementalHeroBubblemanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_bubbleman.lz");

static const unsigned char sElementalHeroWildheartBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_wildheart.huff");
static const unsigned short sElementalHeroWildheartBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_wildheart.gbapal");
static const unsigned char sElementalHeroWildheartMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_wildheart.lz");

static const unsigned char sElementalHeroBladedgeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_bladedge.huff");
static const unsigned short sElementalHeroBladedgeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_bladedge.gbapal");
static const unsigned char sElementalHeroBladedgeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_bladedge.lz");

static const unsigned char sElementalHeroClaymanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_clayman.huff");
static const unsigned short sElementalHeroClaymanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_clayman.gbapal");
static const unsigned char sElementalHeroClaymanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_clayman.lz");

static const unsigned char sElementalHeroMudballmanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_mudballman.huff");
static const unsigned short sElementalHeroMudballmanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_mudballman.gbapal");
static const unsigned char sElementalHeroMudballmanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_mudballman.lz");

static const unsigned char sHarpieLady1BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpie_lady_1.huff");
static const unsigned short sHarpieLady1BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpie_lady_1.gbapal");
static const unsigned char sHarpieLady1MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpie_lady_1.lz");

static const unsigned char sHarpieLady2BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpie_lady_2.huff");
static const unsigned short sHarpieLady2BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpie_lady_2.gbapal");
static const unsigned char sHarpieLady2MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpie_lady_2.lz");

static const unsigned char sHarpieLady3BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpie_lady_3.huff");
static const unsigned short sHarpieLady3BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpie_lady_3.gbapal");
static const unsigned char sHarpieLady3MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpie_lady_3.lz");

static const unsigned char sSpellEconomicsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spell_economics.huff");
static const unsigned short sSpellEconomicsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spell_economics.gbapal");
static const unsigned char sSpellEconomicsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spell_economics.lz");

static const unsigned char sTheSanctuaryInTheSkyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_sanctuary_in_the_sky.huff");
static const unsigned short sTheSanctuaryInTheSkyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_sanctuary_in_the_sky.gbapal");
static const unsigned char sTheSanctuaryInTheSkyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_sanctuary_in_the_sky.lz");

static const unsigned char sMirrorForceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mirror_force.huff");
static const unsigned short sMirrorForceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mirror_force.gbapal");
static const unsigned char sMirrorForceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mirror_force.lz");

static const unsigned char sLevelLimitAreaABigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/level_limit_area_a.huff");
static const unsigned short sLevelLimitAreaABigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/level_limit_area_a.gbapal");
static const unsigned char sLevelLimitAreaAMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/level_limit_area_a.lz");

static const unsigned char sBlueEyesChaosDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/blue_eyes_chaos_dragon.huff");
static const unsigned short sBlueEyesChaosDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/blue_eyes_chaos_dragon.gbapal");
static const unsigned char sBlueEyesChaosDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/blue_eyes_chaos_dragon.lz");

static const unsigned char sBlowbackDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/blowback_dragon.huff");
static const unsigned short sBlowbackDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/blowback_dragon.gbapal");
static const unsigned char sBlowbackDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/blowback_dragon.lz");

static const unsigned char sChaosCommandMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chaos_command_magician.huff");
static const unsigned short sChaosCommandMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chaos_command_magician.gbapal");
static const unsigned char sChaosCommandMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chaos_command_magician.lz");

static const unsigned char sBookOfLifeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/book_of_life.huff");
static const unsigned short sBookOfLifeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/book_of_life.gbapal");
static const unsigned char sBookOfLifeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/book_of_life.lz");

static const unsigned char sBookOfTaiyouBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/book_of_taiyou.huff");
static const unsigned short sBookOfTaiyouBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/book_of_taiyou.gbapal");
static const unsigned char sBookOfTaiyouMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/book_of_taiyou.lz");

static const unsigned char sDeFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/de_fusion.huff");
static const unsigned short sDeFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/de_fusion.gbapal");
static const unsigned char sDeFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/de_fusion.lz");

static const unsigned char sDiffusionWaveMotionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/diffusion_wave_motion.huff");
static const unsigned short sDiffusionWaveMotionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/diffusion_wave_motion.gbapal");
static const unsigned char sDiffusionWaveMotionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/diffusion_wave_motion.lz");

static const unsigned char sAutonomousActionUnitBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/autonomous_action_unit.huff");
static const unsigned short sAutonomousActionUnitBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/autonomous_action_unit.gbapal");
static const unsigned char sAutonomousActionUnitMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/autonomous_action_unit.lz");

static const unsigned char sElementalHeroRampartBlasterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_rampart_blaster.huff");
static const unsigned short sElementalHeroRampartBlasterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_rampart_blaster.gbapal");
static const unsigned char sElementalHeroRampartBlasterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_rampart_blaster.lz");

static const unsigned char sALegendaryOceanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/a_legendary_ocean.huff");
static const unsigned short sALegendaryOceanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/a_legendary_ocean.gbapal");
static const unsigned char sALegendaryOceanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/a_legendary_ocean.lz");

static const unsigned char sDarkMagicianOfChaosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magician_of_chaos.huff");
static const unsigned short sDarkMagicianOfChaosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magician_of_chaos.gbapal");
static const unsigned char sDarkMagicianOfChaosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magician_of_chaos.lz");

static const unsigned char sDedicationThroughLightAndDarknessBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dedication_through_light_and_darkness.huff");
static const unsigned short sDedicationThroughLightAndDarknessBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dedication_through_light_and_darkness.gbapal");
static const unsigned char sDedicationThroughLightAndDarknessMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dedication_through_light_and_darkness.lz");

static const unsigned char sElementalHeroSteamHealerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_steam_healer.huff");
static const unsigned short sElementalHeroSteamHealerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_steam_healer.gbapal");
static const unsigned char sElementalHeroSteamHealerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_steam_healer.lz");

static const unsigned char sElementalHeroPhoenixEnforcerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_phoenix_enforcer.huff");
static const unsigned short sElementalHeroPhoenixEnforcerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_phoenix_enforcer.gbapal");
static const unsigned char sElementalHeroPhoenixEnforcerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_phoenix_enforcer.lz");

static const unsigned char sElementalHeroShiningPhoenixEnforcerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_shining_phoenix_enforcer.huff");
static const unsigned short sElementalHeroShiningPhoenixEnforcerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_shining_phoenix_enforcer.gbapal");
static const unsigned char sElementalHeroShiningPhoenixEnforcerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_shining_phoenix_enforcer.lz");

static const unsigned char sElementalHeroFlameWingmanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_flame_wingman.huff");
static const unsigned short sElementalHeroFlameWingmanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_flame_wingman.gbapal");
static const unsigned char sElementalHeroFlameWingmanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_flame_wingman.lz");

static const unsigned char sElementalHeroShiningFlareWingmanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_shining_flare_wingman.huff");
static const unsigned short sElementalHeroShiningFlareWingmanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_shining_flare_wingman.gbapal");
static const unsigned char sElementalHeroShiningFlareWingmanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_shining_flare_wingman.lz");

static const unsigned char sElementalHeroTempestBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_tempest.huff");
static const unsigned short sElementalHeroTempestBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_tempest.gbapal");
static const unsigned char sElementalHeroTempestMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_tempest.lz");

static const unsigned char sElementalHeroWildedgeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_wildedge.huff");
static const unsigned short sElementalHeroWildedgeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_wildedge.gbapal");
static const unsigned char sElementalHeroWildedgeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_wildedge.lz");

static const unsigned char sElementalHeroThunderGiantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_thunder_giant.huff");
static const unsigned short sElementalHeroThunderGiantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_thunder_giant.gbapal");
static const unsigned char sElementalHeroThunderGiantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_thunder_giant.lz");

static const unsigned char sElementalHeroMarinerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_mariner.huff");
static const unsigned short sElementalHeroMarinerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_mariner.gbapal");
static const unsigned char sElementalHeroMarinerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_mariner.lz");

static const unsigned char sElementalHeroElectrumBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_electrum.huff");
static const unsigned short sElementalHeroElectrumBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_electrum.gbapal");
static const unsigned char sElementalHeroElectrumMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_electrum.lz");

static const unsigned char sElementalHeroNecroshadeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_necroshade.huff");
static const unsigned short sElementalHeroNecroshadeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_necroshade.gbapal");
static const unsigned char sElementalHeroNecroshadeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_necroshade.lz");

static const unsigned char sMiracleFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/miracle_fusion.huff");
static const unsigned short sMiracleFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/miracle_fusion.gbapal");
static const unsigned char sMiracleFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/miracle_fusion.lz");

static const unsigned char sTheAgentOfForceMarsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_agent_of_force_mars.huff");
static const unsigned short sTheAgentOfForceMarsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_agent_of_force_mars.gbapal");
static const unsigned char sTheAgentOfForceMarsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_agent_of_force_mars.lz");

static const unsigned char sChaosEmperorDragonEnvoyOfTheEndBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chaos_emperor_dragon_envoy_of_the_end.huff");
static const unsigned short sChaosEmperorDragonEnvoyOfTheEndBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chaos_emperor_dragon_envoy_of_the_end.gbapal");
static const unsigned char sChaosEmperorDragonEnvoyOfTheEndMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chaos_emperor_dragon_envoy_of_the_end.lz");

static const unsigned char sBlackLusterSoldierEnvoyOfTheBeginningBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/black_luster_soldier_envoy_of_the_beginning.huff");
static const unsigned short sBlackLusterSoldierEnvoyOfTheBeginningBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/black_luster_soldier_envoy_of_the_beginning.gbapal");
static const unsigned char sBlackLusterSoldierEnvoyOfTheBeginningMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/black_luster_soldier_envoy_of_the_beginning.lz");

static const unsigned char sElementalHeroNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_neos.huff");
static const unsigned short sElementalHeroNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_neos.gbapal");
static const unsigned char sElementalHeroNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_neos.lz");

static const unsigned char sElementalHeroWoodsmanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_woodsman.huff");
static const unsigned short sElementalHeroWoodsmanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_woodsman.gbapal");
static const unsigned char sElementalHeroWoodsmanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_woodsman.lz");

static const unsigned char sElementalHeroOceanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_ocean.huff");
static const unsigned short sElementalHeroOceanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_ocean.gbapal");
static const unsigned char sElementalHeroOceanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_ocean.lz");

static const unsigned char sElementalHeroHeatBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_heat.huff");
static const unsigned short sElementalHeroHeatBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_heat.gbapal");
static const unsigned char sElementalHeroHeatMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_heat.lz");

static const unsigned char sElementalHeroLadyHeatBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_lady_heat.huff");
static const unsigned short sElementalHeroLadyHeatBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_lady_heat.gbapal");
static const unsigned char sElementalHeroLadyHeatMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_lady_heat.lz");

static const unsigned char sElementalHeroNeosAliusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_neos_alius.huff");
static const unsigned short sElementalHeroNeosAliusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_neos_alius.gbapal");
static const unsigned char sElementalHeroNeosAliusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_neos_alius.lz");

static const unsigned char sElementalHeroGreatTornadoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_great_tornado.huff");
static const unsigned short sElementalHeroGreatTornadoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_great_tornado.gbapal");
static const unsigned char sElementalHeroGreatTornadoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_great_tornado.lz");

static const unsigned char sElementalHeroTerraFirmaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_terra_firma.huff");
static const unsigned short sElementalHeroTerraFirmaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_terra_firma.gbapal");
static const unsigned char sElementalHeroTerraFirmaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_terra_firma.lz");

static const unsigned char sElementalHeroKnospeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_knospe.huff");
static const unsigned short sElementalHeroKnospeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_knospe.gbapal");
static const unsigned char sElementalHeroKnospeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_knospe.lz");

static const unsigned char sElementalHeroPoisonRoseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_poison_rose.huff");
static const unsigned short sElementalHeroPoisonRoseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_poison_rose.gbapal");
static const unsigned char sElementalHeroPoisonRoseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_poison_rose.lz");

static const unsigned char sElementalHeroAbsoluteZeroBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_absolute_zero.huff");
static const unsigned short sElementalHeroAbsoluteZeroBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_absolute_zero.gbapal");
static const unsigned char sElementalHeroAbsoluteZeroMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_absolute_zero.lz");

static const unsigned char sElementalHeroWildWingmanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_wild_wingman.huff");
static const unsigned short sElementalHeroWildWingmanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_wild_wingman.gbapal");
static const unsigned char sElementalHeroWildWingmanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_wild_wingman.lz");

static const unsigned char sElementalHeroVolticBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_voltic.huff");
static const unsigned short sElementalHeroVolticBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_voltic.gbapal");
static const unsigned char sElementalHeroVolticMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_voltic.lz");

static const unsigned char sElementalHeroFlashBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_flash.huff");
static const unsigned short sElementalHeroFlashBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_flash.gbapal");
static const unsigned char sElementalHeroFlashMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_flash.lz");

static const unsigned char sElementalHeroGaiaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_gaia.huff");
static const unsigned short sElementalHeroGaiaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_gaia.gbapal");
static const unsigned char sElementalHeroGaiaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_gaia.lz");

static const unsigned char sElementalHeroEscuridaoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_escuridao.huff");
static const unsigned short sElementalHeroEscuridaoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_escuridao.gbapal");
static const unsigned char sElementalHeroEscuridaoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_escuridao.lz");

static const unsigned char sElementalHeroTheShiningBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_the_shining.huff");
static const unsigned short sElementalHeroTheShiningBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_the_shining.gbapal");
static const unsigned char sElementalHeroTheShiningMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_the_shining.lz");

static const unsigned char sElementalHeroInfernoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_inferno.huff");
static const unsigned short sElementalHeroInfernoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_inferno.gbapal");
static const unsigned char sElementalHeroInfernoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_inferno.lz");

static const unsigned char sElementalHeroNecroidShamanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_necroid_shaman.huff");
static const unsigned short sElementalHeroNecroidShamanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_necroid_shaman.gbapal");
static const unsigned char sElementalHeroNecroidShamanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_necroid_shaman.lz");

static const unsigned char sElementalHeroPlasmaViceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_plasma_vice.huff");
static const unsigned short sElementalHeroPlasmaViceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_plasma_vice.gbapal");
static const unsigned char sElementalHeroPlasmaViceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_plasma_vice.lz");

static const unsigned char sFusionRecoveryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fusion_recovery.huff");
static const unsigned short sFusionRecoveryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fusion_recovery.gbapal");
static const unsigned char sFusionRecoveryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fusion_recovery.lz");

static const unsigned char sSkyscraperBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/skyscraper.huff");
static const unsigned short sSkyscraperBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/skyscraper.gbapal");
static const unsigned char sSkyscraperMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/skyscraper.lz");

static const unsigned char sHHeatedHeartBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/h_heated_heart.huff");
static const unsigned short sHHeatedHeartBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/h_heated_heart.gbapal");
static const unsigned char sHHeatedHeartMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/h_heated_heart.lz");

static const unsigned char sEEmergencyCallBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/e_emergency_call.huff");
static const unsigned short sEEmergencyCallBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/e_emergency_call.gbapal");
static const unsigned char sEEmergencyCallMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/e_emergency_call.lz");

static const unsigned char sRRighteousJusticeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/r_righteous_justice.huff");
static const unsigned short sRRighteousJusticeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/r_righteous_justice.gbapal");
static const unsigned char sRRighteousJusticeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/r_righteous_justice.lz");

static const unsigned char sOOversoulBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/o_oversoul.huff");
static const unsigned short sOOversoulBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/o_oversoul.gbapal");
static const unsigned char sOOversoulMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/o_oversoul.lz");

static const unsigned char sFutureFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/future_fusion.huff");
static const unsigned short sFutureFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/future_fusion.gbapal");
static const unsigned char sFutureFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/future_fusion.lz");

static const unsigned char sElementalHeroCaptainGoldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_captain_gold.huff");
static const unsigned short sElementalHeroCaptainGoldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_captain_gold.gbapal");
static const unsigned char sElementalHeroCaptainGoldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_captain_gold.lz");

static const unsigned char sElementalHeroIceEdgeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_ice_edge.huff");
static const unsigned short sElementalHeroIceEdgeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_ice_edge.gbapal");
static const unsigned char sElementalHeroIceEdgeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_ice_edge.lz");

static const unsigned char sElementalHeroBlazemanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_blazeman.huff");
static const unsigned short sElementalHeroBlazemanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_blazeman.gbapal");
static const unsigned char sElementalHeroBlazemanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_blazeman.lz");

static const unsigned char sElementalHeroStratosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_stratos.huff");
static const unsigned short sElementalHeroStratosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_stratos.gbapal");
static const unsigned char sElementalHeroStratosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_stratos.lz");

static const unsigned char sChimeratechOverdragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chimeratech_overdragon.huff");
static const unsigned short sChimeratechOverdragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chimeratech_overdragon.gbapal");
static const unsigned char sChimeratechOverdragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chimeratech_overdragon.lz");

static const unsigned char sCyberneticFusionSupportBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cybernetic_fusion_support.huff");
static const unsigned short sCyberneticFusionSupportBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cybernetic_fusion_support.gbapal");
static const unsigned char sCyberneticFusionSupportMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cybernetic_fusion_support.lz");

static const unsigned char sOverloadFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/overload_fusion.huff");
static const unsigned short sOverloadFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/overload_fusion.gbapal");
static const unsigned char sOverloadFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/overload_fusion.lz");

static const unsigned char sPowerBondBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/power_bond.huff");
static const unsigned short sPowerBondBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/power_bond.gbapal");
static const unsigned char sPowerBondMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/power_bond.lz");

static const unsigned char sFusionSageBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fusion_sage.huff");
static const unsigned short sFusionSageBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fusion_sage.gbapal");
static const unsigned char sFusionSageMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fusion_sage.lz");

static const unsigned char sLyriluscIndependentNightingaleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lyrilusc_independent_nightingale.huff");
static const unsigned short sLyriluscIndependentNightingaleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lyrilusc_independent_nightingale.gbapal");
static const unsigned char sLyriluscIndependentNightingaleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lyrilusc_independent_nightingale.lz");

static const unsigned char sTheTyrantNeptuneBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_tyrant_neptune.huff");
static const unsigned short sTheTyrantNeptuneBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_tyrant_neptune.gbapal");
static const unsigned char sTheTyrantNeptuneMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_tyrant_neptune.lz");

static const unsigned char sTheSplendidVenusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_splendid_venus.huff");
static const unsigned short sTheSplendidVenusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_splendid_venus.gbapal");
static const unsigned char sTheSplendidVenusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_splendid_venus.lz");

static const unsigned char sTheBigSaturnBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_big_saturn.huff");
static const unsigned short sTheBigSaturnBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_big_saturn.gbapal");
static const unsigned char sTheBigSaturnMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_big_saturn.lz");

static const unsigned char sTheTripperMercuryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_tripper_mercury.huff");
static const unsigned short sTheTripperMercuryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_tripper_mercury.gbapal");
static const unsigned char sTheTripperMercuryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_tripper_mercury.lz");

static const unsigned char sTheGrandJupiterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_grand_jupiter.huff");
static const unsigned short sTheGrandJupiterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_grand_jupiter.gbapal");
static const unsigned char sTheGrandJupiterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_grand_jupiter.lz");

static const unsigned char sTheDespairUranusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_despair_uranus.huff");
static const unsigned short sTheDespairUranusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_despair_uranus.gbapal");
static const unsigned char sTheDespairUranusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_despair_uranus.lz");

static const unsigned char sTheBlazingMarsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_blazing_mars.huff");
static const unsigned short sTheBlazingMarsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_blazing_mars.gbapal");
static const unsigned char sTheBlazingMarsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_blazing_mars.lz");

static const unsigned char sTheSuppressionPlutoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_suppression_pluto.huff");
static const unsigned short sTheSuppressionPlutoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_suppression_pluto.gbapal");
static const unsigned char sTheSuppressionPlutoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_suppression_pluto.lz");

static const unsigned char sTheSupremacySunBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_supremacy_sun.huff");
static const unsigned short sTheSupremacySunBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_supremacy_sun.gbapal");
static const unsigned char sTheSupremacySunMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_supremacy_sun.lz");

static const unsigned char sMightyAngelVirchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mighty_angel_virch.huff");
static const unsigned short sMightyAngelVirchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mighty_angel_virch.gbapal");
static const unsigned char sMightyAngelVirchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mighty_angel_virch.lz");

static const unsigned char sTinyAngelBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tiny_angel.huff");
static const unsigned short sTinyAngelBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tiny_angel.gbapal");
static const unsigned char sTinyAngelMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tiny_angel.lz");

static const unsigned char sZerielBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/zeriel.huff");
static const unsigned short sZerielBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/zeriel.gbapal");
static const unsigned char sZerielMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/zeriel.lz");

static const unsigned char sShatielBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shatiel.huff");
static const unsigned short sShatielBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shatiel.gbapal");
static const unsigned char sShatielMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shatiel.lz");

static const unsigned char sSeraphimBlasterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/seraphim_blaster.huff");
static const unsigned short sSeraphimBlasterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/seraphim_blaster.gbapal");
static const unsigned char sSeraphimBlasterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/seraphim_blaster.lz");

static const unsigned char sIofielBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/iofiel.huff");
static const unsigned short sIofielBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/iofiel.gbapal");
static const unsigned char sIofielMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/iofiel.lz");

static const unsigned char sArchlordKristyaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/archlord_kristya.huff");
static const unsigned short sArchlordKristyaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/archlord_kristya.gbapal");
static const unsigned char sArchlordKristyaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/archlord_kristya.lz");

static const unsigned char sTethysGoddessOfLightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tethys_goddess_of_light.huff");
static const unsigned short sTethysGoddessOfLightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tethys_goddess_of_light.gbapal");
static const unsigned char sTethysGoddessOfLightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tethys_goddess_of_light.lz");

static const unsigned char sAthenaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/athena.huff");
static const unsigned short sAthenaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/athena.gbapal");
static const unsigned char sAthenaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/athena.lz");

static const unsigned char sValhallaHallOfTheFallenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/valhalla_hall_of_the_fallen.huff");
static const unsigned short sValhallaHallOfTheFallenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/valhalla_hall_of_the_fallen.gbapal");
static const unsigned char sValhallaHallOfTheFallenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/valhalla_hall_of_the_fallen.lz");

static const unsigned char sAngelsTearBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/angels_tear.huff");
static const unsigned short sAngelsTearBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/angels_tear.gbapal");
static const unsigned char sAngelsTearMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/angels_tear.lz");

static const unsigned char sDivineSanctuaryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/divine_sanctuary.huff");
static const unsigned short sDivineSanctuaryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/divine_sanctuary.gbapal");
static const unsigned char sDivineSanctuaryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/divine_sanctuary.lz");

static const unsigned char sCourtOfJusticeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/court_of_justice.huff");
static const unsigned short sCourtOfJusticeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/court_of_justice.gbapal");
static const unsigned char sCourtOfJusticeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/court_of_justice.lz");

static const unsigned char sHecatriceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hecatrice.huff");
static const unsigned short sHecatriceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hecatrice.gbapal");
static const unsigned char sHecatriceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hecatrice.lz");

static const unsigned char sPrematureBurialBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/premature_burial.huff");
static const unsigned short sPrematureBurialBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/premature_burial.gbapal");
static const unsigned char sPrematureBurialMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/premature_burial.lz");

static const unsigned char sYubelBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/yubel.huff");
static const unsigned short sYubelBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/yubel.gbapal");
static const unsigned char sYubelMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/yubel.lz");

static const unsigned char sYubelTerrorIncarnateBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/yubel_terror_incarnate.huff");
static const unsigned short sYubelTerrorIncarnateBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/yubel_terror_incarnate.gbapal");
static const unsigned char sYubelTerrorIncarnateMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/yubel_terror_incarnate.lz");

static const unsigned char sYubelTheUltimateNightmareBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/yubel_the_ultimate_nightmare.huff");
static const unsigned short sYubelTheUltimateNightmareBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/yubel_the_ultimate_nightmare.gbapal");
static const unsigned char sYubelTheUltimateNightmareMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/yubel_the_ultimate_nightmare.lz");

static const unsigned char sTheTrickyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_tricky.huff");
static const unsigned short sTheTrickyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_tricky.gbapal");
static const unsigned char sTheTrickyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_tricky.lz");

static const unsigned char sTheWickedDreadrootBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_wicked_dreadroot.huff");
static const unsigned short sTheWickedDreadrootBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_wicked_dreadroot.gbapal");
static const unsigned char sTheWickedDreadrootMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_wicked_dreadroot.lz");

static const unsigned char sTheWickedEraserBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_wicked_eraser.huff");
static const unsigned short sTheWickedEraserBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_wicked_eraser.gbapal");
static const unsigned char sTheWickedEraserMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_wicked_eraser.lz");

static const unsigned char sTheWickedAvatarBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_wicked_avatar.huff");
static const unsigned short sTheWickedAvatarBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_wicked_avatar.gbapal");
static const unsigned char sTheWickedAvatarMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_wicked_avatar.lz");

static const unsigned char sTributeDollBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tribute_doll.huff");
static const unsigned short sTributeDollBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tribute_doll.gbapal");
static const unsigned char sTributeDollMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tribute_doll.lz");

static const unsigned char sTradeInBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/trade_in.huff");
static const unsigned short sTradeInBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/trade_in.gbapal");
static const unsigned char sTradeInMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/trade_in.lz");

static const unsigned char sCyberBarrierDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_barrier_dragon.huff");
static const unsigned short sCyberBarrierDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_barrier_dragon.gbapal");
static const unsigned char sCyberBarrierDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_barrier_dragon.lz");

static const unsigned char sCyberLaserDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_laser_dragon.huff");
static const unsigned short sCyberLaserDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_laser_dragon.gbapal");
static const unsigned char sCyberLaserDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_laser_dragon.lz");

static const unsigned char sDarkEndDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_end_dragon.huff");
static const unsigned short sDarkEndDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_end_dragon.gbapal");
static const unsigned char sDarkEndDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_end_dragon.lz");

static const unsigned char sLightEndDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/light_end_dragon.huff");
static const unsigned short sLightEndDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/light_end_dragon.gbapal");
static const unsigned char sLightEndDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/light_end_dragon.lz");

static const unsigned char sDarkArmedDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_armed_dragon.huff");
static const unsigned short sDarkArmedDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_armed_dragon.gbapal");
static const unsigned char sDarkArmedDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_armed_dragon.lz");

static const unsigned char sAHeroEmergesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/a_hero_emerges.huff");
static const unsigned short sAHeroEmergesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/a_hero_emerges.gbapal");
static const unsigned char sAHeroEmergesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/a_hero_emerges.lz");

static const unsigned char sAHeroLivesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/a_hero_lives.huff");
static const unsigned short sAHeroLivesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/a_hero_lives.gbapal");
static const unsigned char sAHeroLivesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/a_hero_lives.lz");

static const unsigned char sAWingbeatOfGiantDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/a_wingbeat_of_giant_dragon.huff");
static const unsigned short sAWingbeatOfGiantDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/a_wingbeat_of_giant_dragon.gbapal");
static const unsigned char sAWingbeatOfGiantDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/a_wingbeat_of_giant_dragon.lz");

static const unsigned char sAllureOfDarknessBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/allure_of_darkness.huff");
static const unsigned short sAllureOfDarknessBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/allure_of_darkness.gbapal");
static const unsigned char sAllureOfDarknessMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/allure_of_darkness.lz");

static const unsigned char sAmuletDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amulet_dragon.huff");
static const unsigned short sAmuletDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amulet_dragon.gbapal");
static const unsigned char sAmuletDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amulet_dragon.lz");

static const unsigned char sAndroSphinxBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/andro_sphinx.huff");
static const unsigned short sAndroSphinxBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/andro_sphinx.gbapal");
static const unsigned char sAndroSphinxMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/andro_sphinx.lz");

static const unsigned char sAntiSpellFragranceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/anti_spell_fragrance.huff");
static const unsigned short sAntiSpellFragranceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/anti_spell_fragrance.gbapal");
static const unsigned char sAntiSpellFragranceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/anti_spell_fragrance.lz");

static const unsigned char sAppropriateBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/appropriate.huff");
static const unsigned short sAppropriateBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/appropriate.gbapal");
static const unsigned char sAppropriateMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/appropriate.lz");

static const unsigned char sApprenticeIllusionMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/apprentice_illusion_magician.huff");
static const unsigned short sApprenticeIllusionMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/apprentice_illusion_magician.gbapal");
static const unsigned char sApprenticeIllusionMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/apprentice_illusion_magician.lz");


static const unsigned char sAttackGuidanceArmorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/attack_guidance_armor.huff");
static const unsigned short sAttackGuidanceArmorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/attack_guidance_armor.gbapal");
static const unsigned char sAttackGuidanceArmorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/attack_guidance_armor.lz");

static const unsigned char sAttackReflectorUnitBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/attack_reflector_unit.huff");
static const unsigned short sAttackReflectorUnitBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/attack_reflector_unit.gbapal");
static const unsigned char sAttackReflectorUnitMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/attack_reflector_unit.lz");

static const unsigned char sBackupSquadBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/backup_squad.huff");
static const unsigned short sBackupSquadBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/backup_squad.gbapal");
static const unsigned char sBackupSquadMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/backup_squad.lz");

static const unsigned char sArmageddonKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/armageddon_knight.huff");
static const unsigned short sArmageddonKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/armageddon_knight.gbapal");
static const unsigned char sArmageddonKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/armageddon_knight.lz");

static const unsigned char sArmedDragonLv3BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/armed_dragon_lv3.huff");
static const unsigned short sArmedDragonLv3BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/armed_dragon_lv3.gbapal");
static const unsigned char sArmedDragonLv3MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/armed_dragon_lv3.lz");

static const unsigned char sArmedDragonLv5BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/armed_dragon_lv5.huff");
static const unsigned short sArmedDragonLv5BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/armed_dragon_lv5.gbapal");
static const unsigned char sArmedDragonLv5MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/armed_dragon_lv5.lz");

static const unsigned char sArmedDragonLv7BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/armed_dragon_lv7.huff");
static const unsigned short sArmedDragonLv7BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/armed_dragon_lv7.gbapal");
static const unsigned char sArmedDragonLv7MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/armed_dragon_lv7.lz");

static const unsigned char sArmedDragonLv10BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/armed_dragon_lv10.huff");
static const unsigned short sArmedDragonLv10BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/armed_dragon_lv10.gbapal");
static const unsigned char sArmedDragonLv10MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/armed_dragon_lv10.lz");

static const unsigned char sAttackAndReceiveBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/attack_and_receive.huff");
static const unsigned short sAttackAndReceiveBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/attack_and_receive.gbapal");
static const unsigned char sAttackAndReceiveMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/attack_and_receive.lz");

static const unsigned char sBackfireBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/backfire.huff");
static const unsigned short sBackfireBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/backfire.gbapal");
static const unsigned char sBackfireMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/backfire.lz");

static const unsigned char sHamonLordOfStrikingThunderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hamon_lord_of_striking_thunder.huff");
static const unsigned short sHamonLordOfStrikingThunderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hamon_lord_of_striking_thunder.gbapal");
static const unsigned char sHamonLordOfStrikingThunderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hamon_lord_of_striking_thunder.lz");

static const unsigned char sUriaLordOfSearingFlamesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/uria_lord_of_searing_flames.huff");
static const unsigned short sUriaLordOfSearingFlamesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/uria_lord_of_searing_flames.gbapal");
static const unsigned char sUriaLordOfSearingFlamesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/uria_lord_of_searing_flames.lz");

static const unsigned char sRavielLordOfPhantasmsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/raviel_lord_of_phantasms.huff");
static const unsigned short sRavielLordOfPhantasmsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/raviel_lord_of_phantasms.gbapal");
static const unsigned char sRavielLordOfPhantasmsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/raviel_lord_of_phantasms.lz");

static const unsigned char sBerserkerSoulBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/berserker_soul.huff");
static const unsigned short sBerserkerSoulBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/berserker_soul.gbapal");
static const unsigned char sBerserkerSoulMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/berserker_soul.lz");

static const unsigned char sBirdfaceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/birdface.huff");
static const unsigned short sBirdfaceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/birdface.gbapal");
static const unsigned char sBirdfaceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/birdface.lz");

static const unsigned char sBubbleBlasterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/bubble_blaster.huff");
static const unsigned short sBubbleBlasterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/bubble_blaster.gbapal");
static const unsigned char sBubbleBlasterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/bubble_blaster.lz");

static const unsigned char sBurdenOfTheMightyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/burden_of_the_mighty.huff");
static const unsigned short sBurdenOfTheMightyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/burden_of_the_mighty.gbapal");
static const unsigned char sBurdenOfTheMightyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/burden_of_the_mighty.lz");

static const unsigned char sCallOfTheMummyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/call_of_the_mummy.huff");
static const unsigned short sCallOfTheMummyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/call_of_the_mummy.gbapal");
static const unsigned char sCallOfTheMummyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/call_of_the_mummy.lz");

static const unsigned char sCannonballSpearShellfishBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cannonball_spear_shellfish.huff");
static const unsigned short sCannonballSpearShellfishBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cannonball_spear_shellfish.gbapal");
static const unsigned char sCannonballSpearShellfishMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cannonball_spear_shellfish.lz");

static const unsigned char sCelestialSwordEatosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/celestial_sword_eatos.huff");
static const unsigned short sCelestialSwordEatosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/celestial_sword_eatos.gbapal");
static const unsigned char sCelestialSwordEatosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/celestial_sword_eatos.lz");

static const unsigned char sChaosFormBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chaos_form.huff");
static const unsigned short sChaosFormBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chaos_form.gbapal");
static const unsigned char sChaosFormMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chaos_form.lz");

static const unsigned char sChickenGameBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chicken_game.huff");
static const unsigned short sChickenGameBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chicken_game.gbapal");
static const unsigned char sChickenGameMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chicken_game.lz");

static const unsigned char sChimeratechFortressDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chimeratech_fortress_dragon.huff");
static const unsigned short sChimeratechFortressDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chimeratech_fortress_dragon.gbapal");
static const unsigned char sChimeratechFortressDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chimeratech_fortress_dragon.lz");

static const unsigned char sChimeratechMegafleetDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chimeratech_megafleet_dragon.huff");
static const unsigned short sChimeratechMegafleetDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chimeratech_megafleet_dragon.gbapal");
static const unsigned char sChimeratechMegafleetDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chimeratech_megafleet_dragon.lz");

static const unsigned char sChimeratechRampageDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chimeratech_rampage_dragon.huff");
static const unsigned short sChimeratechRampageDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chimeratech_rampage_dragon.gbapal");
static const unsigned char sChimeratechRampageDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chimeratech_rampage_dragon.lz");

static const unsigned char sClockTowerPrisonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/clock_tower_prison.huff");
static const unsigned short sClockTowerPrisonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/clock_tower_prison.gbapal");
static const unsigned char sClockTowerPrisonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/clock_tower_prison.lz");

static const unsigned char sColdWaveBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cold_wave.huff");
static const unsigned short sColdWaveBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cold_wave.gbapal");
static const unsigned char sColdWaveMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cold_wave.lz");

static const unsigned char sContinuousDestructionPunchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/continuous_destruction_punch.huff");
static const unsigned short sContinuousDestructionPunchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/continuous_destruction_punch.gbapal");
static const unsigned char sContinuousDestructionPunchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/continuous_destruction_punch.lz");

static const unsigned char sCyberEltaninBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_eltanin.huff");
static const unsigned short sCyberEltaninBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_eltanin.gbapal");
static const unsigned char sCyberEltaninMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_eltanin.lz");

static const unsigned char sCyberKirinBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_kirin.huff");
static const unsigned short sCyberKirinBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_kirin.gbapal");
static const unsigned char sCyberKirinMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_kirin.lz");

static const unsigned char sCyberPhoenixBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_phoenix.huff");
static const unsigned short sCyberPhoenixBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_phoenix.gbapal");
static const unsigned char sCyberPhoenixMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_phoenix.lz");

static const unsigned char sCyberValleyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_valley.huff");
static const unsigned short sCyberValleyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_valley.gbapal");
static const unsigned char sCyberValleyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_valley.lz");

static const unsigned char sCyberneticZoneBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cybernetic_zone.huff");
static const unsigned short sCyberneticZoneBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cybernetic_zone.gbapal");
static const unsigned char sCyberneticZoneMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cybernetic_zone.lz");

static const unsigned char sDTacticsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/d_tactics.huff");
static const unsigned short sDTacticsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/d_tactics.gbapal");
static const unsigned char sDTacticsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/d_tactics.lz");

static const unsigned char sDTimeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/d_time.huff");
static const unsigned short sDTimeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/d_time.gbapal");
static const unsigned char sDTimeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/d_time.lz");

static const unsigned char sDamagePolarizerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/damage_polarizer.huff");
static const unsigned short sDamagePolarizerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/damage_polarizer.gbapal");
static const unsigned char sDamagePolarizerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/damage_polarizer.lz");

static const unsigned char sDBurstBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/d_burst.huff");
static const unsigned short sDBurstBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/d_burst.gbapal");
static const unsigned char sDBurstMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/d_burst.lz");

static const unsigned char sDForceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/d_force.huff");
static const unsigned short sDForceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/d_force.gbapal");
static const unsigned char sDForceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/d_force.lz");

static const unsigned char sDarkBladeTheDragonKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_blade_the_dragon_knight.huff");
static const unsigned short sDarkBladeTheDragonKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_blade_the_dragon_knight.gbapal");
static const unsigned char sDarkBladeTheDragonKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_blade_the_dragon_knight.lz");

static const unsigned char sDarkGrepherBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_grepher.huff");
static const unsigned short sDarkGrepherBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_grepher.gbapal");
static const unsigned char sDarkGrepherMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_grepher.lz");

static const unsigned char sDarkMagicianGirlTheDragonKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magician_girl_the_dragon_knight.huff");
static const unsigned short sDarkMagicianGirlTheDragonKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magician_girl_the_dragon_knight.gbapal");
static const unsigned char sDarkMagicianGirlTheDragonKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magician_girl_the_dragon_knight.lz");

static const unsigned char sDarklordNurseReficuleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/darklord_nurse_reficule.huff");
static const unsigned short sDarklordNurseReficuleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/darklord_nurse_reficule.gbapal");
static const unsigned char sDarklordNurseReficuleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/darklord_nurse_reficule.lz");

static const unsigned char sDarknessNeosphereBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/darkness_neosphere.huff");
static const unsigned short sDarknessNeosphereBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/darkness_neosphere.gbapal");
static const unsigned char sDarknessNeosphereMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/darkness_neosphere.lz");

static const unsigned char sDarkCityAtMidnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_city_at_midnight.huff");
static const unsigned short sDarkCityAtMidnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_city_at_midnight.gbapal");
static const unsigned char sDarkCityAtMidnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_city_at_midnight.lz");

static const unsigned char sDarkMagicianTheDragonKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magician_the_dragon_knight.huff");
static const unsigned short sDarkMagicianTheDragonKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magician_the_dragon_knight.gbapal");
static const unsigned char sDarkMagicianTheDragonKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magician_the_dragon_knight.lz");

static const unsigned char sDecoyDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/decoy_dragon.huff");
static const unsigned short sDecoyDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/decoy_dragon.gbapal");
static const unsigned char sDecoyDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/decoy_dragon.lz");

static const unsigned char sDesCounterblowBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/des_counterblow.huff");
static const unsigned short sDesCounterblowBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/des_counterblow.gbapal");
static const unsigned char sDesCounterblowMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/des_counterblow.lz");

static const unsigned char sDespairFromTheDarkBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/despair_from_the_dark.huff");
static const unsigned short sDespairFromTheDarkBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/despair_from_the_dark.gbapal");
static const unsigned char sDespairFromTheDarkMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/despair_from_the_dark.lz");

static const unsigned char sDestinyDrawBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_draw.huff");
static const unsigned short sDestinyDrawBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_draw.gbapal");
static const unsigned char sDestinyDrawMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_draw.lz");

static const unsigned char sDestinyEndDragoonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_end_dragoon.huff");
static const unsigned short sDestinyEndDragoonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_end_dragoon.gbapal");
static const unsigned char sDestinyEndDragoonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_end_dragoon.lz");

static const unsigned char sDestinyHeroCaptainTenaciousBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_captain_tenacious.huff");
static const unsigned short sDestinyHeroCaptainTenaciousBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_captain_tenacious.gbapal");
static const unsigned char sDestinyHeroCaptainTenaciousMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_captain_tenacious.lz");

static const unsigned char sDestinyHeroDasherBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_dasher.huff");
static const unsigned short sDestinyHeroDasherBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_dasher.gbapal");
static const unsigned char sDestinyHeroDasherMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_dasher.lz");

static const unsigned char sDestinyHeroDefenderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_defender.huff");
static const unsigned short sDestinyHeroDefenderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_defender.gbapal");
static const unsigned char sDestinyHeroDefenderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_defender.lz");

static const unsigned char sDestinyHeroDiamondDudeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_diamond_dude.huff");
static const unsigned short sDestinyHeroDiamondDudeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_diamond_dude.gbapal");
static const unsigned char sDestinyHeroDiamondDudeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_diamond_dude.lz");

static const unsigned char sDestinyHeroDiskCommanderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_disk_commander.huff");
static const unsigned short sDestinyHeroDiskCommanderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_disk_commander.gbapal");
static const unsigned char sDestinyHeroDiskCommanderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_disk_commander.lz");

static const unsigned char sDestinyHeroDogmaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_dogma.huff");
static const unsigned short sDestinyHeroDogmaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_dogma.gbapal");
static const unsigned char sDestinyHeroDogmaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_dogma.lz");

static const unsigned char sDestinyHeroDoomLordBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_doom_lord.huff");
static const unsigned short sDestinyHeroDoomLordBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_doom_lord.gbapal");
static const unsigned char sDestinyHeroDoomLordMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_doom_lord.lz");

static const unsigned char sDestinyHeroDoubleDudeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_double_dude.huff");
static const unsigned short sDestinyHeroDoubleDudeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_double_dude.gbapal");
static const unsigned char sDestinyHeroDoubleDudeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_double_dude.lz");

static const unsigned char sDestinyHeroDrawhandBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_drawhand.huff");
static const unsigned short sDestinyHeroDrawhandBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_drawhand.gbapal");
static const unsigned char sDestinyHeroDrawhandMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_drawhand.lz");

static const unsigned char sDestinyHeroDreadServantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_dread_servant.huff");
static const unsigned short sDestinyHeroDreadServantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_dread_servant.gbapal");
static const unsigned char sDestinyHeroDreadServantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_dread_servant.lz");

static const unsigned char sDestinyHeroDreadmasterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_dreadmaster.huff");
static const unsigned short sDestinyHeroDreadmasterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_dreadmaster.gbapal");
static const unsigned char sDestinyHeroDreadmasterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_dreadmaster.lz");

static const unsigned char sDestinyHeroDreamerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_dreamer.huff");
static const unsigned short sDestinyHeroDreamerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_dreamer.gbapal");
static const unsigned char sDestinyHeroDreamerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_dreamer.lz");

static const unsigned char sDestinyHeroDynatagBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_dynatag.huff");
static const unsigned short sDestinyHeroDynatagBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_dynatag.gbapal");
static const unsigned char sDestinyHeroDynatagMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_dynatag.lz");

static const unsigned char sDestinyHeroFearMongerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_fear_monger.huff");
static const unsigned short sDestinyHeroFearMongerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_fear_monger.gbapal");
static const unsigned char sDestinyHeroFearMongerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_fear_monger.lz");

static const unsigned char sDestinyHeroMaliciousBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_malicious.huff");
static const unsigned short sDestinyHeroMaliciousBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_malicious.gbapal");
static const unsigned char sDestinyHeroMaliciousMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_malicious.lz");

static const unsigned char sDestinyHeroPlasmaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/destiny_hero_plasma.huff");
static const unsigned short sDestinyHeroPlasmaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/destiny_hero_plasma.gbapal");
static const unsigned char sDestinyHeroPlasmaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/destiny_hero_plasma.lz");

static const unsigned char sDifferentDimensionCapsuleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/different_dimension_capsule.huff");
static const unsigned short sDifferentDimensionCapsuleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/different_dimension_capsule.gbapal");
static const unsigned char sDifferentDimensionCapsuleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/different_dimension_capsule.lz");

static const unsigned char sDimensionFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dimension_fusion.huff");
static const unsigned short sDimensionFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dimension_fusion.gbapal");
static const unsigned char sDimensionFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dimension_fusion.lz");

static const unsigned char sDivineSerpentGehBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/divine_serpent_geh.huff");
static const unsigned short sDivineSerpentGehBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/divine_serpent_geh.gbapal");
static const unsigned char sDivineSerpentGehMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/divine_serpent_geh.lz");

static const unsigned char sDonZaloogBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/don_zaloog.huff");
static const unsigned short sDonZaloogBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/don_zaloog.gbapal");
static const unsigned char sDonZaloogMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/don_zaloog.lz");

static const unsigned char sDoubleSpellBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/double_spell.huff");
static const unsigned short sDoubleSpellBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/double_spell.gbapal");
static const unsigned char sDoubleSpellMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/double_spell.lz");

static const unsigned char sDragonSRageBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dragon_s_rage.huff");
static const unsigned short sDragonSRageBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dragon_s_rage.gbapal");
static const unsigned char sDragonSRageMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dragon_s_rage.lz");

static const unsigned char sDoctorDBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/doctor_d.huff");
static const unsigned short sDoctorDBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/doctor_d.gbapal");
static const unsigned char sDoctorDMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/doctor_d.lz");

static const unsigned char sDoomVirusDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/doom_virus_dragon.huff");
static const unsigned short sDoomVirusDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/doom_virus_dragon.gbapal");
static const unsigned char sDoomVirusDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/doom_virus_dragon.lz");

static const unsigned char sDoppelgangerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/doppelganger.huff");
static const unsigned short sDoppelgangerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/doppelganger.gbapal");
static const unsigned char sDoppelgangerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/doppelganger.lz");

static const unsigned char sEmergencyProvisionsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/emergency_provisions.huff");
static const unsigned short sEmergencyProvisionsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/emergency_provisions.gbapal");
static const unsigned char sEmergencyProvisionsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/emergency_provisions.lz");


static const unsigned char sFatalAbacusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fatal_abacus.huff");
static const unsigned short sFatalAbacusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fatal_abacus.gbapal");
static const unsigned char sFatalAbacusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fatal_abacus.lz");

static const unsigned char sFelgrandDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/felgrand_dragon.huff");
static const unsigned short sFelgrandDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/felgrand_dragon.gbapal");
static const unsigned char sFelgrandDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/felgrand_dragon.lz");

static const unsigned char sFiresOfDoomsdayBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fires_of_doomsday.huff");
static const unsigned short sFiresOfDoomsdayBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fires_of_doomsday.gbapal");
static const unsigned char sFiresOfDoomsdayMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fires_of_doomsday.lz");

static const unsigned char sForcedRequisitionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/forced_requisition.huff");
static const unsigned short sForcedRequisitionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/forced_requisition.gbapal");
static const unsigned char sForcedRequisitionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/forced_requisition.lz");

static const unsigned char sDrainTimeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/drain_time.huff");
static const unsigned short sDrainTimeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/drain_time.gbapal");
static const unsigned char sDrainTimeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/drain_time.lz");

static const unsigned char sFieldsSanctuaryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fields_sanctuary.huff");
static const unsigned short sFieldsSanctuaryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fields_sanctuary.gbapal");
static const unsigned char sFieldsSanctuaryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fields_sanctuary.lz");

static const unsigned char sFusionGateBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fusion_gate.huff");
static const unsigned short sFusionGateBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fusion_gate.gbapal");
static const unsigned char sFusionGateMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fusion_gate.lz");

static const unsigned char sGiftCardBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gift_card.huff");
static const unsigned short sGiftCardBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gift_card.gbapal");
static const unsigned char sGiftCardMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gift_card.lz");

static const unsigned char sGoddessBowBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/goddess_bow.huff");
static const unsigned short sGoddessBowBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/goddess_bow.gbapal");
static const unsigned char sGoddessBowMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/goddess_bow.lz");

static const unsigned char sGorzTheEmissaryOfDarknessBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gorz_the_emissary_of_darkness.huff");
static const unsigned short sGorzTheEmissaryOfDarknessBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gorz_the_emissary_of_darkness.gbapal");
static const unsigned char sGorzTheEmissaryOfDarknessMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gorz_the_emissary_of_darkness.lz");

static const unsigned char sGranmargTheRockMonarchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/granmarg_the_rock_monarch.huff");
static const unsigned short sGranmargTheRockMonarchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/granmarg_the_rock_monarch.gbapal");
static const unsigned char sGranmargTheRockMonarchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/granmarg_the_rock_monarch.lz");

static const unsigned char sGreenGadgetBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/green_gadget.huff");
static const unsigned short sGreenGadgetBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/green_gadget.gbapal");
static const unsigned char sGreenGadgetMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/green_gadget.lz");

static const unsigned char sGroundCollapseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ground_collapse.huff");
static const unsigned short sGroundCollapseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ground_collapse.gbapal");
static const unsigned char sGroundCollapseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ground_collapse.lz");

static const unsigned char sHeroFlashBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hero_flash.huff");
static const unsigned short sHeroFlashBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hero_flash.gbapal");
static const unsigned char sHeroFlashMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hero_flash.lz");

static const unsigned char sInsectImitationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/insect_imitation.huff");
static const unsigned short sInsectImitationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/insect_imitation.gbapal");
static const unsigned char sInsectImitationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/insect_imitation.lz");

static const unsigned char sInstantFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/instant_fusion.huff");
static const unsigned short sInstantFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/instant_fusion.gbapal");
static const unsigned char sInstantFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/instant_fusion.lz");

static const unsigned char sGuardianEatosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/guardian_eatos.huff");
static const unsigned short sGuardianEatosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/guardian_eatos.gbapal");
static const unsigned char sGuardianEatosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/guardian_eatos.lz");

static const unsigned char sHeraldOfCreationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/herald_of_creation.huff");
static const unsigned short sHeraldOfCreationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/herald_of_creation.gbapal");
static const unsigned char sHeraldOfCreationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/herald_of_creation.lz");

static const unsigned char sHolactieTheCreatorOfLightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/holactie_the_creator_of_light.huff");
static const unsigned short sHolactieTheCreatorOfLightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/holactie_the_creator_of_light.gbapal");
static const unsigned char sHolactieTheCreatorOfLightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/holactie_the_creator_of_light.lz");

static const unsigned char sHorusTheBlackFlameDragonLv8BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/horus_the_black_flame_dragon_lv8.huff");
static const unsigned short sHorusTheBlackFlameDragonLv8BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/horus_the_black_flame_dragon_lv8.gbapal");
static const unsigned char sHorusTheBlackFlameDragonLv8MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/horus_the_black_flame_dragon_lv8.lz");

static const unsigned char sHorusTheBlackFlameDragonLv4BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/horus_the_black_flame_dragon_lv4.huff");
static const unsigned short sHorusTheBlackFlameDragonLv4BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/horus_the_black_flame_dragon_lv4.gbapal");
static const unsigned char sHorusTheBlackFlameDragonLv4MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/horus_the_black_flame_dragon_lv4.lz");

static const unsigned char sHorusTheBlackFlameDragonLv6BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/horus_the_black_flame_dragon_lv6.huff");
static const unsigned short sHorusTheBlackFlameDragonLv6BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/horus_the_black_flame_dragon_lv6.gbapal");
static const unsigned char sHorusTheBlackFlameDragonLv6MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/horus_the_black_flame_dragon_lv6.lz");

static const unsigned char sJowgenTheSpiritualistBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/jowgen_the_spiritualist.huff");
static const unsigned short sJowgenTheSpiritualistBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/jowgen_the_spiritualist.gbapal");
static const unsigned char sJowgenTheSpiritualistMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/jowgen_the_spiritualist.lz");

static const unsigned char sJudgmentDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/judgment_dragon.huff");
static const unsigned short sJudgmentDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/judgment_dragon.gbapal");
static const unsigned char sJudgmentDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/judgment_dragon.lz");

static const unsigned char sKingDragunBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/king_dragun.huff");
static const unsigned short sKingDragunBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/king_dragun.gbapal");
static const unsigned char sKingDragunMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/king_dragun.lz");

static const unsigned char sKingOfTheSwampBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/king_of_the_swamp.huff");
static const unsigned short sKingOfTheSwampBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/king_of_the_swamp.gbapal");
static const unsigned char sKingOfTheSwampMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/king_of_the_swamp.lz");

static const unsigned char sKurazTheLightMonarchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/kuraz_the_light_monarch.huff");
static const unsigned short sKurazTheLightMonarchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/kuraz_the_light_monarch.gbapal");
static const unsigned char sKurazTheLightMonarchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/kuraz_the_light_monarch.lz");

static const unsigned char sKuribanditBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/kuribandit.huff");
static const unsigned short sKuribanditBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/kuribandit.gbapal");
static const unsigned char sKuribanditMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/kuribandit.lz");

static const unsigned char sLastTurnBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/last_turn.huff");
static const unsigned short sLastTurnBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/last_turn.gbapal");
static const unsigned char sLastTurnMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/last_turn.lz");

static const unsigned char sLegendaryFlameLordBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/legendary_flame_lord.huff");
static const unsigned short sLegendaryFlameLordBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/legendary_flame_lord.gbapal");
static const unsigned char sLegendaryFlameLordMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/legendary_flame_lord.lz");

static const unsigned char sKingTigerWanghuBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/king_tiger_wanghu.huff");
static const unsigned short sKingTigerWanghuBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/king_tiger_wanghu.gbapal");
static const unsigned char sKingTigerWanghuMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/king_tiger_wanghu.lz");

static const unsigned char sLekungaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lekunga.huff");
static const unsigned short sLekungaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lekunga.gbapal");
static const unsigned char sLekungaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lekunga.lz");

static const unsigned char sLightAndDarknessDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/light_and_darkness_dragon.huff");
static const unsigned short sLightAndDarknessDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/light_and_darkness_dragon.gbapal");
static const unsigned char sLightAndDarknessDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/light_and_darkness_dragon.lz");

static const unsigned char sMaAtBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ma_at.huff");
static const unsigned short sMaAtBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ma_at.gbapal");
static const unsigned char sMaAtMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ma_at.lz");

static const unsigned char sMagicalDimensionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magical_dimension.huff");
static const unsigned short sMagicalDimensionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magical_dimension.gbapal");
static const unsigned char sMagicalDimensionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magical_dimension.lz");

static const unsigned char sMagicalHatsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magical_hats.huff");
static const unsigned short sMagicalHatsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magical_hats.gbapal");
static const unsigned char sMagicalHatsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magical_hats.lz");

static const unsigned char sMagicalPlantMandragolaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magical_plant_mandragola.huff");
static const unsigned short sMagicalPlantMandragolaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magical_plant_mandragola.gbapal");
static const unsigned char sMagicalPlantMandragolaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magical_plant_mandragola.lz");

static const unsigned char sMagicalScientistBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magical_scientist.huff");
static const unsigned short sMagicalScientistBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magical_scientist.gbapal");
static const unsigned char sMagicalScientistMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magical_scientist.lz");

static const unsigned char sMagicalStoneExcavationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magical_stone_excavation.huff");
static const unsigned short sMagicalStoneExcavationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magical_stone_excavation.gbapal");
static const unsigned char sMagicalStoneExcavationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magical_stone_excavation.lz");

static const unsigned char sMajesticMechGoryuBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/majestic_mech_goryu.huff");
static const unsigned short sMajesticMechGoryuBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/majestic_mech_goryu.gbapal");
static const unsigned char sMajesticMechGoryuMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/majestic_mech_goryu.lz");

static const unsigned char sManjuOfTheTenThousandHandsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/manju_of_the_ten_thousand_hands.huff");
static const unsigned short sManjuOfTheTenThousandHandsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/manju_of_the_ten_thousand_hands.gbapal");
static const unsigned char sManjuOfTheTenThousandHandsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/manju_of_the_ten_thousand_hands.lz");

static const unsigned char sMarshmallonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/marshmallon.huff");
static const unsigned short sMarshmallonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/marshmallon.gbapal");
static const unsigned char sMarshmallonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/marshmallon.lz");

static const unsigned char sMaskOfDispelBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mask_of_dispel.huff");
static const unsigned short sMaskOfDispelBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mask_of_dispel.gbapal");
static const unsigned char sMaskOfDispelMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mask_of_dispel.lz");

static const unsigned char sMaskOfTheAccursedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mask_of_the_accursed.huff");
static const unsigned short sMaskOfTheAccursedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mask_of_the_accursed.gbapal");
static const unsigned char sMaskOfTheAccursedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mask_of_the_accursed.lz");

static const unsigned char sMausoleumOfTheEmperorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mausoleum_of_the_emperor.huff");
static const unsigned short sMausoleumOfTheEmperorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mausoleum_of_the_emperor.gbapal");
static const unsigned char sMausoleumOfTheEmperorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mausoleum_of_the_emperor.lz");

static const unsigned char sMazeraDevilleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mazera_deville.huff");
static const unsigned short sMazeraDevilleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mazera_deville.gbapal");
static const unsigned char sMazeraDevilleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mazera_deville.lz");

static const unsigned char sMetamorphosisBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/metamorphosis.huff");
static const unsigned short sMetamorphosisBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/metamorphosis.gbapal");
static const unsigned char sMetamorphosisMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/metamorphosis.lz");

static const unsigned char sMeteorainBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/meteorain.huff");
static const unsigned short sMeteorainBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/meteorain.gbapal");
static const unsigned char sMeteorainMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/meteorain.lz");

static const unsigned char sMirageOfNightmareBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mirage_of_nightmare.huff");
static const unsigned short sMirageOfNightmareBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mirage_of_nightmare.gbapal");
static const unsigned char sMirageOfNightmareMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mirage_of_nightmare.lz");

static const unsigned char sMoltenZombieBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/molten_zombie.huff");
static const unsigned short sMoltenZombieBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/molten_zombie.gbapal");
static const unsigned char sMoltenZombieMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/molten_zombie.lz");

static const unsigned char sMonsterGateBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/monster_gate.huff");
static const unsigned short sMonsterGateBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/monster_gate.gbapal");
static const unsigned char sMonsterGateMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/monster_gate.lz");

static const unsigned char sMonsterRecoveryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/monster_recovery.huff");
static const unsigned short sMonsterRecoveryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/monster_recovery.gbapal");
static const unsigned char sMonsterRecoveryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/monster_recovery.lz");

static const unsigned char sMoraleBoostBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morale_boost.huff");
static const unsigned short sMoraleBoostBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morale_boost.gbapal");
static const unsigned char sMoraleBoostMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morale_boost.lz");

static const unsigned char sMucusYolkBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mucus_yolk.huff");
static const unsigned short sMucusYolkBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mucus_yolk.gbapal");
static const unsigned char sMucusYolkMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mucus_yolk.lz");

static const unsigned char sMystikWokBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mystik_wok.huff");
static const unsigned short sMystikWokBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mystik_wok.gbapal");
static const unsigned char sMystikWokMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mystik_wok.lz");

static const unsigned char sNecrovalleyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/necrovalley.huff");
static const unsigned short sNecrovalleyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/necrovalley.gbapal");
static const unsigned char sNecrovalleyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/necrovalley.lz");

static const unsigned char sNeedleWallBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/needle_wall.huff");
static const unsigned short sNeedleWallBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/needle_wall.gbapal");
static const unsigned char sNeedleWallMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/needle_wall.lz");

static const unsigned char sNeosWisemanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neos_wiseman.huff");
static const unsigned short sNeosWisemanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neos_wiseman.gbapal");
static const unsigned char sNeosWisemanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neos_wiseman.lz");

static const unsigned char sNuminousHealerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/numinous_healer.huff");
static const unsigned short sNuminousHealerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/numinous_healer.gbapal");
static const unsigned char sNuminousHealerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/numinous_healer.lz");

static const unsigned char sOjamaKingBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ojama_king.huff");
static const unsigned short sOjamaKingBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ojama_king.gbapal");
static const unsigned char sOjamaKingMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ojama_king.lz");

static const unsigned char sOverDestinyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/over_destiny.huff");
static const unsigned short sOverDestinyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/over_destiny.gbapal");
static const unsigned char sOverDestinyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/over_destiny.lz");

static const unsigned char sPainfulChoiceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/painful_choice.huff");
static const unsigned short sPainfulChoiceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/painful_choice.gbapal");
static const unsigned char sPainfulChoiceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/painful_choice.lz");

static const unsigned char sPandemoniumBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/pandemonium.huff");
static const unsigned short sPandemoniumBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/pandemonium.gbapal");
static const unsigned char sPandemoniumMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/pandemonium.lz");

static const unsigned char sParallelWorldFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/parallel_world_fusion.huff");
static const unsigned short sParallelWorldFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/parallel_world_fusion.gbapal");
static const unsigned char sParallelWorldFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/parallel_world_fusion.lz");

static const unsigned char sPhotonGeneratorUnitBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/photon_generator_unit.huff");
static const unsigned short sPhotonGeneratorUnitBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/photon_generator_unit.gbapal");
static const unsigned char sPhotonGeneratorUnitMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/photon_generator_unit.lz");

static const unsigned char sPoisonOfTheOldManBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/poison_of_the_old_man.huff");
static const unsigned short sPoisonOfTheOldManBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/poison_of_the_old_man.gbapal");
static const unsigned char sPoisonOfTheOldManMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/poison_of_the_old_man.lz");

static const unsigned char sProtectorOfTheSanctuaryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/protector_of_the_sanctuary.huff");
static const unsigned short sProtectorOfTheSanctuaryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/protector_of_the_sanctuary.gbapal");
static const unsigned char sProtectorOfTheSanctuaryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/protector_of_the_sanctuary.lz");

static const unsigned char sQuintetMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/quintet_magician.huff");
static const unsigned short sQuintetMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/quintet_magician.gbapal");
static const unsigned char sQuintetMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/quintet_magician.lz");

static const unsigned char sRaigekiBreakBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/raigeki_break.huff");
static const unsigned short sRaigekiBreakBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/raigeki_break.gbapal");
static const unsigned char sRaigekiBreakMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/raigeki_break.lz");

static const unsigned char sProphecyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/prophecy.huff");
static const unsigned short sProphecyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/prophecy.gbapal");
static const unsigned char sProphecyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/prophecy.lz");

static const unsigned char sReaperScytheDreadscytheBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reaper_scythe_dreadscythe.huff");
static const unsigned short sReaperScytheDreadscytheBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reaper_scythe_dreadscythe.gbapal");
static const unsigned char sReaperScytheDreadscytheMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reaper_scythe_dreadscythe.lz");

static const unsigned char sRedEyesDarknessMetalDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/red_eyes_darkness_metal_dragon.huff");
static const unsigned short sRedEyesDarknessMetalDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/red_eyes_darkness_metal_dragon.gbapal");
static const unsigned char sRedEyesDarknessMetalDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/red_eyes_darkness_metal_dragon.lz");

static const unsigned char sRedEyesTransmigrationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/red_eyes_transmigration.huff");
static const unsigned short sRedEyesTransmigrationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/red_eyes_transmigration.gbapal");
static const unsigned char sRedEyesTransmigrationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/red_eyes_transmigration.lz");

static const unsigned char sRedGadgetBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/red_gadget.huff");
static const unsigned short sRedGadgetBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/red_gadget.gbapal");
static const unsigned char sRedGadgetMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/red_gadget.lz");

static const unsigned char sRelaySoulBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/relay_soul.huff");
static const unsigned short sRelaySoulBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/relay_soul.gbapal");
static const unsigned char sRelaySoulMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/relay_soul.lz");

static const unsigned char sReverseOfReverseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reverse_of_reverse.huff");
static const unsigned short sReverseOfReverseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reverse_of_reverse.gbapal");
static const unsigned char sReverseOfReverseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reverse_of_reverse.lz");

static const unsigned char sRocketHermosCannonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rocket_hermos_cannon.huff");
static const unsigned short sRocketHermosCannonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rocket_hermos_cannon.gbapal");
static const unsigned char sRocketHermosCannonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rocket_hermos_cannon.lz");

static const unsigned char sRopeOfLifeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rope_of_life.huff");
static const unsigned short sRopeOfLifeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rope_of_life.gbapal");
static const unsigned char sRopeOfLifeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rope_of_life.lz");

static const unsigned char sRoyalMagicalLibraryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/royal_magical_library.huff");
static const unsigned short sRoyalMagicalLibraryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/royal_magical_library.gbapal");
static const unsigned char sRoyalMagicalLibraryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/royal_magical_library.lz");

static const unsigned char sScapegoatBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/scapegoat.huff");
static const unsigned short sScapegoatBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/scapegoat.gbapal");
static const unsigned char sScapegoatMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/scapegoat.lz");

static const unsigned char sSecondCoinTossBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/second_coin_toss.huff");
static const unsigned short sSecondCoinTossBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/second_coin_toss.gbapal");
static const unsigned char sSecondCoinTossMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/second_coin_toss.lz");

static const unsigned char sSecretVillageOfTheSpellcastersBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/secret_village_of_the_spellcasters.huff");
static const unsigned short sSecretVillageOfTheSpellcastersBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/secret_village_of_the_spellcasters.gbapal");
static const unsigned char sSecretVillageOfTheSpellcastersMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/secret_village_of_the_spellcasters.lz");

static const unsigned char sShareThePainBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/share_the_pain.huff");
static const unsigned short sShareThePainBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/share_the_pain.gbapal");
static const unsigned char sShareThePainMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/share_the_pain.lz");

static const unsigned char sSixthSenseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/sixth_sense.huff");
static const unsigned short sSixthSenseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/sixth_sense.gbapal");
static const unsigned char sSixthSenseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/sixth_sense.lz");

static const unsigned char sSkilledDarkMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/skilled_dark_magician.huff");
static const unsigned short sSkilledDarkMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/skilled_dark_magician.gbapal");
static const unsigned char sSkilledDarkMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/skilled_dark_magician.lz");

static const unsigned char sSkilledWhiteMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/skilled_white_magician.huff");
static const unsigned short sSkilledWhiteMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/skilled_white_magician.gbapal");
static const unsigned char sSkilledWhiteMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/skilled_white_magician.lz");

static const unsigned char sSolemnJudgmentBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/solemn_judgment.huff");
static const unsigned short sSolemnJudgmentBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/solemn_judgment.gbapal");
static const unsigned char sSolemnJudgmentMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/solemn_judgment.lz");

static const unsigned char sSparkBlasterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spark_blaster.huff");
static const unsigned short sSparkBlasterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spark_blaster.gbapal");
static const unsigned char sSparkBlasterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spark_blaster.lz");

static const unsigned char sSkyscraper2HeroCityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/skyscraper_2_hero_city.huff");
static const unsigned short sSkyscraper2HeroCityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/skyscraper_2_hero_city.gbapal");
static const unsigned char sSkyscraper2HeroCityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/skyscraper_2_hero_city.lz");

static const unsigned char sSpellAbsorptionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spell_absorption.huff");
static const unsigned short sSpellAbsorptionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spell_absorption.gbapal");
static const unsigned char sSpellAbsorptionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spell_absorption.lz");

static const unsigned char sSphinxTeleiaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/sphinx_teleia.huff");
static const unsigned short sSphinxTeleiaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/sphinx_teleia.gbapal");
static const unsigned char sSphinxTeleiaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/sphinx_teleia.lz");

static const unsigned char sStatueOfTheWickedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/statue_of_the_wicked.huff");
static const unsigned short sStatueOfTheWickedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/statue_of_the_wicked.gbapal");
static const unsigned char sStatueOfTheWickedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/statue_of_the_wicked.lz");

static const unsigned char sStaunchDefenderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/staunch_defender.huff");
static const unsigned short sStaunchDefenderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/staunch_defender.gbapal");
static const unsigned char sStaunchDefenderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/staunch_defender.lz");

static const unsigned char sStrayLambsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/stray_lambs.huff");
static const unsigned short sStrayLambsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/stray_lambs.gbapal");
static const unsigned char sStrayLambsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/stray_lambs.lz");

static const unsigned char sStrongholdTheMovingFortressBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/stronghold_the_moving_fortress.huff");
static const unsigned short sStrongholdTheMovingFortressBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/stronghold_the_moving_fortress.gbapal");
static const unsigned char sStrongholdTheMovingFortressMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/stronghold_the_moving_fortress.lz");

static const unsigned char sSummonerMonkBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/summoner_monk.huff");
static const unsigned short sSummonerMonkBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/summoner_monk.gbapal");
static const unsigned char sSummonerMonkMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/summoner_monk.lz");

static const unsigned char sSummonerOfIllusionsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/summoner_of_illusions.huff");
static const unsigned short sSummonerOfIllusionsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/summoner_of_illusions.gbapal");
static const unsigned char sSummonerOfIllusionsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/summoner_of_illusions.lz");

static const unsigned char sSuperPolymerizationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/super_polymerization.huff");
static const unsigned short sSuperPolymerizationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/super_polymerization.gbapal");
static const unsigned char sSuperPolymerizationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/super_polymerization.lz");

static const unsigned char sTerraformingBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/terraforming.huff");
static const unsigned short sTerraformingBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/terraforming.gbapal");
static const unsigned char sTerraformingMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/terraforming.lz");

static const unsigned char sTheAForcesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_a_forces.huff");
static const unsigned short sTheAForcesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_a_forces.gbapal");
static const unsigned char sTheAForcesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_a_forces.lz");

static const unsigned char sTheAgentOfJudgmentSaturnBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_agent_of_judgment_saturn.huff");
static const unsigned short sTheAgentOfJudgmentSaturnBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_agent_of_judgment_saturn.gbapal");
static const unsigned char sTheAgentOfJudgmentSaturnMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_agent_of_judgment_saturn.lz");

static const unsigned char sTheAgentOfWisdomMercuryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_agent_of_wisdom_mercury.huff");
static const unsigned short sTheAgentOfWisdomMercuryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_agent_of_wisdom_mercury.gbapal");
static const unsigned char sTheAgentOfWisdomMercuryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_agent_of_wisdom_mercury.lz");

static const unsigned char sTheClawOfHermosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_claw_of_hermos.huff");
static const unsigned short sTheClawOfHermosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_claw_of_hermos.gbapal");
static const unsigned char sTheClawOfHermosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_claw_of_hermos.lz");

static const unsigned char sTheCreatorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_creator.huff");
static const unsigned short sTheCreatorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_creator.gbapal");
static const unsigned char sTheCreatorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_creator.lz");

static const unsigned char sTheCreatorIncarnateBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_creator_incarnate.huff");
static const unsigned short sTheCreatorIncarnateBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_creator_incarnate.gbapal");
static const unsigned char sTheCreatorIncarnateMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_creator_incarnate.lz");

static const unsigned char sTheEyeOfTimaeusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_eye_of_timaeus.huff");
static const unsigned short sTheEyeOfTimaeusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_eye_of_timaeus.gbapal");
static const unsigned char sTheEyeOfTimaeusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_eye_of_timaeus.lz");

static const unsigned char sTheFangOfCritiasBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_fang_of_critias.huff");
static const unsigned short sTheFangOfCritiasBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_fang_of_critias.gbapal");
static const unsigned char sTheFangOfCritiasMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_fang_of_critias.lz");

static const unsigned char sTheLawOfTheNormalBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_law_of_the_normal.huff");
static const unsigned short sTheLawOfTheNormalBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_law_of_the_normal.gbapal");
static const unsigned char sTheLawOfTheNormalMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_law_of_the_normal.lz");

static const unsigned char sTheLegendaryExodiaIncarnateBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_legendary_exodia_incarnate.huff");
static const unsigned short sTheLegendaryExodiaIncarnateBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_legendary_exodia_incarnate.gbapal");
static const unsigned char sTheLegendaryExodiaIncarnateMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_legendary_exodia_incarnate.lz");

static const unsigned char sTheShallowGraveBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_shallow_grave.huff");
static const unsigned short sTheShallowGraveBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_shallow_grave.gbapal");
static const unsigned char sTheShallowGraveMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_shallow_grave.lz");

static const unsigned char sTheinenTheGreatSphinxBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/theinen_the_great_sphinx.huff");
static const unsigned short sTheinenTheGreatSphinxBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/theinen_the_great_sphinx.gbapal");
static const unsigned char sTheinenTheGreatSphinxMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/theinen_the_great_sphinx.lz");

static const unsigned char sThestalosTheFirestormMonarchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/thestalos_the_firestorm_monarch.huff");
static const unsigned short sThestalosTheFirestormMonarchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/thestalos_the_firestorm_monarch.gbapal");
static const unsigned char sThestalosTheFirestormMonarchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/thestalos_the_firestorm_monarch.lz");

static const unsigned char sTornadoWallBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tornado_wall.huff");
static const unsigned short sTornadoWallBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tornado_wall.gbapal");
static const unsigned char sTornadoWallMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tornado_wall.lz");

static const unsigned char sToonWorldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/toon_world.huff");
static const unsigned short sToonWorldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/toon_world.gbapal");
static const unsigned char sToonWorldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/toon_world.lz");

static const unsigned char sTornadoBirdBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tornado_bird.huff");
static const unsigned short sTornadoBirdBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tornado_bird.gbapal");
static const unsigned char sTornadoBirdMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tornado_bird.lz");

static const unsigned char sTrapDustshootBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/trap_dustshoot.huff");
static const unsigned short sTrapDustshootBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/trap_dustshoot.gbapal");
static const unsigned char sTrapDustshootMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/trap_dustshoot.lz");

static const unsigned char sUltimateConductorTyrannoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ultimate_conductor_tyranno.huff");
static const unsigned short sUltimateConductorTyrannoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ultimate_conductor_tyranno.gbapal");
static const unsigned char sUltimateConductorTyrannoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ultimate_conductor_tyranno.lz");

static const unsigned char sUltimateObedientFiendBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ultimate_obedient_fiend.huff");
static const unsigned short sUltimateObedientFiendBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ultimate_obedient_fiend.gbapal");
static const unsigned char sUltimateObedientFiendMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ultimate_obedient_fiend.lz");

static const unsigned char sVisionHeroAdorationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vision_hero_adoration.huff");
static const unsigned short sVisionHeroAdorationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vision_hero_adoration.gbapal");
static const unsigned char sVisionHeroAdorationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vision_hero_adoration.lz");

static const unsigned char sVisionHeroTrinityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vision_hero_trinity.huff");
static const unsigned short sVisionHeroTrinityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vision_hero_trinity.gbapal");
static const unsigned char sVisionHeroTrinityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vision_hero_trinity.lz");

static const unsigned char sVisionHeroVyonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vision_hero_vyon.huff");
static const unsigned short sVisionHeroVyonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vision_hero_vyon.gbapal");
static const unsigned char sVisionHeroVyonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vision_hero_vyon.lz");

static const unsigned char sWataponBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/watapon.huff");
static const unsigned short sWataponBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/watapon.gbapal");
static const unsigned char sWataponMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/watapon.lz");

static const unsigned char sWhiteDragonRitualBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/white_dragon_ritual.huff");
static const unsigned short sWhiteDragonRitualBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/white_dragon_ritual.gbapal");
static const unsigned char sWhiteDragonRitualMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/white_dragon_ritual.lz");

static const unsigned char sWildNaturesReleaseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/wild_natures_release.huff");
static const unsigned short sWildNaturesReleaseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/wild_natures_release.gbapal");
static const unsigned char sWildNaturesReleaseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/wild_natures_release.lz");

static const unsigned char sWoughtweilerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/woughtweiler.huff");
static const unsigned short sWoughtweilerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/woughtweiler.gbapal");
static const unsigned char sWoughtweilerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/woughtweiler.lz");

static const unsigned char sYellowGadgetBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/yellow_gadget.huff");
static const unsigned short sYellowGadgetBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/yellow_gadget.gbapal");
static const unsigned char sYellowGadgetMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/yellow_gadget.lz");

static const unsigned char sAlluringMirrorSplitBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/alluring_mirror_split.huff");
static const unsigned short sAlluringMirrorSplitBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/alluring_mirror_split.gbapal");
static const unsigned char sAlluringMirrorSplitMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/alluring_mirror_split.lz");

static const unsigned char sAmbushFangsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ambush_fangs.huff");
static const unsigned short sAmbushFangsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ambush_fangs.gbapal");
static const unsigned char sAmbushFangsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ambush_fangs.lz");

static const unsigned char sArcaniteMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcanite_magician.huff");
static const unsigned short sArcaniteMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcanite_magician.gbapal");
static const unsigned char sArcaniteMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcanite_magician.lz");

static const unsigned char sArmoryArmBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/armory_arm.huff");
static const unsigned short sArmoryArmBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/armory_arm.gbapal");
static const unsigned char sArmoryArmMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/armory_arm.lz");

static const unsigned char sAromaGardenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aroma_garden.huff");
static const unsigned short sAromaGardenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aroma_garden.gbapal");
static const unsigned char sAromaGardenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aroma_garden.lz");

static const unsigned char sAromaGardeningBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aroma_gardening.huff");
static const unsigned short sAromaGardeningBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aroma_gardening.gbapal");
static const unsigned char sAromaGardeningMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aroma_gardening.lz");

static const unsigned char sAromaJarBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aroma_jar.huff");
static const unsigned short sAromaJarBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aroma_jar.gbapal");
static const unsigned char sAromaJarMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aroma_jar.lz");

static const unsigned char sAromageBergamotBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aromage_bergamot.huff");
static const unsigned short sAromageBergamotBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aromage_bergamot.gbapal");
static const unsigned char sAromageBergamotMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aromage_bergamot.lz");

static const unsigned char sAromageCanangaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aromage_cananga.huff");
static const unsigned short sAromageCanangaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aromage_cananga.gbapal");
static const unsigned char sAromageCanangaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aromage_cananga.lz");

static const unsigned char sAromageJasmineBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aromage_jasmine.huff");
static const unsigned short sAromageJasmineBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aromage_jasmine.gbapal");
static const unsigned char sAromageJasmineMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aromage_jasmine.lz");

static const unsigned char sAromageMarjoramBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aromage_marjoram.huff");
static const unsigned short sAromageMarjoramBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aromage_marjoram.gbapal");
static const unsigned char sAromageMarjoramMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aromage_marjoram.lz");

static const unsigned char sAromageRosemaryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aromage_rosemary.huff");
static const unsigned short sAromageRosemaryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aromage_rosemary.gbapal");
static const unsigned char sAromageRosemaryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aromage_rosemary.lz");

static const unsigned char sAttackPheromonesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/attack_pheromones.huff");
static const unsigned short sAttackPheromonesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/attack_pheromones.gbapal");
static const unsigned char sAttackPheromonesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/attack_pheromones.lz");

static const unsigned char sAzureEyesSilverDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/azure_eyes_silver_dragon.huff");
static const unsigned short sAzureEyesSilverDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/azure_eyes_silver_dragon.gbapal");
static const unsigned char sAzureEyesSilverDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/azure_eyes_silver_dragon.lz");

static const unsigned char sBlackRoseDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/black_rose_dragon.huff");
static const unsigned short sBlackRoseDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/black_rose_dragon.gbapal");
static const unsigned char sBlackRoseDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/black_rose_dragon.lz");

static const unsigned char sBlessedWindsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/blessed_winds.huff");
static const unsigned short sBlessedWindsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/blessed_winds.gbapal");
static const unsigned char sBlessedWindsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/blessed_winds.lz");

static const unsigned char sBondBetweenTeacherAndStudentBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/bond_between_teacher_and_student.huff");
static const unsigned short sBondBetweenTeacherAndStudentBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/bond_between_teacher_and_student.gbapal");
static const unsigned char sBondBetweenTeacherAndStudentMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/bond_between_teacher_and_student.lz");

static const unsigned char sBrionacDragonOfTheIceBarrierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/brionac_dragon_of_the_ice_barrier.huff");
static const unsigned short sBrionacDragonOfTheIceBarrierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/brionac_dragon_of_the_ice_barrier.gbapal");
static const unsigned char sBrionacDragonOfTheIceBarrierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/brionac_dragon_of_the_ice_barrier.lz");

static const unsigned char sChainMaterialBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chain_material.huff");
static const unsigned short sChainMaterialBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chain_material.gbapal");
static const unsigned char sChainMaterialMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chain_material.lz");

static const unsigned char sColossalFighterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/colossal_fighter.huff");
static const unsigned short sColossalFighterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/colossal_fighter.gbapal");
static const unsigned char sColossalFighterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/colossal_fighter.lz");

static const unsigned char sCupOfAceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cup_of_ace.huff");
static const unsigned short sCupOfAceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cup_of_ace.gbapal");
static const unsigned char sCupOfAceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cup_of_ace.lz");

static const unsigned char sDamageReptileBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/damage_reptile.huff");
static const unsigned short sDamageReptileBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/damage_reptile.gbapal");
static const unsigned char sDamageReptileMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/damage_reptile.lz");

static const unsigned char sDarkCallingBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_calling.huff");
static const unsigned short sDarkCallingBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_calling.gbapal");
static const unsigned char sDarkCallingMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_calling.lz");

static const unsigned char sDarkContactBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_contact.huff");
static const unsigned short sDarkContactBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_contact.gbapal");
static const unsigned char sDarkContactMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_contact.lz");

static const unsigned char sDarkFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_fusion.huff");
static const unsigned short sDarkFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_fusion.gbapal");
static const unsigned char sDarkFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_fusion.lz");

static const unsigned char sDarkMagicAttackBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magic_attack.huff");
static const unsigned short sDarkMagicAttackBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magic_attack.gbapal");
static const unsigned char sDarkMagicAttackMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magic_attack.lz");

static const unsigned char sDarkMagicInheritanceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magic_inheritance.huff");
static const unsigned short sDarkMagicInheritanceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magic_inheritance.gbapal");
static const unsigned char sDarkMagicInheritanceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magic_inheritance.lz");

static const unsigned char sDarkMagicVeilBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magic_veil.huff");
static const unsigned short sDarkMagicVeilBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magic_veil.gbapal");
static const unsigned char sDarkMagicVeilMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magic_veil.lz");

static const unsigned char sDarkMagicalCircleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magical_circle.huff");
static const unsigned short sDarkMagicalCircleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magical_circle.gbapal");
static const unsigned char sDarkMagicalCircleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magical_circle.lz");

static const unsigned char sDarkMagicianGirlTheMagicianSApprenticeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magician_girl_the_magician_s_apprentice.huff");
static const unsigned short sDarkMagicianGirlTheMagicianSApprenticeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magician_girl_the_magician_s_apprentice.gbapal");
static const unsigned char sDarkMagicianGirlTheMagicianSApprenticeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magician_girl_the_magician_s_apprentice.lz");

static const unsigned char sDarkRenewalBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_renewal.huff");
static const unsigned short sDarkRenewalBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_renewal.gbapal");
static const unsigned char sDarkRenewalMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_renewal.lz");

static const unsigned char sDarkStrikeFighterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_strike_fighter.huff");
static const unsigned short sDarkStrikeFighterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_strike_fighter.gbapal");
static const unsigned char sDarkStrikeFighterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_strike_fighter.lz");

static const unsigned char sDriedWindsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dried_winds.huff");
static const unsigned short sDriedWindsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dried_winds.gbapal");
static const unsigned char sDriedWindsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dried_winds.lz");

static const unsigned char sDragonRavineBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dragon_ravine.huff");
static const unsigned short sDragonRavineBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dragon_ravine.gbapal");
static const unsigned char sDragonRavineMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dragon_ravine.lz");

static const unsigned char sDragonShrineBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dragon_shrine.huff");
static const unsigned short sDragonShrineBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dragon_shrine.gbapal");
static const unsigned char sDragonShrineMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dragon_shrine.lz");

static const unsigned char sDeepEyesWhiteDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/deep_eyes_white_dragon.huff");
static const unsigned short sDeepEyesWhiteDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/deep_eyes_white_dragon.gbapal");
static const unsigned char sDeepEyesWhiteDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/deep_eyes_white_dragon.lz");

static const unsigned char sDragonSpiritOfWhiteBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dragon_spirit_of_white.huff");
static const unsigned short sDragonSpiritOfWhiteBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dragon_spirit_of_white.gbapal");
static const unsigned char sDragonSpiritOfWhiteMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dragon_spirit_of_white.lz");

static const unsigned char sEbonIllusionMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ebon_illusion_magician.huff");
static const unsigned short sEbonIllusionMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ebon_illusion_magician.gbapal");
static const unsigned char sEbonIllusionMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ebon_illusion_magician.lz");

static const unsigned char sElShaddollAnoyatyllisBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/el_shaddoll_anoyatyllis.huff");
static const unsigned short sElShaddollAnoyatyllisBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/el_shaddoll_anoyatyllis.gbapal");
static const unsigned char sElShaddollAnoyatyllisMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/el_shaddoll_anoyatyllis.lz");

static const unsigned char sElShaddollConstructBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/el_shaddoll_construct.huff");
static const unsigned short sElShaddollConstructBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/el_shaddoll_construct.gbapal");
static const unsigned char sElShaddollConstructMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/el_shaddoll_construct.lz");

static const unsigned char sElShaddollFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/el_shaddoll_fusion.huff");
static const unsigned short sElShaddollFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/el_shaddoll_fusion.gbapal");
static const unsigned char sElShaddollFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/el_shaddoll_fusion.lz");

static const unsigned char sElShaddollGrystaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/el_shaddoll_grysta.huff");
static const unsigned short sElShaddollGrystaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/el_shaddoll_grysta.gbapal");
static const unsigned char sElShaddollGrystaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/el_shaddoll_grysta.lz");

static const unsigned char sElShaddollShekhinagaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/el_shaddoll_shekhinaga.huff");
static const unsigned short sElShaddollShekhinagaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/el_shaddoll_shekhinaga.gbapal");
static const unsigned char sElShaddollShekhinagaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/el_shaddoll_shekhinaga.lz");

static const unsigned char sElShaddollWendigoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/el_shaddoll_wendigo.huff");
static const unsigned short sElShaddollWendigoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/el_shaddoll_wendigo.gbapal");
static const unsigned char sElShaddollWendigoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/el_shaddoll_wendigo.lz");

static const unsigned char sElShaddollWindaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/el_shaddoll_winda.huff");
static const unsigned short sElShaddollWindaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/el_shaddoll_winda.gbapal");
static const unsigned char sElShaddollWindaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/el_shaddoll_winda.lz");

static const unsigned char sEternalSoulBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/eternal_soul.huff");
static const unsigned short sEternalSoulBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/eternal_soul.gbapal");
static const unsigned char sEternalSoulMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/eternal_soul.lz");

static const unsigned char sEvilDragonAnantaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_dragon_ananta.huff");
static const unsigned short sEvilDragonAnantaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_dragon_ananta.gbapal");
static const unsigned char sEvilDragonAnantaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_dragon_ananta.lz");

static const unsigned char sEvilHeroDarkGaiaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_dark_gaia.huff");
static const unsigned short sEvilHeroDarkGaiaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_dark_gaia.gbapal");
static const unsigned char sEvilHeroDarkGaiaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_dark_gaia.lz");

static const unsigned char sEvilHeroInfernalGainerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_infernal_gainer.huff");
static const unsigned short sEvilHeroInfernalGainerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_infernal_gainer.gbapal");
static const unsigned char sEvilHeroInfernalGainerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_infernal_gainer.lz");

static const unsigned char sEvilHeroInfernalProdigyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_infernal_prodigy.huff");
static const unsigned short sEvilHeroInfernalProdigyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_infernal_prodigy.gbapal");
static const unsigned char sEvilHeroInfernalProdigyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_infernal_prodigy.lz");

static const unsigned char sEvilHeroInfernalSniperBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_infernal_sniper.huff");
static const unsigned short sEvilHeroInfernalSniperBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_infernal_sniper.gbapal");
static const unsigned char sEvilHeroInfernalSniperMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_infernal_sniper.lz");

static const unsigned char sEvilHeroInfernoWingBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_inferno_wing.huff");
static const unsigned short sEvilHeroInfernoWingBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_inferno_wing.gbapal");
static const unsigned char sEvilHeroInfernoWingMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_inferno_wing.lz");

static const unsigned char sEvilHeroLightningGolemBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_lightning_golem.huff");
static const unsigned short sEvilHeroLightningGolemBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_lightning_golem.gbapal");
static const unsigned char sEvilHeroLightningGolemMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_lightning_golem.lz");

static const unsigned char sEvilHeroMaliciousEdgeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_malicious_edge.huff");
static const unsigned short sEvilHeroMaliciousEdgeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_malicious_edge.gbapal");
static const unsigned char sEvilHeroMaliciousEdgeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_malicious_edge.lz");

static const unsigned char sEvilHeroMaliciousFiendBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_malicious_fiend.huff");
static const unsigned short sEvilHeroMaliciousFiendBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_malicious_fiend.gbapal");
static const unsigned char sEvilHeroMaliciousFiendMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_malicious_fiend.lz");

static const unsigned char sEvilHeroWildCycloneBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evil_hero_wild_cyclone.huff");
static const unsigned short sEvilHeroWildCycloneBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evil_hero_wild_cyclone.gbapal");
static const unsigned char sEvilHeroWildCycloneMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evil_hero_wild_cyclone.lz");

static const unsigned char sGoyoGuardianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/goyo_guardian.huff");
static const unsigned short sGoyoGuardianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/goyo_guardian.gbapal");
static const unsigned char sGoyoGuardianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/goyo_guardian.lz");

static const unsigned char sGrinderGolemBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/grinder_golem.huff");
static const unsigned short sGrinderGolemBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/grinder_golem.gbapal");
static const unsigned char sGrinderGolemMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/grinder_golem.lz");

static const unsigned char sHarpieChannelerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpie_channeler.huff");
static const unsigned short sHarpieChannelerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpie_channeler.gbapal");
static const unsigned char sHarpieChannelerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpie_channeler.lz");

static const unsigned char sHarpieDancerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpie_dancer.huff");
static const unsigned short sHarpieDancerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpie_dancer.gbapal");
static const unsigned char sHarpieDancerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpie_dancer.lz");

static const unsigned char sHarpieHarpistBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpie_harpist.huff");
static const unsigned short sHarpieHarpistBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpie_harpist.gbapal");
static const unsigned char sHarpieHarpistMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpie_harpist.lz");

static const unsigned char sHarpieQueenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpie_queen.huff");
static const unsigned short sHarpieQueenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpie_queen.gbapal");
static const unsigned char sHarpieQueenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpie_queen.lz");

static const unsigned char sHarpiesHuntingGroundBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpies_hunting_ground.huff");
static const unsigned short sHarpiesHuntingGroundBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpies_hunting_ground.gbapal");
static const unsigned char sHarpiesHuntingGroundMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpies_hunting_ground.lz");

static const unsigned char sHarpiesPetPhantasmalDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/harpies_pet_phantasmal_dragon.huff");
static const unsigned short sHarpiesPetPhantasmalDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/harpies_pet_phantasmal_dragon.gbapal");
static const unsigned char sHarpiesPetPhantasmalDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/harpies_pet_phantasmal_dragon.lz");

static const unsigned char sHeraldOfPerfectionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/herald_of_perfection.huff");
static const unsigned short sHeraldOfPerfectionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/herald_of_perfection.gbapal");
static const unsigned char sHeraldOfPerfectionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/herald_of_perfection.lz");

static const unsigned char sHeraldOfUltimatenessBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/herald_of_ultimateness.huff");
static const unsigned short sHeraldOfUltimatenessBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/herald_of_ultimateness.gbapal");
static const unsigned char sHeraldOfUltimatenessMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/herald_of_ultimateness.lz");

static const unsigned char sHeroKidBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hero_kid.huff");
static const unsigned short sHeroKidBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hero_kid.gbapal");
static const unsigned char sHeroKidMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hero_kid.lz");

static const unsigned char sHumidWindsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/humid_winds.huff");
static const unsigned short sHumidWindsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/humid_winds.gbapal");
static const unsigned char sHumidWindsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/humid_winds.lz");

static const unsigned char sHystericPartyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hysteric_party.huff");
static const unsigned short sHystericPartyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hysteric_party.gbapal");
static const unsigned char sHystericPartyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hysteric_party.lz");

static const unsigned char sHystericSignBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hysteric_sign.huff");
static const unsigned short sHystericSignBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hysteric_sign.gbapal");
static const unsigned char sHystericSignMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hysteric_sign.lz");

static const unsigned char sIpiriaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ipiria.huff");
static const unsigned short sIpiriaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ipiria.gbapal");
static const unsigned char sIpiriaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ipiria.lz");

static const unsigned char sJunkWarriorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/junk_warrior.huff");
static const unsigned short sJunkWarriorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/junk_warrior.gbapal");
static const unsigned char sJunkWarriorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/junk_warrior.lz");

static const unsigned char sLightSerpentBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/light_serpent.huff");
static const unsigned short sLightSerpentBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/light_serpent.gbapal");
static const unsigned char sLightSerpentMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/light_serpent.lz");

static const unsigned char sLightningWarriorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lightning_warrior.huff");
static const unsigned short sLightningWarriorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lightning_warrior.gbapal");
static const unsigned char sLightningWarriorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lightning_warrior.lz");

static const unsigned char sLonefireBlossomBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lonefire_blossom.huff");
static const unsigned short sLonefireBlossomBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lonefire_blossom.gbapal");
static const unsigned char sLonefireBlossomMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lonefire_blossom.lz");

static const unsigned char sMagicianNavigationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magician_navigation.huff");
static const unsigned short sMagicianNavigationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magician_navigation.gbapal");
static const unsigned char sMagicianNavigationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magician_navigation.lz");

static const unsigned char sMagicianOfDarkIllusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magician_of_dark_illusion.huff");
static const unsigned short sMagicianOfDarkIllusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magician_of_dark_illusion.gbapal");
static const unsigned char sMagicianOfDarkIllusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magician_of_dark_illusion.lz");

static const unsigned char sMagiciansRobeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magicians_robe.huff");
static const unsigned short sMagiciansRobeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magicians_robe.gbapal");
static const unsigned char sMagiciansRobeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magicians_robe.lz");

static const unsigned char sMagiciansRodBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magicians_rod.huff");
static const unsigned short sMagiciansRodBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magicians_rod.gbapal");
static const unsigned char sMagiciansRodMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magicians_rod.lz");

static const unsigned char sMoltingEscapeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/molting_escape.huff");
static const unsigned short sMoltingEscapeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/molting_escape.gbapal");
static const unsigned char sMoltingEscapeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/molting_escape.lz");

static const unsigned char sMysticMineBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mystic_mine.huff");
static const unsigned short sMysticMineBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mystic_mine.gbapal");
static const unsigned char sMysticMineMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mystic_mine.lz");

static const unsigned char sNepheShaddollFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/nephe_shaddoll_fusion.huff");
static const unsigned short sNepheShaddollFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/nephe_shaddoll_fusion.gbapal");
static const unsigned char sNepheShaddollFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/nephe_shaddoll_fusion.lz");

static const unsigned char sNeutronBlastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neutron_blast.huff");
static const unsigned short sNeutronBlastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neutron_blast.gbapal");
static const unsigned char sNeutronBlastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neutron_blast.lz");

static const unsigned char sOfferingToTheSnakeDeityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/offering_to_the_snake_deity.huff");
static const unsigned short sOfferingToTheSnakeDeityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/offering_to_the_snake_deity.gbapal");
static const unsigned char sOfferingToTheSnakeDeityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/offering_to_the_snake_deity.lz");

static const unsigned char sOshaleonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/oshaleon.huff");
static const unsigned short sOshaleonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/oshaleon.gbapal");
static const unsigned char sOshaleonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/oshaleon.lz");

static const unsigned char sPowerToolDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/power_tool_dragon.huff");
static const unsigned short sPowerToolDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/power_tool_dragon.gbapal");
static const unsigned char sPowerToolDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/power_tool_dragon.lz");

static const unsigned char sRedDragonArchfiendBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/red_dragon_archfiend.huff");
static const unsigned short sRedDragonArchfiendBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/red_dragon_archfiend.gbapal");
static const unsigned char sRedDragonArchfiendMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/red_dragon_archfiend.lz");

static const unsigned char sRedRebootBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/red_reboot.huff");
static const unsigned short sRedRebootBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/red_reboot.gbapal");
static const unsigned char sRedRebootMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/red_reboot.lz");

static const unsigned char sReptilanneRageBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilanne_rage.huff");
static const unsigned short sReptilanneRageBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilanne_rage.gbapal");
static const unsigned char sReptilanneRageMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilanne_rage.lz");

static const unsigned char sReptilianneGardnaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_gardna.huff");
static const unsigned short sReptilianneGardnaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_gardna.gbapal");
static const unsigned char sReptilianneGardnaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_gardna.lz");

static const unsigned char sReptilianneGorgonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_gorgon.huff");
static const unsigned short sReptilianneGorgonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_gorgon.gbapal");
static const unsigned char sReptilianneGorgonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_gorgon.lz");

static const unsigned char sReptilianneHydraBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_hydra.huff");
static const unsigned short sReptilianneHydraBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_hydra.gbapal");
static const unsigned char sReptilianneHydraMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_hydra.lz");

static const unsigned char sReptilianneMedusaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_medusa.huff");
static const unsigned short sReptilianneMedusaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_medusa.gbapal");
static const unsigned char sReptilianneMedusaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_medusa.lz");

static const unsigned char sReptilianneNagaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_naga.huff");
static const unsigned short sReptilianneNagaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_naga.gbapal");
static const unsigned char sReptilianneNagaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_naga.lz");

static const unsigned char sReptiliannePoisonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_poison.huff");
static const unsigned short sReptiliannePoisonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_poison.gbapal");
static const unsigned char sReptiliannePoisonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_poison.lz");

static const unsigned char sReptilianneScyllaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_scylla.huff");
static const unsigned short sReptilianneScyllaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_scylla.gbapal");
static const unsigned char sReptilianneScyllaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_scylla.lz");

static const unsigned char sReptilianneServantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_servant.huff");
static const unsigned short sReptilianneServantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_servant.gbapal");
static const unsigned char sReptilianneServantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_servant.lz");

static const unsigned char sReptilianneSpawnBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_spawn.huff");
static const unsigned short sReptilianneSpawnBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_spawn.gbapal");
static const unsigned char sReptilianneSpawnMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_spawn.lz");

static const unsigned char sReptilianneVaskiiBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_vaskii.huff");
static const unsigned short sReptilianneVaskiiBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_vaskii.gbapal");
static const unsigned char sReptilianneVaskiiMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_vaskii.lz");

static const unsigned char sReptilianneViperBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reptilianne_viper.huff");
static const unsigned short sReptilianneViperBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reptilianne_viper.gbapal");
static const unsigned char sReptilianneViperMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reptilianne_viper.lz");

static const unsigned char sReturnOfTheDragonLordsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/return_of_the_dragon_lords.huff");
static const unsigned short sReturnOfTheDragonLordsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/return_of_the_dragon_lords.gbapal");
static const unsigned char sReturnOfTheDragonLordsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/return_of_the_dragon_lords.lz");

static const unsigned char sShaddollBeastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_beast.huff");
static const unsigned short sShaddollBeastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_beast.gbapal");
static const unsigned char sShaddollBeastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_beast.lz");

static const unsigned char sShaddollCoreBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_core.huff");
static const unsigned short sShaddollCoreBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_core.gbapal");
static const unsigned char sShaddollCoreMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_core.lz");

static const unsigned char sShaddollDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_dragon.huff");
static const unsigned short sShaddollDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_dragon.gbapal");
static const unsigned char sShaddollDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_dragon.lz");

static const unsigned char sShaddollFalcoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_falco.huff");
static const unsigned short sShaddollFalcoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_falco.gbapal");
static const unsigned char sShaddollFalcoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_falco.lz");

static const unsigned char sShaddollFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_fusion.huff");
static const unsigned short sShaddollFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_fusion.gbapal");
static const unsigned char sShaddollFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_fusion.lz");

static const unsigned char sShaddollHedgehogBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_hedgehog.huff");
static const unsigned short sShaddollHedgehogBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_hedgehog.gbapal");
static const unsigned char sShaddollHedgehogMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_hedgehog.lz");

static const unsigned char sShaddollHoundBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_hound.huff");
static const unsigned short sShaddollHoundBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_hound.gbapal");
static const unsigned char sShaddollHoundMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_hound.lz");

static const unsigned char sShaddollSchismBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_schism.huff");
static const unsigned short sShaddollSchismBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_schism.gbapal");
static const unsigned char sShaddollSchismMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_schism.lz");

static const unsigned char sShaddollSquamataBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shaddoll_squamata.huff");
static const unsigned short sShaddollSquamataBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shaddoll_squamata.gbapal");
static const unsigned char sShaddollSquamataMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shaddoll_squamata.lz");

static const unsigned char sSilversCryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/silvers_cry.huff");
static const unsigned short sSilversCryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/silvers_cry.gbapal");
static const unsigned char sSilversCryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/silvers_cry.lz");

static const unsigned char sSnakeRainBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/snake_rain.huff");
static const unsigned short sSnakeRainBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/snake_rain.gbapal");
static const unsigned char sSnakeRainMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/snake_rain.lz");

static const unsigned char sSnakeWhistleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/snake_whistle.huff");
static const unsigned short sSnakeWhistleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/snake_whistle.gbapal");
static const unsigned char sSnakeWhistleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/snake_whistle.lz");

static const unsigned char sStardustDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/stardust_dragon.huff");
static const unsigned short sStardustDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/stardust_dragon.gbapal");
static const unsigned char sStardustDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/stardust_dragon.lz");

static const unsigned char sSupremeKingsCastleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/supreme_kings_castle.huff");
static const unsigned short sSupremeKingsCastleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/supreme_kings_castle.gbapal");
static const unsigned char sSupremeKingsCastleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/supreme_kings_castle.lz");

static const unsigned char sThatGrassLooksGreenerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/that_grass_looks_greener.huff");
static const unsigned short sThatGrassLooksGreenerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/that_grass_looks_greener.gbapal");
static const unsigned char sThatGrassLooksGreenerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/that_grass_looks_greener.lz");

static const unsigned char sTheDarkMagiciansBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_dark_magicians.huff");
static const unsigned short sTheDarkMagiciansBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_dark_magicians.gbapal");
static const unsigned char sTheDarkMagiciansMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_dark_magicians.lz");

static const unsigned char sTheMelodyOfAwakeningDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_melody_of_awakening_dragon.huff");
static const unsigned short sTheMelodyOfAwakeningDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_melody_of_awakening_dragon.gbapal");
static const unsigned char sTheMelodyOfAwakeningDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_melody_of_awakening_dragon.lz");

static const unsigned char sTheWhiteStoneOfAncientsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_white_stone_of_ancients.huff");
static const unsigned short sTheWhiteStoneOfAncientsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_white_stone_of_ancients.gbapal");
static const unsigned char sTheWhiteStoneOfAncientsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_white_stone_of_ancients.lz");

static const unsigned char sTheWhiteStoneOfLegendBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_white_stone_of_legend.huff");
static const unsigned short sTheWhiteStoneOfLegendBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_white_stone_of_legend.gbapal");
static const unsigned char sTheWhiteStoneOfLegendMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_white_stone_of_legend.lz");

static const unsigned char sTohushaddollGrystaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tohushaddoll_grysta.huff");
static const unsigned short sTohushaddollGrystaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tohushaddoll_grysta.gbapal");
static const unsigned char sTohushaddollGrystaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tohushaddoll_grysta.lz");

static const unsigned char sTriangleEcstasySparkBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/triangle_ecstasy_spark.huff");
static const unsigned short sTriangleEcstasySparkBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/triangle_ecstasy_spark.gbapal");
static const unsigned char sTriangleEcstasySparkMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/triangle_ecstasy_spark.lz");

static const unsigned char sVennominagaTheDeityOfPoisonousSnakesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vennominaga_the_deity_of_poisonous_snakes.huff");
static const unsigned short sVennominagaTheDeityOfPoisonousSnakesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vennominaga_the_deity_of_poisonous_snakes.gbapal");
static const unsigned char sVennominagaTheDeityOfPoisonousSnakesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vennominaga_the_deity_of_poisonous_snakes.lz");

static const unsigned char sVennominonTheKingOfPoisonousSnakesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vennominon_the_king_of_poisonous_snakes.huff");
static const unsigned short sVennominonTheKingOfPoisonousSnakesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vennominon_the_king_of_poisonous_snakes.gbapal");
static const unsigned char sVennominonTheKingOfPoisonousSnakesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vennominon_the_king_of_poisonous_snakes.lz");

static const unsigned char sVenomBoaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/venom_boa.huff");
static const unsigned short sVenomBoaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/venom_boa.gbapal");
static const unsigned char sVenomBoaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/venom_boa.lz");

static const unsigned char sVenomBurnBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/venom_burn.huff");
static const unsigned short sVenomBurnBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/venom_burn.gbapal");
static const unsigned char sVenomBurnMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/venom_burn.lz");

static const unsigned char sVenomCobraBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/venom_cobra.huff");
static const unsigned short sVenomCobraBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/venom_cobra.gbapal");
static const unsigned char sVenomCobraMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/venom_cobra.lz");

static const unsigned char sVenomSerpentBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/venom_serpent.huff");
static const unsigned short sVenomSerpentBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/venom_serpent.gbapal");
static const unsigned char sVenomSerpentMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/venom_serpent.lz");

static const unsigned char sVenomShotBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/venom_shot.huff");
static const unsigned short sVenomShotBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/venom_shot.gbapal");
static const unsigned char sVenomShotMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/venom_shot.lz");

static const unsigned char sVenomSnakeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/venom_snake.huff");
static const unsigned short sVenomSnakeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/venom_snake.gbapal");
static const unsigned char sVenomSnakeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/venom_snake.lz");

static const unsigned char sVenomSwampBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/venom_swamp.huff");
static const unsigned short sVenomSwampBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/venom_swamp.gbapal");
static const unsigned char sVenomSwampMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/venom_swamp.lz");

static const unsigned char sVipersRebirthBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vipers_rebirth.huff");
static const unsigned short sVipersRebirthBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vipers_rebirth.gbapal");
static const unsigned char sVipersRebirthMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vipers_rebirth.lz");

static const unsigned char sYamorimoriBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/yamorimori.huff");
static const unsigned short sYamorimoriBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/yamorimori.gbapal");
static const unsigned char sYamorimoriMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/yamorimori.lz");

static const unsigned char sYowieBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/yowie.huff");
static const unsigned short sYowieBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/yowie.gbapal");
static const unsigned char sYowieMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/yowie.lz");

static const unsigned char sAceOfSwordBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ace_of_sword.huff");
static const unsigned short sAceOfSwordBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ace_of_sword.gbapal");
static const unsigned char sAceOfSwordMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ace_of_sword.lz");

static const unsigned char sAceOfWandBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ace_of_wand.huff");
static const unsigned short sAceOfWandBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ace_of_wand.gbapal");
static const unsigned char sAceOfWandMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ace_of_wand.lz");

static const unsigned char sArcanaCallBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_call.huff");
static const unsigned short sArcanaCallBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_call.gbapal");
static const unsigned char sArcanaCallMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_call.lz");

static const unsigned char sArcanaForce0TheFoolBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_0_the_fool.huff");
static const unsigned short sArcanaForce0TheFoolBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_0_the_fool.gbapal");
static const unsigned char sArcanaForce0TheFoolMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_0_the_fool.lz");

static const unsigned char sArcanaForceExTheDarkRulerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_ex_the_dark_ruler.huff");
static const unsigned short sArcanaForceExTheDarkRulerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_ex_the_dark_ruler.gbapal");
static const unsigned char sArcanaForceExTheDarkRulerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_ex_the_dark_ruler.lz");

static const unsigned char sArcanaForceExTheLightRulerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_ex_the_light_ruler.huff");
static const unsigned short sArcanaForceExTheLightRulerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_ex_the_light_ruler.gbapal");
static const unsigned char sArcanaForceExTheLightRulerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_ex_the_light_ruler.lz");

static const unsigned char sArcanaForceITheMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_i_the_magician.huff");
static const unsigned short sArcanaForceITheMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_i_the_magician.gbapal");
static const unsigned char sArcanaForceITheMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_i_the_magician.lz");

static const unsigned char sArcanaForceIiiTheEmpressBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_iii_the_empress.huff");
static const unsigned short sArcanaForceIiiTheEmpressBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_iii_the_empress.gbapal");
static const unsigned char sArcanaForceIiiTheEmpressMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_iii_the_empress.lz");

static const unsigned char sArcanaForceIvTheEmperorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_iv_the_emperor.huff");
static const unsigned short sArcanaForceIvTheEmperorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_iv_the_emperor.gbapal");
static const unsigned char sArcanaForceIvTheEmperorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_iv_the_emperor.lz");

static const unsigned char sArcanaForceViTheLoversBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_vi_the_lovers.huff");
static const unsigned short sArcanaForceViTheLoversBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_vi_the_lovers.gbapal");
static const unsigned char sArcanaForceViTheLoversMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_vi_the_lovers.lz");

static const unsigned char sArcanaForceViiTheChariotBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_vii_the_chariot.huff");
static const unsigned short sArcanaForceViiTheChariotBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_vii_the_chariot.gbapal");
static const unsigned char sArcanaForceViiTheChariotMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_vii_the_chariot.lz");

static const unsigned char sArcanaForceXivTemperanceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_xiv_temperance.huff");
static const unsigned short sArcanaForceXivTemperanceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_xiv_temperance.gbapal");
static const unsigned char sArcanaForceXivTemperanceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_xiv_temperance.lz");

static const unsigned char sArcanaForceXviiiTheMoonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_xviii_the_moon.huff");
static const unsigned short sArcanaForceXviiiTheMoonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_xviii_the_moon.gbapal");
static const unsigned char sArcanaForceXviiiTheMoonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_xviii_the_moon.lz");

static const unsigned char sArcanaForceXxiTheWorldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_force_xxi_the_world.huff");
static const unsigned short sArcanaForceXxiTheWorldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_force_xxi_the_world.gbapal");
static const unsigned char sArcanaForceXxiTheWorldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_force_xxi_the_world.lz");

static const unsigned char sAurkusLightswornDruidBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aurkus_lightsworn_druid.huff");
static const unsigned short sAurkusLightswornDruidBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aurkus_lightsworn_druid.gbapal");
static const unsigned char sAurkusLightswornDruidMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aurkus_lightsworn_druid.lz");

static const unsigned char sCelestiaLightswornAngelBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/celestia_lightsworn_angel.huff");
static const unsigned short sCelestiaLightswornAngelBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/celestia_lightsworn_angel.gbapal");
static const unsigned char sCelestiaLightswornAngelMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/celestia_lightsworn_angel.lz");

static const unsigned char sChargeOfTheLightBrigadeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/charge_of_the_light_brigade.huff");
static const unsigned short sChargeOfTheLightBrigadeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/charge_of_the_light_brigade.gbapal");
static const unsigned char sChargeOfTheLightBrigadeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/charge_of_the_light_brigade.lz");

static const unsigned char sChrysalisChickyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chrysalis_chicky.huff");
static const unsigned short sChrysalisChickyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chrysalis_chicky.gbapal");
static const unsigned char sChrysalisChickyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chrysalis_chicky.lz");

static const unsigned char sChrysalisDolphinBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chrysalis_dolphin.huff");
static const unsigned short sChrysalisDolphinBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chrysalis_dolphin.gbapal");
static const unsigned char sChrysalisDolphinMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chrysalis_dolphin.lz");

static const unsigned char sChrysalisMoleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chrysalis_mole.huff");
static const unsigned short sChrysalisMoleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chrysalis_mole.gbapal");
static const unsigned char sChrysalisMoleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chrysalis_mole.lz");

static const unsigned char sChrysalisPantailBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chrysalis_pantail.huff");
static const unsigned short sChrysalisPantailBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chrysalis_pantail.gbapal");
static const unsigned char sChrysalisPantailMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chrysalis_pantail.lz");

static const unsigned char sChrysalisPinnyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chrysalis_pinny.huff");
static const unsigned short sChrysalisPinnyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chrysalis_pinny.gbapal");
static const unsigned char sChrysalisPinnyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chrysalis_pinny.lz");

static const unsigned char sCocoonPartyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cocoon_party.huff");
static const unsigned short sCocoonPartyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cocoon_party.gbapal");
static const unsigned char sCocoonPartyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cocoon_party.lz");

static const unsigned char sCocoonRebirthBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cocoon_rebirth.huff");
static const unsigned short sCocoonRebirthBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cocoon_rebirth.gbapal");
static const unsigned char sCocoonRebirthMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cocoon_rebirth.lz");

static const unsigned char sColosseumCageOfTheGladiatorBeastsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/colosseum_cage_of_the_gladiator_beasts.huff");
static const unsigned short sColosseumCageOfTheGladiatorBeastsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/colosseum_cage_of_the_gladiator_beasts.gbapal");
static const unsigned char sColosseumCageOfTheGladiatorBeastsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/colosseum_cage_of_the_gladiator_beasts.lz");

static const unsigned char sContactBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/contact.huff");
static const unsigned short sContactBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/contact.gbapal");
static const unsigned char sContactMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/contact.lz");

static const unsigned char sConvertContactBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/convert_contact.huff");
static const unsigned short sConvertContactBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/convert_contact.gbapal");
static const unsigned char sConvertContactMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/convert_contact.lz");

static const unsigned char sCrossKeeperBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cross_keeper.huff");
static const unsigned short sCrossKeeperBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cross_keeper.gbapal");
static const unsigned char sCrossKeeperMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cross_keeper.lz");

static const unsigned char sEhrenLightswornMonkBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ehren_lightsworn_monk.huff");
static const unsigned short sEhrenLightswornMonkBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ehren_lightsworn_monk.gbapal");
static const unsigned char sEhrenLightswornMonkMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ehren_lightsworn_monk.lz");

static const unsigned char sElementalHeroAirNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_air_neos.huff");
static const unsigned short sElementalHeroAirNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_air_neos.gbapal");
static const unsigned char sElementalHeroAirNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_air_neos.lz");

static const unsigned char sElementalHeroAquaNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_aqua_neos.huff");
static const unsigned short sElementalHeroAquaNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_aqua_neos.gbapal");
static const unsigned char sElementalHeroAquaNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_aqua_neos.lz");

static const unsigned char sElementalHeroChaosNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_chaos_neos.huff");
static const unsigned short sElementalHeroChaosNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_chaos_neos.gbapal");
static const unsigned char sElementalHeroChaosNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_chaos_neos.lz");

static const unsigned char sElementalHeroDarkNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_dark_neos.huff");
static const unsigned short sElementalHeroDarkNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_dark_neos.gbapal");
static const unsigned char sElementalHeroDarkNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_dark_neos.lz");

static const unsigned char sElementalHeroFlareNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_flare_neos.huff");
static const unsigned short sElementalHeroFlareNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_flare_neos.gbapal");
static const unsigned char sElementalHeroFlareNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_flare_neos.lz");

static const unsigned char sElementalHeroGlowNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_glow_neos.huff");
static const unsigned short sElementalHeroGlowNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_glow_neos.gbapal");
static const unsigned char sElementalHeroGlowNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_glow_neos.lz");

static const unsigned char sElementalHeroGrandNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_grand_neos.huff");
static const unsigned short sElementalHeroGrandNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_grand_neos.gbapal");
static const unsigned char sElementalHeroGrandNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_grand_neos.lz");

static const unsigned char sElementalHeroMagmaNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_magma_neos.huff");
static const unsigned short sElementalHeroMagmaNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_magma_neos.gbapal");
static const unsigned char sElementalHeroMagmaNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_magma_neos.lz");

static const unsigned char sElementalHeroNebulaNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_nebula_neos.huff");
static const unsigned short sElementalHeroNebulaNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_nebula_neos.gbapal");
static const unsigned char sElementalHeroNebulaNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_nebula_neos.lz");

static const unsigned char sElementalHeroStormNeosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elemental_hero_storm_neos.huff");
static const unsigned short sElementalHeroStormNeosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elemental_hero_storm_neos.gbapal");
static const unsigned char sElementalHeroStormNeosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elemental_hero_storm_neos.lz");

static const unsigned char sFelisLightswornArcherBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/felis_lightsworn_archer.huff");
static const unsigned short sFelisLightswornArcherBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/felis_lightsworn_archer.gbapal");
static const unsigned char sFelisLightswornArcherMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/felis_lightsworn_archer.lz");

static const unsigned char sGaronithLightswornDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/garonith_lightsworn_dragon.huff");
static const unsigned short sGaronithLightswornDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/garonith_lightsworn_dragon.gbapal");
static const unsigned char sGaronithLightswornDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/garonith_lightsworn_dragon.lz");

static const unsigned char sGarothLightswornWarriorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/garoth_lightsworn_warrior.huff");
static const unsigned short sGarothLightswornWarriorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/garoth_lightsworn_warrior.gbapal");
static const unsigned char sGarothLightswornWarriorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/garoth_lightsworn_warrior.lz");

static const unsigned char sGladiatorBeastAlexanderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_alexander.huff");
static const unsigned short sGladiatorBeastAlexanderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_alexander.gbapal");
static const unsigned char sGladiatorBeastAlexanderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_alexander.lz");

static const unsigned char sGladiatorBeastAndabataBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_andabata.huff");
static const unsigned short sGladiatorBeastAndabataBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_andabata.gbapal");
static const unsigned char sGladiatorBeastAndabataMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_andabata.lz");

static const unsigned char sGladiatorBeastAndalBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_andal.huff");
static const unsigned short sGladiatorBeastAndalBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_andal.gbapal");
static const unsigned char sGladiatorBeastAndalMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_andal.lz");

static const unsigned char sGladiatorBeastAttorixBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_attorix.huff");
static const unsigned short sGladiatorBeastAttorixBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_attorix.gbapal");
static const unsigned char sGladiatorBeastAttorixMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_attorix.lz");

static const unsigned char sGladiatorBeastAugustusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_augustus.huff");
static const unsigned short sGladiatorBeastAugustusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_augustus.gbapal");
static const unsigned char sGladiatorBeastAugustusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_augustus.lz");

static const unsigned char sGladiatorBeastBattleHalberdBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_battle_halberd.huff");
static const unsigned short sGladiatorBeastBattleHalberdBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_battle_halberd.gbapal");
static const unsigned char sGladiatorBeastBattleHalberdMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_battle_halberd.lz");

static const unsigned char sGladiatorBeastBestiariBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_bestiari.huff");
static const unsigned short sGladiatorBeastBestiariBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_bestiari.gbapal");
static const unsigned char sGladiatorBeastBestiariMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_bestiari.lz");

static const unsigned char sGladiatorBeastDariusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_darius.huff");
static const unsigned short sGladiatorBeastDariusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_darius.gbapal");
static const unsigned char sGladiatorBeastDariusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_darius.lz");

static const unsigned char sGladiatorBeastDimacariBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_dimacari.huff");
static const unsigned short sGladiatorBeastDimacariBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_dimacari.gbapal");
static const unsigned char sGladiatorBeastDimacariMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_dimacari.lz");

static const unsigned char sGladiatorBeastEquesteBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_equeste.huff");
static const unsigned short sGladiatorBeastEquesteBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_equeste.gbapal");
static const unsigned char sGladiatorBeastEquesteMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_equeste.lz");

static const unsigned char sGladiatorBeastEssedariiBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_essedarii.huff");
static const unsigned short sGladiatorBeastEssedariiBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_essedarii.gbapal");
static const unsigned char sGladiatorBeastEssedariiMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_essedarii.lz");

static const unsigned char sGladiatorBeastGaiodiazBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_gaiodiaz.huff");
static const unsigned short sGladiatorBeastGaiodiazBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_gaiodiaz.gbapal");
static const unsigned char sGladiatorBeastGaiodiazMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_gaiodiaz.lz");

static const unsigned char sGladiatorBeastGyzarusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_gyzarus.huff");
static const unsigned short sGladiatorBeastGyzarusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_gyzarus.gbapal");
static const unsigned char sGladiatorBeastGyzarusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_gyzarus.lz");

static const unsigned char sGladiatorBeastHeraklinosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_heraklinos.huff");
static const unsigned short sGladiatorBeastHeraklinosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_heraklinos.gbapal");
static const unsigned char sGladiatorBeastHeraklinosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_heraklinos.lz");

static const unsigned char sGladiatorBeastHoplomusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_hoplomus.huff");
static const unsigned short sGladiatorBeastHoplomusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_hoplomus.gbapal");
static const unsigned char sGladiatorBeastHoplomusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_hoplomus.lz");

static const unsigned char sGladiatorBeastLaquariBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_laquari.huff");
static const unsigned short sGladiatorBeastLaquariBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_laquari.gbapal");
static const unsigned char sGladiatorBeastLaquariMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_laquari.lz");

static const unsigned char sGladiatorBeastMurmilloBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_murmillo.huff");
static const unsigned short sGladiatorBeastMurmilloBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_murmillo.gbapal");
static const unsigned char sGladiatorBeastMurmilloMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_murmillo.lz");

static const unsigned char sGladiatorBeastNerokiusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_nerokius.huff");
static const unsigned short sGladiatorBeastNerokiusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_nerokius.gbapal");
static const unsigned char sGladiatorBeastNerokiusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_nerokius.lz");

static const unsigned char sGladiatorBeastNoxiousBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_noxious.huff");
static const unsigned short sGladiatorBeastNoxiousBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_noxious.gbapal");
static const unsigned char sGladiatorBeastNoxiousMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_noxious.lz");

static const unsigned char sGladiatorBeastOctaviusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_octavius.huff");
static const unsigned short sGladiatorBeastOctaviusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_octavius.gbapal");
static const unsigned char sGladiatorBeastOctaviusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_octavius.lz");

static const unsigned char sGladiatorBeastRetiariBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_retiari.huff");
static const unsigned short sGladiatorBeastRetiariBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_retiari.gbapal");
static const unsigned char sGladiatorBeastRetiariMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_retiari.lz");

static const unsigned char sGladiatorBeastSagittariiBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_sagittarii.huff");
static const unsigned short sGladiatorBeastSagittariiBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_sagittarii.gbapal");
static const unsigned char sGladiatorBeastSagittariiMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_sagittarii.lz");

static const unsigned char sGladiatorBeastSamniteBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_samnite.huff");
static const unsigned short sGladiatorBeastSamniteBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_samnite.gbapal");
static const unsigned char sGladiatorBeastSamniteMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_samnite.lz");

static const unsigned char sGladiatorBeastSecutorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_secutor.huff");
static const unsigned short sGladiatorBeastSecutorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_secutor.gbapal");
static const unsigned char sGladiatorBeastSecutorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_secutor.lz");

static const unsigned char sGladiatorBeastSpartacusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_spartacus.huff");
static const unsigned short sGladiatorBeastSpartacusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_spartacus.gbapal");
static const unsigned char sGladiatorBeastSpartacusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_spartacus.lz");

static const unsigned char sGladiatorBeastToraxBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_torax.huff");
static const unsigned short sGladiatorBeastToraxBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_torax.gbapal");
static const unsigned char sGladiatorBeastToraxMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_torax.lz");

static const unsigned char sGladiatorBeastTygeriusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_tygerius.huff");
static const unsigned short sGladiatorBeastTygeriusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_tygerius.gbapal");
static const unsigned char sGladiatorBeastTygeriusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_tygerius.lz");

static const unsigned char sGladiatorBeastWarChariotBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beast_war_chariot.huff");
static const unsigned short sGladiatorBeastWarChariotBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beast_war_chariot.gbapal");
static const unsigned char sGladiatorBeastWarChariotMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beast_war_chariot.lz");

static const unsigned char sGladiatorBeastsBattleArchfiendShieldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beasts_battle_archfiend_shield.huff");
static const unsigned short sGladiatorBeastsBattleArchfiendShieldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beasts_battle_archfiend_shield.gbapal");
static const unsigned char sGladiatorBeastsBattleArchfiendShieldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beasts_battle_archfiend_shield.lz");

static const unsigned char sGladiatorBeastsBattleGladiusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beasts_battle_gladius.huff");
static const unsigned short sGladiatorBeastsBattleGladiusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beasts_battle_gladius.gbapal");
static const unsigned char sGladiatorBeastsBattleGladiusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beasts_battle_gladius.lz");

static const unsigned char sGladiatorBeastsBattleManicaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_beasts_battle_manica.huff");
static const unsigned short sGladiatorBeastsBattleManicaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_beasts_battle_manica.gbapal");
static const unsigned char sGladiatorBeastsBattleManicaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_beasts_battle_manica.lz");

static const unsigned char sGloriousIllusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/glorious_illusion.huff");
static const unsigned short sGloriousIllusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/glorious_illusion.gbapal");
static const unsigned char sGloriousIllusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/glorious_illusion.lz");

static const unsigned char sInstantNeoSpaceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/instant_neo_space.huff");
static const unsigned short sInstantNeoSpaceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/instant_neo_space.gbapal");
static const unsigned char sInstantNeoSpaceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/instant_neo_space.lz");

static const unsigned char sJainLightswornPaladinBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/jain_lightsworn_paladin.huff");
static const unsigned short sJainLightswornPaladinBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/jain_lightsworn_paladin.gbapal");
static const unsigned char sJainLightswornPaladinMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/jain_lightsworn_paladin.lz");

static const unsigned char sJenisLightswornMenderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/jenis_lightsworn_mender.huff");
static const unsigned short sJenisLightswornMenderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/jenis_lightsworn_mender.gbapal");
static const unsigned char sJenisLightswornMenderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/jenis_lightsworn_mender.lz");

static const unsigned char sKnightOfPentaclesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/knight_of_pentacles.huff");
static const unsigned short sKnightOfPentaclesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/knight_of_pentacles.gbapal");
static const unsigned char sKnightOfPentaclesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/knight_of_pentacles.lz");

static const unsigned char sLightBarrierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/light_barrier.huff");
static const unsigned short sLightBarrierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/light_barrier.gbapal");
static const unsigned char sLightBarrierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/light_barrier.lz");

static const unsigned char sLightForceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/light_force.huff");
static const unsigned short sLightForceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/light_force.gbapal");
static const unsigned char sLightForceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/light_force.lz");

static const unsigned char sLightOfDestructionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/light_of_destruction.huff");
static const unsigned short sLightOfDestructionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/light_of_destruction.gbapal");
static const unsigned char sLightOfDestructionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/light_of_destruction.lz");

static const unsigned char sLightSpiralBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/light_spiral.huff");
static const unsigned short sLightSpiralBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/light_spiral.gbapal");
static const unsigned char sLightSpiralMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/light_spiral.lz");

static const unsigned char sLightswornBarrierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lightsworn_barrier.huff");
static const unsigned short sLightswornBarrierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lightsworn_barrier.gbapal");
static const unsigned char sLightswornBarrierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lightsworn_barrier.lz");

static const unsigned char sLightswornSabreBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lightsworn_sabre.huff");
static const unsigned short sLightswornSabreBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lightsworn_sabre.gbapal");
static const unsigned char sLightswornSabreMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lightsworn_sabre.lz");

static const unsigned char sLightswornSanctuaryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lightsworn_sanctuary.huff");
static const unsigned short sLightswornSanctuaryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lightsworn_sanctuary.gbapal");
static const unsigned char sLightswornSanctuaryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lightsworn_sanctuary.lz");

static const unsigned char sLuminaLightswornSummonerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lumina_lightsworn_summoner.huff");
static const unsigned short sLuminaLightswornSummonerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lumina_lightsworn_summoner.gbapal");
static const unsigned char sLuminaLightswornSummonerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lumina_lightsworn_summoner.lz");

static const unsigned char sLylaLightswornSorceressBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lyla_lightsworn_sorceress.huff");
static const unsigned short sLylaLightswornSorceressBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lyla_lightsworn_sorceress.gbapal");
static const unsigned char sLylaLightswornSorceressMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lyla_lightsworn_sorceress.lz");

static const unsigned char sMichaelTheArchLightswornBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/michael_the_arch_lightsworn.huff");
static const unsigned short sMichaelTheArchLightswornBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/michael_the_arch_lightsworn.gbapal");
static const unsigned char sMichaelTheArchLightswornMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/michael_the_arch_lightsworn.lz");

static const unsigned char sMinervaLightswornMaidenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/minerva_lightsworn_maiden.huff");
static const unsigned short sMinervaLightswornMaidenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/minerva_lightsworn_maiden.gbapal");
static const unsigned char sMinervaLightswornMaidenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/minerva_lightsworn_maiden.lz");

static const unsigned char sMinervaTheExhaltedLightswornBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/minerva_the_exhalted_lightsworn.huff");
static const unsigned short sMinervaTheExhaltedLightswornBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/minerva_the_exhalted_lightsworn.gbapal");
static const unsigned char sMinervaTheExhaltedLightswornMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/minerva_the_exhalted_lightsworn.lz");

static const unsigned char sMiracleContactBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/miracle_contact.huff");
static const unsigned short sMiracleContactBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/miracle_contact.gbapal");
static const unsigned char sMiracleContactMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/miracle_contact.lz");

static const unsigned char sMoonTokenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/moon_token.huff");
static const unsigned short sMoonTokenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/moon_token.gbapal");
static const unsigned char sMoonTokenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/moon_token.lz");

static const unsigned char sNeoSpaceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neo_space.huff");
static const unsigned short sNeoSpaceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neo_space.gbapal");
static const unsigned char sNeoSpaceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neo_space.lz");

static const unsigned char sNeoSpaceConnectorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neo_space_connector.huff");
static const unsigned short sNeoSpaceConnectorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neo_space_connector.gbapal");
static const unsigned char sNeoSpaceConnectorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neo_space_connector.lz");

static const unsigned char sNeoSpacianAirHummingbirdBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neo_spacian_air_hummingbird.huff");
static const unsigned short sNeoSpacianAirHummingbirdBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neo_spacian_air_hummingbird.gbapal");
static const unsigned char sNeoSpacianAirHummingbirdMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neo_spacian_air_hummingbird.lz");

static const unsigned char sNeoSpacianAquaDolphinBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neo_spacian_aqua_dolphin.huff");
static const unsigned short sNeoSpacianAquaDolphinBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neo_spacian_aqua_dolphin.gbapal");
static const unsigned char sNeoSpacianAquaDolphinMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neo_spacian_aqua_dolphin.lz");

static const unsigned char sNeoSpacianDarkPantherBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neo_spacian_dark_panther.huff");
static const unsigned short sNeoSpacianDarkPantherBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neo_spacian_dark_panther.gbapal");
static const unsigned char sNeoSpacianDarkPantherMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neo_spacian_dark_panther.lz");

static const unsigned char sNeoSpacianFlareScarabBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neo_spacian_flare_scarab.huff");
static const unsigned short sNeoSpacianFlareScarabBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neo_spacian_flare_scarab.gbapal");
static const unsigned char sNeoSpacianFlareScarabMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neo_spacian_flare_scarab.lz");

static const unsigned char sNeoSpacianGlowMossBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neo_spacian_glow_moss.huff");
static const unsigned short sNeoSpacianGlowMossBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neo_spacian_glow_moss.gbapal");
static const unsigned char sNeoSpacianGlowMossMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neo_spacian_glow_moss.lz");

static const unsigned char sNeoSpacianGrandMoleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/neo_spacian_grand_mole.huff");
static const unsigned short sNeoSpacianGrandMoleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/neo_spacian_grand_mole.gbapal");
static const unsigned char sNeoSpacianGrandMoleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/neo_spacian_grand_mole.lz");

static const unsigned char sNexBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/nex.huff");
static const unsigned short sNexBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/nex.gbapal");
static const unsigned char sNexMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/nex.lz");

static const unsigned char sNextBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/next.huff");
static const unsigned short sNextBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/next.gbapal");
static const unsigned char sNextMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/next.lz");

static const unsigned char sPentacleOfAceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/pentacle_of_ace.huff");
static const unsigned short sPentacleOfAceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/pentacle_of_ace.gbapal");
static const unsigned char sPentacleOfAceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/pentacle_of_ace.lz");

static const unsigned char sRaidenHandOfTheLightswornBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/raiden_hand_of_the_lightsworn.huff");
static const unsigned short sRaidenHandOfTheLightswornBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/raiden_hand_of_the_lightsworn.gbapal");
static const unsigned char sRaidenHandOfTheLightswornMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/raiden_hand_of_the_lightsworn.lz");

static const unsigned char sRealmOfLightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/realm_of_light.huff");
static const unsigned short sRealmOfLightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/realm_of_light.gbapal");
static const unsigned char sRealmOfLightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/realm_of_light.lz");

static const unsigned char sRescueCatBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rescue_cat.huff");
static const unsigned short sRescueCatBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rescue_cat.gbapal");
static const unsigned char sRescueCatMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rescue_cat.lz");

static const unsigned char sRescueRabbitBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rescue_rabbit.huff");
static const unsigned short sRescueRabbitBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rescue_rabbit.gbapal");
static const unsigned char sRescueRabbitMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rescue_rabbit.lz");

static const unsigned char sReversalOfFateBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reversal_of_fate.huff");
static const unsigned short sReversalOfFateBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reversal_of_fate.gbapal");
static const unsigned char sReversalOfFateMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reversal_of_fate.lz");

static const unsigned char sRinyanLightswornRogueBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rinyan_lightsworn_rogue.huff");
static const unsigned short sRinyanLightswornRogueBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rinyan_lightsworn_rogue.gbapal");
static const unsigned char sRinyanLightswornRogueMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rinyan_lightsworn_rogue.lz");

static const unsigned char sRykoLightswornHunterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ryko_lightsworn_hunter.huff");
static const unsigned short sRykoLightswornHunterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ryko_lightsworn_hunter.gbapal");
static const unsigned char sRykoLightswornHunterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ryko_lightsworn_hunter.lz");

static const unsigned char sShireLightswornSpiritBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shire_lightsworn_spirit.huff");
static const unsigned short sShireLightswornSpiritBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shire_lightsworn_spirit.gbapal");
static const unsigned char sShireLightswornSpiritMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shire_lightsworn_spirit.lz");

static const unsigned char sSolarRechargeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/solar_recharge.huff");
static const unsigned short sSolarRechargeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/solar_recharge.gbapal");
static const unsigned char sSolarRechargeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/solar_recharge.lz");

static const unsigned char sSuitOfSwordXBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/suit_of_sword_x.huff");
static const unsigned short sSuitOfSwordXBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/suit_of_sword_x.gbapal");
static const unsigned char sSuitOfSwordXMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/suit_of_sword_x.lz");

static const unsigned char sThumbsDownBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/thumbs_down.huff");
static const unsigned short sThumbsDownBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/thumbs_down.gbapal");
static const unsigned char sThumbsDownMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/thumbs_down.lz");

static const unsigned char sTourOfDoomBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tour_of_doom.huff");
static const unsigned short sTourOfDoomBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tour_of_doom.gbapal");
static const unsigned char sTourOfDoomMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tour_of_doom.lz");

static const unsigned char sTrojanGladiatorBeastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/trojan_gladiator_beast.huff");
static const unsigned short sTrojanGladiatorBeastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/trojan_gladiator_beast.gbapal");
static const unsigned char sTrojanGladiatorBeastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/trojan_gladiator_beast.lz");

static const unsigned char sTwlightTwinDragonsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/twlight_twin_dragons.huff");
static const unsigned short sTwlightTwinDragonsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/twlight_twin_dragons.gbapal");
static const unsigned char sTwlightTwinDragonsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/twlight_twin_dragons.lz");

static const unsigned char sVanquishingLightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/vanquishing_light.huff");
static const unsigned short sVanquishingLightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/vanquishing_light.gbapal");
static const unsigned char sVanquishingLightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/vanquishing_light.lz");

static const unsigned char sWulfLightswornBeastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/wulf_lightsworn_beast.huff");
static const unsigned short sWulfLightswornBeastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/wulf_lightsworn_beast.gbapal");
static const unsigned char sWulfLightswornBeastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/wulf_lightsworn_beast.lz");

static const unsigned char sAllOutAttacksBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/all_out_attacks.huff");
static const unsigned short sAllOutAttacksBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/all_out_attacks.gbapal");
static const unsigned char sAllOutAttacksMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/all_out_attacks.lz");

static const unsigned char sAncientFairyDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_fairy_dragon.huff");
static const unsigned short sAncientFairyDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_fairy_dragon.gbapal");
static const unsigned char sAncientFairyDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_fairy_dragon.lz");

static const unsigned char sAncientGearBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear.huff");
static const unsigned short sAncientGearBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear.gbapal");
static const unsigned char sAncientGearMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear.lz");

static const unsigned char sAncientGearBeastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_beast.huff");
static const unsigned short sAncientGearBeastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_beast.gbapal");
static const unsigned char sAncientGearBeastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_beast.lz");

static const unsigned char sAncientGearCannonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_cannon.huff");
static const unsigned short sAncientGearCannonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_cannon.gbapal");
static const unsigned char sAncientGearCannonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_cannon.lz");

static const unsigned char sAncientGearCastleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_castle.huff");
static const unsigned short sAncientGearCastleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_castle.gbapal");
static const unsigned char sAncientGearCastleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_castle.lz");

static const unsigned char sAncientGearDrillBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_drill.huff");
static const unsigned short sAncientGearDrillBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_drill.gbapal");
static const unsigned char sAncientGearDrillMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_drill.lz");

static const unsigned char sAncientGearEngineerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_engineer.huff");
static const unsigned short sAncientGearEngineerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_engineer.gbapal");
static const unsigned char sAncientGearEngineerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_engineer.lz");

static const unsigned char sAncientGearExplosiveBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_explosive.huff");
static const unsigned short sAncientGearExplosiveBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_explosive.gbapal");
static const unsigned char sAncientGearExplosiveMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_explosive.lz");

static const unsigned char sAncientGearFactoryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_factory.huff");
static const unsigned short sAncientGearFactoryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_factory.gbapal");
static const unsigned char sAncientGearFactoryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_factory.lz");

static const unsigned char sAncientGearFistBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_fist.huff");
static const unsigned short sAncientGearFistBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_fist.gbapal");
static const unsigned char sAncientGearFistMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_fist.lz");

static const unsigned char sAncientGearFrameBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_frame.huff");
static const unsigned short sAncientGearFrameBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_frame.gbapal");
static const unsigned char sAncientGearFrameMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_frame.lz");

static const unsigned char sAncientGearFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_fusion.huff");
static const unsigned short sAncientGearFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_fusion.gbapal");
static const unsigned char sAncientGearFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_fusion.lz");

static const unsigned char sAncientGearGadjiltronChimeraBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_gadjiltron_chimera.huff");
static const unsigned short sAncientGearGadjiltronChimeraBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_gadjiltron_chimera.gbapal");
static const unsigned char sAncientGearGadjiltronChimeraMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_gadjiltron_chimera.lz");

static const unsigned char sAncientGearGadjiltronDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_gadjiltron_dragon.huff");
static const unsigned short sAncientGearGadjiltronDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_gadjiltron_dragon.gbapal");
static const unsigned char sAncientGearGadjiltronDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_gadjiltron_dragon.lz");

static const unsigned char sAncientGearGolemBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_golem.huff");
static const unsigned short sAncientGearGolemBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_golem.gbapal");
static const unsigned char sAncientGearGolemMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_golem.lz");

static const unsigned char sAncientGearGolemUltimatePoundBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_golem_ultimate_pound.huff");
static const unsigned short sAncientGearGolemUltimatePoundBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_golem_ultimate_pound.gbapal");
static const unsigned char sAncientGearGolemUltimatePoundMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_golem_ultimate_pound.lz");

static const unsigned char sAncientGearKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_knight.huff");
static const unsigned short sAncientGearKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_knight.gbapal");
static const unsigned char sAncientGearKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_knight.lz");

static const unsigned char sAncientGearSoldierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_soldier.huff");
static const unsigned short sAncientGearSoldierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_soldier.gbapal");
static const unsigned char sAncientGearSoldierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_soldier.lz");

static const unsigned char sAncientGearStatueBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_statue.huff");
static const unsigned short sAncientGearStatueBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_statue.gbapal");
static const unsigned char sAncientGearStatueMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_statue.lz");

static const unsigned char sAncientGearTankBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_tank.huff");
static const unsigned short sAncientGearTankBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_tank.gbapal");
static const unsigned char sAncientGearTankMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_tank.lz");

static const unsigned char sAncientGearWorkshopBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_workshop.huff");
static const unsigned short sAncientGearWorkshopBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_workshop.gbapal");
static const unsigned char sAncientGearWorkshopMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_workshop.lz");

static const unsigned char sAncientLeafBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_leaf.huff");
static const unsigned short sAncientLeafBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_leaf.gbapal");
static const unsigned char sAncientLeafMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_leaf.lz");

static const unsigned char sAncientSacredWyvernBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_sacred_wyvern.huff");
static const unsigned short sAncientSacredWyvernBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_sacred_wyvern.gbapal");
static const unsigned char sAncientSacredWyvernMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_sacred_wyvern.lz");

static const unsigned char sArcanaKnightJokerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcana_knight_joker.huff");
static const unsigned short sArcanaKnightJokerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcana_knight_joker.gbapal");
static const unsigned char sArcanaKnightJokerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcana_knight_joker.lz");

static const unsigned char sArcaneBarrierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcane_barrier.huff");
static const unsigned short sArcaneBarrierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcane_barrier.gbapal");
static const unsigned char sArcaneBarrierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcane_barrier.lz");

static const unsigned char sArmityleTheChaosPhantasmBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/armityle_the_chaos_phantasm.huff");
static const unsigned short sArmityleTheChaosPhantasmBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/armityle_the_chaos_phantasm.gbapal");
static const unsigned char sArmityleTheChaosPhantasmMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/armityle_the_chaos_phantasm.lz");

static const unsigned char sBabycerasaurusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/babycerasaurus.huff");
static const unsigned short sBabycerasaurusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/babycerasaurus.gbapal");
static const unsigned char sBabycerasaurusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/babycerasaurus.lz");

static const unsigned char sBarrierStatueOfTheStormwindsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/barrier_statue_of_the_stormwinds.huff");
static const unsigned short sBarrierStatueOfTheStormwindsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/barrier_statue_of_the_stormwinds.gbapal");
static const unsigned char sBarrierStatueOfTheStormwindsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/barrier_statue_of_the_stormwinds.lz");

static const unsigned char sBattleManiaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/battle_mania.huff");
static const unsigned short sBattleManiaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/battle_mania.gbapal");
static const unsigned char sBattleManiaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/battle_mania.lz");

static const unsigned char sBigEvolutionPillBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/big_evolution_pill.huff");
static const unsigned short sBigEvolutionPillBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/big_evolution_pill.gbapal");
static const unsigned char sBigEvolutionPillMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/big_evolution_pill.lz");

static const unsigned char sBlackWingedDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/black_winged_dragon.huff");
static const unsigned short sBlackWingedDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/black_winged_dragon.gbapal");
static const unsigned char sBlackWingedDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/black_winged_dragon.lz");

static const unsigned char sBeastMachineKingBarbarosUrBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/beast_machine_king_barbaros_ur.huff");
static const unsigned short sBeastMachineKingBarbarosUrBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/beast_machine_king_barbaros_ur.gbapal");
static const unsigned char sBeastMachineKingBarbarosUrMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/beast_machine_king_barbaros_ur.lz");

static const unsigned char sChainStrikeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chain_strike.huff");
static const unsigned short sChainStrikeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chain_strike.gbapal");
static const unsigned char sChainStrikeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chain_strike.lz");

static const unsigned char sChainSummoningBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chain_summoning.huff");
static const unsigned short sChainSummoningBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chain_summoning.gbapal");
static const unsigned char sChainSummoningMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chain_summoning.lz");

static const unsigned char sChaosAncientGearGiantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chaos_ancient_gear_giant.huff");
static const unsigned short sChaosAncientGearGiantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chaos_ancient_gear_giant.gbapal");
static const unsigned char sChaosAncientGearGiantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chaos_ancient_gear_giant.lz");

static const unsigned char sCoralDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/coral_dragon.huff");
static const unsigned short sCoralDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/coral_dragon.gbapal");
static const unsigned char sCoralDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/coral_dragon.lz");

static const unsigned char sCrimsonBladerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/crimson_blader.huff");
static const unsigned short sCrimsonBladerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/crimson_blader.gbapal");
static const unsigned char sCrimsonBladerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/crimson_blader.lz");

static const unsigned char sCrossDimensonalDuelBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cross_dimensonal_duel.huff");
static const unsigned short sCrossDimensonalDuelBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cross_dimensonal_duel.gbapal");
static const unsigned char sCrossDimensonalDuelMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cross_dimensonal_duel.lz");

static const unsigned char sCyberDragonInfinityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cyber_dragon_infinity.huff");
static const unsigned short sCyberDragonInfinityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cyber_dragon_infinity.gbapal");
static const unsigned char sCyberDragonInfinityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cyber_dragon_infinity.lz");

static const unsigned char sDarkHorusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_horus.huff");
static const unsigned short sDarkHorusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_horus.gbapal");
static const unsigned char sDarkHorusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_horus.lz");

static const unsigned char sDarkblazeDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/darkblaze_dragon.huff");
static const unsigned short sDarkblazeDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/darkblaze_dragon.gbapal");
static const unsigned char sDarkblazeDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/darkblaze_dragon.lz");

static const unsigned char sBootUpSoldierDreadDynamoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/boot_up_soldier_dread_dynamo.huff");
static const unsigned short sBootUpSoldierDreadDynamoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/boot_up_soldier_dread_dynamo.gbapal");
static const unsigned char sBootUpSoldierDreadDynamoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/boot_up_soldier_dread_dynamo.lz");

static const unsigned char sCastelTheSkyBlasterMusketeerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/castel_the_sky_blaster_musketeer.huff");
static const unsigned short sCastelTheSkyBlasterMusketeerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/castel_the_sky_blaster_musketeer.gbapal");
static const unsigned char sCastelTheSkyBlasterMusketeerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/castel_the_sky_blaster_musketeer.lz");

static const unsigned char sDamageEqualsReptileBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/damage_equals_reptile.huff");
static const unsigned short sDamageEqualsReptileBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/damage_equals_reptile.gbapal");
static const unsigned char sDamageEqualsReptileMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/damage_equals_reptile.lz");

static const unsigned char sDarkMagicianCircleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magician_circle.huff");
static const unsigned short sDarkMagicianCircleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magician_circle.gbapal");
static const unsigned char sDarkMagicianCircleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magician_circle.lz");

static const unsigned char sDeSynchroBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/de_synchro.huff");
static const unsigned short sDeSynchroBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/de_synchro.gbapal");
static const unsigned char sDeSynchroMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/de_synchro.lz");

static const unsigned char sDemiseKingOfArmageddonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/demise_king_of_armageddon.huff");
static const unsigned short sDemiseKingOfArmageddonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/demise_king_of_armageddon.gbapal");
static const unsigned char sDemiseKingOfArmageddonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/demise_king_of_armageddon.lz");

static const unsigned char sDoubleToolCAndDBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/double_tool_c_and_d.huff");
static const unsigned short sDoubleToolCAndDBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/double_tool_c_and_d.gbapal");
static const unsigned char sDoubleToolCAndDMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/double_tool_c_and_d.lz");

static const unsigned char sEndOfTheWorldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/end_of_the_world.huff");
static const unsigned short sEndOfTheWorldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/end_of_the_world.gbapal");
static const unsigned char sEndOfTheWorldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/end_of_the_world.lz");

static const unsigned char sEvolzarDolkkaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/evolzar_dolkka.huff");
static const unsigned short sEvolzarDolkkaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/evolzar_dolkka.gbapal");
static const unsigned char sEvolzarDolkkaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/evolzar_dolkka.lz");

static const unsigned char sExchangeOfTheSpiritBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/exchange_of_the_spirit.huff");
static const unsigned short sExchangeOfTheSpiritBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/exchange_of_the_spirit.gbapal");
static const unsigned char sExchangeOfTheSpiritMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/exchange_of_the_spirit.lz");

static const unsigned char sFactoryOfOneHundredMachinesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/factory_of_one_hundred_machines.huff");
static const unsigned short sFactoryOfOneHundredMachinesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/factory_of_one_hundred_machines.gbapal");
static const unsigned char sFactoryOfOneHundredMachinesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/factory_of_one_hundred_machines.lz");

static const unsigned char sFieldBarrierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/field_barrier.huff");
static const unsigned short sFieldBarrierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/field_barrier.gbapal");
static const unsigned char sFieldBarrierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/field_barrier.lz");

static const unsigned char sFlameRulerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/flame_ruler.huff");
static const unsigned short sFlameRulerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/flame_ruler.gbapal");
static const unsigned char sFlameRulerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/flame_ruler.lz");

static const unsigned char sFormulaSynchronBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/formula_synchron.huff");
static const unsigned short sFormulaSynchronBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/formula_synchron.gbapal");
static const unsigned char sFormulaSynchronMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/formula_synchron.lz");

static const unsigned char sFossilExcavationBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fossil_excavation.huff");
static const unsigned short sFossilExcavationBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fossil_excavation.gbapal");
static const unsigned char sFossilExcavationMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fossil_excavation.lz");

static const unsigned char sGadgetBoxBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gadget_box.huff");
static const unsigned short sGadgetBoxBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gadget_box.gbapal");
static const unsigned char sGadgetBoxMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gadget_box.lz");

static const unsigned char sGeartownBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/geartown.huff");
static const unsigned short sGeartownBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/geartown.gbapal");
static const unsigned char sGeartownMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/geartown.lz");

static const unsigned char sGladiatorProvingGroundBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gladiator_proving_ground.huff");
static const unsigned short sGladiatorProvingGroundBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gladiator_proving_ground.gbapal");
static const unsigned char sGladiatorProvingGroundMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gladiator_proving_ground.lz");

static const unsigned char sGrandConvergenceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/grand_convergence.huff");
static const unsigned short sGrandConvergenceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/grand_convergence.gbapal");
static const unsigned char sGrandConvergenceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/grand_convergence.lz");

static const unsigned char sGreatPoseidonBeetleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/great_poseidon_beetle.huff");
static const unsigned short sGreatPoseidonBeetleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/great_poseidon_beetle.gbapal");
static const unsigned char sGreatPoseidonBeetleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/great_poseidon_beetle.lz");

static const unsigned char sGreenBaboonDefenderOfTheForestBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/green_baboon_defender_of_the_forest.huff");
static const unsigned short sGreenBaboonDefenderOfTheForestBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/green_baboon_defender_of_the_forest.gbapal");
static const unsigned char sGreenBaboonDefenderOfTheForestMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/green_baboon_defender_of_the_forest.lz");

static const unsigned char sGungnirDragonOfTheIceBarrierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gungnir_dragon_of_the_ice_barrier.huff");
static const unsigned short sGungnirDragonOfTheIceBarrierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gungnir_dragon_of_the_ice_barrier.gbapal");
static const unsigned char sGungnirDragonOfTheIceBarrierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gungnir_dragon_of_the_ice_barrier.lz");

static const unsigned char sHeraldOfTheArcLightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/herald_of_the_arc_light.huff");
static const unsigned short sHeraldOfTheArcLightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/herald_of_the_arc_light.gbapal");
static const unsigned char sHeraldOfTheArcLightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/herald_of_the_arc_light.lz");

static const unsigned char sHeraldOfUlimatenessBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/herald_of_ulimateness.huff");
static const unsigned short sHeraldOfUlimatenessBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/herald_of_ulimateness.gbapal");
static const unsigned char sHeraldOfUlimatenessMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/herald_of_ulimateness.lz");

static const unsigned char sHonestBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/honest.huff");
static const unsigned short sHonestBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/honest.gbapal");
static const unsigned char sHonestMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/honest.lz");

static const unsigned char sDragonsMirrorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dragons_mirror.huff");
static const unsigned short sDragonsMirrorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dragons_mirror.gbapal");
static const unsigned char sDragonsMirrorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dragons_mirror.lz");

static const unsigned char sHuntingInstinctBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/hunting_instinct.huff");
static const unsigned short sHuntingInstinctBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/hunting_instinct.gbapal");
static const unsigned char sHuntingInstinctMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/hunting_instinct.lz");

static const unsigned char sIcarusAttackBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/icarus_attack.huff");
static const unsigned short sIcarusAttackBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/icarus_attack.gbapal");
static const unsigned char sIcarusAttackMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/icarus_attack.lz");

static const unsigned char sJunkSynchronBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/junk_synchron.huff");
static const unsigned short sJunkSynchronBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/junk_synchron.gbapal");
static const unsigned char sJunkSynchronMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/junk_synchron.lz");

static const unsigned char sLevelTuningBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/level_tuning.huff");
static const unsigned short sLevelTuningBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/level_tuning.gbapal");
static const unsigned char sLevelTuningMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/level_tuning.lz");

static const unsigned char sLeviairTheSeaDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/leviair_the_sea_dragon.huff");
static const unsigned short sLeviairTheSeaDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/leviair_the_sea_dragon.gbapal");
static const unsigned char sLeviairTheSeaDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/leviair_the_sea_dragon.lz");

static const unsigned char sLifeStreamDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/life_stream_dragon.huff");
static const unsigned short sLifeStreamDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/life_stream_dragon.gbapal");
static const unsigned char sLifeStreamDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/life_stream_dragon.lz");

static const unsigned char sMacroCosmosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/macro_cosmos.huff");
static const unsigned short sMacroCosmosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/macro_cosmos.gbapal");
static const unsigned char sMacroCosmosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/macro_cosmos.lz");

static const unsigned char sMagicalArmShieldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magical_arm_shield.huff");
static const unsigned short sMagicalArmShieldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magical_arm_shield.gbapal");
static const unsigned char sMagicalArmShieldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magical_arm_shield.lz");

static const unsigned char sMagicalMarionetteBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magical_marionette.huff");
static const unsigned short sMagicalMarionetteBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magical_marionette.gbapal");
static const unsigned char sMagicalMarionetteMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magical_marionette.lz");

static const unsigned char sMagiciansCircleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magicians_circle.huff");
static const unsigned short sMagiciansCircleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magicians_circle.gbapal");
static const unsigned char sMagiciansCircleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magicians_circle.lz");

static const unsigned char sMagnaDragoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/magna_drago.huff");
static const unsigned short sMagnaDragoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/magna_drago.gbapal");
static const unsigned char sMagnaDragoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/magna_drago.lz");

static const unsigned char sMirageDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mirage_dragon.huff");
static const unsigned short sMirageDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mirage_dragon.gbapal");
static const unsigned char sMirageDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mirage_dragon.lz");

static const unsigned char sMontageDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/montage_dragon.huff");
static const unsigned short sMontageDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/montage_dragon.gbapal");
static const unsigned char sMontageDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/montage_dragon.lz");

static const unsigned char sMorphtronicAcceleratorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_accelerator.huff");
static const unsigned short sMorphtronicAcceleratorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_accelerator.gbapal");
static const unsigned char sMorphtronicAcceleratorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_accelerator.lz");

static const unsigned char sMorphtronicBindBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_bind.huff");
static const unsigned short sMorphtronicBindBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_bind.gbapal");
static const unsigned char sMorphtronicBindMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_bind.lz");

static const unsigned char sMorphtronicBoardenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_boarden.huff");
static const unsigned short sMorphtronicBoardenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_boarden.gbapal");
static const unsigned char sMorphtronicBoardenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_boarden.lz");

static const unsigned char sMorphtronicBoomboxenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_boomboxen.huff");
static const unsigned short sMorphtronicBoomboxenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_boomboxen.gbapal");
static const unsigned char sMorphtronicBoomboxenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_boomboxen.lz");

static const unsigned char sMorphtronicCameranBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_cameran.huff");
static const unsigned short sMorphtronicCameranBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_cameran.gbapal");
static const unsigned char sMorphtronicCameranMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_cameran.lz");

static const unsigned char sMorphtronicCelfonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_celfon.huff");
static const unsigned short sMorphtronicCelfonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_celfon.gbapal");
static const unsigned char sMorphtronicCelfonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_celfon.lz");

static const unsigned char sMorphtronicClockenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_clocken.huff");
static const unsigned short sMorphtronicClockenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_clocken.gbapal");
static const unsigned char sMorphtronicClockenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_clocken.lz");

static const unsigned char sMorphtronicConverterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_converter.huff");
static const unsigned short sMorphtronicConverterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_converter.gbapal");
static const unsigned char sMorphtronicConverterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_converter.lz");

static const unsigned char sMorphtronicCordBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_cord.huff");
static const unsigned short sMorphtronicCordBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_cord.gbapal");
static const unsigned char sMorphtronicCordMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_cord.lz");

static const unsigned char sMorphtronicDatatronBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_datatron.huff");
static const unsigned short sMorphtronicDatatronBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_datatron.gbapal");
static const unsigned char sMorphtronicDatatronMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_datatron.lz");

static const unsigned char sMorphtronicEarfonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_earfon.huff");
static const unsigned short sMorphtronicEarfonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_earfon.gbapal");
static const unsigned char sMorphtronicEarfonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_earfon.lz");

static const unsigned char sMorphtronicEngineBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_engine.huff");
static const unsigned short sMorphtronicEngineBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_engine.gbapal");
static const unsigned char sMorphtronicEngineMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_engine.lz");

static const unsigned char sMorphtronicForcefieldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_forcefield.huff");
static const unsigned short sMorphtronicForcefieldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_forcefield.gbapal");
static const unsigned char sMorphtronicForcefieldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_forcefield.lz");

static const unsigned char sMorphtronicImpactReturnBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_impact_return.huff");
static const unsigned short sMorphtronicImpactReturnBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_impact_return.gbapal");
static const unsigned char sMorphtronicImpactReturnMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_impact_return.lz");

static const unsigned char sMorphtronicLantronBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_lantron.huff");
static const unsigned short sMorphtronicLantronBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_lantron.gbapal");
static const unsigned char sMorphtronicLantronMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_lantron.lz");

static const unsigned char sMorphtronicMagnenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_magnen.huff");
static const unsigned short sMorphtronicMagnenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_magnen.gbapal");
static const unsigned char sMorphtronicMagnenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_magnen.lz");

static const unsigned char sMorphtronicMagnenBarBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_magnen_bar.huff");
static const unsigned short sMorphtronicMagnenBarBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_magnen_bar.gbapal");
static const unsigned char sMorphtronicMagnenBarMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_magnen_bar.lz");

static const unsigned char sMorphtronicMapBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_map.huff");
static const unsigned short sMorphtronicMapBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_map.gbapal");
static const unsigned char sMorphtronicMapMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_map.lz");

static const unsigned char sMorphtronicMonitronBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_monitron.huff");
static const unsigned short sMorphtronicMonitronBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_monitron.gbapal");
static const unsigned char sMorphtronicMonitronMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_monitron.lz");

static const unsigned char sMorphtronicRadionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_radion.huff");
static const unsigned short sMorphtronicRadionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_radion.gbapal");
static const unsigned char sMorphtronicRadionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_radion.lz");

static const unsigned char sMorphtronicRemotenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_remoten.huff");
static const unsigned short sMorphtronicRemotenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_remoten.gbapal");
static const unsigned char sMorphtronicRemotenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_remoten.lz");

static const unsigned char sMorphtronicRepairUnitBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_repair_unit.huff");
static const unsigned short sMorphtronicRepairUnitBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_repair_unit.gbapal");
static const unsigned char sMorphtronicRepairUnitMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_repair_unit.lz");

static const unsigned char sMorphtronicRustyEngineBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_rusty_engine.huff");
static const unsigned short sMorphtronicRustyEngineBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_rusty_engine.gbapal");
static const unsigned char sMorphtronicRustyEngineMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_rusty_engine.lz");

static const unsigned char sMorphtronicScannenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_scannen.huff");
static const unsigned short sMorphtronicScannenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_scannen.gbapal");
static const unsigned char sMorphtronicScannenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_scannen.lz");

static const unsigned char sMorphtronicScopenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_scopen.huff");
static const unsigned short sMorphtronicScopenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_scopen.gbapal");
static const unsigned char sMorphtronicScopenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_scopen.lz");

static const unsigned char sMorphtronicSlingenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_slingen.huff");
static const unsigned short sMorphtronicSlingenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_slingen.gbapal");
static const unsigned char sMorphtronicSlingenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_slingen.lz");

static const unsigned char sMorphtronicMixupBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_mixup.huff");
static const unsigned short sMorphtronicMixupBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_mixup.gbapal");
static const unsigned char sMorphtronicMixupMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_mixup.lz");

static const unsigned char sMorphtronicSmartfonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_smartfon.huff");
static const unsigned short sMorphtronicSmartfonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_smartfon.gbapal");
static const unsigned char sMorphtronicSmartfonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_smartfon.lz");

static const unsigned char sMorphtronicStaplenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_staplen.huff");
static const unsigned short sMorphtronicStaplenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_staplen.gbapal");
static const unsigned char sMorphtronicStaplenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_staplen.lz");

static const unsigned char sMorphtronicTelefonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_telefon.huff");
static const unsigned short sMorphtronicTelefonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_telefon.gbapal");
static const unsigned char sMorphtronicTelefonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_telefon.lz");

static const unsigned char sMorphtronicVacuumenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_vacuumen.huff");
static const unsigned short sMorphtronicVacuumenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_vacuumen.gbapal");
static const unsigned char sMorphtronicVacuumenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_vacuumen.lz");

static const unsigned char sMorphtronicVideonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/morphtronic_videon.huff");
static const unsigned short sMorphtronicVideonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/morphtronic_videon.gbapal");
static const unsigned char sMorphtronicVideonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/morphtronic_videon.lz");

static const unsigned char sNaturiaBeastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/naturia_beast.huff");
static const unsigned short sNaturiaBeastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/naturia_beast.gbapal");
static const unsigned char sNaturiaBeastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/naturia_beast.lz");

static const unsigned char sNitroWarriorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/nitro_warrior.huff");
static const unsigned short sNitroWarriorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/nitro_warrior.gbapal");
static const unsigned char sNitroWarriorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/nitro_warrior.lz");

static const unsigned char sPowerFilterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/power_filter.huff");
static const unsigned short sPowerFilterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/power_filter.gbapal");
static const unsigned char sPowerFilterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/power_filter.lz");

static const unsigned char sPseudoSpaceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/pseudo_space.huff");
static const unsigned short sPseudoSpaceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/pseudo_space.gbapal");
static const unsigned char sPseudoSpaceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/pseudo_space.lz");

static const unsigned char sRainbowDarkDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rainbow_dark_dragon.huff");
static const unsigned short sRainbowDarkDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rainbow_dark_dragon.gbapal");
static const unsigned char sRainbowDarkDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rainbow_dark_dragon.lz");

static const unsigned char sRoadWarriorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/road_warrior.huff");
static const unsigned short sRoadWarriorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/road_warrior.gbapal");
static const unsigned char sRoadWarriorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/road_warrior.lz");

static const unsigned char sScrapIronScarecrowBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/scrap_iron_scarecrow.huff");
static const unsigned short sScrapIronScarecrowBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/scrap_iron_scarecrow.gbapal");
static const unsigned char sScrapIronScarecrowMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/scrap_iron_scarecrow.lz");

static const unsigned char sSilentMagicianLv4BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/silent_magician_lv4.huff");
static const unsigned short sSilentMagicianLv4BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/silent_magician_lv4.gbapal");
static const unsigned char sSilentMagicianLv4MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/silent_magician_lv4.lz");

static const unsigned char sSilentMagicianLv8BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/silent_magician_lv8.huff");
static const unsigned short sSilentMagicianLv8BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/silent_magician_lv8.gbapal");
static const unsigned char sSilentMagicianLv8MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/silent_magician_lv8.lz");

static const unsigned char sSpellChronicleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spell_chronicle.huff");
static const unsigned short sSpellChronicleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spell_chronicle.gbapal");
static const unsigned char sSpellChronicleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spell_chronicle.lz");

static const unsigned char sSpellGearBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spell_gear.huff");
static const unsigned short sSpellGearBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spell_gear.gbapal");
static const unsigned char sSpellGearMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spell_gear.lz");

static const unsigned char sOverflowingTreasureBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/overflowing_treasure.huff");
static const unsigned short sOverflowingTreasureBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/overflowing_treasure.gbapal");
static const unsigned char sOverflowingTreasureMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/overflowing_treasure.lz");

static const unsigned char sSpellStrikerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spell_striker.huff");
static const unsigned short sSpellStrikerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spell_striker.gbapal");
static const unsigned char sSpellStrikerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spell_striker.lz");

static const unsigned char sTGHyperLibrarianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/t_g_hyper_librarian.huff");
static const unsigned short sTGHyperLibrarianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/t_g_hyper_librarian.gbapal");
static const unsigned char sTGHyperLibrarianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/t_g_hyper_librarian.lz");

static const unsigned char sTatsunokoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tatsunoko.huff");
static const unsigned short sTatsunokoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tatsunoko.gbapal");
static const unsigned char sTatsunokoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tatsunoko.lz");

static const unsigned char sTrishulaDragonOfTheIceBarrierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/trishula_dragon_of_the_ice_barrier.huff");
static const unsigned short sTrishulaDragonOfTheIceBarrierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/trishula_dragon_of_the_ice_barrier.gbapal");
static const unsigned char sTrishulaDragonOfTheIceBarrierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/trishula_dragon_of_the_ice_barrier.lz");

static const unsigned char sTuningwareBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tuningware.huff");
static const unsigned short sTuningwareBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tuningware.gbapal");
static const unsigned char sTuningwareMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tuningware.lz");

static const unsigned char sTurboBoosterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/turbo_booster.huff");
static const unsigned short sTurboBoosterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/turbo_booster.gbapal");
static const unsigned char sTurboBoosterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/turbo_booster.lz");

static const unsigned char sTurboCannonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/turbo_cannon.huff");
static const unsigned short sTurboCannonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/turbo_cannon.gbapal");
static const unsigned char sTurboCannonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/turbo_cannon.lz");

static const unsigned char sTurboRocketBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/turbo_rocket.huff");
static const unsigned short sTurboRocketBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/turbo_rocket.gbapal");
static const unsigned char sTurboRocketMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/turbo_rocket.lz");

static const unsigned char sTurboSynchronBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/turbo_synchron.huff");
static const unsigned short sTurboSynchronBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/turbo_synchron.gbapal");
static const unsigned char sTurboSynchronMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/turbo_synchron.lz");

static const unsigned char sTyrannoInfinityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tyranno_infinity.huff");
static const unsigned short sTyrannoInfinityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tyranno_infinity.gbapal");
static const unsigned char sTyrannoInfinityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tyranno_infinity.lz");

static const unsigned char sUltimateAncientGearGolemBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ultimate_ancient_gear_golem.huff");
static const unsigned short sUltimateAncientGearGolemBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ultimate_ancient_gear_golem.gbapal");
static const unsigned char sUltimateAncientGearGolemMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ultimate_ancient_gear_golem.lz");

static const unsigned char sUltimateTyrannoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ultimate_tyranno.huff");
static const unsigned short sUltimateTyrannoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ultimate_tyranno.gbapal");
static const unsigned char sUltimateTyrannoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ultimate_tyranno.lz");

static const unsigned char sUnstableEvolutionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/unstable_evolution.huff");
static const unsigned short sUnstableEvolutionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/unstable_evolution.gbapal");
static const unsigned char sUnstableEvolutionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/unstable_evolution.lz");

static const unsigned char sUrgentTuningBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/urgent_tuning.huff");
static const unsigned short sUrgentTuningBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/urgent_tuning.gbapal");
static const unsigned char sUrgentTuningMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/urgent_tuning.lz");

static const unsigned char sWarriorOfAtlantisBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/warrior_of_atlantis.huff");
static const unsigned short sWarriorOfAtlantisBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/warrior_of_atlantis.gbapal");
static const unsigned char sWarriorOfAtlantisMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/warrior_of_atlantis.lz");

static const unsigned char sWaterhazardBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/waterhazard.huff");
static const unsigned short sWaterhazardBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/waterhazard.gbapal");
static const unsigned char sWaterhazardMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/waterhazard.lz");

static const unsigned char sWeaponChangeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/weapon_change.huff");
static const unsigned short sWeaponChangeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/weapon_change.gbapal");
static const unsigned char sWeaponChangeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/weapon_change.lz");

static const unsigned char sWetlandsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/wetlands.huff");
static const unsigned short sWetlandsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/wetlands.gbapal");
static const unsigned char sWetlandsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/wetlands.lz");

static const unsigned char sXSaberAirbellumBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/x_saber_airbellum.huff");
static const unsigned short sXSaberAirbellumBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/x_saber_airbellum.gbapal");
static const unsigned char sXSaberAirbellumMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/x_saber_airbellum.lz");

static const unsigned char sACatOfIllOmenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/a_cat_of_ill_omen.huff");
static const unsigned short sACatOfIllOmenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/a_cat_of_ill_omen.gbapal");
static const unsigned char sACatOfIllOmenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/a_cat_of_ill_omen.lz");

static const unsigned char sAmazonessBabyTigerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_baby_tiger.huff");
static const unsigned short sAmazonessBabyTigerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_baby_tiger.gbapal");
static const unsigned char sAmazonessBabyTigerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_baby_tiger.lz");

static const unsigned char sAmazonessPetLigerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_pet_liger.huff");
static const unsigned short sAmazonessPetLigerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_pet_liger.gbapal");
static const unsigned char sAmazonessPetLigerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_pet_liger.lz");

static const unsigned char sAmazonessSageBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_sage.huff");
static const unsigned short sAmazonessSageBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_sage.gbapal");
static const unsigned char sAmazonessSageMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_sage.lz");

static const unsigned char sAmazonessScoutsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_scouts.huff");
static const unsigned short sAmazonessScoutsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_scouts.gbapal");
static const unsigned char sAmazonessScoutsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_scouts.lz");

static const unsigned char sAmazonessFightingSpiritBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_fighting_spirit.huff");
static const unsigned short sAmazonessFightingSpiritBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_fighting_spirit.gbapal");
static const unsigned char sAmazonessFightingSpiritMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_fighting_spirit.lz");

static const unsigned char sAmazonessSpellcasterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_spellcaster.huff");
static const unsigned short sAmazonessSpellcasterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_spellcaster.gbapal");
static const unsigned char sAmazonessSpellcasterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_spellcaster.lz");

static const unsigned char sAnteBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ante.huff");
static const unsigned short sAnteBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ante.gbapal");
static const unsigned char sAnteMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ante.lz");

static const unsigned char sAquaJetBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/aqua_jet.huff");
static const unsigned short sAquaJetBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/aqua_jet.gbapal");
static const unsigned char sAquaJetMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/aqua_jet.lz");

static const unsigned char sAmazonessTraineeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/amazoness_trainee.huff");
static const unsigned short sAmazonessTraineeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/amazoness_trainee.gbapal");
static const unsigned char sAmazonessTraineeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/amazoness_trainee.lz");

static const unsigned char sAnOwlOfLuckBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/an_owl_of_luck.huff");
static const unsigned short sAnOwlOfLuckBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/an_owl_of_luck.gbapal");
static const unsigned char sAnOwlOfLuckMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/an_owl_of_luck.lz");

static const unsigned char sAtlanteanAttackSquadBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/atlantean_attack_squad.huff");
static const unsigned short sAtlanteanAttackSquadBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/atlantean_attack_squad.gbapal");
static const unsigned char sAtlanteanAttackSquadMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/atlantean_attack_squad.lz");

static const unsigned char sAtlanteanDragoonsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/atlantean_dragoons.huff");
static const unsigned short sAtlanteanDragoonsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/atlantean_dragoons.gbapal");
static const unsigned char sAtlanteanDragoonsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/atlantean_dragoons.lz");

static const unsigned char sAtlanteanHeavyInfantryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/atlantean_heavy_infantry.huff");
static const unsigned short sAtlanteanHeavyInfantryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/atlantean_heavy_infantry.gbapal");
static const unsigned char sAtlanteanHeavyInfantryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/atlantean_heavy_infantry.lz");

static const unsigned char sAtlanteanMarksmanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/atlantean_marksman.huff");
static const unsigned short sAtlanteanMarksmanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/atlantean_marksman.gbapal");
static const unsigned char sAtlanteanMarksmanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/atlantean_marksman.lz");

static const unsigned char sBeastKingBarbarosBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/beast_king_barbaros.huff");
static const unsigned short sBeastKingBarbarosBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/beast_king_barbaros.gbapal");
static const unsigned char sBeastKingBarbarosMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/beast_king_barbaros.lz");

static const unsigned char sChainsawInsectBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chainsaw_insect.huff");
static const unsigned short sChainsawInsectBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chainsaw_insect.gbapal");
static const unsigned char sChainsawInsectMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chainsaw_insect.lz");

static const unsigned char sCharmOfShabtiBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/charm_of_shabti.huff");
static const unsigned short sCharmOfShabtiBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/charm_of_shabti.gbapal");
static const unsigned char sCharmOfShabtiMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/charm_of_shabti.lz");

static const unsigned char sBazooTheSoulEaterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/bazoo_the_soul_eater.huff");
static const unsigned short sBazooTheSoulEaterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/bazoo_the_soul_eater.gbapal");
static const unsigned char sBazooTheSoulEaterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/bazoo_the_soul_eater.lz");

static const unsigned char sAshBlossomAndJoyousSpringBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ash_blossom_and_joyous_spring.huff");
static const unsigned short sAshBlossomAndJoyousSpringBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ash_blossom_and_joyous_spring.gbapal");
static const unsigned char sAshBlossomAndJoyousSpringMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ash_blossom_and_joyous_spring.lz");

static const unsigned char sDoubleCycloneBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/double_cyclone.huff");
static const unsigned short sDoubleCycloneBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/double_cyclone.gbapal");
static const unsigned char sDoubleCycloneMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/double_cyclone.lz");

static const unsigned char sForbiddenChaliceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/forbidden_chalice.huff");
static const unsigned short sForbiddenChaliceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/forbidden_chalice.gbapal");
static const unsigned char sForbiddenChaliceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/forbidden_chalice.lz");

static const unsigned char sForbiddenDressBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/forbidden_dress.huff");
static const unsigned short sForbiddenDressBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/forbidden_dress.gbapal");
static const unsigned char sForbiddenDressMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/forbidden_dress.lz");

static const unsigned char sForbiddenLanceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/forbidden_lance.huff");
static const unsigned short sForbiddenLanceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/forbidden_lance.gbapal");
static const unsigned char sForbiddenLanceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/forbidden_lance.lz");

static const unsigned char sDramaticRescueBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dramatic_rescue.huff");
static const unsigned short sDramaticRescueBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dramatic_rescue.gbapal");
static const unsigned char sDramaticRescueMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dramatic_rescue.lz");

static const unsigned char sForgottenTempleOfTheDeepBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/forgotten_temple_of_the_deep.huff");
static const unsigned short sForgottenTempleOfTheDeepBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/forgotten_temple_of_the_deep.gbapal");
static const unsigned char sForgottenTempleOfTheDeepMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/forgotten_temple_of_the_deep.lz");

static const unsigned char sClearViceDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/clear_vice_dragon.huff");
static const unsigned short sClearViceDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/clear_vice_dragon.gbapal");
static const unsigned char sClearViceDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/clear_vice_dragon.lz");

static const unsigned char sCyberneticMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cybernetic_magician.huff");
static const unsigned short sCyberneticMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cybernetic_magician.gbapal");
static const unsigned char sCyberneticMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cybernetic_magician.lz");

static const unsigned char sDarklordDesireBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/darklord_desire.huff");
static const unsigned short sDarklordDesireBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/darklord_desire.gbapal");
static const unsigned char sDarklordDesireMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/darklord_desire.lz");

static const unsigned char sDeepSeaDivaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/deep_sea_diva.huff");
static const unsigned short sDeepSeaDivaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/deep_sea_diva.gbapal");
static const unsigned char sDeepSeaDivaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/deep_sea_diva.lz");

static const unsigned char sDivinerOfTheHeraldBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/diviner_of_the_herald.huff");
static const unsigned short sDivinerOfTheHeraldBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/diviner_of_the_herald.gbapal");
static const unsigned char sDivinerOfTheHeraldMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/diviner_of_the_herald.lz");

static const unsigned char sElderEntityNordenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/elder_entity_norden.huff");
static const unsigned short sElderEntityNordenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/elder_entity_norden.gbapal");
static const unsigned char sElderEntityNordenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/elder_entity_norden.lz");

static const unsigned char sEnragedBattleOxBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/enraged_battle_ox.huff");
static const unsigned short sEnragedBattleOxBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/enraged_battle_ox.gbapal");
static const unsigned char sEnragedBattleOxMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/enraged_battle_ox.lz");

static const unsigned char sFogKingBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fog_king.huff");
static const unsigned short sFogKingBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fog_king.gbapal");
static const unsigned char sFogKingMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fog_king.lz");

static const unsigned char sGagagigoTheRisenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gagagigo_the_risen.huff");
static const unsigned short sGagagigoTheRisenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gagagigo_the_risen.gbapal");
static const unsigned char sGagagigoTheRisenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gagagigo_the_risen.lz");

static const unsigned char sGoldenHomunculusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/golden_homunculus.huff");
static const unsigned short sGoldenHomunculusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/golden_homunculus.gbapal");
static const unsigned char sGoldenHomunculusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/golden_homunculus.lz");

static const unsigned char sFusilierDragonTheDualModeBeastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/fusilier_dragon_the_dual_mode_beast.huff");
static const unsigned short sFusilierDragonTheDualModeBeastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/fusilier_dragon_the_dual_mode_beast.gbapal");
static const unsigned char sFusilierDragonTheDualModeBeastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/fusilier_dragon_the_dual_mode_beast.lz");

static const unsigned char sGamecialTheSeaTurtleKaijuBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gamecial_the_sea_turtle_kaiju.huff");
static const unsigned short sGamecialTheSeaTurtleKaijuBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gamecial_the_sea_turtle_kaiju.gbapal");
static const unsigned char sGamecialTheSeaTurtleKaijuMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gamecial_the_sea_turtle_kaiju.lz");

static const unsigned char sGravekeepersCannonholderBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_cannonholder.huff");
static const unsigned short sGravekeepersCannonholderBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_cannonholder.gbapal");
static const unsigned char sGravekeepersCannonholderMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_cannonholder.lz");

static const unsigned char sGravekeepersChiefBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_chief.huff");
static const unsigned short sGravekeepersChiefBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_chief.gbapal");
static const unsigned char sGravekeepersChiefMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_chief.lz");

static const unsigned char sGravekeepersCommandantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_commandant.huff");
static const unsigned short sGravekeepersCommandantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_commandant.gbapal");
static const unsigned char sGravekeepersCommandantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_commandant.lz");

static const unsigned char sGravekeepersCurseBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_curse.huff");
static const unsigned short sGravekeepersCurseBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_curse.gbapal");
static const unsigned char sGravekeepersCurseMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_curse.lz");

static const unsigned char sGravekeepersDescendantBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_descendant.huff");
static const unsigned short sGravekeepersDescendantBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_descendant.gbapal");
static const unsigned char sGravekeepersDescendantMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_descendant.lz");

static const unsigned char sGravekeepersGuardBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_guard.huff");
static const unsigned short sGravekeepersGuardBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_guard.gbapal");
static const unsigned char sGravekeepersGuardMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_guard.lz");

static const unsigned char sGravekeepersInscriptionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_inscription.huff");
static const unsigned short sGravekeepersInscriptionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_inscription.gbapal");
static const unsigned char sGravekeepersInscriptionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_inscription.lz");

static const unsigned char sGravekeepersPriestessBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_priestess.huff");
static const unsigned short sGravekeepersPriestessBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_priestess.gbapal");
static const unsigned char sGravekeepersPriestessMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_priestess.lz");

static const unsigned char sGravekeepersRecruiterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_recruiter.huff");
static const unsigned short sGravekeepersRecruiterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_recruiter.gbapal");
static const unsigned char sGravekeepersRecruiterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_recruiter.lz");

static const unsigned char sGravekeepersShamanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_shaman.huff");
static const unsigned short sGravekeepersShamanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_shaman.gbapal");
static const unsigned char sGravekeepersShamanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_shaman.lz");

static const unsigned char sGravekeepersSpearSoldierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_spear_soldier.huff");
static const unsigned short sGravekeepersSpearSoldierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_spear_soldier.gbapal");
static const unsigned char sGravekeepersSpearSoldierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_spear_soldier.lz");

static const unsigned char sGravekeepersSpyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_spy.huff");
static const unsigned short sGravekeepersSpyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_spy.gbapal");
static const unsigned char sGravekeepersSpyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_spy.lz");

static const unsigned char sGravekeepersSteleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_stele.huff");
static const unsigned short sGravekeepersSteleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_stele.gbapal");
static const unsigned char sGravekeepersSteleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_stele.lz");

static const unsigned char sGravekeepersTrapBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_trap.huff");
static const unsigned short sGravekeepersTrapBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_trap.gbapal");
static const unsigned char sGravekeepersTrapMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_trap.lz");

static const unsigned char sGravekeepersVassalBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_vassal.huff");
static const unsigned short sGravekeepersVassalBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_vassal.gbapal");
static const unsigned char sGravekeepersVassalMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_vassal.lz");

static const unsigned char sHalfCounterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/half_counter.huff");
static const unsigned short sHalfCounterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/half_counter.gbapal");
static const unsigned char sHalfCounterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/half_counter.lz");

static const unsigned char sInfectedMailBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/infected_mail.huff");
static const unsigned short sInfectedMailBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/infected_mail.gbapal");
static const unsigned char sInfectedMailMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/infected_mail.lz");

static const unsigned char sInfernoFireBlastBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/inferno_fire_blast.huff");
static const unsigned short sInfernoFireBlastBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/inferno_fire_blast.gbapal");
static const unsigned char sInfernoFireBlastMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/inferno_fire_blast.lz");

static const unsigned char sInfernoTempestBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/inferno_tempest.huff");
static const unsigned short sInfernoTempestBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/inferno_tempest.gbapal");
static const unsigned char sInfernoTempestMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/inferno_tempest.lz");

static const unsigned char sLemuriaTheForgottenCityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lemuria_the_forgotten_city.huff");
static const unsigned short sLemuriaTheForgottenCityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lemuria_the_forgotten_city.gbapal");
static const unsigned char sLemuriaTheForgottenCityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lemuria_the_forgotten_city.lz");

static const unsigned char sHeliosDuoMegistusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/helios_duo_megistus.huff");
static const unsigned short sHeliosDuoMegistusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/helios_duo_megistus.gbapal");
static const unsigned char sHeliosDuoMegistusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/helios_duo_megistus.lz");

static const unsigned char sHeliosThePrimordialSunBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/helios_the_primordial_sun.huff");
static const unsigned short sHeliosThePrimordialSunBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/helios_the_primordial_sun.gbapal");
static const unsigned char sHeliosThePrimordialSunMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/helios_the_primordial_sun.lz");

static const unsigned char sHeliosTriceMegistusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/helios_trice_megistus.huff");
static const unsigned short sHeliosTriceMegistusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/helios_trice_megistus.gbapal");
static const unsigned char sHeliosTriceMegistusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/helios_trice_megistus.lz");

static const unsigned char sLadyOfDBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lady_of_d.huff");
static const unsigned short sLadyOfDBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lady_of_d.gbapal");
static const unsigned char sLadyOfDMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lady_of_d.lz");

static const unsigned char sLevelEaterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/level_eater.huff");
static const unsigned short sLevelEaterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/level_eater.gbapal");
static const unsigned char sLevelEaterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/level_eater.lz");

static const unsigned char sLightrayDaedalusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lightray_daedalus.huff");
static const unsigned short sLightrayDaedalusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lightray_daedalus.gbapal");
static const unsigned char sLightrayDaedalusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lightray_daedalus.lz");

static const unsigned char sLightrayGearfriedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lightray_gearfried.huff");
static const unsigned short sLightrayGearfriedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lightray_gearfried.gbapal");
static const unsigned char sLightrayGearfriedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lightray_gearfried.lz");

static const unsigned char sGravekeepersVisionaryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_visionary.huff");
static const unsigned short sGravekeepersVisionaryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_visionary.gbapal");
static const unsigned char sGravekeepersVisionaryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_visionary.lz");

static const unsigned char sGravekeepersWatcherBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/gravekeepers_watcher.huff");
static const unsigned short sGravekeepersWatcherBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/gravekeepers_watcher.gbapal");
static const unsigned char sGravekeepersWatcherMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/gravekeepers_watcher.lz");

static const unsigned char sMasterHyperionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/master_hyperion.huff");
static const unsigned short sMasterHyperionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/master_hyperion.gbapal");
static const unsigned char sMasterHyperionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/master_hyperion.lz");

static const unsigned char sMezukiBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mezuki.huff");
static const unsigned short sMezukiBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mezuki.gbapal");
static const unsigned char sMezukiMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mezuki.lz");

static const unsigned char sNecrofaceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/necroface.huff");
static const unsigned short sNecrofaceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/necroface.gbapal");
static const unsigned char sNecrofaceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/necroface.lz");

static const unsigned char sMorayOfGreedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/moray_of_greed.huff");
static const unsigned short sMorayOfGreedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/moray_of_greed.gbapal");
static const unsigned char sMorayOfGreedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/moray_of_greed.lz");

static const unsigned char sOilBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/oil.huff");
static const unsigned short sOilBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/oil.gbapal");
static const unsigned char sOilMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/oil.lz");

static const unsigned char sOneDayOfPeaceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/one_day_of_peace.huff");
static const unsigned short sOneDayOfPeaceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/one_day_of_peace.gbapal");
static const unsigned char sOneDayOfPeaceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/one_day_of_peace.lz");

static const unsigned char sPotOfAvariceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/pot_of_avarice.huff");
static const unsigned short sPotOfAvariceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/pot_of_avarice.gbapal");
static const unsigned char sPotOfAvariceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/pot_of_avarice.lz");

static const unsigned char sReasoningBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/reasoning.huff");
static const unsigned short sReasoningBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/reasoning.gbapal");
static const unsigned char sReasoningMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/reasoning.lz");

static const unsigned char sNumber39UtopiaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/number_39_utopia.huff");
static const unsigned short sNumber39UtopiaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/number_39_utopia.gbapal");
static const unsigned char sNumber39UtopiaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/number_39_utopia.lz");

static const unsigned char sOceanDragonLordNeoDaedalusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ocean_dragon_lord_neo_daedalus.huff");
static const unsigned short sOceanDragonLordNeoDaedalusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ocean_dragon_lord_neo_daedalus.gbapal");
static const unsigned char sOceanDragonLordNeoDaedalusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ocean_dragon_lord_neo_daedalus.lz");

static const unsigned char sPoseidraTheAtlanteanDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/poseidra_the_atlantean_dragon.huff");
static const unsigned short sPoseidraTheAtlanteanDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/poseidra_the_atlantean_dragon.gbapal");
static const unsigned char sPoseidraTheAtlanteanDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/poseidra_the_atlantean_dragon.lz");

static const unsigned char sMaxxCBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/maxx_c.huff");
static const unsigned short sMaxxCBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/maxx_c.gbapal");
static const unsigned char sMaxxCMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/maxx_c.lz");

static const unsigned char sObliterateBlazeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/obliterate_blaze.huff");
static const unsigned short sObliterateBlazeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/obliterate_blaze.gbapal");
static const unsigned char sObliterateBlazeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/obliterate_blaze.lz");

static const unsigned char sQueensPawnBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/queens_pawn.huff");
static const unsigned short sQueensPawnBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/queens_pawn.gbapal");
static const unsigned char sQueensPawnMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/queens_pawn.lz");

static const unsigned char sRiteOfSpiritBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/rite_of_spirit.huff");
static const unsigned short sRiteOfSpiritBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/rite_of_spirit.gbapal");
static const unsigned char sRiteOfSpiritMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/rite_of_spirit.lz");

static const unsigned char sSoulLevyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/soul_levy.huff");
static const unsigned short sSoulLevyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/soul_levy.gbapal");
static const unsigned char sSoulLevyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/soul_levy.lz");

static const unsigned char sRoyalTributeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/royal_tribute.huff");
static const unsigned short sRoyalTributeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/royal_tribute.gbapal");
static const unsigned char sRoyalTributeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/royal_tribute.lz");

static const unsigned char sSalvageBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/salvage.huff");
static const unsigned short sSalvageBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/salvage.gbapal");
static const unsigned char sSalvageMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/salvage.lz");

static const unsigned char sShardOfGreedBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shard_of_greed.huff");
static const unsigned short sShardOfGreedBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shard_of_greed.gbapal");
static const unsigned char sShardOfGreedMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shard_of_greed.lz");

static const unsigned char sSurfaceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/surface.huff");
static const unsigned short sSurfaceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/surface.gbapal");
static const unsigned char sSurfaceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/surface.lz");

static const unsigned char sSilentSwordsmanLv3BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/silent_swordsman_lv3.huff");
static const unsigned short sSilentSwordsmanLv3BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/silent_swordsman_lv3.gbapal");
static const unsigned char sSilentSwordsmanLv3MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/silent_swordsman_lv3.lz");

static const unsigned char sSilentSwordsmanLv5BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/silent_swordsman_lv5.huff");
static const unsigned short sSilentSwordsmanLv5BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/silent_swordsman_lv5.gbapal");
static const unsigned char sSilentSwordsmanLv5MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/silent_swordsman_lv5.lz");

static const unsigned char sSilentSwordsmanLv7BigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/silent_swordsman_lv7.huff");
static const unsigned short sSilentSwordsmanLv7BigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/silent_swordsman_lv7.gbapal");
static const unsigned char sSilentSwordsmanLv7MiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/silent_swordsman_lv7.lz");

static const unsigned char sSoulAbsorbingBoneTowerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/soul_absorbing_bone_tower.huff");
static const unsigned short sSoulAbsorbingBoneTowerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/soul_absorbing_bone_tower.gbapal");
static const unsigned char sSoulAbsorbingBoneTowerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/soul_absorbing_bone_tower.lz");

static const unsigned char sSpinedGillmanBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/spined_gillman.huff");
static const unsigned short sSpinedGillmanBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/spined_gillman.gbapal");
static const unsigned char sSpinedGillmanMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/spined_gillman.lz");

static const unsigned char sSubstitoadBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/substitoad.huff");
static const unsigned short sSubstitoadBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/substitoad.gbapal");
static const unsigned char sSubstitoadMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/substitoad.lz");

static const unsigned char sTheAgentOfDestructionVenusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_agent_of_destruction_venus.huff");
static const unsigned short sTheAgentOfDestructionVenusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_agent_of_destruction_venus.gbapal");
static const unsigned char sTheAgentOfDestructionVenusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_agent_of_destruction_venus.lz");

static const unsigned char sTheAgentOfEntropyUranusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_agent_of_entropy_uranus.huff");
static const unsigned short sTheAgentOfEntropyUranusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_agent_of_entropy_uranus.gbapal");
static const unsigned char sTheAgentOfEntropyUranusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_agent_of_entropy_uranus.lz");

static const unsigned char sTheAgentOfMiraclesJupiterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_agent_of_miracles_jupiter.huff");
static const unsigned short sTheAgentOfMiraclesJupiterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_agent_of_miracles_jupiter.gbapal");
static const unsigned char sTheAgentOfMiraclesJupiterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_agent_of_miracles_jupiter.lz");

static const unsigned char sTheSacredWatersInTheSkyBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_sacred_waters_in_the_sky.huff");
static const unsigned short sTheSacredWatersInTheSkyBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_sacred_waters_in_the_sky.gbapal");
static const unsigned char sTheSacredWatersInTheSkyMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_sacred_waters_in_the_sky.lz");

static const unsigned char sTwisterBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/twister.huff");
static const unsigned short sTwisterBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/twister.gbapal");
static const unsigned char sTwisterMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/twister.lz");

static const unsigned char sTheCalculatorBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_calculator.huff");
static const unsigned short sTheCalculatorBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_calculator.gbapal");
static const unsigned char sTheCalculatorMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_calculator.lz");

static const unsigned char sThunderEndDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/thunder_end_dragon.huff");
static const unsigned short sThunderEndDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/thunder_end_dragon.gbapal");
static const unsigned char sThunderEndDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/thunder_end_dragon.lz");

static const unsigned char sToadallyAwesomeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/toadally_awesome.huff");
static const unsigned short sToadallyAwesomeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/toadally_awesome.gbapal");
static const unsigned char sToadallyAwesomeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/toadally_awesome.lz");

static const unsigned char sTreebornFrogBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/treeborn_frog.huff");
static const unsigned short sTreebornFrogBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/treeborn_frog.gbapal");
static const unsigned char sTreebornFrogMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/treeborn_frog.lz");

static const unsigned char sTroopDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/troop_dragon.huff");
static const unsigned short sTroopDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/troop_dragon.gbapal");
static const unsigned char sTroopDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/troop_dragon.lz");

static const unsigned char sTualatinBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/tualatin.huff");
static const unsigned short sTualatinBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/tualatin.gbapal");
static const unsigned char sTualatinMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/tualatin.lz");

static const unsigned char sVictoriaBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/victoria.huff");
static const unsigned short sVictoriaBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/victoria.gbapal");
static const unsigned char sVictoriaMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/victoria.lz");

static const unsigned char sWarmWormBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/warm_worm.huff");
static const unsigned short sWarmWormBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/warm_worm.gbapal");
static const unsigned char sWarmWormMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/warm_worm.lz");

static const unsigned char sWhiteHornedDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/white_horned_dragon.huff");
static const unsigned short sWhiteHornedDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/white_horned_dragon.gbapal");
static const unsigned char sWhiteHornedDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/white_horned_dragon.lz");

static const unsigned char sZeradiasHeraldOfHeavenBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/zeradias_herald_of_heaven.huff");
static const unsigned short sZeradiasHeraldOfHeavenBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/zeradias_herald_of_heaven.gbapal");
static const unsigned char sZeradiasHeraldOfHeavenMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/zeradias_herald_of_heaven.lz");

static const unsigned char sTheAgentOfMysteruEarthBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_agent_of_mysteru_earth.huff");
static const unsigned short sTheAgentOfMysteruEarthBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_agent_of_mysteru_earth.gbapal");
static const unsigned char sTheAgentOfMysteruEarthMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_agent_of_mysteru_earth.lz");

const unsigned char *gCardArts_Hook[] APPEND_RODATA = {
  [0x00AE] = sSenjuOfTheThousandHandsBigArt,
  [0x0137] = sBlackPendantBigArt,
  [0x020B] = sTheBistroButcherBigArt,
  [0x0321] = sSorcererOfDarkMagicBigArt,
  [0x0322] = sDeckDestructionVirusBigArt,
  [0x0323] = sMagiciansValkyriaBigArt,
  [0x0324] = sBlueEyesShiningDragonBigArt,
  [0x0325] = sPaladinOfWhiteDragonBigArt,
  [0x0326] = sCardOfDemiseBigArt,
  [0x0327] = sCardOfSanctityBigArt,
  [0x0328] = sShieldAndSwordBigArt,
  [0x0329] = sBlueEyesChaosMaxDragonBigArt,
  [0x032A] = sChainEnergyBigArt,
  [0x032B] = sSpellCancellerBigArt,
  [0x032C] = sExchangeBigArt,
  [0x032D] = sCopycatBigArt,
  [0x032E] = sMagePowerBigArt,
  [0x032F] = sKaibamanBigArt,
  [0x0330] = sUltimateOfferingBigArt,
  [0x0331] = sUnitedWeStandBigArt,
  [0x0332] = sWaveMotionCannonBigArt,
  [0x0333] = sStJoanBigArt,
  [0x0334] = sPyramidOfLightBigArt,
  [0x0335] = sSoulExchangeBigArt,
  [0x0336] = sMysticalSpaceTyphoonBigArt,
  [0x0337] = sRareMetalDragonBigArt,
  [0x0338] = sDoubleSummonBigArt,
  [0x0339] = sObnoxiousCelticGuardianBigArt,
  [0x033A] = sMaskOfRestrictBigArt,
  [0x033B] = sFairyBoxBigArt,
  [0x033C] = sCostDownBigArt,
  [0x033D] = sAncientRulesBigArt,
  [0x033E] = sMagicJammerBigArt,
  [0x033F] = sSealOfOrichalcosBigArt,
  [0x0340] = sFamiliarKnightBigArt,
  [0x0341] = sRiryokuBigArt,
  [0x0342] = sSpearDragonBigArt,
  [0x0343] = sSagesStoneBigArt,
  [0x0344] = sBowganianBigArt,
  [0x0345] = sDarkMagicCurtainBigArt,
  [0x0346] = sCatsEarTribeBigArt,
  [0x0347] = sCureMermaidBigArt,
  [0x0348] = sDesKoalaBigArt,
  [0x0349] = sSkillDrainBigArt,
  [0x034A] = sGuardianTreasureBigArt,
  [0x034B] = sJarOfGreedBigArt,
  [0x034C] = sMadSwordBeastBigArt,
  [0x034D] = sOjamaTrioBigArt,
  [0x034E] = sLusterDragonBigArt,
  [0x034F] = sMysticalShineBallBigArt,
  [0x0350] = sGoblinThiefBigArt,
  [0x0351] = sHayabusaKnightBigArt,
  [0x0352] = sMagicCylinderBigArt,
  [0x0353] = sBlockAttackBigArt,
  [0x0354] = sDelinquentDuoBigArt,
  [0x0355] = sDrainingShieldBigArt,
  [0x0356] = sMeteorOfDestructionBigArt,
  [0x0357] = sTollBigArt,
  [0x0358] = sRainOfMercyBigArt,
  [0x0359] = sSolarFlareDragonBigArt,
  [0x035A] = sYataGarasuBigArt,
  [0x035B] = sUpstartGoblinBigArt,
  [0x035C] = sNegateAttackBigArt,
  [0x035D] = sReloadBigArt,
  [0x035E] = sMaraudingCaptainBigArt,
  [0x035F] = sSecretBarrelBigArt,
  [0x0360] = sRobbinGoblinBigArt,
  [0x0361] = sRobbinZombieBigArt,
  [0x0362] = sCallOfTheHauntedBigArt,
  [0x0363] = sKaiserGliderBigArt,
  [0x0364] = sPiranhaArmyBigArt,
  [0x0365] = sMoisterCreatureBigArt,
  [0x0366] = sWhiteMagicianPikeruBigArt,
  [0x0367] = sEbonMagicianCurranBigArt,
  [0x0368] = sWeatherReportBigArt,
  [0x0369] = sWarriorOfZeraBigArt,
  [0x036A] = sTimeSealBigArt,
  [0x036B] = sThousandEnergyBigArt,
  [0x036C] = sTheDarkDoorBigArt,
  [0x036D] = sSwiftGaiaTheFierceKnightBigArt,
  [0x036E] = sSelfDestructButtonBigArt,
  [0x036F] = sSkullInvitationBigArt,
  [0x0370] = sNightmareHorseBigArt,
  [0x0371] = sVampireBabyBigArt,
  [0x0372] = sTheForcefulSentryBigArt,
  [0x0373] = sTerrorkingSalmonBigArt,
  [0x0374] = sSasukeSamuraiBigArt,
  [0x0375] = sMaryokutaiBigArt,
  [0x0376] = sMermaidKnightBigArt,
  [0x0377] = sMefistTheInfernalGeneralBigArt,
  [0x0378] = sGuardianAngelJoanBigArt,
  [0x0379] = sPetenTheDarkClownBigArt,
  [0x037A] = sLimiterRemovalBigArt,
  [0x037B] = sJustDesertsBigArt,
  [0x037C] = sGilasaurusBigArt,
  [0x037D] = sGravityBindBigArt,
  [0x037E] = sGiftOfTheMysticalElfBigArt,
  [0x037F] = sRecklessGreedBigArt,
  [0x0380] = sAirknightParshathBigArt,
  [0x0381] = sAmphibiousBugrothMk3BigArt,
  [0x0382] = sBlackTyrannoBigArt,
  [0x0383] = sTheAgentOfCreationVenusBigArt,
  [0x0384] = sBlastingTheRuinsBigArt,
  [0x0385] = sCurseOfDarknessBigArt,
  [0x0386] = sCoffinSellerBigArt,
  [0x0387] = sCardDestructionBigArt,
  [0x0388] = sDarkRoomOfNightmareBigArt,
  [0x0389] = sDarkDriceratopsBigArt,
  [0x038A] = sGracefulCharityBigArt,
  [0x038B] = sGreatMajuGarzettBigArt,
  [0x038C] = sTrianglePowerBigArt,
  [0x038D] = sTwinSwordsOfFlashingLightTryceBigArt,
  [0x038E] = sThousandKnivesBigArt,
  [0x038F] = sSoulTakerBigArt,
  [0x0390] = sSolarRayBigArt,
  [0x0391] = sSolemnWishesBigArt,
  [0x0392] = sStealthBirdBigArt,
  [0x0393] = sNeedleBurrowerBigArt,
  [0x0394] = sKa2DesScissorsBigArt,
  [0x0395] = sImperialOrderBigArt,
  [0x0396] = sGrenMajuDaEizaBigArt,
  [0x0397] = sRoyalDecreeBigArt,
  [0x0398] = sReaperOnTheNightmareBigArt,
  [0x0399] = sNegativeEnergyBigArt,
  [0x039A] = sMatazaTheZapperBigArt,
  [0x039B] = sDoubleCostonBigArt,
  [0x039C] = sPreciousCardsFromBeyondBigArt,
  [0x039D] = sTyrantDragonBigArt,
  [0x039E] = sFinalCountdownBigArt,
  [0x039F] = sAbsorbingKidFromTheSkyBigArt,
  [0x03A0] = sArsenalBugBigArt,
  [0x03A1] = sBurningLandBigArt,
  [0x03A2] = sBattleFootballerBigArt,
  [0x03A3] = sDancingFairyBigArt,
  [0x03A4] = sSpiritOfTheBreezeBigArt,
  [0x03A5] = sDropOffBigArt,
  [0x03A6] = sGoblinKingBigArt,
  [0x03A7] = sGranadoraBigArt,
  [0x03A8] = sHyperHammerheadBigArt,
  [0x03A9] = sGyakuGirePandaBigArt,
  [0x03AA] = sGracefulDiceBigArt,
  [0x03AB] = sBerserkGorillaBigArt,
  [0x03AC] = sChaosGreedBigArt,
  [0x03AD] = sBookOfMoonBigArt,
  [0x03AE] = sBurningAlgaeBigArt,
  [0x03AF] = sDarklordMarieBigArt,
  [0x03B0] = sFenrirBigArt,
  [0x03B1] = sMagicalMerchantBigArt,
  [0x03B2] = sRaregoldArmorBigArt,
  [0x03B3] = sSpiritReaperBigArt,
  [0x03B4] = sThunderCrashBigArt,
  [0x03B5] = sTorpedoFishBigArt,
  [0x03B6] = sSevenToolsOfTheBanditBigArt,
  [0x03B7] = sRivalryOfWarlordsBigArt,
  [0x03B8] = sRingOfDestructionBigArt,
  [0x03B9] = sSasukeSamurai2BigArt,
  [0x03BA] = sSasukeSamurai3BigArt,
  [0x03BB] = sServantOfCatabolismBigArt,
  [0x03BC] = sManThroTroBigArt,
  [0x03BD] = sLevelLimitAreaBBigArt,
  [0x03BE] = sSpiritRyuBigArt,
  [0x03BF] = sAmazonessTigerBigArt,
  [0x03C0] = sBlastHeldByATributeBigArt,
  [0x03C1] = sDDWarriorBigArt,
  [0x03C2] = sConfiscationBigArt,
  [0x03C3] = sBreakerTheMagicalWarriorBigArt,
  [0x03C4] = sDesKangarooBigArt,
  [0x03C5] = sDrillagoBigArt,
  [0x03C6] = sDarkSnakeSyndromeBigArt,
  [0x03C7] = sJarRobberBigArt,
  [0x03C8] = sGravekeepersServantBigArt,
  [0x03C9] = sDiceJarBigArt,
  [0x03CA] = sKnightsTitleBigArt,
  [0x03CB] = sJowlsOfDarkDemiseBigArt,
  [0x03CC] = sKishidoSpiritBigArt,
  [0x03CD] = sPossessedDarkSoulBigArt,
  [0x03CE] = sRoyalKnightBigArt,
  [0x03CF] = sTheThingInTheCraterBigArt,
  [0x03D0] = sCreatureSwapBigArt,
  [0x03D1] = sLesserFiendBigArt,
  [0x03D2] = sSpiritOfThePotOfGreedBigArt,
  [0x03D3] = sZaborgTheThunderMonarchBigArt,
  [0x03D4] = sBottomlessShiftingSandBigArt,
  [0x03D5] = sFirePrincessBigArt,
  [0x03D6] = sInvaderOfTheThroneBigArt,
  [0x03D7] = sTheFluteOfSummoningDragonBigArt,
  [0x03D8] = sSpiritCallerBigArt,
  [0x03D9] = sVengefulBogSpiritBigArt,
  [0x03DA] = sWallOfRevealingLightBigArt,
  [0x03DB] = sWorldSuppressionBigArt,
  [0x03DC] = sRyuKishinClownBigArt,
  [0x03DD] = sDarkDustSpiritBigArt,
  [0x03DE] = sGhostKnightOfJackalBigArt,
  [0x03DF] = sKaiserColosseumBigArt,
  [0x03E0] = sNightmareWheelBigArt,
  [0x03E1] = sMirrorWallBigArt,
  [0x03E2] = sMajuGarzettBigArt,
  [0x03E3] = sDustTornadoBigArt,
  [0x03E4] = sEctoplasmerBigArt,
  [0x03E5] = sLeviaDragonDaedalusBigArt,
  [0x03E6] = sThebanNightmareBigArt,
  [0x03E7] = sBigBangShotBigArt,
  [0x03E8] = sPolymerizationBigArt,
  [0x03E9] = sCyberDragonBigArt,
  [0x03EA] = sCyberTwinDragonBigArt,
  [0x03EB] = sCyberEndDragonBigArt,
  [0x03EC] = sCaiusTheShadowMonarchBigArt,
  [0x03ED] = sMobiusTheFrostMonarchBigArt,
  [0x03EE] = sProtoCyberDragonBigArt,
  [0x03EF] = sAmazonessArcherBigArt,
  [0x03F0] = sElementalHeroAvianBigArt,
  [0x03F1] = sElementalHeroBurstinatrixBigArt,
  [0x03F2] = sElementalHeroSparkmanBigArt,
  [0x03F3] = sElementalHeroBubblemanBigArt,
  [0x03F4] = sElementalHeroWildheartBigArt,
  [0x03F5] = sElementalHeroBladedgeBigArt,
  [0x03F6] = sElementalHeroClaymanBigArt,
  [0x03F7] = sElementalHeroMudballmanBigArt,
  [0x03F8] = sHarpieLady1BigArt,
  [0x03F9] = sHarpieLady2BigArt,
  [0x03FA] = sHarpieLady3BigArt,
  [0x03FB] = sSpellEconomicsBigArt,
  [0x03FC] = sTheSanctuaryInTheSkyBigArt,
  [0x03FD] = sMirrorForceBigArt,
  [0x03FE] = sLevelLimitAreaABigArt,
  [0x03FF] = sBlueEyesChaosDragonBigArt,
  [0x0400] = sBlowbackDragonBigArt,
  [0x0401] = sChaosCommandMagicianBigArt,
  [0x0402] = sBookOfLifeBigArt,
  [0x0403] = sBookOfTaiyouBigArt,
  [0x0404] = sDeFusionBigArt,
  [0x0405] = sDiffusionWaveMotionBigArt,
  [0x0406] = sAutonomousActionUnitBigArt,
  [0x0407] = sElementalHeroRampartBlasterBigArt,
  [0x0408] = sALegendaryOceanBigArt,
  [0x0409] = sDarkMagicianOfChaosBigArt,
  [0x040A] = sDedicationThroughLightAndDarknessBigArt,
  [0x040B] = sElementalHeroSteamHealerBigArt,
  [0x040C] = sElementalHeroPhoenixEnforcerBigArt,
  [0x040D] = sElementalHeroShiningPhoenixEnforcerBigArt,
  [0x040E] = sElementalHeroFlameWingmanBigArt,
  [0x040F] = sElementalHeroShiningFlareWingmanBigArt,
  [0x0410] = sElementalHeroTempestBigArt,
  [0x0411] = sElementalHeroWildedgeBigArt,
  [0x0412] = sElementalHeroThunderGiantBigArt,
  [0x0413] = sElementalHeroMarinerBigArt,
  [0x0414] = sElementalHeroElectrumBigArt,
  [0x0415] = sElementalHeroNecroshadeBigArt,
  [0x0416] = sMiracleFusionBigArt,
  [0x0417] = sTheAgentOfForceMarsBigArt,
  [0x0418] = sChaosEmperorDragonEnvoyOfTheEndBigArt,
  [0x0419] = sBlackLusterSoldierEnvoyOfTheBeginningBigArt,
  [0x041A] = sElementalHeroNeosBigArt,
  [0x041B] = sElementalHeroWoodsmanBigArt,
  [0x041C] = sElementalHeroOceanBigArt,
  [0x041D] = sElementalHeroHeatBigArt,
  [0x041E] = sElementalHeroLadyHeatBigArt,
  [0x041F] = sElementalHeroNeosAliusBigArt,
  [0x0420] = sElementalHeroGreatTornadoBigArt,
  [0x0421] = sElementalHeroTerraFirmaBigArt,
  [0x0422] = sElementalHeroKnospeBigArt,
  [0x0423] = sElementalHeroPoisonRoseBigArt,
  [0x0424] = sElementalHeroAbsoluteZeroBigArt,
  [0x0425] = sElementalHeroWildWingmanBigArt,
  [0x0426] = sElementalHeroVolticBigArt,
  [0x0427] = sElementalHeroFlashBigArt,
  [0x0428] = sElementalHeroGaiaBigArt,
  [0x0429] = sElementalHeroEscuridaoBigArt,
  [0x042A] = sElementalHeroTheShiningBigArt,
  [0x042B] = sElementalHeroInfernoBigArt,
  [0x042C] = sElementalHeroNecroidShamanBigArt,
  [0x042D] = sElementalHeroPlasmaViceBigArt,
  [0x042E] = sFusionRecoveryBigArt,
  [0x042F] = sSkyscraperBigArt,
  [0x0430] = sHHeatedHeartBigArt,
  [0x0431] = sEEmergencyCallBigArt,
  [0x0432] = sRRighteousJusticeBigArt,
  [0x0433] = sOOversoulBigArt,
  [0x0434] = sFutureFusionBigArt,
  [0x0435] = sElementalHeroCaptainGoldBigArt,
  [0x0436] = sElementalHeroIceEdgeBigArt,
  [0x0437] = sElementalHeroBlazemanBigArt,
  [0x0438] = sElementalHeroStratosBigArt,
  [0x0439] = sChimeratechOverdragonBigArt,
  [0x043A] = sCyberneticFusionSupportBigArt,
  [0x043B] = sOverloadFusionBigArt,
  [0x043C] = sPowerBondBigArt,
  [0x043D] = sFusionSageBigArt,
  [0x043E] = sLyriluscIndependentNightingaleBigArt,
  [0x043F] = sTheTyrantNeptuneBigArt,
  [0x0440] = sTheSplendidVenusBigArt,
  [0x0441] = sTheBigSaturnBigArt,
  [0x0442] = sTheTripperMercuryBigArt,
  [0x0443] = sTheGrandJupiterBigArt,
  [0x0444] = sTheDespairUranusBigArt,
  [0x0445] = sTheBlazingMarsBigArt,
  [0x0446] = sTheSuppressionPlutoBigArt,
  [0x0447] = sTheSupremacySunBigArt,
  [0x0448] = sMightyAngelVirchBigArt,
  [0x0449] = sTinyAngelBigArt,
  [0x044A] = sZerielBigArt,
  [0x044B] = sShatielBigArt,
  [0x044C] = sSeraphimBlasterBigArt,
  [0x044D] = sIofielBigArt,
  [0x044E] = sArchlordKristyaBigArt,
  [0x044F] = sTethysGoddessOfLightBigArt,
  [0x0450] = sAthenaBigArt,
  [0x0451] = sValhallaHallOfTheFallenBigArt,
  [0x0452] = sAngelsTearBigArt,
  [0x0453] = sDivineSanctuaryBigArt,
  [0x0454] = sCourtOfJusticeBigArt,
  [0x0455] = sHecatriceBigArt,
  [0x0456] = sPrematureBurialBigArt,
  [0x0457] = sYubelBigArt,
  [0x0458] = sYubelTerrorIncarnateBigArt,
  [0x0459] = sYubelTheUltimateNightmareBigArt,
  [0x045A] = sTheTrickyBigArt,
  [0x045B] = sTheWickedDreadrootBigArt,
  [0x045C] = sTheWickedEraserBigArt,
  [0x045D] = sTheWickedAvatarBigArt,
  [0x045E] = sTributeDollBigArt,
  [0x045F] = sTradeInBigArt,
  [0x0460] = sCyberBarrierDragonBigArt,
  [0x0461] = sCyberLaserDragonBigArt,
  [0x0462] = sDarkEndDragonBigArt,
  [0x0463] = sLightEndDragonBigArt,
  [0x0464] = sDarkArmedDragonBigArt,
  [0x0465] = sAHeroEmergesBigArt,
  [0x0466] = sAHeroLivesBigArt,
  [0x0467] = sAWingbeatOfGiantDragonBigArt,
  [0x0468] = sAllureOfDarknessBigArt,
  [0x0469] = sAmuletDragonBigArt,
  [0x046A] = sAndroSphinxBigArt,
  [0x046B] = sAntiSpellFragranceBigArt,
  [0x046C] = sAppropriateBigArt,
  [0x046D] = sApprenticeIllusionMagicianBigArt,
  [0x046E] = 0,
  [0x046F] = sAttackGuidanceArmorBigArt,
  [0x0470] = sAttackReflectorUnitBigArt,
  [0x0471] = sBackupSquadBigArt,
  [0x0472] = sArmageddonKnightBigArt,
  [0x0473] = sArmedDragonLv3BigArt,
  [0x0474] = sArmedDragonLv5BigArt,
  [0x0475] = sArmedDragonLv7BigArt,
  [0x0476] = sArmedDragonLv10BigArt,
  [0x0477] = sAttackAndReceiveBigArt,
  [0x0478] = sBackfireBigArt,
  [0x0479] = sHamonLordOfStrikingThunderBigArt,
  [0x047A] = sUriaLordOfSearingFlamesBigArt,
  [0x047B] = sRavielLordOfPhantasmsBigArt,
  [0x047C] = sBerserkerSoulBigArt,
  [0x047D] = sBirdfaceBigArt,
  [0x047E] = sBubbleBlasterBigArt,
  [0x047F] = sBurdenOfTheMightyBigArt,
  [0x0480] = sCallOfTheMummyBigArt,
  [0x0481] = sCannonballSpearShellfishBigArt,
  [0x0482] = sCelestialSwordEatosBigArt,
  [0x0483] = sChaosFormBigArt,
  [0x0484] = sChickenGameBigArt,
  [0x0485] = sChimeratechFortressDragonBigArt,
  [0x0486] = sChimeratechMegafleetDragonBigArt,
  [0x0487] = sChimeratechRampageDragonBigArt,
  [0x0488] = sClockTowerPrisonBigArt,
  [0x0489] = sColdWaveBigArt,
  [0x048A] = sContinuousDestructionPunchBigArt,
  [0x048B] = sCyberEltaninBigArt,
  [0x048C] = sCyberKirinBigArt,
  [0x048D] = sCyberPhoenixBigArt,
  [0x048E] = sCyberValleyBigArt,
  [0x048F] = sCyberneticZoneBigArt,
  [0x0490] = sDTacticsBigArt,
  [0x0491] = sDTimeBigArt,
  [0x0492] = sDamagePolarizerBigArt,
  [0x0493] = sDBurstBigArt,
  [0x0494] = sDForceBigArt,
  [0x0495] = sDarkBladeTheDragonKnightBigArt,
  [0x0496] = sDarkGrepherBigArt,
  [0x0497] = sDarkMagicianGirlTheDragonKnightBigArt,
  [0x0498] = sDarklordNurseReficuleBigArt,
  [0x0499] = sDarknessNeosphereBigArt,
  [0x049A] = sDarkCityAtMidnightBigArt,
  [0x049B] = sDarkMagicianTheDragonKnightBigArt,
  [0x049C] = sDecoyDragonBigArt,
  [0x049D] = sDesCounterblowBigArt,
  [0x049E] = sDespairFromTheDarkBigArt,
  [0x049F] = sDestinyDrawBigArt,
  [0x04A0] = sDestinyEndDragoonBigArt,
  [0x04A1] = sDestinyHeroCaptainTenaciousBigArt,
  [0x04A2] = sDestinyHeroDasherBigArt,
  [0x04A3] = sDestinyHeroDefenderBigArt,
  [0x04A4] = sDestinyHeroDiamondDudeBigArt,
  [0x04A5] = sDestinyHeroDiskCommanderBigArt,
  [0x04A6] = sDestinyHeroDogmaBigArt,
  [0x04A7] = sDestinyHeroDoomLordBigArt,
  [0x04A8] = sDestinyHeroDoubleDudeBigArt,
  [0x04A9] = sDestinyHeroDrawhandBigArt,
  [0x04AA] = sDestinyHeroDreadServantBigArt,
  [0x04AB] = sDestinyHeroDreadmasterBigArt,
  [0x04AC] = sDestinyHeroDreamerBigArt,
  [0x04AD] = sDestinyHeroDynatagBigArt,
  [0x04AE] = sDestinyHeroFearMongerBigArt,
  [0x04AF] = sDestinyHeroMaliciousBigArt,
  [0x04B0] = sDestinyHeroPlasmaBigArt,
  [0x04B1] = sDifferentDimensionCapsuleBigArt,
  [0x04B2] = sDimensionFusionBigArt,
  [0x04B3] = sDivineSerpentGehBigArt,
  [0x04B4] = sDonZaloogBigArt,
  [0x04B5] = sDoubleSpellBigArt,
  [0x04B6] = sDragonSRageBigArt,
  [0x04B7] = sDoctorDBigArt,
  [0x04B8] = sDoomVirusDragonBigArt,
  [0x04B9] = sDoppelgangerBigArt,
  [0x04BA] = sEmergencyProvisionsBigArt,
  [0x04BB] = 0,
  [0x04BC] = sFatalAbacusBigArt,
  [0x04BD] = sFelgrandDragonBigArt,
  [0x04BE] = sFiresOfDoomsdayBigArt,
  [0x04BF] = sForcedRequisitionBigArt,
  [0x04C0] = sDrainTimeBigArt,
  [0x04C1] = sFieldsSanctuaryBigArt,
  [0x04C2] = sFusionGateBigArt,
  [0x04C3] = sGiftCardBigArt,
  [0x04C4] = sGoddessBowBigArt,
  [0x04C5] = sGorzTheEmissaryOfDarknessBigArt,
  [0x04C6] = sGranmargTheRockMonarchBigArt,
  [0x04C7] = sGreenGadgetBigArt,
  [0x04C8] = sGroundCollapseBigArt,
  [0x04C9] = sHeroFlashBigArt,
  [0x04CA] = sInsectImitationBigArt,
  [0x04CB] = sInstantFusionBigArt,
  [0x04CC] = sGuardianEatosBigArt,
  [0x04CD] = sHeraldOfCreationBigArt,
  [0x04CE] = sHolactieTheCreatorOfLightBigArt,
  [0x04CF] = sHorusTheBlackFlameDragonLv8BigArt,
  [0x04D0] = sHorusTheBlackFlameDragonLv4BigArt,
  [0x04D1] = sHorusTheBlackFlameDragonLv6BigArt,
  [0x04D2] = sJowgenTheSpiritualistBigArt,
  [0x04D3] = sJudgmentDragonBigArt,
  [0x04D4] = sKingDragunBigArt,
  [0x04D5] = sKingOfTheSwampBigArt,
  [0x04D6] = sKurazTheLightMonarchBigArt,
  [0x04D7] = sKuribanditBigArt,
  [0x04D8] = sLastTurnBigArt,
  [0x04D9] = sLegendaryFlameLordBigArt,
  [0x04DA] = sKingTigerWanghuBigArt,
  [0x04DB] = sLekungaBigArt,
  [0x04DC] = sLightAndDarknessDragonBigArt,
  [0x04DD] = sMaAtBigArt,
  [0x04DE] = sMagicalDimensionBigArt,
  [0x04DF] = sMagicalHatsBigArt,
  [0x04E0] = sMagicalPlantMandragolaBigArt,
  [0x04E1] = sMagicalScientistBigArt,
  [0x04E2] = sMagicalStoneExcavationBigArt,
  [0x04E3] = sMajesticMechGoryuBigArt,
  [0x04E4] = sManjuOfTheTenThousandHandsBigArt,
  [0x04E5] = sMarshmallonBigArt,
  [0x04E6] = sMaskOfDispelBigArt,
  [0x04E7] = sMaskOfTheAccursedBigArt,
  [0x04E8] = sMausoleumOfTheEmperorBigArt,
  [0x04E9] = sMazeraDevilleBigArt,
  [0x04EA] = sMetamorphosisBigArt,
  [0x04EB] = sMeteorainBigArt,
  [0x04EC] = sMirageOfNightmareBigArt,
  [0x04ED] = sMoltenZombieBigArt,
  [0x04EE] = sMonsterGateBigArt,
  [0x04EF] = sMonsterRecoveryBigArt,
  [0x04F0] = sMoraleBoostBigArt,
  [0x04F1] = sMucusYolkBigArt,
  [0x04F2] = sMystikWokBigArt,
  [0x04F3] = sNecrovalleyBigArt,
  [0x04F4] = sNeedleWallBigArt,
  [0x04F5] = sNeosWisemanBigArt,
  [0x04F6] = sNuminousHealerBigArt,
  [0x04F7] = sOjamaKingBigArt,
  [0x04F8] = sOverDestinyBigArt,
  [0x04F9] = sPainfulChoiceBigArt,
  [0x04FA] = sPandemoniumBigArt,
  [0x04FB] = sParallelWorldFusionBigArt,
  [0x04FC] = sPhotonGeneratorUnitBigArt,
  [0x04FD] = sPoisonOfTheOldManBigArt,
  [0x04FE] = sProtectorOfTheSanctuaryBigArt,
  [0x04FF] = sQuintetMagicianBigArt,
  [0x0500] = sRaigekiBreakBigArt,
  [0x0501] = sProphecyBigArt,
  [0x0502] = sReaperScytheDreadscytheBigArt,
  [0x0503] = sRedEyesDarknessMetalDragonBigArt,
  [0x0504] = sRedEyesTransmigrationBigArt,
  [0x0505] = sRedGadgetBigArt,
  [0x0506] = sRelaySoulBigArt,
  [0x0507] = sReverseOfReverseBigArt,
  [0x0508] = sRocketHermosCannonBigArt,
  [0x0509] = sRopeOfLifeBigArt,
  [0x050A] = sRoyalMagicalLibraryBigArt,
  [0x050B] = sScapegoatBigArt,
  [0x050C] = sSecondCoinTossBigArt,
  [0x050D] = sSecretVillageOfTheSpellcastersBigArt,
  [0x050E] = sShareThePainBigArt,
  [0x050F] = sSixthSenseBigArt,
  [0x0510] = sSkilledDarkMagicianBigArt,
  [0x0511] = sSkilledWhiteMagicianBigArt,
  [0x0512] = sSolemnJudgmentBigArt,
  [0x0513] = sSparkBlasterBigArt,
  [0x0514] = sSkyscraper2HeroCityBigArt,
  [0x0515] = sSpellAbsorptionBigArt,
  [0x0516] = sSphinxTeleiaBigArt,
  [0x0517] = sStatueOfTheWickedBigArt,
  [0x0518] = sStaunchDefenderBigArt,
  [0x0519] = sStrayLambsBigArt,
  [0x051A] = sStrongholdTheMovingFortressBigArt,
  [0x051B] = sSummonerMonkBigArt,
  [0x051C] = sSummonerOfIllusionsBigArt,
  [0x051D] = sSuperPolymerizationBigArt,
  [0x051E] = sTerraformingBigArt,
  [0x051F] = sTheAForcesBigArt,
  [0x0520] = sTheAgentOfJudgmentSaturnBigArt,
  [0x0521] = sTheAgentOfWisdomMercuryBigArt,
  [0x0522] = sTheClawOfHermosBigArt,
  [0x0523] = sTheCreatorBigArt,
  [0x0524] = sTheCreatorIncarnateBigArt,
  [0x0525] = sTheEyeOfTimaeusBigArt,
  [0x0526] = sTheFangOfCritiasBigArt,
  [0x0527] = sTheLawOfTheNormalBigArt,
  [0x0528] = sTheLegendaryExodiaIncarnateBigArt,
  [0x0529] = sTheShallowGraveBigArt,
  [0x052A] = sTheinenTheGreatSphinxBigArt,
  [0x052B] = sThestalosTheFirestormMonarchBigArt,
  [0x052C] = sTornadoWallBigArt,
  [0x052D] = sToonWorldBigArt,
  [0x052E] = sTornadoBirdBigArt,
  [0x052F] = sTrapDustshootBigArt,
  [0x0530] = sUltimateConductorTyrannoBigArt,
  [0x0531] = sUltimateObedientFiendBigArt,
  [0x0532] = sVisionHeroAdorationBigArt,
  [0x0533] = sVisionHeroTrinityBigArt,
  [0x0534] = sVisionHeroVyonBigArt,
  [0x0535] = sWataponBigArt,
  [0x0536] = sWhiteDragonRitualBigArt,
  [0x0537] = sWildNaturesReleaseBigArt,
  [0x0538] = sWoughtweilerBigArt,
  [0x0539] = sYellowGadgetBigArt,
  [0x053A] = sAlluringMirrorSplitBigArt,
  [0x053B] = sAmbushFangsBigArt,
  [0x053C] = sArcaniteMagicianBigArt,
  [0x053D] = sArmoryArmBigArt,
  [0x053E] = sAromaGardenBigArt,
  [0x053F] = sAromaGardeningBigArt,
  [0x0540] = sAromaJarBigArt,
  [0x0541] = sAromageBergamotBigArt,
  [0x0542] = sAromageCanangaBigArt,
  [0x0543] = sAromageJasmineBigArt,
  [0x0544] = sAromageMarjoramBigArt,
  [0x0545] = sAromageRosemaryBigArt,
  [0x0546] = sAttackPheromonesBigArt,
  [0x0547] = sAzureEyesSilverDragonBigArt,
  [0x0548] = sBlackRoseDragonBigArt,
  [0x0549] = sBlessedWindsBigArt,
  [0x054A] = sBondBetweenTeacherAndStudentBigArt,
  [0x054B] = sBrionacDragonOfTheIceBarrierBigArt,
  [0x054C] = sChainMaterialBigArt,
  [0x054D] = sColossalFighterBigArt,
  [0x054E] = sCupOfAceBigArt,
  [0x054F] = sDamageReptileBigArt,
  [0x0550] = sDarkCallingBigArt,
  [0x0551] = sDarkContactBigArt,
  [0x0552] = sDarkFusionBigArt,
  [0x0553] = sDarkMagicAttackBigArt,
  [0x0554] = sDarkMagicInheritanceBigArt,
  [0x0555] = sDarkMagicVeilBigArt,
  [0x0556] = sDarkMagicalCircleBigArt,
  [0x0557] = sDarkMagicianGirlTheMagicianSApprenticeBigArt,
  [0x0558] = sDarkRenewalBigArt,
  [0x0559] = sDarkStrikeFighterBigArt,
  [0x055A] = sDriedWindsBigArt,
  [0x055B] = sDragonRavineBigArt,
  [0x055C] = sDragonShrineBigArt,
  [0x055D] = sDeepEyesWhiteDragonBigArt,
  [0x055E] = sDragonSpiritOfWhiteBigArt,
  [0x055F] = sEbonIllusionMagicianBigArt,
  [0x0560] = sElShaddollAnoyatyllisBigArt,
  [0x0561] = sElShaddollConstructBigArt,
  [0x0562] = sElShaddollFusionBigArt,
  [0x0563] = sElShaddollGrystaBigArt,
  [0x0564] = sElShaddollShekhinagaBigArt,
  [0x0565] = sElShaddollWendigoBigArt,
  [0x0566] = sElShaddollWindaBigArt,
  [0x0567] = sEternalSoulBigArt,
  [0x0568] = sEvilDragonAnantaBigArt,
  [0x0569] = sEvilHeroDarkGaiaBigArt,
  [0x056A] = sEvilHeroInfernalGainerBigArt,
  [0x056B] = sEvilHeroInfernalProdigyBigArt,
  [0x056C] = sEvilHeroInfernalSniperBigArt,
  [0x056D] = sEvilHeroInfernoWingBigArt,
  [0x056E] = sEvilHeroLightningGolemBigArt,
  [0x056F] = sEvilHeroMaliciousEdgeBigArt,
  [0x0570] = sEvilHeroMaliciousFiendBigArt,
  [0x0571] = sEvilHeroWildCycloneBigArt,
  [0x0572] = sGoyoGuardianBigArt,
  [0x0573] = sGrinderGolemBigArt,
  [0x0574] = sHarpieChannelerBigArt,
  [0x0575] = sHarpieDancerBigArt,
  [0x0576] = sHarpieHarpistBigArt,
  [0x0577] = sHarpieQueenBigArt,
  [0x0578] = sHarpiesHuntingGroundBigArt,
  [0x0579] = sHarpiesPetPhantasmalDragonBigArt,
  [0x057A] = sHeraldOfPerfectionBigArt,
  [0x057B] = sHeraldOfUltimatenessBigArt,
  [0x057C] = sHeroKidBigArt,
  [0x057D] = sHumidWindsBigArt,
  [0x057E] = sHystericPartyBigArt,
  [0x057F] = sHystericSignBigArt,
  [0x0580] = sIpiriaBigArt,
  [0x0581] = sJunkWarriorBigArt,
  [0x0582] = sLightSerpentBigArt,
  [0x0583] = sLightningWarriorBigArt,
  [0x0584] = sLonefireBlossomBigArt,
  [0x0585] = sMagicianNavigationBigArt,
  [0x0586] = sMagicianOfDarkIllusionBigArt,
  [0x0587] = sMagiciansRobeBigArt,
  [0x0588] = sMagiciansRodBigArt,
  [0x0589] = sMoltingEscapeBigArt,
  [0x058A] = sMysticMineBigArt,
  [0x058B] = sNepheShaddollFusionBigArt,
  [0x058C] = sNeutronBlastBigArt,
  [0x058D] = sOfferingToTheSnakeDeityBigArt,
  [0x058E] = sOshaleonBigArt,
  [0x058F] = sPowerToolDragonBigArt,
  [0x0590] = sRedDragonArchfiendBigArt,
  [0x0591] = sRedRebootBigArt,
  [0x0592] = sReptilanneRageBigArt,
  [0x0593] = sReptilianneGardnaBigArt,
  [0x0594] = sReptilianneGorgonBigArt,
  [0x0595] = sReptilianneHydraBigArt,
  [0x0596] = sReptilianneMedusaBigArt,
  [0x0597] = sReptilianneNagaBigArt,
  [0x0598] = sReptiliannePoisonBigArt,
  [0x0599] = sReptilianneScyllaBigArt,
  [0x059A] = sReptilianneServantBigArt,
  [0x059B] = sReptilianneSpawnBigArt,
  [0x059C] = sReptilianneVaskiiBigArt,
  [0x059D] = sReptilianneViperBigArt,
  [0x059E] = sReturnOfTheDragonLordsBigArt,
  [0x059F] = sShaddollBeastBigArt,
  [0x05A0] = sShaddollCoreBigArt,
  [0x05A1] = sShaddollDragonBigArt,
  [0x05A2] = sShaddollFalcoBigArt,
  [0x05A3] = sShaddollFusionBigArt,
  [0x05A4] = sShaddollHedgehogBigArt,
  [0x05A5] = sShaddollHoundBigArt,
  [0x05A6] = sShaddollSchismBigArt,
  [0x05A7] = sShaddollSquamataBigArt,
  [0x05A8] = sSilversCryBigArt,
  [0x05A9] = sSnakeRainBigArt,
  [0x05AA] = sSnakeWhistleBigArt,
  [0x05AB] = sStardustDragonBigArt,
  [0x05AC] = sSupremeKingsCastleBigArt,
  [0x05AD] = sThatGrassLooksGreenerBigArt,
  [0x05AE] = sTheDarkMagiciansBigArt,
  [0x05AF] = sTheMelodyOfAwakeningDragonBigArt,
  [0x05B0] = sTheWhiteStoneOfAncientsBigArt,
  [0x05B1] = sTheWhiteStoneOfLegendBigArt,
  [0x05B2] = sTohushaddollGrystaBigArt,
  [0x05B3] = sTriangleEcstasySparkBigArt,
  [0x05B4] = sVennominagaTheDeityOfPoisonousSnakesBigArt,
  [0x05B5] = sVennominonTheKingOfPoisonousSnakesBigArt,
  [0x05B6] = sVenomBoaBigArt,
  [0x05B7] = sVenomBurnBigArt,
  [0x05B8] = sVenomCobraBigArt,
  [0x05B9] = sVenomSerpentBigArt,
  [0x05BA] = sVenomShotBigArt,
  [0x05BB] = sVenomSnakeBigArt,
  [0x05BC] = sVenomSwampBigArt,
  [0x05BD] = sVipersRebirthBigArt,
  [0x05BE] = sYamorimoriBigArt,
  [0x05BF] = sYowieBigArt,
  [0x05C0] = sAceOfSwordBigArt,
  [0x05C1] = sAceOfWandBigArt,
  [0x05C2] = sArcanaCallBigArt,
  [0x05C3] = sArcanaForce0TheFoolBigArt,
  [0x05C4] = sArcanaForceExTheDarkRulerBigArt,
  [0x05C5] = sArcanaForceExTheLightRulerBigArt,
  [0x05C6] = sArcanaForceITheMagicianBigArt,
  [0x05C7] = sArcanaForceIiiTheEmpressBigArt,
  [0x05C8] = sArcanaForceIvTheEmperorBigArt,
  [0x05C9] = sArcanaForceViTheLoversBigArt,
  [0x05CA] = sArcanaForceViiTheChariotBigArt,
  [0x05CB] = sArcanaForceXivTemperanceBigArt,
  [0x05CC] = sArcanaForceXviiiTheMoonBigArt,
  [0x05CD] = sArcanaForceXxiTheWorldBigArt,
  [0x05CE] = sAurkusLightswornDruidBigArt,
  [0x05CF] = sCelestiaLightswornAngelBigArt,
  [0x05D0] = sChargeOfTheLightBrigadeBigArt,
  [0x05D1] = sChrysalisChickyBigArt,
  [0x05D2] = sChrysalisDolphinBigArt,
  [0x05D3] = sChrysalisMoleBigArt,
  [0x05D4] = sChrysalisPantailBigArt,
  [0x05D5] = sChrysalisPinnyBigArt,
  [0x05D6] = sCocoonPartyBigArt,
  [0x05D7] = sCocoonRebirthBigArt,
  [0x05D8] = sColosseumCageOfTheGladiatorBeastsBigArt,
  [0x05D9] = sContactBigArt,
  [0x05DA] = sConvertContactBigArt,
  [0x05DB] = sCrossKeeperBigArt,
  [0x05DC] = sEhrenLightswornMonkBigArt,
  [0x05DD] = sElementalHeroAirNeosBigArt,
  [0x05DE] = sElementalHeroAquaNeosBigArt,
  [0x05DF] = sElementalHeroChaosNeosBigArt,
  [0x05E0] = sElementalHeroDarkNeosBigArt,
  [0x05E1] = sElementalHeroFlareNeosBigArt,
  [0x05E2] = sElementalHeroGlowNeosBigArt,
  [0x05E3] = sElementalHeroGrandNeosBigArt,
  [0x05E4] = sElementalHeroMagmaNeosBigArt,
  [0x05E5] = sElementalHeroNebulaNeosBigArt,
  [0x05E6] = sElementalHeroStormNeosBigArt,
  [0x05E7] = sFelisLightswornArcherBigArt,
  [0x05E8] = sGaronithLightswornDragonBigArt,
  [0x05E9] = sGarothLightswornWarriorBigArt,
  [0x05EA] = sGladiatorBeastAlexanderBigArt,
  [0x05EB] = sGladiatorBeastAndabataBigArt,
  [0x05EC] = sGladiatorBeastAndalBigArt,
  [0x05ED] = sGladiatorBeastAttorixBigArt,
  [0x05EE] = sGladiatorBeastAugustusBigArt,
  [0x05EF] = sGladiatorBeastBattleHalberdBigArt,
  [0x05F0] = sGladiatorBeastBestiariBigArt,
  [0x05F1] = sGladiatorBeastDariusBigArt,
  [0x05F2] = sGladiatorBeastDimacariBigArt,
  [0x05F3] = sGladiatorBeastEquesteBigArt,
  [0x05F4] = sGladiatorBeastEssedariiBigArt,
  [0x05F5] = sGladiatorBeastGaiodiazBigArt,
  [0x05F6] = sGladiatorBeastGyzarusBigArt,
  [0x05F7] = sGladiatorBeastHeraklinosBigArt,
  [0x05F8] = sGladiatorBeastHoplomusBigArt,
  [0x05F9] = sGladiatorBeastLaquariBigArt,
  [0x05FA] = sGladiatorBeastMurmilloBigArt,
  [0x05FB] = sGladiatorBeastNerokiusBigArt,
  [0x05FC] = sGladiatorBeastNoxiousBigArt,
  [0x05FD] = sGladiatorBeastOctaviusBigArt,
  [0x05FE] = sGladiatorBeastRetiariBigArt,
  [0x05FF] = sGladiatorBeastSagittariiBigArt,
  [0x0600] = sGladiatorBeastSamniteBigArt,
  [0x0601] = sGladiatorBeastSecutorBigArt,
  [0x0602] = sGladiatorBeastSpartacusBigArt,
  [0x0603] = sGladiatorBeastToraxBigArt,
  [0x0604] = sGladiatorBeastTygeriusBigArt,
  [0x0605] = sGladiatorBeastWarChariotBigArt,
  [0x0606] = sGladiatorBeastsBattleArchfiendShieldBigArt,
  [0x0607] = sGladiatorBeastsBattleGladiusBigArt,
  [0x0608] = sGladiatorBeastsBattleManicaBigArt,
  [0x0609] = sGloriousIllusionBigArt,
  [0x060A] = sInstantNeoSpaceBigArt,
  [0x060B] = sJainLightswornPaladinBigArt,
  [0x060C] = sJenisLightswornMenderBigArt,
  [0x060D] = sKnightOfPentaclesBigArt,
  [0x060E] = sLightBarrierBigArt,
  [0x060F] = sLightForceBigArt,
  [0x0610] = sLightOfDestructionBigArt,
  [0x0611] = sLightSpiralBigArt,
  [0x0612] = sLightswornBarrierBigArt,
  [0x0613] = sLightswornSabreBigArt,
  [0x0614] = sLightswornSanctuaryBigArt,
  [0x0615] = sLuminaLightswornSummonerBigArt,
  [0x0616] = sLylaLightswornSorceressBigArt,
  [0x0617] = sMichaelTheArchLightswornBigArt,
  [0x0618] = sMinervaLightswornMaidenBigArt,
  [0x0619] = sMinervaTheExhaltedLightswornBigArt,
  [0x061A] = sMiracleContactBigArt,
  [0x061B] = sMoonTokenBigArt,
  [0x061C] = sNeoSpaceBigArt,
  [0x061D] = sNeoSpaceConnectorBigArt,
  [0x061E] = sNeoSpacianAirHummingbirdBigArt,
  [0x061F] = sNeoSpacianAquaDolphinBigArt,
  [0x0620] = sNeoSpacianDarkPantherBigArt,
  [0x0621] = sNeoSpacianFlareScarabBigArt,
  [0x0622] = sNeoSpacianGlowMossBigArt,
  [0x0623] = sNeoSpacianGrandMoleBigArt,
  [0x0624] = sNexBigArt,
  [0x0625] = sNextBigArt,
  [0x0626] = sPentacleOfAceBigArt,
  [0x0627] = sRaidenHandOfTheLightswornBigArt,
  [0x0628] = sRealmOfLightBigArt,
  [0x0629] = sRescueCatBigArt,
  [0x062A] = sRescueRabbitBigArt,
  [0x062B] = sReversalOfFateBigArt,
  [0x062C] = sRinyanLightswornRogueBigArt,
  [0x062D] = sRykoLightswornHunterBigArt,
  [0x062E] = sShireLightswornSpiritBigArt,
  [0x062F] = sSolarRechargeBigArt,
  [0x0630] = sSuitOfSwordXBigArt,
  [0x0631] = sThumbsDownBigArt,
  [0x0632] = sTourOfDoomBigArt,
  [0x0633] = sTrojanGladiatorBeastBigArt,
  [0x0634] = sTwlightTwinDragonsBigArt,
  [0x0635] = sVanquishingLightBigArt,
  [0x0636] = sWulfLightswornBeastBigArt,
  [0x0637] = sAllOutAttacksBigArt,
  [0x0638] = sAncientFairyDragonBigArt,
  [0x0639] = sAncientGearBigArt,
  [0x063A] = sAncientGearBeastBigArt,
  [0x063B] = sAncientGearCannonBigArt,
  [0x063C] = sAncientGearCastleBigArt,
  [0x063D] = sAncientGearDrillBigArt,
  [0x063E] = sAncientGearEngineerBigArt,
  [0x063F] = sAncientGearExplosiveBigArt,
  [0x0640] = sAncientGearFactoryBigArt,
  [0x0641] = sAncientGearFistBigArt,
  [0x0642] = sAncientGearFrameBigArt,
  [0x0643] = sAncientGearFusionBigArt,
  [0x0644] = sAncientGearGadjiltronChimeraBigArt,
  [0x0645] = sAncientGearGadjiltronDragonBigArt,
  [0x0646] = sAncientGearGolemBigArt,
  [0x0647] = sAncientGearGolemUltimatePoundBigArt,
  [0x0648] = sAncientGearKnightBigArt,
  [0x0649] = sAncientGearSoldierBigArt,
  [0x064A] = sAncientGearStatueBigArt,
  [0x064B] = sAncientGearTankBigArt,
  [0x064C] = sAncientGearWorkshopBigArt,
  [0x064D] = sAncientLeafBigArt,
  [0x064E] = sAncientSacredWyvernBigArt,
  [0x064F] = sArcanaKnightJokerBigArt,
  [0x0650] = sArcaneBarrierBigArt,
  [0x0651] = sArmityleTheChaosPhantasmBigArt,
  [0x0652] = sBabycerasaurusBigArt,
  [0x0653] = sBarrierStatueOfTheStormwindsBigArt,
  [0x0654] = sBattleManiaBigArt,
  [0x0655] = sBigEvolutionPillBigArt,
  [0x0656] = sBlackWingedDragonBigArt,
  [0x0657] = sBeastMachineKingBarbarosUrBigArt,
  [0x0658] = sChainStrikeBigArt,
  [0x0659] = sChainSummoningBigArt,
  [0x065A] = sChaosAncientGearGiantBigArt,
  [0x065B] = sCoralDragonBigArt,
  [0x065C] = sCrimsonBladerBigArt,
  [0x065D] = sCrossDimensonalDuelBigArt,
  [0x065E] = sCyberDragonInfinityBigArt,
  [0x065F] = sDarkHorusBigArt,
  [0x0660] = sDarkblazeDragonBigArt,
  [0x0661] = sBootUpSoldierDreadDynamoBigArt,
  [0x0662] = sCastelTheSkyBlasterMusketeerBigArt,
  [0x0663] = sDamageEqualsReptileBigArt,
  [0x0664] = sDarkMagicianCircleBigArt,
  [0x0665] = sDeSynchroBigArt,
  [0x0666] = sDemiseKingOfArmageddonBigArt,
  [0x0667] = sDoubleToolCAndDBigArt,
  [0x0668] = sEndOfTheWorldBigArt,
  [0x0669] = sEvolzarDolkkaBigArt,
  [0x066A] = sExchangeOfTheSpiritBigArt,
  [0x066B] = sFactoryOfOneHundredMachinesBigArt,
  [0x066C] = sFieldBarrierBigArt,
  [0x066D] = sFlameRulerBigArt,
  [0x066E] = sFormulaSynchronBigArt,
  [0x066F] = sFossilExcavationBigArt,
  [0x0670] = sGadgetBoxBigArt,
  [0x0671] = sGeartownBigArt,
  [0x0672] = sGladiatorProvingGroundBigArt,
  [0x0673] = sGrandConvergenceBigArt,
  [0x0674] = sGreatPoseidonBeetleBigArt,
  [0x0675] = sGreenBaboonDefenderOfTheForestBigArt,
  [0x0676] = sGungnirDragonOfTheIceBarrierBigArt,
  [0x0677] = sHeraldOfTheArcLightBigArt,
  [0x0678] = sHeraldOfUlimatenessBigArt,
  [0x0679] = sHonestBigArt,
  [0x067A] = sDragonsMirrorBigArt,
  [0x067B] = sHuntingInstinctBigArt,
  [0x067C] = sIcarusAttackBigArt,
  [0x067D] = sJunkSynchronBigArt,
  [0x067E] = sLevelTuningBigArt,
  [0x067F] = sLeviairTheSeaDragonBigArt,
  [0x0680] = sLifeStreamDragonBigArt,
  [0x0681] = sMacroCosmosBigArt,
  [0x0682] = sMagicalArmShieldBigArt,
  [0x0683] = sMagicalMarionetteBigArt,
  [0x0684] = sMagiciansCircleBigArt,
  [0x0685] = sMagnaDragoBigArt,
  [0x0686] = sMirageDragonBigArt,
  [0x0687] = sMontageDragonBigArt,
  [0x0688] = sMorphtronicAcceleratorBigArt,
  [0x0689] = sMorphtronicBindBigArt,
  [0x068A] = sMorphtronicBoardenBigArt,
  [0x068B] = sMorphtronicBoomboxenBigArt,
  [0x068C] = sMorphtronicCameranBigArt,
  [0x068D] = sMorphtronicCelfonBigArt,
  [0x068E] = sMorphtronicClockenBigArt,
  [0x068F] = sMorphtronicConverterBigArt,
  [0x0690] = sMorphtronicCordBigArt,
  [0x0691] = sMorphtronicDatatronBigArt,
  [0x0692] = sMorphtronicEarfonBigArt,
  [0x0693] = sMorphtronicEngineBigArt,
  [0x0694] = sMorphtronicForcefieldBigArt,
  [0x0695] = sMorphtronicImpactReturnBigArt,
  [0x0696] = sMorphtronicLantronBigArt,
  [0x0697] = sMorphtronicMagnenBigArt,
  [0x0698] = sMorphtronicMagnenBarBigArt,
  [0x0699] = sMorphtronicMapBigArt,
  [0x069A] = sMorphtronicMonitronBigArt,
  [0x069B] = sMorphtronicRadionBigArt,
  [0x069C] = sMorphtronicRemotenBigArt,
  [0x069D] = sMorphtronicRepairUnitBigArt,
  [0x069E] = sMorphtronicRustyEngineBigArt,
  [0x069F] = sMorphtronicScannenBigArt,
  [0x06A0] = sMorphtronicScopenBigArt,
  [0x06A1] = sMorphtronicSlingenBigArt,
  [0x06A2] = sMorphtronicMixupBigArt,
  [0x06A3] = sMorphtronicSmartfonBigArt,
  [0x06A4] = sMorphtronicStaplenBigArt,
  [0x06A5] = sMorphtronicTelefonBigArt,
  [0x06A6] = sMorphtronicVacuumenBigArt,
  [0x06A7] = sMorphtronicVideonBigArt,
  [0x06A8] = sNaturiaBeastBigArt,
  [0x06A9] = sNitroWarriorBigArt,
  [0x06AA] = sPowerFilterBigArt,
  [0x06AB] = sPseudoSpaceBigArt,
  [0x06AC] = sRainbowDarkDragonBigArt,
  [0x06AD] = sRoadWarriorBigArt,
  [0x06AE] = sScrapIronScarecrowBigArt,
  [0x06AF] = sSilentMagicianLv4BigArt,
  [0x06B0] = sSilentMagicianLv8BigArt,
  [0x06B1] = sSpellChronicleBigArt,
  [0x06B2] = sSpellGearBigArt,
  [0x06B3] = sOverflowingTreasureBigArt,
  [0x06B4] = sSpellStrikerBigArt,
  [0x06B5] = sTGHyperLibrarianBigArt,
  [0x06B6] = sTatsunokoBigArt,
  [0x06B7] = sTrishulaDragonOfTheIceBarrierBigArt,
  [0x06B8] = sTuningwareBigArt,
  [0x06B9] = sTurboBoosterBigArt,
  [0x06BA] = sTurboCannonBigArt,
  [0x06BB] = sTurboRocketBigArt,
  [0x06BC] = sTurboSynchronBigArt,
  [0x06BD] = sTyrannoInfinityBigArt,
  [0x06BE] = sUltimateAncientGearGolemBigArt,
  [0x06BF] = sUltimateTyrannoBigArt,
  [0x06C0] = sUnstableEvolutionBigArt,
  [0x06C1] = sUrgentTuningBigArt,
  [0x06C2] = sWarriorOfAtlantisBigArt,
  [0x06C3] = sWaterhazardBigArt,
  [0x06C4] = sWeaponChangeBigArt,
  [0x06C5] = sWetlandsBigArt,
  [0x06C6] = sXSaberAirbellumBigArt,
  [0x06C7] = sACatOfIllOmenBigArt,
  [0x06C8] = sAmazonessBabyTigerBigArt,
  [0x06C9] = sAmazonessPetLigerBigArt,
  [0x06CA] = sAmazonessSageBigArt,
  [0x06CB] = sAmazonessScoutsBigArt,
  [0x06CC] = sAmazonessFightingSpiritBigArt,
  [0x06CD] = sAmazonessSpellcasterBigArt,
  [0x06CE] = sAnteBigArt,
  [0x06CF] = sAquaJetBigArt,
  [0x06D0] = sAmazonessTraineeBigArt,
  [0x06D1] = sAnOwlOfLuckBigArt,
  [0x06D2] = sAtlanteanAttackSquadBigArt,
  [0x06D3] = sAtlanteanDragoonsBigArt,
  [0x06D4] = sAtlanteanHeavyInfantryBigArt,
  [0x06D5] = sAtlanteanMarksmanBigArt,
  [0x06D6] = sBeastKingBarbarosBigArt,
  [0x06D7] = sChainsawInsectBigArt,
  [0x06D8] = sCharmOfShabtiBigArt,
  [0x06D9] = sBazooTheSoulEaterBigArt,
  [0x06DA] = sAshBlossomAndJoyousSpringBigArt,
  [0x06DB] = sDoubleCycloneBigArt,
  [0x06DC] = sForbiddenChaliceBigArt,
  [0x06DD] = sForbiddenDressBigArt,
  [0x06DE] = sForbiddenLanceBigArt,
  [0x06DF] = sDramaticRescueBigArt,
  [0x06E0] = sForgottenTempleOfTheDeepBigArt,
  [0x06E1] = sClearViceDragonBigArt,
  [0x06E2] = sCyberneticMagicianBigArt,
  [0x06E3] = sDarklordDesireBigArt,
  [0x06E4] = sDeepSeaDivaBigArt,
  [0x06E5] = sDivinerOfTheHeraldBigArt,
  [0x06E6] = sElderEntityNordenBigArt,
  [0x06E7] = sEnragedBattleOxBigArt,
  [0x06E8] = sFogKingBigArt,
  [0x06E9] = sGagagigoTheRisenBigArt,
  [0x06EA] = sGoldenHomunculusBigArt,
  [0x06EB] = sFusilierDragonTheDualModeBeastBigArt,
  [0x06EC] = sGamecialTheSeaTurtleKaijuBigArt,
  [0x06ED] = sGravekeepersCannonholderBigArt,
  [0x06EE] = sGravekeepersChiefBigArt,
  [0x06EF] = sGravekeepersCommandantBigArt,
  [0x06F0] = sGravekeepersCurseBigArt,
  [0x06F1] = sGravekeepersDescendantBigArt,
  [0x06F2] = sGravekeepersGuardBigArt,
  [0x06F3] = sGravekeepersInscriptionBigArt,
  [0x06F4] = sGravekeepersPriestessBigArt,
  [0x06F5] = sGravekeepersRecruiterBigArt,
  [0x06F6] = sGravekeepersShamanBigArt,
  [0x06F7] = sGravekeepersSpearSoldierBigArt,
  [0x06F8] = sGravekeepersSpyBigArt,
  [0x06F9] = sGravekeepersSteleBigArt,
  [0x06FA] = sGravekeepersTrapBigArt,
  [0x06FB] = sGravekeepersVassalBigArt,
  [0x06FC] = sHalfCounterBigArt,
  [0x06FD] = sInfectedMailBigArt,
  [0x06FE] = sInfernoFireBlastBigArt,
  [0x06FF] = sInfernoTempestBigArt,
  [0x0700] = sLemuriaTheForgottenCityBigArt,
  [0x0701] = sHeliosDuoMegistusBigArt,
  [0x0702] = sHeliosThePrimordialSunBigArt,
  [0x0703] = sHeliosTriceMegistusBigArt,
  [0x0704] = sLadyOfDBigArt,
  [0x0705] = sLevelEaterBigArt,
  [0x0706] = sLightrayDaedalusBigArt,
  [0x0707] = sLightrayGearfriedBigArt,
  [0x0708] = sGravekeepersVisionaryBigArt,
  [0x0709] = sGravekeepersWatcherBigArt,
  [0x070A] = sMasterHyperionBigArt,
  [0x070B] = sMezukiBigArt,
  [0x070C] = sNecrofaceBigArt,
  [0x070D] = sMorayOfGreedBigArt,
  [0x070E] = sOilBigArt,
  [0x070F] = sOneDayOfPeaceBigArt,
  [0x0710] = sPotOfAvariceBigArt,
  [0x0711] = sReasoningBigArt,
  [0x0712] = sNumber39UtopiaBigArt,
  [0x0713] = sOceanDragonLordNeoDaedalusBigArt,
  [0x0714] = sPoseidraTheAtlanteanDragonBigArt,
  [0x0715] = sMaxxCBigArt,
  [0x0716] = sObliterateBlazeBigArt,
  [0x0717] = sQueensPawnBigArt,
  [0x0718] = sRiteOfSpiritBigArt,
  [0x0719] = sSoulLevyBigArt,
  [0x071A] = sRoyalTributeBigArt,
  [0x071B] = sSalvageBigArt,
  [0x071C] = sShardOfGreedBigArt,
  [0x071D] = sSurfaceBigArt,
  [0x071E] = sSilentSwordsmanLv3BigArt,
  [0x071F] = sSilentSwordsmanLv5BigArt,
  [0x0720] = sSilentSwordsmanLv7BigArt,
  [0x0721] = sSoulAbsorbingBoneTowerBigArt,
  [0x0722] = sSpinedGillmanBigArt,
  [0x0723] = sSubstitoadBigArt,
  [0x0724] = sTheAgentOfDestructionVenusBigArt,
  [0x0725] = sTheAgentOfEntropyUranusBigArt,
  [0x0726] = sTheAgentOfMiraclesJupiterBigArt,
  [0x0727] = sTheSacredWatersInTheSkyBigArt,
  [0x0728] = sTwisterBigArt,
  [0x0729] = sTheCalculatorBigArt,
  [0x072A] = sThunderEndDragonBigArt,
  [0x072B] = sToadallyAwesomeBigArt,
  [0x072C] = sTreebornFrogBigArt,
  [0x072D] = sTroopDragonBigArt,
  [0x072E] = sTualatinBigArt,
  [0x072F] = sVictoriaBigArt,
  [0x0730] = sWarmWormBigArt,
  [0x0731] = sWhiteHornedDragonBigArt,
  [0x0732] = sZeradiasHeraldOfHeavenBigArt,
  [0x0733] = sTheAgentOfMysteruEarthBigArt,
};

const unsigned short *gCardArtPalettes_Hook[] APPEND_RODATA = {
  [0x00AE] = sSenjuOfTheThousandHandsBigPalette,
  [0x0137] = sBlackPendantBigPalette,
  [0x020B] = sTheBistroButcherBigPalette,
  [0x0321] = sSorcererOfDarkMagicBigPalette,
  [0x0322] = sDeckDestructionVirusBigPalette,
  [0x0323] = sMagiciansValkyriaBigPalette,
  [0x0324] = sBlueEyesShiningDragonBigPalette,
  [0x0325] = sPaladinOfWhiteDragonBigPalette,
  [0x0326] = sCardOfDemiseBigPalette,
  [0x0327] = sCardOfSanctityBigPalette,
  [0x0328] = sShieldAndSwordBigPalette,
  [0x0329] = sBlueEyesChaosMaxDragonBigPalette,
  [0x032A] = sChainEnergyBigPalette,
  [0x032B] = sSpellCancellerBigPalette,
  [0x032C] = sExchangeBigPalette,
  [0x032D] = sCopycatBigPalette,
  [0x032E] = sMagePowerBigPalette,
  [0x032F] = sKaibamanBigPalette,
  [0x0330] = sUltimateOfferingBigPalette,
  [0x0331] = sUnitedWeStandBigPalette,
  [0x0332] = sWaveMotionCannonBigPalette,
  [0x0333] = sStJoanBigPalette,
  [0x0334] = sPyramidOfLightBigPalette,
  [0x0335] = sSoulExchangeBigPalette,
  [0x0336] = sMysticalSpaceTyphoonBigPalette,
  [0x0337] = sRareMetalDragonBigPalette,
  [0x0338] = sDoubleSummonBigPalette,
  [0x0339] = sObnoxiousCelticGuardianBigPalette,
  [0x033A] = sMaskOfRestrictBigPalette,
  [0x033B] = sFairyBoxBigPalette,
  [0x033C] = sCostDownBigPalette,
  [0x033D] = sAncientRulesBigPalette,
  [0x033E] = sMagicJammerBigPalette,
  [0x033F] = sSealOfOrichalcosBigPalette,
  [0x0340] = sFamiliarKnightBigPalette,
  [0x0341] = sRiryokuBigPalette,
  [0x0342] = sSpearDragonBigPalette,
  [0x0343] = sSagesStoneBigPalette,
  [0x0344] = sBowganianBigPalette,
  [0x0345] = sDarkMagicCurtainBigPalette,
  [0x0346] = sCatsEarTribeBigPalette,
  [0x0347] = sCureMermaidBigPalette,
  [0x0348] = sDesKoalaBigPalette,
  [0x0349] = sSkillDrainBigPalette,
  [0x034A] = sGuardianTreasureBigPalette,
  [0x034B] = sJarOfGreedBigPalette,
  [0x034C] = sMadSwordBeastBigPalette,
  [0x034D] = sOjamaTrioBigPalette,
  [0x034E] = sLusterDragonBigPalette,
  [0x034F] = sMysticalShineBallBigPalette,
  [0x0350] = sGoblinThiefBigPalette,
  [0x0351] = sHayabusaKnightBigPalette,
  [0x0352] = sMagicCylinderBigPalette,
  [0x0353] = sBlockAttackBigPalette,
  [0x0354] = sDelinquentDuoBigPalette,
  [0x0355] = sDrainingShieldBigPalette,
  [0x0356] = sMeteorOfDestructionBigPalette,
  [0x0357] = sTollBigPalette,
  [0x0358] = sRainOfMercyBigPalette,
  [0x0359] = sSolarFlareDragonBigPalette,
  [0x035A] = sYataGarasuBigPalette,
  [0x035B] = sUpstartGoblinBigPalette,
  [0x035C] = sNegateAttackBigPalette,
  [0x035D] = sReloadBigPalette,
  [0x035E] = sMaraudingCaptainBigPalette,
  [0x035F] = sSecretBarrelBigPalette,
  [0x0360] = sRobbinGoblinBigPalette,
  [0x0361] = sRobbinZombieBigPalette,
  [0x0362] = sCallOfTheHauntedBigPalette,
  [0x0363] = sKaiserGliderBigPalette,
  [0x0364] = sPiranhaArmyBigPalette,
  [0x0365] = sMoisterCreatureBigPalette,
  [0x0366] = sWhiteMagicianPikeruBigPalette,
  [0x0367] = sEbonMagicianCurranBigPalette,
  [0x0368] = sWeatherReportBigPalette,
  [0x0369] = sWarriorOfZeraBigPalette,
  [0x036A] = sTimeSealBigPalette,
  [0x036B] = sThousandEnergyBigPalette,
  [0x036C] = sTheDarkDoorBigPalette,
  [0x036D] = sSwiftGaiaTheFierceKnightBigPalette,
  [0x036E] = sSelfDestructButtonBigPalette,
  [0x036F] = sSkullInvitationBigPalette,
  [0x0370] = sNightmareHorseBigPalette,
  [0x0371] = sVampireBabyBigPalette,
  [0x0372] = sTheForcefulSentryBigPalette,
  [0x0373] = sTerrorkingSalmonBigPalette,
  [0x0374] = sSasukeSamuraiBigPalette,
  [0x0375] = sMaryokutaiBigPalette,
  [0x0376] = sMermaidKnightBigPalette,
  [0x0377] = sMefistTheInfernalGeneralBigPalette,
  [0x0378] = sGuardianAngelJoanBigPalette,
  [0x0379] = sPetenTheDarkClownBigPalette,
  [0x037A] = sLimiterRemovalBigPalette,
  [0x037B] = sJustDesertsBigPalette,
  [0x037C] = sGilasaurusBigPalette,
  [0x037D] = sGravityBindBigPalette,
  [0x037E] = sGiftOfTheMysticalElfBigPalette,
  [0x037F] = sRecklessGreedBigPalette,
  [0x0380] = sAirknightParshathBigPalette,
  [0x0381] = sAmphibiousBugrothMk3BigPalette,
  [0x0382] = sBlackTyrannoBigPalette,
  [0x0383] = sTheAgentOfCreationVenusBigPalette,
  [0x0384] = sBlastingTheRuinsBigPalette,
  [0x0385] = sCurseOfDarknessBigPalette,
  [0x0386] = sCoffinSellerBigPalette,
  [0x0387] = sCardDestructionBigPalette,
  [0x0388] = sDarkRoomOfNightmareBigPalette,
  [0x0389] = sDarkDriceratopsBigPalette,
  [0x038A] = sGracefulCharityBigPalette,
  [0x038B] = sGreatMajuGarzettBigPalette,
  [0x038C] = sTrianglePowerBigPalette,
  [0x038D] = sTwinSwordsOfFlashingLightTryceBigPalette,
  [0x038E] = sThousandKnivesBigPalette,
  [0x038F] = sSoulTakerBigPalette,
  [0x0390] = sSolarRayBigPalette,
  [0x0391] = sSolemnWishesBigPalette,
  [0x0392] = sStealthBirdBigPalette,
  [0x0393] = sNeedleBurrowerBigPalette,
  [0x0394] = sKa2DesScissorsBigPalette,
  [0x0395] = sImperialOrderBigPalette,
  [0x0396] = sGrenMajuDaEizaBigPalette,
  [0x0397] = sRoyalDecreeBigPalette,
  [0x0398] = sReaperOnTheNightmareBigPalette,
  [0x0399] = sNegativeEnergyBigPalette,
  [0x039A] = sMatazaTheZapperBigPalette,
  [0x039B] = sDoubleCostonBigPalette,
  [0x039C] = sPreciousCardsFromBeyondBigPalette,
  [0x039D] = sTyrantDragonBigPalette,
  [0x039E] = sFinalCountdownBigPalette,
  [0x039F] = sAbsorbingKidFromTheSkyBigPalette,
  [0x03A0] = sArsenalBugBigPalette,
  [0x03A1] = sBurningLandBigPalette,
  [0x03A2] = sBattleFootballerBigPalette,
  [0x03A3] = sDancingFairyBigPalette,
  [0x03A4] = sSpiritOfTheBreezeBigPalette,
  [0x03A5] = sDropOffBigPalette,
  [0x03A6] = sGoblinKingBigPalette,
  [0x03A7] = sGranadoraBigPalette,
  [0x03A8] = sHyperHammerheadBigPalette,
  [0x03A9] = sGyakuGirePandaBigPalette,
  [0x03AA] = sGracefulDiceBigPalette,
  [0x03AB] = sBerserkGorillaBigPalette,
  [0x03AC] = sChaosGreedBigPalette,
  [0x03AD] = sBookOfMoonBigPalette,
  [0x03AE] = sBurningAlgaeBigPalette,
  [0x03AF] = sDarklordMarieBigPalette,
  [0x03B0] = sFenrirBigPalette,
  [0x03B1] = sMagicalMerchantBigPalette,
  [0x03B2] = sRaregoldArmorBigPalette,
  [0x03B3] = sSpiritReaperBigPalette,
  [0x03B4] = sThunderCrashBigPalette,
  [0x03B5] = sTorpedoFishBigPalette,
  [0x03B6] = sSevenToolsOfTheBanditBigPalette,
  [0x03B7] = sRivalryOfWarlordsBigPalette,
  [0x03B8] = sRingOfDestructionBigPalette,
  [0x03B9] = sSasukeSamurai2BigPalette,
  [0x03BA] = sSasukeSamurai3BigPalette,
  [0x03BB] = sServantOfCatabolismBigPalette,
  [0x03BC] = sManThroTroBigPalette,
  [0x03BD] = sLevelLimitAreaBBigPalette,
  [0x03BE] = sSpiritRyuBigPalette,
  [0x03BF] = sAmazonessTigerBigPalette,
  [0x03C0] = sBlastHeldByATributeBigPalette,
  [0x03C1] = sDDWarriorBigPalette,
  [0x03C2] = sConfiscationBigPalette,
  [0x03C3] = sBreakerTheMagicalWarriorBigPalette,
  [0x03C4] = sDesKangarooBigPalette,
  [0x03C5] = sDrillagoBigPalette,
  [0x03C6] = sDarkSnakeSyndromeBigPalette,
  [0x03C7] = sJarRobberBigPalette,
  [0x03C8] = sGravekeepersServantBigPalette,
  [0x03C9] = sDiceJarBigPalette,
  [0x03CA] = sKnightsTitleBigPalette,
  [0x03CB] = sJowlsOfDarkDemiseBigPalette,
  [0x03CC] = sKishidoSpiritBigPalette,
  [0x03CD] = sPossessedDarkSoulBigPalette,
  [0x03CE] = sRoyalKnightBigPalette,
  [0x03CF] = sTheThingInTheCraterBigPalette,
  [0x03D0] = sCreatureSwapBigPalette,
  [0x03D1] = sLesserFiendBigPalette,
  [0x03D2] = sSpiritOfThePotOfGreedBigPalette,
  [0x03D3] = sZaborgTheThunderMonarchBigPalette,
  [0x03D4] = sBottomlessShiftingSandBigPalette,
  [0x03D5] = sFirePrincessBigPalette,
  [0x03D6] = sInvaderOfTheThroneBigPalette,
  [0x03D7] = sTheFluteOfSummoningDragonBigPalette,
  [0x03D8] = sSpiritCallerBigPalette,
  [0x03D9] = sVengefulBogSpiritBigPalette,
  [0x03DA] = sWallOfRevealingLightBigPalette,
  [0x03DB] = sWorldSuppressionBigPalette,
  [0x03DC] = sRyuKishinClownBigPalette,
  [0x03DD] = sDarkDustSpiritBigPalette,
  [0x03DE] = sGhostKnightOfJackalBigPalette,
  [0x03DF] = sKaiserColosseumBigPalette,
  [0x03E0] = sNightmareWheelBigPalette,
  [0x03E1] = sMirrorWallBigPalette,
  [0x03E2] = sMajuGarzettBigPalette,
  [0x03E3] = sDustTornadoBigPalette,
  [0x03E4] = sEctoplasmerBigPalette,
  [0x03E5] = sLeviaDragonDaedalusBigPalette,
  [0x03E6] = sThebanNightmareBigPalette,
  [0x03E7] = sBigBangShotBigPalette,
  [0x03E8] = sPolymerizationBigPalette,
  [0x03E9] = sCyberDragonBigPalette,
  [0x03EA] = sCyberTwinDragonBigPalette,
  [0x03EB] = sCyberEndDragonBigPalette,
  [0x03EC] = sCaiusTheShadowMonarchBigPalette,
  [0x03ED] = sMobiusTheFrostMonarchBigPalette,
  [0x03EE] = sProtoCyberDragonBigPalette,
  [0x03EF] = sAmazonessArcherBigPalette,
  [0x03F0] = sElementalHeroAvianBigPalette,
  [0x03F1] = sElementalHeroBurstinatrixBigPalette,
  [0x03F2] = sElementalHeroSparkmanBigPalette,
  [0x03F3] = sElementalHeroBubblemanBigPalette,
  [0x03F4] = sElementalHeroWildheartBigPalette,
  [0x03F5] = sElementalHeroBladedgeBigPalette,
  [0x03F6] = sElementalHeroClaymanBigPalette,
  [0x03F7] = sElementalHeroMudballmanBigPalette,
  [0x03F8] = sHarpieLady1BigPalette,
  [0x03F9] = sHarpieLady2BigPalette,
  [0x03FA] = sHarpieLady3BigPalette,
  [0x03FB] = sSpellEconomicsBigPalette,
  [0x03FC] = sTheSanctuaryInTheSkyBigPalette,
  [0x03FD] = sMirrorForceBigPalette,
  [0x03FE] = sLevelLimitAreaABigPalette,
  [0x03FF] = sBlueEyesChaosDragonBigPalette,
  [0x0400] = sBlowbackDragonBigPalette,
  [0x0401] = sChaosCommandMagicianBigPalette,
  [0x0402] = sBookOfLifeBigPalette,
  [0x0403] = sBookOfTaiyouBigPalette,
  [0x0404] = sDeFusionBigPalette,
  [0x0405] = sDiffusionWaveMotionBigPalette,
  [0x0406] = sAutonomousActionUnitBigPalette,
  [0x0407] = sElementalHeroRampartBlasterBigPalette,
  [0x0408] = sALegendaryOceanBigPalette,
  [0x0409] = sDarkMagicianOfChaosBigPalette,
  [0x040A] = sDedicationThroughLightAndDarknessBigPalette,
  [0x040B] = sElementalHeroSteamHealerBigPalette,
  [0x040C] = sElementalHeroPhoenixEnforcerBigPalette,
  [0x040D] = sElementalHeroShiningPhoenixEnforcerBigPalette,
  [0x040E] = sElementalHeroFlameWingmanBigPalette,
  [0x040F] = sElementalHeroShiningFlareWingmanBigPalette,
  [0x0410] = sElementalHeroTempestBigPalette,
  [0x0411] = sElementalHeroWildedgeBigPalette,
  [0x0412] = sElementalHeroThunderGiantBigPalette,
  [0x0413] = sElementalHeroMarinerBigPalette,
  [0x0414] = sElementalHeroElectrumBigPalette,
  [0x0415] = sElementalHeroNecroshadeBigPalette,
  [0x0416] = sMiracleFusionBigPalette,
  [0x0417] = sTheAgentOfForceMarsBigPalette,
  [0x0418] = sChaosEmperorDragonEnvoyOfTheEndBigPalette,
  [0x0419] = sBlackLusterSoldierEnvoyOfTheBeginningBigPalette,
  [0x041A] = sElementalHeroNeosBigPalette,
  [0x041B] = sElementalHeroWoodsmanBigPalette,
  [0x041C] = sElementalHeroOceanBigPalette,
  [0x041D] = sElementalHeroHeatBigPalette,
  [0x041E] = sElementalHeroLadyHeatBigPalette,
  [0x041F] = sElementalHeroNeosAliusBigPalette,
  [0x0420] = sElementalHeroGreatTornadoBigPalette,
  [0x0421] = sElementalHeroTerraFirmaBigPalette,
  [0x0422] = sElementalHeroKnospeBigPalette,
  [0x0423] = sElementalHeroPoisonRoseBigPalette,
  [0x0424] = sElementalHeroAbsoluteZeroBigPalette,
  [0x0425] = sElementalHeroWildWingmanBigPalette,
  [0x0426] = sElementalHeroVolticBigPalette,
  [0x0427] = sElementalHeroFlashBigPalette,
  [0x0428] = sElementalHeroGaiaBigPalette,
  [0x0429] = sElementalHeroEscuridaoBigPalette,
  [0x042A] = sElementalHeroTheShiningBigPalette,
  [0x042B] = sElementalHeroInfernoBigPalette,
  [0x042C] = sElementalHeroNecroidShamanBigPalette,
  [0x042D] = sElementalHeroPlasmaViceBigPalette,
  [0x042E] = sFusionRecoveryBigPalette,
  [0x042F] = sSkyscraperBigPalette,
  [0x0430] = sHHeatedHeartBigPalette,
  [0x0431] = sEEmergencyCallBigPalette,
  [0x0432] = sRRighteousJusticeBigPalette,
  [0x0433] = sOOversoulBigPalette,
  [0x0434] = sFutureFusionBigPalette,
  [0x0435] = sElementalHeroCaptainGoldBigPalette,
  [0x0436] = sElementalHeroIceEdgeBigPalette,
  [0x0437] = sElementalHeroBlazemanBigPalette,
  [0x0438] = sElementalHeroStratosBigPalette,
  [0x0439] = sChimeratechOverdragonBigPalette,
  [0x043A] = sCyberneticFusionSupportBigPalette,
  [0x043B] = sOverloadFusionBigPalette,
  [0x043C] = sPowerBondBigPalette,
  [0x043D] = sFusionSageBigPalette,
  [0x043E] = sLyriluscIndependentNightingaleBigPalette,
  [0x043F] = sTheTyrantNeptuneBigPalette,
  [0x0440] = sTheSplendidVenusBigPalette,
  [0x0441] = sTheBigSaturnBigPalette,
  [0x0442] = sTheTripperMercuryBigPalette,
  [0x0443] = sTheGrandJupiterBigPalette,
  [0x0444] = sTheDespairUranusBigPalette,
  [0x0445] = sTheBlazingMarsBigPalette,
  [0x0446] = sTheSuppressionPlutoBigPalette,
  [0x0447] = sTheSupremacySunBigPalette,
  [0x0448] = sMightyAngelVirchBigPalette,
  [0x0449] = sTinyAngelBigPalette,
  [0x044A] = sZerielBigPalette,
  [0x044B] = sShatielBigPalette,
  [0x044C] = sSeraphimBlasterBigPalette,
  [0x044D] = sIofielBigPalette,
  [0x044E] = sArchlordKristyaBigPalette,
  [0x044F] = sTethysGoddessOfLightBigPalette,
  [0x0450] = sAthenaBigPalette,
  [0x0451] = sValhallaHallOfTheFallenBigPalette,
  [0x0452] = sAngelsTearBigPalette,
  [0x0453] = sDivineSanctuaryBigPalette,
  [0x0454] = sCourtOfJusticeBigPalette,
  [0x0455] = sHecatriceBigPalette,
  [0x0456] = sPrematureBurialBigPalette,
  [0x0457] = sYubelBigPalette,
  [0x0458] = sYubelTerrorIncarnateBigPalette,
  [0x0459] = sYubelTheUltimateNightmareBigPalette,
  [0x045A] = sTheTrickyBigPalette,
  [0x045B] = sTheWickedDreadrootBigPalette,
  [0x045C] = sTheWickedEraserBigPalette,
  [0x045D] = sTheWickedAvatarBigPalette,
  [0x045E] = sTributeDollBigPalette,
  [0x045F] = sTradeInBigPalette,
  [0x0460] = sCyberBarrierDragonBigPalette,
  [0x0461] = sCyberLaserDragonBigPalette,
  [0x0462] = sDarkEndDragonBigPalette,
  [0x0463] = sLightEndDragonBigPalette,
  [0x0464] = sDarkArmedDragonBigPalette,
  [0x0465] = sAHeroEmergesBigPalette,
  [0x0466] = sAHeroLivesBigPalette,
  [0x0467] = sAWingbeatOfGiantDragonBigPalette,
  [0x0468] = sAllureOfDarknessBigPalette,
  [0x0469] = sAmuletDragonBigPalette,
  [0x046A] = sAndroSphinxBigPalette,
  [0x046B] = sAntiSpellFragranceBigPalette,
  [0x046C] = sAppropriateBigPalette,
  [0x046D] = sApprenticeIllusionMagicianBigPalette,
  [0x046E] = 0,
  [0x046F] = sAttackGuidanceArmorBigPalette,
  [0x0470] = sAttackReflectorUnitBigPalette,
  [0x0471] = sBackupSquadBigPalette,
  [0x0472] = sArmageddonKnightBigPalette,
  [0x0473] = sArmedDragonLv3BigPalette,
  [0x0474] = sArmedDragonLv5BigPalette,
  [0x0475] = sArmedDragonLv7BigPalette,
  [0x0476] = sArmedDragonLv10BigPalette,
  [0x0477] = sAttackAndReceiveBigPalette,
  [0x0478] = sBackfireBigPalette,
  [0x0479] = sHamonLordOfStrikingThunderBigPalette,
  [0x047A] = sUriaLordOfSearingFlamesBigPalette,
  [0x047B] = sRavielLordOfPhantasmsBigPalette,
  [0x047C] = sBerserkerSoulBigPalette,
  [0x047D] = sBirdfaceBigPalette,
  [0x047E] = sBubbleBlasterBigPalette,
  [0x047F] = sBurdenOfTheMightyBigPalette,
  [0x0480] = sCallOfTheMummyBigPalette,
  [0x0481] = sCannonballSpearShellfishBigPalette,
  [0x0482] = sCelestialSwordEatosBigPalette,
  [0x0483] = sChaosFormBigPalette,
  [0x0484] = sChickenGameBigPalette,
  [0x0485] = sChimeratechFortressDragonBigPalette,
  [0x0486] = sChimeratechMegafleetDragonBigPalette,
  [0x0487] = sChimeratechRampageDragonBigPalette,
  [0x0488] = sClockTowerPrisonBigPalette,
  [0x0489] = sColdWaveBigPalette,
  [0x048A] = sContinuousDestructionPunchBigPalette,
  [0x048B] = sCyberEltaninBigPalette,
  [0x048C] = sCyberKirinBigPalette,
  [0x048D] = sCyberPhoenixBigPalette,
  [0x048E] = sCyberValleyBigPalette,
  [0x048F] = sCyberneticZoneBigPalette,
  [0x0490] = sDTacticsBigPalette,
  [0x0491] = sDTimeBigPalette,
  [0x0492] = sDamagePolarizerBigPalette,
  [0x0493] = sDBurstBigPalette,
  [0x0494] = sDForceBigPalette,
  [0x0495] = sDarkBladeTheDragonKnightBigPalette,
  [0x0496] = sDarkGrepherBigPalette,
  [0x0497] = sDarkMagicianGirlTheDragonKnightBigPalette,
  [0x0498] = sDarklordNurseReficuleBigPalette,
  [0x0499] = sDarknessNeosphereBigPalette,
  [0x049A] = sDarkCityAtMidnightBigPalette,
  [0x049B] = sDarkMagicianTheDragonKnightBigPalette,
  [0x049C] = sDecoyDragonBigPalette,
  [0x049D] = sDesCounterblowBigPalette,
  [0x049E] = sDespairFromTheDarkBigPalette,
  [0x049F] = sDestinyDrawBigPalette,
  [0x04A0] = sDestinyEndDragoonBigPalette,
  [0x04A1] = sDestinyHeroCaptainTenaciousBigPalette,
  [0x04A2] = sDestinyHeroDasherBigPalette,
  [0x04A3] = sDestinyHeroDefenderBigPalette,
  [0x04A4] = sDestinyHeroDiamondDudeBigPalette,
  [0x04A5] = sDestinyHeroDiskCommanderBigPalette,
  [0x04A6] = sDestinyHeroDogmaBigPalette,
  [0x04A7] = sDestinyHeroDoomLordBigPalette,
  [0x04A8] = sDestinyHeroDoubleDudeBigPalette,
  [0x04A9] = sDestinyHeroDrawhandBigPalette,
  [0x04AA] = sDestinyHeroDreadServantBigPalette,
  [0x04AB] = sDestinyHeroDreadmasterBigPalette,
  [0x04AC] = sDestinyHeroDreamerBigPalette,
  [0x04AD] = sDestinyHeroDynatagBigPalette,
  [0x04AE] = sDestinyHeroFearMongerBigPalette,
  [0x04AF] = sDestinyHeroMaliciousBigPalette,
  [0x04B0] = sDestinyHeroPlasmaBigPalette,
  [0x04B1] = sDifferentDimensionCapsuleBigPalette,
  [0x04B2] = sDimensionFusionBigPalette,
  [0x04B3] = sDivineSerpentGehBigPalette,
  [0x04B4] = sDonZaloogBigPalette,
  [0x04B5] = sDoubleSpellBigPalette,
  [0x04B6] = sDragonSRageBigPalette,
  [0x04B7] = sDoctorDBigPalette,
  [0x04B8] = sDoomVirusDragonBigPalette,
  [0x04B9] = sDoppelgangerBigPalette,
  [0x04BA] = sEmergencyProvisionsBigPalette,
  [0x04BB] = 0,
  [0x04BC] = sFatalAbacusBigPalette,
  [0x04BD] = sFelgrandDragonBigPalette,
  [0x04BE] = sFiresOfDoomsdayBigPalette,
  [0x04BF] = sForcedRequisitionBigPalette,
  [0x04C0] = sDrainTimeBigPalette,
  [0x04C1] = sFieldsSanctuaryBigPalette,
  [0x04C2] = sFusionGateBigPalette,
  [0x04C3] = sGiftCardBigPalette,
  [0x04C4] = sGoddessBowBigPalette,
  [0x04C5] = sGorzTheEmissaryOfDarknessBigPalette,
  [0x04C6] = sGranmargTheRockMonarchBigPalette,
  [0x04C7] = sGreenGadgetBigPalette,
  [0x04C8] = sGroundCollapseBigPalette,
  [0x04C9] = sHeroFlashBigPalette,
  [0x04CA] = sInsectImitationBigPalette,
  [0x04CB] = sInstantFusionBigPalette,
  [0x04CC] = sGuardianEatosBigPalette,
  [0x04CD] = sHeraldOfCreationBigPalette,
  [0x04CE] = sHolactieTheCreatorOfLightBigPalette,
  [0x04CF] = sHorusTheBlackFlameDragonLv8BigPalette,
  [0x04D0] = sHorusTheBlackFlameDragonLv4BigPalette,
  [0x04D1] = sHorusTheBlackFlameDragonLv6BigPalette,
  [0x04D2] = sJowgenTheSpiritualistBigPalette,
  [0x04D3] = sJudgmentDragonBigPalette,
  [0x04D4] = sKingDragunBigPalette,
  [0x04D5] = sKingOfTheSwampBigPalette,
  [0x04D6] = sKurazTheLightMonarchBigPalette,
  [0x04D7] = sKuribanditBigPalette,
  [0x04D8] = sLastTurnBigPalette,
  [0x04D9] = sLegendaryFlameLordBigPalette,
  [0x04DA] = sKingTigerWanghuBigPalette,
  [0x04DB] = sLekungaBigPalette,
  [0x04DC] = sLightAndDarknessDragonBigPalette,
  [0x04DD] = sMaAtBigPalette,
  [0x04DE] = sMagicalDimensionBigPalette,
  [0x04DF] = sMagicalHatsBigPalette,
  [0x04E0] = sMagicalPlantMandragolaBigPalette,
  [0x04E1] = sMagicalScientistBigPalette,
  [0x04E2] = sMagicalStoneExcavationBigPalette,
  [0x04E3] = sMajesticMechGoryuBigPalette,
  [0x04E4] = sManjuOfTheTenThousandHandsBigPalette,
  [0x04E5] = sMarshmallonBigPalette,
  [0x04E6] = sMaskOfDispelBigPalette,
  [0x04E7] = sMaskOfTheAccursedBigPalette,
  [0x04E8] = sMausoleumOfTheEmperorBigPalette,
  [0x04E9] = sMazeraDevilleBigPalette,
  [0x04EA] = sMetamorphosisBigPalette,
  [0x04EB] = sMeteorainBigPalette,
  [0x04EC] = sMirageOfNightmareBigPalette,
  [0x04ED] = sMoltenZombieBigPalette,
  [0x04EE] = sMonsterGateBigPalette,
  [0x04EF] = sMonsterRecoveryBigPalette,
  [0x04F0] = sMoraleBoostBigPalette,
  [0x04F1] = sMucusYolkBigPalette,
  [0x04F2] = sMystikWokBigPalette,
  [0x04F3] = sNecrovalleyBigPalette,
  [0x04F4] = sNeedleWallBigPalette,
  [0x04F5] = sNeosWisemanBigPalette,
  [0x04F6] = sNuminousHealerBigPalette,
  [0x04F7] = sOjamaKingBigPalette,
  [0x04F8] = sOverDestinyBigPalette,
  [0x04F9] = sPainfulChoiceBigPalette,
  [0x04FA] = sPandemoniumBigPalette,
  [0x04FB] = sParallelWorldFusionBigPalette,
  [0x04FC] = sPhotonGeneratorUnitBigPalette,
  [0x04FD] = sPoisonOfTheOldManBigPalette,
  [0x04FE] = sProtectorOfTheSanctuaryBigPalette,
  [0x04FF] = sQuintetMagicianBigPalette,
  [0x0500] = sRaigekiBreakBigPalette,
  [0x0501] = sProphecyBigPalette,
  [0x0502] = sReaperScytheDreadscytheBigPalette,
  [0x0503] = sRedEyesDarknessMetalDragonBigPalette,
  [0x0504] = sRedEyesTransmigrationBigPalette,
  [0x0505] = sRedGadgetBigPalette,
  [0x0506] = sRelaySoulBigPalette,
  [0x0507] = sReverseOfReverseBigPalette,
  [0x0508] = sRocketHermosCannonBigPalette,
  [0x0509] = sRopeOfLifeBigPalette,
  [0x050A] = sRoyalMagicalLibraryBigPalette,
  [0x050B] = sScapegoatBigPalette,
  [0x050C] = sSecondCoinTossBigPalette,
  [0x050D] = sSecretVillageOfTheSpellcastersBigPalette,
  [0x050E] = sShareThePainBigPalette,
  [0x050F] = sSixthSenseBigPalette,
  [0x0510] = sSkilledDarkMagicianBigPalette,
  [0x0511] = sSkilledWhiteMagicianBigPalette,
  [0x0512] = sSolemnJudgmentBigPalette,
  [0x0513] = sSparkBlasterBigPalette,
  [0x0514] = sSkyscraper2HeroCityBigPalette,
  [0x0515] = sSpellAbsorptionBigPalette,
  [0x0516] = sSphinxTeleiaBigPalette,
  [0x0517] = sStatueOfTheWickedBigPalette,
  [0x0518] = sStaunchDefenderBigPalette,
  [0x0519] = sStrayLambsBigPalette,
  [0x051A] = sStrongholdTheMovingFortressBigPalette,
  [0x051B] = sSummonerMonkBigPalette,
  [0x051C] = sSummonerOfIllusionsBigPalette,
  [0x051D] = sSuperPolymerizationBigPalette,
  [0x051E] = sTerraformingBigPalette,
  [0x051F] = sTheAForcesBigPalette,
  [0x0520] = sTheAgentOfJudgmentSaturnBigPalette,
  [0x0521] = sTheAgentOfWisdomMercuryBigPalette,
  [0x0522] = sTheClawOfHermosBigPalette,
  [0x0523] = sTheCreatorBigPalette,
  [0x0524] = sTheCreatorIncarnateBigPalette,
  [0x0525] = sTheEyeOfTimaeusBigPalette,
  [0x0526] = sTheFangOfCritiasBigPalette,
  [0x0527] = sTheLawOfTheNormalBigPalette,
  [0x0528] = sTheLegendaryExodiaIncarnateBigPalette,
  [0x0529] = sTheShallowGraveBigPalette,
  [0x052A] = sTheinenTheGreatSphinxBigPalette,
  [0x052B] = sThestalosTheFirestormMonarchBigPalette,
  [0x052C] = sTornadoWallBigPalette,
  [0x052D] = sToonWorldBigPalette,
  [0x052E] = sTornadoBirdBigPalette,
  [0x052F] = sTrapDustshootBigPalette,
  [0x0530] = sUltimateConductorTyrannoBigPalette,
  [0x0531] = sUltimateObedientFiendBigPalette,
  [0x0532] = sVisionHeroAdorationBigPalette,
  [0x0533] = sVisionHeroTrinityBigPalette,
  [0x0534] = sVisionHeroVyonBigPalette,
  [0x0535] = sWataponBigPalette,
  [0x0536] = sWhiteDragonRitualBigPalette,
  [0x0537] = sWildNaturesReleaseBigPalette,
  [0x0538] = sWoughtweilerBigPalette,
  [0x0539] = sYellowGadgetBigPalette,
  [0x053A] = sAlluringMirrorSplitBigPalette,
  [0x053B] = sAmbushFangsBigPalette,
  [0x053C] = sArcaniteMagicianBigPalette,
  [0x053D] = sArmoryArmBigPalette,
  [0x053E] = sAromaGardenBigPalette,
  [0x053F] = sAromaGardeningBigPalette,
  [0x0540] = sAromaJarBigPalette,
  [0x0541] = sAromageBergamotBigPalette,
  [0x0542] = sAromageCanangaBigPalette,
  [0x0543] = sAromageJasmineBigPalette,
  [0x0544] = sAromageMarjoramBigPalette,
  [0x0545] = sAromageRosemaryBigPalette,
  [0x0546] = sAttackPheromonesBigPalette,
  [0x0547] = sAzureEyesSilverDragonBigPalette,
  [0x0548] = sBlackRoseDragonBigPalette,
  [0x0549] = sBlessedWindsBigPalette,
  [0x054A] = sBondBetweenTeacherAndStudentBigPalette,
  [0x054B] = sBrionacDragonOfTheIceBarrierBigPalette,
  [0x054C] = sChainMaterialBigPalette,
  [0x054D] = sColossalFighterBigPalette,
  [0x054E] = sCupOfAceBigPalette,
  [0x054F] = sDamageReptileBigPalette,
  [0x0550] = sDarkCallingBigPalette,
  [0x0551] = sDarkContactBigPalette,
  [0x0552] = sDarkFusionBigPalette,
  [0x0553] = sDarkMagicAttackBigPalette,
  [0x0554] = sDarkMagicInheritanceBigPalette,
  [0x0555] = sDarkMagicVeilBigPalette,
  [0x0556] = sDarkMagicalCircleBigPalette,
  [0x0557] = sDarkMagicianGirlTheMagicianSApprenticeBigPalette,
  [0x0558] = sDarkRenewalBigPalette,
  [0x0559] = sDarkStrikeFighterBigPalette,
  [0x055A] = sDriedWindsBigPalette,
  [0x055B] = sDragonRavineBigPalette,
  [0x055C] = sDragonShrineBigPalette,
  [0x055D] = sDeepEyesWhiteDragonBigPalette,
  [0x055E] = sDragonSpiritOfWhiteBigPalette,
  [0x055F] = sEbonIllusionMagicianBigPalette,
  [0x0560] = sElShaddollAnoyatyllisBigPalette,
  [0x0561] = sElShaddollConstructBigPalette,
  [0x0562] = sElShaddollFusionBigPalette,
  [0x0563] = sElShaddollGrystaBigPalette,
  [0x0564] = sElShaddollShekhinagaBigPalette,
  [0x0565] = sElShaddollWendigoBigPalette,
  [0x0566] = sElShaddollWindaBigPalette,
  [0x0567] = sEternalSoulBigPalette,
  [0x0568] = sEvilDragonAnantaBigPalette,
  [0x0569] = sEvilHeroDarkGaiaBigPalette,
  [0x056A] = sEvilHeroInfernalGainerBigPalette,
  [0x056B] = sEvilHeroInfernalProdigyBigPalette,
  [0x056C] = sEvilHeroInfernalSniperBigPalette,
  [0x056D] = sEvilHeroInfernoWingBigPalette,
  [0x056E] = sEvilHeroLightningGolemBigPalette,
  [0x056F] = sEvilHeroMaliciousEdgeBigPalette,
  [0x0570] = sEvilHeroMaliciousFiendBigPalette,
  [0x0571] = sEvilHeroWildCycloneBigPalette,
  [0x0572] = sGoyoGuardianBigPalette,
  [0x0573] = sGrinderGolemBigPalette,
  [0x0574] = sHarpieChannelerBigPalette,
  [0x0575] = sHarpieDancerBigPalette,
  [0x0576] = sHarpieHarpistBigPalette,
  [0x0577] = sHarpieQueenBigPalette,
  [0x0578] = sHarpiesHuntingGroundBigPalette,
  [0x0579] = sHarpiesPetPhantasmalDragonBigPalette,
  [0x057A] = sHeraldOfPerfectionBigPalette,
  [0x057B] = sHeraldOfUltimatenessBigPalette,
  [0x057C] = sHeroKidBigPalette,
  [0x057D] = sHumidWindsBigPalette,
  [0x057E] = sHystericPartyBigPalette,
  [0x057F] = sHystericSignBigPalette,
  [0x0580] = sIpiriaBigPalette,
  [0x0581] = sJunkWarriorBigPalette,
  [0x0582] = sLightSerpentBigPalette,
  [0x0583] = sLightningWarriorBigPalette,
  [0x0584] = sLonefireBlossomBigPalette,
  [0x0585] = sMagicianNavigationBigPalette,
  [0x0586] = sMagicianOfDarkIllusionBigPalette,
  [0x0587] = sMagiciansRobeBigPalette,
  [0x0588] = sMagiciansRodBigPalette,
  [0x0589] = sMoltingEscapeBigPalette,
  [0x058A] = sMysticMineBigPalette,
  [0x058B] = sNepheShaddollFusionBigPalette,
  [0x058C] = sNeutronBlastBigPalette,
  [0x058D] = sOfferingToTheSnakeDeityBigPalette,
  [0x058E] = sOshaleonBigPalette,
  [0x058F] = sPowerToolDragonBigPalette,
  [0x0590] = sRedDragonArchfiendBigPalette,
  [0x0591] = sRedRebootBigPalette,
  [0x0592] = sReptilanneRageBigPalette,
  [0x0593] = sReptilianneGardnaBigPalette,
  [0x0594] = sReptilianneGorgonBigPalette,
  [0x0595] = sReptilianneHydraBigPalette,
  [0x0596] = sReptilianneMedusaBigPalette,
  [0x0597] = sReptilianneNagaBigPalette,
  [0x0598] = sReptiliannePoisonBigPalette,
  [0x0599] = sReptilianneScyllaBigPalette,
  [0x059A] = sReptilianneServantBigPalette,
  [0x059B] = sReptilianneSpawnBigPalette,
  [0x059C] = sReptilianneVaskiiBigPalette,
  [0x059D] = sReptilianneViperBigPalette,
  [0x059E] = sReturnOfTheDragonLordsBigPalette,
  [0x059F] = sShaddollBeastBigPalette,
  [0x05A0] = sShaddollCoreBigPalette,
  [0x05A1] = sShaddollDragonBigPalette,
  [0x05A2] = sShaddollFalcoBigPalette,
  [0x05A3] = sShaddollFusionBigPalette,
  [0x05A4] = sShaddollHedgehogBigPalette,
  [0x05A5] = sShaddollHoundBigPalette,
  [0x05A6] = sShaddollSchismBigPalette,
  [0x05A7] = sShaddollSquamataBigPalette,
  [0x05A8] = sSilversCryBigPalette,
  [0x05A9] = sSnakeRainBigPalette,
  [0x05AA] = sSnakeWhistleBigPalette,
  [0x05AB] = sStardustDragonBigPalette,
  [0x05AC] = sSupremeKingsCastleBigPalette,
  [0x05AD] = sThatGrassLooksGreenerBigPalette,
  [0x05AE] = sTheDarkMagiciansBigPalette,
  [0x05AF] = sTheMelodyOfAwakeningDragonBigPalette,
  [0x05B0] = sTheWhiteStoneOfAncientsBigPalette,
  [0x05B1] = sTheWhiteStoneOfLegendBigPalette,
  [0x05B2] = sTohushaddollGrystaBigPalette,
  [0x05B3] = sTriangleEcstasySparkBigPalette,
  [0x05B4] = sVennominagaTheDeityOfPoisonousSnakesBigPalette,
  [0x05B5] = sVennominonTheKingOfPoisonousSnakesBigPalette,
  [0x05B6] = sVenomBoaBigPalette,
  [0x05B7] = sVenomBurnBigPalette,
  [0x05B8] = sVenomCobraBigPalette,
  [0x05B9] = sVenomSerpentBigPalette,
  [0x05BA] = sVenomShotBigPalette,
  [0x05BB] = sVenomSnakeBigPalette,
  [0x05BC] = sVenomSwampBigPalette,
  [0x05BD] = sVipersRebirthBigPalette,
  [0x05BE] = sYamorimoriBigPalette,
  [0x05BF] = sYowieBigPalette,
  [0x05C0] = sAceOfSwordBigPalette,
  [0x05C1] = sAceOfWandBigPalette,
  [0x05C2] = sArcanaCallBigPalette,
  [0x05C3] = sArcanaForce0TheFoolBigPalette,
  [0x05C4] = sArcanaForceExTheDarkRulerBigPalette,
  [0x05C5] = sArcanaForceExTheLightRulerBigPalette,
  [0x05C6] = sArcanaForceITheMagicianBigPalette,
  [0x05C7] = sArcanaForceIiiTheEmpressBigPalette,
  [0x05C8] = sArcanaForceIvTheEmperorBigPalette,
  [0x05C9] = sArcanaForceViTheLoversBigPalette,
  [0x05CA] = sArcanaForceViiTheChariotBigPalette,
  [0x05CB] = sArcanaForceXivTemperanceBigPalette,
  [0x05CC] = sArcanaForceXviiiTheMoonBigPalette,
  [0x05CD] = sArcanaForceXxiTheWorldBigPalette,
  [0x05CE] = sAurkusLightswornDruidBigPalette,
  [0x05CF] = sCelestiaLightswornAngelBigPalette,
  [0x05D0] = sChargeOfTheLightBrigadeBigPalette,
  [0x05D1] = sChrysalisChickyBigPalette,
  [0x05D2] = sChrysalisDolphinBigPalette,
  [0x05D3] = sChrysalisMoleBigPalette,
  [0x05D4] = sChrysalisPantailBigPalette,
  [0x05D5] = sChrysalisPinnyBigPalette,
  [0x05D6] = sCocoonPartyBigPalette,
  [0x05D7] = sCocoonRebirthBigPalette,
  [0x05D8] = sColosseumCageOfTheGladiatorBeastsBigPalette,
  [0x05D9] = sContactBigPalette,
  [0x05DA] = sConvertContactBigPalette,
  [0x05DB] = sCrossKeeperBigPalette,
  [0x05DC] = sEhrenLightswornMonkBigPalette,
  [0x05DD] = sElementalHeroAirNeosBigPalette,
  [0x05DE] = sElementalHeroAquaNeosBigPalette,
  [0x05DF] = sElementalHeroChaosNeosBigPalette,
  [0x05E0] = sElementalHeroDarkNeosBigPalette,
  [0x05E1] = sElementalHeroFlareNeosBigPalette,
  [0x05E2] = sElementalHeroGlowNeosBigPalette,
  [0x05E3] = sElementalHeroGrandNeosBigPalette,
  [0x05E4] = sElementalHeroMagmaNeosBigPalette,
  [0x05E5] = sElementalHeroNebulaNeosBigPalette,
  [0x05E6] = sElementalHeroStormNeosBigPalette,
  [0x05E7] = sFelisLightswornArcherBigPalette,
  [0x05E8] = sGaronithLightswornDragonBigPalette,
  [0x05E9] = sGarothLightswornWarriorBigPalette,
  [0x05EA] = sGladiatorBeastAlexanderBigPalette,
  [0x05EB] = sGladiatorBeastAndabataBigPalette,
  [0x05EC] = sGladiatorBeastAndalBigPalette,
  [0x05ED] = sGladiatorBeastAttorixBigPalette,
  [0x05EE] = sGladiatorBeastAugustusBigPalette,
  [0x05EF] = sGladiatorBeastBattleHalberdBigPalette,
  [0x05F0] = sGladiatorBeastBestiariBigPalette,
  [0x05F1] = sGladiatorBeastDariusBigPalette,
  [0x05F2] = sGladiatorBeastDimacariBigPalette,
  [0x05F3] = sGladiatorBeastEquesteBigPalette,
  [0x05F4] = sGladiatorBeastEssedariiBigPalette,
  [0x05F5] = sGladiatorBeastGaiodiazBigPalette,
  [0x05F6] = sGladiatorBeastGyzarusBigPalette,
  [0x05F7] = sGladiatorBeastHeraklinosBigPalette,
  [0x05F8] = sGladiatorBeastHoplomusBigPalette,
  [0x05F9] = sGladiatorBeastLaquariBigPalette,
  [0x05FA] = sGladiatorBeastMurmilloBigPalette,
  [0x05FB] = sGladiatorBeastNerokiusBigPalette,
  [0x05FC] = sGladiatorBeastNoxiousBigPalette,
  [0x05FD] = sGladiatorBeastOctaviusBigPalette,
  [0x05FE] = sGladiatorBeastRetiariBigPalette,
  [0x05FF] = sGladiatorBeastSagittariiBigPalette,
  [0x0600] = sGladiatorBeastSamniteBigPalette,
  [0x0601] = sGladiatorBeastSecutorBigPalette,
  [0x0602] = sGladiatorBeastSpartacusBigPalette,
  [0x0603] = sGladiatorBeastToraxBigPalette,
  [0x0604] = sGladiatorBeastTygeriusBigPalette,
  [0x0605] = sGladiatorBeastWarChariotBigPalette,
  [0x0606] = sGladiatorBeastsBattleArchfiendShieldBigPalette,
  [0x0607] = sGladiatorBeastsBattleGladiusBigPalette,
  [0x0608] = sGladiatorBeastsBattleManicaBigPalette,
  [0x0609] = sGloriousIllusionBigPalette,
  [0x060A] = sInstantNeoSpaceBigPalette,
  [0x060B] = sJainLightswornPaladinBigPalette,
  [0x060C] = sJenisLightswornMenderBigPalette,
  [0x060D] = sKnightOfPentaclesBigPalette,
  [0x060E] = sLightBarrierBigPalette,
  [0x060F] = sLightForceBigPalette,
  [0x0610] = sLightOfDestructionBigPalette,
  [0x0611] = sLightSpiralBigPalette,
  [0x0612] = sLightswornBarrierBigPalette,
  [0x0613] = sLightswornSabreBigPalette,
  [0x0614] = sLightswornSanctuaryBigPalette,
  [0x0615] = sLuminaLightswornSummonerBigPalette,
  [0x0616] = sLylaLightswornSorceressBigPalette,
  [0x0617] = sMichaelTheArchLightswornBigPalette,
  [0x0618] = sMinervaLightswornMaidenBigPalette,
  [0x0619] = sMinervaTheExhaltedLightswornBigPalette,
  [0x061A] = sMiracleContactBigPalette,
  [0x061B] = sMoonTokenBigPalette,
  [0x061C] = sNeoSpaceBigPalette,
  [0x061D] = sNeoSpaceConnectorBigPalette,
  [0x061E] = sNeoSpacianAirHummingbirdBigPalette,
  [0x061F] = sNeoSpacianAquaDolphinBigPalette,
  [0x0620] = sNeoSpacianDarkPantherBigPalette,
  [0x0621] = sNeoSpacianFlareScarabBigPalette,
  [0x0622] = sNeoSpacianGlowMossBigPalette,
  [0x0623] = sNeoSpacianGrandMoleBigPalette,
  [0x0624] = sNexBigPalette,
  [0x0625] = sNextBigPalette,
  [0x0626] = sPentacleOfAceBigPalette,
  [0x0627] = sRaidenHandOfTheLightswornBigPalette,
  [0x0628] = sRealmOfLightBigPalette,
  [0x0629] = sRescueCatBigPalette,
  [0x062A] = sRescueRabbitBigPalette,
  [0x062B] = sReversalOfFateBigPalette,
  [0x062C] = sRinyanLightswornRogueBigPalette,
  [0x062D] = sRykoLightswornHunterBigPalette,
  [0x062E] = sShireLightswornSpiritBigPalette,
  [0x062F] = sSolarRechargeBigPalette,
  [0x0630] = sSuitOfSwordXBigPalette,
  [0x0631] = sThumbsDownBigPalette,
  [0x0632] = sTourOfDoomBigPalette,
  [0x0633] = sTrojanGladiatorBeastBigPalette,
  [0x0634] = sTwlightTwinDragonsBigPalette,
  [0x0635] = sVanquishingLightBigPalette,
  [0x0636] = sWulfLightswornBeastBigPalette,
  [0x0637] = sAllOutAttacksBigPalette,
  [0x0638] = sAncientFairyDragonBigPalette,
  [0x0639] = sAncientGearBigPalette,
  [0x063A] = sAncientGearBeastBigPalette,
  [0x063B] = sAncientGearCannonBigPalette,
  [0x063C] = sAncientGearCastleBigPalette,
  [0x063D] = sAncientGearDrillBigPalette,
  [0x063E] = sAncientGearEngineerBigPalette,
  [0x063F] = sAncientGearExplosiveBigPalette,
  [0x0640] = sAncientGearFactoryBigPalette,
  [0x0641] = sAncientGearFistBigPalette,
  [0x0642] = sAncientGearFrameBigPalette,
  [0x0643] = sAncientGearFusionBigPalette,
  [0x0644] = sAncientGearGadjiltronChimeraBigPalette,
  [0x0645] = sAncientGearGadjiltronDragonBigPalette,
  [0x0646] = sAncientGearGolemBigPalette,
  [0x0647] = sAncientGearGolemUltimatePoundBigPalette,
  [0x0648] = sAncientGearKnightBigPalette,
  [0x0649] = sAncientGearSoldierBigPalette,
  [0x064A] = sAncientGearStatueBigPalette,
  [0x064B] = sAncientGearTankBigPalette,
  [0x064C] = sAncientGearWorkshopBigPalette,
  [0x064D] = sAncientLeafBigPalette,
  [0x064E] = sAncientSacredWyvernBigPalette,
  [0x064F] = sArcanaKnightJokerBigPalette,
  [0x0650] = sArcaneBarrierBigPalette,
  [0x0651] = sArmityleTheChaosPhantasmBigPalette,
  [0x0652] = sBabycerasaurusBigPalette,
  [0x0653] = sBarrierStatueOfTheStormwindsBigPalette,
  [0x0654] = sBattleManiaBigPalette,
  [0x0655] = sBigEvolutionPillBigPalette,
  [0x0656] = sBlackWingedDragonBigPalette,
  [0x0657] = sBeastMachineKingBarbarosUrBigPalette,
  [0x0658] = sChainStrikeBigPalette,
  [0x0659] = sChainSummoningBigPalette,
  [0x065A] = sChaosAncientGearGiantBigPalette,
  [0x065B] = sCoralDragonBigPalette,
  [0x065C] = sCrimsonBladerBigPalette,
  [0x065D] = sCrossDimensonalDuelBigPalette,
  [0x065E] = sCyberDragonInfinityBigPalette,
  [0x065F] = sDarkHorusBigPalette,
  [0x0660] = sDarkblazeDragonBigPalette,
  [0x0661] = sBootUpSoldierDreadDynamoBigPalette,
  [0x0662] = sCastelTheSkyBlasterMusketeerBigPalette,
  [0x0663] = sDamageEqualsReptileBigPalette,
  [0x0664] = sDarkMagicianCircleBigPalette,
  [0x0665] = sDeSynchroBigPalette,
  [0x0666] = sDemiseKingOfArmageddonBigPalette,
  [0x0667] = sDoubleToolCAndDBigPalette,
  [0x0668] = sEndOfTheWorldBigPalette,
  [0x0669] = sEvolzarDolkkaBigPalette,
  [0x066A] = sExchangeOfTheSpiritBigPalette,
  [0x066B] = sFactoryOfOneHundredMachinesBigPalette,
  [0x066C] = sFieldBarrierBigPalette,
  [0x066D] = sFlameRulerBigPalette,
  [0x066E] = sFormulaSynchronBigPalette,
  [0x066F] = sFossilExcavationBigPalette,
  [0x0670] = sGadgetBoxBigPalette,
  [0x0671] = sGeartownBigPalette,
  [0x0672] = sGladiatorProvingGroundBigPalette,
  [0x0673] = sGrandConvergenceBigPalette,
  [0x0674] = sGreatPoseidonBeetleBigPalette,
  [0x0675] = sGreenBaboonDefenderOfTheForestBigPalette,
  [0x0676] = sGungnirDragonOfTheIceBarrierBigPalette,
  [0x0677] = sHeraldOfTheArcLightBigPalette,
  [0x0678] = sHeraldOfUlimatenessBigPalette,
  [0x0679] = sHonestBigPalette,
  [0x067A] = sDragonsMirrorBigPalette,
  [0x067B] = sHuntingInstinctBigPalette,
  [0x067C] = sIcarusAttackBigPalette,
  [0x067D] = sJunkSynchronBigPalette,
  [0x067E] = sLevelTuningBigPalette,
  [0x067F] = sLeviairTheSeaDragonBigPalette,
  [0x0680] = sLifeStreamDragonBigPalette,
  [0x0681] = sMacroCosmosBigPalette,
  [0x0682] = sMagicalArmShieldBigPalette,
  [0x0683] = sMagicalMarionetteBigPalette,
  [0x0684] = sMagiciansCircleBigPalette,
  [0x0685] = sMagnaDragoBigPalette,
  [0x0686] = sMirageDragonBigPalette,
  [0x0687] = sMontageDragonBigPalette,
  [0x0688] = sMorphtronicAcceleratorBigPalette,
  [0x0689] = sMorphtronicBindBigPalette,
  [0x068A] = sMorphtronicBoardenBigPalette,
  [0x068B] = sMorphtronicBoomboxenBigPalette,
  [0x068C] = sMorphtronicCameranBigPalette,
  [0x068D] = sMorphtronicCelfonBigPalette,
  [0x068E] = sMorphtronicClockenBigPalette,
  [0x068F] = sMorphtronicConverterBigPalette,
  [0x0690] = sMorphtronicCordBigPalette,
  [0x0691] = sMorphtronicDatatronBigPalette,
  [0x0692] = sMorphtronicEarfonBigPalette,
  [0x0693] = sMorphtronicEngineBigPalette,
  [0x0694] = sMorphtronicForcefieldBigPalette,
  [0x0695] = sMorphtronicImpactReturnBigPalette,
  [0x0696] = sMorphtronicLantronBigPalette,
  [0x0697] = sMorphtronicMagnenBigPalette,
  [0x0698] = sMorphtronicMagnenBarBigPalette,
  [0x0699] = sMorphtronicMapBigPalette,
  [0x069A] = sMorphtronicMonitronBigPalette,
  [0x069B] = sMorphtronicRadionBigPalette,
  [0x069C] = sMorphtronicRemotenBigPalette,
  [0x069D] = sMorphtronicRepairUnitBigPalette,
  [0x069E] = sMorphtronicRustyEngineBigPalette,
  [0x069F] = sMorphtronicScannenBigPalette,
  [0x06A0] = sMorphtronicScopenBigPalette,
  [0x06A1] = sMorphtronicSlingenBigPalette,
  [0x06A2] = sMorphtronicMixupBigPalette,
  [0x06A3] = sMorphtronicSmartfonBigPalette,
  [0x06A4] = sMorphtronicStaplenBigPalette,
  [0x06A5] = sMorphtronicTelefonBigPalette,
  [0x06A6] = sMorphtronicVacuumenBigPalette,
  [0x06A7] = sMorphtronicVideonBigPalette,
  [0x06A8] = sNaturiaBeastBigPalette,
  [0x06A9] = sNitroWarriorBigPalette,
  [0x06AA] = sPowerFilterBigPalette,
  [0x06AB] = sPseudoSpaceBigPalette,
  [0x06AC] = sRainbowDarkDragonBigPalette,
  [0x06AD] = sRoadWarriorBigPalette,
  [0x06AE] = sScrapIronScarecrowBigPalette,
  [0x06AF] = sSilentMagicianLv4BigPalette,
  [0x06B0] = sSilentMagicianLv8BigPalette,
  [0x06B1] = sSpellChronicleBigPalette,
  [0x06B2] = sSpellGearBigPalette,
  [0x06B3] = sOverflowingTreasureBigPalette,
  [0x06B4] = sSpellStrikerBigPalette,
  [0x06B5] = sTGHyperLibrarianBigPalette,
  [0x06B6] = sTatsunokoBigPalette,
  [0x06B7] = sTrishulaDragonOfTheIceBarrierBigPalette,
  [0x06B8] = sTuningwareBigPalette,
  [0x06B9] = sTurboBoosterBigPalette,
  [0x06BA] = sTurboCannonBigPalette,
  [0x06BB] = sTurboRocketBigPalette,
  [0x06BC] = sTurboSynchronBigPalette,
  [0x06BD] = sTyrannoInfinityBigPalette,
  [0x06BE] = sUltimateAncientGearGolemBigPalette,
  [0x06BF] = sUltimateTyrannoBigPalette,
  [0x06C0] = sUnstableEvolutionBigPalette,
  [0x06C1] = sUrgentTuningBigPalette,
  [0x06C2] = sWarriorOfAtlantisBigPalette,
  [0x06C3] = sWaterhazardBigPalette,
  [0x06C4] = sWeaponChangeBigPalette,
  [0x06C5] = sWetlandsBigPalette,
  [0x06C6] = sXSaberAirbellumBigPalette,
  [0x06C7] = sACatOfIllOmenBigPalette,
  [0x06C8] = sAmazonessBabyTigerBigPalette,
  [0x06C9] = sAmazonessPetLigerBigPalette,
  [0x06CA] = sAmazonessSageBigPalette,
  [0x06CB] = sAmazonessScoutsBigPalette,
  [0x06CC] = sAmazonessFightingSpiritBigPalette,
  [0x06CD] = sAmazonessSpellcasterBigPalette,
  [0x06CE] = sAnteBigPalette,
  [0x06CF] = sAquaJetBigPalette,
  [0x06D0] = sAmazonessTraineeBigPalette,
  [0x06D1] = sAnOwlOfLuckBigPalette,
  [0x06D2] = sAtlanteanAttackSquadBigPalette,
  [0x06D3] = sAtlanteanDragoonsBigPalette,
  [0x06D4] = sAtlanteanHeavyInfantryBigPalette,
  [0x06D5] = sAtlanteanMarksmanBigPalette,
  [0x06D6] = sBeastKingBarbarosBigPalette,
  [0x06D7] = sChainsawInsectBigPalette,
  [0x06D8] = sCharmOfShabtiBigPalette,
  [0x06D9] = sBazooTheSoulEaterBigPalette,
  [0x06DA] = sAshBlossomAndJoyousSpringBigPalette,
  [0x06DB] = sDoubleCycloneBigPalette,
  [0x06DC] = sForbiddenChaliceBigPalette,
  [0x06DD] = sForbiddenDressBigPalette,
  [0x06DE] = sForbiddenLanceBigPalette,
  [0x06DF] = sDramaticRescueBigPalette,
  [0x06E0] = sForgottenTempleOfTheDeepBigPalette,
  [0x06E1] = sClearViceDragonBigPalette,
  [0x06E2] = sCyberneticMagicianBigPalette,
  [0x06E3] = sDarklordDesireBigPalette,
  [0x06E4] = sDeepSeaDivaBigPalette,
  [0x06E5] = sDivinerOfTheHeraldBigPalette,
  [0x06E6] = sElderEntityNordenBigPalette,
  [0x06E7] = sEnragedBattleOxBigPalette,
  [0x06E8] = sFogKingBigPalette,
  [0x06E9] = sGagagigoTheRisenBigPalette,
  [0x06EA] = sGoldenHomunculusBigPalette,
  [0x06EB] = sFusilierDragonTheDualModeBeastBigPalette,
  [0x06EC] = sGamecialTheSeaTurtleKaijuBigPalette,
  [0x06ED] = sGravekeepersCannonholderBigPalette,
  [0x06EE] = sGravekeepersChiefBigPalette,
  [0x06EF] = sGravekeepersCommandantBigPalette,
  [0x06F0] = sGravekeepersCurseBigPalette,
  [0x06F1] = sGravekeepersDescendantBigPalette,
  [0x06F2] = sGravekeepersGuardBigPalette,
  [0x06F3] = sGravekeepersInscriptionBigPalette,
  [0x06F4] = sGravekeepersPriestessBigPalette,
  [0x06F5] = sGravekeepersRecruiterBigPalette,
  [0x06F6] = sGravekeepersShamanBigPalette,
  [0x06F7] = sGravekeepersSpearSoldierBigPalette,
  [0x06F8] = sGravekeepersSpyBigPalette,
  [0x06F9] = sGravekeepersSteleBigPalette,
  [0x06FA] = sGravekeepersTrapBigPalette,
  [0x06FB] = sGravekeepersVassalBigPalette,
  [0x06FC] = sHalfCounterBigPalette,
  [0x06FD] = sInfectedMailBigPalette,
  [0x06FE] = sInfernoFireBlastBigPalette,
  [0x06FF] = sInfernoTempestBigPalette,
  [0x0700] = sLemuriaTheForgottenCityBigPalette,
  [0x0701] = sHeliosDuoMegistusBigPalette,
  [0x0702] = sHeliosThePrimordialSunBigPalette,
  [0x0703] = sHeliosTriceMegistusBigPalette,
  [0x0704] = sLadyOfDBigPalette,
  [0x0705] = sLevelEaterBigPalette,
  [0x0706] = sLightrayDaedalusBigPalette,
  [0x0707] = sLightrayGearfriedBigPalette,
  [0x0708] = sGravekeepersVisionaryBigPalette,
  [0x0709] = sGravekeepersWatcherBigPalette,
  [0x070A] = sMasterHyperionBigPalette,
  [0x070B] = sMezukiBigPalette,
  [0x070C] = sNecrofaceBigPalette,
  [0x070D] = sMorayOfGreedBigPalette,
  [0x070E] = sOilBigPalette,
  [0x070F] = sOneDayOfPeaceBigPalette,
  [0x0710] = sPotOfAvariceBigPalette,
  [0x0711] = sReasoningBigPalette,
  [0x0712] = sNumber39UtopiaBigPalette,
  [0x0713] = sOceanDragonLordNeoDaedalusBigPalette,
  [0x0714] = sPoseidraTheAtlanteanDragonBigPalette,
  [0x0715] = sMaxxCBigPalette,
  [0x0716] = sObliterateBlazeBigPalette,
  [0x0717] = sQueensPawnBigPalette,
  [0x0718] = sRiteOfSpiritBigPalette,
  [0x0719] = sSoulLevyBigPalette,
  [0x071A] = sRoyalTributeBigPalette,
  [0x071B] = sSalvageBigPalette,
  [0x071C] = sShardOfGreedBigPalette,
  [0x071D] = sSurfaceBigPalette,
  [0x071E] = sSilentSwordsmanLv3BigPalette,
  [0x071F] = sSilentSwordsmanLv5BigPalette,
  [0x0720] = sSilentSwordsmanLv7BigPalette,
  [0x0721] = sSoulAbsorbingBoneTowerBigPalette,
  [0x0722] = sSpinedGillmanBigPalette,
  [0x0723] = sSubstitoadBigPalette,
  [0x0724] = sTheAgentOfDestructionVenusBigPalette,
  [0x0725] = sTheAgentOfEntropyUranusBigPalette,
  [0x0726] = sTheAgentOfMiraclesJupiterBigPalette,
  [0x0727] = sTheSacredWatersInTheSkyBigPalette,
  [0x0728] = sTwisterBigPalette,
  [0x0729] = sTheCalculatorBigPalette,
  [0x072A] = sThunderEndDragonBigPalette,
  [0x072B] = sToadallyAwesomeBigPalette,
  [0x072C] = sTreebornFrogBigPalette,
  [0x072D] = sTroopDragonBigPalette,
  [0x072E] = sTualatinBigPalette,
  [0x072F] = sVictoriaBigPalette,
  [0x0730] = sWarmWormBigPalette,
  [0x0731] = sWhiteHornedDragonBigPalette,
  [0x0732] = sZeradiasHeraldOfHeavenBigPalette,
  [0x0733] = sTheAgentOfMysteruEarthBigPalette,
};

const u8 gCardArtUsesExtendedPalette_Hook[] APPEND_RODATA = {
  [0x00AE] = 0,
  [0x0137] = 0,
  [0x020B] = 0,
  [0x0321] = 0,
  [0x0322] = 0,
  [0x0323] = 0,
  [0x0324] = 0,
  [0x0325] = 0,
  [0x0326] = 0,
  [0x0327] = 0,
  [0x0328] = 0,
  [0x0329] = 0,
  [0x032A] = 0,
  [0x032B] = 0,
  [0x032C] = 0,
  [0x032D] = 0,
  [0x032E] = 0,
  [0x032F] = 0,
  [0x0330] = 0,
  [0x0331] = 0,
  [0x0332] = 0,
  [0x0333] = 0,
  [0x0334] = 0,
  [0x0335] = 0,
  [0x0336] = 0,
  [0x0337] = 0,
  [0x0338] = 0,
  [0x0339] = 0,
  [0x033A] = 0,
  [0x033B] = 0,
  [0x033C] = 0,
  [0x033D] = 0,
  [0x033E] = 0,
  [0x033F] = 0,
  [0x0340] = 0,
  [0x0341] = 0,
  [0x0342] = 0,
  [0x0343] = 0,
  [0x0344] = 0,
  [0x0345] = 0,
  [0x0346] = 0,
  [0x0347] = 0,
  [0x0348] = 0,
  [0x0349] = 0,
  [0x034A] = 0,
  [0x034B] = 0,
  [0x034C] = 0,
  [0x034D] = 0,
  [0x034E] = 0,
  [0x034F] = 0,
  [0x0350] = 0,
  [0x0351] = 0,
  [0x0352] = 0,
  [0x0353] = 0,
  [0x0354] = 0,
  [0x0355] = 0,
  [0x0356] = 0,
  [0x0357] = 0,
  [0x0358] = 0,
  [0x0359] = 0,
  [0x035A] = 0,
  [0x035B] = 0,
  [0x035C] = 0,
  [0x035D] = 0,
  [0x035E] = 0,
  [0x035F] = 0,
  [0x0360] = 0,
  [0x0361] = 0,
  [0x0362] = 0,
  [0x0363] = 0,
  [0x0364] = 0,
  [0x0365] = 0,
  [0x0366] = 0,
  [0x0367] = 0,
  [0x0368] = 0,
  [0x0369] = 0,
  [0x036A] = 0,
  [0x036B] = 0,
  [0x036C] = 0,
  [0x036D] = 0,
  [0x036E] = 0,
  [0x036F] = 0,
  [0x0370] = 0,
  [0x0371] = 0,
  [0x0372] = 0,
  [0x0373] = 0,
  [0x0374] = 0,
  [0x0375] = 0,
  [0x0376] = 0,
  [0x0377] = 0,
  [0x0378] = 0,
  [0x0379] = 0,
  [0x037A] = 0,
  [0x037B] = 0,
  [0x037C] = 0,
  [0x037D] = 0,
  [0x037E] = 0,
  [0x037F] = 0,
  [0x0380] = 0,
  [0x0381] = 0,
  [0x0382] = 0,
  [0x0383] = 0,
  [0x0384] = 0,
  [0x0385] = 0,
  [0x0386] = 0,
  [0x0387] = 0,
  [0x0388] = 0,
  [0x0389] = 0,
  [0x038A] = 0,
  [0x038B] = 0,
  [0x038C] = 0,
  [0x038D] = 0,
  [0x038E] = 0,
  [0x038F] = 0,
  [0x0390] = 0,
  [0x0391] = 0,
  [0x0392] = 0,
  [0x0393] = 0,
  [0x0394] = 0,
  [0x0395] = 0,
  [0x0396] = 0,
  [0x0397] = 0,
  [0x0398] = 0,
  [0x0399] = 0,
  [0x039A] = 0,
  [0x039B] = 0,
  [0x039C] = 0,
  [0x039D] = 0,
  [0x039E] = 0,
  [0x039F] = 0,
  [0x03A0] = 0,
  [0x03A1] = 0,
  [0x03A2] = 0,
  [0x03A3] = 0,
  [0x03A4] = 0,
  [0x03A5] = 0,
  [0x03A6] = 0,
  [0x03A7] = 0,
  [0x03A8] = 0,
  [0x03A9] = 0,
  [0x03AA] = 0,
  [0x03AB] = 0,
  [0x03AC] = 0,
  [0x03AD] = 0,
  [0x03AE] = 0,
  [0x03AF] = 0,
  [0x03B0] = 0,
  [0x03B1] = 0,
  [0x03B2] = 0,
  [0x03B3] = 0,
  [0x03B4] = 0,
  [0x03B5] = 0,
  [0x03B6] = 0,
  [0x03B7] = 0,
  [0x03B8] = 0,
  [0x03B9] = 0,
  [0x03BA] = 0,
  [0x03BB] = 0,
  [0x03BC] = 0,
  [0x03BD] = 0,
  [0x03BE] = 0,
  [0x03BF] = 0,
  [0x03C0] = 0,
  [0x03C1] = 0,
  [0x03C2] = 0,
  [0x03C3] = 0,
  [0x03C4] = 0,
  [0x03C5] = 0,
  [0x03C6] = 0,
  [0x03C7] = 0,
  [0x03C8] = 0,
  [0x03C9] = 0,
  [0x03CA] = 0,
  [0x03CB] = 0,
  [0x03CC] = 0,
  [0x03CD] = 0,
  [0x03CE] = 0,
  [0x03CF] = 0,
  [0x03D0] = 0,
  [0x03D1] = 0,
  [0x03D2] = 0,
  [0x03D3] = 0,
  [0x03D4] = 0,
  [0x03D5] = 0,
  [0x03D6] = 0,
  [0x03D7] = 0,
  [0x03D8] = 0,
  [0x03D9] = 0,
  [0x03DA] = 0,
  [0x03DB] = 0,
  [0x03DC] = 0,
  [0x03DD] = 0,
  [0x03DE] = 0,
  [0x03DF] = 0,
  [0x03E0] = 0,
  [0x03E1] = 0,
  [0x03E2] = 0,
  [0x03E3] = 0,
  [0x03E4] = 0,
  [0x03E5] = 0,
  [0x03E6] = 0,
  [0x03E7] = 0,
  [0x03E8] = 0,
  [0x03E9] = 0,
  [0x03EA] = 0,
  [0x03EB] = 0,
  [0x03EC] = 0,
  [0x03ED] = 0,
  [0x03EE] = 0,
  [0x03EF] = 0,
  [0x03F0] = 0,
  [0x03F1] = 0,
  [0x03F2] = 0,
  [0x03F3] = 0,
  [0x03F4] = 0,
  [0x03F5] = 0,
  [0x03F6] = 0,
  [0x03F7] = 0,
  [0x03F8] = 0,
  [0x03F9] = 0,
  [0x03FA] = 0,
  [0x03FB] = 0,
  [0x03FC] = 0,
  [0x03FD] = 0,
  [0x03FE] = 0,
  [0x03FF] = 0,
  [0x0400] = 0,
  [0x0401] = 0,
  [0x0402] = 0,
  [0x0403] = 0,
  [0x0404] = 0,
  [0x0405] = 0,
  [0x0406] = 0,
  [0x0407] = 0,
  [0x0408] = 0,
  [0x0409] = 0,
  [0x040A] = 0,
  [0x040B] = 0,
  [0x040C] = 0,
  [0x040D] = 0,
  [0x040E] = 0,
  [0x040F] = 0,
  [0x0410] = 0,
  [0x0411] = 0,
  [0x0412] = 0,
  [0x0413] = 0,
  [0x0414] = 0,
  [0x0415] = 0,
  [0x0416] = 0,
  [0x0417] = 0,
  [0x0418] = 0,
  [0x0419] = 0,
  [0x041A] = 0,
  [0x041B] = 0,
  [0x041C] = 0,
  [0x041D] = 0,
  [0x041E] = 0,
  [0x041F] = 0,
  [0x0420] = 0,
  [0x0421] = 0,
  [0x0422] = 0,
  [0x0423] = 0,
  [0x0424] = 0,
  [0x0425] = 0,
  [0x0426] = 0,
  [0x0427] = 0,
  [0x0428] = 0,
  [0x0429] = 0,
  [0x042A] = 0,
  [0x042B] = 0,
  [0x042C] = 0,
  [0x042D] = 0,
  [0x042E] = 0,
  [0x042F] = 0,
  [0x0430] = 0,
  [0x0431] = 0,
  [0x0432] = 0,
  [0x0433] = 0,
  [0x0434] = 0,
  [0x0435] = 0,
  [0x0436] = 0,
  [0x0437] = 0,
  [0x0438] = 0,
  [0x0439] = 0,
  [0x043A] = 0,
  [0x043B] = 0,
  [0x043C] = 0,
  [0x043D] = 0,
  [0x043E] = 0,
  [0x043F] = 0,
  [0x0440] = 0,
  [0x0441] = 0,
  [0x0442] = 0,
  [0x0443] = 0,
  [0x0444] = 0,
  [0x0445] = 0,
  [0x0446] = 0,
  [0x0447] = 0,
  [0x0448] = 0,
  [0x0449] = 0,
  [0x044A] = 0,
  [0x044B] = 0,
  [0x044C] = 0,
  [0x044D] = 0,
  [0x044E] = 0,
  [0x044F] = 0,
  [0x0450] = 0,
  [0x0451] = 0,
  [0x0452] = 0,
  [0x0453] = 0,
  [0x0454] = 0,
  [0x0455] = 0,
  [0x0456] = 0,
  [0x0457] = 0,
  [0x0458] = 0,
  [0x0459] = 0,
  [0x045A] = 0,
  [0x045B] = 0,
  [0x045C] = 0,
  [0x045D] = 0,
  [0x045E] = 0,
  [0x045F] = 0,
  [0x0460] = 0,
  [0x0461] = 0,
  [0x0462] = 0,
  [0x0463] = 0,
  [0x0464] = 0,
  [0x0465] = 0,
  [0x0466] = 0,
  [0x0467] = 0,
  [0x0468] = 0,
  [0x0469] = 0,
  [0x046A] = 0,
  [0x046B] = 0,
  [0x046C] = 0,
  [0x046D] = 0,
  [0x046E] = 0,
  [0x046F] = 0,
  [0x0470] = 0,
  [0x0471] = 0,
  [0x0472] = 0,
  [0x0473] = 0,
  [0x0474] = 0,
  [0x0475] = 0,
  [0x0476] = 0,
  [0x0477] = 0,
  [0x0478] = 0,
  [0x0479] = 0,
  [0x047A] = 0,
  [0x047B] = 0,
  [0x047C] = 0,
  [0x047D] = 0,
  [0x047E] = 0,
  [0x047F] = 0,
  [0x0480] = 0,
  [0x0481] = 0,
  [0x0482] = 0,
  [0x0483] = 0,
  [0x0484] = 0,
  [0x0485] = 0,
  [0x0486] = 0,
  [0x0487] = 0,
  [0x0488] = 0,
  [0x0489] = 0,
  [0x048A] = 0,
  [0x048B] = 0,
  [0x048C] = 0,
  [0x048D] = 0,
  [0x048E] = 0,
  [0x048F] = 0,
  [0x0490] = 0,
  [0x0491] = 0,
  [0x0492] = 0,
  [0x0493] = 0,
  [0x0494] = 0,
  [0x0495] = 0,
  [0x0496] = 0,
  [0x0497] = 0,
  [0x0498] = 0,
  [0x0499] = 0,
  [0x049A] = 0,
  [0x049B] = 0,
  [0x049C] = 0,
  [0x049D] = 0,
  [0x049E] = 0,
  [0x049F] = 0,
  [0x04A0] = 0,
  [0x04A1] = 0,
  [0x04A2] = 0,
  [0x04A3] = 0,
  [0x04A4] = 0,
  [0x04A5] = 0,
  [0x04A6] = 0,
  [0x04A7] = 0,
  [0x04A8] = 0,
  [0x04A9] = 0,
  [0x04AA] = 0,
  [0x04AB] = 0,
  [0x04AC] = 0,
  [0x04AD] = 0,
  [0x04AE] = 0,
  [0x04AF] = 0,
  [0x04B0] = 0,
  [0x04B1] = 0,
  [0x04B2] = 0,
  [0x04B3] = 0,
  [0x04B4] = 0,
  [0x04B5] = 0,
  [0x04B6] = 0,
  [0x04B7] = 0,
  [0x04B8] = 0,
  [0x04B9] = 0,
  [0x04BA] = 0,
  [0x04BB] = 0,
  [0x04BC] = 0,
  [0x04BD] = 0,
  [0x04BE] = 0,
  [0x04BF] = 0,
  [0x04C0] = 0,
  [0x04C1] = 0,
  [0x04C2] = 0,
  [0x04C3] = 0,
  [0x04C4] = 0,
  [0x04C5] = 0,
  [0x04C6] = 0,
  [0x04C7] = 0,
  [0x04C8] = 0,
  [0x04C9] = 0,
  [0x04CA] = 0,
  [0x04CB] = 0,
  [0x04CC] = 0,
  [0x04CD] = 0,
  [0x04CE] = 0,
  [0x04CF] = 0,
  [0x04D0] = 0,
  [0x04D1] = 0,
  [0x04D2] = 0,
  [0x04D3] = 0,
  [0x04D4] = 0,
  [0x04D5] = 0,
  [0x04D6] = 0,
  [0x04D7] = 0,
  [0x04D8] = 0,
  [0x04D9] = 0,
  [0x04DA] = 0,
  [0x04DB] = 0,
  [0x04DC] = 0,
  [0x04DD] = 0,
  [0x04DE] = 0,
  [0x04DF] = 0,
  [0x04E0] = 0,
  [0x04E1] = 0,
  [0x04E2] = 0,
  [0x04E3] = 0,
  [0x04E4] = 0,
  [0x04E5] = 0,
  [0x04E6] = 0,
  [0x04E7] = 0,
  [0x04E8] = 0,
  [0x04E9] = 0,
  [0x04EA] = 0,
  [0x04EB] = 0,
  [0x04EC] = 0,
  [0x04ED] = 0,
  [0x04EE] = 0,
  [0x04EF] = 0,
  [0x04F0] = 0,
  [0x04F1] = 0,
  [0x04F2] = 0,
  [0x04F3] = 0,
  [0x04F4] = 0,
  [0x04F5] = 0,
  [0x04F6] = 0,
  [0x04F7] = 0,
  [0x04F8] = 0,
  [0x04F9] = 0,
  [0x04FA] = 0,
  [0x04FB] = 0,
  [0x04FC] = 0,
  [0x04FD] = 0,
  [0x04FE] = 0,
  [0x04FF] = 0,
  [0x0500] = 0,
  [0x0501] = 0,
  [0x0502] = 0,
  [0x0503] = 0,
  [0x0504] = 0,
  [0x0505] = 0,
  [0x0506] = 0,
  [0x0507] = 0,
  [0x0508] = 0,
  [0x0509] = 0,
  [0x050A] = 0,
  [0x050B] = 0,
  [0x050C] = 0,
  [0x050D] = 0,
  [0x050E] = 0,
  [0x050F] = 0,
  [0x0510] = 0,
  [0x0511] = 0,
  [0x0512] = 0,
  [0x0513] = 0,
  [0x0514] = 0,
  [0x0515] = 0,
  [0x0516] = 0,
  [0x0517] = 0,
  [0x0518] = 0,
  [0x0519] = 0,
  [0x051A] = 0,
  [0x051B] = 0,
  [0x051C] = 0,
  [0x051D] = 0,
  [0x051E] = 0,
  [0x051F] = 0,
  [0x0520] = 0,
  [0x0521] = 0,
  [0x0522] = 0,
  [0x0523] = 0,
  [0x0524] = 0,
  [0x0525] = 0,
  [0x0526] = 0,
  [0x0527] = 0,
  [0x0528] = 0,
  [0x0529] = 0,
  [0x052A] = 0,
  [0x052B] = 0,
  [0x052C] = 0,
  [0x052D] = 0,
  [0x052E] = 0,
  [0x052F] = 0,
  [0x0530] = 0,
  [0x0531] = 0,
  [0x0532] = 0,
  [0x0533] = 0,
  [0x0534] = 0,
  [0x0535] = 0,
  [0x0536] = 0,
  [0x0537] = 0,
  [0x0538] = 0,
  [0x0539] = 0,
  [0x053A] = 0,
  [0x053B] = 0,
  [0x053C] = 0,
  [0x053D] = 0,
  [0x053E] = 0,
  [0x053F] = 0,
  [0x0540] = 0,
  [0x0541] = 0,
  [0x0542] = 0,
  [0x0543] = 0,
  [0x0544] = 0,
  [0x0545] = 0,
  [0x0546] = 0,
  [0x0547] = 0,
  [0x0548] = 0,
  [0x0549] = 0,
  [0x054A] = 0,
  [0x054B] = 0,
  [0x054C] = 0,
  [0x054D] = 0,
  [0x054E] = 0,
  [0x054F] = 0,
  [0x0550] = 0,
  [0x0551] = 0,
  [0x0552] = 0,
  [0x0553] = 0,
  [0x0554] = 0,
  [0x0555] = 0,
  [0x0556] = 0,
  [0x0557] = 0,
  [0x0558] = 0,
  [0x0559] = 0,
  [0x055A] = 0,
  [0x055B] = 0,
  [0x055C] = 0,
  [0x055D] = 0,
  [0x055E] = 0,
  [0x055F] = 0,
  [0x0560] = 0,
  [0x0561] = 0,
  [0x0562] = 0,
  [0x0563] = 0,
  [0x0564] = 0,
  [0x0565] = 0,
  [0x0566] = 0,
  [0x0567] = 0,
  [0x0568] = 0,
  [0x0569] = 0,
  [0x056A] = 0,
  [0x056B] = 0,
  [0x056C] = 0,
  [0x056D] = 0,
  [0x056E] = 0,
  [0x056F] = 0,
  [0x0570] = 0,
  [0x0571] = 0,
  [0x0572] = 0,
  [0x0573] = 0,
  [0x0574] = 0,
  [0x0575] = 0,
  [0x0576] = 0,
  [0x0577] = 0,
  [0x0578] = 0,
  [0x0579] = 0,
  [0x057A] = 0,
  [0x057B] = 0,
  [0x057C] = 0,
  [0x057D] = 0,
  [0x057E] = 0,
  [0x057F] = 0,
  [0x0580] = 0,
  [0x0581] = 0,
  [0x0582] = 0,
  [0x0583] = 0,
  [0x0584] = 0,
  [0x0585] = 0,
  [0x0586] = 0,
  [0x0587] = 0,
  [0x0588] = 0,
  [0x0589] = 0,
  [0x058A] = 0,
  [0x058B] = 0,
  [0x058C] = 0,
  [0x058D] = 0,
  [0x058E] = 0,
  [0x058F] = 0,
  [0x0590] = 0,
  [0x0591] = 0,
  [0x0592] = 0,
  [0x0593] = 0,
  [0x0594] = 0,
  [0x0595] = 0,
  [0x0596] = 0,
  [0x0597] = 0,
  [0x0598] = 0,
  [0x0599] = 0,
  [0x059A] = 0,
  [0x059B] = 0,
  [0x059C] = 0,
  [0x059D] = 0,
  [0x059E] = 0,
  [0x059F] = 0,
  [0x05A0] = 0,
  [0x05A1] = 0,
  [0x05A2] = 0,
  [0x05A3] = 0,
  [0x05A4] = 0,
  [0x05A5] = 0,
  [0x05A6] = 0,
  [0x05A7] = 0,
  [0x05A8] = 0,
  [0x05A9] = 0,
  [0x05AA] = 0,
  [0x05AB] = 0,
  [0x05AC] = 0,
  [0x05AD] = 0,
  [0x05AE] = 0,
  [0x05AF] = 0,
  [0x05B0] = 0,
  [0x05B1] = 0,
  [0x05B2] = 0,
  [0x05B3] = 0,
  [0x05B4] = 0,
  [0x05B5] = 0,
  [0x05B6] = 0,
  [0x05B7] = 0,
  [0x05B8] = 0,
  [0x05B9] = 0,
  [0x05BA] = 0,
  [0x05BB] = 0,
  [0x05BC] = 0,
  [0x05BD] = 0,
  [0x05BE] = 0,
  [0x05BF] = 0,
  [0x05C0] = 0,
  [0x05C1] = 0,
  [0x05C2] = 0,
  [0x05C3] = 0,
  [0x05C4] = 0,
  [0x05C5] = 0,
  [0x05C6] = 0,
  [0x05C7] = 0,
  [0x05C8] = 0,
  [0x05C9] = 0,
  [0x05CA] = 0,
  [0x05CB] = 0,
  [0x05CC] = 0,
  [0x05CD] = 0,
  [0x05CE] = 0,
  [0x05CF] = 0,
  [0x05D0] = 0,
  [0x05D1] = 0,
  [0x05D2] = 0,
  [0x05D3] = 0,
  [0x05D4] = 0,
  [0x05D5] = 0,
  [0x05D6] = 0,
  [0x05D7] = 0,
  [0x05D8] = 0,
  [0x05D9] = 0,
  [0x05DA] = 0,
  [0x05DB] = 0,
  [0x05DC] = 0,
  [0x05DD] = 0,
  [0x05DE] = 0,
  [0x05DF] = 0,
  [0x05E0] = 0,
  [0x05E1] = 0,
  [0x05E2] = 0,
  [0x05E3] = 0,
  [0x05E4] = 0,
  [0x05E5] = 0,
  [0x05E6] = 0,
  [0x05E7] = 0,
  [0x05E8] = 0,
  [0x05E9] = 0,
  [0x05EA] = 0,
  [0x05EB] = 0,
  [0x05EC] = 0,
  [0x05ED] = 0,
  [0x05EE] = 0,
  [0x05EF] = 0,
  [0x05F0] = 0,
  [0x05F1] = 0,
  [0x05F2] = 0,
  [0x05F3] = 0,
  [0x05F4] = 0,
  [0x05F5] = 0,
  [0x05F6] = 0,
  [0x05F7] = 0,
  [0x05F8] = 0,
  [0x05F9] = 0,
  [0x05FA] = 0,
  [0x05FB] = 0,
  [0x05FC] = 0,
  [0x05FD] = 0,
  [0x05FE] = 0,
  [0x05FF] = 0,
  [0x0600] = 0,
  [0x0601] = 0,
  [0x0602] = 0,
  [0x0603] = 0,
  [0x0604] = 0,
  [0x0605] = 0,
  [0x0606] = 0,
  [0x0607] = 0,
  [0x0608] = 0,
  [0x0609] = 0,
  [0x060A] = 0,
  [0x060B] = 0,
  [0x060C] = 0,
  [0x060D] = 0,
  [0x060E] = 0,
  [0x060F] = 0,
  [0x0610] = 0,
  [0x0611] = 0,
  [0x0612] = 0,
  [0x0613] = 0,
  [0x0614] = 0,
  [0x0615] = 0,
  [0x0616] = 0,
  [0x0617] = 0,
  [0x0618] = 0,
  [0x0619] = 0,
  [0x061A] = 0,
  [0x061B] = 0,
  [0x061C] = 0,
  [0x061D] = 0,
  [0x061E] = 0,
  [0x061F] = 0,
  [0x0620] = 0,
  [0x0621] = 0,
  [0x0622] = 0,
  [0x0623] = 0,
  [0x0624] = 0,
  [0x0625] = 0,
  [0x0626] = 0,
  [0x0627] = 0,
  [0x0628] = 0,
  [0x0629] = 0,
  [0x062A] = 0,
  [0x062B] = 0,
  [0x062C] = 0,
  [0x062D] = 0,
  [0x062E] = 0,
  [0x062F] = 0,
  [0x0630] = 0,
  [0x0631] = 0,
  [0x0632] = 0,
  [0x0633] = 0,
  [0x0634] = 0,
  [0x0635] = 0,
  [0x0636] = 0,
  [0x0637] = 0,
  [0x0638] = 0,
  [0x0639] = 0,
  [0x063A] = 0,
  [0x063B] = 0,
  [0x063C] = 0,
  [0x063D] = 0,
  [0x063E] = 0,
  [0x063F] = 0,
  [0x0640] = 0,
  [0x0641] = 0,
  [0x0642] = 0,
  [0x0643] = 0,
  [0x0644] = 0,
  [0x0645] = 0,
  [0x0646] = 0,
  [0x0647] = 0,
  [0x0648] = 0,
  [0x0649] = 0,
  [0x064A] = 0,
  [0x064B] = 0,
  [0x064C] = 0,
  [0x064D] = 0,
  [0x064E] = 0,
  [0x064F] = 0,
  [0x0650] = 0,
  [0x0651] = 0,
  [0x0652] = 0,
  [0x0653] = 0,
  [0x0654] = 0,
  [0x0655] = 0,
  [0x0656] = 0,
  [0x0657] = 0,
  [0x0658] = 0,
  [0x0659] = 0,
  [0x065A] = 0,
  [0x065B] = 0,
  [0x065C] = 0,
  [0x065D] = 0,
  [0x065E] = 0,
  [0x065F] = 0,
  [0x0660] = 0,
  [0x0661] = 0,
  [0x0662] = 0,
  [0x0663] = 0,
  [0x0664] = 0,
  [0x0665] = 0,
  [0x0666] = 0,
  [0x0667] = 0,
  [0x0668] = 0,
  [0x0669] = 0,
  [0x066A] = 0,
  [0x066B] = 0,
  [0x066C] = 0,
  [0x066D] = 0,
  [0x066E] = 0,
  [0x066F] = 0,
  [0x0670] = 0,
  [0x0671] = 0,
  [0x0672] = 0,
  [0x0673] = 0,
  [0x0674] = 0,
  [0x0675] = 0,
  [0x0676] = 0,
  [0x0677] = 0,
  [0x0678] = 0,
  [0x0679] = 0,
  [0x067A] = 0,
  [0x067B] = 0,
  [0x067C] = 0,
  [0x067D] = 0,
  [0x067E] = 0,
  [0x067F] = 0,
  [0x0680] = 0,
  [0x0681] = 0,
  [0x0682] = 0,
  [0x0683] = 0,
  [0x0684] = 0,
  [0x0685] = 0,
  [0x0686] = 0,
  [0x0687] = 0,
  [0x0688] = 0,
  [0x0689] = 0,
  [0x068A] = 0,
  [0x068B] = 0,
  [0x068C] = 0,
  [0x068D] = 0,
  [0x068E] = 0,
  [0x068F] = 0,
  [0x0690] = 0,
  [0x0691] = 0,
  [0x0692] = 0,
  [0x0693] = 0,
  [0x0694] = 0,
  [0x0695] = 0,
  [0x0696] = 0,
  [0x0697] = 0,
  [0x0698] = 0,
  [0x0699] = 0,
  [0x069A] = 0,
  [0x069B] = 0,
  [0x069C] = 0,
  [0x069D] = 0,
  [0x069E] = 0,
  [0x069F] = 0,
  [0x06A0] = 0,
  [0x06A1] = 0,
  [0x06A2] = 0,
  [0x06A3] = 0,
  [0x06A4] = 0,
  [0x06A5] = 0,
  [0x06A6] = 0,
  [0x06A7] = 0,
  [0x06A8] = 0,
  [0x06A9] = 0,
  [0x06AA] = 0,
  [0x06AB] = 0,
  [0x06AC] = 0,
  [0x06AD] = 0,
  [0x06AE] = 0,
  [0x06AF] = 0,
  [0x06B0] = 0,
  [0x06B1] = 0,
  [0x06B2] = 0,
  [0x06B3] = 0,
  [0x06B4] = 0,
  [0x06B5] = 0,
  [0x06B6] = 0,
  [0x06B7] = 0,
  [0x06B8] = 0,
  [0x06B9] = 0,
  [0x06BA] = 0,
  [0x06BB] = 0,
  [0x06BC] = 0,
  [0x06BD] = 0,
  [0x06BE] = 0,
  [0x06BF] = 0,
  [0x06C0] = 0,
  [0x06C1] = 0,
  [0x06C2] = 0,
  [0x06C3] = 0,
  [0x06C4] = 0,
  [0x06C5] = 0,
  [0x06C6] = 0,
  [0x06C7] = 0,
  [0x06C8] = 0,
  [0x06C9] = 0,
  [0x06CA] = 0,
  [0x06CB] = 0,
  [0x06CC] = 0,
  [0x06CD] = 0,
  [0x06CE] = 0,
  [0x06CF] = 0,
  [0x06D0] = 0,
  [0x06D1] = 0,
  [0x06D2] = 0,
  [0x06D3] = 0,
  [0x06D4] = 0,
  [0x06D5] = 0,
  [0x06D6] = 0,
  [0x06D7] = 0,
  [0x06D8] = 0,
  [0x06D9] = 0,
  [0x06DA] = 0,
  [0x06DB] = 0,
  [0x06DC] = 0,
  [0x06DD] = 0,
  [0x06DE] = 0,
  [0x06DF] = 0,
  [0x06E0] = 0,
  [0x06E1] = 0,
  [0x06E2] = 0,
  [0x06E3] = 0,
  [0x06E4] = 0,
  [0x06E5] = 0,
  [0x06E6] = 0,
  [0x06E7] = 0,
  [0x06E8] = 0,
  [0x06E9] = 0,
  [0x06EA] = 0,
  [0x06EB] = 0,
  [0x06EC] = 0,
  [0x06ED] = 0,
  [0x06EE] = 0,
  [0x06EF] = 0,
  [0x06F0] = 0,
  [0x06F1] = 0,
  [0x06F2] = 0,
  [0x06F3] = 0,
  [0x06F4] = 0,
  [0x06F5] = 0,
  [0x06F6] = 0,
  [0x06F7] = 0,
  [0x06F8] = 0,
  [0x06F9] = 0,
  [0x06FA] = 0,
  [0x06FB] = 0,
  [0x06FC] = 0,
  [0x06FD] = 0,
  [0x06FE] = 0,
  [0x06FF] = 0,
  [0x0700] = 0,
  [0x0701] = 0,
  [0x0702] = 0,
  [0x0703] = 0,
  [0x0704] = 0,
  [0x0705] = 0,
  [0x0706] = 0,
  [0x0707] = 0,
  [0x0708] = 0,
  [0x0709] = 0,
  [0x070A] = 0,
  [0x070B] = 0,
  [0x070C] = 0,
  [0x070D] = 0,
  [0x070E] = 0,
  [0x070F] = 0,
  [0x0710] = 0,
  [0x0711] = 0,
  [0x0712] = 0,
  [0x0713] = 0,
  [0x0714] = 0,
  [0x0715] = 0,
  [0x0716] = 0,
  [0x0717] = 0,
  [0x0718] = 0,
  [0x0719] = 0,
  [0x071A] = 0,
  [0x071B] = 0,
  [0x071C] = 0,
  [0x071D] = 0,
  [0x071E] = 0,
  [0x071F] = 0,
  [0x0720] = 0,
  [0x0721] = 0,
  [0x0722] = 0,
  [0x0723] = 0,
  [0x0724] = 0,
  [0x0725] = 0,
  [0x0726] = 0,
  [0x0727] = 0,
  [0x0728] = 0,
  [0x0729] = 0,
  [0x072A] = 0,
  [0x072B] = 0,
  [0x072C] = 0,
  [0x072D] = 0,
  [0x072E] = 0,
  [0x072F] = 0,
  [0x0730] = 0,
  [0x0731] = 0,
  [0x0732] = 0,
  [0x0733] = 0,
};

const unsigned char *gMiniCardArts_Hook[] APPEND_RODATA = {
  [0x00AE] = sSenjuOfTheThousandHandsMiniArt,
  [0x0137] = sBlackPendantMiniArt,
  [0x020B] = sTheBistroButcherMiniArt,
  [0x0321] = sSorcererOfDarkMagicMiniArt,
  [0x0322] = sDeckDestructionVirusMiniArt,
  [0x0323] = sMagiciansValkyriaMiniArt,
  [0x0324] = sBlueEyesShiningDragonMiniArt,
  [0x0325] = sPaladinOfWhiteDragonMiniArt,
  [0x0326] = sCardOfDemiseMiniArt,
  [0x0327] = sCardOfSanctityMiniArt,
  [0x0328] = sShieldAndSwordMiniArt,
  [0x0329] = sBlueEyesChaosMaxDragonMiniArt,
  [0x032A] = sChainEnergyMiniArt,
  [0x032B] = sSpellCancellerMiniArt,
  [0x032C] = sExchangeMiniArt,
  [0x032D] = sCopycatMiniArt,
  [0x032E] = sMagePowerMiniArt,
  [0x032F] = sKaibamanMiniArt,
  [0x0330] = sUltimateOfferingMiniArt,
  [0x0331] = sUnitedWeStandMiniArt,
  [0x0332] = sWaveMotionCannonMiniArt,
  [0x0333] = sStJoanMiniArt,
  [0x0334] = sPyramidOfLightMiniArt,
  [0x0335] = sSoulExchangeMiniArt,
  [0x0336] = sMysticalSpaceTyphoonMiniArt,
  [0x0337] = sRareMetalDragonMiniArt,
  [0x0338] = sDoubleSummonMiniArt,
  [0x0339] = sObnoxiousCelticGuardianMiniArt,
  [0x033A] = sMaskOfRestrictMiniArt,
  [0x033B] = sFairyBoxMiniArt,
  [0x033C] = sCostDownMiniArt,
  [0x033D] = sAncientRulesMiniArt,
  [0x033E] = sMagicJammerMiniArt,
  [0x033F] = sSealOfOrichalcosMiniArt,
  [0x0340] = sFamiliarKnightMiniArt,
  [0x0341] = sRiryokuMiniArt,
  [0x0342] = sSpearDragonMiniArt,
  [0x0343] = sSagesStoneMiniArt,
  [0x0344] = sBowganianMiniArt,
  [0x0345] = sDarkMagicCurtainMiniArt,
  [0x0346] = sCatsEarTribeMiniArt,
  [0x0347] = sCureMermaidMiniArt,
  [0x0348] = sDesKoalaMiniArt,
  [0x0349] = sSkillDrainMiniArt,
  [0x034A] = sGuardianTreasureMiniArt,
  [0x034B] = sJarOfGreedMiniArt,
  [0x034C] = sMadSwordBeastMiniArt,
  [0x034D] = sOjamaTrioMiniArt,
  [0x034E] = sLusterDragonMiniArt,
  [0x034F] = sMysticalShineBallMiniArt,
  [0x0350] = sGoblinThiefMiniArt,
  [0x0351] = sHayabusaKnightMiniArt,
  [0x0352] = sMagicCylinderMiniArt,
  [0x0353] = sBlockAttackMiniArt,
  [0x0354] = sDelinquentDuoMiniArt,
  [0x0355] = sDrainingShieldMiniArt,
  [0x0356] = sMeteorOfDestructionMiniArt,
  [0x0357] = sTollMiniArt,
  [0x0358] = sRainOfMercyMiniArt,
  [0x0359] = sSolarFlareDragonMiniArt,
  [0x035A] = sYataGarasuMiniArt,
  [0x035B] = sUpstartGoblinMiniArt,
  [0x035C] = sNegateAttackMiniArt,
  [0x035D] = sReloadMiniArt,
  [0x035E] = sMaraudingCaptainMiniArt,
  [0x035F] = sSecretBarrelMiniArt,
  [0x0360] = sRobbinGoblinMiniArt,
  [0x0361] = sRobbinZombieMiniArt,
  [0x0362] = sCallOfTheHauntedMiniArt,
  [0x0363] = sKaiserGliderMiniArt,
  [0x0364] = sPiranhaArmyMiniArt,
  [0x0365] = sMoisterCreatureMiniArt,
  [0x0366] = sWhiteMagicianPikeruMiniArt,
  [0x0367] = sEbonMagicianCurranMiniArt,
  [0x0368] = sWeatherReportMiniArt,
  [0x0369] = sWarriorOfZeraMiniArt,
  [0x036A] = sTimeSealMiniArt,
  [0x036B] = sThousandEnergyMiniArt,
  [0x036C] = sTheDarkDoorMiniArt,
  [0x036D] = sSwiftGaiaTheFierceKnightMiniArt,
  [0x036E] = sSelfDestructButtonMiniArt,
  [0x036F] = sSkullInvitationMiniArt,
  [0x0370] = sNightmareHorseMiniArt,
  [0x0371] = sVampireBabyMiniArt,
  [0x0372] = sTheForcefulSentryMiniArt,
  [0x0373] = sTerrorkingSalmonMiniArt,
  [0x0374] = sSasukeSamuraiMiniArt,
  [0x0375] = sMaryokutaiMiniArt,
  [0x0376] = sMermaidKnightMiniArt,
  [0x0377] = sMefistTheInfernalGeneralMiniArt,
  [0x0378] = sGuardianAngelJoanMiniArt,
  [0x0379] = sPetenTheDarkClownMiniArt,
  [0x037A] = sLimiterRemovalMiniArt,
  [0x037B] = sJustDesertsMiniArt,
  [0x037C] = sGilasaurusMiniArt,
  [0x037D] = sGravityBindMiniArt,
  [0x037E] = sGiftOfTheMysticalElfMiniArt,
  [0x037F] = sRecklessGreedMiniArt,
  [0x0380] = sAirknightParshathMiniArt,
  [0x0381] = sAmphibiousBugrothMk3MiniArt,
  [0x0382] = sBlackTyrannoMiniArt,
  [0x0383] = sTheAgentOfCreationVenusMiniArt,
  [0x0384] = sBlastingTheRuinsMiniArt,
  [0x0385] = sCurseOfDarknessMiniArt,
  [0x0386] = sCoffinSellerMiniArt,
  [0x0387] = sCardDestructionMiniArt,
  [0x0388] = sDarkRoomOfNightmareMiniArt,
  [0x0389] = sDarkDriceratopsMiniArt,
  [0x038A] = sGracefulCharityMiniArt,
  [0x038B] = sGreatMajuGarzettMiniArt,
  [0x038C] = sTrianglePowerMiniArt,
  [0x038D] = sTwinSwordsOfFlashingLightTryceMiniArt,
  [0x038E] = sThousandKnivesMiniArt,
  [0x038F] = sSoulTakerMiniArt,
  [0x0390] = sSolarRayMiniArt,
  [0x0391] = sSolemnWishesMiniArt,
  [0x0392] = sStealthBirdMiniArt,
  [0x0393] = sNeedleBurrowerMiniArt,
  [0x0394] = sKa2DesScissorsMiniArt,
  [0x0395] = sImperialOrderMiniArt,
  [0x0396] = sGrenMajuDaEizaMiniArt,
  [0x0397] = sRoyalDecreeMiniArt,
  [0x0398] = sReaperOnTheNightmareMiniArt,
  [0x0399] = sNegativeEnergyMiniArt,
  [0x039A] = sMatazaTheZapperMiniArt,
  [0x039B] = sDoubleCostonMiniArt,
  [0x039C] = sPreciousCardsFromBeyondMiniArt,
  [0x039D] = sTyrantDragonMiniArt,
  [0x039E] = sFinalCountdownMiniArt,
  [0x039F] = sAbsorbingKidFromTheSkyMiniArt,
  [0x03A0] = sArsenalBugMiniArt,
  [0x03A1] = sBurningLandMiniArt,
  [0x03A2] = sBattleFootballerMiniArt,
  [0x03A3] = sDancingFairyMiniArt,
  [0x03A4] = sSpiritOfTheBreezeMiniArt,
  [0x03A5] = sDropOffMiniArt,
  [0x03A6] = sGoblinKingMiniArt,
  [0x03A7] = sGranadoraMiniArt,
  [0x03A8] = sHyperHammerheadMiniArt,
  [0x03A9] = sGyakuGirePandaMiniArt,
  [0x03AA] = sGracefulDiceMiniArt,
  [0x03AB] = sBerserkGorillaMiniArt,
  [0x03AC] = sChaosGreedMiniArt,
  [0x03AD] = sBookOfMoonMiniArt,
  [0x03AE] = sBurningAlgaeMiniArt,
  [0x03AF] = sDarklordMarieMiniArt,
  [0x03B0] = sFenrirMiniArt,
  [0x03B1] = sMagicalMerchantMiniArt,
  [0x03B2] = sRaregoldArmorMiniArt,
  [0x03B3] = sSpiritReaperMiniArt,
  [0x03B4] = sThunderCrashMiniArt,
  [0x03B5] = sTorpedoFishMiniArt,
  [0x03B6] = sSevenToolsOfTheBanditMiniArt,
  [0x03B7] = sRivalryOfWarlordsMiniArt,
  [0x03B8] = sRingOfDestructionMiniArt,
  [0x03B9] = sSasukeSamurai2MiniArt,
  [0x03BA] = sSasukeSamurai3MiniArt,
  [0x03BB] = sServantOfCatabolismMiniArt,
  [0x03BC] = sManThroTroMiniArt,
  [0x03BD] = sLevelLimitAreaBMiniArt,
  [0x03BE] = sSpiritRyuMiniArt,
  [0x03BF] = sAmazonessTigerMiniArt,
  [0x03C0] = sBlastHeldByATributeMiniArt,
  [0x03C1] = sDDWarriorMiniArt,
  [0x03C2] = sConfiscationMiniArt,
  [0x03C3] = sBreakerTheMagicalWarriorMiniArt,
  [0x03C4] = sDesKangarooMiniArt,
  [0x03C5] = sDrillagoMiniArt,
  [0x03C6] = sDarkSnakeSyndromeMiniArt,
  [0x03C7] = sJarRobberMiniArt,
  [0x03C8] = sGravekeepersServantMiniArt,
  [0x03C9] = sDiceJarMiniArt,
  [0x03CA] = sKnightsTitleMiniArt,
  [0x03CB] = sJowlsOfDarkDemiseMiniArt,
  [0x03CC] = sKishidoSpiritMiniArt,
  [0x03CD] = sPossessedDarkSoulMiniArt,
  [0x03CE] = sRoyalKnightMiniArt,
  [0x03CF] = sTheThingInTheCraterMiniArt,
  [0x03D0] = sCreatureSwapMiniArt,
  [0x03D1] = sLesserFiendMiniArt,
  [0x03D2] = sSpiritOfThePotOfGreedMiniArt,
  [0x03D3] = sZaborgTheThunderMonarchMiniArt,
  [0x03D4] = sBottomlessShiftingSandMiniArt,
  [0x03D5] = sFirePrincessMiniArt,
  [0x03D6] = sInvaderOfTheThroneMiniArt,
  [0x03D7] = sTheFluteOfSummoningDragonMiniArt,
  [0x03D8] = sSpiritCallerMiniArt,
  [0x03D9] = sVengefulBogSpiritMiniArt,
  [0x03DA] = sWallOfRevealingLightMiniArt,
  [0x03DB] = sWorldSuppressionMiniArt,
  [0x03DC] = sRyuKishinClownMiniArt,
  [0x03DD] = sDarkDustSpiritMiniArt,
  [0x03DE] = sGhostKnightOfJackalMiniArt,
  [0x03DF] = sKaiserColosseumMiniArt,
  [0x03E0] = sNightmareWheelMiniArt,
  [0x03E1] = sMirrorWallMiniArt,
  [0x03E2] = sMajuGarzettMiniArt,
  [0x03E3] = sDustTornadoMiniArt,
  [0x03E4] = sEctoplasmerMiniArt,
  [0x03E5] = sLeviaDragonDaedalusMiniArt,
  [0x03E6] = sThebanNightmareMiniArt,
  [0x03E7] = sBigBangShotMiniArt,
  [0x03E8] = sPolymerizationMiniArt,
  [0x03E9] = sCyberDragonMiniArt,
  [0x03EA] = sCyberTwinDragonMiniArt,
  [0x03EB] = sCyberEndDragonMiniArt,
  [0x03EC] = sCaiusTheShadowMonarchMiniArt,
  [0x03ED] = sMobiusTheFrostMonarchMiniArt,
  [0x03EE] = sProtoCyberDragonMiniArt,
  [0x03EF] = sAmazonessArcherMiniArt,
  [0x03F0] = sElementalHeroAvianMiniArt,
  [0x03F1] = sElementalHeroBurstinatrixMiniArt,
  [0x03F2] = sElementalHeroSparkmanMiniArt,
  [0x03F3] = sElementalHeroBubblemanMiniArt,
  [0x03F4] = sElementalHeroWildheartMiniArt,
  [0x03F5] = sElementalHeroBladedgeMiniArt,
  [0x03F6] = sElementalHeroClaymanMiniArt,
  [0x03F7] = sElementalHeroMudballmanMiniArt,
  [0x03F8] = sHarpieLady1MiniArt,
  [0x03F9] = sHarpieLady2MiniArt,
  [0x03FA] = sHarpieLady3MiniArt,
  [0x03FB] = sSpellEconomicsMiniArt,
  [0x03FC] = sTheSanctuaryInTheSkyMiniArt,
  [0x03FD] = sMirrorForceMiniArt,
  [0x03FE] = sLevelLimitAreaAMiniArt,
  [0x03FF] = sBlueEyesChaosDragonMiniArt,
  [0x0400] = sBlowbackDragonMiniArt,
  [0x0401] = sChaosCommandMagicianMiniArt,
  [0x0402] = sBookOfLifeMiniArt,
  [0x0403] = sBookOfTaiyouMiniArt,
  [0x0404] = sDeFusionMiniArt,
  [0x0405] = sDiffusionWaveMotionMiniArt,
  [0x0406] = sAutonomousActionUnitMiniArt,
  [0x0407] = sElementalHeroRampartBlasterMiniArt,
  [0x0408] = sALegendaryOceanMiniArt,
  [0x0409] = sDarkMagicianOfChaosMiniArt,
  [0x040A] = sDedicationThroughLightAndDarknessMiniArt,
  [0x040B] = sElementalHeroSteamHealerMiniArt,
  [0x040C] = sElementalHeroPhoenixEnforcerMiniArt,
  [0x040D] = sElementalHeroShiningPhoenixEnforcerMiniArt,
  [0x040E] = sElementalHeroFlameWingmanMiniArt,
  [0x040F] = sElementalHeroShiningFlareWingmanMiniArt,
  [0x0410] = sElementalHeroTempestMiniArt,
  [0x0411] = sElementalHeroWildedgeMiniArt,
  [0x0412] = sElementalHeroThunderGiantMiniArt,
  [0x0413] = sElementalHeroMarinerMiniArt,
  [0x0414] = sElementalHeroElectrumMiniArt,
  [0x0415] = sElementalHeroNecroshadeMiniArt,
  [0x0416] = sMiracleFusionMiniArt,
  [0x0417] = sTheAgentOfForceMarsMiniArt,
  [0x0418] = sChaosEmperorDragonEnvoyOfTheEndMiniArt,
  [0x0419] = sBlackLusterSoldierEnvoyOfTheBeginningMiniArt,
  [0x041A] = sElementalHeroNeosMiniArt,
  [0x041B] = sElementalHeroWoodsmanMiniArt,
  [0x041C] = sElementalHeroOceanMiniArt,
  [0x041D] = sElementalHeroHeatMiniArt,
  [0x041E] = sElementalHeroLadyHeatMiniArt,
  [0x041F] = sElementalHeroNeosAliusMiniArt,
  [0x0420] = sElementalHeroGreatTornadoMiniArt,
  [0x0421] = sElementalHeroTerraFirmaMiniArt,
  [0x0422] = sElementalHeroKnospeMiniArt,
  [0x0423] = sElementalHeroPoisonRoseMiniArt,
  [0x0424] = sElementalHeroAbsoluteZeroMiniArt,
  [0x0425] = sElementalHeroWildWingmanMiniArt,
  [0x0426] = sElementalHeroVolticMiniArt,
  [0x0427] = sElementalHeroFlashMiniArt,
  [0x0428] = sElementalHeroGaiaMiniArt,
  [0x0429] = sElementalHeroEscuridaoMiniArt,
  [0x042A] = sElementalHeroTheShiningMiniArt,
  [0x042B] = sElementalHeroInfernoMiniArt,
  [0x042C] = sElementalHeroNecroidShamanMiniArt,
  [0x042D] = sElementalHeroPlasmaViceMiniArt,
  [0x042E] = sFusionRecoveryMiniArt,
  [0x042F] = sSkyscraperMiniArt,
  [0x0430] = sHHeatedHeartMiniArt,
  [0x0431] = sEEmergencyCallMiniArt,
  [0x0432] = sRRighteousJusticeMiniArt,
  [0x0433] = sOOversoulMiniArt,
  [0x0434] = sFutureFusionMiniArt,
  [0x0435] = sElementalHeroCaptainGoldMiniArt,
  [0x0436] = sElementalHeroIceEdgeMiniArt,
  [0x0437] = sElementalHeroBlazemanMiniArt,
  [0x0438] = sElementalHeroStratosMiniArt,
  [0x0439] = sChimeratechOverdragonMiniArt,
  [0x043A] = sCyberneticFusionSupportMiniArt,
  [0x043B] = sOverloadFusionMiniArt,
  [0x043C] = sPowerBondMiniArt,
  [0x043D] = sFusionSageMiniArt,
  [0x043E] = sLyriluscIndependentNightingaleMiniArt,
  [0x043F] = sTheTyrantNeptuneMiniArt,
  [0x0440] = sTheSplendidVenusMiniArt,
  [0x0441] = sTheBigSaturnMiniArt,
  [0x0442] = sTheTripperMercuryMiniArt,
  [0x0443] = sTheGrandJupiterMiniArt,
  [0x0444] = sTheDespairUranusMiniArt,
  [0x0445] = sTheBlazingMarsMiniArt,
  [0x0446] = sTheSuppressionPlutoMiniArt,
  [0x0447] = sTheSupremacySunMiniArt,
  [0x0448] = sMightyAngelVirchMiniArt,
  [0x0449] = sTinyAngelMiniArt,
  [0x044A] = sZerielMiniArt,
  [0x044B] = sShatielMiniArt,
  [0x044C] = sSeraphimBlasterMiniArt,
  [0x044D] = sIofielMiniArt,
  [0x044E] = sArchlordKristyaMiniArt,
  [0x044F] = sTethysGoddessOfLightMiniArt,
  [0x0450] = sAthenaMiniArt,
  [0x0451] = sValhallaHallOfTheFallenMiniArt,
  [0x0452] = sAngelsTearMiniArt,
  [0x0453] = sDivineSanctuaryMiniArt,
  [0x0454] = sCourtOfJusticeMiniArt,
  [0x0455] = sHecatriceMiniArt,
  [0x0456] = sPrematureBurialMiniArt,
  [0x0457] = sYubelMiniArt,
  [0x0458] = sYubelTerrorIncarnateMiniArt,
  [0x0459] = sYubelTheUltimateNightmareMiniArt,
  [0x045A] = sTheTrickyMiniArt,
  [0x045B] = sTheWickedDreadrootMiniArt,
  [0x045C] = sTheWickedEraserMiniArt,
  [0x045D] = sTheWickedAvatarMiniArt,
  [0x045E] = sTributeDollMiniArt,
  [0x045F] = sTradeInMiniArt,
  [0x0460] = sCyberBarrierDragonMiniArt,
  [0x0461] = sCyberLaserDragonMiniArt,
  [0x0462] = sDarkEndDragonMiniArt,
  [0x0463] = sLightEndDragonMiniArt,
  [0x0464] = sDarkArmedDragonMiniArt,
  [0x0465] = sAHeroEmergesMiniArt,
  [0x0466] = sAHeroLivesMiniArt,
  [0x0467] = sAWingbeatOfGiantDragonMiniArt,
  [0x0468] = sAllureOfDarknessMiniArt,
  [0x0469] = sAmuletDragonMiniArt,
  [0x046A] = sAndroSphinxMiniArt,
  [0x046B] = sAntiSpellFragranceMiniArt,
  [0x046C] = sAppropriateMiniArt,
  [0x046D] = sApprenticeIllusionMagicianMiniArt,
  [0x046E] = 0,
  [0x046F] = sAttackGuidanceArmorMiniArt,
  [0x0470] = sAttackReflectorUnitMiniArt,
  [0x0471] = sBackupSquadMiniArt,
  [0x0472] = sArmageddonKnightMiniArt,
  [0x0473] = sArmedDragonLv3MiniArt,
  [0x0474] = sArmedDragonLv5MiniArt,
  [0x0475] = sArmedDragonLv7MiniArt,
  [0x0476] = sArmedDragonLv10MiniArt,
  [0x0477] = sAttackAndReceiveMiniArt,
  [0x0478] = sBackfireMiniArt,
  [0x0479] = sHamonLordOfStrikingThunderMiniArt,
  [0x047A] = sUriaLordOfSearingFlamesMiniArt,
  [0x047B] = sRavielLordOfPhantasmsMiniArt,
  [0x047C] = sBerserkerSoulMiniArt,
  [0x047D] = sBirdfaceMiniArt,
  [0x047E] = sBubbleBlasterMiniArt,
  [0x047F] = sBurdenOfTheMightyMiniArt,
  [0x0480] = sCallOfTheMummyMiniArt,
  [0x0481] = sCannonballSpearShellfishMiniArt,
  [0x0482] = sCelestialSwordEatosMiniArt,
  [0x0483] = sChaosFormMiniArt,
  [0x0484] = sChickenGameMiniArt,
  [0x0485] = sChimeratechFortressDragonMiniArt,
  [0x0486] = sChimeratechMegafleetDragonMiniArt,
  [0x0487] = sChimeratechRampageDragonMiniArt,
  [0x0488] = sClockTowerPrisonMiniArt,
  [0x0489] = sColdWaveMiniArt,
  [0x048A] = sContinuousDestructionPunchMiniArt,
  [0x048B] = sCyberEltaninMiniArt,
  [0x048C] = sCyberKirinMiniArt,
  [0x048D] = sCyberPhoenixMiniArt,
  [0x048E] = sCyberValleyMiniArt,
  [0x048F] = sCyberneticZoneMiniArt,
  [0x0490] = sDTacticsMiniArt,
  [0x0491] = sDTimeMiniArt,
  [0x0492] = sDamagePolarizerMiniArt,
  [0x0493] = sDBurstMiniArt,
  [0x0494] = sDForceMiniArt,
  [0x0495] = sDarkBladeTheDragonKnightMiniArt,
  [0x0496] = sDarkGrepherMiniArt,
  [0x0497] = sDarkMagicianGirlTheDragonKnightMiniArt,
  [0x0498] = sDarklordNurseReficuleMiniArt,
  [0x0499] = sDarknessNeosphereMiniArt,
  [0x049A] = sDarkCityAtMidnightMiniArt,
  [0x049B] = sDarkMagicianTheDragonKnightMiniArt,
  [0x049C] = sDecoyDragonMiniArt,
  [0x049D] = sDesCounterblowMiniArt,
  [0x049E] = sDespairFromTheDarkMiniArt,
  [0x049F] = sDestinyDrawMiniArt,
  [0x04A0] = sDestinyEndDragoonMiniArt,
  [0x04A1] = sDestinyHeroCaptainTenaciousMiniArt,
  [0x04A2] = sDestinyHeroDasherMiniArt,
  [0x04A3] = sDestinyHeroDefenderMiniArt,
  [0x04A4] = sDestinyHeroDiamondDudeMiniArt,
  [0x04A5] = sDestinyHeroDiskCommanderMiniArt,
  [0x04A6] = sDestinyHeroDogmaMiniArt,
  [0x04A7] = sDestinyHeroDoomLordMiniArt,
  [0x04A8] = sDestinyHeroDoubleDudeMiniArt,
  [0x04A9] = sDestinyHeroDrawhandMiniArt,
  [0x04AA] = sDestinyHeroDreadServantMiniArt,
  [0x04AB] = sDestinyHeroDreadmasterMiniArt,
  [0x04AC] = sDestinyHeroDreamerMiniArt,
  [0x04AD] = sDestinyHeroDynatagMiniArt,
  [0x04AE] = sDestinyHeroFearMongerMiniArt,
  [0x04AF] = sDestinyHeroMaliciousMiniArt,
  [0x04B0] = sDestinyHeroPlasmaMiniArt,
  [0x04B1] = sDifferentDimensionCapsuleMiniArt,
  [0x04B2] = sDimensionFusionMiniArt,
  [0x04B3] = sDivineSerpentGehMiniArt,
  [0x04B4] = sDonZaloogMiniArt,
  [0x04B5] = sDoubleSpellMiniArt,
  [0x04B6] = sDragonSRageMiniArt,
  [0x04B7] = sDoctorDMiniArt,
  [0x04B8] = sDoomVirusDragonMiniArt,
  [0x04B9] = sDoppelgangerMiniArt,
  [0x04BA] = sEmergencyProvisionsMiniArt,
  [0x04BB] = 0,
  [0x04BC] = sFatalAbacusMiniArt,
  [0x04BD] = sFelgrandDragonMiniArt,
  [0x04BE] = sFiresOfDoomsdayMiniArt,
  [0x04BF] = sForcedRequisitionMiniArt,
  [0x04C0] = sDrainTimeMiniArt,
  [0x04C1] = sFieldsSanctuaryMiniArt,
  [0x04C2] = sFusionGateMiniArt,
  [0x04C3] = sGiftCardMiniArt,
  [0x04C4] = sGoddessBowMiniArt,
  [0x04C5] = sGorzTheEmissaryOfDarknessMiniArt,
  [0x04C6] = sGranmargTheRockMonarchMiniArt,
  [0x04C7] = sGreenGadgetMiniArt,
  [0x04C8] = sGroundCollapseMiniArt,
  [0x04C9] = sHeroFlashMiniArt,
  [0x04CA] = sInsectImitationMiniArt,
  [0x04CB] = sInstantFusionMiniArt,
  [0x04CC] = sGuardianEatosMiniArt,
  [0x04CD] = sHeraldOfCreationMiniArt,
  [0x04CE] = sHolactieTheCreatorOfLightMiniArt,
  [0x04CF] = sHorusTheBlackFlameDragonLv8MiniArt,
  [0x04D0] = sHorusTheBlackFlameDragonLv4MiniArt,
  [0x04D1] = sHorusTheBlackFlameDragonLv6MiniArt,
  [0x04D2] = sJowgenTheSpiritualistMiniArt,
  [0x04D3] = sJudgmentDragonMiniArt,
  [0x04D4] = sKingDragunMiniArt,
  [0x04D5] = sKingOfTheSwampMiniArt,
  [0x04D6] = sKurazTheLightMonarchMiniArt,
  [0x04D7] = sKuribanditMiniArt,
  [0x04D8] = sLastTurnMiniArt,
  [0x04D9] = sLegendaryFlameLordMiniArt,
  [0x04DA] = sKingTigerWanghuMiniArt,
  [0x04DB] = sLekungaMiniArt,
  [0x04DC] = sLightAndDarknessDragonMiniArt,
  [0x04DD] = sMaAtMiniArt,
  [0x04DE] = sMagicalDimensionMiniArt,
  [0x04DF] = sMagicalHatsMiniArt,
  [0x04E0] = sMagicalPlantMandragolaMiniArt,
  [0x04E1] = sMagicalScientistMiniArt,
  [0x04E2] = sMagicalStoneExcavationMiniArt,
  [0x04E3] = sMajesticMechGoryuMiniArt,
  [0x04E4] = sManjuOfTheTenThousandHandsMiniArt,
  [0x04E5] = sMarshmallonMiniArt,
  [0x04E6] = sMaskOfDispelMiniArt,
  [0x04E7] = sMaskOfTheAccursedMiniArt,
  [0x04E8] = sMausoleumOfTheEmperorMiniArt,
  [0x04E9] = sMazeraDevilleMiniArt,
  [0x04EA] = sMetamorphosisMiniArt,
  [0x04EB] = sMeteorainMiniArt,
  [0x04EC] = sMirageOfNightmareMiniArt,
  [0x04ED] = sMoltenZombieMiniArt,
  [0x04EE] = sMonsterGateMiniArt,
  [0x04EF] = sMonsterRecoveryMiniArt,
  [0x04F0] = sMoraleBoostMiniArt,
  [0x04F1] = sMucusYolkMiniArt,
  [0x04F2] = sMystikWokMiniArt,
  [0x04F3] = sNecrovalleyMiniArt,
  [0x04F4] = sNeedleWallMiniArt,
  [0x04F5] = sNeosWisemanMiniArt,
  [0x04F6] = sNuminousHealerMiniArt,
  [0x04F7] = sOjamaKingMiniArt,
  [0x04F8] = sOverDestinyMiniArt,
  [0x04F9] = sPainfulChoiceMiniArt,
  [0x04FA] = sPandemoniumMiniArt,
  [0x04FB] = sParallelWorldFusionMiniArt,
  [0x04FC] = sPhotonGeneratorUnitMiniArt,
  [0x04FD] = sPoisonOfTheOldManMiniArt,
  [0x04FE] = sProtectorOfTheSanctuaryMiniArt,
  [0x04FF] = sQuintetMagicianMiniArt,
  [0x0500] = sRaigekiBreakMiniArt,
  [0x0501] = sProphecyMiniArt,
  [0x0502] = sReaperScytheDreadscytheMiniArt,
  [0x0503] = sRedEyesDarknessMetalDragonMiniArt,
  [0x0504] = sRedEyesTransmigrationMiniArt,
  [0x0505] = sRedGadgetMiniArt,
  [0x0506] = sRelaySoulMiniArt,
  [0x0507] = sReverseOfReverseMiniArt,
  [0x0508] = sRocketHermosCannonMiniArt,
  [0x0509] = sRopeOfLifeMiniArt,
  [0x050A] = sRoyalMagicalLibraryMiniArt,
  [0x050B] = sScapegoatMiniArt,
  [0x050C] = sSecondCoinTossMiniArt,
  [0x050D] = sSecretVillageOfTheSpellcastersMiniArt,
  [0x050E] = sShareThePainMiniArt,
  [0x050F] = sSixthSenseMiniArt,
  [0x0510] = sSkilledDarkMagicianMiniArt,
  [0x0511] = sSkilledWhiteMagicianMiniArt,
  [0x0512] = sSolemnJudgmentMiniArt,
  [0x0513] = sSparkBlasterMiniArt,
  [0x0514] = sSkyscraper2HeroCityMiniArt,
  [0x0515] = sSpellAbsorptionMiniArt,
  [0x0516] = sSphinxTeleiaMiniArt,
  [0x0517] = sStatueOfTheWickedMiniArt,
  [0x0518] = sStaunchDefenderMiniArt,
  [0x0519] = sStrayLambsMiniArt,
  [0x051A] = sStrongholdTheMovingFortressMiniArt,
  [0x051B] = sSummonerMonkMiniArt,
  [0x051C] = sSummonerOfIllusionsMiniArt,
  [0x051D] = sSuperPolymerizationMiniArt,
  [0x051E] = sTerraformingMiniArt,
  [0x051F] = sTheAForcesMiniArt,
  [0x0520] = sTheAgentOfJudgmentSaturnMiniArt,
  [0x0521] = sTheAgentOfWisdomMercuryMiniArt,
  [0x0522] = sTheClawOfHermosMiniArt,
  [0x0523] = sTheCreatorMiniArt,
  [0x0524] = sTheCreatorIncarnateMiniArt,
  [0x0525] = sTheEyeOfTimaeusMiniArt,
  [0x0526] = sTheFangOfCritiasMiniArt,
  [0x0527] = sTheLawOfTheNormalMiniArt,
  [0x0528] = sTheLegendaryExodiaIncarnateMiniArt,
  [0x0529] = sTheShallowGraveMiniArt,
  [0x052A] = sTheinenTheGreatSphinxMiniArt,
  [0x052B] = sThestalosTheFirestormMonarchMiniArt,
  [0x052C] = sTornadoWallMiniArt,
  [0x052D] = sToonWorldMiniArt,
  [0x052E] = sTornadoBirdMiniArt,
  [0x052F] = sTrapDustshootMiniArt,
  [0x0530] = sUltimateConductorTyrannoMiniArt,
  [0x0531] = sUltimateObedientFiendMiniArt,
  [0x0532] = sVisionHeroAdorationMiniArt,
  [0x0533] = sVisionHeroTrinityMiniArt,
  [0x0534] = sVisionHeroVyonMiniArt,
  [0x0535] = sWataponMiniArt,
  [0x0536] = sWhiteDragonRitualMiniArt,
  [0x0537] = sWildNaturesReleaseMiniArt,
  [0x0538] = sWoughtweilerMiniArt,
  [0x0539] = sYellowGadgetMiniArt,
  [0x053A] = sAlluringMirrorSplitMiniArt,
  [0x053B] = sAmbushFangsMiniArt,
  [0x053C] = sArcaniteMagicianMiniArt,
  [0x053D] = sArmoryArmMiniArt,
  [0x053E] = sAromaGardenMiniArt,
  [0x053F] = sAromaGardeningMiniArt,
  [0x0540] = sAromaJarMiniArt,
  [0x0541] = sAromageBergamotMiniArt,
  [0x0542] = sAromageCanangaMiniArt,
  [0x0543] = sAromageJasmineMiniArt,
  [0x0544] = sAromageMarjoramMiniArt,
  [0x0545] = sAromageRosemaryMiniArt,
  [0x0546] = sAttackPheromonesMiniArt,
  [0x0547] = sAzureEyesSilverDragonMiniArt,
  [0x0548] = sBlackRoseDragonMiniArt,
  [0x0549] = sBlessedWindsMiniArt,
  [0x054A] = sBondBetweenTeacherAndStudentMiniArt,
  [0x054B] = sBrionacDragonOfTheIceBarrierMiniArt,
  [0x054C] = sChainMaterialMiniArt,
  [0x054D] = sColossalFighterMiniArt,
  [0x054E] = sCupOfAceMiniArt,
  [0x054F] = sDamageReptileMiniArt,
  [0x0550] = sDarkCallingMiniArt,
  [0x0551] = sDarkContactMiniArt,
  [0x0552] = sDarkFusionMiniArt,
  [0x0553] = sDarkMagicAttackMiniArt,
  [0x0554] = sDarkMagicInheritanceMiniArt,
  [0x0555] = sDarkMagicVeilMiniArt,
  [0x0556] = sDarkMagicalCircleMiniArt,
  [0x0557] = sDarkMagicianGirlTheMagicianSApprenticeMiniArt,
  [0x0558] = sDarkRenewalMiniArt,
  [0x0559] = sDarkStrikeFighterMiniArt,
  [0x055A] = sDriedWindsMiniArt,
  [0x055B] = sDragonRavineMiniArt,
  [0x055C] = sDragonShrineMiniArt,
  [0x055D] = sDeepEyesWhiteDragonMiniArt,
  [0x055E] = sDragonSpiritOfWhiteMiniArt,
  [0x055F] = sEbonIllusionMagicianMiniArt,
  [0x0560] = sElShaddollAnoyatyllisMiniArt,
  [0x0561] = sElShaddollConstructMiniArt,
  [0x0562] = sElShaddollFusionMiniArt,
  [0x0563] = sElShaddollGrystaMiniArt,
  [0x0564] = sElShaddollShekhinagaMiniArt,
  [0x0565] = sElShaddollWendigoMiniArt,
  [0x0566] = sElShaddollWindaMiniArt,
  [0x0567] = sEternalSoulMiniArt,
  [0x0568] = sEvilDragonAnantaMiniArt,
  [0x0569] = sEvilHeroDarkGaiaMiniArt,
  [0x056A] = sEvilHeroInfernalGainerMiniArt,
  [0x056B] = sEvilHeroInfernalProdigyMiniArt,
  [0x056C] = sEvilHeroInfernalSniperMiniArt,
  [0x056D] = sEvilHeroInfernoWingMiniArt,
  [0x056E] = sEvilHeroLightningGolemMiniArt,
  [0x056F] = sEvilHeroMaliciousEdgeMiniArt,
  [0x0570] = sEvilHeroMaliciousFiendMiniArt,
  [0x0571] = sEvilHeroWildCycloneMiniArt,
  [0x0572] = sGoyoGuardianMiniArt,
  [0x0573] = sGrinderGolemMiniArt,
  [0x0574] = sHarpieChannelerMiniArt,
  [0x0575] = sHarpieDancerMiniArt,
  [0x0576] = sHarpieHarpistMiniArt,
  [0x0577] = sHarpieQueenMiniArt,
  [0x0578] = sHarpiesHuntingGroundMiniArt,
  [0x0579] = sHarpiesPetPhantasmalDragonMiniArt,
  [0x057A] = sHeraldOfPerfectionMiniArt,
  [0x057B] = sHeraldOfUltimatenessMiniArt,
  [0x057C] = sHeroKidMiniArt,
  [0x057D] = sHumidWindsMiniArt,
  [0x057E] = sHystericPartyMiniArt,
  [0x057F] = sHystericSignMiniArt,
  [0x0580] = sIpiriaMiniArt,
  [0x0581] = sJunkWarriorMiniArt,
  [0x0582] = sLightSerpentMiniArt,
  [0x0583] = sLightningWarriorMiniArt,
  [0x0584] = sLonefireBlossomMiniArt,
  [0x0585] = sMagicianNavigationMiniArt,
  [0x0586] = sMagicianOfDarkIllusionMiniArt,
  [0x0587] = sMagiciansRobeMiniArt,
  [0x0588] = sMagiciansRodMiniArt,
  [0x0589] = sMoltingEscapeMiniArt,
  [0x058A] = sMysticMineMiniArt,
  [0x058B] = sNepheShaddollFusionMiniArt,
  [0x058C] = sNeutronBlastMiniArt,
  [0x058D] = sOfferingToTheSnakeDeityMiniArt,
  [0x058E] = sOshaleonMiniArt,
  [0x058F] = sPowerToolDragonMiniArt,
  [0x0590] = sRedDragonArchfiendMiniArt,
  [0x0591] = sRedRebootMiniArt,
  [0x0592] = sReptilanneRageMiniArt,
  [0x0593] = sReptilianneGardnaMiniArt,
  [0x0594] = sReptilianneGorgonMiniArt,
  [0x0595] = sReptilianneHydraMiniArt,
  [0x0596] = sReptilianneMedusaMiniArt,
  [0x0597] = sReptilianneNagaMiniArt,
  [0x0598] = sReptiliannePoisonMiniArt,
  [0x0599] = sReptilianneScyllaMiniArt,
  [0x059A] = sReptilianneServantMiniArt,
  [0x059B] = sReptilianneSpawnMiniArt,
  [0x059C] = sReptilianneVaskiiMiniArt,
  [0x059D] = sReptilianneViperMiniArt,
  [0x059E] = sReturnOfTheDragonLordsMiniArt,
  [0x059F] = sShaddollBeastMiniArt,
  [0x05A0] = sShaddollCoreMiniArt,
  [0x05A1] = sShaddollDragonMiniArt,
  [0x05A2] = sShaddollFalcoMiniArt,
  [0x05A3] = sShaddollFusionMiniArt,
  [0x05A4] = sShaddollHedgehogMiniArt,
  [0x05A5] = sShaddollHoundMiniArt,
  [0x05A6] = sShaddollSchismMiniArt,
  [0x05A7] = sShaddollSquamataMiniArt,
  [0x05A8] = sSilversCryMiniArt,
  [0x05A9] = sSnakeRainMiniArt,
  [0x05AA] = sSnakeWhistleMiniArt,
  [0x05AB] = sStardustDragonMiniArt,
  [0x05AC] = sSupremeKingsCastleMiniArt,
  [0x05AD] = sThatGrassLooksGreenerMiniArt,
  [0x05AE] = sTheDarkMagiciansMiniArt,
  [0x05AF] = sTheMelodyOfAwakeningDragonMiniArt,
  [0x05B0] = sTheWhiteStoneOfAncientsMiniArt,
  [0x05B1] = sTheWhiteStoneOfLegendMiniArt,
  [0x05B2] = sTohushaddollGrystaMiniArt,
  [0x05B3] = sTriangleEcstasySparkMiniArt,
  [0x05B4] = sVennominagaTheDeityOfPoisonousSnakesMiniArt,
  [0x05B5] = sVennominonTheKingOfPoisonousSnakesMiniArt,
  [0x05B6] = sVenomBoaMiniArt,
  [0x05B7] = sVenomBurnMiniArt,
  [0x05B8] = sVenomCobraMiniArt,
  [0x05B9] = sVenomSerpentMiniArt,
  [0x05BA] = sVenomShotMiniArt,
  [0x05BB] = sVenomSnakeMiniArt,
  [0x05BC] = sVenomSwampMiniArt,
  [0x05BD] = sVipersRebirthMiniArt,
  [0x05BE] = sYamorimoriMiniArt,
  [0x05BF] = sYowieMiniArt,
  [0x05C0] = sAceOfSwordMiniArt,
  [0x05C1] = sAceOfWandMiniArt,
  [0x05C2] = sArcanaCallMiniArt,
  [0x05C3] = sArcanaForce0TheFoolMiniArt,
  [0x05C4] = sArcanaForceExTheDarkRulerMiniArt,
  [0x05C5] = sArcanaForceExTheLightRulerMiniArt,
  [0x05C6] = sArcanaForceITheMagicianMiniArt,
  [0x05C7] = sArcanaForceIiiTheEmpressMiniArt,
  [0x05C8] = sArcanaForceIvTheEmperorMiniArt,
  [0x05C9] = sArcanaForceViTheLoversMiniArt,
  [0x05CA] = sArcanaForceViiTheChariotMiniArt,
  [0x05CB] = sArcanaForceXivTemperanceMiniArt,
  [0x05CC] = sArcanaForceXviiiTheMoonMiniArt,
  [0x05CD] = sArcanaForceXxiTheWorldMiniArt,
  [0x05CE] = sAurkusLightswornDruidMiniArt,
  [0x05CF] = sCelestiaLightswornAngelMiniArt,
  [0x05D0] = sChargeOfTheLightBrigadeMiniArt,
  [0x05D1] = sChrysalisChickyMiniArt,
  [0x05D2] = sChrysalisDolphinMiniArt,
  [0x05D3] = sChrysalisMoleMiniArt,
  [0x05D4] = sChrysalisPantailMiniArt,
  [0x05D5] = sChrysalisPinnyMiniArt,
  [0x05D6] = sCocoonPartyMiniArt,
  [0x05D7] = sCocoonRebirthMiniArt,
  [0x05D8] = sColosseumCageOfTheGladiatorBeastsMiniArt,
  [0x05D9] = sContactMiniArt,
  [0x05DA] = sConvertContactMiniArt,
  [0x05DB] = sCrossKeeperMiniArt,
  [0x05DC] = sEhrenLightswornMonkMiniArt,
  [0x05DD] = sElementalHeroAirNeosMiniArt,
  [0x05DE] = sElementalHeroAquaNeosMiniArt,
  [0x05DF] = sElementalHeroChaosNeosMiniArt,
  [0x05E0] = sElementalHeroDarkNeosMiniArt,
  [0x05E1] = sElementalHeroFlareNeosMiniArt,
  [0x05E2] = sElementalHeroGlowNeosMiniArt,
  [0x05E3] = sElementalHeroGrandNeosMiniArt,
  [0x05E4] = sElementalHeroMagmaNeosMiniArt,
  [0x05E5] = sElementalHeroNebulaNeosMiniArt,
  [0x05E6] = sElementalHeroStormNeosMiniArt,
  [0x05E7] = sFelisLightswornArcherMiniArt,
  [0x05E8] = sGaronithLightswornDragonMiniArt,
  [0x05E9] = sGarothLightswornWarriorMiniArt,
  [0x05EA] = sGladiatorBeastAlexanderMiniArt,
  [0x05EB] = sGladiatorBeastAndabataMiniArt,
  [0x05EC] = sGladiatorBeastAndalMiniArt,
  [0x05ED] = sGladiatorBeastAttorixMiniArt,
  [0x05EE] = sGladiatorBeastAugustusMiniArt,
  [0x05EF] = sGladiatorBeastBattleHalberdMiniArt,
  [0x05F0] = sGladiatorBeastBestiariMiniArt,
  [0x05F1] = sGladiatorBeastDariusMiniArt,
  [0x05F2] = sGladiatorBeastDimacariMiniArt,
  [0x05F3] = sGladiatorBeastEquesteMiniArt,
  [0x05F4] = sGladiatorBeastEssedariiMiniArt,
  [0x05F5] = sGladiatorBeastGaiodiazMiniArt,
  [0x05F6] = sGladiatorBeastGyzarusMiniArt,
  [0x05F7] = sGladiatorBeastHeraklinosMiniArt,
  [0x05F8] = sGladiatorBeastHoplomusMiniArt,
  [0x05F9] = sGladiatorBeastLaquariMiniArt,
  [0x05FA] = sGladiatorBeastMurmilloMiniArt,
  [0x05FB] = sGladiatorBeastNerokiusMiniArt,
  [0x05FC] = sGladiatorBeastNoxiousMiniArt,
  [0x05FD] = sGladiatorBeastOctaviusMiniArt,
  [0x05FE] = sGladiatorBeastRetiariMiniArt,
  [0x05FF] = sGladiatorBeastSagittariiMiniArt,
  [0x0600] = sGladiatorBeastSamniteMiniArt,
  [0x0601] = sGladiatorBeastSecutorMiniArt,
  [0x0602] = sGladiatorBeastSpartacusMiniArt,
  [0x0603] = sGladiatorBeastToraxMiniArt,
  [0x0604] = sGladiatorBeastTygeriusMiniArt,
  [0x0605] = sGladiatorBeastWarChariotMiniArt,
  [0x0606] = sGladiatorBeastsBattleArchfiendShieldMiniArt,
  [0x0607] = sGladiatorBeastsBattleGladiusMiniArt,
  [0x0608] = sGladiatorBeastsBattleManicaMiniArt,
  [0x0609] = sGloriousIllusionMiniArt,
  [0x060A] = sInstantNeoSpaceMiniArt,
  [0x060B] = sJainLightswornPaladinMiniArt,
  [0x060C] = sJenisLightswornMenderMiniArt,
  [0x060D] = sKnightOfPentaclesMiniArt,
  [0x060E] = sLightBarrierMiniArt,
  [0x060F] = sLightForceMiniArt,
  [0x0610] = sLightOfDestructionMiniArt,
  [0x0611] = sLightSpiralMiniArt,
  [0x0612] = sLightswornBarrierMiniArt,
  [0x0613] = sLightswornSabreMiniArt,
  [0x0614] = sLightswornSanctuaryMiniArt,
  [0x0615] = sLuminaLightswornSummonerMiniArt,
  [0x0616] = sLylaLightswornSorceressMiniArt,
  [0x0617] = sMichaelTheArchLightswornMiniArt,
  [0x0618] = sMinervaLightswornMaidenMiniArt,
  [0x0619] = sMinervaTheExhaltedLightswornMiniArt,
  [0x061A] = sMiracleContactMiniArt,
  [0x061B] = sMoonTokenMiniArt,
  [0x061C] = sNeoSpaceMiniArt,
  [0x061D] = sNeoSpaceConnectorMiniArt,
  [0x061E] = sNeoSpacianAirHummingbirdMiniArt,
  [0x061F] = sNeoSpacianAquaDolphinMiniArt,
  [0x0620] = sNeoSpacianDarkPantherMiniArt,
  [0x0621] = sNeoSpacianFlareScarabMiniArt,
  [0x0622] = sNeoSpacianGlowMossMiniArt,
  [0x0623] = sNeoSpacianGrandMoleMiniArt,
  [0x0624] = sNexMiniArt,
  [0x0625] = sNextMiniArt,
  [0x0626] = sPentacleOfAceMiniArt,
  [0x0627] = sRaidenHandOfTheLightswornMiniArt,
  [0x0628] = sRealmOfLightMiniArt,
  [0x0629] = sRescueCatMiniArt,
  [0x062A] = sRescueRabbitMiniArt,
  [0x062B] = sReversalOfFateMiniArt,
  [0x062C] = sRinyanLightswornRogueMiniArt,
  [0x062D] = sRykoLightswornHunterMiniArt,
  [0x062E] = sShireLightswornSpiritMiniArt,
  [0x062F] = sSolarRechargeMiniArt,
  [0x0630] = sSuitOfSwordXMiniArt,
  [0x0631] = sThumbsDownMiniArt,
  [0x0632] = sTourOfDoomMiniArt,
  [0x0633] = sTrojanGladiatorBeastMiniArt,
  [0x0634] = sTwlightTwinDragonsMiniArt,
  [0x0635] = sVanquishingLightMiniArt,
  [0x0636] = sWulfLightswornBeastMiniArt,
  [0x0637] = sAllOutAttacksMiniArt,
  [0x0638] = sAncientFairyDragonMiniArt,
  [0x0639] = sAncientGearMiniArt,
  [0x063A] = sAncientGearBeastMiniArt,
  [0x063B] = sAncientGearCannonMiniArt,
  [0x063C] = sAncientGearCastleMiniArt,
  [0x063D] = sAncientGearDrillMiniArt,
  [0x063E] = sAncientGearEngineerMiniArt,
  [0x063F] = sAncientGearExplosiveMiniArt,
  [0x0640] = sAncientGearFactoryMiniArt,
  [0x0641] = sAncientGearFistMiniArt,
  [0x0642] = sAncientGearFrameMiniArt,
  [0x0643] = sAncientGearFusionMiniArt,
  [0x0644] = sAncientGearGadjiltronChimeraMiniArt,
  [0x0645] = sAncientGearGadjiltronDragonMiniArt,
  [0x0646] = sAncientGearGolemMiniArt,
  [0x0647] = sAncientGearGolemUltimatePoundMiniArt,
  [0x0648] = sAncientGearKnightMiniArt,
  [0x0649] = sAncientGearSoldierMiniArt,
  [0x064A] = sAncientGearStatueMiniArt,
  [0x064B] = sAncientGearTankMiniArt,
  [0x064C] = sAncientGearWorkshopMiniArt,
  [0x064D] = sAncientLeafMiniArt,
  [0x064E] = sAncientSacredWyvernMiniArt,
  [0x064F] = sArcanaKnightJokerMiniArt,
  [0x0650] = sArcaneBarrierMiniArt,
  [0x0651] = sArmityleTheChaosPhantasmMiniArt,
  [0x0652] = sBabycerasaurusMiniArt,
  [0x0653] = sBarrierStatueOfTheStormwindsMiniArt,
  [0x0654] = sBattleManiaMiniArt,
  [0x0655] = sBigEvolutionPillMiniArt,
  [0x0656] = sBlackWingedDragonMiniArt,
  [0x0657] = sBeastMachineKingBarbarosUrMiniArt,
  [0x0658] = sChainStrikeMiniArt,
  [0x0659] = sChainSummoningMiniArt,
  [0x065A] = sChaosAncientGearGiantMiniArt,
  [0x065B] = sCoralDragonMiniArt,
  [0x065C] = sCrimsonBladerMiniArt,
  [0x065D] = sCrossDimensonalDuelMiniArt,
  [0x065E] = sCyberDragonInfinityMiniArt,
  [0x065F] = sDarkHorusMiniArt,
  [0x0660] = sDarkblazeDragonMiniArt,
  [0x0661] = sBootUpSoldierDreadDynamoMiniArt,
  [0x0662] = sCastelTheSkyBlasterMusketeerMiniArt,
  [0x0663] = sDamageEqualsReptileMiniArt,
  [0x0664] = sDarkMagicianCircleMiniArt,
  [0x0665] = sDeSynchroMiniArt,
  [0x0666] = sDemiseKingOfArmageddonMiniArt,
  [0x0667] = sDoubleToolCAndDMiniArt,
  [0x0668] = sEndOfTheWorldMiniArt,
  [0x0669] = sEvolzarDolkkaMiniArt,
  [0x066A] = sExchangeOfTheSpiritMiniArt,
  [0x066B] = sFactoryOfOneHundredMachinesMiniArt,
  [0x066C] = sFieldBarrierMiniArt,
  [0x066D] = sFlameRulerMiniArt,
  [0x066E] = sFormulaSynchronMiniArt,
  [0x066F] = sFossilExcavationMiniArt,
  [0x0670] = sGadgetBoxMiniArt,
  [0x0671] = sGeartownMiniArt,
  [0x0672] = sGladiatorProvingGroundMiniArt,
  [0x0673] = sGrandConvergenceMiniArt,
  [0x0674] = sGreatPoseidonBeetleMiniArt,
  [0x0675] = sGreenBaboonDefenderOfTheForestMiniArt,
  [0x0676] = sGungnirDragonOfTheIceBarrierMiniArt,
  [0x0677] = sHeraldOfTheArcLightMiniArt,
  [0x0678] = sHeraldOfUlimatenessMiniArt,
  [0x0679] = sHonestMiniArt,
  [0x067A] = sDragonsMirrorMiniArt,
  [0x067B] = sHuntingInstinctMiniArt,
  [0x067C] = sIcarusAttackMiniArt,
  [0x067D] = sJunkSynchronMiniArt,
  [0x067E] = sLevelTuningMiniArt,
  [0x067F] = sLeviairTheSeaDragonMiniArt,
  [0x0680] = sLifeStreamDragonMiniArt,
  [0x0681] = sMacroCosmosMiniArt,
  [0x0682] = sMagicalArmShieldMiniArt,
  [0x0683] = sMagicalMarionetteMiniArt,
  [0x0684] = sMagiciansCircleMiniArt,
  [0x0685] = sMagnaDragoMiniArt,
  [0x0686] = sMirageDragonMiniArt,
  [0x0687] = sMontageDragonMiniArt,
  [0x0688] = sMorphtronicAcceleratorMiniArt,
  [0x0689] = sMorphtronicBindMiniArt,
  [0x068A] = sMorphtronicBoardenMiniArt,
  [0x068B] = sMorphtronicBoomboxenMiniArt,
  [0x068C] = sMorphtronicCameranMiniArt,
  [0x068D] = sMorphtronicCelfonMiniArt,
  [0x068E] = sMorphtronicClockenMiniArt,
  [0x068F] = sMorphtronicConverterMiniArt,
  [0x0690] = sMorphtronicCordMiniArt,
  [0x0691] = sMorphtronicDatatronMiniArt,
  [0x0692] = sMorphtronicEarfonMiniArt,
  [0x0693] = sMorphtronicEngineMiniArt,
  [0x0694] = sMorphtronicForcefieldMiniArt,
  [0x0695] = sMorphtronicImpactReturnMiniArt,
  [0x0696] = sMorphtronicLantronMiniArt,
  [0x0697] = sMorphtronicMagnenMiniArt,
  [0x0698] = sMorphtronicMagnenBarMiniArt,
  [0x0699] = sMorphtronicMapMiniArt,
  [0x069A] = sMorphtronicMonitronMiniArt,
  [0x069B] = sMorphtronicRadionMiniArt,
  [0x069C] = sMorphtronicRemotenMiniArt,
  [0x069D] = sMorphtronicRepairUnitMiniArt,
  [0x069E] = sMorphtronicRustyEngineMiniArt,
  [0x069F] = sMorphtronicScannenMiniArt,
  [0x06A0] = sMorphtronicScopenMiniArt,
  [0x06A1] = sMorphtronicSlingenMiniArt,
  [0x06A2] = sMorphtronicMixupMiniArt,
  [0x06A3] = sMorphtronicSmartfonMiniArt,
  [0x06A4] = sMorphtronicStaplenMiniArt,
  [0x06A5] = sMorphtronicTelefonMiniArt,
  [0x06A6] = sMorphtronicVacuumenMiniArt,
  [0x06A7] = sMorphtronicVideonMiniArt,
  [0x06A8] = sNaturiaBeastMiniArt,
  [0x06A9] = sNitroWarriorMiniArt,
  [0x06AA] = sPowerFilterMiniArt,
  [0x06AB] = sPseudoSpaceMiniArt,
  [0x06AC] = sRainbowDarkDragonMiniArt,
  [0x06AD] = sRoadWarriorMiniArt,
  [0x06AE] = sScrapIronScarecrowMiniArt,
  [0x06AF] = sSilentMagicianLv4MiniArt,
  [0x06B0] = sSilentMagicianLv8MiniArt,
  [0x06B1] = sSpellChronicleMiniArt,
  [0x06B2] = sSpellGearMiniArt,
  [0x06B3] = sOverflowingTreasureMiniArt,
  [0x06B4] = sSpellStrikerMiniArt,
  [0x06B5] = sTGHyperLibrarianMiniArt,
  [0x06B6] = sTatsunokoMiniArt,
  [0x06B7] = sTrishulaDragonOfTheIceBarrierMiniArt,
  [0x06B8] = sTuningwareMiniArt,
  [0x06B9] = sTurboBoosterMiniArt,
  [0x06BA] = sTurboCannonMiniArt,
  [0x06BB] = sTurboRocketMiniArt,
  [0x06BC] = sTurboSynchronMiniArt,
  [0x06BD] = sTyrannoInfinityMiniArt,
  [0x06BE] = sUltimateAncientGearGolemMiniArt,
  [0x06BF] = sUltimateTyrannoMiniArt,
  [0x06C0] = sUnstableEvolutionMiniArt,
  [0x06C1] = sUrgentTuningMiniArt,
  [0x06C2] = sWarriorOfAtlantisMiniArt,
  [0x06C3] = sWaterhazardMiniArt,
  [0x06C4] = sWeaponChangeMiniArt,
  [0x06C5] = sWetlandsMiniArt,
  [0x06C6] = sXSaberAirbellumMiniArt,
  [0x06C7] = sACatOfIllOmenMiniArt,
  [0x06C8] = sAmazonessBabyTigerMiniArt,
  [0x06C9] = sAmazonessPetLigerMiniArt,
  [0x06CA] = sAmazonessSageMiniArt,
  [0x06CB] = sAmazonessScoutsMiniArt,
  [0x06CC] = sAmazonessFightingSpiritMiniArt,
  [0x06CD] = sAmazonessSpellcasterMiniArt,
  [0x06CE] = sAnteMiniArt,
  [0x06CF] = sAquaJetMiniArt,
  [0x06D0] = sAmazonessTraineeMiniArt,
  [0x06D1] = sAnOwlOfLuckMiniArt,
  [0x06D2] = sAtlanteanAttackSquadMiniArt,
  [0x06D3] = sAtlanteanDragoonsMiniArt,
  [0x06D4] = sAtlanteanHeavyInfantryMiniArt,
  [0x06D5] = sAtlanteanMarksmanMiniArt,
  [0x06D6] = sBeastKingBarbarosMiniArt,
  [0x06D7] = sChainsawInsectMiniArt,
  [0x06D8] = sCharmOfShabtiMiniArt,
  [0x06D9] = sBazooTheSoulEaterMiniArt,
  [0x06DA] = sAshBlossomAndJoyousSpringMiniArt,
  [0x06DB] = sDoubleCycloneMiniArt,
  [0x06DC] = sForbiddenChaliceMiniArt,
  [0x06DD] = sForbiddenDressMiniArt,
  [0x06DE] = sForbiddenLanceMiniArt,
  [0x06DF] = sDramaticRescueMiniArt,
  [0x06E0] = sForgottenTempleOfTheDeepMiniArt,
  [0x06E1] = sClearViceDragonMiniArt,
  [0x06E2] = sCyberneticMagicianMiniArt,
  [0x06E3] = sDarklordDesireMiniArt,
  [0x06E4] = sDeepSeaDivaMiniArt,
  [0x06E5] = sDivinerOfTheHeraldMiniArt,
  [0x06E6] = sElderEntityNordenMiniArt,
  [0x06E7] = sEnragedBattleOxMiniArt,
  [0x06E8] = sFogKingMiniArt,
  [0x06E9] = sGagagigoTheRisenMiniArt,
  [0x06EA] = sGoldenHomunculusMiniArt,
  [0x06EB] = sFusilierDragonTheDualModeBeastMiniArt,
  [0x06EC] = sGamecialTheSeaTurtleKaijuMiniArt,
  [0x06ED] = sGravekeepersCannonholderMiniArt,
  [0x06EE] = sGravekeepersChiefMiniArt,
  [0x06EF] = sGravekeepersCommandantMiniArt,
  [0x06F0] = sGravekeepersCurseMiniArt,
  [0x06F1] = sGravekeepersDescendantMiniArt,
  [0x06F2] = sGravekeepersGuardMiniArt,
  [0x06F3] = sGravekeepersInscriptionMiniArt,
  [0x06F4] = sGravekeepersPriestessMiniArt,
  [0x06F5] = sGravekeepersRecruiterMiniArt,
  [0x06F6] = sGravekeepersShamanMiniArt,
  [0x06F7] = sGravekeepersSpearSoldierMiniArt,
  [0x06F8] = sGravekeepersSpyMiniArt,
  [0x06F9] = sGravekeepersSteleMiniArt,
  [0x06FA] = sGravekeepersTrapMiniArt,
  [0x06FB] = sGravekeepersVassalMiniArt,
  [0x06FC] = sHalfCounterMiniArt,
  [0x06FD] = sInfectedMailMiniArt,
  [0x06FE] = sInfernoFireBlastMiniArt,
  [0x06FF] = sInfernoTempestMiniArt,
  [0x0700] = sLemuriaTheForgottenCityMiniArt,
  [0x0701] = sHeliosDuoMegistusMiniArt,
  [0x0702] = sHeliosThePrimordialSunMiniArt,
  [0x0703] = sHeliosTriceMegistusMiniArt,
  [0x0704] = sLadyOfDMiniArt,
  [0x0705] = sLevelEaterMiniArt,
  [0x0706] = sLightrayDaedalusMiniArt,
  [0x0707] = sLightrayGearfriedMiniArt,
  [0x0708] = sGravekeepersVisionaryMiniArt,
  [0x0709] = sGravekeepersWatcherMiniArt,
  [0x070A] = sMasterHyperionMiniArt,
  [0x070B] = sMezukiMiniArt,
  [0x070C] = sNecrofaceMiniArt,
  [0x070D] = sMorayOfGreedMiniArt,
  [0x070E] = sOilMiniArt,
  [0x070F] = sOneDayOfPeaceMiniArt,
  [0x0710] = sPotOfAvariceMiniArt,
  [0x0711] = sReasoningMiniArt,
  [0x0712] = sNumber39UtopiaMiniArt,
  [0x0713] = sOceanDragonLordNeoDaedalusMiniArt,
  [0x0714] = sPoseidraTheAtlanteanDragonMiniArt,
  [0x0715] = sMaxxCMiniArt,
  [0x0716] = sObliterateBlazeMiniArt,
  [0x0717] = sQueensPawnMiniArt,
  [0x0718] = sRiteOfSpiritMiniArt,
  [0x0719] = sSoulLevyMiniArt,
  [0x071A] = sRoyalTributeMiniArt,
  [0x071B] = sSalvageMiniArt,
  [0x071C] = sShardOfGreedMiniArt,
  [0x071D] = sSurfaceMiniArt,
  [0x071E] = sSilentSwordsmanLv3MiniArt,
  [0x071F] = sSilentSwordsmanLv5MiniArt,
  [0x0720] = sSilentSwordsmanLv7MiniArt,
  [0x0721] = sSoulAbsorbingBoneTowerMiniArt,
  [0x0722] = sSpinedGillmanMiniArt,
  [0x0723] = sSubstitoadMiniArt,
  [0x0724] = sTheAgentOfDestructionVenusMiniArt,
  [0x0725] = sTheAgentOfEntropyUranusMiniArt,
  [0x0726] = sTheAgentOfMiraclesJupiterMiniArt,
  [0x0727] = sTheSacredWatersInTheSkyMiniArt,
  [0x0728] = sTwisterMiniArt,
  [0x0729] = sTheCalculatorMiniArt,
  [0x072A] = sThunderEndDragonMiniArt,
  [0x072B] = sToadallyAwesomeMiniArt,
  [0x072C] = sTreebornFrogMiniArt,
  [0x072D] = sTroopDragonMiniArt,
  [0x072E] = sTualatinMiniArt,
  [0x072F] = sVictoriaMiniArt,
  [0x0730] = sWarmWormMiniArt,
  [0x0731] = sWhiteHornedDragonMiniArt,
  [0x0732] = sZeradiasHeraldOfHeavenMiniArt,
  [0x0733] = sTheAgentOfMysteruEarthMiniArt,
};
