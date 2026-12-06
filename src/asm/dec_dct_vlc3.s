# DecDCTvlc3 - SF3 retail SCUS_946.40 0x800C4A08, 1288 bytes (one routine: 0x800C4A08-0x800C4F10).
# Name from the SF2 prototype SYPHON.MAP (disc4 PSRM0135.10): DecDCTvlc3 at 0x800BBED0, 1288 bytes, between
# DecDCTvlcBuild3 and PlasmaInitPalette; SF3 has the same order and sizes.
# Not PsyQ: no masked match in the 4.4 libraries. Caller: MOVIE.OVL +0x8C0 (jal 0x800C4A08).
# The internal entries 0x800C4B48 and 0x800C4CC4 are local subroutines reached only from this routine
# (jal/j from 0x800C4AEC, 0x800C4D68, 0x800C4DD0, 0x800C4E3C and 0x800C4E44-0x800C4E5C) with register-passed state.
#
# Judged hand-written assembly: addi $sp,-4 trapping frame adjust (0x800C4A08) with $ra saved at 0($sp);
# trapping add/addi/sub/neg x62; arithmetic computed into $at x26; unconditional branches encoded 'bgez $zero' x19;
# the decoder state (v0, v1, t0, a0-a2, t2, t3, t5, t7-t9, at) is saved to/restored from 0x80119D18 by hand.
# Machine-converted from the retail disassembly (main-a dis2s.py); per-instruction commentary pending.
	.set	noreorder
	.set	noat
	.text
	.globl	DecDCTvlc3
	.ent	DecDCTvlc3
DecDCTvlc3:
	addi	$sp, $sp, -4
	sw	$ra, 0($sp)
	lui	$t6, 0x8012
	addiu	$t6, $t6, -25324
	lw	$t4, 0($t6)
	lui	$a3, 0x1f80
	bne	$a0, $zero, .LDecDCTvlc3_4A78
	sll	$t4, $t4, 0x1
	lui	$t6, 0x8012
	addiu	$t6, $t6, -25320
	lw	$v0, 0($t6)
	lw	$v1, 4($t6)
	lw	$t0, 8($t6)
	lw	$a0, 12($t6)
	lw	$a1, 16($t6)
	lw	$a2, 20($t6)
	lw	$t2, 24($t6)
	lw	$t3, 28($t6)
	lw	$t5, 32($t6)
	lw	$t7, 36($t6)
	lw	$t8, 40($t6)
	lw	$t9, 44($t6)
	lw	$ra, 48($t6)
	add	$t4, $t4, $a1
	bne	$ra, $zero, .LDecDCTvlc3_4B0C
	nop
	bgez	$zero, .LDecDCTvlc3_4E70
	nop
.LDecDCTvlc3_4A78:
	add	$t4, $t4, $a1
	lw	$t0, 0($a0)
	lw	$t3, 4($a0)
	lw	$v0, 8($a0)
	lw	$v1, 12($a0)
	lw	$a2, 16($a0)
	or	$t2, $zero, $zero
	or	$t7, $zero, $zero
	or	$t8, $zero, $zero
	or	$t9, $zero, $zero
	sll	$at, $v0, 0x10
	srl	$v0, $v0, 0x10
	or	$v0, $v0, $at
	sll	$at, $v1, 0x10
	srl	$v1, $v1, 0x10
	or	$v1, $v1, $at
	sw	$t0, 0($a1)
	addi	$a1, $a1, 4
	addi	$a0, $a0, 20
	andi	$t0, $t0, 0xffff
	sll	$t0, $t0, 0x2
	add	$t5, $a1, $t0
	srl	$at, $t3, 0x10
	xori	$at, $at, 0x3
	andi	$t3, $t3, 0x3f
	beq	$at, $zero, .LDecDCTvlc3_4D70
	sll	$t3, $t3, 0xa
	srl	$t0, $v0, 0x16
	or	$t0, $t0, $t3
	jal	.LDecDCTvlc3_4B48
	ori	$t1, $zero, 0xa
	srl	$t0, $t0, 0x16
	xori	$at, $t0, 0x1ff
	beq	$at, $zero, .LDecDCTvlc3_4E8C
	subu	$at, $a1, $t4
	bgez	$at, .LDecDCTvlc3_4EB8
	or	$t0, $t0, $t3
