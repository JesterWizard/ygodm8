#include "global.h"

#define NUM_CUSTOM_NAME_SORT_CARDS 1043

static const u8 sAmazonChainMasterSortName[] APPEND_RODATA = "Amazoness Chain Master";
static const u8 sAmazonFighterSortName[] APPEND_RODATA = "Amazoness Fighter";
static const u8 sAmazonSwordWomanSortName[] APPEND_RODATA = "Amazoness Sword Woman";
static const u8 sSorcererOfDarkMagicSortName[] APPEND_RODATA = "Sorcerer of Dark Magic";
static const u8 sDeckDestructionVirusSortName[] APPEND_RODATA = "Deck Destruction Virus";
static const u8 sMagiciansValkyriaSortName[] APPEND_RODATA = "Magician's Valkyria";
static const u8 sBlueEyesShiningDragonSortName[] APPEND_RODATA = "Blue-Eyes Shining Dragon";
static const u8 sPaladinOfWhiteDragonSortName[] APPEND_RODATA = "Paladin Of White Dragon";
static const u8 sCardOfDemiseSortName[] APPEND_RODATA = "Card Of Demise";
static const u8 sCardOfSanctitySortName[] APPEND_RODATA = "Card Of Sanctity";
static const u8 sShieldAndSwordSortName[] APPEND_RODATA = "Shield And Sword";
static const u8 sBlueEyesChaosMaxDragonSortName[] APPEND_RODATA = "Blue-Eyes Chaos Max Dragon";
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
static const u8 sTheAgentOfCreationVenusSortName[] APPEND_RODATA = "The Agent Of Creation - Venus";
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
static const u8 sCyberDragonSortName[] APPEND_RODATA = "Cyber Dragon";
static const u8 sCyberTwinDragonSortName[] APPEND_RODATA = "Cyber Twin Dragon";
static const u8 sCyberEndDragonSortName[] APPEND_RODATA = "Cyber End Dragon";
static const u8 sCaiusTheShadowMonarchSortName[] APPEND_RODATA = "Caius the Shadow Monarch";
static const u8 sMobiusTheFrostMonarchSortName[] APPEND_RODATA = "Mobius the Frost Monarch";
static const u8 sProtoCyberDragonSortName[] APPEND_RODATA = "Proto-Cyber Dragon";
static const u8 sAmazonessArcherSortName[] APPEND_RODATA = "Amazoness Archer";
static const u8 sElementalHeroAvianSortName[] APPEND_RODATA = "Elemental HERO Avian";
static const u8 sElementalHeroBurstinatrixSortName[] APPEND_RODATA = "Elemental HERO Burstinatrix";
static const u8 sElementalHeroSparkmanSortName[] APPEND_RODATA = "Elemental HERO Sparkman";
static const u8 sElementalHeroBubblemanSortName[] APPEND_RODATA = "Elemental HERO Bubbleman";
static const u8 sElementalHeroWildheartSortName[] APPEND_RODATA = "Elemental HERO Wildheart";
static const u8 sElementalHeroBladedgeSortName[] APPEND_RODATA = "Elemental HERO Bladedge";
static const u8 sElementalHeroClaymanSortName[] APPEND_RODATA = "Elemental HERO Clayman";
static const u8 sElementalHeroMudballmanSortName[] APPEND_RODATA = "Elemental HERO Mudballman";
static const u8 sHarpieLady1SortName[] APPEND_RODATA = "Harpie Lady 1";
static const u8 sHarpieLady2SortName[] APPEND_RODATA = "Harpie Lady 2";
static const u8 sHarpieLady3SortName[] APPEND_RODATA = "Harpie Lady 3";
static const u8 sSpellEconomicsSortName[] APPEND_RODATA = "Spell Economics";
static const u8 sTheSanctuaryInTheSkySortName[] APPEND_RODATA = "The Sanctuary in the Sky";
static const u8 sMirrorForceSortName[] APPEND_RODATA = "Mirror Force";
static const u8 sLevelLimitAreaASortName[] APPEND_RODATA = "Level Limit - Area A";
static const u8 sBlueEyesChaosDragonSortName[] APPEND_RODATA = "Blue-Eyes Chaos Dragon";
static const u8 sBlowbackDragonSortName[] APPEND_RODATA = "Blowback Dragon";
static const u8 sChaosCommandMagicianSortName[] APPEND_RODATA = "Chaos Command Magician";
static const u8 sBookOfLifeSortName[] APPEND_RODATA = "Book of Life";
static const u8 sBookOfTaiyouSortName[] APPEND_RODATA = "Book of Taiyou";
static const u8 sDeFusionSortName[] APPEND_RODATA = "De-Fusion";
static const u8 sDiffusionWaveMotionSortName[] APPEND_RODATA = "Diffusion Wave-Motion";
static const u8 sAutonomousActionUnitSortName[] APPEND_RODATA = "Autonomous Action Unit";
static const u8 sElementalHeroRampartBlasterSortName[] APPEND_RODATA = "Elemental HERO Rampart Blaster";
static const u8 sALegendaryOceanSortName[] APPEND_RODATA = "A Legendary Ocean";
static const u8 sDarkMagicianOfChaosSortName[] APPEND_RODATA = "Dark Magician of Chaos";
static const u8 sDedicationThroughLightAndDarknessSortName[] APPEND_RODATA = "Dedication through Light and Darkness";
static const u8 sElementalHeroSteamHealerSortName[] APPEND_RODATA = "Elemental HERO Steam Healer";
static const u8 sElementalHeroPhoenixEnforcerSortName[] APPEND_RODATA = "Elemental HERO Phoenix Enforcer";
static const u8 sElementalHeroShiningPhoenixEnforcerSortName[] APPEND_RODATA = "Elemental HERO Shining Phoenix Enforcer";
static const u8 sElementalHeroFlameWingmanSortName[] APPEND_RODATA = "Elemental HERO Flame Wingman";
static const u8 sElementalHeroShiningFlareWingmanSortName[] APPEND_RODATA = "Elemental HERO Shining Flare Wingman";
static const u8 sElementalHeroTempestSortName[] APPEND_RODATA = "Elemental HERO Tempest";
static const u8 sElementalHeroWildedgeSortName[] APPEND_RODATA = "Elemental HERO Wildedge";
static const u8 sElementalHeroThunderGiantSortName[] APPEND_RODATA = "Elemental HERO Thunder Giant";
static const u8 sElementalHeroMarinerSortName[] APPEND_RODATA = "Elemental HERO Mariner";
static const u8 sElementalHeroElectrumSortName[] APPEND_RODATA = "Elemental HERO Electrum";
static const u8 sElementalHeroNecroshadeSortName[] APPEND_RODATA = "Elemental HERO Necroshade";
static const u8 sMiracleFusionSortName[] APPEND_RODATA = "Miracle Fusion";
static const u8 sTheAgentOfForceMarsSortName[] APPEND_RODATA = "The Agent of Force - Mars";
static const u8 sChaosEmperorDragonEnvoyOfTheEndSortName[] APPEND_RODATA = "Chaos Emperor Dragon - Envoy of the End";
static const u8 sBlackLusterSoldierEnvoyOfTheBeginningSortName[] APPEND_RODATA = "Black Luster Soldier - Envoy of the Beginning";
static const u8 sElementalHeroNeosSortName[] APPEND_RODATA = "Elemental HERO Neos";
static const u8 sElementalHeroWoodsmanSortName[] APPEND_RODATA = "Elemental HERO Woodsman";
static const u8 sElementalHeroOceanSortName[] APPEND_RODATA = "Elemental HERO Ocean";
static const u8 sElementalHeroHeatSortName[] APPEND_RODATA = "Elemental HERO Heat";
static const u8 sElementalHeroLadyHeatSortName[] APPEND_RODATA = "Elemental HERO Lady Heat";
static const u8 sElementalHeroNeosAliusSortName[] APPEND_RODATA = "Elemental HERO Neos Alius";
static const u8 sElementalHeroGreatTornadoSortName[] APPEND_RODATA = "Elemental HERO Great Tornado";
static const u8 sElementalHeroTerraFirmaSortName[] APPEND_RODATA = "Elemental HERO Terra Firma";
static const u8 sElementalHeroKnospeSortName[] APPEND_RODATA = "Elemental HERO Knospe";
static const u8 sElementalHeroPoisonRoseSortName[] APPEND_RODATA = "Elemental HERO Poison Rose";
static const u8 sElementalHeroAbsoluteZeroSortName[] APPEND_RODATA = "Elemental HERO Absolute Zero";
static const u8 sElementalHeroWildWingmanSortName[] APPEND_RODATA = "Elemental HERO Wild Wingman";
static const u8 sElementalHeroVolticSortName[] APPEND_RODATA = "Elemental HERO Voltic";
static const u8 sElementalHeroFlashSortName[] APPEND_RODATA = "Elemental HERO Flash";
static const u8 sElementalHeroGaiaSortName[] APPEND_RODATA = "Elemental HERO Gaia";
static const u8 sElementalHeroEscuridaoSortName[] APPEND_RODATA = "Elemental HERO Escuridao";
static const u8 sElementalHeroTheShiningSortName[] APPEND_RODATA = "Elemental HERO The Shining";
static const u8 sElementalHeroInfernoSortName[] APPEND_RODATA = "Elemental HERO Inferno";
static const u8 sElementalHeroNecroidShamanSortName[] APPEND_RODATA = "Elemental HERO Necroid Shaman";
static const u8 sElementalHeroPlasmaViceSortName[] APPEND_RODATA = "Elemental HERO Plasma Vice";
static const u8 sFusionRecoverySortName[] APPEND_RODATA = "Fusion Recovery";
static const u8 sSkyscraperSortName[] APPEND_RODATA = "Skyscraper";
static const u8 sHHeatedHeartSortName[] APPEND_RODATA = "H - Heated Heart";
static const u8 sEEmergencyCallSortName[] APPEND_RODATA = "E - Emergency Call";
static const u8 sRRighteousJusticeSortName[] APPEND_RODATA = "R - Righteous Justice";
static const u8 sOOversoulSortName[] APPEND_RODATA = "O - Oversoul";
static const u8 sFutureFusionSortName[] APPEND_RODATA = "Future Fusion";
static const u8 sElementalHeroCaptainGoldSortName[] APPEND_RODATA = "Elemental HERO Captain Gold";
static const u8 sElementalHeroIceEdgeSortName[] APPEND_RODATA = "Elemental HERO Ice Edge";
static const u8 sElementalHeroBlazemanSortName[] APPEND_RODATA = "Elemental HERO Blazeman";
static const u8 sElementalHeroStratosSortName[] APPEND_RODATA = "Elemental HERO Stratos";
static const u8 sChimeratechOverdragonSortName[] APPEND_RODATA = "Chimeratech Overdragon";
static const u8 sCyberneticFusionSupportSortName[] APPEND_RODATA = "Cybernetic Fusion Support";
static const u8 sOverloadFusionSortName[] APPEND_RODATA = "Overload Fusion";
static const u8 sPowerBondSortName[] APPEND_RODATA = "Power Bond";
static const u8 sFusionSageSortName[] APPEND_RODATA = "Fusion Sage";
static const u8 sLyriluscIndependentNightingaleSortName[] APPEND_RODATA = "Lyrilusc - Independent Nightingale";
static const u8 sTheTyrantNeptuneSortName[] APPEND_RODATA = "The Tyrant Neptune";
static const u8 sTheSplendidVenusSortName[] APPEND_RODATA = "The Splendid Venus";
static const u8 sTheBigSaturnSortName[] APPEND_RODATA = "The Big Saturn";
static const u8 sTheTripperMercurySortName[] APPEND_RODATA = "The Tripper Mercury";
static const u8 sTheGrandJupiterSortName[] APPEND_RODATA = "The Grand Jupiter";
static const u8 sTheDespairUranusSortName[] APPEND_RODATA = "The Despair Uranus";
static const u8 sTheBlazingMarsSortName[] APPEND_RODATA = "The Blazing Mars";
static const u8 sTheSuppressionPlutoSortName[] APPEND_RODATA = "The Suppression Pluto";
static const u8 sTheSupremacySunSortName[] APPEND_RODATA = "The Supremacy Sun";
static const u8 sMightyAngelVirchSortName[] APPEND_RODATA = "Mighty Angel Virch";
static const u8 sTinyAngelSortName[] APPEND_RODATA = "Tiny Angel";
static const u8 sZerielSortName[] APPEND_RODATA = "Zeriel";
static const u8 sShatielSortName[] APPEND_RODATA = "Shatiel";
static const u8 sSeraphimBlasterSortName[] APPEND_RODATA = "Seraphim Blaster";
static const u8 sIofielSortName[] APPEND_RODATA = "Iofiel";
static const u8 sArchlordKristyaSortName[] APPEND_RODATA = "Archlord Kristya";
static const u8 sTethysGoddessOfLightSortName[] APPEND_RODATA = "Tethys, Goddess of Light";
static const u8 sAthenaSortName[] APPEND_RODATA = "Athena";
static const u8 sValhallaHallOfTheFallenSortName[] APPEND_RODATA = "Valhalla, Hall of the Fallen";
static const u8 sAngelsTearSortName[] APPEND_RODATA = "Angel's Tear";
static const u8 sDivineSanctuarySortName[] APPEND_RODATA = "Divine Sanctuary";
static const u8 sCourtOfJusticeSortName[] APPEND_RODATA = "Court of Justice";
static const u8 sHecatriceSortName[] APPEND_RODATA = "Hecatrice";
static const u8 sPrematureBurialSortName[] APPEND_RODATA = "Premature Burial";
static const u8 sYubelSortName[] APPEND_RODATA = "Yubel";
static const u8 sYubelTerrorIncarnateSortName[] APPEND_RODATA = "Yubel - Terror Incarnate";
static const u8 sYubelTheUltimateNightmareSortName[] APPEND_RODATA = "Yubel - The Ultimate Nightmare";
static const u8 sTheTrickySortName[] APPEND_RODATA = "The Tricky";
static const u8 sTheWickedDreadrootSortName[] APPEND_RODATA = "The Wicked Dreadroot";
static const u8 sTheWickedEraserSortName[] APPEND_RODATA = "The Wicked Eraser";
static const u8 sTheWickedAvatarSortName[] APPEND_RODATA = "The Wicked Avatar";
static const u8 sTributeDollSortName[] APPEND_RODATA = "Tribute Doll";
static const u8 sTradeInSortName[] APPEND_RODATA = "Trade-In";
static const u8 sCyberBarrierDragonSortName[] APPEND_RODATA = "Cyber Barrier Dragon";
static const u8 sCyberLaserDragonSortName[] APPEND_RODATA = "Cyber Laser Dragon";
static const u8 sDarkEndDragonSortName[] APPEND_RODATA = "Dark End Dragon";
static const u8 sLightEndDragonSortName[] APPEND_RODATA = "Light End Dragon";
static const u8 sDarkArmedDragonSortName[] APPEND_RODATA = "Dark Armed Dragon";
static const u8 sAHeroEmergesSortName[] APPEND_RODATA = "A Hero Emerges";
static const u8 sAHeroLivesSortName[] APPEND_RODATA = "A Hero Lives";
static const u8 sAWingbeatOfGiantDragonSortName[] APPEND_RODATA = "A Wingbeat of Giant Dragon";
static const u8 sAllureOfDarknessSortName[] APPEND_RODATA = "Allure of Darkness";
static const u8 sAmuletDragonSortName[] APPEND_RODATA = "Amulet Dragon";
static const u8 sAndroSphinxSortName[] APPEND_RODATA = "Andro Sphinx";
static const u8 sAntiSpellFragranceSortName[] APPEND_RODATA = "Anti-Spell Fragrance";
static const u8 sAppropriateSortName[] APPEND_RODATA = "Appropriate";
static const u8 sApprenticeIllusionMagicianSortName[] APPEND_RODATA = "Apprentice Illusion Magician";
static const u8 sApparationSortName[] APPEND_RODATA = "Apparition";
static const u8 sAttackGuidanceArmorSortName[] APPEND_RODATA = "Attack Guidance Armor";
static const u8 sAttackReflectorUnitSortName[] APPEND_RODATA = "Attack Reflector Unit";
static const u8 sBackupSquadSortName[] APPEND_RODATA = "Backup Squad";
static const u8 sArmageddonKnightSortName[] APPEND_RODATA = "Armageddon Knight";
static const u8 sArmedDragonLv3SortName[] APPEND_RODATA = "Armed Dragon LV3";
static const u8 sArmedDragonLv5SortName[] APPEND_RODATA = "Armed Dragon LV5";
static const u8 sArmedDragonLv7SortName[] APPEND_RODATA = "Armed Dragon LV7";
static const u8 sArmedDragonLv10SortName[] APPEND_RODATA = "Armed Dragon LV10";
static const u8 sAttackAndReceiveSortName[] APPEND_RODATA = "Attack and Receive";
static const u8 sBackfireSortName[] APPEND_RODATA = "Backfire";
static const u8 sHamonLordOfStrikingThunderSortName[] APPEND_RODATA = "Hamon, Lord of Striking Thunder";
static const u8 sUriaLordOfSearingFlamesSortName[] APPEND_RODATA = "Uria, Lord of Searing Flames";
static const u8 sRavielLordOfPhantasmsSortName[] APPEND_RODATA = "Raviel, Lord of Phantasms";
static const u8 sBerserkerSoulSortName[] APPEND_RODATA = "Berserker Soul";
static const u8 sBirdfaceSortName[] APPEND_RODATA = "Birdface";
static const u8 sBubbleBlasterSortName[] APPEND_RODATA = "Bubble Blaster";
static const u8 sBurdenOfTheMightySortName[] APPEND_RODATA = "Burden of the Mighty";
static const u8 sCallOfTheMummySortName[] APPEND_RODATA = "Call of the Mummy";
static const u8 sCannonballSpearShellfishSortName[] APPEND_RODATA = "Cannonball Spear Shellfish";
static const u8 sCelestialSwordEatosSortName[] APPEND_RODATA = "Celestial Sword - Eatos";
static const u8 sChaosFormSortName[] APPEND_RODATA = "Chaos Form";
static const u8 sChickenGameSortName[] APPEND_RODATA = "Chicken Game";
static const u8 sChimeratechFortressDragonSortName[] APPEND_RODATA = "Chimeratech Fortress Dragon";
static const u8 sChimeratechMegafleetDragonSortName[] APPEND_RODATA = "Chimeratech Megafleet Dragon";
static const u8 sChimeratechRampageDragonSortName[] APPEND_RODATA = "Chimeratech Rampage Dragon";
static const u8 sClockTowerPrisonSortName[] APPEND_RODATA = "Clock Tower Prison";
static const u8 sColdWaveSortName[] APPEND_RODATA = "Cold Wave";
static const u8 sContinuousDestructionPunchSortName[] APPEND_RODATA = "Continuous Destruction Punch";
static const u8 sCyberEltaninSortName[] APPEND_RODATA = "Cyber Eltanin";
static const u8 sCyberKirinSortName[] APPEND_RODATA = "Cyber Kirin";
static const u8 sCyberPhoenixSortName[] APPEND_RODATA = "Cyber Phoenix";
static const u8 sCyberValleySortName[] APPEND_RODATA = "Cyber Valley";
static const u8 sCyberneticZoneSortName[] APPEND_RODATA = "Cybernetic Zone";
static const u8 sDTacticsSortName[] APPEND_RODATA = "D - Tactics";
static const u8 sDTimeSortName[] APPEND_RODATA = "D - Time";
static const u8 sDamagePolarizerSortName[] APPEND_RODATA = "Damage Polarizer";
static const u8 sDBurstSortName[] APPEND_RODATA = "D - Burst";
static const u8 sDForceSortName[] APPEND_RODATA = "D - Force";
static const u8 sDarkBladeTheDragonKnightSortName[] APPEND_RODATA = "Dark Blade the Dragon Knight";
static const u8 sDarkGrepherSortName[] APPEND_RODATA = "Dark Grepher";
static const u8 sDarkMagicianGirlTheDragonKnightSortName[] APPEND_RODATA = "Dark Magician Girl the Dragon Knight";
static const u8 sDarklordNurseReficuleSortName[] APPEND_RODATA = "Darklord Nurse Reficule";
static const u8 sDarknessNeosphereSortName[] APPEND_RODATA = "Darkness Neosphere";
static const u8 sDarkCityAtMidnightSortName[] APPEND_RODATA = "Dark City at Midnight";
static const u8 sDarkMagicianTheDragonKnightSortName[] APPEND_RODATA = "Dark Magician the Dragon Knight";
static const u8 sDecoyDragonSortName[] APPEND_RODATA = "Decoy Dragon";
static const u8 sDesCounterblowSortName[] APPEND_RODATA = "Des Counterblow";
static const u8 sDespairFromTheDarkSortName[] APPEND_RODATA = "Despair from the Dark";
static const u8 sDestinyDrawSortName[] APPEND_RODATA = "Destiny Draw";
static const u8 sDestinyEndDragoonSortName[] APPEND_RODATA = "Destiny End Dragoon";
static const u8 sDestinyHeroCaptainTenaciousSortName[] APPEND_RODATA = "Destiny HERO - Captain Tenacious";
static const u8 sDestinyHeroDasherSortName[] APPEND_RODATA = "Destiny HERO - Dasher";
static const u8 sDestinyHeroDefenderSortName[] APPEND_RODATA = "Destiny HERO - Defender";
static const u8 sDestinyHeroDiamondDudeSortName[] APPEND_RODATA = "Destiny HERO - Diamond Dude";
static const u8 sDestinyHeroDiskCommanderSortName[] APPEND_RODATA = "Destiny HERO - Disk Commander";
static const u8 sDestinyHeroDogmaSortName[] APPEND_RODATA = "Destiny HERO - Dogma";
static const u8 sDestinyHeroDoomLordSortName[] APPEND_RODATA = "Destiny HERO - Doom Lord";
static const u8 sDestinyHeroDoubleDudeSortName[] APPEND_RODATA = "Destiny HERO - Double Dude";
static const u8 sDestinyHeroDrawhandSortName[] APPEND_RODATA = "Destiny HERO - Drawhand";
static const u8 sDestinyHeroDreadServantSortName[] APPEND_RODATA = "Destiny HERO - Dread Servant";
static const u8 sDestinyHeroDreadmasterSortName[] APPEND_RODATA = "Destiny HERO - Dreadmaster";
static const u8 sDestinyHeroDreamerSortName[] APPEND_RODATA = "Destiny HERO - Dreamer";
static const u8 sDestinyHeroDynatagSortName[] APPEND_RODATA = "Destiny HERO - Dynatag";
static const u8 sDestinyHeroFearMongerSortName[] APPEND_RODATA = "Destiny HERO - Fear Monger";
static const u8 sDestinyHeroMaliciousSortName[] APPEND_RODATA = "Destiny HERO - Malicious";
static const u8 sDestinyHeroPlasmaSortName[] APPEND_RODATA = "Destiny HERO - Plasma";
static const u8 sDifferentDimensionCapsuleSortName[] APPEND_RODATA = "Different Dimension Capsule";
static const u8 sDimensionFusionSortName[] APPEND_RODATA = "Dimension Fusion";
static const u8 sDivineSerpentGehSortName[] APPEND_RODATA = "Divine Serpent Geh";
static const u8 sDonZaloogSortName[] APPEND_RODATA = "Don Zaloog";
static const u8 sDoubleSpellSortName[] APPEND_RODATA = "Double Spell";
static const u8 sDragonSRageSortName[] APPEND_RODATA = "Dragon's Rage";
static const u8 sDoctorDSortName[] APPEND_RODATA = "Doctor D";
static const u8 sDoomVirusDragonSortName[] APPEND_RODATA = "Doom Virus Dragon";
static const u8 sDoppelgangerSortName[] APPEND_RODATA = "Doppelganger";
static const u8 sEmergencyProvisionsSortName[] APPEND_RODATA = "Emergency Provisions";
static const u8 sExodiusTheUltimateForbiddenLordSortName[] APPEND_RODATA = "Exodius the Ultimate Forbidden Lord";
static const u8 sFatalAbacusSortName[] APPEND_RODATA = "Fatal Abacus";
static const u8 sFelgrandDragonSortName[] APPEND_RODATA = "Felgrand Dragon";
static const u8 sFiresOfDoomsdaySortName[] APPEND_RODATA = "Fires of Doomsday";
static const u8 sForcedRequisitionSortName[] APPEND_RODATA = "Forced Requisition";
static const u8 sDrainTimeSortName[] APPEND_RODATA = "Drain Time";
static const u8 sFieldsSanctuarySortName[] APPEND_RODATA = "Fields Sanctuary";
static const u8 sFusionGateSortName[] APPEND_RODATA = "Fusion Gate";
static const u8 sGiftCardSortName[] APPEND_RODATA = "Gift Card";
static const u8 sGoddessBowSortName[] APPEND_RODATA = "Goddess Bow";
static const u8 sGorzTheEmissaryOfDarknessSortName[] APPEND_RODATA = "Gorz the Emissary of Darkness";
static const u8 sGranmargTheRockMonarchSortName[] APPEND_RODATA = "Granmarg the Rock Monarch";
static const u8 sGreenGadgetSortName[] APPEND_RODATA = "Green Gadget";
static const u8 sGroundCollapseSortName[] APPEND_RODATA = "Ground Collapse";
static const u8 sHeroFlashSortName[] APPEND_RODATA = "Hero Flash!!";
static const u8 sInsectImitationSortName[] APPEND_RODATA = "Insect Imitation";
static const u8 sInstantFusionSortName[] APPEND_RODATA = "Instant Fusion";
static const u8 sGuardianEatosSortName[] APPEND_RODATA = "Guardian Eatos";
static const u8 sHeraldOfCreationSortName[] APPEND_RODATA = "Herald of Creation";
static const u8 sHolactieTheCreatorOfLightSortName[] APPEND_RODATA = "Holactie the Creator of Light";
static const u8 sHorusTheBlackFlameDragonLv8SortName[] APPEND_RODATA = "Horus the Black Flame Dragon LV8";
static const u8 sHorusTheBlackFlameDragonLv4SortName[] APPEND_RODATA = "Horus the Black Flame Dragon LV4";
static const u8 sHorusTheBlackFlameDragonLv6SortName[] APPEND_RODATA = "Horus the Black Flame Dragon LV6";
static const u8 sJowgenTheSpiritualistSortName[] APPEND_RODATA = "Jowgen the Spiritualist";
static const u8 sJudgmentDragonSortName[] APPEND_RODATA = "Judgment Dragon";
static const u8 sKingDragunSortName[] APPEND_RODATA = "King Dragun";
static const u8 sKingOfTheSwampSortName[] APPEND_RODATA = "King of the Swamp";
static const u8 sKurazTheLightMonarchSortName[] APPEND_RODATA = "Kuraz the Light Monarch";
static const u8 sKuribanditSortName[] APPEND_RODATA = "Kuribandit";
static const u8 sLastTurnSortName[] APPEND_RODATA = "Last Turn";
static const u8 sLegendaryFlameLordSortName[] APPEND_RODATA = "Legendary Flame Lord";
static const u8 sKingTigerWanghuSortName[] APPEND_RODATA = "King Tiger Wanghu";
static const u8 sLekungaSortName[] APPEND_RODATA = "Lekunga";
static const u8 sLightAndDarknessDragonSortName[] APPEND_RODATA = "Light and Darkness Dragon";
static const u8 sMaAtSortName[] APPEND_RODATA = "Ma'at";
static const u8 sMagicalDimensionSortName[] APPEND_RODATA = "Magical Dimension";
static const u8 sMagicalHatsSortName[] APPEND_RODATA = "Magical Hats";
static const u8 sMagicalPlantMandragolaSortName[] APPEND_RODATA = "Magical Plant Mandragola";
static const u8 sMagicalScientistSortName[] APPEND_RODATA = "Magical Scientist";
static const u8 sMagicalStoneExcavationSortName[] APPEND_RODATA = "Magical Stone Excavation";
static const u8 sMajesticMechGoryuSortName[] APPEND_RODATA = "Majestic Mech - Goryu";
static const u8 sManjuOfTheTenThousandHandsSortName[] APPEND_RODATA = "Manju of the Ten Thousand Hands";
static const u8 sMarshmallonSortName[] APPEND_RODATA = "Marshmallon";
static const u8 sMaskOfDispelSortName[] APPEND_RODATA = "Mask of Dispel";
static const u8 sMaskOfTheAccursedSortName[] APPEND_RODATA = "Mask of the Accursed";
static const u8 sMausoleumOfTheEmperorSortName[] APPEND_RODATA = "Mausoleum of the Emperor";
static const u8 sMazeraDevilleSortName[] APPEND_RODATA = "Mazera DeVille";
static const u8 sMetamorphosisSortName[] APPEND_RODATA = "Metamorphosis";
static const u8 sMeteorainSortName[] APPEND_RODATA = "Meteorain";
static const u8 sMirageOfNightmareSortName[] APPEND_RODATA = "Mirage of Nightmare";
static const u8 sMoltenZombieSortName[] APPEND_RODATA = "Molten Zombie";
static const u8 sMonsterGateSortName[] APPEND_RODATA = "Monster Gate";
static const u8 sMonsterRecoverySortName[] APPEND_RODATA = "Monster Recovery";
static const u8 sMoraleBoostSortName[] APPEND_RODATA = "Morale Boost";
static const u8 sMucusYolkSortName[] APPEND_RODATA = "Mucus Yolk";
static const u8 sMystikWokSortName[] APPEND_RODATA = "Mystik Wok";
static const u8 sNecrovalleySortName[] APPEND_RODATA = "Necrovalley";
static const u8 sNeedleWallSortName[] APPEND_RODATA = "Needle Wall";
static const u8 sNeosWisemanSortName[] APPEND_RODATA = "Neos Wiseman";
static const u8 sNuminousHealerSortName[] APPEND_RODATA = "Numinous Healer";
static const u8 sOjamaKingSortName[] APPEND_RODATA = "Ojama King";
static const u8 sOverDestinySortName[] APPEND_RODATA = "Over Destiny";
static const u8 sPainfulChoiceSortName[] APPEND_RODATA = "Painful Choice";
static const u8 sPandemoniumSortName[] APPEND_RODATA = "Pandemonium";
static const u8 sParallelWorldFusionSortName[] APPEND_RODATA = "Parallel World Fusion";
static const u8 sPhotonGeneratorUnitSortName[] APPEND_RODATA = "Photon Generator Unit";
static const u8 sPoisonOfTheOldManSortName[] APPEND_RODATA = "Poison of the Old Man";
static const u8 sProtectorOfTheSanctuarySortName[] APPEND_RODATA = "Protector of the Sanctuary";
static const u8 sQuintetMagicianSortName[] APPEND_RODATA = "Quintet Magician";
static const u8 sRaigekiBreakSortName[] APPEND_RODATA = "Raigeki Break";
static const u8 sProphecySortName[] APPEND_RODATA = "Prophecy";
static const u8 sReaperScytheDreadscytheSortName[] APPEND_RODATA = "Reaper Scythe - Dreadscythe";
static const u8 sRedEyesDarknessMetalDragonSortName[] APPEND_RODATA = "Red-Eyes Darkness Metal Dragon";
static const u8 sRedEyesTransmigrationSortName[] APPEND_RODATA = "Red-Eyes Transmigration";
static const u8 sRedGadgetSortName[] APPEND_RODATA = "Red Gadget";
static const u8 sRelaySoulSortName[] APPEND_RODATA = "Relay Soul";
static const u8 sReverseOfReverseSortName[] APPEND_RODATA = "Reverse of Reverse";
static const u8 sRocketHermosCannonSortName[] APPEND_RODATA = "Rocket Hermos Cannon";
static const u8 sRopeOfLifeSortName[] APPEND_RODATA = "Rope of Life";
static const u8 sRoyalMagicalLibrarySortName[] APPEND_RODATA = "Royal Magical Library";
static const u8 sScapegoatSortName[] APPEND_RODATA = "Scapegoat";
static const u8 sSecondCoinTossSortName[] APPEND_RODATA = "Second Coin Toss";
static const u8 sSecretVillageOfTheSpellcastersSortName[] APPEND_RODATA = "Secret Village of the Spellcasters";
static const u8 sShareThePainSortName[] APPEND_RODATA = "Share the Pain";
static const u8 sSixthSenseSortName[] APPEND_RODATA = "Sixth Sense";
static const u8 sSkilledDarkMagicianSortName[] APPEND_RODATA = "Skilled Dark Magician";
static const u8 sSkilledWhiteMagicianSortName[] APPEND_RODATA = "Skilled White Magician";
static const u8 sSolemnJudgmentSortName[] APPEND_RODATA = "Solemn Judgment";
static const u8 sSparkBlasterSortName[] APPEND_RODATA = "Spark Blaster";
static const u8 sSkyscraper2HeroCitySortName[] APPEND_RODATA = "Skyscraper 2 - Hero City";
static const u8 sSpellAbsorptionSortName[] APPEND_RODATA = "Spell Absorption";
static const u8 sSphinxTeleiaSortName[] APPEND_RODATA = "Sphinx Teleia";
static const u8 sStatueOfTheWickedSortName[] APPEND_RODATA = "Statue of the Wicked";
static const u8 sStaunchDefenderSortName[] APPEND_RODATA = "Staunch Defender";
static const u8 sStrayLambsSortName[] APPEND_RODATA = "Stray Lambs";
static const u8 sStrongholdTheMovingFortressSortName[] APPEND_RODATA = "Stronghold the Moving Fortress";
static const u8 sSummonerMonkSortName[] APPEND_RODATA = "Summoner Monk";
static const u8 sSummonerOfIllusionsSortName[] APPEND_RODATA = "Summoner of Illusions";
static const u8 sSuperPolymerizationSortName[] APPEND_RODATA = "Super Polymerization";
static const u8 sTerraformingSortName[] APPEND_RODATA = "Terraforming";
static const u8 sTheAForcesSortName[] APPEND_RODATA = "The A. Forces";
static const u8 sTheAgentOfJudgmentSaturnSortName[] APPEND_RODATA = "The Agent of Judgment - Saturn";
static const u8 sTheAgentOfWisdomMercurySortName[] APPEND_RODATA = "The Agent of Wisdom - Mercury";
static const u8 sTheClawOfHermosSortName[] APPEND_RODATA = "The Claw of Hermos";
static const u8 sTheCreatorSortName[] APPEND_RODATA = "The Creator";
static const u8 sTheCreatorIncarnateSortName[] APPEND_RODATA = "The Creator Incarnate";
static const u8 sTheEyeOfTimaeusSortName[] APPEND_RODATA = "The Eye of Timaeus";
static const u8 sTheFangOfCritiasSortName[] APPEND_RODATA = "The Fang of Critias";
static const u8 sTheLawOfTheNormalSortName[] APPEND_RODATA = "The Law of the Normal";
static const u8 sTheLegendaryExodiaIncarnateSortName[] APPEND_RODATA = "The Legendary Exodia Incarnate";
static const u8 sTheShallowGraveSortName[] APPEND_RODATA = "The Shallow Grave";
static const u8 sTheinenTheGreatSphinxSortName[] APPEND_RODATA = "Theinen the Great Sphinx";
static const u8 sThestalosTheFirestormMonarchSortName[] APPEND_RODATA = "Thestalos the Firestorm Monarch";
static const u8 sTornadoWallSortName[] APPEND_RODATA = "Tornado Wall";
static const u8 sToonWorldSortName[] APPEND_RODATA = "Toon World";
static const u8 sTornadoBirdSortName[] APPEND_RODATA = "Tornado Bird";
static const u8 sTrapDustshootSortName[] APPEND_RODATA = "Trap Dustshoot";
static const u8 sUltimateConductorTyrannoSortName[] APPEND_RODATA = "Ultimate Conductor Tyranno";
static const u8 sUltimateObedientFiendSortName[] APPEND_RODATA = "Ultimate Obedient Fiend";
static const u8 sVisionHeroAdorationSortName[] APPEND_RODATA = "Vision HERO Adoration";
static const u8 sVisionHeroTrinitySortName[] APPEND_RODATA = "Vision HERO Trinity";
static const u8 sVisionHeroVyonSortName[] APPEND_RODATA = "Vision HERO Vyon";
static const u8 sWataponSortName[] APPEND_RODATA = "Watapon";
static const u8 sWhiteDragonRitualSortName[] APPEND_RODATA = "White Dragon Ritual";
static const u8 sWildNaturesReleaseSortName[] APPEND_RODATA = "Wild Nature's Release";
static const u8 sWoughtweilerSortName[] APPEND_RODATA = "Wroughtweiler";
static const u8 sYellowGadgetSortName[] APPEND_RODATA = "Yellow Gadget";
static const u8 sAlluringMirrorSplitSortName[] APPEND_RODATA = "Alluring Mirror Split";
static const u8 sAmbushFangsSortName[] APPEND_RODATA = "Ambush Fangs";
static const u8 sArcaniteMagicianSortName[] APPEND_RODATA = "Arcanite Magician";
static const u8 sArmoryArmSortName[] APPEND_RODATA = "Armory Arm";
static const u8 sAromaGardenSortName[] APPEND_RODATA = "Aroma Garden";
static const u8 sAromaGardeningSortName[] APPEND_RODATA = "Aroma Gardening";
static const u8 sAromaJarSortName[] APPEND_RODATA = "Aroma Jar";
static const u8 sAromageBergamotSortName[] APPEND_RODATA = "Aromage Bergamot";
static const u8 sAromageCanangaSortName[] APPEND_RODATA = "Aromage Cananga";
static const u8 sAromageJasmineSortName[] APPEND_RODATA = "Aromage Jasmine";
static const u8 sAromageMarjoramSortName[] APPEND_RODATA = "Aromage Marjoram";
static const u8 sAromageRosemarySortName[] APPEND_RODATA = "Aromage Rosemary";
static const u8 sAttackPheromonesSortName[] APPEND_RODATA = "Attack Pheromones";
static const u8 sAzureEyesSilverDragonSortName[] APPEND_RODATA = "Azure-Eyes Silver Dragon";
static const u8 sBlackRoseDragonSortName[] APPEND_RODATA = "Black Rose Dragon";
static const u8 sBlessedWindsSortName[] APPEND_RODATA = "Blessed Winds";
static const u8 sBondBetweenTeacherAndStudentSortName[] APPEND_RODATA = "Bond Between Teacher and Student";
static const u8 sBrionacDragonOfTheIceBarrierSortName[] APPEND_RODATA = "Brionac, Dragon of the Ice Barrier";
static const u8 sChainMaterialSortName[] APPEND_RODATA = "Chain Material";
static const u8 sColossalFighterSortName[] APPEND_RODATA = "Colossal Fighter";
static const u8 sCupOfAceSortName[] APPEND_RODATA = "Cup of Ace";
static const u8 sDamageReptileSortName[] APPEND_RODATA = "Damage = Reptile";
static const u8 sDarkCallingSortName[] APPEND_RODATA = "Dark Calling";
static const u8 sDarkContactSortName[] APPEND_RODATA = "Dark Contact";
static const u8 sDarkFusionSortName[] APPEND_RODATA = "Dark Fusion";
static const u8 sDarkMagicAttackSortName[] APPEND_RODATA = "Dark Magic Attack";
static const u8 sDarkMagicInheritanceSortName[] APPEND_RODATA = "Dark Magic Inheritance";
static const u8 sDarkMagicVeilSortName[] APPEND_RODATA = "Dark Magic Veil";
static const u8 sDarkMagicalCircleSortName[] APPEND_RODATA = "Dark Magical Circle";
static const u8 sDarkMagicianGirlTheMagicianSApprenticeSortName[] APPEND_RODATA = "Dark Magician Girl the Magician's Apprentice";
static const u8 sDarkRenewalSortName[] APPEND_RODATA = "Dark Renewal";
static const u8 sDarkStrikeFighterSortName[] APPEND_RODATA = "Dark Strike Fighter";
static const u8 sDriedWindsSortName[] APPEND_RODATA = "Dried Winds";
static const u8 sDragonRavineSortName[] APPEND_RODATA = "Dragon Ravine";
static const u8 sDragonShrineSortName[] APPEND_RODATA = "Dragon Shrine";
static const u8 sDeepEyesWhiteDragonSortName[] APPEND_RODATA = "Deep-Eyes White Dragon";
static const u8 sDragonSpiritOfWhiteSortName[] APPEND_RODATA = "Dragon Spirit of White";
static const u8 sEbonIllusionMagicianSortName[] APPEND_RODATA = "Ebon Illusion Magician";
static const u8 sElShaddollAnoyatyllisSortName[] APPEND_RODATA = "El Shaddoll Anoyatyllis";
static const u8 sElShaddollConstructSortName[] APPEND_RODATA = "El Shaddoll Construct";
static const u8 sElShaddollFusionSortName[] APPEND_RODATA = "El Shaddoll Fusion";
static const u8 sElShaddollGrystaSortName[] APPEND_RODATA = "El Shaddoll Grysta";
static const u8 sElShaddollShekhinagaSortName[] APPEND_RODATA = "El Shaddoll Shekhinaga";
static const u8 sElShaddollWendigoSortName[] APPEND_RODATA = "El Shaddoll Wendigo";
static const u8 sElShaddollWindaSortName[] APPEND_RODATA = "El Shaddoll Winda";
static const u8 sEternalSoulSortName[] APPEND_RODATA = "Eternal Soul";
static const u8 sEvilDragonAnantaSortName[] APPEND_RODATA = "Evil Dragon Ananta";
static const u8 sEvilHeroDarkGaiaSortName[] APPEND_RODATA = "Evil HERO Dark Gaia";
static const u8 sEvilHeroInfernalGainerSortName[] APPEND_RODATA = "Evil HERO Infernal Gainer";
static const u8 sEvilHeroInfernalProdigySortName[] APPEND_RODATA = "Evil HERO Infernal Prodigy";
static const u8 sEvilHeroInfernalSniperSortName[] APPEND_RODATA = "Evil HERO Infernal Sniper";
static const u8 sEvilHeroInfernoWingSortName[] APPEND_RODATA = "Evil HERO Inferno Wing";
static const u8 sEvilHeroLightningGolemSortName[] APPEND_RODATA = "Evil HERO Lightning Golem";
static const u8 sEvilHeroMaliciousEdgeSortName[] APPEND_RODATA = "Evil HERO Malicious Edge";
static const u8 sEvilHeroMaliciousFiendSortName[] APPEND_RODATA = "Evil HERO Malicious Fiend";
static const u8 sEvilHeroWildCycloneSortName[] APPEND_RODATA = "Evil HERO Wild Cyclone";
static const u8 sGoyoGuardianSortName[] APPEND_RODATA = "Goyo Guardian";
static const u8 sGrinderGolemSortName[] APPEND_RODATA = "Grinder Golem";
static const u8 sHarpieChannelerSortName[] APPEND_RODATA = "Harpie Channeler";
static const u8 sHarpieDancerSortName[] APPEND_RODATA = "Harpie Dancer";
static const u8 sHarpieHarpistSortName[] APPEND_RODATA = "Harpie Harpist";
static const u8 sHarpieQueenSortName[] APPEND_RODATA = "Harpie Queen";
static const u8 sHarpiesHuntingGroundSortName[] APPEND_RODATA = "Harpies' Hunting Ground";
static const u8 sHarpiesPetPhantasmalDragonSortName[] APPEND_RODATA = "Harpie's Pet Phantasmal Dragon";
static const u8 sHeraldOfPerfectionSortName[] APPEND_RODATA = "Herald of Perfection";
static const u8 sHeraldOfUltimatenessSortName[] APPEND_RODATA = "Herald of Ultimateness";
static const u8 sHeroKidSortName[] APPEND_RODATA = "Hero Kid";
static const u8 sHumidWindsSortName[] APPEND_RODATA = "Humid Winds";
static const u8 sHystericPartySortName[] APPEND_RODATA = "Hysteric Party";
static const u8 sHystericSignSortName[] APPEND_RODATA = "Hysteric Sign";
static const u8 sIpiriaSortName[] APPEND_RODATA = "Ipiria";
static const u8 sJunkWarriorSortName[] APPEND_RODATA = "Junk Warrior";
static const u8 sLightSerpentSortName[] APPEND_RODATA = "Lightserpent";
static const u8 sLightningWarriorSortName[] APPEND_RODATA = "Lightning Warrior";
static const u8 sLonefireBlossomSortName[] APPEND_RODATA = "Lonefire Blossom";
static const u8 sMagicianNavigationSortName[] APPEND_RODATA = "Magician Navigation";
static const u8 sMagicianOfDarkIllusionSortName[] APPEND_RODATA = "Magician of Dark Illusion";
static const u8 sMagiciansRobeSortName[] APPEND_RODATA = "Magician's Robe";
static const u8 sMagiciansRodSortName[] APPEND_RODATA = "Magician's Rod";
static const u8 sMoltingEscapeSortName[] APPEND_RODATA = "Molting Escape";
static const u8 sMysticMineSortName[] APPEND_RODATA = "Mystic Mine";
static const u8 sNepheShaddollFusionSortName[] APPEND_RODATA = "Nephe Shaddoll Fusion";
static const u8 sNeutronBlastSortName[] APPEND_RODATA = "Neutron Blast";
static const u8 sOfferingToTheSnakeDeitySortName[] APPEND_RODATA = "Offering to the Snake Deity";
static const u8 sOshaleonSortName[] APPEND_RODATA = "Oshaleon";
static const u8 sPowerToolDragonSortName[] APPEND_RODATA = "Power Tool Dragon";
static const u8 sRedDragonArchfiendSortName[] APPEND_RODATA = "Red Dragon Archfiend";
static const u8 sRedRebootSortName[] APPEND_RODATA = "Red Reboot";
static const u8 sReptilanneRageSortName[] APPEND_RODATA = "Reptilianne Rage";
static const u8 sReptilianneGardnaSortName[] APPEND_RODATA = "Reptilianne Gardna";
static const u8 sReptilianneGorgonSortName[] APPEND_RODATA = "Reptilianne Gorgon";
static const u8 sReptilianneHydraSortName[] APPEND_RODATA = "Reptilianne Hydra";
static const u8 sReptilianneMedusaSortName[] APPEND_RODATA = "Reptilianne Medusa";
static const u8 sReptilianneNagaSortName[] APPEND_RODATA = "Reptilianne Naga";
static const u8 sReptiliannePoisonSortName[] APPEND_RODATA = "Reptilianne Poison";
static const u8 sReptilianneScyllaSortName[] APPEND_RODATA = "Reptilianne Scylla";
static const u8 sReptilianneServantSortName[] APPEND_RODATA = "Reptilianne Servant";
static const u8 sReptilianneSpawnSortName[] APPEND_RODATA = "Reptilianne Spawn";
static const u8 sReptilianneVaskiiSortName[] APPEND_RODATA = "Reptilianne Vaskii";
static const u8 sReptilianneViperSortName[] APPEND_RODATA = "Reptilianne Viper";
static const u8 sReturnOfTheDragonLordsSortName[] APPEND_RODATA = "Return of the Dragon Lords";
static const u8 sShaddollBeastSortName[] APPEND_RODATA = "Shaddoll Beast";
static const u8 sShaddollCoreSortName[] APPEND_RODATA = "Shaddoll Core";
static const u8 sShaddollDragonSortName[] APPEND_RODATA = "Shaddoll Dragon";
static const u8 sShaddollFalcoSortName[] APPEND_RODATA = "Shaddoll Falco";
static const u8 sShaddollFusionSortName[] APPEND_RODATA = "Shaddoll Fusion";
static const u8 sShaddollHedgehogSortName[] APPEND_RODATA = "Shaddoll Hedgehog";
static const u8 sShaddollHoundSortName[] APPEND_RODATA = "Shaddoll Hound";
static const u8 sShaddollSchismSortName[] APPEND_RODATA = "Shaddoll Schism";
static const u8 sShaddollSquamataSortName[] APPEND_RODATA = "Shaddoll Squamata";
static const u8 sSilversCrySortName[] APPEND_RODATA = "Silver's Cry";
static const u8 sSnakeRainSortName[] APPEND_RODATA = "Snake Rain";
static const u8 sSnakeWhistleSortName[] APPEND_RODATA = "Snake Whistle";
static const u8 sStardustDragonSortName[] APPEND_RODATA = "Stardust Dragon";
static const u8 sSupremeKingsCastleSortName[] APPEND_RODATA = "Supreme King's Castle";
static const u8 sThatGrassLooksGreenerSortName[] APPEND_RODATA = "That Grass Looks Greener";
static const u8 sTheDarkMagiciansSortName[] APPEND_RODATA = "The Dark Magicians";
static const u8 sTheMelodyOfAwakeningDragonSortName[] APPEND_RODATA = "The Melody of Awakening Dragon";
static const u8 sTheWhiteStoneOfAncientsSortName[] APPEND_RODATA = "The White Stone of Ancients";
static const u8 sTheWhiteStoneOfLegendSortName[] APPEND_RODATA = "The White Stone of Legend";
static const u8 sTohushaddollGrystaSortName[] APPEND_RODATA = "Tohushaddoll Grysta";
static const u8 sTriangleEcstasySparkSortName[] APPEND_RODATA = "Triangle Ecstasy Spark";
static const u8 sVennominagaTheDeityOfPoisonousSnakesSortName[] APPEND_RODATA = "Vennominaga the Deity of Poisonous Snakes";
static const u8 sVennominonTheKingOfPoisonousSnakesSortName[] APPEND_RODATA = "Vennominon the King of Poisonous Snakes";
static const u8 sVenomBoaSortName[] APPEND_RODATA = "Venom Boa";
static const u8 sVenomBurnSortName[] APPEND_RODATA = "Venom Burn";
static const u8 sVenomCobraSortName[] APPEND_RODATA = "Venom Cobra";
static const u8 sVenomSerpentSortName[] APPEND_RODATA = "Venom Serpent";
static const u8 sVenomShotSortName[] APPEND_RODATA = "Venom Shot";
static const u8 sVenomSnakeSortName[] APPEND_RODATA = "Venom Snake";
static const u8 sVenomSwampSortName[] APPEND_RODATA = "Venom Swamp";
static const u8 sVipersRebirthSortName[] APPEND_RODATA = "Viper's Rebirth";
static const u8 sYamorimoriSortName[] APPEND_RODATA = "Yamorimori";
static const u8 sYowieSortName[] APPEND_RODATA = "Yowie";
static const u8 sAceOfSwordSortName[] APPEND_RODATA = "Ace of Sword";
static const u8 sAceOfWandSortName[] APPEND_RODATA = "Ace of Wand";
static const u8 sArcanaCallSortName[] APPEND_RODATA = "Arcana Call";
static const u8 sArcanaForce0TheFoolSortName[] APPEND_RODATA = "Arcana Force 0 - The Fool";
static const u8 sArcanaForceExTheDarkRulerSortName[] APPEND_RODATA = "Arcana Force EX - The Dark Ruler";
static const u8 sArcanaForceExTheLightRulerSortName[] APPEND_RODATA = "Arcana Force EX - The Light Ruler";
static const u8 sArcanaForceITheMagicianSortName[] APPEND_RODATA = "Arcana Force I - The Magician";
static const u8 sArcanaForceIiiTheEmpressSortName[] APPEND_RODATA = "Arcana Force III - The Empress";
static const u8 sArcanaForceIvTheEmperorSortName[] APPEND_RODATA = "Arcana Force IV - The Emperor";
static const u8 sArcanaForceViTheLoversSortName[] APPEND_RODATA = "Arcana Force VI - The Lovers";
static const u8 sArcanaForceViiTheChariotSortName[] APPEND_RODATA = "Arcana Force VII - The Chariot";
static const u8 sArcanaForceXivTemperanceSortName[] APPEND_RODATA = "Arcana Force XIV - Temperance";
static const u8 sArcanaForceXviiiTheMoonSortName[] APPEND_RODATA = "Arcana Force XVIII - The Moon";
static const u8 sArcanaForceXxiTheWorldSortName[] APPEND_RODATA = "Arcana Force XXI - The World";
static const u8 sAurkusLightswornDruidSortName[] APPEND_RODATA = "Aurkus, Lightsworn Druid";
static const u8 sCelestiaLightswornAngelSortName[] APPEND_RODATA = "Celestia, Lightsworn Angel";
static const u8 sChargeOfTheLightBrigadeSortName[] APPEND_RODATA = "Charge of the Light Brigade";
static const u8 sChrysalisChickySortName[] APPEND_RODATA = "Chrysalis Chicky";
static const u8 sChrysalisDolphinSortName[] APPEND_RODATA = "Chrysalis Dolphin";
static const u8 sChrysalisMoleSortName[] APPEND_RODATA = "Chrysalis Mole";
static const u8 sChrysalisPantailSortName[] APPEND_RODATA = "Chrysalis Pantail";
static const u8 sChrysalisPinnySortName[] APPEND_RODATA = "Chrysalis Pinny";
static const u8 sCocoonPartySortName[] APPEND_RODATA = "Cocoon Party";
static const u8 sCocoonRebirthSortName[] APPEND_RODATA = "Cocoon Rebirth";
static const u8 sColosseumCageOfTheGladiatorBeastsSortName[] APPEND_RODATA = "Colosseum - Cage of the Gladiator Beasts";
static const u8 sContactSortName[] APPEND_RODATA = "Contact";
static const u8 sConvertContactSortName[] APPEND_RODATA = "Convert Contact";
static const u8 sCrossKeeperSortName[] APPEND_RODATA = "Cross Keeper";
static const u8 sEhrenLightswornMonkSortName[] APPEND_RODATA = "Ehren, Lightsworn Monk";
static const u8 sElementalHeroAirNeosSortName[] APPEND_RODATA = "Elemental HERO Air Neos";
static const u8 sElementalHeroAquaNeosSortName[] APPEND_RODATA = "Elemental HERO Aqua Neos";
static const u8 sElementalHeroChaosNeosSortName[] APPEND_RODATA = "Elemental HERO Chaos Neos";
static const u8 sElementalHeroDarkNeosSortName[] APPEND_RODATA = "Elemental HERO Dark Neos";
static const u8 sElementalHeroFlareNeosSortName[] APPEND_RODATA = "Elemental HERO Flare Neos";
static const u8 sElementalHeroGlowNeosSortName[] APPEND_RODATA = "Elemental HERO Glow Neos";
static const u8 sElementalHeroGrandNeosSortName[] APPEND_RODATA = "Elemental HERO Grand Neos";
static const u8 sElementalHeroMagmaNeosSortName[] APPEND_RODATA = "Elemental HERO Magma Neos";
static const u8 sElementalHeroNebulaNeosSortName[] APPEND_RODATA = "Elemental HERO Nebula Neos";
static const u8 sElementalHeroStormNeosSortName[] APPEND_RODATA = "Elemental HERO Storm Neos";
static const u8 sFelisLightswornArcherSortName[] APPEND_RODATA = "Felis, Lightsworn Archer";
static const u8 sGaronithLightswornDragonSortName[] APPEND_RODATA = "Gragonith, Lightsworn Dragon";
static const u8 sGarothLightswornWarriorSortName[] APPEND_RODATA = "Garoth, Lightsworn Warrior";
static const u8 sGladiatorBeastAlexanderSortName[] APPEND_RODATA = "Gladiator Beast Alexander";
static const u8 sGladiatorBeastAndabataSortName[] APPEND_RODATA = "Gladiator Beast Andabata";
static const u8 sGladiatorBeastAndalSortName[] APPEND_RODATA = "Gladiator Beast Andal";
static const u8 sGladiatorBeastAttorixSortName[] APPEND_RODATA = "Gladiator Beast Attorix";
static const u8 sGladiatorBeastAugustusSortName[] APPEND_RODATA = "Gladiator Beast Augustus";
static const u8 sGladiatorBeastBattleHalberdSortName[] APPEND_RODATA = "Gladiator Beast's Battle Halberd";
static const u8 sGladiatorBeastBestiariSortName[] APPEND_RODATA = "Gladiator Beast Bestiari";
static const u8 sGladiatorBeastDariusSortName[] APPEND_RODATA = "Gladiator Beast Darius";
static const u8 sGladiatorBeastDimacariSortName[] APPEND_RODATA = "Gladiator Beast Dimacari";
static const u8 sGladiatorBeastEquesteSortName[] APPEND_RODATA = "Gladiator Beast Equeste";
static const u8 sGladiatorBeastEssedariiSortName[] APPEND_RODATA = "Gladiator Beast Essedarii";
static const u8 sGladiatorBeastGaiodiazSortName[] APPEND_RODATA = "Gladiator Beast Gaiodiaz";
static const u8 sGladiatorBeastGyzarusSortName[] APPEND_RODATA = "Gladiator Beast Gyzarus";
static const u8 sGladiatorBeastHeraklinosSortName[] APPEND_RODATA = "Gladiator Beast Heraklinos";
static const u8 sGladiatorBeastHoplomusSortName[] APPEND_RODATA = "Gladiator Beast Hoplomus";
static const u8 sGladiatorBeastLaquariSortName[] APPEND_RODATA = "Gladiator Beast Laquari";
static const u8 sGladiatorBeastMurmilloSortName[] APPEND_RODATA = "Gladiator Beast Murmillo";
static const u8 sGladiatorBeastNerokiusSortName[] APPEND_RODATA = "Gladiator Beast Nerokius";
static const u8 sGladiatorBeastNoxiousSortName[] APPEND_RODATA = "Gladiator Beast Noxious";
static const u8 sGladiatorBeastOctaviusSortName[] APPEND_RODATA = "Gladiator Beast Octavius";
static const u8 sGladiatorBeastRetiariSortName[] APPEND_RODATA = "Gladiator Beast Retiari";
static const u8 sGladiatorBeastSagittariiSortName[] APPEND_RODATA = "Gladiator Beast Sagittarii";
static const u8 sGladiatorBeastSamniteSortName[] APPEND_RODATA = "Gladiator Beast Samnite";
static const u8 sGladiatorBeastSecutorSortName[] APPEND_RODATA = "Gladiator Beast Secutor";
static const u8 sGladiatorBeastSpartacusSortName[] APPEND_RODATA = "Gladiator Beast Spartacus";
static const u8 sGladiatorBeastToraxSortName[] APPEND_RODATA = "Gladiator Beast Torax";
static const u8 sGladiatorBeastTygeriusSortName[] APPEND_RODATA = "Gladiator Beast Tygerius";
static const u8 sGladiatorBeastWarChariotSortName[] APPEND_RODATA = "Gladiator Beast War Chariot";
static const u8 sGladiatorBeastsBattleArchfiendShieldSortName[] APPEND_RODATA = "Gladiator Beast's Battle Archfiend Shield";
static const u8 sGladiatorBeastsBattleGladiusSortName[] APPEND_RODATA = "Gladiator Beast's Battle Gladius";
static const u8 sGladiatorBeastsBattleManicaSortName[] APPEND_RODATA = "Gladiator Beast's Battle Manica";
static const u8 sGloriousIllusionSortName[] APPEND_RODATA = "Glorious Illusion";
static const u8 sInstantNeoSpaceSortName[] APPEND_RODATA = "Instant Neo Space";
static const u8 sJainLightswornPaladinSortName[] APPEND_RODATA = "Jain, Lightsworn Paladin";
static const u8 sJenisLightswornMenderSortName[] APPEND_RODATA = "Jenis, Lightsworn Mender";
static const u8 sKnightOfPentaclesSortName[] APPEND_RODATA = "Knight of Pentacles";
static const u8 sLightBarrierSortName[] APPEND_RODATA = "Light Barrier";
static const u8 sLightForceSortName[] APPEND_RODATA = "Light Force";
static const u8 sLightOfDestructionSortName[] APPEND_RODATA = "Light of Destruction";
static const u8 sLightSpiralSortName[] APPEND_RODATA = "Light Spiral";
static const u8 sLightswornBarrierSortName[] APPEND_RODATA = "Lightsworn Barrier";
static const u8 sLightswornSabreSortName[] APPEND_RODATA = "Lightsworn Sabre";
static const u8 sLightswornSanctuarySortName[] APPEND_RODATA = "Lightsworn Sanctuary";
static const u8 sLuminaLightswornSummonerSortName[] APPEND_RODATA = "Lumina, Lightsworn Summoner";
static const u8 sLylaLightswornSorceressSortName[] APPEND_RODATA = "Lyla, Lightsworn Sorceress";
static const u8 sMichaelTheArchLightswornSortName[] APPEND_RODATA = "Michael, the Arch-Lightsworn";
static const u8 sMinervaLightswornMaidenSortName[] APPEND_RODATA = "Minerva, Lightsworn Maiden";
static const u8 sMinervaTheExhaltedLightswornSortName[] APPEND_RODATA = "Minerva, the Exalted Lightsworn";
static const u8 sMiracleContactSortName[] APPEND_RODATA = "Miracle Contact";
static const u8 sMoonTokenSortName[] APPEND_RODATA = "Moon Token";
static const u8 sNeoSpaceSortName[] APPEND_RODATA = "Neo Space";
static const u8 sNeoSpaceConnectorSortName[] APPEND_RODATA = "Neo Space Connector";
static const u8 sNeoSpacianAirHummingbirdSortName[] APPEND_RODATA = "Neo-Spacian Air Hummingbird";
static const u8 sNeoSpacianAquaDolphinSortName[] APPEND_RODATA = "Neo-Spacian Aqua Dolphin";
static const u8 sNeoSpacianDarkPantherSortName[] APPEND_RODATA = "Neo-Spacian Dark Panther";
static const u8 sNeoSpacianFlareScarabSortName[] APPEND_RODATA = "Neo-Spacian Flare Scarab";
static const u8 sNeoSpacianGlowMossSortName[] APPEND_RODATA = "Neo-Spacian Glow Moss";
static const u8 sNeoSpacianGrandMoleSortName[] APPEND_RODATA = "Neo-Spacian Grand Mole";
static const u8 sNexSortName[] APPEND_RODATA = "NEX";
static const u8 sNextSortName[] APPEND_RODATA = "NEXT";
static const u8 sPentacleOfAceSortName[] APPEND_RODATA = "Pentacle of Ace";
static const u8 sRaidenHandOfTheLightswornSortName[] APPEND_RODATA = "Raiden, Hand of the Lightsworn";
static const u8 sRealmOfLightSortName[] APPEND_RODATA = "Realm of Light";
static const u8 sRescueCatSortName[] APPEND_RODATA = "Rescue Cat";
static const u8 sRescueRabbitSortName[] APPEND_RODATA = "Rescue Rabbit";
static const u8 sReversalOfFateSortName[] APPEND_RODATA = "Reversal of Fate";
static const u8 sRinyanLightswornRogueSortName[] APPEND_RODATA = "Rinyan, Lightsworn Rogue";
static const u8 sRykoLightswornHunterSortName[] APPEND_RODATA = "Ryko, Lightsworn Hunter";
static const u8 sShireLightswornSpiritSortName[] APPEND_RODATA = "Shire, Lightsworn Spirit";
static const u8 sSolarRechargeSortName[] APPEND_RODATA = "Solar Recharge";
static const u8 sSuitOfSwordXSortName[] APPEND_RODATA = "Suit of Sword X";
static const u8 sThumbsDownSortName[] APPEND_RODATA = "Thumbs Down";
static const u8 sTourOfDoomSortName[] APPEND_RODATA = "Tour of Doom";
static const u8 sTrojanGladiatorBeastSortName[] APPEND_RODATA = "Trojan Gladiator Beast";
static const u8 sTwlightTwinDragonsSortName[] APPEND_RODATA = "Twilight Twin Dragons";
static const u8 sVanquishingLightSortName[] APPEND_RODATA = "Vanquishing Light";
static const u8 sWulfLightswornBeastSortName[] APPEND_RODATA = "Wulf, Lightsworn Beast";
static const u8 sAllOutAttacksSortName[] APPEND_RODATA = "All-Out Attacks";
static const u8 sAncientFairyDragonSortName[] APPEND_RODATA = "Ancient Fairy Dragon";
static const u8 sAncientGearSortName[] APPEND_RODATA = "Ancient Gear";
static const u8 sAncientGearBeastSortName[] APPEND_RODATA = "Ancient Gear Beast";
static const u8 sAncientGearCannonSortName[] APPEND_RODATA = "Ancient Gear Cannon";
static const u8 sAncientGearCastleSortName[] APPEND_RODATA = "Ancient Gear Castle";
static const u8 sAncientGearDrillSortName[] APPEND_RODATA = "Ancient Gear Drill";
static const u8 sAncientGearEngineerSortName[] APPEND_RODATA = "Ancient Gear Engineer";
static const u8 sAncientGearExplosiveSortName[] APPEND_RODATA = "Ancient Gear Explosive";
static const u8 sAncientGearFactorySortName[] APPEND_RODATA = "Ancient Gear Factory";
static const u8 sAncientGearFistSortName[] APPEND_RODATA = "Ancient Gear Fist";
static const u8 sAncientGearFrameSortName[] APPEND_RODATA = "Ancient Gear Frame";
static const u8 sAncientGearFusionSortName[] APPEND_RODATA = "Ancient Gear Fusion";
static const u8 sAncientGearGadjiltronChimeraSortName[] APPEND_RODATA = "Ancient Gear Gadjiltron Chimera";
static const u8 sAncientGearGadjiltronDragonSortName[] APPEND_RODATA = "Ancient Gear Gadjiltron Dragon";
static const u8 sAncientGearGolemSortName[] APPEND_RODATA = "Ancient Gear Golem";
static const u8 sAncientGearGolemUltimatePoundSortName[] APPEND_RODATA = "Ancient Gear Golem - Ultimate Pound";
static const u8 sAncientGearKnightSortName[] APPEND_RODATA = "Ancient Gear Knight";
static const u8 sAncientGearSoldierSortName[] APPEND_RODATA = "Ancient Gear Soldier";
static const u8 sAncientGearStatueSortName[] APPEND_RODATA = "Ancient Gear Statue";
static const u8 sAncientGearTankSortName[] APPEND_RODATA = "Ancient Gear Tank";
static const u8 sAncientGearWorkshopSortName[] APPEND_RODATA = "Ancient Gear Workshop";
static const u8 sAncientLeafSortName[] APPEND_RODATA = "Ancient Leaf";
static const u8 sAncientSacredWyvernSortName[] APPEND_RODATA = "Ancient Sacred Wyvern";
static const u8 sArcanaKnightJokerSortName[] APPEND_RODATA = "Arcana Knight Joker";
static const u8 sArcaneBarrierSortName[] APPEND_RODATA = "Arcane Barrier";
static const u8 sArmityleTheChaosPhantasmSortName[] APPEND_RODATA = "Armityle the Chaos Phantasm";
static const u8 sBabycerasaurusSortName[] APPEND_RODATA = "Babycerasaurus";
static const u8 sBarrierStatueOfTheStormwindsSortName[] APPEND_RODATA = "Barrier Statue of the Stormwinds";
static const u8 sBattleManiaSortName[] APPEND_RODATA = "Battle Mania";
static const u8 sBigEvolutionPillSortName[] APPEND_RODATA = "Big Evolution Pill";
static const u8 sBlackWingedDragonSortName[] APPEND_RODATA = "Black-Winged Dragon";
static const u8 sBeastMachineKingBarbarosUrSortName[] APPEND_RODATA = "Beast Machine King Barbaros Ür";
static const u8 sChainStrikeSortName[] APPEND_RODATA = "Chain Strike";
static const u8 sChainSummoningSortName[] APPEND_RODATA = "Chain Summoning";
static const u8 sChaosAncientGearGiantSortName[] APPEND_RODATA = "Chaos Ancient Gear Giant";
static const u8 sCoralDragonSortName[] APPEND_RODATA = "Coral Dragon";
static const u8 sCrimsonBladerSortName[] APPEND_RODATA = "Crimson Blader";
static const u8 sCrossDimensonalDuelSortName[] APPEND_RODATA = "Cross-Dimensional Duel";
static const u8 sCyberDragonInfinitySortName[] APPEND_RODATA = "Cyber Dragon Infinity";
static const u8 sDarkHorusSortName[] APPEND_RODATA = "Dark Horus";
static const u8 sDarkblazeDragonSortName[] APPEND_RODATA = "Darkblaze Dragon";
static const u8 sBootUpSoldierDreadDynamoSortName[] APPEND_RODATA = "Boot-Up Soldier - Dread Dynamo";
static const u8 sCastelTheSkyBlasterMusketeerSortName[] APPEND_RODATA = "Castel, the Skyblaster Musketeer";
static const u8 sDamageEqualsReptileSortName[] APPEND_RODATA = "Damage = Reptile";
static const u8 sDarkMagicianCircleSortName[] APPEND_RODATA = "Dark Magical Circle";
static const u8 sDeSynchroSortName[] APPEND_RODATA = "De-Synchro";
static const u8 sDemiseKingOfArmageddonSortName[] APPEND_RODATA = "Demise, King of Armageddon";
static const u8 sDoubleToolCAndDSortName[] APPEND_RODATA = "Double Tool C&D";
static const u8 sEndOfTheWorldSortName[] APPEND_RODATA = "End of the World";
static const u8 sEvolzarDolkkaSortName[] APPEND_RODATA = "Evolzar Dolkka";
static const u8 sExchangeOfTheSpiritSortName[] APPEND_RODATA = "Exchange of the Spirit";
static const u8 sFactoryOfOneHundredMachinesSortName[] APPEND_RODATA = "Factory of 100 Machines";
static const u8 sFieldBarrierSortName[] APPEND_RODATA = "Field Barrier";
static const u8 sFlameRulerSortName[] APPEND_RODATA = "Flame Ruler";
static const u8 sFormulaSynchronSortName[] APPEND_RODATA = "Formula Synchron";
static const u8 sFossilExcavationSortName[] APPEND_RODATA = "Fossil Excavation";
static const u8 sGadgetBoxSortName[] APPEND_RODATA = "Gadget Box";
static const u8 sGeartownSortName[] APPEND_RODATA = "Geartown";
static const u8 sGladiatorProvingGroundSortName[] APPEND_RODATA = "Gladiator Proving Ground";
static const u8 sGrandConvergenceSortName[] APPEND_RODATA = "Grand Convergence";
static const u8 sGreatPoseidonBeetleSortName[] APPEND_RODATA = "Great Poseidon Beetle";
static const u8 sGreenBaboonDefenderOfTheForestSortName[] APPEND_RODATA = "Green Baboon, Defender of the Forest";
static const u8 sGungnirDragonOfTheIceBarrierSortName[] APPEND_RODATA = "Gungnir, Dragon of the Ice Barrier";
static const u8 sHeraldOfTheArcLightSortName[] APPEND_RODATA = "Herald of the Arc Light";
static const u8 sHeraldOfUlimatenessSortName[] APPEND_RODATA = "Herald of Ultimateness";
static const u8 sHonestSortName[] APPEND_RODATA = "Honest";
static const u8 sDragonsMirrorSortName[] APPEND_RODATA = "Dragon's Mirror";
static const u8 sHuntingInstinctSortName[] APPEND_RODATA = "Hunting Instinct";
static const u8 sIcarusAttackSortName[] APPEND_RODATA = "Icarus Attack";
static const u8 sJunkSynchronSortName[] APPEND_RODATA = "Junk Synchron";
static const u8 sLevelTuningSortName[] APPEND_RODATA = "Level Tuning";
static const u8 sLeviairTheSeaDragonSortName[] APPEND_RODATA = "Leviair the Sea Dragon";
static const u8 sLifeStreamDragonSortName[] APPEND_RODATA = "Life Stream Dragon";
static const u8 sMacroCosmosSortName[] APPEND_RODATA = "Macro Cosmos";
static const u8 sMagicalArmShieldSortName[] APPEND_RODATA = "Magical Arm Shield";
static const u8 sMagicalMarionetteSortName[] APPEND_RODATA = "Magical Marionette";
static const u8 sMagiciansCircleSortName[] APPEND_RODATA = "Magician's Circle";
static const u8 sMagnaDragoSortName[] APPEND_RODATA = "Magna Drago";
static const u8 sMirageDragonSortName[] APPEND_RODATA = "Mirage Dragon";
static const u8 sMontageDragonSortName[] APPEND_RODATA = "Montage Dragon";
static const u8 sMorphtronicAcceleratorSortName[] APPEND_RODATA = "Morphtronic Accelerator";
static const u8 sMorphtronicBindSortName[] APPEND_RODATA = "Morphtronic Bind";
static const u8 sMorphtronicBoardenSortName[] APPEND_RODATA = "Morphtronic Boarden";
static const u8 sMorphtronicBoomboxenSortName[] APPEND_RODATA = "Morphtronic Boomboxen";
static const u8 sMorphtronicCameranSortName[] APPEND_RODATA = "Morphtronic Cameran";
static const u8 sMorphtronicCelfonSortName[] APPEND_RODATA = "Morphtronic Celfon";
static const u8 sMorphtronicClockenSortName[] APPEND_RODATA = "Morphtronic Clocken";
static const u8 sMorphtronicConverterSortName[] APPEND_RODATA = "Morphtronic Converter";
static const u8 sMorphtronicCordSortName[] APPEND_RODATA = "Morphtronic Cord";
static const u8 sMorphtronicDatatronSortName[] APPEND_RODATA = "Morphtronic Datatron";
static const u8 sMorphtronicEarfonSortName[] APPEND_RODATA = "Morphtronic Earfon";
static const u8 sMorphtronicEngineSortName[] APPEND_RODATA = "Morphtronic Engine";
static const u8 sMorphtronicForcefieldSortName[] APPEND_RODATA = "Morphtronic Forcefield";
static const u8 sMorphtronicImpactReturnSortName[] APPEND_RODATA = "Morphtronic Impact Return";
static const u8 sMorphtronicLantronSortName[] APPEND_RODATA = "Morphtronic Lantron";
static const u8 sMorphtronicMagnenSortName[] APPEND_RODATA = "Morphtronic Magnen";
static const u8 sMorphtronicMagnenBarSortName[] APPEND_RODATA = "Morphtronic Magnen Bar";
static const u8 sMorphtronicMapSortName[] APPEND_RODATA = "Morphtronic Map";
static const u8 sMorphtronicMonitronSortName[] APPEND_RODATA = "Morphtronic Monitron";
static const u8 sMorphtronicRadionSortName[] APPEND_RODATA = "Morphtronic Radion";
static const u8 sMorphtronicRemotenSortName[] APPEND_RODATA = "Morphtronic Remoten";
static const u8 sMorphtronicRepairUnitSortName[] APPEND_RODATA = "Morphtronic Repair Unit";
static const u8 sMorphtronicRustyEngineSortName[] APPEND_RODATA = "Morphtronic Rusty Engine";
static const u8 sMorphtronicScannenSortName[] APPEND_RODATA = "Morphtronic Scannen";
static const u8 sMorphtronicScopenSortName[] APPEND_RODATA = "Morphtronic Scopen";
static const u8 sMorphtronicSlingenSortName[] APPEND_RODATA = "Morphtronic Slingen";
static const u8 sMorphtronicMixupSortName[] APPEND_RODATA = "Morphtronic Mix-up";
static const u8 sMorphtronicSmartfonSortName[] APPEND_RODATA = "Morphtronic Smartfon";
static const u8 sMorphtronicStaplenSortName[] APPEND_RODATA = "Morphtronic Staplen";
static const u8 sMorphtronicTelefonSortName[] APPEND_RODATA = "Morphtronic Telefon";
static const u8 sMorphtronicVacuumenSortName[] APPEND_RODATA = "Morphtronic Vacuumen";
static const u8 sMorphtronicVideonSortName[] APPEND_RODATA = "Morphtronic Videon";
static const u8 sNaturiaBeastSortName[] APPEND_RODATA = "Naturia Beast";
static const u8 sNitroWarriorSortName[] APPEND_RODATA = "Nitro Warrior";
static const u8 sPowerFilterSortName[] APPEND_RODATA = "Power Filter";
static const u8 sPseudoSpaceSortName[] APPEND_RODATA = "Pseudo Space";
static const u8 sRainbowDarkDragonSortName[] APPEND_RODATA = "Rainbow Dark Dragon";
static const u8 sRoadWarriorSortName[] APPEND_RODATA = "Road Warrior";
static const u8 sScrapIronScarecrowSortName[] APPEND_RODATA = "Scrap-Iron Scarecrow";
static const u8 sSilentMagicianLv4SortName[] APPEND_RODATA = "Silent Magician LV4";
static const u8 sSilentMagicianLv8SortName[] APPEND_RODATA = "Silent Magician LV8";
static const u8 sSpellChronicleSortName[] APPEND_RODATA = "Spell Chronicle";
static const u8 sSpellGearSortName[] APPEND_RODATA = "Spell Gear";
static const u8 sOverflowingTreasureSortName[] APPEND_RODATA = "Overflowing Treasure";
static const u8 sSpellStrikerSortName[] APPEND_RODATA = "Spell Striker";
static const u8 sTGHyperLibrarianSortName[] APPEND_RODATA = "T.G. Hyper Librarian";
static const u8 sTatsunokoSortName[] APPEND_RODATA = "Tatsunoko";
static const u8 sTrishulaDragonOfTheIceBarrierSortName[] APPEND_RODATA = "Trishula, Dragon of the Ice Barrier";
static const u8 sTuningwareSortName[] APPEND_RODATA = "Tuningware";
static const u8 sTurboBoosterSortName[] APPEND_RODATA = "Turbo Booster";
static const u8 sTurboCannonSortName[] APPEND_RODATA = "Turbo Cannon";
static const u8 sTurboRocketSortName[] APPEND_RODATA = "Turbo Rocket";
static const u8 sTurboSynchronSortName[] APPEND_RODATA = "Turbo Synchron";
static const u8 sTyrannoInfinitySortName[] APPEND_RODATA = "Tyranno Infinity";
static const u8 sUltimateAncientGearGolemSortName[] APPEND_RODATA = "Ultimate Ancient Gear Golem";
static const u8 sUltimateTyrannoSortName[] APPEND_RODATA = "Ultimate Tyranno";
static const u8 sUnstableEvolutionSortName[] APPEND_RODATA = "Unstable Evolution";
static const u8 sUrgentTuningSortName[] APPEND_RODATA = "Urgent Tuning";
static const u8 sWarriorOfAtlantisSortName[] APPEND_RODATA = "Warrior of Atlantis";
static const u8 sWaterhazardSortName[] APPEND_RODATA = "Water Hazard";
static const u8 sWeaponChangeSortName[] APPEND_RODATA = "Weapon Change";
static const u8 sWetlandsSortName[] APPEND_RODATA = "Wetlands";
static const u8 sXSaberAirbellumSortName[] APPEND_RODATA = "X-Saber Airbellum";
static const u8 sACatOfIllOmenSortName[] APPEND_RODATA = "A Cat of Ill Omen";
static const u8 sAmazonessBabyTigerSortName[] APPEND_RODATA = "Amazoness Baby Tiger";
static const u8 sAmazonessPetLigerSortName[] APPEND_RODATA = "Amazoness Pet Liger";
static const u8 sAmazonessSageSortName[] APPEND_RODATA = "Amazoness Sage";
static const u8 sAmazonessScoutsSortName[] APPEND_RODATA = "Amazoness Scouts";
static const u8 sAmazonessFightingSpiritSortName[] APPEND_RODATA = "Amazoness Fighting Spirit";
static const u8 sAmazonessSpellcasterSortName[] APPEND_RODATA = "Amazoness Spellcaster";
static const u8 sAnteSortName[] APPEND_RODATA = "Ante";
static const u8 sAquaJetSortName[] APPEND_RODATA = "Aqua Jet";
static const u8 sAmazonessTraineeSortName[] APPEND_RODATA = "Amazoness Trainee";
static const u8 sAnOwlOfLuckSortName[] APPEND_RODATA = "An Owl of Luck";
static const u8 sAtlanteanAttackSquadSortName[] APPEND_RODATA = "Atlantean Attack Squad";
static const u8 sAtlanteanDragoonsSortName[] APPEND_RODATA = "Atlantean Dragoons";
static const u8 sAtlanteanHeavyInfantrySortName[] APPEND_RODATA = "Atlantean Heavy Infantry";
static const u8 sAtlanteanMarksmanSortName[] APPEND_RODATA = "Atlantean Marksman";
static const u8 sBeastKingBarbarosSortName[] APPEND_RODATA = "Beast King Barbaros";
static const u8 sChainsawInsectSortName[] APPEND_RODATA = "Chainsaw Insect";
static const u8 sCharmOfShabtiSortName[] APPEND_RODATA = "Charm of Shabti";
static const u8 sBazooTheSoulEaterSortName[] APPEND_RODATA = "Bazoo the Soul-Eater";
static const u8 sAshBlossomAndJoyousSpringSortName[] APPEND_RODATA = "Ash Blossom & Joyous Spring";
static const u8 sDoubleCycloneSortName[] APPEND_RODATA = "Double Cyclone";
static const u8 sForbiddenChaliceSortName[] APPEND_RODATA = "Forbidden Chalice";
static const u8 sForbiddenDressSortName[] APPEND_RODATA = "Forbidden Dress";
static const u8 sForbiddenLanceSortName[] APPEND_RODATA = "Forbidden Lance";
static const u8 sDramaticRescueSortName[] APPEND_RODATA = "Dramatic Rescue";
static const u8 sForgottenTempleOfTheDeepSortName[] APPEND_RODATA = "Forgotten Temple of the Deep";
static const u8 sClearViceDragonSortName[] APPEND_RODATA = "Clear Vice Dragon";
static const u8 sCyberneticMagicianSortName[] APPEND_RODATA = "Cybernetic Magician";
static const u8 sDarklordDesireSortName[] APPEND_RODATA = "Darklord Desire";
static const u8 sDeepSeaDivaSortName[] APPEND_RODATA = "Deep Sea Diva";
static const u8 sDivinerOfTheHeraldSortName[] APPEND_RODATA = "Diviner of the Herald";
static const u8 sElderEntityNordenSortName[] APPEND_RODATA = "Elder Entity Norden";
static const u8 sEnragedBattleOxSortName[] APPEND_RODATA = "Enraged Battle Ox";
static const u8 sFogKingSortName[] APPEND_RODATA = "Fog King";
static const u8 sGagagigoTheRisenSortName[] APPEND_RODATA = "Gagagigo the Risen";
static const u8 sGoldenHomunculusSortName[] APPEND_RODATA = "Golden Homunculus";
static const u8 sFusilierDragonTheDualModeBeastSortName[] APPEND_RODATA = "Fusilier Dragon, the Dual-Mode Beast";
static const u8 sGamecialTheSeaTurtleKaijuSortName[] APPEND_RODATA = "Gameciel, the Sea Turtle Kaiju";
static const u8 sGravekeepersCannonholderSortName[] APPEND_RODATA = "Gravekeeper's Cannonholder";
static const u8 sGravekeepersChiefSortName[] APPEND_RODATA = "Gravekeeper's Chief";
static const u8 sGravekeepersCommandantSortName[] APPEND_RODATA = "Gravekeeper's Commandant";
static const u8 sGravekeepersCurseSortName[] APPEND_RODATA = "Gravekeeper's Curse";
static const u8 sGravekeepersDescendantSortName[] APPEND_RODATA = "Gravekeeper's Descendant";
static const u8 sGravekeepersGuardSortName[] APPEND_RODATA = "Gravekeeper's Guard";
static const u8 sGravekeepersInscriptionSortName[] APPEND_RODATA = "Gravekeeper's Inscription";
static const u8 sGravekeepersPriestessSortName[] APPEND_RODATA = "Gravekeeper's Priestess";
static const u8 sGravekeepersRecruiterSortName[] APPEND_RODATA = "Gravekeeper's Recruiter";
static const u8 sGravekeepersShamanSortName[] APPEND_RODATA = "Gravekeeper's Shaman";
static const u8 sGravekeepersSpearSoldierSortName[] APPEND_RODATA = "Gravekeeper's Spear Soldier";
static const u8 sGravekeepersSpySortName[] APPEND_RODATA = "Gravekeeper's Spy";
static const u8 sGravekeepersSteleSortName[] APPEND_RODATA = "Gravekeeper's Stele";
static const u8 sGravekeepersTrapSortName[] APPEND_RODATA = "Gravekeeper's Trap";
static const u8 sGravekeepersVassalSortName[] APPEND_RODATA = "Gravekeeper's Vassal";
static const u8 sHalfCounterSortName[] APPEND_RODATA = "Half Counter";
static const u8 sInfectedMailSortName[] APPEND_RODATA = "Infected Mail";
static const u8 sInfernoFireBlastSortName[] APPEND_RODATA = "Inferno Fire Blast";
static const u8 sInfernoTempestSortName[] APPEND_RODATA = "Inferno Tempest";
static const u8 sLemuriaTheForgottenCitySortName[] APPEND_RODATA = "Lemuria, the Forgotten City";
static const u8 sHeliosDuoMegistusSortName[] APPEND_RODATA = "Helios Duo Megistus";
static const u8 sHeliosThePrimordialSunSortName[] APPEND_RODATA = "Helios - The Primordial Sun";
static const u8 sHeliosTriceMegistusSortName[] APPEND_RODATA = "Helios Trice Megistus";
static const u8 sLadyOfDSortName[] APPEND_RODATA = "Lady of D.";
static const u8 sLevelEaterSortName[] APPEND_RODATA = "Level Eater";
static const u8 sLightrayDaedalusSortName[] APPEND_RODATA = "Lightray Daedalus";
static const u8 sLightrayGearfriedSortName[] APPEND_RODATA = "Lightray Gearfried";
static const u8 sGravekeepersVisionarySortName[] APPEND_RODATA = "Gravekeeper's Visionary";
static const u8 sGravekeepersWatcherSortName[] APPEND_RODATA = "Gravekeeper's Watcher";
static const u8 sMasterHyperionSortName[] APPEND_RODATA = "Master Hyperion";
static const u8 sMezukiSortName[] APPEND_RODATA = "Mezuki";
static const u8 sNecrofaceSortName[] APPEND_RODATA = "Necroface";
static const u8 sMorayOfGreedSortName[] APPEND_RODATA = "Moray of Greed";
static const u8 sOilSortName[] APPEND_RODATA = "Oil";
static const u8 sOneDayOfPeaceSortName[] APPEND_RODATA = "One Day of Peace";
static const u8 sPotOfAvariceSortName[] APPEND_RODATA = "Pot of Avarice";
static const u8 sReasoningSortName[] APPEND_RODATA = "Reasoning";
static const u8 sNumber39UtopiaSortName[] APPEND_RODATA = "Number 39: Utopia";
static const u8 sOceanDragonLordNeoDaedalusSortName[] APPEND_RODATA = "Ocean Dragon Lord - Neo-Daedalus";
static const u8 sPoseidraTheAtlanteanDragonSortName[] APPEND_RODATA = "Poseidra, the Atlantean Dragon";
static const u8 sMaxxCSortName[] APPEND_RODATA = "Maxx C";
static const u8 sObliterateBlazeSortName[] APPEND_RODATA = "Obliterate!!! Blaze";
static const u8 sQueensPawnSortName[] APPEND_RODATA = "Queen's Pawn";
static const u8 sRiteOfSpiritSortName[] APPEND_RODATA = "Rite of Spirit";
static const u8 sSoulLevySortName[] APPEND_RODATA = "Soul Levy";
static const u8 sRoyalTributeSortName[] APPEND_RODATA = "Royal Tribute";
static const u8 sSalvageSortName[] APPEND_RODATA = "Salvage";
static const u8 sShardOfGreedSortName[] APPEND_RODATA = "Shard of Greed";
static const u8 sSurfaceSortName[] APPEND_RODATA = "Surface";
static const u8 sSilentSwordsmanLv3SortName[] APPEND_RODATA = "Silent Swordsman LV3";
static const u8 sSilentSwordsmanLv5SortName[] APPEND_RODATA = "Silent Swordsman LV5";
static const u8 sSilentSwordsmanLv7SortName[] APPEND_RODATA = "Silent Swordsman LV7";
static const u8 sSoulAbsorbingBoneTowerSortName[] APPEND_RODATA = "Soul-Absorbing Bone Tower";
static const u8 sSpinedGillmanSortName[] APPEND_RODATA = "Spined Gillman";
static const u8 sSubstitoadSortName[] APPEND_RODATA = "Substitoad";
static const u8 sTheAgentOfDestructionVenusSortName[] APPEND_RODATA = "The Agent of Destruction - Venus";
static const u8 sTheAgentOfEntropyUranusSortName[] APPEND_RODATA = "The Agent of Entropy - Uranus";
static const u8 sTheAgentOfMiraclesJupiterSortName[] APPEND_RODATA = "The Agent of Miracles - Jupiter";
static const u8 sTheSacredWatersInTheSkySortName[] APPEND_RODATA = "The Sacred Waters in the Sky";
static const u8 sTwisterSortName[] APPEND_RODATA = "Twister";
static const u8 sTheCalculatorSortName[] APPEND_RODATA = "The Calculator";
static const u8 sThunderEndDragonSortName[] APPEND_RODATA = "Thunder End Dragon";
static const u8 sToadallyAwesomeSortName[] APPEND_RODATA = "Toadally Awesome";
static const u8 sTreebornFrogSortName[] APPEND_RODATA = "Treeborn Frog";
static const u8 sTroopDragonSortName[] APPEND_RODATA = "Troop Dragon";
static const u8 sTualatinSortName[] APPEND_RODATA = "Tualatin";
static const u8 sVictoriaSortName[] APPEND_RODATA = "Victoria";
static const u8 sWarmWormSortName[] APPEND_RODATA = "Warm Worm";
static const u8 sWhiteHornedDragonSortName[] APPEND_RODATA = "White-Horned Dragon";
static const u8 sZeradiasHeraldOfHeavenSortName[] APPEND_RODATA = "Zeradias, Herald of Heaven";
static const u8 sTheAgentOfMysteruEarthSortName[] APPEND_RODATA = "The Agent of Mystery - Earth";

