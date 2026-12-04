# SF3 retail 0x8009BDF0, 376 bytes. SfLosTestBoxFace is the descriptive name
# used by the SF1 project for the corresponding unnamed helper. SF2 SYPHON.MAP
# labels the writable selector before the helper gLOSFace (0x800947FC).
# LOSRotBoxV calls this once per box triangle. The 28-byte frame, trapping
# arithmetic, GTE winding reversal and inputs in saved registers indicate
# hand-written assembly. The two words following the return delay slot at
# 0x8009BF64 hold the current hit and ray pointers.
	.set	noreorder
	.set	noat
	.text
	.globl	SfLosTestBoxFace
	.ent	SfLosTestBoxFace
SfLosTestBoxFace:
	addiu	$sp, $sp, -28
	sw	$ra, 24($sp)
	lui	$t0, 0x1f80
	lw	$t0, 12($t0)
	nop
	bgtz	$t0, .LSfLosTestBoxFace_BE28
	nop
	mfc2	$v0, $12
	mfc2	$t0, $14
	mtc2	$v0, $14
	mtc2	$t0, $12
	addu	$t0, $s1, $zero
	addu	$s1, $s3, $zero
	addu	$s3, $t0, $zero
.LSfLosTestBoxFace_BE28:
	.word	0x4b400006		# NCLIP
	addu	$v0, $zero, $zero
	mfc2	$t0, $24
	nop
	blez	$t0, .LSfLosTestBoxFace_BF5C
	nop
	mfc2	$t0, $12
	mfc2	$t1, $13
	mfc2	$t2, $14
	xor	$t3, $t0, $t1
	bltz	$t3, .LSfLosTestBoxFace_BE60
	xor	$t3, $t0, $t2
	bgez	$t3, .LSfLosTestBoxFace_BF5C
	nop
.LSfLosTestBoxFace_BE60:
	sll	$t0, $t0, 0x10
	sll	$t1, $t1, 0x10
	sll	$t2, $t2, 0x10
	xor	$t3, $t0, $t1
	bltz	$t3, .LSfLosTestBoxFace_BE80
	xor	$t3, $t0, $t2
	bgez	$t3, .LSfLosTestBoxFace_BF5C
	nop
.LSfLosTestBoxFace_BE80:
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
	lui	$t7, %hi(gTestHit)
	lw	$t7, %lo(gTestHit)($t7)
	nop
	lw	$t8, 72($t7)
	lui	$t7, 0x8011
	addiu	$t7, $t7, -3888
	beq	$t8, $zero, .LSfLosTestBoxFace_BF28
	nop
	lw	$t8, 12($t8)
	nop
	beq	$t7, $t8, .LSfLosTestBoxFace_BF28
	nop
	lui	$a0, 0x8014
	addiu	$a0, $a0, -25488
	jal	LosTransformFaceToWorld
	addu	$a1, $t8, $zero
.LSfLosTestBoxFace_BF28:
	lui	$a0, %hi(gTestRay)
	lw	$a0, %lo(gTestRay)($a0)
	lui	$t7, %hi(gTestHit)
	lw	$t7, %lo(gTestHit)($t7)
	lui	$a1, 0x8014
	addiu	$a1, $a1, -25488
	addiu	$a2, $t7, 32
	jal	LOSGeometry_GetIntersectLine2AnimFacePlane
	addiu	$a3, $t7, 16
	beq	$v0, $zero, .LSfLosTestBoxFace_BF58
	addiu	$v0, $zero, 1
	addu	$v0, $zero, $zero
.LSfLosTestBoxFace_BF58:
	lw	$ra, 24($sp)
.LSfLosTestBoxFace_BF5C:
	addiu	$sp, $sp, 28
	jr	$ra
	nop
	.end	SfLosTestBoxFace
