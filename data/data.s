    .section .rodata


// cutscenes.c start
    .global gCreditsTileset
gCreditsTileset:
    .incbin "baserom.gba", 0x5D2B0, 0x4AB0

    .global gDataBlock_0003
gDataBlock_0003:
    .incbin "baserom.gba", 0x61D60, 0x140

    .global gDataBlock_0004
gDataBlock_0004:
    .incbin "baserom.gba", 0x61EA0, 0x100

    .global gDataBlock_0005
gDataBlock_0005:
    .incbin "baserom.gba", 0x61FA0, 0x280

    .global gDataBlock_0006
gDataBlock_0006:
    .incbin "baserom.gba", 0x62220, 0x200

    .global gDataBlock_0007
gDataBlock_0007:
    .incbin "baserom.gba", 0x62420, 0x280

    .global gDataBlock_0008
gDataBlock_0008:
    .incbin "baserom.gba", 0x626A0, 0x280

    .global gDataBlock_0009
gDataBlock_0009:
    .incbin "baserom.gba", 0x62920, 0x280

    .global gDataBlock_0010
gDataBlock_0010:
    .incbin "baserom.gba", 0x62BA0, 0x300

    .global gDataBlock_0011
gDataBlock_0011:
    .incbin "baserom.gba", 0x62EA0, 0x200

    .global gDataBlock_0012
gDataBlock_0012:
    .incbin "baserom.gba", 0x630A0, 0x2C0

    .global gDataBlock_0013
gDataBlock_0013:
    .incbin "baserom.gba", 0x63360, 0x380

    .global gDataBlock_0014
gDataBlock_0014:
    .incbin "baserom.gba", 0x636E0, 0x2C0

    .global gDataBlock_0015
gDataBlock_0015:
    .incbin "baserom.gba", 0x639A0, 0x180

    .global gDataBlock_0016
gDataBlock_0016:
    .incbin "baserom.gba", 0x63B20, 0x100

    .global gDataBlock_0017
gDataBlock_0017:
    .incbin "baserom.gba", 0x63C20, 0x100

    .global gDataBlock_0018
gDataBlock_0018:
    .incbin "baserom.gba", 0x63D20, 0x80

@credits tilemaps end

    .global gCreditsPalette
gCreditsPalette:
    .incbin "baserom.gba", 0x63DA0, 0x200

    .global gCreditsPageTable
gCreditsPageTable:
    .incbin "baserom.gba", 0x63FA0, 0x20

    .global gRomTileRows_002
gRomTileRows_002:
    .incbin "baserom.gba", 0x63FC0, 0x78

    .global gRomPalette_001 @unk palette
gRomPalette_001:
    .incbin "baserom.gba", 0x64038, 0x20

// cutscenes.c end




// worldmap.c start

    .global gWorldMapTiles
gWorldMapTiles:
    .incbin "baserom.gba", 0x64058, 0x2518

    .global gWorldMapPalette
gWorldMapPalette:
    .incbin "baserom.gba", 0x66570, 0x180

    .global gWorldMapTilemap
gWorldMapTilemap:
    .incbin "baserom.gba", 0x666F0, 0x4B0

    .global gVramRowsA
gVramRowsA:
    .incbin "baserom.gba", 0x66BA0, 0xF00

    .global gDataBlock_0019
gDataBlock_0019:
    .incbin "baserom.gba", 0x67AA0, 0xF00

    .global gDataBlock_0020
gDataBlock_0020:
    .incbin "baserom.gba", 0x689A0, 0xF00

    .global gDataBlock_0021
gDataBlock_0021:
    .incbin "baserom.gba", 0x698A0, 0xF00

    .global gDataBlock_0022
gDataBlock_0022:
    .incbin "baserom.gba", 0x6A7A0, 0xF00

    .global gDataBlock_0023
gDataBlock_0023:
    .incbin "baserom.gba", 0x6B6A0, 0xF00

    .global gDataBlock_0024
gDataBlock_0024:
    .incbin "baserom.gba", 0x6C5A0, 0xF00

    .global gDataBlock_0025
gDataBlock_0025:
    .incbin "baserom.gba", 0x6D4A0, 0xF00

    .global gDataBlock_0026
