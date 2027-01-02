#include "global.h"
#include "mods.h"
#include "mod_settings.h"

static unsigned char sUnusedByteA;
static signed char sUnusedSignedByteA;
static signed char sFiller201CB3A[2];
struct StatMod gStatMod;
struct CardInfo gCardInfo;

// it seems that they forgot to add const when adding the gfx for languages other than english
// so they end up in the .data section

/*
  TODO: consider various naming schemes such as
    g<TypeName><Language>Tiles
    g<Language><TypeName>Tiles
    etc...
*/

//TODO: rename to sCardType... attribute etc...
//or    remove "Type" prefix?
//although it can be confusing when there is a type and attribute with the same name
//such as Aqua

static const unsigned char TypeDragonTiles[] = INCBIN_U8("graphics/cards/types/dragon.4bpp");
static const unsigned char TypeMagicianTiles[] = INCBIN_U8("graphics/cards/types/magician.4bpp");
static const unsigned char TypeZombieTiles[] = INCBIN_U8("graphics/cards/types/zombie.4bpp");
static const unsigned char TypeWarriorTiles[] = INCBIN_U8("graphics/cards/types/warrior.4bpp");
static const unsigned char TypeBeastwarriorTiles[] = INCBIN_U8("graphics/cards/types/beast_warrior.4bpp");
static const unsigned char TypeBeastTiles[] = INCBIN_U8("graphics/cards/types/beast.4bpp");
static const unsigned char TypeWingbeastTiles[] = INCBIN_U8("graphics/cards/types/wing_beast.4bpp");
static const unsigned char TypeFiendTiles[] = INCBIN_U8("graphics/cards/types/fiend.4bpp");
static const unsigned char TypeFairyTiles[] = INCBIN_U8("graphics/cards/types/fairy.4bpp");
static const unsigned char TypeInsectTiles[] = INCBIN_U8("graphics/cards/types/insect.4bpp");
static const unsigned char TypeDinosaurTiles[] = INCBIN_U8("graphics/cards/types/dinosaur.4bpp");
static const unsigned char TypeReptileTiles[] = INCBIN_U8("graphics/cards/types/reptile.4bpp");
static const unsigned char TypeFishTiles[] = INCBIN_U8("graphics/cards/types/fish.4bpp");
static const unsigned char TypeSeadragonTiles[] = INCBIN_U8("graphics/cards/types/sea_dragon.4bpp");
static const unsigned char TypeMachineTiles[] = INCBIN_U8("graphics/cards/types/machine.4bpp");
static const unsigned char TypeThunderTiles[] = INCBIN_U8("graphics/cards/types/thunder.4bpp");
static const unsigned char TypeAquaTiles[] = INCBIN_U8("graphics/cards/types/aqua.4bpp");
static const unsigned char TypePyroTiles[] = INCBIN_U8("graphics/cards/types/pyro.4bpp");
static const unsigned char TypeRockTiles[] = INCBIN_U8("graphics/cards/types/rock.4bpp");
static const unsigned char TypePlantTiles[] = INCBIN_U8("graphics/cards/types/plant.4bpp");
static const unsigned char TypeEnglishSpellTiles[] = INCBIN_U8("graphics/cards/types/english_spell.4bpp");
static CONST_DATA unsigned char TypeFrenchSpellTiles[] = INCBIN_U8("graphics/cards/types/french_spell.4bpp");
static CONST_DATA unsigned char TypeGermanSpellTiles[] = INCBIN_U8("graphics/cards/types/german_spell.4bpp");
static CONST_DATA unsigned char TypeItalianSpellTiles[] = INCBIN_U8("graphics/cards/types/italian_spell.4bpp");
static CONST_DATA unsigned char TypeSpanishSpellTiles[] = INCBIN_U8("graphics/cards/types/spanish_spell.4bpp");
static const unsigned char TypeEnglishTrapTiles[] = INCBIN_U8("graphics/cards/types/english_trap.4bpp");
static CONST_DATA unsigned char TypeFrenchTrapTiles[] = INCBIN_U8("graphics/cards/types/french_trap.4bpp");
static CONST_DATA unsigned char TypeGermanTrapTiles[] = INCBIN_U8("graphics/cards/types/german_trap.4bpp");
static CONST_DATA unsigned char TypeItalianTrapTiles[] = INCBIN_U8("graphics/cards/types/italian_trap.4bpp");
static CONST_DATA unsigned char TypeSpanishTrapTiles[] = INCBIN_U8("graphics/cards/types/spanish_trap.4bpp");
static const unsigned char TypeEnglishRitualTiles[] = INCBIN_U8("graphics/cards/types/english_ritual.4bpp");
static CONST_DATA unsigned char TypeFrenchRitualTiles[] = INCBIN_U8("graphics/cards/types/french_ritual.4bpp");
static CONST_DATA unsigned char TypeGermanRitualTiles[] = INCBIN_U8("graphics/cards/types/german_ritual.4bpp");
static CONST_DATA unsigned char TypeItalianRitualTiles[] = INCBIN_U8("graphics/cards/types/italian_ritual.4bpp");
static CONST_DATA unsigned char TypeSpanishRitualTiles[] = INCBIN_U8("graphics/cards/types/spanish_ritual.4bpp");

static const unsigned char gCardAttributeIconK[] = INCBIN_U8("graphics/cards/attributes/english_shadow.4bpp");
static CONST_DATA unsigned char gAttributeShadowFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_shadow.4bpp");
static CONST_DATA unsigned char gAttributeShadowGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_shadow.4bpp");
static CONST_DATA unsigned char gAttributeShadowItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_shadow.4bpp");
static CONST_DATA unsigned char gAttributeShadowSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_shadow.4bpp");

static const unsigned char gCardAttributeIconJ[] = INCBIN_U8("graphics/cards/attributes/english_light.4bpp");
static CONST_DATA unsigned char gAttributeLightFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_light.4bpp");
static CONST_DATA unsigned char gAttributeLightGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_light.4bpp");
static CONST_DATA unsigned char gAttributeLightItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_light.4bpp");
static CONST_DATA unsigned char gAttributeLightSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_light.4bpp");

static const unsigned char gCardAttributeIconI[] = INCBIN_U8("graphics/cards/attributes/english_fiend.4bpp");
static CONST_DATA unsigned char gAttributeFiendFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_fiend.4bpp");
static CONST_DATA unsigned char gAttributeFiendGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_fiend.4bpp");
static CONST_DATA unsigned char gAttributeFiendItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_fiend.4bpp");
static CONST_DATA unsigned char gAttributeFiendSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_fiend.4bpp");

static const unsigned char gCardAttributeIconH[] = INCBIN_U8("graphics/cards/attributes/english_dream.4bpp");
static CONST_DATA unsigned char gAttributeDreamFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_dream.4bpp");
static CONST_DATA unsigned char gAttributeDreamGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_dream.4bpp");
static CONST_DATA unsigned char gAttributeDreamItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_dream.4bpp");
static CONST_DATA unsigned char gAttributeDreamSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_dream.4bpp");

static const unsigned char gCardAttributeIconG[] = INCBIN_U8("graphics/cards/attributes/english_pyro.4bpp");
static CONST_DATA unsigned char gAttributePyroFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_pyro.4bpp");
static CONST_DATA unsigned char gAttributePyroGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_pyro.4bpp");
static CONST_DATA unsigned char gAttributePyroItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_pyro.4bpp");
static CONST_DATA unsigned char gAttributePyroSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_pyro.4bpp");

static const unsigned char gCardAttributeIconF[] = INCBIN_U8("graphics/cards/attributes/english_forest.4bpp");
static CONST_DATA unsigned char gAttributeForestFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_forest.4bpp");
static CONST_DATA unsigned char gAttributeForestGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_forest.4bpp");
static CONST_DATA unsigned char gAttributeForestItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_forest.4bpp");
static CONST_DATA unsigned char gAttributeForestSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_forest.4bpp");

static const unsigned char gCardAttributeIconE[] = INCBIN_U8("graphics/cards/attributes/english_wind.4bpp");
static CONST_DATA unsigned char gAttributeWindFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_wind.4bpp");
static CONST_DATA unsigned char gAttributeWindGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_wind.4bpp");
static CONST_DATA unsigned char gAttributeWindItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_wind.4bpp");
static CONST_DATA unsigned char gAttributeWindSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_wind.4bpp");

static const unsigned char gCardAttributeIconD[] = INCBIN_U8("graphics/cards/attributes/english_earth.4bpp");
static CONST_DATA unsigned char gAttributeEarthFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_earth.4bpp");
static CONST_DATA unsigned char gAttributeEarthGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_earth.4bpp");
static CONST_DATA unsigned char gAttributeEarthItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_earth.4bpp");
static CONST_DATA unsigned char gAttributeEarthSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_earth.4bpp");

static const unsigned char gCardAttributeIconC[] = INCBIN_U8("graphics/cards/attributes/english_thunder.4bpp");
static CONST_DATA unsigned char gAttributeThunderFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_thunder.4bpp");
static CONST_DATA unsigned char gAttributeThunderGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_thunder.4bpp");
static CONST_DATA unsigned char gAttributeThunderItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_thunder.4bpp");
static CONST_DATA unsigned char gAttributeThunderSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_thunder.4bpp");

static const unsigned char gCardAttributeIconB[] = INCBIN_U8("graphics/cards/attributes/english_aqua.4bpp");
static CONST_DATA unsigned char gAttributeAquaFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_aqua.4bpp");
static CONST_DATA unsigned char gAttributeAquaGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_aqua.4bpp");
static CONST_DATA unsigned char gAttributeAquaItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_aqua.4bpp");
static CONST_DATA unsigned char gAttributeAquaSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_aqua.4bpp");

static const unsigned char gCardAttributeIconA[] = INCBIN_U8("graphics/cards/attributes/english_divine.4bpp");
static CONST_DATA unsigned char gAttributeDivineFrenchTiles[] = INCBIN_U8("graphics/cards/attributes/french_divine.4bpp");
static CONST_DATA unsigned char gAttributeDivineGermanTiles[] = INCBIN_U8("graphics/cards/attributes/german_divine.4bpp");
static CONST_DATA unsigned char gAttributeDivineItalianTiles[] = INCBIN_U8("graphics/cards/attributes/italian_divine.4bpp");
static CONST_DATA unsigned char gAttributeDivineSpanishTiles[] = INCBIN_U8("graphics/cards/attributes/spanish_divine.4bpp");

static const unsigned short TypeDragonPalette[] = INCBIN_U16("graphics/cards/types/dragon.gbapal");
static const unsigned short TypeMagicianPalette[] = INCBIN_U16("graphics/cards/types/magician.gbapal");
static const unsigned short TypeZombiePalette[] = INCBIN_U16("graphics/cards/types/zombie.gbapal");
static const unsigned short TypeWarriorPalette[] = INCBIN_U16("graphics/cards/types/warrior.gbapal");
static const unsigned short TypeBeastwarriorPalette[] = INCBIN_U16("graphics/cards/types/beast_warrior.gbapal");
static const unsigned short TypeBeastPalette[] = INCBIN_U16("graphics/cards/types/beast.gbapal");
static const unsigned short TypeWingbeastPalette[] = INCBIN_U16("graphics/cards/types/wing_beast.gbapal");
static const unsigned short TypeFiendPalette[] = INCBIN_U16("graphics/cards/types/fiend.gbapal");
static const unsigned short TypeFairyPalette[] = INCBIN_U16("graphics/cards/types/fairy.gbapal");
static const unsigned short TypeInsectPalette[] = INCBIN_U16("graphics/cards/types/insect.gbapal");
static const unsigned short TypeDinosaurPalette[] = INCBIN_U16("graphics/cards/types/dinosaur.gbapal");
static const unsigned short TypeReptilePalette[] = INCBIN_U16("graphics/cards/types/reptile.gbapal");
static const unsigned short TypeFishPalette[] = INCBIN_U16("graphics/cards/types/fish.gbapal");
static const unsigned short TypeSeadragonPalette[] = INCBIN_U16("graphics/cards/types/sea_dragon.gbapal");
static const unsigned short TypeMachinePalette[] = INCBIN_U16("graphics/cards/types/machine.gbapal");
static const unsigned short TypeThunderPalette[] = INCBIN_U16("graphics/cards/types/thunder.gbapal");
static const unsigned short TypeAquaPalette[] = INCBIN_U16("graphics/cards/types/aqua.gbapal");
static const unsigned short TypePyroPalette[] = INCBIN_U16("graphics/cards/types/pyro.gbapal");
static const unsigned short TypeRockPalette[] = INCBIN_U16("graphics/cards/types/rock.gbapal");
static const unsigned short TypePlantPalette[] = INCBIN_U16("graphics/cards/types/plant.gbapal");
static const unsigned short TypeSpellPalette[] = INCBIN_U16("graphics/cards/types/english_spell.gbapal");
static const unsigned short TypeTrapPalette[] = INCBIN_U16("graphics/cards/types/english_trap.gbapal");
static const unsigned short TypeRitualPalette[] = INCBIN_U16("graphics/cards/types/english_ritual.gbapal");

