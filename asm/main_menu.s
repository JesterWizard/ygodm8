    .INCLUDE "asm/macro.inc"
    .SYNTAX UNIFIED



	.section .text_after_sub_8024D40

	THUMB_FUNC_START FadeToBlack
FadeToBlack: @ 0x08024DF8
	push {r4, r5, r6, r7, lr}
	mov r7, sl
	mov r6, sb
	mov r5, r8
	push {r5, r6, r7}
	movs r0, #0
	ldr r1, _08024E40
	mov sl, r1
	movs r7, #0x1f
	movs r1, #0x20
	rsbs r1, r1, #0
	mov sb, r1
	ldr r1, _08024E44
	mov r8, r1
	movs r6, #0x7d
	rsbs r6, r6, #0
_08024E18:
	movs r4, #0
	adds r5, r0, #1
	ldr r0, _08024E48
	mov ip, r0
_08024E20:
	lsls r0, r4, #1
	mov r1, sl
	adds r3, r0, r1
	ldr r0, [r3]
	lsls r1, r0, #0x1b
	lsrs r0, r1, #0x1b
	cmp r0, #1
	bls _08024E4C
	subs r0, #2
	ands r0, r7
	ldrb r2, [r3]
	mov r1, sb
	ands r1, r2
	orrs r1, r0
	strb r1, [r3]
	b _08024E54
	.align 2, 0
_08024E40: .4byte 0x02000000
_08024E44: .4byte 0xFFFFFC1F
_08024E48: .4byte 0x000001FF
_08024E4C:
	ldrb r1, [r3]
	mov r0, sb
	ands r0, r1
	strb r0, [r3]
_08024E54:
	ldr r0, [r3]
	lsls r1, r0, #0x16
	lsrs r0, r1, #0x1b
	cmp r0, #1
	bls _08024E72
	adds r1, r0, #0
	subs r1, #2
	movs r0, #0x1f
	ands r1, r0
	lsls r1, r1, #5
	ldrh r2, [r3]
	mov r0, r8
	ands r0, r2
	orrs r0, r1
	b _08024E78
_08024E72:
	ldrh r1, [r3]
	mov r0, r8
	ands r0, r1
_08024E78:
	strh r0, [r3]
	ldr r0, [r3]
	lsls r1, r0, #0x11
	lsrs r0, r1, #0x1b
	cmp r0, #1
	bls _08024E96
	subs r0, #2
	ands r0, r7
	lsls r0, r0, #2
	ldrb r2, [r3, #1]
	adds r1, r6, #0
	ands r1, r2
	orrs r1, r0
	strb r1, [r3, #1]
	b _08024E9E
_08024E96:
	ldrb r1, [r3, #1]
	adds r0, r6, #0
	ands r0, r1
	strb r0, [r3, #1]
_08024E9E:
	adds r0, r4, #1
	lsls r0, r0, #0x10
	lsrs r4, r0, #0x10
	cmp r4, ip
	bls _08024E20
	ldr r0, _08024EC8
	bl SetVBlankCallback
	bl WaitForVBlank
	lsls r0, r5, #0x10
	lsrs r0, r0, #0x10
	cmp r0, #0xf
	bls _08024E18
	pop {r3, r4, r5}
	mov r8, r3
	mov sb, r4
	mov sl, r5
	pop {r4, r5, r6, r7}
	pop {r0}
	bx r0
	.align 2, 0
_08024EC8: .4byte LoadPalettes

	.section .text_after_8024F40

	.section .text_after_8024FB8
	.section .text_after_8025000

	.section .text_after_8025048
	.section .text_after_sub_80250A8

	.section .text_after_8025108
	.section .text_after_sub_8025168
	.section .text_after_sub_802516C

	.section .text_after_8025170

	.section .text_after_80251D8

	.section .text_after_8025228
	.byte 0xF0, 0xB5, 0x02, 0x1C, 0x0C, 0x1C, 0x05, 0x98, 0x1B, 0x06, 0x1B, 0x0E, 0x00, 0x06, 0x00, 0x0E
	.byte 0x00, 0x26, 0x51, 0x78, 0x8E, 0x42, 0x19, 0xD2, 0x0E, 0x4F, 0x85, 0x02, 0xC0, 0x20, 0x00, 0x01
	.byte 0x05, 0x40, 0x9B, 0x02, 0x03, 0x40, 0x52, 0x68, 0x8C, 0x46, 0x50, 0x88, 0x00, 0x04, 0x11, 0x88
	.byte 0x08, 0x43, 0x38, 0x40, 0x20, 0x60, 0x28, 0x43, 0x01, 0xC4, 0x90, 0x88, 0x38, 0x40, 0x20, 0x60
	.byte 0x18, 0x43, 0x01, 0xC4, 0x08, 0x32, 0x01, 0x36, 0x66, 0x45, 0xEE, 0xD3, 0xF0, 0xBC, 0x01, 0xBC
	.byte 0x00, 0x47, 0x00, 0x00, 0xFF, 0xF3, 0xFF, 0xFF

	.section .text_after_80252B8


	.section .text_after_80253A4

	.section .text_after_80253E8

	.section .text_after_8025424

	.section .text_after_8025460

.align 2, 0
