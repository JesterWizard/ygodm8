    .section .rodata

    .global gDataBlock_0001
gDataBlock_0001:
    .global gRomData_002
gRomData_002:
    .incbin "baserom.gba", 0x94C37, 0x8C
    .global gMonsterEffectFlags
gMonsterEffectFlags:
    .incbin "baserom.gba", 0x94CC3, 0x321
.ifdef MODS
    .byte 0
    .endif
    .global gFieldStatModifiers
gFieldStatModifiers:
    .incbin "baserom.gba", 0x94FE4, 0xA8
    .global gMenuSbbRows
gMenuSbbRows:
    .incbin "baserom.gba", 0x9508C, 0x4B0
    .global gCardBgTileset
gCardBgTileset:
    .incbin "baserom.gba", 0x9553C, 0x716
    .global gDataPtr_08095C52
gDataPtr_08095C52:
    .incbin "baserom.gba", 0x95C52, 0x2042
    .global gUiTextPalettes
gUiTextPalettes:
    .incbin "baserom.gba", 0x97C94, 0x100
    .global gRomTileRows_001
gRomTileRows_001:
    .incbin "baserom.gba", 0x97D94, 0x4D8
    .global gDataPtr_0809826C
gDataPtr_0809826C:
    .incbin "baserom.gba", 0x9826C, 0x70
    .global gDataPtr_080982DC
gDataPtr_080982DC:
    .incbin "baserom.gba", 0x982DC, 0x70
    .global gDataPtr_0809834C
gDataPtr_0809834C:
    .incbin "baserom.gba", 0x9834C, 0x5C
    .global gDataPtr_080983A8
gDataPtr_080983A8:
    .incbin "baserom.gba", 0x983A8, 0x78
    .global gDataPtr_08098420
gDataPtr_08098420:
    .incbin "baserom.gba", 0x98420, 0x68
    .global gDataPtr_08098488
gDataPtr_08098488:
    .incbin "baserom.gba", 0x98488, 0x6C
    .global gDataPtr_080984F4
gDataPtr_080984F4:
    .incbin "baserom.gba", 0x984F4, 0xB4
    .global gDataPtr_080985A8
gDataPtr_080985A8:
    .incbin "baserom.gba", 0x985A8, 0x50
    .global gDataPtr_080985F8
gDataPtr_080985F8:
    .incbin "baserom.gba", 0x985F8, 0x70
    .global gDataPtr_08098668
gDataPtr_08098668:
    .incbin "baserom.gba", 0x98668, 0x58
    .global gDataPtr_080986C0
gDataPtr_080986C0:
    .incbin "baserom.gba", 0x986C0, 0x64
    .global gDataPtr_08098724
gDataPtr_08098724:
    .incbin "baserom.gba", 0x98724, 0x5C
    .global gDataPtr_08098780
gDataPtr_08098780:
    .incbin "baserom.gba", 0x98780, 0x7C
    .global gDataPtr_080987FC
gDataPtr_080987FC:
    .incbin "baserom.gba", 0x987FC, 0x74
    .global gDataPtr_08098870
gDataPtr_08098870:
    .incbin "baserom.gba", 0x98870, 0x70
    .global gDataPtr_080988E0
gDataPtr_080988E0:
    .incbin "baserom.gba", 0x988E0, 0x48
    .global gDataPtr_08098928
gDataPtr_08098928:
    .incbin "baserom.gba", 0x98928, 0x58
    .global gDataPtr_08098980
gDataPtr_08098980:
    .incbin "baserom.gba", 0x98980, 0x7C
    .global gDataPtr_080989FC
gDataPtr_080989FC:
    .incbin "baserom.gba", 0x989FC, 0x54
    .global gDataPtr_08098A50
gDataPtr_08098A50:
    .incbin "baserom.gba", 0x98A50, 0x60
    .global gDataPtr_08098AB0
gDataPtr_08098AB0:
    .incbin "baserom.gba", 0x98AB0, 0xAC
    .global gDataPtr_08098B5C
gDataPtr_08098B5C:
    .incbin "baserom.gba", 0x98B5C, 0x7C
    .global gDataPtr_08098BD8
gDataPtr_08098BD8:
    .incbin "baserom.gba", 0x98BD8, 0x5C
    .global gDataPtr_08098C34
gDataPtr_08098C34:
    .incbin "baserom.gba", 0x98C34, 0x38
    .global gDataPtr_08098C6C
gDataPtr_08098C6C:
    .incbin "baserom.gba", 0x98C6C, 0x54
    .global gDataPtr_08098CC0
gDataPtr_08098CC0:
    .incbin "baserom.gba", 0x98CC0, 0x74
    .global gDataPtr_08098D34
gDataPtr_08098D34:
    .incbin "baserom.gba", 0x98D34, 0x50
    .global gDataPtr_08098D84
gDataPtr_08098D84:
    .incbin "baserom.gba", 0x98D84, 0x5C
    .global gDataPtr_08098DE0
gDataPtr_08098DE0:
    .incbin "baserom.gba", 0x98DE0, 0x54
    .global gDataPtr_08098E34
gDataPtr_08098E34:
    .incbin "baserom.gba", 0x98E34, 0x94
    .global gDataPtr_08098EC8
gDataPtr_08098EC8:
    .incbin "baserom.gba", 0x98EC8, 0x84
    .global gDataPtr_08098F4C
gDataPtr_08098F4C:
    .incbin "baserom.gba", 0x98F4C, 0x60
    .global gDataPtr_08098FAC
gDataPtr_08098FAC:
    .incbin "baserom.gba", 0x98FAC, 0x74
    .global gDataPtr_08099020
gDataPtr_08099020:
    .incbin "baserom.gba", 0x99020, 0x88
    .global gDataPtr_080990A8
gDataPtr_080990A8:
    .incbin "baserom.gba", 0x990A8, 0x58
    .global gDataPtr_08099100
gDataPtr_08099100:
    .incbin "baserom.gba", 0x99100, 0x5C
    .global gDataPtr_0809915C
gDataPtr_0809915C:
    .incbin "baserom.gba", 0x9915C, 0x74
    .global gDataPtr_080991D0
gDataPtr_080991D0:
    .incbin "baserom.gba", 0x991D0, 0x64
    .global gDataPtr_08099234
gDataPtr_08099234:
    .incbin "baserom.gba", 0x99234, 0x60
    .global gDataPtr_08099294
gDataPtr_08099294:
    .incbin "baserom.gba", 0x99294, 0x74
    .global gDataPtr_08099308
gDataPtr_08099308:
    .incbin "baserom.gba", 0x99308, 0x6C
    .global gDataPtr_08099374
gDataPtr_08099374:
    .incbin "baserom.gba", 0x99374, 0x6C
    .global gDataPtr_080993E0
gDataPtr_080993E0:
    .incbin "baserom.gba", 0x993E0, 0x78
    .global gDataPtr_08099458
gDataPtr_08099458:
    .incbin "baserom.gba", 0x99458, 0x84
    .global gDataPtr_080994DC
gDataPtr_080994DC:
    .incbin "baserom.gba", 0x994DC, 0x64
    .global gDataPtr_08099540
gDataPtr_08099540:
    .incbin "baserom.gba", 0x99540, 0x68
    .global gDataPtr_080995A8
gDataPtr_080995A8:
    .incbin "baserom.gba", 0x995A8, 0x4C
    .global gDataPtr_080995F4
gDataPtr_080995F4:
    .incbin "baserom.gba", 0x995F4, 0x80
    .global gDataPtr_08099674
gDataPtr_08099674:
    .incbin "baserom.gba", 0x99674, 0x24
    .global gDataPtr_08099698
gDataPtr_08099698:
    .incbin "baserom.gba", 0x99698, 0xA8
    .global gDataPtr_08099740
gDataPtr_08099740:
    .incbin "baserom.gba", 0x99740, 0xA8
    .global gDataPtr_080997E8
gDataPtr_080997E8:
    .incbin "baserom.gba", 0x997E8, 0x34
    .global gDataPtr_0809981C
gDataPtr_0809981C:
    .incbin "baserom.gba", 0x9981C, 0x8C
    .global gDataPtr_080998A8
gDataPtr_080998A8:
    .incbin "baserom.gba", 0x998A8, 0xB0
    .global gDataPtr_08099958
gDataPtr_08099958:
    .incbin "baserom.gba", 0x99958, 0x6C
    .global gDataPtr_080999C4
gDataPtr_080999C4:
    .incbin "baserom.gba", 0x999C4, 0x60
    .global gDataPtr_08099A24
gDataPtr_08099A24:
    .incbin "baserom.gba", 0x99A24, 0x74
    .global gDataPtr_08099A98
gDataPtr_08099A98:
    .incbin "baserom.gba", 0x99A98, 0x50
    .global gDataPtr_08099AE8
gDataPtr_08099AE8:
    .incbin "baserom.gba", 0x99AE8, 0xB0
    .global gDataPtr_08099B98
gDataPtr_08099B98:
    .incbin "baserom.gba", 0x99B98, 0x60
    .global gDataPtr_08099BF8
gDataPtr_08099BF8:
    .incbin "baserom.gba", 0x99BF8, 0x98
    .global gDataPtr_08099C90
gDataPtr_08099C90:
    .incbin "baserom.gba", 0x99C90, 0x80
    .global gDataPtr_08099D10
gDataPtr_08099D10:
    .incbin "baserom.gba", 0x99D10, 0x84
    .global gDataPtr_08099D94
gDataPtr_08099D94:
    .incbin "baserom.gba", 0x99D94, 0x38
    .global gDataPtr_08099DCC
gDataPtr_08099DCC:
    .incbin "baserom.gba", 0x99DCC, 0x60
    .global gDataPtr_08099E2C
gDataPtr_08099E2C:
    .incbin "baserom.gba", 0x99E2C, 0x78
    .global gDataPtr_08099EA4
gDataPtr_08099EA4:
    .incbin "baserom.gba", 0x99EA4, 0x78
    .global gDataPtr_08099F1C
gDataPtr_08099F1C:
    .incbin "baserom.gba", 0x99F1C, 0x68
    .global gDataPtr_08099F84
gDataPtr_08099F84:
    .incbin "baserom.gba", 0x99F84, 0x4C
    .global gDataPtr_08099FD0
gDataPtr_08099FD0:
    .incbin "baserom.gba", 0x99FD0, 0x3C
    .global gDataPtr_0809A00C
gDataPtr_0809A00C:
    .incbin "baserom.gba", 0x9A00C, 0x8C
    .global gDataPtr_0809A098
gDataPtr_0809A098:
    .incbin "baserom.gba", 0x9A098, 0x80
    .global gDataPtr_0809A118
gDataPtr_0809A118:
    .incbin "baserom.gba", 0x9A118, 0x50
    .global gDataPtr_0809A168
gDataPtr_0809A168:
    .incbin "baserom.gba", 0x9A168, 0x54
    .global gDataPtr_0809A1BC
gDataPtr_0809A1BC:
    .incbin "baserom.gba", 0x9A1BC, 0x34
    .global gDataPtr_0809A1F0
gDataPtr_0809A1F0:
    .incbin "baserom.gba", 0x9A1F0, 0x6C
    .global gDataPtr_0809A25C
gDataPtr_0809A25C:
    .incbin "baserom.gba", 0x9A25C, 0x5C
    .global gDataPtr_0809A2B8
gDataPtr_0809A2B8:
    .incbin "baserom.gba", 0x9A2B8, 0x54
    .global gDataPtr_0809A30C
gDataPtr_0809A30C:
    .incbin "baserom.gba", 0x9A30C, 0x70
    .global gDataPtr_0809A37C
gDataPtr_0809A37C:
    .incbin "baserom.gba", 0x9A37C, 0x78
    .global gDataPtr_0809A3F4
gDataPtr_0809A3F4:
    .incbin "baserom.gba", 0x9A3F4, 0x9C
    .global gDataPtr_0809A490
gDataPtr_0809A490:
    .incbin "baserom.gba", 0x9A490, 0x48
    .global gDataPtr_0809A4D8
gDataPtr_0809A4D8:
    .incbin "baserom.gba", 0x9A4D8, 0x58
    .global gDataPtr_0809A530
gDataPtr_0809A530:
    .incbin "baserom.gba", 0x9A530, 0x5C
    .global gDataPtr_0809A58C
gDataPtr_0809A58C:
    .incbin "baserom.gba", 0x9A58C, 0x4C
    .global gDataPtr_0809A5D8
gDataPtr_0809A5D8:
    .incbin "baserom.gba", 0x9A5D8, 0x5C
    .global gDataPtr_0809A634
gDataPtr_0809A634:
    .incbin "baserom.gba", 0x9A634, 0x6C
    .global gDataPtr_0809A6A0
gDataPtr_0809A6A0:
    .incbin "baserom.gba", 0x9A6A0, 0x70
    .global gDataPtr_0809A710
gDataPtr_0809A710:
    .incbin "baserom.gba", 0x9A710, 0x58
    .global gDataPtr_0809A768
gDataPtr_0809A768:
    .incbin "baserom.gba", 0x9A768, 0x58
    .global gDataPtr_0809A7C0
gDataPtr_0809A7C0:
    .incbin "baserom.gba", 0x9A7C0, 0x58
    .global gDataPtr_0809A818
gDataPtr_0809A818:
    .incbin "baserom.gba", 0x9A818, 0x2C
    .global gDataPtr_0809A844
gDataPtr_0809A844:
    .incbin "baserom.gba", 0x9A844, 0x4C
    .global gDataPtr_0809A890
gDataPtr_0809A890:
    .incbin "baserom.gba", 0x9A890, 0x5C
    .global gDataPtr_0809A8EC
gDataPtr_0809A8EC:
    .incbin "baserom.gba", 0x9A8EC, 0x80
    .global gDataPtr_0809A96C
gDataPtr_0809A96C:
    .incbin "baserom.gba", 0x9A96C, 0x68
    .global gDataPtr_0809A9D4
gDataPtr_0809A9D4:
    .incbin "baserom.gba", 0x9A9D4, 0x60
    .global gDataPtr_0809AA34
gDataPtr_0809AA34:
    .incbin "baserom.gba", 0x9AA34, 0x38
    .global gDataPtr_0809AA6C
gDataPtr_0809AA6C:
    .incbin "baserom.gba", 0x9AA6C, 0x60
    .global gDataPtr_0809AACC
gDataPtr_0809AACC:
    .incbin "baserom.gba", 0x9AACC, 0x78
    .global gDataPtr_0809AB44
gDataPtr_0809AB44:
    .incbin "baserom.gba", 0x9AB44, 0x74
    .global gDataPtr_0809ABB8
gDataPtr_0809ABB8:
    .incbin "baserom.gba", 0x9ABB8, 0x60
    .global gDataPtr_0809AC18
gDataPtr_0809AC18:
    .incbin "baserom.gba", 0x9AC18, 0x8C
    .global gDataPtr_0809ACA4
gDataPtr_0809ACA4:
    .incbin "baserom.gba", 0x9ACA4, 0x2C
    .global gDataPtr_0809ACD0
gDataPtr_0809ACD0:
    .incbin "baserom.gba", 0x9ACD0, 0x4C
    .global gDataPtr_0809AD1C
gDataPtr_0809AD1C:
    .incbin "baserom.gba", 0x9AD1C, 0x44
    .global gDataPtr_0809AD60
gDataPtr_0809AD60:
    .incbin "baserom.gba", 0x9AD60, 0x68
    .global gDataPtr_0809ADC8
gDataPtr_0809ADC8:
    .incbin "baserom.gba", 0x9ADC8, 0x70
    .global gDataPtr_0809AE38
gDataPtr_0809AE38:
    .incbin "baserom.gba", 0x9AE38, 0x68
    .global gDataPtr_0809AEA0
gDataPtr_0809AEA0:
    .incbin "baserom.gba", 0x9AEA0, 0x90
    .global gDataPtr_0809AF30
gDataPtr_0809AF30:
    .incbin "baserom.gba", 0x9AF30, 0x4C
    .global gDataPtr_0809AF7C
gDataPtr_0809AF7C:
    .incbin "baserom.gba", 0x9AF7C, 0x54
    .global gDataPtr_0809AFD0
gDataPtr_0809AFD0:
    .incbin "baserom.gba", 0x9AFD0, 0x88
    .global gDataPtr_0809B058
gDataPtr_0809B058:
    .incbin "baserom.gba", 0x9B058, 0x64
    .global gDataPtr_0809B0BC
gDataPtr_0809B0BC:
    .incbin "baserom.gba", 0x9B0BC, 0x58
    .global gDataPtr_0809B114
gDataPtr_0809B114:
    .incbin "baserom.gba", 0x9B114, 0x64
    .global gDataPtr_0809B178
gDataPtr_0809B178:
    .incbin "baserom.gba", 0x9B178, 0x5C
    .global gDataPtr_0809B1D4
gDataPtr_0809B1D4:
    .incbin "baserom.gba", 0x9B1D4, 0x50
    .global gDataPtr_0809B224
gDataPtr_0809B224:
    .incbin "baserom.gba", 0x9B224, 0x40
    .global gDataPtr_0809B264
gDataPtr_0809B264:
    .incbin "baserom.gba", 0x9B264, 0x80
    .global gDataPtr_0809B2E4
gDataPtr_0809B2E4:
    .incbin "baserom.gba", 0x9B2E4, 0x98
    .global gDataPtr_0809B37C
gDataPtr_0809B37C:
    .incbin "baserom.gba", 0x9B37C, 0x64
    .global gDataPtr_0809B3E0
gDataPtr_0809B3E0:
    .incbin "baserom.gba", 0x9B3E0, 0xA0
    .global gDataPtr_0809B480
gDataPtr_0809B480:
    .incbin "baserom.gba", 0x9B480, 0x58
    .global gDataPtr_0809B4D8
gDataPtr_0809B4D8:
    .incbin "baserom.gba", 0x9B4D8, 0x64
    .global gDataPtr_0809B53C
gDataPtr_0809B53C:
    .incbin "baserom.gba", 0x9B53C, 0x68
    .global gDataPtr_0809B5A4
gDataPtr_0809B5A4:
    .incbin "baserom.gba", 0x9B5A4, 0x60
    .global gDataPtr_0809B604
gDataPtr_0809B604:
    .incbin "baserom.gba", 0x9B604, 0x48
    .global gDataPtr_0809B64C
gDataPtr_0809B64C:
    .incbin "baserom.gba", 0x9B64C, 0x7C
    .global gDataPtr_0809B6C8
gDataPtr_0809B6C8:
    .incbin "baserom.gba", 0x9B6C8, 0x80
    .global gDataPtr_0809B748
gDataPtr_0809B748:
    .incbin "baserom.gba", 0x9B748, 0x78
    .global gDataPtr_0809B7C0
gDataPtr_0809B7C0:
    .incbin "baserom.gba", 0x9B7C0, 0x60
    .global gDataPtr_0809B820
gDataPtr_0809B820:
    .incbin "baserom.gba", 0x9B820, 0x5C
    .global gDataPtr_0809B87C
gDataPtr_0809B87C:
    .incbin "baserom.gba", 0x9B87C, 0x60
    .global gDataPtr_0809B8DC
gDataPtr_0809B8DC:
    .incbin "baserom.gba", 0x9B8DC, 0x90
    .global gDataPtr_0809B96C
gDataPtr_0809B96C:
    .incbin "baserom.gba", 0x9B96C, 0x50
    .global gDataPtr_0809B9BC
gDataPtr_0809B9BC:
    .incbin "baserom.gba", 0x9B9BC, 0x5C
    .global gDataPtr_0809BA18
gDataPtr_0809BA18:
    .incbin "baserom.gba", 0x9BA18, 0x64
    .global gDataPtr_0809BA7C
gDataPtr_0809BA7C:
    .incbin "baserom.gba", 0x9BA7C, 0x74
    .global gDataPtr_0809BAF0
gDataPtr_0809BAF0:
    .incbin "baserom.gba", 0x9BAF0, 0x5C
    .global gDataPtr_0809BB4C
gDataPtr_0809BB4C:
    .incbin "baserom.gba", 0x9BB4C, 0x54
    .global gDataPtr_0809BBA0
gDataPtr_0809BBA0:
    .incbin "baserom.gba", 0x9BBA0, 0x4C
    .global gDataPtr_0809BBEC
gDataPtr_0809BBEC:
    .incbin "baserom.gba", 0x9BBEC, 0x1C
    .global gDataPtr_0809BC08
gDataPtr_0809BC08:
    .incbin "baserom.gba", 0x9BC08, 0x44
    .global gDataPtr_0809BC4C
gDataPtr_0809BC4C:
    .incbin "baserom.gba", 0x9BC4C, 0x3C
    .global gDataPtr_0809BC88
gDataPtr_0809BC88:
    .incbin "baserom.gba", 0x9BC88, 0x4C
    .global gDataPtr_0809BCD4
gDataPtr_0809BCD4:
    .incbin "baserom.gba", 0x9BCD4, 0x5C
    .global gDataPtr_0809BD30
gDataPtr_0809BD30:
    .incbin "baserom.gba", 0x9BD30, 0x40
    .global gDataPtr_0809BD70
gDataPtr_0809BD70:
    .incbin "baserom.gba", 0x9BD70, 0x70
    .global gDataPtr_0809BDE0
gDataPtr_0809BDE0:
    .incbin "baserom.gba", 0x9BDE0, 0x64
    .global gDataPtr_0809BE44
gDataPtr_0809BE44:
    .incbin "baserom.gba", 0x9BE44, 0x60
    .global gDataPtr_0809BEA4
gDataPtr_0809BEA4:
    .incbin "baserom.gba", 0x9BEA4, 0x60
    .global gDataPtr_0809BF04
gDataPtr_0809BF04:
    .incbin "baserom.gba", 0x9BF04, 0x5C
    .global gDataPtr_0809BF60
gDataPtr_0809BF60:
    .incbin "baserom.gba", 0x9BF60, 0x64
    .global gDataPtr_0809BFC4
gDataPtr_0809BFC4:
    .incbin "baserom.gba", 0x9BFC4, 0x58
    .global gDataPtr_0809C01C
gDataPtr_0809C01C:
    .incbin "baserom.gba", 0x9C01C, 0x6C
    .global gDataPtr_0809C088
gDataPtr_0809C088:
    .incbin "baserom.gba", 0x9C088, 0x8C
    .global gDataPtr_0809C114
gDataPtr_0809C114:
    .incbin "baserom.gba", 0x9C114, 0xB4
    .global gDataPtr_0809C1C8
gDataPtr_0809C1C8:
    .incbin "baserom.gba", 0x9C1C8, 0x50
    .global gDataPtr_0809C218
gDataPtr_0809C218:
    .incbin "baserom.gba", 0x9C218, 0x6C
    .global gDataPtr_0809C284
gDataPtr_0809C284:
    .incbin "baserom.gba", 0x9C284, 0x64
    .global gDataPtr_0809C2E8
gDataPtr_0809C2E8:
    .incbin "baserom.gba", 0x9C2E8, 0xA4
    .global gDataPtr_0809C38C
gDataPtr_0809C38C:
    .incbin "baserom.gba", 0x9C38C, 0x60
    .global gDataPtr_0809C3EC
gDataPtr_0809C3EC:
    .incbin "baserom.gba", 0x9C3EC, 0x88
    .global gDataPtr_0809C474
gDataPtr_0809C474:
    .incbin "baserom.gba", 0x9C474, 0x34
    .global gDataPtr_0809C4A8
gDataPtr_0809C4A8:
    .incbin "baserom.gba", 0x9C4A8, 0x5C
    .global gDataPtr_0809C504
gDataPtr_0809C504:
    .incbin "baserom.gba", 0x9C504, 0x68
    .global gDataPtr_0809C56C
gDataPtr_0809C56C:
    .incbin "baserom.gba", 0x9C56C, 0x5C
    .global gDataPtr_0809C5C8
gDataPtr_0809C5C8:
    .incbin "baserom.gba", 0x9C5C8, 0x70
    .global gDataPtr_0809C638
gDataPtr_0809C638:
    .incbin "baserom.gba", 0x9C638, 0x64
    .global gDataPtr_0809C69C
gDataPtr_0809C69C:
    .incbin "baserom.gba", 0x9C69C, 0x80
    .global gDataPtr_0809C71C
gDataPtr_0809C71C:
    .incbin "baserom.gba", 0x9C71C, 0x68
    .global gDataPtr_0809C784
gDataPtr_0809C784:
    .incbin "baserom.gba", 0x9C784, 0x60
    .global gDataPtr_0809C7E4
gDataPtr_0809C7E4:
    .incbin "baserom.gba", 0x9C7E4, 0x68
    .global gDataPtr_0809C84C
gDataPtr_0809C84C:
    .incbin "baserom.gba", 0x9C84C, 0x44
    .global gDataPtr_0809C890
gDataPtr_0809C890:
    .incbin "baserom.gba", 0x9C890, 0x60
    .global gDataPtr_0809C8F0
gDataPtr_0809C8F0:
    .incbin "baserom.gba", 0x9C8F0, 0x64
    .global gDataPtr_0809C954
gDataPtr_0809C954:
    .incbin "baserom.gba", 0x9C954, 0x68
    .global gDataPtr_0809C9BC
gDataPtr_0809C9BC:
    .incbin "baserom.gba", 0x9C9BC, 0x38
    .global gDataPtr_0809C9F4
gDataPtr_0809C9F4:
    .incbin "baserom.gba", 0x9C9F4, 0x48
    .global gDataPtr_0809CA3C
gDataPtr_0809CA3C:
    .incbin "baserom.gba", 0x9CA3C, 0x64
    .global gDataPtr_0809CAA0
gDataPtr_0809CAA0:
    .incbin "baserom.gba", 0x9CAA0, 0x44
    .global gDataPtr_0809CAE4
gDataPtr_0809CAE4:
    .incbin "baserom.gba", 0x9CAE4, 0x48
    .global gDataPtr_0809CB2C
gDataPtr_0809CB2C:
    .incbin "baserom.gba", 0x9CB2C, 0x84
    .global gDataPtr_0809CBB0
gDataPtr_0809CBB0:
    .incbin "baserom.gba", 0x9CBB0, 0x4C
    .global gDataPtr_0809CBFC
gDataPtr_0809CBFC:
    .incbin "baserom.gba", 0x9CBFC, 0x68
    .global gDataPtr_0809CC64
gDataPtr_0809CC64:
    .incbin "baserom.gba", 0x9CC64, 0x68
    .global gDataPtr_0809CCCC
gDataPtr_0809CCCC:
    .incbin "baserom.gba", 0x9CCCC, 0x58
    .global gDataPtr_0809CD24
gDataPtr_0809CD24:
    .incbin "baserom.gba", 0x9CD24, 0xA0
    .global gDataPtr_0809CDC4
gDataPtr_0809CDC4:
    .incbin "baserom.gba", 0x9CDC4, 0x54
    .global gDataPtr_0809CE18
gDataPtr_0809CE18:
    .incbin "baserom.gba", 0x9CE18, 0x80
    .global gDataPtr_0809CE98
gDataPtr_0809CE98:
    .incbin "baserom.gba", 0x9CE98, 0x68
    .global gDataPtr_0809CF00
gDataPtr_0809CF00:
    .incbin "baserom.gba", 0x9CF00, 0x6C
    .global gDataPtr_0809CF6C
gDataPtr_0809CF6C:
    .incbin "baserom.gba", 0x9CF6C, 0x70
    .global gDataPtr_0809CFDC
gDataPtr_0809CFDC:
    .incbin "baserom.gba", 0x9CFDC, 0x58
    .global gDataPtr_0809D034
gDataPtr_0809D034:
    .incbin "baserom.gba", 0x9D034, 0x34
    .global gDataPtr_0809D068
gDataPtr_0809D068:
    .incbin "baserom.gba", 0x9D068, 0x4C
    .global gDataPtr_0809D0B4
gDataPtr_0809D0B4:
    .incbin "baserom.gba", 0x9D0B4, 0x3C
    .global gDataPtr_0809D0F0
gDataPtr_0809D0F0:
    .incbin "baserom.gba", 0x9D0F0, 0x48
    .global gDataPtr_0809D138
gDataPtr_0809D138:
    .incbin "baserom.gba", 0x9D138, 0x5C
    .global gDataPtr_0809D194
gDataPtr_0809D194:
    .incbin "baserom.gba", 0x9D194, 0x5C
    .global gDataPtr_0809D1F0
gDataPtr_0809D1F0:
    .incbin "baserom.gba", 0x9D1F0, 0x54
    .global gDataPtr_0809D244
gDataPtr_0809D244:
    .incbin "baserom.gba", 0x9D244, 0x58
    .global gDataPtr_0809D29C
gDataPtr_0809D29C:
    .incbin "baserom.gba", 0x9D29C, 0x58
    .global gDataPtr_0809D2F4
gDataPtr_0809D2F4:
    .incbin "baserom.gba", 0x9D2F4, 0x58
    .global gDataPtr_0809D34C
gDataPtr_0809D34C:
    .incbin "baserom.gba", 0x9D34C, 0x58
    .global gDataPtr_0809D3A4
gDataPtr_0809D3A4:
    .incbin "baserom.gba", 0x9D3A4, 0x2A
    .global gDataPtr_0809D3CE
gDataPtr_0809D3CE:
    .incbin "baserom.gba", 0x9D3CE, 0x42
    .global gDataPtr_0809D410
