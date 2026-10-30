#include "global.h"

#define NUM_CUSTOM_NAME_SORT_CARDS 347

static const u8 sAmazonChainMasterSortName[] APPEND_RODATA = "Amazoness Chain Master";
static const u8 sAmazonFighterSortName[] APPEND_RODATA = "Amazoness Fighter";
static const u8 sAmazonSwordWomanSortName[] APPEND_RODATA = "Amazoness Sword Woman";
static const u8 sSorcererOfDarkMagicSortName[] APPEND_RODATA = "Sorcerer of Dark Magic";
static const u8 sDeckDestructionVirusSortName[] APPEND_RODATA = "Deck Destruction Virus";
static const u8 sMagiciansValkyriaSortName[] APPEND_RODATA = "Magician's Valkyria";
static const u8 sBlueEyesShiningDragonSortName[] APPEND_RODATA = "Blue-Eyes Shining Dragon";
static const u8 sPaladinOfWhiteDragonSortName[] APPEND_RODATA = "Paladin Of White Dragon";
static const u8 sCardOfSanctitySortName[] APPEND_RODATA = "Card Of Sanctity";
static const u8 sShieldAndSwordSortName[] APPEND_RODATA = "Shield And Sword";
static const u8 sChainEnergySortName[] APPEND_RODATA = "Chain Energy";
static const u8 sSpellCancellerSortName[] APPEND_RODATA = "Spell Canceller";
static const u8 sExchangeSortName[] APPEND_RODATA = "Exchange";
static const u8 sCopycatSortName[] APPEND_RODATA = "Copycat";
static const u8 sMagePowerSortName[] APPEND_RODATA = "Mage Power";
static const u8 sKaibamanSortName[] APPEND_RODATA = "Kaibaman";
static const u8 sUltimateOfferingSortName[] APPEND_RODATA = "Ultimate Offering";
static const u8 sUnitedWeStandSortName[] APPEND_RODATA = "United We Stand";
static const u8 sWaveMotionCannonSortName[] APPEND_RODATA = "Wave Motion Cannon";
static const u8 sStJoanSortName[] APPEND_RODATA = "St Joan";
static const u8 sPyramidOfLightSortName[] APPEND_RODATA = "Pyramid of Light";
static const u8 sSoulExchangeSortName[] APPEND_RODATA = "Soul Exchange";
static const u8 sMysticalSpaceTyphoonSortName[] APPEND_RODATA = "Mystical Space Typhoon";
static const u8 sRareMetalDragonSortName[] APPEND_RODATA = "Rare Metal Dragon";
static const u8 sDoubleSummonSortName[] APPEND_RODATA = "Double Summon";
static const u8 sObnoxiousCelticGuardianSortName[] APPEND_RODATA = "Obnoxious Celtic Guardian";
static const u8 sMaskOfRestrictSortName[] APPEND_RODATA = "Mask of Restrict";
static const u8 sFairyBoxSortName[] APPEND_RODATA = "Fairy Box";
static const u8 sCostDownSortName[] APPEND_RODATA = "Cost Down";
static const u8 sAncientRulesSortName[] APPEND_RODATA = "Ancient Rules";
static const u8 sMagicJammerSortName[] APPEND_RODATA = "Magic Jammer";
static const u8 sSealOfOrichalcosSortName[] APPEND_RODATA = "Seal of Orichalcos";
static const u8 sFamiliarKnightSortName[] APPEND_RODATA = "Familiar Knight";
static const u8 sRiryokuSortName[] APPEND_RODATA = "Riryoku";
static const u8 sSpearDragonSortName[] APPEND_RODATA = "Spear Dragon";
static const u8 sSagesStoneSortName[] APPEND_RODATA = "Sage's Stone";
static const u8 sBowganianSortName[] APPEND_RODATA = "Bowganian";
static const u8 sDarkMagicCurtainSortName[] APPEND_RODATA = "Dark Magic Curtain";
static const u8 sCatsEarTribeSortName[] APPEND_RODATA = "Cat's Ear Tribe";
static const u8 sCureMermaidSortName[] APPEND_RODATA = "Cure Mermaid";
static const u8 sDesKoalaSortName[] APPEND_RODATA = "Des Koala";
static const u8 sSkillDrainSortName[] APPEND_RODATA = "Skill Drain";
static const u8 sGuardianTreasureSortName[] APPEND_RODATA = "Guardian Treasure";
static const u8 sJarOfGreedSortName[] APPEND_RODATA = "Jar of Greed";
static const u8 sMadSwordBeastSortName[] APPEND_RODATA = "Mad Sword Beast";
static const u8 sOjamaTrioSortName[] APPEND_RODATA = "Ojama Trio";
static const u8 sLusterDragonSortName[] APPEND_RODATA = "Luster Dragon";
static const u8 sMysticalShineBallSortName[] APPEND_RODATA = "Mystical Shine Ball";
static const u8 sGoblinThiefSortName[] APPEND_RODATA = "Goblin Thief";
static const u8 sHayabusaKnightSortName[] APPEND_RODATA = "Hayabusa Knight";
static const u8 sMagicCylinderSortName[] APPEND_RODATA = "Magic Cylinder";
static const u8 sBlockAttackSortName[] APPEND_RODATA = "Block Attack";
static const u8 sDelinquentDuoSortName[] APPEND_RODATA = "Delinquent Duo";
static const u8 sDrainingShieldSortName[] APPEND_RODATA = "Draining Shield";
static const u8 sMeteorOfDestructionSortName[] APPEND_RODATA = "Meteor of Destruction";
static const u8 sTollSortName[] APPEND_RODATA = "Toll";
static const u8 sRainOfMercySortName[] APPEND_RODATA = "Rain of Mercy";
static const u8 sSolarFlareDragonSortName[] APPEND_RODATA = "Solar Flare Dragon";
static const u8 sYataGarasuSortName[] APPEND_RODATA = "Yata-Garasu";
static const u8 sUpstartGoblinSortName[] APPEND_RODATA = "Upstart Goblin";
static const u8 sNegateAttackSortName[] APPEND_RODATA = "Negate Attack";
static const u8 sReloadSortName[] APPEND_RODATA = "Reload";
static const u8 sMaraudingCaptainSortName[] APPEND_RODATA = "Marauding Captain";
static const u8 sSecretBarrelSortName[] APPEND_RODATA = "Secret Barrel";
static const u8 sRobbinGoblinSortName[] APPEND_RODATA = "Robbin' Goblin";
static const u8 sRobbinZombieSortName[] APPEND_RODATA = "Robbin' Zombie";
static const u8 sCallOfTheHauntedSortName[] APPEND_RODATA = "Call of the Haunted";
static const u8 sKaiserGliderSortName[] APPEND_RODATA = "Kaiser Glider";
static const u8 sPiranhaArmySortName[] APPEND_RODATA = "Piranha Army";
static const u8 sMoisterCreatureSortName[] APPEND_RODATA = "Moister Creature";
static const u8 sWhiteMagicianPikeruSortName[] APPEND_RODATA = "White Magician Pikeru";
static const u8 sEbonMagicianCurranSortName[] APPEND_RODATA = "Ebon Magician Curran";
static const u8 sWeatherReportSortName[] APPEND_RODATA = "Weather Report";
static const u8 sWarriorOfZeraSortName[] APPEND_RODATA = "Warrior of Zera";
static const u8 sTimeSealSortName[] APPEND_RODATA = "Time Seal";
static const u8 sThousandEnergySortName[] APPEND_RODATA = "Thousand Energy";
static const u8 sTheDarkDoorSortName[] APPEND_RODATA = "The Dark Door";
static const u8 sSwiftGaiaTheFierceKnightSortName[] APPEND_RODATA = "Swift Gaia The Fierce Knight";
static const u8 sSelfDestructButtonSortName[] APPEND_RODATA = "Self-Destruct Button";
static const u8 sSkullInvitationSortName[] APPEND_RODATA = "Skull Invitation";
static const u8 sNightmareHorseSortName[] APPEND_RODATA = "Nightmare Horse";
static const u8 sVampireBabySortName[] APPEND_RODATA = "Vampire Baby";
static const u8 sTheForcefulSentrySortName[] APPEND_RODATA = "The Forceful Sentry";
static const u8 sTerrorkingSalmonSortName[] APPEND_RODATA = "Terrorking Salmon";
static const u8 sSasukeSamuraiSortName[] APPEND_RODATA = "Sasuke Samurai";
static const u8 sMaryokutaiSortName[] APPEND_RODATA = "Maryokutai";
static const u8 sMermaidKnightSortName[] APPEND_RODATA = "Mermaid Knight";
static const u8 sMefistTheInfernalGeneralSortName[] APPEND_RODATA = "Mefist The Infernal General";
static const u8 sGuardianAngelJoanSortName[] APPEND_RODATA = "Guardian Angel Joan";
static const u8 sPetenTheDarkClownSortName[] APPEND_RODATA = "Peten The Dark Clown";
static const u8 sLimiterRemovalSortName[] APPEND_RODATA = "Limiter Removal";
static const u8 sJustDesertsSortName[] APPEND_RODATA = "Just Deserts";
static const u8 sGilasaurusSortName[] APPEND_RODATA = "Gilasaurus";
static const u8 sGravityBindSortName[] APPEND_RODATA = "Gravity Bind";
static const u8 sGiftOfTheMysticalElfSortName[] APPEND_RODATA = "Gift Of The Mystical Elf";
static const u8 sRecklessGreedSortName[] APPEND_RODATA = "Reckless Greed";
static const u8 sAirknightParshathSortName[] APPEND_RODATA = "Airknight Parshath";
static const u8 sAmphibiousBugrothMk3SortName[] APPEND_RODATA = "Amphibious Bugroth MK-3";
static const u8 sBlackTyrannoSortName[] APPEND_RODATA = "Black Tyranno";
static const u8 sBlastingTheRuinsSortName[] APPEND_RODATA = "Blasting The Ruins";
static const u8 sCurseOfDarknessSortName[] APPEND_RODATA = "Curse Of Darkness";
static const u8 sCoffinSellerSortName[] APPEND_RODATA = "Coffin Seller";
static const u8 sCardDestructionSortName[] APPEND_RODATA = "Card Destruction";
static const u8 sDarkRoomOfNightmareSortName[] APPEND_RODATA = "Dark Room Of Nightmare";
static const u8 sDarkDriceratopsSortName[] APPEND_RODATA = "Dark Driceratops";
static const u8 sGracefulCharitySortName[] APPEND_RODATA = "Graceful Charity";
static const u8 sGreatMajuGarzettSortName[] APPEND_RODATA = "Great Maju Garzett";
static const u8 sTrianglePowerSortName[] APPEND_RODATA = "Triangle Power";
static const u8 sTwinSwordsOfFlashingLightTryceSortName[] APPEND_RODATA = "Twin Swords of Flashing Light - Tryce";
static const u8 sThousandKnivesSortName[] APPEND_RODATA = "Thousand Knives";
static const u8 sSoulTakerSortName[] APPEND_RODATA = "Soul Taker";
static const u8 sSolarRaySortName[] APPEND_RODATA = "Solar Ray";
static const u8 sSolemnWishesSortName[] APPEND_RODATA = "Solemn Wishes";
static const u8 sStealthBirdSortName[] APPEND_RODATA = "Stealth Bird";
static const u8 sNeedleBurrowerSortName[] APPEND_RODATA = "Needle Burrower";
static const u8 sKa2DesScissorsSortName[] APPEND_RODATA = "KA-2 Des Scissors";
static const u8 sImperialOrderSortName[] APPEND_RODATA = "Imperial Order";
static const u8 sGrenMajuDaEizaSortName[] APPEND_RODATA = "Gren Maju Da Eiza";
static const u8 sRoyalDecreeSortName[] APPEND_RODATA = "Royal Decree";
static const u8 sReaperOnTheNightmareSortName[] APPEND_RODATA = "Reaper on the Nightmare";
static const u8 sNegativeEnergySortName[] APPEND_RODATA = "Negative Energy";
static const u8 sMatazaTheZapperSortName[] APPEND_RODATA = "Mataza the Zapper";
static const u8 sDoubleCostonSortName[] APPEND_RODATA = "Double Coston";
static const u8 sPreciousCardsFromBeyondSortName[] APPEND_RODATA = "Precious Cards From Beyond";
static const u8 sTyrantDragonSortName[] APPEND_RODATA = "Tyrant Dragon";
static const u8 sFinalCountdownSortName[] APPEND_RODATA = "Final Countdown";
static const u8 sAbsorbingKidFromTheSkySortName[] APPEND_RODATA = "Absorbing Kid from the Sky";
static const u8 sArsenalBugSortName[] APPEND_RODATA = "Arsenal Bug";
static const u8 sBurningLandSortName[] APPEND_RODATA = "Burning Land";
static const u8 sBattleFootballerSortName[] APPEND_RODATA = "Battle Footballer";
static const u8 sDancingFairySortName[] APPEND_RODATA = "Dancing Fairy";
static const u8 sSpiritOfTheBreezeSortName[] APPEND_RODATA = "Spirit of the Breeze";
static const u8 sDropOffSortName[] APPEND_RODATA = "Drop Off";
static const u8 sGoblinKingSortName[] APPEND_RODATA = "Goblin King";
static const u8 sGranadoraSortName[] APPEND_RODATA = "Granadora";
static const u8 sHyperHammerheadSortName[] APPEND_RODATA = "Hyper Hammerhead";
static const u8 sGyakuGirePandaSortName[] APPEND_RODATA = "Gyaku-Gire Panda";
static const u8 sGracefulDiceSortName[] APPEND_RODATA = "Graceful Dice";
static const u8 sBerserkGorillaSortName[] APPEND_RODATA = "Berserk Gorilla";
static const u8 sChaosGreedSortName[] APPEND_RODATA = "Chaos Greed";
static const u8 sBookOfMoonSortName[] APPEND_RODATA = "Book of Moon";
static const u8 sBurningAlgaeSortName[] APPEND_RODATA = "Burning Algae";
static const u8 sDarklordMarieSortName[] APPEND_RODATA = "Darklord Marie";
static const u8 sFenrirSortName[] APPEND_RODATA = "Fenrir";
static const u8 sMagicalMerchantSortName[] APPEND_RODATA = "Magical Merchant";
static const u8 sRaregoldArmorSortName[] APPEND_RODATA = "Raregold Armor";
static const u8 sSpiritReaperSortName[] APPEND_RODATA = "Spirit Reaper";
static const u8 sThunderCrashSortName[] APPEND_RODATA = "Thunder Crash";
static const u8 sTorpedoFishSortName[] APPEND_RODATA = "Torpedo Fish";
static const u8 sSevenToolsOfTheBanditSortName[] APPEND_RODATA = "Seven Tools of the Bandit";
static const u8 sRivalryOfWarlordsSortName[] APPEND_RODATA = "Rivalry of Warlords";
static const u8 sRingOfDestructionSortName[] APPEND_RODATA = "Ring of Destruction";
static const u8 sSasukeSamurai2SortName[] APPEND_RODATA = "Sasuke Samurai #2";
static const u8 sSasukeSamurai3SortName[] APPEND_RODATA = "Sasuke Samurai #3";
static const u8 sServantOfCatabolismSortName[] APPEND_RODATA = "Servant of Catabolism";
static const u8 sManThroTroSortName[] APPEND_RODATA = "Man-Thro-Thro";
static const u8 sLevelLimitAreaBSortName[] APPEND_RODATA = "Level Limit Area B";
static const u8 sSpiritRyuSortName[] APPEND_RODATA = "Spirit Ryu";
static const u8 sAmazonessTigerSortName[] APPEND_RODATA = "Amazoness Tiger";
static const u8 sBlastHeldByATributeSortName[] APPEND_RODATA = "Blast Held by a Tribute";
static const u8 sDDWarriorSortName[] APPEND_RODATA = "D.D. Warrior";
static const u8 sConfiscationSortName[] APPEND_RODATA = "Confiscation";
static const u8 sBreakerTheMagicalWarriorSortName[] APPEND_RODATA = "Breaker the Magical Warrior";
static const u8 sDesKangarooSortName[] APPEND_RODATA = "Des Kangaroo";
static const u8 sDrillagoSortName[] APPEND_RODATA = "Drillago";
static const u8 sDarkSnakeSyndromeSortName[] APPEND_RODATA = "Dark Snake Syndrome";
static const u8 sJarRobberSortName[] APPEND_RODATA = "Jar Robber";
static const u8 sGravekeepersServantSortName[] APPEND_RODATA = "Gravekeeper's Servant";
static const u8 sDiceJarSortName[] APPEND_RODATA = "Dice Jar";
static const u8 sKnightsTitleSortName[] APPEND_RODATA = "Knight's Title";
static const u8 sJowlsOfDarkDemiseSortName[] APPEND_RODATA = "Jowls of Dark Demise";
static const u8 sKishidoSpiritSortName[] APPEND_RODATA = "Kishido Spirit";
static const u8 sPossessedDarkSoulSortName[] APPEND_RODATA = "Possessed Dark Soul";
static const u8 sRoyalKnightSortName[] APPEND_RODATA = "Royal Knight";
static const u8 sTheThingInTheCraterSortName[] APPEND_RODATA = "The Thing in the Crater";
static const u8 sCreatureSwapSortName[] APPEND_RODATA = "Creature Swap";
static const u8 sLesserFiendSortName[] APPEND_RODATA = "Lesser Fiend";
static const u8 sSpiritOfThePotOfGreedSortName[] APPEND_RODATA = "Spirit of the Pot of Greed";
static const u8 sZaborgTheThunderMonarchSortName[] APPEND_RODATA = "Zaborg the Thunder Monarch";
static const u8 sBottomlessShiftingSandSortName[] APPEND_RODATA = "Bottomless Shifting Sand";
static const u8 sFirePrincessSortName[] APPEND_RODATA = "Fire Princess";
static const u8 sInvaderOfTheThroneSortName[] APPEND_RODATA = "Invader of the Throne";
static const u8 sTheFluteOfSummoningDragonSortName[] APPEND_RODATA = "The Flute of Summoning Dragon";
static const u8 sSpiritCallerSortName[] APPEND_RODATA = "Spirit Caller";
static const u8 sVengefulBogSpiritSortName[] APPEND_RODATA = "Vengeful Bog Spirit";
static const u8 sWallOfRevealingLightSortName[] APPEND_RODATA = "Wall of Revealing Light";
static const u8 sWorldSuppressionSortName[] APPEND_RODATA = "World Suppression";
static const u8 sRyuKishinClownSortName[] APPEND_RODATA = "Ryu-Kishin Clown";
static const u8 sDarkDustSpiritSortName[] APPEND_RODATA = "Dark Dust Spirit";
static const u8 sGhostKnightOfJackalSortName[] APPEND_RODATA = "Ghost Knight of Jackal";
static const u8 sKaiserColosseumSortName[] APPEND_RODATA = "Kaiser Colosseum";
static const u8 sNightmareWheelSortName[] APPEND_RODATA = "Nightmare Wheel";
static const u8 sMirrorWallSortName[] APPEND_RODATA = "Mirror Wall";
static const u8 sMajuGarzettSortName[] APPEND_RODATA = "Maju Garzett";
static const u8 sDustTornadoSortName[] APPEND_RODATA = "Dust Tornado";
static const u8 sEctoplasmerSortName[] APPEND_RODATA = "Ectoplasmer";
static const u8 sLeviaDragonDaedalusSortName[] APPEND_RODATA = "Levia Dragon Daedalus";
static const u8 sThebanNightmareSortName[] APPEND_RODATA = "Theban Nightmare";
static const u8 sBigBangShotSortName[] APPEND_RODATA = "Big Bang Shot";
static const u8 sPolymerizationSortName[] APPEND_RODATA = "Polymerization";
static const u8 sMobiusTheFrostMonarchSortName[] APPEND_RODATA = "Mobius the Frost Monarch";
static const u8 sAmazonessArcherSortName[] APPEND_RODATA = "Amazoness Archer";
static const u8 sHarpieLady1SortName[] APPEND_RODATA = "Harpie Lady 1";
static const u8 sHarpieLady2SortName[] APPEND_RODATA = "Harpie Lady 2";
static const u8 sHarpieLady3SortName[] APPEND_RODATA = "Harpie Lady 3";
static const u8 sSpellEconomicsSortName[] APPEND_RODATA = "Spell Economics";
static const u8 sTheSanctuaryInTheSkySortName[] APPEND_RODATA = "The Sanctuary in the Sky";
static const u8 sMirrorForceSortName[] APPEND_RODATA = "Mirror Force";
static const u8 sChaosCommandMagicianSortName[] APPEND_RODATA = "Chaos Command Magician";
static const u8 sBookOfLifeSortName[] APPEND_RODATA = "Book of Life";
static const u8 sBookOfTaiyouSortName[] APPEND_RODATA = "Book of Taiyou";
static const u8 sDeFusionSortName[] APPEND_RODATA = "De-Fusion";
static const u8 sDiffusionWaveMotionSortName[] APPEND_RODATA = "Diffusion Wave-Motion";
static const u8 sAutonomousActionUnitSortName[] APPEND_RODATA = "Autonomous Action Unit";
static const u8 sALegendaryOceanSortName[] APPEND_RODATA = "A Legendary Ocean";
static const u8 sDarkMagicianOfChaosSortName[] APPEND_RODATA = "Dark Magician of Chaos";
static const u8 sChaosEmperorDragonEnvoyOfTheEndSortName[] APPEND_RODATA = "Chaos Emperor Dragon - Envoy of the End";
static const u8 sBlackLusterSoldierEnvoyOfTheBeginningSortName[] APPEND_RODATA = "Black Luster Soldier - Envoy of the Beginning";
static const u8 sFusionSageSortName[] APPEND_RODATA = "Fusion Sage";
static const u8 sPrematureBurialSortName[] APPEND_RODATA = "Premature Burial";
static const u8 sTheTrickySortName[] APPEND_RODATA = "The Tricky";
static const u8 sTributeDollSortName[] APPEND_RODATA = "Tribute Doll";
static const u8 sAndroSphinxSortName[] APPEND_RODATA = "Andro Sphinx";
static const u8 sAppropriateSortName[] APPEND_RODATA = "Appropriate";
static const u8 sAttackGuidanceArmorSortName[] APPEND_RODATA = "Attack Guidance Armor";
static const u8 sArmedDragonLv3SortName[] APPEND_RODATA = "Armed Dragon LV3";
static const u8 sArmedDragonLv5SortName[] APPEND_RODATA = "Armed Dragon LV5";
static const u8 sArmedDragonLv7SortName[] APPEND_RODATA = "Armed Dragon LV7";
static const u8 sAttackAndReceiveSortName[] APPEND_RODATA = "Attack and Receive";
static const u8 sBirdfaceSortName[] APPEND_RODATA = "Birdface";
static const u8 sBurdenOfTheMightySortName[] APPEND_RODATA = "Burden of the Mighty";
static const u8 sCallOfTheMummySortName[] APPEND_RODATA = "Call of the Mummy";
static const u8 sCannonballSpearShellfishSortName[] APPEND_RODATA = "Cannonball Spear Shellfish";
static const u8 sColdWaveSortName[] APPEND_RODATA = "Cold Wave";
static const u8 sContinuousDestructionPunchSortName[] APPEND_RODATA = "Continuous Destruction Punch";
static const u8 sDamagePolarizerSortName[] APPEND_RODATA = "Damage Polarizer";
static const u8 sDarkBladeTheDragonKnightSortName[] APPEND_RODATA = "Dark Blade the Dragon Knight";
static const u8 sDesCounterblowSortName[] APPEND_RODATA = "Des Counterblow";
static const u8 sDifferentDimensionCapsuleSortName[] APPEND_RODATA = "Different Dimension Capsule";
static const u8 sDimensionFusionSortName[] APPEND_RODATA = "Dimension Fusion";
static const u8 sDivineSerpentGehSortName[] APPEND_RODATA = "Divine Serpent Geh";
static const u8 sDonZaloogSortName[] APPEND_RODATA = "Don Zaloog";
static const u8 sDoubleSpellSortName[] APPEND_RODATA = "Double Spell";
static const u8 sDragonSRageSortName[] APPEND_RODATA = "Dragon's Rage";
static const u8 sDoppelgangerSortName[] APPEND_RODATA = "Doppelganger";
static const u8 sEmergencyProvisionsSortName[] APPEND_RODATA = "Emergency Provisions";
static const u8 sFatalAbacusSortName[] APPEND_RODATA = "Fatal Abacus";
static const u8 sForcedRequisitionSortName[] APPEND_RODATA = "Forced Requisition";
static const u8 sFusionGateSortName[] APPEND_RODATA = "Fusion Gate";
static const u8 sGranmargTheRockMonarchSortName[] APPEND_RODATA = "Granmarg the Rock Monarch";
static const u8 sGreenGadgetSortName[] APPEND_RODATA = "Green Gadget";
static const u8 sGroundCollapseSortName[] APPEND_RODATA = "Ground Collapse";
static const u8 sInsectImitationSortName[] APPEND_RODATA = "Insect Imitation";
static const u8 sHorusTheBlackFlameDragonLv8SortName[] APPEND_RODATA = "Horus the Black Flame Dragon LV8";
static const u8 sHorusTheBlackFlameDragonLv4SortName[] APPEND_RODATA = "Horus the Black Flame Dragon LV4";
static const u8 sHorusTheBlackFlameDragonLv6SortName[] APPEND_RODATA = "Horus the Black Flame Dragon LV6";
static const u8 sJowgenTheSpiritualistSortName[] APPEND_RODATA = "Jowgen the Spiritualist";
static const u8 sKingDragunSortName[] APPEND_RODATA = "King Dragun";
static const u8 sLastTurnSortName[] APPEND_RODATA = "Last Turn";
static const u8 sKingTigerWanghuSortName[] APPEND_RODATA = "King Tiger Wanghu";
static const u8 sLekungaSortName[] APPEND_RODATA = "Lekunga";
static const u8 sMagicalDimensionSortName[] APPEND_RODATA = "Magical Dimension";
static const u8 sMagicalHatsSortName[] APPEND_RODATA = "Magical Hats";
static const u8 sMagicalScientistSortName[] APPEND_RODATA = "Magical Scientist";
static const u8 sMagicalStoneExcavationSortName[] APPEND_RODATA = "Magical Stone Excavation";
static const u8 sManjuOfTheTenThousandHandsSortName[] APPEND_RODATA = "Manju of the Ten Thousand Hands";
static const u8 sMarshmallonSortName[] APPEND_RODATA = "Marshmallon";
static const u8 sMaskOfDispelSortName[] APPEND_RODATA = "Mask of Dispel";
static const u8 sMaskOfTheAccursedSortName[] APPEND_RODATA = "Mask of the Accursed";
static const u8 sMazeraDevilleSortName[] APPEND_RODATA = "Mazera DeVille";
static const u8 sMetamorphosisSortName[] APPEND_RODATA = "Metamorphosis";
static const u8 sMirageOfNightmareSortName[] APPEND_RODATA = "Mirage of Nightmare";
static const u8 sMoltenZombieSortName[] APPEND_RODATA = "Molten Zombie";
static const u8 sMonsterGateSortName[] APPEND_RODATA = "Monster Gate";
static const u8 sMonsterRecoverySortName[] APPEND_RODATA = "Monster Recovery";
static const u8 sMoraleBoostSortName[] APPEND_RODATA = "Morale Boost";
static const u8 sMystikWokSortName[] APPEND_RODATA = "Mystik Wok";
static const u8 sNecrovalleySortName[] APPEND_RODATA = "Necrovalley";
static const u8 sNeedleWallSortName[] APPEND_RODATA = "Needle Wall";
static const u8 sOjamaKingSortName[] APPEND_RODATA = "Ojama King";
static const u8 sPainfulChoiceSortName[] APPEND_RODATA = "Painful Choice";
static const u8 sPandemoniumSortName[] APPEND_RODATA = "Pandemonium";
static const u8 sProtectorOfTheSanctuarySortName[] APPEND_RODATA = "Protector of the Sanctuary";
static const u8 sRaigekiBreakSortName[] APPEND_RODATA = "Raigeki Break";
static const u8 sRedGadgetSortName[] APPEND_RODATA = "Red Gadget";
static const u8 sRopeOfLifeSortName[] APPEND_RODATA = "Rope of Life";
static const u8 sRoyalMagicalLibrarySortName[] APPEND_RODATA = "Royal Magical Library";
static const u8 sScapegoatSortName[] APPEND_RODATA = "Scapegoat";
static const u8 sShareThePainSortName[] APPEND_RODATA = "Share the Pain";
static const u8 sSixthSenseSortName[] APPEND_RODATA = "Sixth Sense";
static const u8 sSkilledDarkMagicianSortName[] APPEND_RODATA = "Skilled Dark Magician";
static const u8 sSkilledWhiteMagicianSortName[] APPEND_RODATA = "Skilled White Magician";
static const u8 sSolemnJudgmentSortName[] APPEND_RODATA = "Solemn Judgment";
static const u8 sSpellAbsorptionSortName[] APPEND_RODATA = "Spell Absorption";
static const u8 sSphinxTeleiaSortName[] APPEND_RODATA = "Sphinx Teleia";
static const u8 sStaunchDefenderSortName[] APPEND_RODATA = "Staunch Defender";
static const u8 sStrayLambsSortName[] APPEND_RODATA = "Stray Lambs";
static const u8 sStrongholdTheMovingFortressSortName[] APPEND_RODATA = "Stronghold the Moving Fortress";
static const u8 sTheCreatorSortName[] APPEND_RODATA = "The Creator";
static const u8 sTheCreatorIncarnateSortName[] APPEND_RODATA = "The Creator Incarnate";
static const u8 sTheShallowGraveSortName[] APPEND_RODATA = "The Shallow Grave";
static const u8 sTheinenTheGreatSphinxSortName[] APPEND_RODATA = "Theinen the Great Sphinx";
static const u8 sThestalosTheFirestormMonarchSortName[] APPEND_RODATA = "Thestalos the Firestorm Monarch";
static const u8 sTornadoWallSortName[] APPEND_RODATA = "Tornado Wall";
static const u8 sToonWorldSortName[] APPEND_RODATA = "Toon World";
static const u8 sTornadoBirdSortName[] APPEND_RODATA = "Tornado Bird";
static const u8 sTrapDustshootSortName[] APPEND_RODATA = "Trap Dustshoot";
static const u8 sUltimateObedientFiendSortName[] APPEND_RODATA = "Ultimate Obedient Fiend";
static const u8 sWataponSortName[] APPEND_RODATA = "Watapon";
static const u8 sWhiteDragonRitualSortName[] APPEND_RODATA = "White Dragon Ritual";
static const u8 sWildNaturesReleaseSortName[] APPEND_RODATA = "Wild Nature's Release";
static const u8 sYellowGadgetSortName[] APPEND_RODATA = "Yellow Gadget";
static const u8 sDarkMagicAttackSortName[] APPEND_RODATA = "Dark Magic Attack";
static const u8 sTriangleEcstasySparkSortName[] APPEND_RODATA = "Triangle Ecstasy Spark";
static const u8 sBarrierStatueOfTheStormwindsSortName[] APPEND_RODATA = "Barrier Statue of the Stormwinds";
static const u8 sBattleManiaSortName[] APPEND_RODATA = "Battle Mania";
static const u8 sExchangeOfTheSpiritSortName[] APPEND_RODATA = "Exchange of the Spirit";
static const u8 sFlameRulerSortName[] APPEND_RODATA = "Flame Ruler";
static const u8 sMagiciansCircleSortName[] APPEND_RODATA = "Magician's Circle";
static const u8 sMirageDragonSortName[] APPEND_RODATA = "Mirage Dragon";
static const u8 sSilentMagicianLv4SortName[] APPEND_RODATA = "Silent Magician LV4";
static const u8 sSilentMagicianLv8SortName[] APPEND_RODATA = "Silent Magician LV8";
static const u8 sWarriorOfAtlantisSortName[] APPEND_RODATA = "Warrior of Atlantis";
static const u8 sWeaponChangeSortName[] APPEND_RODATA = "Weapon Change";
static const u8 sACatOfIllOmenSortName[] APPEND_RODATA = "A Cat of Ill Omen";
static const u8 sAmazonessFightingSpiritSortName[] APPEND_RODATA = "Amazoness Fighting Spirit";
static const u8 sAmazonessSpellcasterSortName[] APPEND_RODATA = "Amazoness Spellcaster";
static const u8 sAnOwlOfLuckSortName[] APPEND_RODATA = "An Owl of Luck";
static const u8 sCharmOfShabtiSortName[] APPEND_RODATA = "Charm of Shabti";
static const u8 sBazooTheSoulEaterSortName[] APPEND_RODATA = "Bazoo the Soul-Eater";
static const u8 sDramaticRescueSortName[] APPEND_RODATA = "Dramatic Rescue";
static const u8 sForgottenTempleOfTheDeepSortName[] APPEND_RODATA = "Forgotten Temple of the Deep";
static const u8 sGravekeepersCannonholderSortName[] APPEND_RODATA = "Gravekeeper's Cannonholder";
static const u8 sGravekeepersChiefSortName[] APPEND_RODATA = "Gravekeeper's Chief";
static const u8 sGravekeepersCurseSortName[] APPEND_RODATA = "Gravekeeper's Curse";
static const u8 sGravekeepersGuardSortName[] APPEND_RODATA = "Gravekeeper's Guard";
static const u8 sGravekeepersSpearSoldierSortName[] APPEND_RODATA = "Gravekeeper's Spear Soldier";
static const u8 sGravekeepersSpySortName[] APPEND_RODATA = "Gravekeeper's Spy";
static const u8 sGravekeepersVassalSortName[] APPEND_RODATA = "Gravekeeper's Vassal";
static const u8 sInfernoFireBlastSortName[] APPEND_RODATA = "Inferno Fire Blast";
static const u8 sGravekeepersWatcherSortName[] APPEND_RODATA = "Gravekeeper's Watcher";
static const u8 sReasoningSortName[] APPEND_RODATA = "Reasoning";
static const u8 sRiteOfSpiritSortName[] APPEND_RODATA = "Rite of Spirit";
static const u8 sRoyalTributeSortName[] APPEND_RODATA = "Royal Tribute";
static const u8 sSalvageSortName[] APPEND_RODATA = "Salvage";
static const u8 sSilentSwordsmanLv3SortName[] APPEND_RODATA = "Silent Swordsman LV3";
static const u8 sSilentSwordsmanLv5SortName[] APPEND_RODATA = "Silent Swordsman LV5";
static const u8 sSilentSwordsmanLv7SortName[] APPEND_RODATA = "Silent Swordsman LV7";
static const u8 sTwisterSortName[] APPEND_RODATA = "Twister";
static const u8 sWhiteHornedDragonSortName[] APPEND_RODATA = "White-Horned Dragon";