.LDecDCTvlc3_4B0C:
	bgez	$zero, .LDecDCTvlc3_4B48
	ori	$t1, $zero, 0xc
.LDecDCTvlc3_4B14:
	bgez	$v0, .LDecDCTvlc3_4BA4
	sll	$at, $v0, 0x1
	bltz	$at, .LDecDCTvlc3_4B38
	sll	$at, $v0, 0x2
	ori	$t0, $zero, 0xfe00
	sh	$t0, 0($a1)
	addi	$a1, $a1, 2
	jr	$ra
	sll	$t0, $v0, 0x2
.LDecDCTvlc3_4B38:
	ori	$t1, $zero, 0x3
	bgez	$at, .LDecDCTvlc3_4B48
	ori	$t0, $zero, 0x1
	ori	$t0, $zero, 0x3ff
.LDecDCTvlc3_4B48:
	sh	$t0, 0($a1)
	addi	$a1, $a1, 2
	sllv	$v0, $v0, $t1
	neg	$at, $t1
	srlv	$at, $v1, $at
	or	$v0, $v0, $at
	add	$t2, $t2, $t1
	addi	$at, $t2, -32
	bltz	$at, .LDecDCTvlc3_4B14
	sllv	$v1, $v1, $t1
	addi	$t2, $t2, -32
	neg	$at, $t2
	sll	$t0, $a2, 0x10
	srl	$a2, $a2, 0x10
	or	$a2, $a2, $t0
	bne	$at, $zero, .LDecDCTvlc3_4B90
	srlv	$at, $a2, $at
	or	$at, $zero, $zero
.LDecDCTvlc3_4B90:
	sllv	$v1, $a2, $t2
	lw	$a2, 0($a0)
	or	$v0, $v0, $at
	bgez	$zero, .LDecDCTvlc3_4B14
	addi	$a0, $a0, 4
.LDecDCTvlc3_4BA4:
	bgez	$at, .LDecDCTvlc3_4BF4
	sll	$at, $v0, 0x2
	bgez	$at, .LDecDCTvlc3_4BC8
	sll	$at, $v0, 0x3
	ori	$t1, $zero, 0x4
	bgez	$at, .LDecDCTvlc3_4B48
	ori	$t0, $zero, 0x401
	bgez	$zero, .LDecDCTvlc3_4B48
	ori	$t0, $zero, 0x7ff
.LDecDCTvlc3_4BC8:
	ori	$t1, $zero, 0x5
	bltz	$at, .LDecDCTvlc3_4BE4
	sll	$at, $v0, 0x4
	bgez	$at, .LDecDCTvlc3_4B48
	ori	$t0, $zero, 0x2
	bgez	$zero, .LDecDCTvlc3_4B48
	ori	$t0, $zero, 0x3fe
.LDecDCTvlc3_4BE4:
	bgez	$at, .LDecDCTvlc3_4B48
	ori	$t0, $zero, 0x801
	bgez	$zero, .LDecDCTvlc3_4B48
	ori	$t0, $zero, 0xbff
.LDecDCTvlc3_4BF4:
	bgez	$at, .LDecDCTvlc3_4C34
	sll	$at, $v0, 0x3
	srl	$at, $at, 0x1e
	beq	$at, $zero, .LDecDCTvlc3_4C1C
	srl	$at, $v0, 0x19
	andi	$at, $at, 0xe
	add	$at, $at, $a3
	lh	$t0, 412($at)
	bgez	$zero, .LDecDCTvlc3_4B48
	ori	$t1, $zero, 0x6
.LDecDCTvlc3_4C1C:
	srl	$at, $v0, 0x16
	andi	$at, $at, 0x1e
	add	$at, $at, $a3
	lh	$t0, 384($at)
	bgez	$zero, .LDecDCTvlc3_4B48
	ori	$t1, $zero, 0x9