gDataPtr_0809D410:
    .incbin "baserom.gba", 0x9D410, 0x6C
    .global gDataPtr_0809D47C
gDataPtr_0809D47C:
    .incbin "baserom.gba", 0x9D47C, 0x5C
    .global gDataPtr_0809D4D8
gDataPtr_0809D4D8:
    .incbin "baserom.gba", 0x9D4D8, 0x30
    .global gDataPtr_0809D508
gDataPtr_0809D508:
    .incbin "baserom.gba", 0x9D508, 0x50
    .global gDataPtr_0809D558
gDataPtr_0809D558:
    .incbin "baserom.gba", 0x9D558, 0x50
    .global gDataPtr_0809D5A8
gDataPtr_0809D5A8:
    .incbin "baserom.gba", 0x9D5A8, 0x64
    .global gDataPtr_0809D60C
gDataPtr_0809D60C:
    .incbin "baserom.gba", 0x9D60C, 0x4C
    .global gDataPtr_0809D658
gDataPtr_0809D658:
    .incbin "baserom.gba", 0x9D658, 0x80
    .global gDataPtr_0809D6D8
gDataPtr_0809D6D8:
    .incbin "baserom.gba", 0x9D6D8, 0x80
    .global gDataPtr_0809D758
gDataPtr_0809D758:
    .incbin "baserom.gba", 0x9D758, 0x80
    .global gDataPtr_0809D7D8
gDataPtr_0809D7D8:
    .incbin "baserom.gba", 0x9D7D8, 0x80
    .global gDataPtr_0809D858
gDataPtr_0809D858:
    .incbin "baserom.gba", 0x9D858, 0x60
    .global gDataPtr_0809D8B8
gDataPtr_0809D8B8:
    .incbin "baserom.gba", 0x9D8B8, 0x54
    .global gDataPtr_0809D90C
gDataPtr_0809D90C:
    .incbin "baserom.gba", 0x9D90C, 0x38
    .global gDataPtr_0809D944
gDataPtr_0809D944:
    .incbin "baserom.gba", 0x9D944, 0x54
    .global gDataPtr_0809D998
gDataPtr_0809D998:
    .incbin "baserom.gba", 0x9D998, 0x54
    .global gDataPtr_0809D9EC
gDataPtr_0809D9EC:
    .incbin "baserom.gba", 0x9D9EC, 0x80
    .global gDataPtr_0809DA6C
gDataPtr_0809DA6C:
    .incbin "baserom.gba", 0x9DA6C, 0x58
    .global gDataPtr_0809DAC4
gDataPtr_0809DAC4:
    .incbin "baserom.gba", 0x9DAC4, 0x8C
    .global gDataPtr_0809DB50
gDataPtr_0809DB50:
    .incbin "baserom.gba", 0x9DB50, 0x5C
    .global gDataPtr_0809DBAC
gDataPtr_0809DBAC:
    .incbin "baserom.gba", 0x9DBAC, 0x88
    .global gDataPtr_0809DC34
gDataPtr_0809DC34:
    .incbin "baserom.gba", 0x9DC34, 0x3C
    .global gDataPtr_0809DC70
gDataPtr_0809DC70:
    .incbin "baserom.gba", 0x9DC70, 0x64
    .global gDataPtr_0809DCD4
gDataPtr_0809DCD4:
    .incbin "baserom.gba", 0x9DCD4, 0xA
    .global gDataPtr_0809DCDE
gDataPtr_0809DCDE:
    .incbin "baserom.gba", 0x9DCDE, 0x7E
    .global gDataPtr_0809DD5C
gDataPtr_0809DD5C:
    .incbin "baserom.gba", 0x9DD5C, 0x3C
    .global gDataPtr_0809DD98
gDataPtr_0809DD98:
    .incbin "baserom.gba", 0x9DD98, 0x2C
    .global gDataPtr_0809DDC4
gDataPtr_0809DDC4:
    .incbin "baserom.gba", 0x9DDC4, 0x64
    .global gDataPtr_0809DE28
gDataPtr_0809DE28:
    .incbin "baserom.gba", 0x9DE28, 0x68
    .global gDataPtr_0809DE90
gDataPtr_0809DE90:
    .incbin "baserom.gba", 0x9DE90, 0x44
    .global gDataPtr_0809DED4
gDataPtr_0809DED4:
    .incbin "baserom.gba", 0x9DED4, 0x38
    .global gDataPtr_0809DF0C
gDataPtr_0809DF0C:
    .incbin "baserom.gba", 0x9DF0C, 0x80
    .global gDataPtr_0809DF8C
gDataPtr_0809DF8C:
    .incbin "baserom.gba", 0x9DF8C, 0x5C
    .global gDataPtr_0809DFE8
gDataPtr_0809DFE8:
    .incbin "baserom.gba", 0x9DFE8, 0x4C
    .global gDataPtr_0809E034
gDataPtr_0809E034:
    .incbin "baserom.gba", 0x9E034, 0x54
    .global gDataPtr_0809E088
gDataPtr_0809E088:
    .incbin "baserom.gba", 0x9E088, 0xA0
    .global gDataPtr_0809E128
gDataPtr_0809E128:
    .incbin "baserom.gba", 0x9E128, 0x50
    .global gDataPtr_0809E178
gDataPtr_0809E178:
    .incbin "baserom.gba", 0x9E178, 0x64
    .global gDataPtr_0809E1DC
gDataPtr_0809E1DC:
    .incbin "baserom.gba", 0x9E1DC, 0x64
    .global gDataPtr_0809E240
gDataPtr_0809E240:
    .incbin "baserom.gba", 0x9E240, 0x6C
    .global gDataPtr_0809E2AC
gDataPtr_0809E2AC:
    .incbin "baserom.gba", 0x9E2AC, 0x6C
    .global gDataPtr_0809E318
gDataPtr_0809E318:
    .incbin "baserom.gba", 0x9E318, 0x6C
    .global gDataPtr_0809E384
gDataPtr_0809E384:
    .incbin "baserom.gba", 0x9E384, 0x58
    .global gDataPtr_0809E3DC
gDataPtr_0809E3DC:
    .incbin "baserom.gba", 0x9E3DC, 0xC0
    .global gDataPtr_0809E49C
gDataPtr_0809E49C:
    .incbin "baserom.gba", 0x9E49C, 0x4C
    .global gDataPtr_0809E4E8
gDataPtr_0809E4E8:
    .incbin "baserom.gba", 0x9E4E8, 0x7C
    .global gDataPtr_0809E564
gDataPtr_0809E564:
    .incbin "baserom.gba", 0x9E564, 0x54
    .global gDataPtr_0809E5B8
gDataPtr_0809E5B8:
    .incbin "baserom.gba", 0x9E5B8, 0x50
    .global gDataPtr_0809E608
gDataPtr_0809E608:
    .incbin "baserom.gba", 0x9E608, 0x30
    .global gDataPtr_0809E638
gDataPtr_0809E638:
    .incbin "baserom.gba", 0x9E638, 0x48
    .global gDataPtr_0809E680
gDataPtr_0809E680:
    .incbin "baserom.gba", 0x9E680, 0x30
    .global gDataPtr_0809E6B0
gDataPtr_0809E6B0:
    .incbin "baserom.gba", 0x9E6B0, 0x54
    .global gDataPtr_0809E704
gDataPtr_0809E704:
    .incbin "baserom.gba", 0x9E704, 0x64
    .global gDataPtr_0809E768
gDataPtr_0809E768:
    .incbin "baserom.gba", 0x9E768, 0x48
    .global gDataPtr_0809E7B0
gDataPtr_0809E7B0:
    .incbin "baserom.gba", 0x9E7B0, 0x3C
    .global gDataPtr_0809E7EC
gDataPtr_0809E7EC:
    .incbin "baserom.gba", 0x9E7EC, 0x38
    .global gDataPtr_0809E824
gDataPtr_0809E824:
    .incbin "baserom.gba", 0x9E824, 0x84
    .global gDataPtr_0809E8A8
gDataPtr_0809E8A8:
    .incbin "baserom.gba", 0x9E8A8, 0x3C
    .global gDataPtr_0809E8E4
gDataPtr_0809E8E4:
    .incbin "baserom.gba", 0x9E8E4, 0x32
    .global gDataPtr_0809E916
gDataPtr_0809E916:
    .incbin "baserom.gba", 0x9E916, 0x2E
    .global gDataPtr_0809E944
gDataPtr_0809E944:
    .incbin "baserom.gba", 0x9E944, 0x3C
    .global gDataPtr_0809E980
gDataPtr_0809E980:
    .incbin "baserom.gba", 0x9E980, 0x50
    .global gDataPtr_0809E9D0
gDataPtr_0809E9D0:
    .incbin "baserom.gba", 0x9E9D0, 0x24
    .global gDataPtr_0809E9F4
gDataPtr_0809E9F4:
    .incbin "baserom.gba", 0x9E9F4, 0x16
    .global gDataPtr_0809EA0A
gDataPtr_0809EA0A:
    .incbin "baserom.gba", 0x9EA0A, 0x42
    .global gDataPtr_0809EA4C
gDataPtr_0809EA4C:
    .incbin "baserom.gba", 0x9EA4C, 0x50
    .global gDataPtr_0809EA9C
gDataPtr_0809EA9C:
    .incbin "baserom.gba", 0x9EA9C, 0x54
    .global gDataPtr_0809EAF0
gDataPtr_0809EAF0:
    .incbin "baserom.gba", 0x9EAF0, 0x7C
    .global gDataPtr_0809EB6C
gDataPtr_0809EB6C:
    .incbin "baserom.gba", 0x9EB6C, 0x64
    .global gDataPtr_0809EBD0
gDataPtr_0809EBD0:
    .incbin "baserom.gba", 0x9EBD0, 0x24
    .global gDataPtr_0809EBF4
gDataPtr_0809EBF4:
    .incbin "baserom.gba", 0x9EBF4, 0x54
    .global gDataPtr_0809EC48
gDataPtr_0809EC48:
    .incbin "baserom.gba", 0x9EC48, 0x6C
    .global gDataPtr_0809ECB4
gDataPtr_0809ECB4:
    .incbin "baserom.gba", 0x9ECB4, 0x70
    .global gDataPtr_0809ED24
gDataPtr_0809ED24:
    .incbin "baserom.gba", 0x9ED24, 0x54
    .global gDataPtr_0809ED78
gDataPtr_0809ED78:
    .incbin "baserom.gba", 0x9ED78, 0x74
    .global gDataPtr_0809EDEC
gDataPtr_0809EDEC:
    .incbin "baserom.gba", 0x9EDEC, 0x54
    .global gDataPtr_0809EE40
gDataPtr_0809EE40:
    .incbin "baserom.gba", 0x9EE40, 0x48
    .global gDataPtr_0809EE88
gDataPtr_0809EE88:
    .incbin "baserom.gba", 0x9EE88, 0x54
    .global gDataPtr_0809EEDC
gDataPtr_0809EEDC:
    .incbin "baserom.gba", 0x9EEDC, 0x4C
    .global gDataPtr_0809EF28
gDataPtr_0809EF28:
    .incbin "baserom.gba", 0x9EF28, 0x64
    .global gDataPtr_0809EF8C
gDataPtr_0809EF8C:
    .incbin "baserom.gba", 0x9EF8C, 0x4E
    .global gDataPtr_0809EFDA
gDataPtr_0809EFDA:
    .incbin "baserom.gba", 0x9EFDA, 0x22
    .global gDataPtr_0809EFFC
gDataPtr_0809EFFC:
    .incbin "baserom.gba", 0x9EFFC, 0x38
    .global gDataPtr_0809F034
gDataPtr_0809F034:
    .incbin "baserom.gba", 0x9F034, 0x90
    .global gDataPtr_0809F0C4
gDataPtr_0809F0C4:
    .incbin "baserom.gba", 0x9F0C4, 0x54
    .global gDataPtr_0809F118
gDataPtr_0809F118:
    .incbin "baserom.gba", 0x9F118, 0x8C
    .global gDataPtr_0809F1A4
gDataPtr_0809F1A4:
    .incbin "baserom.gba", 0x9F1A4, 0x48
    .global gDataPtr_0809F1EC
gDataPtr_0809F1EC:
    .incbin "baserom.gba", 0x9F1EC, 0xC
    .global gDataPtr_0809F1F8
gDataPtr_0809F1F8:
    .incbin "baserom.gba", 0x9F1F8, 0x54
    .global gDataPtr_0809F24C
gDataPtr_0809F24C:
    .incbin "baserom.gba", 0x9F24C, 0x50
    .global gDataPtr_0809F29C
gDataPtr_0809F29C:
    .incbin "baserom.gba", 0x9F29C, 0x58
    .global gDataPtr_0809F2F4
gDataPtr_0809F2F4:
    .incbin "baserom.gba", 0x9F2F4, 0x48
    .global gDataPtr_0809F33C
gDataPtr_0809F33C:
    .incbin "baserom.gba", 0x9F33C, 0x50
    .global gDataPtr_0809F38C
gDataPtr_0809F38C:
    .incbin "baserom.gba", 0x9F38C, 0x4C
    .global gDataPtr_0809F3D8
gDataPtr_0809F3D8:
    .incbin "baserom.gba", 0x9F3D8, 0x3C
    .global gDataPtr_0809F414
gDataPtr_0809F414:
    .incbin "baserom.gba", 0x9F414, 0x5C
    .global gDataPtr_0809F470
gDataPtr_0809F470:
    .incbin "baserom.gba", 0x9F470, 0x6C
    .global gDataPtr_0809F4DC
gDataPtr_0809F4DC:
    .incbin "baserom.gba", 0x9F4DC, 0x5C
    .global gDataPtr_0809F538
gDataPtr_0809F538:
    .incbin "baserom.gba", 0x9F538, 0x70
    .global gDataPtr_0809F5A8
gDataPtr_0809F5A8:
    .incbin "baserom.gba", 0x9F5A8, 0x5C
    .global gDataPtr_0809F604
gDataPtr_0809F604:
    .incbin "baserom.gba", 0x9F604, 0x48
    .global gDataPtr_0809F64C
gDataPtr_0809F64C:
    .incbin "baserom.gba", 0x9F64C, 0x44
    .global gDataPtr_0809F690
gDataPtr_0809F690:
    .incbin "baserom.gba", 0x9F690, 0x38
    .global gDataPtr_0809F6C8
gDataPtr_0809F6C8:
    .incbin "baserom.gba", 0x9F6C8, 0x2C
    .global gDataPtr_0809F6F4
gDataPtr_0809F6F4:
    .incbin "baserom.gba", 0x9F6F4, 0x48
    .global gDataPtr_0809F73C
gDataPtr_0809F73C:
    .incbin "baserom.gba", 0x9F73C, 0x74
    .global gDataPtr_0809F7B0
gDataPtr_0809F7B0:
    .incbin "baserom.gba", 0x9F7B0, 0x40
    .global gDataPtr_0809F7F0
gDataPtr_0809F7F0:
    .incbin "baserom.gba", 0x9F7F0, 0x44
    .global gDataPtr_0809F834
gDataPtr_0809F834:
    .incbin "baserom.gba", 0x9F834, 0x2C
    .global gDataPtr_0809F860
gDataPtr_0809F860:
    .incbin "baserom.gba", 0x9F860, 0x4C
    .global gDataPtr_0809F8AC
gDataPtr_0809F8AC:
    .incbin "baserom.gba", 0x9F8AC, 0x50
    .global gDataPtr_0809F8FC
gDataPtr_0809F8FC:
    .incbin "baserom.gba", 0x9F8FC, 0x60
    .global gDataPtr_0809F95C
gDataPtr_0809F95C:
    .incbin "baserom.gba", 0x9F95C, 0x44
    .global gDataPtr_0809F9A0
gDataPtr_0809F9A0:
    .incbin "baserom.gba", 0x9F9A0, 0x3C
    .global gDataPtr_0809F9DC
gDataPtr_0809F9DC:
    .incbin "baserom.gba", 0x9F9DC, 0x1A
    .global gDataPtr_0809F9F6
gDataPtr_0809F9F6:
    .incbin "baserom.gba", 0x9F9F6, 0x1E
    .global gDataPtr_0809FA14
gDataPtr_0809FA14:
    .incbin "baserom.gba", 0x9FA14, 0x24
    .global gDataPtr_0809FA38
gDataPtr_0809FA38:
    .incbin "baserom.gba", 0x9FA38, 0x2C
    .global gDataPtr_0809FA64
gDataPtr_0809FA64:
    .incbin "baserom.gba", 0x9FA64, 0x38
    .global gDataPtr_0809FA9C
gDataPtr_0809FA9C:
    .incbin "baserom.gba", 0x9FA9C, 0x3C
    .global gDataPtr_0809FAD8
gDataPtr_0809FAD8:
    .incbin "baserom.gba", 0x9FAD8, 0x1A
    .global gDataPtr_0809FAF2
gDataPtr_0809FAF2:
    .incbin "baserom.gba", 0x9FAF2, 0x26
    .global gDataPtr_0809FB18
gDataPtr_0809FB18:
    .incbin "baserom.gba", 0x9FB18, 0x68
    .global gDataPtr_0809FB80
gDataPtr_0809FB80:
    .incbin "baserom.gba", 0x9FB80, 0x74
    .global gDataPtr_0809FBF4
gDataPtr_0809FBF4:
    .incbin "baserom.gba", 0x9FBF4, 0x4
    .global gDataPtr_0809FBF8
gDataPtr_0809FBF8:
    .incbin "baserom.gba", 0x9FBF8, 0x4
    .global gDataPtr_0809FBFC
gDataPtr_0809FBFC:
    .incbin "baserom.gba", 0x9FBFC, 0xC
    .global gDataPtr_0809FC08
gDataPtr_0809FC08:
    .incbin "baserom.gba", 0x9FC08, 0x44
    .global gDataPtr_0809FC4C
gDataPtr_0809FC4C:
    .incbin "baserom.gba", 0x9FC4C, 0x34
    .global gDataPtr_0809FC80
gDataPtr_0809FC80:
    .incbin "baserom.gba", 0x9FC80, 0x60
    .global gDataPtr_0809FCE0
gDataPtr_0809FCE0:
    .incbin "baserom.gba", 0x9FCE0, 0x44
    .global gDataPtr_0809FD24
gDataPtr_0809FD24:
    .incbin "baserom.gba", 0x9FD24, 0x64
    .global gDataPtr_0809FD88
gDataPtr_0809FD88:
    .incbin "baserom.gba", 0x9FD88, 0x62
    .global gDataPtr_0809FDEA
gDataPtr_0809FDEA:
    .incbin "baserom.gba", 0x9FDEA, 0x8
    .global gDataPtr_0809FDF2
gDataPtr_0809FDF2:
    .incbin "baserom.gba", 0x9FDF2, 0xA
    .global gDataPtr_0809FDFC
gDataPtr_0809FDFC:
    .incbin "baserom.gba", 0x9FDFC, 0x58
    .global gDataPtr_0809FE54
gDataPtr_0809FE54:
    .incbin "baserom.gba", 0x9FE54, 0x58
    .global gDataPtr_0809FEAC
gDataPtr_0809FEAC:
    .incbin "baserom.gba", 0x9FEAC, 0x40
    .global gDataPtr_0809FEEC
gDataPtr_0809FEEC:
    .incbin "baserom.gba", 0x9FEEC, 0xC
    .global gDataPtr_0809FEF8
gDataPtr_0809FEF8:
    .incbin "baserom.gba", 0x9FEF8, 0x14
    .global gDataPtr_0809FF0C
gDataPtr_0809FF0C:
    .incbin "baserom.gba", 0x9FF0C, 0x34
    .global gDataPtr_0809FF40
gDataPtr_0809FF40:
    .incbin "baserom.gba", 0x9FF40, 0x70
    .global gDataPtr_0809FFB0
gDataPtr_0809FFB0:
    .incbin "baserom.gba", 0x9FFB0, 0x68
    .global gDataPtr_080A0018
gDataPtr_080A0018:
    .incbin "baserom.gba", 0xA0018, 0x54
    .global gDataPtr_080A006C
gDataPtr_080A006C:
    .incbin "baserom.gba", 0xA006C, 0x48
    .global gDataPtr_080A00B4
gDataPtr_080A00B4:
    .incbin "baserom.gba", 0xA00B4, 0x40
    .global gDataPtr_080A00F4
gDataPtr_080A00F4:
    .incbin "baserom.gba", 0xA00F4, 0x4
    .global gDataPtr_080A00F8
gDataPtr_080A00F8:
    .incbin "baserom.gba", 0xA00F8, 0xA
    .global gDataPtr_080A0102
gDataPtr_080A0102:
    .incbin "baserom.gba", 0xA0102, 0x1A
    .global gDataPtr_080A011C
gDataPtr_080A011C:
    .incbin "baserom.gba", 0xA011C, 0x84
    .global gDataPtr_080A01A0
gDataPtr_080A01A0:
    .incbin "baserom.gba", 0xA01A0, 0x58
    .global gDataPtr_080A01F8
gDataPtr_080A01F8:
    .incbin "baserom.gba", 0xA01F8, 0x58
    .global gDataPtr_080A0250
gDataPtr_080A0250:
    .incbin "baserom.gba", 0xA0250, 0x60
    .global gDataPtr_080A02B0
gDataPtr_080A02B0:
    .incbin "baserom.gba", 0xA02B0, 0x3E
    .global gDataPtr_080A02EE
gDataPtr_080A02EE:
    .incbin "baserom.gba", 0xA02EE, 0x1E
    .global gDataPtr_080A030C
gDataPtr_080A030C:
    .incbin "baserom.gba", 0xA030C, 0x64
    .global gDataPtr_080A0370
gDataPtr_080A0370:
    .incbin "baserom.gba", 0xA0370, 0x68
    .global gDataPtr_080A03D8
gDataPtr_080A03D8:
    .incbin "baserom.gba", 0xA03D8, 0x22
    .global gDataPtr_080A03FA
gDataPtr_080A03FA:
    .incbin "baserom.gba", 0xA03FA, 0x6
    .global gDataPtr_080A0400
gDataPtr_080A0400:
    .incbin "baserom.gba", 0xA0400, 0x24
    .global gDataPtr_080A0424
gDataPtr_080A0424:
    .incbin "baserom.gba", 0xA0424, 0x60
    .global gDataPtr_080A0484
gDataPtr_080A0484:
    .incbin "baserom.gba", 0xA0484, 0x64
    .global gDataPtr_080A04E8
gDataPtr_080A04E8:
    .incbin "baserom.gba", 0xA04E8, 0x16
    .global gDataPtr_080A04FE
gDataPtr_080A04FE:
    .incbin "baserom.gba", 0xA04FE, 0x8
    .global gDataPtr_080A0506
gDataPtr_080A0506:
    .incbin "baserom.gba", 0xA0506, 0x12
    .global gDataPtr_080A0518
gDataPtr_080A0518:
    .incbin "baserom.gba", 0xA0518, 0x40
    .global gDataPtr_080A0558
gDataPtr_080A0558:
    .incbin "baserom.gba", 0xA0558, 0x50
    .global gDataPtr_080A05A8
gDataPtr_080A05A8:
    .incbin "baserom.gba", 0xA05A8, 0x54
    .global gDataPtr_080A05FC
gDataPtr_080A05FC:
    .incbin "baserom.gba", 0xA05FC, 0x4
    .global gDataPtr_080A0600
gDataPtr_080A0600:
    .incbin "baserom.gba", 0xA0600, 0x2
    .global gDataPtr_080A0602
gDataPtr_080A0602:
    .incbin "baserom.gba", 0xA0602, 0x36
    .global gDataPtr_080A0638
gDataPtr_080A0638:
    .incbin "baserom.gba", 0xA0638, 0x58
    .global gDataPtr_080A0690
gDataPtr_080A0690:
    .incbin "baserom.gba", 0xA0690, 0x70
    .global gDataPtr_080A0700
gDataPtr_080A0700:
    .incbin "baserom.gba", 0xA0700, 0x2
    .global gDataPtr_080A0702
gDataPtr_080A0702:
    .incbin "baserom.gba", 0xA0702, 0xA
    .global gDataPtr_080A070C
gDataPtr_080A070C:
    .incbin "baserom.gba", 0xA070C, 0x50
    .global gDataPtr_080A075C
gDataPtr_080A075C:
    .incbin "baserom.gba", 0xA075C, 0x40
    .global gDataPtr_080A079C
gDataPtr_080A079C:
    .incbin "baserom.gba", 0xA079C, 0x40
    .global gDataPtr_080A07DC
gDataPtr_080A07DC:
    .incbin "baserom.gba", 0xA07DC, 0x28
    .global gDataPtr_080A0804
gDataPtr_080A0804:
    .incbin "baserom.gba", 0xA0804, 0x4
    .global gDataPtr_080A0808
gDataPtr_080A0808:
    .incbin "baserom.gba", 0xA0808, 0x34
    .global gDataPtr_080A083C
gDataPtr_080A083C:
    .incbin "baserom.gba", 0xA083C, 0x4C
    .global gDataPtr_080A0888
gDataPtr_080A0888:
    .incbin "baserom.gba", 0xA0888, 0x48
    .global gDataPtr_080A08D0
gDataPtr_080A08D0:
    .incbin "baserom.gba", 0xA08D0, 0x36
    .global gDataPtr_080A0906
gDataPtr_080A0906:
    .incbin "baserom.gba", 0xA0906, 0x32
    .global gDataPtr_080A0938
gDataPtr_080A0938:
    .incbin "baserom.gba", 0xA0938, 0x6C
    .global gDataPtr_080A09A4
gDataPtr_080A09A4:
    .incbin "baserom.gba", 0xA09A4, 0x24
    .global gDataPtr_080A09C8
gDataPtr_080A09C8:
    .incbin "baserom.gba", 0xA09C8, 0x2C
    .global gDataPtr_080A09F4
gDataPtr_080A09F4:
    .incbin "baserom.gba", 0xA09F4, 0x6
    .global gDataPtr_080A09FA
gDataPtr_080A09FA:
    .incbin "baserom.gba", 0xA09FA, 0xE
    .global gDataPtr_080A0A08
gDataPtr_080A0A08:
    .incbin "baserom.gba", 0xA0A08, 0x2
    .global gDataPtr_080A0A0A
gDataPtr_080A0A0A:
    .incbin "baserom.gba", 0xA0A0A, 0x4A
    .global gDataPtr_080A0A54
gDataPtr_080A0A54:
    .incbin "baserom.gba", 0xA0A54, 0x50
    .global gDataPtr_080A0AA4
gDataPtr_080A0AA4:
    .incbin "baserom.gba", 0xA0AA4, 0x28
    .global gDataPtr_080A0ACC
gDataPtr_080A0ACC:
    .incbin "baserom.gba", 0xA0ACC, 0x3C
    .global gDataPtr_080A0B08
gDataPtr_080A0B08:
    .incbin "baserom.gba", 0xA0B08, 0x4
    .global gDataPtr_080A0B0C
gDataPtr_080A0B0C:
    .incbin "baserom.gba", 0xA0B0C, 0x24
    .global gDataPtr_080A0B30
gDataPtr_080A0B30:
    .incbin "baserom.gba", 0xA0B30, 0x48
    .global gDataPtr_080A0B78
gDataPtr_080A0B78:
    .incbin "baserom.gba", 0xA0B78, 0x64
    .global gDataPtr_080A0BDC
gDataPtr_080A0BDC:
    .incbin "baserom.gba", 0xA0BDC, 0x28
    .global gDataPtr_080A0C04
gDataPtr_080A0C04:
    .incbin "baserom.gba", 0xA0C04, 0xA
    .global gDataPtr_080A0C0E
gDataPtr_080A0C0E:
    .incbin "baserom.gba", 0xA0C0E, 0x4
    .global gDataPtr_080A0C12
gDataPtr_080A0C12:
    .incbin "baserom.gba", 0xA0C12, 0x12
    .global gDataPtr_080A0C24
gDataPtr_080A0C24:
    .incbin "baserom.gba", 0xA0C24, 0x30
    .global gDataPtr_080A0C54
gDataPtr_080A0C54:
    .incbin "baserom.gba", 0xA0C54, 0x64
    .global gDataPtr_080A0CB8
gDataPtr_080A0CB8:
    .incbin "baserom.gba", 0xA0CB8, 0x3A
    .global gDataPtr_080A0CF2
gDataPtr_080A0CF2:
    .incbin "baserom.gba", 0xA0CF2, 0x14
    .global gDataPtr_080A0D06
gDataPtr_080A0D06:
    .incbin "baserom.gba", 0xA0D06, 0x8
    .global gDataPtr_080A0D0E
gDataPtr_080A0D0E:
    .incbin "baserom.gba", 0xA0D0E, 0x2
    .global gDataPtr_080A0D10
gDataPtr_080A0D10:
    .incbin "baserom.gba", 0xA0D10, 0x8
    .global gDataPtr_080A0D18
gDataPtr_080A0D18:
    .incbin "baserom.gba", 0xA0D18, 0x4C
    .global gDataPtr_080A0D64
gDataPtr_080A0D64:
    .incbin "baserom.gba", 0xA0D64, 0x4C
    .global gDataPtr_080A0DB0
gDataPtr_080A0DB0:
    .incbin "baserom.gba", 0xA0DB0, 0x54
    .global gDataPtr_080A0E04
gDataPtr_080A0E04:
    .incbin "baserom.gba", 0xA0E04, 0x6
    .global gDataPtr_080A0E0A
