# gLOSFace - SF3 retail SCUS_946.40 0x8009BDF0, 384 bytes. Name from the SF2 prototype SYPHON.MAP: the symbol gLOSFace (SF2
# 0x800947FC) sits at the same position just before gTestHit/gTestRay and LOSRotBoxV; despite its g prefix it is this routine
# (SF2 gives it 380 bytes up to gTestHit; SF3's copy is 384).
#
# Judged hand-written assembly: 28-byte stack frame (not 8-byte aligned; gcc always rounds to 8), trapping sub/add, raw cop2
# register shuffles (mfc2/mtc2 of SXY0/SXY2 to flip the winding) and caller state read from s1 and the scratchpad
# (0x1F80000C) instead of arguments. Called 12 times by LOSRotBoxV, once per box face triangle: tests the transformed face and,
# when it may be hit, transforms it to world space (LosTransformFaceToWorld) and intersects the ray with its plane
# (LOSGeometry_GetIntersectLine2AnimFacePlane).
# Matched as an assembly source file (user decision 2026-12-03 10:44, second); converted with agents\_wip\main-a\asm\dis2s.py.
# SYMS: LosTransformFaceToWorld=0x8009C904 LOSGeometry_GetIntersectLine2AnimFacePlane=0x8009CFC8
	.set	noreorder
	.set	noat
	.text
	.globl	gLOSFace
	.ent	gLOSFace
gLOSFace:
	addiu	$sp, $sp, -28
	sw	$ra, 24($sp)
	lui	$t0, 0x1f80
	lw	$t0, 12($t0)
	nop
	bgtz	$t0, .LgLOSFace_BE28
	nop
	mfc2	$v0, $12
	mfc2	$t0, $14
	mtc2	$v0, $14
	mtc2	$t0, $12
	addu	$t0, $s1, $zero
	addu	$s1, $s3, $zero
	addu	$s3, $t0, $zero
.LgLOSFace_BE28:
	.word	0x4b400006		# NCLIP
	addu	$v0, $zero, $zero
	mfc2	$t0, $24
	nop
	blez	$t0, .LgLOSFace_BF5C
	nop
	mfc2	$t0, $12
	mfc2	$t1, $13
	mfc2	$t2, $14
	xor	$t3, $t0, $t1
	bltz	$t3, .LgLOSFace_BE60
	xor	$t3, $t0, $t2
	bgez	$t3, .LgLOSFace_BF5C
	nop
.LgLOSFace_BE60:
	sll	$t0, $t0, 0x10
	sll	$t1, $t1, 0x10
	sll	$t2, $t2, 0x10
	xor	$t3, $t0, $t1
	bltz	$t3, .LgLOSFace_BE80
	xor	$t3, $t0, $t2
	bgez	$t3, .LgLOSFace_BF5C
	nop
.LgLOSFace_BE80:
	sll	$s1, $s1, 0x3
	add	$s1, $s1, $s4
	lw	$t7, 4($s1)
	lw	$t8, 8($s1)
	sw	$t7, 48($s0)
	sw	$t8, 52($s0)
	sll	$s2, $s2, 0x3
	add	$s2, $s2, $s4
	lw	$t7, 4($s2)
	lw	$t8, 8($s2)
	sw	$t7, 56($s0)
	sw	$t8, 60($s0)
	sll	$s3, $s3, 0x3
	add	$s3, $s3, $s4
	lw	$t7, 4($s3)
	lw	$t8, 8($s3)
	sw	$t7, 64($s0)
	sw	$t8, 68($s0)
	lui	$t7, 0x8014
	addiu	$t7, $t7, -25488
	addiu	$t8, $s0, 48
	sw	$t8, 24($t7)
	addiu	$t8, $t8, 8
	sw	$t8, 28($t7)
	addiu	$t8, $t8, 8
	sw	$t8, 32($t7)
	lui	$t7, 0x800a
	lw	$t7, -16536($t7)
	nop
	lw	$t8, 72($t7)
	lui	$t7, 0x8011
	addiu	$t7, $t7, -3888
	beq	$t8, $zero, .LgLOSFace_BF28
	nop
	lw	$t8, 12($t8)
	nop
	beq	$t7, $t8, .LgLOSFace_BF28
	nop
	lui	$a0, 0x8014
	addiu	$a0, $a0, -25488
	jal	LosTransformFaceToWorld
	addu	$a1, $t8, $zero
.LgLOSFace_BF28:
	lui	$a0, 0x800a
	lw	$a0, -16532($a0)
	lui	$t7, 0x800a
	lw	$t7, -16536($t7)
	lui	$a1, 0x8014
	addiu	$a1, $a1, -25488
	addiu	$a2, $t7, 32
	jal	LOSGeometry_GetIntersectLine2AnimFacePlane
	addiu	$a3, $t7, 16
	beq	$v0, $zero, .LgLOSFace_BF58
	addiu	$v0, $zero, 1
	addu	$v0, $zero, $zero
.LgLOSFace_BF58:
	lw	$ra, 24($sp)
.LgLOSFace_BF5C:
	addiu	$sp, $sp, 28
	jr	$ra
	nop
	nop
	nop
	.end	gLOSFace
