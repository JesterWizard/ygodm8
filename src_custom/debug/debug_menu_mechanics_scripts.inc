/* Mechanics tutorial scripts — author text + portraits here.
 *
 * Add a tutorial:
 *  1. Layout in debug_menu_mechanics_layouts.c (+ header extern).
 *  2. Title / lines below (PORTRAIT_* from overworld.h; text uses #0 newline, #1 wait).
 *  3. One MECHANICS_TUTORIAL_ENTRY in debug_menu_mechanics_table.inc.
 *
 * winOnSummonCardId: after that card's summon cut-in, play outro then end the duel.
 */

/* ---------- Boss Cut-Ins ---------- */

static const u8 sBoss_Title[] APPEND_RODATA = "Boss Cut-Ins";

static const u8 sBoss_I1[] APPEND_RODATA =
    "Some boss monsters#0show a full-art cut-in#0when you summon them.#1";
static const u8 sBoss_I2[] APPEND_RODATA =
    "Tribute Summon#0Yubel from your hand#0and watch it play!#1";
static const u8 sBoss_O1[] APPEND_RODATA =
    "That was the cut-in.#0Any boss with one will#0do the same on summon.#1";

static const struct MechanicsTutorialLine sBoss_Intro[] APPEND_RODATA = {
  MT_LINE(PORTRAIT_YUGI, sBoss_I1),
  MT_LINE(PORTRAIT_YUGI, sBoss_I2),
  MT_END,
};

static const struct MechanicsTutorialLine sBoss_Outro[] APPEND_RODATA = {
  MT_LINE(PORTRAIT_YUGI, sBoss_O1),
  MT_END,
};

/* ---------- Type Elements ---------- */

static const u8 sElem_Title[] APPEND_RODATA = "Type Elements";

static const u8 sElem_I1[] APPEND_RODATA =
    "Monsters have elements.#0In battle they work like#0rock-paper-scissors.#1";
static const u8 sElem_I2[] APPEND_RODATA =
    "If yours beats theirs,#0you destroy them even#0if your ATK is lower!#1";
static const u8 sElem_I3[] APPEND_RODATA =
    "Shadow beats Light.#0Attack Blue-Eyes with#0Kuriboh to see it in action.#1";
static const u8 sElem_I4[] APPEND_RODATA =
    "Then summon another monster and attack directly#1to win.";
static const u8 sElem_O1[] APPEND_RODATA =
    "That is the element#0system, matchups matter#0as much as raw ATK.#1";
static const u8 sElem_O2[] APPEND_RODATA =
    "Light beats Fiend.#0Fiend beats Dream.#0Dream beats Shadow.#1";
static const u8 sElem_O3[] APPEND_RODATA =
    "Fire beats Forest.#0Forest beats Wind.#0Wind beats Earth.#1";
static const u8 sElem_O4[] APPEND_RODATA =
    "Earth beats Thunder.#0Thunder beats Water.#0Water beats Fire.#1";
static const u8 sElem_O5[] APPEND_RODATA =
    "Divine is immune.#0Use the right elements#0to beat your opponent's monsters!#1";

static const struct MechanicsTutorialLine sElem_Intro[] APPEND_RODATA = {
  MT_LINE(PORTRAIT_YUGI, sElem_I1),
  MT_LINE(PORTRAIT_YUGI, sElem_I2),
  MT_LINE(PORTRAIT_YUGI, sElem_I3),
  MT_LINE(PORTRAIT_YUGI, sElem_I4),
  MT_END,
};

static const struct MechanicsTutorialLine sElem_Outro[] APPEND_RODATA = {
  MT_LINE(PORTRAIT_YUGI, sElem_O1),
  MT_LINE(PORTRAIT_YUGI, sElem_O2),
  MT_LINE(PORTRAIT_YUGI, sElem_O3),
  MT_LINE(PORTRAIT_YUGI, sElem_O4),
  MT_LINE(PORTRAIT_YUGI, sElem_O5),
  MT_END,
};

/* ---------- Screenshot layouts (tools/emu_shot; intro/outro NULL = no textbox) ---------- */

static const u8 sShot_Title_Smoke[] APPEND_RODATA = "Screenshot smoke";
static const u8 sShot_Title_ShiningDragon[] APPEND_RODATA = "Shining Dragon";
static const u8 sShot_Title_SpearDragon[] APPEND_RODATA = "Spear Dragon";
static const u8 sShot_Title_KaiserGlider[] APPEND_RODATA = "Kaiser Glider";
static const u8 sShot_Title_Mefist[] APPEND_RODATA = "Mefist";
static const u8 sShot_Title_Airknight[] APPEND_RODATA = "Airknight";
static const u8 sShot_Title_Mataza[] APPEND_RODATA = "Mataza";
static const u8 sShot_Title_GoblinKing[] APPEND_RODATA = "Goblin King";
static const u8 sShot_Title_Granadora[] APPEND_RODATA = "Granadora";
static const u8 sShot_Title_GyakuGirePanda[] APPEND_RODATA = "Gyaku-Gire";
static const u8 sShot_Title_BlackLusterSoldier[] APPEND_RODATA = "Black Luster Soldier";
static const u8 sShot_Title_SilentSwordsmanLv7[] APPEND_RODATA = "Silent Swordsman LV7";
static const u8 sShot_Title_AttackGuidanceArmor[] APPEND_RODATA = "Attack Guidance Armor";
static const u8 sShot_Title_RobbinGoblin[] APPEND_RODATA = "Robbin' Goblin";
static const u8 sShot_Title_DesCounterblow[] APPEND_RODATA = "Des Counterblow";
static const u8 sShot_Title_DamagePolarizer[] APPEND_RODATA = "Damage Polarizer";
static const u8 sShot_Title_RaigekiBreak[] APPEND_RODATA = "Raigeki Break";
static const u8 sShot_Title_DarkDustSpirit[] APPEND_RODATA = "Dark Dust Spirit";
static const u8 sShot_Title_RoyalMagicalLibrary[] APPEND_RODATA = "Royal Magical Library";
static const u8 sShot_Title_SilentSwordsmanLv5[] APPEND_RODATA = "Silent Swordsman LV5";
static const u8 sShot_Title_TheinenTheGreatSphinx[] APPEND_RODATA = "Theinen the Great Sphinx";
static const u8 sShot_Title_RyuKishinClown[] APPEND_RODATA = "Ryu-Kishin Clown";
static const u8 sShot_Title_OjamaTrio[] APPEND_RODATA = "Ojama Trio";
static const u8 sShot_Title_HorusTheBlackFlameDragonLv6[] APPEND_RODATA = "Horus the Black Flame Dragon LV6";
static const u8 sShot_Title_RingOfDestruction[] APPEND_RODATA = "Ring of Destruction";
static const u8 sShot_Title_LimiterRemoval[] APPEND_RODATA = "Limiter Removal";
static const u8 sShot_Title_GravityBind[] APPEND_RODATA = "Gravity Bind";
static const u8 sShot_Title_MirrorWall[] APPEND_RODATA = "Mirror Wall";
static const u8 sShot_Title_PaladinOfWhiteDragon[] APPEND_RODATA = "Paladin of White Dragon";
static const u8 sShot_Title_WhiteHornedDragon[] APPEND_RODATA = "White-Horned Dragon";
static const u8 sShot_Title_WildNaturesRelease[] APPEND_RODATA = "Wild Nature's Release";
static const u8 sShot_Title_TornadoBird[] APPEND_RODATA = "Tornado Bird";
static const u8 sShot_Title_MysticalSpaceTyphoon[] APPEND_RODATA = "Mystical Space Typhoon vs Solemn Judgment";
static const u8 sShot_Title_Kaibaman[] APPEND_RODATA = "Kaibaman";
static const u8 sShot_Title_DragonsMirror[] APPEND_RODATA = "Dragon's Mirror";
static const u8 sShot_Title_GladiatorBeastsBattleGladius[] APPEND_RODATA = "Gladiator Beast's Battle Gladius";
static const u8 sShot_Title_IcarusAttack[] APPEND_RODATA = "Icarus Attack";
static const u8 sShot_Title_IcarusAttackAi[] APPEND_RODATA = "Icarus Attack (AI)";
static const u8 sShot_Title_Surface[] APPEND_RODATA = "Surface";
static const u8 sShot_Title_PhotonGeneratorUnit[] APPEND_RODATA = "Photon Generator Unit";
static const u8 sShot_Title_MirrorForceAi[] APPEND_RODATA = "Mirror Force (AI)";
static const u8 sShot_Title_BookOfMoon[] APPEND_RODATA = "Book of Moon";
static const u8 sShot_Title_FirePrincess[] APPEND_RODATA = "Fire Princess";
static const u8 sShot_Title_InvaderOfTheThrone[] APPEND_RODATA = "Invader of the Throne";
static const u8 sShot_Title_Fenrir[] APPEND_RODATA = "Fenrir";
static const u8 sShot_Title_DarklordMarie[] APPEND_RODATA = "Darklord Marie";
static const u8 sShot_Title_DestinyHeroMalicious[] APPEND_RODATA = "Destiny HERO - Malicious";
static const u8 sShot_Title_Sangan[] APPEND_RODATA = "Sangan";
static const u8 sShot_Title_Yowie[] APPEND_RODATA = "Yowie";
static const u8 sShot_Title_ArcanaForceI[] APPEND_RODATA = "Arcana Force I";
static const u8 sShot_Title_GiantRat[] APPEND_RODATA = "Giant Rat";
static const u8 sShot_Title_PetenTheDarkClown[] APPEND_RODATA = "Peten the Dark Clown";
static const u8 sShot_Title_DarkMagicianKnight[] APPEND_RODATA = "Dark Magician Knight";
static const u8 sShot_Title_MobiusTheFrostMonarch[] APPEND_RODATA = "Mobius the Frost Monarch";
static const u8 sShot_Title_MilusRadiant[] APPEND_RODATA = "Milus Radiant";
static const u8 sShot_Title_MukaMuka[] APPEND_RODATA = "Muka Muka";
static const u8 sShot_Title_MoisterCreatureThreeTributes[] APPEND_RODATA = "Moister Creature 3 Tributes";
static const u8 sShot_Title_MoisterCreatureTwoTributes[] APPEND_RODATA = "Moister Creature 2 Tributes";
static const u8 sShot_Title_CelestiaLightswornTribute[] APPEND_RODATA = "Celestia Lightsworn Tribute";
static const u8 sShot_Title_CelestiaNonLightswornTribute[] APPEND_RODATA = "Celestia Non-Lightsworn Tribute";
static const u8 sShot_Title_CelestiaLightswornTributeDeclined[] APPEND_RODATA = "Celestia Lightsworn Declined";
static const u8 sShot_Title_ArcanaForceIvLightBarrierNone[] APPEND_RODATA = "Arcana Force IV";
static const u8 sShot_Title_ArcanaForceIvLightBarrier[] APPEND_RODATA = "Arcana Force IV Light Barrier";
static const u8 sShot_Title_ArcanaForceIvLightBarrierHeads[] APPEND_RODATA = "Arcana Force IV LB Heads";
static const u8 sShot_Title_ArcanaForceILightBarrier[] APPEND_RODATA = "Arcana Force I Light Barrier";
static const u8 sShot_Title_RedGadgetOptional[] APPEND_RODATA = "Red Gadget optional";
static const u8 sShot_Title_CyberPhoenixOptionalAi[] APPEND_RODATA = "Cyber Phoenix optional (AI)";
static const u8 sShot_Title_MadSwordBeastPiercing[] APPEND_RODATA = "Mad Sword Beast piercing";
static const u8 sShot_Title_AmazonessArcherTribute[] APPEND_RODATA = "Amazoness Archer tribute 2";
static const u8 sShot_Title_KnightsTitleDarkMagicianKnight[] APPEND_RODATA = "Knight's Title Dark Magician Knight";
static const u8 sShot_Title_BlastingTheRuinsGy30[] APPEND_RODATA = "Blasting the Ruins GY 30";
static const u8 sShot_Title_BlastingTheRuinsGy29[] APPEND_RODATA = "Blasting the Ruins GY 29";
static const u8 sShot_Title_AmazonessArcherAlone[] APPEND_RODATA = "Amazoness Archer alone";
static const u8 sShot_Title_TorpedoFishUmi[] APPEND_RODATA = "Torpedo Fish with Umi";
static const u8 sShot_Title_TorpedoFishNoUmi[] APPEND_RODATA = "Torpedo Fish no Umi";
static const u8 sShot_Title_SilentMagicianLv8OppSpell[] APPEND_RODATA = "Silent Magician LV8";
static const u8 sShot_Title_TorpedoFishUmiDarkHole[] APPEND_RODATA = "Torpedo Fish Dark Hole";
static const u8 sShot_Title_SilentMagicianLv8Raigeki[] APPEND_RODATA = "LV8 vs AI Raigeki";
static const u8 sShot_Title_VengefulBogSpiritSummonTurn[] APPEND_RODATA = "Vengeful Bog Spirit summon turn";
static const u8 sShot_Title_TheDarkDoorTwoAttackers[] APPEND_RODATA = "The Dark Door two attackers";
static const u8 sShot_Title_MaskOfRestrictSummon[] APPEND_RODATA = "Mask of Restrict tribute refused";
static const u8 sShot_Title_MaskOfRestrictArcherTribute[] APPEND_RODATA = "Mask of Restrict Archer tribute";
static const u8 sShot_Title_MirageDragonAiMirrorForce[] APPEND_RODATA = "Mirage Dragon vs AI Mirror Force";
static const u8 sShot_Title_MirageDragonNoTrap[] APPEND_RODATA = "Mirage Dragon control";
static const u8 sShot_Title_SolemnWishesPotOfGreed[] APPEND_RODATA = "Solemn Wishes Pot of Greed";
static const u8 sShot_Title_AppropriatePlayerSetAiPot[] APPEND_RODATA = "Appropriate (player) vs AI Pot";
static const u8 sShot_Title_CardOfSanctityProtectorFreeze[] APPEND_RODATA = "Card of Sanctity vs Protector";
static const u8 sShot_Title_GhostKnightOfJackal[] APPEND_RODATA = "Ghost Knight of Jackal battle summon";
static const u8 sShot_Title_GoyoGuardian[] APPEND_RODATA = "Goyo Guardian battle summon";
static const u8 sShot_Title_Confiscation[] APPEND_RODATA = "Confiscation (1000 LP, pick a card)";
static const u8 sShot_Title_TheForcefulSentry[] APPEND_RODATA = "The Forceful Sentry (pick to Deck)";
static const u8 sShot_Title_DelinquentDuo[] APPEND_RODATA = "Delinquent Duo (random, then AI pick)";
static const u8 sShot_Title_SpellEconomicsConfiscation[] APPEND_RODATA = "Spell Economics: Confiscation costs no LP";
static const u8 sShot_Title_SpellEconomicsFinalCountdown[] APPEND_RODATA = "Spell Economics: legacy Final Countdown";
static const u8 sShot_Title_PG10BurdenOfTheMighty[] APPEND_RODATA = "PG10 Burden of the Mighty: opponent Level 4 1800 and Level 7 2500";
static const u8 sShot_Title_PG10UnitedWeStand[] APPEND_RODATA = "PG10 United We Stand: equip one of 3 face-up monsters";
static const u8 sShot_Title_PG10MagePower[] APPEND_RODATA = "PG10 Mage Power: count Spell/Trap cards you control";
static const u8 sShot_Title_PG10MagePowerFour[] APPEND_RODATA = "PG10 Mage Power: four Spell/Trap cards you control";
static const u8 sShot_Title_PG10UnitedWeStandTwo[] APPEND_RODATA = "PG10 United We Stand: two face-up monsters";
static const u8 sShot_Title_PG11ShieldAndSword[] APPEND_RODATA = "PG11 Shield and Sword: swap the original ATK and DEF of both monsters; a later summon is not swapped";
static const u8 sShot_Title_PG11AmazonessSpellcaster[] APPEND_RODATA = "PG11 Amazoness Spellcaster: swap the original ATK of Amazoness Archer and Gearfried";
static const u8 sShot_Title_PG11Riryoku[] APPEND_RODATA = "PG11 Riryoku: halve Curse of Dragon (2000) and give the lost ATK to Mystical Elf";
static const u8 sShot_Title_PG11Copycat[] APPEND_RODATA = "PG11 Copycat: summoned against Dark Magician (2500 / 2100); copies it and keeps it next turn";
static const u8 sShot_Title_PG12CelticGuardianAttacked[] APPEND_RODATA = "PG12 Obnoxious Celtic Guardian: Dark Magician (2500) attacks it; it survives (LP 6900)";
static const u8 sShot_Title_PG12KishidoSpiritEqualAtk[] APPEND_RODATA = "PG12 Kishido Spirit: equal-ATK Celtic battle; yours survives, theirs is destroyed";
static const u8 sShot_Title_PG12PiranhaArmyDirect[] APPEND_RODATA = "PG12 Piranha Army: direct attack for 800 doubled (LP 6400)";
static const u8 sShot_Title_PG12SanctuaryFairyBattle[] APPEND_RODATA = "PG12 The Sanctuary in the Sky: Dark Magician attacks a Fairy; no battle damage (LP 8000)";
static const u8 sShot_Title_PG12GravekeepersVassalDirect[] APPEND_RODATA = "PG12 Gravekeeper's Vassal: direct attack for 700 as effect damage (LP 7300, no battle trigger)";
static const u8 sShot_Title_PG12BarrierStatueNonWind[] APPEND_RODATA = "PG12 Barrier Statue: non-WIND Dark Magician cannot be Special Summoned";
static const u8 sShot_Title_PG12BarrierStatueWind[] APPEND_RODATA = "PG12 Barrier Statue: WIND Harpie Lady can be Special Summoned";
static const u8 sShot_Title_PG13MoltenZombieRevive[] APPEND_RODATA = "PG13 Molten Zombie: Monster Reborn revives it from the Graveyard, draws 1";
static const u8 sShot_Title_PG13MoltenZombieNormal[] APPEND_RODATA = "PG13 Molten Zombie: Normal Summon from hand draws nothing";
static const u8 sShot_Title_PG13PreciousTwoTributes[] APPEND_RODATA = "PG13 Precious Cards: Tribute Summon with 2 tributes draws 2";
static const u8 sShot_Title_PG13PreciousOneTribute[] APPEND_RODATA = "PG13 Precious Cards: Tribute Summon with 1 tribute draws nothing";
static const u8 sShot_Title_PG13ManThroNormal[] APPEND_RODATA = "PG13 Man-Thro' Tro': tribute a Normal Monster, 800 damage to the opponent";
static const u8 sShot_Title_PG13ManThroToken[] APPEND_RODATA = "PG13 Man-Thro' Tro': a Token alone is not a tribute, no activation";
static const u8 sShot_Title_PG13Reload[] APPEND_RODATA = "PG13 Reload: 3 cards in hand go to the Deck and 3 are drawn";
static const u8 sShot_Title_PG13DoubleSummon[] APPEND_RODATA = "PG13 Double Summon: two Normal Summons this turn";
static const u8 sShot_Title_PG15WarriorOcean[] APPEND_RODATA = "PG15 Warrior of Atlantis: discard it, add A Legendary Ocean from the Deck";
static const u8 sShot_Title_PG15WarriorNoOcean[] APPEND_RODATA = "PG15 Warrior of Atlantis: no A Legendary Ocean in the Deck, not offered";
static const u8 sShot_Title_PG15WarriorOpponent[] APPEND_RODATA = "PG15 Warrior of Atlantis: the AI discards it on its turn";
static const u8 sShot_Title_PG16TollDefense[] APPEND_RODATA = "PG16 Toll: the attack costs 500 LP (no battle damage)";
static const u8 sShot_Title_PG16TollDirect[] APPEND_RODATA = "PG16 Toll: a direct attack pays 500 LP, then the battle damage";
static const u8 sShot_Title_PG16ServantOpponent[] APPEND_RODATA = "PG16 Gravekeeper's Servant: the attack mills 1 from your Deck";
static const u8 sShot_Title_PG16ChainEnergySummon[] APPEND_RODATA = "PG16 Chain Energy: a Normal Summon from hand costs 500 LP";
static const u8 sShot_Title_PG16TollImperialOrder[] APPEND_RODATA = "PG16 Toll negated by Imperial Order: the attack is free";
static const u8 sShot_Title_PG18SalvageTwo[] APPEND_RODATA = "PG18 Salvage: two WATER monsters of 1500 or less ATK are picked from the Graveyard";
static const u8 sShot_Title_PG18SalvageOne[] APPEND_RODATA = "PG18 Salvage: one matching monster cannot be activated";
static const u8 sShot_Title_PG18NegateAttack[] APPEND_RODATA = "PG18 Negate Attack: the attack is negated and the Battle Phase ends";
static const u8 sShot_Title_PG18Watapon[] APPEND_RODATA = "PG18 Watapon: Sangan adds it; the Sangan name lock refuses its effect";
static const u8 sShot_Title_PG18FinalCountdown[] APPEND_RODATA = "PG18 Final Countdown: pay 2000 LP; 20 turns to win";
static const u8 sShot_Title_PG18Inferno[] APPEND_RODATA = "PG18 Inferno Fire Blast: 2400 damage; Red-Eyes cannot attack this turn";
static const u8 sShot_Title_PG18FinalCountdownLong[] APPEND_RODATA = "PG18 Final Countdown: 20 turns to the win (30000 LP)";
static const u8 sShot_Title_PG20CardDestruction[] APPEND_RODATA = "PG20 Card Destruction: both hands discarded (3 / 2), then each draws the same count";
static const u8 sShot_Title_PG20RoyalTribute[] APPEND_RODATA = "PG20 Royal Tribute: monsters leave both hands (Necrovalley face-up)";
static const u8 sShot_Title_PG20RoyalTributeNone[] APPEND_RODATA = "PG20 Royal Tribute: refused, no Necrovalley on your side";
static const u8 sShot_Title_PG20RoyalTributeSet[] APPEND_RODATA = "PG20 Royal Tribute: refused, Necrovalley only Set (face-down)";
static const u8 sShot_Title_PG20DustTornado[] APPEND_RODATA = "PG20 Dust Tornado: opponent Spell/Trap destroyed, then a Spell set from hand";
static const u8 sShot_Title_PG20Exchange[] APPEND_RODATA = "PG20 Exchange: one card swapped each way";
static const u8 sShot_Title_PG20PainfulChoice[] APPEND_RODATA = "PG20 Painful Choice: five Deck cards, one to hand, four to the Graveyard";