gDataPtr_080A0E0A:
    .incbin "baserom.gba", 0xA0E0A, 0x8
    .global gDataPtr_080A0E12
gDataPtr_080A0E12:
    .incbin "baserom.gba", 0xA0E12, 0x42
    .global gDataPtr_080A0E54
gDataPtr_080A0E54:
    .incbin "baserom.gba", 0xA0E54, 0x50
    .global gDataPtr_080A0EA4
gDataPtr_080A0EA4:
    .incbin "baserom.gba", 0xA0EA4, 0x38
    .global gDataPtr_080A0EDC
gDataPtr_080A0EDC:
    .incbin "baserom.gba", 0xA0EDC, 0x32
    .global gDataPtr_080A0F0E
gDataPtr_080A0F0E:
    .incbin "baserom.gba", 0xA0F0E, 0x6
    .global gDataPtr_080A0F14
gDataPtr_080A0F14:
    .incbin "baserom.gba", 0xA0F14, 0x20
    .global gDataPtr_080A0F34
gDataPtr_080A0F34:
    .incbin "baserom.gba", 0xA0F34, 0x40
    .global gDataPtr_080A0F74
gDataPtr_080A0F74:
    .incbin "baserom.gba", 0xA0F74, 0x74
    .global gDataPtr_080A0FE8
gDataPtr_080A0FE8:
    .incbin "baserom.gba", 0xA0FE8, 0x24
    .global gDataPtr_080A100C
gDataPtr_080A100C:
    .incbin "baserom.gba", 0xA100C, 0x6
    .global gDataPtr_080A1012
gDataPtr_080A1012:
    .incbin "baserom.gba", 0xA1012, 0x4
    .global gDataPtr_080A1016
gDataPtr_080A1016:
    .incbin "baserom.gba", 0xA1016, 0x2
    .global gDataPtr_080A1018
gDataPtr_080A1018:
    .incbin "baserom.gba", 0xA1018, 0x64
    .global gDataPtr_080A107C
gDataPtr_080A107C:
    .incbin "baserom.gba", 0xA107C, 0x3C
    .global gDataPtr_080A10B8
gDataPtr_080A10B8:
    .incbin "baserom.gba", 0xA10B8, 0x62
    .global gDataPtr_080A111A
gDataPtr_080A111A:
    .incbin "baserom.gba", 0xA111A, 0x2
    .global gDataPtr_080A111C
gDataPtr_080A111C:
    .incbin "baserom.gba", 0xA111C, 0x5C
    .global gDataPtr_080A1178
gDataPtr_080A1178:
    .incbin "baserom.gba", 0xA1178, 0x48
    .global gDataPtr_080A11C0
gDataPtr_080A11C0:
    .incbin "baserom.gba", 0xA11C0, 0x50
    .global gDataPtr_080A1210
gDataPtr_080A1210:
    .incbin "baserom.gba", 0xA1210, 0x88
    .global gDataPtr_080A1298
gDataPtr_080A1298:
    .incbin "baserom.gba", 0xA1298, 0x3C
    .global gDataPtr_080A12D4
gDataPtr_080A12D4:
    .incbin "baserom.gba", 0xA12D4, 0x64
    .global gDataPtr_080A1338
gDataPtr_080A1338:
    .incbin "baserom.gba", 0xA1338, 0x54
    .global gDataPtr_080A138C
gDataPtr_080A138C:
    .incbin "baserom.gba", 0xA138C, 0x74
    .global gDataPtr_080A1400
gDataPtr_080A1400:
    .incbin "baserom.gba", 0xA1400, 0x50
    .global gDataPtr_080A1450
gDataPtr_080A1450:
    .incbin "baserom.gba", 0xA1450, 0x6C
    .global gDataPtr_080A14BC
gDataPtr_080A14BC:
    .incbin "baserom.gba", 0xA14BC, 0x60
    .global gDataPtr_080A151C
gDataPtr_080A151C:
    .incbin "baserom.gba", 0xA151C, 0x58
    .global gDataPtr_080A1574
gDataPtr_080A1574:
    .incbin "baserom.gba", 0xA1574, 0x30
    .global gDataPtr_080A15A4
gDataPtr_080A15A4:
    .incbin "baserom.gba", 0xA15A4, 0x4C
    .global gDataPtr_080A15F0
gDataPtr_080A15F0:
    .incbin "baserom.gba", 0xA15F0, 0x34
    .global gDataPtr_080A1624
gDataPtr_080A1624:
    .incbin "baserom.gba", 0xA1624, 0x98
    .global gDataPtr_080A16BC
gDataPtr_080A16BC:
    .incbin "baserom.gba", 0xA16BC, 0x60
    .global gDataPtr_080A171C
gDataPtr_080A171C:
    .incbin "baserom.gba", 0xA171C, 0x16
    .global gDataPtr_080A1732
gDataPtr_080A1732:
    .incbin "baserom.gba", 0xA1732, 0xE
    .global gDataPtr_080A1740
gDataPtr_080A1740:
    .incbin "baserom.gba", 0xA1740, 0x30
    .global gDataPtr_080A1770
gDataPtr_080A1770:
    .incbin "baserom.gba", 0xA1770, 0x2C
    .global gDataPtr_080A179C
gDataPtr_080A179C:
    .incbin "baserom.gba", 0xA179C, 0x30
    .global gDataPtr_080A17CC
gDataPtr_080A17CC:
    .incbin "baserom.gba", 0xA17CC, 0x4C
    .global gDataPtr_080A1818
gDataPtr_080A1818:
    .incbin "baserom.gba", 0xA1818, 0x5C
    .global gDataPtr_080A1874
gDataPtr_080A1874:
    .incbin "baserom.gba", 0xA1874, 0x54
    .global gDataPtr_080A18C8
gDataPtr_080A18C8:
    .incbin "baserom.gba", 0xA18C8, 0x38
    .global gDataPtr_080A1900
gDataPtr_080A1900:
    .incbin "baserom.gba", 0xA1900, 0x24
    .global gDataPtr_080A1924
gDataPtr_080A1924:
    .incbin "baserom.gba", 0xA1924, 0x68
    .global gDataPtr_080A198C
gDataPtr_080A198C:
    .incbin "baserom.gba", 0xA198C, 0x7C
    .global gDataPtr_080A1A08
gDataPtr_080A1A08:
    .incbin "baserom.gba", 0xA1A08, 0x14
    .global gDataPtr_080A1A1C
gDataPtr_080A1A1C:
    .incbin "baserom.gba", 0xA1A1C, 0x48
    .global gDataPtr_080A1A64
gDataPtr_080A1A64:
    .incbin "baserom.gba", 0xA1A64, 0x54
    .global gDataPtr_080A1AB8
gDataPtr_080A1AB8:
    .incbin "baserom.gba", 0xA1AB8, 0x5C
    .global gDataPtr_080A1B14
gDataPtr_080A1B14:
    .incbin "baserom.gba", 0xA1B14, 0x20
    .global gDataPtr_080A1B34
gDataPtr_080A1B34:
    .incbin "baserom.gba", 0xA1B34, 0x40
    .global gDataPtr_080A1B74
gDataPtr_080A1B74:
    .incbin "baserom.gba", 0xA1B74, 0x54
    .global gDataPtr_080A1BC8
gDataPtr_080A1BC8:
    .incbin "baserom.gba", 0xA1BC8, 0x54
    .global gDataPtr_080A1C1C
gDataPtr_080A1C1C:
    .incbin "baserom.gba", 0xA1C1C, 0x54
    .global gDataPtr_080A1C70
gDataPtr_080A1C70:
    .incbin "baserom.gba", 0xA1C70, 0x58
    .global gDataPtr_080A1CC8
gDataPtr_080A1CC8:
    .incbin "baserom.gba", 0xA1CC8, 0x42
    .global gDataPtr_080A1D0A
gDataPtr_080A1D0A:
    .incbin "baserom.gba", 0xA1D0A, 0x10
    .global gDataPtr_080A1D1A
gDataPtr_080A1D1A:
    .incbin "baserom.gba", 0xA1D1A, 0x3A
    .global gDataPtr_080A1D54
gDataPtr_080A1D54:
    .incbin "baserom.gba", 0xA1D54, 0xA4
    .global gDataPtr_080A1DF8
gDataPtr_080A1DF8:
    .incbin "baserom.gba", 0xA1DF8, 0x58
    .global gDataPtr_080A1E50
gDataPtr_080A1E50:
    .incbin "baserom.gba", 0xA1E50, 0x78
    .global gDataPtr_080A1EC8
gDataPtr_080A1EC8:
    .incbin "baserom.gba", 0xA1EC8, 0x64
    .global gDataPtr_080A1F2C
gDataPtr_080A1F2C:
    .incbin "baserom.gba", 0xA1F2C, 0x54
    .global gDataPtr_080A1F80
gDataPtr_080A1F80:
    .incbin "baserom.gba", 0xA1F80, 0x60
    .global gDataPtr_080A1FE0
gDataPtr_080A1FE0:
    .incbin "baserom.gba", 0xA1FE0, 0x2C
    .global gDataPtr_080A200C
gDataPtr_080A200C:
    .incbin "baserom.gba", 0xA200C, 0x30
    .global gDataPtr_080A203C
gDataPtr_080A203C:
    .incbin "baserom.gba", 0xA203C, 0x60
    .global gDataPtr_080A209C
gDataPtr_080A209C:
    .incbin "baserom.gba", 0xA209C, 0x64
    .global gDataPtr_080A2100
gDataPtr_080A2100:
    .incbin "baserom.gba", 0xA2100, 0x48
    .global gDataPtr_080A2148
gDataPtr_080A2148:
    .incbin "baserom.gba", 0xA2148, 0x68
    .global gDataPtr_080A21B0
gDataPtr_080A21B0:
    .incbin "baserom.gba", 0xA21B0, 0x40
    .global gDataPtr_080A21F0
gDataPtr_080A21F0:
    .incbin "baserom.gba", 0xA21F0, 0x5C
    .global gDataPtr_080A224C
gDataPtr_080A224C:
    .incbin "baserom.gba", 0xA224C, 0x64
    .global gDataPtr_080A22B0
gDataPtr_080A22B0:
    .incbin "baserom.gba", 0xA22B0, 0x7C
    .global gDataPtr_080A232C
gDataPtr_080A232C:
    .incbin "baserom.gba", 0xA232C, 0x50
    .global gDataPtr_080A237C
gDataPtr_080A237C:
    .incbin "baserom.gba", 0xA237C, 0x70
    .global gDataPtr_080A23EC
gDataPtr_080A23EC:
    .incbin "baserom.gba", 0xA23EC, 0x5C
    .global gDataPtr_080A2448
gDataPtr_080A2448:
    .incbin "baserom.gba", 0xA2448, 0x50
    .global gDataPtr_080A2498
gDataPtr_080A2498:
    .incbin "baserom.gba", 0xA2498, 0x70
    .global gDataPtr_080A2508
gDataPtr_080A2508:
    .incbin "baserom.gba", 0xA2508, 0x34
    .global gDataPtr_080A253C
gDataPtr_080A253C:
    .incbin "baserom.gba", 0xA253C, 0x34
    .global gDataPtr_080A2570
gDataPtr_080A2570:
    .incbin "baserom.gba", 0xA2570, 0x6C
    .global gDataPtr_080A25DC
gDataPtr_080A25DC:
    .incbin "baserom.gba", 0xA25DC, 0x5C
    .global gDataPtr_080A2638
gDataPtr_080A2638:
    .incbin "baserom.gba", 0xA2638, 0x50
    .global gDataPtr_080A2688
gDataPtr_080A2688:
    .incbin "baserom.gba", 0xA2688, 0x40
    .global gDataPtr_080A26C8
gDataPtr_080A26C8:
    .incbin "baserom.gba", 0xA26C8, 0x8C
    .global gDataPtr_080A2754
gDataPtr_080A2754:
    .incbin "baserom.gba", 0xA2754, 0x30
    .global gDataPtr_080A2784
gDataPtr_080A2784:
    .incbin "baserom.gba", 0xA2784, 0x74
    .global gDataPtr_080A27F8
gDataPtr_080A27F8:
    .incbin "baserom.gba", 0xA27F8, 0x6C
    .global gDataPtr_080A2864
gDataPtr_080A2864:
    .incbin "baserom.gba", 0xA2864, 0x80
    .global gDataPtr_080A28E4
gDataPtr_080A28E4:
    .incbin "baserom.gba", 0xA28E4, 0x54
    .global gDataPtr_080A2938
gDataPtr_080A2938:
    .incbin "baserom.gba", 0xA2938, 0x4
    .global gDataPtr_080A293C
gDataPtr_080A293C:
    .incbin "baserom.gba", 0xA293C, 0x2C
    .global gDataPtr_080A2968
gDataPtr_080A2968:
    .incbin "baserom.gba", 0xA2968, 0x48
    .global gDataPtr_080A29B0
gDataPtr_080A29B0:
    .incbin "baserom.gba", 0xA29B0, 0x34
    .global gDataPtr_080A29E4
gDataPtr_080A29E4:
    .incbin "baserom.gba", 0xA29E4, 0x34
    .global gDataPtr_080A2A18
gDataPtr_080A2A18:
    .incbin "baserom.gba", 0xA2A18, 0x8C
    .global gDataPtr_080A2AA4
gDataPtr_080A2AA4:
    .incbin "baserom.gba", 0xA2AA4, 0x50
    .global gDataPtr_080A2AF4
gDataPtr_080A2AF4:
    .incbin "baserom.gba", 0xA2AF4, 0x94
    .global gDataPtr_080A2B88
gDataPtr_080A2B88:
    .incbin "baserom.gba", 0xA2B88, 0x4C
    .global gDataPtr_080A2BD4
gDataPtr_080A2BD4:
    .incbin "baserom.gba", 0xA2BD4, 0x4C
    .global gDataPtr_080A2C20
gDataPtr_080A2C20:
    .incbin "baserom.gba", 0xA2C20, 0x30
    .global gDataPtr_080A2C50
gDataPtr_080A2C50:
    .incbin "baserom.gba", 0xA2C50, 0x48
    .global gDataPtr_080A2C98
gDataPtr_080A2C98:
    .incbin "baserom.gba", 0xA2C98, 0x20
    .global gDataPtr_080A2CB8
gDataPtr_080A2CB8:
    .incbin "baserom.gba", 0xA2CB8, 0x1C
    .global gDataPtr_080A2CD4
gDataPtr_080A2CD4:
    .incbin "baserom.gba", 0xA2CD4, 0x24
    .global gDataPtr_080A2CF8
gDataPtr_080A2CF8:
    .incbin "baserom.gba", 0xA2CF8, 0x30
    .global gDataPtr_080A2D28
gDataPtr_080A2D28:
    .incbin "baserom.gba", 0xA2D28, 0x3C
    .global gDataPtr_080A2D64
gDataPtr_080A2D64:
    .incbin "baserom.gba", 0xA2D64, 0x28
    .global gDataPtr_080A2D8C
gDataPtr_080A2D8C:
    .incbin "baserom.gba", 0xA2D8C, 0x6C
    .global gDataPtr_080A2DF8
gDataPtr_080A2DF8:
    .incbin "baserom.gba", 0xA2DF8, 0x64
    .global gDataPtr_080A2E5C
gDataPtr_080A2E5C:
    .incbin "baserom.gba", 0xA2E5C, 0x54
    .global gDataPtr_080A2EB0
gDataPtr_080A2EB0:
    .incbin "baserom.gba", 0xA2EB0, 0x84
    .global gDataPtr_080A2F34
gDataPtr_080A2F34:
    .incbin "baserom.gba", 0xA2F34, 0x84
    .global gDataPtr_080A2FB8
gDataPtr_080A2FB8:
    .incbin "baserom.gba", 0xA2FB8, 0x48
    .global gDataPtr_080A3000
gDataPtr_080A3000:
    .incbin "baserom.gba", 0xA3000, 0x80
    .global gDataPtr_080A3080
gDataPtr_080A3080:
    .incbin "baserom.gba", 0xA3080, 0x58
    .global gDataPtr_080A30D8
gDataPtr_080A30D8:
    .incbin "baserom.gba", 0xA30D8, 0x70
    .global gDataPtr_080A3148
gDataPtr_080A3148:
    .incbin "baserom.gba", 0xA3148, 0x54
    .global gDataPtr_080A319C
gDataPtr_080A319C:
    .incbin "baserom.gba", 0xA319C, 0x50
    .global gDataPtr_080A31EC
gDataPtr_080A31EC:
    .incbin "baserom.gba", 0xA31EC, 0x60
    .global gDataPtr_080A324C
gDataPtr_080A324C:
    .incbin "baserom.gba", 0xA324C, 0x50
    .global gDataPtr_080A329C
gDataPtr_080A329C:
    .incbin "baserom.gba", 0xA329C, 0x54
    .global gDataPtr_080A32F0
gDataPtr_080A32F0:
    .incbin "baserom.gba", 0xA32F0, 0x5C
    .global gDataPtr_080A334C
gDataPtr_080A334C:
    .incbin "baserom.gba", 0xA334C, 0x68
    .global gDataPtr_080A33B4
gDataPtr_080A33B4:
    .incbin "baserom.gba", 0xA33B4, 0x54
    .global gDataPtr_080A3408
gDataPtr_080A3408:
    .incbin "baserom.gba", 0xA3408, 0x70
    .global gDataPtr_080A3478
gDataPtr_080A3478:
    .incbin "baserom.gba", 0xA3478, 0x54
    .global gDataPtr_080A34CC
gDataPtr_080A34CC:
    .incbin "baserom.gba", 0xA34CC, 0x54
    .global gDataPtr_080A3520
gDataPtr_080A3520:
    .incbin "baserom.gba", 0xA3520, 0x50
    .global gDataPtr_080A3570
gDataPtr_080A3570:
    .incbin "baserom.gba", 0xA3570, 0x58
    .global gDataPtr_080A35C8
gDataPtr_080A35C8:
    .incbin "baserom.gba", 0xA35C8, 0x50
    .global gDataPtr_080A3618
gDataPtr_080A3618:
    .incbin "baserom.gba", 0xA3618, 0xA4
    .global gDataPtr_080A36BC
gDataPtr_080A36BC:
    .incbin "baserom.gba", 0xA36BC, 0x6C
    .global gDataPtr_080A3728
gDataPtr_080A3728:
    .incbin "baserom.gba", 0xA3728, 0x70
    .global gDataPtr_080A3798
gDataPtr_080A3798:
    .incbin "baserom.gba", 0xA3798, 0x58
    .global gDataPtr_080A37F0
gDataPtr_080A37F0:
    .incbin "baserom.gba", 0xA37F0, 0x8C
    .global gDataPtr_080A387C
gDataPtr_080A387C:
    .incbin "baserom.gba", 0xA387C, 0x64
    .global gDataPtr_080A38E0
gDataPtr_080A38E0:
    .incbin "baserom.gba", 0xA38E0, 0x34
    .global gDataPtr_080A3914
gDataPtr_080A3914:
    .incbin "baserom.gba", 0xA3914, 0x58
    .global gDataPtr_080A396C
gDataPtr_080A396C:
    .incbin "baserom.gba", 0xA396C, 0xA0
    .global gDataPtr_080A3A0C
gDataPtr_080A3A0C:
    .incbin "baserom.gba", 0xA3A0C, 0xC4
    .global gDataPtr_080A3AD0
gDataPtr_080A3AD0:
    .incbin "baserom.gba", 0xA3AD0, 0x84
    .global gDataPtr_080A3B54
gDataPtr_080A3B54:
    .incbin "baserom.gba", 0xA3B54, 0x48
    .global gDataPtr_080A3B9C
gDataPtr_080A3B9C:
    .incbin "baserom.gba", 0xA3B9C, 0x94
    .global gDataPtr_080A3C30
gDataPtr_080A3C30:
    .incbin "baserom.gba", 0xA3C30, 0xA0
    .global gDataPtr_080A3CD0
gDataPtr_080A3CD0:
    .incbin "baserom.gba", 0xA3CD0, 0x34
    .global gDataPtr_080A3D04
gDataPtr_080A3D04:
    .incbin "baserom.gba", 0xA3D04, 0x38
    .global gDataPtr_080A3D3C
gDataPtr_080A3D3C:
    .incbin "baserom.gba", 0xA3D3C, 0x54
    .global gDataPtr_080A3D90
gDataPtr_080A3D90:
    .incbin "baserom.gba", 0xA3D90, 0x5C
    .global gDataPtr_080A3DEC
gDataPtr_080A3DEC:
    .incbin "baserom.gba", 0xA3DEC, 0x78
    .global gDataPtr_080A3E64
gDataPtr_080A3E64:
    .incbin "baserom.gba", 0xA3E64, 0x78
    .global gDataPtr_080A3EDC
gDataPtr_080A3EDC:
    .incbin "baserom.gba", 0xA3EDC, 0x44
    .global gDataPtr_080A3F20
gDataPtr_080A3F20:
    .incbin "baserom.gba", 0xA3F20, 0x64
    .global gDataPtr_080A3F84
gDataPtr_080A3F84:
    .incbin "baserom.gba", 0xA3F84, 0x54
    .global gDataPtr_080A3FD8
gDataPtr_080A3FD8:
    .incbin "baserom.gba", 0xA3FD8, 0x40
    .global gDataPtr_080A4018
gDataPtr_080A4018:
    .incbin "baserom.gba", 0xA4018, 0x6C
    .global gDataPtr_080A4084
gDataPtr_080A4084:
    .incbin "baserom.gba", 0xA4084, 0x54
    .global gDataPtr_080A40D8
gDataPtr_080A40D8:
    .incbin "baserom.gba", 0xA40D8, 0x78
    .global gDataPtr_080A4150
gDataPtr_080A4150:
    .incbin "baserom.gba", 0xA4150, 0x94
    .global gDataPtr_080A41E4
gDataPtr_080A41E4:
    .incbin "baserom.gba", 0xA41E4, 0x50
    .global gDataPtr_080A4234
gDataPtr_080A4234:
    .incbin "baserom.gba", 0xA4234, 0x60
    .global gDataPtr_080A4294
gDataPtr_080A4294:
    .incbin "baserom.gba", 0xA4294, 0x6C
    .global gDataPtr_080A4300
gDataPtr_080A4300:
    .incbin "baserom.gba", 0xA4300, 0x80
    .global gDataPtr_080A4380
gDataPtr_080A4380:
    .incbin "baserom.gba", 0xA4380, 0x70
    .global gDataPtr_080A43F0
gDataPtr_080A43F0:
    .incbin "baserom.gba", 0xA43F0, 0x98
    .global gDataPtr_080A4488
gDataPtr_080A4488:
    .incbin "baserom.gba", 0xA4488, 0x30
    .global gDataPtr_080A44B8
gDataPtr_080A44B8:
    .incbin "baserom.gba", 0xA44B8, 0x50
    .global gDataPtr_080A4508
gDataPtr_080A4508:
    .incbin "baserom.gba", 0xA4508, 0x24
    .global gDataPtr_080A452C
gDataPtr_080A452C:
    .incbin "baserom.gba", 0xA452C, 0x74
    .global gDataPtr_080A45A0
gDataPtr_080A45A0:
    .incbin "baserom.gba", 0xA45A0, 0x54
    .global gDataPtr_080A45F4
gDataPtr_080A45F4:
    .incbin "baserom.gba", 0xA45F4, 0x64
    .global gDataPtr_080A4658
gDataPtr_080A4658:
    .incbin "baserom.gba", 0xA4658, 0x74
    .global gDataPtr_080A46CC
gDataPtr_080A46CC:
    .incbin "baserom.gba", 0xA46CC, 0x78
    .global gDataPtr_080A4744
gDataPtr_080A4744:
    .incbin "baserom.gba", 0xA4744, 0x6C
    .global gDataPtr_080A47B0
gDataPtr_080A47B0:
    .incbin "baserom.gba", 0xA47B0, 0x7C
    .global gDataPtr_080A482C
gDataPtr_080A482C:
    .incbin "baserom.gba", 0xA482C, 0x90
    .global gDataPtr_080A48BC
gDataPtr_080A48BC:
    .incbin "baserom.gba", 0xA48BC, 0x58
    .global gDataPtr_080A4914
gDataPtr_080A4914:
    .incbin "baserom.gba", 0xA4914, 0x6C
    .global gDataPtr_080A4980
gDataPtr_080A4980:
    .incbin "baserom.gba", 0xA4980, 0x5C
    .global gDataPtr_080A49DC
gDataPtr_080A49DC:
    .incbin "baserom.gba", 0xA49DC, 0x78
    .global gDataPtr_080A4A54
gDataPtr_080A4A54:
    .incbin "baserom.gba", 0xA4A54, 0x78
    .global gDataPtr_080A4ACC
gDataPtr_080A4ACC:
    .incbin "baserom.gba", 0xA4ACC, 0x74
    .global gDataPtr_080A4B40
gDataPtr_080A4B40:
    .incbin "baserom.gba", 0xA4B40, 0x4C
    .global gDataPtr_080A4B8C
gDataPtr_080A4B8C:
    .incbin "baserom.gba", 0xA4B8C, 0x50
    .global gDataPtr_080A4BDC
gDataPtr_080A4BDC:
    .incbin "baserom.gba", 0xA4BDC, 0x58
    .global gDataPtr_080A4C34
gDataPtr_080A4C34:
    .incbin "baserom.gba", 0xA4C34, 0x44
    .global gDataPtr_080A4C78
gDataPtr_080A4C78:
    .incbin "baserom.gba", 0xA4C78, 0x68
    .global gDataPtr_080A4CE0
gDataPtr_080A4CE0:
    .incbin "baserom.gba", 0xA4CE0, 0x98
    .global gDataPtr_080A4D78
gDataPtr_080A4D78:
    .incbin "baserom.gba", 0xA4D78, 0x54
    .global gDataPtr_080A4DCC
gDataPtr_080A4DCC:
    .incbin "baserom.gba", 0xA4DCC, 0x5C
    .global gDataPtr_080A4E28
gDataPtr_080A4E28:
    .incbin "baserom.gba", 0xA4E28, 0x44
    .global gDataPtr_080A4E6C
gDataPtr_080A4E6C:
    .incbin "baserom.gba", 0xA4E6C, 0x64
    .global gDataPtr_080A4ED0
gDataPtr_080A4ED0:
    .incbin "baserom.gba", 0xA4ED0, 0x50
    .global gDataPtr_080A4F20
gDataPtr_080A4F20:
    .incbin "baserom.gba", 0xA4F20, 0x4C
    .global gDataPtr_080A4F6C
gDataPtr_080A4F6C:
    .incbin "baserom.gba", 0xA4F6C, 0x58
    .global gDataPtr_080A4FC4
gDataPtr_080A4FC4:
    .incbin "baserom.gba", 0xA4FC4, 0x5C
    .global gDataPtr_080A5020
gDataPtr_080A5020:
    .incbin "baserom.gba", 0xA5020, 0x64
    .global gDataPtr_080A5084
gDataPtr_080A5084:
    .incbin "baserom.gba", 0xA5084, 0xD8
    .global gDataPtr_080A515C
gDataPtr_080A515C:
    .incbin "baserom.gba", 0xA515C, 0x50
    .global gDataPtr_080A51AC
gDataPtr_080A51AC:
    .incbin "baserom.gba", 0xA51AC, 0x84
    .global gDataPtr_080A5230
gDataPtr_080A5230:
    .incbin "baserom.gba", 0xA5230, 0x2C
    .global gDataPtr_080A525C
gDataPtr_080A525C:
    .incbin "baserom.gba", 0xA525C, 0x8C
    .global gDataPtr_080A52E8
gDataPtr_080A52E8:
    .incbin "baserom.gba", 0xA52E8, 0x8C
    .global gDataPtr_080A5374
gDataPtr_080A5374:
    .incbin "baserom.gba", 0xA5374, 0x78
    .global gDataPtr_080A53EC
gDataPtr_080A53EC:
    .incbin "baserom.gba", 0xA53EC, 0x74
    .global gDataPtr_080A5460
gDataPtr_080A5460:
    .incbin "baserom.gba", 0xA5460, 0x34
    .global gDataPtr_080A5494
gDataPtr_080A5494:
    .incbin "baserom.gba", 0xA5494, 0x4C
    .global gDataPtr_080A54E0
gDataPtr_080A54E0:
    .incbin "baserom.gba", 0xA54E0, 0x4C
    .global gDataPtr_080A552C
gDataPtr_080A552C:
    .incbin "baserom.gba", 0xA552C, 0x6C
    .global gDataPtr_080A5598
gDataPtr_080A5598:
    .incbin "baserom.gba", 0xA5598, 0x50
    .global gDataPtr_080A55E8
gDataPtr_080A55E8:
    .incbin "baserom.gba", 0xA55E8, 0x58
    .global gDataPtr_080A5640
gDataPtr_080A5640:
    .incbin "baserom.gba", 0xA5640, 0x4C
    .global gDataPtr_080A568C
gDataPtr_080A568C:
    .incbin "baserom.gba", 0xA568C, 0x50
    .global gDataPtr_080A56DC
gDataPtr_080A56DC:
    .incbin "baserom.gba", 0xA56DC, 0x58
    .global gDataPtr_080A5734
gDataPtr_080A5734:
    .incbin "baserom.gba", 0xA5734, 0x80
    .global gDataPtr_080A57B4
