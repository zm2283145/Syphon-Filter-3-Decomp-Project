# LOSCalculateZ - SF3 retail SCUS_946.40 0x8009C69C, 60 bytes (SF2 SYPHON.MAP name: same position before LOSOnScreen and
# LOSSetupGTE, same 60-byte size as SF2 0x800950AC).
#
# Judged hand-written assembly: trapping 'neg' (sub t0,zero,t0) at 0x8009C6A0 - 0 of 1151 C-matched SF3 functions contain a
# trapping add/sub/neg (agents/_wip/main-a/asm/EVIDENCE.md); the result is built in t0 and returned through a move, v0/v1 unused
# as temps; raw cop2 RTPS. Packs (x, -y) into VXY0 and z into VZ0, runs RTPS with the LOS matrix already loaded by LOSSetupGTE and
# returns the screen Z (SZ3, data register 19).
# Matched as an assembly source file (user decision 2026-12-03 10:44, second); converted with agents\_wip\main-a\asm\dis2s.py.
	.set	noreorder
	.set	noat
	.text
	.globl	LOSCalculateZ
	.ent	LOSCalculateZ
LOSCalculateZ:
	addu	$t0, $a1, $zero
	neg	$t0, $t0
	sll	$t0, $t0, 0x10
	andi	$a0, $a0, 0xffff
	or	$t0, $t0, $a0
	mtc2	$t0, $0
	mtc2	$a2, $1
	nop
	nop
	.word	0x4a180001		# RTPS
	nop
	mfc2	$t0, $19
	nop
	jr	$ra
	addu	$v0, $t0, $zero
	.end	LOSCalculateZ
