    .INCLUDE "asm/macro.inc"
    .SYNTAX UNIFIED

	.section .text_after_8006B40

	.section .text_after_8006E84

	THUMB_FUNC_START sub_8007068
sub_8007068: @ 0x08007068
	push {r4, r5, r6, r7, lr}
	mov r7, sl
	mov r6, sb
	mov r5, r8
	push {r5, r6, r7}
	movs r0, #0x19
	mov ip, r0
	movs r6, #0
	ldr r1, _080070F8
	mov sb, r1
	ldr r2, _080070FC
	movs r7, #0xa0
	mov r8, r7
	adds r0, r2, #4
	mov sl, r0
	adds r5, r2, #2
	movs r4, #0xf0
	movs r1, #0xc0
	lsls r1, r1, #4
	adds r3, r1, #0
_08007090:
	mov r7, ip
	lsls r1, r7, #3
	adds r0, r1, r2
	mov r7, r8
	strh r7, [r0]
	adds r0, r1, r5
	strh r4, [r0]
	add r1, sl
	strh r3, [r1]
	adds r0, r6, #1
	lsls r0, r0, #0x10
	lsrs r6, r0, #0x10
	mov r0, ip
	adds r0, #1
	lsls r0, r0, #0x10
	lsrs r0, r0, #0x10
	mov ip, r0
	cmp r6, #8
	bls _08007090
	movs r0, #0x19
	mov ip, r0
	mov r1, sb
	ldr r4, [r1]
	ldrb r0, [r4, #3]
	cmp r0, #1
	beq _080070C6
	b _08007294
_080070C6:
	ldrh r0, [r4, #0x32]
	cmp r0, #5
	bls _080070CE
	b _080071D8
_080070CE:
	ldr r2, _08007100
	adds r0, #0xf
	lsls r0, r0, #2
	adds r0, r0, r2
	ldrb r1, [r4, #6]
	ldr r0, [r0]
	lsls r1, r1, #3
	adds r1, r1, r0
	ldrb r0, [r4, #5]
	ldrb r1, [r1]
	cmp r0, r1
	bne _08007104
	movs r0, #0
	strb r0, [r4, #5]
	mov r7, sb
	ldr r1, [r7]
	ldrb r0, [r1, #6]
	adds r0, #1
	strb r0, [r1, #6]
	b _08007108
	.align 2, 0
_080070F8: .4byte gUnk_8DF8114
_080070FC: .4byte gOamBuffer
_08007100: .4byte gUnk_8DF7FD4
_08007104:
	adds r0, #1
	strb r0, [r4, #5]
_08007108:
	mov r0, sb
	ldr r3, [r0]
	ldrh r0, [r3, #0x32]
	adds r0, #0xf
	lsls r0, r0, #2
	adds r0, r0, r2
	ldrb r1, [r3, #6]
	ldr r0, [r0]
	lsls r1, r1, #3
	adds r1, r1, r0
	ldrb r0, [r1]
	cmp r0, #0
	bne _08007124
	strb r0, [r3, #6]
_08007124:
	movs r6, #0
	mov r7, sb
	ldr r1, [r7]
	ldrh r0, [r1, #0x32]
	adds r0, #0xf
	lsls r0, r0, #2
	adds r0, r0, r2
	ldrb r1, [r1, #6]
	ldr r0, [r0]
	lsls r1, r1, #3
	adds r1, r1, r0
	ldrb r1, [r1, #1]
	cmp r6, r1
	blo _08007142
	b _08007294
_08007142:
	ldr r0, _080071D4
	mov r8, r0
	adds r7, r2, #0
	movs r1, #4
	add r1, r8
	mov sl, r1
_0800714E:
	mov r0, ip
	lsls r5, r0, #3
	mov r1, r8
	adds r2, r5, r1
	mov r0, sb
	ldr r3, [r0]
	ldrh r0, [r3, #0x32]
	adds r0, #0xf
	lsls r0, r0, #2
	adds r0, r0, r7
	ldrb r1, [r3, #6]
	ldr r0, [r0]
	lsls r1, r1, #3
	adds r1, r1, r0
	ldr r0, [r1, #4]
	lsls r4, r6, #3
	adds r0, r4, r0
	ldrh r0, [r0]
	strh r0, [r2]
	mov r2, r8
	adds r2, #2
	adds r2, r5, r2
	ldrh r0, [r3, #0x32]
	adds r0, #0xf
	lsls r0, r0, #2
	adds r0, r0, r7
	ldrb r1, [r3, #6]
	ldr r0, [r0]
	lsls r1, r1, #3
	adds r1, r1, r0
	ldr r0, [r1, #4]
	adds r0, r4, r0
	ldrh r0, [r0, #2]
	strh r0, [r2]
	add r5, sl
	ldrh r0, [r3, #0x32]
	adds r0, #0xf
	lsls r0, r0, #2
	adds r0, r0, r7
	ldrb r1, [r3, #6]
	ldr r0, [r0]
	lsls r1, r1, #3
	adds r1, r1, r0
	ldr r0, [r1, #4]
	adds r4, r4, r0
	ldrh r0, [r4, #4]
	strh r0, [r5]
	adds r0, r6, #1
	lsls r0, r0, #0x10
	lsrs r6, r0, #0x10
	mov r0, ip
	adds r0, #1
	lsls r0, r0, #0x10
	lsrs r0, r0, #0x10
	mov ip, r0
	ldrh r0, [r3, #0x32]
	adds r0, #0xf
	lsls r0, r0, #2
	adds r0, r0, r7
	ldrb r1, [r3, #6]
	ldr r0, [r0]
	lsls r1, r1, #3
	adds r1, r1, r0
	ldrb r1, [r1, #1]
	cmp r6, r1
	blo _0800714E
	b _08007294
	.align 2, 0
_080071D4: .4byte gOamBuffer
_080071D8:
	ldr r2, _08007200
	movs r3, #0x11
	lsls r0, r3, #2
	adds r0, r0, r2
	ldrb r1, [r4, #6]
	ldr r0, [r0]
	lsls r1, r1, #3
	adds r1, r1, r0
	ldrb r0, [r4, #5]
	ldrb r1, [r1]
	cmp r0, r1
	bne _08007204
	movs r0, #0
	strb r0, [r4, #5]
	mov r7, sb
	ldr r1, [r7]
	ldrb r0, [r1, #6]
	adds r0, #1
	strb r0, [r1, #6]
	b _08007208
	.align 2, 0
_08007200: .4byte gUnk_8DF7FD4
_08007204:
	adds r0, #1
	strb r0, [r4, #5]
_08007208:
	lsls r0, r3, #2
	adds r2, r0, r2
	mov r0, sb
	ldr r4, [r0]
	ldrb r0, [r4, #6]
	ldr r1, [r2]
	lsls r0, r0, #3
	adds r0, r0, r1
	ldrb r0, [r0]
	cmp r0, #0
	bne _08007220
	strb r0, [r4, #6]
_08007220:
	movs r6, #0
	mov r1, sb
	ldr r0, [r1]
	ldrb r0, [r0, #6]
	ldr r1, [r2]
	lsls r0, r0, #3
	adds r0, r0, r1
	ldrb r0, [r0, #1]
	cmp r6, r0
	bhs _08007294
	ldr r7, _080072A4
	adds r5, r1, #0
	adds r0, r7, #4
	mov r8, r0
_0800723C:
	mov r1, ip
	lsls r3, r1, #3
	adds r1, r3, r7
	mov r0, sb
	ldr r4, [r0]
	ldrb r0, [r4, #6]
	lsls r0, r0, #3
	adds r0, r0, r5
	ldr r0, [r0, #4]
	lsls r2, r6, #3
	adds r0, r2, r0
	ldrh r0, [r0]
	strh r0, [r1]
	adds r1, r7, #2
	adds r1, r3, r1
	ldrb r0, [r4, #6]
	lsls r0, r0, #3
	adds r0, r0, r5
	ldr r0, [r0, #4]
	adds r0, r2, r0
	ldrh r0, [r0, #2]
	strh r0, [r1]
	add r3, r8
	ldrb r0, [r4, #6]
	lsls r0, r0, #3
	adds r0, r0, r5
	ldr r0, [r0, #4]
	adds r2, r2, r0
	ldrh r0, [r2, #4]
	strh r0, [r3]
	adds r0, r6, #1
	lsls r0, r0, #0x10
	lsrs r6, r0, #0x10
	mov r0, ip
	adds r0, #1
	lsls r0, r0, #0x10
	lsrs r0, r0, #0x10
	mov ip, r0
	ldrb r0, [r4, #6]
	lsls r0, r0, #3
	adds r0, r0, r5
	ldrb r0, [r0, #1]
	cmp r6, r0
	blo _0800723C
_08007294:
	pop {r3, r4, r5}
	mov r8, r3
	mov sb, r4
	mov sl, r5
	pop {r4, r5, r6, r7}
	pop {r0}
	bx r0
	.align 2, 0
_080072A4: .4byte gOamBuffer

	.section .text_after_80072A8



	.section .text_after_80074CC

	THUMB_FUNC_START ClearPlayerName
ClearPlayerName: @ 0x0800759C
	push {lr}
	ldr r0, _080075AC
	movs r1, #0x13
	bl bzero
	pop {r0}
	bx r0
	.align 2, 0
_080075AC: .4byte gPlayerName