gDataPtr_080A57B4:
    .incbin "baserom.gba", 0xA57B4, 0x64
    .global gDataPtr_080A5818
gDataPtr_080A5818:
    .incbin "baserom.gba", 0xA5818, 0x40
    .global gDataPtr_080A5858
gDataPtr_080A5858:
    .incbin "baserom.gba", 0xA5858, 0x68
    .global gDataPtr_080A58C0
gDataPtr_080A58C0:
    .incbin "baserom.gba", 0xA58C0, 0x38
    .global gDataPtr_080A58F8
gDataPtr_080A58F8:
    .incbin "baserom.gba", 0xA58F8, 0x8C
    .global gDataPtr_080A5984
gDataPtr_080A5984:
    .incbin "baserom.gba", 0xA5984, 0x68
    .global gDataPtr_080A59EC
gDataPtr_080A59EC:
    .incbin "baserom.gba", 0xA59EC, 0x68
    .global gDataPtr_080A5A54
gDataPtr_080A5A54:
    .incbin "baserom.gba", 0xA5A54, 0x58
    .global gDataPtr_080A5AAC
gDataPtr_080A5AAC:
    .incbin "baserom.gba", 0xA5AAC, 0x94
    .global gDataPtr_080A5B40
gDataPtr_080A5B40:
    .incbin "baserom.gba", 0xA5B40, 0x4C
    .global gDataPtr_080A5B8C
gDataPtr_080A5B8C:
    .incbin "baserom.gba", 0xA5B8C, 0x30
    .global gDataPtr_080A5BBC
gDataPtr_080A5BBC:
    .incbin "baserom.gba", 0xA5BBC, 0x4C
    .global gDataPtr_080A5C08
gDataPtr_080A5C08:
    .incbin "baserom.gba", 0xA5C08, 0x54
    .global gDataPtr_080A5C5C
gDataPtr_080A5C5C:
    .incbin "baserom.gba", 0xA5C5C, 0x68
    .global gDataPtr_080A5CC4
gDataPtr_080A5CC4:
    .incbin "baserom.gba", 0xA5CC4, 0x48
    .global gDataPtr_080A5D0C
gDataPtr_080A5D0C:
    .incbin "baserom.gba", 0xA5D0C, 0x4C
    .global gDataPtr_080A5D58
gDataPtr_080A5D58:
    .incbin "baserom.gba", 0xA5D58, 0x68
    .global gDataPtr_080A5DC0
gDataPtr_080A5DC0:
    .incbin "baserom.gba", 0xA5DC0, 0x74
    .global gDataPtr_080A5E34
gDataPtr_080A5E34:
    .incbin "baserom.gba", 0xA5E34, 0x50
    .global gDataPtr_080A5E84
gDataPtr_080A5E84:
    .incbin "baserom.gba", 0xA5E84, 0x60
    .global gDataPtr_080A5EE4
gDataPtr_080A5EE4:
    .incbin "baserom.gba", 0xA5EE4, 0x80
    .global gDataPtr_080A5F64
gDataPtr_080A5F64:
    .incbin "baserom.gba", 0xA5F64, 0x54
    .global gDataPtr_080A5FB8
gDataPtr_080A5FB8:
    .incbin "baserom.gba", 0xA5FB8, 0x50
    .global gDataPtr_080A6008
gDataPtr_080A6008:
    .incbin "baserom.gba", 0xA6008, 0x60
    .global gDataPtr_080A6068
gDataPtr_080A6068:
    .incbin "baserom.gba", 0xA6068, 0x4C
    .global gDataPtr_080A60B4
gDataPtr_080A60B4:
    .incbin "baserom.gba", 0xA60B4, 0x58
    .global gDataPtr_080A610C
gDataPtr_080A610C:
    .incbin "baserom.gba", 0xA610C, 0x50
    .global gDataPtr_080A615C
gDataPtr_080A615C:
    .incbin "baserom.gba", 0xA615C, 0x30
    .global gDataPtr_080A618C
gDataPtr_080A618C:
    .incbin "baserom.gba", 0xA618C, 0x50
    .global gDataPtr_080A61DC
gDataPtr_080A61DC:
    .incbin "baserom.gba", 0xA61DC, 0x58
    .global gDataPtr_080A6234
gDataPtr_080A6234:
    .incbin "baserom.gba", 0xA6234, 0x50
    .global gDataPtr_080A6284
gDataPtr_080A6284:
    .incbin "baserom.gba", 0xA6284, 0x4C
    .global gDataPtr_080A62D0
gDataPtr_080A62D0:
    .incbin "baserom.gba", 0xA62D0, 0x54
    .global gDataPtr_080A6324
gDataPtr_080A6324:
    .incbin "baserom.gba", 0xA6324, 0x3C
    .global gDataPtr_080A6360
gDataPtr_080A6360:
    .incbin "baserom.gba", 0xA6360, 0x48
    .global gDataPtr_080A63A8
gDataPtr_080A63A8:
    .incbin "baserom.gba", 0xA63A8, 0x50
    .global gDataPtr_080A63F8
gDataPtr_080A63F8:
    .incbin "baserom.gba", 0xA63F8, 0x6C
    .global gDataPtr_080A6464
gDataPtr_080A6464:
    .incbin "baserom.gba", 0xA6464, 0x48
    .global gDataPtr_080A64AC
gDataPtr_080A64AC:
    .incbin "baserom.gba", 0xA64AC, 0x24
    .global gDataPtr_080A64D0
gDataPtr_080A64D0:
    .incbin "baserom.gba", 0xA64D0, 0x54
    .global gDataPtr_080A6524
gDataPtr_080A6524:
    .incbin "baserom.gba", 0xA6524, 0x4C
    .global gDataPtr_080A6570
gDataPtr_080A6570:
    .incbin "baserom.gba", 0xA6570, 0x5C
    .global gDataPtr_080A65CC
gDataPtr_080A65CC:
    .incbin "baserom.gba", 0xA65CC, 0x34
    .global gDataPtr_080A6600
gDataPtr_080A6600:
    .incbin "baserom.gba", 0xA6600, 0x58
    .global gDataPtr_080A6658
gDataPtr_080A6658:
    .incbin "baserom.gba", 0xA6658, 0x54
    .global gDataPtr_080A66AC
gDataPtr_080A66AC:
    .incbin "baserom.gba", 0xA66AC, 0x48
    .global gDataPtr_080A66F4
gDataPtr_080A66F4:
    .incbin "baserom.gba", 0xA66F4, 0x44
    .global gDataPtr_080A6738
gDataPtr_080A6738:
    .incbin "baserom.gba", 0xA6738, 0x58
    .global gDataPtr_080A6790
gDataPtr_080A6790:
    .incbin "baserom.gba", 0xA6790, 0x80
    .global gDataPtr_080A6810
gDataPtr_080A6810:
    .incbin "baserom.gba", 0xA6810, 0x44
    .global gDataPtr_080A6854
gDataPtr_080A6854:
    .incbin "baserom.gba", 0xA6854, 0x3C
    .global gDataPtr_080A6890
gDataPtr_080A6890:
    .incbin "baserom.gba", 0xA6890, 0x40
    .global gDataPtr_080A68D0
gDataPtr_080A68D0:
    .incbin "baserom.gba", 0xA68D0, 0x60
    .global gDataPtr_080A6930
gDataPtr_080A6930:
    .incbin "baserom.gba", 0xA6930, 0x74
    .global gDataPtr_080A69A4
gDataPtr_080A69A4:
    .incbin "baserom.gba", 0xA69A4, 0x68
    .global gDataPtr_080A6A0C
gDataPtr_080A6A0C:
    .incbin "baserom.gba", 0xA6A0C, 0x4C
    .global gDataPtr_080A6A58
gDataPtr_080A6A58:
    .incbin "baserom.gba", 0xA6A58, 0x84
    .global gDataPtr_080A6ADC
gDataPtr_080A6ADC:
    .incbin "baserom.gba", 0xA6ADC, 0x64
    .global gDataPtr_080A6B40
gDataPtr_080A6B40:
    .incbin "baserom.gba", 0xA6B40, 0x6C
    .global gDataPtr_080A6BAC
gDataPtr_080A6BAC:
    .incbin "baserom.gba", 0xA6BAC, 0x2C
    .global gDataPtr_080A6BD8
gDataPtr_080A6BD8:
    .incbin "baserom.gba", 0xA6BD8, 0x6C
    .global gDataPtr_080A6C44
gDataPtr_080A6C44:
    .incbin "baserom.gba", 0xA6C44, 0x50
    .global gDataPtr_080A6C94
gDataPtr_080A6C94:
    .incbin "baserom.gba", 0xA6C94, 0x50
    .global gDataPtr_080A6CE4
gDataPtr_080A6CE4:
    .incbin "baserom.gba", 0xA6CE4, 0x54
    .global gDataPtr_080A6D38
gDataPtr_080A6D38:
    .incbin "baserom.gba", 0xA6D38, 0x3C
    .global gDataPtr_080A6D74
gDataPtr_080A6D74:
    .incbin "baserom.gba", 0xA6D74, 0x40
    .global gDataPtr_080A6DB4
gDataPtr_080A6DB4:
    .incbin "baserom.gba", 0xA6DB4, 0x54
    .global gDataPtr_080A6E08
gDataPtr_080A6E08:
    .incbin "baserom.gba", 0xA6E08, 0x30
    .global gDataPtr_080A6E38
gDataPtr_080A6E38:
    .incbin "baserom.gba", 0xA6E38, 0x54
    .global gDataPtr_080A6E8C
gDataPtr_080A6E8C:
    .incbin "baserom.gba", 0xA6E8C, 0x84
    .global gDataPtr_080A6F10
gDataPtr_080A6F10:
    .incbin "baserom.gba", 0xA6F10, 0x94
    .global gDataPtr_080A6FA4
gDataPtr_080A6FA4:
    .incbin "baserom.gba", 0xA6FA4, 0x74
    .global gDataPtr_080A7018
gDataPtr_080A7018:
    .incbin "baserom.gba", 0xA7018, 0x34
    .global gDataPtr_080A704C
gDataPtr_080A704C:
    .incbin "baserom.gba", 0xA704C, 0x54
    .global gDataPtr_080A70A0
gDataPtr_080A70A0:
    .incbin "baserom.gba", 0xA70A0, 0xA8
    .global gDataPtr_080A7148
gDataPtr_080A7148:
    .incbin "baserom.gba", 0xA7148, 0x48
    .global gDataPtr_080A7190
gDataPtr_080A7190:
    .incbin "baserom.gba", 0xA7190, 0x68
    .global gDataPtr_080A71F8
gDataPtr_080A71F8:
    .incbin "baserom.gba", 0xA71F8, 0x90
    .global gDataPtr_080A7288
gDataPtr_080A7288:
    .incbin "baserom.gba", 0xA7288, 0x98
    .global gDataPtr_080A7320
gDataPtr_080A7320:
    .incbin "baserom.gba", 0xA7320, 0x94
    .global gDataPtr_080A73B4
gDataPtr_080A73B4:
    .incbin "baserom.gba", 0xA73B4, 0x5C
    .global gDataPtr_080A7410
gDataPtr_080A7410:
    .incbin "baserom.gba", 0xA7410, 0x5C
    .global gDataPtr_080A746C
gDataPtr_080A746C:
    .incbin "baserom.gba", 0xA746C, 0x50
    .global gDataPtr_080A74BC
gDataPtr_080A74BC:
    .incbin "baserom.gba", 0xA74BC, 0x90
    .global gDataPtr_080A754C
gDataPtr_080A754C:
    .incbin "baserom.gba", 0xA754C, 0x70
    .global gDataPtr_080A75BC
gDataPtr_080A75BC:
    .incbin "baserom.gba", 0xA75BC, 0x60
    .global gDataPtr_080A761C
gDataPtr_080A761C:
    .incbin "baserom.gba", 0xA761C, 0x5C
    .global gDataPtr_080A7678
gDataPtr_080A7678:
    .incbin "baserom.gba", 0xA7678, 0x54
    .global gDataPtr_080A76CC
gDataPtr_080A76CC:
    .incbin "baserom.gba", 0xA76CC, 0x64
    .global gDataPtr_080A7730
gDataPtr_080A7730:
    .incbin "baserom.gba", 0xA7730, 0x84
    .global gDataPtr_080A77B4
gDataPtr_080A77B4:
    .incbin "baserom.gba", 0xA77B4, 0x78
    .global gDataPtr_080A782C
gDataPtr_080A782C:
    .incbin "baserom.gba", 0xA782C, 0x40
    .global gDataPtr_080A786C
gDataPtr_080A786C:
    .incbin "baserom.gba", 0xA786C, 0x64
    .global gDataPtr_080A78D0
gDataPtr_080A78D0:
    .incbin "baserom.gba", 0xA78D0, 0x34
    .global gDataPtr_080A7904
gDataPtr_080A7904:
    .incbin "baserom.gba", 0xA7904, 0x2C
    .global gDataPtr_080A7930
gDataPtr_080A7930:
    .incbin "baserom.gba", 0xA7930, 0x3C
    .global gDataPtr_080A796C
gDataPtr_080A796C:
    .incbin "baserom.gba", 0xA796C, 0x74
    .global gDataPtr_080A79E0
gDataPtr_080A79E0:
    .incbin "baserom.gba", 0xA79E0, 0x4C
    .global gDataPtr_080A7A2C
gDataPtr_080A7A2C:
    .incbin "baserom.gba", 0xA7A2C, 0x44
    .global gDataPtr_080A7A70
gDataPtr_080A7A70:
    .incbin "baserom.gba", 0xA7A70, 0x54
    .global gDataPtr_080A7AC4
gDataPtr_080A7AC4:
    .incbin "baserom.gba", 0xA7AC4, 0x88
    .global gDataPtr_080A7B4C
gDataPtr_080A7B4C:
    .incbin "baserom.gba", 0xA7B4C, 0x54
    .global gDataPtr_080A7BA0
gDataPtr_080A7BA0:
    .incbin "baserom.gba", 0xA7BA0, 0x50
    .global gDataPtr_080A7BF0
gDataPtr_080A7BF0:
    .incbin "baserom.gba", 0xA7BF0, 0x5C
    .global gDataPtr_080A7C4C
gDataPtr_080A7C4C:
    .incbin "baserom.gba", 0xA7C4C, 0x60
    .global gDataPtr_080A7CAC
gDataPtr_080A7CAC:
    .incbin "baserom.gba", 0xA7CAC, 0x68
    .global gDataPtr_080A7D14
gDataPtr_080A7D14:
    .incbin "baserom.gba", 0xA7D14, 0x74
    .global gDataPtr_080A7D88
gDataPtr_080A7D88:
    .incbin "baserom.gba", 0xA7D88, 0x88
    .global gDataPtr_080A7E10
gDataPtr_080A7E10:
    .incbin "baserom.gba", 0xA7E10, 0x70
    .global gDataPtr_080A7E80
gDataPtr_080A7E80:
    .incbin "baserom.gba", 0xA7E80, 0x44
    .global gDataPtr_080A7EC4
gDataPtr_080A7EC4:
    .incbin "baserom.gba", 0xA7EC4, 0x24
    .global gDataPtr_080A7EE8
gDataPtr_080A7EE8:
    .incbin "baserom.gba", 0xA7EE8, 0x80
    .global gDataPtr_080A7F68
gDataPtr_080A7F68:
    .incbin "baserom.gba", 0xA7F68, 0x8C
    .global gDataPtr_080A7FF4
gDataPtr_080A7FF4:
    .incbin "baserom.gba", 0xA7FF4, 0x84
    .global gDataPtr_080A8078
gDataPtr_080A8078:
    .incbin "baserom.gba", 0xA8078, 0x68
    .global gDataPtr_080A80E0
gDataPtr_080A80E0:
    .incbin "baserom.gba", 0xA80E0, 0x60
    .global gDataPtr_080A8140
gDataPtr_080A8140:
    .incbin "baserom.gba", 0xA8140, 0x68
    .global gDataPtr_080A81A8
gDataPtr_080A81A8:
    .incbin "baserom.gba", 0xA81A8, 0x40
    .global gDataPtr_080A81E8
gDataPtr_080A81E8:
    .incbin "baserom.gba", 0xA81E8, 0x78
    .global gDataPtr_080A8260
gDataPtr_080A8260:
    .incbin "baserom.gba", 0xA8260, 0x84
    .global gDataPtr_080A82E4
gDataPtr_080A82E4:
    .incbin "baserom.gba", 0xA82E4, 0x74
    .global gDataPtr_080A8358
gDataPtr_080A8358:
    .incbin "baserom.gba", 0xA8358, 0x88
    .global gDataPtr_080A83E0
gDataPtr_080A83E0:
    .incbin "baserom.gba", 0xA83E0, 0x60
    .global gDataPtr_080A8440
gDataPtr_080A8440:
    .incbin "baserom.gba", 0xA8440, 0x7C
    .global gDataPtr_080A84BC
gDataPtr_080A84BC:
    .incbin "baserom.gba", 0xA84BC, 0x48
    .global gDataPtr_080A8504
gDataPtr_080A8504:
    .incbin "baserom.gba", 0xA8504, 0x50
    .global gDataPtr_080A8554
gDataPtr_080A8554:
    .incbin "baserom.gba", 0xA8554, 0x54
    .global gDataPtr_080A85A8
gDataPtr_080A85A8:
    .incbin "baserom.gba", 0xA85A8, 0x4C
    .global gDataPtr_080A85F4
gDataPtr_080A85F4:
    .incbin "baserom.gba", 0xA85F4, 0x58
    .global gDataPtr_080A864C
gDataPtr_080A864C:
    .incbin "baserom.gba", 0xA864C, 0x24
    .global gDataPtr_080A8670
gDataPtr_080A8670:
    .incbin "baserom.gba", 0xA8670, 0x60
    .global gDataPtr_080A86D0
gDataPtr_080A86D0:
    .incbin "baserom.gba", 0xA86D0, 0x5C
    .global gDataPtr_080A872C
gDataPtr_080A872C:
    .incbin "baserom.gba", 0xA872C, 0x68
    .global gDataPtr_080A8794
gDataPtr_080A8794:
    .incbin "baserom.gba", 0xA8794, 0x68
    .global gDataPtr_080A87FC
gDataPtr_080A87FC:
    .incbin "baserom.gba", 0xA87FC, 0x5C
    .global gDataPtr_080A8858
gDataPtr_080A8858:
    .incbin "baserom.gba", 0xA8858, 0x5C
    .global gDataPtr_080A88B4
gDataPtr_080A88B4:
    .incbin "baserom.gba", 0xA88B4, 0x24
    .global gDataPtr_080A88D8
gDataPtr_080A88D8:
    .incbin "baserom.gba", 0xA88D8, 0x60
    .global gDataPtr_080A8938
gDataPtr_080A8938:
    .incbin "baserom.gba", 0xA8938, 0x6C
    .global gDataPtr_080A89A4
gDataPtr_080A89A4:
    .incbin "baserom.gba", 0xA89A4, 0x8C
    .global gDataPtr_080A8A30
gDataPtr_080A8A30:
    .incbin "baserom.gba", 0xA8A30, 0x80
    .global gDataPtr_080A8AB0
gDataPtr_080A8AB0:
    .incbin "baserom.gba", 0xA8AB0, 0x6C
    .global gDataPtr_080A8B1C
gDataPtr_080A8B1C:
    .incbin "baserom.gba", 0xA8B1C, 0x2C
    .global gDataPtr_080A8B48
gDataPtr_080A8B48:
    .incbin "baserom.gba", 0xA8B48, 0x48
    .global gDataPtr_080A8B90
gDataPtr_080A8B90:
    .incbin "baserom.gba", 0xA8B90, 0x50
    .global gDataPtr_080A8BE0
gDataPtr_080A8BE0:
    .incbin "baserom.gba", 0xA8BE0, 0x40
    .global gDataPtr_080A8C20
gDataPtr_080A8C20:
    .incbin "baserom.gba", 0xA8C20, 0x40
    .global gDataPtr_080A8C60
gDataPtr_080A8C60:
    .incbin "baserom.gba", 0xA8C60, 0x7C
    .global gDataPtr_080A8CDC
gDataPtr_080A8CDC:
    .incbin "baserom.gba", 0xA8CDC, 0x74
    .global gDataPtr_080A8D50
gDataPtr_080A8D50:
    .incbin "baserom.gba", 0xA8D50, 0x44
    .global gDataPtr_080A8D94
gDataPtr_080A8D94:
    .incbin "baserom.gba", 0xA8D94, 0x70
    .global gDataPtr_080A8E04
gDataPtr_080A8E04:
    .incbin "baserom.gba", 0xA8E04, 0x30
    .global gDataPtr_080A8E34
gDataPtr_080A8E34:
    .incbin "baserom.gba", 0xA8E34, 0x50
    .global gDataPtr_080A8E84
gDataPtr_080A8E84:
    .incbin "baserom.gba", 0xA8E84, 0x4C
    .global gDataPtr_080A8ED0
gDataPtr_080A8ED0:
    .incbin "baserom.gba", 0xA8ED0, 0x34
    .global gDataPtr_080A8F04
gDataPtr_080A8F04:
    .incbin "baserom.gba", 0xA8F04, 0x8C
    .global gDataPtr_080A8F90
gDataPtr_080A8F90:
    .incbin "baserom.gba", 0xA8F90, 0x34
    .global gDataPtr_080A8FC4
gDataPtr_080A8FC4:
    .incbin "baserom.gba", 0xA8FC4, 0x4C
    .global gDataPtr_080A9010
gDataPtr_080A9010:
    .incbin "baserom.gba", 0xA9010, 0x48
    .global gDataPtr_080A9058
gDataPtr_080A9058:
    .incbin "baserom.gba", 0xA9058, 0x6C
    .global gDataPtr_080A90C4
gDataPtr_080A90C4:
    .incbin "baserom.gba", 0xA90C4, 0x48
    .global gDataPtr_080A910C
gDataPtr_080A910C:
    .incbin "baserom.gba", 0xA910C, 0x20
    .global gDataPtr_080A912C
gDataPtr_080A912C:
    .incbin "baserom.gba", 0xA912C, 0x50
    .global gDataPtr_080A917C
gDataPtr_080A917C:
    .incbin "baserom.gba", 0xA917C, 0x64
    .global gDataPtr_080A91E0
gDataPtr_080A91E0:
    .incbin "baserom.gba", 0xA91E0, 0x30
    .global gDataPtr_080A9210
gDataPtr_080A9210:
    .incbin "baserom.gba", 0xA9210, 0x50
    .global gDataPtr_080A9260
gDataPtr_080A9260:
    .incbin "baserom.gba", 0xA9260, 0x54
    .global gDataPtr_080A92B4
gDataPtr_080A92B4:
    .incbin "baserom.gba", 0xA92B4, 0x48
    .global gDataPtr_080A92FC
gDataPtr_080A92FC:
    .incbin "baserom.gba", 0xA92FC, 0x34
    .global gDataPtr_080A9330
gDataPtr_080A9330:
    .incbin "baserom.gba", 0xA9330, 0x4C
    .global gDataPtr_080A937C
gDataPtr_080A937C:
    .incbin "baserom.gba", 0xA937C, 0x60
    .global gDataPtr_080A93DC
gDataPtr_080A93DC:
    .incbin "baserom.gba", 0xA93DC, 0x5C
    .global gDataPtr_080A9438
gDataPtr_080A9438:
    .incbin "baserom.gba", 0xA9438, 0x5C
    .global gDataPtr_080A9494
gDataPtr_080A9494:
    .incbin "baserom.gba", 0xA9494, 0x4C
    .global gDataPtr_080A94E0
gDataPtr_080A94E0:
    .incbin "baserom.gba", 0xA94E0, 0x2C
    .global gDataPtr_080A950C
gDataPtr_080A950C:
    .incbin "baserom.gba", 0xA950C, 0x2C
    .global gDataPtr_080A9538
gDataPtr_080A9538:
    .incbin "baserom.gba", 0xA9538, 0x34
    .global gDataPtr_080A956C
gDataPtr_080A956C:
    .incbin "baserom.gba", 0xA956C, 0x60
    .global gDataPtr_080A95CC
gDataPtr_080A95CC:
    .incbin "baserom.gba", 0xA95CC, 0x58
    .global gDataPtr_080A9624
gDataPtr_080A9624:
    .incbin "baserom.gba", 0xA9624, 0x68
    .global gDataPtr_080A968C
gDataPtr_080A968C:
    .incbin "baserom.gba", 0xA968C, 0x80
    .global gDataPtr_080A970C
gDataPtr_080A970C:
    .incbin "baserom.gba", 0xA970C, 0x58
    .global gDataPtr_080A9764
gDataPtr_080A9764:
    .incbin "baserom.gba", 0xA9764, 0x58
    .global gDataPtr_080A97BC
gDataPtr_080A97BC:
    .incbin "baserom.gba", 0xA97BC, 0x64
    .global gDataPtr_080A9820
gDataPtr_080A9820:
    .incbin "baserom.gba", 0xA9820, 0x7C
    .global gDataPtr_080A989C
gDataPtr_080A989C:
    .incbin "baserom.gba", 0xA989C, 0x78
    .global gDataPtr_080A9914
gDataPtr_080A9914:
    .incbin "baserom.gba", 0xA9914, 0x5C
    .global gDataPtr_080A9970
gDataPtr_080A9970:
    .incbin "baserom.gba", 0xA9970, 0x50
    .global gDataPtr_080A99C0
gDataPtr_080A99C0:
    .incbin "baserom.gba", 0xA99C0, 0x7C
    .global gDataPtr_080A9A3C
gDataPtr_080A9A3C:
    .incbin "baserom.gba", 0xA9A3C, 0x40
    .global gDataPtr_080A9A7C
gDataPtr_080A9A7C:
    .incbin "baserom.gba", 0xA9A7C, 0x74
    .global gDataPtr_080A9AF0
gDataPtr_080A9AF0:
    .incbin "baserom.gba", 0xA9AF0, 0x54
    .global gDataPtr_080A9B44
gDataPtr_080A9B44:
    .incbin "baserom.gba", 0xA9B44, 0x54
    .global gDataPtr_080A9B98
gDataPtr_080A9B98:
    .incbin "baserom.gba", 0xA9B98, 0x64
    .global gDataPtr_080A9BFC
gDataPtr_080A9BFC:
    .incbin "baserom.gba", 0xA9BFC, 0x7C
    .global gDataPtr_080A9C78
gDataPtr_080A9C78:
    .incbin "baserom.gba", 0xA9C78, 0x58
    .global gDataPtr_080A9CD0
gDataPtr_080A9CD0:
    .incbin "baserom.gba", 0xA9CD0, 0x4C
    .global gDataPtr_080A9D1C
gDataPtr_080A9D1C:
    .incbin "baserom.gba", 0xA9D1C, 0x4C
    .global gDataPtr_080A9D68
gDataPtr_080A9D68:
    .incbin "baserom.gba", 0xA9D68, 0x60
    .global gDataPtr_080A9DC8
gDataPtr_080A9DC8:
    .incbin "baserom.gba", 0xA9DC8, 0x70
    .global gDataPtr_080A9E38
gDataPtr_080A9E38:
    .incbin "baserom.gba", 0xA9E38, 0x64
    .global gDataPtr_080A9E9C
gDataPtr_080A9E9C:
    .incbin "baserom.gba", 0xA9E9C, 0x74
    .global gDataPtr_080A9F10
gDataPtr_080A9F10:
    .incbin "baserom.gba", 0xA9F10, 0x90
    .global gDataPtr_080A9FA0
gDataPtr_080A9FA0:
    .incbin "baserom.gba", 0xA9FA0, 0x90
    .global gDataPtr_080AA030
gDataPtr_080AA030:
    .incbin "baserom.gba", 0xAA030, 0x90
    .global gDataPtr_080AA0C0
gDataPtr_080AA0C0:
    .incbin "baserom.gba", 0xAA0C0, 0x90
    .global gDataPtr_080AA150
gDataPtr_080AA150:
    .incbin "baserom.gba", 0xAA150, 0x54
    .global gDataPtr_080AA1A4
gDataPtr_080AA1A4:
    .incbin "baserom.gba", 0xAA1A4, 0x6C
    .global gDataPtr_080AA210
gDataPtr_080AA210:
    .incbin "baserom.gba", 0xAA210, 0x54
    .global gDataPtr_080AA264
gDataPtr_080AA264:
    .incbin "baserom.gba", 0xAA264, 0x5C
    .global gDataPtr_080AA2C0
gDataPtr_080AA2C0:
    .incbin "baserom.gba", 0xAA2C0, 0x64
    .global gDataPtr_080AA324
gDataPtr_080AA324:
    .incbin "baserom.gba", 0xAA324, 0x68
    .global gDataPtr_080AA38C
gDataPtr_080AA38C:
    .incbin "baserom.gba", 0xAA38C, 0x78
    .global gDataPtr_080AA404
gDataPtr_080AA404:
    .incbin "baserom.gba", 0xAA404, 0x58
    .global gDataPtr_080AA45C
gDataPtr_080AA45C:
    .incbin "baserom.gba", 0xAA45C, 0x44
    .global gDataPtr_080AA4A0
gDataPtr_080AA4A0:
    .incbin "baserom.gba", 0xAA4A0, 0xC0
    .global gDataPtr_080AA560
