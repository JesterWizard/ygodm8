    .section .data

    .incbin "baserom.gba", 0xDF1B28, 0x102
    .global gFont1bpp
gFont1bpp:
    .incbin "baserom.gba", 0xDF1C2A, 0x1FD6
    .global gLargeFont1bpp
gLargeFont1bpp:
    .incbin "baserom.gba", 0xDF3C00, 0x394C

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
    .incbin "baserom.gba", 0xDFB654, 0x254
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
    .incbin "baserom.gba", 0xDFC288, 0xC84
    .global gCardDescriptionPtrs
gCardDescriptionPtrs:
    .incbin "baserom.gba", 0xDFCF0C, 0xC84
    .global gCardBasePrices
gCardBasePrices:
    .incbin "baserom.gba", 0xDFDB90, 0x1908
//end of card.c?



.section .mon_attack_screen

     .incbin "baserom.gba", 0xE005F4, 0x28
     .global gFlameParticles
gFlameParticles:
     .incbin "baserom.gba", 0xE0061C, 0x4
     .global gFlameLfsrSeeds
gFlameLfsrSeeds:
     .incbin "baserom.gba", 0xE00620, 0x1FC
     .global gTargetedSlashState
gTargetedSlashState:
     .incbin "baserom.gba", 0xE0081C, 0x64
     .global gOamTemplatePtrTable
gOamTemplatePtrTable:
     .incbin "baserom.gba", 0xE00880, 0x34
     .global gLifePointCounter
gLifePointCounter:
     .incbin "baserom.gba", 0xE008B4, 0x1EC
     .global gDirectSlashState
gDirectSlashState:
     .incbin "baserom.gba", 0xE00AA0, 0x4

.section .deck_menu
     .incbin "baserom.gba", 0xE00B2E, 0x2
     .global gDuelistTable
gDuelistTable:
     .incbin "baserom.gba", 0xE00B30, 0x2AA
     .global gOamTileTable
gOamTileTable:
     .incbin "baserom.gba", 0xE00DDA, 0x1A
     .global gVramStringPtrA
gVramStringPtrA:
     .incbin "baserom.gba", 0xE00DF4, 0x4
     .global gVramStringPtrB
gVramStringPtrB:
     .incbin "baserom.gba", 0xE00DF8, 0x4
     .global gVramStringPtrC
gVramStringPtrC:
     .incbin "baserom.gba", 0xE00DFC, 0x4
     .global gVramStringPtrD
gVramStringPtrD:
     .incbin "baserom.gba", 0xE00E00, 0x4
     .global gVramStringPtrE
gVramStringPtrE:
     .incbin "baserom.gba", 0xE00E04, 0x4
     .global gVramStringPtrF
gVramStringPtrF:
     .incbin "baserom.gba", 0xE00E08, 0x4
     .global gVramStringPtrG
gVramStringPtrG:
     .incbin "baserom.gba", 0xE00E0C, 0x4
     .global gVramStringPtrH
gVramStringPtrH:
     .incbin "baserom.gba", 0xE00E10, 0x4
     .global gVramStringPtrI
gVramStringPtrI:
     .incbin "baserom.gba", 0xE00E14, 0x4
     .global gVramStringPtrJ
gVramStringPtrJ:
     .incbin "baserom.gba", 0xE00E18, 0x4
     .global gVramStringPtrK
gVramStringPtrK:
     .incbin "baserom.gba", 0xE00E1C, 0x4
     .global gVramStringPtrL
gVramStringPtrL:
     .incbin "baserom.gba", 0xE00E20, 0x4
     .global gVramStringPtrM
gVramStringPtrM:
     .incbin "baserom.gba", 0xE00E24, 0x4
     .global gVramStringPtrN
gVramStringPtrN:
     .incbin "baserom.gba", 0xE00E28, 0x4
     .global gVramStringPtrO
gVramStringPtrO:
     .incbin "baserom.gba", 0xE00E2C, 0x4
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
    .incbin "baserom.gba", 0xE010FC, 0xA0
    .global gCardPasswordDigitSprites
