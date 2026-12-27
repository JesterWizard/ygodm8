    .INCLUDE "asm/macro.inc"
    .SYNTAX UNIFIED



	.section .text_after_8004318


	.section .text_after_8004894

	.section .text_after_8004C30

	.section .text_after_8004D34

	THUMB_FUNC_START sub_8004DE0
sub_8004DE0: @ 0x08004DE0
	push {r4, r5, r6, r7, lr}
	mov r7, sl
	mov r6, sb
	mov r5, r8
	push {r5, r6, r7}
	movs r4, #0
	ldr r5, _08004E48
	ldr r0, _08004E4C
	ldr r0, [r0]
	ldr r6, [r0, #4]
	adds r0, r5, #4
	mov r8, r0
	ldr r2, _08004E50
	mov sb, r2
	movs r7, #0x80
	lsls r7, r7, #3
	mov ip, r7
	adds r0, r5, #2
	mov sl, r0
_08004E06:
	lsls r3, r4, #3
	adds r1, r3, r5
	adds r2, r3, r6
	ldrh r0, [r2]
	mov r7, ip
	orrs r0, r7
	strh r0, [r1]
	mov r0, sl
	adds r1, r3, r0
	ldrh r0, [r2, #2]
	strh r0, [r1]
	add r3, r8
	ldrh r1, [r2, #4]
	mov r0, sb
	ands r0, r1
	movs r2, #0xc0
	lsls r2, r2, #4
	adds r1, r2, #0
	orrs r0, r1
	strh r0, [r3]
	adds r0, r4, #1
	lsls r0, r0, #0x18
	lsrs r4, r0, #0x18
	cmp r4, #0x26
	bls _08004E06
	pop {r3, r4, r5}
	mov r8, r3
	mov sb, r4
	mov sl, r5
	pop {r4, r5, r6, r7}
	pop {r0}
	bx r0
	.align 2, 0
_08004E48: .4byte gOamBuffer
_08004E4C: .4byte gUnk_8FA3770
_08004E50: .4byte 0x000003FF

.align 2, 0
