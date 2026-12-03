# EGSDisplaySortSmallHMD - SF3 retail SCUS_946.40 0x8001BC50, 1120 bytes (NAME IS A GUESS by position from the SF2 SYPHON.MAP (SF2 EGSDisplaySortSmallHMD is 1068 bytes))
#
# Judged hand-written assembly: hand-written sort loop: s-registers saved in s1..s7,s0,ra,fp order, raw cop2 commands, trapping arithmetic; gcc 2.7.2 cannot emit cop2 code and never lays frames out this way.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (labels, ABI register names, GTE command
# names, named call targets); per-instruction commentary still to be added.

# SYMS: iegsSetupGTE_8001B994=0x8001B994
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortSmallHMD
	.ent	EGSDisplaySortSmallHMD
EGSDisplaySortSmallHMD:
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
	addiu	$t0, $t7, 0
	addiu	$t1, $t7, 136
	lui	$t2, 0x8012
	lw	$t2, 6768($t2)
	lui	$t3, 0x8012
	lw	$t3, 6772($t3)
	sw	$t0, 0($t1)
	sw	$t2, 1008($t7)
	sw	$t3, 1012($t7)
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
	sw	$a1, 68($sp)
	lui	$fp, 0x8014
	addiu	$fp, $fp, 5264
	lui	$s7, 0x1f80
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t4, 16($fp)
	sw	$t0, 944($s7)
	sw	$t1, 948($s7)
	sw	$t2, 952($s7)
	sw	$t3, 956($s7)
	sw	$t4, 960($s7)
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
	sw	$t0, 976($s7)
	sw	$t1, 980($s7)
	sw	$t2, 984($s7)
	sw	$t3, 988($s7)
	sw	$t4, 992($s7)
	sw	$t5, 996($s7)
	sw	$t6, 1000($s7)
	sw	$t7, 1004($s7)
	lui	$t0, 0x24ff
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
.LEGSDisplaySortSmallHMD_BD94:
	lw	$a0, 0($t1)
	jal	iegsSetupGTE_8001B994
	nop
	lui	$t6, 0x1f80
	lw	$t6, 1012($t6)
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
	addu	$t9, $v1, $zero
	lwc2	$0, 0($fp)
	lwc2	$1, 4($fp)
	lwc2	$2, 8($fp)
	lwc2	$3, 12($fp)
	lwc2	$4, 16($fp)
	lwc2	$5, 20($fp)
	nop
	nop
.LEGSDisplaySortSmallHMD_BE14:
	.word	0x4a280030		# RTPT
	addiu	$s7, $s7, -1
	addiu	$fp, $fp, 24
	lw	$t0, 0($fp)
	lw	$t1, 4($fp)
	lw	$t2, 8($fp)
	lw	$t3, 12($fp)
	lw	$t7, 16($fp)
	lw	$t8, 20($fp)
	swc2	$12, 0($t9)
	swc2	$17, 4($t9)
	swc2	$13, 8($t9)
	swc2	$18, 12($t9)
	swc2	$14, 16($t9)
	swc2	$19, 20($t9)
	mtc2	$t0, $0
	mtc2	$t1, $1
	mtc2	$t2, $2
	mtc2	$t3, $3
	mtc2	$t7, $4
	mtc2	$t8, $5
	bne	$s7, $zero, .LEGSDisplaySortSmallHMD_BE14
	addiu	$t9, $t9, 24
	addiu	$s3, $s3, -1
	beq	$s3, $zero, .LEGSDisplaySortSmallHMD_BEA0
	lw	$t0, 0($s2)
	lw	$t1, 76($sp)
	nop
	addiu	$t1, $t1, 4
	lhu	$t2, 52($s2)
	sw	$t1, 76($sp)
	sll	$t2, $t2, 0x3
	add	$v1, $v1, $t2
	j	.LEGSDisplaySortSmallHMD_BD94
	addu	$s2, $s2, $t0
