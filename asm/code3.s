    .INCLUDE "asm/macro.inc"
    .SYNTAX UNIFIED



.section .text_after_8023720
.section .text_after_80238C4
.section .text_after_8023A44
.section .text_after_8023AE4
.section .text_after_8023B30
.section .text_after_8023B7C
.section .text_after_8023C14
.section .text_after_8023D7C
.section .text_after_8023DD8
.section .text_after_8023EDC
	.section .text_after_8023FD4
.section .text_after_8024018
.section .text_after_802405C
.section .text_after_80240BC
.section .text_after_802421C
.section .text2
.section .text2_after_8024384
.section .text2_after_80243CC
.section .text2_after_8024414
	.section .text2_after_80244B8
.section .text2_after_8024500
.section .text3
.section .text3_after_802ADA4
.section .text4
	.section .text4_after_8030D54
	.section .text4_after_8030D84
.section .text4_after_8030DDC
.section .text4_after_8030E88
.section .text4_after_8030EBC
.section .text4_after_8030ECC
.section .text4_after_8030EE0
.section .text4_after_8030EF0
	.section .text4_after_8030F90
	.section .text4_after_80311CC
	.section .text4_after_8031278
.section .text4_after_8031354
	.section .text4_after_80314E8
	.section .text4_after_80315A0
.section .text4_after_8031664
	.section .text4_after_803171C
.section .text4_after_80317D4

.section .text4_after_8031C24
	THUMB_FUNC_START sub_8031E20