static const u8 sShot_Title_PG21GracefulDice[] APPEND_RODATA = "PG21 Graceful Dice: two monsters +roll x100 ATK/DEF until end of turn";
static const u8 sShot_Title_PG21DiceJar[] APPEND_RODATA = "PG21 Dice Jar: flipped, both roll, loser takes the damage";
static const u8 sShot_Title_PG21Ectoplasmer[] APPEND_RODATA = "PG21 Ectoplasmer: End Phase tribute on each side";
static const u8 sShot_Title_PG21Sasuke[] APPEND_RODATA = "PG21 Sasuke Samurai #2: pay 800, Spells and Traps locked";
static const u8 sShot_Title_PG21AndroDefense[] APPEND_RODATA = "PG21 Andro Sphinx: destroys a Defense monster, burn half its ATK";
static const u8 sShot_Title_PG21AndroAttack[] APPEND_RODATA = "PG21 Andro Sphinx: destroys an Attack monster, no burn";

static const u8 sShot_Title_PG23DDWarrior[] APPEND_RODATA = "PG23 D.D. Warrior: battles a monster, both banished";
static const u8 sShot_Title_PG23DesKangaroo[] APPEND_RODATA = "PG23 Des Kangaroo: weaker attacker in Defense is destroyed";
static const u8 sShot_Title_PG23HyperHammerhead[] APPEND_RODATA = "PG23 Hyper Hammerhead: surviving monster returns to hand";
static const u8 sShot_Title_PG23HarpieLady3[] APPEND_RODATA = "PG23 Harpie Lady #3: battled monster cannot attack 2 turns";
static const u8 sShot_Title_PG24StealthBird[] APPEND_RODATA = "PG24 Stealth Bird: IGNITION face-down, then Flip Summon 1000 damage";
static const u8 sShot_Title_PG24ArsenalBugAlone[] APPEND_RODATA = "PG24 Arsenal Bug alone: 1000 / 1000";
static const u8 sShot_Title_PG24ArsenalBugInsect[] APPEND_RODATA = "PG24 Arsenal Bug with an Insect: printed 2000 / 2000";
static const u8 sShot_Title_PG24BerserkDefense[] APPEND_RODATA = "PG24 Berserk Gorilla in Defense: destroyed at the next scan";
static const u8 sShot_Title_PG24BerserkAttacks[] APPEND_RODATA = "PG24 Berserk Gorilla (AI): must attack";
static const u8 sShot_Title_PG24YataSummon[] APPEND_RODATA = "PG24 Yata-Garasu: returns to hand at the End Phase";
static const u8 sShot_Title_PG24YataBattle[] APPEND_RODATA = "PG24 Yata-Garasu battle damage: AI skips its Draw Phase";
static const u8 sShot_Title_PG24SpiritAttack[] APPEND_RODATA = "PG24 Spirit (Attack): Pot of Greed draws 3";
static const u8 sShot_Title_PG24SpiritDefense[] APPEND_RODATA = "PG24 Spirit (Defense): Pot of Greed draws 2";
static const u8 sShot_Title_PG24StealthBirdSet[] APPEND_RODATA = "PG24 Stealth Bird (face-down): Flip Summon, opponent takes 1000";
static const u8 sShot_Title_PG24StealthBirdAttacked[] APPEND_RODATA = "PG24 Stealth Bird flipped by an AI attack: no damage";
static const u8 sShot_Title_PG24KuribohDirectProbe[] APPEND_RODATA = "PG24 probe: AI Kuriboh direct attack (control)";
static const u8 sShot_Title_PG24BerserkAttacksMonster[] APPEND_RODATA = "PG24 Berserk Gorilla (AI) must attack a monster";
static const u8 sShot_Title_PG24BerserkVsDefense[] APPEND_RODATA = "PG24 Berserk Gorilla vs a DEF 2500 monster: must attack";
static const u8 sShot_Title_PG24KuribohVsDefense[] APPEND_RODATA = "PG24 control: Kuriboh does not attack a DEF 2500 monster";
static const u8 sShot_Title_PG24BerserkPlayerTurnEnd[] APPEND_RODATA = "PG24 Berserk Gorilla: Turn end refused while it can attack";
static const u8 sShot_Title_PG24YataAttackClean[] APPEND_RODATA = "PG24 Yata-Garasu attack: AI skip draw";
static const u8 sShot_Title_PG24MustAttackGorilla[] APPEND_RODATA = "PG24 AI Gorilla must attack Skull";
static const u8 sShot_Title_PG24MustAttackControl[] APPEND_RODATA = "PG24 control: AI Boar does not attack Skull";
static const u8 sShot_Title_PG25MagicalMerchant[] APPEND_RODATA = "PG25 Magical Merchant flip: Dark Hole to hand, 2 monsters to GY";
static const u8 sShot_Title_PG25MonsterGate[] APPEND_RODATA = "PG25 Monster Gate: Summoned Skull; Divine Serpent and Fusion to GY";
static const u8 sShot_Title_PG25InsectImitation[] APPEND_RODATA = "PG25 Insect Imitation: Level 4 Insect from the Deck";
static const u8 sShot_Title_PG25TributeDoll[] APPEND_RODATA = "PG25 Tribute Doll: Level 7 summon, cannot attack";
static const u8 sShot_Title_PG25JowlsFlip[] APPEND_RODATA = "PG25 Jowls flip: AI Boar attacks directly";
static const u8 sShot_Title_PG25JowlsDirect[] APPEND_RODATA = "PG25 Jowls direct attack on the player turn";
static const u8 sShot_Title_PG25JowlsDirectSwords[] APPEND_RODATA = "PG25 Jowls direct attack (Swords on turn 1)";
static const u8 sShot_Title_PG26CardOfSanctity[] APPEND_RODATA = "PG26 Card of Sanctity: 2 field cards and 2 hand cards banished, draw 2";
static const u8 sShot_Title_PG26MonsterRecovery[] APPEND_RODATA = "PG26 Monster Recovery: Kuriboh and hand to Deck, draw 3";
static const u8 sShot_Title_PG26MystikWok[] APPEND_RODATA = "PG26 Mystik Wok: tribute Dark Magician, choose DEF";

static const u8 sShot_Title_PG28DropOff[] APPEND_RODATA = "PG28 Drop Off: Set trap; AI Draw Phase draw discarded";
static const u8 sShot_Title_PG28DropOffControl[] APPEND_RODATA = "PG28 control: no trap; AI Draw Phase draw kept";

