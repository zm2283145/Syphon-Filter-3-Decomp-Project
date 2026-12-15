# EGSDisplaySortHMD - SF3 retail SCUS_946.40 0x8001B10C, 2184 bytes (NAME IS A GUESS by position from the SF2 SYPHON.MAP (SF2 EGSDisplaySortHMD is 1424 bytes))
#
# Judged hand-written assembly: hand-written sort loop: s-registers saved in s1..s7,s0,ra,fp order, raw cop2 commands, trapping arithmetic; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (labels, ABI register names, GTE command
# names, named call targets); per-instruction commentary still to be added.

# SYMS: EGSDisplaySetupGTE_SP=0x8001AE50 gSortInfo=0x8001CD9C
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortHMD
	.ent	EGSDisplaySortHMD
EGSDisplaySortHMD:
	addiu	$sp, $sp, -80
	sw	$s1, 24($sp)
	sw	$s2, 28($sp)
	sw	$s3, 32($sp)
	sw	$s4, 36($sp)
	sw	$s5, 40($sp)
	sw	$s6, 44($sp)
	sw	$s7, 48($sp)
	sw	$s0, 52($sp)
	sw	$ra, 56($sp)
	sw	$fp, 60($sp)
	lui	$t7, 0x1f80
	sw	$sp, 1020($t7)
	addiu	$t0, $t7, 0
	addiu	$t1, $t7, 136
	lui	$t2, 0x8012
	lw	$t2, 6768($t2)
	lui	$t3, 0x8012
	lw	$t3, 6772($t3)
	sw	$t0, 0($t1)
	sw	$t2, 128($t7)
	sw	$t3, 132($t7)
	lui	$t0, 0x8012
	lh	$t0, 6470($t0)
	nop
	sw	$t0, 4($sp)
	lui	$t0, 0x8012
	lw	$t0, 6748($t0)
	nop
	sw	$t0, 8($sp)
	sw	$a3, 76($sp)
	sw	$a2, 72($sp)
	sra	$s5, $a1, 0x10
	andi	$a1, $a1, 0xffff
	lui	$fp, 0x8014
	addiu	$fp, $fp, 5264
	lui	$s7, 0x1f80
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t4, 16($fp)
	sw	$t0, 64($s7)
	sw	$t1, 68($s7)
	sw	$t2, 72($s7)
	sw	$t3, 76($s7)
	sw	$t4, 80($s7)
	lui	$fp, 0x8014
	addiu	$fp, $fp, 5200
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t4, 16($fp)
	lw	$t5, 20($fp)
	lw	$t6, 24($fp)
	lw	$t7, 28($fp)
	sw	$t0, 96($s7)
	sw	$t1, 100($s7)
	sw	$t2, 104($s7)
	sw	$t3, 108($s7)
	sw	$t4, 112($s7)
	sw	$t5, 116($s7)
	sw	$t6, 120($s7)
	sw	$t7, 124($s7)
	lui	$t0, 0x34ff
	ori	$t0, $t0, 0xffff
	sw	$t0, 64($sp)
	addiu	$s1, $a0, 36
	lui	$s4, 0x8014
	lw	$s4, 11996($s4)
	lw	$t1, 8($a0)
	addiu	$s2, $a0, 36
	sll	$t2, $t1, 0x2
	add	$s2, $s2, $t2
	lw	$t0, 76($sp)
	nop
	lw	$t1, 24($t0)
	lw	$s3, 4($a0)
	sw	$t1, 76($sp)
	lui	$v1, 0x1f80
	ori	$v1, $v1, 0xa0
.LEGSDisplaySortHMD_B254:
	lw	$a0, 0($t1)
	jal	EGSDisplaySetupGTE_SP
	nop
	lui	$t6, 0x1f80
	lw	$t6, 132($t6)
	lw	$t0, 8($sp)
	sll	$t4, $t6, 0x10
	or	$t5, $t4, $t6
	lw	$t1, 0($t0)
	lw	$t2, 4($t0)
	lw	$t3, 8($t0)
	or	$t1, $t1, $t4
	ctc2	$t1, $16
	or	$t2, $t2, $t6
	ctc2	$t2, $17
	ctc2	$t5, $18
	or	$t3, $t3, $t4
	ctc2	$t3, $19
	ctc2	$t5, $20
	addiu	$t0, $t0, 12
	sw	$t0, 8($sp)
	lw	$s7, 8($s2)
	addiu	$fp, $s2, 68
	slti	$at, $a1, 2560
	bne	$at, $zero, .LEGSDisplaySortHMD_B2C0
	addiu	$s0, $zero, 2
	addi	$s0, $s0, 1
