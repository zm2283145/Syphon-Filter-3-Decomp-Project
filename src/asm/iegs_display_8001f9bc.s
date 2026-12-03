# iegsDisplay_8001F9BC (NAME IS A GUESS: unnamed local routine of the hand-written display module; no SF1/SF2 counterpart found)
# SF3 retail SCUS_946.40 0x8001F9BC, 320 bytes
#
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (branch labels, ABI register names, GTE
# command names, named call targets); per-instruction commentary still to be added.

# SYMS: iegsGetFaceUVs=0x8001F920
	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_8001F9BC
	.ent	iegsDisplay_8001F9BC
iegsDisplay_8001F9BC:
	bne	$t7, $zero, .LiegsDisplay_8001F9BC_F9C8
	addu	$t3, $zero, $zero
	lw	$t3, 0($t9)
.LiegsDisplay_8001F9BC_F9C8:
	mfc2	$t4, $12
	mfc2	$t5, $13
	mfc2	$t6, $14
	sll	$at, $t3, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t3, $t3, 0xa
	sra	$t3, $t3, 0x15
	sll	$t3, $t3, 0x10
	or	$t3, $t3, $at
	sra	$t1, $t4, 0x10
	addu	$t2, $t1, $zero
	sra	$t5, $t5, 0x10
	sra	$t6, $t6, 0x10
	slt	$at, $t1, $t5
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FA10
	nop
	addu	$t1, $t5, $zero
.LiegsDisplay_8001F9BC_FA10:
	slt	$at, $t5, $t2
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FA20
	nop
	addu	$t2, $t5, $zero
.LiegsDisplay_8001F9BC_FA20:
	slt	$at, $t1, $t6
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FA30
	nop
	addu	$t1, $t6, $zero
.LiegsDisplay_8001F9BC_FA30:
	slt	$at, $t6, $t2
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FA40
	nop
	addu	$t2, $t6, $zero
.LiegsDisplay_8001F9BC_FA40:
	addi	$t3, $zero, -24
	slt	$at, $t1, $t3
	bne	$at, $zero, .LiegsDisplay_8001F9BC_FAF4
	nop
	slti	$at, $t2, 25
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FAF4
	nop
	addu	$a3, $ra, $zero
	jal	iegsGetFaceUVs
	nop
	addu	$ra, $a3, $zero
	addu	$t1, $t4, $zero
	addu	$t2, $t4, $zero
	slt	$at, $t1, $t5
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FA84
	nop
	addu	$t1, $t5, $zero
.LiegsDisplay_8001F9BC_FA84:
	slt	$at, $t5, $t2
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FA94
	nop
	addu	$t2, $t5, $zero
.LiegsDisplay_8001F9BC_FA94:
	slt	$at, $t1, $t6
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FAA4
	nop
	addu	$t1, $t6, $zero
.LiegsDisplay_8001F9BC_FAA4:
	slt	$at, $t6, $t2
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FAB4
	nop
	addu	$t2, $t6, $zero
.LiegsDisplay_8001F9BC_FAB4:
	bgez	$t8, .LiegsDisplay_8001F9BC_FADC
	nop
	slt	$at, $t1, $t7
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FACC
	nop
	addu	$t1, $t7, $zero
.LiegsDisplay_8001F9BC_FACC:
	slt	$at, $t7, $t2
	beq	$at, $zero, .LiegsDisplay_8001F9BC_FADC
	nop
	addu	$t2, $t7, $zero
.LiegsDisplay_8001F9BC_FADC:
	sub	$t1, $t1, $t2
	slti	$at, $t1, 206
	bne	$at, $zero, .LiegsDisplay_8001F9BC_FAF4
	nop
	jr	$ra
	addiu	$v0, $zero, 1
.LiegsDisplay_8001F9BC_FAF4:
	jr	$ra
	addu	$v0, $zero, $zero
	.end	iegsDisplay_8001F9BC
