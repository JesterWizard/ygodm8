    .section .data

    .incbin "baserom.gba", 0xDF1B28, 0x102
    .global gFont1bpp
gFont1bpp:
    .incbin "baserom.gba", 0xDF1C2A, 0xC2
    .global gDataPtr_08DF1CEC
gDataPtr_08DF1CEC:
    .incbin "baserom.gba", 0xDF1CEC, 0x12F0
    .global gDataPtr_08DF2FDC
gDataPtr_08DF2FDC:
    .incbin "baserom.gba", 0xDF2FDC, 0xC24
    .global gLargeFont1bpp
gLargeFont1bpp:
    .incbin "baserom.gba", 0xDF3C00, 0x38BC
    .global gDataPtr_08DF74BC
gDataPtr_08DF74BC:
    .incbin "baserom.gba", 0xDF74BC, 0x10
    .global gDataPtr_08DF74CC
gDataPtr_08DF74CC:
    .incbin "baserom.gba", 0xDF74CC, 0x10
    .global gDataPtr_08DF74DC
gDataPtr_08DF74DC:
    .incbin "baserom.gba", 0xDF74DC, 0x10
    .global gDataPtr_08DF74EC
gDataPtr_08DF74EC:
    .incbin "baserom.gba", 0xDF74EC, 0x10
    .global gDataPtr_08DF74FC
gDataPtr_08DF74FC:
    .incbin "baserom.gba", 0xDF74FC, 0x10
    .global gDataPtr_08DF750C
gDataPtr_08DF750C:
    .incbin "baserom.gba", 0xDF750C, 0x10
    .global gDataPtr_08DF751C
gDataPtr_08DF751C:
    .incbin "baserom.gba", 0xDF751C, 0x10
    .global gDataPtr_08DF752C
gDataPtr_08DF752C:
    .incbin "baserom.gba", 0xDF752C, 0x10
    .global gDataPtr_08DF753C
gDataPtr_08DF753C:
    .incbin "baserom.gba", 0xDF753C, 0x10

    .global gCreditsTilemaps @df754c
gCreditsTilemaps:
    .4byte gDataBlock_0003
    .4byte gDataBlock_0004
    .4byte gDataBlock_0005
    .4byte gDataBlock_0006
    .global gDataPtr_08DF755C
gDataPtr_08DF755C:
    .4byte gDataBlock_0007
    .4byte gDataBlock_0008
    .4byte gDataBlock_0009
    .4byte gDataBlock_0010
    .global gDataPtr_08DF756C
gDataPtr_08DF756C:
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
    .incbin "baserom.gba", 0xDF7598, 0x24
    .global gDataPtr_08DF75BC
gDataPtr_08DF75BC:
    .incbin "baserom.gba", 0xDF75BC, 0x28
    .global gDataPtr_08DF75E4
gDataPtr_08DF75E4:
    .incbin "baserom.gba", 0xDF75E4, 0x28
    .global gDataPtr_08DF760C
gDataPtr_08DF760C:
    .incbin "baserom.gba", 0xDF760C, 0x28
    .global gDataPtr_08DF7634
gDataPtr_08DF7634:
    .incbin "baserom.gba", 0xDF7634, 0x10
    .global gDataPtr_08DF7644
gDataPtr_08DF7644:
    .incbin "baserom.gba", 0xDF7644, 0x10
    .global gDataPtr_08DF7654
gDataPtr_08DF7654:
    .incbin "baserom.gba", 0xDF7654, 0x10
    .global gDataPtr_08DF7664
gDataPtr_08DF7664:
    .incbin "baserom.gba", 0xDF7664, 0x10
    .global gDataPtr_08DF7674
gDataPtr_08DF7674:
    .incbin "baserom.gba", 0xDF7674, 0x10
    .global gDataPtr_08DF7684
gDataPtr_08DF7684:
    .incbin "baserom.gba", 0xDF7684, 0x10
    .global gDataPtr_08DF7694
gDataPtr_08DF7694:
    .incbin "baserom.gba", 0xDF7694, 0x10
    .global gDataPtr_08DF76A4
gDataPtr_08DF76A4:
    .incbin "baserom.gba", 0xDF76A4, 0x54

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
    .incbin "baserom.gba", 0xDFA6B2, 0x2
    .global gTrunkTileGfxFrench
gTrunkTileGfxFrench:
    .incbin "baserom.gba", 0xDFA6B4, 0x360
    .global gTitleTileBlockD
gTitleTileBlockD:
    .incbin "baserom.gba", 0xDFAA14, 0x140
    .global gTrunkTileGfxGerman
gTrunkTileGfxGerman:
    .incbin "baserom.gba", 0xDFAB54, 0x360
    .global gTitleTileBlockC
gTitleTileBlockC:
    .incbin "baserom.gba", 0xDFAEB4, 0x140
    .global gTrunkTileGfxItalianSpanish
gTrunkTileGfxItalianSpanish:
    .incbin "baserom.gba", 0xDFAFF4, 0x360
    .global gTitleTileBlockB
gTitleTileBlockB:
    .incbin "baserom.gba", 0xDFB354, 0x140
    .global gTitleTileBlockA
gTitleTileBlockA:
    .incbin "baserom.gba", 0xDFB494, 0x168

    .global gCardSlotOamTemplate
gCardSlotOamTemplate:
    .incbin "baserom.gba", 0xDFB5FC, 0x14
    .global gTrunkCursorNavH
gTrunkCursorNavH:
    .incbin "baserom.gba", 0xDFB610, 0xB
    .global gTrunkCursorNavG
gTrunkCursorNavG:
    .incbin "baserom.gba", 0xDFB61B, 0xB
    .global gTrunkCursorNavF
gTrunkCursorNavF:
    .incbin "baserom.gba", 0xDFB626, 0xB
    .global gTrunkCursorNavE
gTrunkCursorNavE:
    .incbin "baserom.gba", 0xDFB631, 0xB
    .global gTrunkCursorAttrA
gTrunkCursorAttrA:
    .incbin "baserom.gba", 0xDFB63C, 0xB
    .global gTrunkCursorAttrB
gTrunkCursorAttrB:
    .incbin "baserom.gba", 0xDFB647, 0xD
    .global gDuelistLevelTooLowText
gDuelistLevelTooLowText:
    .incbin "baserom.gba", 0xDFB654, 0xA8
    .global gDataPtr_08DFB6FC
gDataPtr_08DFB6FC:
    .incbin "baserom.gba", 0xDFB6FC, 0x1AC
    .global gTypeSummonCostTilesFrench
gTypeSummonCostTilesFrench:
    .incbin "baserom.gba", 0xDFB8A8, 0x240
    .global gTypeSummonCostTilesGerman
gTypeSummonCostTilesGerman:
    .incbin "baserom.gba", 0xDFBAE8, 0x300
    .global gTypeSummonCostTilesItalian
gTypeSummonCostTilesItalian:
    .incbin "baserom.gba", 0xDFBDE8, 0x4A0

    .global gCardNames /*card name ptrs*/