// TODO: remove "english_" prefix from file name
static const unsigned short AttributeShadowPalette[] = INCBIN_U16("graphics/cards/attributes/english_shadow.gbapal");
static const unsigned short AttributeLightPalette[] = INCBIN_U16("graphics/cards/attributes/english_light.gbapal");
static const unsigned short AttributeFiendPalette[] = INCBIN_U16("graphics/cards/attributes/english_fiend.gbapal");
static const unsigned short AttributeDreamPalette[] = INCBIN_U16("graphics/cards/attributes/english_dream.gbapal");
static const unsigned short AttributePyroPalette[] = INCBIN_U16("graphics/cards/attributes/english_pyro.gbapal");
static const unsigned short AttributeForestPalette[] = INCBIN_U16("graphics/cards/attributes/english_forest.gbapal");
static const unsigned short AttributeWindPalette[] = INCBIN_U16("graphics/cards/attributes/english_wind.gbapal");
static const unsigned short AttributeEarthPalette[] = INCBIN_U16("graphics/cards/attributes/english_earth.gbapal");
static const unsigned short AttributeThunderPalette[] = INCBIN_U16("graphics/cards/attributes/english_thunder.gbapal");
static const unsigned short AttributeAquaPalette[] = INCBIN_U16("graphics/cards/attributes/english_aqua.gbapal");
static const unsigned short AttributeDivinePalette[] = INCBIN_U16("graphics/cards/attributes/english_divine.gbapal");


extern const unsigned short gBlackPalette[]; //black palette (used for both type and attribute)
extern const unsigned char gBlackTileGfx[]; //black tile (used for both type and attribute)

const unsigned short * CONST_DATA gTypeIconPalettes[] = {
  [TYPE_NONE] = gBlackPalette,
  [TYPE_DRAGON] = TypeDragonPalette,
  [TYPE_MAGICIAN] = TypeMagicianPalette,
  [TYPE_ZOMBIE] = TypeZombiePalette,
  [TYPE_WARRIOR] = TypeWarriorPalette,
  [TYPE_BEAST_WARRIOR] = TypeBeastwarriorPalette,
  [TYPE_BEAST] = TypeBeastPalette,
  [TYPE_WING_BEAST] = TypeWingbeastPalette,
  [TYPE_FIEND] = TypeFiendPalette,
  [TYPE_FAIRY] = TypeFairyPalette,
  [TYPE_INSECT] = TypeInsectPalette,
  [TYPE_DINOSAUR] = TypeDinosaurPalette,
  [TYPE_REPTILE] = TypeReptilePalette,
  [TYPE_FISH] = TypeFishPalette,
  [TYPE_SEA_DRAGON] = TypeSeadragonPalette,
  [TYPE_MACHINE] = TypeMachinePalette,
  [TYPE_THUNDER] = TypeThunderPalette,
  [TYPE_AQUA] = TypeAquaPalette,
  [TYPE_PYRO] = TypePyroPalette,
  [TYPE_ROCK] = TypeRockPalette,
  [TYPE_PLANT] = TypePlantPalette,
  [TYPE_SPELL] = TypeSpellPalette,
  [TYPE_TRAP] = TypeTrapPalette,
  [TYPE_RITUAL] = TypeRitualPalette
};

const unsigned char * CONST_DATA gTypeIconTiles[][NUM_LANGUAGES] = {
  [TYPE_NONE] = {
    [ENGLISH] = gBlackTileGfx,
    [FRENCH] = gBlackTileGfx,
    [GERMAN] = gBlackTileGfx,
    [ITALIAN] = gBlackTileGfx,
    [SPANISH] = gBlackTileGfx
  },
  [TYPE_DRAGON] = {
    [ENGLISH] = TypeDragonTiles,
    [FRENCH] = TypeDragonTiles,
    [GERMAN] = TypeDragonTiles,
    [ITALIAN] = TypeDragonTiles,
    [SPANISH] = TypeDragonTiles
  },
  [TYPE_MAGICIAN] = {
    [ENGLISH] = TypeMagicianTiles,
    [FRENCH] = TypeMagicianTiles,
    [GERMAN] = TypeMagicianTiles,
    [ITALIAN] = TypeMagicianTiles,
    [SPANISH] = TypeMagicianTiles
  },
  [TYPE_ZOMBIE] = {
    [ENGLISH] = TypeZombieTiles,
    [FRENCH] = TypeZombieTiles,
    [GERMAN] = TypeZombieTiles,
    [ITALIAN] = TypeZombieTiles,
    [SPANISH] = TypeZombieTiles
  },
  [TYPE_WARRIOR] = {
    [ENGLISH] = TypeWarriorTiles,
    [FRENCH] = TypeWarriorTiles,
    [GERMAN] = TypeWarriorTiles,
    [ITALIAN] = TypeWarriorTiles,
    [SPANISH] = TypeWarriorTiles
  },
  [TYPE_BEAST_WARRIOR] = {
    [ENGLISH] = TypeBeastwarriorTiles,
    [FRENCH] = TypeBeastwarriorTiles,
    [GERMAN] = TypeBeastwarriorTiles,
    [ITALIAN] = TypeBeastwarriorTiles,
    [SPANISH] = TypeBeastwarriorTiles
  },
  [TYPE_BEAST] = {
    [ENGLISH] = TypeBeastTiles,
    [FRENCH] = TypeBeastTiles,
    [GERMAN] = TypeBeastTiles,
    [ITALIAN] = TypeBeastTiles,
    [SPANISH] = TypeBeastTiles
  },
  [TYPE_WING_BEAST] = {
    [ENGLISH] = TypeWingbeastTiles,
    [FRENCH] = TypeWingbeastTiles,
    [GERMAN] = TypeWingbeastTiles,
    [ITALIAN] = TypeWingbeastTiles,
    [SPANISH] = TypeWingbeastTiles
  },
  [TYPE_FIEND] = {
    [ENGLISH] = TypeFiendTiles,
    [FRENCH] = TypeFiendTiles,
    [GERMAN] = TypeFiendTiles,
    [ITALIAN] = TypeFiendTiles,
    [SPANISH] = TypeFiendTiles
  },
  [TYPE_FAIRY] = {
    [ENGLISH] = TypeFairyTiles,
    [FRENCH] = TypeFairyTiles,
    [GERMAN] = TypeFairyTiles,
    [ITALIAN] = TypeFairyTiles,
    [SPANISH] = TypeFairyTiles
  },
  [TYPE_INSECT] = {
    [ENGLISH] = TypeInsectTiles,
    [FRENCH] = TypeInsectTiles,
    [GERMAN] = TypeInsectTiles,
    [ITALIAN] = TypeInsectTiles,
    [SPANISH] = TypeInsectTiles
  },
  [TYPE_DINOSAUR] = {
    [ENGLISH] = TypeDinosaurTiles,
    [FRENCH] = TypeDinosaurTiles,
    [GERMAN] = TypeDinosaurTiles,
    [ITALIAN] = TypeDinosaurTiles,
    [SPANISH] = TypeDinosaurTiles
  },
  [TYPE_REPTILE] = {
    [ENGLISH] = TypeReptileTiles,
    [FRENCH] = TypeReptileTiles,
    [GERMAN] = TypeReptileTiles,
    [ITALIAN] = TypeReptileTiles,
    [SPANISH] = TypeReptileTiles
  },
  [TYPE_FISH] = {
    [ENGLISH] = TypeFishTiles,
    [FRENCH] = TypeFishTiles,
    [GERMAN] = TypeFishTiles,
    [ITALIAN] = TypeFishTiles,
    [SPANISH] = TypeFishTiles
  },
  [TYPE_SEA_DRAGON] = {
    [ENGLISH] = TypeSeadragonTiles,
    [FRENCH] = TypeSeadragonTiles,
    [GERMAN] = TypeSeadragonTiles,
    [ITALIAN] = TypeSeadragonTiles,
    [SPANISH] = TypeSeadragonTiles
  },
  [TYPE_MACHINE] = {
    [ENGLISH] = TypeMachineTiles,
    [FRENCH] = TypeMachineTiles,
    [GERMAN] = TypeMachineTiles,
    [ITALIAN] = TypeMachineTiles,
    [SPANISH] = TypeMachineTiles
  },
  [TYPE_THUNDER] = {
    [ENGLISH] = TypeThunderTiles,
    [FRENCH] = TypeThunderTiles,
    [GERMAN] = TypeThunderTiles,
    [ITALIAN] = TypeThunderTiles,
    [SPANISH] = TypeThunderTiles
  },
  [TYPE_AQUA] = {
    [ENGLISH] = TypeAquaTiles,
    [FRENCH] = TypeAquaTiles,
    [GERMAN] = TypeAquaTiles,
    [ITALIAN] = TypeAquaTiles,
    [SPANISH] = TypeAquaTiles
  },
  [TYPE_PYRO] = {
    [ENGLISH] = TypePyroTiles,
    [FRENCH] = TypePyroTiles,
    [GERMAN] = TypePyroTiles,
    [ITALIAN] = TypePyroTiles,
    [SPANISH] = TypePyroTiles
  },
  [TYPE_ROCK] = {
    [ENGLISH] = TypeRockTiles,
    [FRENCH] = TypeRockTiles,
    [GERMAN] = TypeRockTiles,
    [ITALIAN] = TypeRockTiles,
    [SPANISH] = TypeRockTiles
  },
  [TYPE_PLANT] = {
    [ENGLISH] = TypePlantTiles,
    [FRENCH] = TypePlantTiles,
    [GERMAN] = TypePlantTiles,
    [ITALIAN] = TypePlantTiles,
    [SPANISH] = TypePlantTiles
  },
  [TYPE_SPELL] = {
    [ENGLISH] = TypeEnglishSpellTiles,
    [FRENCH] = TypeFrenchSpellTiles,
    [GERMAN] = TypeGermanSpellTiles,
    [ITALIAN] = TypeItalianSpellTiles,
    [SPANISH] = TypeSpanishSpellTiles
  },
  [TYPE_TRAP] = {
    [ENGLISH] = TypeEnglishTrapTiles,
    [FRENCH] = TypeFrenchTrapTiles,
    [GERMAN] = TypeGermanTrapTiles,
    [ITALIAN] = TypeItalianTrapTiles,
    [SPANISH] = TypeSpanishTrapTiles
  },
  [TYPE_RITUAL] = {
    [ENGLISH] = TypeEnglishRitualTiles,
    [FRENCH] = TypeFrenchRitualTiles,
    [GERMAN] = TypeGermanRitualTiles,
    [ITALIAN] = TypeItalianRitualTiles,
    [SPANISH] = TypeSpanishRitualTiles
  }
};

