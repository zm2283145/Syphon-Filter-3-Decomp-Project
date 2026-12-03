# LOSVectorNormal - SF3 retail SCUS_946.40 0x8009C56C, 304 bytes (SF2 SYPHON.MAP name: same position before LOSCalculateZ,
# same 304-byte size as SF2 0x80094F7C).
#
# Judged hand-written assembly: trapping neg/sub/add/addi (0x8009C580, 0x8009C58C, 0x8009C598, 0x8009C5B8, 0x8009C5F4,
# 0x8009C5F8, 0x8009C618, 0x8009C620, 0x8009C638, 0x8009C640) - 0 of 1151 C-matched SF3 functions contain them
# (agents/_wip/main-a/asm/EVIDENCE.md); $at used as a data register (li at,-2 / and); t-registers only; raw cop2 SQR and GPF.
# Normalises the vector at a0 into a1 (Sony VectorNormal algorithm): scales the input by its leading-zero count (LZCS/LZCR),
# squares it with SQR, takes the inverse square root from the halfword table read at 0x800C1184 and
# scales with GPF.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second); converted with agents\_wip\main-a\asm\dis2s.py.
	.set	noreorder
	.set	noat
	.text
	.globl	LOSVectorNormal
	.ent	LOSVectorNormal
LOSVectorNormal:
	lw	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 8($a0)
	bgez	$t0, .LLOSVectorNormal_C584
	addu	$t3, $t0, $zero
	neg	$t3, $t0
.LLOSVectorNormal_C584:
	bgez	$t1, .LLOSVectorNormal_C590
	addu	$t4, $t1, $zero
	neg	$t4, $t1
.LLOSVectorNormal_C590:
	bgez	$t2, .LLOSVectorNormal_C59C
	addu	$t5, $t2, $zero
	neg	$t5, $t2
.LLOSVectorNormal_C59C:
	or	$t3, $t3, $t4
	or	$t3, $t3, $t5
	mtc2	$t3, $30
	nop
	nop
	mfc2	$t3, $31
	addiu	$t4, $zero, 18
	sub	$t4, $t4, $t3
	blez	$t4, .LLOSVectorNormal_C5D0
	nop
	srav	$t0, $t0, $t4
	srav	$t1, $t1, $t4
	srav	$t2, $t2, $t4
.LLOSVectorNormal_C5D0:
	mtc2	$t0, $9
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	.word	0x4aa00428		# SQR
	mfc2	$t3, $25
	mfc2	$t4, $26
	mfc2	$t5, $27
	add	$t3, $t3, $t4
	add	$v0, $t3, $t5
	mtc2	$v0, $30
	nop
	nop
	mfc2	$v1, $31
	addiu	$at, $zero, -2
	and	$v1, $v1, $at
	addiu	$t6, $zero, 31
	sub	$t6, $t6, $v1
	sra	$t6, $t6, 0x1
	addi	$t3, $v1, -24
	bltz	$t3, .LLOSVectorNormal_C634
	nop
	j	.LLOSVectorNormal_C640
	sllv	$t4, $v0, $t3
.LLOSVectorNormal_C634:
	addiu	$t3, $zero, 24
	sub	$t3, $t3, $v1
	srav	$t4, $v0, $t3
.LLOSVectorNormal_C640:
	addi	$t4, $t4, -64
	sll	$t4, $t4, 0x1
	lui	$at, 0x800c
	addu	$at, $at, $t4
	lh	$t5, 4484($at)
	nop
	mtc2	$t5, $8
	mtc2	$t0, $9
	mtc2	$t1, $10
	mtc2	$t2, $11
	nop
	nop
	.word	0x4b90003d		# GPF
	mfc2	$t0, $25
	mfc2	$t1, $26
	mfc2	$t2, $27
	srav	$t0, $t0, $t6
	srav	$t1, $t1, $t6
	srav	$t2, $t2, $t6
	sw	$t0, 0($a1)
	sw	$t1, 4($a1)
	jr	$ra
	sw	$t2, 8($a1)
	.end	LOSVectorNormal
