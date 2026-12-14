# iegsDisplay_80020F9C (NAME IS A GUESS: unnamed local routine of the hand-written display module; no SF1/SF2 counterpart found)
# SF3 retail SCUS_946.40 0x80020F9C, 264 bytes followed by a 12-byte scratch object.
#
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (branch labels, ABI register names, GTE
# command names, named call targets); per-instruction commentary still to be added.

	.set	noreorder
	.set	noat
	.text
	.globl	iegsDisplay_80020F9C
	.ent	iegsDisplay_80020F9C
iegsDisplay_80020F9C:
	lw	$t0, 0($a0)
	lw	$t1, 8($a0)
	lw	$t2, 16($a0)
	lw	$t3, 24($a0)
	lw	$t4, 4($a0)
	lw	$t5, 20($a0)
	andi	$t0, $t0, 0xffff
	andi	$t1, $t1, 0xffff
	andi	$t2, $t2, 0xffff
	andi	$t3, $t3, 0xffff
	sll	$t4, $t4, 0x10
	or	$t6, $t0, $t4
	mtc2	$t6, $0
	mtc2	$t1, $1
	mtc2	$t6, $2
	mtc2	$t3, $3
	or	$t6, $t2, $t4
	mtc2	$t6, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030		# RTPT
	nop
	mfc2	$t7, $17
	mfc2	$t8, $18
	mfc2	$t9, $19
	add	$t7, $t7, $t8
	add	$t7, $t7, $t9
	bne	$t7, $zero, .LiegsDisplay_80020F9C_109C
	addiu	$t9, $zero, 1
	mtc2	$t6, $0
	mtc2	$t3, $1
	andi	$t6, $t6, 0xffff
	sll	$t7, $t5, 0x10
	or	$t6, $t6, $t7
	mtc2	$t6, $2
	mtc2	$t3, $3
	mtc2	$t6, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030		# RTPT
	nop
	mfc2	$t7, $17
	mfc2	$t8, $18
	mfc2	$t9, $19
	add	$t7, $t7, $t8
	add	$t7, $t7, $t9
	bne	$t7, $zero, .LiegsDisplay_80020F9C_109C
	addiu	$t9, $zero, 1
	sll	$t6, $t5, 0x10
	or	$t6, $t6, $t0
	mtc2	$t6, $0
	mtc2	$t3, $1
	mtc2	$t6, $2
	mtc2	$t1, $3
	nop
	nop
	.word	0x4a280030		# RTPT
	nop
	mfc2	$t9, $17
	mfc2	$t8, $18
	nop
	add	$t9, $t9, $t8
.LiegsDisplay_80020F9C_109C:
	jr	$ra
	addu	$v0, $t9, $zero
	.end	iegsDisplay_80020F9C

	.globl	losSectorScratch
	.type	losSectorScratch, @object
losSectorScratch:
	.zero	12
	.size	losSectorScratch, .-losSectorScratch
	.size	iegsDisplay_80020F9C, .-iegsDisplay_80020F9C
