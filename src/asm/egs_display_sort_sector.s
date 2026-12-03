# EGSDisplaySortSector (NAME IS A GUESS by position/size against the SF2 prototype SYPHON.MAP; no byte-match in SF1/SF2)
# SF3 retail SCUS_946.40 0x8001E07C, 6308 bytes
# The retail report splits this block at 0x8001EAFC; that address is an internal entry (iegsSortSectorPart2, guess)
# reached by branches from the first part, so the whole 0x8001E07C-0x8001F920 block is one source file.
#
# Judged hand-written assembly: part of the hand-written GTE display module between gCollidePolys and
# EGSDisplaySortDamage - non-ABI register interfaces (arguments/results in t-registers, $at used freely), raw cop2
# (GTE) commands with explicit pipeline nops, trapping add/sub, frames that save s-registers from 0($sp) without the
# argument home area gcc 2.7.2 always reserves, and unfilled delay slots.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# Converted from the retail disassembly with agents\_wip\main-a\asm\dis2s.py (branch labels, ABI register names, GTE
# command names, named call targets); per-instruction commentary still to be added.

# SYMS: iegsDisplay_8001D7B0=0x8001D7B0 iegsDisplay_8001DB40=0x8001DB40 iegsLoadGTEMatrix=0x8001DC20 iegsDisplay_8001DECC=0x8001DECC iegsDisplay_8001F9BC=0x8001F9BC iegsCheckScreenSplit=0x8001FAFC iegsDisplay_8001FB90=0x8001FB90
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDisplaySortSector
	.ent	EGSDisplaySortSector
EGSDisplaySortSector:
	addiu	$sp, $sp, -108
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
	lui	$t5, 0x8002
	addiu	$t5, $t5, -4660
	j	.LEGSDisplaySortSector_E0C0
	addiu	$t8, $zero, 1
	bgez	$t7, .LEGSDisplaySortSector_F82C
	nop
.LEGSDisplaySortSector_E0C0:
	lui	$t1, 0x8001
	addiu	$t1, $t1, 4908
	lui	$t7, 0x8002
	addiu	$t7, $t7, -8008
	jalr	$t0, $t1
	addiu	$t6, $zero, 0
	lui	$v1, 0x1f80
	sw	$a3, 80($sp)
	lui	$t0, 0x8012
	lw	$t0, 6580($t0)
	lui	$t1, 0x8012
	lw	$t1, 6596($t1)
	sw	$t0, 920($v1)
	sb	$zero, 1012($v1)
	lui	$t0, 0x8012
	lw	$t0, 6764($t0)
	lui	$t1, 0x8012
	lw	$t1, 6560($t1)
	lh	$t2, 2($a0)
	sh	$t0, 1018($v1)
	addi	$t1, $t1, -40
	lui	$at, 0x1f80
	sw	$t1, 1008($at)
	sb	$t2, 1015($v1)
	cfc2	$t4, $26
	andi	$t1, $a1, 0xffff
	mult	$t4, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t0
	lui	$at, 0x1
	slt	$at, $t0, $at
	bne	$at, $zero, .LEGSDisplaySortSector_E154
	nop
	ori	$t0, $zero, 0xffff
.LEGSDisplaySortSector_E154:
	lui	$t1, 0xffff
	and	$a1, $a1, $t1
	or	$a1, $a1, $t0
	addiu	$t1, $zero, 5
	mult	$t4, $t1
	lb	$t0, 11($a3)
	lw	$t2, 16($a3)
	lui	$t1, 0x8012
	lb	$t1, 8784($t1)
	nop
	sll	$t1, $t1, 0x7
	lw	$t2, 40($t2)
	andi	$t0, $t0, 0x40
	sw	$t0, 924($v1)
	addu	$t3, $t0, $zero
	srl	$t2, $t2, 0x14
	andi	$t2, $t2, 0x1
	or	$t1, $t1, $t2
	sb	$t1, 1014($v1)
	sw	$zero, 940($v1)
	mflo	$t0
	srl	$t1, $t0, 0x1
	add	$t0, $t0, $t1
	sh	$t0, 1016($v1)
	beq	$t3, $zero, .LEGSDisplaySortSector_E1C0
	addiu	$t1, $zero, 192
	andi	$t1, $a1, 0xffff
.LEGSDisplaySortSector_E1C0:
	cfc2	$t3, $26
	nop
	addu	$t0, $t3, $zero
	mult	$t0, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t2
	slti	$at, $t2, 1024
	bne	$at, $zero, .LEGSDisplaySortSector_E1F4
	nop
	addiu	$t2, $zero, 1023
.LEGSDisplaySortSector_E1F4:
	addiu	$t1, $zero, 120
	mult	$t3, $t1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$t1
	sll	$t1, $t1, 0x10
	or	$t2, $t2, $t1
	sw	$t2, 928($v1)
	lui	$t0, 0x8012
	lw	$t0, 6476($t0)
	lui	$s3, 0x8014
	lw	$s3, 11996($s3)
	sw	$t0, 936($v1)
	srl	$t0, $a1, 0x10
	sw	$t0, 100($sp)
	andi	$a1, $a1, 0xffff
	mult	$t3, $a1
	mflo	$t0
	addiu	$t1, $zero, 38
	nop
	div	$zero, $t0, $t1
	mflo	$a1
	lui	$v0, 0x8012
	addiu	$v0, $v0, 13112
	sw	$v0, 92($sp)
	sw	$a0, 76($sp)
	sw	$a2, 96($sp)
	j	.LEGSDisplaySortSector_E278
	addiu	$t1, $a0, -4
.LEGSDisplaySortSector_E270:
	lw	$a0, 76($sp)
	lw	$t1, 104($sp)
.LEGSDisplaySortSector_E278:
	lui	$at, 0x1f80
	sb	$zero, 1013($at)
	lw	$fp, 100($sp)
	addiu	$t1, $t1, 4
	lw	$t4, 4($t1)
	addiu	$at, $zero, -1
	beq	$t4, $at, .LEGSDisplaySortSector_F868
	nop
	sw	$t1, 104($sp)
	addu	$a0, $t4, $zero
	lw	$v0, 92($sp)
	lui	$v1, 0x1f80
	lh	$t5, 16($v0)
	lh	$t6, 20($v0)
	lh	$t8, 22($v0)
	lui	$s1, 0x8012
	lh	$s1, 6588($s1)
	lh	$t9, 16($a0)
	lh	$t7, 18($a0)
	nop
	sub	$t9, $t7, $t9
	sra	$t9, $t9, 0x1
	sub	$t7, $t7, $t9
	sll	$t7, $t7, 0x10
	lui	$t9, 0x8012
	lw	$t9, 6480($t9)
	nop
	srl	$t0, $t9, 0x2
	add	$t9, $t9, $t0
	srl	$t0, $t0, 0x1
	add	$t9, $t9, $t0
	lh	$s4, 8($a0)
	lh	$s5, 10($a0)
	lh	$s6, 12($a0)
	lh	$s7, 14($a0)
	andi	$t0, $s4, 0xffff
	or	$t0, $t0, $t7
	andi	$t1, $s5, 0xffff
	mtc2	$t0, $0
	mtc2	$t1, $1
	andi	$t1, $s7, 0xffff
	mtc2	$t0, $2
	mtc2	$t1, $3
	andi	$t0, $s6, 0xffff
	or	$t0, $t0, $t7
	mtc2	$t0, $4
	mtc2	$t1, $5
	nop
	nop
	.word	0x4a280030		# RTPT
	lui	$t0, 0x1f80
	lw	$t0, 924($t0)
	addu	$s0, $zero, $zero
	beq	$t0, $zero, .LEGSDisplaySortSector_E3BC
	sub	$t0, $s4, $t5
	sub	$t0, $s4, $t5
	addi	$t0, $t0, -304
	bgtz	$t0, .LEGSDisplaySortSector_E3BC
	sub	$t1, $s6, $t5
	addi	$t1, $t1, 304
	bltz	$t1, .LEGSDisplaySortSector_E3BC
	sub	$t0, $s5, $t6
	addi	$t0, $t0, -304
	bgtz	$t0, .LEGSDisplaySortSector_E3BC
	sub	$t1, $s7, $t6
	addi	$t1, $t1, 304
	bltz	$t1, .LEGSDisplaySortSector_E3BC
	lui	$v1, 0x1f80
	lbu	$t1, 1015($v1)
	nop
	addiu	$at, $zero, 240
	beq	$t1, $at, .LEGSDisplaySortSector_E3BC
	lh	$t1, 18($v0)
	addi	$s0, $zero, -1
	sb	$s0, 1013($v1)
	addiu	$s0, $zero, 1
	sw	$v0, 960($v1)
	sh	$t5, 964($v1)
	sh	$t1, 966($v1)
	sh	$t6, 968($v1)
	sh	$t8, 970($v1)