gDataPtr_080AA560:
    .incbin "baserom.gba", 0xAA560, 0x50
    .global gDataPtr_080AA5B0
gDataPtr_080AA5B0:
    .incbin "baserom.gba", 0xAA5B0, 0x40
    .global gDataPtr_080AA5F0
gDataPtr_080AA5F0:
    .incbin "baserom.gba", 0xAA5F0, 0x4C
    .global gDataPtr_080AA63C
gDataPtr_080AA63C:
    .incbin "baserom.gba", 0xAA63C, 0x64
    .global gDataPtr_080AA6A0
gDataPtr_080AA6A0:
    .incbin "baserom.gba", 0xAA6A0, 0x50
    .global gDataPtr_080AA6F0
gDataPtr_080AA6F0:
    .incbin "baserom.gba", 0xAA6F0, 0x84
    .global gDataPtr_080AA774
gDataPtr_080AA774:
    .incbin "baserom.gba", 0xAA774, 0x4
    .global gDataPtr_080AA778
gDataPtr_080AA778:
    .incbin "baserom.gba", 0xAA778, 0x20
    .global gDataPtr_080AA798
gDataPtr_080AA798:
    .incbin "baserom.gba", 0xAA798, 0x1C
    .global gDataPtr_080AA7B4
gDataPtr_080AA7B4:
    .incbin "baserom.gba", 0xAA7B4, 0x18
    .global gDataPtr_080AA7CC
gDataPtr_080AA7CC:
    .incbin "baserom.gba", 0xAA7CC, 0x10
    .global gDataPtr_080AA7DC
gDataPtr_080AA7DC:
    .incbin "baserom.gba", 0xAA7DC, 0x20
    .global gDataPtr_080AA7FC
gDataPtr_080AA7FC:
    .incbin "baserom.gba", 0xAA7FC, 0x1C
    .global gDataPtr_080AA818
gDataPtr_080AA818:
    .incbin "baserom.gba", 0xAA818, 0x10
    .global gDataPtr_080AA828
gDataPtr_080AA828:
    .incbin "baserom.gba", 0xAA828, 0x10
    .global gDataPtr_080AA838
gDataPtr_080AA838:
    .incbin "baserom.gba", 0xAA838, 0x10
    .global gDataPtr_080AA848
gDataPtr_080AA848:
    .incbin "baserom.gba", 0xAA848, 0x14
    .global gDataPtr_080AA85C
gDataPtr_080AA85C:
    .incbin "baserom.gba", 0xAA85C, 0xC
    .global gDataPtr_080AA868
gDataPtr_080AA868:
    .incbin "baserom.gba", 0xAA868, 0xC
    .global gDataPtr_080AA874
gDataPtr_080AA874:
    .incbin "baserom.gba", 0xAA874, 0x8
    .global gDataPtr_080AA87C
gDataPtr_080AA87C:
    .incbin "baserom.gba", 0xAA87C, 0xC
    .global gDataPtr_080AA888
gDataPtr_080AA888:
    .incbin "baserom.gba", 0xAA888, 0xC
    .global gDataPtr_080AA894
gDataPtr_080AA894:
    .incbin "baserom.gba", 0xAA894, 0x8
    .global gDataPtr_080AA89C
gDataPtr_080AA89C:
    .incbin "baserom.gba", 0xAA89C, 0xC
    .global gDataPtr_080AA8A8
gDataPtr_080AA8A8:
    .incbin "baserom.gba", 0xAA8A8, 0x18
    .global gDataPtr_080AA8C0
gDataPtr_080AA8C0:
    .incbin "baserom.gba", 0xAA8C0, 0x8
    .global gDataPtr_080AA8C8
gDataPtr_080AA8C8:
    .incbin "baserom.gba", 0xAA8C8, 0x20
    .global gDataPtr_080AA8E8
gDataPtr_080AA8E8:
    .incbin "baserom.gba", 0xAA8E8, 0xC
    .global gDataPtr_080AA8F4
gDataPtr_080AA8F4:
    .incbin "baserom.gba", 0xAA8F4, 0x10
    .global gDataPtr_080AA904
gDataPtr_080AA904:
    .incbin "baserom.gba", 0xAA904, 0x20
    .global gDataPtr_080AA924
gDataPtr_080AA924:
    .incbin "baserom.gba", 0xAA924, 0x14
    .global gDataPtr_080AA938
gDataPtr_080AA938:
    .incbin "baserom.gba", 0xAA938, 0x8
    .global gDataPtr_080AA940
gDataPtr_080AA940:
    .incbin "baserom.gba", 0xAA940, 0xC
    .global gDataPtr_080AA94C
gDataPtr_080AA94C:
    .incbin "baserom.gba", 0xAA94C, 0x8
    .global gDataPtr_080AA954
gDataPtr_080AA954:
    .incbin "baserom.gba", 0xAA954, 0x10
    .global gDataPtr_080AA964
gDataPtr_080AA964:
    .incbin "baserom.gba", 0xAA964, 0x10
    .global gDataPtr_080AA974
gDataPtr_080AA974:
    .incbin "baserom.gba", 0xAA974, 0x10
    .global gDataPtr_080AA984
gDataPtr_080AA984:
    .incbin "baserom.gba", 0xAA984, 0x10
    .global gDataPtr_080AA994
gDataPtr_080AA994:
    .incbin "baserom.gba", 0xAA994, 0xC
    .global gDataPtr_080AA9A0
gDataPtr_080AA9A0:
    .incbin "baserom.gba", 0xAA9A0, 0x10
    .global gDataPtr_080AA9B0
gDataPtr_080AA9B0:
    .incbin "baserom.gba", 0xAA9B0, 0x24
    .global gDataPtr_080AA9D4
gDataPtr_080AA9D4:
    .incbin "baserom.gba", 0xAA9D4, 0x10
    .global gDataPtr_080AA9E4
gDataPtr_080AA9E4:
    .incbin "baserom.gba", 0xAA9E4, 0x18
    .global gDataPtr_080AA9FC
gDataPtr_080AA9FC:
    .incbin "baserom.gba", 0xAA9FC, 0x10
    .global gDataPtr_080AAA0C
gDataPtr_080AAA0C:
    .incbin "baserom.gba", 0xAAA0C, 0x14
    .global gDataPtr_080AAA20
gDataPtr_080AAA20:
    .incbin "baserom.gba", 0xAAA20, 0x10
    .global gDataPtr_080AAA30
gDataPtr_080AAA30:
    .incbin "baserom.gba", 0xAAA30, 0x14
    .global gDataPtr_080AAA44
gDataPtr_080AAA44:
    .incbin "baserom.gba", 0xAAA44, 0x20
    .global gDataPtr_080AAA64
gDataPtr_080AAA64:
    .incbin "baserom.gba", 0xAAA64, 0x10
    .global gDataPtr_080AAA74
gDataPtr_080AAA74:
    .incbin "baserom.gba", 0xAAA74, 0x20
    .global gDataPtr_080AAA94
gDataPtr_080AAA94:
    .incbin "baserom.gba", 0xAAA94, 0x10
    .global gDataPtr_080AAAA4
gDataPtr_080AAAA4:
    .incbin "baserom.gba", 0xAAAA4, 0x20
    .global gDataPtr_080AAAC4
gDataPtr_080AAAC4:
    .incbin "baserom.gba", 0xAAAC4, 0x14
    .global gDataPtr_080AAAD8
gDataPtr_080AAAD8:
    .incbin "baserom.gba", 0xAAAD8, 0x14
    .global gDataPtr_080AAAEC
gDataPtr_080AAAEC:
    .incbin "baserom.gba", 0xAAAEC, 0x14
    .global gDataPtr_080AAB00
gDataPtr_080AAB00:
    .incbin "baserom.gba", 0xAAB00, 0x20
    .global gDataPtr_080AAB20
gDataPtr_080AAB20:
    .incbin "baserom.gba", 0xAAB20, 0x18
    .global gDataPtr_080AAB38
gDataPtr_080AAB38:
    .incbin "baserom.gba", 0xAAB38, 0x14
    .global gDataPtr_080AAB4C
gDataPtr_080AAB4C:
    .incbin "baserom.gba", 0xAAB4C, 0x10
    .global gDataPtr_080AAB5C
gDataPtr_080AAB5C:
    .incbin "baserom.gba", 0xAAB5C, 0x10
    .global gDataPtr_080AAB6C
gDataPtr_080AAB6C:
    .incbin "baserom.gba", 0xAAB6C, 0x10
    .global gDataPtr_080AAB7C
gDataPtr_080AAB7C:
    .incbin "baserom.gba", 0xAAB7C, 0x10
    .global gDataPtr_080AAB8C
gDataPtr_080AAB8C:
    .incbin "baserom.gba", 0xAAB8C, 0x20
    .global gDataPtr_080AABAC
gDataPtr_080AABAC:
    .incbin "baserom.gba", 0xAABAC, 0x1C
    .global gDataPtr_080AABC8
gDataPtr_080AABC8:
    .incbin "baserom.gba", 0xAABC8, 0x18
    .global gDataPtr_080AABE0
gDataPtr_080AABE0:
    .incbin "baserom.gba", 0xAABE0, 0x28
    .global gDataPtr_080AAC08
gDataPtr_080AAC08:
    .incbin "baserom.gba", 0xAAC08, 0x2C
    .global gDataPtr_080AAC34
gDataPtr_080AAC34:
    .incbin "baserom.gba", 0xAAC34, 0x1C
    .global gDataPtr_080AAC50
gDataPtr_080AAC50:
    .incbin "baserom.gba", 0xAAC50, 0x10
    .global gDataPtr_080AAC60
gDataPtr_080AAC60:
    .incbin "baserom.gba", 0xAAC60, 0x10
    .global gDataPtr_080AAC70
gDataPtr_080AAC70:
    .incbin "baserom.gba", 0xAAC70, 0x18
    .global gDataPtr_080AAC88
gDataPtr_080AAC88:
    .incbin "baserom.gba", 0xAAC88, 0x20
    .global gDataPtr_080AACA8
gDataPtr_080AACA8:
    .incbin "baserom.gba", 0xAACA8, 0x10
    .global gDataPtr_080AACB8
gDataPtr_080AACB8:
    .incbin "baserom.gba", 0xAACB8, 0x24
    .global gDataPtr_080AACDC
gDataPtr_080AACDC:
    .incbin "baserom.gba", 0xAACDC, 0x10
    .global gDataPtr_080AACEC
gDataPtr_080AACEC:
    .incbin "baserom.gba", 0xAACEC, 0x10
    .global gDataPtr_080AACFC
gDataPtr_080AACFC:
    .incbin "baserom.gba", 0xAACFC, 0x10
    .global gDataPtr_080AAD0C
gDataPtr_080AAD0C:
    .incbin "baserom.gba", 0xAAD0C, 0x24
    .global gDataPtr_080AAD30
gDataPtr_080AAD30:
    .incbin "baserom.gba", 0xAAD30, 0x14
    .global gDataPtr_080AAD44
gDataPtr_080AAD44:
    .incbin "baserom.gba", 0xAAD44, 0x18
    .global gDataPtr_080AAD5C
gDataPtr_080AAD5C:
    .incbin "baserom.gba", 0xAAD5C, 0x20
    .global gDataPtr_080AAD7C
gDataPtr_080AAD7C:
    .incbin "baserom.gba", 0xAAD7C, 0x14
    .global gDataPtr_080AAD90
gDataPtr_080AAD90:
    .incbin "baserom.gba", 0xAAD90, 0x14
    .global gDataPtr_080AADA4
gDataPtr_080AADA4:
    .incbin "baserom.gba", 0xAADA4, 0xC
    .global gDataPtr_080AADB0
gDataPtr_080AADB0:
    .incbin "baserom.gba", 0xAADB0, 0x1C
    .global gDataPtr_080AADCC
gDataPtr_080AADCC:
    .incbin "baserom.gba", 0xAADCC, 0x18
    .global gDataPtr_080AADE4
gDataPtr_080AADE4:
    .incbin "baserom.gba", 0xAADE4, 0x24
    .global gDataPtr_080AAE08
gDataPtr_080AAE08:
    .incbin "baserom.gba", 0xAAE08, 0x10
    .global gDataPtr_080AAE18
gDataPtr_080AAE18:
    .incbin "baserom.gba", 0xAAE18, 0x10
    .global gDataPtr_080AAE28
gDataPtr_080AAE28:
    .incbin "baserom.gba", 0xAAE28, 0xC
    .global gDataPtr_080AAE34
gDataPtr_080AAE34:
    .incbin "baserom.gba", 0xAAE34, 0x14
    .global gDataPtr_080AAE48
gDataPtr_080AAE48:
    .incbin "baserom.gba", 0xAAE48, 0x10
    .global gDataPtr_080AAE58
gDataPtr_080AAE58:
    .incbin "baserom.gba", 0xAAE58, 0x14
    .global gDataPtr_080AAE6C
gDataPtr_080AAE6C:
    .incbin "baserom.gba", 0xAAE6C, 0x20
    .global gDataPtr_080AAE8C
gDataPtr_080AAE8C:
    .incbin "baserom.gba", 0xAAE8C, 0x1C
    .global gDataPtr_080AAEA8
gDataPtr_080AAEA8:
    .incbin "baserom.gba", 0xAAEA8, 0x14
    .global gDataPtr_080AAEBC
gDataPtr_080AAEBC:
    .incbin "baserom.gba", 0xAAEBC, 0x18
    .global gDataPtr_080AAED4
gDataPtr_080AAED4:
    .incbin "baserom.gba", 0xAAED4, 0x14
    .global gDataPtr_080AAEE8
gDataPtr_080AAEE8:
    .incbin "baserom.gba", 0xAAEE8, 0xC
    .global gDataPtr_080AAEF4
gDataPtr_080AAEF4:
    .incbin "baserom.gba", 0xAAEF4, 0x10
    .global gDataPtr_080AAF04
gDataPtr_080AAF04:
    .incbin "baserom.gba", 0xAAF04, 0x14
    .global gDataPtr_080AAF18
gDataPtr_080AAF18:
    .incbin "baserom.gba", 0xAAF18, 0x18
    .global gDataPtr_080AAF30
gDataPtr_080AAF30:
    .incbin "baserom.gba", 0xAAF30, 0x18
    .global gDataPtr_080AAF48
gDataPtr_080AAF48:
    .incbin "baserom.gba", 0xAAF48, 0x14
    .global gDataPtr_080AAF5C
gDataPtr_080AAF5C:
    .incbin "baserom.gba", 0xAAF5C, 0xC
    .global gDataPtr_080AAF68
gDataPtr_080AAF68:
    .incbin "baserom.gba", 0xAAF68, 0x14
    .global gDataPtr_080AAF7C
gDataPtr_080AAF7C:
    .incbin "baserom.gba", 0xAAF7C, 0x18
    .global gDataPtr_080AAF94
gDataPtr_080AAF94:
    .incbin "baserom.gba", 0xAAF94, 0xC
    .global gDataPtr_080AAFA0
gDataPtr_080AAFA0:
    .incbin "baserom.gba", 0xAAFA0, 0xC
    .global gDataPtr_080AAFAC
gDataPtr_080AAFAC:
    .incbin "baserom.gba", 0xAAFAC, 0xC
    .global gDataPtr_080AAFB8
gDataPtr_080AAFB8:
    .incbin "baserom.gba", 0xAAFB8, 0xC
    .global gDataPtr_080AAFC4
gDataPtr_080AAFC4:
    .incbin "baserom.gba", 0xAAFC4, 0x10
    .global gDataPtr_080AAFD4
gDataPtr_080AAFD4:
    .incbin "baserom.gba", 0xAAFD4, 0xC
    .global gDataPtr_080AAFE0
gDataPtr_080AAFE0:
    .incbin "baserom.gba", 0xAAFE0, 0x14
    .global gDataPtr_080AAFF4
gDataPtr_080AAFF4:
    .incbin "baserom.gba", 0xAAFF4, 0x10
    .global gDataPtr_080AB004
gDataPtr_080AB004:
    .incbin "baserom.gba", 0xAB004, 0x8
    .global gDataPtr_080AB00C
gDataPtr_080AB00C:
    .incbin "baserom.gba", 0xAB00C, 0x24
    .global gDataPtr_080AB030
gDataPtr_080AB030:
    .incbin "baserom.gba", 0xAB030, 0xC
    .global gDataPtr_080AB03C
gDataPtr_080AB03C:
    .incbin "baserom.gba", 0xAB03C, 0x14
    .global gDataPtr_080AB050
gDataPtr_080AB050:
    .incbin "baserom.gba", 0xAB050, 0x18
    .global gDataPtr_080AB068
gDataPtr_080AB068:
    .incbin "baserom.gba", 0xAB068, 0x10
    .global gDataPtr_080AB078
gDataPtr_080AB078:
    .incbin "baserom.gba", 0xAB078, 0x14
    .global gDataPtr_080AB08C
gDataPtr_080AB08C:
    .incbin "baserom.gba", 0xAB08C, 0x18
    .global gDataPtr_080AB0A4
gDataPtr_080AB0A4:
    .incbin "baserom.gba", 0xAB0A4, 0x14
    .global gDataPtr_080AB0B8
gDataPtr_080AB0B8:
    .incbin "baserom.gba", 0xAB0B8, 0x10
    .global gDataPtr_080AB0C8
gDataPtr_080AB0C8:
    .incbin "baserom.gba", 0xAB0C8, 0xC
    .global gDataPtr_080AB0D4
gDataPtr_080AB0D4:
    .incbin "baserom.gba", 0xAB0D4, 0x10
    .global gDataPtr_080AB0E4
gDataPtr_080AB0E4:
    .incbin "baserom.gba", 0xAB0E4, 0x1C
    .global gDataPtr_080AB100
gDataPtr_080AB100:
    .incbin "baserom.gba", 0xAB100, 0x10
    .global gDataPtr_080AB110
gDataPtr_080AB110:
    .incbin "baserom.gba", 0xAB110, 0x10
    .global gDataPtr_080AB120
gDataPtr_080AB120:
    .incbin "baserom.gba", 0xAB120, 0x18
    .global gDataPtr_080AB138
gDataPtr_080AB138:
    .incbin "baserom.gba", 0xAB138, 0x14
    .global gDataPtr_080AB14C
gDataPtr_080AB14C:
    .incbin "baserom.gba", 0xAB14C, 0x1C
    .global gDataPtr_080AB168
gDataPtr_080AB168:
    .incbin "baserom.gba", 0xAB168, 0xC
    .global gDataPtr_080AB174
gDataPtr_080AB174:
    .incbin "baserom.gba", 0xAB174, 0x18
    .global gDataPtr_080AB18C
gDataPtr_080AB18C:
    .incbin "baserom.gba", 0xAB18C, 0x14
    .global gDataPtr_080AB1A0
gDataPtr_080AB1A0:
    .incbin "baserom.gba", 0xAB1A0, 0x10
    .global gDataPtr_080AB1B0
gDataPtr_080AB1B0:
    .incbin "baserom.gba", 0xAB1B0, 0x10
    .global gDataPtr_080AB1C0
gDataPtr_080AB1C0:
    .incbin "baserom.gba", 0xAB1C0, 0xC
    .global gDataPtr_080AB1CC
gDataPtr_080AB1CC:
    .incbin "baserom.gba", 0xAB1CC, 0x18
    .global gDataPtr_080AB1E4
gDataPtr_080AB1E4:
    .incbin "baserom.gba", 0xAB1E4, 0x20
    .global gDataPtr_080AB204
gDataPtr_080AB204:
    .incbin "baserom.gba", 0xAB204, 0x28
    .global gDataPtr_080AB22C
gDataPtr_080AB22C:
    .incbin "baserom.gba", 0xAB22C, 0x18
    .global gDataPtr_080AB244
gDataPtr_080AB244:
    .incbin "baserom.gba", 0xAB244, 0xC
    .global gDataPtr_080AB250
gDataPtr_080AB250:
    .incbin "baserom.gba", 0xAB250, 0xC
    .global gDataPtr_080AB25C
gDataPtr_080AB25C:
    .incbin "baserom.gba", 0xAB25C, 0x14
    .global gDataPtr_080AB270
gDataPtr_080AB270:
    .incbin "baserom.gba", 0xAB270, 0x18
    .global gDataPtr_080AB288
gDataPtr_080AB288:
    .incbin "baserom.gba", 0xAB288, 0x8
    .global gDataPtr_080AB290
gDataPtr_080AB290:
    .incbin "baserom.gba", 0xAB290, 0x14
    .global gDataPtr_080AB2A4
gDataPtr_080AB2A4:
    .incbin "baserom.gba", 0xAB2A4, 0x18
    .global gDataPtr_080AB2BC
gDataPtr_080AB2BC:
    .incbin "baserom.gba", 0xAB2BC, 0x8
    .global gDataPtr_080AB2C4
gDataPtr_080AB2C4:
    .incbin "baserom.gba", 0xAB2C4, 0x8
    .global gDataPtr_080AB2CC
gDataPtr_080AB2CC:
    .incbin "baserom.gba", 0xAB2CC, 0xC
    .global gDataPtr_080AB2D8
gDataPtr_080AB2D8:
    .incbin "baserom.gba", 0xAB2D8, 0x10
    .global gDataPtr_080AB2E8
gDataPtr_080AB2E8:
    .incbin "baserom.gba", 0xAB2E8, 0xC
    .global gDataPtr_080AB2F4
gDataPtr_080AB2F4:
    .incbin "baserom.gba", 0xAB2F4, 0xC
    .global gDataPtr_080AB300
gDataPtr_080AB300:
    .incbin "baserom.gba", 0xAB300, 0x14
    .global gDataPtr_080AB314
gDataPtr_080AB314:
    .incbin "baserom.gba", 0xAB314, 0x1C
    .global gDataPtr_080AB330
gDataPtr_080AB330:
    .incbin "baserom.gba", 0xAB330, 0x18
    .global gDataPtr_080AB348
gDataPtr_080AB348:
    .incbin "baserom.gba", 0xAB348, 0x14
    .global gDataPtr_080AB35C
gDataPtr_080AB35C:
    .incbin "baserom.gba", 0xAB35C, 0x20
    .global gDataPtr_080AB37C
gDataPtr_080AB37C:
    .incbin "baserom.gba", 0xAB37C, 0x24
    .global gDataPtr_080AB3A0
gDataPtr_080AB3A0:
    .incbin "baserom.gba", 0xAB3A0, 0x28
    .global gDataPtr_080AB3C8
gDataPtr_080AB3C8:
    .incbin "baserom.gba", 0xAB3C8, 0x10
    .global gDataPtr_080AB3D8
gDataPtr_080AB3D8:
    .incbin "baserom.gba", 0xAB3D8, 0xC
    .global gDataPtr_080AB3E4
gDataPtr_080AB3E4:
    .incbin "baserom.gba", 0xAB3E4, 0x18
    .global gDataPtr_080AB3FC
gDataPtr_080AB3FC:
    .incbin "baserom.gba", 0xAB3FC, 0x14
    .global gDataPtr_080AB410
gDataPtr_080AB410:
    .incbin "baserom.gba", 0xAB410, 0x28
    .global gDataPtr_080AB438
gDataPtr_080AB438:
    .incbin "baserom.gba", 0xAB438, 0x14
    .global gDataPtr_080AB44C
gDataPtr_080AB44C:
    .incbin "baserom.gba", 0xAB44C, 0xC
    .global gDataPtr_080AB458
gDataPtr_080AB458:
    .incbin "baserom.gba", 0xAB458, 0xC
    .global gDataPtr_080AB464
gDataPtr_080AB464:
    .incbin "baserom.gba", 0xAB464, 0x24
    .global gDataPtr_080AB488
gDataPtr_080AB488:
    .incbin "baserom.gba", 0xAB488, 0x10
    .global gDataPtr_080AB498
gDataPtr_080AB498:
    .incbin "baserom.gba", 0xAB498, 0x18
    .global gDataPtr_080AB4B0
gDataPtr_080AB4B0:
    .incbin "baserom.gba", 0xAB4B0, 0x14
    .global gDataPtr_080AB4C4
gDataPtr_080AB4C4:
    .incbin "baserom.gba", 0xAB4C4, 0x18
    .global gDataPtr_080AB4DC
gDataPtr_080AB4DC:
    .incbin "baserom.gba", 0xAB4DC, 0x10
    .global gDataPtr_080AB4EC
gDataPtr_080AB4EC:
    .incbin "baserom.gba", 0xAB4EC, 0x18
    .global gDataPtr_080AB504
gDataPtr_080AB504:
    .incbin "baserom.gba", 0xAB504, 0x1C
    .global gDataPtr_080AB520
gDataPtr_080AB520:
    .incbin "baserom.gba", 0xAB520, 0xC
    .global gDataPtr_080AB52C
gDataPtr_080AB52C:
    .incbin "baserom.gba", 0xAB52C, 0x14
    .global gDataPtr_080AB540
gDataPtr_080AB540:
    .incbin "baserom.gba", 0xAB540, 0x10
    .global gDataPtr_080AB550
gDataPtr_080AB550:
    .incbin "baserom.gba", 0xAB550, 0xC
    .global gDataPtr_080AB55C
gDataPtr_080AB55C:
    .incbin "baserom.gba", 0xAB55C, 0x14
    .global gDataPtr_080AB570
gDataPtr_080AB570:
    .incbin "baserom.gba", 0xAB570, 0x18
    .global gDataPtr_080AB588
gDataPtr_080AB588:
    .incbin "baserom.gba", 0xAB588, 0xC
    .global gDataPtr_080AB594
gDataPtr_080AB594:
    .incbin "baserom.gba", 0xAB594, 0x14
    .global gDataPtr_080AB5A8
gDataPtr_080AB5A8:
    .incbin "baserom.gba", 0xAB5A8, 0x14
    .global gDataPtr_080AB5BC
gDataPtr_080AB5BC:
    .incbin "baserom.gba", 0xAB5BC, 0x14
    .global gDataPtr_080AB5D0
gDataPtr_080AB5D0:
    .incbin "baserom.gba", 0xAB5D0, 0x10
    .global gDataPtr_080AB5E0
gDataPtr_080AB5E0:
    .incbin "baserom.gba", 0xAB5E0, 0x14
    .global gDataPtr_080AB5F4
gDataPtr_080AB5F4:
    .incbin "baserom.gba", 0xAB5F4, 0x14
    .global gDataPtr_080AB608
gDataPtr_080AB608:
    .incbin "baserom.gba", 0xAB608, 0x20
    .global gDataPtr_080AB628
gDataPtr_080AB628:
    .incbin "baserom.gba", 0xAB628, 0x18
    .global gDataPtr_080AB640
gDataPtr_080AB640:
    .incbin "baserom.gba", 0xAB640, 0xC
    .global gDataPtr_080AB64C
gDataPtr_080AB64C:
    .incbin "baserom.gba", 0xAB64C, 0x14
    .global gDataPtr_080AB660
gDataPtr_080AB660:
    .incbin "baserom.gba", 0xAB660, 0x10
    .global gDataPtr_080AB670
gDataPtr_080AB670:
    .incbin "baserom.gba", 0xAB670, 0x10
    .global gDataPtr_080AB680
gDataPtr_080AB680:
    .incbin "baserom.gba", 0xAB680, 0x10
    .global gDataPtr_080AB690
gDataPtr_080AB690:
    .incbin "baserom.gba", 0xAB690, 0x10
    .global gDataPtr_080AB6A0
gDataPtr_080AB6A0:
    .incbin "baserom.gba", 0xAB6A0, 0x14
    .global gDataPtr_080AB6B4
gDataPtr_080AB6B4:
    .incbin "baserom.gba", 0xAB6B4, 0x10
    .global gDataPtr_080AB6C4
gDataPtr_080AB6C4:
    .incbin "baserom.gba", 0xAB6C4, 0x1C
    .global gDataPtr_080AB6E0
gDataPtr_080AB6E0:
    .incbin "baserom.gba", 0xAB6E0, 0x18
    .global gDataPtr_080AB6F8
gDataPtr_080AB6F8:
    .incbin "baserom.gba", 0xAB6F8, 0x18
    .global gDataPtr_080AB710
gDataPtr_080AB710:
    .incbin "baserom.gba", 0xAB710, 0x18
    .global gDataPtr_080AB728
gDataPtr_080AB728:
    .incbin "baserom.gba", 0xAB728, 0xC
    .global gDataPtr_080AB734
gDataPtr_080AB734:
    .incbin "baserom.gba", 0xAB734, 0x18
    .global gDataPtr_080AB74C
gDataPtr_080AB74C:
    .incbin "baserom.gba", 0xAB74C, 0xC
    .global gDataPtr_080AB758
gDataPtr_080AB758:
    .incbin "baserom.gba", 0xAB758, 0x10
    .global gDataPtr_080AB768
gDataPtr_080AB768:
    .incbin "baserom.gba", 0xAB768, 0x20
    .global gDataPtr_080AB788
gDataPtr_080AB788:
    .incbin "baserom.gba", 0xAB788, 0x20
    .global gDataPtr_080AB7A8
gDataPtr_080AB7A8:
    .incbin "baserom.gba", 0xAB7A8, 0x14
    .global gDataPtr_080AB7BC
gDataPtr_080AB7BC:
    .incbin "baserom.gba", 0xAB7BC, 0x10
    .global gDataPtr_080AB7CC
gDataPtr_080AB7CC:
    .incbin "baserom.gba", 0xAB7CC, 0x1C
    .global gDataPtr_080AB7E8