.LDecDCTvlc3_4C34:
	mtc2	$v0, $30
	srl	$at, $v0, 0x1a
	addi	$at, $at, -1
	beq	$at, $zero, .LDecDCTvlc3_4CB4
	mfc2	$t1, $31
	bltz	$at, .LDecDCTvlc3_4C74
	sllv	$at, $v0, $t1
	srl	$at, $at, 0x1b
	andi	$at, $at, 0xe
	addi	$t0, $t1, -3
	sll	$t0, $t0, 0x4
	add	$at, $at, $t0
	add	$at, $at, $a3
	lh	$t0, 0($at)
	bgez	$zero, .LDecDCTvlc3_4B48
	addi	$t1, $t1, 4
.LDecDCTvlc3_4C74:
	addi	$t0, $t1, -6
	blez	$t0, .LDecDCTvlc3_4C9C
	sll	$t0, $t0, 0x6
	srl	$at, $at, 0x19
	andi	$at, $at, 0x3e
	add	$at, $at, $t0
	add	$at, $at, $a3
	lh	$t0, 0($at)
	bgez	$zero, .LDecDCTvlc3_4B48
	addi	$t1, $t1, 6
.LDecDCTvlc3_4C9C:
	srl	$at, $at, 0x1a
	andi	$at, $at, 0x1e
	add	$at, $at, $a3
	lh	$t0, 32($at)
	bgez	$zero, .LDecDCTvlc3_4B48
	addi	$t1, $zero, 11
.LDecDCTvlc3_4CB4:
	srl	$t0, $v0, 0xa
	andi	$t0, $t0, 0xffff
	bgez	$zero, .LDecDCTvlc3_4B48
	addi	$t1, $zero, 22
.LDecDCTvlc3_4CC4:
	bltz	$t0, .LDecDCTvlc3_4D00
	sll	$at, $t0, 0x1
	bgez	$at, .LDecDCTvlc3_4CEC
	sll	$at, $at, 0x1
	ori	$t1, $zero, 0x6
	srl	$t0, $at, 0x1e
	bltz	$at, .LDecDCTvlc3_4D60
	add	$t9, $t9, $t0
	bgez	$zero, .LDecDCTvlc3_4D60
	addi	$t9, $t9, -3
.LDecDCTvlc3_4CEC:
	ori	$t1, $zero, 0x5
	bltz	$at, .LDecDCTvlc3_4D60
	addi	$t9, $t9, 1
	bgez	$zero, .LDecDCTvlc3_4D60
	addi	$t9, $t9, -2
.LDecDCTvlc3_4D00:
	mtc2	$t0, $30
	bltz	$at, .LDecDCTvlc3_4D30
	sll	$t6, $at, 0x1
	bgez	$t6, .LDecDCTvlc3_4D60
	ori	$t1, $zero, 0x5
	ori	$t1, $zero, 0x8
	sll	$at, $t0, 0x3
	srl	$t0, $at, 0x1d
	bltz	$at, .LDecDCTvlc3_4D60
	add	$t9, $t9, $t0
	bgez	$zero, .LDecDCTvlc3_4D60
	addi	$t9, $t9, -7
.LDecDCTvlc3_4D30:
	mfc2	$t1, $31
	addi	$t6, $zero, -2
	sllv	$at, $at, $t1
	sub	$t1, $t6, $t1
	bltz	$at, .LDecDCTvlc3_4D50
	srlv	$t0, $at, $t1
	srlv	$at, $t6, $t1
	sub	$t0, $t0, $at
.LDecDCTvlc3_4D50:
	neg	$t1, $t1
	add	$t1, $t1, $t1
	addi	$t1, $t1, 1
	add	$t9, $t9, $t0
.LDecDCTvlc3_4D60:
	sll	$t0, $t9, 0x2
	andi	$t0, $t0, 0x3ff
	j	.LDecDCTvlc3_4B48
	or	$t0, $t0, $t3
.LDecDCTvlc3_4D70:
	mtc2	$v0, $30
	bltz	$v0, .LDecDCTvlc3_4D9C
	sll	$at, $v0, 0x1
	bgez	$at, .LDecDCTvlc3_4DC8
	ori	$t1, $zero, 0x2
	sll	$at, $at, 0x1
	ori	$t1, $zero, 0x3
	bltz	$at, .LDecDCTvlc3_4DC8
	addi	$t7, $t7, 1
	bgez	$zero, .LDecDCTvlc3_4DC8
	addi	$t7, $t7, -2