.LEGSDisplaySortHMD_B2C0:
	blez	$v1, .LEGSDisplaySortHMD_B2F4
	nop
	lui	$at, 0x1f80
	ori	$at, $at, 0xb8
	slt	$at, $v1, $at
	bne	$at, $zero, .LEGSDisplaySortHMD_B2F4
	nop
	lui	$t6, %hi(gSortInfo)
	lw	$t6, %lo(gSortInfo)($t6)
	lui	$at, 0x1f80
	ori	$at, $at, 0xa0
	sub	$v1, $v1, $at
	add	$v1, $t6, $v1
.LEGSDisplaySortHMD_B2F4:
	addu	$t9, $v1, $zero
	blez	$v1, .LEGSDisplaySortHMD_B32C
	nop
	lui	$at, 0x1f80
	ori	$at, $at, 0xb8
	slt	$at, $t9, $at
	bne	$at, $zero, .LEGSDisplaySortHMD_B32C
	nop
	lui	$t6, %hi(gSortInfo)
	lw	$t6, %lo(gSortInfo)($t6)
	lui	$at, 0x1f80
	ori	$at, $at, 0xa0
	sub	$t9, $t9, $at
	add	$t9, $t6, $t9
.LEGSDisplaySortHMD_B32C:
	lwc2	$0, 0($fp)
	lwc2	$1, 4($fp)
	lwc2	$2, 8($fp)
	lwc2	$3, 12($fp)
	lwc2	$4, 16($fp)
	lwc2	$5, 20($fp)
	nop
	nop
.LEGSDisplaySortHMD_B34C:
	.word	0x4a280030		# RTPT
	addiu	$s7, $s7, -1
	addiu	$fp, $fp, 24
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t7, 16($fp)
	lw	$t8, 20($fp)
	mfc2	$t4, $17
	mfc2	$t5, $12
	srlv	$t4, $t4, $s0
	sll	$t4, $t4, 0x16
	sll	$t6, $t5, 0x5
	srl	$t6, $t6, 0x15
	sll	$t6, $t6, 0xb
	or	$t4, $t4, $t6
	andi	$t5, $t5, 0x7ff
	or	$t4, $t4, $t5
	sw	$t4, 0($t9)
	mfc2	$t4, $18
	mfc2	$t5, $13
	srlv	$t4, $t4, $s0
	sll	$t4, $t4, 0x16
	sll	$t6, $t5, 0x5
	srl	$t6, $t6, 0x15
	sll	$t6, $t6, 0xb
	or	$t4, $t4, $t6
	andi	$t5, $t5, 0x7ff
	or	$t4, $t4, $t5
	sw	$t4, 8($t9)
	mfc2	$t4, $19
	mfc2	$t5, $14
	srlv	$t4, $t4, $s0
	sll	$t4, $t4, 0x16
	sll	$t6, $t5, 0x5
	srl	$t6, $t6, 0x15
	sll	$t6, $t6, 0xb
	or	$t4, $t4, $t6
	andi	$t5, $t5, 0x7ff
	or	$t4, $t4, $t5
	beq	$s7, $zero, .LEGSDisplaySortHMD_B450
	sw	$t4, 16($t9)
	mtc2	$t0, $0
	mtc2	$t1, $1
	mtc2	$t2, $2
	mtc2	$t3, $3
	mtc2	$t7, $4
	mtc2	$t8, $5
	addi	$t9, $t9, 24
	blez	$v1, .LEGSDisplaySortHMD_B34C
	nop
	lui	$at, 0x1f80
	ori	$at, $at, 0xb8
	slt	$at, $t9, $at
	bne	$at, $zero, .LEGSDisplaySortHMD_B34C
	nop
	lui	$t6, %hi(gSortInfo)
	lw	$t6, %lo(gSortInfo)($t6)
	lui	$at, 0x1f80
	ori	$at, $at, 0xa0
	sub	$t9, $t9, $at
	add	$t9, $t6, $t9
	j	.LEGSDisplaySortHMD_B34C
	nop