.LEGSDisplaySortSmallHMD_BEA0:
	lwc2	$6, 64($sp)
	mtc2	$zero, $8
	addiu	$t0, $zero, 4095
	mtc2	$t0, $0
	mtc2	$t0, $1
	nop
	nop
	.word	0x4ae80413		# NCDS
	lw	$s7, 4($s2)
	nop
	addiu	$s7, $s7, -1
	addiu	$s0, $zero, -4
	lui	$t9, 0x1f80
	lw	$t6, 68($sp)
	nop
	mthi	$t6
	lw	$t1, 72($sp)
	nop
	mtlo	$t1
.LEGSDisplaySortSmallHMD_BEEC:
	lw	$t2, 8($s1)
	lw	$t1, 12($s1)
	srl	$t3, $t2, 0x10
	add	$t3, $t3, $t9
	srl	$t5, $t1, 0x10
	add	$t5, $t5, $t9
	andi	$t4, $t1, 0xffff
	add	$t4, $t4, $t9
	lwc2	$12, 0($t3)
	lw	$t6, 4($t3)
	lwc2	$13, 0($t4)
	lw	$t7, 4($t4)
	lwc2	$14, 0($t5)
	lw	$t8, 4($t5)
	add	$t6, $t6, $t7
	.word	0x4b400006		# NCLIP
	add	$t6, $t6, $t8
	srl	$s6, $t6, 0x2
	beq	$s6, $zero, .LEGSDisplaySortSmallHMD_C000
	mfhi	$t6
	mflo	$t1
	addu	$t8, $s6, $zero
	sub	$s6, $s6, $t6
	and	$t7, $s6, $s0
	add	$t7, $t7, $t1
	mfc2	$t6, $24
	lw	$t0, 0($s1)
	blez	$t6, .LEGSDisplaySortSmallHMD_C000
	lw	$t1, 4($s1)
	slti	$at, $t6, 65
	beq	$at, $zero, .LEGSDisplaySortSmallHMD_BFB0
	nop
	mfc2	$s6, $12
	nop
	sll	$t6, $s6, 0x10
	sra	$t6, $t6, 0x10
	bgtz	$t6, .LEGSDisplaySortSmallHMD_BF88
	nop
	neg	$t6, $t6
.LEGSDisplaySortSmallHMD_BF88:
	slti	$at, $t6, 195
	beq	$at, $zero, .LEGSDisplaySortSmallHMD_C000
	nop
	sra	$t6, $s6, 0x10
	bgtz	$t6, .LEGSDisplaySortSmallHMD_BFA4
	nop
	neg	$t6, $t6
.LEGSDisplaySortSmallHMD_BFA4:
	slti	$at, $t6, 123
	beq	$at, $zero, .LEGSDisplaySortSmallHMD_C000
	nop
.LEGSDisplaySortSmallHMD_BFB0:
	lw	$t6, 0($t7)
	lui	$s6, 0x700
	sll	$t6, $t6, 0x8
	srl	$t6, $t6, 0x8
	andi	$fp, $s5, 0x10
	bne	$fp, $zero, .LEGSDisplaySortSmallHMD_C060
	lw	$fp, 4($sp)
	nop
	or	$t6, $t6, $s6
	sw	$t6, 0($s4)
	swc2	$22, 4($s4)
	swc2	$12, 8($s4)
	sw	$t0, 12($s4)
	swc2	$13, 16($s4)
	sw	$t1, 20($s4)
	swc2	$14, 24($s4)
	sh	$t2, 28($s4)
	sw	$s4, 0($t7)
	sb	$zero, 3($t7)
	addiu	$s4, $s4, 32
.LEGSDisplaySortSmallHMD_C000:
	addiu	$s1, $s1, 16
	bne	$s7, $zero, .LEGSDisplaySortSmallHMD_BEEC
	addiu	$s7, $s7, -1
	lui	$at, 0x8014
	sw	$s4, 11996($at)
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
.LEGSDisplaySortSmallHMD_C060:
	lui	$t3, 0x1f80
	lw	$t3, 1008($t3)
	nop
	slt	$at, $s4, $t3
	beq	$at, $zero, .LEGSDisplaySortSmallHMD_C000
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
	j	.LEGSDisplaySortSmallHMD_C000
	addiu	$s4, $s4, 24
	.end	EGSDisplaySortSmallHMD
