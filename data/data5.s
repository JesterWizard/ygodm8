    .section .data

    .incbin "baserom.gba", 0xDF1B28, 0x5A24

    .global gCreditsTilemaps @df754c
gCreditsTilemaps:
    .4byte gDataBlock_0003
    .4byte gDataBlock_0004
    .4byte gDataBlock_0005
    .4byte gDataBlock_0006
    .4byte gDataBlock_0007
    .4byte gDataBlock_0008
    .4byte gDataBlock_0009
    .4byte gDataBlock_0010
    .4byte gDataBlock_0011
    .4byte gDataBlock_0012
    .4byte gDataBlock_0013
    .4byte gDataBlock_0014
    .4byte gDataBlock_0015
    .4byte gDataBlock_0016
    .4byte gDataBlock_0017
    .4byte gDataBlock_0018

    .global gCreditsData
gCreditsData:
    .4byte gSharedMem

    .global gCutsceneZoomState
gCutsceneZoomState:
    .4byte gSharedMem

    .global gCutsceneSpriteState
gCutsceneSpriteState:
    .4byte gSharedMem



// world_map.c begin

    .global gDataBlock_1936
gDataBlock_1936:
    .incbin "baserom.gba", 0xDF7598, 0x160

    .global gWorldMapCursorSpriteTables
gWorldMapCursorSpriteTables:
    .4byte gDataBlock_0043
    .4byte gDataBlock_0044
    .4byte gDataBlock_0045
    .4byte gDataBlock_0046
    .4byte gDataBlock_0047
    .4byte gDataBlock_0048
    .4byte gDataBlock_0049
    .4byte gDataBlock_0050
    .4byte gDataBlock_0051
    .4byte gDataBlock_0052
    .4byte gDataBlock_0053
    .4byte gDataBlock_0054
    .4byte gDataBlock_0055
    .4byte 0
    .incbin "baserom.gba", 0xDF7730, 0x210


    .global gWorldMapLocationSpriteTables
gWorldMapLocationSpriteTables:
    .4byte gDataBlock_0056
    .4byte gDataBlock_0057
    .4byte gDataBlock_0058
    .4byte gDataBlock_0059
    .4byte gDataBlock_0060
    .4byte gDataBlock_0061
    .4byte gDataBlock_0062
    .4byte gDataBlock_0063
    .4byte gDataBlock_0064
    .4byte gDataBlock_0065
    .4byte gDataBlock_0066
    .4byte gDataBlock_0067
    .4byte gDataBlock_0068
    .4byte 0

    .global gWorldMapLocationPalettes
gWorldMapLocationPalettes:
    .4byte gDuelPaletteB
    .4byte gDataBlock_0031
    .4byte gDataBlock_0032
    .4byte gDataBlock_0033
    .4byte gDataBlock_0034
    .4byte gDataBlock_0035
    .4byte gDataBlock_0036
    .4byte gDataBlock_0037
    .4byte gDataBlock_0038
    .4byte gDataBlock_0039
    .4byte gDataBlock_0040
    .4byte gDataBlock_0041
    .4byte gDataBlock_0042
    .4byte gDuelPaletteB
    .4byte gDuelPaletteB
    .4byte gDuelPaletteB

    .global gWorldMapLocationTileSets
gWorldMapLocationTileSets:
    .4byte gVramRowsA
    .4byte gDataBlock_0019
    .4byte gDataBlock_0020
    .4byte gDataBlock_0021
    .4byte gDataBlock_0022
    .4byte gDataBlock_0023
    .4byte gDataBlock_0024
    .4byte gDataBlock_0025
    .4byte gDataBlock_0026
    .4byte gDataBlock_0027
    .4byte gDataBlock_0028
    .4byte gDataBlock_0029
    .4byte gDataBlock_0030
    .4byte gVramRowsA
    .4byte gVramRowsA
    .4byte gVramRowsA

    .global gWorldMapLocationUnlocks
gWorldMapLocationUnlocks:
    .incbin "baserom.gba", 0xDF79F8, 0x20

    .global gWorldMapLocationOrder
gWorldMapLocationOrder:
    .incbin "baserom.gba", 0xDF7A18, 0x10

    .global gWorldMapState
gWorldMapState:
    .4byte gSharedMem