gDataBlock_0026:
    .incbin "baserom.gba", 0x6E3A0, 0xF00

    .global gDataBlock_0027
gDataBlock_0027:
    .incbin "baserom.gba", 0x6F2A0, 0xF00

    .global gDataBlock_0028
gDataBlock_0028:
    .incbin "baserom.gba", 0x701A0, 0x666
    .global gDataPtr_08070806
gDataPtr_08070806:
    .incbin "baserom.gba", 0x70806, 0x2
    .global gDataPtr_08070808
gDataPtr_08070808:
    .incbin "baserom.gba", 0x70808, 0x898

    .global gDataBlock_0029
gDataBlock_0029:
    .incbin "baserom.gba", 0x710A0, 0xF00

    .global gDataBlock_0030
gDataBlock_0030:
    .incbin "baserom.gba", 0x71FA0, 0xF00

    .global gDuelPaletteB
gDuelPaletteB:
    .incbin "baserom.gba", 0x72EA0, 0x100

    .global gDataBlock_0031
gDataBlock_0031:
    .incbin "baserom.gba", 0x72FA0, 0x100

    .global gDataBlock_0032
gDataBlock_0032:
    .incbin "baserom.gba", 0x730A0, 0x100

    .global gDataBlock_0033
gDataBlock_0033:
    .incbin "baserom.gba", 0x731A0, 0x100

    .global gDataBlock_0034
gDataBlock_0034:
    .incbin "baserom.gba", 0x732A0, 0x100

    .global gDataBlock_0035
gDataBlock_0035:
    .incbin "baserom.gba", 0x733A0, 0x100

    .global gDataBlock_0036
gDataBlock_0036:
    .incbin "baserom.gba", 0x734A0, 0x100

    .global gDataBlock_0037
gDataBlock_0037:
    .incbin "baserom.gba", 0x735A0, 0x100

    .global gDataBlock_0038
gDataBlock_0038:
    .incbin "baserom.gba", 0x736A0, 0x100

    .global gDataBlock_0039
gDataBlock_0039:
    .incbin "baserom.gba", 0x737A0, 0x100

    .global gDataBlock_0040
gDataBlock_0040:
    .incbin "baserom.gba", 0x738A0, 0x100

    .global gDataBlock_0041
gDataBlock_0041:
    .incbin "baserom.gba", 0x739A0, 0x100

    .global gDataBlock_0042
gDataBlock_0042:
    .incbin "baserom.gba", 0x73AA0, 0x100

    .global gVramRowsB
gVramRowsB:
    .incbin "baserom.gba", 0x73BA0, 0x618

    .global gRomPalette_002
gRomPalette_002:
    .incbin "baserom.gba", 0x741B8, 0x20

    .global gRomPalette_003
gRomPalette_003:
    .incbin "baserom.gba", 0x741D8, 0x20

    .global gDataBlock_0043
gDataBlock_0043:
    .incbin "baserom.gba", 0x741F8, 0x28

    .global gDataBlock_0044
gDataBlock_0044:
    .incbin "baserom.gba", 0x74220, 0x28

    .global gDataBlock_0045
gDataBlock_0045:
    .incbin "baserom.gba", 0x74248, 0x28

    .global gDataBlock_0046
gDataBlock_0046:
    .incbin "baserom.gba", 0x74270, 0x28

    .global gDataBlock_0047
gDataBlock_0047:
    .incbin "baserom.gba", 0x74298, 0x28

    .global gDataBlock_0048
gDataBlock_0048:
    .incbin "baserom.gba", 0x742C0, 0x28

    .global gDataBlock_0049
gDataBlock_0049:
    .incbin "baserom.gba", 0x742E8, 0x28

    .global gDataBlock_0050
gDataBlock_0050:
    .incbin "baserom.gba", 0x74310, 0x28

    .global gDataBlock_0051
gDataBlock_0051:
    .incbin "baserom.gba", 0x74338, 0x28

    .global gDataBlock_0052
gDataBlock_0052:
    .incbin "baserom.gba", 0x74360, 0x28

    .global gDataBlock_0053
gDataBlock_0053:
    .incbin "baserom.gba", 0x74388, 0x28

    .global gDataBlock_0054