static const u8 sShot_Title_PG28Reasoning[] APPEND_RODATA = "PG28 Reasoning: you activate; AI declares; Level differs";
static const u8 sShot_Title_PG28ReasoningAiActs[] APPEND_RODATA = "PG28 Reasoning: AI activates; you declare (default 4); Boar Soldier matches";
static const u8 sShot_Title_PG28ReasoningAiActsDM[] APPEND_RODATA = "PG28 Reasoning: AI activates; you declare 4; Dark Magician (7) is summoned";

static const u8 sShot_Title_PG28VampireBaby[] APPEND_RODATA = "PG28 Vampire Baby: destroys Kuriboh; Battle Phase end summons it";
static const u8 sShot_Title_PG28VampireBabyControl[] APPEND_RODATA = "PG28 control: Boar Soldier destroys Kuriboh; no summon";

static const u8 sShot_Title_PG29MagicalDimension[] APPEND_RODATA = "PG29 Magical Dimension: tribute Kuriboh, SS Dark Magician Girl, destroy Blue-Eyes";
static const u8 sShot_Title_PG29MagicalDimensionDecline[] APPEND_RODATA = "PG29 Magical Dimension: decline the optional destroy (No)";

static const u8 sShot_Title_PG29AnOwl[] APPEND_RODATA = "PG29 An Owl of Luck: flip by AI attack, pick a Field Spell to the top";
static const u8 sShot_Title_PG29AnOwlNecro[] APPEND_RODATA = "PG29 An Owl of Luck: Necrovalley on the field, the Field Spell goes to hand";
static const u8 sShot_Title_PG29ACat[] APPEND_RODATA = "PG29 A Cat of Ill Omen: flip by AI attack, pick a Trap to the top";
static const u8 sShot_Title_PG29ACatNecro[] APPEND_RODATA = "PG29 A Cat of Ill Omen: Necrovalley on the field, the Trap goes to hand";

static const u8 sShot_Title_PG29WeaponChange[] APPEND_RODATA = "PG29 Weapon Change: your Standby, pay 700, swap Gaia's ATK/DEF";
static const u8 sShot_Title_PG29WeaponChangeDecline[] APPEND_RODATA = "PG29 Weapon Change: decline the Standby prompt (No)";

static const u8 sShot_Title_PG29WeaponChangeAi[] APPEND_RODATA = "PG29 Weapon Change: the AI's Standby swaps its lowest-column Warrior or Machine";

static const u8 sShot_Title_PG30TornadoWall[] APPEND_RODATA = "PG30 Tornado Wall: Umi on the field, the AI's Blue-Eyes attacks you (no LP loss)";
static const u8 sShot_Title_PG30TornadoWallControl[] APPEND_RODATA = "PG30 Tornado Wall control: no Wall, the AI's Blue-Eyes attack costs 3000 LP";
static const u8 sShot_Title_PG30TornadoWallUmiLeaves[] APPEND_RODATA = "PG30 Tornado Wall: Forest replaces the Umi field, the Wall is destroyed";
static const u8 sShot_Title_PG30MoraleBoost[] APPEND_RODATA = "PG30 Morale Boost: equip Bubble Blaster (+1000), then MST it (-1000)";
static const u8 sShot_Title_PG30CoffinSellerAiMonster[] APPEND_RODATA = "PG30 Coffin Seller: the AI's Kuriboh is destroyed; the AI takes 300";
static const u8 sShot_Title_PG30CoffinSellerOwnMonster[] APPEND_RODATA = "PG30 Coffin Seller: your Set Gaia goes to your Graveyard (no change)";
static const u8 sShot_Title_PG30CharmOfShabti[] APPEND_RODATA = "PG30 Charm of Shabti: discard it, your Gravekeeper's Vassal is protected from battle";

static const u8 sShot_Title_PG30TornadoWallNoUmi[] APPEND_RODATA = "PG30 Tornado Wall with no Umi: the Wall is destroyed at the first scan";

static const u8 sShot_Title_PG30MoraleBoostSet[] APPEND_RODATA = "PG30 Morale Boost: Set Bubble Blaster equips Bubbleman (+1000)";

static const u8 sShot_Title_PG30MoraleBoostGladius[] APPEND_RODATA = "PG30 Morale Boost: Set Battle Gladius equips Andal (+1000 LP)";

static const u8 sShot_Title_PG30EquipOnly[] APPEND_RODATA = "PG30 equip check: Set Bubble Blaster on Bubbleman, no Morale Boost";

static const u8 sShot_Title_PG30MoraleBoostAi[] APPEND_RODATA = "PG30 Morale Boost: the AI equips Bubble Blaster (+1000 for the AI)";

static const u8 sShot_Title_PG30MoraleBoostGladiusHand[] APPEND_RODATA = "PG30 Morale Boost: Battle Gladius from hand equips Andal (+1000)";

static const u8 sShot_Title_PG30MoraleBoostGladiusLeave[] APPEND_RODATA = "PG30 Morale Boost: Gladius equips (+1000), Dark Hole kills Andal (-1000)";

static const u8 sShot_Title_PG30MoraleBoostGladiusKill[] APPEND_RODATA = "PG30 Morale Boost: the AI kills the equipped Andal (-1000)";

static const u8 sShot_Title_PG30CoffinSellerControl[] APPEND_RODATA = "PG30 control: Coffin Seller board without the Coffin Seller";

static const u8 sShot_Title_PG30CharmAiHand[] APPEND_RODATA = "PG30 Charm of Shabti: the AI holds it and does not use it (legacy)";

static const u8 sShot_Title_PG31JarRobber[] APPEND_RODATA = "PG31 Jar Robber: the AI's Pot of Greed is negated, you draw 1";
static const u8 sShot_Title_PG31JarRobberControl[] APPEND_RODATA = "PG31 Jar Robber control: no Robber, the AI's Pot of Greed draws 2";
static const u8 sShot_Title_PG31SevenTools[] APPEND_RODATA = "PG31 Seven Tools: the AI pays 1000 and negates your Dust Tornado";
static const u8 sShot_Title_PG31SevenToolsControl[] APPEND_RODATA = "PG31 Seven Tools control: no Seven Tools, Dust Tornado destroys Solemn Judgment (no LP paid)";
static const u8 sShot_Title_PG31Exchange[] APPEND_RODATA = "PG31 Exchange of the Spirit: both Graveyards become Decks; the second copy is refused";
static const u8 sShot_Title_PG31ExchangeLowGy[] APPEND_RODATA = "PG31 Exchange of the Spirit control: 14 cards in your Graveyard, refused";
static const u8 sShot_Title_PG31WaveMotionCannon[] APPEND_RODATA = "PG31 Wave-Motion Cannon: two Standbys, then the Cannon deals 2000";
static const u8 sShot_Title_PG31WaveMotionCannonNoStandby[] APPEND_RODATA = "PG31 Wave-Motion Cannon control: fired with no Standby, 0 damage";

static const u8 sShot_Title_PG31WaveMotionCannonAi[] APPEND_RODATA = "PG31 Wave-Motion Cannon: the AI's Cannon";

static const u8 sShot_Title_PG31WaveMotionCannonUncharged[] APPEND_RODATA = "PG31 Wave-Motion Cannon: placed from the hand, not charged";

static const u8 sShot_Title_PG31SevenToolsPlayer[] APPEND_RODATA = "PG31 Seven Tools: your Seven Tools negates the AI's Dust Tornado";

static const u8 sShot_Title_PG32CoffinAiMonsterControl[] APPEND_RODATA = "PG32 Coffin Seller control for 202: no trap, same attack";

static const u8 sShot_Title_PG32CoffinAiMonsterQuietControl[] APPEND_RODATA = "PG32 Coffin Seller quiet control: no trap, quiet AI turn";
static const u8 sShot_Title_PG32CoffinAiMonsterQuiet[] APPEND_RODATA = "PG32 Coffin Seller, the AI's monster, quiet";

static const u8 sShot_Title_PG32CoffinDarkHoleControl[] APPEND_RODATA = "PG32 Coffin Seller control: Dark Hole, no trap";
static const u8 sShot_Title_PG32CoffinDarkHole[] APPEND_RODATA = "PG32 Coffin Seller: Dark Hole sends the AI's Kuriboh to its Graveyard";

static const u8 sShot_Title_PG32CoffinAiMonsterQuietPlayerTop[] APPEND_RODATA = "PG32 Coffin Seller quiet control, both Deck tops set";

static const u8 sShot_Title_PG32BlueEyesAloneQuiet[] APPEND_RODATA = "PG32 Blue-Eyes alone, quiet AI turn";

static const u8 sShot_Title_PG32CoffinAiKuribohFaceUp[] APPEND_RODATA = "PG32 Coffin Seller, the AI's face-up Kuriboh, quiet";

static const u8 sShot_Title_PG32MaskControl[] APPEND_RODATA = "PG32 Mask of Dispel control: no Mask, the AI loses nothing";
static const u8 sShot_Title_PG32Mask[] APPEND_RODATA = "PG32 Mask of Dispel: the AI loses 500 at each of your Standbys; MST ends it";

static const u8 sShot_Title_PG32MaskTollTest[] APPEND_RODATA = "PG32 Mask of Dispel test with the AI's Toll";

static const u8 sShot_Title_PG32MaskChainEnergy[] APPEND_RODATA = "PG32 Mask of Dispel test, the AI's CHAIN_ENERGY";
static const u8 sShot_Title_PG32MaskBurningLand[] APPEND_RODATA = "PG32 Mask of Dispel test, the AI's BURNING_LAND";

static const u8 sShot_Title_PG32MaskMoraleAiTrap[] APPEND_RODATA = "PG32 Mask of Dispel test, the AI holds a Trap";

static const u8 sShot_Title_PG32MaskOwnTargetControl[] APPEND_RODATA = "PG32 Mask of Dispel control: your Morale Boost, no Mask";
static const u8 sShot_Title_PG32MaskOwnTarget[] APPEND_RODATA = "PG32 Mask of Dispel: your Morale Boost loses you 500 at each Standby; MST ends it";

static const u8 sShot_Title_PG32KaiserControl[] APPEND_RODATA = "PG32 Kaiser Colosseum control: the AI summons a second monster";
static const u8 sShot_Title_PG32Kaiser[] APPEND_RODATA = "PG32 Kaiser Colosseum: the AI cannot place a second monster";

static const u8 sShot_Title_PG32KaiserGaiaControl[] APPEND_RODATA = "PG32 Kaiser Colosseum control, Gaia: the AI summons";
static const u8 sShot_Title_PG32KaiserGaia[] APPEND_RODATA = "PG32 Kaiser Colosseum, Gaia: the AI cannot place a second monster";

static const u8 sShot_Title_PG32GroundCollapseControl[] APPEND_RODATA = "PG32 Ground Collapse control: the AI summons into its first empty zone";
static const u8 sShot_Title_PG32GroundCollapse[] APPEND_RODATA = "PG32 Ground Collapse: the AI never summons into the locked zone";
static const u8 sShot_Title_PG32AiMorale[] APPEND_RODATA = "PG32 AI face-up Morale Boost: the AI turn ends";
static const u8 sShot_Title_PG32AiKaiser[] APPEND_RODATA = "PG32 AI face-up Kaiser Colosseum: the AI turn ends";
static const u8 sShot_Title_PG32AiGroundCollapse[] APPEND_RODATA = "PG32 AI face-up Ground Collapse: the AI turn ends";
static const u8 sShot_Title_PG32AiMask[] APPEND_RODATA = "PG32 AI face-up Mask of Dispel: the AI turn ends";
static const u8 sShot_Title_PG32MakyuraCoffin[] APPEND_RODATA = "PG32 Makyura: the Coffin Seller is played face-up; the AI takes 300";
static const u8 sShot_Title_PG32MakyuraCoffinControl[] APPEND_RODATA = "PG32 control: Makyura and Dark Hole, no Coffin Seller";

static const u8 sShot_Title_PG33CatsEarAiTurn[] APPEND_RODATA = "PG33 Cat's Ear Tribe: the AI's turn, Blue-Eyes vs Cat's Ear Tribe";
static const u8 sShot_Title_PG33CostDown[] APPEND_RODATA = "PG33 Cost Down: Level 6 monster needs no Tribute";
static const u8 sShot_Title_PG34LayoutCapProbe[] APPEND_RODATA = "PG34 Layout cap probe: copy of Cost Down (layout 256)";

static const u8 sShot_Title_PG35MummyIgnition[] APPEND_RODATA = "PG35 Call of the Mummy: no monsters, summon a Zombie, once per turn";
static const u8 sShot_Title_PG35MummyMonsterControl[] APPEND_RODATA = "PG35 Call of the Mummy control: you control a monster, so it is refused";
static const u8 sShot_Title_PG35MummyAiTurn[] APPEND_RODATA = "PG35 Call of the Mummy: the AI's turn, a Zombie from its hand";

static const u8 sShot_Title_PG35MummyAiControl[] APPEND_RODATA = "PG35 Call of the Mummy AI control: Skull Servant only in the AI's hand";

static const u8 sShot_Title_PG36WallLegacyAi[] APPEND_RODATA = "PG36 Wall legacy baseline: AI Flame Swordsman attacks, Set Wall";
static const u8 sShot_Title_PG36WallLegacyControl[] APPEND_RODATA = "PG36 Wall legacy control: no Wall, direct attack";

static const u8 sShot_Title_PG36BlastLegacyAi[] APPEND_RODATA = "PG36 Blast legacy baseline: AI tribute summons Jinzo and attacks";
static const u8 sShot_Title_PG36BlastLegacyControl[] APPEND_RODATA = "PG36 Blast control: non-tribute attacker, no Blast";

static const u8 sShot_Title_PG36JinzoFaceUpAi[] APPEND_RODATA = "PG36 experiment: AI's face-up Jinzo attacks";

static const u8 sShot_Title_PG36BewdFaceUpAi[] APPEND_RODATA = "PG36 experiment: AI's face-up Blue-Eyes attacks";

static const u8 sShot_Title_PG36BlastTributeAi[] APPEND_RODATA = "PG36 experiment: AI tribute summons Blue-Eyes White Dragon";