.LEGSDisplaySortSector_E3BC:
	lw	$t1, 1020($v1)
	nop
	sra	$t2, $t1, 0x10
	sll	$t3, $t1, 0x10
	sra	$t3, $t3, 0x10
	sub	$t0, $s4, $t3
	addi	$t0, $t0, -304
	bgtz	$t0, .LEGSDisplaySortSector_E410
	sub	$t1, $s6, $t3
	addi	$t1, $t1, 304
	bltz	$t1, .LEGSDisplaySortSector_E410
	sub	$t0, $s5, $t2
	addi	$t0, $t0, -304
	bgtz	$t0, .LEGSDisplaySortSector_E410
	sub	$t1, $s7, $t2
	addi	$t1, $t1, 304
	bltz	$t1, .LEGSDisplaySortSector_E410
	nop
	addi	$t0, $s0, 1
	j	.LEGSDisplaySortSector_E588
	sb	$t0, 1013($v1)
.LEGSDisplaySortSector_E410:
	lw	$t1, 936($v1)
	nop
	addi	$t1, $t1, -16383
	beq	$t1, $zero, .LEGSDisplaySortSector_E588
	nop
	bne	$s0, $zero, .LEGSDisplaySortSector_E588
	nop
	mfc2	$t1, $17
	nop
	blez	$t1, .LEGSDisplaySortSector_E470
	sub	$t1, $t1, $t9
	bgtz	$t1, .LEGSDisplaySortSector_E470
	nop
	mfc2	$t2, $12
	nop
	sll	$t3, $t2, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LEGSDisplaySortSector_E464
	nop
	neg	$t2, $t2
.LEGSDisplaySortSector_E464:
	sub	$t2, $t2, $a1
	blez	$t2, .LEGSDisplaySortSector_E588
	nop
.LEGSDisplaySortSector_E470:
	mfc2	$t1, $18
	nop
	blez	$t1, .LEGSDisplaySortSector_E4C0
	sub	$t1, $t1, $t9
	bgtz	$t1, .LEGSDisplaySortSector_E4C0
	nop
	mfc2	$t2, $13
	nop
	sll	$t4, $t2, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LEGSDisplaySortSector_E4A8
	nop
	neg	$t2, $t2
.LEGSDisplaySortSector_E4A8:
	sub	$t2, $t2, $a1
	blez	$t2, .LEGSDisplaySortSector_E588
	nop
	xor	$t4, $t4, $t3
	bltz	$t4, .LEGSDisplaySortSector_E588
	nop
.LEGSDisplaySortSector_E4C0:
	mfc2	$t1, $19
	nop
	blez	$t1, .LEGSDisplaySortSector_E510
	sub	$t1, $t1, $t9
	bgtz	$t1, .LEGSDisplaySortSector_E510
	nop
	mfc2	$t2, $14
	nop
	sll	$t4, $t2, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LEGSDisplaySortSector_E4F8
	nop
	neg	$t2, $t2
.LEGSDisplaySortSector_E4F8:
	sub	$t2, $t2, $a1
	blez	$t2, .LEGSDisplaySortSector_E588
	nop
	xor	$t4, $t4, $t3
	bltz	$t4, .LEGSDisplaySortSector_E588
	nop
.LEGSDisplaySortSector_E510:
	andi	$t0, $s6, 0xffff
	or	$t0, $t0, $t7
	andi	$t1, $s5, 0xffff
	mtc2	$t0, $0
	mtc2	$t1, $1
	nop
	nop
	.word	0x4a180001		# RTPS
	mfc2	$t1, $19
	nop
	blez	$t1, .LEGSDisplaySortSector_E270
	sub	$t1, $t1, $t9
	bgtz	$t1, .LEGSDisplaySortSector_E270
	nop
	mfc2	$t2, $14
	nop
	sll	$t4, $t2, 0x10
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LEGSDisplaySortSector_E568
	nop
	neg	$t2, $t2
.LEGSDisplaySortSector_E568:
	sub	$t2, $t2, $a1
	blez	$t2, .LEGSDisplaySortSector_E588
	nop
	xor	$t4, $t4, $t3
	bltz	$t4, .LEGSDisplaySortSector_E588
	nop
	j	.LEGSDisplaySortSector_E270
	nop
.LEGSDisplaySortSector_E588:
	lw	$t0, 92($sp)
	nop
	beq	$t0, $zero, .LEGSDisplaySortSector_E3BC
	lw	$t1, 924($v1)
	lui	$t4, 0x8012
	lw	$t4, 6600($t4)
	lui	$v1, 0x1f80
	beq	$t1, $zero, .LEGSDisplaySortSector_E638
.LEGSDisplaySortSector_E5A8:
	addiu	$t0, $t0, 44
	addi	$t4, $t4, -1
	beq	$t4, $zero, .LEGSDisplaySortSector_E638
	lw	$t1, 4($t0)
	lh	$t5, 16($t0)
	beq	$t1, $zero, .LEGSDisplaySortSector_E5A8
	lh	$t6, 20($t0)
	sub	$t2, $s4, $t5
	addi	$t2, $t2, -304
	bgtz	$t2, .LEGSDisplaySortSector_E5A8
	sub	$t3, $s6, $t5
	addi	$t3, $t3, 304
	bltz	$t3, .LEGSDisplaySortSector_E5A8
	sub	$t2, $s5, $t6
	addi	$t2, $t2, -304
	bgtz	$t2, .LEGSDisplaySortSector_E5A8
	sub	$t3, $s7, $t6
	addi	$t3, $t3, 304
	bltz	$t3, .LEGSDisplaySortSector_E5A8
	lh	$t7, 18($t0)
	lbu	$t1, 1015($v1)
	nop
	addiu	$at, $zero, 240
	beq	$t1, $at, .LEGSDisplaySortSector_E5A8
	sll	$t2, $s0, 0x4
	add	$t2, $t2, $v1
	lh	$t1, 22($t0)
	sw	$t0, 960($t2)
	sh	$t5, 964($t2)
	sh	$t7, 966($t2)
	sh	$t6, 968($t2)
	sh	$t1, 970($t2)
	addi	$s0, $s0, 1
	addiu	$at, $zero, 3
	bne	$s0, $at, .LEGSDisplaySortSector_E5A8
	nop
.LEGSDisplaySortSector_E638:
	lh	$t1, 6($a0)
	nop
	addiu	$t1, $t1, 2
	addiu	$t2, $zero, 3
	div	$zero, $t1, $t2
	lw	$s2, 36($a0)
	lui	$v1, 0x1f80
	add	$s2, $s2, $a0
	addu	$t0, $s2, $zero
	lh	$t1, 6($a0)
	addu	$t2, $v1, $zero
.LEGSDisplaySortSector_E664:
	lhu	$t7, 6($t0)
	addi	$t1, $t1, -1
	srl	$t3, $t7, 0x7
	andi	$t3, $t3, 0xf8
	srl	$t4, $t7, 0x2
	andi	$t4, $t4, 0xf8
	sll	$t5, $t7, 0x3
	andi	$t5, $t5, 0xf8
	sll	$t6, $t3, 0x10
	sll	$t4, $t4, 0x8
	or	$t6, $t6, $t4
	or	$t6, $t6, $t5
	bgez	$t7, .LEGSDisplaySortSector_E6A0
	lui	$t4, 0x8000
	or	$t6, $t6, $t4