gDataBlock_0054:
    .incbin "baserom.gba", 0x743B0, 0x28

    .global gDataBlock_0055
gDataBlock_0055:
    .incbin "baserom.gba", 0x743D8, 0x28

    .global gRomPalette_004
gRomPalette_004:
    .incbin "baserom.gba", 0x74400, 0x20

    .global gDataBlock_0056
gDataBlock_0056:
    .incbin "baserom.gba", 0x74420, 0x38

    .global gDataBlock_0057
gDataBlock_0057:
    .incbin "baserom.gba", 0x74458, 0x38

    .global gDataBlock_0058
gDataBlock_0058:
    .incbin "baserom.gba", 0x74490, 0x38

    .global gDataBlock_0059
gDataBlock_0059:
    .incbin "baserom.gba", 0x744C8, 0x38

    .global gDataBlock_0060
gDataBlock_0060:
    .incbin "baserom.gba", 0x74500, 0x38

    .global gDataBlock_0061
gDataBlock_0061:
    .incbin "baserom.gba", 0x74538, 0x38

    .global gDataBlock_0062
gDataBlock_0062:
    .incbin "baserom.gba", 0x74570, 0x38

    .global gDataBlock_0063
gDataBlock_0063:
    .incbin "baserom.gba", 0x745A8, 0x38

    .global gDataBlock_0064
gDataBlock_0064:
    .incbin "baserom.gba", 0x745E0, 0x38

    .global gDataBlock_0065
gDataBlock_0065:
    .incbin "baserom.gba", 0x74618, 0x38

    .global gDataBlock_0066
gDataBlock_0066:
    .incbin "baserom.gba", 0x74650, 0x38

    .global gDataBlock_0067
gDataBlock_0067:
    .incbin "baserom.gba", 0x74688, 0x38

    .global gDataBlock_0068
gDataBlock_0068:
    .incbin "baserom.gba", 0x746C0, 0x38

    .global gRomLz_001
gRomLz_001:
    .incbin "baserom.gba", 0x746F8, 0xC38

    .global sText_ClockTowerSquare
sText_ClockTowerSquare:
    .incbin "baserom.gba", 0x75330, 0x68

    .global sText_DominoStation
sText_DominoStation:
    .incbin "baserom.gba", 0x75398, 0x24

    .global sText_EgyptExhibition
sText_EgyptExhibition:
    .incbin "baserom.gba", 0x753BC, 0x2C

    .global sText_DominoPier
sText_DominoPier:
    .incbin "baserom.gba", 0x753E8, 0x24

    .global sText_Italy
sText_Italy:
    .incbin "baserom.gba", 0x7540C, 0x1C

    .global sText_China
sText_China:
    .incbin "baserom.gba", 0x75428, 0x18

    .global sText_Canada
sText_Canada:
    .incbin "baserom.gba", 0x75440, 0x1C

    .global sText_Galapagos
sText_Galapagos:
    .incbin "baserom.gba", 0x7545C, 0x20

    .global sText_PegasusIsland
sText_PegasusIsland:
    .incbin "baserom.gba", 0x7547C, 0x28

    .global sText_Dungeon
sText_Dungeon:
    .incbin "baserom.gba", 0x754A4, 0x20

    .global sText_PegasusCastle
sText_PegasusCastle:
    .incbin "baserom.gba", 0x754C4, 0x28

    .global sText_HallOfEternity
sText_HallOfEternity:
    .incbin "baserom.gba", 0x754EC, 0x28
// worldmap.c end





// start_menu.c start
    .global gStartMenuBgTiles
gStartMenuBgTiles:
    .incbin "baserom.gba", 0x75514, 0x036F4

    .global gStartMenuCursorTiles
gStartMenuCursorTiles:
    .incbin "baserom.gba", 0x78C08, 0x7DC

    .global gStartMenuBgPalette
gStartMenuBgPalette:
    .incbin "baserom.gba", 0x793E4, 0x20

    .global gStartMenuCursorPalette
gStartMenuCursorPalette:
    .incbin "baserom.gba", 0x79404, 0x20

    .global gRomPalette_005
gRomPalette_005:
    .incbin "baserom.gba", 0x79424, 0x20

    .global gRomTileRows_003
