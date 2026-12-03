# iegsLoadGTEMatrix (NAME IS A GUESS) - SF3 retail SCUS_946.40 0x8001DC20, 72 bytes
# No SF1/SF2 counterpart found by bytes; the SF2 prototype map lists only the large display routines around this
# address (EGSDisplaySetupGTENoLight .. iegsSubdivideH4), so this local helper of the hand-written display code is unnamed.
#
# Judged hand-written assembly: takes its argument in t5 ($13), which is not an ABI argument register, loads the GTE
# rotation and translation control registers with ctc2 and has no prologue; gcc 2.7.2 cannot emit cop2 code.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	iegsLoadGTEMatrix
	.ent	iegsLoadGTEMatrix
iegsLoadGTEMatrix:
	# t5 -> PSX MATRIX { short m[3][3]; long t[3]; } (32 bytes)
	# Loads the rotation (control 0-4) and translation (control 5-7) registers. Clobbers t0-t3.
	lw	$t0, 0($t5)
	lw	$t1, 4($t5)
	lw	$t2, 8($t5)
	lw	$t3, 12($t5)
	ctc2	$t0, $0			# R11R12
	ctc2	$t1, $1			# R13R21
	ctc2	$t2, $2			# R22R23
	ctc2	$t3, $3			# R31R32
	lw	$t0, 16($t5)
	lw	$t1, 20($t5)
	lw	$t2, 24($t5)
	lw	$t3, 28($t5)
	ctc2	$t0, $4			# R33
	ctc2	$t1, $5			# TRX
	ctc2	$t2, $6			# TRY
	ctc2	$t3, $7			# TRZ
	jr	$ra
	nop
	.end	iegsLoadGTEMatrix