.LEGSDisplaySortSector_E6A0:
	sw	$t6, 4($t2)
	addiu	$t0, $t0, 8
	bne	$t1, $zero, .LEGSDisplaySortSector_E664
	addiu	$t2, $t2, 8
	andi	$t0, $fp, 0x8000
	beq	$t0, $zero, .LEGSDisplaySortSector_E864
	nop
	lui	$t3, 0xfe
	ori	$t3, $t3, 0xfefe
	mthi	$t3
	lui	$t6, 0x8012
	lw	$t6, 6500($t6)
	nop
	beq	$t6, $zero, .LEGSDisplaySortSector_E864
	nop
	sw	$t6, 88($sp)
.LEGSDisplaySortSector_E6E0:
	lw	$t6, 0($t6)
	nop
	lw	$t0, 4($t6)
	addiu	$t5, $t6, 32
	lb	$t2, 1014($v1)
	andi	$t3, $t0, 0x4
	bne	$t3, $zero, .LEGSDisplaySortSector_E818
	andi	$t0, $t0, 0x1
	bne	$t0, $zero, .LEGSDisplaySortSector_E718
	andi	$t3, $t2, 0x1
	bne	$t3, $zero, .LEGSDisplaySortSector_E818
	nop
	j	.LEGSDisplaySortSector_E720
	nop
.LEGSDisplaySortSector_E718:
	ori	$t2, $t2, 0x2
	sb	$t2, 1014($v1)
.LEGSDisplaySortSector_E720:
	lb	$t0, 1015($v1)
	nop
	bgez	$t0, .LEGSDisplaySortSector_E748
	nop
	lw	$t4, 80($sp)
	nop
	jal	iegsDisplay_8001D7B0
	lw	$t4, 12($t4)
	j	.LEGSDisplaySortSector_E750
	nop
.LEGSDisplaySortSector_E748:
	jal	iegsLoadGTEMatrix
	nop
.LEGSDisplaySortSector_E750:
	addu	$t0, $s2, $zero
	mflo	$t1
	addu	$t2, $v1, $zero
	lw	$t3, 12($t6)
	lw	$v0, 16($t6)
	lw	$t4, 20($t6)
	lw	$t8, 24($t6)
	sll	$t4, $t4, 0x10
	or	$v0, $v0, $t4
	lw	$t6, 28($t6)
.LEGSDisplaySortSector_E778:
	lwc2	$0, 0($t0)
	lwc2	$1, 4($t0)
	lwc2	$2, 8($t0)
	lwc2	$3, 12($t0)
	lwc2	$4, 16($t0)
	lwc2	$5, 20($t0)
	nop
	nop
	.word	0x4a280030		# RTPT
	addiu	$t0, $t0, 24
	addi	$t1, $t1, -1
	mfc2	$t9, $17
	mfc2	$t4, $12
	nop
	blez	$t9, .LEGSDisplaySortSector_E7C8
	nop
	lw	$t5, 4($t2)
	jal	iegsDisplay_8001DB40
	nop
	sw	$t5, 4($t2)
.LEGSDisplaySortSector_E7C8:
	mfc2	$t9, $18
	mfc2	$t4, $13
	nop
	blez	$t9, .LEGSDisplaySortSector_E7EC
	nop
	lw	$t5, 12($t2)
	jal	iegsDisplay_8001DB40
	nop
	sw	$t5, 12($t2)
.LEGSDisplaySortSector_E7EC:
	mfc2	$t9, $19
	mfc2	$t4, $14
	nop
	blez	$t9, .LEGSDisplaySortSector_E810
	nop
	lw	$t5, 20($t2)
	jal	iegsDisplay_8001DB40
	nop
	sw	$t5, 20($t2)
.LEGSDisplaySortSector_E810:
	bne	$t1, $zero, .LEGSDisplaySortSector_E778
	addiu	$t2, $t2, 24
.LEGSDisplaySortSector_E818:
	lw	$t6, 88($sp)
	nop
	lw	$t6, 8($t6)
	nop
	bne	$t6, $zero, .LEGSDisplaySortSector_E6E0
	sw	$t6, 88($sp)
	lb	$t0, 1015($v1)
	lui	$t5, 0x8012
	addiu	$t5, $t5, 13856
	bgez	$t0, .LEGSDisplaySortSector_E85C
	nop
	lw	$t4, 80($sp)
	nop
	jal	iegsDisplay_8001D7B0
	lw	$t4, 12($t4)
	j	.LEGSDisplaySortSector_E864
	nop
.LEGSDisplaySortSector_E85C:
	jal	iegsLoadGTEMatrix
	nop
.LEGSDisplaySortSector_E864:
	addu	$t0, $s2, $zero
	mflo	$t1
	addu	$t2, $v1, $zero
	lui	$t8, 0x8012
	lw	$t8, 6584($t8)
	lui	$t3, 0xfe
	ori	$t3, $t3, 0xfefe
	mthi	$t3
.LEGSDisplaySortSector_E884:
	lwc2	$0, 0($t0)
	lwc2	$1, 4($t0)
	lwc2	$2, 8($t0)
	lwc2	$3, 12($t0)
	lwc2	$4, 16($t0)
	lwc2	$5, 20($t0)
	mfc2	$s5, $0
	mfc2	$s6, $2
	mfc2	$s7, $4
	.word	0x4a280030		# RTPT
	beq	$s0, $zero, .LEGSDisplaySortSector_E8BC
	nop
	jal	iegsDisplay_8001DECC
	nop
.LEGSDisplaySortSector_E8BC:
	addiu	$t0, $t0, 24
	addi	$t1, $t1, -1
	addiu	$a3, $zero, 200
	mfc2	$t4, $17
	mfc2	$t5, $12
	srl	$t4, $t4, 0x3
	sll	$t4, $t4, 0x16
	sll	$t6, $t5, 0x5
	srl	$t6, $t6, 0x15
	sll	$t6, $t6, 0xb
	or	$t4, $t4, $t6
	sll	$at, $t5, 0x10
	sra	$at, $at, 0x10
	bgez	$at, .LEGSDisplaySortSector_E8FC
	lw	$t6, 4($t2)
	neg	$at, $at
.LEGSDisplaySortSector_E8FC:
	sub	$at, $at, $a3
	blez	$at, .LEGSDisplaySortSector_E910
	lui	$at, 0x100
	or	$t6, $t6, $at
	sw	$t6, 4($t2)
.LEGSDisplaySortSector_E910:
	andi	$t5, $t5, 0x7ff
	or	$t4, $t4, $t5
	sw	$t4, 0($t2)
	mfc2	$t4, $18
	mfc2	$t5, $13
	srl	$t4, $t4, 0x3
	sll	$t4, $t4, 0x16
	sll	$t6, $t5, 0x5
	srl	$t6, $t6, 0x15
	sll	$t6, $t6, 0xb
	or	$t4, $t4, $t6
	sll	$at, $t5, 0x10
	sra	$at, $at, 0x10
	bgez	$at, .LEGSDisplaySortSector_E950
	lw	$t6, 12($t2)
	neg	$at, $at
.LEGSDisplaySortSector_E950:
	sub	$at, $at, $a3
	blez	$at, .LEGSDisplaySortSector_E964
	lui	$at, 0x100
	or	$t6, $t6, $at
	sw	$t6, 12($t2)
.LEGSDisplaySortSector_E964:
	andi	$t5, $t5, 0x7ff
	or	$t4, $t4, $t5
	sw	$t4, 8($t2)
	mfc2	$t4, $19
	mfc2	$t5, $14
	srl	$t4, $t4, 0x3
	sll	$t4, $t4, 0x16
	sll	$t6, $t5, 0x5
	srl	$t6, $t6, 0x15
	sll	$t6, $t6, 0xb
	or	$t4, $t4, $t6
	sll	$at, $t5, 0x10
	sra	$at, $at, 0x10
	bgez	$at, .LEGSDisplaySortSector_E9A4
	lw	$t6, 20($t2)
	neg	$at, $at
.LEGSDisplaySortSector_E9A4:
	sub	$at, $at, $a3
	blez	$at, .LEGSDisplaySortSector_E9B8
	lui	$at, 0x100
	or	$t6, $t6, $at
	sw	$t6, 20($t2)