gRomTileRows_003:
    .incbin "baserom.gba", 0x79444, 0x4B0

    .global gRomTileRows_004
gRomTileRows_004:
    .incbin "baserom.gba", 0x798F4, 0x3C0

    .global gRomTileRows_005
gRomTileRows_005:
    .incbin "baserom.gba", 0x79CB4, 0x4B0

    .global gRomTileRows_006
gRomTileRows_006:
    .incbin "baserom.gba", 0x7A164, 0x4B0

    .global gText_DeckMustHave40Cards
gText_DeckMustHave40Cards:
    .incbin "baserom.gba", 0x7A614, 0x17C

    .global gText_CardCostTotal
gText_CardCostTotal:
    .incbin "baserom.gba", 0x7A790, 0x180

    .global sText_Status
sText_Status:
    .incbin "baserom.gba", 0x7A910, 0x4C

    .global sText_Trunk
sText_Trunk:
    .incbin "baserom.gba", 0x7A95C, 0x48

    .global sText_Deck
sText_Deck:
    .incbin "baserom.gba", 0x7A9A4, 0x48
// start_menu.c end




//naming_screen.c start
    .global gRomLz_002
gRomLz_002:
    .incbin "baserom.gba", 0x7A9EC, 0x4904

    .global gRomLz_003
gRomLz_003:
    .incbin "baserom.gba", 0x7F2F0, 0x2150

    .global gRomPalette_006
gRomPalette_006:
    .incbin "baserom.gba", 0x81440, 0x200

    .global gRomTileRows_007
gRomTileRows_007:
    .incbin "baserom.gba", 0x81640, 0x4B0

    .global gRomPalette_007
gRomPalette_007:
    .incbin "baserom.gba", 0x81AF0, 0x200

    .global gDataBlock_0069
gDataBlock_0069:
    .incbin "baserom.gba", 0x81CF0, 0x10

    .global gDataBlock_0070
gDataBlock_0070:
    .incbin "baserom.gba", 0x81D00, 0x10

    .global gDataBlock_0071
gDataBlock_0071:
    .incbin "baserom.gba", 0x81D10, 0x10

    .global gDataBlock_0072
gDataBlock_0072:
    .incbin "baserom.gba", 0x81D20, 0x10

    .global gDataBlock_0073
gDataBlock_0073:
    .incbin "baserom.gba", 0x81D30, 0x10

    .global gDataBlock_0074
gDataBlock_0074:
    .incbin "baserom.gba", 0x81D40, 0x10

    .global gDataBlock_0075
gDataBlock_0075:
    .incbin "baserom.gba", 0x81D50, 0x10

    .global gDataBlock_0076
gDataBlock_0076:
    .incbin "baserom.gba", 0x81D60, 0x10

    .global gDataBlock_0077
gDataBlock_0077:
    .incbin "baserom.gba", 0x81D70, 0x10

    .global gDataBlock_0078
gDataBlock_0078:
    .incbin "baserom.gba", 0x81D80, 0x10

    .global gDataBlock_0079
gDataBlock_0079:
    .incbin "baserom.gba", 0x81D90, 0x10

    .global gDataBlock_0080
gDataBlock_0080:
    .incbin "baserom.gba", 0x81DA0, 0x10

    .global gDataBlock_0081
gDataBlock_0081:
    .incbin "baserom.gba", 0x81DB0, 0x28

    .global gDataBlock_0082
gDataBlock_0082:
    .incbin "baserom.gba", 0x81DD8, 0x28

    .global gDataBlock_0083
gDataBlock_0083:
    .incbin "baserom.gba", 0x81E00, 0x10

    .global gDataBlock_0084
gDataBlock_0084:
    .incbin "baserom.gba", 0x81E10, 0x28

    .global gDataBlock_0085
gDataBlock_0085:
    .incbin "baserom.gba", 0x81E38, 0x28

    .global gDataBlock_0086
gDataBlock_0086:
    .incbin "baserom.gba", 0x81E60, 0x28

    .global gDataBlock_0087
gDataBlock_0087:
    .incbin "baserom.gba", 0x81E88, 0x28

    .global gDataBlock_0088
gDataBlock_0088:
    .incbin "baserom.gba", 0x81EB0, 0x28

    .global gDataBlock_0089