static const u16 sCustomCardsByName[NUM_CUSTOM_NAME_SORT_CARDS] APPEND_RODATA = {
  0x0462, // A Cat of Ill Omen
  0x03F4, // A Legendary Ocean
  0x039C, // Absorbing Kid from the Sky
  0x037E, // Airknight Parshath
  0x03E7, // Amazoness Archer
  0x0463, // Amazoness Fighting Spirit
  0x0464, // Amazoness Spellcaster
  0x03BC, // Amazoness Tiger
  0x037F, // Amphibious Bugroth MK-3
  0x0465, // An Owl of Luck
  0x033B, // Ancient Rules
  0x03FC, // Andro Sphinx
  0x03FD, // Appropriate
  0x03FF, // Armed Dragon LV3
  0x0400, // Armed Dragon LV5
  0x0401, // Armed Dragon LV7
  0x039D, // Arsenal Bug
  0x0402, // Attack and Receive
  0x03FE, // Attack Guidance Armor
  0x03F3, // Autonomous Action Unit
  0x0458, // Barrier Statue of the Stormwinds
  0x039F, // Battle Footballer
  0x0459, // Battle Mania
  0x0467, // Bazoo the Soul-Eater
  0x03A8, // Berserk Gorilla
  0x03E4, // Big Bang Shot
  0x0403, // Birdface
  0x03F7, // Black Luster Soldier - Envoy of the Beginning
  0x0380, // Black Tyranno
  0x03BD, // Blast Held by a Tribute
  0x0381, // Blasting The Ruins
  0x0351, // Block Attack
  0x0324, // Blue-Eyes Shining Dragon
  0x03EF, // Book of Life
  0x03AA, // Book of Moon
  0x03F0, // Book of Taiyou
  0x03D1, // Bottomless Shifting Sand
  0x0342, // Bowganian
  0x03C0, // Breaker the Magical Warrior
  0x0404, // Burden of the Mighty
  0x03AB, // Burning Algae
  0x039E, // Burning Land
  0x0360, // Call of the Haunted
  0x0405, // Call of the Mummy
  0x0406, // Cannonball Spear Shellfish
  0x0384, // Card Destruction
  0x0326, // Card Of Sanctity
  0x0344, // Cat's Ear Tribe
  0x0328, // Chain Energy
  0x03EE, // Chaos Command Magician
  0x03F6, // Chaos Emperor Dragon - Envoy of the End
  0x03A9, // Chaos Greed
  0x0466, // Charm of Shabti
  0x0383, // Coffin Seller
  0x0407, // Cold Wave
  0x03BF, // Confiscation
  0x0408, // Continuous Destruction Punch
  0x032B, // Copycat
  0x033A, // Cost Down
  0x03CD, // Creature Swap
  0x0345, // Cure Mermaid
  0x0382, // Curse Of Darkness
  0x03BE, // D.D. Warrior
  0x0409, // Damage Polarizer
  0x03A0, // Dancing Fairy
  0x040A, // Dark Blade the Dragon Knight
  0x0386, // Dark Driceratops
  0x03DA, // Dark Dust Spirit
  0x0456, // Dark Magic Attack
  0x0343, // Dark Magic Curtain
  0x03F5, // Dark Magician of Chaos
  0x0385, // Dark Room Of Nightmare
  0x03C3, // Dark Snake Syndrome
  0x03AC, // Darklord Marie
  0x03F1, // De-Fusion
  0x0322, // Deck Destruction Virus
  0x0352, // Delinquent Duo
  0x040B, // Des Counterblow
  0x03C1, // Des Kangaroo
  0x0346, // Des Koala
  0x03C6, // Dice Jar
  0x040C, // Different Dimension Capsule
  0x03F2, // Diffusion Wave-Motion
  0x040D, // Dimension Fusion
  0x040E, // Divine Serpent Geh
  0x040F, // Don Zaloog
  0x0412, // Doppelganger
  0x0398, // Double Coston
  0x0410, // Double Spell
  0x0336, // Double Summon
  0x0411, // Dragon's Rage
  0x0353, // Draining Shield
  0x0468, // Dramatic Rescue
  0x03C2, // Drillago
  0x03A2, // Drop Off
  0x03E0, // Dust Tornado
  0x0365, // Ebon Magician Curran
  0x03E1, // Ectoplasmer
  0x0413, // Emergency Provisions
  0x032A, // Exchange
  0x045A, // Exchange of the Spirit
  0x0339, // Fairy Box
  0x033E, // Familiar Knight
  0x0414, // Fatal Abacus
  0x03AD, // Fenrir
  0x039B, // Final Countdown
  0x03D2, // Fire Princess
  0x045B, // Flame Ruler
  0x0415, // Forced Requisition
  0x0469, // Forgotten Temple of the Deep
  0x0416, // Fusion Gate
  0x03F8, // Fusion Sage
  0x03DB, // Ghost Knight of Jackal
  0x037C, // Gift Of The Mystical Elf
  0x037A, // Gilasaurus
  0x03A3, // Goblin King
  0x034E, // Goblin Thief
  0x0387, // Graceful Charity
  0x03A7, // Graceful Dice
  0x03A4, // Granadora
  0x0417, // Granmarg the Rock Monarch
  0x046A, // Gravekeeper's Cannonholder
  0x046B, // Gravekeeper's Chief
  0x046C, // Gravekeeper's Curse
  0x046D, // Gravekeeper's Guard
  0x03C5, // Gravekeeper's Servant
  0x046E, // Gravekeeper's Spear Soldier
  0x046F, // Gravekeeper's Spy
  0x0470, // Gravekeeper's Vassal
  0x0472, // Gravekeeper's Watcher
  0x037B, // Gravity Bind
  0x0388, // Great Maju Garzett
  0x0418, // Green Gadget
  0x0393, // Gren Maju Da Eiza
  0x0419, // Ground Collapse
  0x0376, // Guardian Angel Joan
  0x0348, // Guardian Treasure
  0x03A6, // Gyaku-Gire Panda
  0x03E8, // Harpie Lady 1
  0x03E9, // Harpie Lady 2
  0x03EA, // Harpie Lady 3
  0x034F, // Hayabusa Knight
  0x041C, // Horus the Black Flame Dragon LV4
  0x041D, // Horus the Black Flame Dragon LV6
  0x041B, // Horus the Black Flame Dragon LV8
  0x03A5, // Hyper Hammerhead
  0x0392, // Imperial Order
  0x0471, // Inferno Fire Blast
  0x041A, // Insect Imitation
  0x03D3, // Invader of the Throne
  0x0349, // Jar of Greed
  0x03C4, // Jar Robber
  0x041E, // Jowgen the Spiritualist
  0x03C8, // Jowls of Dark Demise
  0x0379, // Just Deserts
  0x0391, // KA-2 Des Scissors
  0x032D, // Kaibaman
  0x03DC, // Kaiser Colosseum
  0x0361, // Kaiser Glider
  0x041F, // King Dragun
  0x0421, // King Tiger Wanghu
  0x03C9, // Kishido Spirit
  0x03C7, // Knight's Title
  0x0420, // Last Turn
  0x0422, // Lekunga
  0x03CE, // Lesser Fiend
  0x03BA, // Level Limit Area B
  0x03E2, // Levia Dragon Daedalus
  0x0378, // Limiter Removal
  0x034C, // Luster Dragon
  0x034A, // Mad Sword Beast
  0x032C, // Mage Power
  0x0350, // Magic Cylinder
  0x033C, // Magic Jammer
  0x0423, // Magical Dimension
  0x0424, // Magical Hats
  0x03AE, // Magical Merchant
  0x0425, // Magical Scientist
  0x0426, // Magical Stone Excavation
  0x045C, // Magician's Circle
  0x0323, // Magician's Valkyria
  0x03DF, // Maju Garzett
  0x03B9, // Man-Thro-Thro
  0x0427, // Manju of the Ten Thousand Hands
  0x035C, // Marauding Captain
  0x0428, // Marshmallon
  0x0373, // Maryokutai
  0x0429, // Mask of Dispel
  0x0338, // Mask of Restrict
  0x042A, // Mask of the Accursed
  0x0397, // Mataza the Zapper
  0x042B, // Mazera DeVille
  0x0375, // Mefist The Infernal General
  0x0374, // Mermaid Knight
  0x042C, // Metamorphosis
  0x0354, // Meteor of Destruction
  0x045D, // Mirage Dragon
  0x042D, // Mirage of Nightmare
  0x03ED, // Mirror Force
  0x03DE, // Mirror Wall
  0x03E6, // Mobius the Frost Monarch
  0x0363, // Moister Creature
  0x042E, // Molten Zombie
  0x042F, // Monster Gate
  0x0430, // Monster Recovery
  0x0431, // Morale Boost
  0x034D, // Mystical Shine Ball
  0x0334, // Mystical Space Typhoon
  0x0432, // Mystik Wok
  0x0433, // Necrovalley
  0x0390, // Needle Burrower
  0x0434, // Needle Wall
  0x035A, // Negate Attack
  0x0396, // Negative Energy
  0x036E, // Nightmare Horse
  0x03DD, // Nightmare Wheel
  0x0337, // Obnoxious Celtic Guardian
  0x0435, // Ojama King
  0x034B, // Ojama Trio
  0x0436, // Painful Choice
  0x0325, // Paladin Of White Dragon
  0x0437, // Pandemonium
  0x0377, // Peten The Dark Clown
  0x0362, // Piranha Army
  0x03E5, // Polymerization
  0x03CA, // Possessed Dark Soul
  0x0399, // Precious Cards From Beyond
  0x03F9, // Premature Burial
  0x0438, // Protector of the Sanctuary
  0x0332, // Pyramid of Light
  0x0439, // Raigeki Break
  0x0356, // Rain of Mercy
  0x0335, // Rare Metal Dragon
  0x03AF, // Raregold Armor
  0x0395, // Reaper on the Nightmare
  0x0473, // Reasoning
  0x037D, // Reckless Greed
  0x043A, // Red Gadget
  0x035B, // Reload
  0x03B5, // Ring of Destruction
  0x033F, // Riryoku
  0x0474, // Rite of Spirit
  0x03B4, // Rivalry of Warlords
  0x035E, // Robbin' Goblin
  0x035F, // Robbin' Zombie
  0x043B, // Rope of Life
  0x0394, // Royal Decree
  0x03CB, // Royal Knight
  0x043C, // Royal Magical Library
  0x0475, // Royal Tribute
  0x03D9, // Ryu-Kishin Clown
  0x0341, // Sage's Stone
  0x0476, // Salvage
  0x0372, // Sasuke Samurai
  0x03B6, // Sasuke Samurai #2
  0x03B7, // Sasuke Samurai #3
  0x043D, // Scapegoat
  0x033D, // Seal of Orichalcos
  0x035D, // Secret Barrel
  0x036C, // Self-Destruct Button
  0x03B8, // Servant of Catabolism
  0x03B3, // Seven Tools of the Bandit
  0x043E, // Share the Pain
  0x0327, // Shield And Sword
  0x045E, // Silent Magician LV4
  0x045F, // Silent Magician LV8
  0x0477, // Silent Swordsman LV3
  0x0478, // Silent Swordsman LV5
  0x0479, // Silent Swordsman LV7
  0x043F, // Sixth Sense
  0x0347, // Skill Drain
  0x0440, // Skilled Dark Magician
  0x0441, // Skilled White Magician
  0x036D, // Skull Invitation
  0x0357, // Solar Flare Dragon
  0x038D, // Solar Ray
  0x0442, // Solemn Judgment
  0x038E, // Solemn Wishes
  0x0321, // Sorcerer of Dark Magic
  0x0333, // Soul Exchange
  0x038C, // Soul Taker
  0x0340, // Spear Dragon
  0x0443, // Spell Absorption
  0x0329, // Spell Canceller
  0x03EB, // Spell Economics
  0x0444, // Sphinx Teleia
  0x03D5, // Spirit Caller
  0x03A1, // Spirit of the Breeze
  0x03CF, // Spirit of the Pot of Greed
  0x03B0, // Spirit Reaper
  0x03BB, // Spirit Ryu
  0x0331, // St Joan
  0x0445, // Staunch Defender
  0x038F, // Stealth Bird
  0x0446, // Stray Lambs
  0x0447, // Stronghold the Moving Fortress
  0x036B, // Swift Gaia The Fierce Knight
  0x0371, // Terrorking Salmon
  0x0448, // The Creator
  0x0449, // The Creator Incarnate
  0x036A, // The Dark Door
  0x03D4, // The Flute of Summoning Dragon
  0x0370, // The Forceful Sentry
  0x03EC, // The Sanctuary in the Sky
  0x044A, // The Shallow Grave
  0x03CC, // The Thing in the Crater
  0x03FA, // The Tricky
  0x03E3, // Theban Nightmare
  0x044B, // Theinen the Great Sphinx
  0x044C, // Thestalos the Firestorm Monarch
  0x0369, // Thousand Energy
  0x038B, // Thousand Knives
  0x03B1, // Thunder Crash
  0x0368, // Time Seal
  0x0355, // Toll
  0x044E, // Toon World
  0x044F, // Tornado Bird
  0x044D, // Tornado Wall
  0x03B2, // Torpedo Fish
  0x0450, // Trap Dustshoot
  0x0457, // Triangle Ecstasy Spark
  0x0389, // Triangle Power
  0x03FB, // Tribute Doll
  0x038A, // Twin Swords of Flashing Light - Tryce
  0x047A, // Twister
  0x039A, // Tyrant Dragon
  0x0451, // Ultimate Obedient Fiend
  0x032E, // Ultimate Offering
  0x032F, // United We Stand
  0x0359, // Upstart Goblin
  0x036F, // Vampire Baby
  0x03D6, // Vengeful Bog Spirit
  0x03D7, // Wall of Revealing Light
  0x0460, // Warrior of Atlantis
  0x0367, // Warrior of Zera
  0x0452, // Watapon
  0x0330, // Wave Motion Cannon
  0x0461, // Weapon Change
  0x0366, // Weather Report
  0x0453, // White Dragon Ritual
  0x0364, // White Magician Pikeru
  0x047B, // White-Horned Dragon
  0x0454, // Wild Nature's Release
  0x03D8, // World Suppression
  0x0358, // Yata-Garasu
  0x0455, // Yellow Gadget
  0x03D0, // Zaborg the Thunder Monarch
};