.LEGSDisplaySortSector_E9B8:
	andi	$t5, $t5, 0x7ff
	or	$t4, $t4, $t5
	sw	$t4, 16($t2)
	bne	$t1, $zero, .LEGSDisplaySortSector_E884
	addiu	$t2, $t2, 24
	lui	$t0, 0xfe
	ori	$t0, $t0, 0xfefe
	mthi	$t0
	beq	$fp, $zero, .LEGSDisplaySortSector_EB6C
	andi	$t2, $fp, 0x2000
	bne	$t2, $zero, .LEGSDisplaySortSector_EA4C
.LEGSDisplaySortSector_E9E4:
	andi	$t2, $fp, 0x1000
	bne	$t2, $zero, .LEGSDisplaySortSector_EB08
.LEGSDisplaySortSector_E9EC:
	andi	$t2, $fp, 0x4000
	bne	$t2, $zero, .LEGSDisplaySortSector_EA00
	nop
.LEGSDisplaySortSector_E9F8:
	j	.LEGSDisplaySortSector_EB6C
	nop
.LEGSDisplaySortSector_EA00:
	lh	$t0, 6($a0)
	addu	$t2, $v1, $zero
	lui	$t3, 0x8002
	lw	$t3, -10336($t3)
	addiu	$t6, $zero, 255
	addiu	$t9, $zero, 1
	lui	$v0, 0x10
	ori	$v0, $v0, 0x10
.LEGSDisplaySortSector_EA20:
	addu	$t4, $zero, $zero
	addu	$t8, $zero, $zero
	jal	iegsDisplay_8001DB40
	lw	$t5, 12($t2)
	nop
	sw	$t5, 12($t2)
	addi	$t0, $t0, -1
	bne	$t0, $zero, .LEGSDisplaySortSector_EA20
	addiu	$t2, $t2, 8
	j	.LEGSDisplaySortSector_E9F8
	nop
.LEGSDisplaySortSector_EA4C:
	addu	$t2, $v1, $zero
	lui	$t8, 0x8012
	lw	$t8, 8768($t8)
	andi	$t4, $fp, 0x2000
	bne	$t4, $zero, .LEGSDisplaySortSector_EA6C
	nop
	lui	$t8, 0x34f9
	ori	$t8, $t8, 0x8700
.LEGSDisplaySortSector_EA6C:
	mflo	$t1
	blez	$t8, .LEGSDisplaySortSector_EA7C
	addiu	$t4, $zero, 2
	sb	$t4, 1012($v1)
.LEGSDisplaySortSector_EA7C:
	lw	$t4, 4($t2)
	lw	$t5, 12($t2)
	lw	$t6, 20($t2)
	bgtz	$t8, .LEGSDisplaySortSector_EAC4
	nop
	and	$t4, $t4, $t8
	and	$t5, $t5, $t8
	and	$t6, $t6, $t8
	beq	$t4, $zero, .LEGSDisplaySortSector_EAA8
	nop
	addi	$t4, $t4, 4096
.LEGSDisplaySortSector_EAA8:
	beq	$t5, $zero, .LEGSDisplaySortSector_EAB4
	nop
	addi	$t5, $t5, 4096
.LEGSDisplaySortSector_EAB4:
	beq	$t6, $zero, .LEGSDisplaySortSector_EAE8
	nop
	j	.LEGSDisplaySortSector_EAE8
	addi	$t6, $t6, 4096
.LEGSDisplaySortSector_EAC4:
	lui	$t3, 0xff00
	nor	$t9, $t3, $zero
	and	$t9, $t9, $t8
	and	$t4, $t4, $t3
	or	$t4, $t4, $t9
	and	$t5, $t5, $t3
	or	$t5, $t5, $t9
	and	$t6, $t6, $t3
	or	$t6, $t6, $t9
.LEGSDisplaySortSector_EAE8:
	sw	$t4, 4($t2)
	sw	$t5, 12($t2)
	sw	$t6, 20($t2)
	addiu	$t1, $t1, -1
	bne	$t1, $zero, .LEGSDisplaySortSector_EA7C
	.globl	iegsSortSectorPart2
iegsSortSectorPart2:
	addiu	$t2, $t2, 24
	j	.LEGSDisplaySortSector_E9E4
	nop
.LEGSDisplaySortSector_EB08:
	addu	$t2, $v1, $zero
	mflo	$t1
	lui	$t8, 0xff00
	lui	$t7, 0x18
	ori	$t7, $t7, 0x1818
.LEGSDisplaySortSector_EB1C:
	lw	$t4, 4($t2)
	lw	$t5, 12($t2)
	lw	$t6, 20($t2)
	andi	$t3, $t4, 0xff
	addi	$t3, $t3, -24
	bltz	$t3, .LEGSDisplaySortSector_EB58
	and	$t4, $t4, $t8
	and	$t5, $t5, $t8
	and	$t6, $t6, $t8
	add	$t4, $t4, $t7
	add	$t5, $t5, $t7
	add	$t6, $t6, $t7
	sw	$t4, 4($t2)
	sw	$t5, 12($t2)
	sw	$t6, 20($t2)
.LEGSDisplaySortSector_EB58:
	addiu	$t1, $t1, -1
	bne	$t1, $zero, .LEGSDisplaySortSector_EB1C
	addiu	$t2, $t2, 24
	j	.LEGSDisplaySortSector_E9EC
	nop
.LEGSDisplaySortSector_EB6C:
	lw	$s4, 96($sp)
	lui	$fp, 0x1f80
	lw	$fp, 936($fp)
	lh	$s7, 4($a0)
	addiu	$s1, $a0, 44
	beq	$fp, $zero, .LEGSDisplaySortSector_EB9C
	addiu	$s5, $zero, 2047
	andi	$s5, $fp, 0xffff
	srl	$fp, $fp, 0x10
	slti	$at, $s5, 4096
	beq	$at, $zero, .LEGSDisplaySortSector_EC1C
	nop
.LEGSDisplaySortSector_EB9C:
	lh	$t1, 6($a0)
	addu	$t2, $v1, $zero
	addu	$t0, $zero, $zero
.LEGSDisplaySortSector_EBA8:
	lw	$t3, 0($t2)
	nop
	srl	$t3, $t3, 0x16
	sll	$t3, $t3, 0x3
	add	$t4, $t3, $t3
	add	$t3, $t3, $t4
	srl	$t3, $t3, 0x2
	sub	$t3, $t3, $s5
	beq	$t0, $zero, .LEGSDisplaySortSector_EBD4
	addi	$t0, $t2, -8
	swc2	$22, 4($t0)
.LEGSDisplaySortSector_EBD4:
	addu	$t0, $zero, $zero
	blez	$t3, .LEGSDisplaySortSector_EC00
	sllv	$t3, $t3, $fp
	slti	$at, $t3, 6657
	beq	$at, $zero, .LEGSDisplaySortSector_EC00
	nop
	lwc2	$6, 4($t2)
	mtc2	$t3, $8
	addiu	$t0, $zero, 1
	nop
	.word	0x4a780010		# DPCS
.LEGSDisplaySortSector_EC00:
	addiu	$t2, $t2, 8
	addi	$t1, $t1, -1
	bne	$t1, $zero, .LEGSDisplaySortSector_EBA8
	nop
	beq	$t0, $zero, .LEGSDisplaySortSector_EC1C
	addi	$t0, $t2, -8
	swc2	$22, 4($t0)