gDataPtr_080AB7E8:
    .incbin "baserom.gba", 0xAB7E8, 0x10
    .global gDataPtr_080AB7F8
gDataPtr_080AB7F8:
    .incbin "baserom.gba", 0xAB7F8, 0x10
    .global gDataPtr_080AB808
gDataPtr_080AB808:
    .incbin "baserom.gba", 0xAB808, 0x1C
    .global gDataPtr_080AB824
gDataPtr_080AB824:
    .incbin "baserom.gba", 0xAB824, 0x18
    .global gDataPtr_080AB83C
gDataPtr_080AB83C:
    .incbin "baserom.gba", 0xAB83C, 0xC
    .global gDataPtr_080AB848
gDataPtr_080AB848:
    .incbin "baserom.gba", 0xAB848, 0x18
    .global gDataPtr_080AB860
gDataPtr_080AB860:
    .incbin "baserom.gba", 0xAB860, 0x18
    .global gDataPtr_080AB878
gDataPtr_080AB878:
    .incbin "baserom.gba", 0xAB878, 0x18
    .global gDataPtr_080AB890
gDataPtr_080AB890:
    .incbin "baserom.gba", 0xAB890, 0x18
    .global gDataPtr_080AB8A8
gDataPtr_080AB8A8:
    .incbin "baserom.gba", 0xAB8A8, 0xC
    .global gDataPtr_080AB8B4
gDataPtr_080AB8B4:
    .incbin "baserom.gba", 0xAB8B4, 0x10
    .global gDataPtr_080AB8C4
gDataPtr_080AB8C4:
    .incbin "baserom.gba", 0xAB8C4, 0x8
    .global gDataPtr_080AB8CC
gDataPtr_080AB8CC:
    .incbin "baserom.gba", 0xAB8CC, 0x14
    .global gDataPtr_080AB8E0
gDataPtr_080AB8E0:
    .incbin "baserom.gba", 0xAB8E0, 0x10
    .global gDataPtr_080AB8F0
gDataPtr_080AB8F0:
    .incbin "baserom.gba", 0xAB8F0, 0x20
    .global gDataPtr_080AB910
gDataPtr_080AB910:
    .incbin "baserom.gba", 0xAB910, 0xC
    .global gDataPtr_080AB91C
gDataPtr_080AB91C:
    .incbin "baserom.gba", 0xAB91C, 0x10
    .global gDataPtr_080AB92C
gDataPtr_080AB92C:
    .incbin "baserom.gba", 0xAB92C, 0x18
    .global gDataPtr_080AB944
gDataPtr_080AB944:
    .incbin "baserom.gba", 0xAB944, 0x14
    .global gDataPtr_080AB958
gDataPtr_080AB958:
    .incbin "baserom.gba", 0xAB958, 0x18
    .global gDataPtr_080AB970
gDataPtr_080AB970:
    .incbin "baserom.gba", 0xAB970, 0x10
    .global gDataPtr_080AB980
gDataPtr_080AB980:
    .incbin "baserom.gba", 0xAB980, 0x10
    .global gDataPtr_080AB990
gDataPtr_080AB990:
    .incbin "baserom.gba", 0xAB990, 0xC
    .global gDataPtr_080AB99C
gDataPtr_080AB99C:
    .incbin "baserom.gba", 0xAB99C, 0xC
    .global gDataPtr_080AB9A8
gDataPtr_080AB9A8:
    .incbin "baserom.gba", 0xAB9A8, 0x10
    .global gDataPtr_080AB9B8
gDataPtr_080AB9B8:
    .incbin "baserom.gba", 0xAB9B8, 0x10
    .global gDataPtr_080AB9C8
gDataPtr_080AB9C8:
    .incbin "baserom.gba", 0xAB9C8, 0x10
    .global gDataPtr_080AB9D8
gDataPtr_080AB9D8:
    .incbin "baserom.gba", 0xAB9D8, 0x10
    .global gDataPtr_080AB9E8
gDataPtr_080AB9E8:
    .incbin "baserom.gba", 0xAB9E8, 0xC
    .global gDataPtr_080AB9F4
gDataPtr_080AB9F4:
    .incbin "baserom.gba", 0xAB9F4, 0x14
    .global gDataPtr_080ABA08
gDataPtr_080ABA08:
    .incbin "baserom.gba", 0xABA08, 0x10
    .global gDataPtr_080ABA18
gDataPtr_080ABA18:
    .incbin "baserom.gba", 0xABA18, 0x14
    .global gDataPtr_080ABA2C
gDataPtr_080ABA2C:
    .incbin "baserom.gba", 0xABA2C, 0x14
    .global gDataPtr_080ABA40
gDataPtr_080ABA40:
    .incbin "baserom.gba", 0xABA40, 0x14
    .global gDataPtr_080ABA54
gDataPtr_080ABA54:
    .incbin "baserom.gba", 0xABA54, 0x18
    .global gDataPtr_080ABA6C
gDataPtr_080ABA6C:
    .incbin "baserom.gba", 0xABA6C, 0x14
    .global gDataPtr_080ABA80
gDataPtr_080ABA80:
    .incbin "baserom.gba", 0xABA80, 0x14
    .global gDataPtr_080ABA94
gDataPtr_080ABA94:
    .incbin "baserom.gba", 0xABA94, 0x14
    .global gDataPtr_080ABAA8
gDataPtr_080ABAA8:
    .incbin "baserom.gba", 0xABAA8, 0x14
    .global gDataPtr_080ABABC
gDataPtr_080ABABC:
    .incbin "baserom.gba", 0xABABC, 0xC
    .global gDataPtr_080ABAC8
gDataPtr_080ABAC8:
    .incbin "baserom.gba", 0xABAC8, 0xC
    .global gDataPtr_080ABAD4
gDataPtr_080ABAD4:
    .incbin "baserom.gba", 0xABAD4, 0x10
    .global gDataPtr_080ABAE4
gDataPtr_080ABAE4:
    .incbin "baserom.gba", 0xABAE4, 0x1C
    .global gDataPtr_080ABB00
gDataPtr_080ABB00:
    .incbin "baserom.gba", 0xABB00, 0x10
    .global gDataPtr_080ABB10
gDataPtr_080ABB10:
    .incbin "baserom.gba", 0xABB10, 0xC
    .global gDataPtr_080ABB1C
gDataPtr_080ABB1C:
    .incbin "baserom.gba", 0xABB1C, 0xC
    .global gDataPtr_080ABB28
gDataPtr_080ABB28:
    .incbin "baserom.gba", 0xABB28, 0xC
    .global gDataPtr_080ABB34
gDataPtr_080ABB34:
    .incbin "baserom.gba", 0xABB34, 0xC
    .global gDataPtr_080ABB40
gDataPtr_080ABB40:
    .incbin "baserom.gba", 0xABB40, 0xC
    .global gDataPtr_080ABB4C
gDataPtr_080ABB4C:
    .incbin "baserom.gba", 0xABB4C, 0xC
    .global gDataPtr_080ABB58
gDataPtr_080ABB58:
    .incbin "baserom.gba", 0xABB58, 0x8
    .global gDataPtr_080ABB60
gDataPtr_080ABB60:
    .incbin "baserom.gba", 0xABB60, 0xC
    .global gDataPtr_080ABB6C
gDataPtr_080ABB6C:
    .incbin "baserom.gba", 0xABB6C, 0x14
    .global gDataPtr_080ABB80
gDataPtr_080ABB80:
    .incbin "baserom.gba", 0xABB80, 0x14
    .global gDataPtr_080ABB94
gDataPtr_080ABB94:
    .incbin "baserom.gba", 0xABB94, 0x8
    .global gDataPtr_080ABB9C
gDataPtr_080ABB9C:
    .incbin "baserom.gba", 0xABB9C, 0x18
    .global gDataPtr_080ABBB4
gDataPtr_080ABBB4:
    .incbin "baserom.gba", 0xABBB4, 0xC
    .global gDataPtr_080ABBC0
gDataPtr_080ABBC0:
    .incbin "baserom.gba", 0xABBC0, 0x14
    .global gDataPtr_080ABBD4
gDataPtr_080ABBD4:
    .incbin "baserom.gba", 0xABBD4, 0x8
    .global gDataPtr_080ABBDC
gDataPtr_080ABBDC:
    .incbin "baserom.gba", 0xABBDC, 0x18
    .global gDataPtr_080ABBF4
gDataPtr_080ABBF4:
    .incbin "baserom.gba", 0xABBF4, 0x14
    .global gDataPtr_080ABC08
gDataPtr_080ABC08:
    .incbin "baserom.gba", 0xABC08, 0xC
    .global gDataPtr_080ABC14
gDataPtr_080ABC14:
    .incbin "baserom.gba", 0xABC14, 0x10
    .global gDataPtr_080ABC24
gDataPtr_080ABC24:
    .incbin "baserom.gba", 0xABC24, 0x18
    .global gDataPtr_080ABC3C
gDataPtr_080ABC3C:
    .incbin "baserom.gba", 0xABC3C, 0x10
    .global gDataPtr_080ABC4C
gDataPtr_080ABC4C:
    .incbin "baserom.gba", 0xABC4C, 0x18
    .global gDataPtr_080ABC64
gDataPtr_080ABC64:
    .incbin "baserom.gba", 0xABC64, 0x8
    .global gDataPtr_080ABC6C
gDataPtr_080ABC6C:
    .incbin "baserom.gba", 0xABC6C, 0xC
    .global gDataPtr_080ABC78
gDataPtr_080ABC78:
    .incbin "baserom.gba", 0xABC78, 0x10
    .global gDataPtr_080ABC88
gDataPtr_080ABC88:
    .incbin "baserom.gba", 0xABC88, 0x10
    .global gDataPtr_080ABC98
gDataPtr_080ABC98:
    .incbin "baserom.gba", 0xABC98, 0xC
    .global gDataPtr_080ABCA4
gDataPtr_080ABCA4:
    .incbin "baserom.gba", 0xABCA4, 0x10
    .global gDataPtr_080ABCB4
gDataPtr_080ABCB4:
    .incbin "baserom.gba", 0xABCB4, 0x14
    .global gDataPtr_080ABCC8
gDataPtr_080ABCC8:
    .incbin "baserom.gba", 0xABCC8, 0x18
    .global gDataPtr_080ABCE0
gDataPtr_080ABCE0:
    .incbin "baserom.gba", 0xABCE0, 0x10
    .global gDataPtr_080ABCF0
gDataPtr_080ABCF0:
    .incbin "baserom.gba", 0xABCF0, 0x20
    .global gDataPtr_080ABD10
gDataPtr_080ABD10:
    .incbin "baserom.gba", 0xABD10, 0xC
    .global gDataPtr_080ABD1C
gDataPtr_080ABD1C:
    .incbin "baserom.gba", 0xABD1C, 0x18
    .global gDataPtr_080ABD34
gDataPtr_080ABD34:
    .incbin "baserom.gba", 0xABD34, 0x8
    .global gDataPtr_080ABD3C
gDataPtr_080ABD3C:
    .incbin "baserom.gba", 0xABD3C, 0x18
    .global gDataPtr_080ABD54
gDataPtr_080ABD54:
    .incbin "baserom.gba", 0xABD54, 0x18
    .global gDataPtr_080ABD6C
gDataPtr_080ABD6C:
    .incbin "baserom.gba", 0xABD6C, 0x14
    .global gDataPtr_080ABD80
gDataPtr_080ABD80:
    .incbin "baserom.gba", 0xABD80, 0x8
    .global gDataPtr_080ABD88
gDataPtr_080ABD88:
    .incbin "baserom.gba", 0xABD88, 0x14
    .global gDataPtr_080ABD9C
gDataPtr_080ABD9C:
    .incbin "baserom.gba", 0xABD9C, 0x10
    .global gDataPtr_080ABDAC
gDataPtr_080ABDAC:
    .incbin "baserom.gba", 0xABDAC, 0x18
    .global gDataPtr_080ABDC4
gDataPtr_080ABDC4:
    .incbin "baserom.gba", 0xABDC4, 0x10
    .global gDataPtr_080ABDD4
gDataPtr_080ABDD4:
    .incbin "baserom.gba", 0xABDD4, 0xC
    .global gDataPtr_080ABDE0
gDataPtr_080ABDE0:
    .incbin "baserom.gba", 0xABDE0, 0x14
    .global gDataPtr_080ABDF4
gDataPtr_080ABDF4:
    .incbin "baserom.gba", 0xABDF4, 0x10
    .global gDataPtr_080ABE04
gDataPtr_080ABE04:
    .incbin "baserom.gba", 0xABE04, 0x10
    .global gDataPtr_080ABE14
gDataPtr_080ABE14:
    .incbin "baserom.gba", 0xABE14, 0xC
    .global gDataPtr_080ABE20
gDataPtr_080ABE20:
    .incbin "baserom.gba", 0xABE20, 0x8
    .global gDataPtr_080ABE28
gDataPtr_080ABE28:
    .incbin "baserom.gba", 0xABE28, 0x10
    .global gDataPtr_080ABE38
gDataPtr_080ABE38:
    .incbin "baserom.gba", 0xABE38, 0x10
    .global gDataPtr_080ABE48
gDataPtr_080ABE48:
    .incbin "baserom.gba", 0xABE48, 0x10
    .global gDataPtr_080ABE58
gDataPtr_080ABE58:
    .incbin "baserom.gba", 0xABE58, 0xC
    .global gDataPtr_080ABE64
gDataPtr_080ABE64:
    .incbin "baserom.gba", 0xABE64, 0x10
    .global gDataPtr_080ABE74
gDataPtr_080ABE74:
    .incbin "baserom.gba", 0xABE74, 0x20
    .global gDataPtr_080ABE94
gDataPtr_080ABE94:
    .incbin "baserom.gba", 0xABE94, 0x14
    .global gDataPtr_080ABEA8
gDataPtr_080ABEA8:
    .incbin "baserom.gba", 0xABEA8, 0x10
    .global gDataPtr_080ABEB8
gDataPtr_080ABEB8:
    .incbin "baserom.gba", 0xABEB8, 0xC
    .global gDataPtr_080ABEC4
gDataPtr_080ABEC4:
    .incbin "baserom.gba", 0xABEC4, 0x14
    .global gDataPtr_080ABED8
gDataPtr_080ABED8:
    .incbin "baserom.gba", 0xABED8, 0x14
    .global gDataPtr_080ABEEC
gDataPtr_080ABEEC:
    .incbin "baserom.gba", 0xABEEC, 0x18
    .global gDataPtr_080ABF04
gDataPtr_080ABF04:
    .incbin "baserom.gba", 0xABF04, 0x14
    .global gDataPtr_080ABF18
gDataPtr_080ABF18:
    .incbin "baserom.gba", 0xABF18, 0xC
    .global gDataPtr_080ABF24
gDataPtr_080ABF24:
    .incbin "baserom.gba", 0xABF24, 0xC
    .global gDataPtr_080ABF30
gDataPtr_080ABF30:
    .incbin "baserom.gba", 0xABF30, 0xC
    .global gDataPtr_080ABF3C
gDataPtr_080ABF3C:
    .incbin "baserom.gba", 0xABF3C, 0xC
    .global gDataPtr_080ABF48
gDataPtr_080ABF48:
    .incbin "baserom.gba", 0xABF48, 0x10
    .global gDataPtr_080ABF58
gDataPtr_080ABF58:
    .incbin "baserom.gba", 0xABF58, 0xC
    .global gDataPtr_080ABF64
gDataPtr_080ABF64:
    .incbin "baserom.gba", 0xABF64, 0x14
    .global gDataPtr_080ABF78
gDataPtr_080ABF78:
    .incbin "baserom.gba", 0xABF78, 0x14
    .global gDataPtr_080ABF8C
gDataPtr_080ABF8C:
    .incbin "baserom.gba", 0xABF8C, 0xC
    .global gDataPtr_080ABF98
gDataPtr_080ABF98:
    .incbin "baserom.gba", 0xABF98, 0x10
    .global gDataPtr_080ABFA8
gDataPtr_080ABFA8:
    .incbin "baserom.gba", 0xABFA8, 0xC
    .global gDataPtr_080ABFB4
gDataPtr_080ABFB4:
    .incbin "baserom.gba", 0xABFB4, 0x14
    .global gDataPtr_080ABFC8
gDataPtr_080ABFC8:
    .incbin "baserom.gba", 0xABFC8, 0x10
    .global gDataPtr_080ABFD8
gDataPtr_080ABFD8:
    .incbin "baserom.gba", 0xABFD8, 0x8
    .global gDataPtr_080ABFE0
gDataPtr_080ABFE0:
    .incbin "baserom.gba", 0xABFE0, 0xC
    .global gDataPtr_080ABFEC
gDataPtr_080ABFEC:
    .incbin "baserom.gba", 0xABFEC, 0x14
    .global gDataPtr_080AC000
gDataPtr_080AC000:
    .incbin "baserom.gba", 0xAC000, 0x14
    .global gDataPtr_080AC014
gDataPtr_080AC014:
    .incbin "baserom.gba", 0xAC014, 0xC
    .global gDataPtr_080AC020
gDataPtr_080AC020:
    .incbin "baserom.gba", 0xAC020, 0x14
    .global gDataPtr_080AC034
gDataPtr_080AC034:
    .incbin "baserom.gba", 0xAC034, 0x8
    .global gDataPtr_080AC03C
gDataPtr_080AC03C:
    .incbin "baserom.gba", 0xAC03C, 0x14
    .global gDataPtr_080AC050
gDataPtr_080AC050:
    .incbin "baserom.gba", 0xAC050, 0xC
    .global gDataPtr_080AC05C
gDataPtr_080AC05C:
    .incbin "baserom.gba", 0xAC05C, 0x14
    .global gDataPtr_080AC070
gDataPtr_080AC070:
    .incbin "baserom.gba", 0xAC070, 0x1C
    .global gDataPtr_080AC08C
gDataPtr_080AC08C:
    .incbin "baserom.gba", 0xAC08C, 0x8
    .global gDataPtr_080AC094
gDataPtr_080AC094:
    .incbin "baserom.gba", 0xAC094, 0x14
    .global gDataPtr_080AC0A8
gDataPtr_080AC0A8:
    .incbin "baserom.gba", 0xAC0A8, 0x14
    .global gDataPtr_080AC0BC
gDataPtr_080AC0BC:
    .incbin "baserom.gba", 0xAC0BC, 0x8
    .global gDataPtr_080AC0C4
gDataPtr_080AC0C4:
    .incbin "baserom.gba", 0xAC0C4, 0xC
    .global gDataPtr_080AC0D0
gDataPtr_080AC0D0:
    .incbin "baserom.gba", 0xAC0D0, 0x20
    .global gDataPtr_080AC0F0
gDataPtr_080AC0F0:
    .incbin "baserom.gba", 0xAC0F0, 0xC
    .global gDataPtr_080AC0FC
gDataPtr_080AC0FC:
    .incbin "baserom.gba", 0xAC0FC, 0xC
    .global gDataPtr_080AC108
gDataPtr_080AC108:
    .incbin "baserom.gba", 0xAC108, 0x10
    .global gDataPtr_080AC118
gDataPtr_080AC118:
    .incbin "baserom.gba", 0xAC118, 0x10
    .global gDataPtr_080AC128
gDataPtr_080AC128:
    .incbin "baserom.gba", 0xAC128, 0xC
    .global gDataPtr_080AC134
gDataPtr_080AC134:
    .incbin "baserom.gba", 0xAC134, 0xC
    .global gDataPtr_080AC140
gDataPtr_080AC140:
    .incbin "baserom.gba", 0xAC140, 0x10
    .global gDataPtr_080AC150
gDataPtr_080AC150:
    .incbin "baserom.gba", 0xAC150, 0x10
    .global gDataPtr_080AC160
gDataPtr_080AC160:
    .incbin "baserom.gba", 0xAC160, 0x14
    .global gDataPtr_080AC174
gDataPtr_080AC174:
    .incbin "baserom.gba", 0xAC174, 0x10
    .global gDataPtr_080AC184
gDataPtr_080AC184:
    .incbin "baserom.gba", 0xAC184, 0x14
    .global gDataPtr_080AC198
gDataPtr_080AC198:
    .incbin "baserom.gba", 0xAC198, 0x18
    .global gDataPtr_080AC1B0
gDataPtr_080AC1B0:
    .incbin "baserom.gba", 0xAC1B0, 0xC
    .global gDataPtr_080AC1BC
gDataPtr_080AC1BC:
    .incbin "baserom.gba", 0xAC1BC, 0xC
    .global gDataPtr_080AC1C8
gDataPtr_080AC1C8:
    .incbin "baserom.gba", 0xAC1C8, 0x14
    .global gDataPtr_080AC1DC
gDataPtr_080AC1DC:
    .incbin "baserom.gba", 0xAC1DC, 0x14
    .global gDataPtr_080AC1F0
gDataPtr_080AC1F0:
    .incbin "baserom.gba", 0xAC1F0, 0x18
    .global gDataPtr_080AC208
gDataPtr_080AC208:
    .incbin "baserom.gba", 0xAC208, 0x1C
    .global gDataPtr_080AC224
gDataPtr_080AC224:
    .incbin "baserom.gba", 0xAC224, 0x14
    .global gDataPtr_080AC238
gDataPtr_080AC238:
    .incbin "baserom.gba", 0xAC238, 0x10
    .global gDataPtr_080AC248
gDataPtr_080AC248:
    .incbin "baserom.gba", 0xAC248, 0x18
    .global gDataPtr_080AC260
gDataPtr_080AC260:
    .incbin "baserom.gba", 0xAC260, 0xC
    .global gDataPtr_080AC26C
gDataPtr_080AC26C:
    .incbin "baserom.gba", 0xAC26C, 0xC
    .global gDataPtr_080AC278
gDataPtr_080AC278:
    .incbin "baserom.gba", 0xAC278, 0x18
    .global gDataPtr_080AC290
gDataPtr_080AC290:
    .incbin "baserom.gba", 0xAC290, 0x10
    .global gDataPtr_080AC2A0
gDataPtr_080AC2A0:
    .incbin "baserom.gba", 0xAC2A0, 0x8
    .global gDataPtr_080AC2A8
gDataPtr_080AC2A8:
    .incbin "baserom.gba", 0xAC2A8, 0x20
    .global gDataPtr_080AC2C8
gDataPtr_080AC2C8:
    .incbin "baserom.gba", 0xAC2C8, 0x10
    .global gDataPtr_080AC2D8
gDataPtr_080AC2D8:
    .incbin "baserom.gba", 0xAC2D8, 0x10
    .global gDataPtr_080AC2E8
gDataPtr_080AC2E8:
    .incbin "baserom.gba", 0xAC2E8, 0x14
    .global gDataPtr_080AC2FC
gDataPtr_080AC2FC:
    .incbin "baserom.gba", 0xAC2FC, 0x14
    .global gDataPtr_080AC310
gDataPtr_080AC310:
    .incbin "baserom.gba", 0xAC310, 0x14
    .global gDataPtr_080AC324
gDataPtr_080AC324:
    .incbin "baserom.gba", 0xAC324, 0x8
    .global gDataPtr_080AC32C
gDataPtr_080AC32C:
    .incbin "baserom.gba", 0xAC32C, 0x14
    .global gDataPtr_080AC340
gDataPtr_080AC340:
    .incbin "baserom.gba", 0xAC340, 0x10
    .global gDataPtr_080AC350
gDataPtr_080AC350:
    .incbin "baserom.gba", 0xAC350, 0xC
    .global gDataPtr_080AC35C
gDataPtr_080AC35C:
    .incbin "baserom.gba", 0xAC35C, 0x14
    .global gDataPtr_080AC370
gDataPtr_080AC370:
    .incbin "baserom.gba", 0xAC370, 0x18
    .global gDataPtr_080AC388
gDataPtr_080AC388:
    .incbin "baserom.gba", 0xAC388, 0xC
    .global gDataPtr_080AC394
gDataPtr_080AC394:
    .incbin "baserom.gba", 0xAC394, 0x14
    .global gDataPtr_080AC3A8
gDataPtr_080AC3A8:
    .incbin "baserom.gba", 0xAC3A8, 0xC
    .global gDataPtr_080AC3B4
gDataPtr_080AC3B4:
    .incbin "baserom.gba", 0xAC3B4, 0x10
    .global gDataPtr_080AC3C4
gDataPtr_080AC3C4:
    .incbin "baserom.gba", 0xAC3C4, 0x18
    .global gDataPtr_080AC3DC
gDataPtr_080AC3DC:
    .incbin "baserom.gba", 0xAC3DC, 0xC
    .global gDataPtr_080AC3E8
gDataPtr_080AC3E8:
    .incbin "baserom.gba", 0xAC3E8, 0x24
    .global gDataPtr_080AC40C
gDataPtr_080AC40C:
    .incbin "baserom.gba", 0xAC40C, 0x8
    .global gDataPtr_080AC414
gDataPtr_080AC414:
    .incbin "baserom.gba", 0xAC414, 0x10
    .global gDataPtr_080AC424
gDataPtr_080AC424:
    .incbin "baserom.gba", 0xAC424, 0x14
    .global gDataPtr_080AC438
gDataPtr_080AC438:
    .incbin "baserom.gba", 0xAC438, 0xC
    .global gDataPtr_080AC444
gDataPtr_080AC444:
    .incbin "baserom.gba", 0xAC444, 0x8
    .global gDataPtr_080AC44C
gDataPtr_080AC44C:
    .incbin "baserom.gba", 0xAC44C, 0x18
    .global gDataPtr_080AC464
gDataPtr_080AC464:
    .incbin "baserom.gba", 0xAC464, 0x14
    .global gDataPtr_080AC478
gDataPtr_080AC478:
    .incbin "baserom.gba", 0xAC478, 0xC
    .global gDataPtr_080AC484
gDataPtr_080AC484:
    .incbin "baserom.gba", 0xAC484, 0xC
    .global gDataPtr_080AC490
gDataPtr_080AC490:
    .incbin "baserom.gba", 0xAC490, 0x14
    .global gDataPtr_080AC4A4
gDataPtr_080AC4A4:
    .incbin "baserom.gba", 0xAC4A4, 0x8
    .global gDataPtr_080AC4AC
gDataPtr_080AC4AC:
    .incbin "baserom.gba", 0xAC4AC, 0xC
    .global gDataPtr_080AC4B8
gDataPtr_080AC4B8:
    .incbin "baserom.gba", 0xAC4B8, 0x10
    .global gDataPtr_080AC4C8
gDataPtr_080AC4C8:
    .incbin "baserom.gba", 0xAC4C8, 0x10
    .global gDataPtr_080AC4D8
gDataPtr_080AC4D8:
    .incbin "baserom.gba", 0xAC4D8, 0xC
    .global gDataPtr_080AC4E4
gDataPtr_080AC4E4:
    .incbin "baserom.gba", 0xAC4E4, 0x14
    .global gDataPtr_080AC4F8
gDataPtr_080AC4F8:
    .incbin "baserom.gba", 0xAC4F8, 0x14
    .global gDataPtr_080AC50C
gDataPtr_080AC50C:
    .incbin "baserom.gba", 0xAC50C, 0xC
    .global gDataPtr_080AC518
gDataPtr_080AC518:
    .incbin "baserom.gba", 0xAC518, 0x14
    .global gDataPtr_080AC52C
gDataPtr_080AC52C:
    .incbin "baserom.gba", 0xAC52C, 0x14
    .global gDataPtr_080AC540
gDataPtr_080AC540:
    .incbin "baserom.gba", 0xAC540, 0xC
    .global gDataPtr_080AC54C
gDataPtr_080AC54C:
    .incbin "baserom.gba", 0xAC54C, 0x20
    .global gDataPtr_080AC56C
gDataPtr_080AC56C:
    .incbin "baserom.gba", 0xAC56C, 0x14
    .global gDataPtr_080AC580
gDataPtr_080AC580:
    .incbin "baserom.gba", 0xAC580, 0x14
    .global gDataPtr_080AC594
gDataPtr_080AC594:
    .incbin "baserom.gba", 0xAC594, 0x10
    .global gDataPtr_080AC5A4
gDataPtr_080AC5A4:
    .incbin "baserom.gba", 0xAC5A4, 0x14
    .global gDataPtr_080AC5B8
gDataPtr_080AC5B8:
    .incbin "baserom.gba", 0xAC5B8, 0x14
    .global gDataPtr_080AC5CC
gDataPtr_080AC5CC:
    .incbin "baserom.gba", 0xAC5CC, 0x14
    .global gDataPtr_080AC5E0
gDataPtr_080AC5E0:
    .incbin "baserom.gba", 0xAC5E0, 0x14
    .global gDataPtr_080AC5F4
gDataPtr_080AC5F4:
    .incbin "baserom.gba", 0xAC5F4, 0x14
    .global gDataPtr_080AC608
gDataPtr_080AC608:
    .incbin "baserom.gba", 0xAC608, 0x18
    .global gDataPtr_080AC620
gDataPtr_080AC620:
    .incbin "baserom.gba", 0xAC620, 0x10
    .global gDataPtr_080AC630
gDataPtr_080AC630:
    .incbin "baserom.gba", 0xAC630, 0x1C
    .global gDataPtr_080AC64C
gDataPtr_080AC64C:
    .incbin "baserom.gba", 0xAC64C, 0x1C
    .global gDataPtr_080AC668