.LEGSDisplaySortHMD_B450:
	lw	$s7, 12($s2)
	lwc2	$6, 64($sp)
	mtc2	$zero, $8
	lui	$t6, 0xff00
	ori	$t6, $t6, 0xff
	addu	$t9, $v1, $zero
	lui	$t5, 0xff
	ori	$t5, $t5, 0xffff
	blez	$v1, .LEGSDisplaySortHMD_B4AC
	nop
	lui	$at, 0x1f80
	ori	$at, $at, 0xb8
	slt	$at, $t9, $at
	bne	$at, $zero, .LEGSDisplaySortHMD_B4AC
	nop
	lui	$t6, %hi(gSortInfo)
	lw	$t6, %lo(gSortInfo)($t6)
	lui	$at, 0x1f80
	ori	$at, $at, 0xa0
	sub	$t9, $t9, $at
	add	$t9, $t6, $t9
	lui	$t6, 0xff00
	ori	$t6, $t6, 0xff
.LEGSDisplaySortHMD_B4AC:
	lwc2	$0, 0($fp)
	lwc2	$1, 4($fp)
	lwc2	$2, 8($fp)
	lwc2	$3, 12($fp)
	lwc2	$4, 16($fp)
	lwc2	$5, 20($fp)
	nop
.LEGSDisplaySortHMD_B4C8:
	nop
	.word	0x4af80416		# NCDT
	lui	$t1, 0x1f80
	lw	$t1, 136($t1)
	addu	$t2, $fp, $zero
	lw	$t3, 0($t1)
	nop
	beq	$t3, $zero, .LEGSDisplaySortHMD_B560
	addu	$t4, $zero, $zero
	bne	$t2, $t3, .LEGSDisplaySortHMD_B514
	addiu	$t2, $t2, 8
	mfc2	$t7, $20
	nop
	and	$t7, $t7, $t6
	mtc2	$t7, $20
	addiu	$t1, $t1, 4
	lw	$t3, 0($t1)
	lui	$at, 0x1f80
	sw	$t1, 136($at)
.LEGSDisplaySortHMD_B514:
	bne	$t2, $t3, .LEGSDisplaySortHMD_B53C
	addiu	$t2, $t2, 8
	mfc2	$t7, $21
	nop
	and	$t7, $t7, $t6
	mtc2	$t7, $21
	addiu	$t1, $t1, 4
	lw	$t3, 0($t1)
	lui	$at, 0x1f80
	sw	$t1, 136($at)
.LEGSDisplaySortHMD_B53C:
	bne	$t2, $t3, .LEGSDisplaySortHMD_B560
	nop
	mfc2	$t7, $22
	nop
	and	$t7, $t7, $t6
	mtc2	$t7, $22
	addiu	$t1, $t1, 4
	lui	$at, 0x1f80
	sw	$t1, 136($at)
.LEGSDisplaySortHMD_B560:
	addiu	$fp, $fp, 24
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t7, 16($fp)
	lw	$t8, 20($fp)
	addi	$s7, $s7, -1
	swc2	$20, 4($t9)
	swc2	$21, 12($t9)
	swc2	$22, 20($t9)
	beq	$s7, $zero, .LEGSDisplaySortHMD_B5F4
	nop
	mtc2	$t0, $0
	mtc2	$t1, $1
	mtc2	$t2, $2
	mtc2	$t3, $3
	mtc2	$t7, $4
	mtc2	$t8, $5
	addi	$t9, $t9, 24
	blez	$v1, .LEGSDisplaySortHMD_B4C8
	nop
	lui	$at, 0x1f80
	ori	$at, $at, 0xb8
	slt	$at, $t9, $at
	bne	$at, $zero, .LEGSDisplaySortHMD_B4C8
	nop
	lui	$t6, %hi(gSortInfo)
	lw	$t6, %lo(gSortInfo)($t6)
	lui	$at, 0x1f80
	ori	$at, $at, 0xa0
	sub	$t9, $t9, $at
	add	$t9, $t6, $t9
	lui	$t6, 0xff00
	ori	$t6, $t6, 0xff
	j	.LEGSDisplaySortHMD_B4C8
	nop
.LEGSDisplaySortHMD_B5F4:
	addiu	$s3, $s3, -1
	beq	$s3, $zero, .LEGSDisplaySortHMD_B628
	lw	$t0, 0($s2)
	lw	$t1, 76($sp)
	nop
	addiu	$t1, $t1, 4
	sw	$t1, 76($sp)
	lhu	$t2, 52($s2)
	nop
	sll	$t2, $t2, 0x3
	add	$v1, $v1, $t2
	j	.LEGSDisplaySortHMD_B254
	addu	$s2, $s2, $t0
.LEGSDisplaySortHMD_B628:
	lw	$s7, 4($s2)
	nop
	addiu	$s7, $s7, -1
	addiu	$s0, $zero, -4
	lui	$t9, %hi(gSortInfo)
	lw	$t9, %lo(gSortInfo)($t9)
	lw	$t1, 72($sp)
	nop
	mtlo	$t1
	lui	$v1, 0x1f80
	ori	$v1, $v1, 0xa0