const unsigned short * CONST_DATA gAttributeIconPalettes[] = {
  [ATTRIBUTE_NONE] = gBlackPalette,
  [ATTRIBUTE_SHADOW] = AttributeShadowPalette,
  [ATTRIBUTE_LIGHT] = AttributeLightPalette,
  [ATTRIBUTE_FIEND] = AttributeFiendPalette,
  [ATTRIBUTE_DREAM] = AttributeDreamPalette,
  [ATTRIBUTE_PYRO] = AttributePyroPalette,
  [ATTRIBUTE_FOREST] = AttributeForestPalette,
  [ATTRIBUTE_WIND] = AttributeWindPalette,
  [ATTRIBUTE_EARTH] = AttributeEarthPalette,
  [ATTRIBUTE_THUNDER] = AttributeThunderPalette,
  [ATTRIBUTE_AQUA] = AttributeAquaPalette,
  [ATTRIBUTE_DIVINE] = AttributeDivinePalette
};

const unsigned char * CONST_DATA gAttributeIconTiles[][NUM_LANGUAGES] = {
  [ATTRIBUTE_NONE] = {
    [ENGLISH] = gBlackTileGfx,
    [FRENCH] = gBlackTileGfx,
    [GERMAN] = gBlackTileGfx,
    [ITALIAN] = gBlackTileGfx,
    [SPANISH] = gBlackTileGfx
  },
  [ATTRIBUTE_SHADOW] = {
    [ENGLISH] = gCardAttributeIconK,
    [FRENCH] = gAttributeShadowFrenchTiles,
    [GERMAN] = gAttributeShadowGermanTiles,
    [ITALIAN] = gAttributeShadowItalianTiles,
    [SPANISH] = gAttributeShadowSpanishTiles
  },
  [ATTRIBUTE_LIGHT] = {
    [ENGLISH] = gCardAttributeIconJ,
    [FRENCH] = gAttributeLightFrenchTiles,
    [GERMAN] = gAttributeLightGermanTiles,
    [ITALIAN] = gAttributeLightItalianTiles,
    [SPANISH] = gAttributeLightSpanishTiles
  },
  [ATTRIBUTE_FIEND] = {
    [ENGLISH] = gCardAttributeIconI,
    [FRENCH] = gAttributeFiendFrenchTiles,
    [GERMAN] = gAttributeFiendGermanTiles,
    [ITALIAN] = gAttributeFiendItalianTiles,
    [SPANISH] = gAttributeFiendSpanishTiles
  },
  [ATTRIBUTE_DREAM] = {
    [ENGLISH] = gCardAttributeIconH,
    [FRENCH] = gAttributeDreamFrenchTiles,
    [GERMAN] = gAttributeDreamGermanTiles,
    [ITALIAN] = gAttributeDreamItalianTiles,
    [SPANISH] = gAttributeDreamSpanishTiles
  },
  [ATTRIBUTE_PYRO] = {
    [ENGLISH] = gCardAttributeIconG,
    [FRENCH] = gAttributePyroFrenchTiles,
    [GERMAN] = gAttributePyroGermanTiles,
    [ITALIAN] = gAttributePyroItalianTiles,
    [SPANISH] = gAttributePyroSpanishTiles
  },
  [ATTRIBUTE_FOREST] = {
    [ENGLISH] = gCardAttributeIconF,
    [FRENCH] = gAttributeForestFrenchTiles,
    [GERMAN] = gAttributeForestGermanTiles,
    [ITALIAN] = gAttributeForestItalianTiles,
    [SPANISH] = gAttributeForestSpanishTiles
  },
  [ATTRIBUTE_WIND] = {
    [ENGLISH] = gCardAttributeIconE,
    [FRENCH] = gAttributeWindFrenchTiles,
    [GERMAN] = gAttributeWindGermanTiles,
    [ITALIAN] = gAttributeWindItalianTiles,
    [SPANISH] = gAttributeWindSpanishTiles
  },
  [ATTRIBUTE_EARTH] = {
    [ENGLISH] = gCardAttributeIconD,
    [FRENCH] = gAttributeEarthFrenchTiles,
    [GERMAN] = gAttributeEarthGermanTiles,
    [ITALIAN] = gAttributeEarthItalianTiles,
    [SPANISH] = gAttributeEarthSpanishTiles
  },
  [ATTRIBUTE_THUNDER] = {
    [ENGLISH] = gCardAttributeIconC,
    [FRENCH] = gAttributeThunderFrenchTiles,
    [GERMAN] = gAttributeThunderGermanTiles,
    [ITALIAN] = gAttributeThunderItalianTiles,
    [SPANISH] = gAttributeThunderSpanishTiles
  },
  [ATTRIBUTE_AQUA] = {
    [ENGLISH] = gCardAttributeIconB,
    [FRENCH] = gAttributeAquaFrenchTiles,
    [GERMAN] = gAttributeAquaGermanTiles,
    [ITALIAN] = gAttributeAquaItalianTiles,
    [SPANISH] = gAttributeAquaSpanishTiles
  },
  [ATTRIBUTE_DIVINE] = {
    [ENGLISH] = gCardAttributeIconA,
    [FRENCH] = gAttributeDivineFrenchTiles,
    [GERMAN] = gAttributeDivineGermanTiles,
    [ITALIAN] = gAttributeDivineItalianTiles,
    [SPANISH] = gAttributeDivineSpanishTiles
  }
};

static void CopyPlayerCardGfxToVram (void);
static unsigned short GetStageModifiedStat(unsigned short stat, s8 stageMod);
static unsigned short GetFieldModifiedStat(unsigned short stat, u8 fieldMod);
static void PrintCardNameOnDetailScreen (void);
static void PrintCardCostOnDetailScreen (void);
static void PrintCardAttributeOnDetailScreen (void);
static void PrintCardTypeOnDetailScreen (void);
static unsigned char* GetCardName (unsigned short);


extern unsigned short gUiTextPalettes[];
extern unsigned short (*gTileBufferC)[][14];
extern unsigned short *gTileBufferB;
extern u8 *gTileBufferA;
extern u8 gRomData_002[];
extern u8 gMonsterEffectFlags[];
extern u8 gFieldStatModifiers[NUM_FIELDS][NUM_CARD_TYPES];
extern u8* gCardDescriptionTable[];
extern u32 gCardCosts[];
extern u8 gCardAttributes[];
extern u8 gCardLevels[];
extern u8 gCardTypes[];
extern u8 gCardColors[];
extern u8 gCardMagicEffect[];
extern u8 gCardMonsterEffects[];
extern u8 gCardTrapEffect[];
extern u8 gDuelistLevelTooLowText[];
extern unsigned short gTrunkCharPalette[];
extern unsigned short gTrunkPalette2[];


extern u8 gStarTile[];
extern u8 gSwordTile[];
extern u8 gShieldTile[];

extern unsigned short gTrunkBgRowsA[][30];
extern u8 gTypeSummonCostTilesFrench[]; //french summon/cost tiles
extern u8 gTypeSummonCostTilesGerman[]; //german type/summon/cost tiles
extern u8 gTypeSummonCostTilesItalian[]; //italian and spanish type/summon/cost tiles (Type is spelled the same for both)
void *GetCardAttributeString(u8 attribute);
void *GetCardTypeString(u8 type);

extern u8* gCardNames[];
extern u8* gCardDescriptionPtrs[];
extern unsigned short gRomTileRows_001[][31]; //248x160p (31x20t) tilemap
extern u32 gCardBgTileset[]; //tileset
extern unsigned short gMenuSbbRows[][30];




//functions that display the big cards during an attack in a duel?

//copy opponent card gfx
static void CopyOpponentCardGfxToVram (void) {
  unsigned short i;
  PrintCard();
  for (i = 0; i < 19; i++)
    CpuCopy32((*gTileBufferC)[i], gBgVram.cbb0 + 0xF862 + i * 64, 28);
  for (i = 64; i < 0x4000; i++)
    gTileBufferA[i] |= 0x80;
  CpuCopy16(gTileBufferB, gPaletteBuffer + 0x80, 256);
  CpuCopy16(gTileBufferA, gBgVram.cbb1, 0x4000);
}

//arg0: 0 = copy opponent card gfx, 1 = copy player's, 2 = copy both
void CopyCardGfxForAttackScreen (unsigned char arg0) {
  if (arg0 == 0 || arg0 == 2)
    CopyOpponentCardGfxToVram();
  if (arg0 == 1 || arg0 == 2)
    CopyPlayerCardGfxToVram();
}

//copy player card gfx
static void CopyPlayerCardGfxToVram (void) {
  unsigned char i;
  PrintCard();
  for (i = 0; i < 19; i++)
    CpuCopy32((*gTileBufferC)[i], gBgVram.cbb0 + 0xF040 + i * 64, 28);
  CpuCopy16(gTileBufferB, gPaletteBuffer, 256);
  CpuCopy16(gTileBufferA, gBgVram.cbb0, 0x4000);
}

void SetFinalStat(struct StatMod* ptr)
{
    SetCardInfo(ptr->card);
    if (gCardInfo.spellEffect == 2)
    {
        gCardInfo.atk = GetFieldModifiedStat(gCardInfo.atk, gFieldStatModifiers[ptr->field][gCardInfo.type]);
        gCardInfo.def = GetFieldModifiedStat(gCardInfo.def, gFieldStatModifiers[ptr->field][gCardInfo.type]);
        gCardInfo.atk = GetStageModifiedStat(gCardInfo.atk, ptr->stage);
        gCardInfo.def = GetStageModifiedStat(gCardInfo.def, ptr->stage);
    }
}

//unused?
static void ClearCardInfoToNoneCard(void)
{
    gCardInfo.name = GetCardName(CARD_NONE);
    gCardInfo.nameUnused = GetCardName(CARD_NONE);
    gCardInfo.description = gCardDescriptionTable[CARD_NONE];
    gCardInfo.cost = 0;
    gCardInfo.id = CARD_NONE;
    gCardInfo.atk = 0xFFFF;
    gCardInfo.def = 0xFFFF;
    gCardInfo.type = TYPE_NONE;
    gCardInfo.attribute = ATTRIBUTE_NONE;
    gCardInfo.level = 0;
    gCardInfo.color = COLOR_NORMAL;
    gCardInfo.spellEffect = 0;
    gCardInfo.monsterEffect = 0;
    gCardInfo.trapEffect = 0;
    gCardInfo.ritualEffect = 0;
    gCardInfo.permanentEffectId = 0;
    sUnusedByteA = 0;
    sUnusedSignedByteA = 0;
}

#if MOD_RANDOMIZE_CARD_COSTS
static unsigned short sRandomizedCardCosts[NUM_TOTAL_CARDS];
u32 gRandomizedCardCostSeed = 0;
extern u32 gLfsrState;

static u32 XorShift32(u32 x)
{
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return x;
}

void GenerateRandomizedCardCosts(u32 seed)
{
    unsigned short i;
    u32 state = seed != 0 ? seed : 1;

    gRandomizedCardCostSeed = seed;
    sRandomizedCardCosts[0] = 0;
    for (i = 1; i < NUM_TOTAL_CARDS; i++) {
        state = XorShift32(state);
        sRandomizedCardCosts[i] = state % 501;
    }
}

unsigned short GetConfiguredCardCost(unsigned short cardId)
{
    if (MOD_ON(RANDOMIZE_CARD_COSTS))
        return sRandomizedCardCosts[cardId];
    return gCardCosts[cardId];
}

void InitRandomizedCardCostsAtNewGame(void)
{
    u32 seed = gLfsrState ^ (REG_VCOUNT << 16) ^ (u32)REG_KEYINPUT ^ 0x6D2B79F5u;

    GenerateRandomizedCardCosts(seed != 0 ? seed : 1);
}
#endif