.LEGSDisplaySortSector_EC1C:
	lw	$t8, 0($s1)
	lw	$t1, 4($s1)
	lw	$t2, 8($s1)
	sw	$t8, 944($v1)
	sw	$t1, 948($v1)
	sw	$t2, 952($v1)
	srl	$t0, $t1, 0x16
	andi	$t0, $t0, 0x3fc
	srl	$t1, $t2, 0xe
	andi	$t1, $t1, 0x3fc
	sll	$t9, $t2, 0x2
	andi	$t9, $t9, 0x3fc
	srl	$t2, $t2, 0x16
	andi	$t2, $t2, 0x3fc
	addu	$t0, $t0, $v1
	addu	$t1, $t1, $v1
	addu	$t2, $t2, $v1
	addu	$t9, $t9, $v1
	lw	$t8, 0($t0)
	lw	$t5, 0($t1)
	lw	$t6, 0($t2)
	sll	$at, $t8, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t4, $t8, 0xa
	sra	$t4, $t4, 0x15
	sll	$t4, $t4, 0x10
	or	$t4, $t4, $at
	mtc2	$t4, $12
	sll	$at, $t5, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t4, $t5, 0xa
	sra	$t4, $t4, 0x15
	sll	$t4, $t4, 0x10
	or	$t4, $t4, $at
	mtc2	$t4, $13
	sll	$at, $t6, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t4, $t6, 0xa
	sra	$t4, $t4, 0x15
	sll	$t4, $t4, 0x10
	or	$t4, $t4, $at
	mtc2	$t4, $14
	nop
	nop
	.word	0x4b400006		# NCLIP
	srl	$t7, $t8, 0x16
	sll	$t7, $t7, 0x3
	srl	$t3, $t5, 0x16
	sll	$t3, $t3, 0x3
	add	$t7, $t7, $t3
	srl	$t3, $t6, 0x16
	sll	$t3, $t3, 0x3
	add	$t4, $t7, $t3
	lw	$t3, 4($t0)
	lw	$t7, 4($t1)
	lw	$at, 4($t2)
	and	$t3, $t3, $t7
	and	$t3, $t3, $at
	sll	$at, $t3, 0x7
	sb	$zero, 923($v1)
	bgez	$at, .LEGSDisplaySortSector_ED44
	lw	$t8, 944($v1)
	nop
	bgez	$t8, .LEGSDisplaySortSector_ED3C
	nop
	lw	$at, 4($t9)
	nop
	sll	$at, $at, 0x7
	bgez	$at, .LEGSDisplaySortSector_ED44
.LEGSDisplaySortSector_ED3C:
	addiu	$t7, $zero, 1
	sb	$t7, 923($v1)
.LEGSDisplaySortSector_ED44:
	lui	$t7, 0x7000
	and	$t3, $t3, $t7
	lb	$t7, 1012($v1)
	mtc2	$zero, $26
	lw	$t5, 4($t0)
	lwc2	$21, 4($t1)
	lwc2	$22, 4($t2)
	sll	$t5, $t5, 0x8
	srl	$t5, $t5, 0x8
	lui	$at, 0x3400
	or	$t5, $t5, $at
	sll	$t7, $t7, 0x18
	or	$t5, $t5, $t7
	mtc2	$t5, $20
	lw	$t8, 944($v1)
	beq	$t3, $zero, .LEGSDisplaySortSector_ED90
	addiu	$t5, $zero, 1
	j	.LEGSDisplaySortSector_F450
	addu	$t5, $zero, $zero
.LEGSDisplaySortSector_ED90:
	mthi	$t5
	beq	$t8, $zero, .LEGSDisplaySortSector_EF08
	addi	$s7, $s7, -1
	lb	$t7, 923($v1)
	srl	$s6, $t4, 0x2
	bne	$t7, $zero, .LEGSDisplaySortSector_EF2C
	sub	$t4, $s6, $s5
.LEGSDisplaySortSector_EDAC:
	beq	$fp, $zero, .LEGSDisplaySortSector_EDC0
	sllv	$t4, $t4, $fp
	slti	$at, $t4, 4097
	beq	$at, $zero, .LEGSDisplaySortSector_EF08
	nop
.LEGSDisplaySortSector_EDC0:
	mfc2	$t7, $24
	lui	$t6, 0xfeff
	mtlo	$zero
	bltz	$t7, .LEGSDisplaySortSector_F82C
	ori	$t6, $t6, 0xffff
.LEGSDisplaySortSector_EDD4:
	beq	$s4, $zero, .LEGSDisplaySortSector_EF08
	addu	$t4, $t8, $zero
	beq	$s6, $zero, .LEGSDisplaySortSector_EF08
	sll	$t7, $t8, 0x2
	bgez	$t7, .LEGSDisplaySortSector_EE08
	nop
	lb	$t1, 922($v1)
	nop
	beq	$t1, $zero, .LEGSDisplaySortSector_EE08
	lui	$t1, 0x3480
	mtc2	$t1, $20
	mtc2	$t1, $21
	mtc2	$t1, $22
.LEGSDisplaySortSector_EE08:
	bltz	$t4, .LEGSDisplaySortSector_EF68
	lui	$t4, 0xc00
	lbu	$t7, 1015($v1)
	sll	$t5, $t8, 0x3
	bgez	$t5, .LEGSDisplaySortSector_EE40
	lb	$t5, 921($v1)
	nop
	beq	$t5, $zero, .LEGSDisplaySortSector_EE3C
	lui	$t5, 0x34a0
	ori	$t5, $t5, 0x30f0
	mtc2	$t5, $20
	mtc2	$t5, $21
	mtc2	$t5, $22
.LEGSDisplaySortSector_EE3C:
	addi	$s6, $s6, 120
.LEGSDisplaySortSector_EE40:
	addiu	$at, $zero, 240
	bne	$t7, $at, .LEGSDisplaySortSector_EE54
	nop
	j	.LEGSDisplaySortSector_EE60
	addiu	$s6, $zero, 8184
.LEGSDisplaySortSector_EE54:
	slti	$at, $s6, 8185
	bne	$at, $zero, .LEGSDisplaySortSector_EE60
	nop
.LEGSDisplaySortSector_EE60:
	beq	$s6, $zero, .LEGSDisplaySortSector_EF08
	srl	$t5, $t8, 0x10
	andi	$t5, $t5, 0x7c0
	ori	$t5, $t5, 0x7830
	sll	$t5, $t5, 0x10
	andi	$t8, $t8, 0xffff
	or	$t8, $t8, $t5
	lui	$t9, 0x900
	addi	$s6, $s6, 2
	andi	$t7, $s6, 0xfffc
	addu	$t0, $t7, $s4
	lw	$t7, 0($t0)
	nop
	or	$t7, $t7, $t9
	sw	$t7, 0($s3)
	lw	$t5, 948($v1)
	nop
	and	$t5, $t5, $t6
	lw	$t6, 952($v1)
	mfc2	$t7, $20
	lui	$at, 0x80
	and	$at, $at, $t5
	bne	$at, $zero, .LEGSDisplaySortSector_EECC
	lui	$t1, 0x200
	or	$t7, $t7, $t1
	lui	$at, 0x80
	or	$t5, $t5, $at