static const u16 sCustomCardNameSortOrder[NUM_CUSTOM_NAME_SORT_CARDS] APPEND_RODATA = {
  1, // A Cat of Ill Omen
  2, // A Legendary Ocean
  3, // Absorbing Kid from the Sky
  4, // Airknight Parshath
  5, // Amazoness Archer
  6, // Amazoness Fighting Spirit
  7, // Amazoness Spellcaster
  8, // Amazoness Tiger
  9, // Amphibious Bugroth MK-3
  10, // An Owl of Luck
  11, // Ancient Rules
  12, // Andro Sphinx
  13, // Appropriate
  14, // Armed Dragon LV3
  15, // Armed Dragon LV5
  16, // Armed Dragon LV7
  17, // Arsenal Bug
  18, // Attack and Receive
  19, // Attack Guidance Armor
  20, // Autonomous Action Unit
  21, // Barrier Statue of the Stormwinds
  22, // Battle Footballer
  23, // Battle Mania
  24, // Bazoo the Soul-Eater
  25, // Berserk Gorilla
  26, // Big Bang Shot
  27, // Birdface
  28, // Black Luster Soldier - Envoy of the Beginning
  29, // Black Tyranno
  30, // Blast Held by a Tribute
  31, // Blasting The Ruins
  32, // Block Attack
  33, // Blue-Eyes Shining Dragon
  34, // Book of Life
  35, // Book of Moon
  36, // Book of Taiyou
  37, // Bottomless Shifting Sand
  38, // Bowganian
  39, // Breaker the Magical Warrior
  40, // Burden of the Mighty
  41, // Burning Algae
  42, // Burning Land
  43, // Call of the Haunted
  44, // Call of the Mummy
  45, // Cannonball Spear Shellfish
  46, // Card Destruction
  47, // Card Of Sanctity
  48, // Cat's Ear Tribe
  49, // Chain Energy
  50, // Chaos Command Magician
  51, // Chaos Emperor Dragon - Envoy of the End
  52, // Chaos Greed
  53, // Charm of Shabti
  54, // Coffin Seller
  55, // Cold Wave
  56, // Confiscation
  57, // Continuous Destruction Punch
  58, // Copycat
  59, // Cost Down
  60, // Creature Swap
  61, // Cure Mermaid
  62, // Curse Of Darkness
  63, // D.D. Warrior
  64, // Damage Polarizer
  65, // Dancing Fairy
  66, // Dark Blade the Dragon Knight
  67, // Dark Driceratops
  68, // Dark Dust Spirit
  69, // Dark Magic Attack
  70, // Dark Magic Curtain
  71, // Dark Magician of Chaos
  72, // Dark Room Of Nightmare
  73, // Dark Snake Syndrome
  74, // Darklord Marie
  75, // De-Fusion
  76, // Deck Destruction Virus
  77, // Delinquent Duo
  78, // Des Counterblow
  79, // Des Kangaroo
  80, // Des Koala
  81, // Dice Jar
  82, // Different Dimension Capsule
  83, // Diffusion Wave-Motion
  84, // Dimension Fusion
  85, // Divine Serpent Geh
  86, // Don Zaloog
  87, // Doppelganger
  88, // Double Coston
  89, // Double Spell
  90, // Double Summon
  91, // Dragon's Rage
  92, // Draining Shield
  93, // Dramatic Rescue
  94, // Drillago
  95, // Drop Off
  96, // Dust Tornado
  97, // Ebon Magician Curran
  98, // Ectoplasmer
  99, // Emergency Provisions
  100, // Exchange
  101, // Exchange of the Spirit
  102, // Fairy Box
  103, // Familiar Knight
  104, // Fatal Abacus
  105, // Fenrir
  106, // Final Countdown
  107, // Fire Princess
  108, // Flame Ruler
  109, // Forced Requisition
  110, // Forgotten Temple of the Deep
  111, // Fusion Gate
  112, // Fusion Sage
  113, // Ghost Knight of Jackal
  114, // Gift Of The Mystical Elf
  115, // Gilasaurus
  116, // Goblin King
  117, // Goblin Thief
  118, // Graceful Charity
  119, // Graceful Dice
  120, // Granadora
  121, // Granmarg the Rock Monarch
  122, // Gravekeeper's Cannonholder
  123, // Gravekeeper's Chief
  124, // Gravekeeper's Curse
  125, // Gravekeeper's Guard
  126, // Gravekeeper's Servant
  127, // Gravekeeper's Spear Soldier
  128, // Gravekeeper's Spy
  129, // Gravekeeper's Vassal
  130, // Gravekeeper's Watcher
  131, // Gravity Bind
  132, // Great Maju Garzett
  133, // Green Gadget
  134, // Gren Maju Da Eiza
  135, // Ground Collapse
  136, // Guardian Angel Joan
  137, // Guardian Treasure
  138, // Gyaku-Gire Panda
  139, // Harpie Lady 1
  140, // Harpie Lady 2
  141, // Harpie Lady 3
  142, // Hayabusa Knight
  143, // Horus the Black Flame Dragon LV4
  144, // Horus the Black Flame Dragon LV6
  145, // Horus the Black Flame Dragon LV8
  146, // Hyper Hammerhead
  147, // Imperial Order
  148, // Inferno Fire Blast
  149, // Insect Imitation
  150, // Invader of the Throne
  151, // Jar of Greed
  152, // Jar Robber
  153, // Jowgen the Spiritualist
  154, // Jowls of Dark Demise
  155, // Just Deserts
  156, // KA-2 Des Scissors
  157, // Kaibaman
  158, // Kaiser Colosseum
  159, // Kaiser Glider
  160, // King Dragun
  161, // King Tiger Wanghu
  162, // Kishido Spirit
  163, // Knight's Title
  164, // Last Turn
  165, // Lekunga
  166, // Lesser Fiend
  167, // Level Limit Area B
  168, // Levia Dragon Daedalus
  169, // Limiter Removal
  170, // Luster Dragon
  171, // Mad Sword Beast
  172, // Mage Power
  173, // Magic Cylinder
  174, // Magic Jammer
  175, // Magical Dimension
  176, // Magical Hats
  177, // Magical Merchant
  178, // Magical Scientist
  179, // Magical Stone Excavation
  180, // Magician's Circle
  181, // Magician's Valkyria
  182, // Maju Garzett
  183, // Man-Thro-Thro
  184, // Manju of the Ten Thousand Hands
  185, // Marauding Captain
  186, // Marshmallon
  187, // Maryokutai
  188, // Mask of Dispel
  189, // Mask of Restrict
  190, // Mask of the Accursed
  191, // Mataza the Zapper
  192, // Mazera DeVille
  193, // Mefist The Infernal General
  194, // Mermaid Knight
  195, // Metamorphosis
  196, // Meteor of Destruction
  197, // Mirage Dragon
  198, // Mirage of Nightmare
  199, // Mirror Force
  200, // Mirror Wall
  201, // Mobius the Frost Monarch
  202, // Moister Creature
  203, // Molten Zombie
  204, // Monster Gate
  205, // Monster Recovery
  206, // Morale Boost
  207, // Mystical Shine Ball
  208, // Mystical Space Typhoon
  209, // Mystik Wok
  210, // Necrovalley
  211, // Needle Burrower
  212, // Needle Wall
  213, // Negate Attack
  214, // Negative Energy
  215, // Nightmare Horse
  216, // Nightmare Wheel
  217, // Obnoxious Celtic Guardian
  218, // Ojama King
  219, // Ojama Trio
  220, // Painful Choice
  221, // Paladin Of White Dragon
  222, // Pandemonium
  223, // Peten The Dark Clown
  224, // Piranha Army
  225, // Polymerization
  226, // Possessed Dark Soul
  227, // Precious Cards From Beyond
  228, // Premature Burial
  229, // Protector of the Sanctuary
  230, // Pyramid of Light
  231, // Raigeki Break
  232, // Rain of Mercy
  233, // Rare Metal Dragon
  234, // Raregold Armor
  235, // Reaper on the Nightmare
  236, // Reasoning
  237, // Reckless Greed
  238, // Red Gadget
  239, // Reload
  240, // Ring of Destruction
  241, // Riryoku
  242, // Rite of Spirit
  243, // Rivalry of Warlords
  244, // Robbin' Goblin
  245, // Robbin' Zombie
  246, // Rope of Life
  247, // Royal Decree
  248, // Royal Knight
  249, // Royal Magical Library
  250, // Royal Tribute
  251, // Ryu-Kishin Clown
  252, // Sage's Stone
  253, // Salvage
  254, // Sasuke Samurai
  255, // Sasuke Samurai #2
  256, // Sasuke Samurai #3
  257, // Scapegoat
  258, // Seal of Orichalcos
  259, // Secret Barrel
  260, // Self-Destruct Button
  261, // Servant of Catabolism
  262, // Seven Tools of the Bandit
  263, // Share the Pain
  264, // Shield And Sword
  265, // Silent Magician LV4
  266, // Silent Magician LV8
  267, // Silent Swordsman LV3
  268, // Silent Swordsman LV5
  269, // Silent Swordsman LV7
  270, // Sixth Sense
  271, // Skill Drain
  272, // Skilled Dark Magician
  273, // Skilled White Magician
  274, // Skull Invitation
  275, // Solar Flare Dragon
  276, // Solar Ray
  277, // Solemn Judgment
  278, // Solemn Wishes
  279, // Sorcerer of Dark Magic
  280, // Soul Exchange
  281, // Soul Taker
  282, // Spear Dragon
  283, // Spell Absorption
  284, // Spell Canceller
  285, // Spell Economics
  286, // Sphinx Teleia
  287, // Spirit Caller
  288, // Spirit of the Breeze
  289, // Spirit of the Pot of Greed
  290, // Spirit Reaper
  291, // Spirit Ryu
  292, // St Joan
  293, // Staunch Defender
  294, // Stealth Bird
  295, // Stray Lambs
  296, // Stronghold the Moving Fortress
  297, // Swift Gaia The Fierce Knight
  298, // Terrorking Salmon
  299, // The Creator
  300, // The Creator Incarnate
  301, // The Dark Door
  302, // The Flute of Summoning Dragon
  303, // The Forceful Sentry
  304, // The Sanctuary in the Sky
  305, // The Shallow Grave
  306, // The Thing in the Crater
  307, // The Tricky
  308, // Theban Nightmare
  309, // Theinen the Great Sphinx
  310, // Thestalos the Firestorm Monarch
  311, // Thousand Energy
  312, // Thousand Knives
  313, // Thunder Crash
  314, // Time Seal
  315, // Toll
  316, // Toon World
  317, // Tornado Bird
  318, // Tornado Wall
  319, // Torpedo Fish
  320, // Trap Dustshoot
  321, // Triangle Ecstasy Spark
  322, // Triangle Power
  323, // Tribute Doll
  324, // Twin Swords of Flashing Light - Tryce
  325, // Twister
  326, // Tyrant Dragon
  327, // Ultimate Obedient Fiend
  328, // Ultimate Offering
  329, // United We Stand
  330, // Upstart Goblin
  331, // Vampire Baby
  332, // Vengeful Bog Spirit
  333, // Wall of Revealing Light
  334, // Warrior of Atlantis
  335, // Warrior of Zera
  336, // Watapon
  337, // Wave Motion Cannon
  338, // Weapon Change
  339, // Weather Report
  340, // White Dragon Ritual
  341, // White Magician Pikeru
  342, // White-Horned Dragon
  343, // Wild Nature's Release
  344, // World Suppression
  345, // Yata-Garasu
  346, // Yellow Gadget
  347, // Zaborg the Thunder Monarch
};