gDataBlock_0089:
    .incbin "baserom.gba", 0x81ED8, 0x28

    .global gDataBlock_0090
gDataBlock_0090:
    .incbin "baserom.gba", 0x81F00, 0x10

    .global gRomTileRows_008
gRomTileRows_008:
    .incbin "baserom.gba", 0x81F10, 0x4C0

    .global gDataBlock_0091
gDataBlock_0091:
    .incbin "baserom.gba", 0x823D0, 0x9C

    .global gDataBlock_0092
gDataBlock_0092:
    .incbin "baserom.gba", 0x8246C, 0x9C

    .global gDataBlock_0093
gDataBlock_0093:
    .incbin "baserom.gba", 0x82508, 0x9C

    .global gDataBlock_0094
gDataBlock_0094:
    .incbin "baserom.gba", 0x825A4, 0x9C

    .global gDataBlock_0095
gDataBlock_0095:
    .incbin "baserom.gba", 0x82640, 0x9C

    .global gDataBlock_0096
gDataBlock_0096:
    .incbin "baserom.gba", 0x826DC, 0x9C

    .global gDataBlock_0097
gDataBlock_0097:
    .incbin "baserom.gba", 0x82778, 0x9C

    .global gDataBlock_0098
gDataBlock_0098:
    .incbin "baserom.gba", 0x82814, 0x9C

    .global gDataBlock_0099
gDataBlock_0099:
    .incbin "baserom.gba", 0x828B0, 0x9C

    .global gDataBlock_0100
gDataBlock_0100:
    .incbin "baserom.gba", 0x8294C, 0x9C

    .global gDataBlock_0101
gDataBlock_0101:
    .incbin "baserom.gba", 0x829E8, 0x9C

    .global gDataBlock_0102
gDataBlock_0102:
    .incbin "baserom.gba", 0x82A84, 0xF4

    .global gDataBlock_0103
gDataBlock_0103:
    .incbin "baserom.gba", 0x82B78, 0x9C

    .global gDataBlock_0104
gDataBlock_0104:
    .incbin "baserom.gba", 0x82C14, 0x9C

    .global gDataBlock_0105
gDataBlock_0105:
    .incbin "baserom.gba", 0x82CB0, 0xB0

    .global gDataBlock_0106
gDataBlock_0106:
    .incbin "baserom.gba", 0x82D60, 0xDC

    .global gDataBlock_0107
gDataBlock_0107:
    .incbin "baserom.gba", 0x82E3C, 0x9C

    .global gDataBlock_0108
gDataBlock_0108:
    .incbin "baserom.gba", 0x82ED8, 0x9C

    .global gDataBlock_0109
gDataBlock_0109:
    .incbin "baserom.gba", 0x82F74, 0x9C

    .global gDataBlock_0110
gDataBlock_0110:
    .incbin "baserom.gba", 0x83010, 0xCC

    .global gDataBlock_0111
gDataBlock_0111:
    .incbin "baserom.gba", 0x830DC, 0xE8

    .global gDataBlock_0112
gDataBlock_0112:
    .incbin "baserom.gba", 0x831C4, 0x9C

    .global gDataBlock_0113
gDataBlock_0113:
    .incbin "baserom.gba", 0x83260, 0x330

    .global gDataBlock_0114
gDataBlock_0114:
    .incbin "baserom.gba", 0x83590, 0xE4

    .global gDataBlock_0115
gDataBlock_0115:
    .incbin "baserom.gba", 0x83674, 0x9C

    .global gDataBlock_0116
gDataBlock_0116:
    .incbin "baserom.gba", 0x83710, 0xA0

    .global gDataBlock_0117
gDataBlock_0117:
    .incbin "baserom.gba", 0x837B0, 0x9C

    .global gDataBlock_0118
gDataBlock_0118:
    .incbin "baserom.gba", 0x8384C, 0x9C

    .global gDataBlock_0119
gDataBlock_0119:
    .incbin "baserom.gba", 0x838E8, 0x9C

    .global gDataBlock_0120
gDataBlock_0120:
    .incbin "baserom.gba", 0x83984, 0x160

    .global gDataBlock_0121
gDataBlock_0121:
    .incbin "baserom.gba", 0x83AE4, 0xE0

    .global gDataBlock_0122