gCardPasswordDigitSprites:
    .incbin "baserom.gba", 0xE0119C, 0xAC
    .global gCursorSpritesStaticFrames
gCursorSpritesStaticFrames:
    .incbin "baserom.gba", 0xE01248, 0xE0
    .global gCursorSpritesAnimatedFrames
gCursorSpritesAnimatedFrames:
    .incbin "baserom.gba", 0xE01328, 0x30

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
    .incbin "baserom.gba", 0xE01750, 0x500
    .global gPaletteBlockC
gPaletteBlockC:
    .incbin "baserom.gba", 0xE01C50, 0x200

    .global gKonamiLogoBlockA
gKonamiLogoBlockA:
    .incbin "baserom.gba", 0xE01E50, 0x7C0

    .global gSbb1FRowsF
gSbb1FRowsF:
    .incbin "baserom.gba", 0xE02610, 0x800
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
    .incbin "baserom.gba", 0xE08810, 0x2000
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
    .incbin "baserom.gba", 0xE0CBC0, 0x30
    .global gCardGfxLookup
gCardGfxLookup:
    .incbin "baserom.gba", 0xE0CBF0, 0x30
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
    .incbin "baserom.gba", 0xE0CD14, 0x6C
    .global gTitleSpriteGroups
gTitleSpriteGroups:
    .incbin "baserom.gba", 0xE0CD80, 0x1C
    .global gTitleSpriteTiles
gTitleSpriteTiles:
    .incbin "baserom.gba", 0xE0CD9C, 0x4
    .global gTitlePalette
gTitlePalette:
    .incbin "baserom.gba", 0xE0CDA0, 0x4
    .global gTitleTileRows
gTitleTileRows:
    .incbin "baserom.gba", 0xE0CDA4, 0x4
    .global gTitleTilesEnglish
gTitleTilesEnglish:
    .incbin "baserom.gba", 0xE0CDA8, 0x4
    .global gTitlePaletteNewGame
gTitlePaletteNewGame:
    .incbin "baserom.gba", 0xE0CDAC, 0x4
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
    .incbin "baserom.gba", 0xE0CEE0, 0x60
    .global gCardStringPtrs
gCardStringPtrs:
    .incbin "baserom.gba", 0xE0CF40, 0x60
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
    .incbin "baserom.gba", 0xE0E41E, 0xA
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
    .incbin "baserom.gba", 0xE0E865, 0xC8F
    .global gRandomTextPtrs
gRandomTextPtrs:
    .incbin "baserom.gba", 0xE0F4F4, 0x10
    .global gRandomTextPtrsC
gRandomTextPtrsC:
    .incbin "baserom.gba", 0xE0F504, 0x24
    .global gRandomTextPtrsB
gRandomTextPtrsB:
    .incbin "baserom.gba", 0xE0F528, 0x18
    .global gRandomTextPtrsG
gRandomTextPtrsG:
    .incbin "baserom.gba", 0xE0F540, 0x54
    .global gRandomTextPtrsF
gRandomTextPtrsF:
    .incbin "baserom.gba", 0xE0F594, 0x54
    .global gRandomTextPtrsE
gRandomTextPtrsE:
    .incbin "baserom.gba", 0xE0F5E8, 0x18
    .global gRandomTextPtrsD
gRandomTextPtrsD:
    .incbin "baserom.gba", 0xE0F600, 0x18
    .global gBlendPairsB
gBlendPairsB:
    .incbin "baserom.gba", 0xE0F618, 0x43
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
    .incbin "baserom.gba", 0xE0F6AC, 0x62E
    .global gOamOffsetTableA
gOamOffsetTableA:
    .incbin "baserom.gba", 0xE0FCDA, 0x14
    .global gOamOffsetTableB
gOamOffsetTableB:
    .incbin "baserom.gba", 0xE0FCEE, 0x16
    .global gShakePatternA
gShakePatternA:
    .incbin "baserom.gba", 0xE0FD04, 0x10
    .global gShakePatternB
gShakePatternB:
    .incbin "baserom.gba", 0xE0FD14, 0x10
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
    .incbin "baserom.gba", 0xE1168C, 0x30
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


