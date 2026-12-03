# iegsGetFaceUVs (NAME IS A GUESS) - SF3 retail SCUS_946.40 0x8001F920, 156 bytes
# No SF1/SF2 counterpart found by bytes; local helper of the hand-written display code between gCollidePolys and
# EGSDisplaySortDamage (the SF2 map lists only EGSDisplaySetupGTENoLight .. iegsSubdivideH4 there).
#
# Judged hand-written assembly: input in v1 and output in t4-t7 (not the C ABI), no prologue, the trapping add,
# a load placed in a branch delay path and 10-bit index fields unpacked with shift/mask pairs.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	iegsGetFaceUVs
	.ent	iegsGetFaceUVs
iegsGetFaceUVs:
	# In:  v1 = face/draw context; words +944 (flags), +948 and +952 hold four packed byte offsets (x4) into
	#      the word table at v1.
	# Out: t4-t7 = (table[i] >> 22) * 8 for the face's 3 or 4 corners (t7 = 0 for a triangle: bit 31 of +944
	#      clear), plus 160 each when bit 28 of +944 is set. Clobbers t0-t2, t8, t9.
	lw	$t8, 944($v1)
	lw	$t1, 948($v1)
	lw	$t2, 952($v1)
	srl	$t0, $t1, 22
	andi	$t0, $t0, 0x3fc		# corner 0 index
	srl	$t1, $t2, 14
	andi	$t1, $t1, 0x3fc		# corner 1
	sll	$t9, $t2, 2
	andi	$t9, $t9, 0x3fc		# corner 3
	srl	$t2, $t2, 22
	andi	$t2, $t2, 0x3fc		# corner 2
	addu	$t0, $t0, $v1
	addu	$t1, $t1, $v1
	addu	$t2, $t2, $v1
	addu	$t9, $t9, $v1
	lw	$t4, 0($t0)
	lw	$t5, 0($t1)
	lw	$t6, 0($t2)
	bgez	$t8, 1f			# bit 31 clear: triangle
	addu	$t7, $zero, $zero
	lw	$t7, 0($t9)
1:	srl	$t4, $t4, 22
	sll	$t4, $t4, 3
	srl	$t5, $t5, 22
	sll	$t5, $t5, 3
	srl	$t6, $t6, 22
	sll	$t6, $t6, 3
	srl	$t7, $t7, 22
	sll	$t7, $t7, 3
	sll	$t8, $t8, 3
	bgez	$t8, 2f			# bit 28 clear: no offset
	addiu	$t8, $zero, 160
	add	$t4, $t4, $t8
	add	$t5, $t5, $t8
	beq	$t7, $zero, 2f
	add	$t6, $t6, $t8
	add	$t7, $t7, $t8
2:	jr	$ra
	nop
	.end	iegsGetFaceUVs