void SetCardInfo(unsigned short id)
{
    gCardInfo.id = id;
    gCardInfo.atk = gCardAtks[id];
    gCardInfo.def = gCardDefs[id];
#if MOD_RANDOMIZE_CARD_COSTS
    gCardInfo.cost = GetConfiguredCardCost(id);
#else
    gCardInfo.cost = gCardCosts[id];
#endif
    gCardInfo.attribute = gCardAttributes[id];
#if MOD_DISABLE_ELEMENT_SYSTEM
    if (MOD_ON(DISABLE_ELEMENT_SYSTEM))
      gCardInfo.attribute = ATTRIBUTE_NONE;
#endif
    gCardInfo.level = gCardLevels[id];
    gCardInfo.type = gCardTypes[id];
    gCardInfo.color = gCardColors[id];
    gCardInfo.spellEffect = gCardMagicEffect[id];
    gCardInfo.monsterEffect = gCardMonsterEffects[id];
    gCardInfo.trapEffect = gCardTrapEffect[id];
    gCardInfo.ritualEffect = gRomData_002[gCardInfo.spellEffect];
    gCardInfo.permanentEffectId = gMonsterEffectFlags[id];
    gCardInfo.name = GetCardName(id);
    gCardInfo.nameUnused = GetCardName(id);
    gCardInfo.description = gCardDescriptionTable[id];
}

//unused?
static void SetCardInfoWithGlobalStatMods (unsigned short id)
{
    SetCardInfo(id);
    if (gCardInfo.spellEffect == 2)
    {
        gCardInfo.atk = GetFieldModifiedStat(gCardInfo.atk, gFieldStatModifiers[sUnusedByteA][gCardInfo.type]);
        gCardInfo.def = GetFieldModifiedStat(gCardInfo.def, gFieldStatModifiers[sUnusedByteA][gCardInfo.type]);
        gCardInfo.atk = GetStageModifiedStat(gCardInfo.atk, sUnusedSignedByteA);
        gCardInfo.def = GetStageModifiedStat(gCardInfo.def, sUnusedSignedByteA);
    }
}

//unused?
static void SetGlobalCardFieldAndStage (u8 val, s8 val2)
{
    sUnusedByteA = val;
    sUnusedSignedByteA = val2;
}

void SetCardInfoWithWarning (unsigned short* id)
{
    SetCardInfo(*id);
    if (gCardInfo.cost > GetDuelistLevel())
        gCardInfo.description = gDuelistLevelTooLowText;
}

static unsigned short GetStageModifiedStat(unsigned short stat, s8 stage)
{
    long finalStat = stage * 500 + stat;

    if (finalStat <= 0)
        stat = 0;
    else if (finalStat > 0xFFFE)
        stat = 0xFFFE;
    else
        stat = finalStat;
    return stat;
}

static unsigned short GetFieldModifiedStat(unsigned short stat, u8 fieldMod)
{
    switch (fieldMod)
    {
    case 0:
    case 2:
    case 4:
        break;
    case 1:
#if MOD_FIELD_STAT_CHANGE_PERCENT != 30
        {
          u32 percent = MOD_FIELD_STAT_CHANGE_PERCENT > 100 ? 100 : MOD_FIELD_STAT_CHANGE_PERCENT;
          stat = stat * (100 - percent) / 100;
          if (stat > 0xFFFE)
            stat = 0xFFFE;
        }
#else
        stat *= 0.7;
#endif
        break;
    case 3:
#if MOD_FIELD_STAT_CHANGE_PERCENT != 30
        stat = stat * (100 + MOD_FIELD_STAT_CHANGE_PERCENT) / 100;
#else
        stat *= 1.3;
#endif
        if (stat >= 0xFFFE) //0xFFFF is an invalid attack/defense(used for non-monster cards)
            stat = 0xFFFE;
        break;
    }
    return stat;
}