static const u16 sCustomCardsByName[NUM_CUSTOM_NAME_SORT_CARDS] APPEND_RODATA = {
  0x06C7, // A Cat of Ill Omen
  0x0465, // A Hero Emerges
  0x0466, // A Hero Lives
  0x0408, // A Legendary Ocean
  0x0467, // A Wingbeat of Giant Dragon
  0x039F, // Absorbing Kid from the Sky
  0x05C0, // Ace of Sword
  0x05C1, // Ace of Wand
  0x0380, // Airknight Parshath
  0x0637, // All-Out Attacks
  0x0468, // Allure of Darkness
  0x053A, // Alluring Mirror Split
  0x03EF, // Amazoness Archer
  0x06C8, // Amazoness Baby Tiger
  0x06CC, // Amazoness Fighting Spirit
  0x06C9, // Amazoness Pet Liger
  0x06CA, // Amazoness Sage
  0x06CB, // Amazoness Scouts
  0x06CD, // Amazoness Spellcaster
  0x03BF, // Amazoness Tiger
  0x06D0, // Amazoness Trainee
  0x053B, // Ambush Fangs
  0x0381, // Amphibious Bugroth MK-3
  0x0469, // Amulet Dragon
  0x06D1, // An Owl of Luck
  0x0638, // Ancient Fairy Dragon
  0x0639, // Ancient Gear
  0x063A, // Ancient Gear Beast
  0x063B, // Ancient Gear Cannon
  0x063C, // Ancient Gear Castle
  0x063D, // Ancient Gear Drill
  0x063E, // Ancient Gear Engineer
  0x063F, // Ancient Gear Explosive
  0x0640, // Ancient Gear Factory
  0x0641, // Ancient Gear Fist
  0x0642, // Ancient Gear Frame
  0x0643, // Ancient Gear Fusion
  0x0644, // Ancient Gear Gadjiltron Chimera
  0x0645, // Ancient Gear Gadjiltron Dragon
  0x0646, // Ancient Gear Golem
  0x0647, // Ancient Gear Golem - Ultimate Pound
  0x0648, // Ancient Gear Knight
  0x0649, // Ancient Gear Soldier
  0x064A, // Ancient Gear Statue
  0x064B, // Ancient Gear Tank
  0x064C, // Ancient Gear Workshop
  0x064D, // Ancient Leaf
  0x033D, // Ancient Rules
  0x064E, // Ancient Sacred Wyvern
  0x046A, // Andro Sphinx
  0x0452, // Angel's Tear
  0x06CE, // Ante
  0x046B, // Anti-Spell Fragrance
  0x046E, // Apparition
  0x046D, // Apprentice Illusion Magician
  0x046C, // Appropriate
  0x06CF, // Aqua Jet
  0x05C2, // Arcana Call
  0x05C3, // Arcana Force 0 - The Fool
  0x05C4, // Arcana Force EX - The Dark Ruler
  0x05C5, // Arcana Force EX - The Light Ruler
  0x05C6, // Arcana Force I - The Magician
  0x05C7, // Arcana Force III - The Empress
  0x05C8, // Arcana Force IV - The Emperor
  0x05C9, // Arcana Force VI - The Lovers
  0x05CA, // Arcana Force VII - The Chariot
  0x05CB, // Arcana Force XIV - Temperance
  0x05CC, // Arcana Force XVIII - The Moon
  0x05CD, // Arcana Force XXI - The World
  0x064F, // Arcana Knight Joker
  0x0650, // Arcane Barrier
  0x053C, // Arcanite Magician
  0x044E, // Archlord Kristya
  0x0472, // Armageddon Knight
  0x0476, // Armed Dragon LV10
  0x0473, // Armed Dragon LV3
  0x0474, // Armed Dragon LV5
  0x0475, // Armed Dragon LV7
  0x0651, // Armityle the Chaos Phantasm
  0x053D, // Armory Arm
  0x053E, // Aroma Garden
  0x053F, // Aroma Gardening
  0x0540, // Aroma Jar
  0x0541, // Aromage Bergamot
  0x0542, // Aromage Cananga
  0x0543, // Aromage Jasmine
  0x0544, // Aromage Marjoram
  0x0545, // Aromage Rosemary
  0x03A0, // Arsenal Bug
  0x06DA, // Ash Blossom & Joyous Spring
  0x0450, // Athena
  0x06D2, // Atlantean Attack Squad
  0x06D3, // Atlantean Dragoons
  0x06D4, // Atlantean Heavy Infantry
  0x06D5, // Atlantean Marksman
  0x0477, // Attack and Receive
  0x046F, // Attack Guidance Armor
  0x0546, // Attack Pheromones
  0x0470, // Attack Reflector Unit
  0x05CE, // Aurkus, Lightsworn Druid
  0x0406, // Autonomous Action Unit
  0x0547, // Azure-Eyes Silver Dragon
  0x0652, // Babycerasaurus
  0x0478, // Backfire
  0x0471, // Backup Squad
  0x0653, // Barrier Statue of the Stormwinds
  0x03A2, // Battle Footballer
  0x0654, // Battle Mania
  0x06D9, // Bazoo the Soul-Eater
  0x06D6, // Beast King Barbaros
  0x0657, // Beast Machine King Barbaros Ür
  0x03AB, // Berserk Gorilla
  0x047C, // Berserker Soul
  0x03E7, // Big Bang Shot
  0x0655, // Big Evolution Pill
  0x047D, // Birdface
  0x0419, // Black Luster Soldier - Envoy of the Beginning
  0x0548, // Black Rose Dragon
  0x0382, // Black Tyranno
  0x0656, // Black-Winged Dragon
  0x03C0, // Blast Held by a Tribute
  0x0384, // Blasting The Ruins
  0x0549, // Blessed Winds
  0x0353, // Block Attack
  0x0400, // Blowback Dragon
  0x03FF, // Blue-Eyes Chaos Dragon
  0x0329, // Blue-Eyes Chaos Max Dragon
  0x0324, // Blue-Eyes Shining Dragon
  0x054A, // Bond Between Teacher and Student
  0x0402, // Book of Life
  0x03AD, // Book of Moon
  0x0403, // Book of Taiyou
  0x0661, // Boot-Up Soldier - Dread Dynamo
  0x03D4, // Bottomless Shifting Sand
  0x0344, // Bowganian
  0x03C3, // Breaker the Magical Warrior
  0x054B, // Brionac, Dragon of the Ice Barrier
  0x047E, // Bubble Blaster
  0x047F, // Burden of the Mighty
  0x03AE, // Burning Algae
  0x03A1, // Burning Land
  0x03EC, // Caius the Shadow Monarch
  0x0362, // Call of the Haunted
  0x0480, // Call of the Mummy
  0x0481, // Cannonball Spear Shellfish
  0x0387, // Card Destruction
  0x0326, // Card Of Demise
  0x0327, // Card Of Sanctity
  0x0662, // Castel, the Skyblaster Musketeer
  0x0346, // Cat's Ear Tribe
  0x05CF, // Celestia, Lightsworn Angel
  0x0482, // Celestial Sword - Eatos
  0x032A, // Chain Energy
  0x054C, // Chain Material
  0x0658, // Chain Strike
  0x0659, // Chain Summoning
  0x06D7, // Chainsaw Insect
  0x065A, // Chaos Ancient Gear Giant
  0x0401, // Chaos Command Magician
  0x0418, // Chaos Emperor Dragon - Envoy of the End
  0x0483, // Chaos Form
  0x03AC, // Chaos Greed
  0x05D0, // Charge of the Light Brigade
  0x06D8, // Charm of Shabti
  0x0484, // Chicken Game
  0x0485, // Chimeratech Fortress Dragon
  0x0486, // Chimeratech Megafleet Dragon
  0x0439, // Chimeratech Overdragon
  0x0487, // Chimeratech Rampage Dragon
  0x05D1, // Chrysalis Chicky
  0x05D2, // Chrysalis Dolphin
  0x05D3, // Chrysalis Mole
  0x05D4, // Chrysalis Pantail
  0x05D5, // Chrysalis Pinny
  0x06E1, // Clear Vice Dragon
  0x0488, // Clock Tower Prison
  0x05D6, // Cocoon Party
  0x05D7, // Cocoon Rebirth
  0x0386, // Coffin Seller
  0x0489, // Cold Wave
  0x054D, // Colossal Fighter
  0x05D8, // Colosseum - Cage of the Gladiator Beasts
  0x03C2, // Confiscation
  0x05D9, // Contact
  0x048A, // Continuous Destruction Punch
  0x05DA, // Convert Contact
  0x032D, // Copycat
  0x065B, // Coral Dragon
  0x033C, // Cost Down
  0x0454, // Court of Justice
  0x03D0, // Creature Swap
  0x065C, // Crimson Blader
  0x05DB, // Cross Keeper
  0x065D, // Cross-Dimensional Duel
  0x054E, // Cup of Ace
  0x0347, // Cure Mermaid
  0x0385, // Curse Of Darkness
  0x0460, // Cyber Barrier Dragon
  0x03E9, // Cyber Dragon
  0x065E, // Cyber Dragon Infinity
  0x048B, // Cyber Eltanin
  0x03EB, // Cyber End Dragon
  0x048C, // Cyber Kirin
  0x0461, // Cyber Laser Dragon
  0x048D, // Cyber Phoenix
  0x03EA, // Cyber Twin Dragon
  0x048E, // Cyber Valley
  0x043A, // Cybernetic Fusion Support
  0x06E2, // Cybernetic Magician
  0x048F, // Cybernetic Zone
  0x0493, // D - Burst
  0x0494, // D - Force
  0x0490, // D - Tactics
  0x0491, // D - Time
  0x03C1, // D.D. Warrior
  0x054F, // Damage = Reptile
  0x0663, // Damage = Reptile
  0x0492, // Damage Polarizer
  0x03A3, // Dancing Fairy
  0x0464, // Dark Armed Dragon
  0x0495, // Dark Blade the Dragon Knight
  0x0550, // Dark Calling
  0x049A, // Dark City at Midnight
  0x0551, // Dark Contact
  0x0389, // Dark Driceratops
  0x03DD, // Dark Dust Spirit
  0x0462, // Dark End Dragon
  0x0552, // Dark Fusion
  0x0496, // Dark Grepher
  0x065F, // Dark Horus
  0x0553, // Dark Magic Attack
  0x0345, // Dark Magic Curtain
  0x0554, // Dark Magic Inheritance
  0x0555, // Dark Magic Veil
  0x0556, // Dark Magical Circle
  0x0664, // Dark Magical Circle
  0x0497, // Dark Magician Girl the Dragon Knight
  0x0557, // Dark Magician Girl the Magician's Apprentice
  0x0409, // Dark Magician of Chaos
  0x049B, // Dark Magician the Dragon Knight
  0x0558, // Dark Renewal
  0x0388, // Dark Room Of Nightmare
  0x03C6, // Dark Snake Syndrome
  0x0559, // Dark Strike Fighter
  0x0660, // Darkblaze Dragon
  0x06E3, // Darklord Desire
  0x03AF, // Darklord Marie
  0x0498, // Darklord Nurse Reficule
  0x0499, // Darkness Neosphere
  0x0404, // De-Fusion
  0x0665, // De-Synchro
  0x0322, // Deck Destruction Virus
  0x049C, // Decoy Dragon
  0x040A, // Dedication through Light and Darkness
  0x06E4, // Deep Sea Diva
  0x055D, // Deep-Eyes White Dragon
  0x0354, // Delinquent Duo
  0x0666, // Demise, King of Armageddon
  0x049D, // Des Counterblow
  0x03C4, // Des Kangaroo
  0x0348, // Des Koala
  0x049E, // Despair from the Dark
  0x049F, // Destiny Draw
  0x04A0, // Destiny End Dragoon
  0x04A1, // Destiny HERO - Captain Tenacious
  0x04A2, // Destiny HERO - Dasher
  0x04A3, // Destiny HERO - Defender
  0x04A4, // Destiny HERO - Diamond Dude
  0x04A5, // Destiny HERO - Disk Commander
  0x04A6, // Destiny HERO - Dogma
  0x04A7, // Destiny HERO - Doom Lord
  0x04A8, // Destiny HERO - Double Dude
  0x04A9, // Destiny HERO - Drawhand
  0x04AA, // Destiny HERO - Dread Servant
  0x04AB, // Destiny HERO - Dreadmaster
  0x04AC, // Destiny HERO - Dreamer
  0x04AD, // Destiny HERO - Dynatag
  0x04AE, // Destiny HERO - Fear Monger
  0x04AF, // Destiny HERO - Malicious
  0x04B0, // Destiny HERO - Plasma
  0x03C9, // Dice Jar
  0x04B1, // Different Dimension Capsule
  0x0405, // Diffusion Wave-Motion
  0x04B2, // Dimension Fusion
  0x0453, // Divine Sanctuary
  0x04B3, // Divine Serpent Geh
  0x06E5, // Diviner of the Herald
  0x04B7, // Doctor D
  0x04B4, // Don Zaloog
  0x04B8, // Doom Virus Dragon
  0x04B9, // Doppelganger
  0x039B, // Double Coston
  0x06DB, // Double Cyclone
  0x04B5, // Double Spell
  0x0338, // Double Summon
  0x0667, // Double Tool C&D
  0x055B, // Dragon Ravine
  0x055C, // Dragon Shrine
  0x055E, // Dragon Spirit of White
  0x067A, // Dragon's Mirror
  0x04B6, // Dragon's Rage
  0x04C0, // Drain Time
  0x0355, // Draining Shield
  0x06DF, // Dramatic Rescue
  0x055A, // Dried Winds
  0x03C5, // Drillago
  0x03A5, // Drop Off
  0x03E3, // Dust Tornado
  0x0431, // E - Emergency Call
  0x055F, // Ebon Illusion Magician
  0x0367, // Ebon Magician Curran
  0x03E4, // Ectoplasmer
  0x05DC, // Ehren, Lightsworn Monk
  0x0560, // El Shaddoll Anoyatyllis
  0x0561, // El Shaddoll Construct
  0x0562, // El Shaddoll Fusion
  0x0563, // El Shaddoll Grysta
  0x0564, // El Shaddoll Shekhinaga
  0x0565, // El Shaddoll Wendigo
  0x0566, // El Shaddoll Winda
  0x06E6, // Elder Entity Norden
  0x0424, // Elemental HERO Absolute Zero
  0x05DD, // Elemental HERO Air Neos
  0x05DE, // Elemental HERO Aqua Neos
  0x03F0, // Elemental HERO Avian
  0x03F5, // Elemental HERO Bladedge
  0x0437, // Elemental HERO Blazeman
  0x03F3, // Elemental HERO Bubbleman
  0x03F1, // Elemental HERO Burstinatrix
  0x0435, // Elemental HERO Captain Gold
  0x05DF, // Elemental HERO Chaos Neos
  0x03F6, // Elemental HERO Clayman
  0x05E0, // Elemental HERO Dark Neos
  0x0414, // Elemental HERO Electrum
  0x0429, // Elemental HERO Escuridao
  0x040E, // Elemental HERO Flame Wingman
  0x05E1, // Elemental HERO Flare Neos
  0x0427, // Elemental HERO Flash
  0x0428, // Elemental HERO Gaia
  0x05E2, // Elemental HERO Glow Neos
  0x05E3, // Elemental HERO Grand Neos
  0x0420, // Elemental HERO Great Tornado
  0x041D, // Elemental HERO Heat
  0x0436, // Elemental HERO Ice Edge
  0x042B, // Elemental HERO Inferno
  0x0422, // Elemental HERO Knospe
  0x041E, // Elemental HERO Lady Heat
  0x05E4, // Elemental HERO Magma Neos
  0x0413, // Elemental HERO Mariner
  0x03F7, // Elemental HERO Mudballman
  0x05E5, // Elemental HERO Nebula Neos
  0x042C, // Elemental HERO Necroid Shaman
  0x0415, // Elemental HERO Necroshade
  0x041A, // Elemental HERO Neos
  0x041F, // Elemental HERO Neos Alius
  0x041C, // Elemental HERO Ocean
  0x040C, // Elemental HERO Phoenix Enforcer
  0x042D, // Elemental HERO Plasma Vice
  0x0423, // Elemental HERO Poison Rose
  0x0407, // Elemental HERO Rampart Blaster
  0x040F, // Elemental HERO Shining Flare Wingman
  0x040D, // Elemental HERO Shining Phoenix Enforcer
  0x03F2, // Elemental HERO Sparkman
  0x040B, // Elemental HERO Steam Healer
  0x05E6, // Elemental HERO Storm Neos
  0x0438, // Elemental HERO Stratos
  0x0410, // Elemental HERO Tempest
  0x0421, // Elemental HERO Terra Firma
  0x042A, // Elemental HERO The Shining
  0x0412, // Elemental HERO Thunder Giant
  0x0426, // Elemental HERO Voltic
  0x0425, // Elemental HERO Wild Wingman
  0x0411, // Elemental HERO Wildedge
  0x03F4, // Elemental HERO Wildheart
  0x041B, // Elemental HERO Woodsman
  0x04BA, // Emergency Provisions
  0x0668, // End of the World
  0x06E7, // Enraged Battle Ox
  0x0567, // Eternal Soul
  0x0568, // Evil Dragon Ananta
  0x0569, // Evil HERO Dark Gaia
  0x056A, // Evil HERO Infernal Gainer
  0x056B, // Evil HERO Infernal Prodigy
  0x056C, // Evil HERO Infernal Sniper
  0x056D, // Evil HERO Inferno Wing
  0x056E, // Evil HERO Lightning Golem
  0x056F, // Evil HERO Malicious Edge
  0x0570, // Evil HERO Malicious Fiend
  0x0571, // Evil HERO Wild Cyclone
  0x0669, // Evolzar Dolkka
  0x032C, // Exchange
  0x066A, // Exchange of the Spirit
  0x04BB, // Exodius the Ultimate Forbidden Lord
  0x066B, // Factory of 100 Machines
  0x033B, // Fairy Box
  0x0340, // Familiar Knight
  0x04BC, // Fatal Abacus
  0x04BD, // Felgrand Dragon
  0x05E7, // Felis, Lightsworn Archer
  0x03B0, // Fenrir
  0x066C, // Field Barrier
  0x04C1, // Fields Sanctuary
  0x039E, // Final Countdown
  0x03D5, // Fire Princess
  0x04BE, // Fires of Doomsday
  0x066D, // Flame Ruler
  0x06E8, // Fog King
  0x06DC, // Forbidden Chalice
  0x06DD, // Forbidden Dress
  0x06DE, // Forbidden Lance
  0x04BF, // Forced Requisition
  0x06E0, // Forgotten Temple of the Deep
  0x066E, // Formula Synchron
  0x066F, // Fossil Excavation
  0x06EB, // Fusilier Dragon, the Dual-Mode Beast
  0x04C2, // Fusion Gate
  0x042E, // Fusion Recovery
  0x043D, // Fusion Sage
  0x0434, // Future Fusion
  0x0670, // Gadget Box
  0x06E9, // Gagagigo the Risen
  0x06EC, // Gameciel, the Sea Turtle Kaiju
  0x05E9, // Garoth, Lightsworn Warrior
  0x0671, // Geartown
  0x03DE, // Ghost Knight of Jackal
  0x04C3, // Gift Card
  0x037E, // Gift Of The Mystical Elf
  0x037C, // Gilasaurus
  0x05EA, // Gladiator Beast Alexander
  0x05EB, // Gladiator Beast Andabata
  0x05EC, // Gladiator Beast Andal
  0x05ED, // Gladiator Beast Attorix
  0x05EE, // Gladiator Beast Augustus
  0x05F0, // Gladiator Beast Bestiari
  0x05F1, // Gladiator Beast Darius
  0x05F2, // Gladiator Beast Dimacari
  0x05F3, // Gladiator Beast Equeste
  0x05F4, // Gladiator Beast Essedarii
  0x05F5, // Gladiator Beast Gaiodiaz
  0x05F6, // Gladiator Beast Gyzarus
  0x05F7, // Gladiator Beast Heraklinos
  0x05F8, // Gladiator Beast Hoplomus
  0x05F9, // Gladiator Beast Laquari
  0x05FA, // Gladiator Beast Murmillo
  0x05FB, // Gladiator Beast Nerokius
  0x05FC, // Gladiator Beast Noxious
  0x05FD, // Gladiator Beast Octavius
  0x05FE, // Gladiator Beast Retiari
  0x05FF, // Gladiator Beast Sagittarii
  0x0600, // Gladiator Beast Samnite
  0x0601, // Gladiator Beast Secutor
  0x0602, // Gladiator Beast Spartacus
  0x0603, // Gladiator Beast Torax
  0x0604, // Gladiator Beast Tygerius
  0x0605, // Gladiator Beast War Chariot
  0x0606, // Gladiator Beast's Battle Archfiend Shield
  0x0607, // Gladiator Beast's Battle Gladius
  0x05EF, // Gladiator Beast's Battle Halberd
  0x0608, // Gladiator Beast's Battle Manica
  0x0672, // Gladiator Proving Ground
  0x0609, // Glorious Illusion
  0x03A6, // Goblin King
  0x0350, // Goblin Thief
  0x04C4, // Goddess Bow
  0x06EA, // Golden Homunculus
  0x04C5, // Gorz the Emissary of Darkness
  0x0572, // Goyo Guardian
  0x038A, // Graceful Charity
  0x03AA, // Graceful Dice
  0x05E8, // Gragonith, Lightsworn Dragon
  0x03A7, // Granadora
  0x0673, // Grand Convergence
  0x04C6, // Granmarg the Rock Monarch
  0x06ED, // Gravekeeper's Cannonholder
  0x06EE, // Gravekeeper's Chief
  0x06EF, // Gravekeeper's Commandant
  0x06F0, // Gravekeeper's Curse
  0x06F1, // Gravekeeper's Descendant
  0x06F2, // Gravekeeper's Guard
  0x06F3, // Gravekeeper's Inscription
  0x06F4, // Gravekeeper's Priestess
  0x06F5, // Gravekeeper's Recruiter
  0x03C8, // Gravekeeper's Servant
  0x06F6, // Gravekeeper's Shaman
  0x06F7, // Gravekeeper's Spear Soldier
  0x06F8, // Gravekeeper's Spy
  0x06F9, // Gravekeeper's Stele
  0x06FA, // Gravekeeper's Trap
  0x06FB, // Gravekeeper's Vassal
  0x0708, // Gravekeeper's Visionary
  0x0709, // Gravekeeper's Watcher
  0x037D, // Gravity Bind
  0x038B, // Great Maju Garzett
  0x0674, // Great Poseidon Beetle
  0x0675, // Green Baboon, Defender of the Forest
  0x04C7, // Green Gadget
  0x0396, // Gren Maju Da Eiza
  0x0573, // Grinder Golem
  0x04C8, // Ground Collapse
  0x0378, // Guardian Angel Joan
  0x04CC, // Guardian Eatos
  0x034A, // Guardian Treasure
  0x0676, // Gungnir, Dragon of the Ice Barrier
  0x03A9, // Gyaku-Gire Panda
  0x0430, // H - Heated Heart
  0x06FC, // Half Counter
  0x0479, // Hamon, Lord of Striking Thunder
  0x0574, // Harpie Channeler
  0x0575, // Harpie Dancer
  0x0576, // Harpie Harpist
  0x03F8, // Harpie Lady 1
  0x03F9, // Harpie Lady 2
  0x03FA, // Harpie Lady 3
  0x0577, // Harpie Queen
  0x0579, // Harpie's Pet Phantasmal Dragon
  0x0578, // Harpies' Hunting Ground
  0x0351, // Hayabusa Knight
  0x0455, // Hecatrice
  0x0702, // Helios - The Primordial Sun
  0x0701, // Helios Duo Megistus
  0x0703, // Helios Trice Megistus
  0x04CD, // Herald of Creation
  0x057A, // Herald of Perfection
  0x0677, // Herald of the Arc Light
  0x057B, // Herald of Ultimateness
  0x0678, // Herald of Ultimateness
  0x04C9, // Hero Flash!!
  0x057C, // Hero Kid
  0x04CE, // Holactie the Creator of Light
  0x0679, // Honest
  0x04D0, // Horus the Black Flame Dragon LV4
  0x04D1, // Horus the Black Flame Dragon LV6
  0x04CF, // Horus the Black Flame Dragon LV8
  0x057D, // Humid Winds
  0x067B, // Hunting Instinct
  0x03A8, // Hyper Hammerhead
  0x057E, // Hysteric Party
  0x057F, // Hysteric Sign
  0x067C, // Icarus Attack
  0x0395, // Imperial Order
  0x06FD, // Infected Mail
  0x06FE, // Inferno Fire Blast
  0x06FF, // Inferno Tempest
  0x04CA, // Insect Imitation
  0x04CB, // Instant Fusion
  0x060A, // Instant Neo Space
  0x03D6, // Invader of the Throne
  0x044D, // Iofiel
  0x0580, // Ipiria
  0x060B, // Jain, Lightsworn Paladin
  0x034B, // Jar of Greed
  0x03C7, // Jar Robber
  0x060C, // Jenis, Lightsworn Mender
  0x04D2, // Jowgen the Spiritualist
  0x03CB, // Jowls of Dark Demise
  0x04D3, // Judgment Dragon
  0x067D, // Junk Synchron
  0x0581, // Junk Warrior
  0x037B, // Just Deserts
  0x0394, // KA-2 Des Scissors
  0x032F, // Kaibaman
  0x03DF, // Kaiser Colosseum
  0x0363, // Kaiser Glider
  0x04D4, // King Dragun
  0x04D5, // King of the Swamp
  0x04DA, // King Tiger Wanghu
  0x03CC, // Kishido Spirit
  0x060D, // Knight of Pentacles
  0x03CA, // Knight's Title
  0x04D6, // Kuraz the Light Monarch
  0x04D7, // Kuribandit
  0x0704, // Lady of D.
  0x04D8, // Last Turn
  0x04D9, // Legendary Flame Lord
  0x04DB, // Lekunga
  0x0700, // Lemuria, the Forgotten City
  0x03D1, // Lesser Fiend
  0x0705, // Level Eater
  0x03FE, // Level Limit - Area A
  0x03BD, // Level Limit Area B
  0x067E, // Level Tuning
  0x03E5, // Levia Dragon Daedalus
  0x067F, // Leviair the Sea Dragon
  0x0680, // Life Stream Dragon
  0x04DC, // Light and Darkness Dragon
  0x060E, // Light Barrier
  0x0463, // Light End Dragon
  0x060F, // Light Force
  0x0610, // Light of Destruction
  0x0611, // Light Spiral
  0x0583, // Lightning Warrior
  0x0706, // Lightray Daedalus
  0x0707, // Lightray Gearfried
  0x0582, // Lightserpent
  0x0612, // Lightsworn Barrier
  0x0613, // Lightsworn Sabre
  0x0614, // Lightsworn Sanctuary
  0x037A, // Limiter Removal
  0x0584, // Lonefire Blossom
  0x0615, // Lumina, Lightsworn Summoner
  0x034E, // Luster Dragon
  0x0616, // Lyla, Lightsworn Sorceress
  0x043E, // Lyrilusc - Independent Nightingale
  0x04DD, // Ma'at
  0x0681, // Macro Cosmos
  0x034C, // Mad Sword Beast
  0x032E, // Mage Power
  0x0352, // Magic Cylinder
  0x033E, // Magic Jammer
  0x0682, // Magical Arm Shield
  0x04DE, // Magical Dimension
  0x04DF, // Magical Hats
  0x0683, // Magical Marionette
  0x03B1, // Magical Merchant
  0x04E0, // Magical Plant Mandragola
  0x04E1, // Magical Scientist
  0x04E2, // Magical Stone Excavation
  0x0585, // Magician Navigation
  0x0586, // Magician of Dark Illusion
  0x0684, // Magician's Circle
  0x0587, // Magician's Robe
  0x0588, // Magician's Rod
  0x0323, // Magician's Valkyria
  0x0685, // Magna Drago
  0x04E3, // Majestic Mech - Goryu
  0x03E2, // Maju Garzett
  0x03BC, // Man-Thro-Thro
  0x04E4, // Manju of the Ten Thousand Hands
  0x035E, // Marauding Captain
  0x04E5, // Marshmallon
  0x0375, // Maryokutai
  0x04E6, // Mask of Dispel
  0x033A, // Mask of Restrict
  0x04E7, // Mask of the Accursed
  0x070A, // Master Hyperion
  0x039A, // Mataza the Zapper
  0x04E8, // Mausoleum of the Emperor
  0x0715, // Maxx C
  0x04E9, // Mazera DeVille
  0x0377, // Mefist The Infernal General
  0x0376, // Mermaid Knight
  0x04EA, // Metamorphosis
  0x0356, // Meteor of Destruction
  0x04EB, // Meteorain
  0x070B, // Mezuki
  0x0617, // Michael, the Arch-Lightsworn
  0x0448, // Mighty Angel Virch
  0x0618, // Minerva, Lightsworn Maiden
  0x0619, // Minerva, the Exalted Lightsworn
  0x061A, // Miracle Contact
  0x0416, // Miracle Fusion
  0x0686, // Mirage Dragon
  0x04EC, // Mirage of Nightmare
  0x03FD, // Mirror Force
  0x03E1, // Mirror Wall
  0x03ED, // Mobius the Frost Monarch
  0x0365, // Moister Creature
  0x04ED, // Molten Zombie
  0x0589, // Molting Escape
  0x04EE, // Monster Gate
  0x04EF, // Monster Recovery
  0x0687, // Montage Dragon
  0x061B, // Moon Token
  0x04F0, // Morale Boost
  0x070D, // Moray of Greed
  0x0688, // Morphtronic Accelerator
  0x0689, // Morphtronic Bind
  0x068A, // Morphtronic Boarden
  0x068B, // Morphtronic Boomboxen
  0x068C, // Morphtronic Cameran
  0x068D, // Morphtronic Celfon
  0x068E, // Morphtronic Clocken
  0x068F, // Morphtronic Converter
  0x0690, // Morphtronic Cord
  0x0691, // Morphtronic Datatron
  0x0692, // Morphtronic Earfon
  0x0693, // Morphtronic Engine
  0x0694, // Morphtronic Forcefield
  0x0695, // Morphtronic Impact Return
  0x0696, // Morphtronic Lantron
  0x0697, // Morphtronic Magnen
  0x0698, // Morphtronic Magnen Bar
  0x0699, // Morphtronic Map
  0x06A2, // Morphtronic Mix-up
  0x069A, // Morphtronic Monitron
  0x069B, // Morphtronic Radion
  0x069C, // Morphtronic Remoten
  0x069D, // Morphtronic Repair Unit
  0x069E, // Morphtronic Rusty Engine
  0x069F, // Morphtronic Scannen
  0x06A0, // Morphtronic Scopen
  0x06A1, // Morphtronic Slingen
  0x06A3, // Morphtronic Smartfon
  0x06A4, // Morphtronic Staplen
  0x06A5, // Morphtronic Telefon
  0x06A6, // Morphtronic Vacuumen
  0x06A7, // Morphtronic Videon
  0x04F1, // Mucus Yolk
  0x058A, // Mystic Mine
  0x034F, // Mystical Shine Ball
  0x0336, // Mystical Space Typhoon
  0x04F2, // Mystik Wok
  0x06A8, // Naturia Beast
  0x070C, // Necroface
  0x04F3, // Necrovalley
  0x0393, // Needle Burrower
  0x04F4, // Needle Wall
  0x035C, // Negate Attack
  0x0399, // Negative Energy
  0x061C, // Neo Space
  0x061D, // Neo Space Connector
  0x061E, // Neo-Spacian Air Hummingbird
  0x061F, // Neo-Spacian Aqua Dolphin
  0x0620, // Neo-Spacian Dark Panther
  0x0621, // Neo-Spacian Flare Scarab
  0x0622, // Neo-Spacian Glow Moss
  0x0623, // Neo-Spacian Grand Mole
  0x04F5, // Neos Wiseman
  0x058B, // Nephe Shaddoll Fusion
  0x058C, // Neutron Blast
  0x0624, // NEX
  0x0625, // NEXT
  0x0370, // Nightmare Horse
  0x03E0, // Nightmare Wheel
  0x06A9, // Nitro Warrior
  0x0712, // Number 39: Utopia
  0x04F6, // Numinous Healer
  0x0433, // O - Oversoul
  0x0716, // Obliterate!!! Blaze
  0x0339, // Obnoxious Celtic Guardian
  0x0713, // Ocean Dragon Lord - Neo-Daedalus
  0x058D, // Offering to the Snake Deity
  0x070E, // Oil
  0x04F7, // Ojama King
  0x034D, // Ojama Trio
  0x070F, // One Day of Peace
  0x058E, // Oshaleon
  0x04F8, // Over Destiny
  0x06B3, // Overflowing Treasure
  0x043B, // Overload Fusion
  0x04F9, // Painful Choice
  0x0325, // Paladin Of White Dragon
  0x04FA, // Pandemonium
  0x04FB, // Parallel World Fusion
  0x0626, // Pentacle of Ace
  0x0379, // Peten The Dark Clown
  0x04FC, // Photon Generator Unit
  0x0364, // Piranha Army
  0x04FD, // Poison of the Old Man
  0x03E8, // Polymerization
  0x0714, // Poseidra, the Atlantean Dragon
  0x03CD, // Possessed Dark Soul
  0x0710, // Pot of Avarice
  0x043C, // Power Bond
  0x06AA, // Power Filter
  0x058F, // Power Tool Dragon
  0x039C, // Precious Cards From Beyond
  0x0456, // Premature Burial
  0x0501, // Prophecy
  0x04FE, // Protector of the Sanctuary
  0x03EE, // Proto-Cyber Dragon
  0x06AB, // Pseudo Space
  0x0334, // Pyramid of Light
  0x0717, // Queen's Pawn
  0x04FF, // Quintet Magician
  0x0432, // R - Righteous Justice
  0x0627, // Raiden, Hand of the Lightsworn
  0x0500, // Raigeki Break
  0x0358, // Rain of Mercy
  0x06AC, // Rainbow Dark Dragon
  0x0337, // Rare Metal Dragon
  0x03B2, // Raregold Armor
  0x047B, // Raviel, Lord of Phantasms
  0x0628, // Realm of Light
  0x0398, // Reaper on the Nightmare
  0x0502, // Reaper Scythe - Dreadscythe
  0x0711, // Reasoning
  0x037F, // Reckless Greed
  0x0590, // Red Dragon Archfiend
  0x0505, // Red Gadget
  0x0591, // Red Reboot
  0x0503, // Red-Eyes Darkness Metal Dragon
  0x0504, // Red-Eyes Transmigration
  0x0506, // Relay Soul
  0x035D, // Reload
  0x0593, // Reptilianne Gardna
  0x0594, // Reptilianne Gorgon
  0x0595, // Reptilianne Hydra
  0x0596, // Reptilianne Medusa
  0x0597, // Reptilianne Naga
  0x0598, // Reptilianne Poison
  0x0592, // Reptilianne Rage
  0x0599, // Reptilianne Scylla
  0x059A, // Reptilianne Servant
  0x059B, // Reptilianne Spawn
  0x059C, // Reptilianne Vaskii
  0x059D, // Reptilianne Viper
  0x0629, // Rescue Cat
  0x062A, // Rescue Rabbit
  0x059E, // Return of the Dragon Lords
  0x062B, // Reversal of Fate
  0x0507, // Reverse of Reverse
  0x03B8, // Ring of Destruction
  0x062C, // Rinyan, Lightsworn Rogue
  0x0341, // Riryoku
  0x0718, // Rite of Spirit
  0x03B7, // Rivalry of Warlords
  0x06AD, // Road Warrior
  0x0360, // Robbin' Goblin
  0x0361, // Robbin' Zombie
  0x0508, // Rocket Hermos Cannon
  0x0509, // Rope of Life
  0x0397, // Royal Decree
  0x03CE, // Royal Knight
  0x050A, // Royal Magical Library
  0x071A, // Royal Tribute
  0x062D, // Ryko, Lightsworn Hunter
  0x03DC, // Ryu-Kishin Clown
  0x0343, // Sage's Stone
  0x071B, // Salvage
  0x0374, // Sasuke Samurai
  0x03B9, // Sasuke Samurai #2
  0x03BA, // Sasuke Samurai #3
  0x050B, // Scapegoat
  0x06AE, // Scrap-Iron Scarecrow
  0x033F, // Seal of Orichalcos
  0x050C, // Second Coin Toss
  0x035F, // Secret Barrel
  0x050D, // Secret Village of the Spellcasters
  0x036E, // Self-Destruct Button
  0x044C, // Seraphim Blaster
  0x03BB, // Servant of Catabolism
  0x03B6, // Seven Tools of the Bandit
  0x059F, // Shaddoll Beast
  0x05A0, // Shaddoll Core
  0x05A1, // Shaddoll Dragon
  0x05A2, // Shaddoll Falco
  0x05A3, // Shaddoll Fusion
  0x05A4, // Shaddoll Hedgehog
  0x05A5, // Shaddoll Hound
  0x05A6, // Shaddoll Schism
  0x05A7, // Shaddoll Squamata
  0x071C, // Shard of Greed
  0x050E, // Share the Pain
  0x044B, // Shatiel
  0x0328, // Shield And Sword
  0x062E, // Shire, Lightsworn Spirit
  0x06AF, // Silent Magician LV4
  0x06B0, // Silent Magician LV8
  0x071E, // Silent Swordsman LV3
  0x071F, // Silent Swordsman LV5
  0x0720, // Silent Swordsman LV7
  0x05A8, // Silver's Cry
  0x050F, // Sixth Sense
  0x0349, // Skill Drain
  0x0510, // Skilled Dark Magician
  0x0511, // Skilled White Magician
  0x036F, // Skull Invitation
  0x042F, // Skyscraper
  0x0514, // Skyscraper 2 - Hero City
  0x05A9, // Snake Rain
  0x05AA, // Snake Whistle
  0x0359, // Solar Flare Dragon
  0x0390, // Solar Ray
  0x062F, // Solar Recharge
  0x0512, // Solemn Judgment
  0x0391, // Solemn Wishes
  0x0321, // Sorcerer of Dark Magic
  0x0335, // Soul Exchange
  0x0719, // Soul Levy
  0x038F, // Soul Taker
  0x0721, // Soul-Absorbing Bone Tower
  0x0513, // Spark Blaster
  0x0342, // Spear Dragon
  0x0515, // Spell Absorption
  0x032B, // Spell Canceller
  0x06B1, // Spell Chronicle
  0x03FB, // Spell Economics
  0x06B2, // Spell Gear
  0x06B4, // Spell Striker
  0x0516, // Sphinx Teleia
  0x0722, // Spined Gillman
  0x03D8, // Spirit Caller
  0x03A4, // Spirit of the Breeze
  0x03D2, // Spirit of the Pot of Greed
  0x03B3, // Spirit Reaper
  0x03BE, // Spirit Ryu
  0x0333, // St Joan
  0x05AB, // Stardust Dragon
  0x0517, // Statue of the Wicked
  0x0518, // Staunch Defender
  0x0392, // Stealth Bird
  0x0519, // Stray Lambs
  0x051A, // Stronghold the Moving Fortress
  0x0723, // Substitoad
  0x0630, // Suit of Sword X
  0x051B, // Summoner Monk
  0x051C, // Summoner of Illusions
  0x051D, // Super Polymerization
  0x05AC, // Supreme King's Castle
  0x071D, // Surface
  0x036D, // Swift Gaia The Fierce Knight
  0x06B5, // T.G. Hyper Librarian
  0x06B6, // Tatsunoko
  0x051E, // Terraforming
  0x0373, // Terrorking Salmon
  0x044F, // Tethys, Goddess of Light
  0x05AD, // That Grass Looks Greener
  0x051F, // The A. Forces
  0x0383, // The Agent Of Creation - Venus
  0x0724, // The Agent of Destruction - Venus
  0x0725, // The Agent of Entropy - Uranus
  0x0417, // The Agent of Force - Mars
  0x0520, // The Agent of Judgment - Saturn
  0x0726, // The Agent of Miracles - Jupiter
  0x0733, // The Agent of Mystery - Earth
  0x0521, // The Agent of Wisdom - Mercury
  0x0441, // The Big Saturn
  0x0445, // The Blazing Mars
  0x0729, // The Calculator
  0x0522, // The Claw of Hermos
  0x0523, // The Creator
  0x0524, // The Creator Incarnate
  0x036C, // The Dark Door
  0x05AE, // The Dark Magicians
  0x0444, // The Despair Uranus
  0x0525, // The Eye of Timaeus
  0x0526, // The Fang of Critias
  0x03D7, // The Flute of Summoning Dragon
  0x0372, // The Forceful Sentry
  0x0443, // The Grand Jupiter
  0x0527, // The Law of the Normal
  0x0528, // The Legendary Exodia Incarnate
  0x05AF, // The Melody of Awakening Dragon
  0x0727, // The Sacred Waters in the Sky
  0x03FC, // The Sanctuary in the Sky
  0x0529, // The Shallow Grave
  0x0440, // The Splendid Venus
  0x0446, // The Suppression Pluto
  0x0447, // The Supremacy Sun
  0x03CF, // The Thing in the Crater
  0x045A, // The Tricky
  0x0442, // The Tripper Mercury
  0x043F, // The Tyrant Neptune
  0x05B0, // The White Stone of Ancients
  0x05B1, // The White Stone of Legend
  0x045D, // The Wicked Avatar
  0x045B, // The Wicked Dreadroot
  0x045C, // The Wicked Eraser
  0x03E6, // Theban Nightmare
  0x052A, // Theinen the Great Sphinx
  0x052B, // Thestalos the Firestorm Monarch
  0x036B, // Thousand Energy
  0x038E, // Thousand Knives
  0x0631, // Thumbs Down
  0x03B4, // Thunder Crash
  0x072A, // Thunder End Dragon
  0x036A, // Time Seal
  0x0449, // Tiny Angel
  0x072B, // Toadally Awesome
  0x05B2, // Tohushaddoll Grysta
  0x0357, // Toll
  0x052D, // Toon World
  0x052E, // Tornado Bird
  0x052C, // Tornado Wall
  0x03B5, // Torpedo Fish
  0x0632, // Tour of Doom
  0x045F, // Trade-In
  0x052F, // Trap Dustshoot
  0x072C, // Treeborn Frog
  0x05B3, // Triangle Ecstasy Spark
  0x038C, // Triangle Power
  0x045E, // Tribute Doll
  0x06B7, // Trishula, Dragon of the Ice Barrier
  0x0633, // Trojan Gladiator Beast
  0x072D, // Troop Dragon
  0x072E, // Tualatin
  0x06B8, // Tuningware
  0x06B9, // Turbo Booster
  0x06BA, // Turbo Cannon
  0x06BB, // Turbo Rocket
  0x06BC, // Turbo Synchron
  0x0634, // Twilight Twin Dragons
  0x038D, // Twin Swords of Flashing Light - Tryce
  0x0728, // Twister
  0x06BD, // Tyranno Infinity
  0x039D, // Tyrant Dragon
  0x06BE, // Ultimate Ancient Gear Golem
  0x0530, // Ultimate Conductor Tyranno
  0x0531, // Ultimate Obedient Fiend
  0x0330, // Ultimate Offering
  0x06BF, // Ultimate Tyranno
  0x0331, // United We Stand
  0x06C0, // Unstable Evolution
  0x035B, // Upstart Goblin
  0x06C1, // Urgent Tuning
  0x047A, // Uria, Lord of Searing Flames
  0x0451, // Valhalla, Hall of the Fallen
  0x0371, // Vampire Baby
  0x0635, // Vanquishing Light
  0x03D9, // Vengeful Bog Spirit
  0x05B4, // Vennominaga the Deity of Poisonous Snakes
  0x05B5, // Vennominon the King of Poisonous Snakes
  0x05B6, // Venom Boa
  0x05B7, // Venom Burn
  0x05B8, // Venom Cobra
  0x05B9, // Venom Serpent
  0x05BA, // Venom Shot
  0x05BB, // Venom Snake
  0x05BC, // Venom Swamp
  0x072F, // Victoria
  0x05BD, // Viper's Rebirth
  0x0532, // Vision HERO Adoration
  0x0533, // Vision HERO Trinity
  0x0534, // Vision HERO Vyon
  0x03DA, // Wall of Revealing Light
  0x0730, // Warm Worm
  0x06C2, // Warrior of Atlantis
  0x0369, // Warrior of Zera
  0x0535, // Watapon
  0x06C3, // Water Hazard
  0x0332, // Wave Motion Cannon
  0x06C4, // Weapon Change
  0x0368, // Weather Report
  0x06C5, // Wetlands
  0x0536, // White Dragon Ritual
  0x0366, // White Magician Pikeru
  0x0731, // White-Horned Dragon
  0x0537, // Wild Nature's Release
  0x03DB, // World Suppression
  0x0538, // Wroughtweiler
  0x0636, // Wulf, Lightsworn Beast
  0x06C6, // X-Saber Airbellum
  0x05BE, // Yamorimori
  0x035A, // Yata-Garasu
  0x0539, // Yellow Gadget
  0x05BF, // Yowie
  0x0457, // Yubel
  0x0458, // Yubel - Terror Incarnate
  0x0459, // Yubel - The Ultimate Nightmare
  0x03D3, // Zaborg the Thunder Monarch
  0x0732, // Zeradias, Herald of Heaven
  0x044A, // Zeriel
};