.LEGSDisplaySortSector_EECC:
	sw	$t7, 4($s3)
	swc2	$12, 8($s3)
	sw	$t8, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	sw	$t6, 36($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 40
	mthi	$s3
	j	.LEGSDisplaySortSector_F1E4
	sb	$zero, 3($t0)
	addi	$s7, $s7, -1
.LEGSDisplaySortSector_EF08:
	addiu	$s1, $s1, 16
	bgtz	$s7, .LEGSDisplaySortSector_EC1C
	nop
	j	.LEGSDisplaySortSector_E270
	nop
.LEGSDisplaySortSector_EF1C:
	j	.LEGSDisplaySortSector_EF08
	sb	$zero, -49($s3)
	j	.LEGSDisplaySortSector_EF08
	nop
.LEGSDisplaySortSector_EF2C:
	mfc2	$t1, $12
	mfc2	$t2, $13
	sll	$t1, $t1, 0x10
	sll	$t2, $t2, 0x10
	xor	$t7, $t1, $t2
	bltz	$t7, .LEGSDisplaySortSector_EDAC
	nop
	mfc2	$t2, $14
	nop
	sll	$t2, $t2, 0x10
	xor	$t7, $t1, $t2
	bltz	$t7, .LEGSDisplaySortSector_EDAC
	nop
	j	.LEGSDisplaySortSector_EF08
	nop
.LEGSDisplaySortSector_EF68:
	lw	$t7, 0($t9)
	sll	$t0, $t8, 0x3
	srl	$t5, $t8, 0x10
	andi	$t5, $t5, 0x7fff
	beq	$t5, $zero, .LEGSDisplaySortSector_EF08
	andi	$t5, $t5, 0x7c0
	ori	$t5, $t5, 0x7830
	sll	$t5, $t5, 0x10
	andi	$t8, $t8, 0xffff
	or	$t8, $t8, $t5
	srl	$t7, $t7, 0x16
	sll	$t7, $t7, 0x3
	srl	$t7, $t7, 0x2
	add	$s6, $s6, $t7
	add	$t7, $s6, $s6
	add	$s6, $s6, $t7
	srl	$s6, $s6, 0x2
	bgez	$t0, .LEGSDisplaySortSector_EFD8
	lbu	$t7, 1015($v1)
	lb	$t0, 921($v1)
	nop
	beq	$t0, $zero, .LEGSDisplaySortSector_EFD4
	lui	$t0, 0x34a0
	ori	$t0, $t0, 0x30f0
	mtc2	$t0, $20
	mtc2	$t0, $21
	mtc2	$t0, $22
.LEGSDisplaySortSector_EFD4:
	addi	$s6, $s6, 120
.LEGSDisplaySortSector_EFD8:
	addiu	$at, $zero, 240
	bne	$t7, $at, .LEGSDisplaySortSector_EFE8
	nop
	addiu	$s6, $zero, 8188
.LEGSDisplaySortSector_EFE8:
	slti	$at, $s6, 8185
	bne	$at, $zero, .LEGSDisplaySortSector_EFF8
	nop
	addiu	$s6, $zero, 8184
.LEGSDisplaySortSector_EFF8:
	beq	$s6, $zero, .LEGSDisplaySortSector_EF08
	addi	$s6, $s6, 2
	andi	$t7, $s6, 0xfffc
	addu	$t0, $t7, $s4
	lw	$t7, 0($t0)
	lw	$t5, 948($v1)
	or	$t7, $t7, $t4
	sw	$t7, 0($s3)
	and	$t5, $t5, $t6
	lw	$t6, 952($v1)
	mfc2	$t3, $20
	lui	$at, 0x80
	and	$at, $at, $t5
	bne	$at, $zero, .LEGSDisplaySortSector_F040
	lui	$t7, 0x800
	lui	$t7, 0xa00
	lui	$at, 0x80
	or	$t5, $t5, $at
.LEGSDisplaySortSector_F040:
	or	$t3, $t3, $t7
	sw	$t3, 4($s3)
	swc2	$12, 8($s3)
	andi	$t7, $t6, 0x800
	beq	$t7, $zero, .LEGSDisplaySortSector_F05C
	addiu	$t7, $zero, 31
	addiu	$t7, $zero, 15
.LEGSDisplaySortSector_F05C:
	andi	$t3, $t6, 0x200
	bne	$t3, $zero, .LEGSDisplaySortSector_F130
	sw	$t8, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	andi	$t8, $t8, 0xffff
	add	$t3, $t8, $t7
	srl	$t5, $t5, 0x10
	sll	$t5, $t5, 0x10
	or	$t5, $t5, $t3
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	andi	$t3, $t6, 0x100
	bne	$t3, $zero, .LEGSDisplaySortSector_F0E4
	addi	$t3, $t8, 16128
	sw	$t3, 36($s3)
	lw	$t6, 4($t9)
	lw	$t8, 0($t9)
	sw	$t6, 40($s3)
	sll	$at, $t8, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t8, $t8, 0xa
	sra	$t8, $t8, 0x15
	sll	$t8, $t8, 0x10
	or	$t8, $t8, $at
	sw	$t8, 44($s3)
	add	$t3, $t3, $t7
	sw	$t3, 48($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 52
	j	.LEGSDisplaySortSector_F1EC
	sb	$zero, 3($t0)
.LEGSDisplaySortSector_F0E4:
	addi	$t3, $t8, 7936
	sw	$t3, 36($s3)
	lw	$t6, 4($t9)
	lw	$t8, 0($t9)
	sw	$t6, 40($s3)
	sll	$at, $t8, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t8, $t8, 0xa
	sra	$t8, $t8, 0x15
	sll	$t8, $t8, 0x10
	or	$t8, $t8, $at
	sw	$t8, 44($s3)
	add	$t3, $t3, $t7
.LEGSDisplaySortSector_F11C:
	sw	$t3, 48($s3)
	sw	$s3, 0($t0)
	addiu	$s3, $s3, 52
	j	.LEGSDisplaySortSector_F1EC
	sb	$zero, 3($t0)
.LEGSDisplaySortSector_F130:
	add	$t3, $t8, $t7
	sw	$t3, 12($s3)
	swc2	$21, 16($s3)
	swc2	$13, 20($s3)
	andi	$t8, $t8, 0xffff
	srl	$t5, $t5, 0x10
	sll	$t5, $t5, 0x10
	or	$t5, $t5, $t8
	sw	$t5, 24($s3)
	swc2	$22, 28($s3)
	swc2	$14, 32($s3)
	andi	$t3, $t6, 0x100
	bne	$t3, $zero, .LEGSDisplaySortSector_F1A4
	addi	$t3, $t8, 16128
	add	$t3, $t3, $t7
	sw	$t3, 36($s3)
	lw	$t6, 4($t9)
	lw	$t3, 0($t9)
	sw	$t6, 40($s3)
	sll	$at, $t3, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t3, $t3, 0xa
	sra	$t3, $t3, 0x15
	sll	$t3, $t3, 0x10
	or	$t3, $t3, $at
	sw	$t3, 44($s3)
	j	.LEGSDisplaySortSector_F11C
	addi	$t3, $t8, 16128
.LEGSDisplaySortSector_F1A4:
	addi	$t3, $t8, 7936
	add	$t3, $t3, $t7
	sw	$t3, 36($s3)
	lw	$t6, 4($t9)
	lw	$t3, 0($t9)
	sw	$t6, 40($s3)
	sll	$at, $t3, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t3, $t3, 0xa
	sra	$t3, $t3, 0x15
	sll	$t3, $t3, 0x10
	or	$t3, $t3, $at
	sw	$t3, 44($s3)
	j	.LEGSDisplaySortSector_F11C
	addi	$t3, $t8, 7936
.LEGSDisplaySortSector_F1E4:
	j	.LEGSDisplaySortSector_F1F0
	addu	$t9, $zero, $zero
.LEGSDisplaySortSector_F1EC:
	mthi	$zero
.LEGSDisplaySortSector_F1F0:
	lh	$t6, 946($v1)
	beq	$s6, $zero, .LEGSDisplaySortSector_EF08
	lh	$t8, 1016($v1)
	andi	$t0, $t6, 0x2000
	mtc2	$t0, $6
	beq	$t0, $zero, .LEGSDisplaySortSector_F210
	sll	$t8, $t8, 0x1
	sll	$t8, $t8, 0x1
.LEGSDisplaySortSector_F210:
	slt	$at, $t8, $s6
	bne	$at, $zero, .LEGSDisplaySortSector_EF08
	lw	$t7, 1008($v1)
	nop
	slt	$at, $t7, $s3
	bne	$at, $zero, .LEGSDisplaySortSector_F90C
	nop
	beq	$t9, $zero, .LEGSDisplaySortSector_F314
	nop
	lw	$t3, 0($t9)
	nop
	sll	$at, $t3, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t3, $t3, 0xa
	sra	$t3, $t3, 0x15
	sll	$t3, $t3, 0x10
	or	$t3, $t3, $at
	andi	$t0, $t6, 0x20
	bne	$t0, $zero, .LEGSDisplaySortSector_F314
	nop
	mfc2	$t2, $12
	mfc2	$t4, $14
	nop
	mtc2	$t4, $12
	mtc2	$t3, $14
	mfc2	$a3, $24
	nop
	.word	0x4b400006		# NCLIP
	mfc2	$t0, $24
	nop
	bgez	$t0, .LEGSDisplaySortSector_F2CC
	nop
	bltz	$a3, .LEGSDisplaySortSector_EF1C
	nop
.LEGSDisplaySortSector_F29C:
	lw	$t0, -52($s3)
	lui	$at, 0x300
	sub	$t0, $t0, $at
	sw	$t0, -52($s3)
	lw	$t0, -48($s3)
	lui	$at, 0xff
	ori	$at, $at, 0xffff
	and	$t0, $t0, $at
	lui	$at, 0x3400
	or	$t0, $t0, $at
	j	.LEGSDisplaySortSector_F30C
	sw	$t0, -48($s3)
.LEGSDisplaySortSector_F2CC:
	bgez	$a3, .LEGSDisplaySortSector_F30C
	nop
	lw	$a3, -24($s3)
	lw	$t0, -20($s3)
	sw	$a3, -48($s3)
	sw	$t0, -44($s3)
	lhu	$a3, -16($s3)
	lw	$t0, -12($s3)
	sh	$a3, -40($s3)
	sw	$t0, -24($s3)
	lw	$a3, -8($s3)
	lw	$t0, -4($s3)
	sw	$a3, -20($s3)
	sw	$t0, -16($s3)
	j	.LEGSDisplaySortSector_F29C
	nop
.LEGSDisplaySortSector_F30C:
	mtc2	$t4, $14
	mtc2	$t2, $12
.LEGSDisplaySortSector_F314:
	mfhi	$t7
	jal	iegsDisplay_8001FB90
	nop
	beq	$v0, $zero, .LEGSDisplaySortSector_F330
	nop
	j	.LEGSDisplaySortSector_F354
	addiu	$a3, $zero, 3
.LEGSDisplaySortSector_F330:
	mfc2	$t6, $6
	nop
	beq	$t6, $zero, .LEGSDisplaySortSector_EF08
	nop
	jal	iegsDisplay_8001F9BC
	nop
	beq	$v0, $zero, .LEGSDisplaySortSector_EF08
	addiu	$a3, $zero, 2
	mfhi	$t7
.LEGSDisplaySortSector_F354:
	addu	$a0, $s3, $zero
	beq	$t7, $zero, .LEGSDisplaySortSector_F364
	addi	$a0, $a0, -52
	addi	$a0, $a0, 12
.LEGSDisplaySortSector_F364:
	addi	$t0, $s6, -80
	bgtz	$t0, .LEGSDisplaySortSector_F3C0
	lb	$t0, 1014($v1)
	bne	$t7, $zero, .LEGSDisplaySortSector_F37C
	addu	$t3, $zero, $zero
	lw	$t3, 0($t9)
.LEGSDisplaySortSector_F37C:
	bgez	$t0, .LEGSDisplaySortSector_F3C0
	lh	$t6, 1018($v1)
	nop
	beq	$t6, $zero, .LEGSDisplaySortSector_F3C0
	nop
	sll	$at, $t3, 0x15
	sra	$at, $at, 0x15
	andi	$at, $at, 0xffff
	sll	$t3, $t3, 0xa
	sra	$t3, $t3, 0x15
	sll	$t3, $t3, 0x10
	or	$t3, $t3, $at
	jal	iegsCheckScreenSplit
	nop
	addiu	$at, $zero, 3
	beq	$t6, $at, .LEGSDisplaySortSector_EF08
	nop
.LEGSDisplaySortSector_F3C0:
	lui	$t0, 0x8012
	lw	$t0, 8740($t0)
	lui	$t3, 0x8012
	addiu	$t3, $t3, 16544
	lui	$t5, 0x8012
	lb	$t5, 6809($t5)
	slti	$at, $t0, 95
	beq	$at, $zero, .LEGSDisplaySortSector_EF08
	sll	$t2, $t0, 0x5
	beq	$t5, $zero, .LEGSDisplaySortSector_F3F4
	add	$t3, $t3, $t2
	slti	$at, $s6, 31
	bne	$at, $zero, .LEGSDisplaySortSector_EF08
.LEGSDisplaySortSector_F3F4:
	add	$t4, $t5, $s6
	addu	$s6, $t5, $zero
	sll	$t2, $t4, 0x10
	mfc2	$t6, $6
	or	$a3, $a3, $t2
	or	$a3, $a3, $t6
	addiu	$t0, $t0, 1
	lui	$at, 0x8012
	sw	$t0, 8740($at)
	sw	$a0, 0($t3)
	sw	$a3, 4($t3)
	sw	$zero, 8($t3)
	sw	$s4, 16($t3)
	sw	$s1, 20($t3)
	sw	$s2, 24($t3)
	lbu	$t0, 1015($v1)
	mflo	$t7
	beq	$t7, $zero, .LEGSDisplaySortSector_EF08
	sw	$t0, 28($t3)
	lui	$t7, 0x8000
	or	$t0, $t0, $t7
	j	.LEGSDisplaySortSector_EF08
	sw	$t0, 28($t3)
.LEGSDisplaySortSector_F450:
	lui	$at, 0x1f80
	sw	$t9, 932($at)
	mtc2	$t4, $25
	lui	$t4, 0x8012
	lw	$t4, 6592($t4)
.LEGSDisplaySortSector_F464:
	mtc2	$t3, $30
	nop
	nop
	mfc2	$v0, $31
	lui	$t6, 0x8000
	srlv	$t6, $t6, $v0
	nor	$t6, $t6, $zero
	and	$t3, $t3, $t6
	mtc2	$t3, $27
	addi	$v0, $v0, -1
	sll	$v0, $v0, 0x4
	add	$v0, $v0, $v1
	bgezal	$zero, .LEGSDisplaySortSector_F4C0
	lw	$v0, 960($v0)
	mfc2	$t3, $27
	nop
	beq	$t3, $zero, .LEGSDisplaySortSector_F4B4
	nop
	j	.LEGSDisplaySortSector_F464
	nop
.LEGSDisplaySortSector_F4B4:
	mfc2	$t4, $25
	j	.LEGSDisplaySortSector_ED90
	nop
.LEGSDisplaySortSector_F4C0:
	lw	$t6, 12($s1)
	lw	$t5, 8($v0)
	beq	$t6, $zero, .LEGSDisplaySortSector_F858
	lui	$t3, 0xffff
	beq	$t5, $zero, .LEGSDisplaySortSector_F858
	lh	$t5, 16($v0)
	lh	$t6, 20($v0)
	lh	$t7, 18($v0)
	mtlo	$zero
	sub	$t3, $t0, $v1
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LEGSDisplaySortSector_F504
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LEGSDisplaySortSector_F504:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LEGSDisplaySortSector_F544
	lh	$t8, 2($t3)
	bgez	$t9, .LEGSDisplaySortSector_F51C
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LEGSDisplaySortSector_F51C:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LEGSDisplaySortSector_F544
	nop
	bgez	$t8, .LEGSDisplaySortSector_F534
	nop
	neg	$t8, $t8
.LEGSDisplaySortSector_F534:
	sub	$t8, $t8, $t4
	blez	$t8, .LEGSDisplaySortSector_F6A8
	addiu	$t9, $zero, 1
	mtlo	$t9
.LEGSDisplaySortSector_F544:
	nop
	sub	$t3, $t1, $v1
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LEGSDisplaySortSector_F568
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LEGSDisplaySortSector_F568:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LEGSDisplaySortSector_F5A8
	lh	$t8, 2($t3)
	bgez	$t9, .LEGSDisplaySortSector_F580
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LEGSDisplaySortSector_F580:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LEGSDisplaySortSector_F5A8
	nop
	bgez	$t8, .LEGSDisplaySortSector_F598
	nop
	neg	$t8, $t8
.LEGSDisplaySortSector_F598:
	sub	$t8, $t8, $t4
	blez	$t8, .LEGSDisplaySortSector_F6A8
	addiu	$t9, $zero, 1
	mtlo	$t9
.LEGSDisplaySortSector_F5A8:
	nop
	sub	$t3, $t2, $v1
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LEGSDisplaySortSector_F5CC
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LEGSDisplaySortSector_F5CC:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LEGSDisplaySortSector_F60C
	lh	$t8, 2($t3)
	bgez	$t9, .LEGSDisplaySortSector_F5E4
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LEGSDisplaySortSector_F5E4:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LEGSDisplaySortSector_F60C
	nop
	bgez	$t8, .LEGSDisplaySortSector_F5FC
	nop
	neg	$t8, $t8
.LEGSDisplaySortSector_F5FC:
	sub	$t8, $t8, $t4
	blez	$t8, .LEGSDisplaySortSector_F6A8
	addiu	$t9, $zero, 1
	mtlo	$t9
.LEGSDisplaySortSector_F60C:
	nop
	lw	$t3, 944($v1)
	nop
	bgez	$t3, .LEGSDisplaySortSector_F694
	lw	$t3, 952($v1)
	nop
	andi	$t3, $t3, 0xff
	sll	$t3, $t3, 0x2
	addu	$t3, $t3, $v1
	sub	$t3, $t3, $v1
	addu	$t3, $t3, $s2
	lh	$t8, 0($t3)
	lh	$t9, 4($t3)
	sub	$t8, $t8, $t5
	bgez	$t8, .LEGSDisplaySortSector_F650
	sub	$t9, $t9, $t6
	neg	$t8, $t8
.LEGSDisplaySortSector_F650:
	sub	$t8, $t8, $t4
	bgtz	$t8, .LEGSDisplaySortSector_F690
	lh	$t8, 2($t3)
	bgez	$t9, .LEGSDisplaySortSector_F668
	sub	$t8, $t8, $t7
	neg	$t9, $t9
.LEGSDisplaySortSector_F668:
	sub	$t9, $t9, $t4
	bgtz	$t9, .LEGSDisplaySortSector_F690
	nop
	bgez	$t8, .LEGSDisplaySortSector_F680
	nop
	neg	$t8, $t8
.LEGSDisplaySortSector_F680:
	sub	$t8, $t8, $t4
	blez	$t8, .LEGSDisplaySortSector_F6A8
	addiu	$t9, $zero, 1
	mtlo	$t9
.LEGSDisplaySortSector_F690:
	nop
.LEGSDisplaySortSector_F694:
	mflo	$t3
	beq	$t3, $zero, .LEGSDisplaySortSector_F858
	lui	$t3, 0xffff
	j	.LEGSDisplaySortSector_F6AC
	nop
.LEGSDisplaySortSector_F6A8:
	mtlo	$zero
.LEGSDisplaySortSector_F6AC:
	lb	$t6, 920($v1)
	lui	$t3, 0x3400
	beq	$t6, $zero, .LEGSDisplaySortSector_F6D0
	sll	$t6, $s1, 0xa
	srl	$t6, $t6, 0x8
	or	$t3, $t3, $t6
	mtc2	$t3, $20
	mtc2	$t3, $21
	mtc2	$t3, $22
.LEGSDisplaySortSector_F6D0:
	lw	$t5, 8($v0)
	lui	$t7, 0x8012
	lw	$t7, 6612($t7)
	addiu	$t6, $t5, 40
	beq	$t7, $zero, .LEGSDisplaySortSector_F858
	lw	$t3, 0($t6)
	mtc2	$zero, $27
	lw	$t5, 4($t7)
	sw	$t7, 0($t6)
	lui	$at, 0x8012
	sw	$t5, 6612($at)
	sw	$t3, 4($t7)
	lw	$t6, 80($sp)
	nop
	lh	$t3, 20($t6)
	nop
	bne	$t3, $zero, .LEGSDisplaySortSector_F71C
	nop
	addu	$t6, $zero, $zero
.LEGSDisplaySortSector_F71C:
	sw	$t6, 8($t7)
	lw	$t6, 944($v1)
	nop
	bltz	$t6, .LEGSDisplaySortSector_F7D4
	addiu	$t6, $zero, 4
	addiu	$t6, $zero, 3
	sw	$t6, 28($t7)
	sub	$t3, $t0, $v1
	sub	$t5, $t1, $v1
	addu	$t6, $s2, $t3
	sw	$t6, 32($t7)
	sub	$t3, $t2, $v1
	addu	$t6, $s2, $t5
	sw	$t6, 36($t7)
	addu	$t6, $s2, $t3
	sw	$t6, 40($t7)
	addi	$t6, $s1, 15
	sw	$t6, 12($t7)
	addiu	$t5, $zero, 1
.LEGSDisplaySortSector_F768:
	addiu	$t6, $t7, 20
	sw	$t6, 16($t7)
	lw	$t6, 12($s1)
	nop
	sll	$t3, $t6, 0x18
	sra	$t3, $t3, 0x12
	sh	$t3, 20($t7)
	andi	$t3, $t6, 0xff00
	sll	$t3, $t3, 0x10
	sra	$t3, $t3, 0x12
	sh	$t3, 22($t7)
	sll	$t6, $t6, 0x8
	sra	$t6, $t6, 0x12
	andi	$t6, $t6, 0xffc0
	sh	$t6, 24($t7)
	mflo	$t6
	sh	$t6, 26($t7)
	lw	$t6, 8($v0)
	lw	$t3, 940($v1)
	lh	$t6, 20($t6)
	addu	$t3, $t3, $t5
	beq	$t6, $zero, .LEGSDisplaySortSector_F7CC
	nop
	sw	$t3, 940($v1)
	mtc2	$t5, $26
.LEGSDisplaySortSector_F7CC:
	j	.LEGSDisplaySortSector_F858
	addu	$t3, $zero, $zero
.LEGSDisplaySortSector_F7D4:
	sw	$t6, 28($t7)
	sub	$t3, $t0, $v1
	sub	$t5, $t1, $v1
	addu	$t6, $s2, $t3
	sw	$t6, 32($t7)
	sub	$t3, $t2, $v1
	addu	$t6, $s2, $t5
	sw	$t6, 36($t7)
	addu	$t6, $s2, $t3
	sw	$t6, 44($t7)
	lw	$t5, 952($v1)
	addu	$t6, $s2, $t3
	andi	$t5, $t5, 0xff
	sll	$t5, $t5, 0x2
	addu	$t5, $t5, $v1
	sub	$t5, $t5, $v1
	addu	$t6, $s2, $t5
	sw	$t6, 40($t7)
	addi	$t6, $s1, 4
	addiu	$t5, $zero, 2
	j	.LEGSDisplaySortSector_F768
	sw	$t6, 12($t7)
.LEGSDisplaySortSector_F82C:
	sll	$at, $t8, 0xa
	bltz	$at, .LEGSDisplaySortSector_EDD4
	mtlo	$at
	mfc2	$t6, $26
	lw	$t3, 940($v1)
	beq	$t6, $zero, .LEGSDisplaySortSector_EF08
	nop
	beq	$t3, $zero, .LEGSDisplaySortSector_EF08
	addiu	$t3, $t3, -1
	j	.LEGSDisplaySortSector_EF08
	sw	$t3, 940($v1)
.LEGSDisplaySortSector_F858:
	lui	$t9, 0x1f80
	lw	$t9, 932($t9)
	jr	$ra
	lw	$t8, 0($s1)
.LEGSDisplaySortSector_F868:
	addu	$v0, $zero, $zero
	lw	$t0, 76($sp)
	lui	$t1, 0x8012
	lw	$t1, 6544($t1)
	lh	$t2, 2($t0)
	beq	$t1, $zero, .LEGSDisplaySortSector_F8A8
	add	$t1, $t1, $t2
	sll	$t2, $t2, 0x18
	bltz	$t2, .LEGSDisplaySortSector_F8A8
	nop
	lui	$t0, 0x1f80
	lw	$t0, 940($t0)
	nop
	bltz	$t0, .LEGSDisplaySortSector_F8A8
	nop
	sb	$t0, 0($t1)
.LEGSDisplaySortSector_F8A8:
	lui	$at, 0x8014
	sw	$s3, 11996($at)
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
	addiu	$sp, $sp, 108
	jr	$ra
	nop
	lw	$t4, 1008($v1)
	addiu	$t0, $zero, 4
	sllv	$t0, $t0, $a3
	sll	$at, $t0, 0x3
	sll	$t0, $t0, 0x5
	add	$t0, $t0, $at
	add	$t0, $t0, $s3
	slt	$at, $t4, $t0
	bne	$at, $zero, .LEGSDisplaySortSector_F90C
	nop
.LEGSDisplaySortSector_F90C:
	addiu	$t0, $zero, 1
	lui	$at, 0x8012
	sw	$t0, 6556($at)
	j	.LEGSDisplaySortSector_F868
	nop
	.end	EGSDisplaySortSector
