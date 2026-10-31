#include "global.h"

#define NUM_CUSTOM_NAME_SORT_CARDS 954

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
static const u8 sAndroSphinxSortName[] APPEND_RODATA = "Andro Sphinx";
static const u8 sAntiSpellFragranceSortName[] APPEND_RODATA = "Anti-Spell Fragrance";
static const u8 sAppropriateSortName[] APPEND_RODATA = "Appropriate";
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
static const u8 sChickenGameSortName[] APPEND_RODATA = "Chicken Game";
static const u8 sChimeratechFortressDragonSortName[] APPEND_RODATA = "Chimeratech Fortress Dragon";
static const u8 sClockTowerPrisonSortName[] APPEND_RODATA = "Clock Tower Prison";
static const u8 sColdWaveSortName[] APPEND_RODATA = "Cold Wave";
static const u8 sContinuousDestructionPunchSortName[] APPEND_RODATA = "Continuous Destruction Punch";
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
static const u8 sDarklordNurseReficuleSortName[] APPEND_RODATA = "Darklord Nurse Reficule";
static const u8 sDarknessNeosphereSortName[] APPEND_RODATA = "Darkness Neosphere";
static const u8 sDarkCityAtMidnightSortName[] APPEND_RODATA = "Dark City at Midnight";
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
static const u8 sKuribanditSortName[] APPEND_RODATA = "Kuribandit";
static const u8 sLastTurnSortName[] APPEND_RODATA = "Last Turn";
static const u8 sLegendaryFlameLordSortName[] APPEND_RODATA = "Legendary Flame Lord";
static const u8 sKingTigerWanghuSortName[] APPEND_RODATA = "King Tiger Wanghu";
static const u8 sLekungaSortName[] APPEND_RODATA = "Lekunga";
static const u8 sLightAndDarknessDragonSortName[] APPEND_RODATA = "Light and Darkness Dragon";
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
static const u8 sPhotonGeneratorUnitSortName[] APPEND_RODATA = "Photon Generator Unit";
static const u8 sPoisonOfTheOldManSortName[] APPEND_RODATA = "Poison of the Old Man";
static const u8 sProtectorOfTheSanctuarySortName[] APPEND_RODATA = "Protector of the Sanctuary";
static const u8 sRaigekiBreakSortName[] APPEND_RODATA = "Raigeki Break";
static const u8 sProphecySortName[] APPEND_RODATA = "Prophecy";
static const u8 sReaperScytheDreadscytheSortName[] APPEND_RODATA = "Reaper Scythe - Dreadscythe";
static const u8 sRedEyesDarknessMetalDragonSortName[] APPEND_RODATA = "Red-Eyes Darkness Metal Dragon";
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
static const u8 sUltimateObedientFiendSortName[] APPEND_RODATA = "Ultimate Obedient Fiend";
static const u8 sWataponSortName[] APPEND_RODATA = "Watapon";
static const u8 sWhiteDragonRitualSortName[] APPEND_RODATA = "White Dragon Ritual";
static const u8 sWildNaturesReleaseSortName[] APPEND_RODATA = "Wild Nature's Release";
static const u8 sWoughtweilerSortName[] APPEND_RODATA = "Wroughtweiler";
static const u8 sYellowGadgetSortName[] APPEND_RODATA = "Yellow Gadget";
static const u8 sAlluringMirrorSplitSortName[] APPEND_RODATA = "Alluring Mirror Split";
static const u8 sArcaniteMagicianSortName[] APPEND_RODATA = "Arcanite Magician";
static const u8 sArmoryArmSortName[] APPEND_RODATA = "Armory Arm";
static const u8 sAttackPheromonesSortName[] APPEND_RODATA = "Attack Pheromones";
static const u8 sBlackRoseDragonSortName[] APPEND_RODATA = "Black Rose Dragon";
static const u8 sBlessedWindsSortName[] APPEND_RODATA = "Blessed Winds";
static const u8 sBrionacDragonOfTheIceBarrierSortName[] APPEND_RODATA = "Brionac, Dragon of the Ice Barrier";
static const u8 sChainMaterialSortName[] APPEND_RODATA = "Chain Material";
static const u8 sColossalFighterSortName[] APPEND_RODATA = "Colossal Fighter";
static const u8 sCupOfAceSortName[] APPEND_RODATA = "Cup of Ace";
static const u8 sDamageReptileSortName[] APPEND_RODATA = "Damage = Reptile";
static const u8 sDarkContactSortName[] APPEND_RODATA = "Dark Contact";
static const u8 sDarkFusionSortName[] APPEND_RODATA = "Dark Fusion";
static const u8 sDarkMagicAttackSortName[] APPEND_RODATA = "Dark Magic Attack";
static const u8 sDarkStrikeFighterSortName[] APPEND_RODATA = "Dark Strike Fighter";
static const u8 sDriedWindsSortName[] APPEND_RODATA = "Dried Winds";
static const u8 sDragonRavineSortName[] APPEND_RODATA = "Dragon Ravine";
static const u8 sDragonShrineSortName[] APPEND_RODATA = "Dragon Shrine";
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
static const u8 sMoltingEscapeSortName[] APPEND_RODATA = "Molting Escape";
static const u8 sMysticMineSortName[] APPEND_RODATA = "Mystic Mine";
static const u8 sOfferingToTheSnakeDeitySortName[] APPEND_RODATA = "Offering to the Snake Deity";
static const u8 sOshaleonSortName[] APPEND_RODATA = "Oshaleon";
static const u8 sPowerToolDragonSortName[] APPEND_RODATA = "Power Tool Dragon";
static const u8 sRedDragonArchfiendSortName[] APPEND_RODATA = "Red Dragon Archfiend";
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
static const u8 sSilversCrySortName[] APPEND_RODATA = "Silver's Cry";
static const u8 sSnakeRainSortName[] APPEND_RODATA = "Snake Rain";
static const u8 sSnakeWhistleSortName[] APPEND_RODATA = "Snake Whistle";
static const u8 sStardustDragonSortName[] APPEND_RODATA = "Stardust Dragon";
static const u8 sThatGrassLooksGreenerSortName[] APPEND_RODATA = "That Grass Looks Greener";
static const u8 sTheMelodyOfAwakeningDragonSortName[] APPEND_RODATA = "The Melody of Awakening Dragon";
static const u8 sTheWhiteStoneOfAncientsSortName[] APPEND_RODATA = "The White Stone of Ancients";
static const u8 sTheWhiteStoneOfLegendSortName[] APPEND_RODATA = "The White Stone of Legend";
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
static const u8 sLuminaLightswornSummonerSortName[] APPEND_RODATA = "Lumina, Lightsworn Summoner";
static const u8 sLylaLightswornSorceressSortName[] APPEND_RODATA = "Lyla, Lightsworn Sorceress";
static const u8 sMichaelTheArchLightswornSortName[] APPEND_RODATA = "Michael, the Arch-Lightsworn";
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
static const u8 sAncientGearGadjiltronChimeraSortName[] APPEND_RODATA = "Ancient Gear Gadjiltron Chimera";
static const u8 sAncientGearGadjiltronDragonSortName[] APPEND_RODATA = "Ancient Gear Gadjiltron Dragon";
static const u8 sAncientGearGolemSortName[] APPEND_RODATA = "Ancient Gear Golem";
static const u8 sAncientGearKnightSortName[] APPEND_RODATA = "Ancient Gear Knight";
static const u8 sAncientGearSoldierSortName[] APPEND_RODATA = "Ancient Gear Soldier";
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
static const u8 sCoralDragonSortName[] APPEND_RODATA = "Coral Dragon";
static const u8 sCrimsonBladerSortName[] APPEND_RODATA = "Crimson Blader";
static const u8 sCrossDimensonalDuelSortName[] APPEND_RODATA = "Cross-Dimensional Duel";
static const u8 sDarkHorusSortName[] APPEND_RODATA = "Dark Horus";
static const u8 sDarkblazeDragonSortName[] APPEND_RODATA = "Darkblaze Dragon";
static const u8 sBootUpSoldierDreadDynamoSortName[] APPEND_RODATA = "Boot-Up Soldier - Dread Dynamo";
static const u8 sDamageEqualsReptileSortName[] APPEND_RODATA = "Damage = Reptile";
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
static const u8 sEnragedBattleOxSortName[] APPEND_RODATA = "Enraged Battle Ox";
static const u8 sFogKingSortName[] APPEND_RODATA = "Fog King";
static const u8 sGagagigoTheRisenSortName[] APPEND_RODATA = "Gagagigo the Risen";
static const u8 sGoldenHomunculusSortName[] APPEND_RODATA = "Golden Homunculus";
static const u8 sFusilierDragonTheDualModeBeastSortName[] APPEND_RODATA = "Fusilier Dragon, the Dual-Mode Beast";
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
static const u8 sTreebornFrogSortName[] APPEND_RODATA = "Treeborn Frog";
static const u8 sTroopDragonSortName[] APPEND_RODATA = "Troop Dragon";
static const u8 sTualatinSortName[] APPEND_RODATA = "Tualatin";
static const u8 sVictoriaSortName[] APPEND_RODATA = "Victoria";
static const u8 sWarmWormSortName[] APPEND_RODATA = "Warm Worm";
static const u8 sWhiteHornedDragonSortName[] APPEND_RODATA = "White-Horned Dragon";
static const u8 sZeradiasHeraldOfHeavenSortName[] APPEND_RODATA = "Zeradias, Herald of Heaven";
static const u8 sTheAgentOfMysteruEarthSortName[] APPEND_RODATA = "The Agent of Mystery - Earth";