// world_map.c end



// naming_screen.c begin
.incbin "baserom.gba", 0xDF7A2C, 0x5A8

    .global gSpriteFrameTableA
gSpriteFrameTableA:
    .4byte gDataBlock_0069
    .4byte gDataBlock_0070
    .4byte gDataBlock_0071
    .4byte gDataBlock_0072
    .4byte gDataBlock_0073
    .4byte gDataBlock_0074
    .4byte gDataBlock_0075
    .4byte gDataBlock_0076
    .4byte gDataBlock_0077
    .4byte gDataBlock_0078
    .4byte gDataBlock_0079
    .4byte gDataBlock_0080
    .4byte gDataBlock_0081
    .4byte gDataBlock_0082
    .4byte gDataBlock_0083
    .4byte gDataBlock_0084
    .4byte gDataBlock_0085
    .4byte gDataBlock_0086
    .4byte gDataBlock_0087
    .4byte gDataBlock_0088
    .4byte gDataBlock_0089
    .4byte gDataBlock_0090
    .4byte 0

    .global gNamingScreenTexts
gNamingScreenTexts:
    .4byte gDataBlock_0140
    .4byte gDataBlock_0139
    .4byte gDataBlock_0138
    .4byte gDataBlock_0137
    .4byte gDataBlock_0136
    .4byte gDataBlock_0135
    .4byte gDataBlock_0134
    .4byte gDataBlock_0133
    .4byte gDataBlock_0132
    .4byte gDataBlock_0131
    .4byte gDataBlock_0130
    .4byte gDataBlock_0135
    .4byte gDataBlock_0129
    .4byte gDataBlock_0128
    .4byte gDataBlock_0127
    .4byte gDataBlock_0126
    .4byte gDataBlock_0125
    .4byte gDataBlock_0124
    .4byte gDataBlock_0123
    .4byte gDataBlock_0122
    .4byte gDataBlock_0121
    .4byte gDataBlock_0120
    .4byte gDataBlock_0135
    .4byte gDataBlock_0119
    .4byte gDataBlock_0118
    .4byte gDataBlock_0117
    .4byte gDataBlock_0116
    .4byte gDataBlock_0115
    .4byte gDataBlock_0114
    .4byte gDataBlock_0113
    .4byte gDataBlock_0112
    .4byte gDataBlock_0111
    .4byte gDataBlock_0110
    .4byte gDataBlock_0135
    .4byte gDataBlock_0109
    .4byte gDataBlock_0135
    .4byte gDataBlock_0108
    .4byte gDataBlock_0135
    .4byte gDataBlock_0107
    .4byte gDataBlock_0106
    .4byte gDataBlock_0105
    .4byte gDataBlock_0104
    .4byte gDataBlock_0103
    .4byte gDataBlock_0102
    .4byte gDataBlock_0135
    .4byte gDataBlock_0101
    .4byte gDataBlock_0100
    .4byte gDataBlock_0099
    .4byte gDataBlock_0098
    .4byte gDataBlock_0097
    .4byte gDataBlock_0096
    .4byte gDataBlock_0095
    .4byte gDataBlock_0094
    .4byte gDataBlock_0093
    .4byte gDataBlock_0092
    .4byte gDataBlock_0135
    .4byte gDataBlock_0091

    .global gNamingScreenState
gNamingScreenState:
    .4byte gSharedMem

// naming_screen.c end

    //unused?
    .global gUnnamedDataBlockA
gUnnamedDataBlockA:
    .4byte gSharedMem



// defined in code_8008030.c or status_menu.c but used in other places as well?
    .global gTrunkTileIndexTable
gTrunkTileIndexTable:
    .incbin "baserom.gba", 0xDF811C, 0x20

.section .card

    .global gTrunkSortModeMap
gTrunkSortModeMap:
    .incbin "baserom.gba", 0xDFA6A8, 0xA

    .global gDataBlock_0002
gDataBlock_0002:
    .incbin "baserom.gba", 0xDFA6B2, 0xF4A

    .global gCardSlotOamTemplate
gCardSlotOamTemplate:
    .incbin "baserom.gba", 0xDFB5FC, 0xC8C

    .global gCardNames /*card name ptrs*/