void LoadCardDetailScreenGraphics(void *r6) //card details screen gfx
{
    u8 i;

    //copy each row of the tile map
    for (i = 0; i < 20; i++)
        CpuCopy16(gRomTileRows_001[i], gBgVram.sbb1F[i], 62);
    //copy tileset
    LZ77UnCompWram(gCardBgTileset, gBgVram.cbb2);

    //change type/summon/cost tiles depending on selected language
    //french doesn't copy 'Type' since it's spelled the same as English
    switch (gLanguage)
    {
    case FRENCH:
        CpuFastSet(gTypeSummonCostTilesFrench, &gBgVram.cbb2[171*32], (6*32)/4);
        CpuFastSet(&gTypeSummonCostTilesFrench[6*32], &gBgVram.cbb2[202*32], (6*32)/4);
        CpuFastSet(&gTypeSummonCostTilesFrench[12*32], &gBgVram.cbb2[233*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesFrench[15*32], &gBgVram.cbb2[264*32], (3*32)/4);
        break;
    case GERMAN:
        CpuFastSet(gTypeSummonCostTilesGerman, &gBgVram.cbb2[109*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesGerman[3*32], &gBgVram.cbb2[140*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesGerman[6*32], &gBgVram.cbb2[171*32], (6*32)/4);
        CpuFastSet(&gTypeSummonCostTilesGerman[12*32], &gBgVram.cbb2[202*32], (6*32)/4);
        CpuFastSet(&gTypeSummonCostTilesGerman[18*32], &gBgVram.cbb2[233*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesGerman[21*32], &gBgVram.cbb2[264*32], (3*32)/4);
        break;
    case ITALIAN:
        CpuFastSet(gTypeSummonCostTilesItalian, &gBgVram.cbb2[109*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[3*32], &gBgVram.cbb2[140*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[6*32], &gBgVram.cbb2[171*32], (6*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[12*32], &gBgVram.cbb2[202*32], (6*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[18*32], &gBgVram.cbb2[233*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[21*32], &gBgVram.cbb2[264*32], (3*32)/4);
        break;
    case SPANISH:
        CpuFastSet(gTypeSummonCostTilesItalian, &gBgVram.cbb2[109*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[3*32], &gBgVram.cbb2[140*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[24*32], &gBgVram.cbb2[171*32], (6*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[30*32], &gBgVram.cbb2[202*32], (6*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[18*32], &gBgVram.cbb2[233*32], (3*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[21*32], &gBgVram.cbb2[264*32], (2*32)/4);
        CpuFastSet(&gTypeSummonCostTilesItalian[36*32], &gBgVram.cbb2[266*32], (1*32)/4);
        break;
    }

    CpuCopy32(gUiTextPalettes, &gPaletteBuffer[8 * 16], 256); // copy UI/text palette banks

    for (i = 0; i < 20; i++)
        CpuCopy32(gMenuSbbRows[i], gBgVram.sbb1E[i], 60);

    PrintCardNameOnDetailScreen();         //print name on top
    PrintCardCostOnDetailScreen();         //print cost
    PrintCardTypeOnDetailScreen();         //print type
    PrintCardAttributeOnDetailScreen();         //print summon
    CopyCardDescriptionTilesToVram(r6);       //print description
    PrintCard();

    for (i = 0; i < 19; i++)
        CpuCopy16((*gTileBufferC)[i], &gBgVram.sbb1D[i][32], 28);

    CpuCopy16(gTileBufferB, gPaletteBuffer, 256); //copy palette
    CpuCopy16(gTileBufferA, gBgVram.cbb0, 0x4000);
}

//unused?
static void PrintCardIdDigitsToVramBuffer(void) {
  u16 n;
  u8 th;
  u8 h;
  u8 t;
  u8 o;
  u8 f;
  u32 dst;
  n = gCardInfo.id;
  if (n == 0xffff)
    return;
  if (n > 800)
    n = 800;
  th = (n - n % 1000) / 1000;
  n = n - th * 1000;
  h = (n - n % 100) / 100;
  n = n - h * 100;
  t = (n - n % 10) / 10;
  o = n - t * 10;
  if (th != 0)
    f = 4;
  else if (h != 0)
    f = 3;
  else if (t != 0)
    f = 2;
  else
    f = 1;
  dst = 0x2004420;
  if (f > 2)
    CopyCharTilesToVRAMBuffer((void*)dst, (((h + 0x824f) & 0xff) << 8) | (((h + 0x824f) & 0xff00) >> 8), 0x901);
  else
    CopyCharTilesToVRAMBuffer((void*)dst, 0x4081, 0x100);
  dst += 32;
  if (f > 1)
    CopyCharTilesToVRAMBuffer((void*)dst, (((t + 0x824f) & 0xff) << 8) | (((t + 0x824f) & 0xff00) >> 8), 0x901);
  else
    CopyCharTilesToVRAMBuffer((void*)dst, 0x4081, 0x100);
  dst += 96;
  if (f != 0)
    CopyCharTilesToVRAMBuffer((void*)dst, (((o + 0x824f) & 0xff) << 8) | (((o + 0x824f) & 0xff00) >> 8), 0x901);
  else
    CopyCharTilesToVRAMBuffer((void*)dst, 0x4081, 0x100);
}

static void PrintCardNameOnDetailScreen(void)
{
    u8 buf[124];
    const u8 *name;
    const u8 *word;
    u8 length;
    u8 offset;
    u8 flags;
    u8 wordStart;
    u8 remaining;
    u8 k;

    name = gCardInfo.name;
    name = GetCurrentLanguageString(name);
    length = 0;
    offset = 0;
    flags = 0;
    word = name;
    while (name[offset] != 0 && name[offset] != '$')
    {
        if (!(flags & 0x40))
        {
            word = name + offset;
            wordStart = length;
        }
        if ((s8)name[offset] >= 0)
        {
            if (name[offset] == ' ' && !(flags & 0x80))
                flags &= 0xBF;
            else
                flags |= 0x40;
            offset++;
        }
        else
        {
            offset += 2;
            flags |= 0x40;
        }
        length++;
        if (length > 0x1E)
            flags |= 0x80;
    }
    remaining = 0;
    if (length > 0x1E)
    {
        remaining = length - wordStart;
        remaining |= 0x80;
        length = 0x1E;
    }
    else
        wordStart = length;
    // flags and offset are reused below as the output and character indexes
    flags = 0;
    offset = 0;
    for (; offset < length; offset++)
    {
        if ((offset & 3) == 2 && (remaining & 0x80))
        {
            for (k = 0; k < 2; k++)
            {
                if ((remaining & 0x7F) != 0)
                {
                    if ((s8)*word < 0)
                    {
                        buf[flags] = *word;
                        flags++;
                        word++;
                    }
                    buf[flags] = *word;
                    flags++;
                    word++;
                    remaining--;
                }
                else
                {
                    buf[flags] = ' ';
                    flags++;
                }
            }
        }
        if (offset < wordStart)
        {
            if ((s8)*name < 0)
            {
                buf[flags] = *name;
                flags++;
                name++;
            }
            buf[flags] = *name;
            flags++;
            name++;
        }
        else
        {
            buf[flags] = ' ';
            flags++;
        }
        if ((offset & 3) == 3 && (remaining & 0x80))
        {
            for (k = 0; k < 2; k++)
            {
                if ((remaining & 0x7F) != 0)
                {
                    if ((s8)*word < 0)
                    {
                        buf[flags] = *word;
                        flags++;
                        word++;
                    }
                    buf[flags] = *word;
                    flags++;
                    word++;
                    remaining--;
                }
                else
                {
                    buf[flags] = ' ';
                    flags++;
                }
            }
        }
    }
    buf[flags] = 0;
    if (remaining & 0x80)
        CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32], buf, 0x801);
    else
        CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32], buf, 0x901);
}
/*
static void PrintCardNameOnDetailScreen(void)
{
    u8 *name, *r3;
    u8 r2, r5, ip, sl, r7;

    name = GetCurrentLanguageString(gCardInfo.name);
    ip = 0;
    r5 = 0;
    r2 = 0;

    while (*name != 0 && *name != '$')
    {
        if (!(r2 & 0x40))
        {
            r3 = name + r5;
            sl = ip;
        }

        if (*name <= 127)
        {
            if (*name == ' ' && !(r2 & 0x80))
                r2 &= 0xbf;  //clear second highest bit
            else
                r2 |= 0x40;  //set second highest bit
            r5++;
        }
        else
        {
            r5 += 2;
            r2 |= 0x40; //set second highest bit
        }
        ip++;

        if (ip > 0x1E)
            r2 |= 0x80; //set highest bit
    }

    //_0800BA9A
    r7 = 0;
    if (ip > 0x1E)
    {
        r7 = ip - sl;
        r7 |= 0x80;    //set highest bit
        ip = 0x1E;
    }
    else
        sl = ip;

    r2 = 0;
    r5 = 0;

    if (ip >= 0)
}*/

/*
static void PrintCardCostOnDetailScreen(void)
{
    u8 i;
    u8* vram;

    ConvertU16ToDigitBuffer(gCardInfo.cost, DIGIT_FLAG_NONE);
    vram = &gBgVram.cbb1[128*32];

    for (i = 0; i < 10; i++)
    {
        if (gDigitBufferU16[i - 5] == DIGIT_TERMINATOR || i < 5)
            CopyCharTilesToVRAMBuffer(vram, 0x4081, 0x101);
        else
        {
            s32 arg1 = ((gDigitBufferU16[i - 5] + 0x824F) & 0xFF << 8) | ((gDigitBufferU16[i - 5] + 0x824F) & 0xFF00 >> 8);
            CopyCharTilesToVRAMBuffer(vram, arg1, 0x101);
        }

        if (i & 1)
            vram += 32 * 3;
        else
            vram += 32 * 1;
    }

}*/

static void PrintCardCostOnDetailScreen(void) {
  u8 i;
  u32 dst;
  s32 k;
  u8 *p;
  ConvertU16ToDigitBuffer(gCardInfo.cost, 0);
  dst = 0x2005400;
  for (i = 0; i < 10; i++) {
    p = gDigitBufferU16;
    k = i - 5;
    if (p[k] == 10 || i <= 4) {
      CopyCharTilesToVRAMBuffer((void*)dst, 0x4081, 0x101);
    } else {
      CopyCharTilesToVRAMBuffer((void*)dst, (((p[k] + 0x824f) & 0xff) << 8) | (((p[k] + 0x824f) & 0xff00) >> 8), 0x101);
    }
    if (i & 1)
      dst += 96;
    else
      dst += 32;
  }
}

void CopyCardDescriptionTilesToVram(void *src)  //print card description
{
    CpuFastSet(src, &gBgVram.cbb1[148*32], 140*32/4);
}

static void PrintCardAttributeOnDetailScreen(void)   //print summon (attribute) name
{
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[96*32], GetCardAttributeString(gCardInfo.attribute), 0x901);
}

static void PrintCardTypeOnDetailScreen(void)  //print type name
{
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[68*32], GetCardTypeString(gCardInfo.type), 0x901);
}

static u8 *GetCardName(unsigned short cardId)
{
    return gCardNames[cardId];
}

//unused? Japanese card names?
static u8* GetJapaneseCardName(unsigned short cardId)
{
    return gCardDescriptionPtrs[cardId];
}



//********split?*************
void ScaleBuyPriceToQty(void);
void ScaleSellPriceToQty(void);

void ScalePriceToQty(void)
{
    ScaleBuyPriceToQty();
    ScaleSellPriceToQty();
}

extern u64 gCardBasePrices[]; //base card prices

#if MOD_SHOP_LEVEL_DISCOUNT
unsigned GetDuelistLevel(void);

static void ApplyDuelistLevelShopDiscount(void)
{
    u32 discount;

    if (!gShopSelectedCard.buyPrice || !MOD_ON(SHOP_LEVEL_DISCOUNT))
        return;
    discount = (GetDuelistLevel() + 99) / 100 * 5;
    if (discount > 50)
        discount = 50;
    gShopSelectedCard.buyPrice = gShopSelectedCard.buyPrice * (100 - discount) / 100;
    if (!gShopSelectedCard.buyPrice)
        gShopSelectedCard.buyPrice = 1;
}
#endif

#if MOD_DYNAMIC_SHOP_PRICES
extern u32 gCardCosts[];

/* A card's shop price before stock is taken into account: 40 per deck cost. */
static u64 GetShopBasePrice(u16 cardId)
{
#if MOD_RANDOMIZE_CARD_COSTS
    u64 price = (u64)GetConfiguredCardCost(cardId) * 40;
#else
    u64 price = (u64)gCardCosts[cardId] * 40;
#endif

    if (!MOD_ON(DYNAMIC_SHOP_PRICES))
        return gCardBasePrices[cardId];
    return price ? price : 1;
}
#else
#define GetShopBasePrice(cardId) gCardBasePrices[cardId]
#endif

// TODO: rename to ScaleBuyPriceToQty -- dependency in code3.s
// the more of a card the shop has, the lower the buying price
void ScaleBuyPriceToQty(void)
{
    //TODO: mess around with equivalent arithmetic to see if it matches?
    u8 val = gShopSelectedCard.shopQty - 1;

    if (val < 250)
    {
        gShopSelectedCard.buyPrice = GetShopBasePrice(gShopSelectedCard.cardId) * (251 - gShopSelectedCard.shopQty) / 250;
        if (!gShopSelectedCard.buyPrice)
            gShopSelectedCard.buyPrice = 1;
    }
    else
        gShopSelectedCard.buyPrice = 0;
#if MOD_SHOP_LEVEL_DISCOUNT
    ApplyDuelistLevelShopDiscount();
#endif
}

// TODO: rename to ScaleSellPriceToQty -- dependency in code3.s
// the less of a card the shop has, the higher the selling price
void ScaleSellPriceToQty(void)
{
    if (gShopSelectedCard.shopQty < 250)
        gShopSelectedCard.sellPrice = GetShopBasePrice(gShopSelectedCard.cardId) * (250 - gShopSelectedCard.shopQty) / 5000;
    else
        gShopSelectedCard.sellPrice = GetShopBasePrice(gShopSelectedCard.cardId) / 5000;
    if (!gShopSelectedCard.sellPrice)
        gShopSelectedCard.sellPrice = 1;
}







// split? duel_trunk_menu.c
__attribute__((section(".rodata2"))) //todo: remove
const unsigned char gRomStringTiles_019[] = __(
  "{ENG}"
    "Cost "
  "{FRE}"
    "Coût "
  "{GER}"
    "Kost."
  "{ITA}"
    "Costo"
  "{SPA}"
    "Coste"
  "{JAP}"
    "コスト"
);
//static const unsigned char sFiller_80AEB2D[3] = {0};
__attribute__((section(".rodata2"))) //todo: remove
static const unsigned char gRomStringTiles_020[] = __("0123456789");

//TODO: delete after moving this code to duel_trunk_menu.c
extern unsigned char gCursorStepsB[];
extern unsigned char gCursorStepsA[];
extern unsigned char gCursorCoordYB[];
extern unsigned char gCursorCoordXB[];
extern unsigned char gNextUpOptionLowLevelAnteWarningPrompt[];
extern unsigned char gNextDownOptionLowLevelAnteWarningPrompt[];
extern unsigned char gCursorCoordYA[];
extern unsigned char gCursorCoordXA[];
extern unsigned char gNoAntePromptCursorUp[];
extern unsigned char gNoAntePromptCursorDown[];
extern unsigned char gTrunkCursorTileX[];
extern unsigned char gTrunkCursorTileY[];




static void InitDuelTrunkMenu (void);
static unsigned SelectionMenu (void);
static void CopyDuelTrunkSubmenuBgGfx (void);
static void SelectDetailsWhenChoosingCard (void);
static void SetSelectionMenuCursorOam (void);
static void SetLowLevelAntePromptCursorOam (void);
unsigned char TrySelectingAnte (void);
void ShowSingleCardAnteForbiddenMessage (void);
void ShowGodCardAnteForbiddenMessage (void);
static void CopyLowLevelAnteWarningBgGfx (void);
static void CopyOneOfKindAnteErrorBgGfx (void);
static void CopyGodCardAnteErrorBgGfx (void);
static void RefreshDuelTrunkSubmenuOnVBlank (void);
static void SetAnteErrorMessageCursorOam (void);
static unsigned NoAntePrompt (void);
static void CopyNoAntePromptBgGfx (void);
static void SetNoAntePromptCursorOam (void);
static void RefreshNoAntePromptOnVBlank (void);

extern u32 gTrunkMenuTileset[];
extern u8 gTrunkMenuBgPalette[];
extern u8 gTrunkTileGfxFrench[];
extern u8 gTrunkTileGfxGerman[];
extern u8 gTrunkTileGfxItalianSpanish[];
extern unsigned short gTrunkMenuBgTilemap[][30];
extern u8 gMenuTextTilesK[];

void LoadPalettes(void);
void LoadCharblock1(void);
extern unsigned short gTrunkBgRowsB[][30];
extern u8 gMenuTextTilesN[];
extern u8 gMenuTextTilesM[];
extern u8 gMenuTextTilesL[];
unsigned short GetNthCardOnScreen(u8);
void LoadVRAMForTrunkMenu(void);
void FadeOutAllMusic(unsigned short);
void InitTrunkData(void);
void InitDeckData(void);
void TrunkMenuDefaultSort(void);
s32 TrunkProcessInput(void);
void RunTrunkTask(u8);
void RefreshDuelTrunkMenu(); //TODO
void LoadTrunkCharblocks234PalettesAndOam(void);
void SetTrunkMenuVBlankCallbackForMode(u8);

void RunDuelTrunkSortingMenu(void);
void ReloadTrunkCharblocksAfterSortToggle(void);
void EmptyFunc_800ABE0(void);



int GetTrunkCardQty(unsigned short);
void SetVBlankCallback(void (*)(void));
void WaitForVBlank(void);
int TrunkSubmenuProcessInput(void);
void ClearCursorOam(void);
extern unsigned short gRomTileRows_012[][30];
extern u8 gTrunkTileIndexTable[];
extern u8 gMenuTextTilesO[];
unsigned short GetTileFromTileMapBuffer(u8, u8, unsigned short);
void SetTileInTileMapBuffer(u8, u8, unsigned short, unsigned short);
void LoadOam(void);


void DuelTrunkMenu (void)
{
    unsigned keepProcessing;

    FadeOutAllMusic(2);
    PlayMusic(SFX_TRANSITION_OVERWORLD_TO_ANTE);
    MosaicEffect();
    InitTrunkData();
    InitDeckData();
    TrunkMenuDefaultSort();
    PlayMusic(MUSIC_143);
    InitDuelTrunkMenu();

    keepProcessing = 1;
    while (keepProcessing)
    {
        switch (TrunkProcessInput())
        {
        case 0x40:
            RunTrunkTask(3);
            RefreshDuelTrunkMenu(3);
            LoadTrunkCharblocks234PalettesAndOam();
            SetTrunkMenuVBlankCallbackForMode(4);
            break;
        case 0x140:
            RunTrunkTask(5);
            RefreshDuelTrunkMenu(3);
            LoadTrunkCharblocks234PalettesAndOam();
            SetTrunkMenuVBlankCallbackForMode(4);
            break;
        case 0x80:
            RunTrunkTask(2);
            RefreshDuelTrunkMenu(3);
            LoadTrunkCharblocks234PalettesAndOam();
            SetTrunkMenuVBlankCallbackForMode(4);
            break;
        case 0x180:
            RunTrunkTask(4);
            RefreshDuelTrunkMenu(3);
            LoadTrunkCharblocks234PalettesAndOam();
            SetTrunkMenuVBlankCallbackForMode(4);
            break;
        case 1:
            if (!SelectionMenu())
                keepProcessing = 0;
            SetTrunkMenuVBlankCallbackForMode(7);
            break;
        case 2:
            if (!NoAntePrompt())
                keepProcessing = 0;
            SetTrunkMenuVBlankCallbackForMode(7);
            break;
        case 0x200:
            RunTrunkTask(6);
            RefreshDuelTrunkMenu(4);
            LoadTrunkCharblocks234PalettesAndOam();
            SetTrunkMenuVBlankCallbackForMode(4);
            break;
        case 8:
            RunDuelTrunkSortingMenu(); // SortingMenu
            RefreshDuelTrunkMenu(8);
            SetTrunkMenuVBlankCallbackForMode(8);
            break;
        case 4:
            RunTrunkTask(10);
            RefreshDuelTrunkMenu(7);
            SetTrunkMenuVBlankCallbackForMode(9);
            ReloadTrunkCharblocksAfterSortToggle();
            break;
        default:
            EmptyFunc_800ABE0();
            SetTrunkMenuVBlankCallbackForMode(5); //Set and execute vblank function (graphics function?)
        }
    }
    FadeOutMusic(2);
}

//unused?
static void ClearAnteCard (void) {
  gAnte = CARD_NONE;
}

static void InitDuelTrunkMenu (void) {
  gAnte = CARD_NONE;
  RefreshDuelTrunkMenu(); //TODO
  RefreshDuelTrunkMenu(2);
  SetTrunkMenuVBlankCallbackForMode(1);
  LoadVRAMForTrunkMenu();
  SetTrunkMenuVBlankCallbackForMode(3);
}

static unsigned SelectionMenu (void)
{
    unsigned keepProcessing, r5 = 1;
    gTrunkMenu.cursorState = 0;

    CopyDuelTrunkSubmenuBgGfx();
    SetSelectionMenuCursorOam();
    PlayMusic(SFX_SELECT);
    SetVBlankCallback(RefreshDuelTrunkSubmenuOnVBlank);
    WaitForVBlank();

    keepProcessing = 1;
    while (keepProcessing)
    {
        switch (TrunkSubmenuProcessInput())
        {
        case REPEAT_DPAD_UP:
            gTrunkMenu.cursorState = gCursorStepsB[gTrunkMenu.cursorState];
            SetSelectionMenuCursorOam();
            PlayMusic(SFX_MOVE_CURSOR);
            SetVBlankCallback(LoadOam);
            WaitForVBlank();
            break;
        case REPEAT_DPAD_DOWN:
            gTrunkMenu.cursorState = gCursorStepsA[gTrunkMenu.cursorState];
            SetSelectionMenuCursorOam();
            PlayMusic(SFX_MOVE_CURSOR);
            SetVBlankCallback(LoadOam);
            WaitForVBlank();
            break;
        case NEW_A_BUTTON:
            switch (gTrunkMenu.cursorState)
            {
            case DUEL_TRUNK_CURSOR_DETAILS:
                SelectDetailsWhenChoosingCard();
                break;
            case DUEL_TRUNK_CURSOR_ANTE:
                if (!TrySelectingAnte())
                  r5 = 0;
                keepProcessing = 0;
                break;
            case DUEL_TRUNK_CURSOR_EXIT:
                PlayMusic(SFX_SELECT);
                keepProcessing = 0;
                break;
            default:
                WaitForVBlank();
                break;
            }
            break;
        case NEW_B_BUTTON:
            PlayMusic(SFX_CANCEL);
            keepProcessing = 0;
            break;
        default:
            WaitForVBlank();
            break;
        }
    }
    ClearCursorOam();
    return r5;
}

unsigned char LowLevelAntePrompt (void)
{
    unsigned keepProcessing, selectNo = 1;
    gTrunkMenu.cursorState = 0;

    CopyLowLevelAnteWarningBgGfx();
    SetLowLevelAntePromptCursorOam();
    PlayMusic(SFX_SELECT);
    SetVBlankCallback(RefreshDuelTrunkSubmenuOnVBlank);
    WaitForVBlank();

    keepProcessing = 1;
    while (keepProcessing)
    {
        switch (TrunkSubmenuProcessInput())
        {
        case REPEAT_DPAD_UP:
            gTrunkMenu.cursorState = gNextUpOptionLowLevelAnteWarningPrompt[gTrunkMenu.cursorState];
            SetLowLevelAntePromptCursorOam();
            PlayMusic(SFX_MOVE_CURSOR);
            SetVBlankCallback(LoadOam);
            WaitForVBlank();
            break;
        case REPEAT_DPAD_DOWN:
            gTrunkMenu.cursorState = gNextDownOptionLowLevelAnteWarningPrompt[gTrunkMenu.cursorState];
            SetLowLevelAntePromptCursorOam();
            PlayMusic(SFX_MOVE_CURSOR);
            SetVBlankCallback(LoadOam);
            WaitForVBlank();
            break;
        case NEW_A_BUTTON:
            switch (gTrunkMenu.cursorState)
            {
            case 0: // NO
                PlayMusic(SFX_SELECT);
                keepProcessing = 0;
                break;
            case 1: // YES
                PlayMusic(SFX_TRANSITION_TRUNK_TO_DUEL);
                selectNo = 0;
                keepProcessing = 0;
                break;
            default:
                WaitForVBlank();
                break;
            }
            break;
        case NEW_B_BUTTON:
            PlayMusic(SFX_CANCEL);
            keepProcessing = 0;
            break;
        default:
            WaitForVBlank();
            break;
        }
    }
    return selectNo;
}

static void CopyDuelTrunkSubmenuBgGfx(void)
{
    u8 i;
    unsigned short r7;

    for (i = 0; i < 20; i++)
        CpuCopy32(gRomTileRows_012[i], &(((struct Sbb*)&gBgVram)->sbbF[i])/*fix*/, 60);

    CpuFill16(0, gBgVram.cbb1, 32);
    r7 = GetTileFromTileMapBuffer(9, 9, 0x7800) & 0xFF00;

    for (i = 0; i < 20; i++)
    {
        SetTileInTileMapBuffer(i + 9, 11, 0x7800, (gTrunkTileIndexTable[i] + 21) | r7);
        SetTileInTileMapBuffer(i + 9, 12, 0x7800, (gTrunkTileIndexTable[i] + 23) | r7);
        SetTileInTileMapBuffer(i + 9, 13, 0x7800, (gTrunkTileIndexTable[i] + 61) | r7);
        SetTileInTileMapBuffer(i + 9, 14, 0x7800, (gTrunkTileIndexTable[i] + 63) | r7);
    }
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32]/*fix*/, gMenuTextTilesO, 0x900);
}

static void SelectDetailsWhenChoosingCard (void)
{
    SetCardInfo(GetNthCardOnScreen(2));
    PlayMusic(SFX_SELECT);
    ShowCardDetailView();
    RefreshDuelTrunkMenu(0);
    RefreshDuelTrunkMenu(2);
    SetTrunkMenuVBlankCallbackForMode(1);
    LoadVRAMForTrunkMenu();
    CopyDuelTrunkSubmenuBgGfx();
    SetSelectionMenuCursorOam();
    SetVBlankCallback(RefreshDuelTrunkSubmenuOnVBlank);
    WaitForVBlank();
}

//same as in trunk.c?
extern struct OamData gOamBuffer[];
static void SetSelectionMenuCursorOam (void) {
  u32 *oam = (u32*)&gOamBuffer[6];
  oam[0] = gCursorCoordYB[gTrunkMenu.cursorState] |
           gCursorCoordXB[gTrunkMenu.cursorState] << 16 |
           0x40000000;
  oam[1] = 0xC120;
  oam[2] = gCursorCoordYB[gTrunkMenu.cursorState] |
           gCursorCoordXB[gTrunkMenu.cursorState] << 16 |
           0x40000800;
  oam[3] = 0x120;
}

static void SetLowLevelAntePromptCursorOam (void) {
  u32 *oam = (u32*)&gOamBuffer[6];
  oam[0] = gCursorCoordYA[gTrunkMenu.cursorState] |
           gCursorCoordXA[gTrunkMenu.cursorState] << 16 |
           0x40000000;
  oam[1] = 0xC120;
  oam[2] = gCursorCoordYA[gTrunkMenu.cursorState] |
           gCursorCoordXA[gTrunkMenu.cursorState] << 16 |
           0x40000800;
  oam[3] = 0x120;
}

unsigned char TrySelectingAnte (void) {
  unsigned selectionFailed = 1;
  unsigned short cardId = GetNthCardOnScreen(2);
  if (GetTrunkCardQty(cardId) < (MOD_ON(ANTE_LAST_COPY) ? 1 : 2))
    ShowSingleCardAnteForbiddenMessage(); // one of a kind card can't be made an ante
  else if (IsGodCard(cardId) == 1)
    ShowGodCardAnteForbiddenMessage();
  else if (!IsNormalAnte(cardId)) {
    if (!LowLevelAntePrompt()) {
      selectionFailed = 0;
      gAnte = cardId;
    }
  }
  else {
    selectionFailed = 0;
    gAnte = cardId;
    PlayMusic(SFX_TRANSITION_TRUNK_TO_DUEL);
  }
  WaitForVBlank();
  return selectionFailed;
}

void ShowSingleCardAnteForbiddenMessage (void)
{
    gTrunkMenu.cursorState = 0;
    CopyOneOfKindAnteErrorBgGfx();
    PlayMusic(SFX_FORBIDDEN);
    SetAnteErrorMessageCursorOam();
    SetVBlankCallback(RefreshDuelTrunkSubmenuOnVBlank);
    WaitForVBlank();
    {
        unsigned v, r;
        while ((r=TrunkSubmenuProcessInput()<<16), //TODO: fakematch
               v=0x30000,
               !(v &= r))
            WaitForVBlank();
    }

    PlayMusic(SFX_CANCEL);
}

void ShowGodCardAnteForbiddenMessage(void)
{

    gTrunkMenu.cursorState = 0;
    CopyGodCardAnteErrorBgGfx();
    PlayMusic(SFX_FORBIDDEN);
    SetAnteErrorMessageCursorOam();
    SetVBlankCallback(RefreshDuelTrunkSubmenuOnVBlank);
    WaitForVBlank();
    {
        unsigned v, r;
        while ((r=TrunkSubmenuProcessInput()<<16),  //fakematch
               v=0x30000,
               !(v &= r))
            WaitForVBlank();
    }

    PlayMusic(SFX_CANCEL);
}

static void CopyLowLevelAnteWarningBgGfx(void)
{
    u8 i;

    for (i = 0; i < 20; i++)
      CpuCopy32(gTrunkBgRowsB[i], &(((struct Sbb*)&gBgVram)->sbbF[i])/*fix*/, 60);

    CpuFill16(0, gBgVram.cbb1, 32);
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32]/*fix*/, gMenuTextTilesN, 0x900);
}

static void CopyOneOfKindAnteErrorBgGfx(void)
{
    u32 i;

    for (i = 0; i < 20; i++)
      CpuCopy32(gTrunkBgRowsB[i], &(((struct Sbb*)&gBgVram)->sbbF[i])/*fix*/, 60);

    CpuFill16(0, gBgVram.cbb1, 32);
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32]/*fix*/, gMenuTextTilesM, 0x900);
}

static void CopyGodCardAnteErrorBgGfx(void)
{
    u32 i;

    for (i = 0; i < 20; i++)
        CpuCopy32(gTrunkBgRowsB[i], &(((struct Sbb*)&gBgVram)->sbbF[i])/*fix*/, 60);

    CpuFill16(0, gBgVram.cbb1, 32);
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32]/*fix*/, gMenuTextTilesL, 0x900);
}