static const u16 sCustomCardsByName[NUM_CUSTOM_NAME_SORT_CARDS] APPEND_RODATA = {
  0x0673, // A Cat of Ill Omen
  0x0461, // A Hero Emerges
  0x0462, // A Hero Lives
  0x0405, // A Legendary Ocean
  0x0463, // A Wingbeat of Giant Dragon
  0x039D, // Absorbing Kid from the Sky
  0x0579, // Ace of Sword
  0x057A, // Ace of Wand
  0x037E, // Airknight Parshath
  0x05EC, // All-Out Attacks
  0x0464, // Allure of Darkness
  0x0523, // Alluring Mirror Split
  0x03ED, // Amazoness Archer
  0x0674, // Amazoness Baby Tiger
  0x0678, // Amazoness Fighting Spirit
  0x0675, // Amazoness Pet Liger
  0x0676, // Amazoness Sage
  0x0677, // Amazoness Scouts
  0x0679, // Amazoness Spellcaster
  0x03BD, // Amazoness Tiger
  0x067C, // Amazoness Trainee
  0x037F, // Amphibious Bugroth MK-3
  0x067D, // An Owl of Luck
  0x05ED, // Ancient Fairy Dragon
  0x05EE, // Ancient Gear
  0x05EF, // Ancient Gear Beast
  0x05F0, // Ancient Gear Cannon
  0x05F1, // Ancient Gear Castle
  0x05F2, // Ancient Gear Drill
  0x05F3, // Ancient Gear Engineer
  0x05F4, // Ancient Gear Explosive
  0x05F5, // Ancient Gear Factory
  0x05F6, // Ancient Gear Fist
  0x05F7, // Ancient Gear Gadjiltron Chimera
  0x05F8, // Ancient Gear Gadjiltron Dragon
  0x05F9, // Ancient Gear Golem
  0x05FA, // Ancient Gear Knight
  0x05FB, // Ancient Gear Soldier
  0x05FC, // Ancient Gear Tank
  0x05FD, // Ancient Gear Workshop
  0x05FE, // Ancient Leaf
  0x033B, // Ancient Rules
  0x05FF, // Ancient Sacred Wyvern
  0x0465, // Andro Sphinx
  0x044E, // Angel's Tear
  0x067A, // Ante
  0x0466, // Anti-Spell Fragrance
  0x0467, // Appropriate
  0x067B, // Aqua Jet
  0x057B, // Arcana Call
  0x057C, // Arcana Force 0 - The Fool
  0x057D, // Arcana Force EX - The Dark Ruler
  0x057E, // Arcana Force EX - The Light Ruler
  0x057F, // Arcana Force I - The Magician
  0x0580, // Arcana Force III - The Empress
  0x0581, // Arcana Force IV - The Emperor
  0x0582, // Arcana Force VI - The Lovers
  0x0583, // Arcana Force VII - The Chariot
  0x0584, // Arcana Force XIV - Temperance
  0x0585, // Arcana Force XVIII - The Moon
  0x0586, // Arcana Force XXI - The World
  0x0600, // Arcana Knight Joker
  0x0601, // Arcane Barrier
  0x0524, // Arcanite Magician
  0x044A, // Archlord Kristya
  0x046B, // Armageddon Knight
  0x046F, // Armed Dragon LV10
  0x046C, // Armed Dragon LV3
  0x046D, // Armed Dragon LV5
  0x046E, // Armed Dragon LV7
  0x0602, // Armityle the Chaos Phantasm
  0x0525, // Armory Arm
  0x039E, // Arsenal Bug
  0x044C, // Athena
  0x067E, // Atlantean Attack Squad
  0x067F, // Atlantean Dragoons
  0x0680, // Atlantean Heavy Infantry
  0x0681, // Atlantean Marksman
  0x0470, // Attack and Receive
  0x0468, // Attack Guidance Armor
  0x0526, // Attack Pheromones
  0x0469, // Attack Reflector Unit
  0x0587, // Aurkus, Lightsworn Druid
  0x0403, // Autonomous Action Unit
  0x0603, // Babycerasaurus
  0x0471, // Backfire
  0x046A, // Backup Squad
  0x0604, // Barrier Statue of the Stormwinds
  0x03A0, // Battle Footballer
  0x0605, // Battle Mania
  0x0685, // Bazoo the Soul-Eater
  0x0682, // Beast King Barbaros
  0x0608, // Beast Machine King Barbaros Ür
  0x03A9, // Berserk Gorilla
  0x0475, // Berserker Soul
  0x03E5, // Big Bang Shot
  0x0606, // Big Evolution Pill
  0x0476, // Birdface
  0x0416, // Black Luster Soldier - Envoy of the Beginning
  0x0527, // Black Rose Dragon
  0x0380, // Black Tyranno
  0x0607, // Black-Winged Dragon
  0x03BE, // Blast Held by a Tribute
  0x0382, // Blasting The Ruins
  0x0528, // Blessed Winds
  0x0351, // Block Attack
  0x03FD, // Blowback Dragon
  0x0324, // Blue-Eyes Shining Dragon
  0x03FF, // Book of Life
  0x03AB, // Book of Moon
  0x0400, // Book of Taiyou
  0x0610, // Boot-Up Soldier - Dread Dynamo
  0x03D2, // Bottomless Shifting Sand
  0x0342, // Bowganian
  0x03C1, // Breaker the Magical Warrior
  0x0529, // Brionac, Dragon of the Ice Barrier
  0x0477, // Bubble Blaster
  0x0478, // Burden of the Mighty
  0x03AC, // Burning Algae
  0x039F, // Burning Land
  0x03EA, // Caius the Shadow Monarch
  0x0360, // Call of the Haunted
  0x0479, // Call of the Mummy
  0x047A, // Cannonball Spear Shellfish
  0x0385, // Card Destruction
  0x0326, // Card Of Sanctity
  0x0344, // Cat's Ear Tribe
  0x0588, // Celestia, Lightsworn Angel
  0x047B, // Celestial Sword - Eatos
  0x0328, // Chain Energy
  0x052A, // Chain Material
  0x0609, // Chain Strike
  0x060A, // Chain Summoning
  0x0683, // Chainsaw Insect
  0x03FE, // Chaos Command Magician
  0x0415, // Chaos Emperor Dragon - Envoy of the End
  0x03AA, // Chaos Greed
  0x0589, // Charge of the Light Brigade
  0x0684, // Charm of Shabti
  0x047C, // Chicken Game
  0x047D, // Chimeratech Fortress Dragon
  0x0436, // Chimeratech Overdragon
  0x058A, // Chrysalis Chicky
  0x058B, // Chrysalis Dolphin
  0x058C, // Chrysalis Mole
  0x058D, // Chrysalis Pantail
  0x058E, // Chrysalis Pinny
  0x068C, // Clear Vice Dragon
  0x047E, // Clock Tower Prison
  0x058F, // Cocoon Party
  0x0590, // Cocoon Rebirth
  0x0384, // Coffin Seller
  0x047F, // Cold Wave
  0x052B, // Colossal Fighter
  0x0591, // Colosseum - Cage of the Gladiator Beasts
  0x03C0, // Confiscation
  0x0592, // Contact
  0x0480, // Continuous Destruction Punch
  0x0593, // Convert Contact
  0x032B, // Copycat
  0x060B, // Coral Dragon
  0x033A, // Cost Down
  0x0450, // Court of Justice
  0x03CE, // Creature Swap
  0x060C, // Crimson Blader
  0x0594, // Cross Keeper
  0x060D, // Cross-Dimensional Duel
  0x052C, // Cup of Ace
  0x0345, // Cure Mermaid
  0x0383, // Curse Of Darkness
  0x045C, // Cyber Barrier Dragon
  0x03E7, // Cyber Dragon
  0x03E9, // Cyber End Dragon
  0x0481, // Cyber Kirin
  0x045D, // Cyber Laser Dragon
  0x0482, // Cyber Phoenix
  0x03E8, // Cyber Twin Dragon
  0x0483, // Cyber Valley
  0x0437, // Cybernetic Fusion Support
  0x068D, // Cybernetic Magician
  0x0484, // Cybernetic Zone
  0x0488, // D - Burst
  0x0489, // D - Force
  0x0485, // D - Tactics
  0x0486, // D - Time
  0x03BF, // D.D. Warrior
  0x052D, // Damage = Reptile
  0x0611, // Damage = Reptile
  0x0487, // Damage Polarizer
  0x03A1, // Dancing Fairy
  0x0460, // Dark Armed Dragon
  0x048A, // Dark Blade the Dragon Knight
  0x048E, // Dark City at Midnight
  0x052E, // Dark Contact
  0x0387, // Dark Driceratops
  0x03DB, // Dark Dust Spirit
  0x045E, // Dark End Dragon
  0x052F, // Dark Fusion
  0x048B, // Dark Grepher
  0x060E, // Dark Horus
  0x0530, // Dark Magic Attack
  0x0343, // Dark Magic Curtain
  0x0406, // Dark Magician of Chaos
  0x0386, // Dark Room Of Nightmare
  0x03C4, // Dark Snake Syndrome
  0x0531, // Dark Strike Fighter
  0x060F, // Darkblaze Dragon
  0x068E, // Darklord Desire
  0x03AD, // Darklord Marie
  0x048C, // Darklord Nurse Reficule
  0x048D, // Darkness Neosphere
  0x0401, // De-Fusion
  0x0612, // De-Synchro
  0x0322, // Deck Destruction Virus
  0x048F, // Decoy Dragon
  0x0407, // Dedication through Light and Darkness
  0x068F, // Deep Sea Diva
  0x0352, // Delinquent Duo
  0x0613, // Demise, King of Armageddon
  0x0490, // Des Counterblow
  0x03C2, // Des Kangaroo
  0x0346, // Des Koala
  0x0491, // Despair from the Dark
  0x0492, // Destiny Draw
  0x0493, // Destiny End Dragoon
  0x0494, // Destiny HERO - Captain Tenacious
  0x0495, // Destiny HERO - Dasher
  0x0496, // Destiny HERO - Defender
  0x0497, // Destiny HERO - Diamond Dude
  0x0498, // Destiny HERO - Disk Commander
  0x0499, // Destiny HERO - Dogma
  0x049A, // Destiny HERO - Doom Lord
  0x049B, // Destiny HERO - Double Dude
  0x049C, // Destiny HERO - Drawhand
  0x049D, // Destiny HERO - Dread Servant
  0x049E, // Destiny HERO - Dreadmaster
  0x049F, // Destiny HERO - Dreamer
  0x04A0, // Destiny HERO - Dynatag
  0x04A1, // Destiny HERO - Fear Monger
  0x04A2, // Destiny HERO - Malicious
  0x04A3, // Destiny HERO - Plasma
  0x03C7, // Dice Jar
  0x04A4, // Different Dimension Capsule
  0x0402, // Diffusion Wave-Motion
  0x04A5, // Dimension Fusion
  0x044F, // Divine Sanctuary
  0x04A6, // Divine Serpent Geh
  0x04AA, // Doctor D
  0x04A7, // Don Zaloog
  0x04AB, // Doppelganger
  0x0399, // Double Coston
  0x0686, // Double Cyclone
  0x04A8, // Double Spell
  0x0336, // Double Summon
  0x0614, // Double Tool C&D
  0x0533, // Dragon Ravine
  0x0534, // Dragon Shrine
  0x0626, // Dragon's Mirror
  0x04A9, // Dragon's Rage
  0x04B2, // Drain Time
  0x0353, // Draining Shield
  0x068A, // Dramatic Rescue
  0x0532, // Dried Winds
  0x03C3, // Drillago
  0x03A3, // Drop Off
  0x03E1, // Dust Tornado
  0x042E, // E - Emergency Call
  0x0365, // Ebon Magician Curran
  0x03E2, // Ectoplasmer
  0x0595, // Ehren, Lightsworn Monk
  0x0421, // Elemental HERO Absolute Zero
  0x0596, // Elemental HERO Air Neos
  0x0597, // Elemental HERO Aqua Neos
  0x03EE, // Elemental HERO Avian
  0x03F3, // Elemental HERO Bladedge
  0x0434, // Elemental HERO Blazeman
  0x03F1, // Elemental HERO Bubbleman
  0x03EF, // Elemental HERO Burstinatrix
  0x0432, // Elemental HERO Captain Gold
  0x0598, // Elemental HERO Chaos Neos
  0x03F4, // Elemental HERO Clayman
  0x0599, // Elemental HERO Dark Neos
  0x0411, // Elemental HERO Electrum
  0x0426, // Elemental HERO Escuridao
  0x040B, // Elemental HERO Flame Wingman
  0x059A, // Elemental HERO Flare Neos
  0x0424, // Elemental HERO Flash
  0x0425, // Elemental HERO Gaia
  0x059B, // Elemental HERO Glow Neos
  0x059C, // Elemental HERO Grand Neos
  0x041D, // Elemental HERO Great Tornado
  0x041A, // Elemental HERO Heat
  0x0433, // Elemental HERO Ice Edge
  0x0428, // Elemental HERO Inferno
  0x041F, // Elemental HERO Knospe
  0x041B, // Elemental HERO Lady Heat
  0x059D, // Elemental HERO Magma Neos
  0x0410, // Elemental HERO Mariner
  0x03F5, // Elemental HERO Mudballman
  0x059E, // Elemental HERO Nebula Neos
  0x0429, // Elemental HERO Necroid Shaman
  0x0412, // Elemental HERO Necroshade
  0x0417, // Elemental HERO Neos
  0x041C, // Elemental HERO Neos Alius
  0x0419, // Elemental HERO Ocean
  0x0409, // Elemental HERO Phoenix Enforcer
  0x042A, // Elemental HERO Plasma Vice
  0x0420, // Elemental HERO Poison Rose
  0x0404, // Elemental HERO Rampart Blaster
  0x040C, // Elemental HERO Shining Flare Wingman
  0x040A, // Elemental HERO Shining Phoenix Enforcer
  0x03F0, // Elemental HERO Sparkman
  0x0408, // Elemental HERO Steam Healer
  0x059F, // Elemental HERO Storm Neos
  0x0435, // Elemental HERO Stratos
  0x040D, // Elemental HERO Tempest
  0x041E, // Elemental HERO Terra Firma
  0x0427, // Elemental HERO The Shining
  0x040F, // Elemental HERO Thunder Giant
  0x0423, // Elemental HERO Voltic
  0x0422, // Elemental HERO Wild Wingman
  0x040E, // Elemental HERO Wildedge
  0x03F2, // Elemental HERO Wildheart
  0x0418, // Elemental HERO Woodsman
  0x04AC, // Emergency Provisions
  0x0615, // End of the World
  0x0690, // Enraged Battle Ox
  0x0535, // Evil Dragon Ananta
  0x0536, // Evil HERO Dark Gaia
  0x0537, // Evil HERO Infernal Gainer
  0x0538, // Evil HERO Infernal Prodigy
  0x0539, // Evil HERO Infernal Sniper
  0x053A, // Evil HERO Inferno Wing
  0x053B, // Evil HERO Lightning Golem
  0x053C, // Evil HERO Malicious Edge
  0x053D, // Evil HERO Malicious Fiend
  0x053E, // Evil HERO Wild Cyclone
  0x0616, // Evolzar Dolkka
  0x032A, // Exchange
  0x0617, // Exchange of the Spirit
  0x04AD, // Exodius the Ultimate Forbidden Lord
  0x0618, // Factory of 100 Machines
  0x0339, // Fairy Box
  0x033E, // Familiar Knight
  0x04AE, // Fatal Abacus
  0x04AF, // Felgrand Dragon
  0x03AE, // Fenrir
  0x0619, // Field Barrier
  0x04B3, // Fields Sanctuary
  0x039C, // Final Countdown
  0x03D3, // Fire Princess
  0x04B0, // Fires of Doomsday
  0x061A, // Flame Ruler
  0x0691, // Fog King
  0x0687, // Forbidden Chalice
  0x0688, // Forbidden Dress
  0x0689, // Forbidden Lance
  0x04B1, // Forced Requisition
  0x068B, // Forgotten Temple of the Deep
  0x061B, // Formula Synchron
  0x061C, // Fossil Excavation
  0x0694, // Fusilier Dragon, the Dual-Mode Beast
  0x04B4, // Fusion Gate
  0x042B, // Fusion Recovery
  0x043A, // Fusion Sage
  0x0431, // Future Fusion
  0x061D, // Gadget Box
  0x0692, // Gagagigo the Risen
  0x05A1, // Garoth, Lightsworn Warrior
  0x061E, // Geartown
  0x03DC, // Ghost Knight of Jackal
  0x04B5, // Gift Card
  0x037C, // Gift Of The Mystical Elf
  0x037A, // Gilasaurus
  0x05A2, // Gladiator Beast Alexander
  0x05A3, // Gladiator Beast Andabata
  0x05A4, // Gladiator Beast Andal
  0x05A5, // Gladiator Beast Attorix
  0x05A6, // Gladiator Beast Augustus
  0x05A8, // Gladiator Beast Bestiari
  0x05A9, // Gladiator Beast Darius
  0x05AA, // Gladiator Beast Dimacari
  0x05AB, // Gladiator Beast Equeste
  0x05AC, // Gladiator Beast Essedarii
  0x05AD, // Gladiator Beast Gaiodiaz
  0x05AE, // Gladiator Beast Gyzarus
  0x05AF, // Gladiator Beast Heraklinos
  0x05B0, // Gladiator Beast Hoplomus
  0x05B1, // Gladiator Beast Laquari
  0x05B2, // Gladiator Beast Murmillo
  0x05B3, // Gladiator Beast Nerokius
  0x05B4, // Gladiator Beast Octavius
  0x05B5, // Gladiator Beast Retiari
  0x05B6, // Gladiator Beast Sagittarii
  0x05B7, // Gladiator Beast Samnite
  0x05B8, // Gladiator Beast Secutor
  0x05B9, // Gladiator Beast Spartacus
  0x05BA, // Gladiator Beast Torax
  0x05BB, // Gladiator Beast Tygerius
  0x05BC, // Gladiator Beast War Chariot
  0x05BD, // Gladiator Beast's Battle Archfiend Shield
  0x05BE, // Gladiator Beast's Battle Gladius
  0x05A7, // Gladiator Beast's Battle Halberd
  0x05BF, // Gladiator Beast's Battle Manica
  0x061F, // Gladiator Proving Ground
  0x05C0, // Glorious Illusion
  0x03A4, // Goblin King
  0x034E, // Goblin Thief
  0x04B6, // Goddess Bow
  0x0693, // Golden Homunculus
  0x04B7, // Gorz the Emissary of Darkness
  0x053F, // Goyo Guardian
  0x0388, // Graceful Charity
  0x03A8, // Graceful Dice
  0x05A0, // Gragonith, Lightsworn Dragon
  0x03A5, // Granadora
  0x0620, // Grand Convergence
  0x04B8, // Granmarg the Rock Monarch
  0x0695, // Gravekeeper's Cannonholder
  0x0696, // Gravekeeper's Chief
  0x0697, // Gravekeeper's Commandant
  0x0698, // Gravekeeper's Curse
  0x0699, // Gravekeeper's Descendant
  0x069A, // Gravekeeper's Guard
  0x069B, // Gravekeeper's Inscription
  0x069C, // Gravekeeper's Priestess
  0x069D, // Gravekeeper's Recruiter
  0x03C6, // Gravekeeper's Servant
  0x069E, // Gravekeeper's Shaman
  0x069F, // Gravekeeper's Spear Soldier
  0x06A0, // Gravekeeper's Spy
  0x06A1, // Gravekeeper's Stele
  0x06A2, // Gravekeeper's Trap
  0x06A3, // Gravekeeper's Vassal
  0x06B0, // Gravekeeper's Visionary
  0x06B1, // Gravekeeper's Watcher
  0x037B, // Gravity Bind
  0x0389, // Great Maju Garzett
  0x0621, // Great Poseidon Beetle
  0x0622, // Green Baboon, Defender of the Forest
  0x04B9, // Green Gadget
  0x0394, // Gren Maju Da Eiza
  0x0540, // Grinder Golem
  0x04BA, // Ground Collapse
  0x0376, // Guardian Angel Joan
  0x04BE, // Guardian Eatos
  0x0348, // Guardian Treasure
  0x0623, // Gungnir, Dragon of the Ice Barrier
  0x03A7, // Gyaku-Gire Panda
  0x042D, // H - Heated Heart
  0x06A4, // Half Counter
  0x0472, // Hamon, Lord of Striking Thunder
  0x0541, // Harpie Channeler
  0x0542, // Harpie Dancer
  0x0543, // Harpie Harpist
  0x03F6, // Harpie Lady 1
  0x03F7, // Harpie Lady 2
  0x03F8, // Harpie Lady 3
  0x0544, // Harpie Queen
  0x0546, // Harpie's Pet Phantasmal Dragon
  0x0545, // Harpies' Hunting Ground
  0x034F, // Hayabusa Knight
  0x0451, // Hecatrice
  0x06AA, // Helios - The Primordial Sun
  0x06A9, // Helios Duo Megistus
  0x06AB, // Helios Trice Megistus
  0x04BF, // Herald of Creation
  0x0547, // Herald of Perfection
  0x0548, // Herald of Ultimateness
  0x0624, // Herald of Ultimateness
  0x04BB, // Hero Flash!!
  0x0549, // Hero Kid
  0x04C0, // Holactie the Creator of Light
  0x0625, // Honest
  0x04C2, // Horus the Black Flame Dragon LV4
  0x04C3, // Horus the Black Flame Dragon LV6
  0x04C1, // Horus the Black Flame Dragon LV8
  0x054A, // Humid Winds
  0x0627, // Hunting Instinct
  0x03A6, // Hyper Hammerhead
  0x054B, // Hysteric Party
  0x054C, // Hysteric Sign
  0x0628, // Icarus Attack
  0x0393, // Imperial Order
  0x06A5, // Infected Mail
  0x06A6, // Inferno Fire Blast
  0x06A7, // Inferno Tempest
  0x04BC, // Insect Imitation
  0x04BD, // Instant Fusion
  0x05C1, // Instant Neo Space
  0x03D4, // Invader of the Throne
  0x0449, // Iofiel
  0x054D, // Ipiria
  0x05C2, // Jain, Lightsworn Paladin
  0x0349, // Jar of Greed
  0x03C5, // Jar Robber
  0x05C3, // Jenis, Lightsworn Mender
  0x04C4, // Jowgen the Spiritualist
  0x03C9, // Jowls of Dark Demise
  0x04C5, // Judgment Dragon
  0x0629, // Junk Synchron
  0x054E, // Junk Warrior
  0x0379, // Just Deserts
  0x0392, // KA-2 Des Scissors
  0x032D, // Kaibaman
  0x03DD, // Kaiser Colosseum
  0x0361, // Kaiser Glider
  0x04C6, // King Dragun
  0x04C7, // King of the Swamp
  0x04CB, // King Tiger Wanghu
  0x03CA, // Kishido Spirit
  0x05C4, // Knight of Pentacles
  0x03C8, // Knight's Title
  0x04C8, // Kuribandit
  0x06AC, // Lady of D.
  0x04C9, // Last Turn
  0x04CA, // Legendary Flame Lord
  0x04CC, // Lekunga
  0x06A8, // Lemuria, the Forgotten City
  0x03CF, // Lesser Fiend
  0x06AD, // Level Eater
  0x03FC, // Level Limit - Area A
  0x03BB, // Level Limit Area B
  0x062A, // Level Tuning
  0x03E3, // Levia Dragon Daedalus
  0x062B, // Leviair the Sea Dragon
  0x062C, // Life Stream Dragon
  0x04CD, // Light and Darkness Dragon
  0x05C5, // Light Barrier
  0x045F, // Light End Dragon
  0x05C6, // Light Force
  0x05C7, // Light of Destruction
  0x05C8, // Light Spiral
  0x0550, // Lightning Warrior
  0x06AE, // Lightray Daedalus
  0x06AF, // Lightray Gearfried
  0x054F, // Lightserpent
  0x05C9, // Lightsworn Barrier
  0x05CA, // Lightsworn Sabre
  0x0378, // Limiter Removal
  0x0551, // Lonefire Blossom
  0x05CB, // Lumina, Lightsworn Summoner
  0x034C, // Luster Dragon
  0x05CC, // Lyla, Lightsworn Sorceress
  0x062D, // Macro Cosmos
  0x034A, // Mad Sword Beast
  0x032C, // Mage Power
  0x0350, // Magic Cylinder
  0x033C, // Magic Jammer
  0x062E, // Magical Arm Shield
  0x04CE, // Magical Dimension
  0x04CF, // Magical Hats
  0x062F, // Magical Marionette
  0x03AF, // Magical Merchant
  0x04D0, // Magical Plant Mandragola
  0x04D1, // Magical Scientist
  0x04D2, // Magical Stone Excavation
  0x0630, // Magician's Circle
  0x0323, // Magician's Valkyria
  0x0631, // Magna Drago
  0x04D3, // Majestic Mech - Goryu
  0x03E0, // Maju Garzett
  0x03BA, // Man-Thro-Thro
  0x04D4, // Manju of the Ten Thousand Hands
  0x035C, // Marauding Captain
  0x04D5, // Marshmallon
  0x0373, // Maryokutai
  0x04D6, // Mask of Dispel
  0x0338, // Mask of Restrict
  0x04D7, // Mask of the Accursed
  0x06B2, // Master Hyperion
  0x0398, // Mataza the Zapper
  0x04D8, // Mausoleum of the Emperor
  0x06BD, // Maxx C
  0x04D9, // Mazera DeVille
  0x0375, // Mefist The Infernal General
  0x0374, // Mermaid Knight
  0x04DA, // Metamorphosis
  0x0354, // Meteor of Destruction
  0x04DB, // Meteorain
  0x06B3, // Mezuki
  0x05CD, // Michael, the Arch-Lightsworn
  0x0444, // Mighty Angel Virch
  0x05CE, // Minerva, the Exalted Lightsworn
  0x05CF, // Miracle Contact
  0x0413, // Miracle Fusion
  0x0632, // Mirage Dragon
  0x04DC, // Mirage of Nightmare
  0x03FB, // Mirror Force
  0x03DF, // Mirror Wall
  0x03EB, // Mobius the Frost Monarch
  0x0363, // Moister Creature
  0x04DD, // Molten Zombie
  0x0552, // Molting Escape
  0x04DE, // Monster Gate
  0x04DF, // Monster Recovery
  0x0633, // Montage Dragon
  0x05D0, // Moon Token
  0x04E0, // Morale Boost
  0x06B5, // Moray of Greed
  0x0634, // Morphtronic Accelerator
  0x0635, // Morphtronic Bind
  0x0636, // Morphtronic Boarden
  0x0637, // Morphtronic Boomboxen
  0x0638, // Morphtronic Cameran
  0x0639, // Morphtronic Celfon
  0x063A, // Morphtronic Clocken
  0x063B, // Morphtronic Converter
  0x063C, // Morphtronic Cord
  0x063D, // Morphtronic Datatron
  0x063E, // Morphtronic Earfon
  0x063F, // Morphtronic Engine
  0x0640, // Morphtronic Forcefield
  0x0641, // Morphtronic Impact Return
  0x0642, // Morphtronic Lantron
  0x0643, // Morphtronic Magnen
  0x0644, // Morphtronic Magnen Bar
  0x0645, // Morphtronic Map
  0x064E, // Morphtronic Mix-up
  0x0646, // Morphtronic Monitron
  0x0647, // Morphtronic Radion
  0x0648, // Morphtronic Remoten
  0x0649, // Morphtronic Repair Unit
  0x064A, // Morphtronic Rusty Engine
  0x064B, // Morphtronic Scannen
  0x064C, // Morphtronic Scopen
  0x064D, // Morphtronic Slingen
  0x064F, // Morphtronic Smartfon
  0x0650, // Morphtronic Staplen
  0x0651, // Morphtronic Telefon
  0x0652, // Morphtronic Vacuumen
  0x0653, // Morphtronic Videon
  0x04E1, // Mucus Yolk
  0x0553, // Mystic Mine
  0x034D, // Mystical Shine Ball
  0x0334, // Mystical Space Typhoon
  0x04E2, // Mystik Wok
  0x0654, // Naturia Beast
  0x06B4, // Necroface
  0x04E3, // Necrovalley
  0x0391, // Needle Burrower
  0x04E4, // Needle Wall
  0x035A, // Negate Attack
  0x0397, // Negative Energy
  0x05D1, // Neo Space
  0x05D2, // Neo Space Connector
  0x05D3, // Neo-Spacian Air Hummingbird
  0x05D4, // Neo-Spacian Aqua Dolphin
  0x05D5, // Neo-Spacian Dark Panther
  0x05D6, // Neo-Spacian Flare Scarab
  0x05D7, // Neo-Spacian Glow Moss
  0x05D8, // Neo-Spacian Grand Mole
  0x04E5, // Neos Wiseman
  0x05D9, // NEX
  0x05DA, // NEXT
  0x036E, // Nightmare Horse
  0x03DE, // Nightmare Wheel
  0x0655, // Nitro Warrior
  0x06BA, // Number 39: Utopia
  0x04E6, // Numinous Healer
  0x0430, // O - Oversoul
  0x06BE, // Obliterate!!! Blaze
  0x0337, // Obnoxious Celtic Guardian
  0x06BB, // Ocean Dragon Lord - Neo-Daedalus
  0x0554, // Offering to the Snake Deity
  0x06B6, // Oil
  0x04E7, // Ojama King
  0x034B, // Ojama Trio
  0x06B7, // One Day of Peace
  0x0555, // Oshaleon
  0x04E8, // Over Destiny
  0x065F, // Overflowing Treasure
  0x0438, // Overload Fusion
  0x04E9, // Painful Choice
  0x0325, // Paladin Of White Dragon
  0x04EA, // Pandemonium
  0x05DB, // Pentacle of Ace
  0x0377, // Peten The Dark Clown
  0x04EB, // Photon Generator Unit
  0x0362, // Piranha Army
  0x04EC, // Poison of the Old Man
  0x03E6, // Polymerization
  0x06BC, // Poseidra, the Atlantean Dragon
  0x03CB, // Possessed Dark Soul
  0x06B8, // Pot of Avarice
  0x0439, // Power Bond
  0x0656, // Power Filter
  0x0556, // Power Tool Dragon
  0x039A, // Precious Cards From Beyond
  0x0452, // Premature Burial
  0x04EF, // Prophecy
  0x04ED, // Protector of the Sanctuary
  0x03EC, // Proto-Cyber Dragon
  0x0657, // Pseudo Space
  0x0332, // Pyramid of Light
  0x06BF, // Queen's Pawn
  0x042F, // R - Righteous Justice
  0x05DC, // Raiden, Hand of the Lightsworn
  0x04EE, // Raigeki Break
  0x0356, // Rain of Mercy
  0x0658, // Rainbow Dark Dragon
  0x0335, // Rare Metal Dragon
  0x03B0, // Raregold Armor
  0x0474, // Raviel, Lord of Phantasms
  0x05DD, // Realm of Light
  0x0396, // Reaper on the Nightmare
  0x04F0, // Reaper Scythe - Dreadscythe
  0x06B9, // Reasoning
  0x037D, // Reckless Greed
  0x0557, // Red Dragon Archfiend
  0x04F2, // Red Gadget
  0x04F1, // Red-Eyes Darkness Metal Dragon
  0x04F3, // Relay Soul
  0x035B, // Reload
  0x0559, // Reptilianne Gardna
  0x055A, // Reptilianne Gorgon
  0x055B, // Reptilianne Hydra
  0x055C, // Reptilianne Medusa
  0x055D, // Reptilianne Naga
  0x055E, // Reptilianne Poison
  0x0558, // Reptilianne Rage
  0x055F, // Reptilianne Scylla
  0x0560, // Reptilianne Servant
  0x0561, // Reptilianne Spawn
  0x0562, // Reptilianne Vaskii
  0x0563, // Reptilianne Viper
  0x05DE, // Rescue Cat
  0x05DF, // Rescue Rabbit
  0x0564, // Return of the Dragon Lords
  0x05E0, // Reversal of Fate
  0x04F4, // Reverse of Reverse
  0x03B6, // Ring of Destruction
  0x05E1, // Rinyan, Lightsworn Rogue
  0x033F, // Riryoku
  0x06C0, // Rite of Spirit
  0x03B5, // Rivalry of Warlords
  0x0659, // Road Warrior
  0x035E, // Robbin' Goblin
  0x035F, // Robbin' Zombie
  0x04F5, // Rocket Hermos Cannon
  0x04F6, // Rope of Life
  0x0395, // Royal Decree
  0x03CC, // Royal Knight
  0x04F7, // Royal Magical Library
  0x06C2, // Royal Tribute
  0x05E2, // Ryko, Lightsworn Hunter
  0x03DA, // Ryu-Kishin Clown
  0x0341, // Sage's Stone
  0x06C3, // Salvage
  0x0372, // Sasuke Samurai
  0x03B7, // Sasuke Samurai #2
  0x03B8, // Sasuke Samurai #3
  0x04F8, // Scapegoat
  0x065A, // Scrap-Iron Scarecrow
  0x033D, // Seal of Orichalcos
  0x04F9, // Second Coin Toss
  0x035D, // Secret Barrel
  0x04FA, // Secret Village of the Spellcasters
  0x036C, // Self-Destruct Button
  0x0448, // Seraphim Blaster
  0x03B9, // Servant of Catabolism
  0x03B4, // Seven Tools of the Bandit
  0x06C4, // Shard of Greed
  0x04FB, // Share the Pain
  0x0447, // Shatiel
  0x0327, // Shield And Sword
  0x05E3, // Shire, Lightsworn Spirit
  0x065B, // Silent Magician LV4
  0x065C, // Silent Magician LV8
  0x06C6, // Silent Swordsman LV3
  0x06C7, // Silent Swordsman LV5
  0x06C8, // Silent Swordsman LV7
  0x0565, // Silver's Cry
  0x04FC, // Sixth Sense
  0x0347, // Skill Drain
  0x04FD, // Skilled Dark Magician
  0x04FE, // Skilled White Magician
  0x036D, // Skull Invitation
  0x042C, // Skyscraper
  0x0501, // Skyscraper 2 - Hero City
  0x0566, // Snake Rain
  0x0567, // Snake Whistle
  0x0357, // Solar Flare Dragon
  0x038E, // Solar Ray
  0x05E4, // Solar Recharge
  0x04FF, // Solemn Judgment
  0x038F, // Solemn Wishes
  0x0321, // Sorcerer of Dark Magic
  0x0333, // Soul Exchange
  0x06C1, // Soul Levy
  0x038D, // Soul Taker
  0x06C9, // Soul-Absorbing Bone Tower
  0x0500, // Spark Blaster
  0x0340, // Spear Dragon
  0x0502, // Spell Absorption
  0x0329, // Spell Canceller
  0x065D, // Spell Chronicle
  0x03F9, // Spell Economics
  0x065E, // Spell Gear
  0x0660, // Spell Striker
  0x0503, // Sphinx Teleia
  0x06CA, // Spined Gillman
  0x03D6, // Spirit Caller
  0x03A2, // Spirit of the Breeze
  0x03D0, // Spirit of the Pot of Greed
  0x03B1, // Spirit Reaper
  0x03BC, // Spirit Ryu
  0x0331, // St Joan
  0x0568, // Stardust Dragon
  0x0504, // Statue of the Wicked
  0x0505, // Staunch Defender
  0x0390, // Stealth Bird
  0x0506, // Stray Lambs
  0x0507, // Stronghold the Moving Fortress
  0x06CB, // Substitoad
  0x05E5, // Suit of Sword X
  0x0508, // Summoner Monk
  0x0509, // Summoner of Illusions
  0x050A, // Super Polymerization
  0x06C5, // Surface
  0x036B, // Swift Gaia The Fierce Knight
  0x0661, // T.G. Hyper Librarian
  0x0662, // Tatsunoko
  0x050B, // Terraforming
  0x0371, // Terrorking Salmon
  0x044B, // Tethys, Goddess of Light
  0x0569, // That Grass Looks Greener
  0x050C, // The A. Forces
  0x0381, // The Agent Of Creation - Venus
  0x06CC, // The Agent of Destruction - Venus
  0x06CD, // The Agent of Entropy - Uranus
  0x0414, // The Agent of Force - Mars
  0x050D, // The Agent of Judgment - Saturn
  0x06CE, // The Agent of Miracles - Jupiter
  0x06DA, // The Agent of Mystery - Earth
  0x050E, // The Agent of Wisdom - Mercury
  0x043D, // The Big Saturn
  0x0441, // The Blazing Mars
  0x06D1, // The Calculator
  0x050F, // The Claw of Hermos
  0x0510, // The Creator
  0x0511, // The Creator Incarnate
  0x036A, // The Dark Door
  0x0440, // The Despair Uranus
  0x0512, // The Eye of Timaeus
  0x0513, // The Fang of Critias
  0x03D5, // The Flute of Summoning Dragon
  0x0370, // The Forceful Sentry
  0x043F, // The Grand Jupiter
  0x0514, // The Law of the Normal
  0x0515, // The Legendary Exodia Incarnate
  0x056A, // The Melody of Awakening Dragon
  0x06CF, // The Sacred Waters in the Sky
  0x03FA, // The Sanctuary in the Sky
  0x0516, // The Shallow Grave
  0x043C, // The Splendid Venus
  0x0442, // The Suppression Pluto
  0x0443, // The Supremacy Sun
  0x03CD, // The Thing in the Crater
  0x0456, // The Tricky
  0x043E, // The Tripper Mercury
  0x043B, // The Tyrant Neptune
  0x056B, // The White Stone of Ancients
  0x056C, // The White Stone of Legend
  0x0459, // The Wicked Avatar
  0x0457, // The Wicked Dreadroot
  0x0458, // The Wicked Eraser
  0x03E4, // Theban Nightmare
  0x0517, // Theinen the Great Sphinx
  0x0518, // Thestalos the Firestorm Monarch
  0x0369, // Thousand Energy
  0x038C, // Thousand Knives
  0x05E6, // Thumbs Down
  0x03B2, // Thunder Crash
  0x06D2, // Thunder End Dragon
  0x0368, // Time Seal
  0x0445, // Tiny Angel
  0x0355, // Toll
  0x051A, // Toon World
  0x051B, // Tornado Bird
  0x0519, // Tornado Wall
  0x03B3, // Torpedo Fish
  0x05E7, // Tour of Doom
  0x045B, // Trade-In
  0x051C, // Trap Dustshoot
  0x06D3, // Treeborn Frog
  0x056D, // Triangle Ecstasy Spark
  0x038A, // Triangle Power
  0x045A, // Tribute Doll
  0x0663, // Trishula, Dragon of the Ice Barrier
  0x05E8, // Trojan Gladiator Beast
  0x06D4, // Troop Dragon
  0x06D5, // Tualatin
  0x0664, // Tuningware
  0x0665, // Turbo Booster
  0x0666, // Turbo Cannon
  0x0667, // Turbo Rocket
  0x0668, // Turbo Synchron
  0x05E9, // Twilight Twin Dragons
  0x038B, // Twin Swords of Flashing Light - Tryce
  0x06D0, // Twister
  0x0669, // Tyranno Infinity
  0x039B, // Tyrant Dragon
  0x066A, // Ultimate Ancient Gear Golem
  0x051D, // Ultimate Obedient Fiend
  0x032E, // Ultimate Offering
  0x066B, // Ultimate Tyranno
  0x032F, // United We Stand
  0x066C, // Unstable Evolution
  0x0359, // Upstart Goblin
  0x066D, // Urgent Tuning
  0x0473, // Uria, Lord of Searing Flames
  0x044D, // Valhalla, Hall of the Fallen
  0x036F, // Vampire Baby
  0x05EA, // Vanquishing Light
  0x03D7, // Vengeful Bog Spirit
  0x056E, // Vennominaga the Deity of Poisonous Snakes
  0x056F, // Vennominon the King of Poisonous Snakes
  0x0570, // Venom Boa
  0x0571, // Venom Burn
  0x0572, // Venom Cobra
  0x0573, // Venom Serpent
  0x0574, // Venom Shot
  0x0575, // Venom Snake
  0x0576, // Venom Swamp
  0x06D6, // Victoria
  0x0577, // Viper's Rebirth
  0x03D8, // Wall of Revealing Light
  0x06D7, // Warm Worm
  0x066E, // Warrior of Atlantis
  0x0367, // Warrior of Zera
  0x051E, // Watapon
  0x066F, // Water Hazard
  0x0330, // Wave Motion Cannon
  0x0670, // Weapon Change
  0x0366, // Weather Report
  0x0671, // Wetlands
  0x051F, // White Dragon Ritual
  0x0364, // White Magician Pikeru
  0x06D8, // White-Horned Dragon
  0x0520, // Wild Nature's Release
  0x03D9, // World Suppression
  0x0521, // Wroughtweiler
  0x05EB, // Wulf, Lightsworn Beast
  0x0672, // X-Saber Airbellum
  0x0358, // Yata-Garasu
  0x0522, // Yellow Gadget
  0x0578, // Yowie
  0x0453, // Yubel
  0x0454, // Yubel - Terror Incarnate
  0x0455, // Yubel - The Ultimate Nightmare
  0x03D1, // Zaborg the Thunder Monarch
  0x06D9, // Zeradias, Herald of Heaven
  0x0446, // Zeriel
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
  22, // Amphibious Bugroth MK-3
  23, // An Owl of Luck
  24, // Ancient Fairy Dragon
  25, // Ancient Gear
  26, // Ancient Gear Beast
  27, // Ancient Gear Cannon
  28, // Ancient Gear Castle
  29, // Ancient Gear Drill
  30, // Ancient Gear Engineer
  31, // Ancient Gear Explosive
  32, // Ancient Gear Factory
  33, // Ancient Gear Fist
  34, // Ancient Gear Gadjiltron Chimera
  35, // Ancient Gear Gadjiltron Dragon
  36, // Ancient Gear Golem
  37, // Ancient Gear Knight
  38, // Ancient Gear Soldier
  39, // Ancient Gear Tank
  40, // Ancient Gear Workshop
  41, // Ancient Leaf
  42, // Ancient Rules
  43, // Ancient Sacred Wyvern
  44, // Andro Sphinx
  45, // Angel's Tear
  46, // Ante
  47, // Anti-Spell Fragrance
  48, // Appropriate
  49, // Aqua Jet
  50, // Arcana Call
  51, // Arcana Force 0 - The Fool
  52, // Arcana Force EX - The Dark Ruler
  53, // Arcana Force EX - The Light Ruler
  54, // Arcana Force I - The Magician
  55, // Arcana Force III - The Empress
  56, // Arcana Force IV - The Emperor
  57, // Arcana Force VI - The Lovers
  58, // Arcana Force VII - The Chariot
  59, // Arcana Force XIV - Temperance
  60, // Arcana Force XVIII - The Moon
  61, // Arcana Force XXI - The World
  62, // Arcana Knight Joker
  63, // Arcane Barrier
  64, // Arcanite Magician
  65, // Archlord Kristya
  66, // Armageddon Knight
  67, // Armed Dragon LV10
  68, // Armed Dragon LV3
  69, // Armed Dragon LV5
  70, // Armed Dragon LV7
  71, // Armityle the Chaos Phantasm
  72, // Armory Arm
  73, // Arsenal Bug
  74, // Athena
  75, // Atlantean Attack Squad
  76, // Atlantean Dragoons
  77, // Atlantean Heavy Infantry
  78, // Atlantean Marksman
  79, // Attack and Receive
  80, // Attack Guidance Armor
  81, // Attack Pheromones
  82, // Attack Reflector Unit
  83, // Aurkus, Lightsworn Druid
  84, // Autonomous Action Unit
  85, // Babycerasaurus
  86, // Backfire
  87, // Backup Squad
  88, // Barrier Statue of the Stormwinds
  89, // Battle Footballer
  90, // Battle Mania
  91, // Bazoo the Soul-Eater
  92, // Beast King Barbaros
  93, // Beast Machine King Barbaros Ür
  94, // Berserk Gorilla
  95, // Berserker Soul
  96, // Big Bang Shot
  97, // Big Evolution Pill
  98, // Birdface
  99, // Black Luster Soldier - Envoy of the Beginning
  100, // Black Rose Dragon
  101, // Black Tyranno
  102, // Black-Winged Dragon
  103, // Blast Held by a Tribute
  104, // Blasting The Ruins
  105, // Blessed Winds
  106, // Block Attack
  107, // Blowback Dragon
  108, // Blue-Eyes Shining Dragon
  109, // Book of Life
  110, // Book of Moon
  111, // Book of Taiyou
  112, // Boot-Up Soldier - Dread Dynamo
  113, // Bottomless Shifting Sand
  114, // Bowganian
  115, // Breaker the Magical Warrior
  116, // Brionac, Dragon of the Ice Barrier
  117, // Bubble Blaster
  118, // Burden of the Mighty
  119, // Burning Algae
  120, // Burning Land
  121, // Caius the Shadow Monarch
  122, // Call of the Haunted
  123, // Call of the Mummy
  124, // Cannonball Spear Shellfish
  125, // Card Destruction
  126, // Card Of Sanctity
  127, // Cat's Ear Tribe
  128, // Celestia, Lightsworn Angel
  129, // Celestial Sword - Eatos
  130, // Chain Energy
  131, // Chain Material
  132, // Chain Strike
  133, // Chain Summoning
  134, // Chainsaw Insect
  135, // Chaos Command Magician
  136, // Chaos Emperor Dragon - Envoy of the End
  137, // Chaos Greed
  138, // Charge of the Light Brigade
  139, // Charm of Shabti
  140, // Chicken Game
  141, // Chimeratech Fortress Dragon
  142, // Chimeratech Overdragon
  143, // Chrysalis Chicky
  144, // Chrysalis Dolphin
  145, // Chrysalis Mole
  146, // Chrysalis Pantail
  147, // Chrysalis Pinny
  148, // Clear Vice Dragon
  149, // Clock Tower Prison
  150, // Cocoon Party
  151, // Cocoon Rebirth
  152, // Coffin Seller
  153, // Cold Wave
  154, // Colossal Fighter
  155, // Colosseum - Cage of the Gladiator Beasts
  156, // Confiscation
  157, // Contact
  158, // Continuous Destruction Punch
  159, // Convert Contact
  160, // Copycat
  161, // Coral Dragon
  162, // Cost Down
  163, // Court of Justice
  164, // Creature Swap
  165, // Crimson Blader
  166, // Cross Keeper
  167, // Cross-Dimensional Duel
  168, // Cup of Ace
  169, // Cure Mermaid
  170, // Curse Of Darkness
  171, // Cyber Barrier Dragon
  172, // Cyber Dragon
  173, // Cyber End Dragon
  174, // Cyber Kirin
  175, // Cyber Laser Dragon
  176, // Cyber Phoenix
  177, // Cyber Twin Dragon
  178, // Cyber Valley
  179, // Cybernetic Fusion Support
  180, // Cybernetic Magician
  181, // Cybernetic Zone
  182, // D - Burst
  183, // D - Force
  184, // D - Tactics
  185, // D - Time
  186, // D.D. Warrior
  187, // Damage = Reptile
  188, // Damage = Reptile
  189, // Damage Polarizer
  190, // Dancing Fairy
  191, // Dark Armed Dragon
  192, // Dark Blade the Dragon Knight
  193, // Dark City at Midnight
  194, // Dark Contact
  195, // Dark Driceratops
  196, // Dark Dust Spirit
  197, // Dark End Dragon
  198, // Dark Fusion
  199, // Dark Grepher
  200, // Dark Horus
  201, // Dark Magic Attack
  202, // Dark Magic Curtain
  203, // Dark Magician of Chaos
  204, // Dark Room Of Nightmare
  205, // Dark Snake Syndrome
  206, // Dark Strike Fighter
  207, // Darkblaze Dragon
  208, // Darklord Desire
  209, // Darklord Marie
  210, // Darklord Nurse Reficule
  211, // Darkness Neosphere
  212, // De-Fusion
  213, // De-Synchro
  214, // Deck Destruction Virus
  215, // Decoy Dragon
  216, // Dedication through Light and Darkness
  217, // Deep Sea Diva
  218, // Delinquent Duo
  219, // Demise, King of Armageddon
  220, // Des Counterblow
  221, // Des Kangaroo
  222, // Des Koala
  223, // Despair from the Dark
  224, // Destiny Draw
  225, // Destiny End Dragoon
  226, // Destiny HERO - Captain Tenacious
  227, // Destiny HERO - Dasher
  228, // Destiny HERO - Defender
  229, // Destiny HERO - Diamond Dude
  230, // Destiny HERO - Disk Commander
  231, // Destiny HERO - Dogma
  232, // Destiny HERO - Doom Lord
  233, // Destiny HERO - Double Dude
  234, // Destiny HERO - Drawhand
  235, // Destiny HERO - Dread Servant
  236, // Destiny HERO - Dreadmaster
  237, // Destiny HERO - Dreamer
  238, // Destiny HERO - Dynatag
  239, // Destiny HERO - Fear Monger
  240, // Destiny HERO - Malicious
  241, // Destiny HERO - Plasma
  242, // Dice Jar
  243, // Different Dimension Capsule
  244, // Diffusion Wave-Motion
  245, // Dimension Fusion
  246, // Divine Sanctuary
  247, // Divine Serpent Geh
  248, // Doctor D
  249, // Don Zaloog
  250, // Doppelganger
  251, // Double Coston
  252, // Double Cyclone
  253, // Double Spell
  254, // Double Summon
  255, // Double Tool C&D
  256, // Dragon Ravine
  257, // Dragon Shrine
  258, // Dragon's Mirror
  259, // Dragon's Rage
  260, // Drain Time
  261, // Draining Shield
  262, // Dramatic Rescue
  263, // Dried Winds
  264, // Drillago
  265, // Drop Off
  266, // Dust Tornado
  267, // E - Emergency Call
  268, // Ebon Magician Curran
  269, // Ectoplasmer
  270, // Ehren, Lightsworn Monk
  271, // Elemental HERO Absolute Zero
  272, // Elemental HERO Air Neos
  273, // Elemental HERO Aqua Neos
  274, // Elemental HERO Avian
  275, // Elemental HERO Bladedge
  276, // Elemental HERO Blazeman
  277, // Elemental HERO Bubbleman
  278, // Elemental HERO Burstinatrix
  279, // Elemental HERO Captain Gold
  280, // Elemental HERO Chaos Neos
  281, // Elemental HERO Clayman
  282, // Elemental HERO Dark Neos
  283, // Elemental HERO Electrum
  284, // Elemental HERO Escuridao
  285, // Elemental HERO Flame Wingman
  286, // Elemental HERO Flare Neos
  287, // Elemental HERO Flash
  288, // Elemental HERO Gaia
  289, // Elemental HERO Glow Neos
  290, // Elemental HERO Grand Neos
  291, // Elemental HERO Great Tornado
  292, // Elemental HERO Heat
  293, // Elemental HERO Ice Edge
  294, // Elemental HERO Inferno
  295, // Elemental HERO Knospe
  296, // Elemental HERO Lady Heat
  297, // Elemental HERO Magma Neos
  298, // Elemental HERO Mariner
  299, // Elemental HERO Mudballman
  300, // Elemental HERO Nebula Neos
  301, // Elemental HERO Necroid Shaman
  302, // Elemental HERO Necroshade
  303, // Elemental HERO Neos
  304, // Elemental HERO Neos Alius
  305, // Elemental HERO Ocean
  306, // Elemental HERO Phoenix Enforcer
  307, // Elemental HERO Plasma Vice
  308, // Elemental HERO Poison Rose
  309, // Elemental HERO Rampart Blaster
  310, // Elemental HERO Shining Flare Wingman
  311, // Elemental HERO Shining Phoenix Enforcer
  312, // Elemental HERO Sparkman
  313, // Elemental HERO Steam Healer
  314, // Elemental HERO Storm Neos
  315, // Elemental HERO Stratos
  316, // Elemental HERO Tempest
  317, // Elemental HERO Terra Firma
  318, // Elemental HERO The Shining
  319, // Elemental HERO Thunder Giant
  320, // Elemental HERO Voltic
  321, // Elemental HERO Wild Wingman
  322, // Elemental HERO Wildedge
  323, // Elemental HERO Wildheart
  324, // Elemental HERO Woodsman
  325, // Emergency Provisions
  326, // End of the World
  327, // Enraged Battle Ox
  328, // Evil Dragon Ananta
  329, // Evil HERO Dark Gaia
  330, // Evil HERO Infernal Gainer
  331, // Evil HERO Infernal Prodigy
  332, // Evil HERO Infernal Sniper
  333, // Evil HERO Inferno Wing
  334, // Evil HERO Lightning Golem
  335, // Evil HERO Malicious Edge
  336, // Evil HERO Malicious Fiend
  337, // Evil HERO Wild Cyclone
  338, // Evolzar Dolkka
  339, // Exchange
  340, // Exchange of the Spirit
  341, // Exodius the Ultimate Forbidden Lord
  342, // Factory of 100 Machines
  343, // Fairy Box
  344, // Familiar Knight
  345, // Fatal Abacus
  346, // Felgrand Dragon
  347, // Fenrir
  348, // Field Barrier
  349, // Fields Sanctuary
  350, // Final Countdown
  351, // Fire Princess
  352, // Fires of Doomsday
  353, // Flame Ruler
  354, // Fog King
  355, // Forbidden Chalice
  356, // Forbidden Dress
  357, // Forbidden Lance
  358, // Forced Requisition
  359, // Forgotten Temple of the Deep
  360, // Formula Synchron
  361, // Fossil Excavation
  362, // Fusilier Dragon, the Dual-Mode Beast
  363, // Fusion Gate
  364, // Fusion Recovery
  365, // Fusion Sage
  366, // Future Fusion
  367, // Gadget Box
  368, // Gagagigo the Risen
  369, // Garoth, Lightsworn Warrior
  370, // Geartown
  371, // Ghost Knight of Jackal
  372, // Gift Card
  373, // Gift Of The Mystical Elf
  374, // Gilasaurus
  375, // Gladiator Beast Alexander
  376, // Gladiator Beast Andabata
  377, // Gladiator Beast Andal
  378, // Gladiator Beast Attorix
  379, // Gladiator Beast Augustus
  380, // Gladiator Beast Bestiari
  381, // Gladiator Beast Darius
  382, // Gladiator Beast Dimacari
  383, // Gladiator Beast Equeste
  384, // Gladiator Beast Essedarii
  385, // Gladiator Beast Gaiodiaz
  386, // Gladiator Beast Gyzarus
  387, // Gladiator Beast Heraklinos
  388, // Gladiator Beast Hoplomus
  389, // Gladiator Beast Laquari
  390, // Gladiator Beast Murmillo
  391, // Gladiator Beast Nerokius
  392, // Gladiator Beast Octavius
  393, // Gladiator Beast Retiari
  394, // Gladiator Beast Sagittarii
  395, // Gladiator Beast Samnite
  396, // Gladiator Beast Secutor
  397, // Gladiator Beast Spartacus
  398, // Gladiator Beast Torax
  399, // Gladiator Beast Tygerius
  400, // Gladiator Beast War Chariot
  401, // Gladiator Beast's Battle Archfiend Shield
  402, // Gladiator Beast's Battle Gladius
  403, // Gladiator Beast's Battle Halberd
  404, // Gladiator Beast's Battle Manica
  405, // Gladiator Proving Ground
  406, // Glorious Illusion
  407, // Goblin King
  408, // Goblin Thief
  409, // Goddess Bow
  410, // Golden Homunculus
  411, // Gorz the Emissary of Darkness
  412, // Goyo Guardian
  413, // Graceful Charity
  414, // Graceful Dice
  415, // Gragonith, Lightsworn Dragon
  416, // Granadora
  417, // Grand Convergence
  418, // Granmarg the Rock Monarch
  419, // Gravekeeper's Cannonholder
  420, // Gravekeeper's Chief
  421, // Gravekeeper's Commandant
  422, // Gravekeeper's Curse
  423, // Gravekeeper's Descendant
  424, // Gravekeeper's Guard
  425, // Gravekeeper's Inscription
  426, // Gravekeeper's Priestess
  427, // Gravekeeper's Recruiter
  428, // Gravekeeper's Servant
  429, // Gravekeeper's Shaman
  430, // Gravekeeper's Spear Soldier
  431, // Gravekeeper's Spy
  432, // Gravekeeper's Stele
  433, // Gravekeeper's Trap
  434, // Gravekeeper's Vassal
  435, // Gravekeeper's Visionary
  436, // Gravekeeper's Watcher
  437, // Gravity Bind
  438, // Great Maju Garzett
  439, // Great Poseidon Beetle
  440, // Green Baboon, Defender of the Forest
  441, // Green Gadget
  442, // Gren Maju Da Eiza
  443, // Grinder Golem
  444, // Ground Collapse
  445, // Guardian Angel Joan
  446, // Guardian Eatos
  447, // Guardian Treasure
  448, // Gungnir, Dragon of the Ice Barrier
  449, // Gyaku-Gire Panda
  450, // H - Heated Heart
  451, // Half Counter
  452, // Hamon, Lord of Striking Thunder
  453, // Harpie Channeler
  454, // Harpie Dancer
  455, // Harpie Harpist
  456, // Harpie Lady 1
  457, // Harpie Lady 2
  458, // Harpie Lady 3
  459, // Harpie Queen
  460, // Harpie's Pet Phantasmal Dragon
  461, // Harpies' Hunting Ground
  462, // Hayabusa Knight
  463, // Hecatrice
  464, // Helios - The Primordial Sun
  465, // Helios Duo Megistus
  466, // Helios Trice Megistus
  467, // Herald of Creation
  468, // Herald of Perfection
  469, // Herald of Ultimateness
  470, // Herald of Ultimateness
  471, // Hero Flash!!
  472, // Hero Kid
  473, // Holactie the Creator of Light
  474, // Honest
  475, // Horus the Black Flame Dragon LV4
  476, // Horus the Black Flame Dragon LV6
  477, // Horus the Black Flame Dragon LV8
  478, // Humid Winds
  479, // Hunting Instinct
  480, // Hyper Hammerhead
  481, // Hysteric Party
  482, // Hysteric Sign
  483, // Icarus Attack
  484, // Imperial Order
  485, // Infected Mail
  486, // Inferno Fire Blast
  487, // Inferno Tempest
  488, // Insect Imitation
  489, // Instant Fusion
  490, // Instant Neo Space
  491, // Invader of the Throne
  492, // Iofiel
  493, // Ipiria
  494, // Jain, Lightsworn Paladin
  495, // Jar of Greed
  496, // Jar Robber
  497, // Jenis, Lightsworn Mender
  498, // Jowgen the Spiritualist
  499, // Jowls of Dark Demise
  500, // Judgment Dragon
  501, // Junk Synchron
  502, // Junk Warrior
  503, // Just Deserts
  504, // KA-2 Des Scissors
  505, // Kaibaman
  506, // Kaiser Colosseum
  507, // Kaiser Glider
  508, // King Dragun
  509, // King of the Swamp
  510, // King Tiger Wanghu
  511, // Kishido Spirit
  512, // Knight of Pentacles
  513, // Knight's Title
  514, // Kuribandit
  515, // Lady of D.
  516, // Last Turn
  517, // Legendary Flame Lord
  518, // Lekunga
  519, // Lemuria, the Forgotten City
  520, // Lesser Fiend
  521, // Level Eater
  522, // Level Limit - Area A
  523, // Level Limit Area B
  524, // Level Tuning
  525, // Levia Dragon Daedalus
  526, // Leviair the Sea Dragon
  527, // Life Stream Dragon
  528, // Light and Darkness Dragon
  529, // Light Barrier
  530, // Light End Dragon
  531, // Light Force
  532, // Light of Destruction
  533, // Light Spiral
  534, // Lightning Warrior
  535, // Lightray Daedalus
  536, // Lightray Gearfried
  537, // Lightserpent
  538, // Lightsworn Barrier
  539, // Lightsworn Sabre
  540, // Limiter Removal
  541, // Lonefire Blossom
  542, // Lumina, Lightsworn Summoner
  543, // Luster Dragon
  544, // Lyla, Lightsworn Sorceress
  545, // Macro Cosmos
  546, // Mad Sword Beast
  547, // Mage Power
  548, // Magic Cylinder
  549, // Magic Jammer
  550, // Magical Arm Shield
  551, // Magical Dimension
  552, // Magical Hats
  553, // Magical Marionette
  554, // Magical Merchant
  555, // Magical Plant Mandragola
  556, // Magical Scientist
  557, // Magical Stone Excavation
  558, // Magician's Circle
  559, // Magician's Valkyria
  560, // Magna Drago
  561, // Majestic Mech - Goryu
  562, // Maju Garzett
  563, // Man-Thro-Thro
  564, // Manju of the Ten Thousand Hands
  565, // Marauding Captain
  566, // Marshmallon
  567, // Maryokutai
  568, // Mask of Dispel
  569, // Mask of Restrict
  570, // Mask of the Accursed
  571, // Master Hyperion
  572, // Mataza the Zapper
  573, // Mausoleum of the Emperor
  574, // Maxx C
  575, // Mazera DeVille
  576, // Mefist The Infernal General
  577, // Mermaid Knight
  578, // Metamorphosis
  579, // Meteor of Destruction
  580, // Meteorain
  581, // Mezuki
  582, // Michael, the Arch-Lightsworn
  583, // Mighty Angel Virch
  584, // Minerva, the Exalted Lightsworn
  585, // Miracle Contact
  586, // Miracle Fusion
  587, // Mirage Dragon
  588, // Mirage of Nightmare
  589, // Mirror Force
  590, // Mirror Wall
  591, // Mobius the Frost Monarch
  592, // Moister Creature
  593, // Molten Zombie
  594, // Molting Escape
  595, // Monster Gate
  596, // Monster Recovery
  597, // Montage Dragon
  598, // Moon Token
  599, // Morale Boost
  600, // Moray of Greed
  601, // Morphtronic Accelerator
  602, // Morphtronic Bind
  603, // Morphtronic Boarden
  604, // Morphtronic Boomboxen
  605, // Morphtronic Cameran
  606, // Morphtronic Celfon
  607, // Morphtronic Clocken
  608, // Morphtronic Converter
  609, // Morphtronic Cord
  610, // Morphtronic Datatron
  611, // Morphtronic Earfon
  612, // Morphtronic Engine
  613, // Morphtronic Forcefield
  614, // Morphtronic Impact Return
  615, // Morphtronic Lantron
  616, // Morphtronic Magnen
  617, // Morphtronic Magnen Bar
  618, // Morphtronic Map
  619, // Morphtronic Mix-up
  620, // Morphtronic Monitron
  621, // Morphtronic Radion
  622, // Morphtronic Remoten
  623, // Morphtronic Repair Unit
  624, // Morphtronic Rusty Engine
  625, // Morphtronic Scannen
  626, // Morphtronic Scopen
  627, // Morphtronic Slingen
  628, // Morphtronic Smartfon
  629, // Morphtronic Staplen
  630, // Morphtronic Telefon
  631, // Morphtronic Vacuumen
  632, // Morphtronic Videon
  633, // Mucus Yolk
  634, // Mystic Mine
  635, // Mystical Shine Ball
  636, // Mystical Space Typhoon
  637, // Mystik Wok
  638, // Naturia Beast
  639, // Necroface
  640, // Necrovalley
  641, // Needle Burrower
  642, // Needle Wall
  643, // Negate Attack
  644, // Negative Energy
  645, // Neo Space
  646, // Neo Space Connector
  647, // Neo-Spacian Air Hummingbird
  648, // Neo-Spacian Aqua Dolphin
  649, // Neo-Spacian Dark Panther
  650, // Neo-Spacian Flare Scarab
  651, // Neo-Spacian Glow Moss
  652, // Neo-Spacian Grand Mole
  653, // Neos Wiseman
  654, // NEX
  655, // NEXT
  656, // Nightmare Horse
  657, // Nightmare Wheel
  658, // Nitro Warrior
  659, // Number 39: Utopia
  660, // Numinous Healer
  661, // O - Oversoul
  662, // Obliterate!!! Blaze
  663, // Obnoxious Celtic Guardian
  664, // Ocean Dragon Lord - Neo-Daedalus
  665, // Offering to the Snake Deity
  666, // Oil
  667, // Ojama King
  668, // Ojama Trio
  669, // One Day of Peace
  670, // Oshaleon
  671, // Over Destiny
  672, // Overflowing Treasure
  673, // Overload Fusion
  674, // Painful Choice
  675, // Paladin Of White Dragon
  676, // Pandemonium
  677, // Pentacle of Ace
  678, // Peten The Dark Clown
  679, // Photon Generator Unit
  680, // Piranha Army
  681, // Poison of the Old Man
  682, // Polymerization
  683, // Poseidra, the Atlantean Dragon
  684, // Possessed Dark Soul
  685, // Pot of Avarice
  686, // Power Bond
  687, // Power Filter
  688, // Power Tool Dragon
  689, // Precious Cards From Beyond
  690, // Premature Burial
  691, // Prophecy
  692, // Protector of the Sanctuary
  693, // Proto-Cyber Dragon
  694, // Pseudo Space
  695, // Pyramid of Light
  696, // Queen's Pawn
  697, // R - Righteous Justice
  698, // Raiden, Hand of the Lightsworn
  699, // Raigeki Break
  700, // Rain of Mercy
  701, // Rainbow Dark Dragon
  702, // Rare Metal Dragon
  703, // Raregold Armor
  704, // Raviel, Lord of Phantasms
  705, // Realm of Light
  706, // Reaper on the Nightmare
  707, // Reaper Scythe - Dreadscythe
  708, // Reasoning
  709, // Reckless Greed
  710, // Red Dragon Archfiend
  711, // Red Gadget
  712, // Red-Eyes Darkness Metal Dragon
  713, // Relay Soul
  714, // Reload
  715, // Reptilianne Gardna
  716, // Reptilianne Gorgon
  717, // Reptilianne Hydra
  718, // Reptilianne Medusa
  719, // Reptilianne Naga
  720, // Reptilianne Poison
  721, // Reptilianne Rage
  722, // Reptilianne Scylla
  723, // Reptilianne Servant
  724, // Reptilianne Spawn
  725, // Reptilianne Vaskii
  726, // Reptilianne Viper
  727, // Rescue Cat
  728, // Rescue Rabbit
  729, // Return of the Dragon Lords
  730, // Reversal of Fate
  731, // Reverse of Reverse
  732, // Ring of Destruction
  733, // Rinyan, Lightsworn Rogue
  734, // Riryoku
  735, // Rite of Spirit
  736, // Rivalry of Warlords
  737, // Road Warrior
  738, // Robbin' Goblin
  739, // Robbin' Zombie
  740, // Rocket Hermos Cannon
  741, // Rope of Life
  742, // Royal Decree
  743, // Royal Knight
  744, // Royal Magical Library
  745, // Royal Tribute
  746, // Ryko, Lightsworn Hunter
  747, // Ryu-Kishin Clown
  748, // Sage's Stone
  749, // Salvage
  750, // Sasuke Samurai
  751, // Sasuke Samurai #2
  752, // Sasuke Samurai #3
  753, // Scapegoat
  754, // Scrap-Iron Scarecrow
  755, // Seal of Orichalcos
  756, // Second Coin Toss
  757, // Secret Barrel
  758, // Secret Village of the Spellcasters
  759, // Self-Destruct Button
  760, // Seraphim Blaster
  761, // Servant of Catabolism
  762, // Seven Tools of the Bandit
  763, // Shard of Greed
  764, // Share the Pain
  765, // Shatiel
  766, // Shield And Sword
  767, // Shire, Lightsworn Spirit
  768, // Silent Magician LV4
  769, // Silent Magician LV8
  770, // Silent Swordsman LV3
  771, // Silent Swordsman LV5
  772, // Silent Swordsman LV7
  773, // Silver's Cry
  774, // Sixth Sense
  775, // Skill Drain
  776, // Skilled Dark Magician
  777, // Skilled White Magician
  778, // Skull Invitation
  779, // Skyscraper
  780, // Skyscraper 2 - Hero City
  781, // Snake Rain
  782, // Snake Whistle
  783, // Solar Flare Dragon
  784, // Solar Ray
  785, // Solar Recharge
  786, // Solemn Judgment
  787, // Solemn Wishes
  788, // Sorcerer of Dark Magic
  789, // Soul Exchange
  790, // Soul Levy
  791, // Soul Taker
  792, // Soul-Absorbing Bone Tower
  793, // Spark Blaster
  794, // Spear Dragon
  795, // Spell Absorption
  796, // Spell Canceller
  797, // Spell Chronicle
  798, // Spell Economics
  799, // Spell Gear
  800, // Spell Striker
  801, // Sphinx Teleia
  802, // Spined Gillman
  803, // Spirit Caller
  804, // Spirit of the Breeze
  805, // Spirit of the Pot of Greed
  806, // Spirit Reaper
  807, // Spirit Ryu
  808, // St Joan
  809, // Stardust Dragon
  810, // Statue of the Wicked
  811, // Staunch Defender
  812, // Stealth Bird
  813, // Stray Lambs
  814, // Stronghold the Moving Fortress
  815, // Substitoad
  816, // Suit of Sword X
  817, // Summoner Monk
  818, // Summoner of Illusions
  819, // Super Polymerization
  820, // Surface
  821, // Swift Gaia The Fierce Knight
  822, // T.G. Hyper Librarian
  823, // Tatsunoko
  824, // Terraforming
  825, // Terrorking Salmon
  826, // Tethys, Goddess of Light
  827, // That Grass Looks Greener
  828, // The A. Forces
  829, // The Agent Of Creation - Venus
  830, // The Agent of Destruction - Venus
  831, // The Agent of Entropy - Uranus
  832, // The Agent of Force - Mars
  833, // The Agent of Judgment - Saturn
  834, // The Agent of Miracles - Jupiter
  835, // The Agent of Mystery - Earth
  836, // The Agent of Wisdom - Mercury
  837, // The Big Saturn
  838, // The Blazing Mars
  839, // The Calculator
  840, // The Claw of Hermos
  841, // The Creator
  842, // The Creator Incarnate
  843, // The Dark Door
  844, // The Despair Uranus
  845, // The Eye of Timaeus
  846, // The Fang of Critias
  847, // The Flute of Summoning Dragon
  848, // The Forceful Sentry
  849, // The Grand Jupiter
  850, // The Law of the Normal
  851, // The Legendary Exodia Incarnate
  852, // The Melody of Awakening Dragon
  853, // The Sacred Waters in the Sky
  854, // The Sanctuary in the Sky
  855, // The Shallow Grave
  856, // The Splendid Venus
  857, // The Suppression Pluto
  858, // The Supremacy Sun
  859, // The Thing in the Crater
  860, // The Tricky
  861, // The Tripper Mercury
  862, // The Tyrant Neptune
  863, // The White Stone of Ancients
  864, // The White Stone of Legend
  865, // The Wicked Avatar
  866, // The Wicked Dreadroot
  867, // The Wicked Eraser
  868, // Theban Nightmare
  869, // Theinen the Great Sphinx
  870, // Thestalos the Firestorm Monarch
  871, // Thousand Energy
  872, // Thousand Knives
  873, // Thumbs Down
  874, // Thunder Crash
  875, // Thunder End Dragon
  876, // Time Seal
  877, // Tiny Angel
  878, // Toll
  879, // Toon World
  880, // Tornado Bird
  881, // Tornado Wall
  882, // Torpedo Fish
  883, // Tour of Doom
  884, // Trade-In
  885, // Trap Dustshoot
  886, // Treeborn Frog
  887, // Triangle Ecstasy Spark
  888, // Triangle Power
  889, // Tribute Doll
  890, // Trishula, Dragon of the Ice Barrier
  891, // Trojan Gladiator Beast
  892, // Troop Dragon
  893, // Tualatin
  894, // Tuningware
  895, // Turbo Booster
  896, // Turbo Cannon
  897, // Turbo Rocket
  898, // Turbo Synchron
  899, // Twilight Twin Dragons
  900, // Twin Swords of Flashing Light - Tryce
  901, // Twister
  902, // Tyranno Infinity
  903, // Tyrant Dragon
  904, // Ultimate Ancient Gear Golem
  905, // Ultimate Obedient Fiend
  906, // Ultimate Offering
  907, // Ultimate Tyranno
  908, // United We Stand
  909, // Unstable Evolution
  910, // Upstart Goblin
  911, // Urgent Tuning
  912, // Uria, Lord of Searing Flames
  913, // Valhalla, Hall of the Fallen
  914, // Vampire Baby
  915, // Vanquishing Light
  916, // Vengeful Bog Spirit
  917, // Vennominaga the Deity of Poisonous Snakes
  918, // Vennominon the King of Poisonous Snakes
  919, // Venom Boa
  920, // Venom Burn
  921, // Venom Cobra
  922, // Venom Serpent
  923, // Venom Shot
  924, // Venom Snake
  925, // Venom Swamp
  926, // Victoria
  927, // Viper's Rebirth
  928, // Wall of Revealing Light
  929, // Warm Worm
  930, // Warrior of Atlantis
  931, // Warrior of Zera
  932, // Watapon
  933, // Water Hazard
  934, // Wave Motion Cannon
  935, // Weapon Change
  936, // Weather Report
  937, // Wetlands
  938, // White Dragon Ritual
  939, // White Magician Pikeru
  940, // White-Horned Dragon
  941, // Wild Nature's Release
  942, // World Suppression
  943, // Wroughtweiler
  944, // Wulf, Lightsworn Beast
  945, // X-Saber Airbellum
  946, // Yata-Garasu
  947, // Yellow Gadget
  948, // Yowie
  949, // Yubel
  950, // Yubel - Terror Incarnate
  951, // Yubel - The Ultimate Nightmare
  952, // Zaborg the Thunder Monarch
  953, // Zeradias, Herald of Heaven
  954, // Zeriel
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
    return (u8 *)sTheAgentOfCreationVenusSortName;
  if (cardId == 0x0382)
    return (u8 *)sBlastingTheRuinsSortName;
  if (cardId == 0x0383)
    return (u8 *)sCurseOfDarknessSortName;
  if (cardId == 0x0384)
    return (u8 *)sCoffinSellerSortName;
  if (cardId == 0x0385)
    return (u8 *)sCardDestructionSortName;
  if (cardId == 0x0386)
    return (u8 *)sDarkRoomOfNightmareSortName;
  if (cardId == 0x0387)
    return (u8 *)sDarkDriceratopsSortName;
  if (cardId == 0x0388)
    return (u8 *)sGracefulCharitySortName;
  if (cardId == 0x0389)
    return (u8 *)sGreatMajuGarzettSortName;
  if (cardId == 0x038A)
    return (u8 *)sTrianglePowerSortName;
  if (cardId == 0x038B)
    return (u8 *)sTwinSwordsOfFlashingLightTryceSortName;
  if (cardId == 0x038C)
    return (u8 *)sThousandKnivesSortName;
  if (cardId == 0x038D)
    return (u8 *)sSoulTakerSortName;
  if (cardId == 0x038E)
    return (u8 *)sSolarRaySortName;
  if (cardId == 0x038F)
    return (u8 *)sSolemnWishesSortName;
  if (cardId == 0x0390)
    return (u8 *)sStealthBirdSortName;
  if (cardId == 0x0391)
    return (u8 *)sNeedleBurrowerSortName;
  if (cardId == 0x0392)
    return (u8 *)sKa2DesScissorsSortName;
  if (cardId == 0x0393)
    return (u8 *)sImperialOrderSortName;
  if (cardId == 0x0394)
    return (u8 *)sGrenMajuDaEizaSortName;
  if (cardId == 0x0395)
    return (u8 *)sRoyalDecreeSortName;
  if (cardId == 0x0396)
    return (u8 *)sReaperOnTheNightmareSortName;
  if (cardId == 0x0397)
    return (u8 *)sNegativeEnergySortName;
  if (cardId == 0x0398)
    return (u8 *)sMatazaTheZapperSortName;
  if (cardId == 0x0399)
    return (u8 *)sDoubleCostonSortName;
  if (cardId == 0x039A)
    return (u8 *)sPreciousCardsFromBeyondSortName;
  if (cardId == 0x039B)
    return (u8 *)sTyrantDragonSortName;
  if (cardId == 0x039C)
    return (u8 *)sFinalCountdownSortName;
  if (cardId == 0x039D)
    return (u8 *)sAbsorbingKidFromTheSkySortName;
  if (cardId == 0x039E)
    return (u8 *)sArsenalBugSortName;
  if (cardId == 0x039F)
    return (u8 *)sBurningLandSortName;
  if (cardId == 0x03A0)
    return (u8 *)sBattleFootballerSortName;
  if (cardId == 0x03A1)
    return (u8 *)sDancingFairySortName;
  if (cardId == 0x03A2)
    return (u8 *)sSpiritOfTheBreezeSortName;
  if (cardId == 0x03A3)
    return (u8 *)sDropOffSortName;
  if (cardId == 0x03A4)
    return (u8 *)sGoblinKingSortName;
  if (cardId == 0x03A5)
    return (u8 *)sGranadoraSortName;
  if (cardId == 0x03A6)
    return (u8 *)sHyperHammerheadSortName;
  if (cardId == 0x03A7)
    return (u8 *)sGyakuGirePandaSortName;
  if (cardId == 0x03A8)
    return (u8 *)sGracefulDiceSortName;
  if (cardId == 0x03A9)
    return (u8 *)sBerserkGorillaSortName;
  if (cardId == 0x03AA)
    return (u8 *)sChaosGreedSortName;
  if (cardId == 0x03AB)
    return (u8 *)sBookOfMoonSortName;
  if (cardId == 0x03AC)
    return (u8 *)sBurningAlgaeSortName;
  if (cardId == 0x03AD)
    return (u8 *)sDarklordMarieSortName;
  if (cardId == 0x03AE)
    return (u8 *)sFenrirSortName;
  if (cardId == 0x03AF)
    return (u8 *)sMagicalMerchantSortName;
  if (cardId == 0x03B0)
    return (u8 *)sRaregoldArmorSortName;
  if (cardId == 0x03B1)
    return (u8 *)sSpiritReaperSortName;
  if (cardId == 0x03B2)
    return (u8 *)sThunderCrashSortName;
  if (cardId == 0x03B3)
    return (u8 *)sTorpedoFishSortName;
  if (cardId == 0x03B4)
    return (u8 *)sSevenToolsOfTheBanditSortName;
  if (cardId == 0x03B5)
    return (u8 *)sRivalryOfWarlordsSortName;
  if (cardId == 0x03B6)
    return (u8 *)sRingOfDestructionSortName;
  if (cardId == 0x03B7)
    return (u8 *)sSasukeSamurai2SortName;
  if (cardId == 0x03B8)
    return (u8 *)sSasukeSamurai3SortName;
  if (cardId == 0x03B9)
    return (u8 *)sServantOfCatabolismSortName;
  if (cardId == 0x03BA)
    return (u8 *)sManThroTroSortName;
  if (cardId == 0x03BB)
    return (u8 *)sLevelLimitAreaBSortName;
  if (cardId == 0x03BC)
    return (u8 *)sSpiritRyuSortName;
  if (cardId == 0x03BD)
    return (u8 *)sAmazonessTigerSortName;
  if (cardId == 0x03BE)
    return (u8 *)sBlastHeldByATributeSortName;
  if (cardId == 0x03BF)
    return (u8 *)sDDWarriorSortName;
  if (cardId == 0x03C0)
    return (u8 *)sConfiscationSortName;
  if (cardId == 0x03C1)
    return (u8 *)sBreakerTheMagicalWarriorSortName;
  if (cardId == 0x03C2)
    return (u8 *)sDesKangarooSortName;
  if (cardId == 0x03C3)
    return (u8 *)sDrillagoSortName;
  if (cardId == 0x03C4)
    return (u8 *)sDarkSnakeSyndromeSortName;
  if (cardId == 0x03C5)
    return (u8 *)sJarRobberSortName;
  if (cardId == 0x03C6)
    return (u8 *)sGravekeepersServantSortName;
  if (cardId == 0x03C7)
    return (u8 *)sDiceJarSortName;
  if (cardId == 0x03C8)
    return (u8 *)sKnightsTitleSortName;
  if (cardId == 0x03C9)
    return (u8 *)sJowlsOfDarkDemiseSortName;
  if (cardId == 0x03CA)
    return (u8 *)sKishidoSpiritSortName;
  if (cardId == 0x03CB)
    return (u8 *)sPossessedDarkSoulSortName;
  if (cardId == 0x03CC)
    return (u8 *)sRoyalKnightSortName;
  if (cardId == 0x03CD)
    return (u8 *)sTheThingInTheCraterSortName;
  if (cardId == 0x03CE)
    return (u8 *)sCreatureSwapSortName;
  if (cardId == 0x03CF)
    return (u8 *)sLesserFiendSortName;
  if (cardId == 0x03D0)
    return (u8 *)sSpiritOfThePotOfGreedSortName;
  if (cardId == 0x03D1)
    return (u8 *)sZaborgTheThunderMonarchSortName;
  if (cardId == 0x03D2)
    return (u8 *)sBottomlessShiftingSandSortName;
  if (cardId == 0x03D3)
    return (u8 *)sFirePrincessSortName;
  if (cardId == 0x03D4)
    return (u8 *)sInvaderOfTheThroneSortName;
  if (cardId == 0x03D5)
    return (u8 *)sTheFluteOfSummoningDragonSortName;
  if (cardId == 0x03D6)
    return (u8 *)sSpiritCallerSortName;
  if (cardId == 0x03D7)
    return (u8 *)sVengefulBogSpiritSortName;
  if (cardId == 0x03D8)
    return (u8 *)sWallOfRevealingLightSortName;
  if (cardId == 0x03D9)
    return (u8 *)sWorldSuppressionSortName;
  if (cardId == 0x03DA)
    return (u8 *)sRyuKishinClownSortName;
  if (cardId == 0x03DB)
    return (u8 *)sDarkDustSpiritSortName;
  if (cardId == 0x03DC)
    return (u8 *)sGhostKnightOfJackalSortName;
  if (cardId == 0x03DD)
    return (u8 *)sKaiserColosseumSortName;
  if (cardId == 0x03DE)
    return (u8 *)sNightmareWheelSortName;
  if (cardId == 0x03DF)
    return (u8 *)sMirrorWallSortName;
  if (cardId == 0x03E0)
    return (u8 *)sMajuGarzettSortName;
  if (cardId == 0x03E1)
    return (u8 *)sDustTornadoSortName;
  if (cardId == 0x03E2)
    return (u8 *)sEctoplasmerSortName;
  if (cardId == 0x03E3)
    return (u8 *)sLeviaDragonDaedalusSortName;
  if (cardId == 0x03E4)
    return (u8 *)sThebanNightmareSortName;
  if (cardId == 0x03E5)
    return (u8 *)sBigBangShotSortName;
  if (cardId == 0x03E6)
    return (u8 *)sPolymerizationSortName;
  if (cardId == 0x03E7)
    return (u8 *)sCyberDragonSortName;
  if (cardId == 0x03E8)
    return (u8 *)sCyberTwinDragonSortName;
  if (cardId == 0x03E9)
    return (u8 *)sCyberEndDragonSortName;
  if (cardId == 0x03EA)
    return (u8 *)sCaiusTheShadowMonarchSortName;
  if (cardId == 0x03EB)
    return (u8 *)sMobiusTheFrostMonarchSortName;
  if (cardId == 0x03EC)
    return (u8 *)sProtoCyberDragonSortName;
  if (cardId == 0x03ED)
    return (u8 *)sAmazonessArcherSortName;
  if (cardId == 0x03EE)
    return (u8 *)sElementalHeroAvianSortName;
  if (cardId == 0x03EF)
    return (u8 *)sElementalHeroBurstinatrixSortName;
  if (cardId == 0x03F0)
    return (u8 *)sElementalHeroSparkmanSortName;
  if (cardId == 0x03F1)
    return (u8 *)sElementalHeroBubblemanSortName;
  if (cardId == 0x03F2)
    return (u8 *)sElementalHeroWildheartSortName;
  if (cardId == 0x03F3)
    return (u8 *)sElementalHeroBladedgeSortName;
  if (cardId == 0x03F4)
    return (u8 *)sElementalHeroClaymanSortName;
  if (cardId == 0x03F5)
    return (u8 *)sElementalHeroMudballmanSortName;
  if (cardId == 0x03F6)
    return (u8 *)sHarpieLady1SortName;
  if (cardId == 0x03F7)
    return (u8 *)sHarpieLady2SortName;
  if (cardId == 0x03F8)
    return (u8 *)sHarpieLady3SortName;
  if (cardId == 0x03F9)
    return (u8 *)sSpellEconomicsSortName;
  if (cardId == 0x03FA)
    return (u8 *)sTheSanctuaryInTheSkySortName;
  if (cardId == 0x03FB)
    return (u8 *)sMirrorForceSortName;
  if (cardId == 0x03FC)
    return (u8 *)sLevelLimitAreaASortName;
  if (cardId == 0x03FD)
    return (u8 *)sBlowbackDragonSortName;
  if (cardId == 0x03FE)
    return (u8 *)sChaosCommandMagicianSortName;
  if (cardId == 0x03FF)
    return (u8 *)sBookOfLifeSortName;
  if (cardId == 0x0400)
    return (u8 *)sBookOfTaiyouSortName;
  if (cardId == 0x0401)
    return (u8 *)sDeFusionSortName;
  if (cardId == 0x0402)
    return (u8 *)sDiffusionWaveMotionSortName;
  if (cardId == 0x0403)
    return (u8 *)sAutonomousActionUnitSortName;
  if (cardId == 0x0404)
    return (u8 *)sElementalHeroRampartBlasterSortName;
  if (cardId == 0x0405)
    return (u8 *)sALegendaryOceanSortName;
  if (cardId == 0x0406)
    return (u8 *)sDarkMagicianOfChaosSortName;
  if (cardId == 0x0407)
    return (u8 *)sDedicationThroughLightAndDarknessSortName;
  if (cardId == 0x0408)
    return (u8 *)sElementalHeroSteamHealerSortName;
  if (cardId == 0x0409)
    return (u8 *)sElementalHeroPhoenixEnforcerSortName;
  if (cardId == 0x040A)
    return (u8 *)sElementalHeroShiningPhoenixEnforcerSortName;
  if (cardId == 0x040B)
    return (u8 *)sElementalHeroFlameWingmanSortName;
  if (cardId == 0x040C)
    return (u8 *)sElementalHeroShiningFlareWingmanSortName;
  if (cardId == 0x040D)
    return (u8 *)sElementalHeroTempestSortName;
  if (cardId == 0x040E)
    return (u8 *)sElementalHeroWildedgeSortName;
  if (cardId == 0x040F)
    return (u8 *)sElementalHeroThunderGiantSortName;
  if (cardId == 0x0410)
    return (u8 *)sElementalHeroMarinerSortName;
  if (cardId == 0x0411)
    return (u8 *)sElementalHeroElectrumSortName;
  if (cardId == 0x0412)
    return (u8 *)sElementalHeroNecroshadeSortName;
  if (cardId == 0x0413)
    return (u8 *)sMiracleFusionSortName;
  if (cardId == 0x0414)
    return (u8 *)sTheAgentOfForceMarsSortName;
  if (cardId == 0x0415)
    return (u8 *)sChaosEmperorDragonEnvoyOfTheEndSortName;
  if (cardId == 0x0416)
    return (u8 *)sBlackLusterSoldierEnvoyOfTheBeginningSortName;
  if (cardId == 0x0417)
    return (u8 *)sElementalHeroNeosSortName;
  if (cardId == 0x0418)
    return (u8 *)sElementalHeroWoodsmanSortName;
  if (cardId == 0x0419)
    return (u8 *)sElementalHeroOceanSortName;
  if (cardId == 0x041A)
    return (u8 *)sElementalHeroHeatSortName;
  if (cardId == 0x041B)
    return (u8 *)sElementalHeroLadyHeatSortName;
  if (cardId == 0x041C)
    return (u8 *)sElementalHeroNeosAliusSortName;
  if (cardId == 0x041D)
    return (u8 *)sElementalHeroGreatTornadoSortName;
  if (cardId == 0x041E)
    return (u8 *)sElementalHeroTerraFirmaSortName;
  if (cardId == 0x041F)
    return (u8 *)sElementalHeroKnospeSortName;
  if (cardId == 0x0420)
    return (u8 *)sElementalHeroPoisonRoseSortName;
  if (cardId == 0x0421)
    return (u8 *)sElementalHeroAbsoluteZeroSortName;
  if (cardId == 0x0422)
    return (u8 *)sElementalHeroWildWingmanSortName;
  if (cardId == 0x0423)
    return (u8 *)sElementalHeroVolticSortName;
  if (cardId == 0x0424)
    return (u8 *)sElementalHeroFlashSortName;
  if (cardId == 0x0425)
    return (u8 *)sElementalHeroGaiaSortName;
  if (cardId == 0x0426)
    return (u8 *)sElementalHeroEscuridaoSortName;
  if (cardId == 0x0427)
    return (u8 *)sElementalHeroTheShiningSortName;
  if (cardId == 0x0428)
    return (u8 *)sElementalHeroInfernoSortName;
  if (cardId == 0x0429)
    return (u8 *)sElementalHeroNecroidShamanSortName;
  if (cardId == 0x042A)
    return (u8 *)sElementalHeroPlasmaViceSortName;
  if (cardId == 0x042B)
    return (u8 *)sFusionRecoverySortName;
  if (cardId == 0x042C)
    return (u8 *)sSkyscraperSortName;
  if (cardId == 0x042D)
    return (u8 *)sHHeatedHeartSortName;
  if (cardId == 0x042E)
    return (u8 *)sEEmergencyCallSortName;
  if (cardId == 0x042F)
    return (u8 *)sRRighteousJusticeSortName;
  if (cardId == 0x0430)
    return (u8 *)sOOversoulSortName;
  if (cardId == 0x0431)
    return (u8 *)sFutureFusionSortName;
  if (cardId == 0x0432)
    return (u8 *)sElementalHeroCaptainGoldSortName;
  if (cardId == 0x0433)
    return (u8 *)sElementalHeroIceEdgeSortName;
  if (cardId == 0x0434)
    return (u8 *)sElementalHeroBlazemanSortName;
  if (cardId == 0x0435)
    return (u8 *)sElementalHeroStratosSortName;
  if (cardId == 0x0436)
    return (u8 *)sChimeratechOverdragonSortName;
  if (cardId == 0x0437)
    return (u8 *)sCyberneticFusionSupportSortName;
  if (cardId == 0x0438)
    return (u8 *)sOverloadFusionSortName;
  if (cardId == 0x0439)
    return (u8 *)sPowerBondSortName;
  if (cardId == 0x043A)
    return (u8 *)sFusionSageSortName;
  if (cardId == 0x043B)
    return (u8 *)sTheTyrantNeptuneSortName;
  if (cardId == 0x043C)
    return (u8 *)sTheSplendidVenusSortName;
  if (cardId == 0x043D)
    return (u8 *)sTheBigSaturnSortName;
  if (cardId == 0x043E)
    return (u8 *)sTheTripperMercurySortName;
  if (cardId == 0x043F)
    return (u8 *)sTheGrandJupiterSortName;
  if (cardId == 0x0440)
    return (u8 *)sTheDespairUranusSortName;
  if (cardId == 0x0441)
    return (u8 *)sTheBlazingMarsSortName;
  if (cardId == 0x0442)
    return (u8 *)sTheSuppressionPlutoSortName;
  if (cardId == 0x0443)
    return (u8 *)sTheSupremacySunSortName;
  if (cardId == 0x0444)
    return (u8 *)sMightyAngelVirchSortName;
  if (cardId == 0x0445)
    return (u8 *)sTinyAngelSortName;
  if (cardId == 0x0446)
    return (u8 *)sZerielSortName;
  if (cardId == 0x0447)
    return (u8 *)sShatielSortName;
  if (cardId == 0x0448)
    return (u8 *)sSeraphimBlasterSortName;
  if (cardId == 0x0449)
    return (u8 *)sIofielSortName;
  if (cardId == 0x044A)
    return (u8 *)sArchlordKristyaSortName;
  if (cardId == 0x044B)
    return (u8 *)sTethysGoddessOfLightSortName;
  if (cardId == 0x044C)
    return (u8 *)sAthenaSortName;
  if (cardId == 0x044D)
    return (u8 *)sValhallaHallOfTheFallenSortName;
  if (cardId == 0x044E)
    return (u8 *)sAngelsTearSortName;
  if (cardId == 0x044F)
    return (u8 *)sDivineSanctuarySortName;
  if (cardId == 0x0450)
    return (u8 *)sCourtOfJusticeSortName;
  if (cardId == 0x0451)
    return (u8 *)sHecatriceSortName;
  if (cardId == 0x0452)
    return (u8 *)sPrematureBurialSortName;
  if (cardId == 0x0453)
    return (u8 *)sYubelSortName;
  if (cardId == 0x0454)
    return (u8 *)sYubelTerrorIncarnateSortName;
  if (cardId == 0x0455)
    return (u8 *)sYubelTheUltimateNightmareSortName;
  if (cardId == 0x0456)
    return (u8 *)sTheTrickySortName;
  if (cardId == 0x0457)
    return (u8 *)sTheWickedDreadrootSortName;
  if (cardId == 0x0458)
    return (u8 *)sTheWickedEraserSortName;
  if (cardId == 0x0459)
    return (u8 *)sTheWickedAvatarSortName;
  if (cardId == 0x045A)
    return (u8 *)sTributeDollSortName;
  if (cardId == 0x045B)
    return (u8 *)sTradeInSortName;
  if (cardId == 0x045C)
    return (u8 *)sCyberBarrierDragonSortName;
  if (cardId == 0x045D)
    return (u8 *)sCyberLaserDragonSortName;
  if (cardId == 0x045E)
    return (u8 *)sDarkEndDragonSortName;
  if (cardId == 0x045F)
    return (u8 *)sLightEndDragonSortName;
  if (cardId == 0x0460)
    return (u8 *)sDarkArmedDragonSortName;
  if (cardId == 0x0461)
    return (u8 *)sAHeroEmergesSortName;
  if (cardId == 0x0462)
    return (u8 *)sAHeroLivesSortName;
  if (cardId == 0x0463)
    return (u8 *)sAWingbeatOfGiantDragonSortName;
  if (cardId == 0x0464)
    return (u8 *)sAllureOfDarknessSortName;
  if (cardId == 0x0465)
    return (u8 *)sAndroSphinxSortName;
  if (cardId == 0x0466)
    return (u8 *)sAntiSpellFragranceSortName;
  if (cardId == 0x0467)
    return (u8 *)sAppropriateSortName;
  if (cardId == 0x0468)
    return (u8 *)sAttackGuidanceArmorSortName;
  if (cardId == 0x0469)
    return (u8 *)sAttackReflectorUnitSortName;
  if (cardId == 0x046A)
    return (u8 *)sBackupSquadSortName;
  if (cardId == 0x046B)
    return (u8 *)sArmageddonKnightSortName;
  if (cardId == 0x046C)
    return (u8 *)sArmedDragonLv3SortName;
  if (cardId == 0x046D)
    return (u8 *)sArmedDragonLv5SortName;
  if (cardId == 0x046E)
    return (u8 *)sArmedDragonLv7SortName;
  if (cardId == 0x046F)
    return (u8 *)sArmedDragonLv10SortName;
  if (cardId == 0x0470)
    return (u8 *)sAttackAndReceiveSortName;
  if (cardId == 0x0471)
    return (u8 *)sBackfireSortName;
  if (cardId == 0x0472)
    return (u8 *)sHamonLordOfStrikingThunderSortName;
  if (cardId == 0x0473)
    return (u8 *)sUriaLordOfSearingFlamesSortName;
  if (cardId == 0x0474)
    return (u8 *)sRavielLordOfPhantasmsSortName;
  if (cardId == 0x0475)
    return (u8 *)sBerserkerSoulSortName;
  if (cardId == 0x0476)
    return (u8 *)sBirdfaceSortName;
  if (cardId == 0x0477)
    return (u8 *)sBubbleBlasterSortName;
  if (cardId == 0x0478)
    return (u8 *)sBurdenOfTheMightySortName;
  if (cardId == 0x0479)
    return (u8 *)sCallOfTheMummySortName;
  if (cardId == 0x047A)
    return (u8 *)sCannonballSpearShellfishSortName;
  if (cardId == 0x047B)
    return (u8 *)sCelestialSwordEatosSortName;
  if (cardId == 0x047C)
    return (u8 *)sChickenGameSortName;
  if (cardId == 0x047D)
    return (u8 *)sChimeratechFortressDragonSortName;
  if (cardId == 0x047E)
    return (u8 *)sClockTowerPrisonSortName;
  if (cardId == 0x047F)
    return (u8 *)sColdWaveSortName;
  if (cardId == 0x0480)
    return (u8 *)sContinuousDestructionPunchSortName;
  if (cardId == 0x0481)
    return (u8 *)sCyberKirinSortName;
  if (cardId == 0x0482)
    return (u8 *)sCyberPhoenixSortName;
  if (cardId == 0x0483)
    return (u8 *)sCyberValleySortName;
  if (cardId == 0x0484)
    return (u8 *)sCyberneticZoneSortName;
  if (cardId == 0x0485)
    return (u8 *)sDTacticsSortName;
  if (cardId == 0x0486)
    return (u8 *)sDTimeSortName;
  if (cardId == 0x0487)
    return (u8 *)sDamagePolarizerSortName;
  if (cardId == 0x0488)
    return (u8 *)sDBurstSortName;
  if (cardId == 0x0489)
    return (u8 *)sDForceSortName;
  if (cardId == 0x048A)
    return (u8 *)sDarkBladeTheDragonKnightSortName;
  if (cardId == 0x048B)
    return (u8 *)sDarkGrepherSortName;
  if (cardId == 0x048C)
    return (u8 *)sDarklordNurseReficuleSortName;
  if (cardId == 0x048D)
    return (u8 *)sDarknessNeosphereSortName;
  if (cardId == 0x048E)
    return (u8 *)sDarkCityAtMidnightSortName;
  if (cardId == 0x048F)
    return (u8 *)sDecoyDragonSortName;
  if (cardId == 0x0490)
    return (u8 *)sDesCounterblowSortName;
  if (cardId == 0x0491)
    return (u8 *)sDespairFromTheDarkSortName;
  if (cardId == 0x0492)
    return (u8 *)sDestinyDrawSortName;
  if (cardId == 0x0493)
    return (u8 *)sDestinyEndDragoonSortName;
  if (cardId == 0x0494)
    return (u8 *)sDestinyHeroCaptainTenaciousSortName;
  if (cardId == 0x0495)
    return (u8 *)sDestinyHeroDasherSortName;
  if (cardId == 0x0496)
    return (u8 *)sDestinyHeroDefenderSortName;
  if (cardId == 0x0497)
    return (u8 *)sDestinyHeroDiamondDudeSortName;
  if (cardId == 0x0498)
    return (u8 *)sDestinyHeroDiskCommanderSortName;
  if (cardId == 0x0499)
    return (u8 *)sDestinyHeroDogmaSortName;
  if (cardId == 0x049A)
    return (u8 *)sDestinyHeroDoomLordSortName;
  if (cardId == 0x049B)
    return (u8 *)sDestinyHeroDoubleDudeSortName;
  if (cardId == 0x049C)
    return (u8 *)sDestinyHeroDrawhandSortName;
  if (cardId == 0x049D)
    return (u8 *)sDestinyHeroDreadServantSortName;
  if (cardId == 0x049E)
    return (u8 *)sDestinyHeroDreadmasterSortName;
  if (cardId == 0x049F)
    return (u8 *)sDestinyHeroDreamerSortName;
  if (cardId == 0x04A0)
    return (u8 *)sDestinyHeroDynatagSortName;
  if (cardId == 0x04A1)
    return (u8 *)sDestinyHeroFearMongerSortName;
  if (cardId == 0x04A2)
    return (u8 *)sDestinyHeroMaliciousSortName;
  if (cardId == 0x04A3)
    return (u8 *)sDestinyHeroPlasmaSortName;
  if (cardId == 0x04A4)
    return (u8 *)sDifferentDimensionCapsuleSortName;
  if (cardId == 0x04A5)
    return (u8 *)sDimensionFusionSortName;
  if (cardId == 0x04A6)
    return (u8 *)sDivineSerpentGehSortName;
  if (cardId == 0x04A7)
    return (u8 *)sDonZaloogSortName;
  if (cardId == 0x04A8)
    return (u8 *)sDoubleSpellSortName;
  if (cardId == 0x04A9)
    return (u8 *)sDragonSRageSortName;
  if (cardId == 0x04AA)
    return (u8 *)sDoctorDSortName;
  if (cardId == 0x04AB)
    return (u8 *)sDoppelgangerSortName;
  if (cardId == 0x04AC)
    return (u8 *)sEmergencyProvisionsSortName;
  if (cardId == 0x04AD)
    return (u8 *)sExodiusTheUltimateForbiddenLordSortName;
  if (cardId == 0x04AE)
    return (u8 *)sFatalAbacusSortName;
  if (cardId == 0x04AF)
    return (u8 *)sFelgrandDragonSortName;
  if (cardId == 0x04B0)
    return (u8 *)sFiresOfDoomsdaySortName;
  if (cardId == 0x04B1)
    return (u8 *)sForcedRequisitionSortName;
  if (cardId == 0x04B2)
    return (u8 *)sDrainTimeSortName;
  if (cardId == 0x04B3)
    return (u8 *)sFieldsSanctuarySortName;
  if (cardId == 0x04B4)
    return (u8 *)sFusionGateSortName;
  if (cardId == 0x04B5)
    return (u8 *)sGiftCardSortName;
  if (cardId == 0x04B6)
    return (u8 *)sGoddessBowSortName;
  if (cardId == 0x04B7)
    return (u8 *)sGorzTheEmissaryOfDarknessSortName;
  if (cardId == 0x04B8)
    return (u8 *)sGranmargTheRockMonarchSortName;
  if (cardId == 0x04B9)
    return (u8 *)sGreenGadgetSortName;
  if (cardId == 0x04BA)
    return (u8 *)sGroundCollapseSortName;
  if (cardId == 0x04BB)
    return (u8 *)sHeroFlashSortName;
  if (cardId == 0x04BC)
    return (u8 *)sInsectImitationSortName;
  if (cardId == 0x04BD)
    return (u8 *)sInstantFusionSortName;
  if (cardId == 0x04BE)
    return (u8 *)sGuardianEatosSortName;
  if (cardId == 0x04BF)
    return (u8 *)sHeraldOfCreationSortName;
  if (cardId == 0x04C0)
    return (u8 *)sHolactieTheCreatorOfLightSortName;
  if (cardId == 0x04C1)
    return (u8 *)sHorusTheBlackFlameDragonLv8SortName;
  if (cardId == 0x04C2)
    return (u8 *)sHorusTheBlackFlameDragonLv4SortName;
  if (cardId == 0x04C3)
    return (u8 *)sHorusTheBlackFlameDragonLv6SortName;
  if (cardId == 0x04C4)
    return (u8 *)sJowgenTheSpiritualistSortName;
  if (cardId == 0x04C5)
    return (u8 *)sJudgmentDragonSortName;
  if (cardId == 0x04C6)
    return (u8 *)sKingDragunSortName;
  if (cardId == 0x04C7)
    return (u8 *)sKingOfTheSwampSortName;
  if (cardId == 0x04C8)
    return (u8 *)sKuribanditSortName;
  if (cardId == 0x04C9)
    return (u8 *)sLastTurnSortName;
  if (cardId == 0x04CA)
    return (u8 *)sLegendaryFlameLordSortName;
  if (cardId == 0x04CB)
    return (u8 *)sKingTigerWanghuSortName;
  if (cardId == 0x04CC)
    return (u8 *)sLekungaSortName;
  if (cardId == 0x04CD)
    return (u8 *)sLightAndDarknessDragonSortName;
  if (cardId == 0x04CE)
    return (u8 *)sMagicalDimensionSortName;
  if (cardId == 0x04CF)
    return (u8 *)sMagicalHatsSortName;
  if (cardId == 0x04D0)
    return (u8 *)sMagicalPlantMandragolaSortName;
  if (cardId == 0x04D1)
    return (u8 *)sMagicalScientistSortName;
  if (cardId == 0x04D2)
    return (u8 *)sMagicalStoneExcavationSortName;
  if (cardId == 0x04D3)
    return (u8 *)sMajesticMechGoryuSortName;
  if (cardId == 0x04D4)
    return (u8 *)sManjuOfTheTenThousandHandsSortName;
  if (cardId == 0x04D5)
    return (u8 *)sMarshmallonSortName;
  if (cardId == 0x04D6)
    return (u8 *)sMaskOfDispelSortName;
  if (cardId == 0x04D7)
    return (u8 *)sMaskOfTheAccursedSortName;
  if (cardId == 0x04D8)
    return (u8 *)sMausoleumOfTheEmperorSortName;
  if (cardId == 0x04D9)
    return (u8 *)sMazeraDevilleSortName;
  if (cardId == 0x04DA)
    return (u8 *)sMetamorphosisSortName;
  if (cardId == 0x04DB)
    return (u8 *)sMeteorainSortName;
  if (cardId == 0x04DC)
    return (u8 *)sMirageOfNightmareSortName;
  if (cardId == 0x04DD)
    return (u8 *)sMoltenZombieSortName;
  if (cardId == 0x04DE)
    return (u8 *)sMonsterGateSortName;
  if (cardId == 0x04DF)
    return (u8 *)sMonsterRecoverySortName;
  if (cardId == 0x04E0)
    return (u8 *)sMoraleBoostSortName;
  if (cardId == 0x04E1)
    return (u8 *)sMucusYolkSortName;
  if (cardId == 0x04E2)
    return (u8 *)sMystikWokSortName;
  if (cardId == 0x04E3)
    return (u8 *)sNecrovalleySortName;
  if (cardId == 0x04E4)
    return (u8 *)sNeedleWallSortName;
  if (cardId == 0x04E5)
    return (u8 *)sNeosWisemanSortName;
  if (cardId == 0x04E6)
    return (u8 *)sNuminousHealerSortName;
  if (cardId == 0x04E7)
    return (u8 *)sOjamaKingSortName;
  if (cardId == 0x04E8)
    return (u8 *)sOverDestinySortName;
  if (cardId == 0x04E9)
    return (u8 *)sPainfulChoiceSortName;
  if (cardId == 0x04EA)
    return (u8 *)sPandemoniumSortName;
  if (cardId == 0x04EB)
    return (u8 *)sPhotonGeneratorUnitSortName;
  if (cardId == 0x04EC)
    return (u8 *)sPoisonOfTheOldManSortName;
  if (cardId == 0x04ED)
    return (u8 *)sProtectorOfTheSanctuarySortName;
  if (cardId == 0x04EE)
    return (u8 *)sRaigekiBreakSortName;
  if (cardId == 0x04EF)
    return (u8 *)sProphecySortName;
  if (cardId == 0x04F0)
    return (u8 *)sReaperScytheDreadscytheSortName;
  if (cardId == 0x04F1)
    return (u8 *)sRedEyesDarknessMetalDragonSortName;
  if (cardId == 0x04F2)
    return (u8 *)sRedGadgetSortName;
  if (cardId == 0x04F3)
    return (u8 *)sRelaySoulSortName;
  if (cardId == 0x04F4)
    return (u8 *)sReverseOfReverseSortName;
  if (cardId == 0x04F5)
    return (u8 *)sRocketHermosCannonSortName;
  if (cardId == 0x04F6)
    return (u8 *)sRopeOfLifeSortName;
  if (cardId == 0x04F7)
    return (u8 *)sRoyalMagicalLibrarySortName;
  if (cardId == 0x04F8)
    return (u8 *)sScapegoatSortName;
  if (cardId == 0x04F9)
    return (u8 *)sSecondCoinTossSortName;
  if (cardId == 0x04FA)
    return (u8 *)sSecretVillageOfTheSpellcastersSortName;
  if (cardId == 0x04FB)
    return (u8 *)sShareThePainSortName;
  if (cardId == 0x04FC)
    return (u8 *)sSixthSenseSortName;
  if (cardId == 0x04FD)
    return (u8 *)sSkilledDarkMagicianSortName;
  if (cardId == 0x04FE)
    return (u8 *)sSkilledWhiteMagicianSortName;
  if (cardId == 0x04FF)
    return (u8 *)sSolemnJudgmentSortName;
  if (cardId == 0x0500)
    return (u8 *)sSparkBlasterSortName;
  if (cardId == 0x0501)
    return (u8 *)sSkyscraper2HeroCitySortName;
  if (cardId == 0x0502)
    return (u8 *)sSpellAbsorptionSortName;
  if (cardId == 0x0503)
    return (u8 *)sSphinxTeleiaSortName;
  if (cardId == 0x0504)
    return (u8 *)sStatueOfTheWickedSortName;
  if (cardId == 0x0505)
    return (u8 *)sStaunchDefenderSortName;
  if (cardId == 0x0506)
    return (u8 *)sStrayLambsSortName;
  if (cardId == 0x0507)
    return (u8 *)sStrongholdTheMovingFortressSortName;
  if (cardId == 0x0508)
    return (u8 *)sSummonerMonkSortName;
  if (cardId == 0x0509)
    return (u8 *)sSummonerOfIllusionsSortName;
  if (cardId == 0x050A)
    return (u8 *)sSuperPolymerizationSortName;
  if (cardId == 0x050B)
    return (u8 *)sTerraformingSortName;
  if (cardId == 0x050C)
    return (u8 *)sTheAForcesSortName;
  if (cardId == 0x050D)
    return (u8 *)sTheAgentOfJudgmentSaturnSortName;
  if (cardId == 0x050E)
    return (u8 *)sTheAgentOfWisdomMercurySortName;
  if (cardId == 0x050F)
    return (u8 *)sTheClawOfHermosSortName;
  if (cardId == 0x0510)
    return (u8 *)sTheCreatorSortName;
  if (cardId == 0x0511)
    return (u8 *)sTheCreatorIncarnateSortName;
  if (cardId == 0x0512)
    return (u8 *)sTheEyeOfTimaeusSortName;
  if (cardId == 0x0513)
    return (u8 *)sTheFangOfCritiasSortName;
  if (cardId == 0x0514)
    return (u8 *)sTheLawOfTheNormalSortName;
  if (cardId == 0x0515)
    return (u8 *)sTheLegendaryExodiaIncarnateSortName;
  if (cardId == 0x0516)
    return (u8 *)sTheShallowGraveSortName;
  if (cardId == 0x0517)
    return (u8 *)sTheinenTheGreatSphinxSortName;
  if (cardId == 0x0518)
    return (u8 *)sThestalosTheFirestormMonarchSortName;
  if (cardId == 0x0519)
    return (u8 *)sTornadoWallSortName;
  if (cardId == 0x051A)
    return (u8 *)sToonWorldSortName;
  if (cardId == 0x051B)
    return (u8 *)sTornadoBirdSortName;
  if (cardId == 0x051C)
    return (u8 *)sTrapDustshootSortName;
  if (cardId == 0x051D)
    return (u8 *)sUltimateObedientFiendSortName;
  if (cardId == 0x051E)
    return (u8 *)sWataponSortName;
  if (cardId == 0x051F)
    return (u8 *)sWhiteDragonRitualSortName;
  if (cardId == 0x0520)
    return (u8 *)sWildNaturesReleaseSortName;
  if (cardId == 0x0521)
    return (u8 *)sWoughtweilerSortName;
  if (cardId == 0x0522)
    return (u8 *)sYellowGadgetSortName;
  if (cardId == 0x0523)
    return (u8 *)sAlluringMirrorSplitSortName;
  if (cardId == 0x0524)
    return (u8 *)sArcaniteMagicianSortName;
  if (cardId == 0x0525)
    return (u8 *)sArmoryArmSortName;
  if (cardId == 0x0526)
    return (u8 *)sAttackPheromonesSortName;
  if (cardId == 0x0527)
    return (u8 *)sBlackRoseDragonSortName;
  if (cardId == 0x0528)
    return (u8 *)sBlessedWindsSortName;
  if (cardId == 0x0529)
    return (u8 *)sBrionacDragonOfTheIceBarrierSortName;
  if (cardId == 0x052A)
    return (u8 *)sChainMaterialSortName;
  if (cardId == 0x052B)
    return (u8 *)sColossalFighterSortName;
  if (cardId == 0x052C)
    return (u8 *)sCupOfAceSortName;
  if (cardId == 0x052D)
    return (u8 *)sDamageReptileSortName;
  if (cardId == 0x052E)
    return (u8 *)sDarkContactSortName;
  if (cardId == 0x052F)
    return (u8 *)sDarkFusionSortName;
  if (cardId == 0x0530)
    return (u8 *)sDarkMagicAttackSortName;
  if (cardId == 0x0531)
    return (u8 *)sDarkStrikeFighterSortName;
  if (cardId == 0x0532)
    return (u8 *)sDriedWindsSortName;
  if (cardId == 0x0533)
    return (u8 *)sDragonRavineSortName;
  if (cardId == 0x0534)
    return (u8 *)sDragonShrineSortName;
  if (cardId == 0x0535)
    return (u8 *)sEvilDragonAnantaSortName;
  if (cardId == 0x0536)
    return (u8 *)sEvilHeroDarkGaiaSortName;
  if (cardId == 0x0537)
    return (u8 *)sEvilHeroInfernalGainerSortName;
  if (cardId == 0x0538)
    return (u8 *)sEvilHeroInfernalProdigySortName;
  if (cardId == 0x0539)
    return (u8 *)sEvilHeroInfernalSniperSortName;
  if (cardId == 0x053A)
    return (u8 *)sEvilHeroInfernoWingSortName;
  if (cardId == 0x053B)
    return (u8 *)sEvilHeroLightningGolemSortName;
  if (cardId == 0x053C)
    return (u8 *)sEvilHeroMaliciousEdgeSortName;
  if (cardId == 0x053D)
    return (u8 *)sEvilHeroMaliciousFiendSortName;
  if (cardId == 0x053E)
    return (u8 *)sEvilHeroWildCycloneSortName;
  if (cardId == 0x053F)
    return (u8 *)sGoyoGuardianSortName;
  if (cardId == 0x0540)
    return (u8 *)sGrinderGolemSortName;
  if (cardId == 0x0541)
    return (u8 *)sHarpieChannelerSortName;
  if (cardId == 0x0542)
    return (u8 *)sHarpieDancerSortName;
  if (cardId == 0x0543)
    return (u8 *)sHarpieHarpistSortName;
  if (cardId == 0x0544)
    return (u8 *)sHarpieQueenSortName;
  if (cardId == 0x0545)
    return (u8 *)sHarpiesHuntingGroundSortName;
  if (cardId == 0x0546)
    return (u8 *)sHarpiesPetPhantasmalDragonSortName;
  if (cardId == 0x0547)
    return (u8 *)sHeraldOfPerfectionSortName;
  if (cardId == 0x0548)
    return (u8 *)sHeraldOfUltimatenessSortName;
  if (cardId == 0x0549)
    return (u8 *)sHeroKidSortName;
  if (cardId == 0x054A)
    return (u8 *)sHumidWindsSortName;
  if (cardId == 0x054B)
    return (u8 *)sHystericPartySortName;
  if (cardId == 0x054C)
    return (u8 *)sHystericSignSortName;
  if (cardId == 0x054D)
    return (u8 *)sIpiriaSortName;
  if (cardId == 0x054E)
    return (u8 *)sJunkWarriorSortName;
  if (cardId == 0x054F)
    return (u8 *)sLightSerpentSortName;
  if (cardId == 0x0550)
    return (u8 *)sLightningWarriorSortName;
  if (cardId == 0x0551)
    return (u8 *)sLonefireBlossomSortName;
  if (cardId == 0x0552)
    return (u8 *)sMoltingEscapeSortName;
  if (cardId == 0x0553)
    return (u8 *)sMysticMineSortName;
  if (cardId == 0x0554)
    return (u8 *)sOfferingToTheSnakeDeitySortName;
  if (cardId == 0x0555)
    return (u8 *)sOshaleonSortName;
  if (cardId == 0x0556)
    return (u8 *)sPowerToolDragonSortName;
  if (cardId == 0x0557)
    return (u8 *)sRedDragonArchfiendSortName;
  if (cardId == 0x0558)
    return (u8 *)sReptilanneRageSortName;
  if (cardId == 0x0559)
    return (u8 *)sReptilianneGardnaSortName;
  if (cardId == 0x055A)
    return (u8 *)sReptilianneGorgonSortName;
  if (cardId == 0x055B)
    return (u8 *)sReptilianneHydraSortName;
  if (cardId == 0x055C)
    return (u8 *)sReptilianneMedusaSortName;
  if (cardId == 0x055D)
    return (u8 *)sReptilianneNagaSortName;
  if (cardId == 0x055E)
    return (u8 *)sReptiliannePoisonSortName;
  if (cardId == 0x055F)
    return (u8 *)sReptilianneScyllaSortName;
  if (cardId == 0x0560)
    return (u8 *)sReptilianneServantSortName;
  if (cardId == 0x0561)
    return (u8 *)sReptilianneSpawnSortName;
  if (cardId == 0x0562)
    return (u8 *)sReptilianneVaskiiSortName;
  if (cardId == 0x0563)
    return (u8 *)sReptilianneViperSortName;
  if (cardId == 0x0564)
    return (u8 *)sReturnOfTheDragonLordsSortName;
  if (cardId == 0x0565)
    return (u8 *)sSilversCrySortName;
  if (cardId == 0x0566)
    return (u8 *)sSnakeRainSortName;
  if (cardId == 0x0567)
    return (u8 *)sSnakeWhistleSortName;
  if (cardId == 0x0568)
    return (u8 *)sStardustDragonSortName;
  if (cardId == 0x0569)
    return (u8 *)sThatGrassLooksGreenerSortName;
  if (cardId == 0x056A)
    return (u8 *)sTheMelodyOfAwakeningDragonSortName;
  if (cardId == 0x056B)
    return (u8 *)sTheWhiteStoneOfAncientsSortName;
  if (cardId == 0x056C)
    return (u8 *)sTheWhiteStoneOfLegendSortName;
  if (cardId == 0x056D)
    return (u8 *)sTriangleEcstasySparkSortName;
  if (cardId == 0x056E)
    return (u8 *)sVennominagaTheDeityOfPoisonousSnakesSortName;
  if (cardId == 0x056F)
    return (u8 *)sVennominonTheKingOfPoisonousSnakesSortName;
  if (cardId == 0x0570)
    return (u8 *)sVenomBoaSortName;
  if (cardId == 0x0571)
    return (u8 *)sVenomBurnSortName;
  if (cardId == 0x0572)
    return (u8 *)sVenomCobraSortName;
  if (cardId == 0x0573)
    return (u8 *)sVenomSerpentSortName;
  if (cardId == 0x0574)
    return (u8 *)sVenomShotSortName;
  if (cardId == 0x0575)
    return (u8 *)sVenomSnakeSortName;
  if (cardId == 0x0576)
    return (u8 *)sVenomSwampSortName;
  if (cardId == 0x0577)
    return (u8 *)sVipersRebirthSortName;
  if (cardId == 0x0578)
    return (u8 *)sYowieSortName;
  if (cardId == 0x0579)
    return (u8 *)sAceOfSwordSortName;
  if (cardId == 0x057A)
    return (u8 *)sAceOfWandSortName;
  if (cardId == 0x057B)
    return (u8 *)sArcanaCallSortName;
  if (cardId == 0x057C)
    return (u8 *)sArcanaForce0TheFoolSortName;
  if (cardId == 0x057D)
    return (u8 *)sArcanaForceExTheDarkRulerSortName;
  if (cardId == 0x057E)
    return (u8 *)sArcanaForceExTheLightRulerSortName;
  if (cardId == 0x057F)
    return (u8 *)sArcanaForceITheMagicianSortName;
  if (cardId == 0x0580)
    return (u8 *)sArcanaForceIiiTheEmpressSortName;
  if (cardId == 0x0581)
    return (u8 *)sArcanaForceIvTheEmperorSortName;
  if (cardId == 0x0582)
    return (u8 *)sArcanaForceViTheLoversSortName;
  if (cardId == 0x0583)
    return (u8 *)sArcanaForceViiTheChariotSortName;
  if (cardId == 0x0584)
    return (u8 *)sArcanaForceXivTemperanceSortName;
  if (cardId == 0x0585)
    return (u8 *)sArcanaForceXviiiTheMoonSortName;
  if (cardId == 0x0586)
    return (u8 *)sArcanaForceXxiTheWorldSortName;
  if (cardId == 0x0587)
    return (u8 *)sAurkusLightswornDruidSortName;
  if (cardId == 0x0588)
    return (u8 *)sCelestiaLightswornAngelSortName;
  if (cardId == 0x0589)
    return (u8 *)sChargeOfTheLightBrigadeSortName;
  if (cardId == 0x058A)
    return (u8 *)sChrysalisChickySortName;
  if (cardId == 0x058B)
    return (u8 *)sChrysalisDolphinSortName;
  if (cardId == 0x058C)
    return (u8 *)sChrysalisMoleSortName;
  if (cardId == 0x058D)
    return (u8 *)sChrysalisPantailSortName;
  if (cardId == 0x058E)
    return (u8 *)sChrysalisPinnySortName;
  if (cardId == 0x058F)
    return (u8 *)sCocoonPartySortName;
  if (cardId == 0x0590)
    return (u8 *)sCocoonRebirthSortName;
  if (cardId == 0x0591)
    return (u8 *)sColosseumCageOfTheGladiatorBeastsSortName;
  if (cardId == 0x0592)
    return (u8 *)sContactSortName;
  if (cardId == 0x0593)
    return (u8 *)sConvertContactSortName;
  if (cardId == 0x0594)
    return (u8 *)sCrossKeeperSortName;
  if (cardId == 0x0595)
    return (u8 *)sEhrenLightswornMonkSortName;
  if (cardId == 0x0596)
    return (u8 *)sElementalHeroAirNeosSortName;
  if (cardId == 0x0597)
    return (u8 *)sElementalHeroAquaNeosSortName;
  if (cardId == 0x0598)
    return (u8 *)sElementalHeroChaosNeosSortName;
  if (cardId == 0x0599)
    return (u8 *)sElementalHeroDarkNeosSortName;
  if (cardId == 0x059A)
    return (u8 *)sElementalHeroFlareNeosSortName;
  if (cardId == 0x059B)
    return (u8 *)sElementalHeroGlowNeosSortName;
  if (cardId == 0x059C)
    return (u8 *)sElementalHeroGrandNeosSortName;
  if (cardId == 0x059D)
    return (u8 *)sElementalHeroMagmaNeosSortName;
  if (cardId == 0x059E)
    return (u8 *)sElementalHeroNebulaNeosSortName;
  if (cardId == 0x059F)
    return (u8 *)sElementalHeroStormNeosSortName;
  if (cardId == 0x05A0)
    return (u8 *)sGaronithLightswornDragonSortName;
  if (cardId == 0x05A1)
    return (u8 *)sGarothLightswornWarriorSortName;
  if (cardId == 0x05A2)
    return (u8 *)sGladiatorBeastAlexanderSortName;
  if (cardId == 0x05A3)
    return (u8 *)sGladiatorBeastAndabataSortName;
  if (cardId == 0x05A4)
    return (u8 *)sGladiatorBeastAndalSortName;
  if (cardId == 0x05A5)
    return (u8 *)sGladiatorBeastAttorixSortName;
  if (cardId == 0x05A6)
    return (u8 *)sGladiatorBeastAugustusSortName;
  if (cardId == 0x05A7)
    return (u8 *)sGladiatorBeastBattleHalberdSortName;
  if (cardId == 0x05A8)
    return (u8 *)sGladiatorBeastBestiariSortName;
  if (cardId == 0x05A9)
    return (u8 *)sGladiatorBeastDariusSortName;
  if (cardId == 0x05AA)
    return (u8 *)sGladiatorBeastDimacariSortName;
  if (cardId == 0x05AB)
    return (u8 *)sGladiatorBeastEquesteSortName;
  if (cardId == 0x05AC)
    return (u8 *)sGladiatorBeastEssedariiSortName;
  if (cardId == 0x05AD)
    return (u8 *)sGladiatorBeastGaiodiazSortName;
  if (cardId == 0x05AE)
    return (u8 *)sGladiatorBeastGyzarusSortName;
  if (cardId == 0x05AF)
    return (u8 *)sGladiatorBeastHeraklinosSortName;
  if (cardId == 0x05B0)
    return (u8 *)sGladiatorBeastHoplomusSortName;
  if (cardId == 0x05B1)
    return (u8 *)sGladiatorBeastLaquariSortName;
  if (cardId == 0x05B2)
    return (u8 *)sGladiatorBeastMurmilloSortName;
  if (cardId == 0x05B3)
    return (u8 *)sGladiatorBeastNerokiusSortName;
  if (cardId == 0x05B4)
    return (u8 *)sGladiatorBeastOctaviusSortName;
  if (cardId == 0x05B5)
    return (u8 *)sGladiatorBeastRetiariSortName;
  if (cardId == 0x05B6)
    return (u8 *)sGladiatorBeastSagittariiSortName;
  if (cardId == 0x05B7)
    return (u8 *)sGladiatorBeastSamniteSortName;
  if (cardId == 0x05B8)
    return (u8 *)sGladiatorBeastSecutorSortName;
  if (cardId == 0x05B9)
    return (u8 *)sGladiatorBeastSpartacusSortName;
  if (cardId == 0x05BA)
    return (u8 *)sGladiatorBeastToraxSortName;
  if (cardId == 0x05BB)
    return (u8 *)sGladiatorBeastTygeriusSortName;
  if (cardId == 0x05BC)
    return (u8 *)sGladiatorBeastWarChariotSortName;
  if (cardId == 0x05BD)
    return (u8 *)sGladiatorBeastsBattleArchfiendShieldSortName;
  if (cardId == 0x05BE)
    return (u8 *)sGladiatorBeastsBattleGladiusSortName;
  if (cardId == 0x05BF)
    return (u8 *)sGladiatorBeastsBattleManicaSortName;
  if (cardId == 0x05C0)
    return (u8 *)sGloriousIllusionSortName;
  if (cardId == 0x05C1)
    return (u8 *)sInstantNeoSpaceSortName;
  if (cardId == 0x05C2)
    return (u8 *)sJainLightswornPaladinSortName;
  if (cardId == 0x05C3)
    return (u8 *)sJenisLightswornMenderSortName;
  if (cardId == 0x05C4)
    return (u8 *)sKnightOfPentaclesSortName;
  if (cardId == 0x05C5)
    return (u8 *)sLightBarrierSortName;
  if (cardId == 0x05C6)
    return (u8 *)sLightForceSortName;
  if (cardId == 0x05C7)
    return (u8 *)sLightOfDestructionSortName;
  if (cardId == 0x05C8)
    return (u8 *)sLightSpiralSortName;
  if (cardId == 0x05C9)
    return (u8 *)sLightswornBarrierSortName;
  if (cardId == 0x05CA)
    return (u8 *)sLightswornSabreSortName;
  if (cardId == 0x05CB)
    return (u8 *)sLuminaLightswornSummonerSortName;
  if (cardId == 0x05CC)
    return (u8 *)sLylaLightswornSorceressSortName;
  if (cardId == 0x05CD)
    return (u8 *)sMichaelTheArchLightswornSortName;
  if (cardId == 0x05CE)
    return (u8 *)sMinervaTheExhaltedLightswornSortName;
  if (cardId == 0x05CF)
    return (u8 *)sMiracleContactSortName;
  if (cardId == 0x05D0)
    return (u8 *)sMoonTokenSortName;
  if (cardId == 0x05D1)
    return (u8 *)sNeoSpaceSortName;
  if (cardId == 0x05D2)
    return (u8 *)sNeoSpaceConnectorSortName;
  if (cardId == 0x05D3)
    return (u8 *)sNeoSpacianAirHummingbirdSortName;
  if (cardId == 0x05D4)
    return (u8 *)sNeoSpacianAquaDolphinSortName;
  if (cardId == 0x05D5)
    return (u8 *)sNeoSpacianDarkPantherSortName;
  if (cardId == 0x05D6)
    return (u8 *)sNeoSpacianFlareScarabSortName;
  if (cardId == 0x05D7)
    return (u8 *)sNeoSpacianGlowMossSortName;
  if (cardId == 0x05D8)
    return (u8 *)sNeoSpacianGrandMoleSortName;
  if (cardId == 0x05D9)
    return (u8 *)sNexSortName;
  if (cardId == 0x05DA)
    return (u8 *)sNextSortName;
  if (cardId == 0x05DB)
    return (u8 *)sPentacleOfAceSortName;
  if (cardId == 0x05DC)
    return (u8 *)sRaidenHandOfTheLightswornSortName;
  if (cardId == 0x05DD)
    return (u8 *)sRealmOfLightSortName;
  if (cardId == 0x05DE)
    return (u8 *)sRescueCatSortName;
  if (cardId == 0x05DF)
    return (u8 *)sRescueRabbitSortName;
  if (cardId == 0x05E0)
    return (u8 *)sReversalOfFateSortName;
  if (cardId == 0x05E1)
    return (u8 *)sRinyanLightswornRogueSortName;
  if (cardId == 0x05E2)
    return (u8 *)sRykoLightswornHunterSortName;
  if (cardId == 0x05E3)
    return (u8 *)sShireLightswornSpiritSortName;
  if (cardId == 0x05E4)
    return (u8 *)sSolarRechargeSortName;
  if (cardId == 0x05E5)
    return (u8 *)sSuitOfSwordXSortName;
  if (cardId == 0x05E6)
    return (u8 *)sThumbsDownSortName;
  if (cardId == 0x05E7)
    return (u8 *)sTourOfDoomSortName;
  if (cardId == 0x05E8)
    return (u8 *)sTrojanGladiatorBeastSortName;
  if (cardId == 0x05E9)
    return (u8 *)sTwlightTwinDragonsSortName;
  if (cardId == 0x05EA)
    return (u8 *)sVanquishingLightSortName;
  if (cardId == 0x05EB)
    return (u8 *)sWulfLightswornBeastSortName;
  if (cardId == 0x05EC)
    return (u8 *)sAllOutAttacksSortName;
  if (cardId == 0x05ED)
    return (u8 *)sAncientFairyDragonSortName;
  if (cardId == 0x05EE)
    return (u8 *)sAncientGearSortName;
  if (cardId == 0x05EF)
    return (u8 *)sAncientGearBeastSortName;
  if (cardId == 0x05F0)
    return (u8 *)sAncientGearCannonSortName;
  if (cardId == 0x05F1)
    return (u8 *)sAncientGearCastleSortName;
  if (cardId == 0x05F2)
    return (u8 *)sAncientGearDrillSortName;
  if (cardId == 0x05F3)
    return (u8 *)sAncientGearEngineerSortName;
  if (cardId == 0x05F4)
    return (u8 *)sAncientGearExplosiveSortName;
  if (cardId == 0x05F5)
    return (u8 *)sAncientGearFactorySortName;
  if (cardId == 0x05F6)
    return (u8 *)sAncientGearFistSortName;
  if (cardId == 0x05F7)
    return (u8 *)sAncientGearGadjiltronChimeraSortName;
  if (cardId == 0x05F8)
    return (u8 *)sAncientGearGadjiltronDragonSortName;
  if (cardId == 0x05F9)
    return (u8 *)sAncientGearGolemSortName;
  if (cardId == 0x05FA)
    return (u8 *)sAncientGearKnightSortName;
  if (cardId == 0x05FB)
    return (u8 *)sAncientGearSoldierSortName;
  if (cardId == 0x05FC)
    return (u8 *)sAncientGearTankSortName;
  if (cardId == 0x05FD)
    return (u8 *)sAncientGearWorkshopSortName;
  if (cardId == 0x05FE)
    return (u8 *)sAncientLeafSortName;
  if (cardId == 0x05FF)
    return (u8 *)sAncientSacredWyvernSortName;
  if (cardId == 0x0600)
    return (u8 *)sArcanaKnightJokerSortName;
  if (cardId == 0x0601)
    return (u8 *)sArcaneBarrierSortName;
  if (cardId == 0x0602)
    return (u8 *)sArmityleTheChaosPhantasmSortName;
  if (cardId == 0x0603)
    return (u8 *)sBabycerasaurusSortName;
  if (cardId == 0x0604)
    return (u8 *)sBarrierStatueOfTheStormwindsSortName;
  if (cardId == 0x0605)
    return (u8 *)sBattleManiaSortName;
  if (cardId == 0x0606)
    return (u8 *)sBigEvolutionPillSortName;
  if (cardId == 0x0607)
    return (u8 *)sBlackWingedDragonSortName;
  if (cardId == 0x0608)
    return (u8 *)sBeastMachineKingBarbarosUrSortName;
  if (cardId == 0x0609)
    return (u8 *)sChainStrikeSortName;
  if (cardId == 0x060A)
    return (u8 *)sChainSummoningSortName;
  if (cardId == 0x060B)
    return (u8 *)sCoralDragonSortName;
  if (cardId == 0x060C)
    return (u8 *)sCrimsonBladerSortName;
  if (cardId == 0x060D)
    return (u8 *)sCrossDimensonalDuelSortName;
  if (cardId == 0x060E)
    return (u8 *)sDarkHorusSortName;
  if (cardId == 0x060F)
    return (u8 *)sDarkblazeDragonSortName;
  if (cardId == 0x0610)
    return (u8 *)sBootUpSoldierDreadDynamoSortName;
  if (cardId == 0x0611)
    return (u8 *)sDamageEqualsReptileSortName;
  if (cardId == 0x0612)
    return (u8 *)sDeSynchroSortName;
  if (cardId == 0x0613)
    return (u8 *)sDemiseKingOfArmageddonSortName;
  if (cardId == 0x0614)
    return (u8 *)sDoubleToolCAndDSortName;
  if (cardId == 0x0615)
    return (u8 *)sEndOfTheWorldSortName;
  if (cardId == 0x0616)
    return (u8 *)sEvolzarDolkkaSortName;
  if (cardId == 0x0617)
    return (u8 *)sExchangeOfTheSpiritSortName;
  if (cardId == 0x0618)
    return (u8 *)sFactoryOfOneHundredMachinesSortName;
  if (cardId == 0x0619)
    return (u8 *)sFieldBarrierSortName;
  if (cardId == 0x061A)
    return (u8 *)sFlameRulerSortName;
  if (cardId == 0x061B)
    return (u8 *)sFormulaSynchronSortName;
  if (cardId == 0x061C)
    return (u8 *)sFossilExcavationSortName;
  if (cardId == 0x061D)
    return (u8 *)sGadgetBoxSortName;
  if (cardId == 0x061E)
    return (u8 *)sGeartownSortName;
  if (cardId == 0x061F)
    return (u8 *)sGladiatorProvingGroundSortName;
  if (cardId == 0x0620)
    return (u8 *)sGrandConvergenceSortName;
  if (cardId == 0x0621)
    return (u8 *)sGreatPoseidonBeetleSortName;
  if (cardId == 0x0622)
    return (u8 *)sGreenBaboonDefenderOfTheForestSortName;
  if (cardId == 0x0623)
    return (u8 *)sGungnirDragonOfTheIceBarrierSortName;
  if (cardId == 0x0624)
    return (u8 *)sHeraldOfUlimatenessSortName;
  if (cardId == 0x0625)
    return (u8 *)sHonestSortName;
  if (cardId == 0x0626)
    return (u8 *)sDragonsMirrorSortName;
  if (cardId == 0x0627)
    return (u8 *)sHuntingInstinctSortName;
  if (cardId == 0x0628)
    return (u8 *)sIcarusAttackSortName;
  if (cardId == 0x0629)
    return (u8 *)sJunkSynchronSortName;
  if (cardId == 0x062A)
    return (u8 *)sLevelTuningSortName;
  if (cardId == 0x062B)
    return (u8 *)sLeviairTheSeaDragonSortName;
  if (cardId == 0x062C)
    return (u8 *)sLifeStreamDragonSortName;
  if (cardId == 0x062D)
    return (u8 *)sMacroCosmosSortName;
  if (cardId == 0x062E)
    return (u8 *)sMagicalArmShieldSortName;
  if (cardId == 0x062F)
    return (u8 *)sMagicalMarionetteSortName;
  if (cardId == 0x0630)
    return (u8 *)sMagiciansCircleSortName;
  if (cardId == 0x0631)
    return (u8 *)sMagnaDragoSortName;
  if (cardId == 0x0632)
    return (u8 *)sMirageDragonSortName;
  if (cardId == 0x0633)
    return (u8 *)sMontageDragonSortName;
  if (cardId == 0x0634)
    return (u8 *)sMorphtronicAcceleratorSortName;
  if (cardId == 0x0635)
    return (u8 *)sMorphtronicBindSortName;
  if (cardId == 0x0636)
    return (u8 *)sMorphtronicBoardenSortName;
  if (cardId == 0x0637)
    return (u8 *)sMorphtronicBoomboxenSortName;
  if (cardId == 0x0638)
    return (u8 *)sMorphtronicCameranSortName;
  if (cardId == 0x0639)
    return (u8 *)sMorphtronicCelfonSortName;
  if (cardId == 0x063A)
    return (u8 *)sMorphtronicClockenSortName;
  if (cardId == 0x063B)
    return (u8 *)sMorphtronicConverterSortName;
  if (cardId == 0x063C)
    return (u8 *)sMorphtronicCordSortName;
  if (cardId == 0x063D)
    return (u8 *)sMorphtronicDatatronSortName;
  if (cardId == 0x063E)
    return (u8 *)sMorphtronicEarfonSortName;
  if (cardId == 0x063F)
    return (u8 *)sMorphtronicEngineSortName;
  if (cardId == 0x0640)
    return (u8 *)sMorphtronicForcefieldSortName;
  if (cardId == 0x0641)
    return (u8 *)sMorphtronicImpactReturnSortName;
  if (cardId == 0x0642)
    return (u8 *)sMorphtronicLantronSortName;
  if (cardId == 0x0643)
    return (u8 *)sMorphtronicMagnenSortName;
  if (cardId == 0x0644)
    return (u8 *)sMorphtronicMagnenBarSortName;
  if (cardId == 0x0645)
    return (u8 *)sMorphtronicMapSortName;
  if (cardId == 0x0646)
    return (u8 *)sMorphtronicMonitronSortName;
  if (cardId == 0x0647)
    return (u8 *)sMorphtronicRadionSortName;
  if (cardId == 0x0648)
    return (u8 *)sMorphtronicRemotenSortName;
  if (cardId == 0x0649)
    return (u8 *)sMorphtronicRepairUnitSortName;
  if (cardId == 0x064A)
    return (u8 *)sMorphtronicRustyEngineSortName;
  if (cardId == 0x064B)
    return (u8 *)sMorphtronicScannenSortName;
  if (cardId == 0x064C)
    return (u8 *)sMorphtronicScopenSortName;
  if (cardId == 0x064D)
    return (u8 *)sMorphtronicSlingenSortName;
  if (cardId == 0x064E)
    return (u8 *)sMorphtronicMixupSortName;
  if (cardId == 0x064F)
    return (u8 *)sMorphtronicSmartfonSortName;
  if (cardId == 0x0650)
    return (u8 *)sMorphtronicStaplenSortName;
  if (cardId == 0x0651)
    return (u8 *)sMorphtronicTelefonSortName;
  if (cardId == 0x0652)
    return (u8 *)sMorphtronicVacuumenSortName;
  if (cardId == 0x0653)
    return (u8 *)sMorphtronicVideonSortName;
  if (cardId == 0x0654)
    return (u8 *)sNaturiaBeastSortName;
  if (cardId == 0x0655)
    return (u8 *)sNitroWarriorSortName;
  if (cardId == 0x0656)
    return (u8 *)sPowerFilterSortName;
  if (cardId == 0x0657)
    return (u8 *)sPseudoSpaceSortName;
  if (cardId == 0x0658)
    return (u8 *)sRainbowDarkDragonSortName;
  if (cardId == 0x0659)
    return (u8 *)sRoadWarriorSortName;
  if (cardId == 0x065A)
    return (u8 *)sScrapIronScarecrowSortName;
  if (cardId == 0x065B)
    return (u8 *)sSilentMagicianLv4SortName;
  if (cardId == 0x065C)
    return (u8 *)sSilentMagicianLv8SortName;
  if (cardId == 0x065D)
    return (u8 *)sSpellChronicleSortName;
  if (cardId == 0x065E)
    return (u8 *)sSpellGearSortName;
  if (cardId == 0x065F)
    return (u8 *)sOverflowingTreasureSortName;
  if (cardId == 0x0660)
    return (u8 *)sSpellStrikerSortName;
  if (cardId == 0x0661)
    return (u8 *)sTGHyperLibrarianSortName;
  if (cardId == 0x0662)
    return (u8 *)sTatsunokoSortName;
  if (cardId == 0x0663)
    return (u8 *)sTrishulaDragonOfTheIceBarrierSortName;
  if (cardId == 0x0664)
    return (u8 *)sTuningwareSortName;
  if (cardId == 0x0665)
    return (u8 *)sTurboBoosterSortName;
  if (cardId == 0x0666)
    return (u8 *)sTurboCannonSortName;
  if (cardId == 0x0667)
    return (u8 *)sTurboRocketSortName;
  if (cardId == 0x0668)
    return (u8 *)sTurboSynchronSortName;
  if (cardId == 0x0669)
    return (u8 *)sTyrannoInfinitySortName;
  if (cardId == 0x066A)
    return (u8 *)sUltimateAncientGearGolemSortName;
  if (cardId == 0x066B)
    return (u8 *)sUltimateTyrannoSortName;
  if (cardId == 0x066C)
    return (u8 *)sUnstableEvolutionSortName;
  if (cardId == 0x066D)
    return (u8 *)sUrgentTuningSortName;
  if (cardId == 0x066E)
    return (u8 *)sWarriorOfAtlantisSortName;
  if (cardId == 0x066F)
    return (u8 *)sWaterhazardSortName;
  if (cardId == 0x0670)
    return (u8 *)sWeaponChangeSortName;
  if (cardId == 0x0671)
    return (u8 *)sWetlandsSortName;
  if (cardId == 0x0672)
    return (u8 *)sXSaberAirbellumSortName;
  if (cardId == 0x0673)
    return (u8 *)sACatOfIllOmenSortName;
  if (cardId == 0x0674)
    return (u8 *)sAmazonessBabyTigerSortName;
  if (cardId == 0x0675)
    return (u8 *)sAmazonessPetLigerSortName;
  if (cardId == 0x0676)
    return (u8 *)sAmazonessSageSortName;
  if (cardId == 0x0677)
    return (u8 *)sAmazonessScoutsSortName;
  if (cardId == 0x0678)
    return (u8 *)sAmazonessFightingSpiritSortName;
  if (cardId == 0x0679)
    return (u8 *)sAmazonessSpellcasterSortName;
  if (cardId == 0x067A)
    return (u8 *)sAnteSortName;
  if (cardId == 0x067B)
    return (u8 *)sAquaJetSortName;
  if (cardId == 0x067C)
    return (u8 *)sAmazonessTraineeSortName;
  if (cardId == 0x067D)
    return (u8 *)sAnOwlOfLuckSortName;
  if (cardId == 0x067E)
    return (u8 *)sAtlanteanAttackSquadSortName;
  if (cardId == 0x067F)
    return (u8 *)sAtlanteanDragoonsSortName;
  if (cardId == 0x0680)
    return (u8 *)sAtlanteanHeavyInfantrySortName;
  if (cardId == 0x0681)
    return (u8 *)sAtlanteanMarksmanSortName;
  if (cardId == 0x0682)
    return (u8 *)sBeastKingBarbarosSortName;
  if (cardId == 0x0683)
    return (u8 *)sChainsawInsectSortName;
  if (cardId == 0x0684)
    return (u8 *)sCharmOfShabtiSortName;
  if (cardId == 0x0685)
    return (u8 *)sBazooTheSoulEaterSortName;
  if (cardId == 0x0686)
    return (u8 *)sDoubleCycloneSortName;
  if (cardId == 0x0687)
    return (u8 *)sForbiddenChaliceSortName;
  if (cardId == 0x0688)
    return (u8 *)sForbiddenDressSortName;
  if (cardId == 0x0689)
    return (u8 *)sForbiddenLanceSortName;
  if (cardId == 0x068A)
    return (u8 *)sDramaticRescueSortName;
  if (cardId == 0x068B)
    return (u8 *)sForgottenTempleOfTheDeepSortName;
  if (cardId == 0x068C)
    return (u8 *)sClearViceDragonSortName;
  if (cardId == 0x068D)
    return (u8 *)sCyberneticMagicianSortName;
  if (cardId == 0x068E)
    return (u8 *)sDarklordDesireSortName;
  if (cardId == 0x068F)
    return (u8 *)sDeepSeaDivaSortName;
  if (cardId == 0x0690)
    return (u8 *)sEnragedBattleOxSortName;
  if (cardId == 0x0691)
    return (u8 *)sFogKingSortName;
  if (cardId == 0x0692)
    return (u8 *)sGagagigoTheRisenSortName;
  if (cardId == 0x0693)
    return (u8 *)sGoldenHomunculusSortName;
  if (cardId == 0x0694)
    return (u8 *)sFusilierDragonTheDualModeBeastSortName;
  if (cardId == 0x0695)
    return (u8 *)sGravekeepersCannonholderSortName;
  if (cardId == 0x0696)
    return (u8 *)sGravekeepersChiefSortName;
  if (cardId == 0x0697)
    return (u8 *)sGravekeepersCommandantSortName;
  if (cardId == 0x0698)
    return (u8 *)sGravekeepersCurseSortName;
  if (cardId == 0x0699)
    return (u8 *)sGravekeepersDescendantSortName;
  if (cardId == 0x069A)
    return (u8 *)sGravekeepersGuardSortName;
  if (cardId == 0x069B)
    return (u8 *)sGravekeepersInscriptionSortName;
  if (cardId == 0x069C)
    return (u8 *)sGravekeepersPriestessSortName;
  if (cardId == 0x069D)
    return (u8 *)sGravekeepersRecruiterSortName;
  if (cardId == 0x069E)
    return (u8 *)sGravekeepersShamanSortName;
  if (cardId == 0x069F)
    return (u8 *)sGravekeepersSpearSoldierSortName;
  if (cardId == 0x06A0)
    return (u8 *)sGravekeepersSpySortName;
  if (cardId == 0x06A1)
    return (u8 *)sGravekeepersSteleSortName;
  if (cardId == 0x06A2)
    return (u8 *)sGravekeepersTrapSortName;
  if (cardId == 0x06A3)
    return (u8 *)sGravekeepersVassalSortName;
  if (cardId == 0x06A4)
    return (u8 *)sHalfCounterSortName;
  if (cardId == 0x06A5)
    return (u8 *)sInfectedMailSortName;
  if (cardId == 0x06A6)
    return (u8 *)sInfernoFireBlastSortName;
  if (cardId == 0x06A7)
    return (u8 *)sInfernoTempestSortName;
  if (cardId == 0x06A8)
    return (u8 *)sLemuriaTheForgottenCitySortName;
  if (cardId == 0x06A9)
    return (u8 *)sHeliosDuoMegistusSortName;
  if (cardId == 0x06AA)
    return (u8 *)sHeliosThePrimordialSunSortName;
  if (cardId == 0x06AB)
    return (u8 *)sHeliosTriceMegistusSortName;
  if (cardId == 0x06AC)
    return (u8 *)sLadyOfDSortName;
  if (cardId == 0x06AD)
    return (u8 *)sLevelEaterSortName;
  if (cardId == 0x06AE)
    return (u8 *)sLightrayDaedalusSortName;
  if (cardId == 0x06AF)
    return (u8 *)sLightrayGearfriedSortName;
  if (cardId == 0x06B0)
    return (u8 *)sGravekeepersVisionarySortName;
  if (cardId == 0x06B1)
    return (u8 *)sGravekeepersWatcherSortName;
  if (cardId == 0x06B2)
    return (u8 *)sMasterHyperionSortName;
  if (cardId == 0x06B3)
    return (u8 *)sMezukiSortName;
  if (cardId == 0x06B4)
    return (u8 *)sNecrofaceSortName;
  if (cardId == 0x06B5)
    return (u8 *)sMorayOfGreedSortName;
  if (cardId == 0x06B6)
    return (u8 *)sOilSortName;
  if (cardId == 0x06B7)
    return (u8 *)sOneDayOfPeaceSortName;
  if (cardId == 0x06B8)
    return (u8 *)sPotOfAvariceSortName;
  if (cardId == 0x06B9)
    return (u8 *)sReasoningSortName;
  if (cardId == 0x06BA)
    return (u8 *)sNumber39UtopiaSortName;
  if (cardId == 0x06BB)
    return (u8 *)sOceanDragonLordNeoDaedalusSortName;
  if (cardId == 0x06BC)
    return (u8 *)sPoseidraTheAtlanteanDragonSortName;
  if (cardId == 0x06BD)
    return (u8 *)sMaxxCSortName;
  if (cardId == 0x06BE)
    return (u8 *)sObliterateBlazeSortName;
  if (cardId == 0x06BF)
    return (u8 *)sQueensPawnSortName;
  if (cardId == 0x06C0)
    return (u8 *)sRiteOfSpiritSortName;
  if (cardId == 0x06C1)
    return (u8 *)sSoulLevySortName;
  if (cardId == 0x06C2)
    return (u8 *)sRoyalTributeSortName;
  if (cardId == 0x06C3)
    return (u8 *)sSalvageSortName;
  if (cardId == 0x06C4)
    return (u8 *)sShardOfGreedSortName;
  if (cardId == 0x06C5)
    return (u8 *)sSurfaceSortName;
  if (cardId == 0x06C6)
    return (u8 *)sSilentSwordsmanLv3SortName;
  if (cardId == 0x06C7)
    return (u8 *)sSilentSwordsmanLv5SortName;
  if (cardId == 0x06C8)
    return (u8 *)sSilentSwordsmanLv7SortName;
  if (cardId == 0x06C9)
    return (u8 *)sSoulAbsorbingBoneTowerSortName;
  if (cardId == 0x06CA)
    return (u8 *)sSpinedGillmanSortName;
  if (cardId == 0x06CB)
    return (u8 *)sSubstitoadSortName;
  if (cardId == 0x06CC)
    return (u8 *)sTheAgentOfDestructionVenusSortName;
  if (cardId == 0x06CD)
    return (u8 *)sTheAgentOfEntropyUranusSortName;
  if (cardId == 0x06CE)
    return (u8 *)sTheAgentOfMiraclesJupiterSortName;
  if (cardId == 0x06CF)
    return (u8 *)sTheSacredWatersInTheSkySortName;
  if (cardId == 0x06D0)
    return (u8 *)sTwisterSortName;
  if (cardId == 0x06D1)
    return (u8 *)sTheCalculatorSortName;
  if (cardId == 0x06D2)
    return (u8 *)sThunderEndDragonSortName;
  if (cardId == 0x06D3)
    return (u8 *)sTreebornFrogSortName;
  if (cardId == 0x06D4)
    return (u8 *)sTroopDragonSortName;
  if (cardId == 0x06D5)
    return (u8 *)sTualatinSortName;
  if (cardId == 0x06D6)
    return (u8 *)sVictoriaSortName;
  if (cardId == 0x06D7)
    return (u8 *)sWarmWormSortName;
  if (cardId == 0x06D8)
    return (u8 *)sWhiteHornedDragonSortName;
  if (cardId == 0x06D9)
    return (u8 *)sZeradiasHeraldOfHeavenSortName;
  if (cardId == 0x06DA)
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