gCardNames:
    .incbin "baserom.gba", 0xDFC288, 0x3210
//end of card.c?



.section .mon_attack_screen

     .incbin "baserom.gba", 0xE005F4, 0x4B0

.section .deck_menu
     .incbin "baserom.gba", 0xE00B2E, 0x302
//gDuelistTable duelist data



// text.c?
    .global gCharWidthTable
gCharWidthTable:
    .4byte gDataBlock_0235
    .4byte gDataBlock_0234
    .4byte gDataBlock_0235
    .4byte gDataBlock_0233
    .4byte gDataBlock_0232
    .4byte gDataBlock_0231
    .4byte gDataBlock_0230
    .4byte gDataBlock_0229
    .4byte gDataBlock_0228
    .4byte gDataBlock_0227
    .4byte gDataBlock_0226
    .4byte gDataBlock_0225
    .4byte gDataBlock_0231
    .4byte gDataBlock_0224
    .4byte gDataBlock_0223
    .4byte gDataBlock_0222
    .4byte gDataBlock_0221
    .4byte gDataBlock_0220
    .4byte gDataBlock_0219
    .4byte gDataBlock_0218
    .4byte gDataBlock_0217
    .4byte gDataBlock_0216
    .4byte gDataBlock_0215
    .4byte gDataBlock_0214
    .4byte gDataBlock_0213
    .4byte gDataBlock_0212
    .4byte gDataBlock_0211
    .4byte gDataBlock_0210
    .4byte gDataBlock_0209
    .4byte gDataBlock_0208
    .4byte gDataBlock_0207
    .4byte gDataBlock_0206
    .4byte gDataBlock_0205
    .4byte gDataBlock_0204
    .4byte gDataBlock_0203
    .4byte gDataBlock_0202
    .4byte gDataBlock_0201
    .4byte gDataBlock_0200
    .4byte gDataBlock_0199
    .4byte gDataBlock_0198
    .4byte gDataBlock_0197
    .4byte gDataBlock_0196
    .4byte gDataBlock_0195
    .4byte gDataBlock_0194
    .4byte gDataBlock_0193
    .4byte gDataBlock_0192
    .4byte gDataBlock_0191
    .4byte gDataBlock_0190
    .4byte gDataBlock_0189
    .4byte gDataBlock_0188
    .4byte gDataBlock_0187
    .4byte gDataBlock_0186
    .4byte gDataBlock_0185
    .4byte gDataBlock_0184
    .4byte gDataBlock_0183
    .4byte gDataBlock_0182
    .4byte gDataBlock_0181
    .4byte gDataBlock_0180
    .4byte gDataBlock_0179
    .4byte gDataBlock_0178
    .4byte gDataBlock_0177
    .4byte gDataBlock_0176
    .4byte gDataBlock_0175
    .4byte gDataBlock_0174
    .4byte gDataBlock_0173
    .4byte gDataBlock_0172
    .4byte gDataBlock_0171
    .4byte gDataBlock_0170
    .4byte gDataBlock_0169
    .4byte gDataBlock_0168
    .4byte gDataBlock_0167
    .4byte gDataBlock_0166
    .4byte gDataBlock_0165
    .4byte gDataBlock_0164
    .4byte gDataBlock_0163
    .4byte gDataBlock_0162
    .4byte gDataBlock_0161
    .4byte gDataBlock_0160
    .4byte gDataBlock_0159
    .4byte gDataBlock_0158
    .4byte gDataBlock_0157
    .4byte gDataBlock_0156
    .4byte gDataBlock_0155
    .4byte gDataBlock_0154
    .4byte gDataBlock_0153
    .4byte gDataBlock_0152
    .4byte gDataBlock_0151
    .4byte gDataBlock_0150
    .4byte gDataBlock_0149
    .4byte gDataBlock_0148
    .4byte gDataBlock_0147
    .4byte gDataBlock_0146
    .4byte gDataBlock_0145
    .4byte gDataBlock_0144

//duel_main?
    .global gRitualComponents @ritual components
gRitualComponents:
    .incbin "baserom.gba", 0xE00FA8, 0xF0

    .global gLinkHeaderBytes
gLinkHeaderBytes:
    .incbin "baserom.gba", 0xE01098, 0x8

    .global gTitleDataPtrB