gCardNames:
    .4byte gDataPtr_080AA774
    .4byte gDataPtr_080AA6F0
    .4byte gDataPtr_080AA6A0
    .4byte gDataPtr_080AA63C
    .4byte gDataPtr_080AA5F0
    .4byte gDataPtr_080AA5B0
    .4byte gDataPtr_080AA560
    .4byte gDataPtr_080AA4A0
    .4byte gDataPtr_080AA45C
    .4byte gDataPtr_080AA404
    .4byte gDataPtr_080AA38C
    .4byte gDataPtr_080AA324
    .4byte gDataPtr_080AA2C0
    .4byte gDataPtr_080AA264
    .4byte gDataPtr_080AA210
    .4byte gDataPtr_080AA1A4
    .4byte gDataPtr_080AA150
    .4byte gDataPtr_080AA0C0
    .4byte gDataPtr_080AA030
    .4byte gDataPtr_080A9FA0
    .4byte gDataPtr_080A9F10
    .4byte gDataPtr_080A9E9C
    .4byte gDataPtr_080A9E38
    .4byte gDataPtr_080A9DC8
    .4byte gDataPtr_080A9D68
    .4byte gDataPtr_080A9D1C
    .4byte gDataPtr_080A9CD0
    .4byte gDataPtr_080A9C78
    .4byte gDataPtr_080A9BFC
    .4byte gDataPtr_080A9B98
    .4byte gDataPtr_080A9B44
    .4byte gDataPtr_080A9AF0
    .4byte gDataPtr_080A9A7C
    .4byte gDataPtr_080A9A3C
    .4byte gDataPtr_080A99C0
    .4byte gDataPtr_080A9970
    .4byte gDataPtr_080A9914
    .4byte gDataPtr_080A989C
    .4byte gDataPtr_080A9820
    .4byte gDataPtr_080A97BC
    .4byte gDataPtr_080A9764
    .4byte gDataPtr_080A970C
    .4byte gDataPtr_080A968C
    .4byte gDataPtr_080A9624
    .4byte gDataPtr_080A95CC
    .4byte gDataPtr_080A956C
    .4byte gDataPtr_080A9538
    .4byte gDataPtr_080A950C
    .4byte gDataPtr_080A94E0
    .4byte gDataPtr_080A9494
    .4byte gDataPtr_080A9438
    .4byte gDataPtr_080A93DC
    .4byte gDataPtr_080A937C
    .4byte gDataPtr_080A9330
    .4byte gDataPtr_080A92FC
    .4byte gDataPtr_080A92B4
    .4byte gDataPtr_080A9260
    .4byte gDataPtr_080A9210
    .4byte gDataPtr_080A91E0
    .4byte gDataPtr_080A917C
    .4byte gDataPtr_080A912C
    .4byte gDataPtr_080A910C
    .4byte gDataPtr_080A90C4
    .4byte gDataPtr_080A9058
    .4byte gDataPtr_080A9010
    .4byte gDataPtr_080A8FC4
    .4byte gDataPtr_080A8F90
    .4byte gDataPtr_080A8F04
    .4byte gDataPtr_080A8ED0
    .4byte gDataPtr_080A8E84
    .4byte gDataPtr_080A8E34
    .4byte gDataPtr_080A8E04
    .4byte gDataPtr_080A8D94
    .4byte gDataPtr_080A8D50
    .4byte gDataPtr_080A8CDC
    .4byte gDataPtr_080A8C60
    .4byte gDataPtr_080A8C20
    .4byte gDataPtr_080A8BE0
    .4byte gDataPtr_080A8B90
    .4byte gDataPtr_080A8B48
    .4byte gDataPtr_080A8B1C
    .4byte gDataPtr_080A8AB0
    .4byte gDataPtr_080A8A30
    .4byte gDataPtr_080A89A4
    .4byte gDataPtr_080A8938
    .4byte gDataPtr_080A88D8
    .4byte gDataPtr_080A88B4
    .4byte gDataPtr_080A8858
    .4byte gDataPtr_080A87FC
    .4byte gDataPtr_080A8794
    .4byte gDataPtr_080A872C
    .4byte gDataPtr_080A86D0
    .4byte gDataPtr_080A8670
    .4byte gDataPtr_080A864C
    .4byte gDataPtr_080A85F4
    .4byte gDataPtr_080A85A8
    .4byte gDataPtr_080A8554
    .4byte gDataPtr_080A8504
    .4byte gDataPtr_080A84BC
    .4byte gDataPtr_080A8440
    .4byte gDataPtr_080A83E0
    .4byte gDataPtr_080A8358
    .4byte gDataPtr_080A82E4
    .4byte gDataPtr_080A8260
    .4byte gDataPtr_080A81E8
    .4byte gDataPtr_080A81A8
    .4byte gDataPtr_080A8140
    .4byte gDataPtr_080A80E0
    .4byte gDataPtr_080A8078
    .4byte gDataPtr_080A7FF4
    .4byte gDataPtr_080A7F68
    .4byte gDataPtr_080A7EE8
    .4byte gDataPtr_080A7EC4
    .4byte gDataPtr_080A7E80
    .4byte gDataPtr_080A7E10
    .4byte gDataPtr_080A7D88
    .4byte gDataPtr_080A7D14
    .4byte gDataPtr_080A7CAC
    .4byte gDataPtr_080A7C4C
    .4byte gDataPtr_080A7BF0
    .4byte gDataPtr_080A7BA0
    .4byte gDataPtr_080A7B4C
    .4byte gDataPtr_080A7AC4
    .4byte gDataPtr_080A7A70
    .4byte gDataPtr_080A7A2C
    .4byte gDataPtr_080A79E0
    .4byte gDataPtr_080A796C
    .4byte gDataPtr_080A7930
    .4byte gDataPtr_080A7904
    .4byte gDataPtr_080A78D0
    .4byte gDataPtr_080A786C
    .4byte gDataPtr_080A782C
    .4byte gDataPtr_080A77B4
    .4byte gDataPtr_080A7730
    .4byte gDataPtr_080A76CC
    .4byte gDataPtr_080A7678
    .4byte gDataPtr_080A761C
    .4byte gDataPtr_080A75BC
    .4byte gDataPtr_080A754C
    .4byte gDataPtr_080A74BC
    .4byte gDataPtr_080A746C
    .4byte gDataPtr_080A7410
    .4byte gDataPtr_080A73B4
    .4byte gDataPtr_080A7320
    .4byte gDataPtr_080A7288
    .4byte gDataPtr_080A71F8
    .4byte gDataPtr_080A7190
    .4byte gDataPtr_080A7148
    .4byte gDataPtr_080A70A0
    .4byte gDataPtr_080A704C
    .4byte gDataPtr_080A7018
    .4byte gDataPtr_080A6FA4
    .4byte gDataPtr_080A6F10
    .4byte gDataPtr_080A6E8C
    .4byte gDataPtr_080A6E38
    .4byte gDataPtr_080A6E08
    .4byte gDataPtr_080A6DB4
    .4byte gDataPtr_080A6D74
    .4byte gDataPtr_080A6D38
    .4byte gDataPtr_080A6CE4
    .4byte gDataPtr_080A6C94
    .4byte gDataPtr_080A6C44
    .4byte gDataPtr_080A6BD8
    .4byte gDataPtr_080A6BAC
    .4byte gDataPtr_080A6B40
    .4byte gDataPtr_080A6ADC
    .4byte gDataPtr_080A6A58
    .4byte gDataPtr_080A6A0C
    .4byte gDataPtr_080A69A4
    .4byte gDataPtr_080A6930
    .4byte gDataPtr_080A68D0
    .4byte gDataPtr_080A6890
    .4byte gDataPtr_080A6854
    .4byte gDataPtr_080A6810
    .4byte gDataPtr_080A6790
    .4byte gDataPtr_080A6738
    .4byte gDataPtr_080A66F4
    .4byte gDataPtr_080A66AC
    .4byte gDataPtr_080A6658
    .4byte gDataPtr_080A6600
    .4byte gDataPtr_080A65CC
    .4byte gDataPtr_080A6570
    .4byte gDataPtr_080A6524
    .4byte gDataPtr_080A64D0
    .4byte gDataPtr_080A64AC
    .4byte gDataPtr_080A6464
    .4byte gDataPtr_080A63F8
    .4byte gDataPtr_080A63A8
    .4byte gDataPtr_080A6360
    .4byte gDataPtr_080A6324
    .4byte gDataPtr_080A62D0
    .4byte gDataPtr_080A6284
    .4byte gDataPtr_080A6234
    .4byte gDataPtr_080A61DC
    .4byte gDataPtr_080A618C
    .4byte gDataPtr_080A615C
    .4byte gDataPtr_080A610C
    .4byte gDataPtr_080A60B4
    .4byte gDataPtr_080A6068
    .4byte gDataPtr_080A6008
    .4byte gDataPtr_080A5FB8
    .4byte gDataPtr_080A5F64
    .4byte gDataPtr_080A5EE4
    .4byte gDataPtr_080A5E84
    .4byte gDataPtr_080A5E34
    .4byte gDataPtr_080A5DC0
    .4byte gDataPtr_080A5D58
    .4byte gDataPtr_080A5D0C
    .4byte gDataPtr_080A5CC4
    .4byte gDataPtr_080A5C5C
    .4byte gDataPtr_080A5C08
    .4byte gDataPtr_080A5BBC
    .4byte gDataPtr_080A5B8C
    .4byte gDataPtr_080A5B40
    .4byte gDataPtr_080A5AAC
    .4byte gDataPtr_080A5A54
    .4byte gDataPtr_080A59EC
    .4byte gDataPtr_080A5984
    .4byte gDataPtr_080A58F8
    .4byte gDataPtr_080A58C0
    .4byte gDataPtr_080A5858
    .4byte gDataPtr_080A5818
    .4byte gDataPtr_080A57B4
    .4byte gDataPtr_080A5734
    .4byte gDataPtr_080A56DC
    .4byte gDataPtr_080A568C
    .4byte gDataPtr_080A5640
    .4byte gDataPtr_080A55E8
    .4byte gDataPtr_080A5598
    .4byte gDataPtr_080A552C
    .4byte gDataPtr_080A54E0
    .4byte gDataPtr_080A5494
    .4byte gDataPtr_080A5460
    .4byte gDataPtr_080A53EC
    .4byte gDataPtr_080A5374
    .4byte gDataPtr_080A52E8
    .4byte gDataPtr_080A525C
    .4byte gDataPtr_080A5230
    .4byte gDataPtr_080A51AC
    .4byte gDataPtr_080A515C
    .4byte gDataPtr_080A5084
    .4byte gDataPtr_080A5020
    .4byte gDataPtr_080A4FC4
    .4byte gDataPtr_080A4F6C
    .4byte gDataPtr_080A4F20
    .4byte gDataPtr_080A4ED0
    .4byte gDataPtr_080A4E6C
    .4byte gDataPtr_080A4E28
    .4byte gDataPtr_080A4DCC
    .4byte gDataPtr_080A4D78
    .4byte gDataPtr_080A4CE0
    .4byte gDataPtr_080A4C78
    .4byte gDataPtr_080A4C34
    .4byte gDataPtr_080A4BDC
    .4byte gDataPtr_080A4B8C
    .4byte gDataPtr_080A4B40
    .4byte gDataPtr_080A4ACC
    .4byte gDataPtr_080A4A54
    .4byte gDataPtr_080A49DC
    .4byte gDataPtr_080A4980
    .4byte gDataPtr_080A4914
    .4byte gDataPtr_080A48BC
    .4byte gDataPtr_080A482C
    .4byte gDataPtr_080A47B0
    .4byte gDataPtr_080A4744
    .4byte gDataPtr_080A46CC
    .4byte gDataPtr_080A4658
    .4byte gDataPtr_080A45F4
    .4byte gDataPtr_080A45A0
    .4byte gDataPtr_080A452C
    .4byte gDataPtr_080A4508
    .4byte gDataPtr_080A44B8
    .4byte gDataPtr_080A4488
    .4byte gDataPtr_080A43F0
    .4byte gDataPtr_080A4380
    .4byte gDataPtr_080A4300
    .4byte gDataPtr_080A4294
    .4byte gDataPtr_080A4234
    .4byte gDataPtr_080A41E4
    .4byte gDataPtr_080A4150
    .4byte gDataPtr_080A40D8
    .4byte gDataPtr_080A4084
    .4byte gDataPtr_080A4018
    .4byte gDataPtr_080A3FD8
    .4byte gDataPtr_080A3F84
    .4byte gDataPtr_080A3F20
    .4byte gDataPtr_080A3EDC
    .4byte gDataPtr_080A3E64
    .4byte gDataPtr_080A3DEC
    .4byte gDataPtr_080A3D90
    .4byte gDataPtr_080A3D3C
    .4byte gDataPtr_080A3D04
    .4byte gDataPtr_080A3CD0
    .4byte gDataPtr_080A3C30
    .4byte gDataPtr_080A3B9C
    .4byte gDataPtr_080A3B54
    .4byte gDataPtr_080A3AD0
    .4byte gDataPtr_080A3A0C
    .4byte gDataPtr_080A396C
    .4byte gDataPtr_080A3914
    .4byte gDataPtr_080A38E0
    .4byte gDataPtr_080A387C
    .4byte gDataPtr_080A37F0
    .4byte gDataPtr_080A3798
    .4byte gDataPtr_080A3728
    .4byte gDataPtr_080A36BC
    .4byte gDataPtr_080A3618
    .4byte gDataPtr_080A35C8
    .4byte gDataPtr_080A3570
    .4byte gDataPtr_080A3520
    .4byte gDataPtr_080A34CC
    .4byte gDataPtr_080A3478
    .4byte gDataPtr_080A3408
    .4byte gDataPtr_080A33B4
    .4byte gDataPtr_080A334C
    .4byte gDataPtr_080A32F0
    .4byte gDataPtr_080A329C
    .4byte gDataPtr_080A324C
    .4byte gDataPtr_080A31EC
    .4byte gDataPtr_080A319C
    .4byte gDataPtr_080A3148
    .4byte gDataPtr_080A30D8
    .4byte gDataPtr_080A3080
    .4byte gDataPtr_080A3000
    .4byte gDataPtr_080A2FB8
    .4byte gDataPtr_080A2F34
    .4byte gDataPtr_080A2EB0
    .4byte gDataPtr_080A2E5C
    .4byte gDataPtr_080A2DF8
    .4byte gDataPtr_080A2D8C
    .4byte gDataPtr_080A2D64
    .4byte gDataPtr_080A2D28
    .4byte gDataPtr_080A2CF8
    .4byte gDataPtr_080A2CD4
    .4byte gDataPtr_080A2CB8
    .4byte gDataPtr_080A2C98
    .4byte gDataPtr_080A2C50
    .4byte gDataPtr_080A2C20
    .4byte gDataPtr_080A2BD4
    .4byte gDataPtr_080A2B88
    .4byte gDataPtr_080A2AF4
    .4byte gDataPtr_080A2AA4
    .4byte gDataPtr_080A2A18
    .4byte gDataPtr_080A29E4
    .4byte gDataPtr_080A29B0
    .4byte gDataPtr_080A2968
    .4byte gDataPtr_080A293C
    .4byte gDataPtr_080A28E4
    .4byte gDataPtr_080A2864
    .4byte gDataPtr_080A27F8
    .4byte gDataPtr_080A2784
    .4byte gDataPtr_080A2754
    .4byte gDataPtr_080A26C8
    .4byte gDataPtr_080A2688
    .4byte gDataPtr_080A2638
    .4byte gDataPtr_080A25DC
    .4byte gDataPtr_080A2570
    .4byte gDataPtr_080A253C
    .4byte gDataPtr_080A2508
    .4byte gDataPtr_080A2498
    .4byte gDataPtr_080A2448
    .4byte gDataPtr_080A23EC
    .4byte gDataPtr_080A237C
    .4byte gDataPtr_080A232C
    .4byte gDataPtr_080A22B0
    .4byte gDataPtr_080A224C
    .4byte gDataPtr_080A21F0
    .4byte gDataPtr_080A21B0
    .4byte gDataPtr_080A2148
    .4byte gDataPtr_080A2100
    .4byte gDataPtr_080A209C
    .4byte gDataPtr_080A203C
    .4byte gDataPtr_080A200C
    .4byte gDataPtr_080A1FE0
    .4byte gDataPtr_080A1F80
    .4byte gDataPtr_080A1F2C
    .4byte gDataPtr_080A1EC8
    .4byte gDataPtr_080A1E50
    .4byte gDataPtr_080A1DF8
    .4byte gDataPtr_080A1D54
    .4byte gDataPtr_080A1CC8
    .4byte gDataPtr_080A1C70
    .4byte gDataPtr_080A1C1C
    .4byte gDataPtr_080A1BC8
    .4byte gDataPtr_080A1B74
    .4byte gDataPtr_080A1B34
    .4byte gDataPtr_080A1AB8
    .4byte gDataPtr_080A1A64
    .4byte gDataPtr_080A1A08
    .4byte gDataPtr_080A198C
    .4byte gDataPtr_080A1924
    .4byte gDataPtr_080A1900
    .4byte gDataPtr_080A18C8
    .4byte gDataPtr_080A1874
    .4byte gDataPtr_080A1818
    .4byte gDataPtr_080A17CC
    .4byte gDataPtr_080A179C
    .4byte gDataPtr_080A1770
    .4byte gDataPtr_080A1740
    .4byte gDataPtr_080A16BC
    .4byte gDataPtr_080A1624
    .4byte gDataPtr_080A15F0
    .4byte gDataPtr_080A15A4
    .4byte gDataPtr_080A1574
    .4byte gDataPtr_080A151C
    .4byte gDataPtr_080A14BC
    .4byte gDataPtr_080A1450
    .4byte gDataPtr_080A1400
    .4byte gDataPtr_080A138C
    .4byte gDataPtr_080A1338
    .4byte gDataPtr_080A12D4
    .4byte gDataPtr_080A1298
    .4byte gDataPtr_080A11C0
    .4byte gDataPtr_080A1178
    .4byte gDataPtr_080A111C
    .4byte gDataPtr_080A10B8
    .4byte gDataPtr_080A107C
    .4byte gDataPtr_080A1018
    .4byte gDataPtr_080A0FE8
    .4byte gDataPtr_080A0F74
    .4byte gDataPtr_080A0F34
    .4byte gDataPtr_080A0EDC
    .4byte gDataPtr_080A0EA4
    .4byte gDataPtr_080A0E54
    .4byte gDataPtr_080A0E04
    .4byte gDataPtr_080A0DB0
    .4byte gDataPtr_080A0D64
    .4byte gDataPtr_080A0D18
    .4byte gDataPtr_080A0CB8
    .4byte gDataPtr_080A0C54
    .4byte gDataPtr_080A0C24
    .4byte gDataPtr_080A0BDC
    .4byte gDataPtr_080A0B78
    .4byte gDataPtr_080A0B30
    .4byte gDataPtr_080A0ACC
    .4byte gDataPtr_080A0AA4
    .4byte gDataPtr_080A0A54
    .4byte gDataPtr_080A09F4
    .4byte gDataPtr_080A09A4
    .4byte gDataPtr_080A0938
    .4byte gDataPtr_080A08D0
    .4byte gDataPtr_080A0888
    .4byte gDataPtr_080A083C
    .4byte gDataPtr_080A07DC
    .4byte gDataPtr_080A079C
    .4byte gDataPtr_080A075C
    .4byte gDataPtr_080A070C
    .4byte gDataPtr_080A0690
    .4byte gDataPtr_080A0638
    .4byte gDataPtr_080A05A8
    .4byte gDataPtr_080A0558
    .4byte gDataPtr_080A0518
    .4byte gDataPtr_080A04E8
    .4byte gDataPtr_080A0484
    .4byte gDataPtr_080A0424
    .4byte gDataPtr_080A03D8
    .4byte gDataPtr_080A0370
    .4byte gDataPtr_080A030C
    .4byte gDataPtr_080A02B0
    .4byte gDataPtr_080A0250
    .4byte gDataPtr_080A01F8
    .4byte gDataPtr_080A01A0
    .4byte gDataPtr_080A011C
    .4byte gDataPtr_080A00B4
    .4byte gDataPtr_080A006C
    .4byte gDataPtr_080A0018
    .4byte gDataPtr_0809FFB0
    .4byte gDataPtr_0809FF40
    .4byte gDataPtr_0809FEF8
    .4byte gDataPtr_0809FEAC
    .4byte gDataPtr_0809FE54
    .4byte gDataPtr_0809FDFC
    .4byte gDataPtr_0809FD88
    .4byte gDataPtr_0809FD24
    .4byte gDataPtr_0809FCE0
    .4byte gDataPtr_0809FC80
    .4byte gDataPtr_0809FC4C
    .4byte gDataPtr_0809FC08
    .4byte gDataPtr_0809FB80
    .4byte gDataPtr_0809FB18
    .4byte gDataPtr_0809FAD8
    .4byte gDataPtr_0809FA9C
    .4byte gDataPtr_0809FA64
    .4byte gDataPtr_0809FA38
    .4byte gDataPtr_0809FA14
    .4byte gDataPtr_0809F9DC
    .4byte gDataPtr_0809F9A0
    .4byte gDataPtr_0809F95C
    .4byte gDataPtr_0809F8FC
    .4byte gDataPtr_0809F8AC
    .4byte gDataPtr_0809F860
    .4byte gDataPtr_0809F834
    .4byte gDataPtr_0809F7F0
    .4byte gDataPtr_0809F7B0
    .4byte gDataPtr_0809F73C
    .4byte gDataPtr_0809F6F4
    .4byte gDataPtr_0809F6C8
    .4byte gDataPtr_0809F690
    .4byte gDataPtr_0809F64C
    .4byte gDataPtr_0809F604
    .4byte gDataPtr_0809F5A8
    .4byte gDataPtr_0809F538
    .4byte gDataPtr_0809F4DC
    .4byte gDataPtr_0809F470
    .4byte gDataPtr_0809F414
    .4byte gDataPtr_0809F3D8
    .4byte gDataPtr_0809F38C
    .4byte gDataPtr_0809F33C
    .4byte gDataPtr_0809F2F4
    .4byte gDataPtr_0809F29C
    .4byte gDataPtr_0809F24C
    .4byte gDataPtr_0809F1F8
    .4byte gDataPtr_0809F1A4
    .4byte gDataPtr_0809F118
    .4byte gDataPtr_0809F0C4
    .4byte gDataPtr_0809F034
    .4byte gDataPtr_0809EFFC
    .4byte gDataPtr_0809EF8C
    .4byte gDataPtr_0809EF28
    .4byte gDataPtr_0809EEDC
    .4byte gDataPtr_0809EE88
    .4byte gDataPtr_0809EE40
    .4byte gDataPtr_0809EDEC
    .4byte gDataPtr_0809ED78
    .4byte gDataPtr_0809ED24
    .4byte gDataPtr_0809ECB4
    .4byte gDataPtr_0809EC48
    .4byte gDataPtr_0809EBF4
    .4byte gDataPtr_0809EBD0
    .4byte gDataPtr_0809EB6C
    .4byte gDataPtr_0809EAF0
    .4byte gDataPtr_0809EA9C
    .4byte gDataPtr_0809EA4C
    .4byte gDataPtr_0809E9F4
    .4byte gDataPtr_0809E9D0
    .4byte gDataPtr_0809E980
    .4byte gDataPtr_0809E944
    .4byte gDataPtr_0809E8E4
    .4byte gDataPtr_0809E8A8
    .4byte gDataPtr_0809E824
    .4byte gDataPtr_0809E7EC
    .4byte gDataPtr_0809E7B0
    .4byte gDataPtr_0809E768
    .4byte gDataPtr_0809E704
    .4byte gDataPtr_0809E6B0
    .4byte gDataPtr_0809E680
    .4byte gDataPtr_0809E638
    .4byte gDataPtr_0809E608
    .4byte gDataPtr_0809E5B8
    .4byte gDataPtr_0809E564
    .4byte gDataPtr_0809E4E8
    .4byte gDataPtr_0809E49C
    .4byte gDataPtr_0809E3DC
    .4byte gDataPtr_0809E384
    .4byte gDataPtr_0809E318
    .4byte gDataPtr_0809E2AC
    .4byte gDataPtr_0809E240
    .4byte gDataPtr_0809E1DC
    .4byte gDataPtr_0809E178
    .4byte gDataPtr_0809E128
    .4byte gDataPtr_0809E088
    .4byte gDataPtr_0809E034
    .4byte gDataPtr_0809DFE8
    .4byte gDataPtr_0809DF8C
    .4byte gDataPtr_0809DF0C
    .4byte gDataPtr_0809DED4
    .4byte gDataPtr_0809DE90
    .4byte gDataPtr_0809DE28
    .4byte gDataPtr_0809DDC4
    .4byte gDataPtr_0809DD98
    .4byte gDataPtr_0809DD5C
    .4byte gDataPtr_0809DCD4
    .4byte gDataPtr_0809DC70
    .4byte gDataPtr_0809DC34
    .4byte gDataPtr_0809DBAC
    .4byte gDataPtr_0809DB50
    .4byte gDataPtr_0809DAC4
    .4byte gDataPtr_0809DA6C
    .4byte gDataPtr_0809D9EC
    .4byte gDataPtr_0809D998
    .4byte gDataPtr_0809D944
    .4byte gDataPtr_0809D90C
    .4byte gDataPtr_0809D8B8
    .4byte gDataPtr_0809D858
    .4byte gDataPtr_0809D7D8
    .4byte gDataPtr_0809D758
    .4byte gDataPtr_0809D6D8
    .4byte gDataPtr_0809D658
    .4byte gDataPtr_0809D60C
    .4byte gDataPtr_0809D5A8
    .4byte gDataPtr_0809D558
    .4byte gDataPtr_0809D508
    .4byte gDataPtr_0809D4D8
    .4byte gDataPtr_0809D47C
    .4byte gDataPtr_0809D410
    .4byte gDataPtr_0809D3A4
    .4byte gDataPtr_0809D34C
    .4byte gDataPtr_0809D2F4
    .4byte gDataPtr_0809D29C
    .4byte gDataPtr_0809D244
    .4byte gDataPtr_0809D1F0
    .4byte gDataPtr_0809D194
    .4byte gDataPtr_0809D138
    .4byte gDataPtr_0809D0F0
    .4byte gDataPtr_0809D0B4
    .4byte gDataPtr_0809D068
    .4byte gDataPtr_0809D034
    .4byte gDataPtr_0809CFDC
    .4byte gDataPtr_0809CF6C
    .4byte gDataPtr_0809CF00
    .4byte gDataPtr_0809CE98
    .4byte gDataPtr_0809CE18
    .4byte gDataPtr_0809CDC4
    .4byte gDataPtr_0809CD24
    .4byte gDataPtr_0809CCCC
    .4byte gDataPtr_0809CC64
    .4byte gDataPtr_0809CBFC
    .4byte gDataPtr_0809CBB0
    .4byte gDataPtr_0809CB2C
    .4byte gDataPtr_0809CAE4
    .4byte gDataPtr_0809CAA0
    .4byte gDataPtr_0809CA3C
    .4byte gDataPtr_0809C9F4
    .4byte gDataPtr_0809C9BC
    .4byte gDataPtr_0809C954
    .4byte gDataPtr_0809C8F0
    .4byte gDataPtr_0809C890
    .4byte gDataPtr_0809C84C
    .4byte gDataPtr_0809C7E4
    .4byte gDataPtr_0809C784
    .4byte gDataPtr_0809C71C
    .4byte gDataPtr_0809C69C
    .4byte gDataPtr_0809C638
    .4byte gDataPtr_0809C5C8
    .4byte gDataPtr_0809C56C
    .4byte gDataPtr_0809C504
    .4byte gDataPtr_0809C4A8
    .4byte gDataPtr_0809C474
    .4byte gDataPtr_0809C3EC
    .4byte gDataPtr_0809C38C
    .4byte gDataPtr_0809C2E8
    .4byte gDataPtr_0809C284
    .4byte gDataPtr_0809C218
    .4byte gDataPtr_0809C1C8
    .4byte gDataPtr_0809C114
    .4byte gDataPtr_0809C088
    .4byte gDataPtr_0809C01C
    .4byte gDataPtr_0809BFC4
    .4byte gDataPtr_0809BF60
    .4byte gDataPtr_0809BF04
    .4byte gDataPtr_0809BEA4
    .4byte gDataPtr_0809BE44
    .4byte gDataPtr_0809BDE0
    .4byte gDataPtr_0809BD70
    .4byte gDataPtr_0809BD30
    .4byte gDataPtr_0809BCD4
    .4byte gDataPtr_0809BC88
    .4byte gDataPtr_0809BC4C
    .4byte gDataPtr_0809BC08
    .4byte gDataPtr_0809BBA0
    .4byte gDataPtr_0809BB4C
    .4byte gDataPtr_0809BAF0
    .4byte gDataPtr_0809BA7C
    .4byte gDataPtr_0809BA18
    .4byte gDataPtr_0809B9BC
    .4byte gDataPtr_0809B96C
    .4byte gDataPtr_0809B8DC
    .4byte gDataPtr_0809B87C
    .4byte gDataPtr_0809B820
    .4byte gDataPtr_0809B7C0
    .4byte gDataPtr_0809B748
    .4byte gDataPtr_0809B6C8
    .4byte gDataPtr_0809B64C
    .4byte gDataPtr_0809B604
    .4byte gDataPtr_0809B5A4
    .4byte gDataPtr_0809B53C
    .4byte gDataPtr_0809B4D8
    .4byte gDataPtr_0809B480
    .4byte gDataPtr_0809B3E0
    .4byte gDataPtr_0809B37C
    .4byte gDataPtr_0809B2E4
    .4byte gDataPtr_0809B264
    .4byte gDataPtr_0809B224
    .4byte gDataPtr_0809B1D4
    .4byte gDataPtr_0809B178
    .4byte gDataPtr_0809B114
    .4byte gDataPtr_0809B0BC
    .4byte gDataPtr_0809B058
    .4byte gDataPtr_0809AFD0
    .4byte gDataPtr_0809AF7C
    .4byte gDataPtr_0809AF30
    .4byte gDataPtr_0809AEA0
    .4byte gDataPtr_0809AE38
    .4byte gDataPtr_0809ADC8
    .4byte gDataPtr_0809AD60
    .4byte gDataPtr_0809AD1C
    .4byte gDataPtr_0809ACD0
    .4byte gDataPtr_0809ACA4
    .4byte gDataPtr_0809AC18
    .4byte gDataPtr_0809ABB8
    .4byte gDataPtr_0809AB44
    .4byte gDataPtr_0809AACC
    .4byte gDataPtr_0809AA6C
    .4byte gDataPtr_0809AA34
    .4byte gDataPtr_0809A9D4
    .4byte gDataPtr_0809A96C
    .4byte gDataPtr_0809A8EC
    .4byte gDataPtr_0809A890
    .4byte gDataPtr_0809A844
    .4byte gDataPtr_0809A818
    .4byte gDataPtr_0809A7C0
    .4byte gDataPtr_0809A768
    .4byte gDataPtr_0809A710
    .4byte gDataPtr_0809A6A0
    .4byte gDataPtr_0809A634
    .4byte gDataPtr_0809A5D8
    .4byte gDataPtr_0809A58C
    .4byte gDataPtr_0809A530
    .4byte gDataPtr_0809A4D8
    .4byte gDataPtr_0809A490
    .4byte gDataPtr_0809A3F4
    .4byte gDataPtr_0809A37C
    .4byte gDataPtr_0809A30C
    .4byte gDataPtr_0809A2B8
    .4byte gDataPtr_0809A25C
    .4byte gDataPtr_0809A1F0
    .4byte gDataPtr_0809A1BC
    .4byte gDataPtr_0809A168
    .4byte gDataPtr_0809A118
    .4byte gDataPtr_0809A098
    .4byte gDataPtr_0809A00C
    .4byte gDataPtr_08099FD0
    .4byte gDataPtr_08099F84
    .4byte gDataPtr_08099F1C
    .4byte gDataPtr_08099EA4
    .4byte gDataPtr_08099E2C
    .4byte gDataPtr_08099DCC
    .4byte gDataPtr_08099D94
    .4byte gDataPtr_08099D10
    .4byte gDataPtr_08099C90
    .4byte gDataPtr_08099BF8
    .4byte gDataPtr_08099B98
    .4byte gDataPtr_08099AE8
    .4byte gDataPtr_08099A98
    .4byte gDataPtr_08099A24
    .4byte gDataPtr_080999C4
    .4byte gDataPtr_08099958
    .4byte gDataPtr_080998A8
    .4byte gDataPtr_0809981C
    .4byte gDataPtr_080997E8
    .4byte gDataPtr_08099740
    .4byte gDataPtr_08099698
    .4byte gDataPtr_08099674
    .4byte gDataPtr_080995F4
    .4byte gDataPtr_080995A8
    .4byte gDataPtr_08099540
    .4byte gDataPtr_080994DC
    .4byte gDataPtr_08099458
    .4byte gDataPtr_080993E0
    .4byte gDataPtr_08099374
    .4byte gDataPtr_08099308
    .4byte gDataPtr_08099294
    .4byte gDataPtr_08099234
    .4byte gDataPtr_080991D0
    .4byte gDataPtr_0809915C
    .4byte gDataPtr_08099100
    .4byte gDataPtr_080990A8
    .4byte gDataPtr_08099020
    .4byte gDataPtr_08098FAC
    .4byte gDataPtr_08098F4C
    .4byte gDataPtr_08098EC8
    .4byte gDataPtr_08098E34
    .4byte gDataPtr_08098DE0
    .4byte gDataPtr_08098D84
    .4byte gDataPtr_08098D34
    .4byte gDataPtr_08098CC0
    .4byte gDataPtr_08098C6C
    .4byte gDataPtr_08098C34
    .4byte gDataPtr_08098BD8
    .4byte gDataPtr_08098B5C
    .4byte gDataPtr_08098AB0
    .4byte gDataPtr_08098A50
    .4byte gDataPtr_080989FC
    .4byte gDataPtr_08098980
    .4byte gDataPtr_08098928
    .4byte gDataPtr_080988E0
    .4byte gDataPtr_08098870
    .4byte gDataPtr_080987FC
    .4byte gDataPtr_08098780
    .4byte gDataPtr_08098724
    .4byte gDataPtr_080986C0
    .4byte gDataPtr_08098668
    .4byte gDataPtr_080985F8
    .4byte gDataPtr_080985A8
    .4byte gDataPtr_080984F4
    .4byte gDataPtr_08098488
    .4byte gDataPtr_08098420
    .4byte gDataPtr_080983A8
    .4byte gDataPtr_0809834C
    .4byte gDataPtr_080982DC
    .4byte gDataPtr_0809826C