gDataPtr_080AC668:
    .incbin "baserom.gba", 0xAC668, 0x18
    .global gDataPtr_080AC680
gDataPtr_080AC680:
    .incbin "baserom.gba", 0xAC680, 0x10
    .global gDataPtr_080AC690
gDataPtr_080AC690:
    .incbin "baserom.gba", 0xAC690, 0x14
    .global gDataPtr_080AC6A4
gDataPtr_080AC6A4:
    .incbin "baserom.gba", 0xAC6A4, 0x18
    .global gDataPtr_080AC6BC
gDataPtr_080AC6BC:
    .incbin "baserom.gba", 0xAC6BC, 0x10
    .global gDataPtr_080AC6CC
gDataPtr_080AC6CC:
    .incbin "baserom.gba", 0xAC6CC, 0x14
    .global gDataPtr_080AC6E0
gDataPtr_080AC6E0:
    .incbin "baserom.gba", 0xAC6E0, 0x10
    .global gDataPtr_080AC6F0
gDataPtr_080AC6F0:
    .incbin "baserom.gba", 0xAC6F0, 0x10
    .global gDataPtr_080AC700
gDataPtr_080AC700:
    .incbin "baserom.gba", 0xAC700, 0x14
    .global gDataPtr_080AC714
gDataPtr_080AC714:
    .incbin "baserom.gba", 0xAC714, 0x14
    .global gDataPtr_080AC728
gDataPtr_080AC728:
    .incbin "baserom.gba", 0xAC728, 0xC
    .global gDataPtr_080AC734
gDataPtr_080AC734:
    .incbin "baserom.gba", 0xAC734, 0x20
    .global gDataPtr_080AC754
gDataPtr_080AC754:
    .incbin "baserom.gba", 0xAC754, 0x14
    .global gDataPtr_080AC768
gDataPtr_080AC768:
    .incbin "baserom.gba", 0xAC768, 0x14
    .global gDataPtr_080AC77C
gDataPtr_080AC77C:
    .incbin "baserom.gba", 0xAC77C, 0x10
    .global gDataPtr_080AC78C
gDataPtr_080AC78C:
    .incbin "baserom.gba", 0xAC78C, 0xC
    .global gDataPtr_080AC798
gDataPtr_080AC798:
    .incbin "baserom.gba", 0xAC798, 0x10
    .global gDataPtr_080AC7A8
gDataPtr_080AC7A8:
    .incbin "baserom.gba", 0xAC7A8, 0x8
    .global gDataPtr_080AC7B0
gDataPtr_080AC7B0:
    .incbin "baserom.gba", 0xAC7B0, 0x10
    .global gDataPtr_080AC7C0
gDataPtr_080AC7C0:
    .incbin "baserom.gba", 0xAC7C0, 0x1C
    .global gDataPtr_080AC7DC
gDataPtr_080AC7DC:
    .incbin "baserom.gba", 0xAC7DC, 0xC
    .global gDataPtr_080AC7E8
gDataPtr_080AC7E8:
    .incbin "baserom.gba", 0xAC7E8, 0x1C
    .global gDataPtr_080AC804
gDataPtr_080AC804:
    .incbin "baserom.gba", 0xAC804, 0x6
    .global gDataPtr_080AC80A
gDataPtr_080AC80A:
    .incbin "baserom.gba", 0xAC80A, 0xE
    .global gDataPtr_080AC818
gDataPtr_080AC818:
    .incbin "baserom.gba", 0xAC818, 0xC
    .global gDataPtr_080AC824
gDataPtr_080AC824:
    .incbin "baserom.gba", 0xAC824, 0x10
    .global gDataPtr_080AC834
gDataPtr_080AC834:
    .incbin "baserom.gba", 0xAC834, 0x10
    .global gDataPtr_080AC844
gDataPtr_080AC844:
    .incbin "baserom.gba", 0xAC844, 0xC
    .global gDataPtr_080AC850
gDataPtr_080AC850:
    .incbin "baserom.gba", 0xAC850, 0x10
    .global gDataPtr_080AC860
gDataPtr_080AC860:
    .incbin "baserom.gba", 0xAC860, 0x10
    .global gDataPtr_080AC870
gDataPtr_080AC870:
    .incbin "baserom.gba", 0xAC870, 0xC
    .global gDataPtr_080AC87C
gDataPtr_080AC87C:
    .incbin "baserom.gba", 0xAC87C, 0xC
    .global gDataPtr_080AC888
gDataPtr_080AC888:
    .incbin "baserom.gba", 0xAC888, 0x10
    .global gDataPtr_080AC898
gDataPtr_080AC898:
    .incbin "baserom.gba", 0xAC898, 0x10
    .global gDataPtr_080AC8A8
gDataPtr_080AC8A8:
    .incbin "baserom.gba", 0xAC8A8, 0x14
    .global gDataPtr_080AC8BC
gDataPtr_080AC8BC:
    .incbin "baserom.gba", 0xAC8BC, 0x8
    .global gDataPtr_080AC8C4
gDataPtr_080AC8C4:
    .incbin "baserom.gba", 0xAC8C4, 0x1C
    .global gDataPtr_080AC8E0
gDataPtr_080AC8E0:
    .incbin "baserom.gba", 0xAC8E0, 0x10
    .global gDataPtr_080AC8F0
gDataPtr_080AC8F0:
    .incbin "baserom.gba", 0xAC8F0, 0x10
    .global gDataPtr_080AC900
gDataPtr_080AC900:
    .incbin "baserom.gba", 0xAC900, 0x14
    .global gDataPtr_080AC914
gDataPtr_080AC914:
    .incbin "baserom.gba", 0xAC914, 0x14
    .global gDataPtr_080AC928
gDataPtr_080AC928:
    .incbin "baserom.gba", 0xAC928, 0x14
    .global gDataPtr_080AC93C
gDataPtr_080AC93C:
    .incbin "baserom.gba", 0xAC93C, 0x14
    .global gDataPtr_080AC950
gDataPtr_080AC950:
    .incbin "baserom.gba", 0xAC950, 0x4
    .global gDataPtr_080AC954
gDataPtr_080AC954:
    .incbin "baserom.gba", 0xAC954, 0x4
    .global gDataPtr_080AC958
gDataPtr_080AC958:
    .incbin "baserom.gba", 0xAC958, 0x8
    .global gDataPtr_080AC960
gDataPtr_080AC960:
    .incbin "baserom.gba", 0xAC960, 0x4
    .global gDataPtr_080AC964
gDataPtr_080AC964:
    .incbin "baserom.gba", 0xAC964, 0x8
    .global gDataPtr_080AC96C
gDataPtr_080AC96C:
    .incbin "baserom.gba", 0xAC96C, 0x4
    .global gDataPtr_080AC970
gDataPtr_080AC970:
    .incbin "baserom.gba", 0xAC970, 0x18
    .global gDataPtr_080AC988
gDataPtr_080AC988:
    .incbin "baserom.gba", 0xAC988, 0x10
    .global gDataPtr_080AC998
gDataPtr_080AC998:
    .incbin "baserom.gba", 0xAC998, 0x14
    .global gDataPtr_080AC9AC
gDataPtr_080AC9AC:
    .incbin "baserom.gba", 0xAC9AC, 0xC
    .global gDataPtr_080AC9B8
gDataPtr_080AC9B8:
    .incbin "baserom.gba", 0xAC9B8, 0x10
    .global gDataPtr_080AC9C8
gDataPtr_080AC9C8:
    .incbin "baserom.gba", 0xAC9C8, 0x8
    .global gDataPtr_080AC9D0
gDataPtr_080AC9D0:
    .incbin "baserom.gba", 0xAC9D0, 0xC
    .global gDataPtr_080AC9DC
gDataPtr_080AC9DC:
    .incbin "baserom.gba", 0xAC9DC, 0x8
    .global gDataPtr_080AC9E4
gDataPtr_080AC9E4:
    .incbin "baserom.gba", 0xAC9E4, 0x10
    .global gDataPtr_080AC9F4
gDataPtr_080AC9F4:
    .incbin "baserom.gba", 0xAC9F4, 0x10
    .global gDataPtr_080ACA04
gDataPtr_080ACA04:
    .incbin "baserom.gba", 0xACA04, 0xC
    .global gDataPtr_080ACA10
gDataPtr_080ACA10:
    .incbin "baserom.gba", 0xACA10, 0x18
    .global gDataPtr_080ACA28
gDataPtr_080ACA28:
    .incbin "baserom.gba", 0xACA28, 0x18
    .global gDataPtr_080ACA40
gDataPtr_080ACA40:
    .incbin "baserom.gba", 0xACA40, 0x8
    .global gDataPtr_080ACA48
gDataPtr_080ACA48:
    .incbin "baserom.gba", 0xACA48, 0x10
    .global gDataPtr_080ACA58
gDataPtr_080ACA58:
    .incbin "baserom.gba", 0xACA58, 0x10
    .global gDataPtr_080ACA68
gDataPtr_080ACA68:
    .incbin "baserom.gba", 0xACA68, 0x8
    .global gDataPtr_080ACA70
gDataPtr_080ACA70:
    .incbin "baserom.gba", 0xACA70, 0xC
    .global gDataPtr_080ACA7C
gDataPtr_080ACA7C:
    .incbin "baserom.gba", 0xACA7C, 0x10
    .global gDataPtr_080ACA8C
gDataPtr_080ACA8C:
    .incbin "baserom.gba", 0xACA8C, 0x8
    .global gDataPtr_080ACA94
gDataPtr_080ACA94:
    .incbin "baserom.gba", 0xACA94, 0x10
    .global gDataPtr_080ACAA4
gDataPtr_080ACAA4:
    .incbin "baserom.gba", 0xACAA4, 0xC
    .global gDataPtr_080ACAB0
gDataPtr_080ACAB0:
    .incbin "baserom.gba", 0xACAB0, 0xC
    .global gDataPtr_080ACABC
gDataPtr_080ACABC:
    .incbin "baserom.gba", 0xACABC, 0x10
    .global gDataPtr_080ACACC
gDataPtr_080ACACC:
    .incbin "baserom.gba", 0xACACC, 0x14
    .global gDataPtr_080ACAE0
gDataPtr_080ACAE0:
    .incbin "baserom.gba", 0xACAE0, 0x10
    .global gDataPtr_080ACAF0
gDataPtr_080ACAF0:
    .incbin "baserom.gba", 0xACAF0, 0x10
    .global gDataPtr_080ACB00
gDataPtr_080ACB00:
    .incbin "baserom.gba", 0xACB00, 0xC
    .global gDataPtr_080ACB0C
gDataPtr_080ACB0C:
    .incbin "baserom.gba", 0xACB0C, 0xC
    .global gDataPtr_080ACB18
gDataPtr_080ACB18:
    .incbin "baserom.gba", 0xACB18, 0xC
    .global gDataPtr_080ACB24
gDataPtr_080ACB24:
    .incbin "baserom.gba", 0xACB24, 0x8
    .global gDataPtr_080ACB2C
gDataPtr_080ACB2C:
    .incbin "baserom.gba", 0xACB2C, 0x10
    .global gDataPtr_080ACB3C
gDataPtr_080ACB3C:
    .incbin "baserom.gba", 0xACB3C, 0x20
    .global gDataPtr_080ACB5C
gDataPtr_080ACB5C:
    .incbin "baserom.gba", 0xACB5C, 0xC
    .global gDataPtr_080ACB68
gDataPtr_080ACB68:
    .incbin "baserom.gba", 0xACB68, 0x10
    .global gDataPtr_080ACB78
gDataPtr_080ACB78:
    .incbin "baserom.gba", 0xACB78, 0x14
    .global gDataPtr_080ACB8C
gDataPtr_080ACB8C:
    .incbin "baserom.gba", 0xACB8C, 0x14
    .global gDataPtr_080ACBA0
gDataPtr_080ACBA0:
    .incbin "baserom.gba", 0xACBA0, 0xC
    .global gDataPtr_080ACBAC
gDataPtr_080ACBAC:
    .incbin "baserom.gba", 0xACBAC, 0xC
    .global gDataPtr_080ACBB8
gDataPtr_080ACBB8:
    .incbin "baserom.gba", 0xACBB8, 0xC
    .global gDataPtr_080ACBC4
gDataPtr_080ACBC4:
    .incbin "baserom.gba", 0xACBC4, 0x14
    .global gDataPtr_080ACBD8
gDataPtr_080ACBD8:
    .incbin "baserom.gba", 0xACBD8, 0xC
    .global gDataPtr_080ACBE4
gDataPtr_080ACBE4:
    .incbin "baserom.gba", 0xACBE4, 0x10
    .global gDataPtr_080ACBF4
gDataPtr_080ACBF4:
    .incbin "baserom.gba", 0xACBF4, 0x14
    .global gDataPtr_080ACC08
gDataPtr_080ACC08:
    .incbin "baserom.gba", 0xACC08, 0x14
    .global gDataPtr_080ACC1C
gDataPtr_080ACC1C:
    .incbin "baserom.gba", 0xACC1C, 0x10
    .global gDataPtr_080ACC2C
gDataPtr_080ACC2C:
    .incbin "baserom.gba", 0xACC2C, 0xC
    .global gDataPtr_080ACC38
gDataPtr_080ACC38:
    .incbin "baserom.gba", 0xACC38, 0xC
    .global gDataPtr_080ACC44
gDataPtr_080ACC44:
    .incbin "baserom.gba", 0xACC44, 0x10
    .global gDataPtr_080ACC54
gDataPtr_080ACC54:
    .incbin "baserom.gba", 0xACC54, 0x18
    .global gDataPtr_080ACC6C
gDataPtr_080ACC6C:
    .incbin "baserom.gba", 0xACC6C, 0x14
    .global gDataPtr_080ACC80
gDataPtr_080ACC80:
    .incbin "baserom.gba", 0xACC80, 0xC
    .global gDataPtr_080ACC8C
gDataPtr_080ACC8C:
    .incbin "baserom.gba", 0xACC8C, 0x10
    .global gDataPtr_080ACC9C
gDataPtr_080ACC9C:
    .incbin "baserom.gba", 0xACC9C, 0xC
    .global gDataPtr_080ACCA8
gDataPtr_080ACCA8:
    .incbin "baserom.gba", 0xACCA8, 0x14
    .global gDataPtr_080ACCBC
gDataPtr_080ACCBC:
    .incbin "baserom.gba", 0xACCBC, 0xC
    .global gDataPtr_080ACCC8
gDataPtr_080ACCC8:
    .incbin "baserom.gba", 0xACCC8, 0xC
    .global gDataPtr_080ACCD4
gDataPtr_080ACCD4:
    .incbin "baserom.gba", 0xACCD4, 0xC
    .global gDataPtr_080ACCE0
gDataPtr_080ACCE0:
    .incbin "baserom.gba", 0xACCE0, 0x14
    .global gDataPtr_080ACCF4
gDataPtr_080ACCF4:
    .incbin "baserom.gba", 0xACCF4, 0x8
    .global gDataPtr_080ACCFC
gDataPtr_080ACCFC:
    .incbin "baserom.gba", 0xACCFC, 0x14
    .global gDataPtr_080ACD10
gDataPtr_080ACD10:
    .incbin "baserom.gba", 0xACD10, 0x14
    .global gDataPtr_080ACD24
gDataPtr_080ACD24:
    .incbin "baserom.gba", 0xACD24, 0x10
    .global gDataPtr_080ACD34
gDataPtr_080ACD34:
    .incbin "baserom.gba", 0xACD34, 0xC
    .global gDataPtr_080ACD40
gDataPtr_080ACD40:
    .incbin "baserom.gba", 0xACD40, 0xC
    .global gDataPtr_080ACD4C
gDataPtr_080ACD4C:
    .incbin "baserom.gba", 0xACD4C, 0x1C
    .global gDataPtr_080ACD68
gDataPtr_080ACD68:
    .incbin "baserom.gba", 0xACD68, 0x10
    .global gDataPtr_080ACD78
gDataPtr_080ACD78:
    .incbin "baserom.gba", 0xACD78, 0x10
    .global gDataPtr_080ACD88
gDataPtr_080ACD88:
    .incbin "baserom.gba", 0xACD88, 0xC
    .global gDataPtr_080ACD94
gDataPtr_080ACD94:
    .incbin "baserom.gba", 0xACD94, 0x18
    .global gDataPtr_080ACDAC
gDataPtr_080ACDAC:
    .incbin "baserom.gba", 0xACDAC, 0x18
    .global gDataPtr_080ACDC4
gDataPtr_080ACDC4:
    .incbin "baserom.gba", 0xACDC4, 0x10
    .global gDataPtr_080ACDD4
gDataPtr_080ACDD4:
    .incbin "baserom.gba", 0xACDD4, 0x18
    .global gDataPtr_080ACDEC
gDataPtr_080ACDEC:
    .incbin "baserom.gba", 0xACDEC, 0x10
    .global gDataPtr_080ACDFC
gDataPtr_080ACDFC:
    .incbin "baserom.gba", 0xACDFC, 0x18
    .global gDataPtr_080ACE14
gDataPtr_080ACE14:
    .incbin "baserom.gba", 0xACE14, 0x10
    .global gDataPtr_080ACE24
gDataPtr_080ACE24:
    .incbin "baserom.gba", 0xACE24, 0x10
    .global gDataPtr_080ACE34
gDataPtr_080ACE34:
    .incbin "baserom.gba", 0xACE34, 0x18
    .global gDataPtr_080ACE4C
gDataPtr_080ACE4C:
    .incbin "baserom.gba", 0xACE4C, 0xC
    .global gDataPtr_080ACE58
gDataPtr_080ACE58:
    .incbin "baserom.gba", 0xACE58, 0x1C
    .global gDataPtr_080ACE74
gDataPtr_080ACE74:
    .incbin "baserom.gba", 0xACE74, 0xC
    .global gDataPtr_080ACE80
gDataPtr_080ACE80:
    .incbin "baserom.gba", 0xACE80, 0x20
    .global gDataPtr_080ACEA0
gDataPtr_080ACEA0:
    .incbin "baserom.gba", 0xACEA0, 0x14
    .global gDataPtr_080ACEB4
gDataPtr_080ACEB4:
    .incbin "baserom.gba", 0xACEB4, 0xC
    .global gDataPtr_080ACEC0
gDataPtr_080ACEC0:
    .incbin "baserom.gba", 0xACEC0, 0x18
    .global gDataPtr_080ACED8
gDataPtr_080ACED8:
    .incbin "baserom.gba", 0xACED8, 0xC
    .global gDataPtr_080ACEE4
gDataPtr_080ACEE4:
    .incbin "baserom.gba", 0xACEE4, 0x18
    .global gDataPtr_080ACEFC
gDataPtr_080ACEFC:
    .incbin "baserom.gba", 0xACEFC, 0x10
    .global gDataPtr_080ACF0C
gDataPtr_080ACF0C:
    .incbin "baserom.gba", 0xACF0C, 0xC
    .global gDataPtr_080ACF18
gDataPtr_080ACF18:
    .incbin "baserom.gba", 0xACF18, 0x20
    .global gDataPtr_080ACF38
gDataPtr_080ACF38:
    .incbin "baserom.gba", 0xACF38, 0x18
    .global gDataPtr_080ACF50
gDataPtr_080ACF50:
    .incbin "baserom.gba", 0xACF50, 0x14
    .global gDataPtr_080ACF64
gDataPtr_080ACF64:
    .incbin "baserom.gba", 0xACF64, 0x8
    .global gDataPtr_080ACF6C
gDataPtr_080ACF6C:
    .incbin "baserom.gba", 0xACF6C, 0x14
    .global gDataPtr_080ACF80
gDataPtr_080ACF80:
    .incbin "baserom.gba", 0xACF80, 0x14
    .global gDataPtr_080ACF94
gDataPtr_080ACF94:
    .incbin "baserom.gba", 0xACF94, 0x14
    .global gDataPtr_080ACFA8
gDataPtr_080ACFA8:
    .incbin "baserom.gba", 0xACFA8, 0x10
    .global gDataPtr_080ACFB8
gDataPtr_080ACFB8:
    .incbin "baserom.gba", 0xACFB8, 0xC
    .global gDataPtr_080ACFC4
gDataPtr_080ACFC4:
    .incbin "baserom.gba", 0xACFC4, 0x14
    .global gDataPtr_080ACFD8
gDataPtr_080ACFD8:
    .incbin "baserom.gba", 0xACFD8, 0x14
    .global gDataPtr_080ACFEC
gDataPtr_080ACFEC:
    .incbin "baserom.gba", 0xACFEC, 0xC
    .global gDataPtr_080ACFF8
gDataPtr_080ACFF8:
    .incbin "baserom.gba", 0xACFF8, 0x8
    .global gDataPtr_080AD000
gDataPtr_080AD000:
    .incbin "baserom.gba", 0xAD000, 0x10
    .global gDataPtr_080AD010
gDataPtr_080AD010:
    .incbin "baserom.gba", 0xAD010, 0x10
    .global gDataPtr_080AD020
gDataPtr_080AD020:
    .incbin "baserom.gba", 0xAD020, 0x10
    .global gDataPtr_080AD030
gDataPtr_080AD030:
    .incbin "baserom.gba", 0xAD030, 0x14
    .global gDataPtr_080AD044
gDataPtr_080AD044:
    .incbin "baserom.gba", 0xAD044, 0x10
    .global gDataPtr_080AD054
gDataPtr_080AD054:
    .incbin "baserom.gba", 0xAD054, 0x10
    .global gDataPtr_080AD064
gDataPtr_080AD064:
    .incbin "baserom.gba", 0xAD064, 0x8
    .global gDataPtr_080AD06C
gDataPtr_080AD06C:
    .incbin "baserom.gba", 0xAD06C, 0xC
    .global gDataPtr_080AD078
gDataPtr_080AD078:
    .incbin "baserom.gba", 0xAD078, 0x10
    .global gDataPtr_080AD088
gDataPtr_080AD088:
    .incbin "baserom.gba", 0xAD088, 0x1C
    .global gDataPtr_080AD0A4
gDataPtr_080AD0A4:
    .incbin "baserom.gba", 0xAD0A4, 0x20
    .global gDataPtr_080AD0C4
gDataPtr_080AD0C4:
    .incbin "baserom.gba", 0xAD0C4, 0x18
    .global gDataPtr_080AD0DC
gDataPtr_080AD0DC:
    .incbin "baserom.gba", 0xAD0DC, 0x14
    .global gDataPtr_080AD0F0
gDataPtr_080AD0F0:
    .incbin "baserom.gba", 0xAD0F0, 0x10
    .global gDataPtr_080AD100
gDataPtr_080AD100:
    .incbin "baserom.gba", 0xAD100, 0x14
    .global gDataPtr_080AD114
gDataPtr_080AD114:
    .incbin "baserom.gba", 0xAD114, 0xC
    .global gDataPtr_080AD120
gDataPtr_080AD120:
    .incbin "baserom.gba", 0xAD120, 0x14
    .global gDataPtr_080AD134
gDataPtr_080AD134:
    .incbin "baserom.gba", 0xAD134, 0xC
    .global gDataPtr_080AD140
gDataPtr_080AD140:
    .incbin "baserom.gba", 0xAD140, 0x10
    .global gDataPtr_080AD150
gDataPtr_080AD150:
    .incbin "baserom.gba", 0xAD150, 0xC
    .global gDataPtr_080AD15C
gDataPtr_080AD15C:
    .incbin "baserom.gba", 0xAD15C, 0xC
    .global gDataPtr_080AD168
gDataPtr_080AD168:
    .incbin "baserom.gba", 0xAD168, 0x8
    .global gDataPtr_080AD170
gDataPtr_080AD170:
    .incbin "baserom.gba", 0xAD170, 0x10
    .global gDataPtr_080AD180
gDataPtr_080AD180:
    .incbin "baserom.gba", 0xAD180, 0x14
    .global gDataPtr_080AD194
gDataPtr_080AD194:
    .incbin "baserom.gba", 0xAD194, 0xC
    .global gDataPtr_080AD1A0
gDataPtr_080AD1A0:
    .incbin "baserom.gba", 0xAD1A0, 0x14
    .global gDataPtr_080AD1B4
gDataPtr_080AD1B4:
    .incbin "baserom.gba", 0xAD1B4, 0x10
    .global gDataPtr_080AD1C4
gDataPtr_080AD1C4:
    .incbin "baserom.gba", 0xAD1C4, 0xC
    .global gDataPtr_080AD1D0
gDataPtr_080AD1D0:
    .incbin "baserom.gba", 0xAD1D0, 0x14
    .global gDataPtr_080AD1E4
gDataPtr_080AD1E4:
    .incbin "baserom.gba", 0xAD1E4, 0x14
    .global gDataPtr_080AD1F8
gDataPtr_080AD1F8:
    .incbin "baserom.gba", 0xAD1F8, 0x10
    .global gDataPtr_080AD208
gDataPtr_080AD208:
    .incbin "baserom.gba", 0xAD208, 0x14
    .global gDataPtr_080AD21C
gDataPtr_080AD21C:
    .incbin "baserom.gba", 0xAD21C, 0xC
    .global gDataPtr_080AD228
gDataPtr_080AD228:
    .incbin "baserom.gba", 0xAD228, 0x8
    .global gDataPtr_080AD230
gDataPtr_080AD230:
    .incbin "baserom.gba", 0xAD230, 0xC
    .global gDataPtr_080AD23C
gDataPtr_080AD23C:
    .incbin "baserom.gba", 0xAD23C, 0xC
    .global gDataPtr_080AD248
gDataPtr_080AD248:
    .incbin "baserom.gba", 0xAD248, 0x14
    .global gDataPtr_080AD25C
gDataPtr_080AD25C:
    .incbin "baserom.gba", 0xAD25C, 0x10
    .global gDataPtr_080AD26C
gDataPtr_080AD26C:
    .incbin "baserom.gba", 0xAD26C, 0x14
    .global gDataPtr_080AD280
gDataPtr_080AD280:
    .incbin "baserom.gba", 0xAD280, 0x18
    .global gDataPtr_080AD298
gDataPtr_080AD298:
    .incbin "baserom.gba", 0xAD298, 0x18
    .global gDataPtr_080AD2B0
gDataPtr_080AD2B0:
    .incbin "baserom.gba", 0xAD2B0, 0xC
    .global gDataPtr_080AD2BC
gDataPtr_080AD2BC:
    .incbin "baserom.gba", 0xAD2BC, 0x10
    .global gDataPtr_080AD2CC
gDataPtr_080AD2CC:
    .incbin "baserom.gba", 0xAD2CC, 0xC
    .global gDataPtr_080AD2D8
gDataPtr_080AD2D8:
    .incbin "baserom.gba", 0xAD2D8, 0x14
    .global gDataPtr_080AD2EC
gDataPtr_080AD2EC:
    .incbin "baserom.gba", 0xAD2EC, 0xC
    .global gDataPtr_080AD2F8
gDataPtr_080AD2F8:
    .incbin "baserom.gba", 0xAD2F8, 0x10
    .global gDataPtr_080AD308
gDataPtr_080AD308:
    .incbin "baserom.gba", 0xAD308, 0xC
    .global gDataPtr_080AD314
gDataPtr_080AD314:
    .incbin "baserom.gba", 0xAD314, 0xC
    .global gDataPtr_080AD320
gDataPtr_080AD320:
    .incbin "baserom.gba", 0xAD320, 0x14
    .global gDataPtr_080AD334
gDataPtr_080AD334:
    .incbin "baserom.gba", 0xAD334, 0x10
    .global gDataPtr_080AD344
gDataPtr_080AD344:
    .incbin "baserom.gba", 0xAD344, 0x14
    .global gDataPtr_080AD358
gDataPtr_080AD358:
    .incbin "baserom.gba", 0xAD358, 0x10
    .global gDataPtr_080AD368
gDataPtr_080AD368:
    .incbin "baserom.gba", 0xAD368, 0x14
    .global gDataPtr_080AD37C
gDataPtr_080AD37C:
    .incbin "baserom.gba", 0xAD37C, 0xC
    .global gDataPtr_080AD388
gDataPtr_080AD388:
    .incbin "baserom.gba", 0xAD388, 0xC
    .global gDataPtr_080AD394
gDataPtr_080AD394:
    .incbin "baserom.gba", 0xAD394, 0xC
    .global gDataPtr_080AD3A0
gDataPtr_080AD3A0:
    .incbin "baserom.gba", 0xAD3A0, 0xC
    .global gDataPtr_080AD3AC
gDataPtr_080AD3AC:
    .incbin "baserom.gba", 0xAD3AC, 0xC
    .global gDataPtr_080AD3B8
gDataPtr_080AD3B8:
    .incbin "baserom.gba", 0xAD3B8, 0xC
    .global gDataPtr_080AD3C4
gDataPtr_080AD3C4:
    .incbin "baserom.gba", 0xAD3C4, 0xC
    .global gDataPtr_080AD3D0
gDataPtr_080AD3D0:
    .incbin "baserom.gba", 0xAD3D0, 0xC
    .global gDataPtr_080AD3DC
gDataPtr_080AD3DC:
    .incbin "baserom.gba", 0xAD3DC, 0x1C
    .global gDataPtr_080AD3F8
gDataPtr_080AD3F8:
    .incbin "baserom.gba", 0xAD3F8, 0x10
    .global gDataPtr_080AD408