static u8 *GetSortCardName(u16 cardId) {
  if (cardId == 0x021B)
    return (u8 *)sAmazonChainMasterSortName;
  if (cardId == 0x0276)
    return (u8 *)sAmazonFighterSortName;
  if (cardId == 0x0279)
    return (u8 *)sAmazonSwordWomanSortName;
  if (cardId == 0x0321)
    return (u8 *)sSorcererOfDarkMagicSortName;
  if (cardId == 0x0322)
    return (u8 *)sDeckDestructionVirusSortName;
  if (cardId == 0x0323)
    return (u8 *)sMagiciansValkyriaSortName;
  if (cardId == 0x0324)
    return (u8 *)sBlueEyesShiningDragonSortName;
  if (cardId == 0x0325)
    return (u8 *)sPaladinOfWhiteDragonSortName;
  if (cardId == 0x0326)
    return (u8 *)sCardOfSanctitySortName;
  if (cardId == 0x0327)
    return (u8 *)sShieldAndSwordSortName;
  if (cardId == 0x0328)
    return (u8 *)sChainEnergySortName;
  if (cardId == 0x0329)
    return (u8 *)sSpellCancellerSortName;
  if (cardId == 0x032A)
    return (u8 *)sExchangeSortName;
  if (cardId == 0x032B)
    return (u8 *)sCopycatSortName;
  if (cardId == 0x032C)
    return (u8 *)sMagePowerSortName;
  if (cardId == 0x032D)
    return (u8 *)sKaibamanSortName;
  if (cardId == 0x032E)
    return (u8 *)sUltimateOfferingSortName;
  if (cardId == 0x032F)
    return (u8 *)sUnitedWeStandSortName;
  if (cardId == 0x0330)
    return (u8 *)sWaveMotionCannonSortName;
  if (cardId == 0x0331)
    return (u8 *)sStJoanSortName;
  if (cardId == 0x0332)
    return (u8 *)sPyramidOfLightSortName;
  if (cardId == 0x0333)
    return (u8 *)sSoulExchangeSortName;
  if (cardId == 0x0334)
    return (u8 *)sMysticalSpaceTyphoonSortName;
  if (cardId == 0x0335)
    return (u8 *)sRareMetalDragonSortName;
  if (cardId == 0x0336)
    return (u8 *)sDoubleSummonSortName;
  if (cardId == 0x0337)
    return (u8 *)sObnoxiousCelticGuardianSortName;
  if (cardId == 0x0338)
    return (u8 *)sMaskOfRestrictSortName;
  if (cardId == 0x0339)
    return (u8 *)sFairyBoxSortName;
  if (cardId == 0x033A)
    return (u8 *)sCostDownSortName;
  if (cardId == 0x033B)
    return (u8 *)sAncientRulesSortName;
  if (cardId == 0x033C)
    return (u8 *)sMagicJammerSortName;
  if (cardId == 0x033D)
    return (u8 *)sSealOfOrichalcosSortName;
  if (cardId == 0x033E)
    return (u8 *)sFamiliarKnightSortName;
  if (cardId == 0x033F)
    return (u8 *)sRiryokuSortName;
  if (cardId == 0x0340)
    return (u8 *)sSpearDragonSortName;
  if (cardId == 0x0341)
    return (u8 *)sSagesStoneSortName;
  if (cardId == 0x0342)
    return (u8 *)sBowganianSortName;
  if (cardId == 0x0343)
    return (u8 *)sDarkMagicCurtainSortName;
  if (cardId == 0x0344)
    return (u8 *)sCatsEarTribeSortName;
  if (cardId == 0x0345)
    return (u8 *)sCureMermaidSortName;
  if (cardId == 0x0346)
    return (u8 *)sDesKoalaSortName;
  if (cardId == 0x0347)
    return (u8 *)sSkillDrainSortName;
  if (cardId == 0x0348)
    return (u8 *)sGuardianTreasureSortName;
  if (cardId == 0x0349)
    return (u8 *)sJarOfGreedSortName;
  if (cardId == 0x034A)
    return (u8 *)sMadSwordBeastSortName;
  if (cardId == 0x034B)
    return (u8 *)sOjamaTrioSortName;
  if (cardId == 0x034C)
    return (u8 *)sLusterDragonSortName;
  if (cardId == 0x034D)
    return (u8 *)sMysticalShineBallSortName;
  if (cardId == 0x034E)
    return (u8 *)sGoblinThiefSortName;
  if (cardId == 0x034F)
    return (u8 *)sHayabusaKnightSortName;
  if (cardId == 0x0350)
    return (u8 *)sMagicCylinderSortName;
  if (cardId == 0x0351)
    return (u8 *)sBlockAttackSortName;
  if (cardId == 0x0352)
    return (u8 *)sDelinquentDuoSortName;
  if (cardId == 0x0353)
    return (u8 *)sDrainingShieldSortName;
  if (cardId == 0x0354)
    return (u8 *)sMeteorOfDestructionSortName;
  if (cardId == 0x0355)
    return (u8 *)sTollSortName;
  if (cardId == 0x0356)
    return (u8 *)sRainOfMercySortName;
  if (cardId == 0x0357)
    return (u8 *)sSolarFlareDragonSortName;
  if (cardId == 0x0358)
    return (u8 *)sYataGarasuSortName;
  if (cardId == 0x0359)
    return (u8 *)sUpstartGoblinSortName;
  if (cardId == 0x035A)
    return (u8 *)sNegateAttackSortName;
  if (cardId == 0x035B)
    return (u8 *)sReloadSortName;
  if (cardId == 0x035C)
    return (u8 *)sMaraudingCaptainSortName;
  if (cardId == 0x035D)
    return (u8 *)sSecretBarrelSortName;
  if (cardId == 0x035E)
    return (u8 *)sRobbinGoblinSortName;
  if (cardId == 0x035F)
    return (u8 *)sRobbinZombieSortName;
  if (cardId == 0x0360)
    return (u8 *)sCallOfTheHauntedSortName;
  if (cardId == 0x0361)
    return (u8 *)sKaiserGliderSortName;
  if (cardId == 0x0362)
    return (u8 *)sPiranhaArmySortName;
  if (cardId == 0x0363)
    return (u8 *)sMoisterCreatureSortName;
  if (cardId == 0x0364)
    return (u8 *)sWhiteMagicianPikeruSortName;
  if (cardId == 0x0365)
    return (u8 *)sEbonMagicianCurranSortName;
  if (cardId == 0x0366)
    return (u8 *)sWeatherReportSortName;
  if (cardId == 0x0367)
    return (u8 *)sWarriorOfZeraSortName;
  if (cardId == 0x0368)
    return (u8 *)sTimeSealSortName;
  if (cardId == 0x0369)
    return (u8 *)sThousandEnergySortName;
  if (cardId == 0x036A)
    return (u8 *)sTheDarkDoorSortName;
  if (cardId == 0x036B)
    return (u8 *)sSwiftGaiaTheFierceKnightSortName;
  if (cardId == 0x036C)
    return (u8 *)sSelfDestructButtonSortName;
  if (cardId == 0x036D)
    return (u8 *)sSkullInvitationSortName;
  if (cardId == 0x036E)
    return (u8 *)sNightmareHorseSortName;
  if (cardId == 0x036F)
    return (u8 *)sVampireBabySortName;
  if (cardId == 0x0370)
    return (u8 *)sTheForcefulSentrySortName;
  if (cardId == 0x0371)
    return (u8 *)sTerrorkingSalmonSortName;
  if (cardId == 0x0372)
    return (u8 *)sSasukeSamuraiSortName;
  if (cardId == 0x0373)
    return (u8 *)sMaryokutaiSortName;
  if (cardId == 0x0374)
    return (u8 *)sMermaidKnightSortName;
  if (cardId == 0x0375)
    return (u8 *)sMefistTheInfernalGeneralSortName;
  if (cardId == 0x0376)
    return (u8 *)sGuardianAngelJoanSortName;
  if (cardId == 0x0377)
    return (u8 *)sPetenTheDarkClownSortName;
  if (cardId == 0x0378)
    return (u8 *)sLimiterRemovalSortName;
  if (cardId == 0x0379)
    return (u8 *)sJustDesertsSortName;
  if (cardId == 0x037A)
    return (u8 *)sGilasaurusSortName;
  if (cardId == 0x037B)
    return (u8 *)sGravityBindSortName;
  if (cardId == 0x037C)
    return (u8 *)sGiftOfTheMysticalElfSortName;
  if (cardId == 0x037D)
    return (u8 *)sRecklessGreedSortName;
  if (cardId == 0x037E)
    return (u8 *)sAirknightParshathSortName;
  if (cardId == 0x037F)
    return (u8 *)sAmphibiousBugrothMk3SortName;
  if (cardId == 0x0380)
    return (u8 *)sBlackTyrannoSortName;
  if (cardId == 0x0381)
    return (u8 *)sBlastingTheRuinsSortName;
  if (cardId == 0x0382)
    return (u8 *)sCurseOfDarknessSortName;
  if (cardId == 0x0383)
    return (u8 *)sCoffinSellerSortName;
  if (cardId == 0x0384)
    return (u8 *)sCardDestructionSortName;
  if (cardId == 0x0385)
    return (u8 *)sDarkRoomOfNightmareSortName;
  if (cardId == 0x0386)
    return (u8 *)sDarkDriceratopsSortName;
  if (cardId == 0x0387)
    return (u8 *)sGracefulCharitySortName;
  if (cardId == 0x0388)
    return (u8 *)sGreatMajuGarzettSortName;
  if (cardId == 0x0389)
    return (u8 *)sTrianglePowerSortName;
  if (cardId == 0x038A)
    return (u8 *)sTwinSwordsOfFlashingLightTryceSortName;
  if (cardId == 0x038B)
    return (u8 *)sThousandKnivesSortName;
  if (cardId == 0x038C)
    return (u8 *)sSoulTakerSortName;
  if (cardId == 0x038D)
    return (u8 *)sSolarRaySortName;
  if (cardId == 0x038E)
    return (u8 *)sSolemnWishesSortName;
  if (cardId == 0x038F)
    return (u8 *)sStealthBirdSortName;
  if (cardId == 0x0390)
    return (u8 *)sNeedleBurrowerSortName;
  if (cardId == 0x0391)
    return (u8 *)sKa2DesScissorsSortName;
  if (cardId == 0x0392)
    return (u8 *)sImperialOrderSortName;
  if (cardId == 0x0393)
    return (u8 *)sGrenMajuDaEizaSortName;
  if (cardId == 0x0394)
    return (u8 *)sRoyalDecreeSortName;
  if (cardId == 0x0395)
    return (u8 *)sReaperOnTheNightmareSortName;
  if (cardId == 0x0396)
    return (u8 *)sNegativeEnergySortName;
  if (cardId == 0x0397)
    return (u8 *)sMatazaTheZapperSortName;
  if (cardId == 0x0398)
    return (u8 *)sDoubleCostonSortName;
  if (cardId == 0x0399)
    return (u8 *)sPreciousCardsFromBeyondSortName;
  if (cardId == 0x039A)
    return (u8 *)sTyrantDragonSortName;
  if (cardId == 0x039B)
    return (u8 *)sFinalCountdownSortName;
  if (cardId == 0x039C)
    return (u8 *)sAbsorbingKidFromTheSkySortName;
  if (cardId == 0x039D)
    return (u8 *)sArsenalBugSortName;
  if (cardId == 0x039E)
    return (u8 *)sBurningLandSortName;
  if (cardId == 0x039F)
    return (u8 *)sBattleFootballerSortName;
  if (cardId == 0x03A0)
    return (u8 *)sDancingFairySortName;
  if (cardId == 0x03A1)
    return (u8 *)sSpiritOfTheBreezeSortName;
  if (cardId == 0x03A2)
    return (u8 *)sDropOffSortName;
  if (cardId == 0x03A3)
    return (u8 *)sGoblinKingSortName;
  if (cardId == 0x03A4)
    return (u8 *)sGranadoraSortName;
  if (cardId == 0x03A5)
    return (u8 *)sHyperHammerheadSortName;
  if (cardId == 0x03A6)
    return (u8 *)sGyakuGirePandaSortName;
  if (cardId == 0x03A7)
    return (u8 *)sGracefulDiceSortName;
  if (cardId == 0x03A8)
    return (u8 *)sBerserkGorillaSortName;
  if (cardId == 0x03A9)
    return (u8 *)sChaosGreedSortName;
  if (cardId == 0x03AA)
    return (u8 *)sBookOfMoonSortName;
  if (cardId == 0x03AB)
    return (u8 *)sBurningAlgaeSortName;
  if (cardId == 0x03AC)
    return (u8 *)sDarklordMarieSortName;
  if (cardId == 0x03AD)
    return (u8 *)sFenrirSortName;
  if (cardId == 0x03AE)
    return (u8 *)sMagicalMerchantSortName;
  if (cardId == 0x03AF)
    return (u8 *)sRaregoldArmorSortName;
  if (cardId == 0x03B0)
    return (u8 *)sSpiritReaperSortName;
  if (cardId == 0x03B1)
    return (u8 *)sThunderCrashSortName;
  if (cardId == 0x03B2)
    return (u8 *)sTorpedoFishSortName;
  if (cardId == 0x03B3)
    return (u8 *)sSevenToolsOfTheBanditSortName;
  if (cardId == 0x03B4)
    return (u8 *)sRivalryOfWarlordsSortName;
  if (cardId == 0x03B5)
    return (u8 *)sRingOfDestructionSortName;
  if (cardId == 0x03B6)
    return (u8 *)sSasukeSamurai2SortName;
  if (cardId == 0x03B7)
    return (u8 *)sSasukeSamurai3SortName;
  if (cardId == 0x03B8)
    return (u8 *)sServantOfCatabolismSortName;
  if (cardId == 0x03B9)
    return (u8 *)sManThroTroSortName;
  if (cardId == 0x03BA)
    return (u8 *)sLevelLimitAreaBSortName;
  if (cardId == 0x03BB)
    return (u8 *)sSpiritRyuSortName;
  if (cardId == 0x03BC)
    return (u8 *)sAmazonessTigerSortName;
  if (cardId == 0x03BD)
    return (u8 *)sBlastHeldByATributeSortName;
  if (cardId == 0x03BE)
    return (u8 *)sDDWarriorSortName;
  if (cardId == 0x03BF)
    return (u8 *)sConfiscationSortName;
  if (cardId == 0x03C0)
    return (u8 *)sBreakerTheMagicalWarriorSortName;
  if (cardId == 0x03C1)
    return (u8 *)sDesKangarooSortName;
  if (cardId == 0x03C2)
    return (u8 *)sDrillagoSortName;
  if (cardId == 0x03C3)
    return (u8 *)sDarkSnakeSyndromeSortName;
  if (cardId == 0x03C4)
    return (u8 *)sJarRobberSortName;
  if (cardId == 0x03C5)
    return (u8 *)sGravekeepersServantSortName;
  if (cardId == 0x03C6)
    return (u8 *)sDiceJarSortName;
  if (cardId == 0x03C7)
    return (u8 *)sKnightsTitleSortName;
  if (cardId == 0x03C8)
    return (u8 *)sJowlsOfDarkDemiseSortName;
  if (cardId == 0x03C9)
    return (u8 *)sKishidoSpiritSortName;
  if (cardId == 0x03CA)
    return (u8 *)sPossessedDarkSoulSortName;
  if (cardId == 0x03CB)
    return (u8 *)sRoyalKnightSortName;
  if (cardId == 0x03CC)
    return (u8 *)sTheThingInTheCraterSortName;
  if (cardId == 0x03CD)
    return (u8 *)sCreatureSwapSortName;
  if (cardId == 0x03CE)
    return (u8 *)sLesserFiendSortName;
  if (cardId == 0x03CF)
    return (u8 *)sSpiritOfThePotOfGreedSortName;
  if (cardId == 0x03D0)
    return (u8 *)sZaborgTheThunderMonarchSortName;
  if (cardId == 0x03D1)
    return (u8 *)sBottomlessShiftingSandSortName;
  if (cardId == 0x03D2)
    return (u8 *)sFirePrincessSortName;
  if (cardId == 0x03D3)
    return (u8 *)sInvaderOfTheThroneSortName;
  if (cardId == 0x03D4)
    return (u8 *)sTheFluteOfSummoningDragonSortName;
  if (cardId == 0x03D5)
    return (u8 *)sSpiritCallerSortName;
  if (cardId == 0x03D6)
    return (u8 *)sVengefulBogSpiritSortName;
  if (cardId == 0x03D7)
    return (u8 *)sWallOfRevealingLightSortName;
  if (cardId == 0x03D8)
    return (u8 *)sWorldSuppressionSortName;
  if (cardId == 0x03D9)
    return (u8 *)sRyuKishinClownSortName;
  if (cardId == 0x03DA)
    return (u8 *)sDarkDustSpiritSortName;
  if (cardId == 0x03DB)
    return (u8 *)sGhostKnightOfJackalSortName;
  if (cardId == 0x03DC)
    return (u8 *)sKaiserColosseumSortName;
  if (cardId == 0x03DD)
    return (u8 *)sNightmareWheelSortName;
  if (cardId == 0x03DE)
    return (u8 *)sMirrorWallSortName;
  if (cardId == 0x03DF)
    return (u8 *)sMajuGarzettSortName;
  if (cardId == 0x03E0)
    return (u8 *)sDustTornadoSortName;
  if (cardId == 0x03E1)
    return (u8 *)sEctoplasmerSortName;
  if (cardId == 0x03E2)
    return (u8 *)sLeviaDragonDaedalusSortName;
  if (cardId == 0x03E3)
    return (u8 *)sThebanNightmareSortName;
  if (cardId == 0x03E4)
    return (u8 *)sBigBangShotSortName;
  if (cardId == 0x03E5)
    return (u8 *)sPolymerizationSortName;
  if (cardId == 0x03E6)
    return (u8 *)sMobiusTheFrostMonarchSortName;
  if (cardId == 0x03E7)
    return (u8 *)sAmazonessArcherSortName;
  if (cardId == 0x03E8)
    return (u8 *)sHarpieLady1SortName;
  if (cardId == 0x03E9)
    return (u8 *)sHarpieLady2SortName;
  if (cardId == 0x03EA)
    return (u8 *)sHarpieLady3SortName;
  if (cardId == 0x03EB)
    return (u8 *)sSpellEconomicsSortName;
  if (cardId == 0x03EC)
    return (u8 *)sTheSanctuaryInTheSkySortName;
  if (cardId == 0x03ED)
    return (u8 *)sMirrorForceSortName;
  if (cardId == 0x03EE)
    return (u8 *)sChaosCommandMagicianSortName;
  if (cardId == 0x03EF)
    return (u8 *)sBookOfLifeSortName;
  if (cardId == 0x03F0)
    return (u8 *)sBookOfTaiyouSortName;
  if (cardId == 0x03F1)
    return (u8 *)sDeFusionSortName;
  if (cardId == 0x03F2)
    return (u8 *)sDiffusionWaveMotionSortName;
  if (cardId == 0x03F3)
    return (u8 *)sAutonomousActionUnitSortName;
  if (cardId == 0x03F4)
    return (u8 *)sALegendaryOceanSortName;
  if (cardId == 0x03F5)
    return (u8 *)sDarkMagicianOfChaosSortName;
  if (cardId == 0x03F6)
    return (u8 *)sChaosEmperorDragonEnvoyOfTheEndSortName;
  if (cardId == 0x03F7)
    return (u8 *)sBlackLusterSoldierEnvoyOfTheBeginningSortName;
  if (cardId == 0x03F8)
    return (u8 *)sFusionSageSortName;
  if (cardId == 0x03F9)
    return (u8 *)sPrematureBurialSortName;
  if (cardId == 0x03FA)
    return (u8 *)sTheTrickySortName;
  if (cardId == 0x03FB)
    return (u8 *)sTributeDollSortName;
  if (cardId == 0x03FC)
    return (u8 *)sAndroSphinxSortName;
  if (cardId == 0x03FD)
    return (u8 *)sAppropriateSortName;
  if (cardId == 0x03FE)
    return (u8 *)sAttackGuidanceArmorSortName;
  if (cardId == 0x03FF)
    return (u8 *)sArmedDragonLv3SortName;
  if (cardId == 0x0400)
    return (u8 *)sArmedDragonLv5SortName;
  if (cardId == 0x0401)
    return (u8 *)sArmedDragonLv7SortName;
  if (cardId == 0x0402)
    return (u8 *)sAttackAndReceiveSortName;
  if (cardId == 0x0403)
    return (u8 *)sBirdfaceSortName;
  if (cardId == 0x0404)
    return (u8 *)sBurdenOfTheMightySortName;
  if (cardId == 0x0405)
    return (u8 *)sCallOfTheMummySortName;
  if (cardId == 0x0406)
    return (u8 *)sCannonballSpearShellfishSortName;
  if (cardId == 0x0407)
    return (u8 *)sColdWaveSortName;
  if (cardId == 0x0408)
    return (u8 *)sContinuousDestructionPunchSortName;
  if (cardId == 0x0409)
    return (u8 *)sDamagePolarizerSortName;
  if (cardId == 0x040A)
    return (u8 *)sDarkBladeTheDragonKnightSortName;
  if (cardId == 0x040B)
    return (u8 *)sDesCounterblowSortName;
  if (cardId == 0x040C)
    return (u8 *)sDifferentDimensionCapsuleSortName;
  if (cardId == 0x040D)
    return (u8 *)sDimensionFusionSortName;
  if (cardId == 0x040E)
    return (u8 *)sDivineSerpentGehSortName;
  if (cardId == 0x040F)
    return (u8 *)sDonZaloogSortName;
  if (cardId == 0x0410)
    return (u8 *)sDoubleSpellSortName;
  if (cardId == 0x0411)
    return (u8 *)sDragonSRageSortName;
  if (cardId == 0x0412)
    return (u8 *)sDoppelgangerSortName;
  if (cardId == 0x0413)
    return (u8 *)sEmergencyProvisionsSortName;
  if (cardId == 0x0414)
    return (u8 *)sFatalAbacusSortName;
  if (cardId == 0x0415)
    return (u8 *)sForcedRequisitionSortName;
  if (cardId == 0x0416)
    return (u8 *)sFusionGateSortName;
  if (cardId == 0x0417)
    return (u8 *)sGranmargTheRockMonarchSortName;
  if (cardId == 0x0418)
    return (u8 *)sGreenGadgetSortName;
  if (cardId == 0x0419)
    return (u8 *)sGroundCollapseSortName;
  if (cardId == 0x041A)
    return (u8 *)sInsectImitationSortName;
  if (cardId == 0x041B)
    return (u8 *)sHorusTheBlackFlameDragonLv8SortName;
  if (cardId == 0x041C)
    return (u8 *)sHorusTheBlackFlameDragonLv4SortName;
  if (cardId == 0x041D)
    return (u8 *)sHorusTheBlackFlameDragonLv6SortName;
  if (cardId == 0x041E)
    return (u8 *)sJowgenTheSpiritualistSortName;
  if (cardId == 0x041F)
    return (u8 *)sKingDragunSortName;
  if (cardId == 0x0420)
    return (u8 *)sLastTurnSortName;
  if (cardId == 0x0421)
    return (u8 *)sKingTigerWanghuSortName;
  if (cardId == 0x0422)
    return (u8 *)sLekungaSortName;
  if (cardId == 0x0423)
    return (u8 *)sMagicalDimensionSortName;
  if (cardId == 0x0424)
    return (u8 *)sMagicalHatsSortName;
  if (cardId == 0x0425)
    return (u8 *)sMagicalScientistSortName;
  if (cardId == 0x0426)
    return (u8 *)sMagicalStoneExcavationSortName;
  if (cardId == 0x0427)
    return (u8 *)sManjuOfTheTenThousandHandsSortName;
  if (cardId == 0x0428)
    return (u8 *)sMarshmallonSortName;
  if (cardId == 0x0429)
    return (u8 *)sMaskOfDispelSortName;
  if (cardId == 0x042A)
    return (u8 *)sMaskOfTheAccursedSortName;
  if (cardId == 0x042B)
    return (u8 *)sMazeraDevilleSortName;
  if (cardId == 0x042C)
    return (u8 *)sMetamorphosisSortName;
  if (cardId == 0x042D)
    return (u8 *)sMirageOfNightmareSortName;
  if (cardId == 0x042E)
    return (u8 *)sMoltenZombieSortName;
  if (cardId == 0x042F)
    return (u8 *)sMonsterGateSortName;
  if (cardId == 0x0430)
    return (u8 *)sMonsterRecoverySortName;
  if (cardId == 0x0431)
    return (u8 *)sMoraleBoostSortName;
  if (cardId == 0x0432)
    return (u8 *)sMystikWokSortName;
  if (cardId == 0x0433)
    return (u8 *)sNecrovalleySortName;
  if (cardId == 0x0434)
    return (u8 *)sNeedleWallSortName;
  if (cardId == 0x0435)
    return (u8 *)sOjamaKingSortName;
  if (cardId == 0x0436)
    return (u8 *)sPainfulChoiceSortName;
  if (cardId == 0x0437)
    return (u8 *)sPandemoniumSortName;
  if (cardId == 0x0438)
    return (u8 *)sProtectorOfTheSanctuarySortName;
  if (cardId == 0x0439)
    return (u8 *)sRaigekiBreakSortName;
  if (cardId == 0x043A)
    return (u8 *)sRedGadgetSortName;
  if (cardId == 0x043B)
    return (u8 *)sRopeOfLifeSortName;
  if (cardId == 0x043C)
    return (u8 *)sRoyalMagicalLibrarySortName;
  if (cardId == 0x043D)
    return (u8 *)sScapegoatSortName;
  if (cardId == 0x043E)
    return (u8 *)sShareThePainSortName;
  if (cardId == 0x043F)
    return (u8 *)sSixthSenseSortName;
  if (cardId == 0x0440)
    return (u8 *)sSkilledDarkMagicianSortName;
  if (cardId == 0x0441)
    return (u8 *)sSkilledWhiteMagicianSortName;
  if (cardId == 0x0442)
    return (u8 *)sSolemnJudgmentSortName;
  if (cardId == 0x0443)
    return (u8 *)sSpellAbsorptionSortName;
  if (cardId == 0x0444)
    return (u8 *)sSphinxTeleiaSortName;
  if (cardId == 0x0445)
    return (u8 *)sStaunchDefenderSortName;
  if (cardId == 0x0446)
    return (u8 *)sStrayLambsSortName;
  if (cardId == 0x0447)
    return (u8 *)sStrongholdTheMovingFortressSortName;
  if (cardId == 0x0448)
    return (u8 *)sTheCreatorSortName;
  if (cardId == 0x0449)
    return (u8 *)sTheCreatorIncarnateSortName;
  if (cardId == 0x044A)
    return (u8 *)sTheShallowGraveSortName;
  if (cardId == 0x044B)
    return (u8 *)sTheinenTheGreatSphinxSortName;
  if (cardId == 0x044C)
    return (u8 *)sThestalosTheFirestormMonarchSortName;
  if (cardId == 0x044D)
    return (u8 *)sTornadoWallSortName;
  if (cardId == 0x044E)
    return (u8 *)sToonWorldSortName;
  if (cardId == 0x044F)
    return (u8 *)sTornadoBirdSortName;
  if (cardId == 0x0450)
    return (u8 *)sTrapDustshootSortName;
  if (cardId == 0x0451)
    return (u8 *)sUltimateObedientFiendSortName;
  if (cardId == 0x0452)
    return (u8 *)sWataponSortName;
  if (cardId == 0x0453)
    return (u8 *)sWhiteDragonRitualSortName;
  if (cardId == 0x0454)
    return (u8 *)sWildNaturesReleaseSortName;
  if (cardId == 0x0455)
    return (u8 *)sYellowGadgetSortName;
  if (cardId == 0x0456)
    return (u8 *)sDarkMagicAttackSortName;
  if (cardId == 0x0457)
    return (u8 *)sTriangleEcstasySparkSortName;
  if (cardId == 0x0458)
    return (u8 *)sBarrierStatueOfTheStormwindsSortName;
  if (cardId == 0x0459)
    return (u8 *)sBattleManiaSortName;
  if (cardId == 0x045A)
    return (u8 *)sExchangeOfTheSpiritSortName;
  if (cardId == 0x045B)
    return (u8 *)sFlameRulerSortName;
  if (cardId == 0x045C)
    return (u8 *)sMagiciansCircleSortName;
  if (cardId == 0x045D)
    return (u8 *)sMirageDragonSortName;
  if (cardId == 0x045E)
    return (u8 *)sSilentMagicianLv4SortName;
  if (cardId == 0x045F)
    return (u8 *)sSilentMagicianLv8SortName;
  if (cardId == 0x0460)
    return (u8 *)sWarriorOfAtlantisSortName;
  if (cardId == 0x0461)
    return (u8 *)sWeaponChangeSortName;
  if (cardId == 0x0462)
    return (u8 *)sACatOfIllOmenSortName;
  if (cardId == 0x0463)
    return (u8 *)sAmazonessFightingSpiritSortName;
  if (cardId == 0x0464)
    return (u8 *)sAmazonessSpellcasterSortName;
  if (cardId == 0x0465)
    return (u8 *)sAnOwlOfLuckSortName;
  if (cardId == 0x0466)
    return (u8 *)sCharmOfShabtiSortName;
  if (cardId == 0x0467)
    return (u8 *)sBazooTheSoulEaterSortName;
  if (cardId == 0x0468)
    return (u8 *)sDramaticRescueSortName;
  if (cardId == 0x0469)
    return (u8 *)sForgottenTempleOfTheDeepSortName;
  if (cardId == 0x046A)
    return (u8 *)sGravekeepersCannonholderSortName;
  if (cardId == 0x046B)
    return (u8 *)sGravekeepersChiefSortName;
  if (cardId == 0x046C)
    return (u8 *)sGravekeepersCurseSortName;
  if (cardId == 0x046D)
    return (u8 *)sGravekeepersGuardSortName;
  if (cardId == 0x046E)
    return (u8 *)sGravekeepersSpearSoldierSortName;
  if (cardId == 0x046F)
    return (u8 *)sGravekeepersSpySortName;
  if (cardId == 0x0470)
    return (u8 *)sGravekeepersVassalSortName;
  if (cardId == 0x0471)
    return (u8 *)sInfernoFireBlastSortName;
  if (cardId == 0x0472)
    return (u8 *)sGravekeepersWatcherSortName;
  if (cardId == 0x0473)
    return (u8 *)sReasoningSortName;
  if (cardId == 0x0474)
    return (u8 *)sRiteOfSpiritSortName;
  if (cardId == 0x0475)
    return (u8 *)sRoyalTributeSortName;
  if (cardId == 0x0476)
    return (u8 *)sSalvageSortName;
  if (cardId == 0x0477)
    return (u8 *)sSilentSwordsmanLv3SortName;
  if (cardId == 0x0478)
    return (u8 *)sSilentSwordsmanLv5SortName;
  if (cardId == 0x0479)
    return (u8 *)sSilentSwordsmanLv7SortName;
  if (cardId == 0x047A)
    return (u8 *)sTwisterSortName;
  if (cardId == 0x047B)
    return (u8 *)sWhiteHornedDragonSortName;

  return gCardNames[cardId];
}

static u16 GetCustomCardNameSortOrder(u16 cardId) {
  u16 i;

  for (i = 0; i < NUM_CUSTOM_NAME_SORT_CARDS; i++)
    if (sCustomCardsByName[i] == cardId)
      return sCustomCardNameSortOrder[i];

  return 0;
}
