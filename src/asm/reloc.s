# __reloc - SF3 retail SCUS_946.40 0x80010000, 16 bytes (SF2 SYPHON.MAP name: __reloc, also at 0x80010000 in SF2).
# First word of .text: a trampoline that jumps to __relocDispatch (0x8002AA18) through t0.
#
# Judged hand-written assembly: a bare jump stub through t0 with no frame; gcc would emit a direct j/jal, never
# lui/addiu into t0 followed by jr t0.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

# SYMS: __relocDispatch=0x8002AA18
	.set	noreorder
	.set	noat
	.text
	.globl	__reloc
	.ent	__reloc
__reloc:
	lui	$t0, %hi(__relocDispatch)
	addiu	$t0, $t0, %lo(__relocDispatch)
	jr	$t0
	nop
	.end	__reloc