.LEGSDisplaySortHMD_B654:
	lw	$t2, 8($s1)
	lw	$t1, 12($s1)
	srl	$t3, $t2, 0x10
	slti	$at, $t3, 23
	beq	$at, $zero, .LEGSDisplaySortHMD_B674
	nop
	j	.LEGSDisplaySortHMD_B678
	add	$t3, $t3, $v1
.LEGSDisplaySortHMD_B674:
	add	$t3, $t3, $t9
.LEGSDisplaySortHMD_B678:
	srl	$t5, $t1, 0x10
	slti	$at, $t5, 23
	beq	$at, $zero, .LEGSDisplaySortHMD_B690
	nop
	j	.LEGSDisplaySortHMD_B694
	add	$t5, $t5, $v1
.LEGSDisplaySortHMD_B690:
	add	$t5, $t5, $t9
.LEGSDisplaySortHMD_B694:
	andi	$t4, $t1, 0xffff
	slti	$at, $t4, 23
	beq	$at, $zero, .LEGSDisplaySortHMD_B6AC
	nop
	j	.LEGSDisplaySortHMD_B6B0
	add	$t4, $t4, $v1
.LEGSDisplaySortHMD_B6AC:
	add	$t4, $t4, $t9
.LEGSDisplaySortHMD_B6B0:
	lw	$t6, 0($t3)
	lw	$t7, 0($t4)
	lw	$t8, 0($t5)
	sll	$at, $t6, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t0, $t6, 0xa
	sra	$t0, $t0, 0x15
	sll	$t0, $t0, 0x10
	or	$t0, $t0, $at
	mtc2	$t0, $12
	sll	$at, $t7, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t0, $t7, 0xa
	sra	$t0, $t0, 0x15
	sll	$t0, $t0, 0x10
	or	$t0, $t0, $at
	mtc2	$t0, $13
	sll	$at, $t8, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t0, $t8, 0xa
	sra	$t0, $t0, 0x15
	sll	$t0, $t0, 0x10
	or	$t0, $t0, $at
	mtc2	$t0, $14
	srl	$t6, $t6, 0x16
	srl	$t7, $t7, 0x16
	srl	$t8, $t8, 0x16
	addi	$at, $a1, -2560
	bltz	$at, .LEGSDisplaySortHMD_B740
	nop
	sll	$t6, $t6, 0x1
	sll	$t7, $t7, 0x1
	sll	$t8, $t8, 0x1
.LEGSDisplaySortHMD_B740:
	.word	0x4b400006		# NCLIP
	add	$t6, $t6, $t7
	add	$s6, $t6, $t8
	beq	$s6, $zero, .LEGSDisplaySortHMD_B844
	mflo	$t1
	sub	$s6, $s6, $a1
	addi	$s6, $s6, 2
	and	$t7, $s6, $s0
	add	$t7, $t7, $t1
	mfc2	$t6, $24
	lw	$t0, 0($s1)
	blez	$t6, .LEGSDisplaySortHMD_B844
	lw	$t1, 4($s1)
	slti	$at, $t6, 65
	beq	$at, $zero, .LEGSDisplaySortHMD_B7C4
	nop
	mfc2	$s6, $12
	nop
	sll	$t6, $s6, 0x10
	sra	$t6, $t6, 0x10
	bgtz	$t6, .LEGSDisplaySortHMD_B79C
	nop
	neg	$t6, $t6
.LEGSDisplaySortHMD_B79C:
	slti	$at, $t6, 195
	beq	$at, $zero, .LEGSDisplaySortHMD_B844
	nop
	sra	$t6, $s6, 0x10
	bgtz	$t6, .LEGSDisplaySortHMD_B7B8
	nop
	neg	$t6, $t6
.LEGSDisplaySortHMD_B7B8:
	slti	$at, $t6, 123
	beq	$at, $zero, .LEGSDisplaySortHMD_B844
	nop
.LEGSDisplaySortHMD_B7C4:
	lw	$t3, 4($t3)
	lw	$t6, 0($t7)
	lui	$s6, 0x900
	sll	$t6, $t6, 0x8
	srl	$t6, $t6, 0x8
	srl	$at, $t3, 0x18
	beq	$at, $zero, .LEGSDisplaySortHMD_B8B0
	andi	$fp, $s5, 0x10
	bne	$fp, $zero, .LEGSDisplaySortHMD_B8FC
	lw	$fp, 4($sp)
	nop
	bne	$fp, $zero, .LEGSDisplaySortHMD_B7F8
	nop
