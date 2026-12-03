# EGSDisplaySubdivideEMDPoly (NAME IS A GUESS by position/size against the SF2 prototype SYPHON.MAP; no byte-match in SF1/SF2)
# SF3 retail SCUS_946.40 0x8001FD38, 404 bytes
#
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (branch labels, ABI register names, GTE
# command names, named call targets); per-instruction commentary still to be added.

# SYMS: iegsSubdivideH4=0x8001FECC
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySubdivideEMDPoly
	.ent	EGSDisplaySubdivideEMDPoly
EGSDisplaySubdivideEMDPoly:
	addiu	$sp, $sp, -36
	sw	$ra, 20($sp)
	sw	$s3, 24($sp)
	sw	$s4, 28($sp)
	sw	$s6, 32($sp)
	lw	$t2, 0($a0)
	lw	$t3, 4($a0)
	addu	$s4, $a1, $zero
	srl	$s6, $t3, 0x10
	lui	$s3, 0x8014
	lw	$s3, 11996($s3)
	andi	$a3, $t3, 0xffff
	lui	$t8, 0x1f80
	ori	$t8, $t8, 0x10
	sw	$s6, 0($t8)
	sw	$s6, 4($t8)
	sw	$s6, 8($t8)
	sw	$s6, 12($t8)
	lw	$t0, 8($a0)
	addu	$a1, $a0, $zero
	beq	$t0, $zero, .LEGSDisplaySubdivideEMDPoly_FE48
	addu	$a0, $t2, $zero
	srl	$t1, $t0, 0x10
	andi	$t0, $t0, 0xffff
	lh	$t2, 12($a1)
	lh	$t3, 14($a1)
	add	$t4, $t0, $t1
	srl	$t4, $t4, 0x1
	add	$t5, $t0, $t2
	srl	$t5, $t5, 0x1
	add	$t6, $t1, $t3
	srl	$t6, $t6, 0x1
	add	$t7, $t2, $t3
	srl	$t7, $t7, 0x1
	add	$t8, $t4, $t5
	add	$t8, $t8, $t6
	add	$t8, $t8, $t7
	srl	$t8, $t8, 0x2
	add	$t9, $t0, $t4
	add	$t9, $t9, $t2
	add	$t9, $t9, $t8
	add	$at, $t9, $t9
	add	$t9, $t9, $at
	srl	$t0, $t9, 0x4
	add	$t9, $t4, $t1
	add	$t9, $t9, $t6
	add	$t9, $t9, $t8
	add	$at, $t9, $t9
	add	$t9, $t9, $at
	srl	$t1, $t9, 0x4
	add	$t9, $t2, $t7
	add	$t9, $t9, $t5
	add	$t9, $t9, $t8
	add	$at, $t9, $t9
	add	$t9, $t9, $at
	srl	$t2, $t9, 0x4
	add	$t9, $t7, $t3
	add	$t9, $t9, $t6
	add	$t9, $t9, $t8
	add	$at, $t9, $t9
	add	$t9, $t9, $at
	srl	$t3, $t9, 0x4
	lui	$t8, 0x1f80
	ori	$t8, $t8, 0xa
	sw	$t0, 0($t8)
	sw	$t1, 4($t8)
	sw	$t2, 8($t8)
	sw	$t3, 12($t8)
.LEGSDisplaySubdivideEMDPoly_FE48:
	lb	$t0, 7($a0)
	lw	$t1, 28($a1)
	andi	$t0, $t0, 0x8
	bltz	$t1, .LEGSDisplaySubdivideEMDPoly_FE60
	addiu	$t2, $zero, 1
	addiu	$t2, $zero, 0
.LEGSDisplaySubdivideEMDPoly_FE60:
	mtlo	$t2
	beq	$t0, $zero, .LEGSDisplaySubdivideEMDPoly_FE78
	nop
	addiu	$at, $zero, 8194
	beq	$a3, $at, .LEGSDisplaySubdivideEMDPoly_FEA8
	nop
.LEGSDisplaySubdivideEMDPoly_FE78:
	jal	iegsSubdivideH4
	nop
.LEGSDisplaySubdivideEMDPoly_FE80:
	lui	$at, 0x8014
	sw	$s3, 11996($at)
	addiu	$v0, $zero, 1
.LEGSDisplaySubdivideEMDPoly_FE8C:
	lw	$s6, 32($sp)
	lw	$s4, 28($sp)
	lw	$s3, 24($sp)
	lw	$ra, 20($sp)
	addiu	$sp, $sp, 36
	jr	$ra
	nop
.LEGSDisplaySubdivideEMDPoly_FEA8:
	jal	0x80021588
	nop
	j	.LEGSDisplaySubdivideEMDPoly_FE80
	nop
	addiu	$t0, $zero, 1
	lui	$at, 0x8012
	sw	$t0, 6556($at)
	j	.LEGSDisplaySubdivideEMDPoly_FE8C
	addu	$v0, $zero, $zero
	.end	EGSDisplaySubdivideEMDPoly