static const u8 sShot_Title_PG37ArmedIgnitionYes[] APPEND_RODATA = "PG37 Armed Dragon LV5 ignition: discard 2000, destroy 1800";
static const u8 sShot_Title_PG37ArmedIgnitionRefused[] APPEND_RODATA = "PG37 Armed Dragon LV5 ignition refused: only stronger AI monsters";
static const u8 sShot_Title_PG37ArmedEndPhaseYes[] APPEND_RODATA = "PG37 Armed Dragon LV5 End Phase: battle kill then LV7 from Deck";
static const u8 sShot_Title_PG37ArmedEndPhaseControl[] APPEND_RODATA = "PG37 Armed Dragon LV5 End Phase control: no battle kill";
static const u8 sShot_Title_PG37HorusEndPhaseYes[] APPEND_RODATA = "PG37 Horus LV4 End Phase: battle kill then LV6 from Deck";
static const u8 sShot_Title_PG37HorusEndPhaseControl[] APPEND_RODATA = "PG37 Horus LV4 End Phase control: no battle kill";
static const u8 sShot_Title_PG37HorusChangeOfHeartRefused[] APPEND_RODATA = "PG37 Horus LV4 control refused: Change of Heart";
static const u8 sShot_Title_PG37HorusChangeOfHeartControl[] APPEND_RODATA = "PG37 Change of Heart control: takes Flame Swordsman";
static const u8 sShot_Title_PG37LeviaUmiYes[] APPEND_RODATA = "PG37 Levia: send Umi, destroy all other cards";
static const u8 sShot_Title_PG37LeviaNoUmiRefused[] APPEND_RODATA = "PG37 Levia refused: no Umi";
static const u8 sShot_Title_PG37MajuTribute[] APPEND_RODATA = "PG37 Maju Garzett: Tribute Summon with 1800 and 1200";
static const u8 sShot_Title_PG37MajuNoTributeControl[] APPEND_RODATA = "PG37 Maju Garzett control: no Tribute";

static const u8 sShot_Title_PG38CedWipeYes[] APPEND_RODATA = "PG38 CED wipe: AI-owned sent = 3, AI loses 900";
static const u8 sShot_Title_PG38CedWipeControl[] APPEND_RODATA = "PG38 CED wipe control: no CED";
static const u8 sShot_Title_PG38GilasaurusHandYes[] APPEND_RODATA = "PG38 Gilasaurus from hand: AI summons Flame Swordsman";
static const u8 sShot_Title_PG38GilasaurusNormalControl[] APPEND_RODATA = "PG38 Gilasaurus on field, no summon: no AI summon";

static const u8 sShot_Title_PG38CedLockYes[] APPEND_RODATA = "PG38 CED lock: GY ignition refused after CED";
static const u8 sShot_Title_PG38CedLockControl[] APPEND_RODATA = "PG38 CED lock control: GY ignition works";

static const u8 sShot_Title_PG38GilasaurusAiPrompt[] APPEND_RODATA = "PG38 Gilasaurus: the AI summons, the player is asked";

static const u8 sShot_Title_PG38GyProbeMezuki[] APPEND_RODATA = "PG38 GY ignition probe: Mezuki";

static const u8 sShot_Title_PG39DfYes[] APPEND_RODATA = "PG39 Dimension Fusion: both sides summon";
static const u8 sShot_Title_PG39DfControl[] APPEND_RODATA = "PG39 DF control: Pot of Greed, no summons";
static const u8 sShot_Title_PG39DfLowLp[] APPEND_RODATA = "PG39 DF LP gate: 1500 LP refused";
static const u8 sShot_Title_PG39MetaYes[] APPEND_RODATA = "PG39 Metamorphosis: Barox -> Flame Swordsman";
static const u8 sShot_Title_PG39MetaControl[] APPEND_RODATA = "PG39 Meta control: Pot of Greed, no tribute";
static const u8 sShot_Title_PG39MetaNoLevel[] APPEND_RODATA = "PG39 Meta no Level 4 Fusion: refused";

static const u8 sShot_Title_PG40DfYes[] APPEND_RODATA = "PG40 De-Fusion: materials summoned";
static const u8 sShot_Title_PG40DfControl[] APPEND_RODATA = "PG40 DF control: one material missing";
static const u8 sShot_Title_PG40MsYes[] APPEND_RODATA = "PG40 Magical Scientist: Gaia Attack";
static const u8 sShot_Title_PG40MsDefense[] APPEND_RODATA = "PG40 Magical Scientist: Gaia Defense";
static const u8 sShot_Title_PG40MsLowLp[] APPEND_RODATA = "PG40 MS LP gate: 900 LP refused";

static const u8 sShot_Title_PG40MsDirectControl[] APPEND_RODATA = "PG40 MS control: Gaia attacks directly";

static const u8 sShot_Title_PG40MsTurn2[] APPEND_RODATA = "PG40 MS turn 2: Gaia cannot attack directly";

static const u8 sShot_Title_PG41ExAi[] APPEND_RODATA = "PG41 AI Exchange: AI activates it";
static const u8 sShot_Title_PG41ExAiControl[] APPEND_RODATA = "PG41 AI Exchange control: no card";

static const u8 sShot_Title_PG41CothTiming[] APPEND_RODATA = "PG41 legacy CotH: response to AI attack";
static const u8 sShot_Title_PG41CothTimingControl[] APPEND_RODATA = "PG41 CotH timing control: no Call";

static const u8 sShot_Title_PG42FrYes[] APPEND_RODATA = "PG42 Forced Requisition: AI discards";
static const u8 sShot_Title_PG42FrControl[] APPEND_RODATA = "PG42 FR control: no trap";
static const u8 sShot_Title_PG42GeYes[] APPEND_RODATA = "PG42 Guardian Eatos: banish 2";
static const u8 sShot_Title_PG42GeControl[] APPEND_RODATA = "PG42 Guardian Eatos control: no Equip";
static const u8 sShot_Title_PG42DdvYes[] APPEND_RODATA = "PG42 Deck Destruction Virus: destroy and draw";
static const u8 sShot_Title_PG42DdvControl[] APPEND_RODATA = "PG42 DDV control: no Virus";

static const u8 sShot_Title_PG43IoEquipYes[] APPEND_RODATA = "PG43 IO: Morale Boost negated";
static const u8 sShot_Title_PG43IoEquipCtl[] APPEND_RODATA = "PG43 IO control: Morale Boost gives LP";
static const u8 sShot_Title_PG43IoDhYes[] APPEND_RODATA = "PG43 IO: Dark Hole negated";
static const u8 sShot_Title_PG43IoDhCtl[] APPEND_RODATA = "PG43 IO control: Dark Hole destroys";
static const u8 sShot_Title_PG43IoAiYes[] APPEND_RODATA = "PG43 IO: AI Set responds";
static const u8 sShot_Title_PG43IoAiCtl[] APPEND_RODATA = "PG43 IO control: AI row empty";
static const u8 sShot_Title_PG43IoStbYes[] APPEND_RODATA = "PG43 IO Standby: pay 700";
static const u8 sShot_Title_PG43IoStbCtl[] APPEND_RODATA = "PG43 IO Standby control";
static const u8 sShot_Title_PG43IoPoorYes[] APPEND_RODATA = "PG43 IO Standby: destroyed at 500 LP";
static const u8 sShot_Title_PG43IoPoorCtl[] APPEND_RODATA = "PG43 IO control: 500 LP, no card";
static const u8 sShot_Title_PG43IoAiTurnYes[] APPEND_RODATA = "PG43 IO: AI pays at its Standby";
static const u8 sShot_Title_PG43IoAiTurnCtl[] APPEND_RODATA = "PG43 IO control: AI does not pay";

static const u8 sShot_Title_PG44PdSearchYes[] APPEND_RODATA = "PG44 Pandemonium: search prompt";
static const u8 sShot_Title_PG44PdSearchCtl[] APPEND_RODATA = "PG44 Pandemonium control: no search";
static const u8 sShot_Title_PG44PdBattleYes[] APPEND_RODATA = "PG44 Pandemonium: battle, no prompt";
static const u8 sShot_Title_PG44PdBattleCtl[] APPEND_RODATA = "PG44 Pandemonium battle control";
static const u8 sShot_Title_PG44DsCopy[] APPEND_RODATA = "PG44 Double Spell: copies Dark Hole";
static const u8 sShot_Title_PG44DsCtl[] APPEND_RODATA = "PG44 Double Spell control";

static const u8 sShot_Title_PG44PdAiDh[] APPEND_RODATA = "PG44 Pandemonium: the AI's Dark Hole";

static const u8 sShot_Title_PG44PdAiDhCtl[] APPEND_RODATA = "PG44 Pandemonium control: AI Dark Hole, no search";

static const u8 sShot_Title_PG44PdActYes[] APPEND_RODATA = "PG44 Pandemonium: activate over Umi";
static const u8 sShot_Title_PG44PdActCtl[] APPEND_RODATA = "PG44 Pandemonium control: Umi stays";

static const u8 sShot_Title_PG44PdNoField[] APPEND_RODATA = "PG44 Pandemonium: no other Field Spell";

static const u8 sShot_Title_E1DedYes[] APPEND_RODATA = "E1 Dedication: DMoC summoned";
static const u8 sShot_Title_E1DedCtl[] APPEND_RODATA = "E1 Dedication control: no spell";
static const u8 sShot_Title_E1DivYes[] APPEND_RODATA = "E1 Divine Sanctuary: Fairy battle damage 0";
static const u8 sShot_Title_E1DivCtl[] APPEND_RODATA = "E1 Divine Sanctuary control: 1000 damage";
static const u8 sShot_Title_E1VoltYes[] APPEND_RODATA = "E1 Voltic: banished HERO summoned";
static const u8 sShot_Title_E1VoltCtl[] APPEND_RODATA = "E1 Voltic control: Kuriboh attacks";
static const u8 sShot_Title_E1GkYes[] APPEND_RODATA = "E1 Gravekeeper's Commandant: search";
static const u8 sShot_Title_E1GkCtl[] APPEND_RODATA = "E1 Gravekeeper's Commandant control";
static const u8 sShot_Title_E1HecYes[] APPEND_RODATA = "E1 Hecatrice: search Valhalla";
static const u8 sShot_Title_E1HecCtl[] APPEND_RODATA = "E1 Hecatrice control";
static const u8 sShot_Title_E1HeraldYes[] APPEND_RODATA = "E1 Herald of Creation: add Level 7";
static const u8 sShot_Title_E1HeraldCtl[] APPEND_RODATA = "E1 Herald of Creation control";

static const u8 sShot_Title_E2ScarYes[] APPEND_RODATA = "E2 Neo-Spacian Flare Scarab: 2 AI Spell/Trap";
static const u8 sShot_Title_E2ScarCtl[] APPEND_RODATA = "E2 Scarab control: no AI Spell/Trap";
static const u8 sShot_Title_E2SolYes[] APPEND_RODATA = "E2 Solar Recharge: Lightsworn discarded";
static const u8 sShot_Title_E2SolCtl[] APPEND_RODATA = "E2 Solar Recharge control: no Lightsworn";
static const u8 sShot_Title_E2TerYes[] APPEND_RODATA = "E2 Terraforming: Field Spell added";
static const u8 sShot_Title_E2TerCtl[] APPEND_RODATA = "E2 Terraforming control: no card";
static const u8 sShot_Title_E2TraYes[] APPEND_RODATA = "E2 Trade-In: Level 8 discarded";
static const u8 sShot_Title_E2TraCtl[] APPEND_RODATA = "E2 Trade-In control: Level 7 only";
static const u8 sShot_Title_E2ValYes[] APPEND_RODATA = "E2 Valhalla: Fairy summoned";
static const u8 sShot_Title_E2ValCtl[] APPEND_RODATA = "E2 Valhalla control: monster on field";
static const u8 sShot_Title_E2WatYes[] APPEND_RODATA = "E2 Waterhazard: WATER summoned";
static const u8 sShot_Title_E2WatCtl[] APPEND_RODATA = "E2 Waterhazard control: monster on field";
static const u8 sShot_Title_E2WetYes[] APPEND_RODATA = "E2 Wetlands: Penguin Soldier 1950 ATK";
static const u8 sShot_Title_E2WetNeg[] APPEND_RODATA = "E2 Wetlands: Kuriboh gets no bonus";
static const u8 sShot_Title_E2ValAi[] APPEND_RODATA = "E2 Valhalla: AI summons Dark Witch";
static const u8 sShot_Title_E2ValAiCtl[] APPEND_RODATA = "E2 Valhalla control: AI keeps Dark Witch";
static const u8 sShot_Title_E2WetCtl[] APPEND_RODATA = "E2 Wetlands control: Penguin Soldier 750 ATK";
static const u8 sShot_Title_E2GilYes[] APPEND_RODATA = "E2 Spined Gillman: Gillman 1700 ATK";
static const u8 sShot_Title_E2GilCtl[] APPEND_RODATA = "E2 Gillman control: Grappler 1300 ATK";
static const u8 sShot_Title_E2WetAct[] APPEND_RODATA = "E2 Wetlands: activation destroys Forest";
static const u8 sShot_Title_E2WetActCtl[] APPEND_RODATA = "E2 Wetlands control: Forest stays";

static const u8 sShot_Title_GB1LaqYes[] APPEND_RODATA = "GB1 Laquari: tag-out prompt, Yes";
static const u8 sShot_Title_GB1LaqCtl[] APPEND_RODATA = "GB1 Laquari control: no attack, no prompt";
static const u8 sShot_Title_GB1LaqNo[] APPEND_RODATA = "GB1 Laquari: tag-out prompt, No";
static const u8 sShot_Title_GB1MurYes[] APPEND_RODATA = "GB1 Murmillo: on-summon destroy after the tag-out";
static const u8 sShot_Title_GB1BesYes[] APPEND_RODATA = "GB1 Bestiari: on-summon destroy after the tag-out";
static const u8 sShot_Title_GB1EqYes[] APPEND_RODATA = "GB1 Equeste: add a GB from the Graveyard after the tag-out";
static const u8 sShot_Title_GB1AiLaq[] APPEND_RODATA = "GB1 AI Laquari: tag-out on its own turn";
static const u8 sShot_Title_GB1HopCtl[] APPEND_RODATA = "GB1 Hoplomus: stat control, no summon";