gDataBlock_0122:
    .incbin "baserom.gba", 0x83BC4, 0x9C

    .global gDataBlock_0123
gDataBlock_0123:
    .incbin "baserom.gba", 0x83C60, 0x17C

    .global gDataBlock_0124
gDataBlock_0124:
    .incbin "baserom.gba", 0x83DDC, 0x1E0

    .global gDataBlock_0125
gDataBlock_0125:
    .incbin "baserom.gba", 0x83FBC, 0xC8

    .global gDataBlock_0126
gDataBlock_0126:
    .incbin "baserom.gba", 0x84084, 0x9C

    .global gDataBlock_0127
gDataBlock_0127:
    .incbin "baserom.gba", 0x84120, 0x9C

    .global gDataBlock_0128
gDataBlock_0128:
    .incbin "baserom.gba", 0x841BC, 0xB0

    .global gDataBlock_0129
gDataBlock_0129:
    .incbin "baserom.gba", 0x8426C, 0xF0

    .global gDataBlock_0130
gDataBlock_0130:
    .incbin "baserom.gba", 0x8435C, 0x9C

    .global gDataBlock_0131
gDataBlock_0131:
    .incbin "baserom.gba", 0x843F8, 0x9C

    .global gDataBlock_0132
gDataBlock_0132:
    .incbin "baserom.gba", 0x84494, 0x9C

    .global gDataBlock_0133
gDataBlock_0133:
    .incbin "baserom.gba", 0x84530, 0x9C

    .global gDataBlock_0134
gDataBlock_0134:
    .incbin "baserom.gba", 0x845CC, 0x9C

    .global gDataBlock_0135
gDataBlock_0135:
    .4byte 0

    .global gDataBlock_0136
gDataBlock_0136:
    .incbin "baserom.gba", 0x8466C, 0x21C

    .global gDataBlock_0137
gDataBlock_0137:
    .incbin "baserom.gba", 0x84888, 0x138

    .global gDataBlock_0138
gDataBlock_0138:
    .incbin "baserom.gba", 0x849C0, 0x9C

    .global gDataBlock_0139
gDataBlock_0139:
    .incbin "baserom.gba", 0x84A5C, 0x9C

    .global gDataBlock_0140
gDataBlock_0140:
    .incbin "baserom.gba", 0x84AF8, 0x3790
//naming_screen.c end




// status_menu.c start
    .global gRomPalette_008
gRomPalette_008:
    .incbin "baserom.gba", 0x88288, 0x4F0

    .global gRomTileRows_009
gRomTileRows_009:
    .incbin "baserom.gba", 0x88778, 0x4B0

    .global gRomStringTiles_001
gRomStringTiles_001:
    .incbin "baserom.gba", 0x88C28, 0x4

    .global gRomStringTiles_002
gRomStringTiles_002:
    .incbin "baserom.gba", 0x88C2C, 0x4

    .global gRomStringTiles_003
gRomStringTiles_003:
    .incbin "baserom.gba", 0x88C30, 0x4

    .global gRomStringTiles_004
gRomStringTiles_004:
    .incbin "baserom.gba", 0x88C34, 0x4

    .global gRomStringTiles_005
gRomStringTiles_005:
    .incbin "baserom.gba", 0x88C38, 0x4

    .global gRomStringTiles_006
gRomStringTiles_006:
    .incbin "baserom.gba", 0x88C3C, 0x4

    .global gRomStringTiles_007
gRomStringTiles_007:
    .incbin "baserom.gba", 0x88C40, 0x4

    .global gRomStringTiles_008
gRomStringTiles_008:
    .incbin "baserom.gba", 0x88C44, 0x4

    .global gRomStringTiles_009
gRomStringTiles_009:
    .incbin "baserom.gba", 0x88C48, 0x4

    .global gRomStringTiles_010
gRomStringTiles_010:
    .incbin "baserom.gba", 0x88C4C, 0x4

    .global gRomStringTiles_011
gRomStringTiles_011:
    .incbin "baserom.gba", 0x88C50, 0x4

    .global gRomStringTiles_012
gRomStringTiles_012:
    .incbin "baserom.gba", 0x88C54, 0x4

    .global gRomStringTiles_013
