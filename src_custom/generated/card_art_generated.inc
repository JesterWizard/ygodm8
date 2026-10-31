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

static const unsigned char sCardOfSanctityBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/card_of_sanctity.huff");
static const unsigned short sCardOfSanctityBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/card_of_sanctity.gbapal");
static const unsigned char sCardOfSanctityMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/card_of_sanctity.lz");

static const unsigned char sShieldAndSwordBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/shield_and_sword.huff");
static const unsigned short sShieldAndSwordBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/shield_and_sword.gbapal");
static const unsigned char sShieldAndSwordMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/shield_and_sword.lz");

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

static const unsigned char sAndroSphinxBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/andro_sphinx.huff");
static const unsigned short sAndroSphinxBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/andro_sphinx.gbapal");
static const unsigned char sAndroSphinxMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/andro_sphinx.lz");

static const unsigned char sAntiSpellFragranceBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/anti_spell_fragrance.huff");
static const unsigned short sAntiSpellFragranceBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/anti_spell_fragrance.gbapal");
static const unsigned char sAntiSpellFragranceMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/anti_spell_fragrance.lz");

static const unsigned char sAppropriateBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/appropriate.huff");
static const unsigned short sAppropriateBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/appropriate.gbapal");
static const unsigned char sAppropriateMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/appropriate.lz");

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

static const unsigned char sChickenGameBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chicken_game.huff");
static const unsigned short sChickenGameBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chicken_game.gbapal");
static const unsigned char sChickenGameMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chicken_game.lz");

static const unsigned char sChimeratechFortressDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/chimeratech_fortress_dragon.huff");
static const unsigned short sChimeratechFortressDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/chimeratech_fortress_dragon.gbapal");
static const unsigned char sChimeratechFortressDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/chimeratech_fortress_dragon.lz");

static const unsigned char sClockTowerPrisonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/clock_tower_prison.huff");
static const unsigned short sClockTowerPrisonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/clock_tower_prison.gbapal");
static const unsigned char sClockTowerPrisonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/clock_tower_prison.lz");

static const unsigned char sColdWaveBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cold_wave.huff");
static const unsigned short sColdWaveBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cold_wave.gbapal");
static const unsigned char sColdWaveMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cold_wave.lz");

static const unsigned char sContinuousDestructionPunchBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/continuous_destruction_punch.huff");
static const unsigned short sContinuousDestructionPunchBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/continuous_destruction_punch.gbapal");
static const unsigned char sContinuousDestructionPunchMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/continuous_destruction_punch.lz");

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

static const unsigned char sDarklordNurseReficuleBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/darklord_nurse_reficule.huff");
static const unsigned short sDarklordNurseReficuleBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/darklord_nurse_reficule.gbapal");
static const unsigned char sDarklordNurseReficuleMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/darklord_nurse_reficule.lz");

static const unsigned char sDarknessNeosphereBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/darkness_neosphere.huff");
static const unsigned short sDarknessNeosphereBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/darkness_neosphere.gbapal");
static const unsigned char sDarknessNeosphereMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/darkness_neosphere.lz");

static const unsigned char sDarkCityAtMidnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_city_at_midnight.huff");
static const unsigned short sDarkCityAtMidnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_city_at_midnight.gbapal");
static const unsigned char sDarkCityAtMidnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_city_at_midnight.lz");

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

static const unsigned char sPhotonGeneratorUnitBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/photon_generator_unit.huff");
static const unsigned short sPhotonGeneratorUnitBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/photon_generator_unit.gbapal");
static const unsigned char sPhotonGeneratorUnitMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/photon_generator_unit.lz");

static const unsigned char sPoisonOfTheOldManBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/poison_of_the_old_man.huff");
static const unsigned short sPoisonOfTheOldManBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/poison_of_the_old_man.gbapal");
static const unsigned char sPoisonOfTheOldManMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/poison_of_the_old_man.lz");

static const unsigned char sProtectorOfTheSanctuaryBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/protector_of_the_sanctuary.huff");
static const unsigned short sProtectorOfTheSanctuaryBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/protector_of_the_sanctuary.gbapal");
static const unsigned char sProtectorOfTheSanctuaryMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/protector_of_the_sanctuary.lz");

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

static const unsigned char sUltimateObedientFiendBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ultimate_obedient_fiend.huff");
static const unsigned short sUltimateObedientFiendBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ultimate_obedient_fiend.gbapal");
static const unsigned char sUltimateObedientFiendMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ultimate_obedient_fiend.lz");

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

static const unsigned char sArcaniteMagicianBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/arcanite_magician.huff");
static const unsigned short sArcaniteMagicianBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/arcanite_magician.gbapal");
static const unsigned char sArcaniteMagicianMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/arcanite_magician.lz");

static const unsigned char sArmoryArmBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/armory_arm.huff");
static const unsigned short sArmoryArmBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/armory_arm.gbapal");
static const unsigned char sArmoryArmMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/armory_arm.lz");

static const unsigned char sAttackPheromonesBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/attack_pheromones.huff");
static const unsigned short sAttackPheromonesBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/attack_pheromones.gbapal");
static const unsigned char sAttackPheromonesMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/attack_pheromones.lz");

static const unsigned char sBlackRoseDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/black_rose_dragon.huff");
static const unsigned short sBlackRoseDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/black_rose_dragon.gbapal");
static const unsigned char sBlackRoseDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/black_rose_dragon.lz");

static const unsigned char sBlessedWindsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/blessed_winds.huff");
static const unsigned short sBlessedWindsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/blessed_winds.gbapal");
static const unsigned char sBlessedWindsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/blessed_winds.lz");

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

static const unsigned char sDarkContactBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_contact.huff");
static const unsigned short sDarkContactBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_contact.gbapal");
static const unsigned char sDarkContactMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_contact.lz");

static const unsigned char sDarkFusionBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_fusion.huff");
static const unsigned short sDarkFusionBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_fusion.gbapal");
static const unsigned char sDarkFusionMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_fusion.lz");

static const unsigned char sDarkMagicAttackBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_magic_attack.huff");
static const unsigned short sDarkMagicAttackBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_magic_attack.gbapal");
static const unsigned char sDarkMagicAttackMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_magic_attack.lz");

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

static const unsigned char sMoltingEscapeBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/molting_escape.huff");
static const unsigned short sMoltingEscapeBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/molting_escape.gbapal");
static const unsigned char sMoltingEscapeMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/molting_escape.lz");

static const unsigned char sMysticMineBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/mystic_mine.huff");
static const unsigned short sMysticMineBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/mystic_mine.gbapal");
static const unsigned char sMysticMineMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/mystic_mine.lz");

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

static const unsigned char sThatGrassLooksGreenerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/that_grass_looks_greener.huff");
static const unsigned short sThatGrassLooksGreenerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/that_grass_looks_greener.gbapal");
static const unsigned char sThatGrassLooksGreenerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/that_grass_looks_greener.lz");

static const unsigned char sTheMelodyOfAwakeningDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_melody_of_awakening_dragon.huff");
static const unsigned short sTheMelodyOfAwakeningDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_melody_of_awakening_dragon.gbapal");
static const unsigned char sTheMelodyOfAwakeningDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_melody_of_awakening_dragon.lz");

static const unsigned char sTheWhiteStoneOfAncientsBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_white_stone_of_ancients.huff");
static const unsigned short sTheWhiteStoneOfAncientsBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_white_stone_of_ancients.gbapal");
static const unsigned char sTheWhiteStoneOfAncientsMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_white_stone_of_ancients.lz");

static const unsigned char sTheWhiteStoneOfLegendBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/the_white_stone_of_legend.huff");
static const unsigned short sTheWhiteStoneOfLegendBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/the_white_stone_of_legend.gbapal");
static const unsigned char sTheWhiteStoneOfLegendMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/the_white_stone_of_legend.lz");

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

static const unsigned char sLuminaLightswornSummonerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lumina_lightsworn_summoner.huff");
static const unsigned short sLuminaLightswornSummonerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lumina_lightsworn_summoner.gbapal");
static const unsigned char sLuminaLightswornSummonerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lumina_lightsworn_summoner.lz");

static const unsigned char sLylaLightswornSorceressBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/lyla_lightsworn_sorceress.huff");
static const unsigned short sLylaLightswornSorceressBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/lyla_lightsworn_sorceress.gbapal");
static const unsigned char sLylaLightswornSorceressMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/lyla_lightsworn_sorceress.lz");

static const unsigned char sMichaelTheArchLightswornBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/michael_the_arch_lightsworn.huff");
static const unsigned short sMichaelTheArchLightswornBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/michael_the_arch_lightsworn.gbapal");
static const unsigned char sMichaelTheArchLightswornMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/michael_the_arch_lightsworn.lz");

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

static const unsigned char sAncientGearGadjiltronChimeraBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_gadjiltron_chimera.huff");
static const unsigned short sAncientGearGadjiltronChimeraBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_gadjiltron_chimera.gbapal");
static const unsigned char sAncientGearGadjiltronChimeraMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_gadjiltron_chimera.lz");

static const unsigned char sAncientGearGadjiltronDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_gadjiltron_dragon.huff");
static const unsigned short sAncientGearGadjiltronDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_gadjiltron_dragon.gbapal");
static const unsigned char sAncientGearGadjiltronDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_gadjiltron_dragon.lz");

static const unsigned char sAncientGearGolemBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_golem.huff");
static const unsigned short sAncientGearGolemBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_golem.gbapal");
static const unsigned char sAncientGearGolemMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_golem.lz");

static const unsigned char sAncientGearKnightBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_knight.huff");
static const unsigned short sAncientGearKnightBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_knight.gbapal");
static const unsigned char sAncientGearKnightMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_knight.lz");

static const unsigned char sAncientGearSoldierBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/ancient_gear_soldier.huff");
static const unsigned short sAncientGearSoldierBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/ancient_gear_soldier.gbapal");
static const unsigned char sAncientGearSoldierMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/ancient_gear_soldier.lz");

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

static const unsigned char sCoralDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/coral_dragon.huff");
static const unsigned short sCoralDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/coral_dragon.gbapal");
static const unsigned char sCoralDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/coral_dragon.lz");

static const unsigned char sCrimsonBladerBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/crimson_blader.huff");
static const unsigned short sCrimsonBladerBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/crimson_blader.gbapal");
static const unsigned char sCrimsonBladerMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/crimson_blader.lz");

static const unsigned char sCrossDimensonalDuelBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/cross_dimensonal_duel.huff");
static const unsigned short sCrossDimensonalDuelBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/cross_dimensonal_duel.gbapal");
static const unsigned char sCrossDimensonalDuelMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/cross_dimensonal_duel.lz");

static const unsigned char sDarkHorusBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/dark_horus.huff");
static const unsigned short sDarkHorusBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/dark_horus.gbapal");
static const unsigned char sDarkHorusMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/dark_horus.lz");

static const unsigned char sDarkblazeDragonBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/darkblaze_dragon.huff");
static const unsigned short sDarkblazeDragonBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/darkblaze_dragon.gbapal");
static const unsigned char sDarkblazeDragonMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/darkblaze_dragon.lz");

static const unsigned char sBootUpSoldierDreadDynamoBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/boot_up_soldier_dread_dynamo.huff");
static const unsigned short sBootUpSoldierDreadDynamoBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/boot_up_soldier_dread_dynamo.gbapal");
static const unsigned char sBootUpSoldierDreadDynamoMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/boot_up_soldier_dread_dynamo.lz");

static const unsigned char sDamageEqualsReptileBigArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/80x80/damage_equals_reptile.huff");
static const unsigned short sDamageEqualsReptileBigPalette[] __attribute__((section(".append_assets"))) = INCBIN_U16("build/cards/80x80/damage_equals_reptile.gbapal");
static const unsigned char sDamageEqualsReptileMiniArt[] __attribute__((section(".append_assets"))) = INCBIN_U8("build/cards/24x24/damage_equals_reptile.lz");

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
  [0x0326] = sCardOfSanctityBigArt,
  [0x0327] = sShieldAndSwordBigArt,
  [0x0328] = sChainEnergyBigArt,
  [0x0329] = sSpellCancellerBigArt,
  [0x032A] = sExchangeBigArt,
  [0x032B] = sCopycatBigArt,
  [0x032C] = sMagePowerBigArt,
  [0x032D] = sKaibamanBigArt,
  [0x032E] = sUltimateOfferingBigArt,
  [0x032F] = sUnitedWeStandBigArt,
  [0x0330] = sWaveMotionCannonBigArt,
  [0x0331] = sStJoanBigArt,
  [0x0332] = sPyramidOfLightBigArt,
  [0x0333] = sSoulExchangeBigArt,
  [0x0334] = sMysticalSpaceTyphoonBigArt,
  [0x0335] = sRareMetalDragonBigArt,
  [0x0336] = sDoubleSummonBigArt,
  [0x0337] = sObnoxiousCelticGuardianBigArt,
  [0x0338] = sMaskOfRestrictBigArt,
  [0x0339] = sFairyBoxBigArt,
  [0x033A] = sCostDownBigArt,
  [0x033B] = sAncientRulesBigArt,
  [0x033C] = sMagicJammerBigArt,
  [0x033D] = sSealOfOrichalcosBigArt,
  [0x033E] = sFamiliarKnightBigArt,
  [0x033F] = sRiryokuBigArt,
  [0x0340] = sSpearDragonBigArt,
  [0x0341] = sSagesStoneBigArt,
  [0x0342] = sBowganianBigArt,
  [0x0343] = sDarkMagicCurtainBigArt,
  [0x0344] = sCatsEarTribeBigArt,
  [0x0345] = sCureMermaidBigArt,
  [0x0346] = sDesKoalaBigArt,
  [0x0347] = sSkillDrainBigArt,
  [0x0348] = sGuardianTreasureBigArt,
  [0x0349] = sJarOfGreedBigArt,
  [0x034A] = sMadSwordBeastBigArt,
  [0x034B] = sOjamaTrioBigArt,
  [0x034C] = sLusterDragonBigArt,
  [0x034D] = sMysticalShineBallBigArt,
  [0x034E] = sGoblinThiefBigArt,
  [0x034F] = sHayabusaKnightBigArt,
  [0x0350] = sMagicCylinderBigArt,
  [0x0351] = sBlockAttackBigArt,
  [0x0352] = sDelinquentDuoBigArt,
  [0x0353] = sDrainingShieldBigArt,
  [0x0354] = sMeteorOfDestructionBigArt,
  [0x0355] = sTollBigArt,
  [0x0356] = sRainOfMercyBigArt,
  [0x0357] = sSolarFlareDragonBigArt,
  [0x0358] = sYataGarasuBigArt,
  [0x0359] = sUpstartGoblinBigArt,
  [0x035A] = sNegateAttackBigArt,
  [0x035B] = sReloadBigArt,
  [0x035C] = sMaraudingCaptainBigArt,
  [0x035D] = sSecretBarrelBigArt,
  [0x035E] = sRobbinGoblinBigArt,
  [0x035F] = sRobbinZombieBigArt,
  [0x0360] = sCallOfTheHauntedBigArt,
  [0x0361] = sKaiserGliderBigArt,
  [0x0362] = sPiranhaArmyBigArt,
  [0x0363] = sMoisterCreatureBigArt,
  [0x0364] = sWhiteMagicianPikeruBigArt,
  [0x0365] = sEbonMagicianCurranBigArt,
  [0x0366] = sWeatherReportBigArt,
  [0x0367] = sWarriorOfZeraBigArt,
  [0x0368] = sTimeSealBigArt,
  [0x0369] = sThousandEnergyBigArt,
  [0x036A] = sTheDarkDoorBigArt,
  [0x036B] = sSwiftGaiaTheFierceKnightBigArt,
  [0x036C] = sSelfDestructButtonBigArt,
  [0x036D] = sSkullInvitationBigArt,
  [0x036E] = sNightmareHorseBigArt,
  [0x036F] = sVampireBabyBigArt,
  [0x0370] = sTheForcefulSentryBigArt,
  [0x0371] = sTerrorkingSalmonBigArt,
  [0x0372] = sSasukeSamuraiBigArt,
  [0x0373] = sMaryokutaiBigArt,
  [0x0374] = sMermaidKnightBigArt,
  [0x0375] = sMefistTheInfernalGeneralBigArt,
  [0x0376] = sGuardianAngelJoanBigArt,
  [0x0377] = sPetenTheDarkClownBigArt,
  [0x0378] = sLimiterRemovalBigArt,
  [0x0379] = sJustDesertsBigArt,
  [0x037A] = sGilasaurusBigArt,
  [0x037B] = sGravityBindBigArt,
  [0x037C] = sGiftOfTheMysticalElfBigArt,
  [0x037D] = sRecklessGreedBigArt,
  [0x037E] = sAirknightParshathBigArt,
  [0x037F] = sAmphibiousBugrothMk3BigArt,
  [0x0380] = sBlackTyrannoBigArt,
  [0x0381] = sTheAgentOfCreationVenusBigArt,
  [0x0382] = sBlastingTheRuinsBigArt,
  [0x0383] = sCurseOfDarknessBigArt,
  [0x0384] = sCoffinSellerBigArt,
  [0x0385] = sCardDestructionBigArt,
  [0x0386] = sDarkRoomOfNightmareBigArt,
  [0x0387] = sDarkDriceratopsBigArt,
  [0x0388] = sGracefulCharityBigArt,
  [0x0389] = sGreatMajuGarzettBigArt,
  [0x038A] = sTrianglePowerBigArt,
  [0x038B] = sTwinSwordsOfFlashingLightTryceBigArt,
  [0x038C] = sThousandKnivesBigArt,
  [0x038D] = sSoulTakerBigArt,
  [0x038E] = sSolarRayBigArt,
  [0x038F] = sSolemnWishesBigArt,
  [0x0390] = sStealthBirdBigArt,
  [0x0391] = sNeedleBurrowerBigArt,
  [0x0392] = sKa2DesScissorsBigArt,
  [0x0393] = sImperialOrderBigArt,
  [0x0394] = sGrenMajuDaEizaBigArt,
  [0x0395] = sRoyalDecreeBigArt,
  [0x0396] = sReaperOnTheNightmareBigArt,
  [0x0397] = sNegativeEnergyBigArt,
  [0x0398] = sMatazaTheZapperBigArt,
  [0x0399] = sDoubleCostonBigArt,
  [0x039A] = sPreciousCardsFromBeyondBigArt,
  [0x039B] = sTyrantDragonBigArt,
  [0x039C] = sFinalCountdownBigArt,
  [0x039D] = sAbsorbingKidFromTheSkyBigArt,
  [0x039E] = sArsenalBugBigArt,
  [0x039F] = sBurningLandBigArt,
  [0x03A0] = sBattleFootballerBigArt,
  [0x03A1] = sDancingFairyBigArt,
  [0x03A2] = sSpiritOfTheBreezeBigArt,
  [0x03A3] = sDropOffBigArt,
  [0x03A4] = sGoblinKingBigArt,
  [0x03A5] = sGranadoraBigArt,
  [0x03A6] = sHyperHammerheadBigArt,
  [0x03A7] = sGyakuGirePandaBigArt,
  [0x03A8] = sGracefulDiceBigArt,
  [0x03A9] = sBerserkGorillaBigArt,
  [0x03AA] = sChaosGreedBigArt,
  [0x03AB] = sBookOfMoonBigArt,
  [0x03AC] = sBurningAlgaeBigArt,
  [0x03AD] = sDarklordMarieBigArt,
  [0x03AE] = sFenrirBigArt,
  [0x03AF] = sMagicalMerchantBigArt,
  [0x03B0] = sRaregoldArmorBigArt,
  [0x03B1] = sSpiritReaperBigArt,
  [0x03B2] = sThunderCrashBigArt,
  [0x03B3] = sTorpedoFishBigArt,
  [0x03B4] = sSevenToolsOfTheBanditBigArt,
  [0x03B5] = sRivalryOfWarlordsBigArt,
  [0x03B6] = sRingOfDestructionBigArt,
  [0x03B7] = sSasukeSamurai2BigArt,
  [0x03B8] = sSasukeSamurai3BigArt,
  [0x03B9] = sServantOfCatabolismBigArt,
  [0x03BA] = sManThroTroBigArt,
  [0x03BB] = sLevelLimitAreaBBigArt,
  [0x03BC] = sSpiritRyuBigArt,
  [0x03BD] = sAmazonessTigerBigArt,
  [0x03BE] = sBlastHeldByATributeBigArt,
  [0x03BF] = sDDWarriorBigArt,
  [0x03C0] = sConfiscationBigArt,
  [0x03C1] = sBreakerTheMagicalWarriorBigArt,
  [0x03C2] = sDesKangarooBigArt,
  [0x03C3] = sDrillagoBigArt,
  [0x03C4] = sDarkSnakeSyndromeBigArt,
  [0x03C5] = sJarRobberBigArt,
  [0x03C6] = sGravekeepersServantBigArt,
  [0x03C7] = sDiceJarBigArt,
  [0x03C8] = sKnightsTitleBigArt,
  [0x03C9] = sJowlsOfDarkDemiseBigArt,
  [0x03CA] = sKishidoSpiritBigArt,
  [0x03CB] = sPossessedDarkSoulBigArt,
  [0x03CC] = sRoyalKnightBigArt,
  [0x03CD] = sTheThingInTheCraterBigArt,
  [0x03CE] = sCreatureSwapBigArt,
  [0x03CF] = sLesserFiendBigArt,
  [0x03D0] = sSpiritOfThePotOfGreedBigArt,
  [0x03D1] = sZaborgTheThunderMonarchBigArt,
  [0x03D2] = sBottomlessShiftingSandBigArt,
  [0x03D3] = sFirePrincessBigArt,
  [0x03D4] = sInvaderOfTheThroneBigArt,
  [0x03D5] = sTheFluteOfSummoningDragonBigArt,
  [0x03D6] = sSpiritCallerBigArt,
  [0x03D7] = sVengefulBogSpiritBigArt,
  [0x03D8] = sWallOfRevealingLightBigArt,
  [0x03D9] = sWorldSuppressionBigArt,
  [0x03DA] = sRyuKishinClownBigArt,
  [0x03DB] = sDarkDustSpiritBigArt,
  [0x03DC] = sGhostKnightOfJackalBigArt,
  [0x03DD] = sKaiserColosseumBigArt,
  [0x03DE] = sNightmareWheelBigArt,
  [0x03DF] = sMirrorWallBigArt,
  [0x03E0] = sMajuGarzettBigArt,
  [0x03E1] = sDustTornadoBigArt,
  [0x03E2] = sEctoplasmerBigArt,
  [0x03E3] = sLeviaDragonDaedalusBigArt,
  [0x03E4] = sThebanNightmareBigArt,
  [0x03E5] = sBigBangShotBigArt,
  [0x03E6] = sPolymerizationBigArt,
  [0x03E7] = sCyberDragonBigArt,
  [0x03E8] = sCyberTwinDragonBigArt,
  [0x03E9] = sCyberEndDragonBigArt,
  [0x03EA] = sCaiusTheShadowMonarchBigArt,
  [0x03EB] = sMobiusTheFrostMonarchBigArt,
  [0x03EC] = sProtoCyberDragonBigArt,
  [0x03ED] = sAmazonessArcherBigArt,
  [0x03EE] = sElementalHeroAvianBigArt,
  [0x03EF] = sElementalHeroBurstinatrixBigArt,
  [0x03F0] = sElementalHeroSparkmanBigArt,
  [0x03F1] = sElementalHeroBubblemanBigArt,
  [0x03F2] = sElementalHeroWildheartBigArt,
  [0x03F3] = sElementalHeroBladedgeBigArt,
  [0x03F4] = sElementalHeroClaymanBigArt,
  [0x03F5] = sElementalHeroMudballmanBigArt,
  [0x03F6] = sHarpieLady1BigArt,
  [0x03F7] = sHarpieLady2BigArt,
  [0x03F8] = sHarpieLady3BigArt,
  [0x03F9] = sSpellEconomicsBigArt,
  [0x03FA] = sTheSanctuaryInTheSkyBigArt,
  [0x03FB] = sMirrorForceBigArt,
  [0x03FC] = sLevelLimitAreaABigArt,
  [0x03FD] = sBlowbackDragonBigArt,
  [0x03FE] = sChaosCommandMagicianBigArt,
  [0x03FF] = sBookOfLifeBigArt,
  [0x0400] = sBookOfTaiyouBigArt,
  [0x0401] = sDeFusionBigArt,
  [0x0402] = sDiffusionWaveMotionBigArt,
  [0x0403] = sAutonomousActionUnitBigArt,
  [0x0404] = sElementalHeroRampartBlasterBigArt,
  [0x0405] = sALegendaryOceanBigArt,
  [0x0406] = sDarkMagicianOfChaosBigArt,
  [0x0407] = sDedicationThroughLightAndDarknessBigArt,
  [0x0408] = sElementalHeroSteamHealerBigArt,
  [0x0409] = sElementalHeroPhoenixEnforcerBigArt,
  [0x040A] = sElementalHeroShiningPhoenixEnforcerBigArt,
  [0x040B] = sElementalHeroFlameWingmanBigArt,
  [0x040C] = sElementalHeroShiningFlareWingmanBigArt,
  [0x040D] = sElementalHeroTempestBigArt,
  [0x040E] = sElementalHeroWildedgeBigArt,
  [0x040F] = sElementalHeroThunderGiantBigArt,
  [0x0410] = sElementalHeroMarinerBigArt,
  [0x0411] = sElementalHeroElectrumBigArt,
  [0x0412] = sElementalHeroNecroshadeBigArt,
  [0x0413] = sMiracleFusionBigArt,
  [0x0414] = sTheAgentOfForceMarsBigArt,
  [0x0415] = sChaosEmperorDragonEnvoyOfTheEndBigArt,
  [0x0416] = sBlackLusterSoldierEnvoyOfTheBeginningBigArt,
  [0x0417] = sElementalHeroNeosBigArt,
  [0x0418] = sElementalHeroWoodsmanBigArt,
  [0x0419] = sElementalHeroOceanBigArt,
  [0x041A] = sElementalHeroHeatBigArt,
  [0x041B] = sElementalHeroLadyHeatBigArt,
  [0x041C] = sElementalHeroNeosAliusBigArt,
  [0x041D] = sElementalHeroGreatTornadoBigArt,
  [0x041E] = sElementalHeroTerraFirmaBigArt,
  [0x041F] = sElementalHeroKnospeBigArt,
  [0x0420] = sElementalHeroPoisonRoseBigArt,
  [0x0421] = sElementalHeroAbsoluteZeroBigArt,
  [0x0422] = sElementalHeroWildWingmanBigArt,
  [0x0423] = sElementalHeroVolticBigArt,
  [0x0424] = sElementalHeroFlashBigArt,
  [0x0425] = sElementalHeroGaiaBigArt,
  [0x0426] = sElementalHeroEscuridaoBigArt,
  [0x0427] = sElementalHeroTheShiningBigArt,
  [0x0428] = sElementalHeroInfernoBigArt,
  [0x0429] = sElementalHeroNecroidShamanBigArt,
  [0x042A] = sElementalHeroPlasmaViceBigArt,
  [0x042B] = sFusionRecoveryBigArt,
  [0x042C] = sSkyscraperBigArt,
  [0x042D] = sHHeatedHeartBigArt,
  [0x042E] = sEEmergencyCallBigArt,
  [0x042F] = sRRighteousJusticeBigArt,
  [0x0430] = sOOversoulBigArt,
  [0x0431] = sFutureFusionBigArt,
  [0x0432] = sElementalHeroCaptainGoldBigArt,
  [0x0433] = sElementalHeroIceEdgeBigArt,
  [0x0434] = sElementalHeroBlazemanBigArt,
  [0x0435] = sElementalHeroStratosBigArt,
  [0x0436] = sChimeratechOverdragonBigArt,
  [0x0437] = sCyberneticFusionSupportBigArt,
  [0x0438] = sOverloadFusionBigArt,
  [0x0439] = sPowerBondBigArt,
  [0x043A] = sFusionSageBigArt,
  [0x043B] = sTheTyrantNeptuneBigArt,
  [0x043C] = sTheSplendidVenusBigArt,
  [0x043D] = sTheBigSaturnBigArt,
  [0x043E] = sTheTripperMercuryBigArt,
  [0x043F] = sTheGrandJupiterBigArt,
  [0x0440] = sTheDespairUranusBigArt,
  [0x0441] = sTheBlazingMarsBigArt,
  [0x0442] = sTheSuppressionPlutoBigArt,
  [0x0443] = sTheSupremacySunBigArt,
  [0x0444] = sMightyAngelVirchBigArt,
  [0x0445] = sTinyAngelBigArt,
  [0x0446] = sZerielBigArt,
  [0x0447] = sShatielBigArt,
  [0x0448] = sSeraphimBlasterBigArt,
  [0x0449] = sIofielBigArt,
  [0x044A] = sArchlordKristyaBigArt,
  [0x044B] = sTethysGoddessOfLightBigArt,
  [0x044C] = sAthenaBigArt,
  [0x044D] = sValhallaHallOfTheFallenBigArt,
  [0x044E] = sAngelsTearBigArt,
  [0x044F] = sDivineSanctuaryBigArt,
  [0x0450] = sCourtOfJusticeBigArt,
  [0x0451] = sHecatriceBigArt,
  [0x0452] = sPrematureBurialBigArt,
  [0x0453] = sYubelBigArt,
  [0x0454] = sYubelTerrorIncarnateBigArt,
  [0x0455] = sYubelTheUltimateNightmareBigArt,
  [0x0456] = sTheTrickyBigArt,
  [0x0457] = sTheWickedDreadrootBigArt,
  [0x0458] = sTheWickedEraserBigArt,
  [0x0459] = sTheWickedAvatarBigArt,
  [0x045A] = sTributeDollBigArt,
  [0x045B] = sTradeInBigArt,
  [0x045C] = sCyberBarrierDragonBigArt,
  [0x045D] = sCyberLaserDragonBigArt,
  [0x045E] = sDarkEndDragonBigArt,
  [0x045F] = sLightEndDragonBigArt,
  [0x0460] = sDarkArmedDragonBigArt,
  [0x0461] = sAHeroEmergesBigArt,
  [0x0462] = sAHeroLivesBigArt,
  [0x0463] = sAWingbeatOfGiantDragonBigArt,
  [0x0464] = sAllureOfDarknessBigArt,
  [0x0465] = sAndroSphinxBigArt,
  [0x0466] = sAntiSpellFragranceBigArt,
  [0x0467] = sAppropriateBigArt,
  [0x0468] = sAttackGuidanceArmorBigArt,
  [0x0469] = sAttackReflectorUnitBigArt,
  [0x046A] = sBackupSquadBigArt,
  [0x046B] = sArmageddonKnightBigArt,
  [0x046C] = sArmedDragonLv3BigArt,
  [0x046D] = sArmedDragonLv5BigArt,
  [0x046E] = sArmedDragonLv7BigArt,
  [0x046F] = sArmedDragonLv10BigArt,
  [0x0470] = sAttackAndReceiveBigArt,
  [0x0471] = sBackfireBigArt,
  [0x0472] = sHamonLordOfStrikingThunderBigArt,
  [0x0473] = sUriaLordOfSearingFlamesBigArt,
  [0x0474] = sRavielLordOfPhantasmsBigArt,
  [0x0475] = sBerserkerSoulBigArt,
  [0x0476] = sBirdfaceBigArt,
  [0x0477] = sBubbleBlasterBigArt,
  [0x0478] = sBurdenOfTheMightyBigArt,
  [0x0479] = sCallOfTheMummyBigArt,
  [0x047A] = sCannonballSpearShellfishBigArt,
  [0x047B] = sCelestialSwordEatosBigArt,
  [0x047C] = sChickenGameBigArt,
  [0x047D] = sChimeratechFortressDragonBigArt,
  [0x047E] = sClockTowerPrisonBigArt,
  [0x047F] = sColdWaveBigArt,
  [0x0480] = sContinuousDestructionPunchBigArt,
  [0x0481] = sCyberKirinBigArt,
  [0x0482] = sCyberPhoenixBigArt,
  [0x0483] = sCyberValleyBigArt,
  [0x0484] = sCyberneticZoneBigArt,
  [0x0485] = sDTacticsBigArt,
  [0x0486] = sDTimeBigArt,
  [0x0487] = sDamagePolarizerBigArt,
  [0x0488] = sDBurstBigArt,
  [0x0489] = sDForceBigArt,
  [0x048A] = sDarkBladeTheDragonKnightBigArt,
  [0x048B] = sDarkGrepherBigArt,
  [0x048C] = sDarklordNurseReficuleBigArt,
  [0x048D] = sDarknessNeosphereBigArt,
  [0x048E] = sDarkCityAtMidnightBigArt,
  [0x048F] = sDecoyDragonBigArt,
  [0x0490] = sDesCounterblowBigArt,
  [0x0491] = sDespairFromTheDarkBigArt,
  [0x0492] = sDestinyDrawBigArt,
  [0x0493] = sDestinyEndDragoonBigArt,
  [0x0494] = sDestinyHeroCaptainTenaciousBigArt,
  [0x0495] = sDestinyHeroDasherBigArt,
  [0x0496] = sDestinyHeroDefenderBigArt,
  [0x0497] = sDestinyHeroDiamondDudeBigArt,
  [0x0498] = sDestinyHeroDiskCommanderBigArt,
  [0x0499] = sDestinyHeroDogmaBigArt,
  [0x049A] = sDestinyHeroDoomLordBigArt,
  [0x049B] = sDestinyHeroDoubleDudeBigArt,
  [0x049C] = sDestinyHeroDrawhandBigArt,
  [0x049D] = sDestinyHeroDreadServantBigArt,
  [0x049E] = sDestinyHeroDreadmasterBigArt,
  [0x049F] = sDestinyHeroDreamerBigArt,
  [0x04A0] = sDestinyHeroDynatagBigArt,
  [0x04A1] = sDestinyHeroFearMongerBigArt,
  [0x04A2] = sDestinyHeroMaliciousBigArt,
  [0x04A3] = sDestinyHeroPlasmaBigArt,
  [0x04A4] = sDifferentDimensionCapsuleBigArt,
  [0x04A5] = sDimensionFusionBigArt,
  [0x04A6] = sDivineSerpentGehBigArt,
  [0x04A7] = sDonZaloogBigArt,
  [0x04A8] = sDoubleSpellBigArt,
  [0x04A9] = sDragonSRageBigArt,
  [0x04AA] = sDoctorDBigArt,
  [0x04AB] = sDoppelgangerBigArt,
  [0x04AC] = sEmergencyProvisionsBigArt,
  [0x04AD] = 0,
  [0x04AE] = sFatalAbacusBigArt,
  [0x04AF] = sFelgrandDragonBigArt,
  [0x04B0] = sFiresOfDoomsdayBigArt,
  [0x04B1] = sForcedRequisitionBigArt,
  [0x04B2] = sDrainTimeBigArt,
  [0x04B3] = sFieldsSanctuaryBigArt,
  [0x04B4] = sFusionGateBigArt,
  [0x04B5] = sGiftCardBigArt,
  [0x04B6] = sGoddessBowBigArt,
  [0x04B7] = sGorzTheEmissaryOfDarknessBigArt,
  [0x04B8] = sGranmargTheRockMonarchBigArt,
  [0x04B9] = sGreenGadgetBigArt,
  [0x04BA] = sGroundCollapseBigArt,
  [0x04BB] = sHeroFlashBigArt,
  [0x04BC] = sInsectImitationBigArt,
  [0x04BD] = sInstantFusionBigArt,
  [0x04BE] = sGuardianEatosBigArt,
  [0x04BF] = sHeraldOfCreationBigArt,
  [0x04C0] = sHolactieTheCreatorOfLightBigArt,
  [0x04C1] = sHorusTheBlackFlameDragonLv8BigArt,
  [0x04C2] = sHorusTheBlackFlameDragonLv4BigArt,
  [0x04C3] = sHorusTheBlackFlameDragonLv6BigArt,
  [0x04C4] = sJowgenTheSpiritualistBigArt,
  [0x04C5] = sJudgmentDragonBigArt,
  [0x04C6] = sKingDragunBigArt,
  [0x04C7] = sKingOfTheSwampBigArt,
  [0x04C8] = sKuribanditBigArt,
  [0x04C9] = sLastTurnBigArt,
  [0x04CA] = sLegendaryFlameLordBigArt,
  [0x04CB] = sKingTigerWanghuBigArt,
  [0x04CC] = sLekungaBigArt,
  [0x04CD] = sLightAndDarknessDragonBigArt,
  [0x04CE] = sMagicalDimensionBigArt,
  [0x04CF] = sMagicalHatsBigArt,
  [0x04D0] = sMagicalPlantMandragolaBigArt,
  [0x04D1] = sMagicalScientistBigArt,
  [0x04D2] = sMagicalStoneExcavationBigArt,
  [0x04D3] = sMajesticMechGoryuBigArt,
  [0x04D4] = sManjuOfTheTenThousandHandsBigArt,
  [0x04D5] = sMarshmallonBigArt,
  [0x04D6] = sMaskOfDispelBigArt,
  [0x04D7] = sMaskOfTheAccursedBigArt,
  [0x04D8] = sMausoleumOfTheEmperorBigArt,
  [0x04D9] = sMazeraDevilleBigArt,
  [0x04DA] = sMetamorphosisBigArt,
  [0x04DB] = sMeteorainBigArt,
  [0x04DC] = sMirageOfNightmareBigArt,
  [0x04DD] = sMoltenZombieBigArt,
  [0x04DE] = sMonsterGateBigArt,
  [0x04DF] = sMonsterRecoveryBigArt,
  [0x04E0] = sMoraleBoostBigArt,
  [0x04E1] = sMucusYolkBigArt,
  [0x04E2] = sMystikWokBigArt,
  [0x04E3] = sNecrovalleyBigArt,
  [0x04E4] = sNeedleWallBigArt,
  [0x04E5] = sNeosWisemanBigArt,
  [0x04E6] = sNuminousHealerBigArt,
  [0x04E7] = sOjamaKingBigArt,
  [0x04E8] = sOverDestinyBigArt,
  [0x04E9] = sPainfulChoiceBigArt,
  [0x04EA] = sPandemoniumBigArt,
  [0x04EB] = sPhotonGeneratorUnitBigArt,
  [0x04EC] = sPoisonOfTheOldManBigArt,
  [0x04ED] = sProtectorOfTheSanctuaryBigArt,
  [0x04EE] = sRaigekiBreakBigArt,
  [0x04EF] = sProphecyBigArt,
  [0x04F0] = sReaperScytheDreadscytheBigArt,
  [0x04F1] = sRedEyesDarknessMetalDragonBigArt,
  [0x04F2] = sRedGadgetBigArt,
  [0x04F3] = sRelaySoulBigArt,
  [0x04F4] = sReverseOfReverseBigArt,
  [0x04F5] = sRocketHermosCannonBigArt,
  [0x04F6] = sRopeOfLifeBigArt,
  [0x04F7] = sRoyalMagicalLibraryBigArt,
  [0x04F8] = sScapegoatBigArt,
  [0x04F9] = sSecondCoinTossBigArt,
  [0x04FA] = sSecretVillageOfTheSpellcastersBigArt,
  [0x04FB] = sShareThePainBigArt,
  [0x04FC] = sSixthSenseBigArt,
  [0x04FD] = sSkilledDarkMagicianBigArt,
  [0x04FE] = sSkilledWhiteMagicianBigArt,
  [0x04FF] = sSolemnJudgmentBigArt,
  [0x0500] = sSparkBlasterBigArt,
  [0x0501] = sSkyscraper2HeroCityBigArt,
  [0x0502] = sSpellAbsorptionBigArt,
  [0x0503] = sSphinxTeleiaBigArt,
  [0x0504] = sStatueOfTheWickedBigArt,
  [0x0505] = sStaunchDefenderBigArt,
  [0x0506] = sStrayLambsBigArt,
  [0x0507] = sStrongholdTheMovingFortressBigArt,
  [0x0508] = sSummonerMonkBigArt,
  [0x0509] = sSummonerOfIllusionsBigArt,
  [0x050A] = sSuperPolymerizationBigArt,
  [0x050B] = sTerraformingBigArt,
  [0x050C] = sTheAForcesBigArt,
  [0x050D] = sTheAgentOfJudgmentSaturnBigArt,
  [0x050E] = sTheAgentOfWisdomMercuryBigArt,
  [0x050F] = sTheClawOfHermosBigArt,
  [0x0510] = sTheCreatorBigArt,
  [0x0511] = sTheCreatorIncarnateBigArt,
  [0x0512] = sTheEyeOfTimaeusBigArt,
  [0x0513] = sTheFangOfCritiasBigArt,
  [0x0514] = sTheLawOfTheNormalBigArt,
  [0x0515] = sTheLegendaryExodiaIncarnateBigArt,
  [0x0516] = sTheShallowGraveBigArt,
  [0x0517] = sTheinenTheGreatSphinxBigArt,
  [0x0518] = sThestalosTheFirestormMonarchBigArt,
  [0x0519] = sTornadoWallBigArt,
  [0x051A] = sToonWorldBigArt,
  [0x051B] = sTornadoBirdBigArt,
  [0x051C] = sTrapDustshootBigArt,
  [0x051D] = sUltimateObedientFiendBigArt,
  [0x051E] = sWataponBigArt,
  [0x051F] = sWhiteDragonRitualBigArt,
  [0x0520] = sWildNaturesReleaseBigArt,
  [0x0521] = sWoughtweilerBigArt,
  [0x0522] = sYellowGadgetBigArt,
  [0x0523] = sAlluringMirrorSplitBigArt,
  [0x0524] = sArcaniteMagicianBigArt,
  [0x0525] = sArmoryArmBigArt,
  [0x0526] = sAttackPheromonesBigArt,
  [0x0527] = sBlackRoseDragonBigArt,
  [0x0528] = sBlessedWindsBigArt,
  [0x0529] = sBrionacDragonOfTheIceBarrierBigArt,
  [0x052A] = sChainMaterialBigArt,
  [0x052B] = sColossalFighterBigArt,
  [0x052C] = sCupOfAceBigArt,
  [0x052D] = sDamageReptileBigArt,
  [0x052E] = sDarkContactBigArt,
  [0x052F] = sDarkFusionBigArt,
  [0x0530] = sDarkMagicAttackBigArt,
  [0x0531] = sDarkStrikeFighterBigArt,
  [0x0532] = sDriedWindsBigArt,
  [0x0533] = sDragonRavineBigArt,
  [0x0534] = sDragonShrineBigArt,
  [0x0535] = sEvilDragonAnantaBigArt,
  [0x0536] = sEvilHeroDarkGaiaBigArt,
  [0x0537] = sEvilHeroInfernalGainerBigArt,
  [0x0538] = sEvilHeroInfernalProdigyBigArt,
  [0x0539] = sEvilHeroInfernalSniperBigArt,
  [0x053A] = sEvilHeroInfernoWingBigArt,
  [0x053B] = sEvilHeroLightningGolemBigArt,
  [0x053C] = sEvilHeroMaliciousEdgeBigArt,
  [0x053D] = sEvilHeroMaliciousFiendBigArt,
  [0x053E] = sEvilHeroWildCycloneBigArt,
  [0x053F] = sGoyoGuardianBigArt,
  [0x0540] = sGrinderGolemBigArt,
  [0x0541] = sHarpieChannelerBigArt,
  [0x0542] = sHarpieDancerBigArt,
  [0x0543] = sHarpieHarpistBigArt,
  [0x0544] = sHarpieQueenBigArt,
  [0x0545] = sHarpiesHuntingGroundBigArt,
  [0x0546] = sHarpiesPetPhantasmalDragonBigArt,
  [0x0547] = sHeraldOfPerfectionBigArt,
  [0x0548] = sHeraldOfUltimatenessBigArt,
  [0x0549] = sHeroKidBigArt,
  [0x054A] = sHumidWindsBigArt,
  [0x054B] = sHystericPartyBigArt,
  [0x054C] = sHystericSignBigArt,
  [0x054D] = sIpiriaBigArt,
  [0x054E] = sJunkWarriorBigArt,
  [0x054F] = sLightSerpentBigArt,
  [0x0550] = sLightningWarriorBigArt,
  [0x0551] = sLonefireBlossomBigArt,
  [0x0552] = sMoltingEscapeBigArt,
  [0x0553] = sMysticMineBigArt,
  [0x0554] = sOfferingToTheSnakeDeityBigArt,
  [0x0555] = sOshaleonBigArt,
  [0x0556] = sPowerToolDragonBigArt,
  [0x0557] = sRedDragonArchfiendBigArt,
  [0x0558] = sReptilanneRageBigArt,
  [0x0559] = sReptilianneGardnaBigArt,
  [0x055A] = sReptilianneGorgonBigArt,
  [0x055B] = sReptilianneHydraBigArt,
  [0x055C] = sReptilianneMedusaBigArt,
  [0x055D] = sReptilianneNagaBigArt,
  [0x055E] = sReptiliannePoisonBigArt,
  [0x055F] = sReptilianneScyllaBigArt,
  [0x0560] = sReptilianneServantBigArt,
  [0x0561] = sReptilianneSpawnBigArt,
  [0x0562] = sReptilianneVaskiiBigArt,
  [0x0563] = sReptilianneViperBigArt,
  [0x0564] = sReturnOfTheDragonLordsBigArt,
  [0x0565] = sSilversCryBigArt,
  [0x0566] = sSnakeRainBigArt,
  [0x0567] = sSnakeWhistleBigArt,
  [0x0568] = sStardustDragonBigArt,
  [0x0569] = sThatGrassLooksGreenerBigArt,
  [0x056A] = sTheMelodyOfAwakeningDragonBigArt,
  [0x056B] = sTheWhiteStoneOfAncientsBigArt,
  [0x056C] = sTheWhiteStoneOfLegendBigArt,
  [0x056D] = sTriangleEcstasySparkBigArt,
  [0x056E] = sVennominagaTheDeityOfPoisonousSnakesBigArt,
  [0x056F] = sVennominonTheKingOfPoisonousSnakesBigArt,
  [0x0570] = sVenomBoaBigArt,
  [0x0571] = sVenomBurnBigArt,
  [0x0572] = sVenomCobraBigArt,
  [0x0573] = sVenomSerpentBigArt,
  [0x0574] = sVenomShotBigArt,
  [0x0575] = sVenomSnakeBigArt,
  [0x0576] = sVenomSwampBigArt,
  [0x0577] = sVipersRebirthBigArt,
  [0x0578] = sYowieBigArt,
  [0x0579] = sAceOfSwordBigArt,
  [0x057A] = sAceOfWandBigArt,
  [0x057B] = sArcanaCallBigArt,
  [0x057C] = sArcanaForce0TheFoolBigArt,
  [0x057D] = sArcanaForceExTheDarkRulerBigArt,
  [0x057E] = sArcanaForceExTheLightRulerBigArt,
  [0x057F] = sArcanaForceITheMagicianBigArt,
  [0x0580] = sArcanaForceIiiTheEmpressBigArt,
  [0x0581] = sArcanaForceIvTheEmperorBigArt,
  [0x0582] = sArcanaForceViTheLoversBigArt,
  [0x0583] = sArcanaForceViiTheChariotBigArt,
  [0x0584] = sArcanaForceXivTemperanceBigArt,
  [0x0585] = sArcanaForceXviiiTheMoonBigArt,
  [0x0586] = sArcanaForceXxiTheWorldBigArt,
  [0x0587] = sAurkusLightswornDruidBigArt,
  [0x0588] = sCelestiaLightswornAngelBigArt,
  [0x0589] = sChargeOfTheLightBrigadeBigArt,
  [0x058A] = sChrysalisChickyBigArt,
  [0x058B] = sChrysalisDolphinBigArt,
  [0x058C] = sChrysalisMoleBigArt,
  [0x058D] = sChrysalisPantailBigArt,
  [0x058E] = sChrysalisPinnyBigArt,
  [0x058F] = sCocoonPartyBigArt,
  [0x0590] = sCocoonRebirthBigArt,
  [0x0591] = sColosseumCageOfTheGladiatorBeastsBigArt,
  [0x0592] = sContactBigArt,
  [0x0593] = sConvertContactBigArt,
  [0x0594] = sCrossKeeperBigArt,
  [0x0595] = sEhrenLightswornMonkBigArt,
  [0x0596] = sElementalHeroAirNeosBigArt,
  [0x0597] = sElementalHeroAquaNeosBigArt,
  [0x0598] = sElementalHeroChaosNeosBigArt,
  [0x0599] = sElementalHeroDarkNeosBigArt,
  [0x059A] = sElementalHeroFlareNeosBigArt,
  [0x059B] = sElementalHeroGlowNeosBigArt,
  [0x059C] = sElementalHeroGrandNeosBigArt,
  [0x059D] = sElementalHeroMagmaNeosBigArt,
  [0x059E] = sElementalHeroNebulaNeosBigArt,
  [0x059F] = sElementalHeroStormNeosBigArt,
  [0x05A0] = sGaronithLightswornDragonBigArt,
  [0x05A1] = sGarothLightswornWarriorBigArt,
  [0x05A2] = sGladiatorBeastAlexanderBigArt,
  [0x05A3] = sGladiatorBeastAndabataBigArt,
  [0x05A4] = sGladiatorBeastAndalBigArt,
  [0x05A5] = sGladiatorBeastAttorixBigArt,
  [0x05A6] = sGladiatorBeastAugustusBigArt,
  [0x05A7] = sGladiatorBeastBattleHalberdBigArt,
  [0x05A8] = sGladiatorBeastBestiariBigArt,
  [0x05A9] = sGladiatorBeastDariusBigArt,
  [0x05AA] = sGladiatorBeastDimacariBigArt,
  [0x05AB] = sGladiatorBeastEquesteBigArt,
  [0x05AC] = sGladiatorBeastEssedariiBigArt,
  [0x05AD] = sGladiatorBeastGaiodiazBigArt,
  [0x05AE] = sGladiatorBeastGyzarusBigArt,
  [0x05AF] = sGladiatorBeastHeraklinosBigArt,
  [0x05B0] = sGladiatorBeastHoplomusBigArt,
  [0x05B1] = sGladiatorBeastLaquariBigArt,
  [0x05B2] = sGladiatorBeastMurmilloBigArt,
  [0x05B3] = sGladiatorBeastNerokiusBigArt,
  [0x05B4] = sGladiatorBeastOctaviusBigArt,
  [0x05B5] = sGladiatorBeastRetiariBigArt,
  [0x05B6] = sGladiatorBeastSagittariiBigArt,
  [0x05B7] = sGladiatorBeastSamniteBigArt,
  [0x05B8] = sGladiatorBeastSecutorBigArt,
  [0x05B9] = sGladiatorBeastSpartacusBigArt,
  [0x05BA] = sGladiatorBeastToraxBigArt,
  [0x05BB] = sGladiatorBeastTygeriusBigArt,
  [0x05BC] = sGladiatorBeastWarChariotBigArt,
  [0x05BD] = sGladiatorBeastsBattleArchfiendShieldBigArt,
  [0x05BE] = sGladiatorBeastsBattleGladiusBigArt,
  [0x05BF] = sGladiatorBeastsBattleManicaBigArt,
  [0x05C0] = sGloriousIllusionBigArt,
  [0x05C1] = sInstantNeoSpaceBigArt,
  [0x05C2] = sJainLightswornPaladinBigArt,
  [0x05C3] = sJenisLightswornMenderBigArt,
  [0x05C4] = sKnightOfPentaclesBigArt,
  [0x05C5] = sLightBarrierBigArt,
  [0x05C6] = sLightForceBigArt,
  [0x05C7] = sLightOfDestructionBigArt,
  [0x05C8] = sLightSpiralBigArt,
  [0x05C9] = sLightswornBarrierBigArt,
  [0x05CA] = sLightswornSabreBigArt,
  [0x05CB] = sLuminaLightswornSummonerBigArt,
  [0x05CC] = sLylaLightswornSorceressBigArt,
  [0x05CD] = sMichaelTheArchLightswornBigArt,
  [0x05CE] = sMinervaTheExhaltedLightswornBigArt,
  [0x05CF] = sMiracleContactBigArt,
  [0x05D0] = sMoonTokenBigArt,
  [0x05D1] = sNeoSpaceBigArt,
  [0x05D2] = sNeoSpaceConnectorBigArt,
  [0x05D3] = sNeoSpacianAirHummingbirdBigArt,
  [0x05D4] = sNeoSpacianAquaDolphinBigArt,
  [0x05D5] = sNeoSpacianDarkPantherBigArt,
  [0x05D6] = sNeoSpacianFlareScarabBigArt,
  [0x05D7] = sNeoSpacianGlowMossBigArt,
  [0x05D8] = sNeoSpacianGrandMoleBigArt,
  [0x05D9] = sNexBigArt,
  [0x05DA] = sNextBigArt,
  [0x05DB] = sPentacleOfAceBigArt,
  [0x05DC] = sRaidenHandOfTheLightswornBigArt,
  [0x05DD] = sRealmOfLightBigArt,
  [0x05DE] = sRescueCatBigArt,
  [0x05DF] = sRescueRabbitBigArt,
  [0x05E0] = sReversalOfFateBigArt,
  [0x05E1] = sRinyanLightswornRogueBigArt,
  [0x05E2] = sRykoLightswornHunterBigArt,
  [0x05E3] = sShireLightswornSpiritBigArt,
  [0x05E4] = sSolarRechargeBigArt,
  [0x05E5] = sSuitOfSwordXBigArt,
  [0x05E6] = sThumbsDownBigArt,
  [0x05E7] = sTourOfDoomBigArt,
  [0x05E8] = sTrojanGladiatorBeastBigArt,
  [0x05E9] = sTwlightTwinDragonsBigArt,
  [0x05EA] = sVanquishingLightBigArt,
  [0x05EB] = sWulfLightswornBeastBigArt,
  [0x05EC] = sAllOutAttacksBigArt,
  [0x05ED] = sAncientFairyDragonBigArt,
  [0x05EE] = sAncientGearBigArt,
  [0x05EF] = sAncientGearBeastBigArt,
  [0x05F0] = sAncientGearCannonBigArt,
  [0x05F1] = sAncientGearCastleBigArt,
  [0x05F2] = sAncientGearDrillBigArt,
  [0x05F3] = sAncientGearEngineerBigArt,
  [0x05F4] = sAncientGearExplosiveBigArt,
  [0x05F5] = sAncientGearFactoryBigArt,
  [0x05F6] = sAncientGearFistBigArt,
  [0x05F7] = sAncientGearGadjiltronChimeraBigArt,
  [0x05F8] = sAncientGearGadjiltronDragonBigArt,
  [0x05F9] = sAncientGearGolemBigArt,
  [0x05FA] = sAncientGearKnightBigArt,
  [0x05FB] = sAncientGearSoldierBigArt,
  [0x05FC] = sAncientGearTankBigArt,
  [0x05FD] = sAncientGearWorkshopBigArt,
  [0x05FE] = sAncientLeafBigArt,
  [0x05FF] = sAncientSacredWyvernBigArt,
  [0x0600] = sArcanaKnightJokerBigArt,
  [0x0601] = sArcaneBarrierBigArt,
  [0x0602] = sArmityleTheChaosPhantasmBigArt,
  [0x0603] = sBabycerasaurusBigArt,
  [0x0604] = sBarrierStatueOfTheStormwindsBigArt,
  [0x0605] = sBattleManiaBigArt,
  [0x0606] = sBigEvolutionPillBigArt,
  [0x0607] = sBlackWingedDragonBigArt,
  [0x0608] = sBeastMachineKingBarbarosUrBigArt,
  [0x0609] = sChainStrikeBigArt,
  [0x060A] = sChainSummoningBigArt,
  [0x060B] = sCoralDragonBigArt,
  [0x060C] = sCrimsonBladerBigArt,
  [0x060D] = sCrossDimensonalDuelBigArt,
  [0x060E] = sDarkHorusBigArt,
  [0x060F] = sDarkblazeDragonBigArt,
  [0x0610] = sBootUpSoldierDreadDynamoBigArt,
  [0x0611] = sDamageEqualsReptileBigArt,
  [0x0612] = sDeSynchroBigArt,
  [0x0613] = sDemiseKingOfArmageddonBigArt,
  [0x0614] = sDoubleToolCAndDBigArt,
  [0x0615] = sEndOfTheWorldBigArt,
  [0x0616] = sEvolzarDolkkaBigArt,
  [0x0617] = sExchangeOfTheSpiritBigArt,
  [0x0618] = sFactoryOfOneHundredMachinesBigArt,
  [0x0619] = sFieldBarrierBigArt,
  [0x061A] = sFlameRulerBigArt,
  [0x061B] = sFormulaSynchronBigArt,
  [0x061C] = sFossilExcavationBigArt,
  [0x061D] = sGadgetBoxBigArt,
  [0x061E] = sGeartownBigArt,
  [0x061F] = sGladiatorProvingGroundBigArt,
  [0x0620] = sGrandConvergenceBigArt,
  [0x0621] = sGreatPoseidonBeetleBigArt,
  [0x0622] = sGreenBaboonDefenderOfTheForestBigArt,
  [0x0623] = sGungnirDragonOfTheIceBarrierBigArt,
  [0x0624] = sHeraldOfUlimatenessBigArt,
  [0x0625] = sHonestBigArt,
  [0x0626] = sDragonsMirrorBigArt,
  [0x0627] = sHuntingInstinctBigArt,
  [0x0628] = sIcarusAttackBigArt,
  [0x0629] = sJunkSynchronBigArt,
  [0x062A] = sLevelTuningBigArt,
  [0x062B] = sLeviairTheSeaDragonBigArt,
  [0x062C] = sLifeStreamDragonBigArt,
  [0x062D] = sMacroCosmosBigArt,
  [0x062E] = sMagicalArmShieldBigArt,
  [0x062F] = sMagicalMarionetteBigArt,
  [0x0630] = sMagiciansCircleBigArt,
  [0x0631] = sMagnaDragoBigArt,
  [0x0632] = sMirageDragonBigArt,
  [0x0633] = sMontageDragonBigArt,
  [0x0634] = sMorphtronicAcceleratorBigArt,
  [0x0635] = sMorphtronicBindBigArt,
  [0x0636] = sMorphtronicBoardenBigArt,
  [0x0637] = sMorphtronicBoomboxenBigArt,
  [0x0638] = sMorphtronicCameranBigArt,
  [0x0639] = sMorphtronicCelfonBigArt,
  [0x063A] = sMorphtronicClockenBigArt,
  [0x063B] = sMorphtronicConverterBigArt,
  [0x063C] = sMorphtronicCordBigArt,
  [0x063D] = sMorphtronicDatatronBigArt,
  [0x063E] = sMorphtronicEarfonBigArt,
  [0x063F] = sMorphtronicEngineBigArt,
  [0x0640] = sMorphtronicForcefieldBigArt,
  [0x0641] = sMorphtronicImpactReturnBigArt,
  [0x0642] = sMorphtronicLantronBigArt,
  [0x0643] = sMorphtronicMagnenBigArt,
  [0x0644] = sMorphtronicMagnenBarBigArt,
  [0x0645] = sMorphtronicMapBigArt,
  [0x0646] = sMorphtronicMonitronBigArt,
  [0x0647] = sMorphtronicRadionBigArt,
  [0x0648] = sMorphtronicRemotenBigArt,
  [0x0649] = sMorphtronicRepairUnitBigArt,
  [0x064A] = sMorphtronicRustyEngineBigArt,
  [0x064B] = sMorphtronicScannenBigArt,
  [0x064C] = sMorphtronicScopenBigArt,
  [0x064D] = sMorphtronicSlingenBigArt,
  [0x064E] = sMorphtronicMixupBigArt,
  [0x064F] = sMorphtronicSmartfonBigArt,
  [0x0650] = sMorphtronicStaplenBigArt,
  [0x0651] = sMorphtronicTelefonBigArt,
  [0x0652] = sMorphtronicVacuumenBigArt,
  [0x0653] = sMorphtronicVideonBigArt,
  [0x0654] = sNaturiaBeastBigArt,
  [0x0655] = sNitroWarriorBigArt,
  [0x0656] = sPowerFilterBigArt,
  [0x0657] = sPseudoSpaceBigArt,
  [0x0658] = sRainbowDarkDragonBigArt,
  [0x0659] = sRoadWarriorBigArt,
  [0x065A] = sScrapIronScarecrowBigArt,
  [0x065B] = sSilentMagicianLv4BigArt,
  [0x065C] = sSilentMagicianLv8BigArt,
  [0x065D] = sSpellChronicleBigArt,
  [0x065E] = sSpellGearBigArt,
  [0x065F] = sOverflowingTreasureBigArt,
  [0x0660] = sSpellStrikerBigArt,
  [0x0661] = sTGHyperLibrarianBigArt,
  [0x0662] = sTatsunokoBigArt,
  [0x0663] = sTrishulaDragonOfTheIceBarrierBigArt,
  [0x0664] = sTuningwareBigArt,
  [0x0665] = sTurboBoosterBigArt,
  [0x0666] = sTurboCannonBigArt,
  [0x0667] = sTurboRocketBigArt,
  [0x0668] = sTurboSynchronBigArt,
  [0x0669] = sTyrannoInfinityBigArt,
  [0x066A] = sUltimateAncientGearGolemBigArt,
  [0x066B] = sUltimateTyrannoBigArt,
  [0x066C] = sUnstableEvolutionBigArt,
  [0x066D] = sUrgentTuningBigArt,
  [0x066E] = sWarriorOfAtlantisBigArt,
  [0x066F] = sWaterhazardBigArt,
  [0x0670] = sWeaponChangeBigArt,
  [0x0671] = sWetlandsBigArt,
  [0x0672] = sXSaberAirbellumBigArt,
  [0x0673] = sACatOfIllOmenBigArt,
  [0x0674] = sAmazonessBabyTigerBigArt,
  [0x0675] = sAmazonessPetLigerBigArt,
  [0x0676] = sAmazonessSageBigArt,
  [0x0677] = sAmazonessScoutsBigArt,
  [0x0678] = sAmazonessFightingSpiritBigArt,
  [0x0679] = sAmazonessSpellcasterBigArt,
  [0x067A] = sAnteBigArt,
  [0x067B] = sAquaJetBigArt,
  [0x067C] = sAmazonessTraineeBigArt,
  [0x067D] = sAnOwlOfLuckBigArt,
  [0x067E] = sAtlanteanAttackSquadBigArt,
  [0x067F] = sAtlanteanDragoonsBigArt,
  [0x0680] = sAtlanteanHeavyInfantryBigArt,
  [0x0681] = sAtlanteanMarksmanBigArt,
  [0x0682] = sBeastKingBarbarosBigArt,
  [0x0683] = sChainsawInsectBigArt,
  [0x0684] = sCharmOfShabtiBigArt,
  [0x0685] = sBazooTheSoulEaterBigArt,
  [0x0686] = sDoubleCycloneBigArt,
  [0x0687] = sForbiddenChaliceBigArt,
  [0x0688] = sForbiddenDressBigArt,
  [0x0689] = sForbiddenLanceBigArt,
  [0x068A] = sDramaticRescueBigArt,
  [0x068B] = sForgottenTempleOfTheDeepBigArt,
  [0x068C] = sClearViceDragonBigArt,
  [0x068D] = sCyberneticMagicianBigArt,
  [0x068E] = sDarklordDesireBigArt,
  [0x068F] = sDeepSeaDivaBigArt,
  [0x0690] = sEnragedBattleOxBigArt,
  [0x0691] = sFogKingBigArt,
  [0x0692] = sGagagigoTheRisenBigArt,
  [0x0693] = sGoldenHomunculusBigArt,
  [0x0694] = sFusilierDragonTheDualModeBeastBigArt,
  [0x0695] = sGravekeepersCannonholderBigArt,
  [0x0696] = sGravekeepersChiefBigArt,
  [0x0697] = sGravekeepersCommandantBigArt,
  [0x0698] = sGravekeepersCurseBigArt,
  [0x0699] = sGravekeepersDescendantBigArt,
  [0x069A] = sGravekeepersGuardBigArt,
  [0x069B] = sGravekeepersInscriptionBigArt,
  [0x069C] = sGravekeepersPriestessBigArt,
  [0x069D] = sGravekeepersRecruiterBigArt,
  [0x069E] = sGravekeepersShamanBigArt,
  [0x069F] = sGravekeepersSpearSoldierBigArt,
  [0x06A0] = sGravekeepersSpyBigArt,
  [0x06A1] = sGravekeepersSteleBigArt,
  [0x06A2] = sGravekeepersTrapBigArt,
  [0x06A3] = sGravekeepersVassalBigArt,
  [0x06A4] = sHalfCounterBigArt,
  [0x06A5] = sInfectedMailBigArt,
  [0x06A6] = sInfernoFireBlastBigArt,
  [0x06A7] = sInfernoTempestBigArt,
  [0x06A8] = sLemuriaTheForgottenCityBigArt,
  [0x06A9] = sHeliosDuoMegistusBigArt,
  [0x06AA] = sHeliosThePrimordialSunBigArt,
  [0x06AB] = sHeliosTriceMegistusBigArt,
  [0x06AC] = sLadyOfDBigArt,
  [0x06AD] = sLevelEaterBigArt,
  [0x06AE] = sLightrayDaedalusBigArt,
  [0x06AF] = sLightrayGearfriedBigArt,
  [0x06B0] = sGravekeepersVisionaryBigArt,
  [0x06B1] = sGravekeepersWatcherBigArt,
  [0x06B2] = sMasterHyperionBigArt,
  [0x06B3] = sMezukiBigArt,
  [0x06B4] = sNecrofaceBigArt,
  [0x06B5] = sMorayOfGreedBigArt,
  [0x06B6] = sOilBigArt,
  [0x06B7] = sOneDayOfPeaceBigArt,
  [0x06B8] = sPotOfAvariceBigArt,
  [0x06B9] = sReasoningBigArt,
  [0x06BA] = sNumber39UtopiaBigArt,
  [0x06BB] = sOceanDragonLordNeoDaedalusBigArt,
  [0x06BC] = sPoseidraTheAtlanteanDragonBigArt,
  [0x06BD] = sMaxxCBigArt,
  [0x06BE] = sObliterateBlazeBigArt,
  [0x06BF] = sQueensPawnBigArt,
  [0x06C0] = sRiteOfSpiritBigArt,
  [0x06C1] = sSoulLevyBigArt,
  [0x06C2] = sRoyalTributeBigArt,
  [0x06C3] = sSalvageBigArt,
  [0x06C4] = sShardOfGreedBigArt,
  [0x06C5] = sSurfaceBigArt,
  [0x06C6] = sSilentSwordsmanLv3BigArt,
  [0x06C7] = sSilentSwordsmanLv5BigArt,
  [0x06C8] = sSilentSwordsmanLv7BigArt,
  [0x06C9] = sSoulAbsorbingBoneTowerBigArt,
  [0x06CA] = sSpinedGillmanBigArt,
  [0x06CB] = sSubstitoadBigArt,
  [0x06CC] = sTheAgentOfDestructionVenusBigArt,
  [0x06CD] = sTheAgentOfEntropyUranusBigArt,
  [0x06CE] = sTheAgentOfMiraclesJupiterBigArt,
  [0x06CF] = sTheSacredWatersInTheSkyBigArt,
  [0x06D0] = sTwisterBigArt,
  [0x06D1] = sTheCalculatorBigArt,
  [0x06D2] = sThunderEndDragonBigArt,
  [0x06D3] = sTreebornFrogBigArt,
  [0x06D4] = sTroopDragonBigArt,
  [0x06D5] = sTualatinBigArt,
  [0x06D6] = sVictoriaBigArt,
  [0x06D7] = sWarmWormBigArt,
  [0x06D8] = sWhiteHornedDragonBigArt,
  [0x06D9] = sZeradiasHeraldOfHeavenBigArt,
  [0x06DA] = sTheAgentOfMysteruEarthBigArt,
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
  [0x0326] = sCardOfSanctityBigPalette,
  [0x0327] = sShieldAndSwordBigPalette,
  [0x0328] = sChainEnergyBigPalette,
  [0x0329] = sSpellCancellerBigPalette,
  [0x032A] = sExchangeBigPalette,
  [0x032B] = sCopycatBigPalette,
  [0x032C] = sMagePowerBigPalette,
  [0x032D] = sKaibamanBigPalette,
  [0x032E] = sUltimateOfferingBigPalette,
  [0x032F] = sUnitedWeStandBigPalette,
  [0x0330] = sWaveMotionCannonBigPalette,
  [0x0331] = sStJoanBigPalette,
  [0x0332] = sPyramidOfLightBigPalette,
  [0x0333] = sSoulExchangeBigPalette,
  [0x0334] = sMysticalSpaceTyphoonBigPalette,
  [0x0335] = sRareMetalDragonBigPalette,
  [0x0336] = sDoubleSummonBigPalette,
  [0x0337] = sObnoxiousCelticGuardianBigPalette,
  [0x0338] = sMaskOfRestrictBigPalette,
  [0x0339] = sFairyBoxBigPalette,
  [0x033A] = sCostDownBigPalette,
  [0x033B] = sAncientRulesBigPalette,
  [0x033C] = sMagicJammerBigPalette,
  [0x033D] = sSealOfOrichalcosBigPalette,
  [0x033E] = sFamiliarKnightBigPalette,
  [0x033F] = sRiryokuBigPalette,
  [0x0340] = sSpearDragonBigPalette,
  [0x0341] = sSagesStoneBigPalette,
  [0x0342] = sBowganianBigPalette,
  [0x0343] = sDarkMagicCurtainBigPalette,
  [0x0344] = sCatsEarTribeBigPalette,
  [0x0345] = sCureMermaidBigPalette,
  [0x0346] = sDesKoalaBigPalette,
  [0x0347] = sSkillDrainBigPalette,
  [0x0348] = sGuardianTreasureBigPalette,
  [0x0349] = sJarOfGreedBigPalette,
  [0x034A] = sMadSwordBeastBigPalette,
  [0x034B] = sOjamaTrioBigPalette,
  [0x034C] = sLusterDragonBigPalette,
  [0x034D] = sMysticalShineBallBigPalette,
  [0x034E] = sGoblinThiefBigPalette,
  [0x034F] = sHayabusaKnightBigPalette,
  [0x0350] = sMagicCylinderBigPalette,
  [0x0351] = sBlockAttackBigPalette,
  [0x0352] = sDelinquentDuoBigPalette,
  [0x0353] = sDrainingShieldBigPalette,
  [0x0354] = sMeteorOfDestructionBigPalette,
  [0x0355] = sTollBigPalette,
  [0x0356] = sRainOfMercyBigPalette,
  [0x0357] = sSolarFlareDragonBigPalette,
  [0x0358] = sYataGarasuBigPalette,
  [0x0359] = sUpstartGoblinBigPalette,
  [0x035A] = sNegateAttackBigPalette,
  [0x035B] = sReloadBigPalette,
  [0x035C] = sMaraudingCaptainBigPalette,
  [0x035D] = sSecretBarrelBigPalette,
  [0x035E] = sRobbinGoblinBigPalette,
  [0x035F] = sRobbinZombieBigPalette,
  [0x0360] = sCallOfTheHauntedBigPalette,
  [0x0361] = sKaiserGliderBigPalette,
  [0x0362] = sPiranhaArmyBigPalette,
  [0x0363] = sMoisterCreatureBigPalette,
  [0x0364] = sWhiteMagicianPikeruBigPalette,
  [0x0365] = sEbonMagicianCurranBigPalette,
  [0x0366] = sWeatherReportBigPalette,
  [0x0367] = sWarriorOfZeraBigPalette,
  [0x0368] = sTimeSealBigPalette,
  [0x0369] = sThousandEnergyBigPalette,
  [0x036A] = sTheDarkDoorBigPalette,
  [0x036B] = sSwiftGaiaTheFierceKnightBigPalette,
  [0x036C] = sSelfDestructButtonBigPalette,
  [0x036D] = sSkullInvitationBigPalette,
  [0x036E] = sNightmareHorseBigPalette,
  [0x036F] = sVampireBabyBigPalette,
  [0x0370] = sTheForcefulSentryBigPalette,
  [0x0371] = sTerrorkingSalmonBigPalette,
  [0x0372] = sSasukeSamuraiBigPalette,
  [0x0373] = sMaryokutaiBigPalette,
  [0x0374] = sMermaidKnightBigPalette,
  [0x0375] = sMefistTheInfernalGeneralBigPalette,
  [0x0376] = sGuardianAngelJoanBigPalette,
  [0x0377] = sPetenTheDarkClownBigPalette,
  [0x0378] = sLimiterRemovalBigPalette,
  [0x0379] = sJustDesertsBigPalette,
  [0x037A] = sGilasaurusBigPalette,
  [0x037B] = sGravityBindBigPalette,
  [0x037C] = sGiftOfTheMysticalElfBigPalette,
  [0x037D] = sRecklessGreedBigPalette,
  [0x037E] = sAirknightParshathBigPalette,
  [0x037F] = sAmphibiousBugrothMk3BigPalette,
  [0x0380] = sBlackTyrannoBigPalette,
  [0x0381] = sTheAgentOfCreationVenusBigPalette,
  [0x0382] = sBlastingTheRuinsBigPalette,
  [0x0383] = sCurseOfDarknessBigPalette,
  [0x0384] = sCoffinSellerBigPalette,
  [0x0385] = sCardDestructionBigPalette,
  [0x0386] = sDarkRoomOfNightmareBigPalette,
  [0x0387] = sDarkDriceratopsBigPalette,
  [0x0388] = sGracefulCharityBigPalette,
  [0x0389] = sGreatMajuGarzettBigPalette,
  [0x038A] = sTrianglePowerBigPalette,
  [0x038B] = sTwinSwordsOfFlashingLightTryceBigPalette,
  [0x038C] = sThousandKnivesBigPalette,
  [0x038D] = sSoulTakerBigPalette,
  [0x038E] = sSolarRayBigPalette,
  [0x038F] = sSolemnWishesBigPalette,
  [0x0390] = sStealthBirdBigPalette,
  [0x0391] = sNeedleBurrowerBigPalette,
  [0x0392] = sKa2DesScissorsBigPalette,
  [0x0393] = sImperialOrderBigPalette,
  [0x0394] = sGrenMajuDaEizaBigPalette,
  [0x0395] = sRoyalDecreeBigPalette,
  [0x0396] = sReaperOnTheNightmareBigPalette,
  [0x0397] = sNegativeEnergyBigPalette,
  [0x0398] = sMatazaTheZapperBigPalette,
  [0x0399] = sDoubleCostonBigPalette,
  [0x039A] = sPreciousCardsFromBeyondBigPalette,
  [0x039B] = sTyrantDragonBigPalette,
  [0x039C] = sFinalCountdownBigPalette,
  [0x039D] = sAbsorbingKidFromTheSkyBigPalette,
  [0x039E] = sArsenalBugBigPalette,
  [0x039F] = sBurningLandBigPalette,
  [0x03A0] = sBattleFootballerBigPalette,
  [0x03A1] = sDancingFairyBigPalette,
  [0x03A2] = sSpiritOfTheBreezeBigPalette,
  [0x03A3] = sDropOffBigPalette,
  [0x03A4] = sGoblinKingBigPalette,
  [0x03A5] = sGranadoraBigPalette,
  [0x03A6] = sHyperHammerheadBigPalette,
  [0x03A7] = sGyakuGirePandaBigPalette,
  [0x03A8] = sGracefulDiceBigPalette,
  [0x03A9] = sBerserkGorillaBigPalette,
  [0x03AA] = sChaosGreedBigPalette,
  [0x03AB] = sBookOfMoonBigPalette,
  [0x03AC] = sBurningAlgaeBigPalette,
  [0x03AD] = sDarklordMarieBigPalette,
  [0x03AE] = sFenrirBigPalette,
  [0x03AF] = sMagicalMerchantBigPalette,
  [0x03B0] = sRaregoldArmorBigPalette,
  [0x03B1] = sSpiritReaperBigPalette,
  [0x03B2] = sThunderCrashBigPalette,
  [0x03B3] = sTorpedoFishBigPalette,
  [0x03B4] = sSevenToolsOfTheBanditBigPalette,
  [0x03B5] = sRivalryOfWarlordsBigPalette,
  [0x03B6] = sRingOfDestructionBigPalette,
  [0x03B7] = sSasukeSamurai2BigPalette,
  [0x03B8] = sSasukeSamurai3BigPalette,
  [0x03B9] = sServantOfCatabolismBigPalette,
  [0x03BA] = sManThroTroBigPalette,
  [0x03BB] = sLevelLimitAreaBBigPalette,
  [0x03BC] = sSpiritRyuBigPalette,
  [0x03BD] = sAmazonessTigerBigPalette,
  [0x03BE] = sBlastHeldByATributeBigPalette,
  [0x03BF] = sDDWarriorBigPalette,
  [0x03C0] = sConfiscationBigPalette,
  [0x03C1] = sBreakerTheMagicalWarriorBigPalette,
  [0x03C2] = sDesKangarooBigPalette,
  [0x03C3] = sDrillagoBigPalette,
  [0x03C4] = sDarkSnakeSyndromeBigPalette,
  [0x03C5] = sJarRobberBigPalette,
  [0x03C6] = sGravekeepersServantBigPalette,
  [0x03C7] = sDiceJarBigPalette,
  [0x03C8] = sKnightsTitleBigPalette,
  [0x03C9] = sJowlsOfDarkDemiseBigPalette,
  [0x03CA] = sKishidoSpiritBigPalette,
  [0x03CB] = sPossessedDarkSoulBigPalette,
  [0x03CC] = sRoyalKnightBigPalette,
  [0x03CD] = sTheThingInTheCraterBigPalette,
  [0x03CE] = sCreatureSwapBigPalette,
  [0x03CF] = sLesserFiendBigPalette,
  [0x03D0] = sSpiritOfThePotOfGreedBigPalette,
  [0x03D1] = sZaborgTheThunderMonarchBigPalette,
  [0x03D2] = sBottomlessShiftingSandBigPalette,
  [0x03D3] = sFirePrincessBigPalette,
  [0x03D4] = sInvaderOfTheThroneBigPalette,
  [0x03D5] = sTheFluteOfSummoningDragonBigPalette,
  [0x03D6] = sSpiritCallerBigPalette,
  [0x03D7] = sVengefulBogSpiritBigPalette,
  [0x03D8] = sWallOfRevealingLightBigPalette,
  [0x03D9] = sWorldSuppressionBigPalette,
  [0x03DA] = sRyuKishinClownBigPalette,
  [0x03DB] = sDarkDustSpiritBigPalette,
  [0x03DC] = sGhostKnightOfJackalBigPalette,
  [0x03DD] = sKaiserColosseumBigPalette,
  [0x03DE] = sNightmareWheelBigPalette,
  [0x03DF] = sMirrorWallBigPalette,
  [0x03E0] = sMajuGarzettBigPalette,
  [0x03E1] = sDustTornadoBigPalette,
  [0x03E2] = sEctoplasmerBigPalette,
  [0x03E3] = sLeviaDragonDaedalusBigPalette,
  [0x03E4] = sThebanNightmareBigPalette,
  [0x03E5] = sBigBangShotBigPalette,
  [0x03E6] = sPolymerizationBigPalette,
  [0x03E7] = sCyberDragonBigPalette,
  [0x03E8] = sCyberTwinDragonBigPalette,
  [0x03E9] = sCyberEndDragonBigPalette,
  [0x03EA] = sCaiusTheShadowMonarchBigPalette,
  [0x03EB] = sMobiusTheFrostMonarchBigPalette,
  [0x03EC] = sProtoCyberDragonBigPalette,
  [0x03ED] = sAmazonessArcherBigPalette,
  [0x03EE] = sElementalHeroAvianBigPalette,
  [0x03EF] = sElementalHeroBurstinatrixBigPalette,
  [0x03F0] = sElementalHeroSparkmanBigPalette,
  [0x03F1] = sElementalHeroBubblemanBigPalette,
  [0x03F2] = sElementalHeroWildheartBigPalette,
  [0x03F3] = sElementalHeroBladedgeBigPalette,
  [0x03F4] = sElementalHeroClaymanBigPalette,
  [0x03F5] = sElementalHeroMudballmanBigPalette,
  [0x03F6] = sHarpieLady1BigPalette,
  [0x03F7] = sHarpieLady2BigPalette,
  [0x03F8] = sHarpieLady3BigPalette,
  [0x03F9] = sSpellEconomicsBigPalette,
  [0x03FA] = sTheSanctuaryInTheSkyBigPalette,
  [0x03FB] = sMirrorForceBigPalette,
  [0x03FC] = sLevelLimitAreaABigPalette,
  [0x03FD] = sBlowbackDragonBigPalette,
  [0x03FE] = sChaosCommandMagicianBigPalette,
  [0x03FF] = sBookOfLifeBigPalette,
  [0x0400] = sBookOfTaiyouBigPalette,
  [0x0401] = sDeFusionBigPalette,
  [0x0402] = sDiffusionWaveMotionBigPalette,
  [0x0403] = sAutonomousActionUnitBigPalette,
  [0x0404] = sElementalHeroRampartBlasterBigPalette,
  [0x0405] = sALegendaryOceanBigPalette,
  [0x0406] = sDarkMagicianOfChaosBigPalette,
  [0x0407] = sDedicationThroughLightAndDarknessBigPalette,
  [0x0408] = sElementalHeroSteamHealerBigPalette,
  [0x0409] = sElementalHeroPhoenixEnforcerBigPalette,
  [0x040A] = sElementalHeroShiningPhoenixEnforcerBigPalette,
  [0x040B] = sElementalHeroFlameWingmanBigPalette,
  [0x040C] = sElementalHeroShiningFlareWingmanBigPalette,
  [0x040D] = sElementalHeroTempestBigPalette,
  [0x040E] = sElementalHeroWildedgeBigPalette,
  [0x040F] = sElementalHeroThunderGiantBigPalette,
  [0x0410] = sElementalHeroMarinerBigPalette,
  [0x0411] = sElementalHeroElectrumBigPalette,
  [0x0412] = sElementalHeroNecroshadeBigPalette,
  [0x0413] = sMiracleFusionBigPalette,
  [0x0414] = sTheAgentOfForceMarsBigPalette,
  [0x0415] = sChaosEmperorDragonEnvoyOfTheEndBigPalette,
  [0x0416] = sBlackLusterSoldierEnvoyOfTheBeginningBigPalette,
  [0x0417] = sElementalHeroNeosBigPalette,
  [0x0418] = sElementalHeroWoodsmanBigPalette,
  [0x0419] = sElementalHeroOceanBigPalette,
  [0x041A] = sElementalHeroHeatBigPalette,
  [0x041B] = sElementalHeroLadyHeatBigPalette,
  [0x041C] = sElementalHeroNeosAliusBigPalette,
  [0x041D] = sElementalHeroGreatTornadoBigPalette,
  [0x041E] = sElementalHeroTerraFirmaBigPalette,
  [0x041F] = sElementalHeroKnospeBigPalette,
  [0x0420] = sElementalHeroPoisonRoseBigPalette,
  [0x0421] = sElementalHeroAbsoluteZeroBigPalette,
  [0x0422] = sElementalHeroWildWingmanBigPalette,
  [0x0423] = sElementalHeroVolticBigPalette,
  [0x0424] = sElementalHeroFlashBigPalette,
  [0x0425] = sElementalHeroGaiaBigPalette,
  [0x0426] = sElementalHeroEscuridaoBigPalette,
  [0x0427] = sElementalHeroTheShiningBigPalette,
  [0x0428] = sElementalHeroInfernoBigPalette,
  [0x0429] = sElementalHeroNecroidShamanBigPalette,
  [0x042A] = sElementalHeroPlasmaViceBigPalette,
  [0x042B] = sFusionRecoveryBigPalette,
  [0x042C] = sSkyscraperBigPalette,
  [0x042D] = sHHeatedHeartBigPalette,
  [0x042E] = sEEmergencyCallBigPalette,
  [0x042F] = sRRighteousJusticeBigPalette,
  [0x0430] = sOOversoulBigPalette,
  [0x0431] = sFutureFusionBigPalette,
  [0x0432] = sElementalHeroCaptainGoldBigPalette,
  [0x0433] = sElementalHeroIceEdgeBigPalette,
  [0x0434] = sElementalHeroBlazemanBigPalette,
  [0x0435] = sElementalHeroStratosBigPalette,
  [0x0436] = sChimeratechOverdragonBigPalette,
  [0x0437] = sCyberneticFusionSupportBigPalette,
  [0x0438] = sOverloadFusionBigPalette,
  [0x0439] = sPowerBondBigPalette,
  [0x043A] = sFusionSageBigPalette,
  [0x043B] = sTheTyrantNeptuneBigPalette,
  [0x043C] = sTheSplendidVenusBigPalette,
  [0x043D] = sTheBigSaturnBigPalette,
  [0x043E] = sTheTripperMercuryBigPalette,
  [0x043F] = sTheGrandJupiterBigPalette,
  [0x0440] = sTheDespairUranusBigPalette,
  [0x0441] = sTheBlazingMarsBigPalette,
  [0x0442] = sTheSuppressionPlutoBigPalette,
  [0x0443] = sTheSupremacySunBigPalette,
  [0x0444] = sMightyAngelVirchBigPalette,
  [0x0445] = sTinyAngelBigPalette,
  [0x0446] = sZerielBigPalette,
  [0x0447] = sShatielBigPalette,
  [0x0448] = sSeraphimBlasterBigPalette,
  [0x0449] = sIofielBigPalette,
  [0x044A] = sArchlordKristyaBigPalette,
  [0x044B] = sTethysGoddessOfLightBigPalette,
  [0x044C] = sAthenaBigPalette,
  [0x044D] = sValhallaHallOfTheFallenBigPalette,
  [0x044E] = sAngelsTearBigPalette,
  [0x044F] = sDivineSanctuaryBigPalette,
  [0x0450] = sCourtOfJusticeBigPalette,
  [0x0451] = sHecatriceBigPalette,
  [0x0452] = sPrematureBurialBigPalette,
  [0x0453] = sYubelBigPalette,
  [0x0454] = sYubelTerrorIncarnateBigPalette,
  [0x0455] = sYubelTheUltimateNightmareBigPalette,
  [0x0456] = sTheTrickyBigPalette,
  [0x0457] = sTheWickedDreadrootBigPalette,
  [0x0458] = sTheWickedEraserBigPalette,
  [0x0459] = sTheWickedAvatarBigPalette,
  [0x045A] = sTributeDollBigPalette,
  [0x045B] = sTradeInBigPalette,
  [0x045C] = sCyberBarrierDragonBigPalette,
  [0x045D] = sCyberLaserDragonBigPalette,
  [0x045E] = sDarkEndDragonBigPalette,
  [0x045F] = sLightEndDragonBigPalette,
  [0x0460] = sDarkArmedDragonBigPalette,
  [0x0461] = sAHeroEmergesBigPalette,
  [0x0462] = sAHeroLivesBigPalette,
  [0x0463] = sAWingbeatOfGiantDragonBigPalette,
  [0x0464] = sAllureOfDarknessBigPalette,
  [0x0465] = sAndroSphinxBigPalette,
  [0x0466] = sAntiSpellFragranceBigPalette,
  [0x0467] = sAppropriateBigPalette,
  [0x0468] = sAttackGuidanceArmorBigPalette,
  [0x0469] = sAttackReflectorUnitBigPalette,
  [0x046A] = sBackupSquadBigPalette,
  [0x046B] = sArmageddonKnightBigPalette,
  [0x046C] = sArmedDragonLv3BigPalette,
  [0x046D] = sArmedDragonLv5BigPalette,
  [0x046E] = sArmedDragonLv7BigPalette,
  [0x046F] = sArmedDragonLv10BigPalette,
  [0x0470] = sAttackAndReceiveBigPalette,
  [0x0471] = sBackfireBigPalette,
  [0x0472] = sHamonLordOfStrikingThunderBigPalette,
  [0x0473] = sUriaLordOfSearingFlamesBigPalette,
  [0x0474] = sRavielLordOfPhantasmsBigPalette,
  [0x0475] = sBerserkerSoulBigPalette,
  [0x0476] = sBirdfaceBigPalette,
  [0x0477] = sBubbleBlasterBigPalette,
  [0x0478] = sBurdenOfTheMightyBigPalette,
  [0x0479] = sCallOfTheMummyBigPalette,
  [0x047A] = sCannonballSpearShellfishBigPalette,
  [0x047B] = sCelestialSwordEatosBigPalette,
  [0x047C] = sChickenGameBigPalette,
  [0x047D] = sChimeratechFortressDragonBigPalette,
  [0x047E] = sClockTowerPrisonBigPalette,
  [0x047F] = sColdWaveBigPalette,
  [0x0480] = sContinuousDestructionPunchBigPalette,
  [0x0481] = sCyberKirinBigPalette,
  [0x0482] = sCyberPhoenixBigPalette,
  [0x0483] = sCyberValleyBigPalette,
  [0x0484] = sCyberneticZoneBigPalette,
  [0x0485] = sDTacticsBigPalette,
  [0x0486] = sDTimeBigPalette,
  [0x0487] = sDamagePolarizerBigPalette,
  [0x0488] = sDBurstBigPalette,
  [0x0489] = sDForceBigPalette,
  [0x048A] = sDarkBladeTheDragonKnightBigPalette,
  [0x048B] = sDarkGrepherBigPalette,
  [0x048C] = sDarklordNurseReficuleBigPalette,
  [0x048D] = sDarknessNeosphereBigPalette,
  [0x048E] = sDarkCityAtMidnightBigPalette,
  [0x048F] = sDecoyDragonBigPalette,
  [0x0490] = sDesCounterblowBigPalette,
  [0x0491] = sDespairFromTheDarkBigPalette,
  [0x0492] = sDestinyDrawBigPalette,
  [0x0493] = sDestinyEndDragoonBigPalette,
  [0x0494] = sDestinyHeroCaptainTenaciousBigPalette,
  [0x0495] = sDestinyHeroDasherBigPalette,
  [0x0496] = sDestinyHeroDefenderBigPalette,
  [0x0497] = sDestinyHeroDiamondDudeBigPalette,
  [0x0498] = sDestinyHeroDiskCommanderBigPalette,
  [0x0499] = sDestinyHeroDogmaBigPalette,
  [0x049A] = sDestinyHeroDoomLordBigPalette,
  [0x049B] = sDestinyHeroDoubleDudeBigPalette,
  [0x049C] = sDestinyHeroDrawhandBigPalette,
  [0x049D] = sDestinyHeroDreadServantBigPalette,
  [0x049E] = sDestinyHeroDreadmasterBigPalette,
  [0x049F] = sDestinyHeroDreamerBigPalette,
  [0x04A0] = sDestinyHeroDynatagBigPalette,
  [0x04A1] = sDestinyHeroFearMongerBigPalette,
  [0x04A2] = sDestinyHeroMaliciousBigPalette,
  [0x04A3] = sDestinyHeroPlasmaBigPalette,
  [0x04A4] = sDifferentDimensionCapsuleBigPalette,
  [0x04A5] = sDimensionFusionBigPalette,
  [0x04A6] = sDivineSerpentGehBigPalette,
  [0x04A7] = sDonZaloogBigPalette,
  [0x04A8] = sDoubleSpellBigPalette,
  [0x04A9] = sDragonSRageBigPalette,
  [0x04AA] = sDoctorDBigPalette,
  [0x04AB] = sDoppelgangerBigPalette,
  [0x04AC] = sEmergencyProvisionsBigPalette,
  [0x04AD] = 0,
  [0x04AE] = sFatalAbacusBigPalette,
  [0x04AF] = sFelgrandDragonBigPalette,
  [0x04B0] = sFiresOfDoomsdayBigPalette,
  [0x04B1] = sForcedRequisitionBigPalette,
  [0x04B2] = sDrainTimeBigPalette,
  [0x04B3] = sFieldsSanctuaryBigPalette,
  [0x04B4] = sFusionGateBigPalette,
  [0x04B5] = sGiftCardBigPalette,
  [0x04B6] = sGoddessBowBigPalette,
  [0x04B7] = sGorzTheEmissaryOfDarknessBigPalette,
  [0x04B8] = sGranmargTheRockMonarchBigPalette,
  [0x04B9] = sGreenGadgetBigPalette,
  [0x04BA] = sGroundCollapseBigPalette,
  [0x04BB] = sHeroFlashBigPalette,
  [0x04BC] = sInsectImitationBigPalette,
  [0x04BD] = sInstantFusionBigPalette,
  [0x04BE] = sGuardianEatosBigPalette,
  [0x04BF] = sHeraldOfCreationBigPalette,
  [0x04C0] = sHolactieTheCreatorOfLightBigPalette,
  [0x04C1] = sHorusTheBlackFlameDragonLv8BigPalette,
  [0x04C2] = sHorusTheBlackFlameDragonLv4BigPalette,
  [0x04C3] = sHorusTheBlackFlameDragonLv6BigPalette,
  [0x04C4] = sJowgenTheSpiritualistBigPalette,
  [0x04C5] = sJudgmentDragonBigPalette,
  [0x04C6] = sKingDragunBigPalette,
  [0x04C7] = sKingOfTheSwampBigPalette,
  [0x04C8] = sKuribanditBigPalette,
  [0x04C9] = sLastTurnBigPalette,
  [0x04CA] = sLegendaryFlameLordBigPalette,
  [0x04CB] = sKingTigerWanghuBigPalette,
  [0x04CC] = sLekungaBigPalette,
  [0x04CD] = sLightAndDarknessDragonBigPalette,
  [0x04CE] = sMagicalDimensionBigPalette,
  [0x04CF] = sMagicalHatsBigPalette,
  [0x04D0] = sMagicalPlantMandragolaBigPalette,
  [0x04D1] = sMagicalScientistBigPalette,
  [0x04D2] = sMagicalStoneExcavationBigPalette,
  [0x04D3] = sMajesticMechGoryuBigPalette,
  [0x04D4] = sManjuOfTheTenThousandHandsBigPalette,
  [0x04D5] = sMarshmallonBigPalette,
  [0x04D6] = sMaskOfDispelBigPalette,
  [0x04D7] = sMaskOfTheAccursedBigPalette,
  [0x04D8] = sMausoleumOfTheEmperorBigPalette,
  [0x04D9] = sMazeraDevilleBigPalette,
  [0x04DA] = sMetamorphosisBigPalette,
  [0x04DB] = sMeteorainBigPalette,
  [0x04DC] = sMirageOfNightmareBigPalette,
  [0x04DD] = sMoltenZombieBigPalette,
  [0x04DE] = sMonsterGateBigPalette,
  [0x04DF] = sMonsterRecoveryBigPalette,
  [0x04E0] = sMoraleBoostBigPalette,
  [0x04E1] = sMucusYolkBigPalette,
  [0x04E2] = sMystikWokBigPalette,
  [0x04E3] = sNecrovalleyBigPalette,
  [0x04E4] = sNeedleWallBigPalette,
  [0x04E5] = sNeosWisemanBigPalette,
  [0x04E6] = sNuminousHealerBigPalette,
  [0x04E7] = sOjamaKingBigPalette,
  [0x04E8] = sOverDestinyBigPalette,
  [0x04E9] = sPainfulChoiceBigPalette,
  [0x04EA] = sPandemoniumBigPalette,
  [0x04EB] = sPhotonGeneratorUnitBigPalette,
  [0x04EC] = sPoisonOfTheOldManBigPalette,
  [0x04ED] = sProtectorOfTheSanctuaryBigPalette,
  [0x04EE] = sRaigekiBreakBigPalette,
  [0x04EF] = sProphecyBigPalette,
  [0x04F0] = sReaperScytheDreadscytheBigPalette,
  [0x04F1] = sRedEyesDarknessMetalDragonBigPalette,
  [0x04F2] = sRedGadgetBigPalette,
  [0x04F3] = sRelaySoulBigPalette,
  [0x04F4] = sReverseOfReverseBigPalette,
  [0x04F5] = sRocketHermosCannonBigPalette,
  [0x04F6] = sRopeOfLifeBigPalette,
  [0x04F7] = sRoyalMagicalLibraryBigPalette,
  [0x04F8] = sScapegoatBigPalette,
  [0x04F9] = sSecondCoinTossBigPalette,
  [0x04FA] = sSecretVillageOfTheSpellcastersBigPalette,
  [0x04FB] = sShareThePainBigPalette,
  [0x04FC] = sSixthSenseBigPalette,
  [0x04FD] = sSkilledDarkMagicianBigPalette,
  [0x04FE] = sSkilledWhiteMagicianBigPalette,
  [0x04FF] = sSolemnJudgmentBigPalette,
  [0x0500] = sSparkBlasterBigPalette,
  [0x0501] = sSkyscraper2HeroCityBigPalette,
  [0x0502] = sSpellAbsorptionBigPalette,
  [0x0503] = sSphinxTeleiaBigPalette,
  [0x0504] = sStatueOfTheWickedBigPalette,
  [0x0505] = sStaunchDefenderBigPalette,
  [0x0506] = sStrayLambsBigPalette,
  [0x0507] = sStrongholdTheMovingFortressBigPalette,
  [0x0508] = sSummonerMonkBigPalette,
  [0x0509] = sSummonerOfIllusionsBigPalette,
  [0x050A] = sSuperPolymerizationBigPalette,
  [0x050B] = sTerraformingBigPalette,
  [0x050C] = sTheAForcesBigPalette,
  [0x050D] = sTheAgentOfJudgmentSaturnBigPalette,
  [0x050E] = sTheAgentOfWisdomMercuryBigPalette,
  [0x050F] = sTheClawOfHermosBigPalette,
  [0x0510] = sTheCreatorBigPalette,
  [0x0511] = sTheCreatorIncarnateBigPalette,
  [0x0512] = sTheEyeOfTimaeusBigPalette,
  [0x0513] = sTheFangOfCritiasBigPalette,
  [0x0514] = sTheLawOfTheNormalBigPalette,
  [0x0515] = sTheLegendaryExodiaIncarnateBigPalette,
  [0x0516] = sTheShallowGraveBigPalette,
  [0x0517] = sTheinenTheGreatSphinxBigPalette,
  [0x0518] = sThestalosTheFirestormMonarchBigPalette,
  [0x0519] = sTornadoWallBigPalette,
  [0x051A] = sToonWorldBigPalette,
  [0x051B] = sTornadoBirdBigPalette,
  [0x051C] = sTrapDustshootBigPalette,
  [0x051D] = sUltimateObedientFiendBigPalette,
  [0x051E] = sWataponBigPalette,
  [0x051F] = sWhiteDragonRitualBigPalette,
  [0x0520] = sWildNaturesReleaseBigPalette,
  [0x0521] = sWoughtweilerBigPalette,
  [0x0522] = sYellowGadgetBigPalette,
  [0x0523] = sAlluringMirrorSplitBigPalette,
  [0x0524] = sArcaniteMagicianBigPalette,
  [0x0525] = sArmoryArmBigPalette,
  [0x0526] = sAttackPheromonesBigPalette,
  [0x0527] = sBlackRoseDragonBigPalette,
  [0x0528] = sBlessedWindsBigPalette,
  [0x0529] = sBrionacDragonOfTheIceBarrierBigPalette,
  [0x052A] = sChainMaterialBigPalette,
  [0x052B] = sColossalFighterBigPalette,
  [0x052C] = sCupOfAceBigPalette,
  [0x052D] = sDamageReptileBigPalette,
  [0x052E] = sDarkContactBigPalette,
  [0x052F] = sDarkFusionBigPalette,
  [0x0530] = sDarkMagicAttackBigPalette,
  [0x0531] = sDarkStrikeFighterBigPalette,
  [0x0532] = sDriedWindsBigPalette,
  [0x0533] = sDragonRavineBigPalette,
  [0x0534] = sDragonShrineBigPalette,
  [0x0535] = sEvilDragonAnantaBigPalette,
  [0x0536] = sEvilHeroDarkGaiaBigPalette,
  [0x0537] = sEvilHeroInfernalGainerBigPalette,
  [0x0538] = sEvilHeroInfernalProdigyBigPalette,
  [0x0539] = sEvilHeroInfernalSniperBigPalette,
  [0x053A] = sEvilHeroInfernoWingBigPalette,
  [0x053B] = sEvilHeroLightningGolemBigPalette,
  [0x053C] = sEvilHeroMaliciousEdgeBigPalette,
  [0x053D] = sEvilHeroMaliciousFiendBigPalette,
  [0x053E] = sEvilHeroWildCycloneBigPalette,
  [0x053F] = sGoyoGuardianBigPalette,
  [0x0540] = sGrinderGolemBigPalette,
  [0x0541] = sHarpieChannelerBigPalette,
  [0x0542] = sHarpieDancerBigPalette,
  [0x0543] = sHarpieHarpistBigPalette,
  [0x0544] = sHarpieQueenBigPalette,
  [0x0545] = sHarpiesHuntingGroundBigPalette,
  [0x0546] = sHarpiesPetPhantasmalDragonBigPalette,
  [0x0547] = sHeraldOfPerfectionBigPalette,
  [0x0548] = sHeraldOfUltimatenessBigPalette,
  [0x0549] = sHeroKidBigPalette,
  [0x054A] = sHumidWindsBigPalette,
  [0x054B] = sHystericPartyBigPalette,
  [0x054C] = sHystericSignBigPalette,
  [0x054D] = sIpiriaBigPalette,
  [0x054E] = sJunkWarriorBigPalette,
  [0x054F] = sLightSerpentBigPalette,
  [0x0550] = sLightningWarriorBigPalette,
  [0x0551] = sLonefireBlossomBigPalette,
  [0x0552] = sMoltingEscapeBigPalette,
  [0x0553] = sMysticMineBigPalette,
  [0x0554] = sOfferingToTheSnakeDeityBigPalette,
  [0x0555] = sOshaleonBigPalette,
  [0x0556] = sPowerToolDragonBigPalette,
  [0x0557] = sRedDragonArchfiendBigPalette,
  [0x0558] = sReptilanneRageBigPalette,
  [0x0559] = sReptilianneGardnaBigPalette,
  [0x055A] = sReptilianneGorgonBigPalette,
  [0x055B] = sReptilianneHydraBigPalette,
  [0x055C] = sReptilianneMedusaBigPalette,
  [0x055D] = sReptilianneNagaBigPalette,
  [0x055E] = sReptiliannePoisonBigPalette,
  [0x055F] = sReptilianneScyllaBigPalette,
  [0x0560] = sReptilianneServantBigPalette,
  [0x0561] = sReptilianneSpawnBigPalette,
  [0x0562] = sReptilianneVaskiiBigPalette,
  [0x0563] = sReptilianneViperBigPalette,
  [0x0564] = sReturnOfTheDragonLordsBigPalette,
  [0x0565] = sSilversCryBigPalette,
  [0x0566] = sSnakeRainBigPalette,
  [0x0567] = sSnakeWhistleBigPalette,
  [0x0568] = sStardustDragonBigPalette,
  [0x0569] = sThatGrassLooksGreenerBigPalette,
  [0x056A] = sTheMelodyOfAwakeningDragonBigPalette,
  [0x056B] = sTheWhiteStoneOfAncientsBigPalette,
  [0x056C] = sTheWhiteStoneOfLegendBigPalette,
  [0x056D] = sTriangleEcstasySparkBigPalette,
  [0x056E] = sVennominagaTheDeityOfPoisonousSnakesBigPalette,
  [0x056F] = sVennominonTheKingOfPoisonousSnakesBigPalette,
  [0x0570] = sVenomBoaBigPalette,
  [0x0571] = sVenomBurnBigPalette,
  [0x0572] = sVenomCobraBigPalette,
  [0x0573] = sVenomSerpentBigPalette,
  [0x0574] = sVenomShotBigPalette,
  [0x0575] = sVenomSnakeBigPalette,
  [0x0576] = sVenomSwampBigPalette,
  [0x0577] = sVipersRebirthBigPalette,
  [0x0578] = sYowieBigPalette,
  [0x0579] = sAceOfSwordBigPalette,
  [0x057A] = sAceOfWandBigPalette,
  [0x057B] = sArcanaCallBigPalette,
  [0x057C] = sArcanaForce0TheFoolBigPalette,
  [0x057D] = sArcanaForceExTheDarkRulerBigPalette,
  [0x057E] = sArcanaForceExTheLightRulerBigPalette,
  [0x057F] = sArcanaForceITheMagicianBigPalette,
  [0x0580] = sArcanaForceIiiTheEmpressBigPalette,
  [0x0581] = sArcanaForceIvTheEmperorBigPalette,
  [0x0582] = sArcanaForceViTheLoversBigPalette,
  [0x0583] = sArcanaForceViiTheChariotBigPalette,
  [0x0584] = sArcanaForceXivTemperanceBigPalette,
  [0x0585] = sArcanaForceXviiiTheMoonBigPalette,
  [0x0586] = sArcanaForceXxiTheWorldBigPalette,
  [0x0587] = sAurkusLightswornDruidBigPalette,
  [0x0588] = sCelestiaLightswornAngelBigPalette,
  [0x0589] = sChargeOfTheLightBrigadeBigPalette,
  [0x058A] = sChrysalisChickyBigPalette,
  [0x058B] = sChrysalisDolphinBigPalette,
  [0x058C] = sChrysalisMoleBigPalette,
  [0x058D] = sChrysalisPantailBigPalette,
  [0x058E] = sChrysalisPinnyBigPalette,
  [0x058F] = sCocoonPartyBigPalette,
  [0x0590] = sCocoonRebirthBigPalette,
  [0x0591] = sColosseumCageOfTheGladiatorBeastsBigPalette,
  [0x0592] = sContactBigPalette,
  [0x0593] = sConvertContactBigPalette,
  [0x0594] = sCrossKeeperBigPalette,
  [0x0595] = sEhrenLightswornMonkBigPalette,
  [0x0596] = sElementalHeroAirNeosBigPalette,
  [0x0597] = sElementalHeroAquaNeosBigPalette,
  [0x0598] = sElementalHeroChaosNeosBigPalette,
  [0x0599] = sElementalHeroDarkNeosBigPalette,
  [0x059A] = sElementalHeroFlareNeosBigPalette,
  [0x059B] = sElementalHeroGlowNeosBigPalette,
  [0x059C] = sElementalHeroGrandNeosBigPalette,
  [0x059D] = sElementalHeroMagmaNeosBigPalette,
  [0x059E] = sElementalHeroNebulaNeosBigPalette,
  [0x059F] = sElementalHeroStormNeosBigPalette,
  [0x05A0] = sGaronithLightswornDragonBigPalette,
  [0x05A1] = sGarothLightswornWarriorBigPalette,
  [0x05A2] = sGladiatorBeastAlexanderBigPalette,
  [0x05A3] = sGladiatorBeastAndabataBigPalette,
  [0x05A4] = sGladiatorBeastAndalBigPalette,
  [0x05A5] = sGladiatorBeastAttorixBigPalette,
  [0x05A6] = sGladiatorBeastAugustusBigPalette,
  [0x05A7] = sGladiatorBeastBattleHalberdBigPalette,
  [0x05A8] = sGladiatorBeastBestiariBigPalette,
  [0x05A9] = sGladiatorBeastDariusBigPalette,
  [0x05AA] = sGladiatorBeastDimacariBigPalette,
  [0x05AB] = sGladiatorBeastEquesteBigPalette,
  [0x05AC] = sGladiatorBeastEssedariiBigPalette,
  [0x05AD] = sGladiatorBeastGaiodiazBigPalette,
  [0x05AE] = sGladiatorBeastGyzarusBigPalette,
  [0x05AF] = sGladiatorBeastHeraklinosBigPalette,
  [0x05B0] = sGladiatorBeastHoplomusBigPalette,
  [0x05B1] = sGladiatorBeastLaquariBigPalette,
  [0x05B2] = sGladiatorBeastMurmilloBigPalette,
  [0x05B3] = sGladiatorBeastNerokiusBigPalette,
  [0x05B4] = sGladiatorBeastOctaviusBigPalette,
  [0x05B5] = sGladiatorBeastRetiariBigPalette,
  [0x05B6] = sGladiatorBeastSagittariiBigPalette,
  [0x05B7] = sGladiatorBeastSamniteBigPalette,
  [0x05B8] = sGladiatorBeastSecutorBigPalette,
  [0x05B9] = sGladiatorBeastSpartacusBigPalette,
  [0x05BA] = sGladiatorBeastToraxBigPalette,
  [0x05BB] = sGladiatorBeastTygeriusBigPalette,
  [0x05BC] = sGladiatorBeastWarChariotBigPalette,
  [0x05BD] = sGladiatorBeastsBattleArchfiendShieldBigPalette,
  [0x05BE] = sGladiatorBeastsBattleGladiusBigPalette,
  [0x05BF] = sGladiatorBeastsBattleManicaBigPalette,
  [0x05C0] = sGloriousIllusionBigPalette,
  [0x05C1] = sInstantNeoSpaceBigPalette,
  [0x05C2] = sJainLightswornPaladinBigPalette,
  [0x05C3] = sJenisLightswornMenderBigPalette,
  [0x05C4] = sKnightOfPentaclesBigPalette,
  [0x05C5] = sLightBarrierBigPalette,
  [0x05C6] = sLightForceBigPalette,
  [0x05C7] = sLightOfDestructionBigPalette,
  [0x05C8] = sLightSpiralBigPalette,
  [0x05C9] = sLightswornBarrierBigPalette,
  [0x05CA] = sLightswornSabreBigPalette,
  [0x05CB] = sLuminaLightswornSummonerBigPalette,
  [0x05CC] = sLylaLightswornSorceressBigPalette,
  [0x05CD] = sMichaelTheArchLightswornBigPalette,
  [0x05CE] = sMinervaTheExhaltedLightswornBigPalette,
  [0x05CF] = sMiracleContactBigPalette,
  [0x05D0] = sMoonTokenBigPalette,
  [0x05D1] = sNeoSpaceBigPalette,
  [0x05D2] = sNeoSpaceConnectorBigPalette,
  [0x05D3] = sNeoSpacianAirHummingbirdBigPalette,
  [0x05D4] = sNeoSpacianAquaDolphinBigPalette,
  [0x05D5] = sNeoSpacianDarkPantherBigPalette,
  [0x05D6] = sNeoSpacianFlareScarabBigPalette,
  [0x05D7] = sNeoSpacianGlowMossBigPalette,
  [0x05D8] = sNeoSpacianGrandMoleBigPalette,
  [0x05D9] = sNexBigPalette,
  [0x05DA] = sNextBigPalette,
  [0x05DB] = sPentacleOfAceBigPalette,
  [0x05DC] = sRaidenHandOfTheLightswornBigPalette,
  [0x05DD] = sRealmOfLightBigPalette,
  [0x05DE] = sRescueCatBigPalette,
  [0x05DF] = sRescueRabbitBigPalette,
  [0x05E0] = sReversalOfFateBigPalette,
  [0x05E1] = sRinyanLightswornRogueBigPalette,
  [0x05E2] = sRykoLightswornHunterBigPalette,
  [0x05E3] = sShireLightswornSpiritBigPalette,
  [0x05E4] = sSolarRechargeBigPalette,
  [0x05E5] = sSuitOfSwordXBigPalette,
  [0x05E6] = sThumbsDownBigPalette,
  [0x05E7] = sTourOfDoomBigPalette,
  [0x05E8] = sTrojanGladiatorBeastBigPalette,
  [0x05E9] = sTwlightTwinDragonsBigPalette,
  [0x05EA] = sVanquishingLightBigPalette,
  [0x05EB] = sWulfLightswornBeastBigPalette,
  [0x05EC] = sAllOutAttacksBigPalette,
  [0x05ED] = sAncientFairyDragonBigPalette,
  [0x05EE] = sAncientGearBigPalette,
  [0x05EF] = sAncientGearBeastBigPalette,
  [0x05F0] = sAncientGearCannonBigPalette,
  [0x05F1] = sAncientGearCastleBigPalette,
  [0x05F2] = sAncientGearDrillBigPalette,
  [0x05F3] = sAncientGearEngineerBigPalette,
  [0x05F4] = sAncientGearExplosiveBigPalette,
  [0x05F5] = sAncientGearFactoryBigPalette,
  [0x05F6] = sAncientGearFistBigPalette,
  [0x05F7] = sAncientGearGadjiltronChimeraBigPalette,
  [0x05F8] = sAncientGearGadjiltronDragonBigPalette,
  [0x05F9] = sAncientGearGolemBigPalette,
  [0x05FA] = sAncientGearKnightBigPalette,
  [0x05FB] = sAncientGearSoldierBigPalette,
  [0x05FC] = sAncientGearTankBigPalette,
  [0x05FD] = sAncientGearWorkshopBigPalette,
  [0x05FE] = sAncientLeafBigPalette,
  [0x05FF] = sAncientSacredWyvernBigPalette,
  [0x0600] = sArcanaKnightJokerBigPalette,
  [0x0601] = sArcaneBarrierBigPalette,
  [0x0602] = sArmityleTheChaosPhantasmBigPalette,
  [0x0603] = sBabycerasaurusBigPalette,
  [0x0604] = sBarrierStatueOfTheStormwindsBigPalette,
  [0x0605] = sBattleManiaBigPalette,
  [0x0606] = sBigEvolutionPillBigPalette,
  [0x0607] = sBlackWingedDragonBigPalette,
  [0x0608] = sBeastMachineKingBarbarosUrBigPalette,
  [0x0609] = sChainStrikeBigPalette,
  [0x060A] = sChainSummoningBigPalette,
  [0x060B] = sCoralDragonBigPalette,
  [0x060C] = sCrimsonBladerBigPalette,
  [0x060D] = sCrossDimensonalDuelBigPalette,
  [0x060E] = sDarkHorusBigPalette,
  [0x060F] = sDarkblazeDragonBigPalette,
  [0x0610] = sBootUpSoldierDreadDynamoBigPalette,
  [0x0611] = sDamageEqualsReptileBigPalette,
  [0x0612] = sDeSynchroBigPalette,
  [0x0613] = sDemiseKingOfArmageddonBigPalette,
  [0x0614] = sDoubleToolCAndDBigPalette,
  [0x0615] = sEndOfTheWorldBigPalette,
  [0x0616] = sEvolzarDolkkaBigPalette,
  [0x0617] = sExchangeOfTheSpiritBigPalette,
  [0x0618] = sFactoryOfOneHundredMachinesBigPalette,
  [0x0619] = sFieldBarrierBigPalette,
  [0x061A] = sFlameRulerBigPalette,
  [0x061B] = sFormulaSynchronBigPalette,
  [0x061C] = sFossilExcavationBigPalette,
  [0x061D] = sGadgetBoxBigPalette,
  [0x061E] = sGeartownBigPalette,
  [0x061F] = sGladiatorProvingGroundBigPalette,
  [0x0620] = sGrandConvergenceBigPalette,
  [0x0621] = sGreatPoseidonBeetleBigPalette,
  [0x0622] = sGreenBaboonDefenderOfTheForestBigPalette,
  [0x0623] = sGungnirDragonOfTheIceBarrierBigPalette,
  [0x0624] = sHeraldOfUlimatenessBigPalette,
  [0x0625] = sHonestBigPalette,
  [0x0626] = sDragonsMirrorBigPalette,
  [0x0627] = sHuntingInstinctBigPalette,
  [0x0628] = sIcarusAttackBigPalette,
  [0x0629] = sJunkSynchronBigPalette,
  [0x062A] = sLevelTuningBigPalette,
  [0x062B] = sLeviairTheSeaDragonBigPalette,
  [0x062C] = sLifeStreamDragonBigPalette,
  [0x062D] = sMacroCosmosBigPalette,
  [0x062E] = sMagicalArmShieldBigPalette,
  [0x062F] = sMagicalMarionetteBigPalette,
  [0x0630] = sMagiciansCircleBigPalette,
  [0x0631] = sMagnaDragoBigPalette,
  [0x0632] = sMirageDragonBigPalette,
  [0x0633] = sMontageDragonBigPalette,
  [0x0634] = sMorphtronicAcceleratorBigPalette,
  [0x0635] = sMorphtronicBindBigPalette,
  [0x0636] = sMorphtronicBoardenBigPalette,
  [0x0637] = sMorphtronicBoomboxenBigPalette,
  [0x0638] = sMorphtronicCameranBigPalette,
  [0x0639] = sMorphtronicCelfonBigPalette,
  [0x063A] = sMorphtronicClockenBigPalette,
  [0x063B] = sMorphtronicConverterBigPalette,
  [0x063C] = sMorphtronicCordBigPalette,
  [0x063D] = sMorphtronicDatatronBigPalette,
  [0x063E] = sMorphtronicEarfonBigPalette,
  [0x063F] = sMorphtronicEngineBigPalette,
  [0x0640] = sMorphtronicForcefieldBigPalette,
  [0x0641] = sMorphtronicImpactReturnBigPalette,
  [0x0642] = sMorphtronicLantronBigPalette,
  [0x0643] = sMorphtronicMagnenBigPalette,
  [0x0644] = sMorphtronicMagnenBarBigPalette,
  [0x0645] = sMorphtronicMapBigPalette,
  [0x0646] = sMorphtronicMonitronBigPalette,
  [0x0647] = sMorphtronicRadionBigPalette,
  [0x0648] = sMorphtronicRemotenBigPalette,
  [0x0649] = sMorphtronicRepairUnitBigPalette,
  [0x064A] = sMorphtronicRustyEngineBigPalette,
  [0x064B] = sMorphtronicScannenBigPalette,
  [0x064C] = sMorphtronicScopenBigPalette,
  [0x064D] = sMorphtronicSlingenBigPalette,
  [0x064E] = sMorphtronicMixupBigPalette,
  [0x064F] = sMorphtronicSmartfonBigPalette,
  [0x0650] = sMorphtronicStaplenBigPalette,
  [0x0651] = sMorphtronicTelefonBigPalette,
  [0x0652] = sMorphtronicVacuumenBigPalette,
  [0x0653] = sMorphtronicVideonBigPalette,
  [0x0654] = sNaturiaBeastBigPalette,
  [0x0655] = sNitroWarriorBigPalette,
  [0x0656] = sPowerFilterBigPalette,
  [0x0657] = sPseudoSpaceBigPalette,
  [0x0658] = sRainbowDarkDragonBigPalette,
  [0x0659] = sRoadWarriorBigPalette,
  [0x065A] = sScrapIronScarecrowBigPalette,
  [0x065B] = sSilentMagicianLv4BigPalette,
  [0x065C] = sSilentMagicianLv8BigPalette,
  [0x065D] = sSpellChronicleBigPalette,
  [0x065E] = sSpellGearBigPalette,
  [0x065F] = sOverflowingTreasureBigPalette,
  [0x0660] = sSpellStrikerBigPalette,
  [0x0661] = sTGHyperLibrarianBigPalette,
  [0x0662] = sTatsunokoBigPalette,
  [0x0663] = sTrishulaDragonOfTheIceBarrierBigPalette,
  [0x0664] = sTuningwareBigPalette,
  [0x0665] = sTurboBoosterBigPalette,
  [0x0666] = sTurboCannonBigPalette,
  [0x0667] = sTurboRocketBigPalette,
  [0x0668] = sTurboSynchronBigPalette,
  [0x0669] = sTyrannoInfinityBigPalette,
  [0x066A] = sUltimateAncientGearGolemBigPalette,
  [0x066B] = sUltimateTyrannoBigPalette,
  [0x066C] = sUnstableEvolutionBigPalette,
  [0x066D] = sUrgentTuningBigPalette,
  [0x066E] = sWarriorOfAtlantisBigPalette,
  [0x066F] = sWaterhazardBigPalette,
  [0x0670] = sWeaponChangeBigPalette,
  [0x0671] = sWetlandsBigPalette,
  [0x0672] = sXSaberAirbellumBigPalette,
  [0x0673] = sACatOfIllOmenBigPalette,
  [0x0674] = sAmazonessBabyTigerBigPalette,
  [0x0675] = sAmazonessPetLigerBigPalette,
  [0x0676] = sAmazonessSageBigPalette,
  [0x0677] = sAmazonessScoutsBigPalette,
  [0x0678] = sAmazonessFightingSpiritBigPalette,
  [0x0679] = sAmazonessSpellcasterBigPalette,
  [0x067A] = sAnteBigPalette,
  [0x067B] = sAquaJetBigPalette,
  [0x067C] = sAmazonessTraineeBigPalette,
  [0x067D] = sAnOwlOfLuckBigPalette,
  [0x067E] = sAtlanteanAttackSquadBigPalette,
  [0x067F] = sAtlanteanDragoonsBigPalette,
  [0x0680] = sAtlanteanHeavyInfantryBigPalette,
  [0x0681] = sAtlanteanMarksmanBigPalette,
  [0x0682] = sBeastKingBarbarosBigPalette,
  [0x0683] = sChainsawInsectBigPalette,
  [0x0684] = sCharmOfShabtiBigPalette,
  [0x0685] = sBazooTheSoulEaterBigPalette,
  [0x0686] = sDoubleCycloneBigPalette,
  [0x0687] = sForbiddenChaliceBigPalette,
  [0x0688] = sForbiddenDressBigPalette,
  [0x0689] = sForbiddenLanceBigPalette,
  [0x068A] = sDramaticRescueBigPalette,
  [0x068B] = sForgottenTempleOfTheDeepBigPalette,
  [0x068C] = sClearViceDragonBigPalette,
  [0x068D] = sCyberneticMagicianBigPalette,
  [0x068E] = sDarklordDesireBigPalette,
  [0x068F] = sDeepSeaDivaBigPalette,
  [0x0690] = sEnragedBattleOxBigPalette,
  [0x0691] = sFogKingBigPalette,
  [0x0692] = sGagagigoTheRisenBigPalette,
  [0x0693] = sGoldenHomunculusBigPalette,
  [0x0694] = sFusilierDragonTheDualModeBeastBigPalette,
  [0x0695] = sGravekeepersCannonholderBigPalette,
  [0x0696] = sGravekeepersChiefBigPalette,
  [0x0697] = sGravekeepersCommandantBigPalette,
  [0x0698] = sGravekeepersCurseBigPalette,
  [0x0699] = sGravekeepersDescendantBigPalette,
  [0x069A] = sGravekeepersGuardBigPalette,
  [0x069B] = sGravekeepersInscriptionBigPalette,
  [0x069C] = sGravekeepersPriestessBigPalette,
  [0x069D] = sGravekeepersRecruiterBigPalette,
  [0x069E] = sGravekeepersShamanBigPalette,
  [0x069F] = sGravekeepersSpearSoldierBigPalette,
  [0x06A0] = sGravekeepersSpyBigPalette,
  [0x06A1] = sGravekeepersSteleBigPalette,
  [0x06A2] = sGravekeepersTrapBigPalette,
  [0x06A3] = sGravekeepersVassalBigPalette,
  [0x06A4] = sHalfCounterBigPalette,
  [0x06A5] = sInfectedMailBigPalette,
  [0x06A6] = sInfernoFireBlastBigPalette,
  [0x06A7] = sInfernoTempestBigPalette,
  [0x06A8] = sLemuriaTheForgottenCityBigPalette,
  [0x06A9] = sHeliosDuoMegistusBigPalette,
  [0x06AA] = sHeliosThePrimordialSunBigPalette,
  [0x06AB] = sHeliosTriceMegistusBigPalette,
  [0x06AC] = sLadyOfDBigPalette,
  [0x06AD] = sLevelEaterBigPalette,
  [0x06AE] = sLightrayDaedalusBigPalette,
  [0x06AF] = sLightrayGearfriedBigPalette,
  [0x06B0] = sGravekeepersVisionaryBigPalette,
  [0x06B1] = sGravekeepersWatcherBigPalette,
  [0x06B2] = sMasterHyperionBigPalette,
  [0x06B3] = sMezukiBigPalette,
  [0x06B4] = sNecrofaceBigPalette,
  [0x06B5] = sMorayOfGreedBigPalette,
  [0x06B6] = sOilBigPalette,
  [0x06B7] = sOneDayOfPeaceBigPalette,
  [0x06B8] = sPotOfAvariceBigPalette,
  [0x06B9] = sReasoningBigPalette,
  [0x06BA] = sNumber39UtopiaBigPalette,
  [0x06BB] = sOceanDragonLordNeoDaedalusBigPalette,
  [0x06BC] = sPoseidraTheAtlanteanDragonBigPalette,
  [0x06BD] = sMaxxCBigPalette,
  [0x06BE] = sObliterateBlazeBigPalette,
  [0x06BF] = sQueensPawnBigPalette,
  [0x06C0] = sRiteOfSpiritBigPalette,
  [0x06C1] = sSoulLevyBigPalette,
  [0x06C2] = sRoyalTributeBigPalette,
  [0x06C3] = sSalvageBigPalette,
  [0x06C4] = sShardOfGreedBigPalette,
  [0x06C5] = sSurfaceBigPalette,
  [0x06C6] = sSilentSwordsmanLv3BigPalette,
  [0x06C7] = sSilentSwordsmanLv5BigPalette,
  [0x06C8] = sSilentSwordsmanLv7BigPalette,
  [0x06C9] = sSoulAbsorbingBoneTowerBigPalette,
  [0x06CA] = sSpinedGillmanBigPalette,
  [0x06CB] = sSubstitoadBigPalette,
  [0x06CC] = sTheAgentOfDestructionVenusBigPalette,
  [0x06CD] = sTheAgentOfEntropyUranusBigPalette,
  [0x06CE] = sTheAgentOfMiraclesJupiterBigPalette,
  [0x06CF] = sTheSacredWatersInTheSkyBigPalette,
  [0x06D0] = sTwisterBigPalette,
  [0x06D1] = sTheCalculatorBigPalette,
  [0x06D2] = sThunderEndDragonBigPalette,
  [0x06D3] = sTreebornFrogBigPalette,
  [0x06D4] = sTroopDragonBigPalette,
  [0x06D5] = sTualatinBigPalette,
  [0x06D6] = sVictoriaBigPalette,
  [0x06D7] = sWarmWormBigPalette,
  [0x06D8] = sWhiteHornedDragonBigPalette,
  [0x06D9] = sZeradiasHeraldOfHeavenBigPalette,
  [0x06DA] = sTheAgentOfMysteruEarthBigPalette,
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
  [0x0326] = sCardOfSanctityMiniArt,
  [0x0327] = sShieldAndSwordMiniArt,
  [0x0328] = sChainEnergyMiniArt,
  [0x0329] = sSpellCancellerMiniArt,
  [0x032A] = sExchangeMiniArt,
  [0x032B] = sCopycatMiniArt,
  [0x032C] = sMagePowerMiniArt,
  [0x032D] = sKaibamanMiniArt,
  [0x032E] = sUltimateOfferingMiniArt,
  [0x032F] = sUnitedWeStandMiniArt,
  [0x0330] = sWaveMotionCannonMiniArt,
  [0x0331] = sStJoanMiniArt,
  [0x0332] = sPyramidOfLightMiniArt,
  [0x0333] = sSoulExchangeMiniArt,
  [0x0334] = sMysticalSpaceTyphoonMiniArt,
  [0x0335] = sRareMetalDragonMiniArt,
  [0x0336] = sDoubleSummonMiniArt,
  [0x0337] = sObnoxiousCelticGuardianMiniArt,
  [0x0338] = sMaskOfRestrictMiniArt,
  [0x0339] = sFairyBoxMiniArt,
  [0x033A] = sCostDownMiniArt,
  [0x033B] = sAncientRulesMiniArt,
  [0x033C] = sMagicJammerMiniArt,
  [0x033D] = sSealOfOrichalcosMiniArt,
  [0x033E] = sFamiliarKnightMiniArt,
  [0x033F] = sRiryokuMiniArt,
  [0x0340] = sSpearDragonMiniArt,
  [0x0341] = sSagesStoneMiniArt,
  [0x0342] = sBowganianMiniArt,
  [0x0343] = sDarkMagicCurtainMiniArt,
  [0x0344] = sCatsEarTribeMiniArt,
  [0x0345] = sCureMermaidMiniArt,
  [0x0346] = sDesKoalaMiniArt,
  [0x0347] = sSkillDrainMiniArt,
  [0x0348] = sGuardianTreasureMiniArt,
  [0x0349] = sJarOfGreedMiniArt,
  [0x034A] = sMadSwordBeastMiniArt,
  [0x034B] = sOjamaTrioMiniArt,
  [0x034C] = sLusterDragonMiniArt,
  [0x034D] = sMysticalShineBallMiniArt,
  [0x034E] = sGoblinThiefMiniArt,
  [0x034F] = sHayabusaKnightMiniArt,
  [0x0350] = sMagicCylinderMiniArt,
  [0x0351] = sBlockAttackMiniArt,
  [0x0352] = sDelinquentDuoMiniArt,
  [0x0353] = sDrainingShieldMiniArt,
  [0x0354] = sMeteorOfDestructionMiniArt,
  [0x0355] = sTollMiniArt,
  [0x0356] = sRainOfMercyMiniArt,
  [0x0357] = sSolarFlareDragonMiniArt,
  [0x0358] = sYataGarasuMiniArt,
  [0x0359] = sUpstartGoblinMiniArt,
  [0x035A] = sNegateAttackMiniArt,
  [0x035B] = sReloadMiniArt,
  [0x035C] = sMaraudingCaptainMiniArt,
  [0x035D] = sSecretBarrelMiniArt,
  [0x035E] = sRobbinGoblinMiniArt,
  [0x035F] = sRobbinZombieMiniArt,
  [0x0360] = sCallOfTheHauntedMiniArt,
  [0x0361] = sKaiserGliderMiniArt,
  [0x0362] = sPiranhaArmyMiniArt,
  [0x0363] = sMoisterCreatureMiniArt,
  [0x0364] = sWhiteMagicianPikeruMiniArt,
  [0x0365] = sEbonMagicianCurranMiniArt,
  [0x0366] = sWeatherReportMiniArt,
  [0x0367] = sWarriorOfZeraMiniArt,
  [0x0368] = sTimeSealMiniArt,
  [0x0369] = sThousandEnergyMiniArt,
  [0x036A] = sTheDarkDoorMiniArt,
  [0x036B] = sSwiftGaiaTheFierceKnightMiniArt,
  [0x036C] = sSelfDestructButtonMiniArt,
  [0x036D] = sSkullInvitationMiniArt,
  [0x036E] = sNightmareHorseMiniArt,
  [0x036F] = sVampireBabyMiniArt,
  [0x0370] = sTheForcefulSentryMiniArt,
  [0x0371] = sTerrorkingSalmonMiniArt,
  [0x0372] = sSasukeSamuraiMiniArt,
  [0x0373] = sMaryokutaiMiniArt,
  [0x0374] = sMermaidKnightMiniArt,
  [0x0375] = sMefistTheInfernalGeneralMiniArt,
  [0x0376] = sGuardianAngelJoanMiniArt,
  [0x0377] = sPetenTheDarkClownMiniArt,
  [0x0378] = sLimiterRemovalMiniArt,
  [0x0379] = sJustDesertsMiniArt,
  [0x037A] = sGilasaurusMiniArt,
  [0x037B] = sGravityBindMiniArt,
  [0x037C] = sGiftOfTheMysticalElfMiniArt,
  [0x037D] = sRecklessGreedMiniArt,
  [0x037E] = sAirknightParshathMiniArt,
  [0x037F] = sAmphibiousBugrothMk3MiniArt,
  [0x0380] = sBlackTyrannoMiniArt,
  [0x0381] = sTheAgentOfCreationVenusMiniArt,
  [0x0382] = sBlastingTheRuinsMiniArt,
  [0x0383] = sCurseOfDarknessMiniArt,
  [0x0384] = sCoffinSellerMiniArt,
  [0x0385] = sCardDestructionMiniArt,
  [0x0386] = sDarkRoomOfNightmareMiniArt,
  [0x0387] = sDarkDriceratopsMiniArt,
  [0x0388] = sGracefulCharityMiniArt,
  [0x0389] = sGreatMajuGarzettMiniArt,
  [0x038A] = sTrianglePowerMiniArt,
  [0x038B] = sTwinSwordsOfFlashingLightTryceMiniArt,
  [0x038C] = sThousandKnivesMiniArt,
  [0x038D] = sSoulTakerMiniArt,
  [0x038E] = sSolarRayMiniArt,
  [0x038F] = sSolemnWishesMiniArt,
  [0x0390] = sStealthBirdMiniArt,
  [0x0391] = sNeedleBurrowerMiniArt,
  [0x0392] = sKa2DesScissorsMiniArt,
  [0x0393] = sImperialOrderMiniArt,
  [0x0394] = sGrenMajuDaEizaMiniArt,
  [0x0395] = sRoyalDecreeMiniArt,
  [0x0396] = sReaperOnTheNightmareMiniArt,
  [0x0397] = sNegativeEnergyMiniArt,
  [0x0398] = sMatazaTheZapperMiniArt,
  [0x0399] = sDoubleCostonMiniArt,
  [0x039A] = sPreciousCardsFromBeyondMiniArt,
  [0x039B] = sTyrantDragonMiniArt,
  [0x039C] = sFinalCountdownMiniArt,
  [0x039D] = sAbsorbingKidFromTheSkyMiniArt,
  [0x039E] = sArsenalBugMiniArt,
  [0x039F] = sBurningLandMiniArt,
  [0x03A0] = sBattleFootballerMiniArt,
  [0x03A1] = sDancingFairyMiniArt,
  [0x03A2] = sSpiritOfTheBreezeMiniArt,
  [0x03A3] = sDropOffMiniArt,
  [0x03A4] = sGoblinKingMiniArt,
  [0x03A5] = sGranadoraMiniArt,
  [0x03A6] = sHyperHammerheadMiniArt,
  [0x03A7] = sGyakuGirePandaMiniArt,
  [0x03A8] = sGracefulDiceMiniArt,
  [0x03A9] = sBerserkGorillaMiniArt,
  [0x03AA] = sChaosGreedMiniArt,
  [0x03AB] = sBookOfMoonMiniArt,
  [0x03AC] = sBurningAlgaeMiniArt,
  [0x03AD] = sDarklordMarieMiniArt,
  [0x03AE] = sFenrirMiniArt,
  [0x03AF] = sMagicalMerchantMiniArt,
  [0x03B0] = sRaregoldArmorMiniArt,
  [0x03B1] = sSpiritReaperMiniArt,
  [0x03B2] = sThunderCrashMiniArt,
  [0x03B3] = sTorpedoFishMiniArt,
  [0x03B4] = sSevenToolsOfTheBanditMiniArt,
  [0x03B5] = sRivalryOfWarlordsMiniArt,
  [0x03B6] = sRingOfDestructionMiniArt,
  [0x03B7] = sSasukeSamurai2MiniArt,
  [0x03B8] = sSasukeSamurai3MiniArt,
  [0x03B9] = sServantOfCatabolismMiniArt,
  [0x03BA] = sManThroTroMiniArt,
  [0x03BB] = sLevelLimitAreaBMiniArt,
  [0x03BC] = sSpiritRyuMiniArt,
  [0x03BD] = sAmazonessTigerMiniArt,
  [0x03BE] = sBlastHeldByATributeMiniArt,
  [0x03BF] = sDDWarriorMiniArt,
  [0x03C0] = sConfiscationMiniArt,
  [0x03C1] = sBreakerTheMagicalWarriorMiniArt,
  [0x03C2] = sDesKangarooMiniArt,
  [0x03C3] = sDrillagoMiniArt,
  [0x03C4] = sDarkSnakeSyndromeMiniArt,
  [0x03C5] = sJarRobberMiniArt,
  [0x03C6] = sGravekeepersServantMiniArt,
  [0x03C7] = sDiceJarMiniArt,
  [0x03C8] = sKnightsTitleMiniArt,
  [0x03C9] = sJowlsOfDarkDemiseMiniArt,
  [0x03CA] = sKishidoSpiritMiniArt,
  [0x03CB] = sPossessedDarkSoulMiniArt,
  [0x03CC] = sRoyalKnightMiniArt,
  [0x03CD] = sTheThingInTheCraterMiniArt,
  [0x03CE] = sCreatureSwapMiniArt,
  [0x03CF] = sLesserFiendMiniArt,
  [0x03D0] = sSpiritOfThePotOfGreedMiniArt,
  [0x03D1] = sZaborgTheThunderMonarchMiniArt,
  [0x03D2] = sBottomlessShiftingSandMiniArt,
  [0x03D3] = sFirePrincessMiniArt,
  [0x03D4] = sInvaderOfTheThroneMiniArt,
  [0x03D5] = sTheFluteOfSummoningDragonMiniArt,
  [0x03D6] = sSpiritCallerMiniArt,
  [0x03D7] = sVengefulBogSpiritMiniArt,
  [0x03D8] = sWallOfRevealingLightMiniArt,
  [0x03D9] = sWorldSuppressionMiniArt,
  [0x03DA] = sRyuKishinClownMiniArt,
  [0x03DB] = sDarkDustSpiritMiniArt,
  [0x03DC] = sGhostKnightOfJackalMiniArt,
  [0x03DD] = sKaiserColosseumMiniArt,
  [0x03DE] = sNightmareWheelMiniArt,
  [0x03DF] = sMirrorWallMiniArt,
  [0x03E0] = sMajuGarzettMiniArt,
  [0x03E1] = sDustTornadoMiniArt,
  [0x03E2] = sEctoplasmerMiniArt,
  [0x03E3] = sLeviaDragonDaedalusMiniArt,
  [0x03E4] = sThebanNightmareMiniArt,
  [0x03E5] = sBigBangShotMiniArt,
  [0x03E6] = sPolymerizationMiniArt,
  [0x03E7] = sCyberDragonMiniArt,
  [0x03E8] = sCyberTwinDragonMiniArt,
  [0x03E9] = sCyberEndDragonMiniArt,
  [0x03EA] = sCaiusTheShadowMonarchMiniArt,
  [0x03EB] = sMobiusTheFrostMonarchMiniArt,
  [0x03EC] = sProtoCyberDragonMiniArt,
  [0x03ED] = sAmazonessArcherMiniArt,
  [0x03EE] = sElementalHeroAvianMiniArt,
  [0x03EF] = sElementalHeroBurstinatrixMiniArt,
  [0x03F0] = sElementalHeroSparkmanMiniArt,
  [0x03F1] = sElementalHeroBubblemanMiniArt,
  [0x03F2] = sElementalHeroWildheartMiniArt,
  [0x03F3] = sElementalHeroBladedgeMiniArt,
  [0x03F4] = sElementalHeroClaymanMiniArt,
  [0x03F5] = sElementalHeroMudballmanMiniArt,
  [0x03F6] = sHarpieLady1MiniArt,
  [0x03F7] = sHarpieLady2MiniArt,
  [0x03F8] = sHarpieLady3MiniArt,
  [0x03F9] = sSpellEconomicsMiniArt,
  [0x03FA] = sTheSanctuaryInTheSkyMiniArt,
  [0x03FB] = sMirrorForceMiniArt,
  [0x03FC] = sLevelLimitAreaAMiniArt,
  [0x03FD] = sBlowbackDragonMiniArt,
  [0x03FE] = sChaosCommandMagicianMiniArt,
  [0x03FF] = sBookOfLifeMiniArt,
  [0x0400] = sBookOfTaiyouMiniArt,
  [0x0401] = sDeFusionMiniArt,
  [0x0402] = sDiffusionWaveMotionMiniArt,
  [0x0403] = sAutonomousActionUnitMiniArt,
  [0x0404] = sElementalHeroRampartBlasterMiniArt,
  [0x0405] = sALegendaryOceanMiniArt,
  [0x0406] = sDarkMagicianOfChaosMiniArt,
  [0x0407] = sDedicationThroughLightAndDarknessMiniArt,
  [0x0408] = sElementalHeroSteamHealerMiniArt,
  [0x0409] = sElementalHeroPhoenixEnforcerMiniArt,
  [0x040A] = sElementalHeroShiningPhoenixEnforcerMiniArt,
  [0x040B] = sElementalHeroFlameWingmanMiniArt,
  [0x040C] = sElementalHeroShiningFlareWingmanMiniArt,
  [0x040D] = sElementalHeroTempestMiniArt,
  [0x040E] = sElementalHeroWildedgeMiniArt,
  [0x040F] = sElementalHeroThunderGiantMiniArt,
  [0x0410] = sElementalHeroMarinerMiniArt,
  [0x0411] = sElementalHeroElectrumMiniArt,
  [0x0412] = sElementalHeroNecroshadeMiniArt,
  [0x0413] = sMiracleFusionMiniArt,
  [0x0414] = sTheAgentOfForceMarsMiniArt,
  [0x0415] = sChaosEmperorDragonEnvoyOfTheEndMiniArt,
  [0x0416] = sBlackLusterSoldierEnvoyOfTheBeginningMiniArt,
  [0x0417] = sElementalHeroNeosMiniArt,
  [0x0418] = sElementalHeroWoodsmanMiniArt,
  [0x0419] = sElementalHeroOceanMiniArt,
  [0x041A] = sElementalHeroHeatMiniArt,
  [0x041B] = sElementalHeroLadyHeatMiniArt,
  [0x041C] = sElementalHeroNeosAliusMiniArt,
  [0x041D] = sElementalHeroGreatTornadoMiniArt,
  [0x041E] = sElementalHeroTerraFirmaMiniArt,
  [0x041F] = sElementalHeroKnospeMiniArt,
  [0x0420] = sElementalHeroPoisonRoseMiniArt,
  [0x0421] = sElementalHeroAbsoluteZeroMiniArt,
  [0x0422] = sElementalHeroWildWingmanMiniArt,
  [0x0423] = sElementalHeroVolticMiniArt,
  [0x0424] = sElementalHeroFlashMiniArt,
  [0x0425] = sElementalHeroGaiaMiniArt,
  [0x0426] = sElementalHeroEscuridaoMiniArt,
  [0x0427] = sElementalHeroTheShiningMiniArt,
  [0x0428] = sElementalHeroInfernoMiniArt,
  [0x0429] = sElementalHeroNecroidShamanMiniArt,
  [0x042A] = sElementalHeroPlasmaViceMiniArt,
  [0x042B] = sFusionRecoveryMiniArt,
  [0x042C] = sSkyscraperMiniArt,
  [0x042D] = sHHeatedHeartMiniArt,
  [0x042E] = sEEmergencyCallMiniArt,
  [0x042F] = sRRighteousJusticeMiniArt,
  [0x0430] = sOOversoulMiniArt,
  [0x0431] = sFutureFusionMiniArt,
  [0x0432] = sElementalHeroCaptainGoldMiniArt,
  [0x0433] = sElementalHeroIceEdgeMiniArt,
  [0x0434] = sElementalHeroBlazemanMiniArt,
  [0x0435] = sElementalHeroStratosMiniArt,
  [0x0436] = sChimeratechOverdragonMiniArt,
  [0x0437] = sCyberneticFusionSupportMiniArt,
  [0x0438] = sOverloadFusionMiniArt,
  [0x0439] = sPowerBondMiniArt,
  [0x043A] = sFusionSageMiniArt,
  [0x043B] = sTheTyrantNeptuneMiniArt,
  [0x043C] = sTheSplendidVenusMiniArt,
  [0x043D] = sTheBigSaturnMiniArt,
  [0x043E] = sTheTripperMercuryMiniArt,
  [0x043F] = sTheGrandJupiterMiniArt,
  [0x0440] = sTheDespairUranusMiniArt,
  [0x0441] = sTheBlazingMarsMiniArt,
  [0x0442] = sTheSuppressionPlutoMiniArt,
  [0x0443] = sTheSupremacySunMiniArt,
  [0x0444] = sMightyAngelVirchMiniArt,
  [0x0445] = sTinyAngelMiniArt,
  [0x0446] = sZerielMiniArt,
  [0x0447] = sShatielMiniArt,
  [0x0448] = sSeraphimBlasterMiniArt,
  [0x0449] = sIofielMiniArt,
  [0x044A] = sArchlordKristyaMiniArt,
  [0x044B] = sTethysGoddessOfLightMiniArt,
  [0x044C] = sAthenaMiniArt,
  [0x044D] = sValhallaHallOfTheFallenMiniArt,
  [0x044E] = sAngelsTearMiniArt,
  [0x044F] = sDivineSanctuaryMiniArt,
  [0x0450] = sCourtOfJusticeMiniArt,
  [0x0451] = sHecatriceMiniArt,
  [0x0452] = sPrematureBurialMiniArt,
  [0x0453] = sYubelMiniArt,
  [0x0454] = sYubelTerrorIncarnateMiniArt,
  [0x0455] = sYubelTheUltimateNightmareMiniArt,
  [0x0456] = sTheTrickyMiniArt,
  [0x0457] = sTheWickedDreadrootMiniArt,
  [0x0458] = sTheWickedEraserMiniArt,
  [0x0459] = sTheWickedAvatarMiniArt,
  [0x045A] = sTributeDollMiniArt,
  [0x045B] = sTradeInMiniArt,
  [0x045C] = sCyberBarrierDragonMiniArt,
  [0x045D] = sCyberLaserDragonMiniArt,
  [0x045E] = sDarkEndDragonMiniArt,
  [0x045F] = sLightEndDragonMiniArt,
  [0x0460] = sDarkArmedDragonMiniArt,
  [0x0461] = sAHeroEmergesMiniArt,
  [0x0462] = sAHeroLivesMiniArt,
  [0x0463] = sAWingbeatOfGiantDragonMiniArt,
  [0x0464] = sAllureOfDarknessMiniArt,
  [0x0465] = sAndroSphinxMiniArt,
  [0x0466] = sAntiSpellFragranceMiniArt,
  [0x0467] = sAppropriateMiniArt,
  [0x0468] = sAttackGuidanceArmorMiniArt,
  [0x0469] = sAttackReflectorUnitMiniArt,
  [0x046A] = sBackupSquadMiniArt,
  [0x046B] = sArmageddonKnightMiniArt,
  [0x046C] = sArmedDragonLv3MiniArt,
  [0x046D] = sArmedDragonLv5MiniArt,
  [0x046E] = sArmedDragonLv7MiniArt,
  [0x046F] = sArmedDragonLv10MiniArt,
  [0x0470] = sAttackAndReceiveMiniArt,
  [0x0471] = sBackfireMiniArt,
  [0x0472] = sHamonLordOfStrikingThunderMiniArt,
  [0x0473] = sUriaLordOfSearingFlamesMiniArt,
  [0x0474] = sRavielLordOfPhantasmsMiniArt,
  [0x0475] = sBerserkerSoulMiniArt,
  [0x0476] = sBirdfaceMiniArt,
  [0x0477] = sBubbleBlasterMiniArt,
  [0x0478] = sBurdenOfTheMightyMiniArt,
  [0x0479] = sCallOfTheMummyMiniArt,
  [0x047A] = sCannonballSpearShellfishMiniArt,
  [0x047B] = sCelestialSwordEatosMiniArt,
  [0x047C] = sChickenGameMiniArt,
  [0x047D] = sChimeratechFortressDragonMiniArt,
  [0x047E] = sClockTowerPrisonMiniArt,
  [0x047F] = sColdWaveMiniArt,
  [0x0480] = sContinuousDestructionPunchMiniArt,
  [0x0481] = sCyberKirinMiniArt,
  [0x0482] = sCyberPhoenixMiniArt,
  [0x0483] = sCyberValleyMiniArt,
  [0x0484] = sCyberneticZoneMiniArt,
  [0x0485] = sDTacticsMiniArt,
  [0x0486] = sDTimeMiniArt,
  [0x0487] = sDamagePolarizerMiniArt,
  [0x0488] = sDBurstMiniArt,
  [0x0489] = sDForceMiniArt,
  [0x048A] = sDarkBladeTheDragonKnightMiniArt,
  [0x048B] = sDarkGrepherMiniArt,
  [0x048C] = sDarklordNurseReficuleMiniArt,
  [0x048D] = sDarknessNeosphereMiniArt,
  [0x048E] = sDarkCityAtMidnightMiniArt,
  [0x048F] = sDecoyDragonMiniArt,
  [0x0490] = sDesCounterblowMiniArt,
  [0x0491] = sDespairFromTheDarkMiniArt,
  [0x0492] = sDestinyDrawMiniArt,
  [0x0493] = sDestinyEndDragoonMiniArt,
  [0x0494] = sDestinyHeroCaptainTenaciousMiniArt,
  [0x0495] = sDestinyHeroDasherMiniArt,
  [0x0496] = sDestinyHeroDefenderMiniArt,
  [0x0497] = sDestinyHeroDiamondDudeMiniArt,
  [0x0498] = sDestinyHeroDiskCommanderMiniArt,
  [0x0499] = sDestinyHeroDogmaMiniArt,
  [0x049A] = sDestinyHeroDoomLordMiniArt,
  [0x049B] = sDestinyHeroDoubleDudeMiniArt,
  [0x049C] = sDestinyHeroDrawhandMiniArt,
  [0x049D] = sDestinyHeroDreadServantMiniArt,
  [0x049E] = sDestinyHeroDreadmasterMiniArt,
  [0x049F] = sDestinyHeroDreamerMiniArt,
  [0x04A0] = sDestinyHeroDynatagMiniArt,
  [0x04A1] = sDestinyHeroFearMongerMiniArt,
  [0x04A2] = sDestinyHeroMaliciousMiniArt,
  [0x04A3] = sDestinyHeroPlasmaMiniArt,
  [0x04A4] = sDifferentDimensionCapsuleMiniArt,
  [0x04A5] = sDimensionFusionMiniArt,
  [0x04A6] = sDivineSerpentGehMiniArt,
  [0x04A7] = sDonZaloogMiniArt,
  [0x04A8] = sDoubleSpellMiniArt,
  [0x04A9] = sDragonSRageMiniArt,
  [0x04AA] = sDoctorDMiniArt,
  [0x04AB] = sDoppelgangerMiniArt,
  [0x04AC] = sEmergencyProvisionsMiniArt,
  [0x04AD] = 0,
  [0x04AE] = sFatalAbacusMiniArt,
  [0x04AF] = sFelgrandDragonMiniArt,
  [0x04B0] = sFiresOfDoomsdayMiniArt,
  [0x04B1] = sForcedRequisitionMiniArt,
  [0x04B2] = sDrainTimeMiniArt,
  [0x04B3] = sFieldsSanctuaryMiniArt,
  [0x04B4] = sFusionGateMiniArt,
  [0x04B5] = sGiftCardMiniArt,
  [0x04B6] = sGoddessBowMiniArt,
  [0x04B7] = sGorzTheEmissaryOfDarknessMiniArt,
  [0x04B8] = sGranmargTheRockMonarchMiniArt,
  [0x04B9] = sGreenGadgetMiniArt,
  [0x04BA] = sGroundCollapseMiniArt,
  [0x04BB] = sHeroFlashMiniArt,
  [0x04BC] = sInsectImitationMiniArt,
  [0x04BD] = sInstantFusionMiniArt,
  [0x04BE] = sGuardianEatosMiniArt,
  [0x04BF] = sHeraldOfCreationMiniArt,
  [0x04C0] = sHolactieTheCreatorOfLightMiniArt,
  [0x04C1] = sHorusTheBlackFlameDragonLv8MiniArt,
  [0x04C2] = sHorusTheBlackFlameDragonLv4MiniArt,
  [0x04C3] = sHorusTheBlackFlameDragonLv6MiniArt,
  [0x04C4] = sJowgenTheSpiritualistMiniArt,
  [0x04C5] = sJudgmentDragonMiniArt,
  [0x04C6] = sKingDragunMiniArt,
  [0x04C7] = sKingOfTheSwampMiniArt,
  [0x04C8] = sKuribanditMiniArt,
  [0x04C9] = sLastTurnMiniArt,
  [0x04CA] = sLegendaryFlameLordMiniArt,
  [0x04CB] = sKingTigerWanghuMiniArt,
  [0x04CC] = sLekungaMiniArt,
  [0x04CD] = sLightAndDarknessDragonMiniArt,
  [0x04CE] = sMagicalDimensionMiniArt,
  [0x04CF] = sMagicalHatsMiniArt,
  [0x04D0] = sMagicalPlantMandragolaMiniArt,
  [0x04D1] = sMagicalScientistMiniArt,
  [0x04D2] = sMagicalStoneExcavationMiniArt,
  [0x04D3] = sMajesticMechGoryuMiniArt,
  [0x04D4] = sManjuOfTheTenThousandHandsMiniArt,
  [0x04D5] = sMarshmallonMiniArt,
  [0x04D6] = sMaskOfDispelMiniArt,
  [0x04D7] = sMaskOfTheAccursedMiniArt,
  [0x04D8] = sMausoleumOfTheEmperorMiniArt,
  [0x04D9] = sMazeraDevilleMiniArt,
  [0x04DA] = sMetamorphosisMiniArt,
  [0x04DB] = sMeteorainMiniArt,
  [0x04DC] = sMirageOfNightmareMiniArt,
  [0x04DD] = sMoltenZombieMiniArt,
  [0x04DE] = sMonsterGateMiniArt,
  [0x04DF] = sMonsterRecoveryMiniArt,
  [0x04E0] = sMoraleBoostMiniArt,
  [0x04E1] = sMucusYolkMiniArt,
  [0x04E2] = sMystikWokMiniArt,
  [0x04E3] = sNecrovalleyMiniArt,
  [0x04E4] = sNeedleWallMiniArt,
  [0x04E5] = sNeosWisemanMiniArt,
  [0x04E6] = sNuminousHealerMiniArt,
  [0x04E7] = sOjamaKingMiniArt,
  [0x04E8] = sOverDestinyMiniArt,
  [0x04E9] = sPainfulChoiceMiniArt,
  [0x04EA] = sPandemoniumMiniArt,
  [0x04EB] = sPhotonGeneratorUnitMiniArt,
  [0x04EC] = sPoisonOfTheOldManMiniArt,
  [0x04ED] = sProtectorOfTheSanctuaryMiniArt,
  [0x04EE] = sRaigekiBreakMiniArt,
  [0x04EF] = sProphecyMiniArt,
  [0x04F0] = sReaperScytheDreadscytheMiniArt,
  [0x04F1] = sRedEyesDarknessMetalDragonMiniArt,
  [0x04F2] = sRedGadgetMiniArt,
  [0x04F3] = sRelaySoulMiniArt,
  [0x04F4] = sReverseOfReverseMiniArt,
  [0x04F5] = sRocketHermosCannonMiniArt,
  [0x04F6] = sRopeOfLifeMiniArt,
  [0x04F7] = sRoyalMagicalLibraryMiniArt,
  [0x04F8] = sScapegoatMiniArt,
  [0x04F9] = sSecondCoinTossMiniArt,
  [0x04FA] = sSecretVillageOfTheSpellcastersMiniArt,
  [0x04FB] = sShareThePainMiniArt,
  [0x04FC] = sSixthSenseMiniArt,
  [0x04FD] = sSkilledDarkMagicianMiniArt,
  [0x04FE] = sSkilledWhiteMagicianMiniArt,
  [0x04FF] = sSolemnJudgmentMiniArt,
  [0x0500] = sSparkBlasterMiniArt,
  [0x0501] = sSkyscraper2HeroCityMiniArt,
  [0x0502] = sSpellAbsorptionMiniArt,
  [0x0503] = sSphinxTeleiaMiniArt,
  [0x0504] = sStatueOfTheWickedMiniArt,
  [0x0505] = sStaunchDefenderMiniArt,
  [0x0506] = sStrayLambsMiniArt,
  [0x0507] = sStrongholdTheMovingFortressMiniArt,
  [0x0508] = sSummonerMonkMiniArt,
  [0x0509] = sSummonerOfIllusionsMiniArt,
  [0x050A] = sSuperPolymerizationMiniArt,
  [0x050B] = sTerraformingMiniArt,
  [0x050C] = sTheAForcesMiniArt,
  [0x050D] = sTheAgentOfJudgmentSaturnMiniArt,
  [0x050E] = sTheAgentOfWisdomMercuryMiniArt,
  [0x050F] = sTheClawOfHermosMiniArt,
  [0x0510] = sTheCreatorMiniArt,
  [0x0511] = sTheCreatorIncarnateMiniArt,
  [0x0512] = sTheEyeOfTimaeusMiniArt,
  [0x0513] = sTheFangOfCritiasMiniArt,
  [0x0514] = sTheLawOfTheNormalMiniArt,
  [0x0515] = sTheLegendaryExodiaIncarnateMiniArt,
  [0x0516] = sTheShallowGraveMiniArt,
  [0x0517] = sTheinenTheGreatSphinxMiniArt,
  [0x0518] = sThestalosTheFirestormMonarchMiniArt,
  [0x0519] = sTornadoWallMiniArt,
  [0x051A] = sToonWorldMiniArt,
  [0x051B] = sTornadoBirdMiniArt,
  [0x051C] = sTrapDustshootMiniArt,
  [0x051D] = sUltimateObedientFiendMiniArt,
  [0x051E] = sWataponMiniArt,
  [0x051F] = sWhiteDragonRitualMiniArt,
  [0x0520] = sWildNaturesReleaseMiniArt,
  [0x0521] = sWoughtweilerMiniArt,
  [0x0522] = sYellowGadgetMiniArt,
  [0x0523] = sAlluringMirrorSplitMiniArt,
  [0x0524] = sArcaniteMagicianMiniArt,
  [0x0525] = sArmoryArmMiniArt,
  [0x0526] = sAttackPheromonesMiniArt,
  [0x0527] = sBlackRoseDragonMiniArt,
  [0x0528] = sBlessedWindsMiniArt,
  [0x0529] = sBrionacDragonOfTheIceBarrierMiniArt,
  [0x052A] = sChainMaterialMiniArt,
  [0x052B] = sColossalFighterMiniArt,
  [0x052C] = sCupOfAceMiniArt,
  [0x052D] = sDamageReptileMiniArt,
  [0x052E] = sDarkContactMiniArt,
  [0x052F] = sDarkFusionMiniArt,
  [0x0530] = sDarkMagicAttackMiniArt,
  [0x0531] = sDarkStrikeFighterMiniArt,
  [0x0532] = sDriedWindsMiniArt,
  [0x0533] = sDragonRavineMiniArt,
  [0x0534] = sDragonShrineMiniArt,
  [0x0535] = sEvilDragonAnantaMiniArt,
  [0x0536] = sEvilHeroDarkGaiaMiniArt,
  [0x0537] = sEvilHeroInfernalGainerMiniArt,
  [0x0538] = sEvilHeroInfernalProdigyMiniArt,
  [0x0539] = sEvilHeroInfernalSniperMiniArt,
  [0x053A] = sEvilHeroInfernoWingMiniArt,
  [0x053B] = sEvilHeroLightningGolemMiniArt,
  [0x053C] = sEvilHeroMaliciousEdgeMiniArt,
  [0x053D] = sEvilHeroMaliciousFiendMiniArt,
  [0x053E] = sEvilHeroWildCycloneMiniArt,
  [0x053F] = sGoyoGuardianMiniArt,
  [0x0540] = sGrinderGolemMiniArt,
  [0x0541] = sHarpieChannelerMiniArt,
  [0x0542] = sHarpieDancerMiniArt,
  [0x0543] = sHarpieHarpistMiniArt,
  [0x0544] = sHarpieQueenMiniArt,
  [0x0545] = sHarpiesHuntingGroundMiniArt,
  [0x0546] = sHarpiesPetPhantasmalDragonMiniArt,
  [0x0547] = sHeraldOfPerfectionMiniArt,
  [0x0548] = sHeraldOfUltimatenessMiniArt,
  [0x0549] = sHeroKidMiniArt,
  [0x054A] = sHumidWindsMiniArt,
  [0x054B] = sHystericPartyMiniArt,
  [0x054C] = sHystericSignMiniArt,
  [0x054D] = sIpiriaMiniArt,
  [0x054E] = sJunkWarriorMiniArt,
  [0x054F] = sLightSerpentMiniArt,
  [0x0550] = sLightningWarriorMiniArt,
  [0x0551] = sLonefireBlossomMiniArt,
  [0x0552] = sMoltingEscapeMiniArt,
  [0x0553] = sMysticMineMiniArt,
  [0x0554] = sOfferingToTheSnakeDeityMiniArt,
  [0x0555] = sOshaleonMiniArt,
  [0x0556] = sPowerToolDragonMiniArt,
  [0x0557] = sRedDragonArchfiendMiniArt,
  [0x0558] = sReptilanneRageMiniArt,
  [0x0559] = sReptilianneGardnaMiniArt,
  [0x055A] = sReptilianneGorgonMiniArt,
  [0x055B] = sReptilianneHydraMiniArt,
  [0x055C] = sReptilianneMedusaMiniArt,
  [0x055D] = sReptilianneNagaMiniArt,
  [0x055E] = sReptiliannePoisonMiniArt,
  [0x055F] = sReptilianneScyllaMiniArt,
  [0x0560] = sReptilianneServantMiniArt,
  [0x0561] = sReptilianneSpawnMiniArt,
  [0x0562] = sReptilianneVaskiiMiniArt,
  [0x0563] = sReptilianneViperMiniArt,
  [0x0564] = sReturnOfTheDragonLordsMiniArt,
  [0x0565] = sSilversCryMiniArt,
  [0x0566] = sSnakeRainMiniArt,
  [0x0567] = sSnakeWhistleMiniArt,
  [0x0568] = sStardustDragonMiniArt,
  [0x0569] = sThatGrassLooksGreenerMiniArt,
  [0x056A] = sTheMelodyOfAwakeningDragonMiniArt,
  [0x056B] = sTheWhiteStoneOfAncientsMiniArt,
  [0x056C] = sTheWhiteStoneOfLegendMiniArt,
  [0x056D] = sTriangleEcstasySparkMiniArt,
  [0x056E] = sVennominagaTheDeityOfPoisonousSnakesMiniArt,
  [0x056F] = sVennominonTheKingOfPoisonousSnakesMiniArt,
  [0x0570] = sVenomBoaMiniArt,
  [0x0571] = sVenomBurnMiniArt,
  [0x0572] = sVenomCobraMiniArt,
  [0x0573] = sVenomSerpentMiniArt,
  [0x0574] = sVenomShotMiniArt,
  [0x0575] = sVenomSnakeMiniArt,
  [0x0576] = sVenomSwampMiniArt,
  [0x0577] = sVipersRebirthMiniArt,
  [0x0578] = sYowieMiniArt,
  [0x0579] = sAceOfSwordMiniArt,
  [0x057A] = sAceOfWandMiniArt,
  [0x057B] = sArcanaCallMiniArt,
  [0x057C] = sArcanaForce0TheFoolMiniArt,
  [0x057D] = sArcanaForceExTheDarkRulerMiniArt,
  [0x057E] = sArcanaForceExTheLightRulerMiniArt,
  [0x057F] = sArcanaForceITheMagicianMiniArt,
  [0x0580] = sArcanaForceIiiTheEmpressMiniArt,
  [0x0581] = sArcanaForceIvTheEmperorMiniArt,
  [0x0582] = sArcanaForceViTheLoversMiniArt,
  [0x0583] = sArcanaForceViiTheChariotMiniArt,
  [0x0584] = sArcanaForceXivTemperanceMiniArt,
  [0x0585] = sArcanaForceXviiiTheMoonMiniArt,
  [0x0586] = sArcanaForceXxiTheWorldMiniArt,
  [0x0587] = sAurkusLightswornDruidMiniArt,
  [0x0588] = sCelestiaLightswornAngelMiniArt,
  [0x0589] = sChargeOfTheLightBrigadeMiniArt,
  [0x058A] = sChrysalisChickyMiniArt,
  [0x058B] = sChrysalisDolphinMiniArt,
  [0x058C] = sChrysalisMoleMiniArt,
  [0x058D] = sChrysalisPantailMiniArt,
  [0x058E] = sChrysalisPinnyMiniArt,
  [0x058F] = sCocoonPartyMiniArt,
  [0x0590] = sCocoonRebirthMiniArt,
  [0x0591] = sColosseumCageOfTheGladiatorBeastsMiniArt,
  [0x0592] = sContactMiniArt,
  [0x0593] = sConvertContactMiniArt,
  [0x0594] = sCrossKeeperMiniArt,
  [0x0595] = sEhrenLightswornMonkMiniArt,
  [0x0596] = sElementalHeroAirNeosMiniArt,
  [0x0597] = sElementalHeroAquaNeosMiniArt,
  [0x0598] = sElementalHeroChaosNeosMiniArt,
  [0x0599] = sElementalHeroDarkNeosMiniArt,
  [0x059A] = sElementalHeroFlareNeosMiniArt,
  [0x059B] = sElementalHeroGlowNeosMiniArt,
  [0x059C] = sElementalHeroGrandNeosMiniArt,
  [0x059D] = sElementalHeroMagmaNeosMiniArt,
  [0x059E] = sElementalHeroNebulaNeosMiniArt,
  [0x059F] = sElementalHeroStormNeosMiniArt,
  [0x05A0] = sGaronithLightswornDragonMiniArt,
  [0x05A1] = sGarothLightswornWarriorMiniArt,
  [0x05A2] = sGladiatorBeastAlexanderMiniArt,
  [0x05A3] = sGladiatorBeastAndabataMiniArt,
  [0x05A4] = sGladiatorBeastAndalMiniArt,
  [0x05A5] = sGladiatorBeastAttorixMiniArt,
  [0x05A6] = sGladiatorBeastAugustusMiniArt,
  [0x05A7] = sGladiatorBeastBattleHalberdMiniArt,
  [0x05A8] = sGladiatorBeastBestiariMiniArt,
  [0x05A9] = sGladiatorBeastDariusMiniArt,
  [0x05AA] = sGladiatorBeastDimacariMiniArt,
  [0x05AB] = sGladiatorBeastEquesteMiniArt,
  [0x05AC] = sGladiatorBeastEssedariiMiniArt,
  [0x05AD] = sGladiatorBeastGaiodiazMiniArt,
  [0x05AE] = sGladiatorBeastGyzarusMiniArt,
  [0x05AF] = sGladiatorBeastHeraklinosMiniArt,
  [0x05B0] = sGladiatorBeastHoplomusMiniArt,
  [0x05B1] = sGladiatorBeastLaquariMiniArt,
  [0x05B2] = sGladiatorBeastMurmilloMiniArt,
  [0x05B3] = sGladiatorBeastNerokiusMiniArt,
  [0x05B4] = sGladiatorBeastOctaviusMiniArt,
  [0x05B5] = sGladiatorBeastRetiariMiniArt,
  [0x05B6] = sGladiatorBeastSagittariiMiniArt,
  [0x05B7] = sGladiatorBeastSamniteMiniArt,
  [0x05B8] = sGladiatorBeastSecutorMiniArt,
  [0x05B9] = sGladiatorBeastSpartacusMiniArt,
  [0x05BA] = sGladiatorBeastToraxMiniArt,
  [0x05BB] = sGladiatorBeastTygeriusMiniArt,
  [0x05BC] = sGladiatorBeastWarChariotMiniArt,
  [0x05BD] = sGladiatorBeastsBattleArchfiendShieldMiniArt,
  [0x05BE] = sGladiatorBeastsBattleGladiusMiniArt,
  [0x05BF] = sGladiatorBeastsBattleManicaMiniArt,
  [0x05C0] = sGloriousIllusionMiniArt,
  [0x05C1] = sInstantNeoSpaceMiniArt,
  [0x05C2] = sJainLightswornPaladinMiniArt,
  [0x05C3] = sJenisLightswornMenderMiniArt,
  [0x05C4] = sKnightOfPentaclesMiniArt,
  [0x05C5] = sLightBarrierMiniArt,
  [0x05C6] = sLightForceMiniArt,
  [0x05C7] = sLightOfDestructionMiniArt,
  [0x05C8] = sLightSpiralMiniArt,
  [0x05C9] = sLightswornBarrierMiniArt,
  [0x05CA] = sLightswornSabreMiniArt,
  [0x05CB] = sLuminaLightswornSummonerMiniArt,
  [0x05CC] = sLylaLightswornSorceressMiniArt,
  [0x05CD] = sMichaelTheArchLightswornMiniArt,
  [0x05CE] = sMinervaTheExhaltedLightswornMiniArt,
  [0x05CF] = sMiracleContactMiniArt,
  [0x05D0] = sMoonTokenMiniArt,
  [0x05D1] = sNeoSpaceMiniArt,
  [0x05D2] = sNeoSpaceConnectorMiniArt,
  [0x05D3] = sNeoSpacianAirHummingbirdMiniArt,
  [0x05D4] = sNeoSpacianAquaDolphinMiniArt,
  [0x05D5] = sNeoSpacianDarkPantherMiniArt,
  [0x05D6] = sNeoSpacianFlareScarabMiniArt,
  [0x05D7] = sNeoSpacianGlowMossMiniArt,
  [0x05D8] = sNeoSpacianGrandMoleMiniArt,
  [0x05D9] = sNexMiniArt,
  [0x05DA] = sNextMiniArt,
  [0x05DB] = sPentacleOfAceMiniArt,
  [0x05DC] = sRaidenHandOfTheLightswornMiniArt,
  [0x05DD] = sRealmOfLightMiniArt,
  [0x05DE] = sRescueCatMiniArt,
  [0x05DF] = sRescueRabbitMiniArt,
  [0x05E0] = sReversalOfFateMiniArt,
  [0x05E1] = sRinyanLightswornRogueMiniArt,
  [0x05E2] = sRykoLightswornHunterMiniArt,
  [0x05E3] = sShireLightswornSpiritMiniArt,
  [0x05E4] = sSolarRechargeMiniArt,
  [0x05E5] = sSuitOfSwordXMiniArt,
  [0x05E6] = sThumbsDownMiniArt,
  [0x05E7] = sTourOfDoomMiniArt,
  [0x05E8] = sTrojanGladiatorBeastMiniArt,
  [0x05E9] = sTwlightTwinDragonsMiniArt,
  [0x05EA] = sVanquishingLightMiniArt,
  [0x05EB] = sWulfLightswornBeastMiniArt,
  [0x05EC] = sAllOutAttacksMiniArt,
  [0x05ED] = sAncientFairyDragonMiniArt,
  [0x05EE] = sAncientGearMiniArt,
  [0x05EF] = sAncientGearBeastMiniArt,
  [0x05F0] = sAncientGearCannonMiniArt,
  [0x05F1] = sAncientGearCastleMiniArt,
  [0x05F2] = sAncientGearDrillMiniArt,
  [0x05F3] = sAncientGearEngineerMiniArt,
  [0x05F4] = sAncientGearExplosiveMiniArt,
  [0x05F5] = sAncientGearFactoryMiniArt,
  [0x05F6] = sAncientGearFistMiniArt,
  [0x05F7] = sAncientGearGadjiltronChimeraMiniArt,
  [0x05F8] = sAncientGearGadjiltronDragonMiniArt,
  [0x05F9] = sAncientGearGolemMiniArt,
  [0x05FA] = sAncientGearKnightMiniArt,
  [0x05FB] = sAncientGearSoldierMiniArt,
  [0x05FC] = sAncientGearTankMiniArt,
  [0x05FD] = sAncientGearWorkshopMiniArt,
  [0x05FE] = sAncientLeafMiniArt,
  [0x05FF] = sAncientSacredWyvernMiniArt,
  [0x0600] = sArcanaKnightJokerMiniArt,
  [0x0601] = sArcaneBarrierMiniArt,
  [0x0602] = sArmityleTheChaosPhantasmMiniArt,
  [0x0603] = sBabycerasaurusMiniArt,
  [0x0604] = sBarrierStatueOfTheStormwindsMiniArt,
  [0x0605] = sBattleManiaMiniArt,
  [0x0606] = sBigEvolutionPillMiniArt,
  [0x0607] = sBlackWingedDragonMiniArt,
  [0x0608] = sBeastMachineKingBarbarosUrMiniArt,
  [0x0609] = sChainStrikeMiniArt,
  [0x060A] = sChainSummoningMiniArt,
  [0x060B] = sCoralDragonMiniArt,
  [0x060C] = sCrimsonBladerMiniArt,
  [0x060D] = sCrossDimensonalDuelMiniArt,
  [0x060E] = sDarkHorusMiniArt,
  [0x060F] = sDarkblazeDragonMiniArt,
  [0x0610] = sBootUpSoldierDreadDynamoMiniArt,
  [0x0611] = sDamageEqualsReptileMiniArt,
  [0x0612] = sDeSynchroMiniArt,
  [0x0613] = sDemiseKingOfArmageddonMiniArt,
  [0x0614] = sDoubleToolCAndDMiniArt,
  [0x0615] = sEndOfTheWorldMiniArt,
  [0x0616] = sEvolzarDolkkaMiniArt,
  [0x0617] = sExchangeOfTheSpiritMiniArt,
  [0x0618] = sFactoryOfOneHundredMachinesMiniArt,
  [0x0619] = sFieldBarrierMiniArt,
  [0x061A] = sFlameRulerMiniArt,
  [0x061B] = sFormulaSynchronMiniArt,
  [0x061C] = sFossilExcavationMiniArt,
  [0x061D] = sGadgetBoxMiniArt,
  [0x061E] = sGeartownMiniArt,
  [0x061F] = sGladiatorProvingGroundMiniArt,
  [0x0620] = sGrandConvergenceMiniArt,
  [0x0621] = sGreatPoseidonBeetleMiniArt,
  [0x0622] = sGreenBaboonDefenderOfTheForestMiniArt,
  [0x0623] = sGungnirDragonOfTheIceBarrierMiniArt,
  [0x0624] = sHeraldOfUlimatenessMiniArt,
  [0x0625] = sHonestMiniArt,
  [0x0626] = sDragonsMirrorMiniArt,
  [0x0627] = sHuntingInstinctMiniArt,
  [0x0628] = sIcarusAttackMiniArt,
  [0x0629] = sJunkSynchronMiniArt,
  [0x062A] = sLevelTuningMiniArt,
  [0x062B] = sLeviairTheSeaDragonMiniArt,
  [0x062C] = sLifeStreamDragonMiniArt,
  [0x062D] = sMacroCosmosMiniArt,
  [0x062E] = sMagicalArmShieldMiniArt,
  [0x062F] = sMagicalMarionetteMiniArt,
  [0x0630] = sMagiciansCircleMiniArt,
  [0x0631] = sMagnaDragoMiniArt,
  [0x0632] = sMirageDragonMiniArt,
  [0x0633] = sMontageDragonMiniArt,
  [0x0634] = sMorphtronicAcceleratorMiniArt,
  [0x0635] = sMorphtronicBindMiniArt,
  [0x0636] = sMorphtronicBoardenMiniArt,
  [0x0637] = sMorphtronicBoomboxenMiniArt,
  [0x0638] = sMorphtronicCameranMiniArt,
  [0x0639] = sMorphtronicCelfonMiniArt,
  [0x063A] = sMorphtronicClockenMiniArt,
  [0x063B] = sMorphtronicConverterMiniArt,
  [0x063C] = sMorphtronicCordMiniArt,
  [0x063D] = sMorphtronicDatatronMiniArt,
  [0x063E] = sMorphtronicEarfonMiniArt,
  [0x063F] = sMorphtronicEngineMiniArt,
  [0x0640] = sMorphtronicForcefieldMiniArt,
  [0x0641] = sMorphtronicImpactReturnMiniArt,
  [0x0642] = sMorphtronicLantronMiniArt,
  [0x0643] = sMorphtronicMagnenMiniArt,
  [0x0644] = sMorphtronicMagnenBarMiniArt,
  [0x0645] = sMorphtronicMapMiniArt,
  [0x0646] = sMorphtronicMonitronMiniArt,
  [0x0647] = sMorphtronicRadionMiniArt,
  [0x0648] = sMorphtronicRemotenMiniArt,
  [0x0649] = sMorphtronicRepairUnitMiniArt,
  [0x064A] = sMorphtronicRustyEngineMiniArt,
  [0x064B] = sMorphtronicScannenMiniArt,
  [0x064C] = sMorphtronicScopenMiniArt,
  [0x064D] = sMorphtronicSlingenMiniArt,
  [0x064E] = sMorphtronicMixupMiniArt,
  [0x064F] = sMorphtronicSmartfonMiniArt,
  [0x0650] = sMorphtronicStaplenMiniArt,
  [0x0651] = sMorphtronicTelefonMiniArt,
  [0x0652] = sMorphtronicVacuumenMiniArt,
  [0x0653] = sMorphtronicVideonMiniArt,
  [0x0654] = sNaturiaBeastMiniArt,
  [0x0655] = sNitroWarriorMiniArt,
  [0x0656] = sPowerFilterMiniArt,
  [0x0657] = sPseudoSpaceMiniArt,
  [0x0658] = sRainbowDarkDragonMiniArt,
  [0x0659] = sRoadWarriorMiniArt,
  [0x065A] = sScrapIronScarecrowMiniArt,
  [0x065B] = sSilentMagicianLv4MiniArt,
  [0x065C] = sSilentMagicianLv8MiniArt,
  [0x065D] = sSpellChronicleMiniArt,
  [0x065E] = sSpellGearMiniArt,
  [0x065F] = sOverflowingTreasureMiniArt,
  [0x0660] = sSpellStrikerMiniArt,
  [0x0661] = sTGHyperLibrarianMiniArt,
  [0x0662] = sTatsunokoMiniArt,
  [0x0663] = sTrishulaDragonOfTheIceBarrierMiniArt,
  [0x0664] = sTuningwareMiniArt,
  [0x0665] = sTurboBoosterMiniArt,
  [0x0666] = sTurboCannonMiniArt,
  [0x0667] = sTurboRocketMiniArt,
  [0x0668] = sTurboSynchronMiniArt,
  [0x0669] = sTyrannoInfinityMiniArt,
  [0x066A] = sUltimateAncientGearGolemMiniArt,
  [0x066B] = sUltimateTyrannoMiniArt,
  [0x066C] = sUnstableEvolutionMiniArt,
  [0x066D] = sUrgentTuningMiniArt,
  [0x066E] = sWarriorOfAtlantisMiniArt,
  [0x066F] = sWaterhazardMiniArt,
  [0x0670] = sWeaponChangeMiniArt,
  [0x0671] = sWetlandsMiniArt,
  [0x0672] = sXSaberAirbellumMiniArt,
  [0x0673] = sACatOfIllOmenMiniArt,
  [0x0674] = sAmazonessBabyTigerMiniArt,
  [0x0675] = sAmazonessPetLigerMiniArt,
  [0x0676] = sAmazonessSageMiniArt,
  [0x0677] = sAmazonessScoutsMiniArt,
  [0x0678] = sAmazonessFightingSpiritMiniArt,
  [0x0679] = sAmazonessSpellcasterMiniArt,
  [0x067A] = sAnteMiniArt,
  [0x067B] = sAquaJetMiniArt,
  [0x067C] = sAmazonessTraineeMiniArt,
  [0x067D] = sAnOwlOfLuckMiniArt,
  [0x067E] = sAtlanteanAttackSquadMiniArt,
  [0x067F] = sAtlanteanDragoonsMiniArt,
  [0x0680] = sAtlanteanHeavyInfantryMiniArt,
  [0x0681] = sAtlanteanMarksmanMiniArt,
  [0x0682] = sBeastKingBarbarosMiniArt,
  [0x0683] = sChainsawInsectMiniArt,
  [0x0684] = sCharmOfShabtiMiniArt,
  [0x0685] = sBazooTheSoulEaterMiniArt,
  [0x0686] = sDoubleCycloneMiniArt,
  [0x0687] = sForbiddenChaliceMiniArt,
  [0x0688] = sForbiddenDressMiniArt,
  [0x0689] = sForbiddenLanceMiniArt,
  [0x068A] = sDramaticRescueMiniArt,
  [0x068B] = sForgottenTempleOfTheDeepMiniArt,
  [0x068C] = sClearViceDragonMiniArt,
  [0x068D] = sCyberneticMagicianMiniArt,
  [0x068E] = sDarklordDesireMiniArt,
  [0x068F] = sDeepSeaDivaMiniArt,
  [0x0690] = sEnragedBattleOxMiniArt,
  [0x0691] = sFogKingMiniArt,
  [0x0692] = sGagagigoTheRisenMiniArt,
  [0x0693] = sGoldenHomunculusMiniArt,
  [0x0694] = sFusilierDragonTheDualModeBeastMiniArt,
  [0x0695] = sGravekeepersCannonholderMiniArt,
  [0x0696] = sGravekeepersChiefMiniArt,
  [0x0697] = sGravekeepersCommandantMiniArt,
  [0x0698] = sGravekeepersCurseMiniArt,
  [0x0699] = sGravekeepersDescendantMiniArt,
  [0x069A] = sGravekeepersGuardMiniArt,
  [0x069B] = sGravekeepersInscriptionMiniArt,
  [0x069C] = sGravekeepersPriestessMiniArt,
  [0x069D] = sGravekeepersRecruiterMiniArt,
  [0x069E] = sGravekeepersShamanMiniArt,
  [0x069F] = sGravekeepersSpearSoldierMiniArt,
  [0x06A0] = sGravekeepersSpyMiniArt,
  [0x06A1] = sGravekeepersSteleMiniArt,
  [0x06A2] = sGravekeepersTrapMiniArt,
  [0x06A3] = sGravekeepersVassalMiniArt,
  [0x06A4] = sHalfCounterMiniArt,
  [0x06A5] = sInfectedMailMiniArt,
  [0x06A6] = sInfernoFireBlastMiniArt,
  [0x06A7] = sInfernoTempestMiniArt,
  [0x06A8] = sLemuriaTheForgottenCityMiniArt,
  [0x06A9] = sHeliosDuoMegistusMiniArt,
  [0x06AA] = sHeliosThePrimordialSunMiniArt,
  [0x06AB] = sHeliosTriceMegistusMiniArt,
  [0x06AC] = sLadyOfDMiniArt,
  [0x06AD] = sLevelEaterMiniArt,
  [0x06AE] = sLightrayDaedalusMiniArt,
  [0x06AF] = sLightrayGearfriedMiniArt,
  [0x06B0] = sGravekeepersVisionaryMiniArt,
  [0x06B1] = sGravekeepersWatcherMiniArt,
  [0x06B2] = sMasterHyperionMiniArt,
  [0x06B3] = sMezukiMiniArt,
  [0x06B4] = sNecrofaceMiniArt,
  [0x06B5] = sMorayOfGreedMiniArt,
  [0x06B6] = sOilMiniArt,
  [0x06B7] = sOneDayOfPeaceMiniArt,
  [0x06B8] = sPotOfAvariceMiniArt,
  [0x06B9] = sReasoningMiniArt,
  [0x06BA] = sNumber39UtopiaMiniArt,
  [0x06BB] = sOceanDragonLordNeoDaedalusMiniArt,
  [0x06BC] = sPoseidraTheAtlanteanDragonMiniArt,
  [0x06BD] = sMaxxCMiniArt,
  [0x06BE] = sObliterateBlazeMiniArt,
  [0x06BF] = sQueensPawnMiniArt,
  [0x06C0] = sRiteOfSpiritMiniArt,
  [0x06C1] = sSoulLevyMiniArt,
  [0x06C2] = sRoyalTributeMiniArt,
  [0x06C3] = sSalvageMiniArt,
  [0x06C4] = sShardOfGreedMiniArt,
  [0x06C5] = sSurfaceMiniArt,
  [0x06C6] = sSilentSwordsmanLv3MiniArt,
  [0x06C7] = sSilentSwordsmanLv5MiniArt,
  [0x06C8] = sSilentSwordsmanLv7MiniArt,
  [0x06C9] = sSoulAbsorbingBoneTowerMiniArt,
  [0x06CA] = sSpinedGillmanMiniArt,
  [0x06CB] = sSubstitoadMiniArt,
  [0x06CC] = sTheAgentOfDestructionVenusMiniArt,
  [0x06CD] = sTheAgentOfEntropyUranusMiniArt,
  [0x06CE] = sTheAgentOfMiraclesJupiterMiniArt,
  [0x06CF] = sTheSacredWatersInTheSkyMiniArt,
  [0x06D0] = sTwisterMiniArt,
  [0x06D1] = sTheCalculatorMiniArt,
  [0x06D2] = sThunderEndDragonMiniArt,
  [0x06D3] = sTreebornFrogMiniArt,
  [0x06D4] = sTroopDragonMiniArt,
  [0x06D5] = sTualatinMiniArt,
  [0x06D6] = sVictoriaMiniArt,
  [0x06D7] = sWarmWormMiniArt,
  [0x06D8] = sWhiteHornedDragonMiniArt,
  [0x06D9] = sZeradiasHeraldOfHeavenMiniArt,
  [0x06DA] = sTheAgentOfMysteruEarthMiniArt,
};