static void RefreshDuelTrunkSubmenuOnVBlank(void)
{
    LoadPalettes();
    LoadOam();
    LoadCharblock1();
    REG_DISPCNT = DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_OBJWIN_ON;
    REG_BLDALPHA = 6;
    REG_BLDY = 10;
    REG_BLDCNT |= 8; //todo
}

static void SetAnteErrorMessageCursorOam (void) {
  u32 *oam = (u32*)&gOamBuffer[6];
  oam[0] = 0x40F000A0;
  oam[1] = 0xC120;
  oam[2] = 0x40F008A0;
  oam[3] = 0x120;
}

static unsigned NoAntePrompt (void) {
  unsigned noAnte, keepProcessing;
  gTrunkMenu.cursorState = DUEL_TRUNK_ANTE_NO;
  noAnte = 1;
  CopyNoAntePromptBgGfx();
  SetNoAntePromptCursorOam();
  PlayMusic(SFX_SELECT);
  SetVBlankCallback(RefreshNoAntePromptOnVBlank);
  WaitForVBlank();

  keepProcessing = 1;
  while (keepProcessing)
  {
      switch (TrunkSubmenuProcessInput())
      {
      case 0x40:
          gTrunkMenu.cursorState = gNoAntePromptCursorUp[gTrunkMenu.cursorState];
          PlayMusic(SFX_MOVE_CURSOR);
          SetNoAntePromptCursorOam();
          SetVBlankCallback(LoadOam);
          WaitForVBlank();
          break;
      case 0x80:
          gTrunkMenu.cursorState = gNoAntePromptCursorDown[gTrunkMenu.cursorState];
          PlayMusic(SFX_MOVE_CURSOR);
          SetNoAntePromptCursorOam();
          SetVBlankCallback(LoadOam);
          WaitForVBlank();
          break;
      case 1:
          switch (gTrunkMenu.cursorState)
          {
          case DUEL_TRUNK_ANTE_YES:
              noAnte = 0;
              PlayMusic(SFX_TRANSITION_TRUNK_TO_DUEL);
              break;
          default:
              PlayMusic(SFX_SELECT);
              break;
          }
          keepProcessing = 0;
          break;
      case 2:
          PlayMusic(SFX_CANCEL);
          keepProcessing = 0;
          break;
      default:
          WaitForVBlank();
          break;
      }
  }
  ClearCursorOam();
  return noAnte;
}