.ifdef MODS
    .4byte gMagicCylinderName
    .endif
    .global gCardDescriptionPtrs
gCardDescriptionPtrs:
    .4byte gDataPtr_080AA774
    .4byte gDataPtr_080ADEF0
    .4byte gDataPtr_080ADEDC
    .4byte gDataPtr_080ADECC
    .4byte gDataPtr_080ADEBC
    .4byte gDataPtr_080ADEB0
    .4byte gDataPtr_080ADEA4
    .4byte gDataPtr_080ADE94
    .4byte gDataPtr_080ADE88
    .4byte gDataPtr_080ADE78
    .4byte gDataPtr_080ADE6C
    .4byte gDataPtr_080ADE64
    .4byte gDataPtr_080ADE50
    .4byte gDataPtr_080ADE40
    .4byte gDataPtr_080ADE38
    .4byte gDataPtr_080ADE2C
    .4byte gDataPtr_080ADE20
    .4byte gDataPtr_080ADE0C
    .4byte gDataPtr_080ADDF8
    .4byte gDataPtr_080ADDE4
    .4byte gDataPtr_080ADDD0
    .4byte gDataPtr_080ADDB8
    .4byte gDataPtr_080ADDA8
    .4byte gDataPtr_080ADD8C
    .4byte gDataPtr_080ADD84
    .4byte gDataPtr_080ADD7C
    .4byte gDataPtr_080ADD6C
    .4byte gDataPtr_080ADD60
    .4byte gDataPtr_080ADD48
    .4byte gDataPtr_080ADD2C
    .4byte gDataPtr_080ADD10
    .4byte gDataPtr_080ADCFC
    .4byte gDataPtr_080ADCE0
    .4byte gDataPtr_080ADCD0
    .4byte gDataPtr_080ADCBC
    .4byte gDataPtr_080ADCA4
    .4byte gDataPtr_080ADC90
    .4byte gDataPtr_080ADC80
    .4byte gDataPtr_080ADC70
    .4byte gDataPtr_080ADC58
    .4byte gDataPtr_080ADC50
    .4byte gDataPtr_080ADC40
    .4byte gDataPtr_080ADC28
    .4byte gDataPtr_080ADC14
    .4byte gDataPtr_080ADC00
    .4byte gDataPtr_080ADBF4
    .4byte gDataPtr_080ADBE4
    .4byte gDataPtr_080ADBD8
    .4byte gDataPtr_080ADBCC
    .4byte gDataPtr_080ADBBC
    .4byte gDataPtr_080ADBB0
    .4byte gDataPtr_080ADBA8
    .4byte gDataPtr_080ADB90
    .4byte gDataPtr_080ADB80
    .4byte gDataPtr_080ADB74
    .4byte gDataPtr_080ADB68
    .4byte gDataPtr_080ADB5C
    .4byte gDataPtr_080ADB4C
    .4byte gDataPtr_080ADB40
    .4byte gDataPtr_080ADB30
    .4byte gDataPtr_080ADB1C
    .4byte gDataPtr_080ADB10
    .4byte gDataPtr_080ADAFC
    .4byte gDataPtr_080ADAE4
    .4byte gDataPtr_080ADAD0
    .4byte gDataPtr_080ADABC
    .4byte gDataPtr_080ADAB0
    .4byte gDataPtr_080ADA94
    .4byte gDataPtr_080ADA88
    .4byte gDataPtr_080ADA80
    .4byte gDataPtr_080ADA6C
    .4byte gDataPtr_080ADA50
    .4byte gDataPtr_080ADA44
    .4byte gDataPtr_080ADA3C
    .4byte gDataPtr_080ADA30
    .4byte gDataPtr_080ADA24
    .4byte gDataPtr_080ADA14
    .4byte gDataPtr_080ADA04
    .4byte gDataPtr_080AD9F0
    .4byte gDataPtr_080AD9E0
    .4byte gDataPtr_080AD9CC
    .4byte gDataPtr_080AD9C0
    .4byte gDataPtr_080AD9B0
    .4byte gDataPtr_080AD9A0
    .4byte gDataPtr_080AD98C
    .4byte gDataPtr_080AD97C
    .4byte gDataPtr_080AD970
    .4byte gDataPtr_080AD960
    .4byte gDataPtr_080AD948
    .4byte gDataPtr_080AD930
    .4byte gDataPtr_080AD924
    .4byte gDataPtr_080AD914
    .4byte gDataPtr_080AD900
    .4byte gDataPtr_080AD8F4
    .4byte gDataPtr_080AD8E0
    .4byte gDataPtr_080AD8CC
    .4byte gDataPtr_080AD8BC
    .4byte gDataPtr_080AD8A8
    .4byte gDataPtr_080AD88C
    .4byte gDataPtr_080AD870
    .4byte gDataPtr_080AD854
    .4byte gDataPtr_080AD848
    .4byte gDataPtr_080AD83C
    .4byte gDataPtr_080AD830
    .4byte gDataPtr_080AD81C
    .4byte gDataPtr_080AD80C
    .4byte gDataPtr_080AD800
    .4byte gDataPtr_080AD7EC
    .4byte gDataPtr_080AD7E0
    .4byte gDataPtr_080AD7D4
    .4byte gDataPtr_080AD7C0
    .4byte gDataPtr_080AD7A8
    .4byte gDataPtr_080AD79C
    .4byte gDataPtr_080AD790
    .4byte gDataPtr_080AD784
    .4byte gDataPtr_080AD768
    .4byte gDataPtr_080AD74C
    .4byte gDataPtr_080AD72C
    .4byte gDataPtr_080AD710
    .4byte gDataPtr_080AD6F4
    .4byte gDataPtr_080AD6E0
    .4byte gDataPtr_080AD6D4
    .4byte gDataPtr_080AD6C4
    .4byte gDataPtr_080AD6B0
    .4byte gDataPtr_080AD6A0
    .4byte gDataPtr_080AD68C
    .4byte gDataPtr_080AD678
    .4byte gDataPtr_080AD66C
    .4byte gDataPtr_080AD660
    .4byte gDataPtr_080AD658
    .4byte gDataPtr_080AD640
    .4byte gDataPtr_080AD630
    .4byte gDataPtr_080AD614
    .4byte gDataPtr_080AD600
    .4byte gDataPtr_080AD5EC
    .4byte gDataPtr_080AD5E0
    .4byte gDataPtr_080AD5D0
    .4byte gDataPtr_080AD5B8
    .4byte gDataPtr_080AD5A0
    .4byte gDataPtr_080AD590
    .4byte gDataPtr_080AD580
    .4byte gDataPtr_080AD570
    .4byte gDataPtr_080AD564
    .4byte gDataPtr_080AD54C
    .4byte gDataPtr_080AD53C
    .4byte gDataPtr_080AD530
    .4byte gDataPtr_080AD524
    .4byte gDataPtr_080AD510
    .4byte gDataPtr_080AD504
    .4byte gDataPtr_080AD4EC
    .4byte gDataPtr_080AD4E0
    .4byte gDataPtr_080AD4CC
    .4byte gDataPtr_080AD4BC
    .4byte gDataPtr_080AD4A8
    .4byte gDataPtr_080AD494
    .4byte gDataPtr_080AD488
    .4byte gDataPtr_080AD478
    .4byte gDataPtr_080AD470
    .4byte gDataPtr_080AD460
    .4byte gDataPtr_080AD44C
    .4byte gDataPtr_080AD43C
    .4byte gDataPtr_080AD42C
    .4byte gDataPtr_080AD420
    .4byte gDataPtr_080AD408
    .4byte gDataPtr_080AD3F8
    .4byte gDataPtr_080AD3DC
    .4byte gDataPtr_080AD3D0
    .4byte gDataPtr_080AD3C4
    .global gDataPtr_08DFD1AC