static const u8 sShot_Title_GB2RetYes[] APPEND_RODATA = "GB2 Retiari: on-summon banish after the tag-out";
static const u8 sShot_Title_GB2RetCtl[] APPEND_RODATA = "GB2 Retiari control: no GB summon, no banish";
static const u8 sShot_Title_GB2SagYes[] APPEND_RODATA = "GB2 Sagittarii: discard a GB, draw 2 after the tag-out";
static const u8 sShot_Title_GB2SagCtl[] APPEND_RODATA = "GB2 Sagittarii control: no GB summon, no discard";
static const u8 sShot_Title_GB2DimYes[] APPEND_RODATA = "GB2 Dimacari: two attacks after a GB summon";
static const u8 sShot_Title_GB2DimCtl[] APPEND_RODATA = "GB2 Dimacari control: one attack when placed by the layout";
static const u8 sShot_Title_GB2TygYes[] APPEND_RODATA = "GB2 Tygerius: discard a GB, search a GB monster after the tag-out";
static const u8 sShot_Title_GB2SecYes[] APPEND_RODATA = "GB2 Secutor: tag-out into 2 after the GB summon";
static const u8 sShot_Title_GB2AlxCtl[] APPEND_RODATA = "GB2 Alexander control: Dark Hole destroys it when not Special Summoned";
static const u8 sShot_Title_GB2AlxYes[] APPEND_RODATA = "GB2 Alexander: spell immune after a GB summon";
static const u8 sShot_Title_GB2TorYes[] APPEND_RODATA = "GB2 Torax: return and draw 1 after a GB summon";
static const u8 sShot_Title_GB2TorCtl[] APPEND_RODATA = "GB2 Torax control: no GB summon, no draw";
static const u8 sShot_Title_BUG1PlainSummonYes[] APPEND_RODATA = "BUG1 plain Special Summon: Flame Swordsman attacks once";
static const u8 sShot_Title_BUG1PlainSummonCtl[] APPEND_RODATA = "BUG1 control: layout-placed Flame Swordsman attacks once";
static const u8 sShot_Title_B1LanceYes[] APPEND_RODATA = "B1 Forbidden Lance: Kuriboh ATK 0 until the End Phase, bound to Spell immunity (layout 389)";
static const u8 sShot_Title_B1LanceCtl[] APPEND_RODATA = "B1 Lance control: Mystical Space Typhoon in hand, Kuriboh untouched (layout 390)";
static const u8 sShot_Title_B1MedYes[] APPEND_RODATA = "B1 Medusa: discard 1, the AI Kuriboh ATK 0 and position locked (layout 391)";
static const u8 sShot_Title_B1MedCtl[] APPEND_RODATA = "B1 Medusa control: no Medusa, Kuriboh untouched (layout 392)";
static const u8 sShot_Title_B1VipYes[] APPEND_RODATA = "B1 Viper: Normal Summon takes the 0-ATK AI Kuriboh (layout 393)";
static const u8 sShot_Title_B1VipCtl[] APPEND_RODATA = "B1 Viper control: Kuriboh at ATK 300 is not a target (layout 394)";
static const u8 sShot_Title_B1AgsYes[] APPEND_RODATA = "B1 Ancient Gear Soldier: the attack locks the AI Mirror Force (layout 395)";
static const u8 sShot_Title_B1AgsCtl[] APPEND_RODATA = "B1 Soldier control: a Flame Swordsman attack is Mirror Forced (layout 396)";
static const u8 sShot_Title_B1HydYes[] APPEND_RODATA = "B1 Hydra: Synchro Summon destroys the two 0-ATK AI monsters and draws 2 (layout 397)";
static const u8 sShot_Title_B1HydCtl[] APPEND_RODATA = "B1 Hydra control: Synchro Summon with no 0-ATK AI monster destroys nothing (layout 398)";
static const u8 sShot_Title_B2CanYes[] APPEND_RODATA = "B2 Cananga: LP 8000 vs 6000, the AI Flame Swordsman loses 500 ATK and DEF (layout 399)";
static const u8 sShot_Title_B2CanCtl[] APPEND_RODATA = "B2 Cananga control: LP 6000 vs 8000 (not higher), the AI Flame Swordsman keeps 1800 / 1600 (layout 400)";
static const u8 sShot_Title_B2CanLpYes[] APPEND_RODATA = "B2 Cananga LP gain: Spell Absorption (+500) returns the AI Mystical Space Typhoon to its hand (layout 401)";
static const u8 sShot_Title_B2CanLpCtl[] APPEND_RODATA = "B2 Cananga LP gain control: no Cananga, Spell Absorption gains 500 and the AI Spell stays (layout 402)";
static const u8 sShot_Title_B2BergLpYes[] APPEND_RODATA = "B2 Bergamot LP gain: Spell Absorption (+500) gives Bergamot +1000 ATK and DEF until the AI turn ends (layout 403)";
static const u8 sShot_Title_B2BergLpCtl[] APPEND_RODATA = "B2 Bergamot LP gain control: no Bergamot, Spell Absorption gives no +1000 (layout 404)";
static const u8 sShot_Title_B2PierceYes[] APPEND_RODATA = "B2 Bergamot piercing: the Plant attacks the AI Kuriboh (DEF 200) with LP higher, 2200 damage (layout 405)";
static const u8 sShot_Title_B2PierceCtl[] APPEND_RODATA = "B2 Bergamot piercing control: LP not higher, the Kuriboh takes the attack and no damage (layout 406)";
static const u8 sShot_Title_B3FlareYes[] APPEND_RODATA = "B3 Flare Neos (layout 407)";
static const u8 sShot_Title_B3FlareCtl[] APPEND_RODATA = "B3 Flare Neos control (layout 408)";
static const u8 sShot_Title_B3AirYes[] APPEND_RODATA = "B3 Air Neos (layout 409)";
static const u8 sShot_Title_B3AirCtl[] APPEND_RODATA = "B3 Air Neos control, LP lower, no Air Neos (layout 410)";
static const u8 sShot_Title_B3AirHigherCtl[] APPEND_RODATA = "B3 Air Neos control, LP higher (layout 411)";
static const u8 sShot_Title_B3ThunderYes[] APPEND_RODATA = "B3 Thunder End Dragon (layout 412)";
static const u8 sShot_Title_B3ThunderCtl[] APPEND_RODATA = "B3 Thunder End Dragon control, no Xyz Material (layout 413)";
/* INF2 BEGIN (layouts 414+) */
static const u8 sShot_Title_INF2HeatYes[] APPEND_RODATA = "INF2 Heated Heart (layout 414)";
static const u8 sShot_Title_INF2HeatCtl[] APPEND_RODATA = "INF2 Heated Heart control, no card in hand (layout 415)";
/* INF3 BEGIN (layouts 416+) */
static const u8 sShot_Title_INF3TigerYes[] APPEND_RODATA = "INF3 Test Tiger (layout 416)";
static const u8 sShot_Title_INF3TigerCtl[] APPEND_RODATA = "INF3 Test Tiger control (layout 417)";
static const u8 sShot_Title_INF3GrepherYes[] APPEND_RODATA = "INF3 Dark Grepher (layout 418)";
static const u8 sShot_Title_INF3GrepherCtl[] APPEND_RODATA = "INF3 Dark Grepher control (layout 419)";
static const u8 sShot_Title_INF3ContactYes[] APPEND_RODATA = "INF3 Convert Contact (layout 420)";
static const u8 sShot_Title_INF3ContactCtl[] APPEND_RODATA = "INF3 Convert Contact control (layout 421)";
static const u8 sShot_Title_INF3SeraphimYes[] APPEND_RODATA = "INF3 Seraphim Blaster (layout 422)";
static const u8 sShot_Title_INF3SeraphimCtl[] APPEND_RODATA = "INF3 Seraphim Blaster control (layout 423)";
static const u8 sShot_Title_INF3ShatielYes[] APPEND_RODATA = "INF3 Shatiel (layout 424)";
static const u8 sShot_Title_INF3ShatielCtl[] APPEND_RODATA = "INF3 Shatiel control (layout 425)";
static const u8 sShot_Title_INF3AForcesYes[] APPEND_RODATA = "INF3 The A. Forces (layout 426)";
static const u8 sShot_Title_INF3AForcesCtl[] APPEND_RODATA = "INF3 The A. Forces control (layout 427)";
static const u8 sShot_Title_INF3ViperYes[] APPEND_RODATA = "INF3 Viper's Rebirth (layout 428)";
static const u8 sShot_Title_INF3ViperCtl[] APPEND_RODATA = "INF3 Viper's Rebirth control (layout 429)";
/* INF4 BEGIN (layouts 430+) */
static const u8 sShot_Title_INF4GillStaleYes[] APPEND_RODATA = "INF4 Gillman stale (layout 430)";
static const u8 sShot_Title_INF4GillStaleCtl[] APPEND_RODATA = "INF4 Gillman stale control (layout 431)";
static const u8 sShot_Title_INF4SkillDrainGillYes[] APPEND_RODATA = "INF4 Skill Drain vs Gillman (layout 432)";
static const u8 sShot_Title_INF4SkillDrainGadgetYes[] APPEND_RODATA = "INF4 Skill Drain vs Green Gadget summon (layout 433)";
static const u8 sShot_Title_INF4GadgetCtl[] APPEND_RODATA = "INF4 Green Gadget summon control (layout 434)";
static const u8 sShot_Title_INF4ArmaYes[] APPEND_RODATA = "INF4 Armageddon Knight (layout 435)";
static const u8 sShot_Title_INF4ArmaCtl[] APPEND_RODATA = "INF4 Armageddon Knight control (layout 436)";
static const u8 sShot_Title_INF4IofielYes[] APPEND_RODATA = "INF4 Iofiel (layout 437)";
static const u8 sShot_Title_INF4IofielCtl[] APPEND_RODATA = "INF4 Iofiel control (layout 438)";
static const u8 sShot_Title_INF4SeraphimYes[] APPEND_RODATA = "INF4 Seraphim Blaster battle (layout 439)";
static const u8 sShot_Title_INF4SeraphimCtl[] APPEND_RODATA = "INF4 Seraphim Blaster control (layout 440)";
static const u8 sShot_Title_INF4ShatielYes[] APPEND_RODATA = "INF4 Shatiel battle (layout 441)";
static const u8 sShot_Title_INF4ShatielCtl[] APPEND_RODATA = "INF4 Shatiel control (layout 442)";
static const u8 sShot_Title_INF4AForcesYes[] APPEND_RODATA = "INF4 The A. Forces (layout 443)";
static const u8 sShot_Title_INF4AForcesCtl[] APPEND_RODATA = "INF4 The A. Forces control (layout 444)";
static const u8 sShot_Title_INF4SeraphimBoth[] APPEND_RODATA = "INF4 Seraphim Blaster both sides (layout 445)";
static const u8 sShot_Title_INF4IofielNoFairy[] APPEND_RODATA = "INF4 Iofiel, no Level 1 Fairy (layout 446)";

/* INF5 BEGIN (layouts 447+) */
static const u8 sShot_Title_INF5PotYes[] APPEND_RODATA = "INF5 Pot of Avarice (layout 447)";
static const u8 sShot_Title_INF5PotCtl[] APPEND_RODATA = "INF5 Pot of Avarice control (layout 448)";
static const u8 sShot_Title_INF5PotNecro[] APPEND_RODATA = "INF5 Pot of Avarice under Necrovalley (layout 449)";

/* INF6 BEGIN (layouts 450+) */
static const u8 sShot_Title_INF6HeatYes[] APPEND_RODATA = "INF6 Heat stat (layout 450)";
static const u8 sShot_Title_INF6HeatCtl[] APPEND_RODATA = "INF6 Heat control (layout 451)";
static const u8 sShot_Title_INF6GoldenYes[] APPEND_RODATA = "INF6 Golden Homunculus (layout 452)";
static const u8 sShot_Title_INF6GoldenCtl[] APPEND_RODATA = "INF6 Golden Homunculus control (layout 453)";
static const u8 sShot_Title_INF6HeliosYes[] APPEND_RODATA = "INF6 Helios (layout 454)";
static const u8 sShot_Title_INF6HeliosCtl[] APPEND_RODATA = "INF6 Helios control (layout 455)";
/* INF6 END */
/* INF7 BEGIN (layouts 456+) */
static const u8 sShot_Title_INF7VictoriaYes[] APPEND_RODATA = "INF7 Victoria IGNITION";
static const u8 sShot_Title_INF7VictoriaCtl[] APPEND_RODATA = "INF7 Victoria control";
static const u8 sShot_Title_INF7SubstitoadYes[] APPEND_RODATA = "INF7 Substitoad IGNITION";
static const u8 sShot_Title_INF7SubstitoadCtl[] APPEND_RODATA = "INF7 Substitoad control";
static const u8 sShot_Title_INF7SubstitoadBattleYes[] APPEND_RODATA = "INF7 Substitoad battle";
static const u8 sShot_Title_INF7SubstitoadBattleCtl[] APPEND_RODATA = "INF7 Substitoad battle control";
static const u8 sShot_Title_INF7BraveNeosScanYes[] APPEND_RODATA = "INF7 DEFERRED (legacy) Brave Neos scan";
static const u8 sShot_Title_INF7BraveNeosScanCtl[] APPEND_RODATA = "INF7 DEFERRED (legacy) Brave Neos scan control";
static const u8 sShot_Title_INF7BraveNeosSearchYes[] APPEND_RODATA = "INF7 DEFERRED (legacy) Brave Neos search";
static const u8 sShot_Title_INF7BraveNeosSearchCtl[] APPEND_RODATA = "INF7 DEFERRED (legacy) Brave Neos search control";
static const u8 sShot_Title_INF7ScytheYes[] APPEND_RODATA = "INF7 Reaper Scythe equip";
static const u8 sShot_Title_INF7ScytheCtl[] APPEND_RODATA = "INF7 Reaper Scythe control";
static const u8 sShot_Title_INF7ScytheIgnitionYes[] APPEND_RODATA = "INF7 Guardian Dreadscythe IGNITION";
static const u8 sShot_Title_INF7InstantFusionYes[] APPEND_RODATA = "INF7 DEFERRED (legacy) Instant Fusion";
static const u8 sShot_Title_INF7InstantFusionCtl[] APPEND_RODATA = "INF7 DEFERRED (legacy) Instant Fusion control";
static const u8 sShot_Title_INF7SummonerYes[] APPEND_RODATA = "INF7 DEFERRED (no row) Summoner of Illusions FLIP";
static const u8 sShot_Title_INF7SummonerCtl[] APPEND_RODATA = "INF7 DEFERRED (no row) Summoner of Illusions control";
static const u8 sShot_Title_INF7VictoriaAi[] APPEND_RODATA = "INF7 Victoria AI path";
static const u8 sShot_Title_INF7VictoriaGrantYes[] APPEND_RODATA = "INF7 Victoria grant";
static const u8 sShot_Title_INF7VictoriaGrantVictoria[] APPEND_RODATA = "INF7 Victoria grant, Victoria as target";
static const u8 sShot_Title_INF7VictoriaGrantCtl[] APPEND_RODATA = "INF7 Victoria grant control";
/* INF7 END */
/* INF8 BEGIN (layouts 477+) */
static const u8 sShot_Title_INF8BraveNeosScanYes[] APPEND_RODATA = "INF8 Brave Neos scan";
static const u8 sShot_Title_INF8BraveNeosScanCtl[] APPEND_RODATA = "INF8 Brave Neos scan control";
static const u8 sShot_Title_INF8AirNeosReturnCtl[] APPEND_RODATA = "INF8 contact return control";
static const u8 sShot_Title_INF8BraveNeosSearchYes[] APPEND_RODATA = "INF8 Brave Neos battle search";
static const u8 sShot_Title_INF8BraveNeosSearchCtl[] APPEND_RODATA = "INF8 Brave Neos battle search control";
static const u8 sShot_Title_INF8AHeroLivesYes[] APPEND_RODATA = "INF8 A Hero Lives";
static const u8 sShot_Title_INF8AHeroLivesFaceUpCtl[] APPEND_RODATA = "INF8 A Hero Lives control";
static const u8 sShot_Title_INF8AHeroLivesSetCtl[] APPEND_RODATA = "INF8 A Hero Lives Set control";
static const u8 sShot_Title_INF8MarinerDirectYes[] APPEND_RODATA = "INF8 Elemental HERO Mariner direct attack";
static const u8 sShot_Title_INF8MarinerDirectCtl[] APPEND_RODATA = "INF8 Elemental HERO Mariner control";
static const u8 sShot_Title_INF8BootUpGadgetYes[] APPEND_RODATA = "INF8 Boot Up Soldier Dread Dynamo";
static const u8 sShot_Title_INF8BootUpGadgetCtl[] APPEND_RODATA = "INF8 Boot Up Soldier control";
static const u8 sShot_Title_INF8BootUpAloneCtl[] APPEND_RODATA = "INF8 Boot Up Soldier alone";
/* INF8 END */

