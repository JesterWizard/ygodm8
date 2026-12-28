    .section .rodata

    .global data2
data2:
    .incbin "baserom.gba", 0x90C65, 3
    
    .global gScrollBarTiles
gScrollBarTiles:
    .incbin "baserom.gba", 0x90C68, 0xA6
    .global gDataPtr_08090D0E
gDataPtr_08090D0E:
    .incbin "baserom.gba", 0x90D0E, 0x208
    .global gDataPtr_08090F16
gDataPtr_08090F16:
    .incbin "baserom.gba", 0x90F16, 0xF8
    .global gDataPtr_0809100E
gDataPtr_0809100E:
    .incbin "baserom.gba", 0x9100E, 0x108
    .global gDataPtr_08091116
gDataPtr_08091116:
    .incbin "baserom.gba", 0x91116, 0x100
    .global gDataPtr_08091216
gDataPtr_08091216:
    .incbin "baserom.gba", 0x91216, 0x2E2
    .global gDataPtr_080914F8
gDataPtr_080914F8:
    .incbin "baserom.gba", 0x914F8, 0x24
    .global gDataPtr_0809151C
gDataPtr_0809151C:
    .incbin "baserom.gba", 0x9151C, 0x406
    .global gDataPtr_08091922
gDataPtr_08091922:
    .incbin "baserom.gba", 0x91922, 0xD8
    .global gDataPtr_080919FA
gDataPtr_080919FA:
    .incbin "baserom.gba", 0x919FA, 0x26E
    
    .global gScrollThumbPalette
gScrollThumbPalette:
    .incbin "baserom.gba", 0x91C68, 0x20
    
    .global gUnnamedDataBlockC
gUnnamedDataBlockC:
    .incbin "baserom.gba", 0x91C88, 0x20
    .global gTitleTiles
gTitleTiles:
    .incbin "baserom.gba", 0x91CA8, 0x80
    .global gSubMenuCursorPalette
gSubMenuCursorPalette:
    .incbin "baserom.gba", 0x91D28, 0x20