sub_8031E20: @ 0x08031E20
	push {r4, r5, r6, r7, lr}
	mov r7, sl
	mov r6, sb
	mov r5, r8
	push {r5, r6, r7}
	sub sp, #8
	ldr r1, _08031FA0
	adds r2, r1, #0
	adds r2, #0x33
	movs r0, #0xa
	strb r0, [r2]
	ldrh r0, [r1, #0x28]
	str r0, [sp]
	movs r6, #3
	adds r7, r1, #0
	movs r1, #0xff
	ands r0, r1
	str r0, [sp, #4]
	movs r1, #0xb8
	lsls r1, r1, #5
	adds r0, r1, #0
	ldr r1, [sp, #4]
	orrs r1, r0
	str r1, [sp, #4]
	mov sb, r1
	mov r0, sb
	movs r1, #0
	orrs r0, r1
	mov sb, r0
_08031E5A:
	mov r0, sb
	strh r0, [r7, #0x24]
	bl sub_803281C
	bl sub_8030DDC
	cmp r0, #0
	beq _08031E6C
	b _08031F78
_08031E6C:
	bl sub_8032830
	movs r1, #0x34
	adds r1, r1, r7
	mov r8, r1
	ldrb r0, [r1]
	cmp r0, #0
	bne _08031F78
	ldrh r1, [r7, #0x1c]
	ldr r0, _08031FA4
	cmp r1, r0
	bne _08031F78
	ldr r0, [sp]
	lsrs r4, r0, #8
	adds r5, r4, #0
	movs r1, #0xff
	ands r5, r1
	movs r0, #0xc0
	lsls r0, r0, #5
	mov sl, r0
	mov r1, sl
	orrs r5, r1
	movs r0, #0
	orrs r5, r0
	strh r5, [r7, #0x24]
	bl sub_803281C
	bl sub_8030DDC
	cmp r0, #0
	bne _08031F78
	bl sub_8032830
	mov r1, r8
	ldrb r0, [r1]
	cmp r0, #0
	bne _08031F78
	ldrh r1, [r7, #0x1c]
	ldr r0, _08031FA8
	cmp r1, r0
	bne _08031F78
	mov r0, sb
	strh r0, [r7, #0x24]
	bl sub_803281C
	bl sub_8030DDC
	cmp r0, #0
	bne _08031F78
	bl sub_8032830
	mov r1, r8
	ldrb r0, [r1]
	cmp r0, #0
	bne _08031F78
	ldrh r1, [r7, #0x1c]
	ldr r0, _08031FAC
	cmp r1, r0
	bne _08031F78
	strh r5, [r7, #0x24]
	bl sub_803281C
	bl sub_8030DDC
	cmp r0, #0
	bne _08031F78
	bl sub_8032830
	mov r1, r8
	ldrb r0, [r1]
	cmp r0, #0
	bne _08031F78
	ldrh r1, [r7, #0x1c]
	ldr r0, _08031FB0
	cmp r1, r0
	bne _08031F78
	mov r0, sp
	ldrh r0, [r0, #4]
	strh r0, [r7, #0x24]
	bl sub_803281C
	bl sub_8030DDC
	cmp r0, #0
	bne _08031F78
	bl sub_8032830
	mov r1, r8
	ldrb r0, [r1]
	cmp r0, #0
	bne _08031F78
	ldrh r1, [r7, #0x1c]
	ldr r0, _08031FB4
	cmp r1, r0
	bne _08031F78
	movs r0, #0xff
	ands r4, r0
	mov r1, sl
	orrs r4, r1
	strh r4, [r7, #0x24]
	bl sub_803281C
	bl sub_8030DDC
	cmp r0, #0
	bne _08031F78
	bl sub_8032830
	mov r1, r8
	ldrb r0, [r1]
	cmp r0, #0
	bne _08031F78
	ldrh r1, [r7, #0x1c]
	ldr r0, _08031FB8
	cmp r1, r0
	bne _08031F78
	ldr r0, _08031FBC
	strh r0, [r7, #0x24]
	bl sub_803281C
	bl sub_8030DDC
	cmp r0, #0
	bne _08031F78
	bl sub_8032830
	mov r1, r8
	ldrb r0, [r1]
	cmp r0, #0
	bne _08031F78
	ldrh r1, [r7, #0x1c]
	ldr r0, _08031FC0
	cmp r1, r0
	beq _08031F8E
_08031F78:
	subs r6, #1
	cmp r6, #0
	beq _08031F80
	b _08031E5A
_08031F80:
	movs r0, #1
	cmp r0, #0
	beq _08031F8E
	ldr r0, _08031FA0
	adds r0, #0x34
	movs r1, #8
	strb r1, [r0]
_08031F8E:
	add sp, #8
	pop {r3, r4, r5}
	mov r8, r3
	mov sb, r4
	mov sl, r5
	pop {r4, r5, r6, r7}
	pop {r0}
	bx r0
	.align 2, 0
_08031FA0: .4byte 0x03000C38
_08031FA4: .4byte 0x0000290D
_08031FA8: .4byte 0x00002910
_08031FAC: .4byte 0x0000290E
_08031FB0: .4byte 0x00002911
_08031FB4: .4byte 0x0000290F
_08031FB8: .4byte 0x00002912
_08031FBC: .4byte 0x00001913
_08031FC0: .4byte 0x00002913

	.section .text4_after_8031FC4

	.section .text4_after_803204C

	.section .text4_after_80320C8


	.section .text4_after_803229C


.section .text4b
	.section .text_after_sub_8032558
	.section .text_after_sub_8032598

.section .text4_after_8032644

	.section .text4_after_803269C

	.section .text4_after_80326B8

	.section .text4_after_8032714

	.section .text4_after_80327A8

	.section .text4_after_80327B8

	.section .text4_after_803281C

.section .text5
//trunk_sort funcs start?


	.section .text5_after_8032F50

.section .text5_after_8033008
.section .text5_after_80330C0

.section .text5_after_8033158

.section .text5_after_8033210

.section .text5_after_80332C8

.section .text5_after_8033380


.section .text5_after_80334D0


.section .text5_after_8033588

.section .text5_after_8033634

	.section .text5_after_80336E0


.section .text5_after_8033818

	.section .text5_after_80338C4

.section .text5_after_8033978


.section .text5_after_8033AE0

.section .text5_after_8033B74


	.section .text5_after_8033CB4

.section .text5_after_8033D60


.section .text5_after_8033E0C


.section .text5_after_8033FF0

.section .text5_after_80341F4
	.section .text5_after_803427C
.section .text5_after_8034324
.section .text5_after_8034474
.section .text5_after_803462C
.section .text5_after_8034778
.section .text5_after_80348D0
	.section .text_after_SortCardsAccordingToContext

.section .text5_after_8034BBC

.section .text5_after_8034C00

.section .text5_after_8034CCC
	.section .text_after_ClearSortRangeStack


	.section .text6_after_8039308

	.section .text6_after_80396B0
	.section .text6_after_8039870
	.section .text6_after_80399C4
.section .text6b
	.section .text6b
.section .text6_after_8039C68
.section .text6_after_8039CE8
	.section .text6_after_8039D9C
	.section .text6_after_8039E60
.section .text6_after_8039F40
.section .text6_after_8039FD8
	.section .text6_after_803A04C
.section .text6_after_803A0AC
	.section .text6_after_803A1EC
	.section .text6_after_803A264
	.section .text6_after_803A34C
	.section .text6_after_803A3D4
	.section .text6_after_803A424
	.section .text6_after_803A448
	.section .text6_after_803A46C
	.section .text6_after_803A490
	.section .text6_after_803A4B4
	.section .text6_after_803A4D8
	.section .text6_after_803A4FC
	.section .text_after_sub_803A520
	.section .text6_after_803A568
	.section .text6_after_803A588
	.section .text6_after_803A5A8
	.section .text6_after_803A5C8
	.section .text6_after_803A6F8
	.section .text6_after_803B21C

	.section .text6_after_803B468



.section .text6_after_803B7EC
	.section .text_after_sub_803B820
	.section .text_after_sub_803B8A8

.section .text6_after_803B924


	.section .text6_after_803B9B8



.section .text6_after_803BAB4

.section .text6_after_803BAD8

.section .text6_after_803BB4C

	.section .text6_after_803BD18
	.section .text6_after_803BE04
	.section .text6_after_803BE78
	.section .text6_after_803BEC0
	.section .text6_after_803BEE4
	.section .text6_after_803BF08
	.section .text6_after_803BF2C
	.section .text_after_sub_803BF50
	.section .text6_after_803BF98
	.section .text6_after_803BFB8
	.section .text6_after_803BFD8
	.section .text6_after_803BFF8

	.section .text6_after_803C128

	.section .text6_after_803C308


	.section .text6_after_803C540
	.section .text_after_sub_803C624

	.section .text6_after_803C754
	.section .text6_after_803C8E0

	.section .text6_after_803CEF8


	.section .text6_after_803D208
	.section .text6_after_803D274
	.section .text_after_sub_803D2A8
	.section .text6_after_803D40C
	.section .text6_after_803D490
	.section .text6_after_803D594
.section .text6_after_803D62C
.section .text6_after_803D6F8

.section .text6_after_803D7F8


.section .text6_after_803D8E4

	.section .text6_after_803D958
.section .text6_after_803D97C
	.section .text6_after_803D9A0

	.section .text6_after_803D9C4

	.section .text6_after_803D9E8

	.section .text6_after_803DA0C
	.section .text_after_sub_803DA30
	.section .text_after_sub_803DA54

	.section .text6_after_803DA78

	.section .text6_after_803DA98
	.section .text_after_sub_803DAB8

	.section .text6_after_803DE90

	.section .text6_after_803DF3C

	.section .text6_after_803DFE8
	.section .text6_after_803E094

	.section .text6_after_803E214

	.section .text6_after_803E254
	.section .text_after_sub_803E338

	.section .text6_after_803E35C

	.section .text6_after_803E7CC

	.section .text6_803E880

.section .text6_after_803E880

	.section .text6_after_803EB00

.section .text6_after_803EBD4


.section .text6_after_803EC58
	.section .text_after_sub_803EC78
	.section .text_after_sub_803EC8C

.section .text6_after_803ECA0

//TradeMenu end


.align 2, 0