gDataPtr_08DFD1AC:
    .4byte gDataPtr_080AD3B8
    .4byte gDataPtr_080AD3AC
    .4byte gDataPtr_080AD3A0
    .4byte gDataPtr_080AD394
    .4byte gDataPtr_080AD388
    .4byte gDataPtr_080AD37C
    .4byte gDataPtr_080AD368
    .4byte gDataPtr_080AD358
    .4byte gDataPtr_080AD344
    .4byte gDataPtr_080AD334
    .4byte gDataPtr_080AD320
    .4byte gDataPtr_080AD314
    .4byte gDataPtr_080AD308
    .4byte gDataPtr_080AD2F8
    .4byte gDataPtr_080AD2EC
    .4byte gDataPtr_080AD2D8
    .4byte gDataPtr_080AD2CC
    .4byte gDataPtr_080AD2BC
    .4byte gDataPtr_080AD2B0
    .4byte gDataPtr_080AD298
    .4byte gDataPtr_080AD280
    .4byte gDataPtr_080AD26C
    .4byte gDataPtr_080AD25C
    .4byte gDataPtr_080AD248
    .4byte gDataPtr_080AD23C
    .4byte gDataPtr_080AD230
    .4byte gDataPtr_080AD228
    .4byte gDataPtr_080AD21C
    .4byte gDataPtr_080AD208
    .4byte gDataPtr_080AD1F8
    .4byte gDataPtr_080AD1E4
    .4byte gDataPtr_080AD1D0
    .4byte gDataPtr_080AD1C4
    .4byte gDataPtr_080AD1B4
    .4byte gDataPtr_080AD1A0
    .4byte gDataPtr_080AD194
    .4byte gDataPtr_080AD180
    .4byte gDataPtr_080AD170
    .4byte gDataPtr_080AD168
    .4byte gDataPtr_080AD15C
    .4byte gDataPtr_080AD150
    .4byte gDataPtr_080AD140
    .4byte gDataPtr_080AD134
    .4byte gDataPtr_080AD120
    .4byte gDataPtr_080AD114
    .4byte gDataPtr_080AD100
    .4byte gDataPtr_080AD0F0
    .4byte gDataPtr_080AD0DC
    .4byte gDataPtr_080AD0C4
    .4byte gDataPtr_080AD0A4
    .4byte gDataPtr_080AD088
    .4byte gDataPtr_080AD078
    .4byte gDataPtr_080AD06C
    .4byte gDataPtr_080AD064
    .4byte gDataPtr_080AD054
    .4byte gDataPtr_080AD044
    .4byte gDataPtr_080AD030
    .4byte gDataPtr_080AD020
    .4byte gDataPtr_080AD010
    .4byte gDataPtr_080AD000
    .4byte gDataPtr_080ACFF8
    .4byte gDataPtr_080ACFEC
    .4byte gDataPtr_080ACFD8
    .4byte gDataPtr_080ACFC4
    .4byte gDataPtr_080ACFB8
    .4byte gDataPtr_080ACFA8
    .4byte gDataPtr_080ACF94
    .4byte gDataPtr_080ACF80
    .4byte gDataPtr_080ACF6C
    .4byte gDataPtr_080ACF64
    .4byte gDataPtr_080ACF50
    .4byte gDataPtr_080ACF38
    .4byte gDataPtr_080ACF18
    .4byte gDataPtr_080ACF0C
    .4byte gDataPtr_080ACEFC
    .4byte gDataPtr_080ACEE4
    .4byte gDataPtr_080ACED8
    .4byte gDataPtr_080ACEC0
    .4byte gDataPtr_080ACEB4
    .4byte gDataPtr_080ACEA0
    .4byte gDataPtr_080ACE80
    .4byte gDataPtr_080ACE74
    .4byte gDataPtr_080ACE58
    .4byte gDataPtr_080ACE4C
    .4byte gDataPtr_080ACE34
    .4byte gDataPtr_080ACE24
    .4byte gDataPtr_080ACE14
    .4byte gDataPtr_080ACDFC
    .4byte gDataPtr_080ACDEC
    .4byte gDataPtr_080ACDD4
    .4byte gDataPtr_080ACDC4
    .4byte gDataPtr_080ACDAC
    .4byte gDataPtr_080ACD94
    .4byte gDataPtr_080ACD88
    .4byte gDataPtr_080ACD78
    .4byte gDataPtr_080ACD68
    .4byte gDataPtr_080ACD4C
    .4byte gDataPtr_080ACD40
    .4byte gDataPtr_080ACD34
    .4byte gDataPtr_080ACD24
    .4byte gDataPtr_080ACD10
    .4byte gDataPtr_080ACCFC
    .4byte gDataPtr_080ACCF4
    .4byte gDataPtr_080ACCE0
    .4byte gDataPtr_080ACCD4
    .4byte gDataPtr_080ACCC8
    .4byte gDataPtr_080ACCBC
    .4byte gDataPtr_080ACCA8
    .4byte gDataPtr_080ACC9C
    .4byte gDataPtr_080ACC8C
    .4byte gDataPtr_080ACC80
    .4byte gDataPtr_080ACC6C
    .4byte gDataPtr_080ACC54
    .4byte gDataPtr_080ACC44
    .4byte gDataPtr_080ACC38
    .4byte gDataPtr_080ACC2C
    .4byte gDataPtr_080ACC1C
    .4byte gDataPtr_080ACC08
    .4byte gDataPtr_080ACBF4
    .4byte gDataPtr_080ACBE4
    .4byte gDataPtr_080ACBD8
    .4byte gDataPtr_080ACBC4
    .4byte gDataPtr_080ACBB8
    .4byte gDataPtr_080ACBAC
    .4byte gDataPtr_080ACBA0
    .4byte gDataPtr_080ACB8C
    .4byte gDataPtr_080ACB78
    .4byte gDataPtr_080ACB68
    .4byte gDataPtr_080ACB5C
    .4byte gDataPtr_080ACB3C
    .4byte gDataPtr_080ACB2C
    .4byte gDataPtr_080ACB24
    .4byte gDataPtr_080ACB18
    .4byte gDataPtr_080ACB0C
    .4byte gDataPtr_080ACB00
    .4byte gDataPtr_080ACAF0
    .4byte gDataPtr_080ACAE0
    .4byte gDataPtr_080ACACC
    .4byte gDataPtr_080ACABC
    .4byte gDataPtr_080ACAB0
    .4byte gDataPtr_080ACAA4
    .4byte gDataPtr_080ACA94
    .4byte gDataPtr_080ACA8C
    .4byte gDataPtr_080ACA7C
    .4byte gDataPtr_080ACA70
    .4byte gDataPtr_080ACA68
    .4byte gDataPtr_080ACA58
    .4byte gDataPtr_080ACA48
    .4byte gDataPtr_080ACA40
    .4byte gDataPtr_080ACA28
    .4byte gDataPtr_080ACA10
    .4byte gDataPtr_080ACA04
    .4byte gDataPtr_080AC9F4
    .4byte gDataPtr_080AC9E4
    .4byte gDataPtr_080AC9DC
    .4byte gDataPtr_080AC9D0
    .4byte gDataPtr_080AC9C8
    .4byte gDataPtr_080AC9B8
    .4byte gDataPtr_080AC9AC
    .4byte gDataPtr_080AC998
    .4byte gDataPtr_080AC988
    .4byte gDataPtr_080AC970
    .4byte gDataPtr_080AC96C
    .4byte gDataPtr_080AC964
    .4byte gDataPtr_080AC960
    .4byte gDataPtr_080AC958
    .4byte gDataPtr_080AC954
    .4byte gDataPtr_080AC950
    .4byte gDataPtr_080AC93C
    .4byte gDataPtr_080AC928
    .4byte gDataPtr_080AC914
    .4byte gDataPtr_080AC900
    .4byte gDataPtr_080AC8F0
    .4byte gDataPtr_080AC8E0
    .4byte gDataPtr_080AC8C4
    .4byte gDataPtr_080AC8BC
    .4byte gDataPtr_080AC8A8
    .4byte gDataPtr_080AC898
    .4byte gDataPtr_080AC888
    .4byte gDataPtr_080AC87C
    .4byte gDataPtr_080AC870
    .4byte gDataPtr_080AC860
    .4byte gDataPtr_080AC850
    .4byte gDataPtr_080AC844
    .4byte gDataPtr_080AC834
    .4byte gDataPtr_080AC824
    .4byte gDataPtr_080AC818
    .4byte gDataPtr_080AC804
    .4byte gDataPtr_080AC7E8
    .4byte gDataPtr_080AC7DC
    .4byte gDataPtr_080AC7C0
    .4byte gDataPtr_080AC7B0
    .4byte gDataPtr_080AC7A8
    .4byte gDataPtr_080AC798
    .4byte gDataPtr_080AC78C
    .4byte gDataPtr_080AC77C
    .4byte gDataPtr_080AC768
    .4byte gDataPtr_080AC754
    .4byte gDataPtr_080AC734
    .4byte gDataPtr_080AC728
    .4byte gDataPtr_080AC714
    .4byte gDataPtr_080AC700
    .4byte gDataPtr_080AC6F0
    .4byte gDataPtr_080AC6E0
    .4byte gDataPtr_080AC6CC
    .4byte gDataPtr_080AC6BC
    .4byte gDataPtr_080AC6A4
    .4byte gDataPtr_080AC690
    .4byte gDataPtr_080AC680
    .4byte gDataPtr_080AC668
    .4byte gDataPtr_080AC64C
    .4byte gDataPtr_080AC630
    .4byte gDataPtr_080AC620
    .4byte gDataPtr_080AC608
    .4byte gDataPtr_080AC5F4
    .4byte gDataPtr_080AC5E0
    .4byte gDataPtr_080AC5CC
    .4byte gDataPtr_080AC5B8
    .4byte gDataPtr_080AC5A4
    .4byte gDataPtr_080AC594
    .4byte gDataPtr_080AC580
    .4byte gDataPtr_080AC56C
    .4byte gDataPtr_080AC54C
    .4byte gDataPtr_080AC540
    .4byte gDataPtr_080AC52C
    .4byte gDataPtr_080AC518
    .4byte gDataPtr_080AC50C
    .4byte gDataPtr_080AC4F8
    .4byte gDataPtr_080AC4E4
    .4byte gDataPtr_080AC4D8
    .4byte gDataPtr_080AC4C8
    .4byte gDataPtr_080AC4B8
    .4byte gDataPtr_080AC4AC
    .4byte gDataPtr_080AC4A4
    .4byte gDataPtr_080AC490
    .4byte gDataPtr_080AC484
    .4byte gDataPtr_080AC478
    .4byte gDataPtr_080AC464
    .4byte gDataPtr_080AC44C
    .4byte gDataPtr_080AC444
    .4byte gDataPtr_080AC438
    .4byte gDataPtr_080AC424
    .4byte gDataPtr_080AC414
    .4byte gDataPtr_080AC40C
    .4byte gDataPtr_080AC3E8
    .4byte gDataPtr_080AC3DC
    .4byte gDataPtr_080AC3C4
    .4byte gDataPtr_080AC3B4
    .4byte gDataPtr_080AC3A8
    .4byte gDataPtr_080AC394
    .4byte gDataPtr_080AC388
    .4byte gDataPtr_080AC370
    .4byte gDataPtr_080AC35C
    .4byte gDataPtr_080AC350
    .4byte gDataPtr_080AC340
    .4byte gDataPtr_080AC32C
    .4byte gDataPtr_080AC324
    .4byte gDataPtr_080AC310
    .4byte gDataPtr_080AC2FC
    .4byte gDataPtr_080AC2E8
    .4byte gDataPtr_080AC2D8
    .4byte gDataPtr_080AC2C8
    .4byte gDataPtr_080AC2A8
    .4byte gDataPtr_080AC2A0
    .4byte gDataPtr_080AC290
    .4byte gDataPtr_080AC278
    .4byte gDataPtr_080AC26C
    .4byte gDataPtr_080AC260
    .4byte gDataPtr_080AC248
    .4byte gDataPtr_080AC238
    .4byte gDataPtr_080AC224
    .4byte gDataPtr_080AC208
    .4byte gDataPtr_080AC1F0
    .4byte gDataPtr_080AC1DC
    .4byte gDataPtr_080AC1C8
    .4byte gDataPtr_080AC1BC
    .4byte gDataPtr_080AC1B0
    .4byte gDataPtr_080AC198
    .4byte gDataPtr_080AC184
    .4byte gDataPtr_080AC174
    .4byte gDataPtr_080AC160
    .4byte gDataPtr_080AC150
    .4byte gDataPtr_080AC140
    .4byte gDataPtr_080AC134
    .4byte gDataPtr_080AC128
    .4byte gDataPtr_080AC118
    .4byte gDataPtr_080AC108
    .4byte gDataPtr_080AC0FC
    .4byte gDataPtr_080AC0F0
    .4byte gDataPtr_080AC0D0
    .4byte gDataPtr_080AC0C4
    .4byte gDataPtr_080AC0BC
    .4byte gDataPtr_080AC0A8
    .4byte gDataPtr_080AC094
    .4byte gDataPtr_080AC08C
    .4byte gDataPtr_080AC070
    .4byte gDataPtr_080AC05C
    .4byte gDataPtr_080AC050
    .4byte gDataPtr_080AC03C
    .4byte gDataPtr_080AC034
    .4byte gDataPtr_080AC020
    .4byte gDataPtr_080AC014
    .4byte gDataPtr_080AC000
    .4byte gDataPtr_080ABFEC
    .4byte gDataPtr_080ABFE0
    .4byte gDataPtr_080ABFD8
    .4byte gDataPtr_080ABFC8
    .4byte gDataPtr_080ABFB4
    .4byte gDataPtr_080ABFA8
    .4byte gDataPtr_080ABF98
    .4byte gDataPtr_080ABF8C
    .4byte gDataPtr_080ABF78
    .4byte gDataPtr_080ABF64
    .4byte gDataPtr_080ABF58
    .4byte gDataPtr_080ABF48
    .4byte gDataPtr_080ABF3C
    .4byte gDataPtr_080ABF30
    .4byte gDataPtr_080ABF24
    .4byte gDataPtr_080ABF18
    .4byte gDataPtr_080ABF04
    .4byte gDataPtr_080ABEEC
    .4byte gDataPtr_080ABED8
    .4byte gDataPtr_080ABEC4
    .4byte gDataPtr_080ABEB8
    .4byte gDataPtr_080ABEA8
    .4byte gDataPtr_080ABE94
    .4byte gDataPtr_080ABE74
    .4byte gDataPtr_080ABE64
    .4byte gDataPtr_080ABE58
    .4byte gDataPtr_080ABE48
    .4byte gDataPtr_080ABE38
    .global gDataPtr_08DFD6D8
gDataPtr_08DFD6D8:
    .4byte gDataPtr_080ABE28
    .4byte gDataPtr_080ABE20
    .4byte gDataPtr_080ABE14
    .4byte gDataPtr_080ABE04
    .4byte gDataPtr_080ABDF4
    .4byte gDataPtr_080ABDE0
    .4byte gDataPtr_080ABDD4
    .4byte gDataPtr_080ABDC4
    .4byte gDataPtr_080ABDAC
    .4byte gDataPtr_080ABD9C
    .4byte gDataPtr_080ABD88
    .4byte gDataPtr_080ABD80
    .4byte gDataPtr_080ABD6C
    .4byte gDataPtr_080ABD54
    .4byte gDataPtr_080ABD3C
    .4byte gDataPtr_080ABD34
    .4byte gDataPtr_080ABD1C
    .4byte gDataPtr_080ABD10
    .4byte gDataPtr_080ABCF0
    .4byte gDataPtr_080ABCE0
    .4byte gDataPtr_080ABCC8
    .4byte gDataPtr_080ABCB4
    .4byte gDataPtr_080ABCA4
    .4byte gDataPtr_080ABC98
    .4byte gDataPtr_080ABC88
    .4byte gDataPtr_080ABC78
    .4byte gDataPtr_080ABC6C
    .4byte gDataPtr_080ABC64
    .4byte gDataPtr_080ABC4C
    .4byte gDataPtr_080ABC3C
    .4byte gDataPtr_080ABC24
    .4byte gDataPtr_080ABC14
    .4byte gDataPtr_080ABC08
    .4byte gDataPtr_080ABBF4
    .4byte gDataPtr_080ABBDC
    .4byte gDataPtr_080ABBD4
    .4byte gDataPtr_080ABBC0
    .4byte gDataPtr_080ABBB4
    .4byte gDataPtr_080ABB9C
    .4byte gDataPtr_080ABB94
    .4byte gDataPtr_080ABB80
    .4byte gDataPtr_080ABB6C
    .4byte gDataPtr_080ABB60
    .4byte gDataPtr_080ABB58
    .4byte gDataPtr_080ABB4C
    .4byte gDataPtr_080ABB40
    .4byte gDataPtr_080ABB34
    .4byte gDataPtr_080ABB28
    .4byte gDataPtr_080ABB1C
    .4byte gDataPtr_080ABB10
    .4byte gDataPtr_080ABB00
    .4byte gDataPtr_080ABAE4
    .4byte gDataPtr_080ABAD4
    .4byte gDataPtr_080ABAC8
    .4byte gDataPtr_080ABABC
    .4byte gDataPtr_080ABAA8
    .4byte gDataPtr_080ABA94
    .4byte gDataPtr_080ABA80
    .4byte gDataPtr_080ABA6C
    .4byte gDataPtr_080ABA54
    .4byte gDataPtr_080ABA40
    .4byte gDataPtr_080ABA2C
    .4byte gDataPtr_080ABA18
    .4byte gDataPtr_080ABA08
    .4byte gDataPtr_080AB9F4
    .4byte gDataPtr_080AB9E8
    .4byte gDataPtr_080AB9D8
    .4byte gDataPtr_080AB9C8
    .4byte gDataPtr_080AB9B8
    .4byte gDataPtr_080AB9A8
    .4byte gDataPtr_080AB99C
    .4byte gDataPtr_080AB990
    .4byte gDataPtr_080AB980
    .4byte gDataPtr_080AB970
    .4byte gDataPtr_080AB958
    .4byte gDataPtr_080AB944
    .4byte gDataPtr_080AB92C
    .4byte gDataPtr_080AB91C
    .4byte gDataPtr_080AB910
    .4byte gDataPtr_080AB8F0
    .4byte gDataPtr_080AB8E0
    .4byte gDataPtr_080AB8CC
    .4byte gDataPtr_080AB8C4
    .4byte gDataPtr_080AB8B4
    .4byte gDataPtr_080AB8A8
    .4byte gDataPtr_080AB890
    .4byte gDataPtr_080AB878
    .4byte gDataPtr_080AB860
    .4byte gDataPtr_080AB848
    .4byte gDataPtr_080AB83C
    .4byte gDataPtr_080AB824
    .4byte gDataPtr_080AB808
    .4byte gDataPtr_080AB7F8
    .4byte gDataPtr_080AB7E8
    .4byte gDataPtr_080AB7CC
    .4byte gDataPtr_080AB7BC
    .4byte gDataPtr_080AB7A8
    .4byte gDataPtr_080AB788
    .4byte gDataPtr_080AB768
    .4byte gDataPtr_080AB758
    .4byte gDataPtr_080AB74C
    .4byte gDataPtr_080AB734
    .4byte gDataPtr_080AB728
    .4byte gDataPtr_080AB710
    .4byte gDataPtr_080AB6F8
    .4byte gDataPtr_080AB6E0
    .4byte gDataPtr_080AB6C4
    .4byte gDataPtr_080AB6B4
    .4byte gDataPtr_080AB6A0
    .4byte gDataPtr_080AB690
    .4byte gDataPtr_080AB680
    .4byte gDataPtr_080AB670
    .4byte gDataPtr_080AB660
    .4byte gDataPtr_080AB64C
    .4byte gDataPtr_080AB640
    .4byte gDataPtr_080AB628
    .4byte gDataPtr_080AB608
    .4byte gDataPtr_080AB5F4
    .4byte gDataPtr_080AB5E0
    .4byte gDataPtr_080AB5D0
    .4byte gDataPtr_080AB5BC
    .4byte gDataPtr_080AB5A8
    .4byte gDataPtr_080AB594
    .4byte gDataPtr_080AB588
    .4byte gDataPtr_080AB570
    .4byte gDataPtr_080AB55C
    .4byte gDataPtr_080AB550
    .4byte gDataPtr_080AB540
    .4byte gDataPtr_080AB52C
    .4byte gDataPtr_080AB520
    .4byte gDataPtr_080AB504
    .4byte gDataPtr_080AB4EC
    .4byte gDataPtr_080AB4DC
    .4byte gDataPtr_080AB4C4
    .4byte gDataPtr_080AB4B0
    .4byte gDataPtr_080AB498
    .4byte gDataPtr_080AB488
    .4byte gDataPtr_080AB464
    .4byte gDataPtr_080AB458
    .4byte gDataPtr_080AB44C
    .4byte gDataPtr_080AB438
    .4byte gDataPtr_080AB410
    .4byte gDataPtr_080AB3FC
    .4byte gDataPtr_080AB3E4
    .4byte gDataPtr_080AB3D8
    .4byte gDataPtr_080AB3C8
    .4byte gDataPtr_080AB3A0
    .4byte gDataPtr_080AB37C
    .4byte gDataPtr_080AB35C
    .4byte gDataPtr_080AB348
    .4byte gDataPtr_080AB330
    .4byte gDataPtr_080AB314
    .4byte gDataPtr_080AB300
    .4byte gDataPtr_080AB2F4
    .4byte gDataPtr_080AB2E8
    .4byte gDataPtr_080AB2D8
    .4byte gDataPtr_080AB2CC
    .4byte gDataPtr_080AB2C4
    .4byte gDataPtr_080AB2BC
    .4byte gDataPtr_080AB2A4
    .4byte gDataPtr_080AB290
    .4byte gDataPtr_080AB288
    .4byte gDataPtr_080AB270
    .4byte gDataPtr_080AB25C
    .4byte gDataPtr_080AB250
    .4byte gDataPtr_080AB244
    .4byte gDataPtr_080AB22C
    .4byte gDataPtr_080AB204
    .4byte gDataPtr_080AB1E4
    .4byte gDataPtr_080AB1CC
    .4byte gDataPtr_080AB1C0
    .4byte gDataPtr_080AB1B0
    .4byte gDataPtr_080AB1A0
    .4byte gDataPtr_080AB18C
    .4byte gDataPtr_080AB174
    .4byte gDataPtr_080AB168
    .4byte gDataPtr_080AB14C
    .4byte gDataPtr_080AB138
    .4byte gDataPtr_080AB120
    .4byte gDataPtr_080AB110
    .4byte gDataPtr_080AB100
    .4byte gDataPtr_080AB0E4
    .4byte gDataPtr_080AB0D4
    .4byte gDataPtr_080AB0C8
    .4byte gDataPtr_080AB0B8
    .4byte gDataPtr_080AB0A4
    .4byte gDataPtr_080AB08C
    .4byte gDataPtr_080AB078
    .4byte gDataPtr_080AB068
    .4byte gDataPtr_080AB050
    .4byte gDataPtr_080AB03C
    .4byte gDataPtr_080AB030
    .4byte gDataPtr_080AB00C
    .4byte gDataPtr_080AB004
    .4byte gDataPtr_080AAFF4
    .4byte gDataPtr_080AAFE0
    .4byte gDataPtr_080AAFD4
    .4byte gDataPtr_080AAFC4
    .4byte gDataPtr_080AAFB8
    .4byte gDataPtr_080AAFAC
    .4byte gDataPtr_080AAFA0
    .4byte gDataPtr_080AAF94
    .4byte gDataPtr_080AAF7C
    .4byte gDataPtr_080AAF68
    .4byte gDataPtr_080AAF5C
    .4byte gDataPtr_080AAF48
    .4byte gDataPtr_080AAF30
    .4byte gDataPtr_080AAF18
    .4byte gDataPtr_080AAF04
    .4byte gDataPtr_080AAEF4
    .4byte gDataPtr_080AAEE8
    .4byte gDataPtr_080AAED4
    .4byte gDataPtr_080AAEBC
    .4byte gDataPtr_080AAEA8
    .4byte gDataPtr_080AAE8C
    .4byte gDataPtr_080AAE6C
    .4byte gDataPtr_080AAE58
    .4byte gDataPtr_080AAE48
    .4byte gDataPtr_080AAE34
    .4byte gDataPtr_080AAE28
    .4byte gDataPtr_080AAE18
    .4byte gDataPtr_080AAE08
    .4byte gDataPtr_080AADE4
    .4byte gDataPtr_080AADCC
    .4byte gDataPtr_080AADB0
    .4byte gDataPtr_080AADA4
    .4byte gDataPtr_080AAD90
    .4byte gDataPtr_080AAD7C
    .4byte gDataPtr_080AAD5C
    .4byte gDataPtr_080AAD44
    .4byte gDataPtr_080AAD30
    .4byte gDataPtr_080AAD0C
    .4byte gDataPtr_080AACFC
    .4byte gDataPtr_080AACEC
    .4byte gDataPtr_080AACDC
    .4byte gDataPtr_080AACB8
    .4byte gDataPtr_080AACA8
    .4byte gDataPtr_080AAC88
    .4byte gDataPtr_080AAC70
    .4byte gDataPtr_080AAC60
    .4byte gDataPtr_080AAC50
    .4byte gDataPtr_080AAC34
    .4byte gDataPtr_080AAC08
    .4byte gDataPtr_080AABE0
    .4byte gDataPtr_080AABC8
    .4byte gDataPtr_080AABAC
    .4byte gDataPtr_080AAB8C
    .4byte gDataPtr_080AAB7C
    .4byte gDataPtr_080AAB6C
    .4byte gDataPtr_080AAB5C
    .4byte gDataPtr_080AAB4C
    .4byte gDataPtr_080AAB38
    .4byte gDataPtr_080AAB20
    .4byte gDataPtr_080AAB00
    .4byte gDataPtr_080AAAEC
    .4byte gDataPtr_080AAAD8
    .4byte gDataPtr_080AAAC4
    .4byte gDataPtr_080AAAA4
    .4byte gDataPtr_080AAA94
    .4byte gDataPtr_080AAA74
    .4byte gDataPtr_080AAA64
    .4byte gDataPtr_080AAA44
    .4byte gDataPtr_080AAA30
    .4byte gDataPtr_080AAA20
    .4byte gDataPtr_080AAA0C
    .4byte gDataPtr_080AA9FC
    .4byte gDataPtr_080AA9E4
    .4byte gDataPtr_080AA9D4
    .4byte gDataPtr_080AA9B0
    .4byte gDataPtr_080AA9A0
    .4byte gDataPtr_080AA994
    .4byte gDataPtr_080AA984
    .4byte gDataPtr_080AA974
    .4byte gDataPtr_080AA964
    .4byte gDataPtr_080AA954
    .4byte gDataPtr_080AA94C
    .4byte gDataPtr_080AA940
    .4byte gDataPtr_080AA938
    .4byte gDataPtr_080AA924
    .4byte gDataPtr_080AA904
    .4byte gDataPtr_080AA8F4
    .4byte gDataPtr_080AA8E8
    .4byte gDataPtr_080AA8C8
    .4byte gDataPtr_080AA8C0
    .4byte gDataPtr_080AA8A8
    .4byte gDataPtr_080AA89C
    .4byte gDataPtr_080AA894
    .4byte gDataPtr_080AA888
    .4byte gDataPtr_080AA87C
    .4byte gDataPtr_080AA874
    .4byte gDataPtr_080AA868
    .4byte gDataPtr_080AA85C
    .4byte gDataPtr_080AA848
    .4byte gDataPtr_080AA838
    .4byte gDataPtr_080AA828
    .4byte gDataPtr_080AA818
    .4byte gDataPtr_080AA7FC
    .4byte gDataPtr_080AA7DC
    .4byte gDataPtr_080AA7CC
    .4byte gDataPtr_080AA7B4
    .4byte gDataPtr_080AA798
    .4byte gDataPtr_080AA778
    .global gCardBasePrices
