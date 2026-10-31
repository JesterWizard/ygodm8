#include "global.h"

#define NUM_CUSTOM_NAME_SORT_CARDS 740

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
static const u8 sFusionRecoverySortName[] APPEND_RODATA = "Fusion Recovery";
static const u8 sSkyscraperSortName[] APPEND_RODATA = "Skyscraper";
static const u8 sHHeatedHeartSortName[] APPEND_RODATA = "H - Heated Heart";
static const u8 sEEmergencyCallSortName[] APPEND_RODATA = "E - Emergency Call";
static const u8 sRRighteousJusticeSortName[] APPEND_RODATA = "R - Righteous Justice";
static const u8 sOOversoulSortName[] APPEND_RODATA = "O - Oversoul";
static const u8 sFutureFusionSortName[] APPEND_RODATA = "Future Fusion";
static const u8 sElementalHeroCaptainGoldSortName[] APPEND_RODATA = "Elemental HERO Captain Gold";
static const u8 sElementalHeroIceEdgeSortName[] APPEND_RODATA = "Elemental HERO Ice Edge";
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
static const u8 sRopeOfLifeSortName[] APPEND_RODATA = "Rope of Life";
static const u8 sRoyalMagicalLibrarySortName[] APPEND_RODATA = "Royal Magical Library";
static const u8 sScapegoatSortName[] APPEND_RODATA = "Scapegoat";
static const u8 sSecondCoinTossSortName[] APPEND_RODATA = "Second Coin Toss";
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
static const u8 sSummonerOfIllusionsSortName[] APPEND_RODATA = "Summoner of Illusions";
static const u8 sTheAForcesSortName[] APPEND_RODATA = "The A. Forces";
static const u8 sTheAgentOfJudgmentSaturnSortName[] APPEND_RODATA = "The Agent of Judgment - Saturn";
static const u8 sTheAgentOfWisdomMercurySortName[] APPEND_RODATA = "The Agent of Wisdom - Mercury";
static const u8 sTheCreatorSortName[] APPEND_RODATA = "The Creator";
static const u8 sTheCreatorIncarnateSortName[] APPEND_RODATA = "The Creator Incarnate";
static const u8 sTheLawOfTheNormalSortName[] APPEND_RODATA = "The Law of the Normal";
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
static const u8 sChainMaterialSortName[] APPEND_RODATA = "Chain Material";
static const u8 sCupOfAceSortName[] APPEND_RODATA = "Cup of Ace";
static const u8 sDarkContactSortName[] APPEND_RODATA = "Dark Contact";
static const u8 sDarkFusionSortName[] APPEND_RODATA = "Dark Fusion";
static const u8 sDarkMagicAttackSortName[] APPEND_RODATA = "Dark Magic Attack";
static const u8 sDriedWindsSortName[] APPEND_RODATA = "Dried Winds";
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
static const u8 sHarpiesHuntingGroundSortName[] APPEND_RODATA = "Harpies' Hunting Ground";
static const u8 sHeraldOfPerfectionSortName[] APPEND_RODATA = "Herald of Perfection";
static const u8 sHeroKidSortName[] APPEND_RODATA = "Hero Kid";
static const u8 sHumidWindsSortName[] APPEND_RODATA = "Humid Winds";
static const u8 sSnakeRainSortName[] APPEND_RODATA = "Snake Rain";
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
static const u8 sGarothLightswornWarriorSortName[] APPEND_RODATA = "Garoth, Lightsworn Warrior";
static const u8 sGladiatorBeastAlexanderSortName[] APPEND_RODATA = "Gladiator Beast Alexander";
static const u8 sGladiatorBeastAndalSortName[] APPEND_RODATA = "Gladiator Beast Andal";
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
static const u8 sGladiatorBeastWarChariotSortName[] APPEND_RODATA = "Gladiator Beast War Chariot";
static const u8 sGladiatorBeastsBattleArchfiendShieldSortName[] APPEND_RODATA = "Gladiator Beast's Battle Archfiend Shield";
static const u8 sGladiatorBeastsBattleGladiusSortName[] APPEND_RODATA = "Gladiator Beast's Battle Gladius";
static const u8 sGladiatorBeastsBattleManicaSortName[] APPEND_RODATA = "Gladiator Beast's Battle Manica";
static const u8 sGloriousIllusionSortName[] APPEND_RODATA = "Glorious Illusion";
static const u8 sInstantNeoSpaceSortName[] APPEND_RODATA = "Instant Neo Space";
static const u8 sJainLightswornPaladinSortName[] APPEND_RODATA = "Jain, Lightsworn Paladin";
static const u8 sKnightOfPentaclesSortName[] APPEND_RODATA = "Knight of Pentacles";
static const u8 sLightBarrierSortName[] APPEND_RODATA = "Light Barrier";
static const u8 sLightForceSortName[] APPEND_RODATA = "Light Force";
static const u8 sLightOfDestructionSortName[] APPEND_RODATA = "Light of Destruction";
static const u8 sLightSpiralSortName[] APPEND_RODATA = "Light Spiral";
static const u8 sLuminaLightswornSummonerSortName[] APPEND_RODATA = "Lumina, Lightsworn Summoner";
static const u8 sLylaLightswornSorceressSortName[] APPEND_RODATA = "Lyla, Lightsworn Sorceress";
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
static const u8 sRescueCatSortName[] APPEND_RODATA = "Rescue Cat";
static const u8 sReversalOfFateSortName[] APPEND_RODATA = "Reversal of Fate";
static const u8 sRykoLightswornHunterSortName[] APPEND_RODATA = "Ryko, Lightsworn Hunter";
static const u8 sSolarRechargeSortName[] APPEND_RODATA = "Solar Recharge";
static const u8 sSuitOfSwordXSortName[] APPEND_RODATA = "Suit of Sword X";
static const u8 sThumbsDownSortName[] APPEND_RODATA = "Thumbs Down";
static const u8 sTourOfDoomSortName[] APPEND_RODATA = "Tour of Doom";
static const u8 sTrojanGladiatorBeastSortName[] APPEND_RODATA = "Trojan Gladiator Beast";
static const u8 sTwlightTwinDragonsSortName[] APPEND_RODATA = "Twilight Twin Dragons";
static const u8 sVanquishingLightSortName[] APPEND_RODATA = "Vanquishing Light";
static const u8 sWulfLightswornBeastSortName[] APPEND_RODATA = "Wulf, Lightsworn Beast";
static const u8 sAllOutAttacksSortName[] APPEND_RODATA = "All-Out Attacks";
static const u8 sAncientGearSortName[] APPEND_RODATA = "Ancient Gear";
static const u8 sAncientGearBeastSortName[] APPEND_RODATA = "Ancient Gear Beast";
static const u8 sAncientGearCannonSortName[] APPEND_RODATA = "Ancient Gear Cannon";
static const u8 sAncientGearCastleSortName[] APPEND_RODATA = "Ancient Gear Castle";
static const u8 sAncientGearDrillSortName[] APPEND_RODATA = "Ancient Gear Drill";
static const u8 sAncientGearEngineerSortName[] APPEND_RODATA = "Ancient Gear Engineer";
static const u8 sAncientGearFactorySortName[] APPEND_RODATA = "Ancient Gear Factory";
static const u8 sAncientGearFistSortName[] APPEND_RODATA = "Ancient Gear Fist";
static const u8 sAncientGearGolemSortName[] APPEND_RODATA = "Ancient Gear Golem";
static const u8 sAncientGearKnightSortName[] APPEND_RODATA = "Ancient Gear Knight";
static const u8 sAncientGearSoldierSortName[] APPEND_RODATA = "Ancient Gear Soldier";
static const u8 sAncientGearTankSortName[] APPEND_RODATA = "Ancient Gear Tank";
static const u8 sAncientGearWorkshopSortName[] APPEND_RODATA = "Ancient Gear Workshop";
static const u8 sArcanaKnightJokerSortName[] APPEND_RODATA = "Arcana Knight Joker";
static const u8 sArcaneBarrierSortName[] APPEND_RODATA = "Arcane Barrier";
static const u8 sBarrierStatueOfTheStormwindsSortName[] APPEND_RODATA = "Barrier Statue of the Stormwinds";
static const u8 sBattleManiaSortName[] APPEND_RODATA = "Battle Mania";
static const u8 sBigEvolutionPillSortName[] APPEND_RODATA = "Big Evolution Pill";
static const u8 sBeastMachineKingBarbarosUrSortName[] APPEND_RODATA = "Beast Machine King Barbaros Ür";
static const u8 sChainStrikeSortName[] APPEND_RODATA = "Chain Strike";
static const u8 sChainSummoningSortName[] APPEND_RODATA = "Chain Summoning";
static const u8 sDarkHorusSortName[] APPEND_RODATA = "Dark Horus";
static const u8 sDarkblazeDragonSortName[] APPEND_RODATA = "Darkblaze Dragon";
static const u8 sDemiseKingOfArmageddonSortName[] APPEND_RODATA = "Demise, King of Armageddon";
static const u8 sEndOfTheWorldSortName[] APPEND_RODATA = "End of the World";
static const u8 sExchangeOfTheSpiritSortName[] APPEND_RODATA = "Exchange of the Spirit";
static const u8 sFieldBarrierSortName[] APPEND_RODATA = "Field Barrier";
static const u8 sFlameRulerSortName[] APPEND_RODATA = "Flame Ruler";
static const u8 sFossilExcavationSortName[] APPEND_RODATA = "Fossil Excavation";
static const u8 sGeartownSortName[] APPEND_RODATA = "Geartown";
static const u8 sGladiatorProvingGroundSortName[] APPEND_RODATA = "Gladiator Proving Ground";
static const u8 sGreenBaboonDefenderOfTheForestSortName[] APPEND_RODATA = "Green Baboon, Defender of the Forest";
static const u8 sHonestSortName[] APPEND_RODATA = "Honest";
static const u8 sDragonsMirrorSortName[] APPEND_RODATA = "Dragon's Mirror";
static const u8 sMacroCosmosSortName[] APPEND_RODATA = "Macro Cosmos";
static const u8 sMagicalArmShieldSortName[] APPEND_RODATA = "Magical Arm Shield";
static const u8 sMagicalMarionetteSortName[] APPEND_RODATA = "Magical Marionette";
static const u8 sMagiciansCircleSortName[] APPEND_RODATA = "Magician's Circle";
static const u8 sMirageDragonSortName[] APPEND_RODATA = "Mirage Dragon";
static const u8 sMontageDragonSortName[] APPEND_RODATA = "Montage Dragon";
static const u8 sSilentMagicianLv4SortName[] APPEND_RODATA = "Silent Magician LV4";
static const u8 sSilentMagicianLv8SortName[] APPEND_RODATA = "Silent Magician LV8";
static const u8 sSpellChronicleSortName[] APPEND_RODATA = "Spell Chronicle";
static const u8 sSpellGearSortName[] APPEND_RODATA = "Spell Gear";
static const u8 sOverflowingTreasureSortName[] APPEND_RODATA = "Overflowing Treasure";
static const u8 sUltimateAncientGearGolemSortName[] APPEND_RODATA = "Ultimate Ancient Gear Golem";
static const u8 sUltimateTyrannoSortName[] APPEND_RODATA = "Ultimate Tyranno";
static const u8 sUnstableEvolutionSortName[] APPEND_RODATA = "Unstable Evolution";
static const u8 sWarriorOfAtlantisSortName[] APPEND_RODATA = "Warrior of Atlantis";
static const u8 sWaterhazardSortName[] APPEND_RODATA = "Water Hazard";
static const u8 sWeaponChangeSortName[] APPEND_RODATA = "Weapon Change";
static const u8 sXSaberAirbellumSortName[] APPEND_RODATA = "X-Saber Airbellum";
static const u8 sACatOfIllOmenSortName[] APPEND_RODATA = "A Cat of Ill Omen";
static const u8 sAmazonessSageSortName[] APPEND_RODATA = "Amazoness Sage";
static const u8 sAmazonessScoutsSortName[] APPEND_RODATA = "Amazoness Scouts";
static const u8 sAmazonessFightingSpiritSortName[] APPEND_RODATA = "Amazoness Fighting Spirit";
static const u8 sAmazonessSpellcasterSortName[] APPEND_RODATA = "Amazoness Spellcaster";
static const u8 sAnteSortName[] APPEND_RODATA = "Ante";
static const u8 sAquaJetSortName[] APPEND_RODATA = "Aqua Jet";
static const u8 sAnOwlOfLuckSortName[] APPEND_RODATA = "An Owl of Luck";
static const u8 sBeastKingBarbarosSortName[] APPEND_RODATA = "Beast King Barbaros";
static const u8 sChainsawInsectSortName[] APPEND_RODATA = "Chainsaw Insect";
static const u8 sCharmOfShabtiSortName[] APPEND_RODATA = "Charm of Shabti";
static const u8 sBazooTheSoulEaterSortName[] APPEND_RODATA = "Bazoo the Soul-Eater";
static const u8 sDramaticRescueSortName[] APPEND_RODATA = "Dramatic Rescue";
static const u8 sForgottenTempleOfTheDeepSortName[] APPEND_RODATA = "Forgotten Temple of the Deep";
static const u8 sCyberneticMagicianSortName[] APPEND_RODATA = "Cybernetic Magician";
static const u8 sEnragedBattleOxSortName[] APPEND_RODATA = "Enraged Battle Ox";
static const u8 sFogKingSortName[] APPEND_RODATA = "Fog King";
static const u8 sGoldenHomunculusSortName[] APPEND_RODATA = "Golden Homunculus";
static const u8 sFusilierDragonTheDualModeBeastSortName[] APPEND_RODATA = "Fusilier Dragon, the Dual-Mode Beast";
static const u8 sGravekeepersCannonholderSortName[] APPEND_RODATA = "Gravekeeper's Cannonholder";
static const u8 sGravekeepersChiefSortName[] APPEND_RODATA = "Gravekeeper's Chief";
static const u8 sGravekeepersCommandantSortName[] APPEND_RODATA = "Gravekeeper's Commandant";
static const u8 sGravekeepersCurseSortName[] APPEND_RODATA = "Gravekeeper's Curse";
static const u8 sGravekeepersGuardSortName[] APPEND_RODATA = "Gravekeeper's Guard";
static const u8 sGravekeepersInscriptionSortName[] APPEND_RODATA = "Gravekeeper's Inscription";
static const u8 sGravekeepersRecruiterSortName[] APPEND_RODATA = "Gravekeeper's Recruiter";
static const u8 sGravekeepersSpearSoldierSortName[] APPEND_RODATA = "Gravekeeper's Spear Soldier";
static const u8 sGravekeepersSpySortName[] APPEND_RODATA = "Gravekeeper's Spy";
static const u8 sGravekeepersSteleSortName[] APPEND_RODATA = "Gravekeeper's Stele";
static const u8 sGravekeepersTrapSortName[] APPEND_RODATA = "Gravekeeper's Trap";
static const u8 sGravekeepersVassalSortName[] APPEND_RODATA = "Gravekeeper's Vassal";
static const u8 sHalfCounterSortName[] APPEND_RODATA = "Half Counter";
static const u8 sInfectedMailSortName[] APPEND_RODATA = "Infected Mail";
static const u8 sInfernoFireBlastSortName[] APPEND_RODATA = "Inferno Fire Blast";
static const u8 sLemuriaTheForgottenCitySortName[] APPEND_RODATA = "Lemuria, the Forgotten City";
static const u8 sHeliosDuoMegistusSortName[] APPEND_RODATA = "Helios Duo Megistus";
static const u8 sHeliosThePrimordialSunSortName[] APPEND_RODATA = "Helios - The Primordial Sun";
static const u8 sHeliosTriceMegistusSortName[] APPEND_RODATA = "Helios Trice Megistus";
static const u8 sGravekeepersWatcherSortName[] APPEND_RODATA = "Gravekeeper's Watcher";
static const u8 sMasterHyperionSortName[] APPEND_RODATA = "Master Hyperion";
static const u8 sNecrofaceSortName[] APPEND_RODATA = "Necroface";
static const u8 sMorayOfGreedSortName[] APPEND_RODATA = "Moray of Greed";
static const u8 sReasoningSortName[] APPEND_RODATA = "Reasoning";
static const u8 sOceanDragonLordNeoDaedalusSortName[] APPEND_RODATA = "Ocean Dragon Lord - Neo-Daedalus";
static const u8 sObliterateBlazeSortName[] APPEND_RODATA = "Obliterate!!! Blaze";
static const u8 sQueensPawnSortName[] APPEND_RODATA = "Queen's Pawn";
static const u8 sRiteOfSpiritSortName[] APPEND_RODATA = "Rite of Spirit";
static const u8 sSoulLevySortName[] APPEND_RODATA = "Soul Levy";
static const u8 sRoyalTributeSortName[] APPEND_RODATA = "Royal Tribute";
static const u8 sSalvageSortName[] APPEND_RODATA = "Salvage";
static const u8 sSilentSwordsmanLv3SortName[] APPEND_RODATA = "Silent Swordsman LV3";
static const u8 sSilentSwordsmanLv5SortName[] APPEND_RODATA = "Silent Swordsman LV5";
static const u8 sSilentSwordsmanLv7SortName[] APPEND_RODATA = "Silent Swordsman LV7";
static const u8 sSoulAbsorbingBoneTowerSortName[] APPEND_RODATA = "Soul-Absorbing Bone Tower";
static const u8 sSubstitoadSortName[] APPEND_RODATA = "Substitoad";
static const u8 sTheAgentOfDestructionVenusSortName[] APPEND_RODATA = "The Agent of Destruction - Venus";
static const u8 sTheAgentOfEntropyUranusSortName[] APPEND_RODATA = "The Agent of Entropy - Uranus";
static const u8 sTheAgentOfMiraclesJupiterSortName[] APPEND_RODATA = "The Agent of Miracles - Jupiter";
static const u8 sTheSacredWatersInTheSkySortName[] APPEND_RODATA = "The Sacred Waters in the Sky";
static const u8 sTwisterSortName[] APPEND_RODATA = "Twister";
static const u8 sTreebornFrogSortName[] APPEND_RODATA = "Treeborn Frog";
static const u8 sTroopDragonSortName[] APPEND_RODATA = "Troop Dragon";
static const u8 sVictoriaSortName[] APPEND_RODATA = "Victoria";
static const u8 sWarmWormSortName[] APPEND_RODATA = "Warm Worm";
static const u8 sWhiteHornedDragonSortName[] APPEND_RODATA = "White-Horned Dragon";
static const u8 sZeradiasHeraldOfHeavenSortName[] APPEND_RODATA = "Zeradias, Herald of Heaven";
static const u8 sTheAgentOfMysteruEarthSortName[] APPEND_RODATA = "The Agent of Mystery - Earth";

