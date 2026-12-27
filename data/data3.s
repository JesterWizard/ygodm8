    .section .rodata

    .global gDataBlock_0001
gDataBlock_0001:
    .global gRomData_002
gRomData_002:
    .incbin "baserom.gba", 0x94C37, 0x8C
    .global gMonsterEffectFlags
gMonsterEffectFlags:
    .incbin "baserom.gba", 0x94CC3, 0x321
    .global gFieldStatModifiers
gFieldStatModifiers:
    .incbin "baserom.gba", 0x94FE4, 0xA8
    .global gMenuSbbRows
gMenuSbbRows:
    .incbin "baserom.gba", 0x9508C, 0x4B0
    .global gCardBgTileset
gCardBgTileset:
    .incbin "baserom.gba", 0x9553C, 0x2758
    .global gUiTextPalettes
gUiTextPalettes:
    .incbin "baserom.gba", 0x97C94, 0x100
    .global gRomTileRows_001
gRomTileRows_001:
    .incbin "baserom.gba", 0x97D94, 0x16168
    .global gMenuTextTilesO
gMenuTextTilesO:
    .incbin "baserom.gba", 0xADEFC, 0x130
    .global gMenuTextTilesN
gMenuTextTilesN:
    .incbin "baserom.gba", 0xAE02C, 0x17C
    .global gMenuTextTilesM
gMenuTextTilesM:
    .incbin "baserom.gba", 0xAE1A8, 0x1C8
    .global gMenuTextTilesL
gMenuTextTilesL:
    .incbin "baserom.gba", 0xAE370, 0x1D4
    .global gMenuTextTilesK
gMenuTextTilesK:
    .incbin "baserom.gba", 0xAE544, 0x18C
    .global gMenuTextTilesJ
gMenuTextTilesJ:
    .incbin "baserom.gba", 0xAE6D0, 0x130
    .global gMenuTextTilesI
gMenuTextTilesI:
    .incbin "baserom.gba", 0xAE800, 0x274
    .global gMenuTextTilesH
gMenuTextTilesH:
    .incbin "baserom.gba", 0xAEA74, 0x4
    .global gMenuTextTilesG
gMenuTextTilesG:
    .incbin "baserom.gba", 0xAEA78, 0x88
// end of card.c?


    .section .rodata3
    .global gFlameAnimFrames
gFlameAnimFrames:
    .incbin "baserom.gba", 0xB0D20, 0x30
    .global gCycleTableA
gCycleTableA:
    .incbin "baserom.gba", 0xB0D50, 0x4
    .global gDirectSlashFramesB
gDirectSlashFramesB:
    .incbin "baserom.gba", 0xB0D54, 0xF0
    .global gDirectSlashFramesA
gDirectSlashFramesA:
    .incbin "baserom.gba", 0xB0E44, 0x30
    .global sFlameTiles
sFlameTiles:
    .incbin "baserom.gba", 0xB0E74, 0x1000
    .global sFlamePalette
sFlamePalette:
    .incbin "baserom.gba", 0xB1E74, 0x20
    .global gSpriteTilesB
gSpriteTilesB:
    .incbin "baserom.gba", 0xB1E94, 0x2000
    .global gSpriteTilesA
gSpriteTilesA:
    .incbin "baserom.gba", 0xB3E94, 0xA00
    .global gSpecialPalette
gSpecialPalette:
    .incbin "baserom.gba", 0xB4894, 0x20
    .global gSpriteTilesC
gSpriteTilesC:
    .incbin "baserom.gba", 0xB48B4, 0x2000
    .global gSpecialPaletteC
gSpecialPaletteC:
    .incbin "baserom.gba", 0xB68B4, 0x20
    .global gDirectSlashPaletteTable
gDirectSlashPaletteTable:
    .incbin "baserom.gba", 0xB68D4, 0x80
    .global gLifePointDigitTiles
gLifePointDigitTiles:
    .incbin "baserom.gba", 0xB6954, 0x2000
    .global gSpecialPaletteB
gSpecialPaletteB:
    .incbin "baserom.gba", 0xB8954, 0x20
    .global gDeckCapacityUpperLimitForDuelistLevel
gDeckCapacityUpperLimitForDuelistLevel:
    .incbin "baserom.gba", 0xB8974, 0x7D0
    .global gDeckMenuCardSource
gDeckMenuCardSource:
    .incbin "baserom.gba", 0xB9144, 0x50
    .global gMenuTextTilesF
gMenuTextTilesF:
    .incbin "baserom.gba", 0xB9194, 0x144
    .global gMenuTextTilesE
gMenuTextTilesE:
    .incbin "baserom.gba", 0xB92D8, 0x274
    .global gMenuTextTilesD
gMenuTextTilesD:
    .incbin "baserom.gba", 0xB954C, 0x4
    .global gMenuTextTilesC
gMenuTextTilesC:
    .incbin "baserom.gba", 0xB9550, 0x88
    .global gMenuTextTilesB
gMenuTextTilesB:
    .incbin "baserom.gba", 0xB95D8, 0x30
    .global gMenuTextTilesA
gMenuTextTilesA:
    .incbin "baserom.gba", 0xB9608, 0x18
    .global gTerminatedCardListB
gTerminatedCardListB:
    .incbin "baserom.gba", 0xB9620, 0x8A
    .global gTerminatedCardListA
gTerminatedCardListA:
    .incbin "baserom.gba", 0xB96AA, 0xE
    .global gCardSeparatorB
gCardSeparatorB:
    .incbin "baserom.gba", 0xB96B8, 0x4
    .global gCardSeparatorA
gCardSeparatorA:
    .incbin "baserom.gba", 0xB96BC, 0x4