static void CopyNoAntePromptBgGfx (void)
{
    u8 i;
    unsigned short sb, r7;

    for (i = 0; i < 20; i++)
        CpuCopy32(gTrunkBgRowsB[i], &(((struct Sbb*)&gBgVram)->sbbF[i])/*fix*/, 60);

    CpuFill16(0, gBgVram.cbb1, 32);
    sb = GetTileFromTileMapBuffer(0, 3, 0x7800);
    r7 = GetTileFromTileMapBuffer(3, 7, 0x7800) & 0xFF00;

    for (i = 0; i < 28; i++)
    {
        SetTileInTileMapBuffer(i + 1, 7, 0x7800, (gTrunkTileIndexTable[i] + 1) | r7);
        SetTileInTileMapBuffer(i + 1, 8, 0x7800, (gTrunkTileIndexTable[i] + 3) | r7);
        SetTileInTileMapBuffer(i + 1, 9, 0x7800, (gTrunkTileIndexTable[i] + 57) | r7);
        SetTileInTileMapBuffer(i + 1, 10, 0x7800, (gTrunkTileIndexTable[i] + 59) | r7);
    }

    for (i = 0; i < 4; i++)
    {
        SetTileInTileMapBuffer(i + 12, 12, 0x7800, (gTrunkTileIndexTable[i] + 113) | r7);
        SetTileInTileMapBuffer(i + 12, 13, 0x7800, (gTrunkTileIndexTable[i] + 115) | r7);
        SetTileInTileMapBuffer(i + 12, 14, 0x7800, (gTrunkTileIndexTable[i] + 121) | r7);
        SetTileInTileMapBuffer(i + 12, 15, 0x7800, (gTrunkTileIndexTable[i] + 123) | r7);
    }

    for (i = 0; i < 2; i++)
    {
        SetTileInTileMapBuffer(i + 16, 12, 0x7800, sb);
        SetTileInTileMapBuffer(i + 16, 13, 0x7800, sb);
        SetTileInTileMapBuffer(i + 16, 14, 0x7800, sb);
        SetTileInTileMapBuffer(i + 16, 15, 0x7800, sb);
    }
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32]/*fix*/, gMenuTextTilesK, 0x900);
}

static void SetNoAntePromptCursorOam (void) {
  u32 *oam = (u32*)&gOamBuffer[6];
  oam[0] = gTrunkCursorTileX[gTrunkMenu.cursorState] |
           gTrunkCursorTileY[gTrunkMenu.cursorState] << 16 |
           0x40000000;
  oam[1] = 0xC120;
  oam[2] = gTrunkCursorTileX[gTrunkMenu.cursorState] |
           gTrunkCursorTileY[gTrunkMenu.cursorState] << 16 |
           0x40000800;
  oam[3] = 0x120;
}

static void RefreshNoAntePromptOnVBlank (void)
{
    LoadPalettes();
    LoadOam();
    LoadCharblock1();
    REG_DISPCNT = DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_OBJWIN_ON;
    REG_BLDALPHA = 6;
    REG_BLDY = 10;
    REG_BLDCNT |= 8; //todo
}

//same function as CopyTrunkMenuBgGfx
void CopyDuelTrunkMenuBgGfx (void)
{
    u8 i;

    LZ77UnCompWram(gTrunkMenuTileset, gBgVram.cbb0);

    switch (gLanguage)
    {
    case FRENCH:
        CpuFastSet(gTrunkTileGfxFrench, gBgVram.cbb0, 0x48);
        CpuFastSet(&gTrunkTileGfxFrench[32*9], &gBgVram.cbb0[32*30], 0x48);
        CpuFastSet(&gTrunkTileGfxFrench[32*18], &gBgVram.cbb0[32*60], 0x48);
        CpuFastSet(&gTrunkTileGfxFrench[32*27], &gBgVram.cbb0[32*10], 0x50);
        break;
    case GERMAN:
        CpuFastSet(gTrunkTileGfxGerman, gBgVram.cbb0, 0x48);
        CpuFastSet(&gTrunkTileGfxGerman[32*9], &gBgVram.cbb0[32*30], 0x48);
        CpuFastSet(&gTrunkTileGfxGerman[32*18], &gBgVram.cbb0[32*60], 0x48);
        CpuFastSet(&gTrunkTileGfxGerman[32*27], &gBgVram.cbb0[32*10], 0x50);
        break;
    case ITALIAN:
        CpuFastSet(gTrunkTileGfxItalianSpanish, gBgVram.cbb0, 0x48);
        CpuFastSet(&gTrunkTileGfxItalianSpanish[32*9], &gBgVram.cbb0[32*30], 0x48);
        CpuFastSet(&gTrunkTileGfxItalianSpanish[32*18], &gBgVram.cbb0[32*60], 0x48);
        CpuFastSet(&gTrunkTileGfxItalianSpanish[32*27], &gBgVram.cbb0[32*10], 0x50);
        break;
    case SPANISH:
        CpuFastSet(gTrunkTileGfxItalianSpanish, gBgVram.cbb0, 0x48);
        CpuFastSet(&gTrunkTileGfxItalianSpanish[32*9], &gBgVram.cbb0[32*30], 0x48);
        CpuFastSet(&gTrunkTileGfxItalianSpanish[32*18], &gBgVram.cbb0[32*60], 0x48);
        CpuFastSet(&gTrunkTileGfxItalianSpanish[32*37], &gBgVram.cbb0[32*10], 0x50);
        break;
    }

    for (i = 0; i < 20; i++)
        CpuCopy32(gTrunkMenuBgTilemap[i], &((struct Sbb*)&gBgVram)->sbb7[i], 60);

    CpuCopy32(gTrunkMenuBgPalette, gPaletteBuffer, 128);
    CpuFill16(0, gBgVram.sbb18, 32);
}

extern unsigned short gSortMenuTilemap[][30];
extern u8 gMenuTextTilesI[];

void CopyDuelSortingMenuBgGfx(void)
{
    u8 i;
    unsigned short r8, sb;

    for (i = 0; i < 20; i++)
        CpuCopy32(gSortMenuTilemap[i], &(((struct Sbb*)&gBgVram)->sbbF[i])/*fix*/, 60);

    CpuFill16(0, gBgVram.cbb1, 32);

    sb = GetTileFromTileMapBuffer(0, 2, 0x7800);
    r8 = GetTileFromTileMapBuffer(2, 2, 0x7800) & 0xFF00;

    for (i = 0; i < 6; i++)
    {
        SetTileInTileMapBuffer(i + 4, 6, 0x7800, (gTrunkTileIndexTable[i] + 29) | r8);
        SetTileInTileMapBuffer(i + 4, 7, 0x7800, (gTrunkTileIndexTable[i] + 31) | r8);
        SetTileInTileMapBuffer(i + 4, 8, 0x7800, (gTrunkTileIndexTable[i] + 61) | r8);
        SetTileInTileMapBuffer(i + 4, 9, 0x7800, (gTrunkTileIndexTable[i] + 63) | r8);
        SetTileInTileMapBuffer(i + 4, 10, 0x7800, (gTrunkTileIndexTable[i] + 93) | r8);
        SetTileInTileMapBuffer(i + 4, 11, 0x7800, (gTrunkTileIndexTable[i] + 95) | r8);
    }

    for (i = 0; i < 8; i++)
    {
        SetTileInTileMapBuffer(i + 4, 12, 0x7800, (gTrunkTileIndexTable[i] + 125) | r8);
        SetTileInTileMapBuffer(i + 4, 13, 0x7800, (gTrunkTileIndexTable[i] + 127) | r8);
        SetTileInTileMapBuffer(i + 16, 12, 0x7800, (gTrunkTileIndexTable[i] + 141) | r8);
        SetTileInTileMapBuffer(i + 16, 13, 0x7800, (gTrunkTileIndexTable[i] + 143) | r8);
        SetTileInTileMapBuffer(i + 4, 17, 0x7800, (gTrunkTileIndexTable[i] + 177) | r8);
        SetTileInTileMapBuffer(i + 4, 18, 0x7800, (gTrunkTileIndexTable[i] + 179) | r8);
    }

    for (i = 0; i < 4; i++)
    {
        SetTileInTileMapBuffer(i + 10, 6, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 7, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 8, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 9, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 10, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 11, 0x7800, sb);
    }

    for (i = 0; i < 2; i++)
    {
        SetTileInTileMapBuffer(i + 12, 12, 0x7800, sb);
        SetTileInTileMapBuffer(i + 12, 13, 0x7800, sb);
    }

    for (i = 0; i < 10; i++)
    {
        SetTileInTileMapBuffer(i + 16, 6, 0x7800, (gTrunkTileIndexTable[i] + 41) | r8);
        SetTileInTileMapBuffer(i + 16, 7, 0x7800, (gTrunkTileIndexTable[i] + 43) | r8);
        SetTileInTileMapBuffer(i + 16, 8, 0x7800, (gTrunkTileIndexTable[i] + 73) | r8);
        SetTileInTileMapBuffer(i + 16, 9, 0x7800, (gTrunkTileIndexTable[i] + 75) | r8);
        SetTileInTileMapBuffer(i + 16, 10, 0x7800, (gTrunkTileIndexTable[i] + 105) | r8);
        SetTileInTileMapBuffer(i + 16, 11, 0x7800, (gTrunkTileIndexTable[i] + 107) | r8);
    }

    for (i = 0; i < 10; i++)
    {
        SetTileInTileMapBuffer(i + 16, 14, 0x7800, (gTrunkTileIndexTable[i] + 193) | r8);
        SetTileInTileMapBuffer(i + 16, 15, 0x7800, (gTrunkTileIndexTable[i] + 195) | r8);
        SetTileInTileMapBuffer(i + 4, 14, 0x7800, (gTrunkTileIndexTable[i] + 157) | r8);
        SetTileInTileMapBuffer(i + 4, 15, 0x7800, (gTrunkTileIndexTable[i] + 159) | r8);
    }
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32]/*fix*/, gMenuTextTilesI, 0x900);
}

extern u8 gMenuTextTilesH[];
extern u8 gMenuTextTilesG[];
u32 GetDeckCapacity(void);