static const u16 sCustomCardsByName[NUM_CUSTOM_NAME_SORT_CARDS] APPEND_RODATA = {
  0x05C2, // A Cat of Ill Omen
  0x0456, // A Hero Emerges
  0x0405, // A Legendary Ocean
  0x0457, // A Wingbeat of Giant Dragon
  0x039D, // Absorbing Kid from the Sky
  0x052E, // Ace of Sword
  0x052F, // Ace of Wand
  0x037E, // Airknight Parshath
  0x058D, // All-Out Attacks
  0x0458, // Allure of Darkness
  0x050C, // Alluring Mirror Split
  0x03ED, // Amazoness Archer
  0x05C5, // Amazoness Fighting Spirit
  0x05C3, // Amazoness Sage
  0x05C4, // Amazoness Scouts
  0x05C6, // Amazoness Spellcaster
  0x03BD, // Amazoness Tiger
  0x037F, // Amphibious Bugroth MK-3
  0x05C9, // An Owl of Luck
  0x058E, // Ancient Gear
  0x058F, // Ancient Gear Beast
  0x0590, // Ancient Gear Cannon
  0x0591, // Ancient Gear Castle
  0x0592, // Ancient Gear Drill
  0x0593, // Ancient Gear Engineer
  0x0594, // Ancient Gear Factory
  0x0595, // Ancient Gear Fist
  0x0596, // Ancient Gear Golem
  0x0597, // Ancient Gear Knight
  0x0598, // Ancient Gear Soldier
  0x0599, // Ancient Gear Tank
  0x059A, // Ancient Gear Workshop
  0x033B, // Ancient Rules
  0x0459, // Andro Sphinx
  0x0443, // Angel's Tear
  0x05C7, // Ante
  0x045A, // Anti-Spell Fragrance
  0x045B, // Appropriate
  0x05C8, // Aqua Jet
  0x0530, // Arcana Call
  0x0531, // Arcana Force 0 - The Fool
  0x0532, // Arcana Force EX - The Dark Ruler
  0x0533, // Arcana Force EX - The Light Ruler
  0x0534, // Arcana Force I - The Magician
  0x0535, // Arcana Force III - The Empress
  0x0536, // Arcana Force IV - The Emperor
  0x0537, // Arcana Force VI - The Lovers
  0x0538, // Arcana Force VII - The Chariot
  0x0539, // Arcana Force XIV - Temperance
  0x053A, // Arcana Force XVIII - The Moon
  0x053B, // Arcana Force XXI - The World
  0x059B, // Arcana Knight Joker
  0x059C, // Arcane Barrier
  0x043F, // Archlord Kristya
  0x045F, // Armageddon Knight
  0x0463, // Armed Dragon LV10
  0x0460, // Armed Dragon LV3
  0x0461, // Armed Dragon LV5
  0x0462, // Armed Dragon LV7
  0x039E, // Arsenal Bug
  0x0441, // Athena
  0x0464, // Attack and Receive
  0x045C, // Attack Guidance Armor
  0x045D, // Attack Reflector Unit
  0x0403, // Autonomous Action Unit
  0x0465, // Backfire
  0x045E, // Backup Squad
  0x059D, // Barrier Statue of the Stormwinds
  0x03A0, // Battle Footballer
  0x059E, // Battle Mania
  0x05CD, // Bazoo the Soul-Eater
  0x05CA, // Beast King Barbaros
  0x05A0, // Beast Machine King Barbaros Ür
  0x03A9, // Berserk Gorilla
  0x0469, // Berserker Soul
  0x03E5, // Big Bang Shot
  0x059F, // Big Evolution Pill
  0x046A, // Birdface
  0x0415, // Black Luster Soldier - Envoy of the Beginning
  0x0380, // Black Tyranno
  0x03BE, // Blast Held by a Tribute
  0x0382, // Blasting The Ruins
  0x0351, // Block Attack
  0x03FD, // Blowback Dragon
  0x0324, // Blue-Eyes Shining Dragon
  0x03FF, // Book of Life
  0x03AB, // Book of Moon
  0x0400, // Book of Taiyou
  0x03D2, // Bottomless Shifting Sand
  0x0342, // Bowganian
  0x03C1, // Breaker the Magical Warrior
  0x046B, // Bubble Blaster
  0x046C, // Burden of the Mighty
  0x03AC, // Burning Algae
  0x039F, // Burning Land
  0x03EA, // Caius the Shadow Monarch
  0x0360, // Call of the Haunted
  0x046D, // Call of the Mummy
  0x046E, // Cannonball Spear Shellfish
  0x0385, // Card Destruction
  0x0326, // Card Of Sanctity
  0x0344, // Cat's Ear Tribe
  0x046F, // Celestial Sword - Eatos
  0x0328, // Chain Energy
  0x050D, // Chain Material
  0x05A1, // Chain Strike
  0x05A2, // Chain Summoning
  0x05CB, // Chainsaw Insect
  0x03FE, // Chaos Command Magician
  0x0414, // Chaos Emperor Dragon - Envoy of the End
  0x03AA, // Chaos Greed
  0x05CC, // Charm of Shabti
  0x0470, // Chimeratech Fortress Dragon
  0x042E, // Chimeratech Overdragon
  0x053C, // Chrysalis Chicky
  0x053D, // Chrysalis Dolphin
  0x053E, // Chrysalis Mole
  0x053F, // Chrysalis Pantail
  0x0540, // Chrysalis Pinny
  0x0471, // Clock Tower Prison
  0x0541, // Cocoon Party
  0x0542, // Cocoon Rebirth
  0x0384, // Coffin Seller
  0x0472, // Cold Wave
  0x0543, // Colosseum - Cage of the Gladiator Beasts
  0x03C0, // Confiscation
  0x0544, // Contact
  0x0473, // Continuous Destruction Punch
  0x0545, // Convert Contact
  0x032B, // Copycat
  0x033A, // Cost Down
  0x0445, // Court of Justice
  0x03CE, // Creature Swap
  0x0546, // Cross Keeper
  0x050E, // Cup of Ace
  0x0345, // Cure Mermaid
  0x0383, // Curse Of Darkness
  0x0451, // Cyber Barrier Dragon
  0x03E7, // Cyber Dragon
  0x03E9, // Cyber End Dragon
  0x0474, // Cyber Kirin
  0x0452, // Cyber Laser Dragon
  0x0475, // Cyber Phoenix
  0x03E8, // Cyber Twin Dragon
  0x0476, // Cyber Valley
  0x042F, // Cybernetic Fusion Support
  0x05D0, // Cybernetic Magician
  0x0477, // Cybernetic Zone
  0x047B, // D - Burst
  0x047C, // D - Force
  0x0478, // D - Tactics
  0x0479, // D - Time
  0x03BF, // D.D. Warrior
  0x047A, // Damage Polarizer
  0x03A1, // Dancing Fairy
  0x0455, // Dark Armed Dragon
  0x047D, // Dark Blade the Dragon Knight
  0x0481, // Dark City at Midnight
  0x050F, // Dark Contact
  0x0387, // Dark Driceratops
  0x03DB, // Dark Dust Spirit
  0x0453, // Dark End Dragon
  0x0510, // Dark Fusion
  0x047E, // Dark Grepher
  0x05A3, // Dark Horus
  0x0511, // Dark Magic Attack
  0x0343, // Dark Magic Curtain
  0x0406, // Dark Magician of Chaos
  0x0386, // Dark Room Of Nightmare
  0x03C4, // Dark Snake Syndrome
  0x05A4, // Darkblaze Dragon
  0x03AD, // Darklord Marie
  0x047F, // Darklord Nurse Reficule
  0x0480, // Darkness Neosphere
  0x0401, // De-Fusion
  0x0322, // Deck Destruction Virus
  0x0482, // Decoy Dragon
  0x0407, // Dedication through Light and Darkness
  0x0352, // Delinquent Duo
  0x05A5, // Demise, King of Armageddon
  0x0483, // Des Counterblow
  0x03C2, // Des Kangaroo
  0x0346, // Des Koala
  0x0484, // Despair from the Dark
  0x0485, // Destiny Draw
  0x0486, // Destiny End Dragoon
  0x0487, // Destiny HERO - Captain Tenacious
  0x0488, // Destiny HERO - Dasher
  0x0489, // Destiny HERO - Defender
  0x048A, // Destiny HERO - Diamond Dude
  0x048B, // Destiny HERO - Disk Commander
  0x048C, // Destiny HERO - Dogma
  0x048D, // Destiny HERO - Doom Lord
  0x048E, // Destiny HERO - Double Dude
  0x048F, // Destiny HERO - Drawhand
  0x0490, // Destiny HERO - Dread Servant
  0x0491, // Destiny HERO - Dreadmaster
  0x0492, // Destiny HERO - Dreamer
  0x0493, // Destiny HERO - Dynatag
  0x0494, // Destiny HERO - Fear Monger
  0x0495, // Destiny HERO - Malicious
  0x0496, // Destiny HERO - Plasma
  0x03C7, // Dice Jar
  0x0497, // Different Dimension Capsule
  0x0402, // Diffusion Wave-Motion
  0x0498, // Dimension Fusion
  0x0444, // Divine Sanctuary
  0x0499, // Divine Serpent Geh
  0x049D, // Doctor D
  0x049A, // Don Zaloog
  0x049E, // Doppelganger
  0x0399, // Double Coston
  0x049B, // Double Spell
  0x0336, // Double Summon
  0x05AF, // Dragon's Mirror
  0x049C, // Dragon's Rage
  0x04A5, // Drain Time
  0x0353, // Draining Shield
  0x05CE, // Dramatic Rescue
  0x0512, // Dried Winds
  0x03C3, // Drillago
  0x03A3, // Drop Off
  0x03E1, // Dust Tornado
  0x0427, // E - Emergency Call
  0x0365, // Ebon Magician Curran
  0x03E2, // Ectoplasmer
  0x0420, // Elemental HERO Absolute Zero
  0x0547, // Elemental HERO Air Neos
  0x0548, // Elemental HERO Aqua Neos
  0x03EE, // Elemental HERO Avian
  0x03F3, // Elemental HERO Bladedge
  0x03F1, // Elemental HERO Bubbleman
  0x03EF, // Elemental HERO Burstinatrix
  0x042B, // Elemental HERO Captain Gold
  0x0549, // Elemental HERO Chaos Neos
  0x03F4, // Elemental HERO Clayman
  0x054A, // Elemental HERO Dark Neos
  0x040B, // Elemental HERO Flame Wingman
  0x054B, // Elemental HERO Flare Neos
  0x0423, // Elemental HERO Flash
  0x054C, // Elemental HERO Glow Neos
  0x054D, // Elemental HERO Grand Neos
  0x041C, // Elemental HERO Great Tornado
  0x0419, // Elemental HERO Heat
  0x042C, // Elemental HERO Ice Edge
  0x041E, // Elemental HERO Knospe
  0x041A, // Elemental HERO Lady Heat
  0x054E, // Elemental HERO Magma Neos
  0x0410, // Elemental HERO Mariner
  0x03F5, // Elemental HERO Mudballman
  0x054F, // Elemental HERO Nebula Neos
  0x0411, // Elemental HERO Necroshade
  0x0416, // Elemental HERO Neos
  0x041B, // Elemental HERO Neos Alius
  0x0418, // Elemental HERO Ocean
  0x0409, // Elemental HERO Phoenix Enforcer
  0x041F, // Elemental HERO Poison Rose
  0x0404, // Elemental HERO Rampart Blaster
  0x040C, // Elemental HERO Shining Flare Wingman
  0x040A, // Elemental HERO Shining Phoenix Enforcer
  0x03F0, // Elemental HERO Sparkman
  0x0408, // Elemental HERO Steam Healer
  0x0550, // Elemental HERO Storm Neos
  0x042D, // Elemental HERO Stratos
  0x040D, // Elemental HERO Tempest
  0x041D, // Elemental HERO Terra Firma
  0x040F, // Elemental HERO Thunder Giant
  0x0422, // Elemental HERO Voltic
  0x0421, // Elemental HERO Wild Wingman
  0x040E, // Elemental HERO Wildedge
  0x03F2, // Elemental HERO Wildheart
  0x0417, // Elemental HERO Woodsman
  0x049F, // Emergency Provisions
  0x05A6, // End of the World
  0x05D1, // Enraged Battle Ox
  0x0513, // Evil Dragon Ananta
  0x0514, // Evil HERO Dark Gaia
  0x0515, // Evil HERO Infernal Gainer
  0x0516, // Evil HERO Infernal Prodigy
  0x0517, // Evil HERO Infernal Sniper
  0x0518, // Evil HERO Inferno Wing
  0x0519, // Evil HERO Lightning Golem
  0x051A, // Evil HERO Malicious Edge
  0x051B, // Evil HERO Malicious Fiend
  0x051C, // Evil HERO Wild Cyclone
  0x032A, // Exchange
  0x05A7, // Exchange of the Spirit
  0x04A0, // Exodius the Ultimate Forbidden Lord
  0x0339, // Fairy Box
  0x033E, // Familiar Knight
  0x04A1, // Fatal Abacus
  0x04A2, // Felgrand Dragon
  0x03AE, // Fenrir
  0x05A8, // Field Barrier
  0x04A6, // Fields Sanctuary
  0x039C, // Final Countdown
  0x03D3, // Fire Princess
  0x04A3, // Fires of Doomsday
  0x05A9, // Flame Ruler
  0x05D2, // Fog King
  0x04A4, // Forced Requisition
  0x05CF, // Forgotten Temple of the Deep
  0x05AA, // Fossil Excavation
  0x05D4, // Fusilier Dragon, the Dual-Mode Beast
  0x04A7, // Fusion Gate
  0x0424, // Fusion Recovery
  0x0432, // Fusion Sage
  0x042A, // Future Fusion
  0x0551, // Garoth, Lightsworn Warrior
  0x05AB, // Geartown
  0x03DC, // Ghost Knight of Jackal
  0x04A8, // Gift Card
  0x037C, // Gift Of The Mystical Elf
  0x037A, // Gilasaurus
  0x0552, // Gladiator Beast Alexander
  0x0553, // Gladiator Beast Andal
  0x0555, // Gladiator Beast Bestiari
  0x0556, // Gladiator Beast Darius
  0x0557, // Gladiator Beast Dimacari
  0x0558, // Gladiator Beast Equeste
  0x0559, // Gladiator Beast Essedarii
  0x055A, // Gladiator Beast Gaiodiaz
  0x055B, // Gladiator Beast Gyzarus
  0x055C, // Gladiator Beast Heraklinos
  0x055D, // Gladiator Beast Hoplomus
  0x055E, // Gladiator Beast Laquari
  0x055F, // Gladiator Beast Murmillo
  0x0560, // Gladiator Beast Nerokius
  0x0561, // Gladiator Beast Octavius
  0x0562, // Gladiator Beast Retiari
  0x0563, // Gladiator Beast Sagittarii
  0x0564, // Gladiator Beast Samnite
  0x0565, // Gladiator Beast Secutor
  0x0566, // Gladiator Beast Spartacus
  0x0567, // Gladiator Beast War Chariot
  0x0568, // Gladiator Beast's Battle Archfiend Shield
  0x0569, // Gladiator Beast's Battle Gladius
  0x0554, // Gladiator Beast's Battle Halberd
  0x056A, // Gladiator Beast's Battle Manica
  0x05AC, // Gladiator Proving Ground
  0x056B, // Glorious Illusion
  0x03A4, // Goblin King
  0x034E, // Goblin Thief
  0x04A9, // Goddess Bow
  0x05D3, // Golden Homunculus
  0x04AA, // Gorz the Emissary of Darkness
  0x0388, // Graceful Charity
  0x03A8, // Graceful Dice
  0x03A5, // Granadora
  0x04AB, // Granmarg the Rock Monarch
  0x05D5, // Gravekeeper's Cannonholder
  0x05D6, // Gravekeeper's Chief
  0x05D7, // Gravekeeper's Commandant
  0x05D8, // Gravekeeper's Curse
  0x05D9, // Gravekeeper's Guard
  0x05DA, // Gravekeeper's Inscription
  0x05DB, // Gravekeeper's Recruiter
  0x03C6, // Gravekeeper's Servant
  0x05DC, // Gravekeeper's Spear Soldier
  0x05DD, // Gravekeeper's Spy
  0x05DE, // Gravekeeper's Stele
  0x05DF, // Gravekeeper's Trap
  0x05E0, // Gravekeeper's Vassal
  0x05E8, // Gravekeeper's Watcher
  0x037B, // Gravity Bind
  0x0389, // Great Maju Garzett
  0x05AD, // Green Baboon, Defender of the Forest
  0x04AC, // Green Gadget
  0x0394, // Gren Maju Da Eiza
  0x04AD, // Ground Collapse
  0x0376, // Guardian Angel Joan
  0x04B1, // Guardian Eatos
  0x0348, // Guardian Treasure
  0x03A7, // Gyaku-Gire Panda
  0x0426, // H - Heated Heart
  0x05E1, // Half Counter
  0x0466, // Hamon, Lord of Striking Thunder
  0x03F6, // Harpie Lady 1
  0x03F7, // Harpie Lady 2
  0x03F8, // Harpie Lady 3
  0x051D, // Harpies' Hunting Ground
  0x034F, // Hayabusa Knight
  0x0446, // Hecatrice
  0x05E6, // Helios - The Primordial Sun
  0x05E5, // Helios Duo Megistus
  0x05E7, // Helios Trice Megistus
  0x04B2, // Herald of Creation
  0x051E, // Herald of Perfection
  0x04AE, // Hero Flash!!
  0x051F, // Hero Kid
  0x04B3, // Holactie the Creator of Light
  0x05AE, // Honest
  0x04B5, // Horus the Black Flame Dragon LV4
  0x04B6, // Horus the Black Flame Dragon LV6
  0x04B4, // Horus the Black Flame Dragon LV8
  0x0520, // Humid Winds
  0x03A6, // Hyper Hammerhead
  0x0393, // Imperial Order
  0x05E2, // Infected Mail
  0x05E3, // Inferno Fire Blast
  0x04AF, // Insect Imitation
  0x04B0, // Instant Fusion
  0x056C, // Instant Neo Space
  0x03D4, // Invader of the Throne
  0x043E, // Iofiel
  0x056D, // Jain, Lightsworn Paladin
  0x0349, // Jar of Greed
  0x03C5, // Jar Robber
  0x04B7, // Jowgen the Spiritualist
  0x03C9, // Jowls of Dark Demise
  0x04B8, // Judgment Dragon
  0x0379, // Just Deserts
  0x0392, // KA-2 Des Scissors
  0x032D, // Kaibaman
  0x03DD, // Kaiser Colosseum
  0x0361, // Kaiser Glider
  0x04B9, // King Dragun
  0x04BA, // King of the Swamp
  0x04BD, // King Tiger Wanghu
  0x03CA, // Kishido Spirit
  0x056E, // Knight of Pentacles
  0x03C8, // Knight's Title
  0x04BB, // Last Turn
  0x04BC, // Legendary Flame Lord
  0x04BE, // Lekunga
  0x05E4, // Lemuria, the Forgotten City
  0x03CF, // Lesser Fiend
  0x03FC, // Level Limit - Area A
  0x03BB, // Level Limit Area B
  0x03E3, // Levia Dragon Daedalus
  0x04BF, // Light and Darkness Dragon
  0x056F, // Light Barrier
  0x0454, // Light End Dragon
  0x0570, // Light Force
  0x0571, // Light of Destruction
  0x0572, // Light Spiral
  0x0378, // Limiter Removal
  0x0573, // Lumina, Lightsworn Summoner
  0x034C, // Luster Dragon
  0x0574, // Lyla, Lightsworn Sorceress
  0x05B0, // Macro Cosmos
  0x034A, // Mad Sword Beast
  0x032C, // Mage Power
  0x0350, // Magic Cylinder
  0x033C, // Magic Jammer
  0x05B1, // Magical Arm Shield
  0x04C0, // Magical Dimension
  0x04C1, // Magical Hats
  0x05B2, // Magical Marionette
  0x03AF, // Magical Merchant
  0x04C2, // Magical Plant Mandragola
  0x04C3, // Magical Scientist
  0x04C4, // Magical Stone Excavation
  0x05B3, // Magician's Circle
  0x0323, // Magician's Valkyria
  0x04C5, // Majestic Mech - Goryu
  0x03E0, // Maju Garzett
  0x03BA, // Man-Thro-Thro
  0x04C6, // Manju of the Ten Thousand Hands
  0x035C, // Marauding Captain
  0x04C7, // Marshmallon
  0x0373, // Maryokutai
  0x04C8, // Mask of Dispel
  0x0338, // Mask of Restrict
  0x04C9, // Mask of the Accursed
  0x05E9, // Master Hyperion
  0x0398, // Mataza the Zapper
  0x04CA, // Mausoleum of the Emperor
  0x04CB, // Mazera DeVille
  0x0375, // Mefist The Infernal General
  0x0374, // Mermaid Knight
  0x04CC, // Metamorphosis
  0x0354, // Meteor of Destruction
  0x04CD, // Meteorain
  0x0439, // Mighty Angel Virch
  0x0575, // Miracle Contact
  0x0412, // Miracle Fusion
  0x05B4, // Mirage Dragon
  0x04CE, // Mirage of Nightmare
  0x03FB, // Mirror Force
  0x03DF, // Mirror Wall
  0x03EB, // Mobius the Frost Monarch
  0x0363, // Moister Creature
  0x04CF, // Molten Zombie
  0x04D0, // Monster Gate
  0x04D1, // Monster Recovery
  0x05B5, // Montage Dragon
  0x0576, // Moon Token
  0x04D2, // Morale Boost
  0x05EB, // Moray of Greed
  0x04D3, // Mucus Yolk
  0x034D, // Mystical Shine Ball
  0x0334, // Mystical Space Typhoon
  0x04D4, // Mystik Wok
  0x05EA, // Necroface
  0x04D5, // Necrovalley
  0x0391, // Needle Burrower
  0x04D6, // Needle Wall
  0x035A, // Negate Attack
  0x0397, // Negative Energy
  0x0577, // Neo Space
  0x0578, // Neo Space Connector
  0x0579, // Neo-Spacian Air Hummingbird
  0x057A, // Neo-Spacian Aqua Dolphin
  0x057B, // Neo-Spacian Dark Panther
  0x057C, // Neo-Spacian Flare Scarab
  0x057D, // Neo-Spacian Glow Moss
  0x057E, // Neo-Spacian Grand Mole
  0x04D7, // Neos Wiseman
  0x057F, // NEX
  0x0580, // NEXT
  0x036E, // Nightmare Horse
  0x03DE, // Nightmare Wheel
  0x04D8, // Numinous Healer
  0x0429, // O - Oversoul
  0x05EE, // Obliterate!!! Blaze
  0x0337, // Obnoxious Celtic Guardian
  0x05ED, // Ocean Dragon Lord - Neo-Daedalus
  0x04D9, // Ojama King
  0x034B, // Ojama Trio
  0x04DA, // Over Destiny
  0x05BA, // Overflowing Treasure
  0x0430, // Overload Fusion
  0x04DB, // Painful Choice
  0x0325, // Paladin Of White Dragon
  0x04DC, // Pandemonium
  0x0581, // Pentacle of Ace
  0x0377, // Peten The Dark Clown
  0x04DD, // Photon Generator Unit
  0x0362, // Piranha Army
  0x04DE, // Poison of the Old Man
  0x03E6, // Polymerization
  0x03CB, // Possessed Dark Soul
  0x0431, // Power Bond
  0x039A, // Precious Cards From Beyond
  0x0447, // Premature Burial
  0x04E1, // Prophecy
  0x04DF, // Protector of the Sanctuary
  0x03EC, // Proto-Cyber Dragon
  0x0332, // Pyramid of Light
  0x05EF, // Queen's Pawn
  0x0428, // R - Righteous Justice
  0x04E0, // Raigeki Break
  0x0356, // Rain of Mercy
  0x0335, // Rare Metal Dragon
  0x03B0, // Raregold Armor
  0x0468, // Raviel, Lord of Phantasms
  0x0396, // Reaper on the Nightmare
  0x04E2, // Reaper Scythe - Dreadscythe
  0x05EC, // Reasoning
  0x037D, // Reckless Greed
  0x04E4, // Red Gadget
  0x04E3, // Red-Eyes Darkness Metal Dragon
  0x04E5, // Relay Soul
  0x035B, // Reload
  0x0582, // Rescue Cat
  0x0583, // Reversal of Fate
  0x04E6, // Reverse of Reverse
  0x03B6, // Ring of Destruction
  0x033F, // Riryoku
  0x05F0, // Rite of Spirit
  0x03B5, // Rivalry of Warlords
  0x035E, // Robbin' Goblin
  0x035F, // Robbin' Zombie
  0x04E7, // Rope of Life
  0x0395, // Royal Decree
  0x03CC, // Royal Knight
  0x04E8, // Royal Magical Library
  0x05F2, // Royal Tribute
  0x0584, // Ryko, Lightsworn Hunter
  0x03DA, // Ryu-Kishin Clown
  0x0341, // Sage's Stone
  0x05F3, // Salvage
  0x0372, // Sasuke Samurai
  0x03B7, // Sasuke Samurai #2
  0x03B8, // Sasuke Samurai #3
  0x04E9, // Scapegoat
  0x033D, // Seal of Orichalcos
  0x04EA, // Second Coin Toss
  0x035D, // Secret Barrel
  0x036C, // Self-Destruct Button
  0x043D, // Seraphim Blaster
  0x03B9, // Servant of Catabolism
  0x03B4, // Seven Tools of the Bandit
  0x04EB, // Share the Pain
  0x043C, // Shatiel
  0x0327, // Shield And Sword
  0x05B6, // Silent Magician LV4
  0x05B7, // Silent Magician LV8
  0x05F4, // Silent Swordsman LV3
  0x05F5, // Silent Swordsman LV5
  0x05F6, // Silent Swordsman LV7
  0x04EC, // Sixth Sense
  0x0347, // Skill Drain
  0x04ED, // Skilled Dark Magician
  0x04EE, // Skilled White Magician
  0x036D, // Skull Invitation
  0x0425, // Skyscraper
  0x04F1, // Skyscraper 2 - Hero City
  0x0521, // Snake Rain
  0x0357, // Solar Flare Dragon
  0x038E, // Solar Ray
  0x0585, // Solar Recharge
  0x04EF, // Solemn Judgment
  0x038F, // Solemn Wishes
  0x0321, // Sorcerer of Dark Magic
  0x0333, // Soul Exchange
  0x05F1, // Soul Levy
  0x038D, // Soul Taker
  0x05F7, // Soul-Absorbing Bone Tower
  0x04F0, // Spark Blaster
  0x0340, // Spear Dragon
  0x04F2, // Spell Absorption
  0x0329, // Spell Canceller
  0x05B8, // Spell Chronicle
  0x03F9, // Spell Economics
  0x05B9, // Spell Gear
  0x04F3, // Sphinx Teleia
  0x03D6, // Spirit Caller
  0x03A2, // Spirit of the Breeze
  0x03D0, // Spirit of the Pot of Greed
  0x03B1, // Spirit Reaper
  0x03BC, // Spirit Ryu
  0x0331, // St Joan
  0x04F4, // Statue of the Wicked
  0x04F5, // Staunch Defender
  0x0390, // Stealth Bird
  0x04F6, // Stray Lambs
  0x04F7, // Stronghold the Moving Fortress
  0x05F8, // Substitoad
  0x0586, // Suit of Sword X
  0x04F8, // Summoner of Illusions
  0x036B, // Swift Gaia The Fierce Knight
  0x0371, // Terrorking Salmon
  0x0440, // Tethys, Goddess of Light
  0x04F9, // The A. Forces
  0x0381, // The Agent Of Creation - Venus
  0x05F9, // The Agent of Destruction - Venus
  0x05FA, // The Agent of Entropy - Uranus
  0x0413, // The Agent of Force - Mars
  0x04FA, // The Agent of Judgment - Saturn
  0x05FB, // The Agent of Miracles - Jupiter
  0x0604, // The Agent of Mystery - Earth
  0x04FB, // The Agent of Wisdom - Mercury
  0x0435, // The Big Saturn
  0x04FC, // The Creator
  0x04FD, // The Creator Incarnate
  0x036A, // The Dark Door
  0x0438, // The Despair Uranus
  0x03D5, // The Flute of Summoning Dragon
  0x0370, // The Forceful Sentry
  0x0437, // The Grand Jupiter
  0x04FE, // The Law of the Normal
  0x05FC, // The Sacred Waters in the Sky
  0x03FA, // The Sanctuary in the Sky
  0x04FF, // The Shallow Grave
  0x0434, // The Splendid Venus
  0x03CD, // The Thing in the Crater
  0x044B, // The Tricky
  0x0436, // The Tripper Mercury
  0x0433, // The Tyrant Neptune
  0x044E, // The Wicked Avatar
  0x044C, // The Wicked Dreadroot
  0x044D, // The Wicked Eraser
  0x03E4, // Theban Nightmare
  0x0500, // Theinen the Great Sphinx
  0x0501, // Thestalos the Firestorm Monarch
  0x0369, // Thousand Energy
  0x038C, // Thousand Knives
  0x0587, // Thumbs Down
  0x03B2, // Thunder Crash
  0x0368, // Time Seal
  0x043A, // Tiny Angel
  0x0355, // Toll
  0x0503, // Toon World
  0x0504, // Tornado Bird
  0x0502, // Tornado Wall
  0x03B3, // Torpedo Fish
  0x0588, // Tour of Doom
  0x0450, // Trade-In
  0x0505, // Trap Dustshoot
  0x05FE, // Treeborn Frog
  0x0522, // Triangle Ecstasy Spark
  0x038A, // Triangle Power
  0x044F, // Tribute Doll
  0x0589, // Trojan Gladiator Beast
  0x05FF, // Troop Dragon
  0x058A, // Twilight Twin Dragons
  0x038B, // Twin Swords of Flashing Light - Tryce
  0x05FD, // Twister
  0x039B, // Tyrant Dragon
  0x05BB, // Ultimate Ancient Gear Golem
  0x0506, // Ultimate Obedient Fiend
  0x032E, // Ultimate Offering
  0x05BC, // Ultimate Tyranno
  0x032F, // United We Stand
  0x05BD, // Unstable Evolution
  0x0359, // Upstart Goblin
  0x0467, // Uria, Lord of Searing Flames
  0x0442, // Valhalla, Hall of the Fallen
  0x036F, // Vampire Baby
  0x058B, // Vanquishing Light
  0x03D7, // Vengeful Bog Spirit
  0x0523, // Vennominaga the Deity of Poisonous Snakes
  0x0524, // Vennominon the King of Poisonous Snakes
  0x0525, // Venom Boa
  0x0526, // Venom Burn
  0x0527, // Venom Cobra
  0x0528, // Venom Serpent
  0x0529, // Venom Shot
  0x052A, // Venom Snake
  0x052B, // Venom Swamp
  0x0600, // Victoria
  0x052C, // Viper's Rebirth
  0x03D8, // Wall of Revealing Light
  0x0601, // Warm Worm
  0x05BE, // Warrior of Atlantis
  0x0367, // Warrior of Zera
  0x0507, // Watapon
  0x05BF, // Water Hazard
  0x0330, // Wave Motion Cannon
  0x05C0, // Weapon Change
  0x0366, // Weather Report
  0x0508, // White Dragon Ritual
  0x0364, // White Magician Pikeru
  0x0602, // White-Horned Dragon
  0x0509, // Wild Nature's Release
  0x03D9, // World Suppression
  0x050A, // Wroughtweiler
  0x058C, // Wulf, Lightsworn Beast
  0x05C1, // X-Saber Airbellum
  0x0358, // Yata-Garasu
  0x050B, // Yellow Gadget
  0x052D, // Yowie
  0x0448, // Yubel
  0x0449, // Yubel - Terror Incarnate
  0x044A, // Yubel - The Ultimate Nightmare
  0x03D1, // Zaborg the Thunder Monarch
  0x0603, // Zeradias, Herald of Heaven
  0x043B, // Zeriel
};