gCardBasePrices:
    .incbin "baserom.gba", 0xDFDB90, 0x1908
.ifdef MODS
    .4byte 6000
    .4byte 0
    .endif
//end of card.c?



.section .mon_attack_screen

    .global gDataPtr_08E005F4
gDataPtr_08E005F4:
    .incbin "baserom.gba", 0xE005F4, 0x8
    .global gDataPtr_08E005FC
gDataPtr_08E005FC:
    .incbin "baserom.gba", 0xE005FC, 0x8
    .global gDataPtr_08E00604
gDataPtr_08E00604:
    .incbin "baserom.gba", 0xE00604, 0x8
    .global gDataPtr_08E0060C
gDataPtr_08E0060C:
    .incbin "baserom.gba", 0xE0060C, 0x8
     .4byte gFlameAnimFrames
     .incbin "baserom.gba", 0xE00618, 0x4
     .global gFlameParticles
gFlameParticles:
     .incbin "baserom.gba", 0xE0061C, 0x4
     .global gFlameLfsrSeeds
gFlameLfsrSeeds:
     .incbin "baserom.gba", 0xE00620, 0x1F0
     .4byte gDirectSlashFramesB
     .incbin "baserom.gba", 0xE00814, 0x4
     .4byte gDataPtr_080A0804
     .global gTargetedSlashState
gTargetedSlashState:
     .incbin "baserom.gba", 0xE0081C, 0x64
     .global gOamTemplatePtrTable
gOamTemplatePtrTable:
     .4byte gDirectSlashFramesB+0x30
     .4byte gDirectSlashFramesB+0x40
     .4byte gDirectSlashFramesB+0x50
     .4byte gDirectSlashFramesB+0x60
     .4byte gDirectSlashFramesB+0x70
     .4byte gDirectSlashFramesB+0x80
     .4byte gDirectSlashFramesB+0x90
     .4byte gDirectSlashFramesB+0xA0
     .4byte gDirectSlashFramesB+0xB0
     .4byte gDataPtr_080B0E12+0x2
     .4byte gDataPtr_080B0E1A+0xA
     .4byte gDataPtr_080B0E1A+0x1A
     .incbin "baserom.gba", 0xE008B0, 0x4
     .global gLifePointCounter
gLifePointCounter:
     .incbin "baserom.gba", 0xE008B4, 0x62
     .global gDataPtr_08E00916
gDataPtr_08E00916:
     .incbin "baserom.gba", 0xE00916, 0x182
     .4byte gDirectSlashFramesA
     .incbin "baserom.gba", 0xE00A9C, 0x4
     .global gDirectSlashState
gDirectSlashState:
     .incbin "baserom.gba", 0xE00AA0, 0x4

.section .deck_menu
     .incbin "baserom.gba", 0xE00B2E, 0x2
     .global gDuelistTable
gDuelistTable:
     .4byte gDataBlock_0143
     .4byte gDataPtr_080BCA2C
     .4byte gDataPtr_080BCA58
     .4byte gDataPtr_080BCA84
     .4byte gDataPtr_080BCAB0
     .4byte gDataPtr_080BCADC
     .4byte gDataPtr_080BCB08
     .4byte gDataPtr_080BCB34
     .4byte gDataPtr_080BCB60
     .4byte gDataPtr_080BCB8C
     .4byte gDataPtr_080BCBB8
     .4byte gDataPtr_080BCBE4
     .4byte gDataPtr_080BCC10
     .4byte gDataPtr_080BCC3C
     .4byte gDataPtr_080BCC68
     .4byte gDataPtr_080BCC94
     .4byte gDataPtr_080BCCC0
     .4byte gDataPtr_080BCCEC
     .4byte gDataPtr_080BCD18
     .4byte gDataPtr_080BCD44
     .4byte gDataPtr_080BCD70
     .4byte gDataPtr_080BCD9C
     .4byte gDataPtr_080BCDC8
     .4byte gDataPtr_080BCDF4
     .4byte gDataPtr_080BCE20
     .4byte gDataPtr_080BCE4C
     .4byte gDataPtr_080BCE78
     .4byte gDataPtr_080BCEA4
     .4byte gDataPtr_080BCED0
     .4byte gDataPtr_080BCEFC
     .4byte gDataPtr_080BCF28
     .4byte gDataPtr_080BCF54
     .4byte gDataPtr_080BCF80
     .4byte gDataPtr_080BCFAC
     .4byte gDataPtr_080BCFD8
     .4byte gDataPtr_080BD004
     .4byte gDataPtr_080BD030
     .4byte gDataPtr_080BD05C
     .4byte gDataPtr_080BD088
     .4byte gDataPtr_080BD0B4
     .4byte gDataPtr_080BD0E0
     .4byte gDataPtr_080BD10C
     .4byte gDataPtr_080BD138
     .4byte gDataPtr_080BD164
     .4byte gDataPtr_080BD190
     .4byte gDataPtr_080BD1BC
     .4byte gDataPtr_080BD1E8
     .4byte gDataPtr_080BD214
     .4byte gDataPtr_080BD240
     .4byte gDataPtr_080BD26C
     .4byte gDataPtr_080BD298
     .4byte gDataPtr_080BD2C4
     .4byte gDataPtr_080BD2F0
     .4byte gDataPtr_080BD31C
     .4byte gDataPtr_080BD348
     .4byte gDataPtr_080BD374
     .4byte gDataPtr_080BD3A0
     .4byte gDataPtr_080BD3CC
     .4byte gDataPtr_080BD3F8
     .4byte gDataPtr_080BD424
     .4byte gDataPtr_080BD450
     .4byte gDataPtr_080BD47C
     .4byte gDataPtr_080BD4A8
     .4byte gDataPtr_080BD4D4
     .4byte gDataPtr_080BD500
     .4byte gDataPtr_080BD52C
     .4byte gDataPtr_080BD558
     .4byte gDataPtr_080BD584
     .4byte gDataPtr_080BD5B0
     .4byte gDataPtr_080BD5DC
     .4byte gDataPtr_080BD608
     .4byte gDataPtr_080BD634
     .4byte gDataPtr_080BD660
     .4byte gDataPtr_080BD68C
     .4byte gDataPtr_080BD6B8
     .4byte gDataPtr_080BD6E4
     .4byte gDataPtr_080BD710
     .4byte gDataPtr_080BD73C
     .4byte gDataPtr_080BD768
     .4byte gDataPtr_080BD794
     .4byte gDataPtr_080BD7C0
     .4byte gDataPtr_080BD7EC
     .4byte gDataPtr_080BD818
     .4byte gDataPtr_080BD844
     .4byte gDataPtr_080BD870
     .4byte gDataPtr_080BD89C
     .4byte gDataPtr_080BD8C8
     .4byte gDataPtr_080BD8F4
     .4byte gDataPtr_080BD920
     .4byte gDataPtr_080BD94C
     .4byte gDataPtr_080BD978
     .4byte gDataPtr_080BD9A4
     .4byte gDataPtr_080BD9D0
     .4byte gDataPtr_080BD9FC
     .4byte gDataPtr_080BDA28
     .4byte gDataPtr_080BDA54
     .4byte gDataPtr_080BDA80
     .4byte gDataPtr_080BDAAC
     .4byte gDataPtr_080BDAD8
     .4byte gDataPtr_080BDB04
     .4byte gDataPtr_080BDB30
     .4byte gDataPtr_080BDB5C
     .4byte gDataPtr_080BDB88
     .4byte gDataPtr_080BDBB4
     .4byte gDataPtr_080BDBE0
     .4byte gDataPtr_080BDC0C
     .4byte gDataPtr_080BDC38
     .4byte gDataPtr_080BDC64
     .4byte gDataPtr_080BDC90
     .4byte gDataPtr_080BDCBC
     .4byte gDataPtr_080BDCE8
     .4byte gDataPtr_080BDD14
     .4byte gDataPtr_080BDD40
     .4byte gDataPtr_080BDD6C
     .4byte gDataPtr_080BDD98
     .4byte gDataPtr_080BDDC4
     .4byte gDataPtr_080BDDF0
     .4byte gDataPtr_080BDE1C
     .4byte gDataPtr_080BDE48
     .4byte gDataPtr_080BDE74
     .4byte gDataPtr_080BDEA0
     .4byte gDataPtr_080BDECC
     .4byte gDataPtr_080BDEF8
     .4byte gDataPtr_080BDF24
     .4byte gDataPtr_080BDF50
     .4byte gDataPtr_080BDF7C
     .4byte gDataPtr_080BDFA8
     .4byte gDataPtr_080BDFD4
     .4byte gDataPtr_080BE000
     .4byte gDataPtr_080BE02C
     .4byte gDataPtr_080BE058
     .4byte gDataPtr_080BE084
     .4byte gDataPtr_080BE0B0
     .4byte gDataPtr_080BE0DC
     .4byte gDataPtr_080BE108
     .4byte gDataPtr_080BE134
     .4byte gDataPtr_080BE160
     .4byte gDataPtr_080BE18C
     .4byte gDataPtr_080BE1B8
     .4byte gDataPtr_080BE1E4
     .4byte gDataPtr_080BE210
     .4byte gDataPtr_080BE23C
     .4byte gDataPtr_080BE268
     .4byte gDataPtr_080BE294
     .4byte gDataPtr_080BE2C0
     .4byte gDataPtr_080BE2EC
     .4byte gDataPtr_080BE318
     .4byte gDataPtr_080BE344
     .4byte gDataPtr_080BE370
     .4byte gDataPtr_080BE39C
     .4byte gDataPtr_080BE3C8
     .4byte gDataPtr_080BE3F4
     .4byte gDataPtr_080BE420
     .4byte gDataPtr_080BE44C
     .4byte gDataPtr_080BE478
     .4byte gDataPtr_080BE4A4
     .4byte gDataPtr_080BE4D0
     .4byte gDataPtr_080BE4FC
     .4byte gDataPtr_080BE528
     .4byte gDataPtr_080BE554
     .4byte gDataPtr_080BE580
     .4byte gDataPtr_080BE5AC
     .4byte gDataPtr_080BE5D8
     .4byte gDataPtr_080BE604
     .incbin "baserom.gba", 0xE00DC0, 0x1A
     .global gOamTileTable
gOamTileTable:
     .incbin "baserom.gba", 0xE00DDA, 0x1A
     .global gVramStringPtrA
gVramStringPtrA:
     .4byte gDataPtr_080BEAE4
     .global gVramStringPtrB
gVramStringPtrB:
     .4byte gDataPtr_080BEAEC
     .global gVramStringPtrC
gVramStringPtrC:
     .4byte gDataPtr_080BEAF8
     .global gVramStringPtrD
gVramStringPtrD:
     .4byte gDataPtr_080BEB00
     .global gVramStringPtrE
gVramStringPtrE:
     .4byte gDataPtr_080BEB08
     .global gVramStringPtrF
gVramStringPtrF:
     .4byte gDataPtr_080BEB18
     .global gVramStringPtrG
gVramStringPtrG:
     .4byte gDataPtr_080BEB24
     .global gVramStringPtrH
gVramStringPtrH:
     .4byte gDataPtr_080BEB38
     .global gVramStringPtrI
gVramStringPtrI:
     .4byte gDataPtr_080BEB50
     .global gVramStringPtrJ
gVramStringPtrJ:
     .4byte gDataPtr_080BEB60
     .global gVramStringPtrK
gVramStringPtrK:
     .4byte gDataPtr_080BEB70
     .global gVramStringPtrL
gVramStringPtrL:
     .4byte gDataPtr_080BEB7C
     .global gVramStringPtrM
gVramStringPtrM:
     .4byte gDataPtr_080BEB88
     .global gVramStringPtrN
gVramStringPtrN:
     .4byte gDataPtr_080BEB94
     .global gVramStringPtrO
gVramStringPtrO:
     .4byte gDataPtr_080BEBAC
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
    .global gDataPtr_08E010FC
gDataPtr_08E010FC:
    .incbin "baserom.gba", 0xE010FC, 0x8
    .global gDataPtr_08E01104
gDataPtr_08E01104:
    .incbin "baserom.gba", 0xE01104, 0x8
    .global gDataPtr_08E0110C
gDataPtr_08E0110C:
    .incbin "baserom.gba", 0xE0110C, 0x8
    .global gDataPtr_08E01114
gDataPtr_08E01114:
    .incbin "baserom.gba", 0xE01114, 0x8
    .global gDataPtr_08E0111C
gDataPtr_08E0111C:
    .incbin "baserom.gba", 0xE0111C, 0x8
    .global gDataPtr_08E01124
gDataPtr_08E01124:
    .incbin "baserom.gba", 0xE01124, 0x8
    .global gDataPtr_08E0112C
gDataPtr_08E0112C:
    .incbin "baserom.gba", 0xE0112C, 0x8
    .global gDataPtr_08E01134
gDataPtr_08E01134:
    .incbin "baserom.gba", 0xE01134, 0x8
    .global gDataPtr_08E0113C
gDataPtr_08E0113C:
    .incbin "baserom.gba", 0xE0113C, 0x8
    .global gDataPtr_08E01144
gDataPtr_08E01144:
    .incbin "baserom.gba", 0xE01144, 0x8
    .global gDataPtr_08E0114C
gDataPtr_08E0114C:
    .incbin "baserom.gba", 0xE0114C, 0x8
    .global gDataPtr_08E01154
