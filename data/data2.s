    .section .rodata

    .global data2
data2:
    .incbin "baserom.gba", 0x90C65, 3
    
    .global gScrollBarTiles
gScrollBarTiles:
    .incbin "baserom.gba", 0x90C68, 0x1000
    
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
