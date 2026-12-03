# LOSRotBoxV - SF3 retail SCUS_946.40 0x8009BF70, 1532 bytes (SF2 SYPHON.MAP name: same position after gLOSFace/gTestHit/gTestRay
# and before LOSVectorNormal, same 1532-byte size as SF2 0x80094980).
#
# Judged hand-written assembly: 14 trapping add/addi/sub/neg (0 of 1151 C-matched SF3 functions contain any;
# agents/_wip/main-a/asm/EVIDENCE.md), s0 saved above the other s-registers at 68(sp), arguments parked in the scratchpad
# (0x1F80000C) and in the gTestHit/gTestRay words (0x80099F68/0x80099F6C), raw cop2 RTPT/RTPS. Projects the eight corners of a
# rotated box with RTPT and runs gLOSFace on each of its 12 triangles.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second); converted with agents\_wip\main-a\asm\dis2s.py.
# SYMS: gLOSFace=0x8009BDF0
	.set	noreorder
	.set	noat
	.text
	.globl	LOSRotBoxV
	.ent	LOSRotBoxV
LOSRotBoxV:
	addiu	$sp, $sp, -72
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s3, 32($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$ra, 44($sp)
	sw	$s0, 68($sp)
	lui	$at, 0x1f80
	sw	$a1, 12($at)
	lui	$at, 0x800a
	sw	$a2, -16536($at)
	lui	$at, 0x800a
	sw	$a3, -16532($at)
	addu	$s1, $zero, $zero
	addu	$s2, $zero, $zero
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	lwc2	$0, 4($a0)
	lwc2	$1, 8($a0)
	lwc2	$2, 12($a0)
	lwc2	$3, 16($a0)
	lwc2	$4, 20($a0)
	lwc2	$5, 24($a0)
	nop
	nop
	.word	0x4a280030		# RTPT
	mfc2	$t6, $17
	swc2	$12, 0($s5)
	mfc2	$t7, $18
	swc2	$13, 8($s5)
	mfc2	$t8, $19
	swc2	$14, 16($s5)
	bltz	$a1, .LLOSRotBoxV_C010
	lhu	$t9, 2($a0)
	ori	$at, $zero, 0xffff
	bne	$t9, $at, .LLOSRotBoxV_C010
	nop
	beq	$t6, $zero, .LLOSRotBoxV_C244
	nop
.LLOSRotBoxV_C010:
	lwc2	$0, 28($a0)
	lwc2	$1, 32($a0)
	lwc2	$2, 36($a0)
	lwc2	$3, 40($a0)
	lwc2	$4, 44($a0)
	lwc2	$5, 48($a0)
	nop
	nop
	.word	0x4a280030		# RTPT
	beq	$t6, $zero, .LLOSRotBoxV_C040
	sw	$t6, 4($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_C040:
	beq	$t7, $zero, .LLOSRotBoxV_C04C
	sw	$t7, 12($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_C04C:
	beq	$t8, $zero, .LLOSRotBoxV_C058
	sw	$t8, 20($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_C058:
	mfc2	$t6, $17
	swc2	$12, 24($s5)
	mfc2	$t7, $18
	swc2	$13, 32($s5)
	mfc2	$t8, $19
	swc2	$14, 40($s5)
	lwc2	$0, 52($a0)
	lwc2	$1, 56($a0)
	lwc2	$2, 60($a0)
	lwc2	$3, 64($a0)
	nop
	nop
	.word	0x4a280030		# RTPT
	beq	$t6, $zero, .LLOSRotBoxV_C098
	sw	$t6, 28($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_C098:
	beq	$t7, $zero, .LLOSRotBoxV_C0A4
	sw	$t7, 36($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_C0A4:
	beq	$t8, $zero, .LLOSRotBoxV_C0B0
	sw	$t8, 44($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_C0B0:
	beq	$s2, $zero, .LLOSRotBoxV_C244
	nop
	mfc2	$t6, $17
	swc2	$12, 48($s5)
	mfc2	$t7, $18
	swc2	$13, 56($s5)
	beq	$t6, $zero, .LLOSRotBoxV_C0D4
	sw	$t6, 52($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_C0D4:
	beq	$t7, $zero, .LLOSRotBoxV_C0E0
	sw	$t7, 60($s5)
	addi	$s2, $s2, 1
.LLOSRotBoxV_C0E0:
	bltz	$a1, .LLOSRotBoxV_C0F4
	nop
	slti	$at, $s2, 3
	bne	$at, $zero, .LLOSRotBoxV_C244
	addiu	$s3, $s2, -1
.LLOSRotBoxV_C0F4:
	addiu	$at, $zero, 8
	beq	$s2, $at, .LLOSRotBoxV_C20C
	nop
	cfc2	$t0, $5
	cfc2	$t1, $6
	cfc2	$t2, $7
	sw	$t0, 48($sp)
	sw	$t1, 52($sp)
	sw	$t2, 56($sp)
	cfc2	$t0, $0
	cfc2	$t1, $1
	cfc2	$t2, $2
	cfc2	$t3, $3
	cfc2	$t4, $4
	lui	$t5, 0x8012
	lw	$t5, 9888($t5)
	nop
	lw	$t6, 0($t5)
	lw	$t7, 4($t5)
	lw	$t8, 8($t5)
	ctc2	$t6, $0
	ctc2	$t7, $1
	ctc2	$t8, $2
	lw	$t6, 12($t5)
	lw	$t7, 16($t5)
	ctc2	$t6, $3
	ctc2	$t7, $4
	lw	$t6, 20($t5)
	lw	$t7, 24($t5)
	lw	$t8, 28($t5)
	ctc2	$t6, $5
	ctc2	$t7, $6
	ctc2	$t8, $7
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	addu	$t9, $s5, $zero
	addiu	$t6, $zero, 8
.LLOSRotBoxV_C188:
	lw	$t5, 4($s5)
	addi	$t6, $t6, -1
	bne	$t5, $zero, .LLOSRotBoxV_C1D4
	sub	$t7, $s5, $t9
	add	$t7, $t7, $a0
	lwc2	$0, 4($t7)
	lwc2	$1, 8($t7)
	nop
	nop
	.word	0x4a180001		# RTPS
	nop
	mfc2	$t7, $19
	nop
	beq	$t7, $zero, .LLOSRotBoxV_C1D4
	nop
	mfc2	$t7, $14
	nop
	xori	$t7, $t7, 0xffff
	sw	$t7, 0($s5)
.LLOSRotBoxV_C1D4:
	addi	$s5, $s5, 8
	bne	$t6, $zero, .LLOSRotBoxV_C188
	nop
	ctc2	$t0, $0
	ctc2	$t1, $1
	ctc2	$t2, $2
	ctc2	$t3, $3
	ctc2	$t4, $4
	lw	$t0, 48($sp)
	lw	$t1, 52($sp)
	lw	$t2, 56($sp)
	ctc2	$t0, $5
	ctc2	$t1, $6
	ctc2	$t2, $7
.LLOSRotBoxV_C20C:
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	lh	$t0, 0($s5)
	addiu	$s3, $zero, 7
	beq	$t0, $zero, .LLOSRotBoxV_C24C
	addiu	$s5, $s5, 8
.LLOSRotBoxV_C224:
	lh	$t1, 0($s5)
	addiu	$s5, $s5, 8
	beq	$t1, $zero, .LLOSRotBoxV_C24C
	xor	$t1, $t1, $t0
	bltz	$t1, .LLOSRotBoxV_C24C
	addiu	$s3, $s3, -1
	bgtz	$s3, .LLOSRotBoxV_C224
	nop
.LLOSRotBoxV_C244:
	j	.LLOSRotBoxV_C544
	addu	$v0, $zero, $zero
.LLOSRotBoxV_C24C:
	addiu	$s3, $zero, 7
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	lw	$t0, 0($s5)
	addiu	$s5, $s5, 8
	srl	$at, $t0, 0x10
	beq	$at, $zero, .LLOSRotBoxV_C294
.LLOSRotBoxV_C268:
	lw	$t1, 0($s5)
	addiu	$s5, $s5, 8
	srl	$at, $t1, 0x10
	beq	$at, $zero, .LLOSRotBoxV_C294
	xor	$t1, $t1, $t0
	bltz	$t1, .LLOSRotBoxV_C294
	addiu	$s3, $s3, -1
	bgtz	$s3, .LLOSRotBoxV_C268
	nop
	j	.LLOSRotBoxV_C544
	addu	$v0, $zero, $zero
.LLOSRotBoxV_C294:
	addiu	$s3, $zero, 8
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	addu	$s4, $zero, $zero
.LLOSRotBoxV_C2A4:
	lw	$t9, 4($s5)
	addiu	$s5, $s5, 8
	sub	$t9, $t9, $a1
	bgtz	$t9, .LLOSRotBoxV_C2C0
	nop
	add	$t8, $t9, $a1
	addiu	$s4, $s4, 1
.LLOSRotBoxV_C2C0:
	addiu	$s3, $s3, -1
	bgtz	$s3, .LLOSRotBoxV_C2A4
	nop
	slti	$at, $s4, 3
	beq	$at, $zero, .LLOSRotBoxV_C2DC
	addiu	$v0, $zero, 1
	addu	$v0, $zero, $zero
.LLOSRotBoxV_C2DC:
	sw	$t8, 4($a2)
	sw	$v0, 0($a2)
	lui	$s5, 0x1f80
	ori	$s5, $s5, 0x10
	addu	$s4, $a0, $zero
	addu	$s0, $a2, $zero
	addiu	$t0, $zero, 0
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 40($s5)
	lwc2	$13, 8($s5)
	lwc2	$14, 0($s5)
	addiu	$s1, $zero, 5
	addiu	$s2, $zero, 1
	jal	gLOSFace
	addiu	$s3, $zero, 0
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 1
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 56($s5)
	lwc2	$13, 24($s5)
	lwc2	$14, 8($s5)
	addiu	$s1, $zero, 7
	addiu	$s2, $zero, 3
	jal	gLOSFace
	addiu	$s3, $zero, 1
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 2
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 56($s5)
	lwc2	$13, 40($s5)
	lwc2	$14, 32($s5)
	addiu	$s1, $zero, 7
	addiu	$s2, $zero, 5
	jal	gLOSFace
	addiu	$s3, $zero, 4
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 3
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 32($s5)
	lwc2	$13, 0($s5)
	lwc2	$14, 16($s5)
	addiu	$s1, $zero, 4
	addiu	$s2, $zero, 0
	jal	gLOSFace
	addiu	$s3, $zero, 2
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 4
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 48($s5)
	lwc2	$13, 16($s5)
	lwc2	$14, 24($s5)
	addiu	$s1, $zero, 6
	addiu	$s2, $zero, 2
	jal	gLOSFace
	addiu	$s3, $zero, 3
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 5
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 24($s5)
	lwc2	$13, 16($s5)
	lwc2	$14, 0($s5)
	addiu	$s1, $zero, 3
	addiu	$s2, $zero, 2
	jal	gLOSFace
	addiu	$s3, $zero, 0
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 6
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 0($s5)
	lwc2	$13, 32($s5)
	lwc2	$14, 40($s5)
	addiu	$s1, $zero, 0
	addiu	$s2, $zero, 4
	jal	gLOSFace
	addiu	$s3, $zero, 5
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 7
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 8($s5)
	lwc2	$13, 40($s5)
	lwc2	$14, 56($s5)
	addiu	$s1, $zero, 1
	addiu	$s2, $zero, 5
	jal	gLOSFace
	addiu	$s3, $zero, 7
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 8
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 32($s5)
	lwc2	$13, 48($s5)
	lwc2	$14, 56($s5)
	addiu	$s1, $zero, 4
	addiu	$s2, $zero, 6
	jal	gLOSFace
	addiu	$s3, $zero, 7
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 9
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 16($s5)
	lwc2	$13, 48($s5)
	lwc2	$14, 32($s5)
	addiu	$s1, $zero, 2
	addiu	$s2, $zero, 6
	jal	gLOSFace
	addiu	$s3, $zero, 4
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 10
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 24($s5)
	lwc2	$13, 56($s5)
	lwc2	$14, 48($s5)
	addiu	$s1, $zero, 3
	addiu	$s2, $zero, 7
	jal	gLOSFace
	addiu	$s3, $zero, 6
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	addiu	$t0, $zero, 11
	lui	$at, 0x800a
	sw	$t0, -16916($at)
	lwc2	$12, 0($s5)
	lwc2	$13, 8($s5)
	lwc2	$14, 24($s5)
	addiu	$s1, $zero, 0
	addiu	$s2, $zero, 1
	jal	gLOSFace
	addiu	$s3, $zero, 3
	bne	$v0, $zero, .LLOSRotBoxV_C540
	nop
	nop
	j	.LLOSRotBoxV_C244
	nop
.LLOSRotBoxV_C540:
	addiu	$v0, $zero, 1
.LLOSRotBoxV_C544:
	lw	$s1, 24($sp)
	lw	$s2, 28($sp)
	lw	$s3, 32($sp)
	lw	$s4, 36($sp)
	lw	$s5, 40($sp)
	lw	$ra, 44($sp)
	lw	$s0, 68($sp)
	addiu	$sp, $sp, 72
	jr	$ra
	nop
	.end	LOSRotBoxV