.LEGSDisplaySortHMD_B7F8:
	or	$t6, $t6, $s6
	lw	$t4, 4($t4)
	lw	$t5, 4($t5)
	sw	$t6, 0($s4)
	bgtz	$s5, .LEGSDisplaySortHMD_B814
	lui	$t8, 0x200
	or	$t3, $t3, $t8
.LEGSDisplaySortHMD_B814:
	sw	$t3, 4($s4)
	swc2	$12, 8($s4)
	sw	$t0, 12($s4)
	sw	$t4, 16($s4)
	swc2	$13, 20($s4)
	sw	$t1, 24($s4)
	sw	$t5, 28($s4)
	swc2	$14, 32($s4)
	sh	$t2, 36($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	addiu	$s4, $s4, 40
.LEGSDisplaySortHMD_B844:
	addiu	$s1, $s1, 16
	bne	$s7, $zero, .LEGSDisplaySortHMD_B654
	addiu	$s7, $s7, -1
	lui	$at, 0x8014
	sw	$s4, 11996($at)
	lui	$sp, 0x1f80
	lw	$sp, 1020($sp)
	nop
	lw	$fp, 60($sp)
	lw	$ra, 56($sp)
	lw	$s0, 52($sp)
	lw	$s7, 48($sp)
	lw	$s6, 44($sp)
	lw	$s5, 40($sp)
	lw	$s4, 36($sp)
	lw	$s3, 32($sp)
	lw	$s2, 28($sp)
	lw	$s1, 24($sp)
	addiu	$sp, $sp, 80
	addu	$t3, $zero, $zero
	ctc2	$t3, $16
	ctc2	$t3, $17
	ctc2	$t3, $18
	ctc2	$t3, $19
	ctc2	$t3, $20
	jr	$ra
	nop
.LEGSDisplaySortHMD_B8B0:
	j	.LEGSDisplaySortHMD_B844
	nop
	lui	$s6, 0x700
	or	$t6, $t6, $s6
	sw	$t6, 0($s4)
	lui	$t4, 0xefff
	ori	$t4, $t4, 0xffff
	and	$t3, $t3, $t4
	sw	$t3, 4($s4)
	swc2	$12, 8($s4)
	sw	$t0, 12($s4)
	swc2	$13, 16($s4)
	sw	$t1, 20($s4)
	swc2	$14, 24($s4)
	sh	$t2, 28($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	j	.LEGSDisplaySortHMD_B844
	addiu	$s4, $s4, 32
.LEGSDisplaySortHMD_B8FC:
	lui	$t3, 0x1f80
	lw	$t3, 128($t3)
	nop
	slt	$at, $s4, $t3
	beq	$at, $zero, .LEGSDisplaySortHMD_B844
	nop
	lui	$t3, 0x2000
	ori	$t3, $t3, 0xff48
	lui	$s6, 0x400
	or	$t6, $t6, $s6
	sw	$t6, 0($s4)
	sw	$t3, 4($s4)
	swc2	$12, 8($s4)
	swc2	$13, 12($s4)
	swc2	$14, 16($s4)
	sw	$t8, 20($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	j	.LEGSDisplaySortHMD_B844
	addiu	$s4, $s4, 24

# A second entry in this tracked assembly block. INIT PlayerInit calls
# it twice to update texture-page and palette fields. The 72-byte loop matches both
# SF2 prototype EGSDisplayFixupMPC bodies and ends at the next unit.
	.globl	EGSDisplayFixupMPC
EGSDisplayFixupMPC:
	addiu	$t4, $a0, 36
	lw	$t5, 8($a0)
	sll	$a2, $a2, 0x6
	srl	$t5, $t5, 0x2
	addi	$t5, $t5, -1
.LEGSDisplaySortHMD_B960:
	lhu	$t0, 2($t4)
	lhu	$t1, 6($t4)
	andi	$t0, $t0, 0x3f
	or	$t0, $t0, $a2
	andi	$t1, $t1, 0xffe0
	or	$t1, $t1, $a1
	sh	$t0, 2($t4)
	sh	$t1, 6($t4)
	addiu	$t4, $t4, 16
	bne	$t5, $zero, .LEGSDisplaySortHMD_B960
	addiu	$t5, $t5, -1
	jr	$ra
	nop
	.size	EGSDisplayFixupMPC, .-EGSDisplayFixupMPC
	.end	EGSDisplaySortHMD
