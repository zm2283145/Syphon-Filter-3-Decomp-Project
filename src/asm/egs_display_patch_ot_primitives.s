# EGSDisplayPatchOTPrimitives - NAME IS A GUESS - SF3 retail SCUS_946.40 0x800110E0, 208 bytes
# (SF2 map has only gEmergencyRA / EGSEmergencyBreak between EGSFrameUpdateHierarchy and EGSDeviceProtectedCall.)
#
# Judged hand-written assembly: walks a GPU ordering-table packet chain from a0 (KSEG0 address formed with 'or 0x80000000'),
# compares primitive codes through explicit $at constants with an unfilled delay slot after every branch, no frame and
# only t-registers; not gcc 2.7.2 output.
# For each linked packet with command 0x34/0x24/0x3C/0x2C/0x20 it sets the semi-transparency bit (0x02000000) in the
# command word, or, when bits 22-31 of word +12 equal 490, replaces the colour with 0x30F020 (keeping the command byte
# and setting the same bit); walks the tag links until a zero or 0x00FFFFFF link.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with dis2s.py; per-instruction commentary still to be added.

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplayPatchOTPrimitives
	.ent	EGSDisplayPatchOTPrimitives
EGSDisplayPatchOTPrimitives:
	lui	$t0, 0xff
	ori	$t0, $t0, 0xffff
	lui	$t1, 0x8000
	lui	$t9, 0x230
	ori	$t9, $t9, 0xf020
	lui	$t7, 0x200
	addu	$t2, $a0, $zero
.LEGSDisplayPatchOTPrimitives_10FC:
	or	$t8, $t2, $t1
	lw	$t3, 0($t8)
	nop
	and	$t2, $t3, $t0
	beq	$t2, $zero, .LEGSDisplayPatchOTPrimitives_11A8
	nop
	beq	$t2, $t0, .LEGSDisplayPatchOTPrimitives_11A8
	nop
	srl	$t3, $t3, 0x18
	beq	$t3, $zero, .LEGSDisplayPatchOTPrimitives_10FC
	nop
	lw	$t4, 4($t8)
	nop
	srl	$t5, $t4, 0x18
	addiu	$at, $zero, 52
	beq	$t5, $at, .LEGSDisplayPatchOTPrimitives_1170
	nop
	addiu	$at, $zero, 36
	beq	$t5, $at, .LEGSDisplayPatchOTPrimitives_1170
	nop
	addiu	$at, $zero, 60
	beq	$t5, $at, .LEGSDisplayPatchOTPrimitives_1170
	nop
	addiu	$at, $zero, 44
	beq	$t5, $at, .LEGSDisplayPatchOTPrimitives_1170
	nop
	addiu	$at, $zero, 32
	bne	$t5, $at, .LEGSDisplayPatchOTPrimitives_10FC
	nop
.LEGSDisplayPatchOTPrimitives_1170:
	lw	$t6, 12($t8)
	nop
	srl	$t6, $t6, 0x16
	addiu	$at, $zero, 490
	beq	$t6, $at, .LEGSDisplayPatchOTPrimitives_1194
	nop
	or	$t4, $t4, $t7
	j	.LEGSDisplayPatchOTPrimitives_10FC
	sw	$t4, 4($t8)
.LEGSDisplayPatchOTPrimitives_1194:
	srl	$t4, $t4, 0x18
	sll	$t4, $t4, 0x18
	or	$t4, $t4, $t9
	j	.LEGSDisplayPatchOTPrimitives_10FC
	sw	$t4, 4($t8)
.LEGSDisplayPatchOTPrimitives_11A8:
	jr	$ra
	nop
	.end	EGSDisplayPatchOTPrimitives
