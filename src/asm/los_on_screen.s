# LOSOnScreen - SF3 retail SCUS_946.40 0x8009C6D8, 120 bytes (SF2 SYPHON.MAP name: same position after LOSCalculateZ, same
# 120-byte size as SF2 0x800950E8).
#
# Judged hand-written assembly: trapping sub/neg/add (0x8009C704, 0x8009C72C, 0x8009C730, 0x8009C73C, 0x8009C740) - 0 of 1151
# C-matched SF3 functions contain them (agents/_wip/main-a/asm/EVIDENCE.md); t-registers only, v1 never written; raw cop2 RTPS.
# Transforms the LOS origin (0,0,0), rejects it when its screen Z is not positive or beyond a0, or when |screen X| (SXY2 low half)
# is not inside a1, and otherwise returns 3/4 of the screen Z.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second); converted with agents\_wip\main-a\asm\dis2s.py.
	.set	noreorder
	.set	noat
	.text
	.globl	LOSOnScreen
	.ent	LOSOnScreen
LOSOnScreen:
	mtc2	$zero, $0
	mtc2	$zero, $1
	nop
	nop
	.word	0x4a180001		# RTPS
	nop
	mfc2	$t1, $19
	nop
	addu	$t3, $t1, $zero
	blez	$t1, .LLOSOnScreen_C748
	addu	$v0, $zero, $zero
	sub	$t1, $t1, $a0
	bgtz	$t1, .LLOSOnScreen_C748
	addu	$v0, $zero, $zero
	mfc2	$t1, $14
	nop
	andi	$t2, $t1, 0xffff
	sll	$t2, $t2, 0x10
	sra	$t2, $t2, 0x10
	bgez	$t2, .LLOSOnScreen_C730
	nop
	neg	$t2, $t2
.LLOSOnScreen_C730:
	sub	$t2, $t2, $a1
	bgez	$t2, .LLOSOnScreen_C748
	addu	$v0, $zero, $zero
	add	$v0, $t3, $t3
	add	$v0, $v0, $t3
	srl	$v0, $v0, 0x2
.LLOSOnScreen_C748:
	jr	$ra
	nop
	.end	LOSOnScreen