gTitleDataPtrB:
    .4byte gSharedMem

    .global gLinkDuelStateHandlers
gLinkDuelStateHandlers:
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte PrepareLinkDuelTurnEndPacket
    .4byte PrepareLinkDuelAttackPacket
    .4byte PrepareLinkDuelEffectTextPacket
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte UnpackReceivedLinkDuelTurnEndPacket
    .4byte UnpackReceivedLinkDuelAttackPacket
    .4byte UnpackReceivedLinkDuelEffectTextPacket
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState
    .4byte HandleLinkDuelDefaultState


// main_menu.s
    .global gTitleDataPtrA
gTitleDataPtrA:
    .4byte gSharedMem

//password_terminal
    .global sTerminal
sTerminal:
    .4byte gSharedMem
    .incbin "baserom.gba", 0xE010FC, 0x25C

//god_cards.c
    .global gGodCards @E01358
gGodCards:
    .2byte 0xEA
    .2byte 0xEE
    .2byte 0xF0
    .2byte 0x129
    .2byte 0x19C
    .2byte 0x0

//print_card.c
    .global gTileBufferA
gTileBufferA:
    .4byte gSharedMem

    .global gTileBufferB
gTileBufferB:
    .4byte gSharedMem+0x4000

    .global gTileBufferC
gTileBufferC:
    .4byte gSharedMem+0x4100





//copyright_screens.c
    .global gDataBlock_1937
gDataBlock_1937:
    .incbin "baserom.gba", 0xE01370, 0x20

    .global gLicensedLogoTiles
gLicensedLogoTiles:
    .incbin "baserom.gba", 0xE01390, 0x3C0

    .global gLicensedLogoRows
gLicensedLogoRows:
    .incbin "baserom.gba", 0xE01750, 0x700

    .global gKonamiLogoBlockA
gKonamiLogoBlockA:
    .incbin "baserom.gba", 0xE01E50, 0x7C0

    .global gSbb1FRowsF
gSbb1FRowsF:
    .incbin "baserom.gba", 0xE02610, 0x840

    .global gKonamiLogoBlockB
gKonamiLogoBlockB:
    .incbin "baserom.gba", 0xE02E50, 0xFC0

    .global gSbb1ERowsB
gSbb1ERowsB:
    .incbin "baserom.gba", 0xE03E10, 0x6FA0

    .global gSbb1FRowsH
gSbb1FRowsH:
    .incbin "baserom.gba", 0xE0ADB0, 0x500

    .global gSbb1FRowsE
gSbb1FRowsE:
    .incbin "baserom.gba", 0xE0B2B0, 0x500

    .global gSbb1FRowsD
gSbb1FRowsD:
    .incbin "baserom.gba", 0xE0B7B0, 0x500

    .global gSbb1FRowsC
gSbb1FRowsC:
    .incbin "baserom.gba", 0xE0BCB0, 0x500

    .global gSbb1FRowsB
gSbb1FRowsB:
    .incbin "baserom.gba", 0xE0C1B0, 0xB64

//copyright_screens.c end






    .global gStringTilePtrs
gStringTilePtrs:
    .incbin "baserom.gba", 0xE0CD14, 0x2B0


    .section .data2

    .global gCardTypeTable
gCardTypeTable:
    .incbin "baserom.gba", 0xE0CFDC, 0xB0


    .section .data3
    .incbin "baserom.gba", 0xE0E384, 0x3C

    .section .data3_2
    .incbin "baserom.gba", 0xE0E41E, 0x192E

    //E0FD4C


    .section .data4
    .global gUnnamedDataBlockB
gUnnamedDataBlockB:
    .incbin "baserom.gba", 0xE1165C, 0xD0

    .global gSpriteCoordListD
gSpriteCoordListD:
    .incbin "baserom.gba", 0xE1172C, 0xC

    .global gSpriteCoordListC
gSpriteCoordListC:
    .incbin "baserom.gba", 0xE11738, 0xC

    .global gSpriteCoordListB
gSpriteCoordListB:
    .incbin "baserom.gba", 0xE11744, 0x44

    .global gSpriteCoordListA
gSpriteCoordListA:
    .incbin "baserom.gba", 0xE11788, 0x4