gRomStringTiles_013:
    .incbin "baserom.gba", 0x88C58, 0x38

    .global gRomStringTiles_014
gRomStringTiles_014:
    .incbin "baserom.gba", 0x88C90, 0x84

    .global gRomStringTiles_015
gRomStringTiles_015:
    .incbin "baserom.gba", 0x88D14, 0x88

    .global gRomStringTiles_016
gRomStringTiles_016:
    .incbin "baserom.gba", 0x88D9C, 0x30

    .global gRomStringTiles_017
gRomStringTiles_017:
    .incbin "baserom.gba", 0x88DCC, 0x48

    .global gRomStringTiles_018
gRomStringTiles_018:
    .incbin "baserom.gba", 0x88E14, 0x46

    .global gDivisorTableC
gDivisorTableC:
    .incbin "baserom.gba", 0x88E5A, 0x8

    .global gDivisorTableA
gDivisorTableA:
    .incbin "baserom.gba", 0x88E62, 0xA

    .global gDivisorTableB
gDivisorTableB:
    .incbin "baserom.gba", 0x88E6C, 0x68
// status_menu.c end




//code_8008030.c start

    .global sin_cos_table
sin_cos_table:
    .incbin "baserom.gba", 0x88ED4, 0x280

    .global gRomTileRows_010
gRomTileRows_010:
    .4byte HandleVBlankInterrupt+1
    .4byte HandleHBlankInterrupt+1
    .4byte HandleTimer3Interrupt+1
    .4byte HandleSerialInterrupt+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1
    .4byte DoNothingCallback+1

//code_8008030.c end








//trunk?
    .global gTrunkMenuTileset
gTrunkMenuTileset:
    .incbin "baserom.gba", 0x8918C, 0x26D4

    .global gTrunkMenuBgTilemap
gTrunkMenuBgTilemap:
    .incbin "baserom.gba", 0x8B860, 0x4B0

    .global gRomTileRows_011
gRomTileRows_011:
    .incbin "baserom.gba", 0x8BD10, 0x4B0

    .global gTrunkMenuBgPalette
gTrunkMenuBgPalette:
    .incbin "baserom.gba", 0x8C1C0, 0x80

    .global gAMenuTilemap
gAMenuTilemap:
    .incbin "baserom.gba", 0x8C240, 0x4B0

    .global gSortMenuTilemap
gSortMenuTilemap:
    .incbin "baserom.gba", 0x8C6F0, 0x4B0

    .global gRomTileRows_012
gRomTileRows_012:
    .incbin "baserom.gba", 0x8CBA0, 0x4B0

    .global gTrunkBgRowsB
gTrunkBgRowsB:
    .incbin "baserom.gba", 0x8D050, 0x4B0

    .global gDataBlock_0141
gDataBlock_0141:
    .incbin "baserom.gba", 0x8D500, 0x4B0

    .global gRomTileRows_013
gRomTileRows_013:
    .incbin "baserom.gba", 0x8D9B0, 0x4B0

    .global gRomTileRows_014
gRomTileRows_014:
    .incbin "baserom.gba", 0x8DE60, 0x4B0

    .global gStarTile
gStarTile:
    .incbin "baserom.gba", 0x8E310, 0x20

    .global gSwordTile
gSwordTile:
    .incbin "baserom.gba", 0x8E330, 0x20

    .global gShieldTile
gShieldTile:
    .incbin "baserom.gba", 0x8E350, 0x20

    .global gDataBlock_0142
gDataBlock_0142:
    .incbin "baserom.gba", 0x8E370, 0x4B0

    .global gTrunkBgRowsA
gTrunkBgRowsA:
    .incbin "baserom.gba", 0x8E820, 0x4B0

    .global gTrunkCharPalette
gTrunkCharPalette:
    .incbin "baserom.gba", 0x8ECD0, 0x20

    .global gTrunkPalette2
gTrunkPalette2:
    .incbin "baserom.gba", 0x8ECF0, 0x20



.section .rodata2

  .global gBlackPalette
gBlackPalette:
  .incbin "baserom.gba", 0x903D0, 0x20
  
  .global gBlackTileGfx
gBlackTileGfx:
  .incbin "baserom.gba", 0x903F0, 0x80
@90470