union N {
  u8 a[0x4000]; //2d array?
  unsigned short b[0x2000]; //3d array?
}extern gVr;

void DrawDuelTrunkMenuHeader(void)
{
    u8 i;

    CpuFill16(0, gVr.a + 0x8000, 32);
    CpuFill16(0, gVr.a + 0xB800, 0x800);
    CopyStringTilesToVRAMBuffer(gVr.a + 0x8020, gMenuTextTilesH, 0x801);
    CopyStringTilesToVRAMBuffer(gVr.a + 0x8040, gMenuTextTilesG, 0x901);
    gVr.b[0x5C2F] = 0x5001; //slash
    ConvertU16ToDigitBuffer(GetDeckCapacity(), DIGIT_FLAG_NONE);

    for (i = 0; i < 5; i++)
      gVr.b[i + 0x5C30] = gDigitBufferU16[i] + 0x5209; //deck capacity digits
    gVr.b[0x5C38] = 0x5001; //slash
    gVr.b[0x5C39] = 0x520D; //4
    gVr.b[0x5C3A] = 0x5209; //0
}
/*
void LoadDuelTrunkMenuIcons (void) {
  unsigned char i, r4, r7;
  CpuCopy32(gTrunkCharPalette, gPaletteBuffer + 0x50, 32);
  CpuCopy32(gTrunkPalette2, gPaletteBuffer + 0x40, 32);
  CpuCopy32(gStarTile, gVr.a + 0xC020, 32);
  CpuCopy32(gSwordTile, gVr.a + 0xC040, 32);
  CpuCopy32(gShieldTile, gVr.a + 0xC060, 32);
  CopyStringTilesToVRAMBuffer(gVr.a + 0xC080, gRomStringTiles_019, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.a + 0xC120, gRomStringTiles_020, 0x1801);
  for (i = 0; i < 12; i++)
    CpuCopy32(gAttributeIconTiles[i][gLanguage], gVr.a + 0xC000 + (i * 4 + 19) * 32, 128);
  for (r4 = 0, i = 0; i < 24; i++) {
    if (i == 21 || i == 22 || i == 23) {
      CpuCopy32(gTypeIconTiles[i][gLanguage], gVr.a + 0xC000 + (r4 + 67) * 32, 256);
      r4 += 8;
    }
    else {
      CpuCopy32(gTypeIconTiles[i][gLanguage], gVr.a + 0xC000 + (r4 + 67) * 32, 256);
      r4 += 4;
    }
  }
  CpuFill16(0, gVr.b + 0x7C00, 0x800);
  for (i = 0; i < 20; i++)
    CpuCopy32(gTrunkBgRowsA[i], gVr.b + 0x7C00 + i * 32, 60);
  //r8 = gVr.b
  for (r7 = 0; r7 < 5; r7++) {
    //sp4 = r7 + 1 (r7++)
    //ip = r7 * 3
    //sb = r7 * 40
    //sl = r7 * 40 + 0x50F8
    for (i = 0; i < 7; i++) {
      unsigned char r6 = 0;
      int r3;
      if (r7 > 1) {
        r6 = 2;
        if (r7 == 2)
          r6 = 1;
      }
      //r3 = i * 2
      //r2 = (r6 + 3 + ip) * 32
      //sp8 = r2 + 0x7C02 + r3
      gVr.b[0x7C02 + (r6 + 3 + r7 * 3) * 32 + i * 2] = i * 4 + 0x50F8 + r7 * 40;
      gVr.b[0x7C03 + (r6 + 3 + r7 * 3) * 32 + i * 2] = i * 4 + 0x50F8 + r7 * 40 +1;
      gVr.b[0x7C02 + (r6 + 4 + r7 * 3) * 32 + i * 2] = i * 4 + 0x50F8 + r7 * 40 +2;
      gVr.b[0x7C03 + (r6 + 4 + r7 * 3) * 32 + i * 2] = i * 4 + 0x50F8 + r7 * 40 +3;
    }
  }
}*/

void LoadDuelTrunkMenuIcons(void)
{
    unsigned char i, r4, r7;
    int tileTmp;
    CpuCopy32(gTrunkCharPalette, gPaletteBuffer + 0x50, 32);
    CpuCopy32(gTrunkPalette2, gPaletteBuffer + 0x40, 32);
    CpuCopy32(gStarTile, gVr.a + 0xC020, 32);
    CpuCopy32(gSwordTile, gVr.a + 0xC040, 32);
    CpuCopy32(gShieldTile, gVr.a + 0xC060, 32);
    CopyStringTilesToVRAMBuffer(gVr.a + 0xC080, gRomStringTiles_019, 0x801);
    CopyStringTilesToVRAMBuffer(gVr.a + 0xC120, gRomStringTiles_020, 0x1801);
    for (i = 0; i < 12; i++)
        CpuCopy32(gAttributeIconTiles[i][gLanguage], gVr.a + 0xC000 + (i * 4 + 19) * 32, 128);
    for (r4 = 0, i = 0; i < 24; i++) {
        if ((u8)(i - 21) <= 2) {
            CpuCopy32(gTypeIconTiles[i][gLanguage], gVr.a + 0xC000 + (r4 + 67) * 32, 256);
            r4 += 8;
        } else {
            CpuCopy32(gTypeIconTiles[i][gLanguage], gVr.a + 0xC000 + (r4 + 67) * 32, 128);
            r4 += 4;
        }
    }
    CpuFill16(0, gVr.b + 0x7C00, 0x800);
    for (i = 0; i < 20; i++)
        CpuCopy32(gTrunkBgRowsA[i], gVr.b + 0x7C00 + i * 32, 60);
    {
        unsigned int relPlus3, relPlus4;
        for (r7 = 0; r7 < 5; r7++) {
            for (i = 0; i < 7; i++) {
                unsigned char rel = 0;
                if (r7 > 1) {
                    rel = 2;
                    if (r7 == 2)
                        rel = 1;
                }
                gVr.b[(0x7C02 + i * 2) + (r7 * 3 + (relPlus3 = rel + 3)) * 32] = i * 4 + 0x50F8 + r7 * 40;
                gVr.b[(0x7C03 + i * 2) + (r7 * 3 + relPlus3) * 32] = i * 4 + (tileTmp = r7 * 40 + 0x50F8) + 1;
                gVr.b[(0x7C02 + i * 2) + (r7 * 3 + (relPlus4 = rel + 4)) * 32] = i * 4 + tileTmp + 2;
                gVr.b[(0x7C03 + i * 2) + (r7 * 3 + relPlus4) * 32] = i * 4 + tileTmp + 3;
            }
        }
    }
    CopyMiniCardPalette(gPaletteBuffer + 0x100);
}

unsigned short GetDuelTrunkCardQtyTileAttribute (unsigned short);
unsigned char GetTrunkCardQuantity (unsigned short);
unsigned char GetDeckCardQty (unsigned short);
unsigned short GetPlayerDeckCost (void);
unsigned char GetPlayerDeckSize (void);
void SetTrunkScrollbarPosition (void);
void UpdateListScrollbarThumbOam (void);
extern struct OamData gOamBuffer[];

/*
// only need to fix a regswap to match
void DrawDuelTrunkCardList (void) {
  unsigned char sp[41]; //(20 actual characters * 2 bytes + null terminator)
  unsigned char i; //r7
  unsigned char r3;
  struct OamData* oam;
  unsigned char r6;
  unsigned r6_2;
  const unsigned char* cardName;
  unsigned short sp30;
  unsigned char r4_2;
  unsigned char r4;

  CpuFill32(0, gVr.b + 0xDF00 / 2, 0x1900);
  for (i = 0; i < 5; i++) {
    sp30 = GetDuelTrunkCardQtyTileAttribute(GetNthCardOnScreen(i));
    SetCardInfo(GetNthCardOnScreen(i));
    r4 = 0; //above current (selected) card
    if (i > 1) {
      r4 = 2; //below current (selected) card
      if (i == 2)
        r4 = 1; //selected card
    }
    ConvertU16ToDigitBuffer(gCardInfo.id, 1);
    //r8 = i * 2
    //sb = r4 + 2
    //sl = i * 4
    //sp38 = r4 + 3
    //sp3C = r4 + 4
    //sp44 = i / 4
    //sp40 = i * 8
    //sp48 = i * 32
    //sp34 = i + 1 (i++)
    //r6 = gVr

    //r2 = (i * 3 + r4 + 2) * 32;
    for (r3 = 0; r3 < 4; r3++) //_0800D062
      gVr.b[0x7C01 + r3 + (i * 96 + (r4 + 2) * 32)] = gDigitBufferU16[r3] + 9 | 0x5000;

    //****reg swap here*******
    cardName = gCardInfo.name;
    cardName = GetCurrentLanguageString(cardName);

    r6 = 0, r3 = 0, r4_2 = 0;
    while (cardName[r3] != 0 && cardName[r3] != 0x24) {
      if (cardName[r3] <= 127) {
        if (r6 < 20) {
          sp[r4_2] = cardName[r3];
          r4_2++;
        }
        r3++;
      }
      else {
        if (r6 < 20) {
          sp[r4_2] = cardName[r3];
          sp[r4_2 + 1] = cardName[r3 + 1];
          r4_2 += 2;
        }
        r3 += 2;
      }
      r6++;
    }
    sp[r4_2] = 0;
    r6_2 = (i * 0x280 + 0xF80);
    CopyStringTilesToVRAMBuffer(gVr.b + 0x6000 + r6_2, sp, 0x901);

    //r2 = (i * 3 + r4 + 2) * 32;
    for (r3 = 0; r3 < 12; r3++) {
      if (r3 < gCardInfo.level)
        gVr.b[0x7C10 - r3 + ((r4 + 2) * 32 + i * 96)] = 0x5001;
      else
        gVr.b[0x7C10 - r3 + ((r4 + 2) * 32 + i * 96)] = 0x5000;
    }
    ConvertU16ToDigitBuffer(GetTrunkCardQuantity(gCardInfo.id), 1);

    //r2 = (i * 3 + r4 + 3) * 32;
    for (r3 = 0; r3 < 3; r3++)
      gVr.b[0x7C17 + r3 + ((r4 + 3) * 32 + i * 96)] = gDigitBufferU16[r3] + 9 | sp30;
    ConvertU16ToDigitBuffer(GetDeckCardQty(gCardInfo.id), 0);

    //r2 = (i * 3 + r4 + 4) * 32;
    for (r3 = 0; r3 < 3; r3++)
      gVr.b[0x7C17 + r3 + ((r4 + 4) * 32 + i * 96)] = gDigitBufferU16[r3 + 2] + 9 | 0x5000;
    CopyMiniCardTiles(gVr.b + ((i % 4 * 256) | (i / 4 * 4096) + 0x10400) / 2, gCardInfo.id);
    oam = gOamBuffer + i;
    oam->shape = 0; //TODO: use define
    oam->size = 2; //^
    if (i == 2)
      oam->objMode = 1; //^
    else
      oam->objMode = 0; //^
    oam->bpp = 1; //^
    oam->priority = 2;
    oam->y = i * 32 + 12;
    oam->x = 210;
    oam->tileNum = i % 4 * 8 + 32 + i / 4 * 128;
  }
  //_0800D2C8
  ConvertU16ToDigitBuffer(GetPlayerDeckCost(), 0);
  for (r3 = 0; r3 < 5; r3++)
    gVr.b[0x5C2A + r3] = gDigitBufferU16[r3] + 0x5209;
  ConvertU16ToDigitBuffer(GetPlayerDeckSize(), 0);
  for (r3 = 0; r3 < 2; r3++)
    gVr.b[0x5C36 + r3] = gDigitBufferU16[r3 + 3] + 0x5209;
  SetTrunkScrollbarPosition();
  UpdateListScrollbarThumbOam();
}




/*
r8 = (i * 3 + r1 + 3) * 32
sb = 0x00007C10
*/