/* INF9 BEGIN (layouts 490+) */
static const u8 sShot_Title_INF9AtlanteanYes[] APPEND_RODATA = "INF9 Atlantean Attack Squad (layout 490)";
static const u8 sShot_Title_INF9AtlanteanCtl[] APPEND_RODATA = "INF9 Atlantean Attack Squad control (layout 491)";
static const u8 sShot_Title_INF9BindYes[] APPEND_RODATA = "INF9 Morphtronic Bind (layout 492)";
static const u8 sShot_Title_INF9BindCtl[] APPEND_RODATA = "INF9 Morphtronic Bind control (layout 493)";
static const u8 sShot_Title_INF9CaptainHandYes[] APPEND_RODATA = "INF9 Captain Gold hand (layout 494)";
static const u8 sShot_Title_INF9CaptainHandCtl[] APPEND_RODATA = "INF9 Captain Gold hand control (layout 495)";
static const u8 sShot_Title_INF9CaptainFieldYes[] APPEND_RODATA = "INF9 Captain Gold field destroy (layout 496)";
static const u8 sShot_Title_INF9CaptainFieldCtl[] APPEND_RODATA = "INF9 Captain Gold field control (layout 497)";
static const u8 sShot_Title_INF9CaptainSetCtl[] APPEND_RODATA = "INF9 Captain Gold Set control (layout 498)";
static const u8 sShot_Title_INF9CyberneticYes[] APPEND_RODATA = "INF9 Cybernetic Magician (layout 499)";
static const u8 sShot_Title_INF9CyberneticCtl[] APPEND_RODATA = "INF9 Cybernetic Magician control (layout 500)";
static const u8 sShot_Title_INF9MorayYes[] APPEND_RODATA = "INF9 Moray of Greed (layout 501)";
static const u8 sShot_Title_INF9MorayCtl[] APPEND_RODATA = "INF9 Moray of Greed control (layout 502)";
/* INF9 END */
/* INF10 BEGIN (layouts 503+) */
static const u8 sShot_Title_INF10AdustedSearchYes[] APPEND_RODATA = "INF10 Adusted Gold search (layout 503)";
static const u8 sShot_Title_INF10AdustedSearchCtl[] APPEND_RODATA = "INF10 Adusted Gold search control (layout 504)";
static const u8 sShot_Title_INF10AdustedAtkNoFusion[] APPEND_RODATA = "INF10 Adusted Gold attack, no Fusion (layout 505)";
static const u8 sShot_Title_INF10AdustedAtkFusion[] APPEND_RODATA = "INF10 Adusted Gold attack, with Fusion (layout 506)";
static const u8 sShot_Title_INF10BackfireBattleYes[] APPEND_RODATA = "INF10 Backfire, battle destroy (layout 507)";
static const u8 sShot_Title_INF10BackfireTributeCtl[] APPEND_RODATA = "INF10 Backfire tribute control (layout 508)";
static const u8 sShot_Title_INF10BackfireAiFireCtl[] APPEND_RODATA = "INF10 Backfire AI FIRE control (layout 509)";
static const u8 sShot_Title_INF10SnakeWhistleYes[] APPEND_RODATA = "INF10 Snake Whistle (layout 510)";
static const u8 sShot_Title_INF10SnakeWhistleAiCtl[] APPEND_RODATA = "INF10 Snake Whistle AI Reptile control (layout 511)";
static const u8 sShot_Title_INF10SnakeWhistleTributeCtl[] APPEND_RODATA = "INF10 Snake Whistle tribute control (layout 512)";
static const u8 sShot_Title_INF10NobleDefenderYes[] APPEND_RODATA = "INF10 Gravekeeper's Nobleman defender (layout 513)";
static const u8 sShot_Title_INF10NobleAttackerCtl[] APPEND_RODATA = "INF10 Gravekeeper's Nobleman attacker (layout 514)";
/* INF10 END */
/* INF11 BEGIN (layouts 515+) */
static const u8 sShot_Title_INF11BackfireSetCtl[] APPEND_RODATA = "INF11 Backfire Set control (layout 515)";
static const u8 sShot_Title_INF11SnakeWhistleFsCtl[] APPEND_RODATA = "INF11 Snake Whistle non-Reptile control (layout 516)";
static const u8 sShot_Title_INF11BackfireFlip[] APPEND_RODATA = "INF11 Backfire Set flip (layout 517)";
/* INF11 END */
/* INF12 BEGIN (layouts 518+) */
static const u8 sShot_Title_INF12PoisonYes[] APPEND_RODATA = "INF12 Poison of the Old Man, human 1st effect (layout 518)";
static const u8 sShot_Title_INF12PoisonSecond[] APPEND_RODATA = "INF12 Poison of the Old Man, human 2nd effect (layout 519)";
static const u8 sShot_Title_INF12PoisonCtl[] APPEND_RODATA = "INF12 Poison of the Old Man no-activation control (layout 520)";
static const u8 sShot_Title_INF12PoisonAi[] APPEND_RODATA = "INF12 Poison of the Old Man, AI turn (layout 521)";
static const u8 sShot_Title_INF12NobleFaceUpDef[] APPEND_RODATA = "INF12 Nobleman face-up Defense vs Dragon (layout 522)";
static const u8 sShot_Title_INF12KuribohSetDef[] APPEND_RODATA = "INF12 Kuriboh face-down Defense vs Dragon (layout 523)";
static const u8 sShot_Title_INF12NobleAtkPos[] APPEND_RODATA = "INF12 Nobleman Attack Position vs Dragon (layout 524)";
/* INF12 END */
/* INF13 BEGIN (layouts 525+) */
static const u8 sShot_Title_INF13NobleDefYes[] APPEND_RODATA = "INF13 Gravekeeper's Nobleman defender, Yes (layout 525)";
static const u8 sShot_Title_INF13NobleDefNo[] APPEND_RODATA = "INF13 Gravekeeper's Nobleman defender, No (layout 526)";
static const u8 sShot_Title_INF13NobleAttackerCtl[] APPEND_RODATA = "INF13 Gravekeeper's Nobleman attacker control (layout 527)";
static const u8 sShot_Title_INF13NobleNonGkCtl[] APPEND_RODATA = "INF13 Gravekeeper's Nobleman non-Gravekeeper defender control (layout 528)";
static const u8 sShot_Title_INF13OverflowYes[] APPEND_RODATA = "INF13 Overflowing Treasure, both hands (layout 529)";
static const u8 sShot_Title_INF13OverflowOurOnly[] APPEND_RODATA = "INF13 Overflowing Treasure, our hand only (layout 530)";
static const u8 sShot_Title_INF13OverflowAiOnly[] APPEND_RODATA = "INF13 Overflowing Treasure, AI hand only (layout 531)";
static const u8 sShot_Title_INF13OverflowFaceDown[] APPEND_RODATA = "INF13 Overflowing Treasure, face-down monster (layout 532)";
static const u8 sShot_Title_INF13OverflowNoTarget[] APPEND_RODATA = "INF13 Overflowing Treasure, no monster control (layout 533)";
static const u8 sShot_Title_INF13OverflowAi[] APPEND_RODATA = "INF13 Overflowing Treasure, AI activates (layout 534)";
/* INF13 END */
/* INF14 BEGIN (layouts 535+) */
static const u8 sShot_Title_INF14DestinyDrawYes[] APPEND_RODATA = "INF14 Destiny Draw, two Destiny HERO in hand (layout 535)";
static const u8 sShot_Title_INF14DestinyDrawCtl[] APPEND_RODATA = "INF14 Destiny Draw, no Destiny HERO control (layout 536)";
static const u8 sShot_Title_INF14DunkerYes[] APPEND_RODATA = "INF14 Destiny HERO - Dunker, one Destiny HERO in hand (layout 537)";
static const u8 sShot_Title_INF14DunkerOnce[] APPEND_RODATA = "INF14 Destiny HERO - Dunker, once per turn (layout 538)";
static const u8 sShot_Title_INF14LaserYes[] APPEND_RODATA = "INF14 Cyber Laser Dragon, Blue-Eyes White Dragon target (layout 539)";
static const u8 sShot_Title_INF14LaserCtl[] APPEND_RODATA = "INF14 Cyber Laser Dragon, no monster target control (layout 540)";
static const u8 sShot_Title_INF14SteleNecro[] APPEND_RODATA = "INF14 Gravekeeper's Stele under Necrovalley (layout 541)";
static const u8 sShot_Title_INF14SalvageNecroCtl[] APPEND_RODATA = "INF14 Salvage under Necrovalley control (layout 542)";
static const u8 sShot_Title_INF14OilSameName[] APPEND_RODATA = "INF14 Oil, two copies of one name (layout 543)";
static const u8 sShot_Title_INF14OilDistinct[] APPEND_RODATA = "INF14 Oil, two different names control (layout 544)";
static const u8 sShot_Title_INF14OilMenu[] APPEND_RODATA = "INF14 Oil, second menu excludes the picked name (layout 545)";
static const u8 sShot_Title_INF14SalvageNoNecro[] APPEND_RODATA = "INF14 Salvage without Necrovalley control (layout 546)";
static const u8 sShot_Title_INF14LaserOnce[] APPEND_RODATA = "INF14 Cyber Laser Dragon once per turn (layout 547)";
static const u8 sShot_Title_INF14OilNecroRefused[] APPEND_RODATA = "INF14 Oil under Necrovalley, refused (layout 548)";
static const u8 sShot_Title_INF14OilFullHand[] APPEND_RODATA = "INF14 Oil with a full hand, refused (layout 549)";
static const u8 sShot_Title_INF14OilFourHandCtl[] APPEND_RODATA = "INF14 Oil with one empty hand slot control (layout 550)";
static const u8 sShot_Title_INF14EmergencyCallRoom[] APPEND_RODATA = "INF14 E - Emergency Call with room, Blaze Man added (layout 551)";
static const u8 sShot_Title_INF14EmergencyCallFullHand[] APPEND_RODATA = "INF14 E - Emergency Call with a full hand, nothing lost (layout 552)";
/* INF14 END */
static const u8 sShot_Title_INF16PFLowBlocked[] APPEND_RODATA = "INF16 Power Filter refuses a 900 ATK Silver's Cry target (layout 553)";
static const u8 sShot_Title_INF16SCLowCtl[] APPEND_RODATA = "INF16 Silver's Cry, no Power Filter, 900 ATK summoned (layout 554)";
static const u8 sShot_Title_INF16PFHighAllowed[] APPEND_RODATA = "INF16 Power Filter allows a 1200 ATK Silver's Cry target (layout 555)";
static const u8 sShot_Title_INF16PFMixedGY[] APPEND_RODATA = "INF16 Power Filter, 900 and 1200 targets in the GY (layout 556)";
static const u8 sShot_Title_INF16ShamanCount2[] APPEND_RODATA = "INF16 Amazoness Shamanism, 2 destroyed, 2 summoned (layout 557)";
static const u8 sShot_Title_INF16ShamanFewer[] APPEND_RODATA = "INF16 Amazoness Shamanism, 2 destroyed, 1 summoned (layout 558)";
static const u8 sShot_Title_INF16ShamanNoCandidate[] APPEND_RODATA = "INF16 Amazoness Shamanism, 2 destroyed, none summoned (layout 559)";
static const u8 sShot_Title_INF16ShamanNoTargetCtl[] APPEND_RODATA = "INF16 Amazoness Shamanism, no face-up Amazoness, refused (layout 560)";
static const u8 sShot_Title_INF16SniperSoulTakerBlocked[] APPEND_RODATA = "INF16 Soul Taker cannot destroy the Infernal Sniper (layout 561)";
static const u8 sShot_Title_INF16SoulTakerKuribohCtl[] APPEND_RODATA = "INF16 Soul Taker destroys a Kuriboh, control (layout 562)";
static const u8 sShot_Title_INF16SniperStandbyBurn[] APPEND_RODATA = "INF16 Infernal Sniper Standby burn, 1000 to the AI (layout 563)";
static const u8 sShot_Title_INF16SniperAttackCtl[] APPEND_RODATA = "INF16 Infernal Sniper in Attack, no Standby burn, control (layout 564)";
static const u8 sShot_Title_INF17TGBelowYes[] APPEND_RODATA = "INF17 Thunder Giant destroys a 1800 ATK monster (layout 565)";
static const u8 sShot_Title_INF17TGAboveCtl[] APPEND_RODATA = "INF17 Thunder Giant, 3000 ATK target refused (layout 566)";
static const u8 sShot_Title_INF17TGEqualCtl[] APPEND_RODATA = "INF17 Thunder Giant, 2400 ATK target refused (layout 567)";
static const u8 sShot_Title_INF17TGSoloCtl[] APPEND_RODATA = "INF17 Thunder Giant alone, no target (layout 568)";
static const u8 sShot_Title_INF17CPTwoNamesYes[] APPEND_RODATA = "INF17 Cocoon Party: 2 distinct Neo-Spacian names + a duplicate (layout 569)";
static const u8 sShot_Title_INF17CPOneNameCtl[] APPEND_RODATA = "INF17 Cocoon Party: one name twice, 1 summon (layout 570)";
static const u8 sShot_Title_INF17CPNoNeoCtl[] APPEND_RODATA = "INF17 Cocoon Party, no Neo-Spacian in the Graveyard (layout 571)";
static const u8 sShot_Title_INF17IMDeckGyYes[] APPEND_RODATA = "INF17 Illusion Magic adds a Deck and a Graveyard Dark Magician (layout 572)";
static const u8 sShot_Title_INF17IMNoSpellcasterCtl[] APPEND_RODATA = "INF17 Illusion Magic, no Spellcaster to tribute (layout 573)";
static const u8 sShot_Title_INF17IMNecroCtl[] APPEND_RODATA = "INF17 Illusion Magic under Necrovalley: Deck only (layout 574)";
static const u8 sShot_Title_INF17IMNecroSquamataCtl[] APPEND_RODATA = "INF17 Illusion Magic under Necrovalley, non-Gravekeeper tribute (layout 575)";
static const u8 sShot_Title_INF17AceBEWDYes[] APPEND_RODATA = "INF17 Ace of Sword: select Blue-Eyes (3000), coin (layout 576)";
static const u8 sShot_Title_INF17AceNoMonsterCtl[] APPEND_RODATA = "INF17 Ace of Sword, no monster on the field (layout 577)";
static const u8 sShot_Title_INF17AceOwnFSYes[] APPEND_RODATA = "INF17 Ace of Sword: select our own Flame Swordsman (1800) (layout 578)";
static const u8 sShot_Title_INF17AceHandOneYes[] APPEND_RODATA = "INF17 Ace of Sword, one-card hand (layout 579)";
static const u8 sShot_Title_INF17AceTwoMonYes[] APPEND_RODATA = "INF17 Ace of Sword, two AI monsters (layout 580)";