static const u16 sCustomCardNameSortOrder[NUM_CUSTOM_NAME_SORT_CARDS] APPEND_RODATA = {
  1, // A Cat of Ill Omen
  2, // A Hero Emerges
  3, // A Hero Lives
  4, // A Legendary Ocean
  5, // A Wingbeat of Giant Dragon
  6, // Absorbing Kid from the Sky
  7, // Ace of Sword
  8, // Ace of Wand
  9, // Airknight Parshath
  10, // All-Out Attacks
  11, // Allure of Darkness
  12, // Alluring Mirror Split
  13, // Amazoness Archer
  14, // Amazoness Baby Tiger
  15, // Amazoness Fighting Spirit
  16, // Amazoness Pet Liger
  17, // Amazoness Sage
  18, // Amazoness Scouts
  19, // Amazoness Spellcaster
  20, // Amazoness Tiger
  21, // Amazoness Trainee
  22, // Ambush Fangs
  23, // Amphibious Bugroth MK-3
  24, // Amulet Dragon
  25, // An Owl of Luck
  26, // Ancient Fairy Dragon
  27, // Ancient Gear
  28, // Ancient Gear Beast
  29, // Ancient Gear Cannon
  30, // Ancient Gear Castle
  31, // Ancient Gear Drill
  32, // Ancient Gear Engineer
  33, // Ancient Gear Explosive
  34, // Ancient Gear Factory
  35, // Ancient Gear Fist
  36, // Ancient Gear Frame
  37, // Ancient Gear Fusion
  38, // Ancient Gear Gadjiltron Chimera
  39, // Ancient Gear Gadjiltron Dragon
  40, // Ancient Gear Golem
  41, // Ancient Gear Golem - Ultimate Pound
  42, // Ancient Gear Knight
  43, // Ancient Gear Soldier
  44, // Ancient Gear Statue
  45, // Ancient Gear Tank
  46, // Ancient Gear Workshop
  47, // Ancient Leaf
  48, // Ancient Rules
  49, // Ancient Sacred Wyvern
  50, // Andro Sphinx
  51, // Angel's Tear
  52, // Ante
  53, // Anti-Spell Fragrance
  54, // Apparition
  55, // Apprentice Illusion Magician
  56, // Appropriate
  57, // Aqua Jet
  58, // Arcana Call
  59, // Arcana Force 0 - The Fool
  60, // Arcana Force EX - The Dark Ruler
  61, // Arcana Force EX - The Light Ruler
  62, // Arcana Force I - The Magician
  63, // Arcana Force III - The Empress
  64, // Arcana Force IV - The Emperor
  65, // Arcana Force VI - The Lovers
  66, // Arcana Force VII - The Chariot
  67, // Arcana Force XIV - Temperance
  68, // Arcana Force XVIII - The Moon
  69, // Arcana Force XXI - The World
  70, // Arcana Knight Joker
  71, // Arcane Barrier
  72, // Arcanite Magician
  73, // Archlord Kristya
  74, // Armageddon Knight
  75, // Armed Dragon LV10
  76, // Armed Dragon LV3
  77, // Armed Dragon LV5
  78, // Armed Dragon LV7
  79, // Armityle the Chaos Phantasm
  80, // Armory Arm
  81, // Aroma Garden
  82, // Aroma Gardening
  83, // Aroma Jar
  84, // Aromage Bergamot
  85, // Aromage Cananga
  86, // Aromage Jasmine
  87, // Aromage Marjoram
  88, // Aromage Rosemary
  89, // Arsenal Bug
  90, // Ash Blossom & Joyous Spring
  91, // Athena
  92, // Atlantean Attack Squad
  93, // Atlantean Dragoons
  94, // Atlantean Heavy Infantry
  95, // Atlantean Marksman
  96, // Attack and Receive
  97, // Attack Guidance Armor
  98, // Attack Pheromones
  99, // Attack Reflector Unit
  100, // Aurkus, Lightsworn Druid
  101, // Autonomous Action Unit
  102, // Azure-Eyes Silver Dragon
  103, // Babycerasaurus
  104, // Backfire
  105, // Backup Squad
  106, // Barrier Statue of the Stormwinds
  107, // Battle Footballer
  108, // Battle Mania
  109, // Bazoo the Soul-Eater
  110, // Beast King Barbaros
  111, // Beast Machine King Barbaros Ür
  112, // Berserk Gorilla
  113, // Berserker Soul
  114, // Big Bang Shot
  115, // Big Evolution Pill
  116, // Birdface
  117, // Black Luster Soldier - Envoy of the Beginning
  118, // Black Rose Dragon
  119, // Black Tyranno
  120, // Black-Winged Dragon
  121, // Blast Held by a Tribute
  122, // Blasting The Ruins
  123, // Blessed Winds
  124, // Block Attack
  125, // Blowback Dragon
  126, // Blue-Eyes Chaos Dragon
  127, // Blue-Eyes Chaos Max Dragon
  128, // Blue-Eyes Shining Dragon
  129, // Bond Between Teacher and Student
  130, // Book of Life
  131, // Book of Moon
  132, // Book of Taiyou
  133, // Boot-Up Soldier - Dread Dynamo
  134, // Bottomless Shifting Sand
  135, // Bowganian
  136, // Breaker the Magical Warrior
  137, // Brionac, Dragon of the Ice Barrier
  138, // Bubble Blaster
  139, // Burden of the Mighty
  140, // Burning Algae
  141, // Burning Land
  142, // Caius the Shadow Monarch
  143, // Call of the Haunted
  144, // Call of the Mummy
  145, // Cannonball Spear Shellfish
  146, // Card Destruction
  147, // Card Of Demise
  148, // Card Of Sanctity
  149, // Castel, the Skyblaster Musketeer
  150, // Cat's Ear Tribe
  151, // Celestia, Lightsworn Angel
  152, // Celestial Sword - Eatos
  153, // Chain Energy
  154, // Chain Material
  155, // Chain Strike
  156, // Chain Summoning
  157, // Chainsaw Insect
  158, // Chaos Ancient Gear Giant
  159, // Chaos Command Magician
  160, // Chaos Emperor Dragon - Envoy of the End
  161, // Chaos Form
  162, // Chaos Greed
  163, // Charge of the Light Brigade
  164, // Charm of Shabti
  165, // Chicken Game
  166, // Chimeratech Fortress Dragon
  167, // Chimeratech Megafleet Dragon
  168, // Chimeratech Overdragon
  169, // Chimeratech Rampage Dragon
  170, // Chrysalis Chicky
  171, // Chrysalis Dolphin
  172, // Chrysalis Mole
  173, // Chrysalis Pantail
  174, // Chrysalis Pinny
  175, // Clear Vice Dragon
  176, // Clock Tower Prison
  177, // Cocoon Party
  178, // Cocoon Rebirth
  179, // Coffin Seller
  180, // Cold Wave
  181, // Colossal Fighter
  182, // Colosseum - Cage of the Gladiator Beasts
  183, // Confiscation
  184, // Contact
  185, // Continuous Destruction Punch
  186, // Convert Contact
  187, // Copycat
  188, // Coral Dragon
  189, // Cost Down
  190, // Court of Justice
  191, // Creature Swap
  192, // Crimson Blader
  193, // Cross Keeper
  194, // Cross-Dimensional Duel
  195, // Cup of Ace
  196, // Cure Mermaid
  197, // Curse Of Darkness
  198, // Cyber Barrier Dragon
  199, // Cyber Dragon
  200, // Cyber Dragon Infinity
  201, // Cyber Eltanin
  202, // Cyber End Dragon
  203, // Cyber Kirin
  204, // Cyber Laser Dragon
  205, // Cyber Phoenix
  206, // Cyber Twin Dragon
  207, // Cyber Valley
  208, // Cybernetic Fusion Support
  209, // Cybernetic Magician
  210, // Cybernetic Zone
  211, // D - Burst
  212, // D - Force
  213, // D - Tactics
  214, // D - Time
  215, // D.D. Warrior
  216, // Damage = Reptile
  217, // Damage = Reptile
  218, // Damage Polarizer
  219, // Dancing Fairy
  220, // Dark Armed Dragon
  221, // Dark Blade the Dragon Knight
  222, // Dark Calling
  223, // Dark City at Midnight
  224, // Dark Contact
  225, // Dark Driceratops
  226, // Dark Dust Spirit
  227, // Dark End Dragon
  228, // Dark Fusion
  229, // Dark Grepher
  230, // Dark Horus
  231, // Dark Magic Attack
  232, // Dark Magic Curtain
  233, // Dark Magic Inheritance
  234, // Dark Magic Veil
  235, // Dark Magical Circle
  236, // Dark Magical Circle
  237, // Dark Magician Girl the Dragon Knight
  238, // Dark Magician Girl the Magician's Apprentice
  239, // Dark Magician of Chaos
  240, // Dark Magician the Dragon Knight
  241, // Dark Renewal
  242, // Dark Room Of Nightmare
  243, // Dark Snake Syndrome
  244, // Dark Strike Fighter
  245, // Darkblaze Dragon
  246, // Darklord Desire
  247, // Darklord Marie
  248, // Darklord Nurse Reficule
  249, // Darkness Neosphere
  250, // De-Fusion
  251, // De-Synchro
  252, // Deck Destruction Virus
  253, // Decoy Dragon
  254, // Dedication through Light and Darkness
  255, // Deep Sea Diva
  256, // Deep-Eyes White Dragon
  257, // Delinquent Duo
  258, // Demise, King of Armageddon
  259, // Des Counterblow
  260, // Des Kangaroo
  261, // Des Koala
  262, // Despair from the Dark
  263, // Destiny Draw
  264, // Destiny End Dragoon
  265, // Destiny HERO - Captain Tenacious
  266, // Destiny HERO - Dasher
  267, // Destiny HERO - Defender
  268, // Destiny HERO - Diamond Dude
  269, // Destiny HERO - Disk Commander
  270, // Destiny HERO - Dogma
  271, // Destiny HERO - Doom Lord
  272, // Destiny HERO - Double Dude
  273, // Destiny HERO - Drawhand
  274, // Destiny HERO - Dread Servant
  275, // Destiny HERO - Dreadmaster
  276, // Destiny HERO - Dreamer
  277, // Destiny HERO - Dynatag
  278, // Destiny HERO - Fear Monger
  279, // Destiny HERO - Malicious
  280, // Destiny HERO - Plasma
  281, // Dice Jar
  282, // Different Dimension Capsule
  283, // Diffusion Wave-Motion
  284, // Dimension Fusion
  285, // Divine Sanctuary
  286, // Divine Serpent Geh
  287, // Diviner of the Herald
  288, // Doctor D
  289, // Don Zaloog
  290, // Doom Virus Dragon
  291, // Doppelganger
  292, // Double Coston
  293, // Double Cyclone
  294, // Double Spell
  295, // Double Summon
  296, // Double Tool C&D
  297, // Dragon Ravine
  298, // Dragon Shrine
  299, // Dragon Spirit of White
  300, // Dragon's Mirror
  301, // Dragon's Rage
  302, // Drain Time
  303, // Draining Shield
  304, // Dramatic Rescue
  305, // Dried Winds
  306, // Drillago
  307, // Drop Off
  308, // Dust Tornado
  309, // E - Emergency Call
  310, // Ebon Illusion Magician
  311, // Ebon Magician Curran
  312, // Ectoplasmer
  313, // Ehren, Lightsworn Monk
  314, // El Shaddoll Anoyatyllis
  315, // El Shaddoll Construct
  316, // El Shaddoll Fusion
  317, // El Shaddoll Grysta
  318, // El Shaddoll Shekhinaga
  319, // El Shaddoll Wendigo
  320, // El Shaddoll Winda
  321, // Elder Entity Norden
  322, // Elemental HERO Absolute Zero
  323, // Elemental HERO Air Neos
  324, // Elemental HERO Aqua Neos
  325, // Elemental HERO Avian
  326, // Elemental HERO Bladedge
  327, // Elemental HERO Blazeman
  328, // Elemental HERO Bubbleman
  329, // Elemental HERO Burstinatrix
  330, // Elemental HERO Captain Gold
  331, // Elemental HERO Chaos Neos
  332, // Elemental HERO Clayman
  333, // Elemental HERO Dark Neos
  334, // Elemental HERO Electrum
  335, // Elemental HERO Escuridao
  336, // Elemental HERO Flame Wingman
  337, // Elemental HERO Flare Neos
  338, // Elemental HERO Flash
  339, // Elemental HERO Gaia
  340, // Elemental HERO Glow Neos
  341, // Elemental HERO Grand Neos
  342, // Elemental HERO Great Tornado
  343, // Elemental HERO Heat
  344, // Elemental HERO Ice Edge
  345, // Elemental HERO Inferno
  346, // Elemental HERO Knospe
  347, // Elemental HERO Lady Heat
  348, // Elemental HERO Magma Neos
  349, // Elemental HERO Mariner
  350, // Elemental HERO Mudballman
  351, // Elemental HERO Nebula Neos
  352, // Elemental HERO Necroid Shaman
  353, // Elemental HERO Necroshade
  354, // Elemental HERO Neos
  355, // Elemental HERO Neos Alius
  356, // Elemental HERO Ocean
  357, // Elemental HERO Phoenix Enforcer
  358, // Elemental HERO Plasma Vice
  359, // Elemental HERO Poison Rose
  360, // Elemental HERO Rampart Blaster
  361, // Elemental HERO Shining Flare Wingman
  362, // Elemental HERO Shining Phoenix Enforcer
  363, // Elemental HERO Sparkman
  364, // Elemental HERO Steam Healer
  365, // Elemental HERO Storm Neos
  366, // Elemental HERO Stratos
  367, // Elemental HERO Tempest
  368, // Elemental HERO Terra Firma
  369, // Elemental HERO The Shining
  370, // Elemental HERO Thunder Giant
  371, // Elemental HERO Voltic
  372, // Elemental HERO Wild Wingman
  373, // Elemental HERO Wildedge
  374, // Elemental HERO Wildheart
  375, // Elemental HERO Woodsman
  376, // Emergency Provisions
  377, // End of the World
  378, // Enraged Battle Ox
  379, // Eternal Soul
  380, // Evil Dragon Ananta
  381, // Evil HERO Dark Gaia
  382, // Evil HERO Infernal Gainer
  383, // Evil HERO Infernal Prodigy
  384, // Evil HERO Infernal Sniper
  385, // Evil HERO Inferno Wing
  386, // Evil HERO Lightning Golem
  387, // Evil HERO Malicious Edge
  388, // Evil HERO Malicious Fiend
  389, // Evil HERO Wild Cyclone
  390, // Evolzar Dolkka
  391, // Exchange
  392, // Exchange of the Spirit
  393, // Exodius the Ultimate Forbidden Lord
  394, // Factory of 100 Machines
  395, // Fairy Box
  396, // Familiar Knight
  397, // Fatal Abacus
  398, // Felgrand Dragon
  399, // Felis, Lightsworn Archer
  400, // Fenrir
  401, // Field Barrier
  402, // Fields Sanctuary
  403, // Final Countdown
  404, // Fire Princess
  405, // Fires of Doomsday
  406, // Flame Ruler
  407, // Fog King
  408, // Forbidden Chalice
  409, // Forbidden Dress
  410, // Forbidden Lance
  411, // Forced Requisition
  412, // Forgotten Temple of the Deep
  413, // Formula Synchron
  414, // Fossil Excavation
  415, // Fusilier Dragon, the Dual-Mode Beast
  416, // Fusion Gate
  417, // Fusion Recovery
  418, // Fusion Sage
  419, // Future Fusion
  420, // Gadget Box
  421, // Gagagigo the Risen
  422, // Gameciel, the Sea Turtle Kaiju
  423, // Garoth, Lightsworn Warrior
  424, // Geartown
  425, // Ghost Knight of Jackal
  426, // Gift Card
  427, // Gift Of The Mystical Elf
  428, // Gilasaurus
  429, // Gladiator Beast Alexander
  430, // Gladiator Beast Andabata
  431, // Gladiator Beast Andal
  432, // Gladiator Beast Attorix
  433, // Gladiator Beast Augustus
  434, // Gladiator Beast Bestiari
  435, // Gladiator Beast Darius
  436, // Gladiator Beast Dimacari
  437, // Gladiator Beast Equeste
  438, // Gladiator Beast Essedarii
  439, // Gladiator Beast Gaiodiaz
  440, // Gladiator Beast Gyzarus
  441, // Gladiator Beast Heraklinos
  442, // Gladiator Beast Hoplomus
  443, // Gladiator Beast Laquari
  444, // Gladiator Beast Murmillo
  445, // Gladiator Beast Nerokius
  446, // Gladiator Beast Noxious
  447, // Gladiator Beast Octavius
  448, // Gladiator Beast Retiari
  449, // Gladiator Beast Sagittarii
  450, // Gladiator Beast Samnite
  451, // Gladiator Beast Secutor
  452, // Gladiator Beast Spartacus
  453, // Gladiator Beast Torax
  454, // Gladiator Beast Tygerius
  455, // Gladiator Beast War Chariot
  456, // Gladiator Beast's Battle Archfiend Shield
  457, // Gladiator Beast's Battle Gladius
  458, // Gladiator Beast's Battle Halberd
  459, // Gladiator Beast's Battle Manica
  460, // Gladiator Proving Ground
  461, // Glorious Illusion
  462, // Goblin King
  463, // Goblin Thief
  464, // Goddess Bow
  465, // Golden Homunculus
  466, // Gorz the Emissary of Darkness
  467, // Goyo Guardian
  468, // Graceful Charity
  469, // Graceful Dice
  470, // Gragonith, Lightsworn Dragon
  471, // Granadora
  472, // Grand Convergence
  473, // Granmarg the Rock Monarch
  474, // Gravekeeper's Cannonholder
  475, // Gravekeeper's Chief
  476, // Gravekeeper's Commandant
  477, // Gravekeeper's Curse
  478, // Gravekeeper's Descendant
  479, // Gravekeeper's Guard
  480, // Gravekeeper's Inscription
  481, // Gravekeeper's Priestess
  482, // Gravekeeper's Recruiter
  483, // Gravekeeper's Servant
  484, // Gravekeeper's Shaman
  485, // Gravekeeper's Spear Soldier
  486, // Gravekeeper's Spy
  487, // Gravekeeper's Stele
  488, // Gravekeeper's Trap
  489, // Gravekeeper's Vassal
  490, // Gravekeeper's Visionary
  491, // Gravekeeper's Watcher
  492, // Gravity Bind
  493, // Great Maju Garzett
  494, // Great Poseidon Beetle
  495, // Green Baboon, Defender of the Forest
  496, // Green Gadget
  497, // Gren Maju Da Eiza
  498, // Grinder Golem
  499, // Ground Collapse
  500, // Guardian Angel Joan
  501, // Guardian Eatos
  502, // Guardian Treasure
  503, // Gungnir, Dragon of the Ice Barrier
  504, // Gyaku-Gire Panda
  505, // H - Heated Heart
  506, // Half Counter
  507, // Hamon, Lord of Striking Thunder
  508, // Harpie Channeler
  509, // Harpie Dancer
  510, // Harpie Harpist
  511, // Harpie Lady 1
  512, // Harpie Lady 2
  513, // Harpie Lady 3
  514, // Harpie Queen
  515, // Harpie's Pet Phantasmal Dragon
  516, // Harpies' Hunting Ground
  517, // Hayabusa Knight
  518, // Hecatrice
  519, // Helios - The Primordial Sun
  520, // Helios Duo Megistus
  521, // Helios Trice Megistus
  522, // Herald of Creation
  523, // Herald of Perfection
  524, // Herald of the Arc Light
  525, // Herald of Ultimateness
  526, // Herald of Ultimateness
  527, // Hero Flash!!
  528, // Hero Kid
  529, // Holactie the Creator of Light
  530, // Honest
  531, // Horus the Black Flame Dragon LV4
  532, // Horus the Black Flame Dragon LV6
  533, // Horus the Black Flame Dragon LV8
  534, // Humid Winds
  535, // Hunting Instinct
  536, // Hyper Hammerhead
  537, // Hysteric Party
  538, // Hysteric Sign
  539, // Icarus Attack
  540, // Imperial Order
  541, // Infected Mail
  542, // Inferno Fire Blast
  543, // Inferno Tempest
  544, // Insect Imitation
  545, // Instant Fusion
  546, // Instant Neo Space
  547, // Invader of the Throne
  548, // Iofiel
  549, // Ipiria
  550, // Jain, Lightsworn Paladin
  551, // Jar of Greed
  552, // Jar Robber
  553, // Jenis, Lightsworn Mender
  554, // Jowgen the Spiritualist
  555, // Jowls of Dark Demise
  556, // Judgment Dragon
  557, // Junk Synchron
  558, // Junk Warrior
  559, // Just Deserts
  560, // KA-2 Des Scissors
  561, // Kaibaman
  562, // Kaiser Colosseum
  563, // Kaiser Glider
  564, // King Dragun
  565, // King of the Swamp
  566, // King Tiger Wanghu
  567, // Kishido Spirit
  568, // Knight of Pentacles
  569, // Knight's Title
  570, // Kuraz the Light Monarch
  571, // Kuribandit
  572, // Lady of D.
  573, // Last Turn
  574, // Legendary Flame Lord
  575, // Lekunga
  576, // Lemuria, the Forgotten City
  577, // Lesser Fiend
  578, // Level Eater
  579, // Level Limit - Area A
  580, // Level Limit Area B
  581, // Level Tuning
  582, // Levia Dragon Daedalus
  583, // Leviair the Sea Dragon
  584, // Life Stream Dragon
  585, // Light and Darkness Dragon
  586, // Light Barrier
  587, // Light End Dragon
  588, // Light Force
  589, // Light of Destruction
  590, // Light Spiral
  591, // Lightning Warrior
  592, // Lightray Daedalus
  593, // Lightray Gearfried
  594, // Lightserpent
  595, // Lightsworn Barrier
  596, // Lightsworn Sabre
  597, // Lightsworn Sanctuary
  598, // Limiter Removal
  599, // Lonefire Blossom
  600, // Lumina, Lightsworn Summoner
  601, // Luster Dragon
  602, // Lyla, Lightsworn Sorceress
  603, // Lyrilusc - Independent Nightingale
  604, // Ma'at
  605, // Macro Cosmos
  606, // Mad Sword Beast
  607, // Mage Power
  608, // Magic Cylinder
  609, // Magic Jammer
  610, // Magical Arm Shield
  611, // Magical Dimension
  612, // Magical Hats
  613, // Magical Marionette
  614, // Magical Merchant
  615, // Magical Plant Mandragola
  616, // Magical Scientist
  617, // Magical Stone Excavation
  618, // Magician Navigation
  619, // Magician of Dark Illusion
  620, // Magician's Circle
  621, // Magician's Robe
  622, // Magician's Rod
  623, // Magician's Valkyria
  624, // Magna Drago
  625, // Majestic Mech - Goryu
  626, // Maju Garzett
  627, // Man-Thro-Thro
  628, // Manju of the Ten Thousand Hands
  629, // Marauding Captain
  630, // Marshmallon
  631, // Maryokutai
  632, // Mask of Dispel
  633, // Mask of Restrict
  634, // Mask of the Accursed
  635, // Master Hyperion
  636, // Mataza the Zapper
  637, // Mausoleum of the Emperor
  638, // Maxx C
  639, // Mazera DeVille
  640, // Mefist The Infernal General
  641, // Mermaid Knight
  642, // Metamorphosis
  643, // Meteor of Destruction
  644, // Meteorain
  645, // Mezuki
  646, // Michael, the Arch-Lightsworn
  647, // Mighty Angel Virch
  648, // Minerva, Lightsworn Maiden
  649, // Minerva, the Exalted Lightsworn
  650, // Miracle Contact
  651, // Miracle Fusion
  652, // Mirage Dragon
  653, // Mirage of Nightmare
  654, // Mirror Force
  655, // Mirror Wall
  656, // Mobius the Frost Monarch
  657, // Moister Creature
  658, // Molten Zombie
  659, // Molting Escape
  660, // Monster Gate
  661, // Monster Recovery
  662, // Montage Dragon
  663, // Moon Token
  664, // Morale Boost
  665, // Moray of Greed
  666, // Morphtronic Accelerator
  667, // Morphtronic Bind
  668, // Morphtronic Boarden
  669, // Morphtronic Boomboxen
  670, // Morphtronic Cameran
  671, // Morphtronic Celfon
  672, // Morphtronic Clocken
  673, // Morphtronic Converter
  674, // Morphtronic Cord
  675, // Morphtronic Datatron
  676, // Morphtronic Earfon
  677, // Morphtronic Engine
  678, // Morphtronic Forcefield
  679, // Morphtronic Impact Return
  680, // Morphtronic Lantron
  681, // Morphtronic Magnen
  682, // Morphtronic Magnen Bar
  683, // Morphtronic Map
  684, // Morphtronic Mix-up
  685, // Morphtronic Monitron
  686, // Morphtronic Radion
  687, // Morphtronic Remoten
  688, // Morphtronic Repair Unit
  689, // Morphtronic Rusty Engine
  690, // Morphtronic Scannen
  691, // Morphtronic Scopen
  692, // Morphtronic Slingen
  693, // Morphtronic Smartfon
  694, // Morphtronic Staplen
  695, // Morphtronic Telefon
  696, // Morphtronic Vacuumen
  697, // Morphtronic Videon
  698, // Mucus Yolk
  699, // Mystic Mine
  700, // Mystical Shine Ball
  701, // Mystical Space Typhoon
  702, // Mystik Wok
  703, // Naturia Beast
  704, // Necroface
  705, // Necrovalley
  706, // Needle Burrower
  707, // Needle Wall
  708, // Negate Attack
  709, // Negative Energy
  710, // Neo Space
  711, // Neo Space Connector
  712, // Neo-Spacian Air Hummingbird
  713, // Neo-Spacian Aqua Dolphin
  714, // Neo-Spacian Dark Panther
  715, // Neo-Spacian Flare Scarab
  716, // Neo-Spacian Glow Moss
  717, // Neo-Spacian Grand Mole
  718, // Neos Wiseman
  719, // Nephe Shaddoll Fusion
  720, // Neutron Blast
  721, // NEX
  722, // NEXT
  723, // Nightmare Horse
  724, // Nightmare Wheel
  725, // Nitro Warrior
  726, // Number 39: Utopia
  727, // Numinous Healer
  728, // O - Oversoul
  729, // Obliterate!!! Blaze
  730, // Obnoxious Celtic Guardian
  731, // Ocean Dragon Lord - Neo-Daedalus
  732, // Offering to the Snake Deity
  733, // Oil
  734, // Ojama King
  735, // Ojama Trio
  736, // One Day of Peace
  737, // Oshaleon
  738, // Over Destiny
  739, // Overflowing Treasure
  740, // Overload Fusion
  741, // Painful Choice
  742, // Paladin Of White Dragon
  743, // Pandemonium
  744, // Parallel World Fusion
  745, // Pentacle of Ace
  746, // Peten The Dark Clown
  747, // Photon Generator Unit
  748, // Piranha Army
  749, // Poison of the Old Man
  750, // Polymerization
  751, // Poseidra, the Atlantean Dragon
  752, // Possessed Dark Soul
  753, // Pot of Avarice
  754, // Power Bond
  755, // Power Filter
  756, // Power Tool Dragon
  757, // Precious Cards From Beyond
  758, // Premature Burial
  759, // Prophecy
  760, // Protector of the Sanctuary
  761, // Proto-Cyber Dragon
  762, // Pseudo Space
  763, // Pyramid of Light
  764, // Queen's Pawn
  765, // Quintet Magician
  766, // R - Righteous Justice
  767, // Raiden, Hand of the Lightsworn
  768, // Raigeki Break
  769, // Rain of Mercy
  770, // Rainbow Dark Dragon
  771, // Rare Metal Dragon
  772, // Raregold Armor
  773, // Raviel, Lord of Phantasms
  774, // Realm of Light
  775, // Reaper on the Nightmare
  776, // Reaper Scythe - Dreadscythe
  777, // Reasoning
  778, // Reckless Greed
  779, // Red Dragon Archfiend
  780, // Red Gadget
  781, // Red Reboot
  782, // Red-Eyes Darkness Metal Dragon
  783, // Red-Eyes Transmigration
  784, // Relay Soul
  785, // Reload
  786, // Reptilianne Gardna
  787, // Reptilianne Gorgon
  788, // Reptilianne Hydra
  789, // Reptilianne Medusa
  790, // Reptilianne Naga
  791, // Reptilianne Poison
  792, // Reptilianne Rage
  793, // Reptilianne Scylla
  794, // Reptilianne Servant
  795, // Reptilianne Spawn
  796, // Reptilianne Vaskii
  797, // Reptilianne Viper
  798, // Rescue Cat
  799, // Rescue Rabbit
  800, // Return of the Dragon Lords
  801, // Reversal of Fate
  802, // Reverse of Reverse
  803, // Ring of Destruction
  804, // Rinyan, Lightsworn Rogue
  805, // Riryoku
  806, // Rite of Spirit
  807, // Rivalry of Warlords
  808, // Road Warrior
  809, // Robbin' Goblin
  810, // Robbin' Zombie
  811, // Rocket Hermos Cannon
  812, // Rope of Life
  813, // Royal Decree
  814, // Royal Knight
  815, // Royal Magical Library
  816, // Royal Tribute
  817, // Ryko, Lightsworn Hunter
  818, // Ryu-Kishin Clown
  819, // Sage's Stone
  820, // Salvage
  821, // Sasuke Samurai
  822, // Sasuke Samurai #2
  823, // Sasuke Samurai #3
  824, // Scapegoat
  825, // Scrap-Iron Scarecrow
  826, // Seal of Orichalcos
  827, // Second Coin Toss
  828, // Secret Barrel
  829, // Secret Village of the Spellcasters
  830, // Self-Destruct Button
  831, // Seraphim Blaster
  832, // Servant of Catabolism
  833, // Seven Tools of the Bandit
  834, // Shaddoll Beast
  835, // Shaddoll Core
  836, // Shaddoll Dragon
  837, // Shaddoll Falco
  838, // Shaddoll Fusion
  839, // Shaddoll Hedgehog
  840, // Shaddoll Hound
  841, // Shaddoll Schism
  842, // Shaddoll Squamata
  843, // Shard of Greed
  844, // Share the Pain
  845, // Shatiel
  846, // Shield And Sword
  847, // Shire, Lightsworn Spirit
  848, // Silent Magician LV4
  849, // Silent Magician LV8
  850, // Silent Swordsman LV3
  851, // Silent Swordsman LV5
  852, // Silent Swordsman LV7
  853, // Silver's Cry
  854, // Sixth Sense
  855, // Skill Drain
  856, // Skilled Dark Magician
  857, // Skilled White Magician
  858, // Skull Invitation
  859, // Skyscraper
  860, // Skyscraper 2 - Hero City
  861, // Snake Rain
  862, // Snake Whistle
  863, // Solar Flare Dragon
  864, // Solar Ray
  865, // Solar Recharge
  866, // Solemn Judgment
  867, // Solemn Wishes
  868, // Sorcerer of Dark Magic
  869, // Soul Exchange
  870, // Soul Levy
  871, // Soul Taker
  872, // Soul-Absorbing Bone Tower
  873, // Spark Blaster
  874, // Spear Dragon
  875, // Spell Absorption
  876, // Spell Canceller
  877, // Spell Chronicle
  878, // Spell Economics
  879, // Spell Gear
  880, // Spell Striker
  881, // Sphinx Teleia
  882, // Spined Gillman
  883, // Spirit Caller
  884, // Spirit of the Breeze
  885, // Spirit of the Pot of Greed
  886, // Spirit Reaper
  887, // Spirit Ryu
  888, // St Joan
  889, // Stardust Dragon
  890, // Statue of the Wicked
  891, // Staunch Defender
  892, // Stealth Bird
  893, // Stray Lambs
  894, // Stronghold the Moving Fortress
  895, // Substitoad
  896, // Suit of Sword X
  897, // Summoner Monk
  898, // Summoner of Illusions
  899, // Super Polymerization
  900, // Supreme King's Castle
  901, // Surface
  902, // Swift Gaia The Fierce Knight
  903, // T.G. Hyper Librarian
  904, // Tatsunoko
  905, // Terraforming
  906, // Terrorking Salmon
  907, // Tethys, Goddess of Light
  908, // That Grass Looks Greener
  909, // The A. Forces
  910, // The Agent Of Creation - Venus
  911, // The Agent of Destruction - Venus
  912, // The Agent of Entropy - Uranus
  913, // The Agent of Force - Mars
  914, // The Agent of Judgment - Saturn
  915, // The Agent of Miracles - Jupiter
  916, // The Agent of Mystery - Earth
  917, // The Agent of Wisdom - Mercury
  918, // The Big Saturn
  919, // The Blazing Mars
  920, // The Calculator
  921, // The Claw of Hermos
  922, // The Creator
  923, // The Creator Incarnate
  924, // The Dark Door
  925, // The Dark Magicians
  926, // The Despair Uranus
  927, // The Eye of Timaeus
  928, // The Fang of Critias
  929, // The Flute of Summoning Dragon
  930, // The Forceful Sentry
  931, // The Grand Jupiter
  932, // The Law of the Normal
  933, // The Legendary Exodia Incarnate
  934, // The Melody of Awakening Dragon
  935, // The Sacred Waters in the Sky
  936, // The Sanctuary in the Sky
  937, // The Shallow Grave
  938, // The Splendid Venus
  939, // The Suppression Pluto
  940, // The Supremacy Sun
  941, // The Thing in the Crater
  942, // The Tricky
  943, // The Tripper Mercury
  944, // The Tyrant Neptune
  945, // The White Stone of Ancients
  946, // The White Stone of Legend
  947, // The Wicked Avatar
  948, // The Wicked Dreadroot
  949, // The Wicked Eraser
  950, // Theban Nightmare
  951, // Theinen the Great Sphinx
  952, // Thestalos the Firestorm Monarch
  953, // Thousand Energy
  954, // Thousand Knives
  955, // Thumbs Down
  956, // Thunder Crash
  957, // Thunder End Dragon
  958, // Time Seal
  959, // Tiny Angel
  960, // Toadally Awesome
  961, // Tohushaddoll Grysta
  962, // Toll
  963, // Toon World
  964, // Tornado Bird
  965, // Tornado Wall
  966, // Torpedo Fish
  967, // Tour of Doom
  968, // Trade-In
  969, // Trap Dustshoot
  970, // Treeborn Frog
  971, // Triangle Ecstasy Spark
  972, // Triangle Power
  973, // Tribute Doll
  974, // Trishula, Dragon of the Ice Barrier
  975, // Trojan Gladiator Beast
  976, // Troop Dragon
  977, // Tualatin
  978, // Tuningware
  979, // Turbo Booster
  980, // Turbo Cannon
  981, // Turbo Rocket
  982, // Turbo Synchron
  983, // Twilight Twin Dragons
  984, // Twin Swords of Flashing Light - Tryce
  985, // Twister
  986, // Tyranno Infinity
  987, // Tyrant Dragon
  988, // Ultimate Ancient Gear Golem
  989, // Ultimate Conductor Tyranno
  990, // Ultimate Obedient Fiend
  991, // Ultimate Offering
  992, // Ultimate Tyranno
  993, // United We Stand
  994, // Unstable Evolution
  995, // Upstart Goblin
  996, // Urgent Tuning
  997, // Uria, Lord of Searing Flames
  998, // Valhalla, Hall of the Fallen
  999, // Vampire Baby
  1000, // Vanquishing Light
  1001, // Vengeful Bog Spirit
  1002, // Vennominaga the Deity of Poisonous Snakes
  1003, // Vennominon the King of Poisonous Snakes
  1004, // Venom Boa
  1005, // Venom Burn
  1006, // Venom Cobra
  1007, // Venom Serpent
  1008, // Venom Shot
  1009, // Venom Snake
  1010, // Venom Swamp
  1011, // Victoria
  1012, // Viper's Rebirth
  1013, // Vision HERO Adoration
  1014, // Vision HERO Trinity
  1015, // Vision HERO Vyon
  1016, // Wall of Revealing Light
  1017, // Warm Worm
  1018, // Warrior of Atlantis
  1019, // Warrior of Zera
  1020, // Watapon
  1021, // Water Hazard
  1022, // Wave Motion Cannon
  1023, // Weapon Change
  1024, // Weather Report
  1025, // Wetlands
  1026, // White Dragon Ritual
  1027, // White Magician Pikeru
  1028, // White-Horned Dragon
  1029, // Wild Nature's Release
  1030, // World Suppression
  1031, // Wroughtweiler
  1032, // Wulf, Lightsworn Beast
  1033, // X-Saber Airbellum
  1034, // Yamorimori
  1035, // Yata-Garasu
  1036, // Yellow Gadget
  1037, // Yowie
  1038, // Yubel
  1039, // Yubel - Terror Incarnate
  1040, // Yubel - The Ultimate Nightmare
  1041, // Zaborg the Thunder Monarch
  1042, // Zeradias, Herald of Heaven
  1043, // Zeriel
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
    return (u8 *)sCardOfDemiseSortName;
  if (cardId == 0x0327)
    return (u8 *)sCardOfSanctitySortName;
  if (cardId == 0x0328)
    return (u8 *)sShieldAndSwordSortName;
  if (cardId == 0x0329)
    return (u8 *)sBlueEyesChaosMaxDragonSortName;
  if (cardId == 0x032A)
    return (u8 *)sChainEnergySortName;
  if (cardId == 0x032B)
    return (u8 *)sSpellCancellerSortName;
  if (cardId == 0x032C)
    return (u8 *)sExchangeSortName;
  if (cardId == 0x032D)
    return (u8 *)sCopycatSortName;
  if (cardId == 0x032E)
    return (u8 *)sMagePowerSortName;
  if (cardId == 0x032F)
    return (u8 *)sKaibamanSortName;
  if (cardId == 0x0330)
    return (u8 *)sUltimateOfferingSortName;
  if (cardId == 0x0331)
    return (u8 *)sUnitedWeStandSortName;
  if (cardId == 0x0332)
    return (u8 *)sWaveMotionCannonSortName;
  if (cardId == 0x0333)
    return (u8 *)sStJoanSortName;
  if (cardId == 0x0334)
    return (u8 *)sPyramidOfLightSortName;
  if (cardId == 0x0335)
    return (u8 *)sSoulExchangeSortName;
  if (cardId == 0x0336)
    return (u8 *)sMysticalSpaceTyphoonSortName;
  if (cardId == 0x0337)
    return (u8 *)sRareMetalDragonSortName;
  if (cardId == 0x0338)
    return (u8 *)sDoubleSummonSortName;
  if (cardId == 0x0339)
    return (u8 *)sObnoxiousCelticGuardianSortName;
  if (cardId == 0x033A)
    return (u8 *)sMaskOfRestrictSortName;
  if (cardId == 0x033B)
    return (u8 *)sFairyBoxSortName;
  if (cardId == 0x033C)
    return (u8 *)sCostDownSortName;
  if (cardId == 0x033D)
    return (u8 *)sAncientRulesSortName;
  if (cardId == 0x033E)
    return (u8 *)sMagicJammerSortName;
  if (cardId == 0x033F)
    return (u8 *)sSealOfOrichalcosSortName;
  if (cardId == 0x0340)
    return (u8 *)sFamiliarKnightSortName;
  if (cardId == 0x0341)
    return (u8 *)sRiryokuSortName;
  if (cardId == 0x0342)
    return (u8 *)sSpearDragonSortName;
  if (cardId == 0x0343)
    return (u8 *)sSagesStoneSortName;
  if (cardId == 0x0344)
    return (u8 *)sBowganianSortName;
  if (cardId == 0x0345)
    return (u8 *)sDarkMagicCurtainSortName;
  if (cardId == 0x0346)
    return (u8 *)sCatsEarTribeSortName;
  if (cardId == 0x0347)
    return (u8 *)sCureMermaidSortName;
  if (cardId == 0x0348)
    return (u8 *)sDesKoalaSortName;
  if (cardId == 0x0349)
    return (u8 *)sSkillDrainSortName;
  if (cardId == 0x034A)
    return (u8 *)sGuardianTreasureSortName;
  if (cardId == 0x034B)
    return (u8 *)sJarOfGreedSortName;
  if (cardId == 0x034C)
    return (u8 *)sMadSwordBeastSortName;
  if (cardId == 0x034D)
    return (u8 *)sOjamaTrioSortName;
  if (cardId == 0x034E)
    return (u8 *)sLusterDragonSortName;
  if (cardId == 0x034F)
    return (u8 *)sMysticalShineBallSortName;
  if (cardId == 0x0350)
    return (u8 *)sGoblinThiefSortName;
  if (cardId == 0x0351)
    return (u8 *)sHayabusaKnightSortName;
  if (cardId == 0x0352)
    return (u8 *)sMagicCylinderSortName;
  if (cardId == 0x0353)
    return (u8 *)sBlockAttackSortName;
  if (cardId == 0x0354)
    return (u8 *)sDelinquentDuoSortName;
  if (cardId == 0x0355)
    return (u8 *)sDrainingShieldSortName;
  if (cardId == 0x0356)
    return (u8 *)sMeteorOfDestructionSortName;
  if (cardId == 0x0357)
    return (u8 *)sTollSortName;
  if (cardId == 0x0358)
    return (u8 *)sRainOfMercySortName;
  if (cardId == 0x0359)
    return (u8 *)sSolarFlareDragonSortName;
  if (cardId == 0x035A)
    return (u8 *)sYataGarasuSortName;
  if (cardId == 0x035B)
    return (u8 *)sUpstartGoblinSortName;
  if (cardId == 0x035C)
    return (u8 *)sNegateAttackSortName;
  if (cardId == 0x035D)
    return (u8 *)sReloadSortName;
  if (cardId == 0x035E)
    return (u8 *)sMaraudingCaptainSortName;
  if (cardId == 0x035F)
    return (u8 *)sSecretBarrelSortName;
  if (cardId == 0x0360)
    return (u8 *)sRobbinGoblinSortName;
  if (cardId == 0x0361)
    return (u8 *)sRobbinZombieSortName;
  if (cardId == 0x0362)
    return (u8 *)sCallOfTheHauntedSortName;
  if (cardId == 0x0363)
    return (u8 *)sKaiserGliderSortName;
  if (cardId == 0x0364)
    return (u8 *)sPiranhaArmySortName;
  if (cardId == 0x0365)
    return (u8 *)sMoisterCreatureSortName;
  if (cardId == 0x0366)
    return (u8 *)sWhiteMagicianPikeruSortName;
  if (cardId == 0x0367)
    return (u8 *)sEbonMagicianCurranSortName;
  if (cardId == 0x0368)
    return (u8 *)sWeatherReportSortName;
  if (cardId == 0x0369)
    return (u8 *)sWarriorOfZeraSortName;
  if (cardId == 0x036A)
    return (u8 *)sTimeSealSortName;
  if (cardId == 0x036B)
    return (u8 *)sThousandEnergySortName;
  if (cardId == 0x036C)
    return (u8 *)sTheDarkDoorSortName;
  if (cardId == 0x036D)
    return (u8 *)sSwiftGaiaTheFierceKnightSortName;
  if (cardId == 0x036E)
    return (u8 *)sSelfDestructButtonSortName;
  if (cardId == 0x036F)
    return (u8 *)sSkullInvitationSortName;
  if (cardId == 0x0370)
    return (u8 *)sNightmareHorseSortName;
  if (cardId == 0x0371)
    return (u8 *)sVampireBabySortName;
  if (cardId == 0x0372)
    return (u8 *)sTheForcefulSentrySortName;
  if (cardId == 0x0373)
    return (u8 *)sTerrorkingSalmonSortName;
  if (cardId == 0x0374)
    return (u8 *)sSasukeSamuraiSortName;
  if (cardId == 0x0375)
    return (u8 *)sMaryokutaiSortName;
  if (cardId == 0x0376)
    return (u8 *)sMermaidKnightSortName;
  if (cardId == 0x0377)
    return (u8 *)sMefistTheInfernalGeneralSortName;
  if (cardId == 0x0378)
    return (u8 *)sGuardianAngelJoanSortName;
  if (cardId == 0x0379)
    return (u8 *)sPetenTheDarkClownSortName;
  if (cardId == 0x037A)
    return (u8 *)sLimiterRemovalSortName;
  if (cardId == 0x037B)
    return (u8 *)sJustDesertsSortName;
  if (cardId == 0x037C)
    return (u8 *)sGilasaurusSortName;
  if (cardId == 0x037D)
    return (u8 *)sGravityBindSortName;
  if (cardId == 0x037E)
    return (u8 *)sGiftOfTheMysticalElfSortName;
  if (cardId == 0x037F)
    return (u8 *)sRecklessGreedSortName;
  if (cardId == 0x0380)
    return (u8 *)sAirknightParshathSortName;
  if (cardId == 0x0381)
    return (u8 *)sAmphibiousBugrothMk3SortName;
  if (cardId == 0x0382)
    return (u8 *)sBlackTyrannoSortName;
  if (cardId == 0x0383)
    return (u8 *)sTheAgentOfCreationVenusSortName;
  if (cardId == 0x0384)
    return (u8 *)sBlastingTheRuinsSortName;
  if (cardId == 0x0385)
    return (u8 *)sCurseOfDarknessSortName;
  if (cardId == 0x0386)
    return (u8 *)sCoffinSellerSortName;
  if (cardId == 0x0387)
    return (u8 *)sCardDestructionSortName;
  if (cardId == 0x0388)
    return (u8 *)sDarkRoomOfNightmareSortName;
  if (cardId == 0x0389)
    return (u8 *)sDarkDriceratopsSortName;
  if (cardId == 0x038A)
    return (u8 *)sGracefulCharitySortName;
  if (cardId == 0x038B)
    return (u8 *)sGreatMajuGarzettSortName;
  if (cardId == 0x038C)
    return (u8 *)sTrianglePowerSortName;
  if (cardId == 0x038D)
    return (u8 *)sTwinSwordsOfFlashingLightTryceSortName;
  if (cardId == 0x038E)
    return (u8 *)sThousandKnivesSortName;
  if (cardId == 0x038F)
    return (u8 *)sSoulTakerSortName;
  if (cardId == 0x0390)
    return (u8 *)sSolarRaySortName;
  if (cardId == 0x0391)
    return (u8 *)sSolemnWishesSortName;
  if (cardId == 0x0392)
    return (u8 *)sStealthBirdSortName;
  if (cardId == 0x0393)
    return (u8 *)sNeedleBurrowerSortName;
  if (cardId == 0x0394)
    return (u8 *)sKa2DesScissorsSortName;
  if (cardId == 0x0395)
    return (u8 *)sImperialOrderSortName;
  if (cardId == 0x0396)
    return (u8 *)sGrenMajuDaEizaSortName;
  if (cardId == 0x0397)
    return (u8 *)sRoyalDecreeSortName;
  if (cardId == 0x0398)
    return (u8 *)sReaperOnTheNightmareSortName;
  if (cardId == 0x0399)
    return (u8 *)sNegativeEnergySortName;
  if (cardId == 0x039A)
    return (u8 *)sMatazaTheZapperSortName;
  if (cardId == 0x039B)
    return (u8 *)sDoubleCostonSortName;
  if (cardId == 0x039C)
    return (u8 *)sPreciousCardsFromBeyondSortName;
  if (cardId == 0x039D)
    return (u8 *)sTyrantDragonSortName;
  if (cardId == 0x039E)
    return (u8 *)sFinalCountdownSortName;
  if (cardId == 0x039F)
    return (u8 *)sAbsorbingKidFromTheSkySortName;
  if (cardId == 0x03A0)
    return (u8 *)sArsenalBugSortName;
  if (cardId == 0x03A1)
    return (u8 *)sBurningLandSortName;
  if (cardId == 0x03A2)
    return (u8 *)sBattleFootballerSortName;
  if (cardId == 0x03A3)
    return (u8 *)sDancingFairySortName;
  if (cardId == 0x03A4)
    return (u8 *)sSpiritOfTheBreezeSortName;
  if (cardId == 0x03A5)
    return (u8 *)sDropOffSortName;
  if (cardId == 0x03A6)
    return (u8 *)sGoblinKingSortName;
  if (cardId == 0x03A7)
    return (u8 *)sGranadoraSortName;
  if (cardId == 0x03A8)
    return (u8 *)sHyperHammerheadSortName;
  if (cardId == 0x03A9)
    return (u8 *)sGyakuGirePandaSortName;
  if (cardId == 0x03AA)
    return (u8 *)sGracefulDiceSortName;
  if (cardId == 0x03AB)
    return (u8 *)sBerserkGorillaSortName;
  if (cardId == 0x03AC)
    return (u8 *)sChaosGreedSortName;
  if (cardId == 0x03AD)
    return (u8 *)sBookOfMoonSortName;
  if (cardId == 0x03AE)
    return (u8 *)sBurningAlgaeSortName;
  if (cardId == 0x03AF)
    return (u8 *)sDarklordMarieSortName;
  if (cardId == 0x03B0)
    return (u8 *)sFenrirSortName;
  if (cardId == 0x03B1)
    return (u8 *)sMagicalMerchantSortName;
  if (cardId == 0x03B2)
    return (u8 *)sRaregoldArmorSortName;
  if (cardId == 0x03B3)
    return (u8 *)sSpiritReaperSortName;
  if (cardId == 0x03B4)
    return (u8 *)sThunderCrashSortName;
  if (cardId == 0x03B5)
    return (u8 *)sTorpedoFishSortName;
  if (cardId == 0x03B6)
    return (u8 *)sSevenToolsOfTheBanditSortName;
  if (cardId == 0x03B7)
    return (u8 *)sRivalryOfWarlordsSortName;
  if (cardId == 0x03B8)
    return (u8 *)sRingOfDestructionSortName;
  if (cardId == 0x03B9)
    return (u8 *)sSasukeSamurai2SortName;
  if (cardId == 0x03BA)
    return (u8 *)sSasukeSamurai3SortName;
  if (cardId == 0x03BB)
    return (u8 *)sServantOfCatabolismSortName;
  if (cardId == 0x03BC)
    return (u8 *)sManThroTroSortName;
  if (cardId == 0x03BD)
    return (u8 *)sLevelLimitAreaBSortName;
  if (cardId == 0x03BE)
    return (u8 *)sSpiritRyuSortName;
  if (cardId == 0x03BF)
    return (u8 *)sAmazonessTigerSortName;
  if (cardId == 0x03C0)
    return (u8 *)sBlastHeldByATributeSortName;
  if (cardId == 0x03C1)
    return (u8 *)sDDWarriorSortName;
  if (cardId == 0x03C2)
    return (u8 *)sConfiscationSortName;
  if (cardId == 0x03C3)
    return (u8 *)sBreakerTheMagicalWarriorSortName;
  if (cardId == 0x03C4)
    return (u8 *)sDesKangarooSortName;
  if (cardId == 0x03C5)
    return (u8 *)sDrillagoSortName;
  if (cardId == 0x03C6)
    return (u8 *)sDarkSnakeSyndromeSortName;
  if (cardId == 0x03C7)
    return (u8 *)sJarRobberSortName;
  if (cardId == 0x03C8)
    return (u8 *)sGravekeepersServantSortName;
  if (cardId == 0x03C9)
    return (u8 *)sDiceJarSortName;
  if (cardId == 0x03CA)
    return (u8 *)sKnightsTitleSortName;
  if (cardId == 0x03CB)
    return (u8 *)sJowlsOfDarkDemiseSortName;
  if (cardId == 0x03CC)
    return (u8 *)sKishidoSpiritSortName;
  if (cardId == 0x03CD)
    return (u8 *)sPossessedDarkSoulSortName;
  if (cardId == 0x03CE)
    return (u8 *)sRoyalKnightSortName;
  if (cardId == 0x03CF)
    return (u8 *)sTheThingInTheCraterSortName;
  if (cardId == 0x03D0)
    return (u8 *)sCreatureSwapSortName;
  if (cardId == 0x03D1)
    return (u8 *)sLesserFiendSortName;
  if (cardId == 0x03D2)
    return (u8 *)sSpiritOfThePotOfGreedSortName;
  if (cardId == 0x03D3)
    return (u8 *)sZaborgTheThunderMonarchSortName;
  if (cardId == 0x03D4)
    return (u8 *)sBottomlessShiftingSandSortName;
  if (cardId == 0x03D5)
    return (u8 *)sFirePrincessSortName;
  if (cardId == 0x03D6)
    return (u8 *)sInvaderOfTheThroneSortName;
  if (cardId == 0x03D7)
    return (u8 *)sTheFluteOfSummoningDragonSortName;
  if (cardId == 0x03D8)
    return (u8 *)sSpiritCallerSortName;
  if (cardId == 0x03D9)
    return (u8 *)sVengefulBogSpiritSortName;
  if (cardId == 0x03DA)
    return (u8 *)sWallOfRevealingLightSortName;
  if (cardId == 0x03DB)
    return (u8 *)sWorldSuppressionSortName;
  if (cardId == 0x03DC)
    return (u8 *)sRyuKishinClownSortName;
  if (cardId == 0x03DD)
    return (u8 *)sDarkDustSpiritSortName;
  if (cardId == 0x03DE)
    return (u8 *)sGhostKnightOfJackalSortName;
  if (cardId == 0x03DF)
    return (u8 *)sKaiserColosseumSortName;
  if (cardId == 0x03E0)
    return (u8 *)sNightmareWheelSortName;
  if (cardId == 0x03E1)
    return (u8 *)sMirrorWallSortName;
  if (cardId == 0x03E2)
    return (u8 *)sMajuGarzettSortName;
  if (cardId == 0x03E3)
    return (u8 *)sDustTornadoSortName;
  if (cardId == 0x03E4)
    return (u8 *)sEctoplasmerSortName;
  if (cardId == 0x03E5)
    return (u8 *)sLeviaDragonDaedalusSortName;
  if (cardId == 0x03E6)
    return (u8 *)sThebanNightmareSortName;
  if (cardId == 0x03E7)
    return (u8 *)sBigBangShotSortName;
  if (cardId == 0x03E8)
    return (u8 *)sPolymerizationSortName;
  if (cardId == 0x03E9)
    return (u8 *)sCyberDragonSortName;
  if (cardId == 0x03EA)
    return (u8 *)sCyberTwinDragonSortName;
  if (cardId == 0x03EB)
    return (u8 *)sCyberEndDragonSortName;
  if (cardId == 0x03EC)
    return (u8 *)sCaiusTheShadowMonarchSortName;
  if (cardId == 0x03ED)
    return (u8 *)sMobiusTheFrostMonarchSortName;
  if (cardId == 0x03EE)
    return (u8 *)sProtoCyberDragonSortName;
  if (cardId == 0x03EF)
    return (u8 *)sAmazonessArcherSortName;
  if (cardId == 0x03F0)
    return (u8 *)sElementalHeroAvianSortName;
  if (cardId == 0x03F1)
    return (u8 *)sElementalHeroBurstinatrixSortName;
  if (cardId == 0x03F2)
    return (u8 *)sElementalHeroSparkmanSortName;
  if (cardId == 0x03F3)
    return (u8 *)sElementalHeroBubblemanSortName;
  if (cardId == 0x03F4)
    return (u8 *)sElementalHeroWildheartSortName;
  if (cardId == 0x03F5)
    return (u8 *)sElementalHeroBladedgeSortName;
  if (cardId == 0x03F6)
    return (u8 *)sElementalHeroClaymanSortName;
  if (cardId == 0x03F7)
    return (u8 *)sElementalHeroMudballmanSortName;
  if (cardId == 0x03F8)
    return (u8 *)sHarpieLady1SortName;
  if (cardId == 0x03F9)
    return (u8 *)sHarpieLady2SortName;
  if (cardId == 0x03FA)
    return (u8 *)sHarpieLady3SortName;
  if (cardId == 0x03FB)
    return (u8 *)sSpellEconomicsSortName;
  if (cardId == 0x03FC)
    return (u8 *)sTheSanctuaryInTheSkySortName;
  if (cardId == 0x03FD)
    return (u8 *)sMirrorForceSortName;
  if (cardId == 0x03FE)
    return (u8 *)sLevelLimitAreaASortName;
  if (cardId == 0x03FF)
    return (u8 *)sBlueEyesChaosDragonSortName;
  if (cardId == 0x0400)
    return (u8 *)sBlowbackDragonSortName;
  if (cardId == 0x0401)
    return (u8 *)sChaosCommandMagicianSortName;
  if (cardId == 0x0402)
    return (u8 *)sBookOfLifeSortName;
  if (cardId == 0x0403)
    return (u8 *)sBookOfTaiyouSortName;
  if (cardId == 0x0404)
    return (u8 *)sDeFusionSortName;
  if (cardId == 0x0405)
    return (u8 *)sDiffusionWaveMotionSortName;
  if (cardId == 0x0406)
    return (u8 *)sAutonomousActionUnitSortName;
  if (cardId == 0x0407)
    return (u8 *)sElementalHeroRampartBlasterSortName;
  if (cardId == 0x0408)
    return (u8 *)sALegendaryOceanSortName;
  if (cardId == 0x0409)
    return (u8 *)sDarkMagicianOfChaosSortName;
  if (cardId == 0x040A)
    return (u8 *)sDedicationThroughLightAndDarknessSortName;
  if (cardId == 0x040B)
    return (u8 *)sElementalHeroSteamHealerSortName;
  if (cardId == 0x040C)
    return (u8 *)sElementalHeroPhoenixEnforcerSortName;
  if (cardId == 0x040D)
    return (u8 *)sElementalHeroShiningPhoenixEnforcerSortName;
  if (cardId == 0x040E)
    return (u8 *)sElementalHeroFlameWingmanSortName;
  if (cardId == 0x040F)
    return (u8 *)sElementalHeroShiningFlareWingmanSortName;
  if (cardId == 0x0410)
    return (u8 *)sElementalHeroTempestSortName;
  if (cardId == 0x0411)
    return (u8 *)sElementalHeroWildedgeSortName;
  if (cardId == 0x0412)
    return (u8 *)sElementalHeroThunderGiantSortName;
  if (cardId == 0x0413)
    return (u8 *)sElementalHeroMarinerSortName;
  if (cardId == 0x0414)
    return (u8 *)sElementalHeroElectrumSortName;
  if (cardId == 0x0415)
    return (u8 *)sElementalHeroNecroshadeSortName;
  if (cardId == 0x0416)
    return (u8 *)sMiracleFusionSortName;
  if (cardId == 0x0417)
    return (u8 *)sTheAgentOfForceMarsSortName;
  if (cardId == 0x0418)
    return (u8 *)sChaosEmperorDragonEnvoyOfTheEndSortName;
  if (cardId == 0x0419)
    return (u8 *)sBlackLusterSoldierEnvoyOfTheBeginningSortName;
  if (cardId == 0x041A)
    return (u8 *)sElementalHeroNeosSortName;
  if (cardId == 0x041B)
    return (u8 *)sElementalHeroWoodsmanSortName;
  if (cardId == 0x041C)
    return (u8 *)sElementalHeroOceanSortName;
  if (cardId == 0x041D)
    return (u8 *)sElementalHeroHeatSortName;
  if (cardId == 0x041E)
    return (u8 *)sElementalHeroLadyHeatSortName;
  if (cardId == 0x041F)
    return (u8 *)sElementalHeroNeosAliusSortName;
  if (cardId == 0x0420)
    return (u8 *)sElementalHeroGreatTornadoSortName;
  if (cardId == 0x0421)
    return (u8 *)sElementalHeroTerraFirmaSortName;
  if (cardId == 0x0422)
    return (u8 *)sElementalHeroKnospeSortName;
  if (cardId == 0x0423)
    return (u8 *)sElementalHeroPoisonRoseSortName;
  if (cardId == 0x0424)
    return (u8 *)sElementalHeroAbsoluteZeroSortName;
  if (cardId == 0x0425)
    return (u8 *)sElementalHeroWildWingmanSortName;
  if (cardId == 0x0426)
    return (u8 *)sElementalHeroVolticSortName;
  if (cardId == 0x0427)
    return (u8 *)sElementalHeroFlashSortName;
  if (cardId == 0x0428)
    return (u8 *)sElementalHeroGaiaSortName;
  if (cardId == 0x0429)
    return (u8 *)sElementalHeroEscuridaoSortName;
  if (cardId == 0x042A)
    return (u8 *)sElementalHeroTheShiningSortName;
  if (cardId == 0x042B)
    return (u8 *)sElementalHeroInfernoSortName;
  if (cardId == 0x042C)
    return (u8 *)sElementalHeroNecroidShamanSortName;
  if (cardId == 0x042D)
    return (u8 *)sElementalHeroPlasmaViceSortName;
  if (cardId == 0x042E)
    return (u8 *)sFusionRecoverySortName;
  if (cardId == 0x042F)
    return (u8 *)sSkyscraperSortName;
  if (cardId == 0x0430)
    return (u8 *)sHHeatedHeartSortName;
  if (cardId == 0x0431)
    return (u8 *)sEEmergencyCallSortName;
  if (cardId == 0x0432)
    return (u8 *)sRRighteousJusticeSortName;
  if (cardId == 0x0433)
    return (u8 *)sOOversoulSortName;
  if (cardId == 0x0434)
    return (u8 *)sFutureFusionSortName;
  if (cardId == 0x0435)
    return (u8 *)sElementalHeroCaptainGoldSortName;
  if (cardId == 0x0436)
    return (u8 *)sElementalHeroIceEdgeSortName;
  if (cardId == 0x0437)
    return (u8 *)sElementalHeroBlazemanSortName;
  if (cardId == 0x0438)
    return (u8 *)sElementalHeroStratosSortName;
  if (cardId == 0x0439)
    return (u8 *)sChimeratechOverdragonSortName;
  if (cardId == 0x043A)
    return (u8 *)sCyberneticFusionSupportSortName;
  if (cardId == 0x043B)
    return (u8 *)sOverloadFusionSortName;
  if (cardId == 0x043C)
    return (u8 *)sPowerBondSortName;
  if (cardId == 0x043D)
    return (u8 *)sFusionSageSortName;
  if (cardId == 0x043E)
    return (u8 *)sLyriluscIndependentNightingaleSortName;
  if (cardId == 0x043F)
    return (u8 *)sTheTyrantNeptuneSortName;
  if (cardId == 0x0440)
    return (u8 *)sTheSplendidVenusSortName;
  if (cardId == 0x0441)
    return (u8 *)sTheBigSaturnSortName;
  if (cardId == 0x0442)
    return (u8 *)sTheTripperMercurySortName;
  if (cardId == 0x0443)
    return (u8 *)sTheGrandJupiterSortName;
  if (cardId == 0x0444)
    return (u8 *)sTheDespairUranusSortName;
  if (cardId == 0x0445)
    return (u8 *)sTheBlazingMarsSortName;
  if (cardId == 0x0446)
    return (u8 *)sTheSuppressionPlutoSortName;
  if (cardId == 0x0447)
    return (u8 *)sTheSupremacySunSortName;
  if (cardId == 0x0448)
    return (u8 *)sMightyAngelVirchSortName;
  if (cardId == 0x0449)
    return (u8 *)sTinyAngelSortName;
  if (cardId == 0x044A)
    return (u8 *)sZerielSortName;
  if (cardId == 0x044B)
    return (u8 *)sShatielSortName;
  if (cardId == 0x044C)
    return (u8 *)sSeraphimBlasterSortName;
  if (cardId == 0x044D)
    return (u8 *)sIofielSortName;
  if (cardId == 0x044E)
    return (u8 *)sArchlordKristyaSortName;
  if (cardId == 0x044F)
    return (u8 *)sTethysGoddessOfLightSortName;
  if (cardId == 0x0450)
    return (u8 *)sAthenaSortName;
  if (cardId == 0x0451)
    return (u8 *)sValhallaHallOfTheFallenSortName;
  if (cardId == 0x0452)
    return (u8 *)sAngelsTearSortName;
  if (cardId == 0x0453)
    return (u8 *)sDivineSanctuarySortName;
  if (cardId == 0x0454)
    return (u8 *)sCourtOfJusticeSortName;
  if (cardId == 0x0455)
    return (u8 *)sHecatriceSortName;
  if (cardId == 0x0456)
    return (u8 *)sPrematureBurialSortName;
  if (cardId == 0x0457)
    return (u8 *)sYubelSortName;
  if (cardId == 0x0458)
    return (u8 *)sYubelTerrorIncarnateSortName;
  if (cardId == 0x0459)
    return (u8 *)sYubelTheUltimateNightmareSortName;
  if (cardId == 0x045A)
    return (u8 *)sTheTrickySortName;
  if (cardId == 0x045B)
    return (u8 *)sTheWickedDreadrootSortName;
  if (cardId == 0x045C)
    return (u8 *)sTheWickedEraserSortName;
  if (cardId == 0x045D)
    return (u8 *)sTheWickedAvatarSortName;
  if (cardId == 0x045E)
    return (u8 *)sTributeDollSortName;
  if (cardId == 0x045F)
    return (u8 *)sTradeInSortName;
  if (cardId == 0x0460)
    return (u8 *)sCyberBarrierDragonSortName;
  if (cardId == 0x0461)
    return (u8 *)sCyberLaserDragonSortName;
  if (cardId == 0x0462)
    return (u8 *)sDarkEndDragonSortName;
  if (cardId == 0x0463)
    return (u8 *)sLightEndDragonSortName;
  if (cardId == 0x0464)
    return (u8 *)sDarkArmedDragonSortName;
  if (cardId == 0x0465)
    return (u8 *)sAHeroEmergesSortName;
  if (cardId == 0x0466)
    return (u8 *)sAHeroLivesSortName;
  if (cardId == 0x0467)
    return (u8 *)sAWingbeatOfGiantDragonSortName;
  if (cardId == 0x0468)
    return (u8 *)sAllureOfDarknessSortName;
  if (cardId == 0x0469)
    return (u8 *)sAmuletDragonSortName;
  if (cardId == 0x046A)
    return (u8 *)sAndroSphinxSortName;
  if (cardId == 0x046B)
    return (u8 *)sAntiSpellFragranceSortName;
  if (cardId == 0x046C)
    return (u8 *)sAppropriateSortName;
  if (cardId == 0x046D)
    return (u8 *)sApprenticeIllusionMagicianSortName;
  if (cardId == 0x046E)
    return (u8 *)sApparationSortName;
  if (cardId == 0x046F)
    return (u8 *)sAttackGuidanceArmorSortName;
  if (cardId == 0x0470)
    return (u8 *)sAttackReflectorUnitSortName;
  if (cardId == 0x0471)
    return (u8 *)sBackupSquadSortName;
  if (cardId == 0x0472)
    return (u8 *)sArmageddonKnightSortName;
  if (cardId == 0x0473)
    return (u8 *)sArmedDragonLv3SortName;
  if (cardId == 0x0474)
    return (u8 *)sArmedDragonLv5SortName;
  if (cardId == 0x0475)
    return (u8 *)sArmedDragonLv7SortName;
  if (cardId == 0x0476)
    return (u8 *)sArmedDragonLv10SortName;
  if (cardId == 0x0477)
    return (u8 *)sAttackAndReceiveSortName;
  if (cardId == 0x0478)
    return (u8 *)sBackfireSortName;
  if (cardId == 0x0479)
    return (u8 *)sHamonLordOfStrikingThunderSortName;
  if (cardId == 0x047A)
    return (u8 *)sUriaLordOfSearingFlamesSortName;
  if (cardId == 0x047B)
    return (u8 *)sRavielLordOfPhantasmsSortName;
  if (cardId == 0x047C)
    return (u8 *)sBerserkerSoulSortName;
  if (cardId == 0x047D)
    return (u8 *)sBirdfaceSortName;
  if (cardId == 0x047E)
    return (u8 *)sBubbleBlasterSortName;
  if (cardId == 0x047F)
    return (u8 *)sBurdenOfTheMightySortName;
  if (cardId == 0x0480)
    return (u8 *)sCallOfTheMummySortName;
  if (cardId == 0x0481)
    return (u8 *)sCannonballSpearShellfishSortName;
  if (cardId == 0x0482)
    return (u8 *)sCelestialSwordEatosSortName;
  if (cardId == 0x0483)
    return (u8 *)sChaosFormSortName;
  if (cardId == 0x0484)
    return (u8 *)sChickenGameSortName;
  if (cardId == 0x0485)
    return (u8 *)sChimeratechFortressDragonSortName;
  if (cardId == 0x0486)
    return (u8 *)sChimeratechMegafleetDragonSortName;
  if (cardId == 0x0487)
    return (u8 *)sChimeratechRampageDragonSortName;
  if (cardId == 0x0488)
    return (u8 *)sClockTowerPrisonSortName;
  if (cardId == 0x0489)
    return (u8 *)sColdWaveSortName;
  if (cardId == 0x048A)
    return (u8 *)sContinuousDestructionPunchSortName;
  if (cardId == 0x048B)
    return (u8 *)sCyberEltaninSortName;
  if (cardId == 0x048C)
    return (u8 *)sCyberKirinSortName;
  if (cardId == 0x048D)
    return (u8 *)sCyberPhoenixSortName;
  if (cardId == 0x048E)
    return (u8 *)sCyberValleySortName;
  if (cardId == 0x048F)
    return (u8 *)sCyberneticZoneSortName;
  if (cardId == 0x0490)
    return (u8 *)sDTacticsSortName;
  if (cardId == 0x0491)
    return (u8 *)sDTimeSortName;
  if (cardId == 0x0492)
    return (u8 *)sDamagePolarizerSortName;
  if (cardId == 0x0493)
    return (u8 *)sDBurstSortName;
  if (cardId == 0x0494)
    return (u8 *)sDForceSortName;
  if (cardId == 0x0495)
    return (u8 *)sDarkBladeTheDragonKnightSortName;
  if (cardId == 0x0496)
    return (u8 *)sDarkGrepherSortName;
  if (cardId == 0x0497)
    return (u8 *)sDarkMagicianGirlTheDragonKnightSortName;
  if (cardId == 0x0498)
    return (u8 *)sDarklordNurseReficuleSortName;
  if (cardId == 0x0499)
    return (u8 *)sDarknessNeosphereSortName;
  if (cardId == 0x049A)
    return (u8 *)sDarkCityAtMidnightSortName;
  if (cardId == 0x049B)
    return (u8 *)sDarkMagicianTheDragonKnightSortName;
  if (cardId == 0x049C)
    return (u8 *)sDecoyDragonSortName;
  if (cardId == 0x049D)
    return (u8 *)sDesCounterblowSortName;
  if (cardId == 0x049E)
    return (u8 *)sDespairFromTheDarkSortName;
  if (cardId == 0x049F)
    return (u8 *)sDestinyDrawSortName;
  if (cardId == 0x04A0)
    return (u8 *)sDestinyEndDragoonSortName;
  if (cardId == 0x04A1)
    return (u8 *)sDestinyHeroCaptainTenaciousSortName;
  if (cardId == 0x04A2)
    return (u8 *)sDestinyHeroDasherSortName;
  if (cardId == 0x04A3)
    return (u8 *)sDestinyHeroDefenderSortName;
  if (cardId == 0x04A4)
    return (u8 *)sDestinyHeroDiamondDudeSortName;
  if (cardId == 0x04A5)
    return (u8 *)sDestinyHeroDiskCommanderSortName;
  if (cardId == 0x04A6)
    return (u8 *)sDestinyHeroDogmaSortName;
  if (cardId == 0x04A7)
    return (u8 *)sDestinyHeroDoomLordSortName;
  if (cardId == 0x04A8)
    return (u8 *)sDestinyHeroDoubleDudeSortName;
  if (cardId == 0x04A9)
    return (u8 *)sDestinyHeroDrawhandSortName;
  if (cardId == 0x04AA)
    return (u8 *)sDestinyHeroDreadServantSortName;
  if (cardId == 0x04AB)
    return (u8 *)sDestinyHeroDreadmasterSortName;
  if (cardId == 0x04AC)
    return (u8 *)sDestinyHeroDreamerSortName;
  if (cardId == 0x04AD)
    return (u8 *)sDestinyHeroDynatagSortName;
  if (cardId == 0x04AE)
    return (u8 *)sDestinyHeroFearMongerSortName;
  if (cardId == 0x04AF)
    return (u8 *)sDestinyHeroMaliciousSortName;
  if (cardId == 0x04B0)
    return (u8 *)sDestinyHeroPlasmaSortName;
  if (cardId == 0x04B1)
    return (u8 *)sDifferentDimensionCapsuleSortName;
  if (cardId == 0x04B2)
    return (u8 *)sDimensionFusionSortName;
  if (cardId == 0x04B3)
    return (u8 *)sDivineSerpentGehSortName;
  if (cardId == 0x04B4)
    return (u8 *)sDonZaloogSortName;
  if (cardId == 0x04B5)
    return (u8 *)sDoubleSpellSortName;
  if (cardId == 0x04B6)
    return (u8 *)sDragonSRageSortName;
  if (cardId == 0x04B7)
    return (u8 *)sDoctorDSortName;
  if (cardId == 0x04B8)
    return (u8 *)sDoomVirusDragonSortName;
  if (cardId == 0x04B9)
    return (u8 *)sDoppelgangerSortName;
  if (cardId == 0x04BA)
    return (u8 *)sEmergencyProvisionsSortName;
  if (cardId == 0x04BB)
    return (u8 *)sExodiusTheUltimateForbiddenLordSortName;
  if (cardId == 0x04BC)
    return (u8 *)sFatalAbacusSortName;
  if (cardId == 0x04BD)
    return (u8 *)sFelgrandDragonSortName;
  if (cardId == 0x04BE)
    return (u8 *)sFiresOfDoomsdaySortName;
  if (cardId == 0x04BF)
    return (u8 *)sForcedRequisitionSortName;
  if (cardId == 0x04C0)
    return (u8 *)sDrainTimeSortName;
  if (cardId == 0x04C1)
    return (u8 *)sFieldsSanctuarySortName;
  if (cardId == 0x04C2)
    return (u8 *)sFusionGateSortName;
  if (cardId == 0x04C3)
    return (u8 *)sGiftCardSortName;
  if (cardId == 0x04C4)
    return (u8 *)sGoddessBowSortName;
  if (cardId == 0x04C5)
    return (u8 *)sGorzTheEmissaryOfDarknessSortName;
  if (cardId == 0x04C6)
    return (u8 *)sGranmargTheRockMonarchSortName;
  if (cardId == 0x04C7)
    return (u8 *)sGreenGadgetSortName;
  if (cardId == 0x04C8)
    return (u8 *)sGroundCollapseSortName;
  if (cardId == 0x04C9)
    return (u8 *)sHeroFlashSortName;
  if (cardId == 0x04CA)
    return (u8 *)sInsectImitationSortName;
  if (cardId == 0x04CB)
    return (u8 *)sInstantFusionSortName;
  if (cardId == 0x04CC)
    return (u8 *)sGuardianEatosSortName;
  if (cardId == 0x04CD)
    return (u8 *)sHeraldOfCreationSortName;
  if (cardId == 0x04CE)
    return (u8 *)sHolactieTheCreatorOfLightSortName;
  if (cardId == 0x04CF)
    return (u8 *)sHorusTheBlackFlameDragonLv8SortName;
  if (cardId == 0x04D0)
    return (u8 *)sHorusTheBlackFlameDragonLv4SortName;
  if (cardId == 0x04D1)
    return (u8 *)sHorusTheBlackFlameDragonLv6SortName;
  if (cardId == 0x04D2)
    return (u8 *)sJowgenTheSpiritualistSortName;
  if (cardId == 0x04D3)
    return (u8 *)sJudgmentDragonSortName;
  if (cardId == 0x04D4)
    return (u8 *)sKingDragunSortName;
  if (cardId == 0x04D5)
    return (u8 *)sKingOfTheSwampSortName;
  if (cardId == 0x04D6)
    return (u8 *)sKurazTheLightMonarchSortName;
  if (cardId == 0x04D7)
    return (u8 *)sKuribanditSortName;
  if (cardId == 0x04D8)
    return (u8 *)sLastTurnSortName;
  if (cardId == 0x04D9)
    return (u8 *)sLegendaryFlameLordSortName;
  if (cardId == 0x04DA)
    return (u8 *)sKingTigerWanghuSortName;
  if (cardId == 0x04DB)
    return (u8 *)sLekungaSortName;
  if (cardId == 0x04DC)
    return (u8 *)sLightAndDarknessDragonSortName;
  if (cardId == 0x04DD)
    return (u8 *)sMaAtSortName;
  if (cardId == 0x04DE)
    return (u8 *)sMagicalDimensionSortName;
  if (cardId == 0x04DF)
    return (u8 *)sMagicalHatsSortName;
  if (cardId == 0x04E0)
    return (u8 *)sMagicalPlantMandragolaSortName;
  if (cardId == 0x04E1)
    return (u8 *)sMagicalScientistSortName;
  if (cardId == 0x04E2)
    return (u8 *)sMagicalStoneExcavationSortName;
  if (cardId == 0x04E3)
    return (u8 *)sMajesticMechGoryuSortName;
  if (cardId == 0x04E4)
    return (u8 *)sManjuOfTheTenThousandHandsSortName;
  if (cardId == 0x04E5)
    return (u8 *)sMarshmallonSortName;
  if (cardId == 0x04E6)
    return (u8 *)sMaskOfDispelSortName;
  if (cardId == 0x04E7)
    return (u8 *)sMaskOfTheAccursedSortName;
  if (cardId == 0x04E8)
    return (u8 *)sMausoleumOfTheEmperorSortName;
  if (cardId == 0x04E9)
    return (u8 *)sMazeraDevilleSortName;
  if (cardId == 0x04EA)
    return (u8 *)sMetamorphosisSortName;
  if (cardId == 0x04EB)
    return (u8 *)sMeteorainSortName;
  if (cardId == 0x04EC)
    return (u8 *)sMirageOfNightmareSortName;
  if (cardId == 0x04ED)
    return (u8 *)sMoltenZombieSortName;
  if (cardId == 0x04EE)
    return (u8 *)sMonsterGateSortName;
  if (cardId == 0x04EF)
    return (u8 *)sMonsterRecoverySortName;
  if (cardId == 0x04F0)
    return (u8 *)sMoraleBoostSortName;
  if (cardId == 0x04F1)
    return (u8 *)sMucusYolkSortName;
  if (cardId == 0x04F2)
    return (u8 *)sMystikWokSortName;
  if (cardId == 0x04F3)
    return (u8 *)sNecrovalleySortName;
  if (cardId == 0x04F4)
    return (u8 *)sNeedleWallSortName;
  if (cardId == 0x04F5)
    return (u8 *)sNeosWisemanSortName;
  if (cardId == 0x04F6)
    return (u8 *)sNuminousHealerSortName;
  if (cardId == 0x04F7)
    return (u8 *)sOjamaKingSortName;
  if (cardId == 0x04F8)
    return (u8 *)sOverDestinySortName;
  if (cardId == 0x04F9)
    return (u8 *)sPainfulChoiceSortName;
  if (cardId == 0x04FA)
    return (u8 *)sPandemoniumSortName;
  if (cardId == 0x04FB)
    return (u8 *)sParallelWorldFusionSortName;
  if (cardId == 0x04FC)
    return (u8 *)sPhotonGeneratorUnitSortName;
  if (cardId == 0x04FD)
    return (u8 *)sPoisonOfTheOldManSortName;
  if (cardId == 0x04FE)
    return (u8 *)sProtectorOfTheSanctuarySortName;
  if (cardId == 0x04FF)
    return (u8 *)sQuintetMagicianSortName;
  if (cardId == 0x0500)
    return (u8 *)sRaigekiBreakSortName;
  if (cardId == 0x0501)
    return (u8 *)sProphecySortName;
  if (cardId == 0x0502)
    return (u8 *)sReaperScytheDreadscytheSortName;
  if (cardId == 0x0503)
    return (u8 *)sRedEyesDarknessMetalDragonSortName;
  if (cardId == 0x0504)
    return (u8 *)sRedEyesTransmigrationSortName;
  if (cardId == 0x0505)
    return (u8 *)sRedGadgetSortName;
  if (cardId == 0x0506)
    return (u8 *)sRelaySoulSortName;
  if (cardId == 0x0507)
    return (u8 *)sReverseOfReverseSortName;
  if (cardId == 0x0508)
    return (u8 *)sRocketHermosCannonSortName;
  if (cardId == 0x0509)
    return (u8 *)sRopeOfLifeSortName;
  if (cardId == 0x050A)
    return (u8 *)sRoyalMagicalLibrarySortName;
  if (cardId == 0x050B)
    return (u8 *)sScapegoatSortName;
  if (cardId == 0x050C)
    return (u8 *)sSecondCoinTossSortName;
  if (cardId == 0x050D)
    return (u8 *)sSecretVillageOfTheSpellcastersSortName;
  if (cardId == 0x050E)
    return (u8 *)sShareThePainSortName;
  if (cardId == 0x050F)
    return (u8 *)sSixthSenseSortName;
  if (cardId == 0x0510)
    return (u8 *)sSkilledDarkMagicianSortName;
  if (cardId == 0x0511)
    return (u8 *)sSkilledWhiteMagicianSortName;
  if (cardId == 0x0512)
    return (u8 *)sSolemnJudgmentSortName;
  if (cardId == 0x0513)
    return (u8 *)sSparkBlasterSortName;
  if (cardId == 0x0514)
    return (u8 *)sSkyscraper2HeroCitySortName;
  if (cardId == 0x0515)
    return (u8 *)sSpellAbsorptionSortName;
  if (cardId == 0x0516)
    return (u8 *)sSphinxTeleiaSortName;
  if (cardId == 0x0517)
    return (u8 *)sStatueOfTheWickedSortName;
  if (cardId == 0x0518)
    return (u8 *)sStaunchDefenderSortName;
  if (cardId == 0x0519)
    return (u8 *)sStrayLambsSortName;
  if (cardId == 0x051A)
    return (u8 *)sStrongholdTheMovingFortressSortName;
  if (cardId == 0x051B)
    return (u8 *)sSummonerMonkSortName;
  if (cardId == 0x051C)
    return (u8 *)sSummonerOfIllusionsSortName;
  if (cardId == 0x051D)
    return (u8 *)sSuperPolymerizationSortName;
  if (cardId == 0x051E)
    return (u8 *)sTerraformingSortName;
  if (cardId == 0x051F)
    return (u8 *)sTheAForcesSortName;
  if (cardId == 0x0520)
    return (u8 *)sTheAgentOfJudgmentSaturnSortName;
  if (cardId == 0x0521)
    return (u8 *)sTheAgentOfWisdomMercurySortName;
  if (cardId == 0x0522)
    return (u8 *)sTheClawOfHermosSortName;
  if (cardId == 0x0523)
    return (u8 *)sTheCreatorSortName;
  if (cardId == 0x0524)
    return (u8 *)sTheCreatorIncarnateSortName;
  if (cardId == 0x0525)
    return (u8 *)sTheEyeOfTimaeusSortName;
  if (cardId == 0x0526)
    return (u8 *)sTheFangOfCritiasSortName;
  if (cardId == 0x0527)
    return (u8 *)sTheLawOfTheNormalSortName;
  if (cardId == 0x0528)
    return (u8 *)sTheLegendaryExodiaIncarnateSortName;
  if (cardId == 0x0529)
    return (u8 *)sTheShallowGraveSortName;
  if (cardId == 0x052A)
    return (u8 *)sTheinenTheGreatSphinxSortName;
  if (cardId == 0x052B)
    return (u8 *)sThestalosTheFirestormMonarchSortName;
  if (cardId == 0x052C)
    return (u8 *)sTornadoWallSortName;
  if (cardId == 0x052D)
    return (u8 *)sToonWorldSortName;
  if (cardId == 0x052E)
    return (u8 *)sTornadoBirdSortName;
  if (cardId == 0x052F)
    return (u8 *)sTrapDustshootSortName;
  if (cardId == 0x0530)
    return (u8 *)sUltimateConductorTyrannoSortName;
  if (cardId == 0x0531)
    return (u8 *)sUltimateObedientFiendSortName;
  if (cardId == 0x0532)
    return (u8 *)sVisionHeroAdorationSortName;
  if (cardId == 0x0533)
    return (u8 *)sVisionHeroTrinitySortName;
  if (cardId == 0x0534)
    return (u8 *)sVisionHeroVyonSortName;
  if (cardId == 0x0535)
    return (u8 *)sWataponSortName;
  if (cardId == 0x0536)
    return (u8 *)sWhiteDragonRitualSortName;
  if (cardId == 0x0537)
    return (u8 *)sWildNaturesReleaseSortName;
  if (cardId == 0x0538)
    return (u8 *)sWoughtweilerSortName;
  if (cardId == 0x0539)
    return (u8 *)sYellowGadgetSortName;
  if (cardId == 0x053A)
    return (u8 *)sAlluringMirrorSplitSortName;
  if (cardId == 0x053B)
    return (u8 *)sAmbushFangsSortName;
  if (cardId == 0x053C)
    return (u8 *)sArcaniteMagicianSortName;
  if (cardId == 0x053D)
    return (u8 *)sArmoryArmSortName;
  if (cardId == 0x053E)
    return (u8 *)sAromaGardenSortName;
  if (cardId == 0x053F)
    return (u8 *)sAromaGardeningSortName;
  if (cardId == 0x0540)
    return (u8 *)sAromaJarSortName;
  if (cardId == 0x0541)
    return (u8 *)sAromageBergamotSortName;
  if (cardId == 0x0542)
    return (u8 *)sAromageCanangaSortName;
  if (cardId == 0x0543)
    return (u8 *)sAromageJasmineSortName;
  if (cardId == 0x0544)
    return (u8 *)sAromageMarjoramSortName;
  if (cardId == 0x0545)
    return (u8 *)sAromageRosemarySortName;
  if (cardId == 0x0546)
    return (u8 *)sAttackPheromonesSortName;
  if (cardId == 0x0547)
    return (u8 *)sAzureEyesSilverDragonSortName;
  if (cardId == 0x0548)
    return (u8 *)sBlackRoseDragonSortName;
  if (cardId == 0x0549)
    return (u8 *)sBlessedWindsSortName;
  if (cardId == 0x054A)
    return (u8 *)sBondBetweenTeacherAndStudentSortName;
  if (cardId == 0x054B)
    return (u8 *)sBrionacDragonOfTheIceBarrierSortName;
  if (cardId == 0x054C)
    return (u8 *)sChainMaterialSortName;
  if (cardId == 0x054D)
    return (u8 *)sColossalFighterSortName;
  if (cardId == 0x054E)
    return (u8 *)sCupOfAceSortName;
  if (cardId == 0x054F)
    return (u8 *)sDamageReptileSortName;
  if (cardId == 0x0550)
    return (u8 *)sDarkCallingSortName;
  if (cardId == 0x0551)
    return (u8 *)sDarkContactSortName;
  if (cardId == 0x0552)
    return (u8 *)sDarkFusionSortName;
  if (cardId == 0x0553)
    return (u8 *)sDarkMagicAttackSortName;
  if (cardId == 0x0554)
    return (u8 *)sDarkMagicInheritanceSortName;
  if (cardId == 0x0555)
    return (u8 *)sDarkMagicVeilSortName;
  if (cardId == 0x0556)
    return (u8 *)sDarkMagicalCircleSortName;
  if (cardId == 0x0557)
    return (u8 *)sDarkMagicianGirlTheMagicianSApprenticeSortName;
  if (cardId == 0x0558)
    return (u8 *)sDarkRenewalSortName;
  if (cardId == 0x0559)
    return (u8 *)sDarkStrikeFighterSortName;
  if (cardId == 0x055A)
    return (u8 *)sDriedWindsSortName;
  if (cardId == 0x055B)
    return (u8 *)sDragonRavineSortName;
  if (cardId == 0x055C)
    return (u8 *)sDragonShrineSortName;
  if (cardId == 0x055D)
    return (u8 *)sDeepEyesWhiteDragonSortName;
  if (cardId == 0x055E)
    return (u8 *)sDragonSpiritOfWhiteSortName;
  if (cardId == 0x055F)
    return (u8 *)sEbonIllusionMagicianSortName;
  if (cardId == 0x0560)
    return (u8 *)sElShaddollAnoyatyllisSortName;
  if (cardId == 0x0561)
    return (u8 *)sElShaddollConstructSortName;
  if (cardId == 0x0562)
    return (u8 *)sElShaddollFusionSortName;
  if (cardId == 0x0563)
    return (u8 *)sElShaddollGrystaSortName;
  if (cardId == 0x0564)
    return (u8 *)sElShaddollShekhinagaSortName;
  if (cardId == 0x0565)
    return (u8 *)sElShaddollWendigoSortName;
  if (cardId == 0x0566)
    return (u8 *)sElShaddollWindaSortName;
  if (cardId == 0x0567)
    return (u8 *)sEternalSoulSortName;
  if (cardId == 0x0568)
    return (u8 *)sEvilDragonAnantaSortName;
  if (cardId == 0x0569)
    return (u8 *)sEvilHeroDarkGaiaSortName;
  if (cardId == 0x056A)
    return (u8 *)sEvilHeroInfernalGainerSortName;
  if (cardId == 0x056B)
    return (u8 *)sEvilHeroInfernalProdigySortName;
  if (cardId == 0x056C)
    return (u8 *)sEvilHeroInfernalSniperSortName;
  if (cardId == 0x056D)
    return (u8 *)sEvilHeroInfernoWingSortName;
  if (cardId == 0x056E)
    return (u8 *)sEvilHeroLightningGolemSortName;
  if (cardId == 0x056F)
    return (u8 *)sEvilHeroMaliciousEdgeSortName;
  if (cardId == 0x0570)
    return (u8 *)sEvilHeroMaliciousFiendSortName;
  if (cardId == 0x0571)
    return (u8 *)sEvilHeroWildCycloneSortName;
  if (cardId == 0x0572)
    return (u8 *)sGoyoGuardianSortName;
  if (cardId == 0x0573)
    return (u8 *)sGrinderGolemSortName;
  if (cardId == 0x0574)
    return (u8 *)sHarpieChannelerSortName;
  if (cardId == 0x0575)
    return (u8 *)sHarpieDancerSortName;
  if (cardId == 0x0576)
    return (u8 *)sHarpieHarpistSortName;
  if (cardId == 0x0577)
    return (u8 *)sHarpieQueenSortName;
  if (cardId == 0x0578)
    return (u8 *)sHarpiesHuntingGroundSortName;
  if (cardId == 0x0579)
    return (u8 *)sHarpiesPetPhantasmalDragonSortName;
  if (cardId == 0x057A)
    return (u8 *)sHeraldOfPerfectionSortName;
  if (cardId == 0x057B)
    return (u8 *)sHeraldOfUltimatenessSortName;
  if (cardId == 0x057C)
    return (u8 *)sHeroKidSortName;
  if (cardId == 0x057D)
    return (u8 *)sHumidWindsSortName;
  if (cardId == 0x057E)
    return (u8 *)sHystericPartySortName;
  if (cardId == 0x057F)
    return (u8 *)sHystericSignSortName;
  if (cardId == 0x0580)
    return (u8 *)sIpiriaSortName;
  if (cardId == 0x0581)
    return (u8 *)sJunkWarriorSortName;
  if (cardId == 0x0582)
    return (u8 *)sLightSerpentSortName;
  if (cardId == 0x0583)
    return (u8 *)sLightningWarriorSortName;
  if (cardId == 0x0584)
    return (u8 *)sLonefireBlossomSortName;
  if (cardId == 0x0585)
    return (u8 *)sMagicianNavigationSortName;
  if (cardId == 0x0586)
    return (u8 *)sMagicianOfDarkIllusionSortName;
  if (cardId == 0x0587)
    return (u8 *)sMagiciansRobeSortName;
  if (cardId == 0x0588)
    return (u8 *)sMagiciansRodSortName;
  if (cardId == 0x0589)
    return (u8 *)sMoltingEscapeSortName;
  if (cardId == 0x058A)
    return (u8 *)sMysticMineSortName;
  if (cardId == 0x058B)
    return (u8 *)sNepheShaddollFusionSortName;
  if (cardId == 0x058C)
    return (u8 *)sNeutronBlastSortName;
  if (cardId == 0x058D)
    return (u8 *)sOfferingToTheSnakeDeitySortName;
  if (cardId == 0x058E)
    return (u8 *)sOshaleonSortName;
  if (cardId == 0x058F)
    return (u8 *)sPowerToolDragonSortName;
  if (cardId == 0x0590)
    return (u8 *)sRedDragonArchfiendSortName;
  if (cardId == 0x0591)
    return (u8 *)sRedRebootSortName;
  if (cardId == 0x0592)
    return (u8 *)sReptilanneRageSortName;
  if (cardId == 0x0593)
    return (u8 *)sReptilianneGardnaSortName;
  if (cardId == 0x0594)
    return (u8 *)sReptilianneGorgonSortName;
  if (cardId == 0x0595)
    return (u8 *)sReptilianneHydraSortName;
  if (cardId == 0x0596)
    return (u8 *)sReptilianneMedusaSortName;
  if (cardId == 0x0597)
    return (u8 *)sReptilianneNagaSortName;
  if (cardId == 0x0598)
    return (u8 *)sReptiliannePoisonSortName;
  if (cardId == 0x0599)
    return (u8 *)sReptilianneScyllaSortName;
  if (cardId == 0x059A)
    return (u8 *)sReptilianneServantSortName;
  if (cardId == 0x059B)
    return (u8 *)sReptilianneSpawnSortName;
  if (cardId == 0x059C)
    return (u8 *)sReptilianneVaskiiSortName;
  if (cardId == 0x059D)
    return (u8 *)sReptilianneViperSortName;
  if (cardId == 0x059E)
    return (u8 *)sReturnOfTheDragonLordsSortName;
  if (cardId == 0x059F)
    return (u8 *)sShaddollBeastSortName;
  if (cardId == 0x05A0)
    return (u8 *)sShaddollCoreSortName;
  if (cardId == 0x05A1)
    return (u8 *)sShaddollDragonSortName;
  if (cardId == 0x05A2)
    return (u8 *)sShaddollFalcoSortName;
  if (cardId == 0x05A3)
    return (u8 *)sShaddollFusionSortName;
  if (cardId == 0x05A4)
    return (u8 *)sShaddollHedgehogSortName;
  if (cardId == 0x05A5)
    return (u8 *)sShaddollHoundSortName;
  if (cardId == 0x05A6)
    return (u8 *)sShaddollSchismSortName;
  if (cardId == 0x05A7)
    return (u8 *)sShaddollSquamataSortName;
  if (cardId == 0x05A8)
    return (u8 *)sSilversCrySortName;
  if (cardId == 0x05A9)
    return (u8 *)sSnakeRainSortName;
  if (cardId == 0x05AA)
    return (u8 *)sSnakeWhistleSortName;
  if (cardId == 0x05AB)
    return (u8 *)sStardustDragonSortName;
  if (cardId == 0x05AC)
    return (u8 *)sSupremeKingsCastleSortName;
  if (cardId == 0x05AD)
    return (u8 *)sThatGrassLooksGreenerSortName;
  if (cardId == 0x05AE)
    return (u8 *)sTheDarkMagiciansSortName;
  if (cardId == 0x05AF)
    return (u8 *)sTheMelodyOfAwakeningDragonSortName;
  if (cardId == 0x05B0)
    return (u8 *)sTheWhiteStoneOfAncientsSortName;
  if (cardId == 0x05B1)
    return (u8 *)sTheWhiteStoneOfLegendSortName;
  if (cardId == 0x05B2)
    return (u8 *)sTohushaddollGrystaSortName;
  if (cardId == 0x05B3)
    return (u8 *)sTriangleEcstasySparkSortName;
  if (cardId == 0x05B4)
    return (u8 *)sVennominagaTheDeityOfPoisonousSnakesSortName;
  if (cardId == 0x05B5)
    return (u8 *)sVennominonTheKingOfPoisonousSnakesSortName;
  if (cardId == 0x05B6)
    return (u8 *)sVenomBoaSortName;
  if (cardId == 0x05B7)
    return (u8 *)sVenomBurnSortName;
  if (cardId == 0x05B8)
    return (u8 *)sVenomCobraSortName;
  if (cardId == 0x05B9)
    return (u8 *)sVenomSerpentSortName;
  if (cardId == 0x05BA)
    return (u8 *)sVenomShotSortName;
  if (cardId == 0x05BB)
    return (u8 *)sVenomSnakeSortName;
  if (cardId == 0x05BC)
    return (u8 *)sVenomSwampSortName;
  if (cardId == 0x05BD)
    return (u8 *)sVipersRebirthSortName;
  if (cardId == 0x05BE)
    return (u8 *)sYamorimoriSortName;
  if (cardId == 0x05BF)
    return (u8 *)sYowieSortName;
  if (cardId == 0x05C0)
    return (u8 *)sAceOfSwordSortName;
  if (cardId == 0x05C1)
    return (u8 *)sAceOfWandSortName;
  if (cardId == 0x05C2)
    return (u8 *)sArcanaCallSortName;
  if (cardId == 0x05C3)
    return (u8 *)sArcanaForce0TheFoolSortName;
  if (cardId == 0x05C4)
    return (u8 *)sArcanaForceExTheDarkRulerSortName;
  if (cardId == 0x05C5)
    return (u8 *)sArcanaForceExTheLightRulerSortName;
  if (cardId == 0x05C6)
    return (u8 *)sArcanaForceITheMagicianSortName;
  if (cardId == 0x05C7)
    return (u8 *)sArcanaForceIiiTheEmpressSortName;
  if (cardId == 0x05C8)
    return (u8 *)sArcanaForceIvTheEmperorSortName;
  if (cardId == 0x05C9)
    return (u8 *)sArcanaForceViTheLoversSortName;
  if (cardId == 0x05CA)
    return (u8 *)sArcanaForceViiTheChariotSortName;
  if (cardId == 0x05CB)
    return (u8 *)sArcanaForceXivTemperanceSortName;
  if (cardId == 0x05CC)
    return (u8 *)sArcanaForceXviiiTheMoonSortName;
  if (cardId == 0x05CD)
    return (u8 *)sArcanaForceXxiTheWorldSortName;
  if (cardId == 0x05CE)
    return (u8 *)sAurkusLightswornDruidSortName;
  if (cardId == 0x05CF)
    return (u8 *)sCelestiaLightswornAngelSortName;
  if (cardId == 0x05D0)
    return (u8 *)sChargeOfTheLightBrigadeSortName;
  if (cardId == 0x05D1)
    return (u8 *)sChrysalisChickySortName;
  if (cardId == 0x05D2)
    return (u8 *)sChrysalisDolphinSortName;
  if (cardId == 0x05D3)
    return (u8 *)sChrysalisMoleSortName;
  if (cardId == 0x05D4)
    return (u8 *)sChrysalisPantailSortName;
  if (cardId == 0x05D5)
    return (u8 *)sChrysalisPinnySortName;
  if (cardId == 0x05D6)
    return (u8 *)sCocoonPartySortName;
  if (cardId == 0x05D7)
    return (u8 *)sCocoonRebirthSortName;
  if (cardId == 0x05D8)
    return (u8 *)sColosseumCageOfTheGladiatorBeastsSortName;
  if (cardId == 0x05D9)
    return (u8 *)sContactSortName;
  if (cardId == 0x05DA)
    return (u8 *)sConvertContactSortName;
  if (cardId == 0x05DB)
    return (u8 *)sCrossKeeperSortName;
  if (cardId == 0x05DC)
    return (u8 *)sEhrenLightswornMonkSortName;
  if (cardId == 0x05DD)
    return (u8 *)sElementalHeroAirNeosSortName;
  if (cardId == 0x05DE)
    return (u8 *)sElementalHeroAquaNeosSortName;
  if (cardId == 0x05DF)
    return (u8 *)sElementalHeroChaosNeosSortName;
  if (cardId == 0x05E0)
    return (u8 *)sElementalHeroDarkNeosSortName;
  if (cardId == 0x05E1)
    return (u8 *)sElementalHeroFlareNeosSortName;
  if (cardId == 0x05E2)
    return (u8 *)sElementalHeroGlowNeosSortName;
  if (cardId == 0x05E3)
    return (u8 *)sElementalHeroGrandNeosSortName;
  if (cardId == 0x05E4)
    return (u8 *)sElementalHeroMagmaNeosSortName;
  if (cardId == 0x05E5)
    return (u8 *)sElementalHeroNebulaNeosSortName;
  if (cardId == 0x05E6)
    return (u8 *)sElementalHeroStormNeosSortName;
  if (cardId == 0x05E7)
    return (u8 *)sFelisLightswornArcherSortName;
  if (cardId == 0x05E8)
    return (u8 *)sGaronithLightswornDragonSortName;
  if (cardId == 0x05E9)
    return (u8 *)sGarothLightswornWarriorSortName;
  if (cardId == 0x05EA)
    return (u8 *)sGladiatorBeastAlexanderSortName;
  if (cardId == 0x05EB)
    return (u8 *)sGladiatorBeastAndabataSortName;
  if (cardId == 0x05EC)
    return (u8 *)sGladiatorBeastAndalSortName;
  if (cardId == 0x05ED)
    return (u8 *)sGladiatorBeastAttorixSortName;
  if (cardId == 0x05EE)
    return (u8 *)sGladiatorBeastAugustusSortName;
  if (cardId == 0x05EF)
    return (u8 *)sGladiatorBeastBattleHalberdSortName;
  if (cardId == 0x05F0)
    return (u8 *)sGladiatorBeastBestiariSortName;
  if (cardId == 0x05F1)
    return (u8 *)sGladiatorBeastDariusSortName;
  if (cardId == 0x05F2)
    return (u8 *)sGladiatorBeastDimacariSortName;
  if (cardId == 0x05F3)
    return (u8 *)sGladiatorBeastEquesteSortName;
  if (cardId == 0x05F4)
    return (u8 *)sGladiatorBeastEssedariiSortName;
  if (cardId == 0x05F5)
    return (u8 *)sGladiatorBeastGaiodiazSortName;
  if (cardId == 0x05F6)
    return (u8 *)sGladiatorBeastGyzarusSortName;
  if (cardId == 0x05F7)
    return (u8 *)sGladiatorBeastHeraklinosSortName;
  if (cardId == 0x05F8)
    return (u8 *)sGladiatorBeastHoplomusSortName;
  if (cardId == 0x05F9)
    return (u8 *)sGladiatorBeastLaquariSortName;
  if (cardId == 0x05FA)
    return (u8 *)sGladiatorBeastMurmilloSortName;
  if (cardId == 0x05FB)
    return (u8 *)sGladiatorBeastNerokiusSortName;
  if (cardId == 0x05FC)
    return (u8 *)sGladiatorBeastNoxiousSortName;
  if (cardId == 0x05FD)
    return (u8 *)sGladiatorBeastOctaviusSortName;
  if (cardId == 0x05FE)
    return (u8 *)sGladiatorBeastRetiariSortName;
  if (cardId == 0x05FF)
    return (u8 *)sGladiatorBeastSagittariiSortName;
  if (cardId == 0x0600)
    return (u8 *)sGladiatorBeastSamniteSortName;
  if (cardId == 0x0601)
    return (u8 *)sGladiatorBeastSecutorSortName;
  if (cardId == 0x0602)
    return (u8 *)sGladiatorBeastSpartacusSortName;
  if (cardId == 0x0603)
    return (u8 *)sGladiatorBeastToraxSortName;
  if (cardId == 0x0604)
    return (u8 *)sGladiatorBeastTygeriusSortName;
  if (cardId == 0x0605)
    return (u8 *)sGladiatorBeastWarChariotSortName;
  if (cardId == 0x0606)
    return (u8 *)sGladiatorBeastsBattleArchfiendShieldSortName;
  if (cardId == 0x0607)
    return (u8 *)sGladiatorBeastsBattleGladiusSortName;
  if (cardId == 0x0608)
    return (u8 *)sGladiatorBeastsBattleManicaSortName;
  if (cardId == 0x0609)
    return (u8 *)sGloriousIllusionSortName;
  if (cardId == 0x060A)
    return (u8 *)sInstantNeoSpaceSortName;
  if (cardId == 0x060B)
    return (u8 *)sJainLightswornPaladinSortName;
  if (cardId == 0x060C)
    return (u8 *)sJenisLightswornMenderSortName;
  if (cardId == 0x060D)
    return (u8 *)sKnightOfPentaclesSortName;
  if (cardId == 0x060E)
    return (u8 *)sLightBarrierSortName;
  if (cardId == 0x060F)
    return (u8 *)sLightForceSortName;
  if (cardId == 0x0610)
    return (u8 *)sLightOfDestructionSortName;
  if (cardId == 0x0611)
    return (u8 *)sLightSpiralSortName;
  if (cardId == 0x0612)
    return (u8 *)sLightswornBarrierSortName;
  if (cardId == 0x0613)
    return (u8 *)sLightswornSabreSortName;
  if (cardId == 0x0614)
    return (u8 *)sLightswornSanctuarySortName;
  if (cardId == 0x0615)
    return (u8 *)sLuminaLightswornSummonerSortName;
  if (cardId == 0x0616)
    return (u8 *)sLylaLightswornSorceressSortName;
  if (cardId == 0x0617)
    return (u8 *)sMichaelTheArchLightswornSortName;
  if (cardId == 0x0618)
    return (u8 *)sMinervaLightswornMaidenSortName;
  if (cardId == 0x0619)
    return (u8 *)sMinervaTheExhaltedLightswornSortName;
  if (cardId == 0x061A)
    return (u8 *)sMiracleContactSortName;
  if (cardId == 0x061B)
    return (u8 *)sMoonTokenSortName;
  if (cardId == 0x061C)
    return (u8 *)sNeoSpaceSortName;
  if (cardId == 0x061D)
    return (u8 *)sNeoSpaceConnectorSortName;
  if (cardId == 0x061E)
    return (u8 *)sNeoSpacianAirHummingbirdSortName;
  if (cardId == 0x061F)
    return (u8 *)sNeoSpacianAquaDolphinSortName;
  if (cardId == 0x0620)
    return (u8 *)sNeoSpacianDarkPantherSortName;
  if (cardId == 0x0621)
    return (u8 *)sNeoSpacianFlareScarabSortName;
  if (cardId == 0x0622)
    return (u8 *)sNeoSpacianGlowMossSortName;
  if (cardId == 0x0623)
    return (u8 *)sNeoSpacianGrandMoleSortName;
  if (cardId == 0x0624)
    return (u8 *)sNexSortName;
  if (cardId == 0x0625)
    return (u8 *)sNextSortName;
  if (cardId == 0x0626)
    return (u8 *)sPentacleOfAceSortName;
  if (cardId == 0x0627)
    return (u8 *)sRaidenHandOfTheLightswornSortName;
  if (cardId == 0x0628)
    return (u8 *)sRealmOfLightSortName;
  if (cardId == 0x0629)
    return (u8 *)sRescueCatSortName;
  if (cardId == 0x062A)
    return (u8 *)sRescueRabbitSortName;
  if (cardId == 0x062B)
    return (u8 *)sReversalOfFateSortName;
  if (cardId == 0x062C)
    return (u8 *)sRinyanLightswornRogueSortName;
  if (cardId == 0x062D)
    return (u8 *)sRykoLightswornHunterSortName;
  if (cardId == 0x062E)
    return (u8 *)sShireLightswornSpiritSortName;
  if (cardId == 0x062F)
    return (u8 *)sSolarRechargeSortName;
  if (cardId == 0x0630)
    return (u8 *)sSuitOfSwordXSortName;
  if (cardId == 0x0631)
    return (u8 *)sThumbsDownSortName;
  if (cardId == 0x0632)
    return (u8 *)sTourOfDoomSortName;
  if (cardId == 0x0633)
    return (u8 *)sTrojanGladiatorBeastSortName;
  if (cardId == 0x0634)
    return (u8 *)sTwlightTwinDragonsSortName;
  if (cardId == 0x0635)
    return (u8 *)sVanquishingLightSortName;
  if (cardId == 0x0636)
    return (u8 *)sWulfLightswornBeastSortName;
  if (cardId == 0x0637)
    return (u8 *)sAllOutAttacksSortName;
  if (cardId == 0x0638)
    return (u8 *)sAncientFairyDragonSortName;
  if (cardId == 0x0639)
    return (u8 *)sAncientGearSortName;
  if (cardId == 0x063A)
    return (u8 *)sAncientGearBeastSortName;
  if (cardId == 0x063B)
    return (u8 *)sAncientGearCannonSortName;
  if (cardId == 0x063C)
    return (u8 *)sAncientGearCastleSortName;
  if (cardId == 0x063D)
    return (u8 *)sAncientGearDrillSortName;
  if (cardId == 0x063E)
    return (u8 *)sAncientGearEngineerSortName;
  if (cardId == 0x063F)
    return (u8 *)sAncientGearExplosiveSortName;
  if (cardId == 0x0640)
    return (u8 *)sAncientGearFactorySortName;
  if (cardId == 0x0641)
    return (u8 *)sAncientGearFistSortName;
  if (cardId == 0x0642)
    return (u8 *)sAncientGearFrameSortName;
  if (cardId == 0x0643)
    return (u8 *)sAncientGearFusionSortName;
  if (cardId == 0x0644)
    return (u8 *)sAncientGearGadjiltronChimeraSortName;
  if (cardId == 0x0645)
    return (u8 *)sAncientGearGadjiltronDragonSortName;
  if (cardId == 0x0646)
    return (u8 *)sAncientGearGolemSortName;
  if (cardId == 0x0647)
    return (u8 *)sAncientGearGolemUltimatePoundSortName;
  if (cardId == 0x0648)
    return (u8 *)sAncientGearKnightSortName;
  if (cardId == 0x0649)
    return (u8 *)sAncientGearSoldierSortName;
  if (cardId == 0x064A)
    return (u8 *)sAncientGearStatueSortName;
  if (cardId == 0x064B)
    return (u8 *)sAncientGearTankSortName;
  if (cardId == 0x064C)
    return (u8 *)sAncientGearWorkshopSortName;
  if (cardId == 0x064D)
    return (u8 *)sAncientLeafSortName;
  if (cardId == 0x064E)
    return (u8 *)sAncientSacredWyvernSortName;
  if (cardId == 0x064F)
    return (u8 *)sArcanaKnightJokerSortName;
  if (cardId == 0x0650)
    return (u8 *)sArcaneBarrierSortName;
  if (cardId == 0x0651)
    return (u8 *)sArmityleTheChaosPhantasmSortName;
  if (cardId == 0x0652)
    return (u8 *)sBabycerasaurusSortName;
  if (cardId == 0x0653)
    return (u8 *)sBarrierStatueOfTheStormwindsSortName;
  if (cardId == 0x0654)
    return (u8 *)sBattleManiaSortName;
  if (cardId == 0x0655)
    return (u8 *)sBigEvolutionPillSortName;
  if (cardId == 0x0656)
    return (u8 *)sBlackWingedDragonSortName;
  if (cardId == 0x0657)
    return (u8 *)sBeastMachineKingBarbarosUrSortName;
  if (cardId == 0x0658)
    return (u8 *)sChainStrikeSortName;
  if (cardId == 0x0659)
    return (u8 *)sChainSummoningSortName;
  if (cardId == 0x065A)
    return (u8 *)sChaosAncientGearGiantSortName;
  if (cardId == 0x065B)
    return (u8 *)sCoralDragonSortName;
  if (cardId == 0x065C)
    return (u8 *)sCrimsonBladerSortName;
  if (cardId == 0x065D)
    return (u8 *)sCrossDimensonalDuelSortName;
  if (cardId == 0x065E)
    return (u8 *)sCyberDragonInfinitySortName;
  if (cardId == 0x065F)
    return (u8 *)sDarkHorusSortName;
  if (cardId == 0x0660)
    return (u8 *)sDarkblazeDragonSortName;
  if (cardId == 0x0661)
    return (u8 *)sBootUpSoldierDreadDynamoSortName;
  if (cardId == 0x0662)
    return (u8 *)sCastelTheSkyBlasterMusketeerSortName;
  if (cardId == 0x0663)
    return (u8 *)sDamageEqualsReptileSortName;
  if (cardId == 0x0664)
    return (u8 *)sDarkMagicianCircleSortName;
  if (cardId == 0x0665)
    return (u8 *)sDeSynchroSortName;
  if (cardId == 0x0666)
    return (u8 *)sDemiseKingOfArmageddonSortName;
  if (cardId == 0x0667)
    return (u8 *)sDoubleToolCAndDSortName;
  if (cardId == 0x0668)
    return (u8 *)sEndOfTheWorldSortName;
  if (cardId == 0x0669)
    return (u8 *)sEvolzarDolkkaSortName;
  if (cardId == 0x066A)
    return (u8 *)sExchangeOfTheSpiritSortName;
  if (cardId == 0x066B)
    return (u8 *)sFactoryOfOneHundredMachinesSortName;
  if (cardId == 0x066C)
    return (u8 *)sFieldBarrierSortName;
  if (cardId == 0x066D)
    return (u8 *)sFlameRulerSortName;
  if (cardId == 0x066E)
    return (u8 *)sFormulaSynchronSortName;
  if (cardId == 0x066F)
    return (u8 *)sFossilExcavationSortName;
  if (cardId == 0x0670)
    return (u8 *)sGadgetBoxSortName;
  if (cardId == 0x0671)
    return (u8 *)sGeartownSortName;
  if (cardId == 0x0672)
    return (u8 *)sGladiatorProvingGroundSortName;
  if (cardId == 0x0673)
    return (u8 *)sGrandConvergenceSortName;
  if (cardId == 0x0674)
    return (u8 *)sGreatPoseidonBeetleSortName;
  if (cardId == 0x0675)
    return (u8 *)sGreenBaboonDefenderOfTheForestSortName;
  if (cardId == 0x0676)
    return (u8 *)sGungnirDragonOfTheIceBarrierSortName;
  if (cardId == 0x0677)
    return (u8 *)sHeraldOfTheArcLightSortName;
  if (cardId == 0x0678)
    return (u8 *)sHeraldOfUlimatenessSortName;
  if (cardId == 0x0679)
    return (u8 *)sHonestSortName;
  if (cardId == 0x067A)
    return (u8 *)sDragonsMirrorSortName;
  if (cardId == 0x067B)
    return (u8 *)sHuntingInstinctSortName;
  if (cardId == 0x067C)
    return (u8 *)sIcarusAttackSortName;
  if (cardId == 0x067D)
    return (u8 *)sJunkSynchronSortName;
  if (cardId == 0x067E)
    return (u8 *)sLevelTuningSortName;
  if (cardId == 0x067F)
    return (u8 *)sLeviairTheSeaDragonSortName;
  if (cardId == 0x0680)
    return (u8 *)sLifeStreamDragonSortName;
  if (cardId == 0x0681)
    return (u8 *)sMacroCosmosSortName;
  if (cardId == 0x0682)
    return (u8 *)sMagicalArmShieldSortName;
  if (cardId == 0x0683)
    return (u8 *)sMagicalMarionetteSortName;
  if (cardId == 0x0684)
    return (u8 *)sMagiciansCircleSortName;
  if (cardId == 0x0685)
    return (u8 *)sMagnaDragoSortName;
  if (cardId == 0x0686)
    return (u8 *)sMirageDragonSortName;
  if (cardId == 0x0687)
    return (u8 *)sMontageDragonSortName;
  if (cardId == 0x0688)
    return (u8 *)sMorphtronicAcceleratorSortName;
  if (cardId == 0x0689)
    return (u8 *)sMorphtronicBindSortName;
  if (cardId == 0x068A)
    return (u8 *)sMorphtronicBoardenSortName;
  if (cardId == 0x068B)
    return (u8 *)sMorphtronicBoomboxenSortName;
  if (cardId == 0x068C)
    return (u8 *)sMorphtronicCameranSortName;
  if (cardId == 0x068D)
    return (u8 *)sMorphtronicCelfonSortName;
  if (cardId == 0x068E)
    return (u8 *)sMorphtronicClockenSortName;
  if (cardId == 0x068F)
    return (u8 *)sMorphtronicConverterSortName;
  if (cardId == 0x0690)
    return (u8 *)sMorphtronicCordSortName;
  if (cardId == 0x0691)
    return (u8 *)sMorphtronicDatatronSortName;
  if (cardId == 0x0692)
    return (u8 *)sMorphtronicEarfonSortName;
  if (cardId == 0x0693)
    return (u8 *)sMorphtronicEngineSortName;
  if (cardId == 0x0694)
    return (u8 *)sMorphtronicForcefieldSortName;
  if (cardId == 0x0695)
    return (u8 *)sMorphtronicImpactReturnSortName;
  if (cardId == 0x0696)
    return (u8 *)sMorphtronicLantronSortName;
  if (cardId == 0x0697)
    return (u8 *)sMorphtronicMagnenSortName;
  if (cardId == 0x0698)
    return (u8 *)sMorphtronicMagnenBarSortName;
  if (cardId == 0x0699)
    return (u8 *)sMorphtronicMapSortName;
  if (cardId == 0x069A)
    return (u8 *)sMorphtronicMonitronSortName;
  if (cardId == 0x069B)
    return (u8 *)sMorphtronicRadionSortName;
  if (cardId == 0x069C)
    return (u8 *)sMorphtronicRemotenSortName;
  if (cardId == 0x069D)
    return (u8 *)sMorphtronicRepairUnitSortName;
  if (cardId == 0x069E)
    return (u8 *)sMorphtronicRustyEngineSortName;
  if (cardId == 0x069F)
    return (u8 *)sMorphtronicScannenSortName;
  if (cardId == 0x06A0)
    return (u8 *)sMorphtronicScopenSortName;
  if (cardId == 0x06A1)
    return (u8 *)sMorphtronicSlingenSortName;
  if (cardId == 0x06A2)
    return (u8 *)sMorphtronicMixupSortName;
  if (cardId == 0x06A3)
    return (u8 *)sMorphtronicSmartfonSortName;
  if (cardId == 0x06A4)
    return (u8 *)sMorphtronicStaplenSortName;
  if (cardId == 0x06A5)
    return (u8 *)sMorphtronicTelefonSortName;
  if (cardId == 0x06A6)
    return (u8 *)sMorphtronicVacuumenSortName;
  if (cardId == 0x06A7)
    return (u8 *)sMorphtronicVideonSortName;
  if (cardId == 0x06A8)
    return (u8 *)sNaturiaBeastSortName;
  if (cardId == 0x06A9)
    return (u8 *)sNitroWarriorSortName;
  if (cardId == 0x06AA)
    return (u8 *)sPowerFilterSortName;
  if (cardId == 0x06AB)
    return (u8 *)sPseudoSpaceSortName;
  if (cardId == 0x06AC)
    return (u8 *)sRainbowDarkDragonSortName;
  if (cardId == 0x06AD)
    return (u8 *)sRoadWarriorSortName;
  if (cardId == 0x06AE)
    return (u8 *)sScrapIronScarecrowSortName;
  if (cardId == 0x06AF)
    return (u8 *)sSilentMagicianLv4SortName;
  if (cardId == 0x06B0)
    return (u8 *)sSilentMagicianLv8SortName;
  if (cardId == 0x06B1)
    return (u8 *)sSpellChronicleSortName;
  if (cardId == 0x06B2)
    return (u8 *)sSpellGearSortName;
  if (cardId == 0x06B3)
    return (u8 *)sOverflowingTreasureSortName;
  if (cardId == 0x06B4)
    return (u8 *)sSpellStrikerSortName;
  if (cardId == 0x06B5)
    return (u8 *)sTGHyperLibrarianSortName;
  if (cardId == 0x06B6)
    return (u8 *)sTatsunokoSortName;
  if (cardId == 0x06B7)
    return (u8 *)sTrishulaDragonOfTheIceBarrierSortName;
  if (cardId == 0x06B8)
    return (u8 *)sTuningwareSortName;
  if (cardId == 0x06B9)
    return (u8 *)sTurboBoosterSortName;
  if (cardId == 0x06BA)
    return (u8 *)sTurboCannonSortName;
  if (cardId == 0x06BB)
    return (u8 *)sTurboRocketSortName;
  if (cardId == 0x06BC)
    return (u8 *)sTurboSynchronSortName;
  if (cardId == 0x06BD)
    return (u8 *)sTyrannoInfinitySortName;
  if (cardId == 0x06BE)
    return (u8 *)sUltimateAncientGearGolemSortName;
  if (cardId == 0x06BF)
    return (u8 *)sUltimateTyrannoSortName;
  if (cardId == 0x06C0)
    return (u8 *)sUnstableEvolutionSortName;
  if (cardId == 0x06C1)
    return (u8 *)sUrgentTuningSortName;
  if (cardId == 0x06C2)
    return (u8 *)sWarriorOfAtlantisSortName;
  if (cardId == 0x06C3)
    return (u8 *)sWaterhazardSortName;
  if (cardId == 0x06C4)
    return (u8 *)sWeaponChangeSortName;
  if (cardId == 0x06C5)
    return (u8 *)sWetlandsSortName;
  if (cardId == 0x06C6)
    return (u8 *)sXSaberAirbellumSortName;
  if (cardId == 0x06C7)
    return (u8 *)sACatOfIllOmenSortName;
  if (cardId == 0x06C8)
    return (u8 *)sAmazonessBabyTigerSortName;
  if (cardId == 0x06C9)
    return (u8 *)sAmazonessPetLigerSortName;
  if (cardId == 0x06CA)
    return (u8 *)sAmazonessSageSortName;
  if (cardId == 0x06CB)
    return (u8 *)sAmazonessScoutsSortName;
  if (cardId == 0x06CC)
    return (u8 *)sAmazonessFightingSpiritSortName;
  if (cardId == 0x06CD)
    return (u8 *)sAmazonessSpellcasterSortName;
  if (cardId == 0x06CE)
    return (u8 *)sAnteSortName;
  if (cardId == 0x06CF)
    return (u8 *)sAquaJetSortName;
  if (cardId == 0x06D0)
    return (u8 *)sAmazonessTraineeSortName;
  if (cardId == 0x06D1)
    return (u8 *)sAnOwlOfLuckSortName;
  if (cardId == 0x06D2)
    return (u8 *)sAtlanteanAttackSquadSortName;
  if (cardId == 0x06D3)
    return (u8 *)sAtlanteanDragoonsSortName;
  if (cardId == 0x06D4)
    return (u8 *)sAtlanteanHeavyInfantrySortName;
  if (cardId == 0x06D5)
    return (u8 *)sAtlanteanMarksmanSortName;
  if (cardId == 0x06D6)
    return (u8 *)sBeastKingBarbarosSortName;
  if (cardId == 0x06D7)
    return (u8 *)sChainsawInsectSortName;
  if (cardId == 0x06D8)
    return (u8 *)sCharmOfShabtiSortName;
  if (cardId == 0x06D9)
    return (u8 *)sBazooTheSoulEaterSortName;
  if (cardId == 0x06DA)
    return (u8 *)sAshBlossomAndJoyousSpringSortName;
  if (cardId == 0x06DB)
    return (u8 *)sDoubleCycloneSortName;
  if (cardId == 0x06DC)
    return (u8 *)sForbiddenChaliceSortName;
  if (cardId == 0x06DD)
    return (u8 *)sForbiddenDressSortName;
  if (cardId == 0x06DE)
    return (u8 *)sForbiddenLanceSortName;
  if (cardId == 0x06DF)
    return (u8 *)sDramaticRescueSortName;
  if (cardId == 0x06E0)
    return (u8 *)sForgottenTempleOfTheDeepSortName;
  if (cardId == 0x06E1)
    return (u8 *)sClearViceDragonSortName;
  if (cardId == 0x06E2)
    return (u8 *)sCyberneticMagicianSortName;
  if (cardId == 0x06E3)
    return (u8 *)sDarklordDesireSortName;
  if (cardId == 0x06E4)
    return (u8 *)sDeepSeaDivaSortName;
  if (cardId == 0x06E5)
    return (u8 *)sDivinerOfTheHeraldSortName;
  if (cardId == 0x06E6)
    return (u8 *)sElderEntityNordenSortName;
  if (cardId == 0x06E7)
    return (u8 *)sEnragedBattleOxSortName;
  if (cardId == 0x06E8)
    return (u8 *)sFogKingSortName;
  if (cardId == 0x06E9)
    return (u8 *)sGagagigoTheRisenSortName;
  if (cardId == 0x06EA)
    return (u8 *)sGoldenHomunculusSortName;
  if (cardId == 0x06EB)
    return (u8 *)sFusilierDragonTheDualModeBeastSortName;
  if (cardId == 0x06EC)
    return (u8 *)sGamecialTheSeaTurtleKaijuSortName;
  if (cardId == 0x06ED)
    return (u8 *)sGravekeepersCannonholderSortName;
  if (cardId == 0x06EE)
    return (u8 *)sGravekeepersChiefSortName;
  if (cardId == 0x06EF)
    return (u8 *)sGravekeepersCommandantSortName;
  if (cardId == 0x06F0)
    return (u8 *)sGravekeepersCurseSortName;
  if (cardId == 0x06F1)
    return (u8 *)sGravekeepersDescendantSortName;
  if (cardId == 0x06F2)
    return (u8 *)sGravekeepersGuardSortName;
  if (cardId == 0x06F3)
    return (u8 *)sGravekeepersInscriptionSortName;
  if (cardId == 0x06F4)
    return (u8 *)sGravekeepersPriestessSortName;
  if (cardId == 0x06F5)
    return (u8 *)sGravekeepersRecruiterSortName;
  if (cardId == 0x06F6)
    return (u8 *)sGravekeepersShamanSortName;
  if (cardId == 0x06F7)
    return (u8 *)sGravekeepersSpearSoldierSortName;
  if (cardId == 0x06F8)
    return (u8 *)sGravekeepersSpySortName;
  if (cardId == 0x06F9)
    return (u8 *)sGravekeepersSteleSortName;
  if (cardId == 0x06FA)
    return (u8 *)sGravekeepersTrapSortName;
  if (cardId == 0x06FB)
    return (u8 *)sGravekeepersVassalSortName;
  if (cardId == 0x06FC)
    return (u8 *)sHalfCounterSortName;
  if (cardId == 0x06FD)
    return (u8 *)sInfectedMailSortName;
  if (cardId == 0x06FE)
    return (u8 *)sInfernoFireBlastSortName;
  if (cardId == 0x06FF)
    return (u8 *)sInfernoTempestSortName;
  if (cardId == 0x0700)
    return (u8 *)sLemuriaTheForgottenCitySortName;
  if (cardId == 0x0701)
    return (u8 *)sHeliosDuoMegistusSortName;
  if (cardId == 0x0702)
    return (u8 *)sHeliosThePrimordialSunSortName;
  if (cardId == 0x0703)
    return (u8 *)sHeliosTriceMegistusSortName;
  if (cardId == 0x0704)
    return (u8 *)sLadyOfDSortName;
  if (cardId == 0x0705)
    return (u8 *)sLevelEaterSortName;
  if (cardId == 0x0706)
    return (u8 *)sLightrayDaedalusSortName;
  if (cardId == 0x0707)
    return (u8 *)sLightrayGearfriedSortName;
  if (cardId == 0x0708)
    return (u8 *)sGravekeepersVisionarySortName;
  if (cardId == 0x0709)
    return (u8 *)sGravekeepersWatcherSortName;
  if (cardId == 0x070A)
    return (u8 *)sMasterHyperionSortName;
  if (cardId == 0x070B)
    return (u8 *)sMezukiSortName;
  if (cardId == 0x070C)
    return (u8 *)sNecrofaceSortName;
  if (cardId == 0x070D)
    return (u8 *)sMorayOfGreedSortName;
  if (cardId == 0x070E)
    return (u8 *)sOilSortName;
  if (cardId == 0x070F)
    return (u8 *)sOneDayOfPeaceSortName;
  if (cardId == 0x0710)
    return (u8 *)sPotOfAvariceSortName;
  if (cardId == 0x0711)
    return (u8 *)sReasoningSortName;
  if (cardId == 0x0712)
    return (u8 *)sNumber39UtopiaSortName;
  if (cardId == 0x0713)
    return (u8 *)sOceanDragonLordNeoDaedalusSortName;
  if (cardId == 0x0714)
    return (u8 *)sPoseidraTheAtlanteanDragonSortName;
  if (cardId == 0x0715)
    return (u8 *)sMaxxCSortName;
  if (cardId == 0x0716)
    return (u8 *)sObliterateBlazeSortName;
  if (cardId == 0x0717)
    return (u8 *)sQueensPawnSortName;
  if (cardId == 0x0718)
    return (u8 *)sRiteOfSpiritSortName;
  if (cardId == 0x0719)
    return (u8 *)sSoulLevySortName;
  if (cardId == 0x071A)
    return (u8 *)sRoyalTributeSortName;
  if (cardId == 0x071B)
    return (u8 *)sSalvageSortName;
  if (cardId == 0x071C)
    return (u8 *)sShardOfGreedSortName;
  if (cardId == 0x071D)
    return (u8 *)sSurfaceSortName;
  if (cardId == 0x071E)
    return (u8 *)sSilentSwordsmanLv3SortName;
  if (cardId == 0x071F)
    return (u8 *)sSilentSwordsmanLv5SortName;
  if (cardId == 0x0720)
    return (u8 *)sSilentSwordsmanLv7SortName;
  if (cardId == 0x0721)
    return (u8 *)sSoulAbsorbingBoneTowerSortName;
  if (cardId == 0x0722)
    return (u8 *)sSpinedGillmanSortName;
  if (cardId == 0x0723)
    return (u8 *)sSubstitoadSortName;
  if (cardId == 0x0724)
    return (u8 *)sTheAgentOfDestructionVenusSortName;
  if (cardId == 0x0725)
    return (u8 *)sTheAgentOfEntropyUranusSortName;
  if (cardId == 0x0726)
    return (u8 *)sTheAgentOfMiraclesJupiterSortName;
  if (cardId == 0x0727)
    return (u8 *)sTheSacredWatersInTheSkySortName;
  if (cardId == 0x0728)
    return (u8 *)sTwisterSortName;
  if (cardId == 0x0729)
    return (u8 *)sTheCalculatorSortName;
  if (cardId == 0x072A)
    return (u8 *)sThunderEndDragonSortName;
  if (cardId == 0x072B)
    return (u8 *)sToadallyAwesomeSortName;
  if (cardId == 0x072C)
    return (u8 *)sTreebornFrogSortName;
  if (cardId == 0x072D)
    return (u8 *)sTroopDragonSortName;
  if (cardId == 0x072E)
    return (u8 *)sTualatinSortName;
  if (cardId == 0x072F)
    return (u8 *)sVictoriaSortName;
  if (cardId == 0x0730)
    return (u8 *)sWarmWormSortName;
  if (cardId == 0x0731)
    return (u8 *)sWhiteHornedDragonSortName;
  if (cardId == 0x0732)
    return (u8 *)sZeradiasHeraldOfHeavenSortName;
  if (cardId == 0x0733)
    return (u8 *)sTheAgentOfMysteruEarthSortName;

  return gCardNames[cardId];
}

static u16 GetCustomCardNameSortOrder(u16 cardId) {
  u16 i;

  for (i = 0; i < NUM_CUSTOM_NAME_SORT_CARDS; i++)
    if (sCustomCardsByName[i] == cardId)
      return sCustomCardNameSortOrder[i];

  return 0;
}
