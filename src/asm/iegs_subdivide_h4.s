# iegsSubdivideH4 (NAME IS A GUESS by position/size against the SF2 prototype SYPHON.MAP; no byte-match in SF1/SF2)
# SF3 retail SCUS_946.40 0x8001FECC, 4000 bytes
#
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (branch labels, ABI register names, GTE
# command names, named call targets); per-instruction commentary still to be added.

# SYMS: iegsDisplay_8001FB90=0x8001FB90 iegsSubdivideH4=0x8001FECC
	.set	noreorder
	.set	noat
	.text
	.globl	iegsSubdivideH4
	.ent	iegsSubdivideH4
iegsSubdivideH4:
	addiu	$sp, $sp, -84
	sw	$zero, 0($sp)
	sw	$zero, 4($sp)
	sw	$zero, 8($sp)
	sw	$zero, 12($sp)
	sw	$zero, 16($sp)
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$s6, 44($sp)
	sw	$s7, 48($sp)
	sw	$s0, 52($sp)
	sw	$ra, 56($sp)
	sw	$fp, 60($sp)
	sw	$a0, 64($sp)
	sw	$a1, 68($sp)
	sw	$a2, 72($sp)
	sw	$v1, 76($sp)
	addi	$a3, $a3, -1
	sw	$a3, 80($sp)
	lui	$t0, 0x8012
	lw	$t0, 6560($t0)
	addu	$t1, $s3, $zero
	addi	$t1, $t1, 260
	slt	$at, $t0, $t1
	bne	$at, $zero, .LiegsSubdivideH4_E5C
	nop
	lbu	$a1, 7($a0)
	sb	$zero, 3($a0)
	andi	$a1, $a1, 0x8
	bne	$a1, $zero, .LiegsSubdivideH4_FF54
	addu	$v0, $zero, $zero
	addiu	$v0, $zero, 1
.LiegsSubdivideH4_FF54:
	mthi	$v0
	lhu	$t0, 12($a0)
	lhu	$t1, 24($a0)
	lhu	$t2, 36($a0)
	beq	$v0, $zero, .LiegsSubdivideH4_FF70
	lhu	$t3, 48($a0)
	lhu	$t3, 12($a0)
.LiegsSubdivideH4_FF70:
	andi	$a1, $t0, 0xff
	andi	$v0, $t1, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t4, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t1, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t4, $t4, $a1
	andi	$a1, $t0, 0xff
	andi	$v0, $t2, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t5, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t2, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t5, $t5, $a1
	andi	$a1, $t1, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t6, $a1, $a3
	srl	$a1, $t1, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t6, $t6, $a1
	andi	$a1, $t2, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t7, $a1, $a3
	srl	$a1, $t2, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t7, $t7, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_74
	nop
	andi	$a1, $t1, 0xff
	andi	$v0, $t2, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t8, $a1, $a3
	srl	$a1, $t1, 0x8
	srl	$v0, $t2, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t8, $t8, $a1
	j	.LiegsSubdivideH4_A4
	nop
.LiegsSubdivideH4_74:
	andi	$a1, $t0, 0xff
	andi	$v0, $t3, 0xff
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$t8, $a1, $a3
	srl	$a1, $t0, 0x8
	srl	$v0, $t3, 0x8
	sub	$a3, $a1, $v0
	sra	$a3, $a3, 0x1
	sub	$a1, $a1, $a3
	sll	$a1, $a1, 0x8
	or	$t8, $t8, $a1
.LiegsSubdivideH4_A4:
	addu	$a2, $s3, $zero
	lw	$v0, 12($a0)
	lw	$a3, 24($a0)
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t0
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t4
	sw	$a1, 24($a2)
	sw	$t5, 36($a2)
	sw	$t8, 48($a2)
	addiu	$a2, $a2, 52
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t4
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t1
	sw	$a1, 24($a2)
	sw	$t8, 36($a2)
	sw	$t6, 48($a2)
	mfhi	$a1
	bne	$a1, $zero, .LiegsSubdivideH4_10C
	addiu	$a2, $a2, 40
	addiu	$a2, $a2, 12
.LiegsSubdivideH4_10C:
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t5
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t8
	sw	$a1, 24($a2)
	sw	$t2, 36($a2)
	sw	$t7, 48($a2)
	mfhi	$a1
	bne	$a1, $zero, .LiegsSubdivideH4_140
	addiu	$a2, $a2, 40
	addiu	$a2, $a2, 12
.LiegsSubdivideH4_140:
	lui	$t9, 0xffff
	and	$a1, $v0, $t9
	or	$a1, $a1, $t8
	sw	$a1, 12($a2)
	and	$a1, $a3, $t9
	or	$a1, $a1, $t6
	sw	$a1, 24($a2)
	sw	$t7, 36($a2)
	sw	$t3, 48($a2)
	lw	$t0, 8($a0)
	lw	$t1, 20($a0)
	lw	$t2, 32($a0)
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_180
	lw	$t3, 44($a0)
	lw	$t3, 8($a0)
.LiegsSubdivideH4_180:
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t1, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t4, $a1, $a3
	sra	$a1, $t0, 0x10
	sra	$v0, $t1, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_1E0
	mflo	$at
	beq	$at, $zero, .LiegsSubdivideH4_1C8
	nop
	bltz	$v0, .LiegsSubdivideH4_1D8
	nop
	j	.LiegsSubdivideH4_1D0
	nop
.LiegsSubdivideH4_1C8:
	bgtz	$v0, .LiegsSubdivideH4_1D8
	nop
.LiegsSubdivideH4_1D0:
	j	.LiegsSubdivideH4_1E0
	addi	$t4, $t4, -1
.LiegsSubdivideH4_1D8:
	j	.LiegsSubdivideH4_1E0
	addi	$t4, $t4, 1
.LiegsSubdivideH4_1E0:
	andi	$t4, $t4, 0xffff
	sra	$a1, $t0, 0x10
	sra	$v0, $t1, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t1, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_244
	mflo	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_22C
	nop
	bgtz	$v0, .LiegsSubdivideH4_234
	nop
	j	.LiegsSubdivideH4_23C
	nop
.LiegsSubdivideH4_22C:
	bgtz	$v0, .LiegsSubdivideH4_23C
	nop
.LiegsSubdivideH4_234:
	j	.LiegsSubdivideH4_244
	addi	$at, $at, 1
.LiegsSubdivideH4_23C:
	j	.LiegsSubdivideH4_244
	addi	$at, $at, -1
.LiegsSubdivideH4_244:
	sll	$a1, $at, 0x10
	or	$t4, $t4, $a1
	sll	$a1, $t2, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t0, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t5, $a1, $a3
	sra	$a1, $t2, 0x10
	sra	$v0, $t0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_2AC
	mflo	$at
	beq	$at, $zero, .LiegsSubdivideH4_294
	nop
	bltz	$v0, .LiegsSubdivideH4_2A4
	nop
	j	.LiegsSubdivideH4_29C
	nop
.LiegsSubdivideH4_294:
	bgtz	$v0, .LiegsSubdivideH4_2A4
	nop
.LiegsSubdivideH4_29C:
	j	.LiegsSubdivideH4_2AC
	addi	$t5, $t5, -1
.LiegsSubdivideH4_2A4:
	j	.LiegsSubdivideH4_2AC
	addi	$t5, $t5, 1
.LiegsSubdivideH4_2AC:
	andi	$t5, $t5, 0xffff
	sra	$a1, $t2, 0x10
	sra	$v0, $t0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t2, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t0, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_310
	mflo	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_2F8
	nop
	bgtz	$v0, .LiegsSubdivideH4_300
	nop
	j	.LiegsSubdivideH4_308
	nop
.LiegsSubdivideH4_2F8:
	bgtz	$v0, .LiegsSubdivideH4_308
	nop
.LiegsSubdivideH4_300:
	j	.LiegsSubdivideH4_310
	addi	$at, $at, 1
.LiegsSubdivideH4_308:
	j	.LiegsSubdivideH4_310
	addi	$at, $at, -1
.LiegsSubdivideH4_310:
	sll	$a1, $at, 0x10
	or	$t5, $t5, $a1
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t6, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t3, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_378
	mflo	$at
	beq	$at, $zero, .LiegsSubdivideH4_360
	nop
	bltz	$v0, .LiegsSubdivideH4_370
	nop
	j	.LiegsSubdivideH4_368
	nop
.LiegsSubdivideH4_360:
	bgtz	$v0, .LiegsSubdivideH4_370
	nop
.LiegsSubdivideH4_368:
	j	.LiegsSubdivideH4_378
	addi	$t6, $t6, -1
.LiegsSubdivideH4_370:
	j	.LiegsSubdivideH4_378
	addi	$t6, $t6, 1
.LiegsSubdivideH4_378:
	andi	$t6, $t6, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t3, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_3DC
	mflo	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_3C4
	nop
	bgtz	$v0, .LiegsSubdivideH4_3CC
	nop
	j	.LiegsSubdivideH4_3D4
	nop
.LiegsSubdivideH4_3C4:
	bgtz	$v0, .LiegsSubdivideH4_3D4
	nop
.LiegsSubdivideH4_3CC:
	j	.LiegsSubdivideH4_3DC
	addi	$at, $at, 1
.LiegsSubdivideH4_3D4:
	j	.LiegsSubdivideH4_3DC
	addi	$at, $at, -1
.LiegsSubdivideH4_3DC:
	sll	$a1, $at, 0x10
	or	$t6, $t6, $a1
	sll	$a1, $t3, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t7, $a1, $a3
	sra	$a1, $t3, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_444
	mflo	$at
	beq	$at, $zero, .LiegsSubdivideH4_42C
	nop
	bltz	$v0, .LiegsSubdivideH4_43C
	nop
	j	.LiegsSubdivideH4_434
	nop
.LiegsSubdivideH4_42C:
	bgtz	$v0, .LiegsSubdivideH4_43C
	nop
.LiegsSubdivideH4_434:
	j	.LiegsSubdivideH4_444
	addi	$t7, $t7, -1
.LiegsSubdivideH4_43C:
	j	.LiegsSubdivideH4_444
	addi	$t7, $t7, 1
.LiegsSubdivideH4_444:
	andi	$t7, $t7, 0xffff
	sra	$a1, $t3, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t3, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_4A8
	mflo	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_490
	nop
	bgtz	$v0, .LiegsSubdivideH4_498
	nop
	j	.LiegsSubdivideH4_4A0
	nop
.LiegsSubdivideH4_490:
	bgtz	$v0, .LiegsSubdivideH4_4A0
	nop
.LiegsSubdivideH4_498:
	j	.LiegsSubdivideH4_4A8
	addi	$at, $at, 1
.LiegsSubdivideH4_4A0:
	j	.LiegsSubdivideH4_4A8
	addi	$at, $at, -1
.LiegsSubdivideH4_4A8:
	sll	$a1, $at, 0x10
	or	$t7, $t7, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_590
	nop
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t8, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_51C
	mflo	$at
	beq	$at, $zero, .LiegsSubdivideH4_504
	nop
	bltz	$v0, .LiegsSubdivideH4_514
	nop
	j	.LiegsSubdivideH4_50C
	nop
.LiegsSubdivideH4_504:
	bgtz	$v0, .LiegsSubdivideH4_514
	nop
.LiegsSubdivideH4_50C:
	j	.LiegsSubdivideH4_51C
	addi	$t8, $t8, -1
.LiegsSubdivideH4_514:
	j	.LiegsSubdivideH4_51C
	addi	$t8, $t8, 1
.LiegsSubdivideH4_51C:
	andi	$t8, $t8, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_580
	mflo	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_568
	nop
	bgtz	$v0, .LiegsSubdivideH4_570
	nop
	j	.LiegsSubdivideH4_578
	nop
.LiegsSubdivideH4_568:
	bgtz	$v0, .LiegsSubdivideH4_578
	nop
.LiegsSubdivideH4_570:
	j	.LiegsSubdivideH4_580
	addi	$at, $at, 1
.LiegsSubdivideH4_578:
	j	.LiegsSubdivideH4_580
	addi	$at, $at, -1
.LiegsSubdivideH4_580:
	sll	$a1, $at, 0x10
	or	$t8, $t8, $a1
	j	.LiegsSubdivideH4_7F4
	nop
.LiegsSubdivideH4_590:
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$fp, $a1, $a3
	sra	$a1, $t0, 0x10
	sra	$v0, $t3, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_5F0
	mflo	$at
	beq	$at, $zero, .LiegsSubdivideH4_5D8
	nop
	bltz	$v0, .LiegsSubdivideH4_5E8
	nop
	j	.LiegsSubdivideH4_5E0
	nop
.LiegsSubdivideH4_5D8:
	bgtz	$v0, .LiegsSubdivideH4_5E8
	nop
.LiegsSubdivideH4_5E0:
	j	.LiegsSubdivideH4_5F0
	addi	$fp, $fp, -1
.LiegsSubdivideH4_5E8:
	j	.LiegsSubdivideH4_5F0
	addi	$fp, $fp, 1
.LiegsSubdivideH4_5F0:
	andi	$fp, $fp, 0xffff
	sra	$a1, $t0, 0x10
	sra	$v0, $t3, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t0, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t3, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_654
	mflo	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_63C
	nop
	bgtz	$v0, .LiegsSubdivideH4_644
	nop
	j	.LiegsSubdivideH4_64C
	nop
.LiegsSubdivideH4_63C:
	bgtz	$v0, .LiegsSubdivideH4_64C
	nop
.LiegsSubdivideH4_644:
	j	.LiegsSubdivideH4_654
	addi	$at, $at, 1
.LiegsSubdivideH4_64C:
	j	.LiegsSubdivideH4_654
	addi	$at, $at, -1
.LiegsSubdivideH4_654:
	sll	$a1, $at, 0x10
	or	$fp, $fp, $a1
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$s7, $a1, $a3
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_6BC
	mflo	$at
	beq	$at, $zero, .LiegsSubdivideH4_6A4
	nop
	bltz	$v0, .LiegsSubdivideH4_6B4
	nop
	j	.LiegsSubdivideH4_6AC
	nop
.LiegsSubdivideH4_6A4:
	bgtz	$v0, .LiegsSubdivideH4_6B4
	nop
.LiegsSubdivideH4_6AC:
	j	.LiegsSubdivideH4_6BC
	addi	$s7, $s7, -1
.LiegsSubdivideH4_6B4:
	j	.LiegsSubdivideH4_6BC
	addi	$s7, $s7, 1
.LiegsSubdivideH4_6BC:
	andi	$s7, $s7, 0xffff
	sra	$a1, $t1, 0x10
	sra	$v0, $t2, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $t1, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $t2, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_720
	mflo	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_708
	nop
	bgtz	$v0, .LiegsSubdivideH4_710
	nop
	j	.LiegsSubdivideH4_718
	nop
.LiegsSubdivideH4_708:
	bgtz	$v0, .LiegsSubdivideH4_718
	nop
.LiegsSubdivideH4_710:
	j	.LiegsSubdivideH4_720
	addi	$at, $at, 1
.LiegsSubdivideH4_718:
	j	.LiegsSubdivideH4_720
	addi	$at, $at, -1
.LiegsSubdivideH4_720:
	sll	$a1, $at, 0x10
	or	$s7, $s7, $a1
	sll	$a1, $fp, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $s7, 0x10
	sra	$v0, $v0, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$t8, $a1, $a3
	sra	$a1, $fp, 0x10
	sra	$v0, $s7, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_788
	mflo	$at
	beq	$at, $zero, .LiegsSubdivideH4_770
	nop
	bltz	$v0, .LiegsSubdivideH4_780
	nop
	j	.LiegsSubdivideH4_778
	nop
.LiegsSubdivideH4_770:
	bgtz	$v0, .LiegsSubdivideH4_780
	nop
.LiegsSubdivideH4_778:
	j	.LiegsSubdivideH4_788
	addi	$t8, $t8, -1
.LiegsSubdivideH4_780:
	j	.LiegsSubdivideH4_788
	addi	$t8, $t8, 1
.LiegsSubdivideH4_788:
	andi	$t8, $t8, 0xffff
	sra	$a1, $fp, 0x10
	sra	$v0, $s7, 0x10
	sub	$a3, $v0, $a1
	sra	$a3, $a3, 0x1
	add	$at, $a1, $a3
	sll	$a1, $fp, 0x10
	sra	$a1, $a1, 0x10
	sll	$v0, $s7, 0x10
	sra	$v0, $v0, 0x10
	sub	$v0, $v0, $a1
	beq	$v0, $zero, .LiegsSubdivideH4_7EC
	mflo	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_7D4
	nop
	bgtz	$v0, .LiegsSubdivideH4_7DC
	nop
	j	.LiegsSubdivideH4_7E4
	nop
.LiegsSubdivideH4_7D4:
	bgtz	$v0, .LiegsSubdivideH4_7E4
	nop
.LiegsSubdivideH4_7DC:
	j	.LiegsSubdivideH4_7EC
	addi	$at, $at, 1
.LiegsSubdivideH4_7E4:
	j	.LiegsSubdivideH4_7EC
	addi	$at, $at, -1
.LiegsSubdivideH4_7EC:
	sll	$a1, $at, 0x10
	or	$t8, $t8, $a1
.LiegsSubdivideH4_7F4:
	lw	$s0, 4($a0)
	lw	$s1, 16($a0)
	lw	$s2, 28($a0)
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_810
	lw	$a3, 40($a0)
	lw	$a3, 4($a0)
.LiegsSubdivideH4_810:
	lui	$s5, 0xff
	and	$a1, $s0, $s5
	and	$v0, $s1, $s5
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s5, $a1, $s5
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$s5, $s5, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $s1, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s5, $s5, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $s1, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s5, $s5, $a1
	lui	$v1, 0xff
	and	$a1, $s0, $v1
	and	$v0, $s2, $v1
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$v1, $a1, $v1
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$v1, $v1, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$v1, $v1, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$v1, $v1, $a1
	lui	$s7, 0xff
	and	$a1, $s1, $s7
	and	$v0, $a3, $s7
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s7, $a1, $s7
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$s7, $s7, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s7, $s7, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s7, $s7, $a1
	lui	$fp, 0xff
	and	$a1, $s2, $fp
	and	$v0, $a3, $fp
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$fp, $a1, $fp
	lui	$at, 0xff00
	and	$v0, $s2, $at
	or	$fp, $fp, $v0
	andi	$a1, $s2, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$fp, $fp, $a1
	andi	$a1, $s2, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$fp, $fp, $a1
	mfhi	$a1
	beq	$a1, $zero, .LiegsSubdivideH4_9C8
	nop
	lui	$t9, 0xff
	and	$a1, $s1, $t9
	and	$v0, $s2, $t9
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$t9, $a1, $t9
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$t9, $t9, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$t9, $t9, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$t9, $t9, $a1
	j	.LiegsSubdivideH4_AD4
	nop
.LiegsSubdivideH4_9C8:
	mtc2	$s5, $25
	mtc2	$v1, $26
	lui	$s5, 0xff
	and	$a1, $s0, $s5
	and	$v0, $a3, $s5
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$s5, $a1, $s5
	lui	$at, 0xff00
	and	$v0, $s0, $at
	or	$s5, $s5, $v0
	andi	$a1, $s0, 0xff00
	andi	$v0, $a3, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$s5, $s5, $a1
	andi	$a1, $s0, 0xff
	andi	$v0, $a3, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$s5, $s5, $a1
	lui	$v1, 0xff
	and	$a1, $s1, $v1
	and	$v0, $s2, $v1
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$v1, $a1, $v1
	lui	$at, 0xff00
	and	$v0, $s1, $at
	or	$v1, $v1, $v0
	andi	$a1, $s1, 0xff00
	andi	$v0, $s2, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$v1, $v1, $a1
	andi	$a1, $s1, 0xff
	andi	$v0, $s2, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$v1, $v1, $a1
	lui	$t9, 0xff
	and	$a1, $s5, $t9
	and	$v0, $v1, $t9
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	and	$t9, $a1, $t9
	lui	$at, 0xff00
	and	$v0, $s5, $at
	or	$t9, $t9, $v0
	andi	$a1, $s5, 0xff00
	andi	$v0, $v1, 0xff00
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff00
	or	$t9, $t9, $a1
	andi	$a1, $s5, 0xff
	andi	$v0, $v1, 0xff
	add	$a1, $a1, $v0
	srl	$a1, $a1, 0x1
	andi	$a1, $a1, 0xff
	or	$t9, $t9, $a1
	mfc2	$s5, $25
	mfc2	$v1, $26
.LiegsSubdivideH4_AD4:
	addu	$a1, $zero, $zero
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsSubdivideH4_AEC
	and	$s0, $s0, $at
	addu	$v0, $zero, $zero
.LiegsSubdivideH4_AEC:
	or	$s0, $s0, $v0
	sw	$s0, 4($s3)
	sw	$t0, 8($s3)
	sw	$s5, 16($s3)
	sw	$t4, 20($s3)
	sw	$v1, 28($s3)
	sw	$t5, 32($s3)
	sw	$t9, 40($s3)
	sw	$t8, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 16($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $s0
	bne	$a1, $zero, .LiegsSubdivideH4_B7C
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsSubdivideH4_B80
	addiu	$s3, $s3, 40
.LiegsSubdivideH4_B7C:
	addiu	$s3, $s3, 52
.LiegsSubdivideH4_B80:
	mfhi	$a1
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsSubdivideH4_B98
	and	$s5, $s5, $at
	addu	$v0, $zero, $zero
.LiegsSubdivideH4_B98:
	or	$s5, $s5, $v0
	sw	$s5, 4($s3)
	sw	$t4, 8($s3)
	sw	$s1, 16($s3)
	sw	$t1, 20($s3)
	sw	$t9, 28($s3)
	sw	$t8, 32($s3)
	sw	$s7, 40($s3)
	sw	$t6, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 20($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $s5
	bne	$a1, $zero, .LiegsSubdivideH4_C28
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsSubdivideH4_C2C
	addiu	$s3, $s3, 40
.LiegsSubdivideH4_C28:
	addiu	$s3, $s3, 52
.LiegsSubdivideH4_C2C:
	mfhi	$a1
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsSubdivideH4_C44
	and	$v1, $v1, $at
	addu	$v0, $zero, $zero
.LiegsSubdivideH4_C44:
	or	$v1, $v1, $v0
	sw	$v1, 4($s3)
	sw	$t5, 8($s3)
	sw	$t9, 16($s3)
	sw	$t8, 20($s3)
	sw	$s2, 28($s3)
	sw	$t2, 32($s3)
	sw	$fp, 40($s3)
	sw	$t7, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 24($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $v1
	bne	$a1, $zero, .LiegsSubdivideH4_CD4
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsSubdivideH4_CD8
	addiu	$s3, $s3, 40
.LiegsSubdivideH4_CD4:
	addiu	$s3, $s3, 52
.LiegsSubdivideH4_CD8:
	mfhi	$a1
	bne	$a1, $zero, .LiegsSubdivideH4_D8C
	nop
	lui	$v0, 0x800
	nor	$at, $v0, $zero
	beq	$a1, $zero, .LiegsSubdivideH4_CF8
	and	$t9, $t9, $at
	addu	$v0, $zero, $zero
.LiegsSubdivideH4_CF8:
	or	$t9, $t9, $v0
	sw	$t9, 4($s3)
	sw	$t8, 8($s3)
	sw	$s7, 16($s3)
	sw	$t6, 20($s3)
	sw	$fp, 28($s3)
	sw	$t7, 32($s3)
	sw	$a3, 40($s3)
	sw	$t3, 44($s3)
	lui	$s6, 0x1f80
	lw	$s6, 28($s6)
	nop
	addi	$s6, $s6, 2
	andi	$a1, $s6, 0xfffc
	addu	$a1, $a1, $s4
	lw	$v0, 0($a1)
	nop
	sw	$v0, 0($s3)
	addiu	$v0, $zero, 12
	sb	$v0, 3($s3)
	sw	$s3, 0($a1)
	sb	$zero, 3($a1)
	lw	$a1, 16($sp)
	nop
	addu	$v0, $a1, $sp
	sw	$s3, 0($v0)
	addiu	$a1, $a1, 4
	sw	$a1, 16($sp)
	lui	$a1, 0x800
	and	$a1, $a1, $t9
	bne	$a1, $zero, .LiegsSubdivideH4_D88
	nop
	addiu	$a1, $zero, 9
	sb	$a1, 3($s3)
	j	.LiegsSubdivideH4_D8C
	addiu	$s3, $s3, 40
.LiegsSubdivideH4_D88:
	addiu	$s3, $s3, 52
.LiegsSubdivideH4_D8C:
	lw	$a3, 80($sp)
	lw	$a2, 16($sp)
	andi	$at, $a3, 0xff
	beq	$at, $zero, .LiegsSubdivideH4_E18
	srl	$a2, $a2, 0x2
	addu	$v1, $sp, $zero
.LiegsSubdivideH4_DA4:
	beq	$a2, $zero, .LiegsSubdivideH4_E18
	lw	$a0, 0($v1)
	nop
	lw	$t7, 4($a0)
	lwc2	$12, 8($a0)
	lwc2	$13, 20($a0)
	lwc2	$14, 32($a0)
	lw	$t3, 44($a0)
	lui	$t6, 0x800
	and	$t7, $t7, $t6
	xor	$t7, $t7, $zero
	sltiu	$t7, $t7, 1
	jal	iegsDisplay_8001FB90
	nop
	beq	$v0, $zero, .LiegsSubdivideH4_DFC
	nop
	jal	iegsSubdivideH4
	nop
.LiegsSubdivideH4_DEC:
	lw	$a3, 80($sp)
	addi	$a2, $a2, -1
	j	.LiegsSubdivideH4_DA4
	addiu	$v1, $v1, 4
.LiegsSubdivideH4_DFC:
	andi	$at, $a3, 0x2000
	beq	$at, $zero, .LiegsSubdivideH4_DEC
	nop
	jal	0x80021588
	nop
	j	.LiegsSubdivideH4_DEC
	nop
.LiegsSubdivideH4_E18:
	lw	$a3, 80($sp)
	lw	$v1, 76($sp)
	lw	$a2, 72($sp)
	lw	$a1, 68($sp)
	lw	$a0, 64($sp)
	lw	$fp, 60($sp)
	lw	$ra, 56($sp)
	lw	$s0, 52($sp)
	lw	$s7, 48($sp)
	lw	$s6, 44($sp)
	lw	$s5, 40($sp)
	lw	$s4, 36($sp)
	lw	$s2, 28($sp)
	lw	$s1, 24($sp)
	addiu	$sp, $sp, 84
	jr	$ra
	nop
.LiegsSubdivideH4_E5C:
	lui	$at, 0x8012
	sw	$s3, 6556($at)
	j	.LiegsSubdivideH4_E18
	nop
	.end	iegsSubdivideH4