static const u16 sCustomCardNameSortOrder[NUM_CUSTOM_NAME_SORT_CARDS] APPEND_RODATA = {
  1, // A Cat of Ill Omen
  2, // A Hero Emerges
  3, // A Legendary Ocean
  4, // A Wingbeat of Giant Dragon
  5, // Absorbing Kid from the Sky
  6, // Ace of Sword
  7, // Ace of Wand
  8, // Airknight Parshath
  9, // All-Out Attacks
  10, // Allure of Darkness
  11, // Alluring Mirror Split
  12, // Amazoness Archer
  13, // Amazoness Fighting Spirit
  14, // Amazoness Sage
  15, // Amazoness Scouts
  16, // Amazoness Spellcaster
  17, // Amazoness Tiger
  18, // Amphibious Bugroth MK-3
  19, // An Owl of Luck
  20, // Ancient Gear
  21, // Ancient Gear Beast
  22, // Ancient Gear Cannon
  23, // Ancient Gear Castle
  24, // Ancient Gear Drill
  25, // Ancient Gear Engineer
  26, // Ancient Gear Factory
  27, // Ancient Gear Fist
  28, // Ancient Gear Golem
  29, // Ancient Gear Knight
  30, // Ancient Gear Soldier
  31, // Ancient Gear Tank
  32, // Ancient Gear Workshop
  33, // Ancient Rules
  34, // Andro Sphinx
  35, // Angel's Tear
  36, // Ante
  37, // Anti-Spell Fragrance
  38, // Appropriate
  39, // Aqua Jet
  40, // Arcana Call
  41, // Arcana Force 0 - The Fool
  42, // Arcana Force EX - The Dark Ruler
  43, // Arcana Force EX - The Light Ruler
  44, // Arcana Force I - The Magician
  45, // Arcana Force III - The Empress
  46, // Arcana Force IV - The Emperor
  47, // Arcana Force VI - The Lovers
  48, // Arcana Force VII - The Chariot
  49, // Arcana Force XIV - Temperance
  50, // Arcana Force XVIII - The Moon
  51, // Arcana Force XXI - The World
  52, // Arcana Knight Joker
  53, // Arcane Barrier
  54, // Archlord Kristya
  55, // Armageddon Knight
  56, // Armed Dragon LV10
  57, // Armed Dragon LV3
  58, // Armed Dragon LV5
  59, // Armed Dragon LV7
  60, // Arsenal Bug
  61, // Athena
  62, // Attack and Receive
  63, // Attack Guidance Armor
  64, // Attack Reflector Unit
  65, // Autonomous Action Unit
  66, // Backfire
  67, // Backup Squad
  68, // Barrier Statue of the Stormwinds
  69, // Battle Footballer
  70, // Battle Mania
  71, // Bazoo the Soul-Eater
  72, // Beast King Barbaros
  73, // Beast Machine King Barbaros Ür
  74, // Berserk Gorilla
  75, // Berserker Soul
  76, // Big Bang Shot
  77, // Big Evolution Pill
  78, // Birdface
  79, // Black Luster Soldier - Envoy of the Beginning
  80, // Black Tyranno
  81, // Blast Held by a Tribute
  82, // Blasting The Ruins
  83, // Block Attack
  84, // Blowback Dragon
  85, // Blue-Eyes Shining Dragon
  86, // Book of Life
  87, // Book of Moon
  88, // Book of Taiyou
  89, // Bottomless Shifting Sand
  90, // Bowganian
  91, // Breaker the Magical Warrior
  92, // Bubble Blaster
  93, // Burden of the Mighty
  94, // Burning Algae
  95, // Burning Land
  96, // Caius the Shadow Monarch
  97, // Call of the Haunted
  98, // Call of the Mummy
  99, // Cannonball Spear Shellfish
  100, // Card Destruction
  101, // Card Of Sanctity
  102, // Cat's Ear Tribe
  103, // Celestial Sword - Eatos
  104, // Chain Energy
  105, // Chain Material
  106, // Chain Strike
  107, // Chain Summoning
  108, // Chainsaw Insect
  109, // Chaos Command Magician
  110, // Chaos Emperor Dragon - Envoy of the End
  111, // Chaos Greed
  112, // Charm of Shabti
  113, // Chimeratech Fortress Dragon
  114, // Chimeratech Overdragon
  115, // Chrysalis Chicky
  116, // Chrysalis Dolphin
  117, // Chrysalis Mole
  118, // Chrysalis Pantail
  119, // Chrysalis Pinny
  120, // Clock Tower Prison
  121, // Cocoon Party
  122, // Cocoon Rebirth
  123, // Coffin Seller
  124, // Cold Wave
  125, // Colosseum - Cage of the Gladiator Beasts
  126, // Confiscation
  127, // Contact
  128, // Continuous Destruction Punch
  129, // Convert Contact
  130, // Copycat
  131, // Cost Down
  132, // Court of Justice
  133, // Creature Swap
  134, // Cross Keeper
  135, // Cup of Ace
  136, // Cure Mermaid
  137, // Curse Of Darkness
  138, // Cyber Barrier Dragon
  139, // Cyber Dragon
  140, // Cyber End Dragon
  141, // Cyber Kirin
  142, // Cyber Laser Dragon
  143, // Cyber Phoenix
  144, // Cyber Twin Dragon
  145, // Cyber Valley
  146, // Cybernetic Fusion Support
  147, // Cybernetic Magician
  148, // Cybernetic Zone
  149, // D - Burst
  150, // D - Force
  151, // D - Tactics
  152, // D - Time
  153, // D.D. Warrior
  154, // Damage Polarizer
  155, // Dancing Fairy
  156, // Dark Armed Dragon
  157, // Dark Blade the Dragon Knight
  158, // Dark City at Midnight
  159, // Dark Contact
  160, // Dark Driceratops
  161, // Dark Dust Spirit
  162, // Dark End Dragon
  163, // Dark Fusion
  164, // Dark Grepher
  165, // Dark Horus
  166, // Dark Magic Attack
  167, // Dark Magic Curtain
  168, // Dark Magician of Chaos
  169, // Dark Room Of Nightmare
  170, // Dark Snake Syndrome
  171, // Darkblaze Dragon
  172, // Darklord Marie
  173, // Darklord Nurse Reficule
  174, // Darkness Neosphere
  175, // De-Fusion
  176, // Deck Destruction Virus
  177, // Decoy Dragon
  178, // Dedication through Light and Darkness
  179, // Delinquent Duo
  180, // Demise, King of Armageddon
  181, // Des Counterblow
  182, // Des Kangaroo
  183, // Des Koala
  184, // Despair from the Dark
  185, // Destiny Draw
  186, // Destiny End Dragoon
  187, // Destiny HERO - Captain Tenacious
  188, // Destiny HERO - Dasher
  189, // Destiny HERO - Defender
  190, // Destiny HERO - Diamond Dude
  191, // Destiny HERO - Disk Commander
  192, // Destiny HERO - Dogma
  193, // Destiny HERO - Doom Lord
  194, // Destiny HERO - Double Dude
  195, // Destiny HERO - Drawhand
  196, // Destiny HERO - Dread Servant
  197, // Destiny HERO - Dreadmaster
  198, // Destiny HERO - Dreamer
  199, // Destiny HERO - Dynatag
  200, // Destiny HERO - Fear Monger
  201, // Destiny HERO - Malicious
  202, // Destiny HERO - Plasma
  203, // Dice Jar
  204, // Different Dimension Capsule
  205, // Diffusion Wave-Motion
  206, // Dimension Fusion
  207, // Divine Sanctuary
  208, // Divine Serpent Geh
  209, // Doctor D
  210, // Don Zaloog
  211, // Doppelganger
  212, // Double Coston
  213, // Double Spell
  214, // Double Summon
  215, // Dragon's Mirror
  216, // Dragon's Rage
  217, // Drain Time
  218, // Draining Shield
  219, // Dramatic Rescue
  220, // Dried Winds
  221, // Drillago
  222, // Drop Off
  223, // Dust Tornado
  224, // E - Emergency Call
  225, // Ebon Magician Curran
  226, // Ectoplasmer
  227, // Elemental HERO Absolute Zero
  228, // Elemental HERO Air Neos
  229, // Elemental HERO Aqua Neos
  230, // Elemental HERO Avian
  231, // Elemental HERO Bladedge
  232, // Elemental HERO Bubbleman
  233, // Elemental HERO Burstinatrix
  234, // Elemental HERO Captain Gold
  235, // Elemental HERO Chaos Neos
  236, // Elemental HERO Clayman
  237, // Elemental HERO Dark Neos
  238, // Elemental HERO Flame Wingman
  239, // Elemental HERO Flare Neos
  240, // Elemental HERO Flash
  241, // Elemental HERO Glow Neos
  242, // Elemental HERO Grand Neos
  243, // Elemental HERO Great Tornado
  244, // Elemental HERO Heat
  245, // Elemental HERO Ice Edge
  246, // Elemental HERO Knospe
  247, // Elemental HERO Lady Heat
  248, // Elemental HERO Magma Neos
  249, // Elemental HERO Mariner
  250, // Elemental HERO Mudballman
  251, // Elemental HERO Nebula Neos
  252, // Elemental HERO Necroshade
  253, // Elemental HERO Neos
  254, // Elemental HERO Neos Alius
  255, // Elemental HERO Ocean
  256, // Elemental HERO Phoenix Enforcer
  257, // Elemental HERO Poison Rose
  258, // Elemental HERO Rampart Blaster
  259, // Elemental HERO Shining Flare Wingman
  260, // Elemental HERO Shining Phoenix Enforcer
  261, // Elemental HERO Sparkman
  262, // Elemental HERO Steam Healer
  263, // Elemental HERO Storm Neos
  264, // Elemental HERO Stratos
  265, // Elemental HERO Tempest
  266, // Elemental HERO Terra Firma
  267, // Elemental HERO Thunder Giant
  268, // Elemental HERO Voltic
  269, // Elemental HERO Wild Wingman
  270, // Elemental HERO Wildedge
  271, // Elemental HERO Wildheart
  272, // Elemental HERO Woodsman
  273, // Emergency Provisions
  274, // End of the World
  275, // Enraged Battle Ox
  276, // Evil Dragon Ananta
  277, // Evil HERO Dark Gaia
  278, // Evil HERO Infernal Gainer
  279, // Evil HERO Infernal Prodigy
  280, // Evil HERO Infernal Sniper
  281, // Evil HERO Inferno Wing
  282, // Evil HERO Lightning Golem
  283, // Evil HERO Malicious Edge
  284, // Evil HERO Malicious Fiend
  285, // Evil HERO Wild Cyclone
  286, // Exchange
  287, // Exchange of the Spirit
  288, // Exodius the Ultimate Forbidden Lord
  289, // Fairy Box
  290, // Familiar Knight
  291, // Fatal Abacus
  292, // Felgrand Dragon
  293, // Fenrir
  294, // Field Barrier
  295, // Fields Sanctuary
  296, // Final Countdown
  297, // Fire Princess
  298, // Fires of Doomsday
  299, // Flame Ruler
  300, // Fog King
  301, // Forced Requisition
  302, // Forgotten Temple of the Deep
  303, // Fossil Excavation
  304, // Fusilier Dragon, the Dual-Mode Beast
  305, // Fusion Gate
  306, // Fusion Recovery
  307, // Fusion Sage
  308, // Future Fusion
  309, // Garoth, Lightsworn Warrior
  310, // Geartown
  311, // Ghost Knight of Jackal
  312, // Gift Card
  313, // Gift Of The Mystical Elf
  314, // Gilasaurus
  315, // Gladiator Beast Alexander
  316, // Gladiator Beast Andal
  317, // Gladiator Beast Bestiari
  318, // Gladiator Beast Darius
  319, // Gladiator Beast Dimacari
  320, // Gladiator Beast Equeste
  321, // Gladiator Beast Essedarii
  322, // Gladiator Beast Gaiodiaz
  323, // Gladiator Beast Gyzarus
  324, // Gladiator Beast Heraklinos
  325, // Gladiator Beast Hoplomus
  326, // Gladiator Beast Laquari
  327, // Gladiator Beast Murmillo
  328, // Gladiator Beast Nerokius
  329, // Gladiator Beast Octavius
  330, // Gladiator Beast Retiari
  331, // Gladiator Beast Sagittarii
  332, // Gladiator Beast Samnite
  333, // Gladiator Beast Secutor
  334, // Gladiator Beast Spartacus
  335, // Gladiator Beast War Chariot
  336, // Gladiator Beast's Battle Archfiend Shield
  337, // Gladiator Beast's Battle Gladius
  338, // Gladiator Beast's Battle Halberd
  339, // Gladiator Beast's Battle Manica
  340, // Gladiator Proving Ground
  341, // Glorious Illusion
  342, // Goblin King
  343, // Goblin Thief
  344, // Goddess Bow
  345, // Golden Homunculus
  346, // Gorz the Emissary of Darkness
  347, // Graceful Charity
  348, // Graceful Dice
  349, // Granadora
  350, // Granmarg the Rock Monarch
  351, // Gravekeeper's Cannonholder
  352, // Gravekeeper's Chief
  353, // Gravekeeper's Commandant
  354, // Gravekeeper's Curse
  355, // Gravekeeper's Guard
  356, // Gravekeeper's Inscription
  357, // Gravekeeper's Recruiter
  358, // Gravekeeper's Servant
  359, // Gravekeeper's Spear Soldier
  360, // Gravekeeper's Spy
  361, // Gravekeeper's Stele
  362, // Gravekeeper's Trap
  363, // Gravekeeper's Vassal
  364, // Gravekeeper's Watcher
  365, // Gravity Bind
  366, // Great Maju Garzett
  367, // Green Baboon, Defender of the Forest
  368, // Green Gadget
  369, // Gren Maju Da Eiza
  370, // Ground Collapse
  371, // Guardian Angel Joan
  372, // Guardian Eatos
  373, // Guardian Treasure
  374, // Gyaku-Gire Panda
  375, // H - Heated Heart
  376, // Half Counter
  377, // Hamon, Lord of Striking Thunder
  378, // Harpie Lady 1
  379, // Harpie Lady 2
  380, // Harpie Lady 3
  381, // Harpies' Hunting Ground
  382, // Hayabusa Knight
  383, // Hecatrice
  384, // Helios - The Primordial Sun
  385, // Helios Duo Megistus
  386, // Helios Trice Megistus
  387, // Herald of Creation
  388, // Herald of Perfection
  389, // Hero Flash!!
  390, // Hero Kid
  391, // Holactie the Creator of Light
  392, // Honest
  393, // Horus the Black Flame Dragon LV4
  394, // Horus the Black Flame Dragon LV6
  395, // Horus the Black Flame Dragon LV8
  396, // Humid Winds
  397, // Hyper Hammerhead
  398, // Imperial Order
  399, // Infected Mail
  400, // Inferno Fire Blast
  401, // Insect Imitation
  402, // Instant Fusion
  403, // Instant Neo Space
  404, // Invader of the Throne
  405, // Iofiel
  406, // Jain, Lightsworn Paladin
  407, // Jar of Greed
  408, // Jar Robber
  409, // Jowgen the Spiritualist
  410, // Jowls of Dark Demise
  411, // Judgment Dragon
  412, // Just Deserts
  413, // KA-2 Des Scissors
  414, // Kaibaman
  415, // Kaiser Colosseum
  416, // Kaiser Glider
  417, // King Dragun
  418, // King of the Swamp
  419, // King Tiger Wanghu
  420, // Kishido Spirit
  421, // Knight of Pentacles
  422, // Knight's Title
  423, // Last Turn
  424, // Legendary Flame Lord
  425, // Lekunga
  426, // Lemuria, the Forgotten City
  427, // Lesser Fiend
  428, // Level Limit - Area A
  429, // Level Limit Area B
  430, // Levia Dragon Daedalus
  431, // Light and Darkness Dragon
  432, // Light Barrier
  433, // Light End Dragon
  434, // Light Force
  435, // Light of Destruction
  436, // Light Spiral
  437, // Limiter Removal
  438, // Lumina, Lightsworn Summoner
  439, // Luster Dragon
  440, // Lyla, Lightsworn Sorceress
  441, // Macro Cosmos
  442, // Mad Sword Beast
  443, // Mage Power
  444, // Magic Cylinder
  445, // Magic Jammer
  446, // Magical Arm Shield
  447, // Magical Dimension
  448, // Magical Hats
  449, // Magical Marionette
  450, // Magical Merchant
  451, // Magical Plant Mandragola
  452, // Magical Scientist
  453, // Magical Stone Excavation
  454, // Magician's Circle
  455, // Magician's Valkyria
  456, // Majestic Mech - Goryu
  457, // Maju Garzett
  458, // Man-Thro-Thro
  459, // Manju of the Ten Thousand Hands
  460, // Marauding Captain
  461, // Marshmallon
  462, // Maryokutai
  463, // Mask of Dispel
  464, // Mask of Restrict
  465, // Mask of the Accursed
  466, // Master Hyperion
  467, // Mataza the Zapper
  468, // Mausoleum of the Emperor
  469, // Mazera DeVille
  470, // Mefist The Infernal General
  471, // Mermaid Knight
  472, // Metamorphosis
  473, // Meteor of Destruction
  474, // Meteorain
  475, // Mighty Angel Virch
  476, // Miracle Contact
  477, // Miracle Fusion
  478, // Mirage Dragon
  479, // Mirage of Nightmare
  480, // Mirror Force
  481, // Mirror Wall
  482, // Mobius the Frost Monarch
  483, // Moister Creature
  484, // Molten Zombie
  485, // Monster Gate
  486, // Monster Recovery
  487, // Montage Dragon
  488, // Moon Token
  489, // Morale Boost
  490, // Moray of Greed
  491, // Mucus Yolk
  492, // Mystical Shine Ball
  493, // Mystical Space Typhoon
  494, // Mystik Wok
  495, // Necroface
  496, // Necrovalley
  497, // Needle Burrower
  498, // Needle Wall
  499, // Negate Attack
  500, // Negative Energy
  501, // Neo Space
  502, // Neo Space Connector
  503, // Neo-Spacian Air Hummingbird
  504, // Neo-Spacian Aqua Dolphin
  505, // Neo-Spacian Dark Panther
  506, // Neo-Spacian Flare Scarab
  507, // Neo-Spacian Glow Moss
  508, // Neo-Spacian Grand Mole
  509, // Neos Wiseman
  510, // NEX
  511, // NEXT
  512, // Nightmare Horse
  513, // Nightmare Wheel
  514, // Numinous Healer
  515, // O - Oversoul
  516, // Obliterate!!! Blaze
  517, // Obnoxious Celtic Guardian
  518, // Ocean Dragon Lord - Neo-Daedalus
  519, // Ojama King
  520, // Ojama Trio
  521, // Over Destiny
  522, // Overflowing Treasure
  523, // Overload Fusion
  524, // Painful Choice
  525, // Paladin Of White Dragon
  526, // Pandemonium
  527, // Pentacle of Ace
  528, // Peten The Dark Clown
  529, // Photon Generator Unit
  530, // Piranha Army
  531, // Poison of the Old Man
  532, // Polymerization
  533, // Possessed Dark Soul
  534, // Power Bond
  535, // Precious Cards From Beyond
  536, // Premature Burial
  537, // Prophecy
  538, // Protector of the Sanctuary
  539, // Proto-Cyber Dragon
  540, // Pyramid of Light
  541, // Queen's Pawn
  542, // R - Righteous Justice
  543, // Raigeki Break
  544, // Rain of Mercy
  545, // Rare Metal Dragon
  546, // Raregold Armor
  547, // Raviel, Lord of Phantasms
  548, // Reaper on the Nightmare
  549, // Reaper Scythe - Dreadscythe
  550, // Reasoning
  551, // Reckless Greed
  552, // Red Gadget
  553, // Red-Eyes Darkness Metal Dragon
  554, // Relay Soul
  555, // Reload
  556, // Rescue Cat
  557, // Reversal of Fate
  558, // Reverse of Reverse
  559, // Ring of Destruction
  560, // Riryoku
  561, // Rite of Spirit
  562, // Rivalry of Warlords
  563, // Robbin' Goblin
  564, // Robbin' Zombie
  565, // Rope of Life
  566, // Royal Decree
  567, // Royal Knight
  568, // Royal Magical Library
  569, // Royal Tribute
  570, // Ryko, Lightsworn Hunter
  571, // Ryu-Kishin Clown
  572, // Sage's Stone
  573, // Salvage
  574, // Sasuke Samurai
  575, // Sasuke Samurai #2
  576, // Sasuke Samurai #3
  577, // Scapegoat
  578, // Seal of Orichalcos
  579, // Second Coin Toss
  580, // Secret Barrel
  581, // Self-Destruct Button
  582, // Seraphim Blaster
  583, // Servant of Catabolism
  584, // Seven Tools of the Bandit
  585, // Share the Pain
  586, // Shatiel
  587, // Shield And Sword
  588, // Silent Magician LV4
  589, // Silent Magician LV8
  590, // Silent Swordsman LV3
  591, // Silent Swordsman LV5
  592, // Silent Swordsman LV7
  593, // Sixth Sense
  594, // Skill Drain
  595, // Skilled Dark Magician
  596, // Skilled White Magician
  597, // Skull Invitation
  598, // Skyscraper
  599, // Skyscraper 2 - Hero City
  600, // Snake Rain
  601, // Solar Flare Dragon
  602, // Solar Ray
  603, // Solar Recharge
  604, // Solemn Judgment
  605, // Solemn Wishes
  606, // Sorcerer of Dark Magic
  607, // Soul Exchange
  608, // Soul Levy
  609, // Soul Taker
  610, // Soul-Absorbing Bone Tower
  611, // Spark Blaster
  612, // Spear Dragon
  613, // Spell Absorption
  614, // Spell Canceller
  615, // Spell Chronicle
  616, // Spell Economics
  617, // Spell Gear
  618, // Sphinx Teleia
  619, // Spirit Caller
  620, // Spirit of the Breeze
  621, // Spirit of the Pot of Greed
  622, // Spirit Reaper
  623, // Spirit Ryu
  624, // St Joan
  625, // Statue of the Wicked
  626, // Staunch Defender
  627, // Stealth Bird
  628, // Stray Lambs
  629, // Stronghold the Moving Fortress
  630, // Substitoad
  631, // Suit of Sword X
  632, // Summoner of Illusions
  633, // Swift Gaia The Fierce Knight
  634, // Terrorking Salmon
  635, // Tethys, Goddess of Light
  636, // The A. Forces
  637, // The Agent Of Creation - Venus
  638, // The Agent of Destruction - Venus
  639, // The Agent of Entropy - Uranus
  640, // The Agent of Force - Mars
  641, // The Agent of Judgment - Saturn
  642, // The Agent of Miracles - Jupiter
  643, // The Agent of Mystery - Earth
  644, // The Agent of Wisdom - Mercury
  645, // The Big Saturn
  646, // The Creator
  647, // The Creator Incarnate
  648, // The Dark Door
  649, // The Despair Uranus
  650, // The Flute of Summoning Dragon
  651, // The Forceful Sentry
  652, // The Grand Jupiter
  653, // The Law of the Normal
  654, // The Sacred Waters in the Sky
  655, // The Sanctuary in the Sky
  656, // The Shallow Grave
  657, // The Splendid Venus
  658, // The Thing in the Crater
  659, // The Tricky
  660, // The Tripper Mercury
  661, // The Tyrant Neptune
  662, // The Wicked Avatar
  663, // The Wicked Dreadroot
  664, // The Wicked Eraser
  665, // Theban Nightmare
  666, // Theinen the Great Sphinx
  667, // Thestalos the Firestorm Monarch
  668, // Thousand Energy
  669, // Thousand Knives
  670, // Thumbs Down
  671, // Thunder Crash
  672, // Time Seal
  673, // Tiny Angel
  674, // Toll
  675, // Toon World
  676, // Tornado Bird
  677, // Tornado Wall
  678, // Torpedo Fish
  679, // Tour of Doom
  680, // Trade-In
  681, // Trap Dustshoot
  682, // Treeborn Frog
  683, // Triangle Ecstasy Spark
  684, // Triangle Power
  685, // Tribute Doll
  686, // Trojan Gladiator Beast
  687, // Troop Dragon
  688, // Twilight Twin Dragons
  689, // Twin Swords of Flashing Light - Tryce
  690, // Twister
  691, // Tyrant Dragon
  692, // Ultimate Ancient Gear Golem
  693, // Ultimate Obedient Fiend
  694, // Ultimate Offering
  695, // Ultimate Tyranno
  696, // United We Stand
  697, // Unstable Evolution
  698, // Upstart Goblin
  699, // Uria, Lord of Searing Flames
  700, // Valhalla, Hall of the Fallen
  701, // Vampire Baby
  702, // Vanquishing Light
  703, // Vengeful Bog Spirit
  704, // Vennominaga the Deity of Poisonous Snakes
  705, // Vennominon the King of Poisonous Snakes
  706, // Venom Boa
  707, // Venom Burn
  708, // Venom Cobra
  709, // Venom Serpent
  710, // Venom Shot
  711, // Venom Snake
  712, // Venom Swamp
  713, // Victoria
  714, // Viper's Rebirth
  715, // Wall of Revealing Light
  716, // Warm Worm
  717, // Warrior of Atlantis
  718, // Warrior of Zera
  719, // Watapon
  720, // Water Hazard
  721, // Wave Motion Cannon
  722, // Weapon Change
  723, // Weather Report
  724, // White Dragon Ritual
  725, // White Magician Pikeru
  726, // White-Horned Dragon
  727, // Wild Nature's Release
  728, // World Suppression
  729, // Wroughtweiler
  730, // Wulf, Lightsworn Beast
  731, // X-Saber Airbellum
  732, // Yata-Garasu
  733, // Yellow Gadget
  734, // Yowie
  735, // Yubel
  736, // Yubel - Terror Incarnate
  737, // Yubel - The Ultimate Nightmare
  738, // Zaborg the Thunder Monarch
  739, // Zeradias, Herald of Heaven
  740, // Zeriel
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
    return (u8 *)sElementalHeroNecroshadeSortName;
  if (cardId == 0x0412)
    return (u8 *)sMiracleFusionSortName;
  if (cardId == 0x0413)
    return (u8 *)sTheAgentOfForceMarsSortName;
  if (cardId == 0x0414)
    return (u8 *)sChaosEmperorDragonEnvoyOfTheEndSortName;
  if (cardId == 0x0415)
    return (u8 *)sBlackLusterSoldierEnvoyOfTheBeginningSortName;
  if (cardId == 0x0416)
    return (u8 *)sElementalHeroNeosSortName;
  if (cardId == 0x0417)
    return (u8 *)sElementalHeroWoodsmanSortName;
  if (cardId == 0x0418)
    return (u8 *)sElementalHeroOceanSortName;
  if (cardId == 0x0419)
    return (u8 *)sElementalHeroHeatSortName;
  if (cardId == 0x041A)
    return (u8 *)sElementalHeroLadyHeatSortName;
  if (cardId == 0x041B)
    return (u8 *)sElementalHeroNeosAliusSortName;
  if (cardId == 0x041C)
    return (u8 *)sElementalHeroGreatTornadoSortName;
  if (cardId == 0x041D)
    return (u8 *)sElementalHeroTerraFirmaSortName;
  if (cardId == 0x041E)
    return (u8 *)sElementalHeroKnospeSortName;
  if (cardId == 0x041F)
    return (u8 *)sElementalHeroPoisonRoseSortName;
  if (cardId == 0x0420)
    return (u8 *)sElementalHeroAbsoluteZeroSortName;
  if (cardId == 0x0421)
    return (u8 *)sElementalHeroWildWingmanSortName;
  if (cardId == 0x0422)
    return (u8 *)sElementalHeroVolticSortName;
  if (cardId == 0x0423)
    return (u8 *)sElementalHeroFlashSortName;
  if (cardId == 0x0424)
    return (u8 *)sFusionRecoverySortName;
  if (cardId == 0x0425)
    return (u8 *)sSkyscraperSortName;
  if (cardId == 0x0426)
    return (u8 *)sHHeatedHeartSortName;
  if (cardId == 0x0427)
    return (u8 *)sEEmergencyCallSortName;
  if (cardId == 0x0428)
    return (u8 *)sRRighteousJusticeSortName;
  if (cardId == 0x0429)
    return (u8 *)sOOversoulSortName;
  if (cardId == 0x042A)
    return (u8 *)sFutureFusionSortName;
  if (cardId == 0x042B)
    return (u8 *)sElementalHeroCaptainGoldSortName;
  if (cardId == 0x042C)
    return (u8 *)sElementalHeroIceEdgeSortName;
  if (cardId == 0x042D)
    return (u8 *)sElementalHeroStratosSortName;
  if (cardId == 0x042E)
    return (u8 *)sChimeratechOverdragonSortName;
  if (cardId == 0x042F)
    return (u8 *)sCyberneticFusionSupportSortName;
  if (cardId == 0x0430)
    return (u8 *)sOverloadFusionSortName;
  if (cardId == 0x0431)
    return (u8 *)sPowerBondSortName;
  if (cardId == 0x0432)
    return (u8 *)sFusionSageSortName;
  if (cardId == 0x0433)
    return (u8 *)sTheTyrantNeptuneSortName;
  if (cardId == 0x0434)
    return (u8 *)sTheSplendidVenusSortName;
  if (cardId == 0x0435)
    return (u8 *)sTheBigSaturnSortName;
  if (cardId == 0x0436)
    return (u8 *)sTheTripperMercurySortName;
  if (cardId == 0x0437)
    return (u8 *)sTheGrandJupiterSortName;
  if (cardId == 0x0438)
    return (u8 *)sTheDespairUranusSortName;
  if (cardId == 0x0439)
    return (u8 *)sMightyAngelVirchSortName;
  if (cardId == 0x043A)
    return (u8 *)sTinyAngelSortName;
  if (cardId == 0x043B)
    return (u8 *)sZerielSortName;
  if (cardId == 0x043C)
    return (u8 *)sShatielSortName;
  if (cardId == 0x043D)
    return (u8 *)sSeraphimBlasterSortName;
  if (cardId == 0x043E)
    return (u8 *)sIofielSortName;
  if (cardId == 0x043F)
    return (u8 *)sArchlordKristyaSortName;
  if (cardId == 0x0440)
    return (u8 *)sTethysGoddessOfLightSortName;
  if (cardId == 0x0441)
    return (u8 *)sAthenaSortName;
  if (cardId == 0x0442)
    return (u8 *)sValhallaHallOfTheFallenSortName;
  if (cardId == 0x0443)
    return (u8 *)sAngelsTearSortName;
  if (cardId == 0x0444)
    return (u8 *)sDivineSanctuarySortName;
  if (cardId == 0x0445)
    return (u8 *)sCourtOfJusticeSortName;
  if (cardId == 0x0446)
    return (u8 *)sHecatriceSortName;
  if (cardId == 0x0447)
    return (u8 *)sPrematureBurialSortName;
  if (cardId == 0x0448)
    return (u8 *)sYubelSortName;
  if (cardId == 0x0449)
    return (u8 *)sYubelTerrorIncarnateSortName;
  if (cardId == 0x044A)
    return (u8 *)sYubelTheUltimateNightmareSortName;
  if (cardId == 0x044B)
    return (u8 *)sTheTrickySortName;
  if (cardId == 0x044C)
    return (u8 *)sTheWickedDreadrootSortName;
  if (cardId == 0x044D)
    return (u8 *)sTheWickedEraserSortName;
  if (cardId == 0x044E)
    return (u8 *)sTheWickedAvatarSortName;
  if (cardId == 0x044F)
    return (u8 *)sTributeDollSortName;
  if (cardId == 0x0450)
    return (u8 *)sTradeInSortName;
  if (cardId == 0x0451)
    return (u8 *)sCyberBarrierDragonSortName;
  if (cardId == 0x0452)
    return (u8 *)sCyberLaserDragonSortName;
  if (cardId == 0x0453)
    return (u8 *)sDarkEndDragonSortName;
  if (cardId == 0x0454)
    return (u8 *)sLightEndDragonSortName;
  if (cardId == 0x0455)
    return (u8 *)sDarkArmedDragonSortName;
  if (cardId == 0x0456)
    return (u8 *)sAHeroEmergesSortName;
  if (cardId == 0x0457)
    return (u8 *)sAWingbeatOfGiantDragonSortName;
  if (cardId == 0x0458)
    return (u8 *)sAllureOfDarknessSortName;
  if (cardId == 0x0459)
    return (u8 *)sAndroSphinxSortName;
  if (cardId == 0x045A)
    return (u8 *)sAntiSpellFragranceSortName;
  if (cardId == 0x045B)
    return (u8 *)sAppropriateSortName;
  if (cardId == 0x045C)
    return (u8 *)sAttackGuidanceArmorSortName;
  if (cardId == 0x045D)
    return (u8 *)sAttackReflectorUnitSortName;
  if (cardId == 0x045E)
    return (u8 *)sBackupSquadSortName;
  if (cardId == 0x045F)
    return (u8 *)sArmageddonKnightSortName;
  if (cardId == 0x0460)
    return (u8 *)sArmedDragonLv3SortName;
  if (cardId == 0x0461)
    return (u8 *)sArmedDragonLv5SortName;
  if (cardId == 0x0462)
    return (u8 *)sArmedDragonLv7SortName;
  if (cardId == 0x0463)
    return (u8 *)sArmedDragonLv10SortName;
  if (cardId == 0x0464)
    return (u8 *)sAttackAndReceiveSortName;
  if (cardId == 0x0465)
    return (u8 *)sBackfireSortName;
  if (cardId == 0x0466)
    return (u8 *)sHamonLordOfStrikingThunderSortName;
  if (cardId == 0x0467)
    return (u8 *)sUriaLordOfSearingFlamesSortName;
  if (cardId == 0x0468)
    return (u8 *)sRavielLordOfPhantasmsSortName;
  if (cardId == 0x0469)
    return (u8 *)sBerserkerSoulSortName;
  if (cardId == 0x046A)
    return (u8 *)sBirdfaceSortName;
  if (cardId == 0x046B)
    return (u8 *)sBubbleBlasterSortName;
  if (cardId == 0x046C)
    return (u8 *)sBurdenOfTheMightySortName;
  if (cardId == 0x046D)
    return (u8 *)sCallOfTheMummySortName;
  if (cardId == 0x046E)
    return (u8 *)sCannonballSpearShellfishSortName;
  if (cardId == 0x046F)
    return (u8 *)sCelestialSwordEatosSortName;
  if (cardId == 0x0470)
    return (u8 *)sChimeratechFortressDragonSortName;
  if (cardId == 0x0471)
    return (u8 *)sClockTowerPrisonSortName;
  if (cardId == 0x0472)
    return (u8 *)sColdWaveSortName;
  if (cardId == 0x0473)
    return (u8 *)sContinuousDestructionPunchSortName;
  if (cardId == 0x0474)
    return (u8 *)sCyberKirinSortName;
  if (cardId == 0x0475)
    return (u8 *)sCyberPhoenixSortName;
  if (cardId == 0x0476)
    return (u8 *)sCyberValleySortName;
  if (cardId == 0x0477)
    return (u8 *)sCyberneticZoneSortName;
  if (cardId == 0x0478)
    return (u8 *)sDTacticsSortName;
  if (cardId == 0x0479)
    return (u8 *)sDTimeSortName;
  if (cardId == 0x047A)
    return (u8 *)sDamagePolarizerSortName;
  if (cardId == 0x047B)
    return (u8 *)sDBurstSortName;
  if (cardId == 0x047C)
    return (u8 *)sDForceSortName;
  if (cardId == 0x047D)
    return (u8 *)sDarkBladeTheDragonKnightSortName;
  if (cardId == 0x047E)
    return (u8 *)sDarkGrepherSortName;
  if (cardId == 0x047F)
    return (u8 *)sDarklordNurseReficuleSortName;
  if (cardId == 0x0480)
    return (u8 *)sDarknessNeosphereSortName;
  if (cardId == 0x0481)
    return (u8 *)sDarkCityAtMidnightSortName;
  if (cardId == 0x0482)
    return (u8 *)sDecoyDragonSortName;
  if (cardId == 0x0483)
    return (u8 *)sDesCounterblowSortName;
  if (cardId == 0x0484)
    return (u8 *)sDespairFromTheDarkSortName;
  if (cardId == 0x0485)
    return (u8 *)sDestinyDrawSortName;
  if (cardId == 0x0486)
    return (u8 *)sDestinyEndDragoonSortName;
  if (cardId == 0x0487)
    return (u8 *)sDestinyHeroCaptainTenaciousSortName;
  if (cardId == 0x0488)
    return (u8 *)sDestinyHeroDasherSortName;
  if (cardId == 0x0489)
    return (u8 *)sDestinyHeroDefenderSortName;
  if (cardId == 0x048A)
    return (u8 *)sDestinyHeroDiamondDudeSortName;
  if (cardId == 0x048B)
    return (u8 *)sDestinyHeroDiskCommanderSortName;
  if (cardId == 0x048C)
    return (u8 *)sDestinyHeroDogmaSortName;
  if (cardId == 0x048D)
    return (u8 *)sDestinyHeroDoomLordSortName;
  if (cardId == 0x048E)
    return (u8 *)sDestinyHeroDoubleDudeSortName;
  if (cardId == 0x048F)
    return (u8 *)sDestinyHeroDrawhandSortName;
  if (cardId == 0x0490)
    return (u8 *)sDestinyHeroDreadServantSortName;
  if (cardId == 0x0491)
    return (u8 *)sDestinyHeroDreadmasterSortName;
  if (cardId == 0x0492)
    return (u8 *)sDestinyHeroDreamerSortName;
  if (cardId == 0x0493)
    return (u8 *)sDestinyHeroDynatagSortName;
  if (cardId == 0x0494)
    return (u8 *)sDestinyHeroFearMongerSortName;
  if (cardId == 0x0495)
    return (u8 *)sDestinyHeroMaliciousSortName;
  if (cardId == 0x0496)
    return (u8 *)sDestinyHeroPlasmaSortName;
  if (cardId == 0x0497)
    return (u8 *)sDifferentDimensionCapsuleSortName;
  if (cardId == 0x0498)
    return (u8 *)sDimensionFusionSortName;
  if (cardId == 0x0499)
    return (u8 *)sDivineSerpentGehSortName;
  if (cardId == 0x049A)
    return (u8 *)sDonZaloogSortName;
  if (cardId == 0x049B)
    return (u8 *)sDoubleSpellSortName;
  if (cardId == 0x049C)
    return (u8 *)sDragonSRageSortName;
  if (cardId == 0x049D)
    return (u8 *)sDoctorDSortName;
  if (cardId == 0x049E)
    return (u8 *)sDoppelgangerSortName;
  if (cardId == 0x049F)
    return (u8 *)sEmergencyProvisionsSortName;
  if (cardId == 0x04A0)
    return (u8 *)sExodiusTheUltimateForbiddenLordSortName;
  if (cardId == 0x04A1)
    return (u8 *)sFatalAbacusSortName;
  if (cardId == 0x04A2)
    return (u8 *)sFelgrandDragonSortName;
  if (cardId == 0x04A3)
    return (u8 *)sFiresOfDoomsdaySortName;
  if (cardId == 0x04A4)
    return (u8 *)sForcedRequisitionSortName;
  if (cardId == 0x04A5)
    return (u8 *)sDrainTimeSortName;
  if (cardId == 0x04A6)
    return (u8 *)sFieldsSanctuarySortName;
  if (cardId == 0x04A7)
    return (u8 *)sFusionGateSortName;
  if (cardId == 0x04A8)
    return (u8 *)sGiftCardSortName;
  if (cardId == 0x04A9)
    return (u8 *)sGoddessBowSortName;
  if (cardId == 0x04AA)
    return (u8 *)sGorzTheEmissaryOfDarknessSortName;
  if (cardId == 0x04AB)
    return (u8 *)sGranmargTheRockMonarchSortName;
  if (cardId == 0x04AC)
    return (u8 *)sGreenGadgetSortName;
  if (cardId == 0x04AD)
    return (u8 *)sGroundCollapseSortName;
  if (cardId == 0x04AE)
    return (u8 *)sHeroFlashSortName;
  if (cardId == 0x04AF)
    return (u8 *)sInsectImitationSortName;
  if (cardId == 0x04B0)
    return (u8 *)sInstantFusionSortName;
  if (cardId == 0x04B1)
    return (u8 *)sGuardianEatosSortName;
  if (cardId == 0x04B2)
    return (u8 *)sHeraldOfCreationSortName;
  if (cardId == 0x04B3)
    return (u8 *)sHolactieTheCreatorOfLightSortName;
  if (cardId == 0x04B4)
    return (u8 *)sHorusTheBlackFlameDragonLv8SortName;
  if (cardId == 0x04B5)
    return (u8 *)sHorusTheBlackFlameDragonLv4SortName;
  if (cardId == 0x04B6)
    return (u8 *)sHorusTheBlackFlameDragonLv6SortName;
  if (cardId == 0x04B7)
    return (u8 *)sJowgenTheSpiritualistSortName;
  if (cardId == 0x04B8)
    return (u8 *)sJudgmentDragonSortName;
  if (cardId == 0x04B9)
    return (u8 *)sKingDragunSortName;
  if (cardId == 0x04BA)
    return (u8 *)sKingOfTheSwampSortName;
  if (cardId == 0x04BB)
    return (u8 *)sLastTurnSortName;
  if (cardId == 0x04BC)
    return (u8 *)sLegendaryFlameLordSortName;
  if (cardId == 0x04BD)
    return (u8 *)sKingTigerWanghuSortName;
  if (cardId == 0x04BE)
    return (u8 *)sLekungaSortName;
  if (cardId == 0x04BF)
    return (u8 *)sLightAndDarknessDragonSortName;
  if (cardId == 0x04C0)
    return (u8 *)sMagicalDimensionSortName;
  if (cardId == 0x04C1)
    return (u8 *)sMagicalHatsSortName;
  if (cardId == 0x04C2)
    return (u8 *)sMagicalPlantMandragolaSortName;
  if (cardId == 0x04C3)
    return (u8 *)sMagicalScientistSortName;
  if (cardId == 0x04C4)
    return (u8 *)sMagicalStoneExcavationSortName;
  if (cardId == 0x04C5)
    return (u8 *)sMajesticMechGoryuSortName;
  if (cardId == 0x04C6)
    return (u8 *)sManjuOfTheTenThousandHandsSortName;
  if (cardId == 0x04C7)
    return (u8 *)sMarshmallonSortName;
  if (cardId == 0x04C8)
    return (u8 *)sMaskOfDispelSortName;
  if (cardId == 0x04C9)
    return (u8 *)sMaskOfTheAccursedSortName;
  if (cardId == 0x04CA)
    return (u8 *)sMausoleumOfTheEmperorSortName;
  if (cardId == 0x04CB)
    return (u8 *)sMazeraDevilleSortName;
  if (cardId == 0x04CC)
    return (u8 *)sMetamorphosisSortName;
  if (cardId == 0x04CD)
    return (u8 *)sMeteorainSortName;
  if (cardId == 0x04CE)
    return (u8 *)sMirageOfNightmareSortName;
  if (cardId == 0x04CF)
    return (u8 *)sMoltenZombieSortName;
  if (cardId == 0x04D0)
    return (u8 *)sMonsterGateSortName;
  if (cardId == 0x04D1)
    return (u8 *)sMonsterRecoverySortName;
  if (cardId == 0x04D2)
    return (u8 *)sMoraleBoostSortName;
  if (cardId == 0x04D3)
    return (u8 *)sMucusYolkSortName;
  if (cardId == 0x04D4)
    return (u8 *)sMystikWokSortName;
  if (cardId == 0x04D5)
    return (u8 *)sNecrovalleySortName;
  if (cardId == 0x04D6)
    return (u8 *)sNeedleWallSortName;
  if (cardId == 0x04D7)
    return (u8 *)sNeosWisemanSortName;
  if (cardId == 0x04D8)
    return (u8 *)sNuminousHealerSortName;
  if (cardId == 0x04D9)
    return (u8 *)sOjamaKingSortName;
  if (cardId == 0x04DA)
    return (u8 *)sOverDestinySortName;
  if (cardId == 0x04DB)
    return (u8 *)sPainfulChoiceSortName;
  if (cardId == 0x04DC)
    return (u8 *)sPandemoniumSortName;
  if (cardId == 0x04DD)
    return (u8 *)sPhotonGeneratorUnitSortName;
  if (cardId == 0x04DE)
    return (u8 *)sPoisonOfTheOldManSortName;
  if (cardId == 0x04DF)
    return (u8 *)sProtectorOfTheSanctuarySortName;
  if (cardId == 0x04E0)
    return (u8 *)sRaigekiBreakSortName;
  if (cardId == 0x04E1)
    return (u8 *)sProphecySortName;
  if (cardId == 0x04E2)
    return (u8 *)sReaperScytheDreadscytheSortName;
  if (cardId == 0x04E3)
    return (u8 *)sRedEyesDarknessMetalDragonSortName;
  if (cardId == 0x04E4)
    return (u8 *)sRedGadgetSortName;
  if (cardId == 0x04E5)
    return (u8 *)sRelaySoulSortName;
  if (cardId == 0x04E6)
    return (u8 *)sReverseOfReverseSortName;
  if (cardId == 0x04E7)
    return (u8 *)sRopeOfLifeSortName;
  if (cardId == 0x04E8)
    return (u8 *)sRoyalMagicalLibrarySortName;
  if (cardId == 0x04E9)
    return (u8 *)sScapegoatSortName;
  if (cardId == 0x04EA)
    return (u8 *)sSecondCoinTossSortName;
  if (cardId == 0x04EB)
    return (u8 *)sShareThePainSortName;
  if (cardId == 0x04EC)
    return (u8 *)sSixthSenseSortName;
  if (cardId == 0x04ED)
    return (u8 *)sSkilledDarkMagicianSortName;
  if (cardId == 0x04EE)
    return (u8 *)sSkilledWhiteMagicianSortName;
  if (cardId == 0x04EF)
    return (u8 *)sSolemnJudgmentSortName;
  if (cardId == 0x04F0)
    return (u8 *)sSparkBlasterSortName;
  if (cardId == 0x04F1)
    return (u8 *)sSkyscraper2HeroCitySortName;
  if (cardId == 0x04F2)
    return (u8 *)sSpellAbsorptionSortName;
  if (cardId == 0x04F3)
    return (u8 *)sSphinxTeleiaSortName;
  if (cardId == 0x04F4)
    return (u8 *)sStatueOfTheWickedSortName;
  if (cardId == 0x04F5)
    return (u8 *)sStaunchDefenderSortName;
  if (cardId == 0x04F6)
    return (u8 *)sStrayLambsSortName;
  if (cardId == 0x04F7)
    return (u8 *)sStrongholdTheMovingFortressSortName;
  if (cardId == 0x04F8)
    return (u8 *)sSummonerOfIllusionsSortName;
  if (cardId == 0x04F9)
    return (u8 *)sTheAForcesSortName;
  if (cardId == 0x04FA)
    return (u8 *)sTheAgentOfJudgmentSaturnSortName;
  if (cardId == 0x04FB)
    return (u8 *)sTheAgentOfWisdomMercurySortName;
  if (cardId == 0x04FC)
    return (u8 *)sTheCreatorSortName;
  if (cardId == 0x04FD)
    return (u8 *)sTheCreatorIncarnateSortName;
  if (cardId == 0x04FE)
    return (u8 *)sTheLawOfTheNormalSortName;
  if (cardId == 0x04FF)
    return (u8 *)sTheShallowGraveSortName;
  if (cardId == 0x0500)
    return (u8 *)sTheinenTheGreatSphinxSortName;
  if (cardId == 0x0501)
    return (u8 *)sThestalosTheFirestormMonarchSortName;
  if (cardId == 0x0502)
    return (u8 *)sTornadoWallSortName;
  if (cardId == 0x0503)
    return (u8 *)sToonWorldSortName;
  if (cardId == 0x0504)
    return (u8 *)sTornadoBirdSortName;
  if (cardId == 0x0505)
    return (u8 *)sTrapDustshootSortName;
  if (cardId == 0x0506)
    return (u8 *)sUltimateObedientFiendSortName;
  if (cardId == 0x0507)
    return (u8 *)sWataponSortName;
  if (cardId == 0x0508)
    return (u8 *)sWhiteDragonRitualSortName;
  if (cardId == 0x0509)
    return (u8 *)sWildNaturesReleaseSortName;
  if (cardId == 0x050A)
    return (u8 *)sWoughtweilerSortName;
  if (cardId == 0x050B)
    return (u8 *)sYellowGadgetSortName;
  if (cardId == 0x050C)
    return (u8 *)sAlluringMirrorSplitSortName;
  if (cardId == 0x050D)
    return (u8 *)sChainMaterialSortName;
  if (cardId == 0x050E)
    return (u8 *)sCupOfAceSortName;
  if (cardId == 0x050F)
    return (u8 *)sDarkContactSortName;
  if (cardId == 0x0510)
    return (u8 *)sDarkFusionSortName;
  if (cardId == 0x0511)
    return (u8 *)sDarkMagicAttackSortName;
  if (cardId == 0x0512)
    return (u8 *)sDriedWindsSortName;
  if (cardId == 0x0513)
    return (u8 *)sEvilDragonAnantaSortName;
  if (cardId == 0x0514)
    return (u8 *)sEvilHeroDarkGaiaSortName;
  if (cardId == 0x0515)
    return (u8 *)sEvilHeroInfernalGainerSortName;
  if (cardId == 0x0516)
    return (u8 *)sEvilHeroInfernalProdigySortName;
  if (cardId == 0x0517)
    return (u8 *)sEvilHeroInfernalSniperSortName;
  if (cardId == 0x0518)
    return (u8 *)sEvilHeroInfernoWingSortName;
  if (cardId == 0x0519)
    return (u8 *)sEvilHeroLightningGolemSortName;
  if (cardId == 0x051A)
    return (u8 *)sEvilHeroMaliciousEdgeSortName;
  if (cardId == 0x051B)
    return (u8 *)sEvilHeroMaliciousFiendSortName;
  if (cardId == 0x051C)
    return (u8 *)sEvilHeroWildCycloneSortName;
  if (cardId == 0x051D)
    return (u8 *)sHarpiesHuntingGroundSortName;
  if (cardId == 0x051E)
    return (u8 *)sHeraldOfPerfectionSortName;
  if (cardId == 0x051F)
    return (u8 *)sHeroKidSortName;
  if (cardId == 0x0520)
    return (u8 *)sHumidWindsSortName;
  if (cardId == 0x0521)
    return (u8 *)sSnakeRainSortName;
  if (cardId == 0x0522)
    return (u8 *)sTriangleEcstasySparkSortName;
  if (cardId == 0x0523)
    return (u8 *)sVennominagaTheDeityOfPoisonousSnakesSortName;
  if (cardId == 0x0524)
    return (u8 *)sVennominonTheKingOfPoisonousSnakesSortName;
  if (cardId == 0x0525)
    return (u8 *)sVenomBoaSortName;
  if (cardId == 0x0526)
    return (u8 *)sVenomBurnSortName;
  if (cardId == 0x0527)
    return (u8 *)sVenomCobraSortName;
  if (cardId == 0x0528)
    return (u8 *)sVenomSerpentSortName;
  if (cardId == 0x0529)
    return (u8 *)sVenomShotSortName;
  if (cardId == 0x052A)
    return (u8 *)sVenomSnakeSortName;
  if (cardId == 0x052B)
    return (u8 *)sVenomSwampSortName;
  if (cardId == 0x052C)
    return (u8 *)sVipersRebirthSortName;
  if (cardId == 0x052D)
    return (u8 *)sYowieSortName;
  if (cardId == 0x052E)
    return (u8 *)sAceOfSwordSortName;
  if (cardId == 0x052F)
    return (u8 *)sAceOfWandSortName;
  if (cardId == 0x0530)
    return (u8 *)sArcanaCallSortName;
  if (cardId == 0x0531)
    return (u8 *)sArcanaForce0TheFoolSortName;
  if (cardId == 0x0532)
    return (u8 *)sArcanaForceExTheDarkRulerSortName;
  if (cardId == 0x0533)
    return (u8 *)sArcanaForceExTheLightRulerSortName;
  if (cardId == 0x0534)
    return (u8 *)sArcanaForceITheMagicianSortName;
  if (cardId == 0x0535)
    return (u8 *)sArcanaForceIiiTheEmpressSortName;
  if (cardId == 0x0536)
    return (u8 *)sArcanaForceIvTheEmperorSortName;
  if (cardId == 0x0537)
    return (u8 *)sArcanaForceViTheLoversSortName;
  if (cardId == 0x0538)
    return (u8 *)sArcanaForceViiTheChariotSortName;
  if (cardId == 0x0539)
    return (u8 *)sArcanaForceXivTemperanceSortName;
  if (cardId == 0x053A)
    return (u8 *)sArcanaForceXviiiTheMoonSortName;
  if (cardId == 0x053B)
    return (u8 *)sArcanaForceXxiTheWorldSortName;
  if (cardId == 0x053C)
    return (u8 *)sChrysalisChickySortName;
  if (cardId == 0x053D)
    return (u8 *)sChrysalisDolphinSortName;
  if (cardId == 0x053E)
    return (u8 *)sChrysalisMoleSortName;
  if (cardId == 0x053F)
    return (u8 *)sChrysalisPantailSortName;
  if (cardId == 0x0540)
    return (u8 *)sChrysalisPinnySortName;
  if (cardId == 0x0541)
    return (u8 *)sCocoonPartySortName;
  if (cardId == 0x0542)
    return (u8 *)sCocoonRebirthSortName;
  if (cardId == 0x0543)
    return (u8 *)sColosseumCageOfTheGladiatorBeastsSortName;
  if (cardId == 0x0544)
    return (u8 *)sContactSortName;
  if (cardId == 0x0545)
    return (u8 *)sConvertContactSortName;
  if (cardId == 0x0546)
    return (u8 *)sCrossKeeperSortName;
  if (cardId == 0x0547)
    return (u8 *)sElementalHeroAirNeosSortName;
  if (cardId == 0x0548)
    return (u8 *)sElementalHeroAquaNeosSortName;
  if (cardId == 0x0549)
    return (u8 *)sElementalHeroChaosNeosSortName;
  if (cardId == 0x054A)
    return (u8 *)sElementalHeroDarkNeosSortName;
  if (cardId == 0x054B)
    return (u8 *)sElementalHeroFlareNeosSortName;
  if (cardId == 0x054C)
    return (u8 *)sElementalHeroGlowNeosSortName;
  if (cardId == 0x054D)
    return (u8 *)sElementalHeroGrandNeosSortName;
  if (cardId == 0x054E)
    return (u8 *)sElementalHeroMagmaNeosSortName;
  if (cardId == 0x054F)
    return (u8 *)sElementalHeroNebulaNeosSortName;
  if (cardId == 0x0550)
    return (u8 *)sElementalHeroStormNeosSortName;
  if (cardId == 0x0551)
    return (u8 *)sGarothLightswornWarriorSortName;
  if (cardId == 0x0552)
    return (u8 *)sGladiatorBeastAlexanderSortName;
  if (cardId == 0x0553)
    return (u8 *)sGladiatorBeastAndalSortName;
  if (cardId == 0x0554)
    return (u8 *)sGladiatorBeastBattleHalberdSortName;
  if (cardId == 0x0555)
    return (u8 *)sGladiatorBeastBestiariSortName;
  if (cardId == 0x0556)
    return (u8 *)sGladiatorBeastDariusSortName;
  if (cardId == 0x0557)
    return (u8 *)sGladiatorBeastDimacariSortName;
  if (cardId == 0x0558)
    return (u8 *)sGladiatorBeastEquesteSortName;
  if (cardId == 0x0559)
    return (u8 *)sGladiatorBeastEssedariiSortName;
  if (cardId == 0x055A)
    return (u8 *)sGladiatorBeastGaiodiazSortName;
  if (cardId == 0x055B)
    return (u8 *)sGladiatorBeastGyzarusSortName;
  if (cardId == 0x055C)
    return (u8 *)sGladiatorBeastHeraklinosSortName;
  if (cardId == 0x055D)
    return (u8 *)sGladiatorBeastHoplomusSortName;
  if (cardId == 0x055E)
    return (u8 *)sGladiatorBeastLaquariSortName;
  if (cardId == 0x055F)
    return (u8 *)sGladiatorBeastMurmilloSortName;
  if (cardId == 0x0560)
    return (u8 *)sGladiatorBeastNerokiusSortName;
  if (cardId == 0x0561)
    return (u8 *)sGladiatorBeastOctaviusSortName;
  if (cardId == 0x0562)
    return (u8 *)sGladiatorBeastRetiariSortName;
  if (cardId == 0x0563)
    return (u8 *)sGladiatorBeastSagittariiSortName;
  if (cardId == 0x0564)
    return (u8 *)sGladiatorBeastSamniteSortName;
  if (cardId == 0x0565)
    return (u8 *)sGladiatorBeastSecutorSortName;
  if (cardId == 0x0566)
    return (u8 *)sGladiatorBeastSpartacusSortName;
  if (cardId == 0x0567)
    return (u8 *)sGladiatorBeastWarChariotSortName;
  if (cardId == 0x0568)
    return (u8 *)sGladiatorBeastsBattleArchfiendShieldSortName;
  if (cardId == 0x0569)
    return (u8 *)sGladiatorBeastsBattleGladiusSortName;
  if (cardId == 0x056A)
    return (u8 *)sGladiatorBeastsBattleManicaSortName;
  if (cardId == 0x056B)
    return (u8 *)sGloriousIllusionSortName;
  if (cardId == 0x056C)
    return (u8 *)sInstantNeoSpaceSortName;
  if (cardId == 0x056D)
    return (u8 *)sJainLightswornPaladinSortName;
  if (cardId == 0x056E)
    return (u8 *)sKnightOfPentaclesSortName;
  if (cardId == 0x056F)
    return (u8 *)sLightBarrierSortName;
  if (cardId == 0x0570)
    return (u8 *)sLightForceSortName;
  if (cardId == 0x0571)
    return (u8 *)sLightOfDestructionSortName;
  if (cardId == 0x0572)
    return (u8 *)sLightSpiralSortName;
  if (cardId == 0x0573)
    return (u8 *)sLuminaLightswornSummonerSortName;
  if (cardId == 0x0574)
    return (u8 *)sLylaLightswornSorceressSortName;
  if (cardId == 0x0575)
    return (u8 *)sMiracleContactSortName;
  if (cardId == 0x0576)
    return (u8 *)sMoonTokenSortName;
  if (cardId == 0x0577)
    return (u8 *)sNeoSpaceSortName;
  if (cardId == 0x0578)
    return (u8 *)sNeoSpaceConnectorSortName;
  if (cardId == 0x0579)
    return (u8 *)sNeoSpacianAirHummingbirdSortName;
  if (cardId == 0x057A)
    return (u8 *)sNeoSpacianAquaDolphinSortName;
  if (cardId == 0x057B)
    return (u8 *)sNeoSpacianDarkPantherSortName;
  if (cardId == 0x057C)
    return (u8 *)sNeoSpacianFlareScarabSortName;
  if (cardId == 0x057D)
    return (u8 *)sNeoSpacianGlowMossSortName;
  if (cardId == 0x057E)
    return (u8 *)sNeoSpacianGrandMoleSortName;
  if (cardId == 0x057F)
    return (u8 *)sNexSortName;
  if (cardId == 0x0580)
    return (u8 *)sNextSortName;
  if (cardId == 0x0581)
    return (u8 *)sPentacleOfAceSortName;
  if (cardId == 0x0582)
    return (u8 *)sRescueCatSortName;
  if (cardId == 0x0583)
    return (u8 *)sReversalOfFateSortName;
  if (cardId == 0x0584)
    return (u8 *)sRykoLightswornHunterSortName;
  if (cardId == 0x0585)
    return (u8 *)sSolarRechargeSortName;
  if (cardId == 0x0586)
    return (u8 *)sSuitOfSwordXSortName;
  if (cardId == 0x0587)
    return (u8 *)sThumbsDownSortName;
  if (cardId == 0x0588)
    return (u8 *)sTourOfDoomSortName;
  if (cardId == 0x0589)
    return (u8 *)sTrojanGladiatorBeastSortName;
  if (cardId == 0x058A)
    return (u8 *)sTwlightTwinDragonsSortName;
  if (cardId == 0x058B)
    return (u8 *)sVanquishingLightSortName;
  if (cardId == 0x058C)
    return (u8 *)sWulfLightswornBeastSortName;
  if (cardId == 0x058D)
    return (u8 *)sAllOutAttacksSortName;
  if (cardId == 0x058E)
    return (u8 *)sAncientGearSortName;
  if (cardId == 0x058F)
    return (u8 *)sAncientGearBeastSortName;
  if (cardId == 0x0590)
    return (u8 *)sAncientGearCannonSortName;
  if (cardId == 0x0591)
    return (u8 *)sAncientGearCastleSortName;
  if (cardId == 0x0592)
    return (u8 *)sAncientGearDrillSortName;
  if (cardId == 0x0593)
    return (u8 *)sAncientGearEngineerSortName;
  if (cardId == 0x0594)
    return (u8 *)sAncientGearFactorySortName;
  if (cardId == 0x0595)
    return (u8 *)sAncientGearFistSortName;
  if (cardId == 0x0596)
    return (u8 *)sAncientGearGolemSortName;
  if (cardId == 0x0597)
    return (u8 *)sAncientGearKnightSortName;
  if (cardId == 0x0598)
    return (u8 *)sAncientGearSoldierSortName;
  if (cardId == 0x0599)
    return (u8 *)sAncientGearTankSortName;
  if (cardId == 0x059A)
    return (u8 *)sAncientGearWorkshopSortName;
  if (cardId == 0x059B)
    return (u8 *)sArcanaKnightJokerSortName;
  if (cardId == 0x059C)
    return (u8 *)sArcaneBarrierSortName;
  if (cardId == 0x059D)
    return (u8 *)sBarrierStatueOfTheStormwindsSortName;
  if (cardId == 0x059E)
    return (u8 *)sBattleManiaSortName;
  if (cardId == 0x059F)
    return (u8 *)sBigEvolutionPillSortName;
  if (cardId == 0x05A0)
    return (u8 *)sBeastMachineKingBarbarosUrSortName;
  if (cardId == 0x05A1)
    return (u8 *)sChainStrikeSortName;
  if (cardId == 0x05A2)
    return (u8 *)sChainSummoningSortName;
  if (cardId == 0x05A3)
    return (u8 *)sDarkHorusSortName;
  if (cardId == 0x05A4)
    return (u8 *)sDarkblazeDragonSortName;
  if (cardId == 0x05A5)
    return (u8 *)sDemiseKingOfArmageddonSortName;
  if (cardId == 0x05A6)
    return (u8 *)sEndOfTheWorldSortName;
  if (cardId == 0x05A7)
    return (u8 *)sExchangeOfTheSpiritSortName;
  if (cardId == 0x05A8)
    return (u8 *)sFieldBarrierSortName;
  if (cardId == 0x05A9)
    return (u8 *)sFlameRulerSortName;
  if (cardId == 0x05AA)
    return (u8 *)sFossilExcavationSortName;
  if (cardId == 0x05AB)
    return (u8 *)sGeartownSortName;
  if (cardId == 0x05AC)
    return (u8 *)sGladiatorProvingGroundSortName;
  if (cardId == 0x05AD)
    return (u8 *)sGreenBaboonDefenderOfTheForestSortName;
  if (cardId == 0x05AE)
    return (u8 *)sHonestSortName;
  if (cardId == 0x05AF)
    return (u8 *)sDragonsMirrorSortName;
  if (cardId == 0x05B0)
    return (u8 *)sMacroCosmosSortName;
  if (cardId == 0x05B1)
    return (u8 *)sMagicalArmShieldSortName;
  if (cardId == 0x05B2)
    return (u8 *)sMagicalMarionetteSortName;
  if (cardId == 0x05B3)
    return (u8 *)sMagiciansCircleSortName;
  if (cardId == 0x05B4)
    return (u8 *)sMirageDragonSortName;
  if (cardId == 0x05B5)
    return (u8 *)sMontageDragonSortName;
  if (cardId == 0x05B6)
    return (u8 *)sSilentMagicianLv4SortName;
  if (cardId == 0x05B7)
    return (u8 *)sSilentMagicianLv8SortName;
  if (cardId == 0x05B8)
    return (u8 *)sSpellChronicleSortName;
  if (cardId == 0x05B9)
    return (u8 *)sSpellGearSortName;
  if (cardId == 0x05BA)
    return (u8 *)sOverflowingTreasureSortName;
  if (cardId == 0x05BB)
    return (u8 *)sUltimateAncientGearGolemSortName;
  if (cardId == 0x05BC)
    return (u8 *)sUltimateTyrannoSortName;
  if (cardId == 0x05BD)
    return (u8 *)sUnstableEvolutionSortName;
  if (cardId == 0x05BE)
    return (u8 *)sWarriorOfAtlantisSortName;
  if (cardId == 0x05BF)
    return (u8 *)sWaterhazardSortName;
  if (cardId == 0x05C0)
    return (u8 *)sWeaponChangeSortName;
  if (cardId == 0x05C1)
    return (u8 *)sXSaberAirbellumSortName;
  if (cardId == 0x05C2)
    return (u8 *)sACatOfIllOmenSortName;
  if (cardId == 0x05C3)
    return (u8 *)sAmazonessSageSortName;
  if (cardId == 0x05C4)
    return (u8 *)sAmazonessScoutsSortName;
  if (cardId == 0x05C5)
    return (u8 *)sAmazonessFightingSpiritSortName;
  if (cardId == 0x05C6)
    return (u8 *)sAmazonessSpellcasterSortName;
  if (cardId == 0x05C7)
    return (u8 *)sAnteSortName;
  if (cardId == 0x05C8)
    return (u8 *)sAquaJetSortName;
  if (cardId == 0x05C9)
    return (u8 *)sAnOwlOfLuckSortName;
  if (cardId == 0x05CA)
    return (u8 *)sBeastKingBarbarosSortName;
  if (cardId == 0x05CB)
    return (u8 *)sChainsawInsectSortName;
  if (cardId == 0x05CC)
    return (u8 *)sCharmOfShabtiSortName;
  if (cardId == 0x05CD)
    return (u8 *)sBazooTheSoulEaterSortName;
  if (cardId == 0x05CE)
    return (u8 *)sDramaticRescueSortName;
  if (cardId == 0x05CF)
    return (u8 *)sForgottenTempleOfTheDeepSortName;
  if (cardId == 0x05D0)
    return (u8 *)sCyberneticMagicianSortName;
  if (cardId == 0x05D1)
    return (u8 *)sEnragedBattleOxSortName;
  if (cardId == 0x05D2)
    return (u8 *)sFogKingSortName;
  if (cardId == 0x05D3)
    return (u8 *)sGoldenHomunculusSortName;
  if (cardId == 0x05D4)
    return (u8 *)sFusilierDragonTheDualModeBeastSortName;
  if (cardId == 0x05D5)
    return (u8 *)sGravekeepersCannonholderSortName;
  if (cardId == 0x05D6)
    return (u8 *)sGravekeepersChiefSortName;
  if (cardId == 0x05D7)
    return (u8 *)sGravekeepersCommandantSortName;
  if (cardId == 0x05D8)
    return (u8 *)sGravekeepersCurseSortName;
  if (cardId == 0x05D9)
    return (u8 *)sGravekeepersGuardSortName;
  if (cardId == 0x05DA)
    return (u8 *)sGravekeepersInscriptionSortName;
  if (cardId == 0x05DB)
    return (u8 *)sGravekeepersRecruiterSortName;
  if (cardId == 0x05DC)
    return (u8 *)sGravekeepersSpearSoldierSortName;
  if (cardId == 0x05DD)
    return (u8 *)sGravekeepersSpySortName;
  if (cardId == 0x05DE)
    return (u8 *)sGravekeepersSteleSortName;
  if (cardId == 0x05DF)
    return (u8 *)sGravekeepersTrapSortName;
  if (cardId == 0x05E0)
    return (u8 *)sGravekeepersVassalSortName;
  if (cardId == 0x05E1)
    return (u8 *)sHalfCounterSortName;
  if (cardId == 0x05E2)
    return (u8 *)sInfectedMailSortName;
  if (cardId == 0x05E3)
    return (u8 *)sInfernoFireBlastSortName;
  if (cardId == 0x05E4)
    return (u8 *)sLemuriaTheForgottenCitySortName;
  if (cardId == 0x05E5)
    return (u8 *)sHeliosDuoMegistusSortName;
  if (cardId == 0x05E6)
    return (u8 *)sHeliosThePrimordialSunSortName;
  if (cardId == 0x05E7)
    return (u8 *)sHeliosTriceMegistusSortName;
  if (cardId == 0x05E8)
    return (u8 *)sGravekeepersWatcherSortName;
  if (cardId == 0x05E9)
    return (u8 *)sMasterHyperionSortName;
  if (cardId == 0x05EA)
    return (u8 *)sNecrofaceSortName;
  if (cardId == 0x05EB)
    return (u8 *)sMorayOfGreedSortName;
  if (cardId == 0x05EC)
    return (u8 *)sReasoningSortName;
  if (cardId == 0x05ED)
    return (u8 *)sOceanDragonLordNeoDaedalusSortName;
  if (cardId == 0x05EE)
    return (u8 *)sObliterateBlazeSortName;
  if (cardId == 0x05EF)
    return (u8 *)sQueensPawnSortName;
  if (cardId == 0x05F0)
    return (u8 *)sRiteOfSpiritSortName;
  if (cardId == 0x05F1)
    return (u8 *)sSoulLevySortName;
  if (cardId == 0x05F2)
    return (u8 *)sRoyalTributeSortName;
  if (cardId == 0x05F3)
    return (u8 *)sSalvageSortName;
  if (cardId == 0x05F4)
    return (u8 *)sSilentSwordsmanLv3SortName;
  if (cardId == 0x05F5)
    return (u8 *)sSilentSwordsmanLv5SortName;
  if (cardId == 0x05F6)
    return (u8 *)sSilentSwordsmanLv7SortName;
  if (cardId == 0x05F7)
    return (u8 *)sSoulAbsorbingBoneTowerSortName;
  if (cardId == 0x05F8)
    return (u8 *)sSubstitoadSortName;
  if (cardId == 0x05F9)
    return (u8 *)sTheAgentOfDestructionVenusSortName;
  if (cardId == 0x05FA)
    return (u8 *)sTheAgentOfEntropyUranusSortName;
  if (cardId == 0x05FB)
    return (u8 *)sTheAgentOfMiraclesJupiterSortName;
  if (cardId == 0x05FC)
    return (u8 *)sTheSacredWatersInTheSkySortName;
  if (cardId == 0x05FD)
    return (u8 *)sTwisterSortName;
  if (cardId == 0x05FE)
    return (u8 *)sTreebornFrogSortName;
  if (cardId == 0x05FF)
    return (u8 *)sTroopDragonSortName;
  if (cardId == 0x0600)
    return (u8 *)sVictoriaSortName;
  if (cardId == 0x0601)
    return (u8 *)sWarmWormSortName;
  if (cardId == 0x0602)
    return (u8 *)sWhiteHornedDragonSortName;
  if (cardId == 0x0603)
    return (u8 *)sZeradiasHeraldOfHeavenSortName;
  if (cardId == 0x0604)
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