gDataPtr_080AD408:
    .incbin "baserom.gba", 0xAD408, 0x18
    .global gDataPtr_080AD420
gDataPtr_080AD420:
    .incbin "baserom.gba", 0xAD420, 0xC
    .global gDataPtr_080AD42C
gDataPtr_080AD42C:
    .incbin "baserom.gba", 0xAD42C, 0x10
    .global gDataPtr_080AD43C
gDataPtr_080AD43C:
    .incbin "baserom.gba", 0xAD43C, 0x10
    .global gDataPtr_080AD44C
gDataPtr_080AD44C:
    .incbin "baserom.gba", 0xAD44C, 0x14
    .global gDataPtr_080AD460
gDataPtr_080AD460:
    .incbin "baserom.gba", 0xAD460, 0x10
    .global gDataPtr_080AD470
gDataPtr_080AD470:
    .incbin "baserom.gba", 0xAD470, 0x8
    .global gDataPtr_080AD478
gDataPtr_080AD478:
    .incbin "baserom.gba", 0xAD478, 0x10
    .global gDataPtr_080AD488
gDataPtr_080AD488:
    .incbin "baserom.gba", 0xAD488, 0xC
    .global gDataPtr_080AD494
gDataPtr_080AD494:
    .incbin "baserom.gba", 0xAD494, 0x14
    .global gDataPtr_080AD4A8
gDataPtr_080AD4A8:
    .incbin "baserom.gba", 0xAD4A8, 0x14
    .global gDataPtr_080AD4BC
gDataPtr_080AD4BC:
    .incbin "baserom.gba", 0xAD4BC, 0x10
    .global gDataPtr_080AD4CC
gDataPtr_080AD4CC:
    .incbin "baserom.gba", 0xAD4CC, 0x14
    .global gDataPtr_080AD4E0
gDataPtr_080AD4E0:
    .incbin "baserom.gba", 0xAD4E0, 0xC
    .global gDataPtr_080AD4EC
gDataPtr_080AD4EC:
    .incbin "baserom.gba", 0xAD4EC, 0x18
    .global gDataPtr_080AD504
gDataPtr_080AD504:
    .incbin "baserom.gba", 0xAD504, 0xC
    .global gDataPtr_080AD510
gDataPtr_080AD510:
    .incbin "baserom.gba", 0xAD510, 0x14
    .global gDataPtr_080AD524
gDataPtr_080AD524:
    .incbin "baserom.gba", 0xAD524, 0xC
    .global gDataPtr_080AD530
gDataPtr_080AD530:
    .incbin "baserom.gba", 0xAD530, 0xC
    .global gDataPtr_080AD53C
gDataPtr_080AD53C:
    .incbin "baserom.gba", 0xAD53C, 0x10
    .global gDataPtr_080AD54C
gDataPtr_080AD54C:
    .incbin "baserom.gba", 0xAD54C, 0x18
    .global gDataPtr_080AD564
gDataPtr_080AD564:
    .incbin "baserom.gba", 0xAD564, 0xC
    .global gDataPtr_080AD570
gDataPtr_080AD570:
    .incbin "baserom.gba", 0xAD570, 0x10
    .global gDataPtr_080AD580
gDataPtr_080AD580:
    .incbin "baserom.gba", 0xAD580, 0x10
    .global gDataPtr_080AD590
gDataPtr_080AD590:
    .incbin "baserom.gba", 0xAD590, 0x10
    .global gDataPtr_080AD5A0
gDataPtr_080AD5A0:
    .incbin "baserom.gba", 0xAD5A0, 0x18
    .global gDataPtr_080AD5B8
gDataPtr_080AD5B8:
    .incbin "baserom.gba", 0xAD5B8, 0x18
    .global gDataPtr_080AD5D0
gDataPtr_080AD5D0:
    .incbin "baserom.gba", 0xAD5D0, 0x10
    .global gDataPtr_080AD5E0
gDataPtr_080AD5E0:
    .incbin "baserom.gba", 0xAD5E0, 0xC
    .global gDataPtr_080AD5EC
gDataPtr_080AD5EC:
    .incbin "baserom.gba", 0xAD5EC, 0x14
    .global gDataPtr_080AD600
gDataPtr_080AD600:
    .incbin "baserom.gba", 0xAD600, 0x14
    .global gDataPtr_080AD614
gDataPtr_080AD614:
    .incbin "baserom.gba", 0xAD614, 0x1C
    .global gDataPtr_080AD630
gDataPtr_080AD630:
    .incbin "baserom.gba", 0xAD630, 0x10
    .global gDataPtr_080AD640
gDataPtr_080AD640:
    .incbin "baserom.gba", 0xAD640, 0x18
    .global gDataPtr_080AD658
gDataPtr_080AD658:
    .incbin "baserom.gba", 0xAD658, 0x8
    .global gDataPtr_080AD660
gDataPtr_080AD660:
    .incbin "baserom.gba", 0xAD660, 0xC
    .global gDataPtr_080AD66C
gDataPtr_080AD66C:
    .incbin "baserom.gba", 0xAD66C, 0xC
    .global gDataPtr_080AD678
gDataPtr_080AD678:
    .incbin "baserom.gba", 0xAD678, 0x14
    .global gDataPtr_080AD68C
gDataPtr_080AD68C:
    .incbin "baserom.gba", 0xAD68C, 0x14
    .global gDataPtr_080AD6A0
gDataPtr_080AD6A0:
    .incbin "baserom.gba", 0xAD6A0, 0x10
    .global gDataPtr_080AD6B0
gDataPtr_080AD6B0:
    .incbin "baserom.gba", 0xAD6B0, 0x14
    .global gDataPtr_080AD6C4
gDataPtr_080AD6C4:
    .incbin "baserom.gba", 0xAD6C4, 0x10
    .global gDataPtr_080AD6D4
gDataPtr_080AD6D4:
    .incbin "baserom.gba", 0xAD6D4, 0xC
    .global gDataPtr_080AD6E0
gDataPtr_080AD6E0:
    .incbin "baserom.gba", 0xAD6E0, 0x14
    .global gDataPtr_080AD6F4
gDataPtr_080AD6F4:
    .incbin "baserom.gba", 0xAD6F4, 0x1C
    .global gDataPtr_080AD710
gDataPtr_080AD710:
    .incbin "baserom.gba", 0xAD710, 0x1C
    .global gDataPtr_080AD72C
gDataPtr_080AD72C:
    .incbin "baserom.gba", 0xAD72C, 0x20
    .global gDataPtr_080AD74C
gDataPtr_080AD74C:
    .incbin "baserom.gba", 0xAD74C, 0x1C
    .global gDataPtr_080AD768
gDataPtr_080AD768:
    .incbin "baserom.gba", 0xAD768, 0x1C
    .global gDataPtr_080AD784
gDataPtr_080AD784:
    .incbin "baserom.gba", 0xAD784, 0xC
    .global gDataPtr_080AD790
gDataPtr_080AD790:
    .incbin "baserom.gba", 0xAD790, 0xC
    .global gDataPtr_080AD79C
gDataPtr_080AD79C:
    .incbin "baserom.gba", 0xAD79C, 0xC
    .global gDataPtr_080AD7A8
gDataPtr_080AD7A8:
    .incbin "baserom.gba", 0xAD7A8, 0x18
    .global gDataPtr_080AD7C0
gDataPtr_080AD7C0:
    .incbin "baserom.gba", 0xAD7C0, 0x14
    .global gDataPtr_080AD7D4
gDataPtr_080AD7D4:
    .incbin "baserom.gba", 0xAD7D4, 0xC
    .global gDataPtr_080AD7E0
gDataPtr_080AD7E0:
    .incbin "baserom.gba", 0xAD7E0, 0xC
    .global gDataPtr_080AD7EC
gDataPtr_080AD7EC:
    .incbin "baserom.gba", 0xAD7EC, 0x14
    .global gDataPtr_080AD800
gDataPtr_080AD800:
    .incbin "baserom.gba", 0xAD800, 0xC
    .global gDataPtr_080AD80C
gDataPtr_080AD80C:
    .incbin "baserom.gba", 0xAD80C, 0x10
    .global gDataPtr_080AD81C
gDataPtr_080AD81C:
    .incbin "baserom.gba", 0xAD81C, 0x14
    .global gDataPtr_080AD830
gDataPtr_080AD830:
    .incbin "baserom.gba", 0xAD830, 0xC
    .global gDataPtr_080AD83C
gDataPtr_080AD83C:
    .incbin "baserom.gba", 0xAD83C, 0xC
    .global gDataPtr_080AD848
gDataPtr_080AD848:
    .incbin "baserom.gba", 0xAD848, 0xC
    .global gDataPtr_080AD854
gDataPtr_080AD854:
    .incbin "baserom.gba", 0xAD854, 0x1C
    .global gDataPtr_080AD870
gDataPtr_080AD870:
    .incbin "baserom.gba", 0xAD870, 0x1C
    .global gDataPtr_080AD88C
gDataPtr_080AD88C:
    .incbin "baserom.gba", 0xAD88C, 0x1C
    .global gDataPtr_080AD8A8
gDataPtr_080AD8A8:
    .incbin "baserom.gba", 0xAD8A8, 0x14
    .global gDataPtr_080AD8BC
gDataPtr_080AD8BC:
    .incbin "baserom.gba", 0xAD8BC, 0xE
    .global gDataPtr_080AD8CA
gDataPtr_080AD8CA:
    .incbin "baserom.gba", 0xAD8CA, 0x2
    .global gDataPtr_080AD8CC
gDataPtr_080AD8CC:
    .incbin "baserom.gba", 0xAD8CC, 0x14
    .global gDataPtr_080AD8E0
gDataPtr_080AD8E0:
    .incbin "baserom.gba", 0xAD8E0, 0x14
    .global gDataPtr_080AD8F4
gDataPtr_080AD8F4:
    .incbin "baserom.gba", 0xAD8F4, 0xC
    .global gDataPtr_080AD900
gDataPtr_080AD900:
    .incbin "baserom.gba", 0xAD900, 0x14
    .global gDataPtr_080AD914
gDataPtr_080AD914:
    .incbin "baserom.gba", 0xAD914, 0x10
    .global gDataPtr_080AD924
gDataPtr_080AD924:
    .incbin "baserom.gba", 0xAD924, 0xC
    .global gDataPtr_080AD930
gDataPtr_080AD930:
    .incbin "baserom.gba", 0xAD930, 0x18
    .global gDataPtr_080AD948
gDataPtr_080AD948:
    .incbin "baserom.gba", 0xAD948, 0x18
    .global gDataPtr_080AD960
gDataPtr_080AD960:
    .incbin "baserom.gba", 0xAD960, 0x10
    .global gDataPtr_080AD970
gDataPtr_080AD970:
    .incbin "baserom.gba", 0xAD970, 0xC
    .global gDataPtr_080AD97C
gDataPtr_080AD97C:
    .incbin "baserom.gba", 0xAD97C, 0x10
    .global gDataPtr_080AD98C
gDataPtr_080AD98C:
    .incbin "baserom.gba", 0xAD98C, 0x14
    .global gDataPtr_080AD9A0
gDataPtr_080AD9A0:
    .incbin "baserom.gba", 0xAD9A0, 0x10
    .global gDataPtr_080AD9B0
gDataPtr_080AD9B0:
    .incbin "baserom.gba", 0xAD9B0, 0x10
    .global gDataPtr_080AD9C0
gDataPtr_080AD9C0:
    .incbin "baserom.gba", 0xAD9C0, 0xC
    .global gDataPtr_080AD9CC
gDataPtr_080AD9CC:
    .incbin "baserom.gba", 0xAD9CC, 0x14
    .global gDataPtr_080AD9E0
gDataPtr_080AD9E0:
    .incbin "baserom.gba", 0xAD9E0, 0x10
    .global gDataPtr_080AD9F0
gDataPtr_080AD9F0:
    .incbin "baserom.gba", 0xAD9F0, 0x14
    .global gDataPtr_080ADA04
gDataPtr_080ADA04:
    .incbin "baserom.gba", 0xADA04, 0x10
    .global gDataPtr_080ADA14
gDataPtr_080ADA14:
    .incbin "baserom.gba", 0xADA14, 0x10
    .global gDataPtr_080ADA24
gDataPtr_080ADA24:
    .incbin "baserom.gba", 0xADA24, 0xC
    .global gDataPtr_080ADA30
gDataPtr_080ADA30:
    .incbin "baserom.gba", 0xADA30, 0xC
    .global gDataPtr_080ADA3C
gDataPtr_080ADA3C:
    .incbin "baserom.gba", 0xADA3C, 0x8
    .global gDataPtr_080ADA44
gDataPtr_080ADA44:
    .incbin "baserom.gba", 0xADA44, 0xC
    .global gDataPtr_080ADA50
gDataPtr_080ADA50:
    .incbin "baserom.gba", 0xADA50, 0x1C
    .global gDataPtr_080ADA6C
gDataPtr_080ADA6C:
    .incbin "baserom.gba", 0xADA6C, 0x14
    .global gDataPtr_080ADA80
gDataPtr_080ADA80:
    .incbin "baserom.gba", 0xADA80, 0x8
    .global gDataPtr_080ADA88
gDataPtr_080ADA88:
    .incbin "baserom.gba", 0xADA88, 0xC
    .global gDataPtr_080ADA94
gDataPtr_080ADA94:
    .incbin "baserom.gba", 0xADA94, 0x1C
    .global gDataPtr_080ADAB0
gDataPtr_080ADAB0:
    .incbin "baserom.gba", 0xADAB0, 0xC
    .global gDataPtr_080ADABC
gDataPtr_080ADABC:
    .incbin "baserom.gba", 0xADABC, 0x14
    .global gDataPtr_080ADAD0
gDataPtr_080ADAD0:
    .incbin "baserom.gba", 0xADAD0, 0x14
    .global gDataPtr_080ADAE4
gDataPtr_080ADAE4:
    .incbin "baserom.gba", 0xADAE4, 0x18
    .global gDataPtr_080ADAFC
gDataPtr_080ADAFC:
    .incbin "baserom.gba", 0xADAFC, 0x14
    .global gDataPtr_080ADB10
gDataPtr_080ADB10:
    .incbin "baserom.gba", 0xADB10, 0xC
    .global gDataPtr_080ADB1C
gDataPtr_080ADB1C:
    .incbin "baserom.gba", 0xADB1C, 0x14
    .global gDataPtr_080ADB30
gDataPtr_080ADB30:
    .incbin "baserom.gba", 0xADB30, 0x10
    .global gDataPtr_080ADB40
gDataPtr_080ADB40:
    .incbin "baserom.gba", 0xADB40, 0xC
    .global gDataPtr_080ADB4C
gDataPtr_080ADB4C:
    .incbin "baserom.gba", 0xADB4C, 0x10
    .global gDataPtr_080ADB5C
gDataPtr_080ADB5C:
    .incbin "baserom.gba", 0xADB5C, 0xC
    .global gDataPtr_080ADB68
gDataPtr_080ADB68:
    .incbin "baserom.gba", 0xADB68, 0xC
    .global gDataPtr_080ADB74
gDataPtr_080ADB74:
    .incbin "baserom.gba", 0xADB74, 0xC
    .global gDataPtr_080ADB80
gDataPtr_080ADB80:
    .incbin "baserom.gba", 0xADB80, 0x10
    .global gDataPtr_080ADB90
gDataPtr_080ADB90:
    .incbin "baserom.gba", 0xADB90, 0x18
    .global gDataPtr_080ADBA8
gDataPtr_080ADBA8:
    .incbin "baserom.gba", 0xADBA8, 0x8
    .global gDataPtr_080ADBB0
gDataPtr_080ADBB0:
    .incbin "baserom.gba", 0xADBB0, 0xC
    .global gDataPtr_080ADBBC
gDataPtr_080ADBBC:
    .incbin "baserom.gba", 0xADBBC, 0x10
    .global gDataPtr_080ADBCC
gDataPtr_080ADBCC:
    .incbin "baserom.gba", 0xADBCC, 0xC
    .global gDataPtr_080ADBD8
gDataPtr_080ADBD8:
    .incbin "baserom.gba", 0xADBD8, 0xC
    .global gDataPtr_080ADBE4
gDataPtr_080ADBE4:
    .incbin "baserom.gba", 0xADBE4, 0x10
    .global gDataPtr_080ADBF4
gDataPtr_080ADBF4:
    .incbin "baserom.gba", 0xADBF4, 0xC
    .global gDataPtr_080ADC00
gDataPtr_080ADC00:
    .incbin "baserom.gba", 0xADC00, 0x14
    .global gDataPtr_080ADC14
gDataPtr_080ADC14:
    .incbin "baserom.gba", 0xADC14, 0x14
    .global gDataPtr_080ADC28
gDataPtr_080ADC28:
    .incbin "baserom.gba", 0xADC28, 0x18
    .global gDataPtr_080ADC40
gDataPtr_080ADC40:
    .incbin "baserom.gba", 0xADC40, 0x10
    .global gDataPtr_080ADC50
gDataPtr_080ADC50:
    .incbin "baserom.gba", 0xADC50, 0x8
    .global gDataPtr_080ADC58
gDataPtr_080ADC58:
    .incbin "baserom.gba", 0xADC58, 0x18
    .global gDataPtr_080ADC70
gDataPtr_080ADC70:
    .incbin "baserom.gba", 0xADC70, 0x10
    .global gDataPtr_080ADC80
gDataPtr_080ADC80:
    .incbin "baserom.gba", 0xADC80, 0x10
    .global gDataPtr_080ADC90
gDataPtr_080ADC90:
    .incbin "baserom.gba", 0xADC90, 0x14
    .global gDataPtr_080ADCA4
gDataPtr_080ADCA4:
    .incbin "baserom.gba", 0xADCA4, 0x18
    .global gDataPtr_080ADCBC
gDataPtr_080ADCBC:
    .incbin "baserom.gba", 0xADCBC, 0x14
    .global gDataPtr_080ADCD0
gDataPtr_080ADCD0:
    .incbin "baserom.gba", 0xADCD0, 0x10
    .global gDataPtr_080ADCE0
gDataPtr_080ADCE0:
    .incbin "baserom.gba", 0xADCE0, 0x1C
    .global gDataPtr_080ADCFC
gDataPtr_080ADCFC:
    .incbin "baserom.gba", 0xADCFC, 0x14
    .global gDataPtr_080ADD10
gDataPtr_080ADD10:
    .incbin "baserom.gba", 0xADD10, 0x1C
    .global gDataPtr_080ADD2C
gDataPtr_080ADD2C:
    .incbin "baserom.gba", 0xADD2C, 0x1C
    .global gDataPtr_080ADD48
gDataPtr_080ADD48:
    .incbin "baserom.gba", 0xADD48, 0x18
    .global gDataPtr_080ADD60
gDataPtr_080ADD60:
    .incbin "baserom.gba", 0xADD60, 0xC
    .global gDataPtr_080ADD6C
gDataPtr_080ADD6C:
    .incbin "baserom.gba", 0xADD6C, 0x10
    .global gDataPtr_080ADD7C
gDataPtr_080ADD7C:
    .incbin "baserom.gba", 0xADD7C, 0x8
    .global gDataPtr_080ADD84
gDataPtr_080ADD84:
    .incbin "baserom.gba", 0xADD84, 0x8
    .global gDataPtr_080ADD8C
gDataPtr_080ADD8C:
    .incbin "baserom.gba", 0xADD8C, 0x1C
    .global gDataPtr_080ADDA8
gDataPtr_080ADDA8:
    .incbin "baserom.gba", 0xADDA8, 0x10
    .global gDataPtr_080ADDB8
gDataPtr_080ADDB8:
    .incbin "baserom.gba", 0xADDB8, 0x18
    .global gDataPtr_080ADDD0
gDataPtr_080ADDD0:
    .incbin "baserom.gba", 0xADDD0, 0x14
    .global gDataPtr_080ADDE4
gDataPtr_080ADDE4:
    .incbin "baserom.gba", 0xADDE4, 0x14
    .global gDataPtr_080ADDF8
gDataPtr_080ADDF8:
    .incbin "baserom.gba", 0xADDF8, 0x14
    .global gDataPtr_080ADE0C
gDataPtr_080ADE0C:
    .incbin "baserom.gba", 0xADE0C, 0x14
    .global gDataPtr_080ADE20
gDataPtr_080ADE20:
    .incbin "baserom.gba", 0xADE20, 0xC
    .global gDataPtr_080ADE2C
gDataPtr_080ADE2C:
    .incbin "baserom.gba", 0xADE2C, 0xC
    .global gDataPtr_080ADE38
gDataPtr_080ADE38:
    .incbin "baserom.gba", 0xADE38, 0x8
    .global gDataPtr_080ADE40
gDataPtr_080ADE40:
    .incbin "baserom.gba", 0xADE40, 0x10
    .global gDataPtr_080ADE50
gDataPtr_080ADE50:
    .incbin "baserom.gba", 0xADE50, 0x14
    .global gDataPtr_080ADE64
gDataPtr_080ADE64:
    .incbin "baserom.gba", 0xADE64, 0x8
    .global gDataPtr_080ADE6C
gDataPtr_080ADE6C:
    .incbin "baserom.gba", 0xADE6C, 0xC
    .global gDataPtr_080ADE78
gDataPtr_080ADE78:
    .incbin "baserom.gba", 0xADE78, 0x10
    .global gDataPtr_080ADE88
gDataPtr_080ADE88:
    .incbin "baserom.gba", 0xADE88, 0xC
    .global gDataPtr_080ADE94
gDataPtr_080ADE94:
    .incbin "baserom.gba", 0xADE94, 0x10
    .global gDataPtr_080ADEA4
gDataPtr_080ADEA4:
    .incbin "baserom.gba", 0xADEA4, 0xC
    .global gDataPtr_080ADEB0
gDataPtr_080ADEB0:
    .incbin "baserom.gba", 0xADEB0, 0xC
    .global gDataPtr_080ADEBC
gDataPtr_080ADEBC:
    .incbin "baserom.gba", 0xADEBC, 0x10
    .global gDataPtr_080ADECC
gDataPtr_080ADECC:
    .incbin "baserom.gba", 0xADECC, 0x10
    .global gDataPtr_080ADEDC
gDataPtr_080ADEDC:
    .incbin "baserom.gba", 0xADEDC, 0x14
    .global gDataPtr_080ADEF0
gDataPtr_080ADEF0:
    .incbin "baserom.gba", 0xADEF0, 0xC
    .global gMenuTextTilesO
gMenuTextTilesO:
    .incbin "baserom.gba", 0xADEFC, 0x130
    .global gMenuTextTilesN
gMenuTextTilesN:
    .incbin "baserom.gba", 0xAE02C, 0xBE
    .global gDataPtr_080AE0EA
gDataPtr_080AE0EA:
    .incbin "baserom.gba", 0xAE0EA, 0xBE
    .global gMenuTextTilesM
gMenuTextTilesM:
    .incbin "baserom.gba", 0xAE1A8, 0x2C
    .global gDataPtr_080AE1D4
gDataPtr_080AE1D4:
    .incbin "baserom.gba", 0xAE1D4, 0x19C
    .global gMenuTextTilesL
gMenuTextTilesL:
    .incbin "baserom.gba", 0xAE370, 0x1D4
    .global gMenuTextTilesK
gMenuTextTilesK:
    .incbin "baserom.gba", 0xAE544, 0x18C
    .global gMenuTextTilesJ
gMenuTextTilesJ:
    .incbin "baserom.gba", 0xAE6D0, 0x106
    .global gDataPtr_080AE7D6
gDataPtr_080AE7D6:
    .incbin "baserom.gba", 0xAE7D6, 0x2A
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
    .incbin "baserom.gba", 0xB0D20, 0x4
    .4byte gDataPtr_08E005F4
    .incbin "baserom.gba", 0xB0D28, 0x4
    .4byte gDataPtr_08E005FC
    .incbin "baserom.gba", 0xB0D30, 0x4
    .4byte gDataPtr_08E00604
    .incbin "baserom.gba", 0xB0D38, 0x4
    .4byte gDataPtr_08E0060C
    .incbin "baserom.gba", 0xB0D40, 0x4
    .4byte gDataPtr_08E0060C
    .incbin "baserom.gba", 0xB0D48, 0x8
    .global gCycleTableA
gCycleTableA:
    .incbin "baserom.gba", 0xB0D50, 0x4
    .global gDirectSlashFramesB
gDirectSlashFramesB:
    .incbin "baserom.gba", 0xB0D54, 0x4
    .4byte gFlameLfsrSeeds+0x10
    .incbin "baserom.gba", 0xB0D5C, 0x4
    .4byte gFlameLfsrSeeds+0x50
    .incbin "baserom.gba", 0xB0D64, 0x4
    .4byte gFlameLfsrSeeds+0xC8
    .incbin "baserom.gba", 0xB0D6C, 0x4
    .4byte gFlameLfsrSeeds+0x170
    .incbin "baserom.gba", 0xB0D74, 0x4
    .4byte gFlameLfsrSeeds+0x170
    .incbin "baserom.gba", 0xB0D7C, 0xC
    .4byte gTargetedSlashState+0x4
    .incbin "baserom.gba", 0xB0D8C, 0xC
    .4byte gTargetedSlashState+0xC
    .incbin "baserom.gba", 0xB0D9C, 0xC
    .4byte gTargetedSlashState+0x14
    .incbin "baserom.gba", 0xB0DAC, 0xC
    .4byte gTargetedSlashState+0x1C
    .incbin "baserom.gba", 0xB0DBC, 0xC
    .4byte gTargetedSlashState+0x24
    .incbin "baserom.gba", 0xB0DCC, 0xC
    .4byte gTargetedSlashState+0x2C
    .incbin "baserom.gba", 0xB0DDC, 0xC
    .4byte gTargetedSlashState+0x34
    .incbin "baserom.gba", 0xB0DEC, 0xC
    .4byte gTargetedSlashState+0x3C
    .incbin "baserom.gba", 0xB0DFC, 0xC
    .4byte gTargetedSlashState+0x44
    .incbin "baserom.gba", 0xB0E0C, 0x4
    .global gDataPtr_080B0E10
gDataPtr_080B0E10:
    .incbin "baserom.gba", 0xB0E10, 0x2
    .global gDataPtr_080B0E12
gDataPtr_080B0E12:
    .incbin "baserom.gba", 0xB0E12, 0x6
    .4byte gTargetedSlashState+0x4C
    .global gDataPtr_080B0E1A
gDataPtr_080B0E1A = . - 2
    .incbin "baserom.gba", 0xB0E1C, 0xC
    .4byte gTargetedSlashState+0x54
    .incbin "baserom.gba", 0xB0E2C, 0xC
    .4byte gTargetedSlashState+0x5C
    .incbin "baserom.gba", 0xB0E3C, 0x8
    .global gDirectSlashFramesA
gDirectSlashFramesA:
    .incbin "baserom.gba", 0xB0E44, 0x4
    .4byte gLifePointCounter+0x4
    .incbin "baserom.gba", 0xB0E4C, 0x4
    .4byte gLifePointCounter+0x44
    .incbin "baserom.gba", 0xB0E54, 0x4
    .4byte gDataPtr_08E00916+0x5A
    .incbin "baserom.gba", 0xB0E5C, 0x4
    .4byte gDataPtr_08E00916+0x102
    .incbin "baserom.gba", 0xB0E64, 0x4
    .4byte gDataPtr_08E00916+0x102
    .incbin "baserom.gba", 0xB0E6C, 0x8
    .global sFlameTiles
sFlameTiles:
    .incbin "baserom.gba", 0xB0E74, 0x9A
    .global gDataPtr_080B0F0E
gDataPtr_080B0F0E:
    .incbin "baserom.gba", 0xB0F0E, 0x2
    .global gDataPtr_080B0F10
gDataPtr_080B0F10:
    .incbin "baserom.gba", 0xB0F10, 0x2
    .global gDataPtr_080B0F12
gDataPtr_080B0F12:
    .incbin "baserom.gba", 0xB0F12, 0xF2
    .global gDataPtr_080B1004
gDataPtr_080B1004:
    .incbin "baserom.gba", 0xB1004, 0x106
    .global gDataPtr_080B110A
gDataPtr_080B110A:
    .incbin "baserom.gba", 0xB110A, 0xA
    .global gDataPtr_080B1114
gDataPtr_080B1114:
    .incbin "baserom.gba", 0xB1114, 0x2FC
    .global gDataPtr_080B1410
gDataPtr_080B1410:
    .incbin "baserom.gba", 0xB1410, 0x4
    .global gDataPtr_080B1414
gDataPtr_080B1414:
    .incbin "baserom.gba", 0xB1414, 0x4
    .global gDataPtr_080B1418
gDataPtr_080B1418:
    .incbin "baserom.gba", 0xB1418, 0x308
    .global gDataPtr_080B1720
gDataPtr_080B1720:
    .incbin "baserom.gba", 0xB1720, 0x5E6
    .global gDataPtr_080B1D06
gDataPtr_080B1D06:
    .incbin "baserom.gba", 0xB1D06, 0x16E
    .global sFlamePalette
sFlamePalette:
    .incbin "baserom.gba", 0xB1E74, 0x20
    .global gSpriteTilesB
gSpriteTilesB:
    .incbin "baserom.gba", 0xB1E94, 0xA5A
    .global gDataPtr_080B28EE
gDataPtr_080B28EE:
    .incbin "baserom.gba", 0xB28EE, 0x15A6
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