/* INF18 BEGIN (layouts 581+) */
static const u8 sShot_Title_INF18ZeraHandYes[] APPEND_RODATA = "INF18 Zeradias hand (layout 581)";
static const u8 sShot_Title_INF18ZeraHandCtl[] APPEND_RODATA = "INF18 Zeradias hand control (layout 582)";
static const u8 sShot_Title_INF18ZeraFieldYes[] APPEND_RODATA = "INF18 Zeradias field destroy (layout 583)";
static const u8 sShot_Title_INF18ZeraFieldCtl[] APPEND_RODATA = "INF18 Zeradias field control (layout 584)";
static const u8 sShot_Title_INF18HarpieQueenHandYes[] APPEND_RODATA = "INF18 Harpie Queen hand (layout 585)";
static const u8 sShot_Title_INF18HarpieQueenHandCtl[] APPEND_RODATA = "INF18 Harpie Queen hand control (layout 586)";
static const u8 sShot_Title_INF18KingSwampHandYes[] APPEND_RODATA = "INF18 King of the Swamp hand (layout 587)";
static const u8 sShot_Title_INF18KingSwampHandCtl[] APPEND_RODATA = "INF18 King of the Swamp hand control (layout 588)";
static const u8 sShot_Title_INF18TyrannoDinoYes[] APPEND_RODATA = "INF18 Tyranno Infinity, two banished Dinosaurs (layout 589)";
static const u8 sShot_Title_INF18TyrannoNonDinoCtl[] APPEND_RODATA = "INF18 Tyranno Infinity, non-Dinosaur banished control (layout 590)";
static const u8 sShot_Title_INF18TyrannoAiDinoCtl[] APPEND_RODATA = "INF18 Tyranno Infinity, AI banished Dinosaur control (layout 591)";
static const u8 sShot_Title_INF18AGYes[] APPEND_RODATA = "INF18 Ancient Gear hand summon (layout 592)";
static const u8 sShot_Title_INF18AGNoGearCtl[] APPEND_RODATA = "INF18 Ancient Gear, no Ancient Gear control (layout 593)";
static const u8 sShot_Title_INF18AGAiGearCtl[] APPEND_RODATA = "INF18 Ancient Gear, AI Ancient Gear control (layout 594)";
static const u8 sShot_Title_INF18FlareYes[] APPEND_RODATA = "INF18 Flare Scarab, two opponent Spell/Traps (layout 595)";
static const u8 sShot_Title_INF18FlareCtl[] APPEND_RODATA = "INF18 Flare Scarab control (layout 596)";
/* INF18 END */

/* INF19 BEGIN (layouts 597+) */
static const u8 sShot_Title_INF19KnospeBattleYes[] APPEND_RODATA = "INF19 Knospe direct battle damage (layout 597)";
static const u8 sShot_Title_INF19KnospeBattleCtl[] APPEND_RODATA = "INF19 Knospe battle damage control (layout 598)";
static const u8 sShot_Title_INF19KnospePersistYes[] APPEND_RODATA = "INF19 Knospe stats after the turn (layout 599)";
static const u8 sShot_Title_INF19KnospeDirectYes[] APPEND_RODATA = "INF19 Knospe direct attack with another HERO (layout 600)";
static const u8 sShot_Title_INF19KnospeDirectCtl[] APPEND_RODATA = "INF19 Knospe direct attack control (layout 601)";
static const u8 sShot_Title_INF19KnospeGuardYes[] APPEND_RODATA = "INF19 Knospe cannot be attacked (layout 602)";
static const u8 sShot_Title_INF19KnospeGuardCtl[] APPEND_RODATA = "INF19 Knospe attackable control (layout 603)";
static const u8 sShot_Title_INF19RoseMustRoseYes[] APPEND_RODATA = "INF19 Poison Rose can be attacked (layout 604)";
static const u8 sShot_Title_INF19RoseMustKurYes[] APPEND_RODATA = "INF19 Poison Rose refuses the Kuriboh (layout 605)";
static const u8 sShot_Title_INF19RoseMustCtl[] APPEND_RODATA = "INF19 Poison Rose control, no Rose (layout 606)";
static const u8 sShot_Title_INF19RoseDirectYes[] APPEND_RODATA = "INF19 Poison Rose blocks the direct attack (layout 607)";
static const u8 sShot_Title_INF19RoseDirectCtl[] APPEND_RODATA = "INF19 Poison Rose direct attack control (layout 608)";
static const u8 sShot_Title_INF19RoseBattleYes[] APPEND_RODATA = "INF19 Poison Rose direct battle damage (layout 609)";
static const u8 sShot_Title_INF19RoseBattleCtl[] APPEND_RODATA = "INF19 Poison Rose battle damage control (layout 610)";
static const u8 sShot_Title_INF19CourtYes[] APPEND_RODATA = "INF19 Court of Justice ignition (layout 611)";
static const u8 sShot_Title_INF19CourtCtl[] APPEND_RODATA = "INF19 Court of Justice control, no Level 1 Fairy (layout 612)";
static const u8 sShot_Title_INF19CourtHandAct[] APPEND_RODATA = "INF19 Court of Justice hand activation (layout 613)";
static const u8 sShot_Title_INF19CourtOnce[] APPEND_RODATA = "INF19 Court of Justice once per turn (layout 614)";
static const u8 sShot_Title_INF19CourtAiYes[] APPEND_RODATA = "INF19 Court of Justice, AI turn (layout 615)";
static const u8 sShot_Title_INF19CourtAiCtl[] APPEND_RODATA = "INF19 Court of Justice AI control (layout 616)";
static const u8 sShot_Title_INF19BubbleHandYes[] APPEND_RODATA = "INF19 Bubbleman hand summon and draw (layout 617)";
static const u8 sShot_Title_INF19BubbleHandCtl[] APPEND_RODATA = "INF19 Bubbleman hand control, two cards in hand (layout 618)";
static const u8 sShot_Title_INF19BubbleOtherCtl[] APPEND_RODATA = "INF19 Bubbleman, another card on your field (layout 619)";
/* INF19 END */

/* INF20 BEGIN (layouts 620+) */
static const u8 sShot_Title_INF20DiskYes[] APPEND_RODATA = "INF20 Disk Commander draw (layout 620)";
static const u8 sShot_Title_INF20DiskCtl[] APPEND_RODATA = "INF20 Disk Commander control, Kuriboh (layout 621)";
static const u8 sShot_Title_INF20DiskTwiceA[] APPEND_RODATA = "INF20 Disk Commander twice (layout 622)";
static const u8 sShot_Title_INF20DiskExYes[] APPEND_RODATA = "INF20 Exchange after Disk Commander (layout 623)";
static const u8 sShot_Title_INF20DiskExCtl[] APPEND_RODATA = "INF20 Exchange control, no Disk Commander (layout 624)";
static const u8 sShot_Title_INF20IFYes[] APPEND_RODATA = "INF20 Instant Fusion summon (layout 625)";
static const u8 sShot_Title_INF20IFLp999[] APPEND_RODATA = "INF20 Instant Fusion refused at 999 LP (layout 626)";
static const u8 sShot_Title_INF20IFLp500[] APPEND_RODATA = "INF20 Instant Fusion refused at 500 LP (layout 627)";
static const u8 sShot_Title_INF20IFAtkCtl[] APPEND_RODATA = "INF20 Flame Swordsman attacks, control (layout 628)";
static const u8 sShot_Title_INF20LbYes[] APPEND_RODATA = "INF20 Lightsworn Barrier on an attacked Lightsworn (layout 629)";
static const u8 sShot_Title_INF20LbNonLs[] APPEND_RODATA = "INF20 Lightsworn Barrier, attack on a non-Lightsworn (layout 630)";
static const u8 sShot_Title_INF20LbCtl[] APPEND_RODATA = "INF20 Lightsworn Barrier absent, attack on Wulf (layout 631)";
static const u8 sShot_Title_INF20WingPierceYes[] APPEND_RODATA = "INF20 Inferno Wing piercing (layout 632)";
static const u8 sShot_Title_INF20WingPierceCtl[] APPEND_RODATA = "INF20 Flame Swordsman on Defense control (layout 633)";
static const u8 sShot_Title_INF20WingBurnYes[] APPEND_RODATA = "INF20 Inferno Wing burn, destroyed monster (layout 634)";
static const u8 sShot_Title_INF20WingBurnCtl[] APPEND_RODATA = "INF20 Flame Swordsman burn control (layout 635)";
/* INF20 END */

/* INF21B BEGIN (layouts 636+) */
static const u8 sShot_Title_INF21bKoalaAiYes[] APPEND_RODATA = "INF21b Koala flipped by the AI attack (layout 636)";
static const u8 sShot_Title_INF21bKoalaAiCtl[] APPEND_RODATA = "INF21b Koala control, Kuriboh in place (layout 637)";
static const u8 sShot_Title_INF21bKoalaPlYes[] APPEND_RODATA = "INF21b Koala flipped by your attack (layout 638)";
static const u8 sShot_Title_INF21bKoalaPlCtl[] APPEND_RODATA = "INF21b Koala control, Kuriboh Set (layout 639)";
static const u8 sShot_Title_INF21bKoalaAiNoHand[] APPEND_RODATA = "INF21b Koala flipped by the AI attack, empty hand (layout 640)";
static const u8 sShot_Title_INF21bShadAiYes[] APPEND_RODATA = "INF21b Shaddoll Beast flipped by the AI attack (layout 641)";
static const u8 sShot_Title_INF21bShadAiCtl[] APPEND_RODATA = "INF21b Shaddoll Beast control, Kuriboh Set (layout 643)";
static const u8 sShot_Title_INF21bShadPlYes[] APPEND_RODATA = "INF21b Shaddoll Beast flipped by your attack (layout 642)";
static const u8 sShot_Title_INF21bShadAiHandYes[] APPEND_RODATA = "INF21b Shaddoll Beast flipped by the AI attack, one card in your hand (layout 644)";
static const u8 sShot_Title_INF21bShadPlHandYes[] APPEND_RODATA = "INF21b Shaddoll Beast flipped by your attack, one card in your hand (layout 645)";
static const u8 sShot_Title_INF21bShadPlAiHandYes[] APPEND_RODATA = "INF21b Shaddoll Beast flipped by your attack, AI one card in hand (layout 646)";
static const u8 sShot_Title_INF21bSumAiYes[] APPEND_RODATA = "INF21b Summoner of Illusions flipped by the AI attack (layout 647)";
static const u8 sShot_Title_INF21bSumAiCtl[] APPEND_RODATA = "INF21b Summoner of Illusions control, no tribute (layout 648)";
/* INF21B END */

/* INF23 BEGIN (layouts 649+) */
static const u8 sShot_Title_INF23WhMfYes[] APPEND_RODATA = "INF23 Wildheart vs Mirror Force (layout 649)";
static const u8 sShot_Title_INF23WhMfCtl[] APPEND_RODATA = "INF23 Mirror Force, Kuriboh in the Wildheart cell (layout 650)";
/* INF23 END */
/* INF24 BEGIN (layouts 651+) */
static const u8 sShot_Title_INF24ColYes[] APPEND_RODATA = "INF24 Colossal Fighter, Warrior in the AI Graveyard (layout 651)";
static const u8 sShot_Title_INF24ColCtl[] APPEND_RODATA = "INF24 Colossal Fighter, no Warrior in a Graveyard (layout 652)";
static const u8 sShot_Title_INF24Atk[] APPEND_RODATA = "INF24 Colossal Fighter ATK, a Warrior in each Graveyard (layout 653)";
static const u8 sShot_Title_INF24AtkCtl[] APPEND_RODATA = "INF24 Colossal Fighter ATK, no Warrior (layout 654)";
static const u8 sShot_Title_INF24SelfRevive[] APPEND_RODATA = "INF24 Colossal Fighter only Warrior, returns itself (layout 655)";
/* INF24 END */