gDataPtr_08E01154:
    .incbin "baserom.gba", 0xE01154, 0x8
    .global gDataPtr_08E0115C
gDataPtr_08E0115C:
    .incbin "baserom.gba", 0xE0115C, 0x8
    .global gDataPtr_08E01164
gDataPtr_08E01164:
    .incbin "baserom.gba", 0xE01164, 0x8
    .global gDataPtr_08E0116C
gDataPtr_08E0116C:
    .incbin "baserom.gba", 0xE0116C, 0x8
    .global gDataPtr_08E01174
gDataPtr_08E01174:
    .incbin "baserom.gba", 0xE01174, 0x8
    .global gDataPtr_08E0117C
gDataPtr_08E0117C:
    .incbin "baserom.gba", 0xE0117C, 0x8
    .global gDataPtr_08E01184
gDataPtr_08E01184:
    .incbin "baserom.gba", 0xE01184, 0x8
    .global gDataPtr_08E0118C
gDataPtr_08E0118C:
    .incbin "baserom.gba", 0xE0118C, 0x8
    .global gDataPtr_08E01194
gDataPtr_08E01194:
    .incbin "baserom.gba", 0xE01194, 0x8
    .global gCardPasswordDigitSprites
gCardPasswordDigitSprites:
    .4byte gDataPtr_080C5DB0
    .4byte gDataPtr_080C5DC0
    .4byte gDataPtr_080C5DD0
    .4byte gDataPtr_080C5DE0
    .4byte gDataPtr_080C5DF0
    .4byte gDataPtr_080C5E00
    .4byte gDataPtr_080C5E10
    .4byte gDataPtr_080C5E20
    .4byte gDataPtr_080C5E30
    .4byte gDataPtr_080C5E40
    .4byte gDataPtr_080C5E50
    .4byte gDataPtr_080C5E60
    .4byte gDataPtr_080C5E70
    .4byte gDataPtr_080C5E80
    .4byte gDataPtr_080C5E90
    .4byte gDataPtr_080C5EA0
    .4byte gDataPtr_080C5EB0
    .4byte gDataPtr_080C5EC0
    .4byte gDataPtr_080C5ED0
    .4byte gDataPtr_080C5EE0
    .incbin "baserom.gba", 0xE011EC, 0x4
    .global gDataPtr_08E011F0
gDataPtr_08E011F0:
    .incbin "baserom.gba", 0xE011F0, 0x8
    .global gDataPtr_08E011F8
gDataPtr_08E011F8:
    .incbin "baserom.gba", 0xE011F8, 0x8
    .global gDataPtr_08E01200
gDataPtr_08E01200:
    .incbin "baserom.gba", 0xE01200, 0x8
    .global gDataPtr_08E01208
gDataPtr_08E01208:
    .incbin "baserom.gba", 0xE01208, 0x8
    .global gDataPtr_08E01210
gDataPtr_08E01210:
    .incbin "baserom.gba", 0xE01210, 0x8
    .global gDataPtr_08E01218
gDataPtr_08E01218:
    .incbin "baserom.gba", 0xE01218, 0x8
    .global gDataPtr_08E01220
gDataPtr_08E01220:
    .incbin "baserom.gba", 0xE01220, 0x8
    .global gDataPtr_08E01228
gDataPtr_08E01228:
    .incbin "baserom.gba", 0xE01228, 0x8
    .global gDataPtr_08E01230
gDataPtr_08E01230:
    .incbin "baserom.gba", 0xE01230, 0x8
    .global gDataPtr_08E01238
gDataPtr_08E01238:
    .incbin "baserom.gba", 0xE01238, 0x8
    .global gDataPtr_08E01240
gDataPtr_08E01240:
    .incbin "baserom.gba", 0xE01240, 0x8
    .global gCursorSpritesStaticFrames
gCursorSpritesStaticFrames:
    .4byte gDataPtr_080C5F50
    .4byte gDataPtr_080C5F60
    .4byte gDataPtr_080C5F70
    .4byte gDataPtr_080C5F80
    .4byte gDataPtr_080C5F90
    .4byte gDataPtr_080C5FA0
    .4byte gDataPtr_080C5FB0
    .4byte gDataPtr_080C5FC0
    .4byte gDataPtr_080C5FD0
    .4byte gDataPtr_080C5FE0
    .4byte gDataPtr_080C5FF0
    .incbin "baserom.gba", 0xE01274, 0x4
    .global gDataPtr_08E01278
gDataPtr_08E01278:
    .incbin "baserom.gba", 0xE01278, 0x8
    .global gDataPtr_08E01280
gDataPtr_08E01280:
    .incbin "baserom.gba", 0xE01280, 0x8
    .global gDataPtr_08E01288
gDataPtr_08E01288:
    .incbin "baserom.gba", 0xE01288, 0x8
    .global gDataPtr_08E01290
gDataPtr_08E01290:
    .incbin "baserom.gba", 0xE01290, 0x8
    .global gDataPtr_08E01298
gDataPtr_08E01298:
    .incbin "baserom.gba", 0xE01298, 0x8
    .global gDataPtr_08E012A0
gDataPtr_08E012A0:
    .incbin "baserom.gba", 0xE012A0, 0x8
    .global gDataPtr_08E012A8
gDataPtr_08E012A8:
    .incbin "baserom.gba", 0xE012A8, 0x8
    .global gDataPtr_08E012B0
gDataPtr_08E012B0:
    .incbin "baserom.gba", 0xE012B0, 0x8
    .global gDataPtr_08E012B8
gDataPtr_08E012B8:
    .incbin "baserom.gba", 0xE012B8, 0x8
    .global gDataPtr_08E012C0
gDataPtr_08E012C0:
    .incbin "baserom.gba", 0xE012C0, 0x8
    .global gDataPtr_08E012C8
gDataPtr_08E012C8:
    .incbin "baserom.gba", 0xE012C8, 0x8
    .global gDataPtr_08E012D0
gDataPtr_08E012D0:
    .incbin "baserom.gba", 0xE012D0, 0x8
    .global gDataPtr_08E012D8
gDataPtr_08E012D8:
    .incbin "baserom.gba", 0xE012D8, 0x8
    .global gDataPtr_08E012E0
gDataPtr_08E012E0:
    .incbin "baserom.gba", 0xE012E0, 0x8
    .global gDataPtr_08E012E8
gDataPtr_08E012E8:
    .incbin "baserom.gba", 0xE012E8, 0x8
    .global gDataPtr_08E012F0
gDataPtr_08E012F0:
    .incbin "baserom.gba", 0xE012F0, 0x8
    .global gDataPtr_08E012F8
gDataPtr_08E012F8:
    .incbin "baserom.gba", 0xE012F8, 0x8
    .global gDataPtr_08E01300
gDataPtr_08E01300:
    .incbin "baserom.gba", 0xE01300, 0x8
    .global gDataPtr_08E01308
gDataPtr_08E01308:
    .incbin "baserom.gba", 0xE01308, 0x8
    .global gDataPtr_08E01310
gDataPtr_08E01310:
    .incbin "baserom.gba", 0xE01310, 0x8
    .global gDataPtr_08E01318
gDataPtr_08E01318:
    .incbin "baserom.gba", 0xE01318, 0x8
    .global gDataPtr_08E01320
gDataPtr_08E01320:
    .incbin "baserom.gba", 0xE01320, 0x8
    .global gCursorSpritesAnimatedFrames
gCursorSpritesAnimatedFrames:
    .4byte gDataPtr_080C6000
    .4byte gDataPtr_080C6028
    .4byte gDataPtr_080C6050
    .4byte gDataPtr_080C6078
    .4byte gDataPtr_080C60A0
    .4byte gDataPtr_080C60C8
    .4byte gDataPtr_080C60F0
    .4byte gDataPtr_080C6118
    .4byte gDataPtr_080C6140
    .4byte gDataPtr_080C6168
    .4byte gDataPtr_080C6190
    .incbin "baserom.gba", 0xE01354, 0x4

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
    .global gLicensedLogoPalette
gLicensedLogoPalette:
    .incbin "baserom.gba", 0xE01370, 0x20

    .global gLicensedLogoTiles
gLicensedLogoTiles:
    .incbin "baserom.gba", 0xE01390, 0x3C0

    .global gLicensedLogoRows
gLicensedLogoRows:
    .incbin "baserom.gba", 0xE01750, 0x1AC
    .global gDataPtr_08E018FC
gDataPtr_08E018FC:
    .incbin "baserom.gba", 0xE018FC, 0x354
    .global gPaletteBlockC
gPaletteBlockC:
    .incbin "baserom.gba", 0xE01C50, 0x200

    .global gKonamiLogoBlockA
gKonamiLogoBlockA:
    .incbin "baserom.gba", 0xE01E50, 0x7C0

    .global gSbb1FRowsF
gSbb1FRowsF:
    .incbin "baserom.gba", 0xE02610, 0x4FE
    .global gDataPtr_08E02B0E
gDataPtr_08E02B0E:
    .incbin "baserom.gba", 0xE02B0E, 0x302
    .global gPaletteBlockB
gPaletteBlockB:
    .incbin "baserom.gba", 0xE02E10, 0x40

    .global gKonamiLogoBlockB
gKonamiLogoBlockB:
    .incbin "baserom.gba", 0xE02E50, 0xFC0

    .global gSbb1ERowsB
gSbb1ERowsB:
    .incbin "baserom.gba", 0xE03E10, 0x800
    .global gPaletteBlockA
gPaletteBlockA:
    .incbin "baserom.gba", 0xE04610, 0x200
    .global gBgTilesLargeA
gBgTilesLargeA:
    .incbin "baserom.gba", 0xE04810, 0x2000
    .global gBgTilesLargeB
gBgTilesLargeB:
    .incbin "baserom.gba", 0xE06810, 0x2000
    .global gCbb1BlockB
gCbb1BlockB:
    .incbin "baserom.gba", 0xE08810, 0x1320
    .global gDataPtr_08E09B30
gDataPtr_08E09B30:
    .incbin "baserom.gba", 0xE09B30, 0x10
    .global gDataPtr_08E09B40
gDataPtr_08E09B40:
    .incbin "baserom.gba", 0xE09B40, 0x10
    .global gDataPtr_08E09B50
gDataPtr_08E09B50:
    .incbin "baserom.gba", 0xE09B50, 0x10
    .global gDataPtr_08E09B60
gDataPtr_08E09B60:
    .incbin "baserom.gba", 0xE09B60, 0x10
    .global gDataPtr_08E09B70
gDataPtr_08E09B70:
    .incbin "baserom.gba", 0xE09B70, 0x10
    .global gDataPtr_08E09B80
gDataPtr_08E09B80:
    .incbin "baserom.gba", 0xE09B80, 0x10
    .global gDataPtr_08E09B90
gDataPtr_08E09B90:
    .incbin "baserom.gba", 0xE09B90, 0x10
    .global gDataPtr_08E09BA0
gDataPtr_08E09BA0:
    .incbin "baserom.gba", 0xE09BA0, 0x10
    .global gDataPtr_08E09BB0
gDataPtr_08E09BB0:
    .incbin "baserom.gba", 0xE09BB0, 0x10
    .global gDataPtr_08E09BC0
gDataPtr_08E09BC0:
    .incbin "baserom.gba", 0xE09BC0, 0x10
    .global gDataPtr_08E09BD0
gDataPtr_08E09BD0:
    .incbin "baserom.gba", 0xE09BD0, 0x10
    .global gDataPtr_08E09BE0
gDataPtr_08E09BE0:
    .incbin "baserom.gba", 0xE09BE0, 0x28
    .global gDataPtr_08E09C08
gDataPtr_08E09C08:
    .incbin "baserom.gba", 0xE09C08, 0x28
    .global gDataPtr_08E09C30
gDataPtr_08E09C30:
    .incbin "baserom.gba", 0xE09C30, 0x28
    .global gDataPtr_08E09C58
gDataPtr_08E09C58:
    .incbin "baserom.gba", 0xE09C58, 0x28
    .global gDataPtr_08E09C80
gDataPtr_08E09C80:
    .incbin "baserom.gba", 0xE09C80, 0x28
    .global gDataPtr_08E09CA8
gDataPtr_08E09CA8:
    .incbin "baserom.gba", 0xE09CA8, 0x10
    .global gDataPtr_08E09CB8
gDataPtr_08E09CB8:
    .incbin "baserom.gba", 0xE09CB8, 0x10
    .global gDataPtr_08E09CC8
gDataPtr_08E09CC8:
    .incbin "baserom.gba", 0xE09CC8, 0x10
    .global gDataPtr_08E09CD8
gDataPtr_08E09CD8:
    .incbin "baserom.gba", 0xE09CD8, 0x10
    .global gDataPtr_08E09CE8
gDataPtr_08E09CE8:
    .incbin "baserom.gba", 0xE09CE8, 0x10
    .global gDataPtr_08E09CF8
gDataPtr_08E09CF8:
    .incbin "baserom.gba", 0xE09CF8, 0x10
    .global gDataPtr_08E09D08
gDataPtr_08E09D08:
    .incbin "baserom.gba", 0xE09D08, 0x10
    .global gDataPtr_08E09D18
gDataPtr_08E09D18:
    .incbin "baserom.gba", 0xE09D18, 0xAF8
    .global gCbb1BlockA
gCbb1BlockA:
    .incbin "baserom.gba", 0xE0A810, 0xA0
    .global gSbb1ERowsA
gSbb1ERowsA:
    .incbin "baserom.gba", 0xE0A8B0, 0x500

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
    .incbin "baserom.gba", 0xE0C1B0, 0x500
    .global sMothsAbleToEvolve
sMothsAbleToEvolve:
    .incbin "baserom.gba", 0xE0C6B0, 0x8
    .global sNextMothEvolution
sNextMothEvolution:
    .incbin "baserom.gba", 0xE0C6B8, 0x8
    .global sPermanentEffects
sPermanentEffects:
    .4byte ActivateNoPermanentEffect+1
    .4byte Jinzo+1
    .4byte SliferTheSkyDragon+1
    .4byte DragonCaptureJar+1
    .4byte ActivateCastleOfDarkIllusions+1
    .4byte PumpkingTheKingOfGhosts+1
    .4byte ActivateHarpieLady+1
    .4byte HarpieLadySisters+1
    .4byte ActivateCyberHarpie+1
    .4byte MysticalElf+1
    .4byte DungeonTamer+1
    .4byte MammothGraveyard+1
    .4byte ActivateDarkMagicianGirl+1
    .4byte ActivateToonDarkMagicianGirl+1
    .4byte WodanTheResidentOfTheForest+1
    .4byte SwampBattleguard+1
    .4byte LavaBattleguard+1
    .4byte MWarrior1+1
    .4byte MWarrior2+1
    .4byte LabyrinthTank+1
    .4byte Hoshiningen+1
    .4byte WitchsApprentice+1
    .4byte InsectQueen+1
    .4byte BusterBlader+1
    .4byte MasterOfDragonSoldier+1
    .4byte ActivateThunderNyanNyanDestroySelf+1
    .4byte MessengerOfPeace_LockMonsters+1
    .4byte ActivateDestinyBoard+1
    .4byte ActivateHelpoemer+1
    .4byte LavaGolem_Summon+1
    .4byte DarkJeroid+1
    .4byte BladeKnight+1
    .4byte DarkPaladin+1
    .4byte JamBreedingMachine_BlockSummoning+1
    .4byte ActivateViserDes+1
    .4byte TheWingedDragonOfRaPhoenixMode_Resurrect+1
    .4byte ActivateNewdoria+1
    .4byte MachineKing+1
    .4byte PerfectMachineKing+1
    .4byte CommandAngel+1
    .4byte NightmarePenguin+1
    .4byte ActivateBerserkDragon+1
    .4byte ActivateMirageKnight+1
    .4byte DarkFlareKnight+1
    .4byte ActivateVampireLord+1
    .4byte ActivateDifferentDimensionDragon+1
    .4byte ExodiaNecross_DestroySelf+1
    .4byte EffectSpiritMessage_DestroySelf+1
    .4byte ActivateSpiritMessageNDestroySelf+1
    .4byte ActivateSpiritMessageADestroySelf+1
    .4byte ActivateSpiritMessageLDestroySelf+1
    .4byte ActivateSatelliteCannon+1
    .4byte EmptyFunc_8029968+1
    .4byte EmptyFunc_802996C+1
    .4byte EmptyFunc_8029970+1
    .4byte EmptyFunc_8029974+1
    .4byte EmptyFunc_8029978+1
    .4byte EmptyFunc_802997C+1
    .4byte EmptyFunc_8029980+1
    .4byte EmptyFunc_8029984+1
    .4byte EmptyFunc_8029988+1
    .4byte EmptyFunc_802998C+1
    .4byte EmptyFunc_8029990+1
    .4byte EmptyFunc_8029994+1
    .4byte EmptyFunc_8029998+1
    .4byte EmptyFunc_802999C+1
    .4byte EmptyFunc_80299A0+1
    .4byte EmptyFunc_80299A4+1
    .4byte EmptyFunc_80299A8+1
    .4byte EmptyFunc_80299AC+1
    .4byte EmptyFunc_80299B0+1
    .4byte EmptyFunc_80299B4+1
    .4byte EmptyFunc_80299B8+1
    .4byte EmptyFunc_80299BC+1
    .4byte EmptyFunc_80299C0+1
    .4byte EmptyFunc_80299C4+1
    .4byte EmptyFunc_80299C8+1
    .4byte EmptyFunc_80299CC+1
    .4byte EmptyFunc_80299D0+1
    .4byte EmptyFunc_80299D4+1
    .global gPermanentEffectRetHandlersB