.LDecDCTvlc3_4D9C:
	mfc2	$t1, $31
	addi	$t6, $zero, -1
	sllv	$at, $at, $t1
	sub	$t1, $t6, $t1
	bltz	$at, .LDecDCTvlc3_4DBC
	srlv	$t0, $at, $t1
	srlv	$at, $t6, $t1
	sub	$t0, $t0, $at
.LDecDCTvlc3_4DBC:
	neg	$t1, $t1
	add	$t1, $t1, $t1
	add	$t7, $t7, $t0
.LDecDCTvlc3_4DC8:
	sll	$t0, $t7, 0x2
	andi	$t0, $t0, 0x3ff
	jal	.LDecDCTvlc3_4B48
	or	$t0, $t0, $t3
	mtc2	$t0, $30
	bltz	$t0, .LDecDCTvlc3_4E04
	sll	$at, $t0, 0x1
	bgez	$at, .LDecDCTvlc3_4E34
	ori	$t1, $zero, 0x4
	sll	$at, $at, 0x1
	ori	$t1, $zero, 0x5
	bltz	$at, .LDecDCTvlc3_4E34
	addi	$t8, $t8, 1
	bgez	$zero, .LDecDCTvlc3_4E34
	addi	$t8, $t8, -2
.LDecDCTvlc3_4E04:
	mfc2	$t1, $31
	addi	$t6, $zero, -1
	sllv	$at, $at, $t1
	sub	$t1, $t6, $t1
	bltz	$at, .LDecDCTvlc3_4E24
	srlv	$t0, $at, $t1
	srlv	$at, $t6, $t1
	sub	$t0, $t0, $at
.LDecDCTvlc3_4E24:
	neg	$t1, $t1
	add	$t1, $t1, $t1
	addi	$t1, $t1, 2
	add	$t8, $t8, $t0
.LDecDCTvlc3_4E34:
	sll	$t0, $t8, 0x2
	andi	$t0, $t0, 0x3ff
	jal	.LDecDCTvlc3_4B48
	or	$t0, $t0, $t3
	jal	.LDecDCTvlc3_4CC4
	nop
	jal	.LDecDCTvlc3_4CC4
	nop
	jal	.LDecDCTvlc3_4CC4
	nop
	jal	.LDecDCTvlc3_4CC4
	nop
	subu	$at, $a1, $t4
	bgez	$at, .LDecDCTvlc3_4EC0
	srl	$t0, $t0, 0x16
.LDecDCTvlc3_4E70:
	xori	$t0, $t0, 0x3ff
	sll	$v0, $v0, 0x2
	srl	$at, $v1, 0x1e
	or	$v0, $v0, $at
	sll	$v1, $v1, 0x2
	bne	$t0, $zero, .LDecDCTvlc3_4D70
	addi	$t2, $t2, 2
.LDecDCTvlc3_4E8C:
	ori	$t0, $zero, 0xfe00
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
.LDecDCTvlc3_4E98:
	subu	$at, $a1, $t5
	bgez	$at, .LDecDCTvlc3_4EB0
	nop
	sh	$t0, 0($a1)
	bgez	$zero, .LDecDCTvlc3_4E98
	addi	$a1, $a1, 2
.LDecDCTvlc3_4EB0:
	jr	$ra
	or	$v0, $zero, $zero
.LDecDCTvlc3_4EB8:
	bgez	$zero, .LDecDCTvlc3_4EC4
	or	$at, $zero, $ra
.LDecDCTvlc3_4EC0:
	or	$at, $zero, $zero
.LDecDCTvlc3_4EC4:
	lw	$ra, 0($sp)
	addi	$sp, $sp, 4
	lui	$t6, 0x8012
	addiu	$t6, $t6, -25320
	sw	$v0, 0($t6)
	sw	$v1, 4($t6)
	sw	$t0, 8($t6)
	sw	$a0, 12($t6)
	sw	$a1, 16($t6)
	sw	$a2, 20($t6)
	sw	$t2, 24($t6)
	sw	$t3, 28($t6)
	sw	$t5, 32($t6)
	sw	$t7, 36($t6)
	sw	$t8, 40($t6)
	sw	$t9, 44($t6)
	sw	$at, 48($t6)
	jr	$ra
	ori	$v0, $zero, 0x1
	.end	DecDCTvlc3