/* DT1 BEGIN (layouts 656+) */
static const u8 sShot_Title_DT1RinyanFlipYes[] APPEND_RODATA = "DT1 Rinyan flipped by an attack, Lightsworn in GY (layout 656)";
static const u8 sShot_Title_DT1RinyanFlipCtl[] APPEND_RODATA = "DT1 Rinyan flipped, no Lightsworn in GY (layout 657)";
static const u8 sShot_Title_DT1NeoSumDeckYes[] APPEND_RODATA = "DT1 Neo Space Connector Normal Summon, Neo-Spacian on Deck top (layout 658)";
static const u8 sShot_Title_DT1NeoSumDeckCtl[] APPEND_RODATA = "DT1 Neo Space Connector Normal Summon, no Neo on top (layout 659)";
static const u8 sShot_Title_DT1NeoSumHandYes[] APPEND_RODATA = "DT1 Neo Space Connector Normal Summon, Neo-Spacian in hand (layout 660)";
static const u8 sShot_Title_DT1NeoIgYes[] APPEND_RODATA = "DT1 Neo Space Connector IGNITION, Neo-Spacian in GY (layout 661)";
static const u8 sShot_Title_DT1NeoIgCtl[] APPEND_RODATA = "DT1 Neo Space Connector IGNITION control, no Neo in GY (layout 662)";
/* DT1 END */

/* DT2 BEGIN (layouts 663+) */
static const u8 sShot_Title_DT2BondYes[] APPEND_RODATA = "DT2 Bond Between Teacher and Student, Yes (layout 663)";
static const u8 sShot_Title_DT2BondNo[] APPEND_RODATA = "DT2 Bond Between Teacher and Student, Set declined (layout 664)";
static const u8 sShot_Title_DT2BondCtl[] APPEND_RODATA = "DT2 Bond Between Teacher and Student, no Dark Magician (layout 665)";
static const u8 sShot_Title_DT2BondFull[] APPEND_RODATA = "DT2 Bond Between Teacher and Student, backrow full (layout 666)";
static const u8 sShot_Title_DT2TerraYes[] APPEND_RODATA = "DT2 Terra Firma Tribute Wildheart (layout 667)";
static const u8 sShot_Title_DT2TerraCtl[] APPEND_RODATA = "DT2 Terra Firma control, no Elemental HERO (layout 668)";
static const u8 sShot_Title_DT2TornadoFusion[] APPEND_RODATA = "DT2 Great Tornado Fusion Summon halves the AI monsters (layout 669)";
static const u8 sShot_Title_DT2TornadoPlaced[] APPEND_RODATA = "DT2 Great Tornado placed, no Fusion Summon (layout 670)";
/* DT2 END */

/* DT3 BEGIN (layouts 671+) */
static const u8 sShot_Title_DT3DespairWW[] APPEND_RODATA = "DT3 Despair from the Dark, milled by the opponent Warm Worm (layout 671)";
static const u8 sShot_Title_DT3DespairWWCtl[] APPEND_RODATA = "DT3 Despair from the Dark control, Kuriboh on the Deck top (layout 672)";
static const u8 sShot_Title_DT3DespairOwn[] APPEND_RODATA = "DT3 Despair from the Dark, discarded by your own effect (layout 673)";
static const u8 sShot_Title_DT3TriFull[] APPEND_RODATA = "DT3 Trishula Synchro Summon, banish up to 1 each (layout 674)";
static const u8 sShot_Title_DT3TriCtl[] APPEND_RODATA = "DT3 Trishula placed, no Synchro Summon (layout 675)";
static const u8 sShot_Title_DT3TriDecline[] APPEND_RODATA = "DT3 Trishula Synchro Summon, the optional effect declined (layout 676)";
/* DT3 END */

/* DT4 BEGIN (layouts 677+) */
static const u8 sShot_Title_DT4BlowWW[] APPEND_RODATA = "DT4 Blowback Dragon on the Warm Worm (layout 677)";
static const u8 sShot_Title_DT4BlowSet[] APPEND_RODATA = "DT4 Blowback Dragon on a Set Spell/Trap (layout 678)";
static const u8 sShot_Title_DT4BlowCtl[] APPEND_RODATA = "DT4 Blowback Dragon control, Kuriboh in place (layout 679)";
static const u8 sShot_Title_DT4BlowOnce[] APPEND_RODATA = "DT4 Blowback Dragon, a second activation in the same turn (layout 680)";
static const u8 sShot_Title_DT4BlowNoTgt[] APPEND_RODATA = "DT4 Blowback Dragon, the AI has no card (layout 681)";
static const u8 sShot_Title_DT4RJ2H3[] APPEND_RODATA = "DT4 R - Righteous Justice, 2 HEROs and 3 other Spell/Traps (layout 682)";
static const u8 sShot_Title_DT4RJ0H[] APPEND_RODATA = "DT4 R - Righteous Justice control, no HERO (layout 683)";
static const u8 sShot_Title_DT4RJ2H1[] APPEND_RODATA = "DT4 R - Righteous Justice, 2 HEROs and 1 other Spell/Trap (layout 684)";
static const u8 sShot_Title_DT4RJ1H0[] APPEND_RODATA = "DT4 R - Righteous Justice, 1 HERO and no other Spell/Trap (layout 685)";
static const u8 sShot_Title_DT4BlowCup[] APPEND_RODATA = "DT4 Blowback Dragon after Cup of Ace (layout 686)";
static const u8 sShot_Title_DT4BlowCupSet[] APPEND_RODATA = "DT4 Blowback Dragon after Cup of Ace, Set Mirror Force target (layout 687)";
static const u8 sShot_Title_DT4RJAi[] APPEND_RODATA = "DT4 R - Righteous Justice, the AI activates it (layout 688)";
/* DT4 END */

/* DT5 BEGIN (layouts 689+) */
static const u8 sShot_Title_DT5ArcSun[] APPEND_RODATA = "DT5 Arcana Force XIX from hand, coin card on field (layout 689)";
static const u8 sShot_Title_DT5ArcCtl[] APPEND_RODATA = "DT5 Arcana Force XIX control, no coin card on the field (layout 690)";
static const u8 sShot_Title_DT5ArcCoinAi[] APPEND_RODATA = "DT5 Arcana Force XIX, the coin card is the AI side (layout 691)";
static const u8 sShot_Title_DT5VicNonFairy[] APPEND_RODATA = "DT5 Victoria grant, non-Fairy AI monster attacked (layout 692)";
/* DT5 END */

/* DT6 BEGIN (layouts 693+) */
static const u8 sShot_Title_DT6RepSpawn[] APPEND_RODATA = "DT6 Reptilianne Spawn, banish Vaskii, 2 tokens (layout 693)";
static const u8 sShot_Title_DT6RepSpawnFull[] APPEND_RODATA = "DT6 Reptilianne Spawn control, one monster zone free (layout 694)";
static const u8 sShot_Title_DT6RepSpawnNoMon[] APPEND_RODATA = "DT6 Reptilianne Spawn control, no Reptilianne monster in the Graveyard (layout 695)";
static const u8 sShot_Title_DT6Statue[] APPEND_RODATA = "DT6 Statue of the Wicked, destroyed face-down by Mystical Space Typhoon (layout 696)";
static const u8 sShot_Title_DT6StatueUp[] APPEND_RODATA = "DT6 Statue of the Wicked control, face-up destroyed (layout 697)";
static const u8 sShot_Title_DT6SoulAiSS[] APPEND_RODATA = "DT6 Soul Levy, the AI Special Summons (Arcana Force XIX from hand) mills 3 (layout 698)";
static const u8 sShot_Title_DT6SoulAiNS[] APPEND_RODATA = "DT6 Soul Levy, the AI Normal Summons (Kuriboh) mills nothing (layout 699)";
static const u8 sShot_Title_DT6SoulSecond[] APPEND_RODATA = "DT6 Soul Levy, a second copy in hand is refused (layout 700)";
static const u8 sShot_Title_DT6SoulAiSet[] APPEND_RODATA = "DT6 Soul Levy, the AI does not Set a second copy (layout 701)";
static const u8 sShot_Title_DT6SoulAiSetCtl[] APPEND_RODATA = "DT6 Soul Levy AI Set control, no copy on the AI field (layout 702)";
static const u8 sShot_Title_DT6SoulPlaceCtl[] APPEND_RODATA = "DT6 Soul Levy placement control, no copy on the field (layout 703)";
static const u8 sShot_Title_DT6SoulBatch[] APPEND_RODATA = "DT6 Soul Levy (the AI copy), your Stray Lambs makes 2 tokens: one Special Summon action (layout 704)";
static const u8 sShot_Title_DT6SoulBatchCtl[] APPEND_RODATA = "DT6 Soul Levy batch control, no Soul Levy on the field (layout 705)";
/* DT6 END */

/* DT7 BEGIN (layouts 706+) */
static const u8 sShot_Title_DT7BMHandYes[] APPEND_RODATA = "DT7 Black Magic hand Special Summon, Sarcophagus on your backrow (layout 706)";
static const u8 sShot_Title_DT7BMHandCtl[] APPEND_RODATA = "DT7 Black Magic hand control, no Sarcophagus (layout 707)";
static const u8 sShot_Title_DT7BMHandAi[] APPEND_RODATA = "DT7 Black Magic hand, Sarcophagus on the AI backrow (layout 708)";
static const u8 sShot_Title_DT7BMReviveYes[] APPEND_RODATA = "DT7 Black Magic destroyed by Lightning Golem, revive and Set (layout 709)";
static const u8 sShot_Title_DT7BMReviveNo[] APPEND_RODATA = "DT7 Black Magic revive, Set declined (layout 710)";
static const u8 sShot_Title_DT7BMReviveNoLv5[] APPEND_RODATA = "DT7 Black Magic destroyed by Soul Taker, no Level 5+ monster (layout 711)";
static const u8 sShot_Title_DT7BMBattleCtl[] APPEND_RODATA = "DT7 Black Magic destroyed in battle, no revive (layout 712)";
static const u8 sShot_Title_DT7BMBond[] APPEND_RODATA = "DT7 Bond with Black Magic on the field (layout 713)";
static const u8 sShot_Title_DT7BCHandYes[] APPEND_RODATA = "DT7 Black Chaos hand Special Summon, Sarcophagus on your backrow (layout 714)";
static const u8 sShot_Title_DT7BCReviveYes[] APPEND_RODATA = "DT7 Black Chaos destroyed by Lightning Golem, revive and Set (layout 715)";
static const u8 sShot_Title_DT7BCReviveNoLv5[] APPEND_RODATA = "DT7 Black Chaos destroyed by Soul Taker, no Level 5+ monster (layout 716)";
static const u8 sShot_Title_DT7BCBattleCtl[] APPEND_RODATA = "DT7 Black Chaos destroyed in battle, no revive (layout 717)";
static const u8 sShot_Title_DT7BCBond[] APPEND_RODATA = "DT7 Bond with Black Chaos on the field (layout 718)";
/* DT7 END */

/* DT8a BEGIN (layouts 719-728) */
static const u8 sShot_Title_DT8aTbNs[] APPEND_RODATA = "DT8a Turbo Booster hand Special Summon after a Normal Summon (layout 719)";
static const u8 sShot_Title_DT8aTbNoNs[] APPEND_RODATA = "DT8a Turbo Booster hand control, no summon (layout 720)";
static const u8 sShot_Title_DT8aTbSet[] APPEND_RODATA = "DT8a Turbo Booster after a face-down monster only (layout 721)";
static const u8 sShot_Title_DT8aBattleYes[] APPEND_RODATA = "DT8a Turbo Booster destroys the AI monster that battled ours (layout 722)";
static const u8 sShot_Title_DT8aBattleCtl[] APPEND_RODATA = "DT8a Turbo Booster control, no battle (layout 723)";
static const u8 sShot_Title_DT8aBattleClear[] APPEND_RODATA = "DT8a battled mark cleared at the turn start (layout 724)";
static const u8 sShot_Title_DT8aHecNs[] APPEND_RODATA = "DT8a Hecatrice hand effect after a Normal Summon (layout 725)";
static const u8 sShot_Title_DT8aCGNs[] APPEND_RODATA = "DT8a Captain Gold hand effect after a Normal Summon (layout 726)";
static const u8 sShot_Title_DT8aAGNs[] APPEND_RODATA = "DT8a Ancient Gear hand summon after a Normal Summon (layout 727)";
static const u8 sShot_Title_DT8aLockCtl[] APPEND_RODATA = "DT8a hand lock control: a second Normal Summon is refused (layout 728)";
static const u8 sShot_Title_DT8bSyn[] APPEND_RODATA = "DT8b De-Synchro Yes: both materials return (layout 729)";
static const u8 sShot_Title_DT8bSynNo[] APPEND_RODATA = "DT8b De-Synchro decline: nothing summoned (layout 730)";
static const u8 sShot_Title_DT8bOppSyn[] APPEND_RODATA = "DT8b control: the AI Synchro, no record (layout 731)";
static const u8 sShot_Title_DT8bNoRec[] APPEND_RODATA = "DT8b control: a layout Synchro, no record (layout 732)";
static const u8 sShot_Title_DT8bBanish[] APPEND_RODATA = "DT8b control: a material banished before De-Synchro (layout 733)";
static const u8 sShot_Title_DT9KirinLamia[] APPEND_RODATA = "DT9 Kirin then Lamia: no effect damage (layout 734)";
static const u8 sShot_Title_DT9LamiaCtl[] APPEND_RODATA = "DT9 control: Lamia alone, 3000 damage taken (layout 735)";
static const u8 sShot_Title_DT9KirinPb[] APPEND_RODATA = "DT9 Kirin then Premature Burial: the 800 LP cost is paid (layout 736)";
static const u8 sShot_Title_DT9PbCtl[] APPEND_RODATA = "DT9 control: Premature Burial alone, 800 LP cost (layout 737)";
static const u8 sShot_Title_DT9KirinBattle[] APPEND_RODATA = "DT9 Kirin then a direct attack: battle damage applies (layout 738)";
static const u8 sShot_Title_DT9BattleCtl[] APPEND_RODATA = "DT9 control: direct attack with no Kirin (layout 739)";
static const u8 sShot_Title_DT9KirinDss[] APPEND_RODATA = "DT9 Kirin, then the AI Standby burn hits again (layout 740)";
static const u8 sShot_Title_DT9DssCtl[] APPEND_RODATA = "DT9 control: Dark Snake Syndrome at the AI Standby (layout 741)";
static const u8 sShot_Title_DT9PwKirin[] APPEND_RODATA = "DT9 Kirin then Power Bond: the End Phase burn is 0 (layout 742)";
static const u8 sShot_Title_DT9PwCtl[] APPEND_RODATA = "DT9 control: Power Bond alone, the End Phase burn is taken (layout 743)";
/* DT8a END */