gPermanentEffectRetHandlersB:
    .4byte CheckNoPermanentEffect+1
    .4byte ConditionJinzo+1
    .4byte ConditionSliferTheSkyDragon+1
    .4byte ConditionDragonCaptureJar+1
    .4byte CheckCastleOfDarkIllusions+1
    .4byte ConditionPumpkingTheKingOfGhosts+1
    .4byte CheckHarpieLadyHarpyPetDragonPresent+1
    .4byte CheckHarpieLadySistersHarpyPetDragonPresent+1
    .4byte CheckCyberHarpieHarpyPetDragonPresent+1
    .4byte ConditionMysticalElf+1
    .4byte ConditionMonsterTamer+1
    .4byte CheckMammothGraveyardOpponentMonsterPresent+1
    .4byte CheckDarkMagicianGirlGraveyardMagicianPresent+1
    .4byte CheckToonDarkMagicianGirlGraveyardMagicianPresent+1
    .4byte ConditionWodanTheResidentOfTheForest+1
    .4byte ConditionSwampBattleguard+1
    .4byte ConditionLavaBattleguard+1
    .4byte ConditionMWarrior1+1
    .4byte ConditionMWarrior2+1
    .4byte ConditionLabyrinthTank+1
    .4byte CheckHoshiningenLightOrShadowMonsterPresent+1
    .4byte CheckWitchsApprenticeLightOrShadowMonsterPresent+1
    .4byte CheckInsectQueenOnMonsterRow+1
    .4byte ConditionBusterBlader+1
    .4byte CheckMasterOfDragonSoldierOnMonsterRow+1
    .4byte ConditionThunderNyanNyan+1
    .4byte ConditionMessengerOfPeace_LockMonsters+1
    .4byte CheckDestinyBoard+1
    .4byte CheckHelpoemer+1
    .4byte ConditionLavaGolem_Summon+1
    .4byte CheckDarkJeroidOpponentMonsterPresent+1
    .4byte CheckBladeKnightOpponentHandMostlyEmpty+1
    .4byte ConditionMasterOfDragonSoldier+1
    .4byte ConditionJamBreedingMachine_BlockSummoning+1
    .4byte CheckViserDes+1
    .4byte ConditionTheWingedDragonOfRaPhoenixMode_Resurrect+1
    .4byte CheckNewdoria+1
    .4byte CheckMachineKingOnMonsterRow+1
    .4byte CheckPerfectMachineKingOnMonsterRow+1
    .4byte ConditionCommandAngel+1
    .4byte ConditionNightmarePenguin+1
    .4byte CheckBerserkDragon+1
    .4byte CheckMirageKnight+1
    .4byte ConditionDarkFlareKnight+1
    .4byte CheckVampireLord+1
    .4byte CheckDifferentDimensionDragon+1
    .4byte ConditionExodiaNecross_DestroySelf+1
    .4byte ConditionSpiritMessage1_DestroySelf+1
    .4byte ConditionSpiritMessage2_DestroySelf+1
    .4byte ConditionSpiritMessage3_DestroySelf+1
    .4byte ConditionSpiritMessage4_DestroySelf+1
    .4byte CheckSatelliteCannon+1
    .4byte EmptyFunc_802AA80+1
    .4byte EmptyFunc_802AA84+1
    .4byte EmptyFunc_802AA88+1
    .4byte EmptyFunc_802AA8C+1
    .4byte EmptyFunc_802AA90+1
    .4byte EmptyFunc_802AA94+1
    .4byte EmptyFunc_802AA98+1
    .4byte EmptyFunc_802AA9C+1
    .4byte EmptyFunc_802AAA0+1
    .4byte EmptyFunc_802AAA4+1
    .4byte EmptyFunc_802AAA8+1
    .4byte EmptyFunc_802AAAC+1
    .4byte EmptyFunc_802AAB0+1
    .4byte EmptyFunc_802AAB4+1
    .4byte EmptyFunc_802AAB8+1
    .4byte EmptyFunc_802AABC+1
    .4byte EmptyFunc_802AAC0+1
    .4byte EmptyFunc_802AAC4+1
    .4byte EmptyFunc_802AAC8+1
    .4byte EmptyFunc_802AACC+1
    .4byte EmptyFunc_802AAD0+1
    .4byte EmptyFunc_802AAD4+1
    .4byte EmptyFunc_802AAD8+1
    .4byte EmptyFunc_802AADC+1
    .4byte EmptyFunc_802AAE0+1
    .4byte EmptyFunc_802AAE4+1
    .4byte EmptyFunc_802AAE8+1
    .4byte EmptyFunc_802AAEC+1
    .global gPermanentEffectHandlers
gPermanentEffectHandlers:
    .4byte EffectNone+1
    .4byte EffectJinzo+1
    .4byte EffectSliferTheSkyDragon+1
    .4byte EffectDragonCaptureJar_turn_effect+1
    .4byte EffectCastleOfDarkIllusions+1
    .4byte EffectPumpkingTheKingOfGhosts+1
    .4byte Effect_HARPIE_LADY+1
    .4byte EffectHARPIE_LADY_SISTERS+1
    .4byte EffectCYBER_HARPIE+1
    .4byte EffectMYSTICAL_ELF+1
    .4byte EffectMONSTER_TAMER+1
    .4byte EffectMAMMOTH_GRAVEYARD+1
    .4byte EffectDARK_MAGICIAN_GIRL+1
    .4byte EffectTOON_DARK_MAGICIAN_GIRL+1
    .4byte EffectWODAN_THE_RESIDENT_OF_THE_FOREST+1
    .4byte EffectSWAMP_BATTLEGUARD+1
    .4byte EffectLAVA_BATTLEGUARD+1
    .4byte EffectM_WARRIOR_1+1
    .4byte EffectM_WARRIOR_2+1
    .4byte EffectLABYRINTH_TANK+1
    .4byte EffectHOSHININGEN+1
    .4byte EffectWITCHS_APPRENTICE+1
    .4byte EffectINSECT_QUEEN+1
    .4byte EffectBUSTER_BLADER+1
    .4byte EffectMASTER_OF_DRAGON_SOLDIER+1
    .4byte EffectTHUNDER_NYAN_NYAN+1
    .4byte EffectMessengerOfPeace_SubtractLifePoints+1
    .4byte EffectDestinyBoard_turn_effect+1
    .4byte EffectHelpoemer+1
    .4byte EffectLavaGolem_SubtractLifePoints+1
    .4byte EffectDARK_JEROID+1
    .4byte EffectBLADE_KNIGHT+1
    .4byte EffectDARK_PALADIN+1
    .4byte EffectJamBreedingMachine+1
    .4byte EffectViserDes+1
    .4byte EffectTHE_WINGED_DRAGON_OF_RA_PHOENIX_MODE+1
    .4byte EffectNewdoria+1
    .4byte EffectMACHINE_KING+1
    .4byte EffectPERFECT_MACHINE_KING+1
    .4byte EffectCOMMAND_ANGEL+1
    .4byte EffectNIGHTMARE_PENGUIN+1
    .4byte EffectBerserkDragon+1
    .4byte EffectMirageKnight+1
    .4byte EffectDARK_FLARE_KNIGHT+1
    .4byte EffectVampireLord+1
    .4byte EffectDifferentDimensionDragon+1
    .4byte EffectExodiaNecross_PowerUp+1
    .4byte EffectSPIRIT_MESSAGE_I+1
    .4byte EffectSPIRIT_MESSAGE_N+1
    .4byte EffectSPIRIT_MESSAGE_A+1
    .4byte EffectSPIRIT_MESSAGE_L+1
    .4byte EffectSatelliteCannon+1
    .4byte EmptyFunc_802BAB4+1
    .4byte EmptyFunc_802BAB8+1
    .4byte EmptyFunc_802BABC+1
    .4byte EmptyFunc_802BAC0+1
    .4byte EmptyFunc_802BAC4+1
    .4byte EmptyFunc_802BAC8+1
    .4byte EmptyFunc_802BACC+1
    .4byte EmptyFunc_802BAD0+1
    .4byte EmptyFunc_802BAD4+1
    .4byte EmptyFunc_802BAD8+1
    .4byte EmptyFunc_802BADC+1
    .4byte EmptyFunc_802BAE0+1
    .4byte EmptyFunc_802BAE4+1
    .4byte EmptyFunc_802BAE8+1
    .4byte EmptyFunc_802BAEC+1
    .4byte EmptyFunc_802BAF0+1
    .4byte EmptyFunc_802BAF4+1
    .4byte EmptyFunc_802BAF8+1
    .4byte EmptyFunc_802BAFC+1
    .4byte EmptyFunc_802BB00+1
    .4byte EmptyFunc_802BB04+1
    .4byte EmptyFunc_802BB08+1
    .4byte EmptyFunc_802BB0C+1
    .4byte EmptyFunc_802BB10+1
    .4byte EmptyFunc_802BB14+1
    .4byte EmptyFunc_802BB18+1
    .4byte EmptyFunc_802BB1C+1
    .4byte EmptyFunc_802BB20+1
    .global gPermanentEffectRetHandlers
gPermanentEffectRetHandlers:
    .4byte ConditionEffectNone+1
    .4byte ConditionJinzo_turn_effect+1
    .4byte ConditionSliferTheSkyDragon_turn_effect+1
    .4byte ConditionDRAGON_CAPTURE_JAR+1
    .4byte ConditionCastleOfDarkIllusions+1
    .4byte ConditionPUMPKING_THE_KING_OF_GHOSTS+1
    .4byte ConditionHARPIE_LADY+1
    .4byte ConditionHARPIE_LADY_SISTERS+1
    .4byte ConditionCYBER_HARPIE+1
    .4byte ConditionMYSTICAL_ELF+1
    .4byte ConditionMONSTER_TAMER+1
    .4byte ConditionMAMMOTH_GRAVEYARD+1
    .4byte ConditionDARK_MAGICIAN_GIRL+1
    .4byte ConditionTOON_DARK_MAGICIAN_GIRL+1
    .4byte ConditionWODAN_THE_RESIDENT_OF_THE_FOREST+1
    .4byte ConditionSWAMP_BATTLEGUARD+1
    .4byte ConditionLAVA_BATTLEGUARD+1
    .4byte ConditionM_WARRIOR_1+1
    .4byte ConditionM_WARRIOR_2+1
    .4byte ConditionLABYRINTH_TANK+1
    .4byte ConditionHOSHININGEN+1
    .4byte ConditionWITCHS_APPRENTICE+1
    .4byte ConditionINSECT_QUEEN+1
    .4byte ConditionBUSTER_BLADER+1
    .4byte ConditionMASTER_OF_DRAGON_SOLDIER+1
    .4byte ConditionTHUNDER_NYAN_NYAN+1
    .4byte ConditionMESSENGER_OF_PEACE+1
    .4byte ConditionDestinyBoard_NewLetter+1
    .4byte ConditionHelpoemer+1
    .4byte ConditionLAVA_GOLEM+1
    .4byte ConditionDARK_JEROID+1
    .4byte ConditionBLADE_KNIGHT+1
    .4byte ConditionDARK_PALADIN+1
    .4byte ConditionJamBreedingMachine_Summon+1
    .4byte ConditionViserDes+1
    .4byte ConditionTHE_WINGED_DRAGON_OF_RA_PHOENIX_MODE+1
    .4byte ConditionNewdoria+1
    .4byte ConditionMACHINE_KING+1
    .4byte ConditionPERFECT_MACHINE_KING+1
    .4byte ConditionCOMMAND_ANGEL+1
    .4byte ConditionNIGHTMARE_PENGUIN+1
    .4byte ConditionBERSERK_DRAGON+1
    .4byte ConditionMIRAGE_KNIGHT+1
    .4byte ConditionDARK_FLARE_KNIGHT+1
    .4byte ConditionVAMPIRE_LORD+1
    .4byte ConditionDIFFERENT_DIMENSION_DRAGON+1
    .4byte ConditionExodiaNecross_PowerUp+1
    .4byte ConditionSPIRIT_MESSAGE_I+1
    .4byte ConditionSPIRIT_MESSAGE_N+1
    .4byte ConditionSPIRIT_MESSAGE_A+1
    .4byte ConditionSPIRIT_MESSAGE_L+1
    .4byte ConditionSatelliteCannon+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot52+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot53+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot54+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot55+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot56+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot57+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot58+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot59+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot60+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot61+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot62+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot63+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot64+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot65+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot66+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot67+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot68+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot69+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot70+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot71+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot72+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot73+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot74+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot75+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot76+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot77+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot78+1
    .4byte ReturnFalseForUnusedTurnEffectConditionSlot79+1
    .global gCardAttributeStrings
gCardAttributeStrings:
    .4byte gDataPtr_080C9C30
    .4byte gDataPtr_080C9BBC
    .4byte gDataPtr_080C9B44
    .4byte gDataPtr_080C9ACC
    .4byte gDataPtr_080C9A58
    .4byte gDataPtr_080C99D8
    .4byte gDataPtr_080C9964
    .4byte gDataPtr_080C98E4
    .4byte gDataPtr_080C986C
    .4byte gDataPtr_080C97FC
    .4byte gDataPtr_080C977C
    .4byte gDataPtr_080C9708
    .global gCardGfxLookup
gCardGfxLookup:
    .4byte gDataPtr_080C9D74
    .4byte gDataPtr_080C9D64
    .4byte gDataPtr_080C9D54
    .4byte gDataPtr_080C9D44
    .4byte gDataPtr_080C9D34
    .4byte gDataPtr_080C9D24
    .4byte gDataPtr_080C9D14
    .4byte gDataPtr_080C9D04
    .4byte gDataPtr_080C9CF4
    .4byte gDataPtr_080C9CE4
    .4byte gDataPtr_080C9CD4
    .4byte gDataPtr_080C9CC4
    .global gSortableEntries
gSortableEntries:
    .incbin "baserom.gba", 0xE0CC20, 0x4
    .global gSortRangeStack
gSortRangeStack:
    .incbin "baserom.gba", 0xE0CC24, 0x4
    .global gCardSortFuncs
gCardSortFuncs:
    .4byte CopyCardSortContextCardsToSortableEntries+1
    .4byte BuildSortKeysByNumberFromRomCardList+1
    .4byte BuildSortKeysByName+1
    .4byte CopyRomCardListToSortableEntriesMode3+1
    .4byte CopyRomCardListToSortableEntriesMode4+1
    .4byte CopyRomCardListToSortableEntriesMode5+1
    .4byte CopyRomCardListToSortableEntriesMode6+1
    .4byte BuildSortKeysByCost+1
    .4byte BuildSortKeysByTrunkQty+1
    .4byte BuildBuyShopSortKeysByBuyPrice+1
    .4byte BuildSellShopSortKeysBySellPrice+1
    .4byte BuildSortKeysByLevel+1
    .4byte BuildTrunkOwnedSortKeysByCardId+1
    .4byte BuildTrunkOwnedSortKeysByName+1
    .4byte BuildTrunkOwnedSortKeysByAtk+1
    .4byte BuildTrunkOwnedSortKeysByDef+1
    .4byte BuildTrunkOwnedSortKeysByType+1
    .4byte BuildTrunkOwnedSortKeysByAttribute+1
    .4byte BuildTrunkOwnedSortKeysByCost+1
    .4byte BuildTrunkOwnedSortKeysByLevel+1
    .4byte BuildBuyShopSortKeysByCardId+1
    .4byte BuildBuyShopSortKeysByName+1
    .4byte BuildBuyShopSortKeysByAtk+1
    .4byte BuildBuyShopSortKeysByDef+1
    .4byte BuildBuyShopSortKeysByType+1
    .4byte BuildBuyShopSortKeysByAttribute+1
    .4byte BuildBuyShopSortKeysByCost+1
    .4byte BuildBuyShopSortKeysByLevel+1
    .4byte BuildSellShopSortKeysByCardId+1
    .4byte BuildSellShopSortKeysByName+1
    .4byte BuildSellShopSortKeysByAtk+1
    .4byte BuildSellShopSortKeysByDef+1
    .4byte BuildSellShopSortKeysByType+1
    .4byte BuildSellShopSortKeysByAttribute+1
    .4byte BuildSellShopSortKeysByCost+1
    .4byte BuildSellShopSortKeysByLevel+1
    .4byte BuildDeckSortKeysByCardId+1
    .4byte BuildDeckSortKeysByName+1
    .4byte BuildDeckSortKeysByAtk+1
    .4byte BuildDeckSortKeysByDef+1
    .4byte BuildDeckSortKeysByType+1
    .4byte BuildDeckSortKeysByAttribute+1
    .4byte BuildDeckSortKeysByQty+1
    .4byte BuildDeckSortKeysByCost+1
    .4byte BuildDeckSortKeysByLevel+1
    .4byte BuildTrunkSortKeysByCardId+1
    .4byte BuildTrunkSortKeysByName+1
    .4byte BuildTrunkSortKeysByAtk+1
    .4byte BuildTrunkSortKeysByDef+1
    .4byte BuildTrunkSortKeysByType+1
    .4byte BuildTrunkSortKeysByAttribute+1
    .4byte BuildTrunkSortKeysByTotalQty+1
    .4byte BuildTrunkSortKeysByCost+1
    .4byte BuildTrunkSortKeysByLevel+1
    .4byte BuildTrunkSortKeysByEffect+1
    .4byte BuildDeckSortKeysByEffect+1
    .4byte BuildSellShopSortKeysByEffect+1
    .4byte BuildBuyShopSortKeysByEffect+1
    .global gSaveBuffer
gSaveBuffer:
    .incbin "baserom.gba", 0xE0CD10, 0x4

//copyright_screens.c end






    .global gStringTilePtrs
gStringTilePtrs:
    .incbin "baserom.gba", 0xE0CD14, 0x1C
    .global gDataPtr_08E0CD30
gDataPtr_08E0CD30:
    .incbin "baserom.gba", 0xE0CD30, 0x10
    .global gDataPtr_08E0CD40
gDataPtr_08E0CD40:
    .incbin "baserom.gba", 0xE0CD40, 0x10
    .global gDataPtr_08E0CD50
gDataPtr_08E0CD50:
    .incbin "baserom.gba", 0xE0CD50, 0x10
    .global gDataPtr_08E0CD60
gDataPtr_08E0CD60:
    .incbin "baserom.gba", 0xE0CD60, 0x10
    .global gDataPtr_08E0CD70
gDataPtr_08E0CD70:
    .incbin "baserom.gba", 0xE0CD70, 0x8
    .global gDataPtr_08E0CD78
gDataPtr_08E0CD78:
    .incbin "baserom.gba", 0xE0CD78, 0x8
    .global gTitleSpriteGroups
gTitleSpriteGroups:
    .4byte gDataPtr_080DD438
    .4byte gDataPtr_080DD448
    .4byte gDataPtr_080DD458
    .4byte gDataPtr_080DD468
    .4byte gDataPtr_080DD478
    .4byte gDataPtr_080DD488
    .incbin "baserom.gba", 0xE0CD98, 0x4
    .global gTitleSpriteTiles
gTitleSpriteTiles:
    .4byte gDataPtr_080D2D80
    .global gTitlePalette
gTitlePalette:
    .4byte gDataPtr_080D2D80+0x7AF8
    .global gTitleTileRows
gTitleTileRows:
    .4byte gDataPtr_080D2D80+0x7CF8
    .global gTitleTilesEnglish
gTitleTilesEnglish:
    .4byte gDataPtr_080D2D80+0x8658
    .global gTitlePaletteNewGame
gTitlePaletteNewGame:
    .4byte gDataPtr_080DD31E+0xBA
    .global gTitleScrollPos
gTitleScrollPos:
    .incbin "baserom.gba", 0xE0CDB0, 0x4
    .global gTitleBldAlphaTable
gTitleBldAlphaTable:
    .incbin "baserom.gba", 0xE0CDB4, 0x3C
    .global gTradeMenuFuncs
gTradeMenuFuncs:
    .4byte SelectCardsToBeTraded+1
    .4byte ConfirmCardsToBeTraded+1
    .4byte TryStartTrade+1
    .4byte ExitTradeMenu+1
    .global gTradeMenuPhaseFuncs
gTradeMenuPhaseFuncs:
    .4byte ShowSelectedTrunkCardDetail+1
    .4byte TransferOneTrunkCopyToTradeOffer+1
    .4byte TransferOneTradeOfferCopyToTrunk+1
    .4byte CancelTradeCardQtyMenu+1
    .4byte TransferAllButOneTrunkCopiesToTradeOffer+1
    .4byte TransferAllTradeOfferCopiesToTrunk+1
    .global gTradeSortHandlersTrunk
gTradeSortHandlersTrunk:
    .4byte BuildTradeTrunkSortKeysByCardId+1
    .4byte BuildTradeTrunkSortKeysByName+1
    .4byte BuildTradeTrunkSortKeysByAtk+1
    .4byte BuildTradeTrunkSortKeysByDef+1
    .4byte BuildTradeTrunkSortKeysByType+1
    .4byte BuildTradeTrunkSortKeysByAttribute+1
    .4byte BuildTradeTrunkSortKeysByTotalQty+1
    .4byte BuildTradeTrunkSortKeysByCost+1
    .4byte BuildTradeTrunkSortKeysByLevel+1
    .4byte BuildTradeTrunkSortKeysByEffect+1
    .global gTradeSortHandlersReceived
gTradeSortHandlersReceived:
    .4byte BuildTradeReceivedSortKeysByCardId+1
    .4byte BuildTradeReceivedSortKeysByName+1
    .4byte BuildTradeReceivedSortKeysByAtk+1
    .4byte BuildTradeReceivedSortKeysByDef+1
    .4byte BuildTradeReceivedSortKeysByType+1
    .4byte BuildTradeReceivedSortKeysByAttribute+1
    .4byte BuildTradeReceivedSortKeysByQty+1
    .4byte BuildTradeReceivedSortKeysByCost+1
    .4byte BuildTradeReceivedSortKeysByLevel+1
    .4byte BuildTradeReceivedSortKeysByEffect+1
    .global gTradeSortHandlersOffer
gTradeSortHandlersOffer:
    .4byte BuildTradeOfferSortKeysByCardId+1
    .4byte BuildTradeOfferSortKeysByName+1
    .4byte BuildTradeOfferSortKeysByAtk+1
    .4byte BuildTradeOfferSortKeysByDef+1
    .4byte BuildTradeOfferSortKeysByType+1
    .4byte BuildTradeOfferSortKeysByAttribute+1
    .4byte BuildTradeOfferSortKeysByQty+1
    .4byte BuildTradeOfferSortKeysByCost+1
    .4byte BuildTradeOfferSortKeysByLevel+1
    .4byte BuildTradeOfferSortKeysByEffect+1
    .global gTradeCursorHandlersA
gTradeCursorHandlersA:
    .4byte DrawTradeTrunkCardAtkDef+1
    .4byte DrawTradeTrunkCardTypeAttribute+1
    .4byte DrawTradeTrunkCardCost+1
    .4byte DrawTradeTrunkCardBlankInfoTiles+1
    .global gTradeCursorHandlersC
gTradeCursorHandlersC:
    .4byte DrawTradeReceivedCardAtkDef+1
    .4byte DrawTradeReceivedCardTypeAttribute+1
    .4byte DrawTradeReceivedCardCost+1
    .4byte DrawTradeReceivedCardBlankInfoTiles+1
    .global gTradeCursorHandlersB
gTradeCursorHandlersB:
    .4byte DrawTradeOfferCardAtkDef+1
    .4byte DrawTradeOfferCardTypeAttribute+1
    .4byte DrawTradeMenuCardCost+1
    .4byte DrawTradeOfferCardBlankInfoTiles+1
    .global gTradeFuncsA
gTradeFuncsA:
    .4byte ShowTradeReceivedCardDetail+1
    .4byte ExitTradeReceivedSubmenu+1
    .global gTradeOfferCursorFuncs
gTradeOfferCursorFuncs:
    .4byte ShowTradeOfferCardDetail+1
    .4byte ReturnOneTradeOfferCopyToTrunk+1
    .4byte ExitTradeOfferSubmenu+1
    .4byte ExitTradeOfferSubmenu+1
    .4byte ReturnAllTradeOfferCopiesToTrunk+1
    .4byte ExitTradeOfferSubmenu+1
    .global gCardTypeStrings
gCardTypeStrings:
    .4byte gDataPtr_080DF57C
    .4byte gDataPtr_080DF508
    .4byte gDataPtr_080DF49C
    .4byte gDataPtr_080DF428
    .4byte gDataPtr_080DF3B8
    .4byte gDataPtr_080DF360
    .4byte gDataPtr_080DF2E8
    .4byte gDataPtr_080DF288
    .4byte gDataPtr_080DF210
    .4byte gDataPtr_080DF198
    .4byte gDataPtr_080DF124
    .4byte gDataPtr_080DF0B8
    .4byte gDataPtr_080DF048
    .4byte gDataPtr_080DEFC8
    .4byte gDataPtr_080DEF68
    .4byte gDataPtr_080DEEF8
    .4byte gDataPtr_080DEE88
    .4byte gDataPtr_080DEE08
    .4byte gDataPtr_080DED88
    .4byte gDataPtr_080DED08
    .4byte gDataPtr_080DEC90
    .4byte gDataPtr_080DEC18
    .4byte gDataPtr_080DEB98
    .4byte gDataPtr_080DEB24
    .global gCardStringPtrs
gCardStringPtrs:
    .4byte gDataPtr_080DF780
    .4byte gDataPtr_080DF770
    .4byte gDataPtr_080DF760
    .4byte gDataPtr_080DF750
    .4byte gDataPtr_080DF740
    .4byte gDataPtr_080DF730
    .4byte gDataPtr_080DF720
    .4byte gDataPtr_080DF710
    .4byte gDataPtr_080DF700
    .4byte gDataPtr_080DF6F0
    .4byte gDataPtr_080DF6E0
    .4byte gDataPtr_080DF6D0
    .4byte gDataPtr_080DF6C0
    .4byte gDataPtr_080DF6B0
    .4byte gDataPtr_080DF6A0
    .4byte gDataPtr_080DF690
    .4byte gDataPtr_080DF680
    .4byte gDataPtr_080DF670
    .4byte gDataPtr_080DF660
    .4byte gDataPtr_080DF650
    .4byte gDataPtr_080DF640
    .4byte gDataPtr_080DF630
    .4byte gDataPtr_080DF620
    .4byte gDataPtr_080DF610
    .global gCardLookupTable
gCardLookupTable:
    .incbin "baserom.gba", 0xE0CFA0, 0x20
    .global gActionFlagBits
gActionFlagBits:
    .incbin "baserom.gba", 0xE0CFC0, 0x4


    .section .data2

    .global gCardTypeTable
gCardTypeTable:
    .incbin "baserom.gba", 0xE0CFDC, 0x18
    .global gSpellTypeTable
gSpellTypeTable:
    .incbin "baserom.gba", 0xE0CFF4, 0x98


    .section .data3
    .global gEffectTypeTable
gEffectTypeTable:
    .incbin "baserom.gba", 0xE0E384, 0x3C

    .section .data3_2
    .global gMoveOffsetX9
gMoveOffsetX9:
    .incbin "baserom.gba", 0xE0E428, 0x36
    .global gMoveOffsetY9
gMoveOffsetY9:
    .incbin "baserom.gba", 0xE0E45E, 0x36
    .global gDirectionTable
gDirectionTable:
    .incbin "baserom.gba", 0xE0E494, 0x38
    .global gTextCursorTileMapB
gTextCursorTileMapB:
    .incbin "baserom.gba", 0xE0E4CC, 0x70
    .global gTextCursorTileMapA
gTextCursorTileMapA:
    .incbin "baserom.gba", 0xE0E53C, 0x138
    .global gTextCursorTileMapD
gTextCursorTileMapD:
    .incbin "baserom.gba", 0xE0E674, 0xE0
    .global gTextCursorTileMapC
gTextCursorTileMapC:
    .incbin "baserom.gba", 0xE0E754, 0xE0
    .global gDirectionDeltaX
gDirectionDeltaX:
    .incbin "baserom.gba", 0xE0E834, 0x4
    .global gDirectionDeltaY
gDirectionDeltaY:
    .incbin "baserom.gba", 0xE0E838, 0x4
    .global gBlendListF
gBlendListF:
    .incbin "baserom.gba", 0xE0E83C, 0x18
    .global gFrameWaitList
gFrameWaitList:
    .incbin "baserom.gba", 0xE0E854, 0x11
    .global gBlendListE
gBlendListE:
    .incbin "baserom.gba", 0xE0E865, 0x957
    .global gDataPtr_08E0F1BC
gDataPtr_08E0F1BC:
    .incbin "baserom.gba", 0xE0F1BC, 0x16E
    .global gDataPtr_08E0F32A
gDataPtr_08E0F32A:
    .incbin "baserom.gba", 0xE0F32A, 0x1CA
    .global gRandomTextPtrs
gRandomTextPtrs:
    .4byte gDataPtr_0810584C
    .4byte gDataPtr_081057F4
    .4byte gDataPtr_08105770
    .4byte gDataPtr_081056FC
    .global gRandomTextPtrsC
gRandomTextPtrsC:
    .4byte gDataPtr_08105AD0
    .4byte gDataPtr_08105A88
    .4byte gDataPtr_08105A44
    .4byte gDataPtr_081059FC
    .4byte gDataPtr_081059A8
    .4byte gDataPtr_08105940
    .4byte gDataPtr_081058FC
    .4byte gDataPtr_081058B4
    .4byte gDataPtr_08105894
    .global gRandomTextPtrsB
gRandomTextPtrsB:
    .4byte gDataPtr_08105C84
    .4byte gDataPtr_08105C54
    .4byte gDataPtr_08105C08
    .4byte gDataPtr_08105BC8
    .4byte gDataPtr_08105B50
    .4byte gDataPtr_08105B08
    .global gRandomTextPtrsG
gRandomTextPtrsG:
    .4byte gDataPtr_08105D08
    .4byte gDataPtr_08105D04
    .4byte gDataPtr_08105D00
    .4byte gDataPtr_08105CFC
    .4byte gDataPtr_08105CF8
    .4byte gDataPtr_08105CF4
    .4byte gDataPtr_08105CF0
    .4byte gDataPtr_08105CEC
    .4byte gDataPtr_08105CE8
    .4byte gDataPtr_08105CE4
    .4byte gDataPtr_08105CE0
    .4byte gDataPtr_08105CDC
    .4byte gDataPtr_08105CD8
    .4byte gDataPtr_08105CD4
    .4byte gDataPtr_08105CD0
    .4byte gDataPtr_08105CCC
    .4byte gDataPtr_08105CC8
    .4byte gDataPtr_08105CC4
    .4byte gDataPtr_08105CC0
    .4byte gDataPtr_08105CBC
    .4byte gDataPtr_08105CB8
    .global gRandomTextPtrsF
gRandomTextPtrsF:
    .4byte gDataPtr_08105D08
    .4byte gDataPtr_08105D04
    .4byte gDataPtr_08105D00
    .4byte gDataPtr_08105CFC
    .4byte gDataPtr_08105CF8
    .4byte gDataPtr_08105CF4
    .4byte gDataPtr_08105CF0
    .4byte gDataPtr_08105CEC
    .4byte gDataPtr_08105CE8
    .4byte gDataPtr_08105CE4
    .4byte gDataPtr_08105CE0
    .4byte gDataPtr_08105CDC
    .4byte gDataPtr_08105CD8
    .4byte gDataPtr_08105CD4
    .4byte gDataPtr_08105CD0
    .4byte gDataPtr_08105CCC
    .4byte gDataPtr_08105CC8
    .4byte gDataPtr_08105CC4
    .4byte gDataPtr_08105CC0
    .4byte gDataPtr_08105CBC
    .4byte gDataPtr_08105CB8
    .global gRandomTextPtrsE
gRandomTextPtrsE:
    .4byte gDataPtr_08105EB0
    .4byte gDataPtr_08105E60
    .4byte gDataPtr_08105E04
    .4byte gDataPtr_08105DB4
    .4byte gDataPtr_08105D60
    .4byte gDataPtr_08105D0C
    .global gRandomTextPtrsD
gRandomTextPtrsD:
    .4byte gDataPtr_08106074
    .4byte gDataPtr_08106028
    .4byte gDataPtr_08105FDC
    .4byte gDataPtr_08105F84
    .4byte gDataPtr_08105F1C
    .4byte gDataPtr_08105EDC
    .global gBlendPairsB
gBlendPairsB:
    .incbin "baserom.gba", 0xE0F618, 0xC
    .4byte 0x08070806
    .4byte 0x08070808
    .incbin "baserom.gba", 0xE0F62C, 0x18
    .4byte 0x08070806
    .4byte 0x08070808
    .incbin "baserom.gba", 0xE0F64C, 0xF
    .global gBlendPairsA
gBlendPairsA:
    .incbin "baserom.gba", 0xE0F65B, 0x2D
    .global gPaletteIndexListB
gPaletteIndexListB:
    .incbin "baserom.gba", 0xE0F688, 0x12
    .global gPaletteIndexListA
gPaletteIndexListA:
    .incbin "baserom.gba", 0xE0F69A, 0x12
    .global gPaletteIndexListG
gPaletteIndexListG:
    .incbin "baserom.gba", 0xE0F6AC, 0x14
    .global gDataPtr_08E0F6C0
gDataPtr_08E0F6C0:
    .incbin "baserom.gba", 0xE0F6C0, 0x208
    .global gDataPtr_08E0F8C8
gDataPtr_08E0F8C8:
    .incbin "baserom.gba", 0xE0F8C8, 0x348
    .global gDataPtr_08E0FC10
gDataPtr_08E0FC10:
    .incbin "baserom.gba", 0xE0FC10, 0x2
    .global gDataPtr_08E0FC12
gDataPtr_08E0FC12:
    .incbin "baserom.gba", 0xE0FC12, 0xC8
    .global gOamOffsetTableA
gOamOffsetTableA:
    .incbin "baserom.gba", 0xE0FCDA, 0x14
    .global gOamOffsetTableB
gOamOffsetTableB:
    .incbin "baserom.gba", 0xE0FCEE, 0x16
    .global gShakePatternA
gShakePatternA:
    .4byte gDataPtr_08E0F6C0
    .4byte gDataPtr_08E0FC10
    .4byte gDataPtr_08E0F6C0
    .4byte gOamOffsetTableA
    .global gShakePatternB
gShakePatternB:
    .4byte gDataPtr_08E0F8C8
    .4byte gDataPtr_08E0FC12
    .4byte gDataPtr_08E0F8C8
    .4byte gOamOffsetTableB
    .global gShakeCountA
gShakeCountA:
    .incbin "baserom.gba", 0xE0FD24, 0x10
    .global gShakeCountB
gShakeCountB:
    .incbin "baserom.gba", 0xE0FD34, 0x10
    .global gFlagBitMasks
gFlagBitMasks:
    .incbin "baserom.gba", 0xE0FD44, 0x8

    //E0FD4C


    .section .data4
    .global gUnnamedDataBlockB
gUnnamedDataBlockB:
    .global gCardPasswordTable
gCardPasswordTable:
    .incbin "baserom.gba", 0xE1165C, 0x8
    .global gCardPasswordTableAlt
gCardPasswordTableAlt:
    .incbin "baserom.gba", 0xE11664, 0x18
    .global gPasswordDigitsSpecialB
gPasswordDigitsSpecialB:
    .incbin "baserom.gba", 0xE1167C, 0x8
    .global gPasswordDigitsSpecialA
gPasswordDigitsSpecialA:
    .incbin "baserom.gba", 0xE11684, 0x8
    .global gMiniIconAttributeTiles
gMiniIconAttributeTiles:
    .4byte gFaceDownIconTile+0x40
    .4byte gFaceDownIconTile+0x80
    .4byte gFaceDownIconTile+0xC0
    .4byte gFaceDownIconTile+0x100
    .4byte gFaceDownIconTile+0x140
    .4byte gFaceDownIconTile+0x180
    .4byte gFaceDownIconTile+0x1C0
    .4byte gFaceDownIconTile+0x200
    .4byte gFaceDownIconTile+0x240
    .4byte gFaceDownIconTile+0x280
    .4byte gFaceDownIconTile+0x2C0
    .4byte gFaceDownIconTile+0x300
    .global gMiniCardTileOffsets
gMiniCardTileOffsets:
    .incbin "baserom.gba", 0xE116BC, 0x32
    .global gSpriteOffsetTable5
gSpriteOffsetTable5:
    .incbin "baserom.gba", 0xE116EE, 0x32
    .global gBg2OffsetTable
gBg2OffsetTable:
    .incbin "baserom.gba", 0xE11720, 0xC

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


