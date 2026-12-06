# DecDCTvlcBuild3 - SF3 retail SCUS_946.40 0x800C49BC, 76 bytes.
# Name from the SF2 prototype SYPHON.MAP (disc4 PSRM0135.10): DecDCTvlcBuild3 at 0x800BBE84, 76 bytes, immediately
# followed by DecDCTvlc3 (0x800BBED0, 1288 bytes) and then PlasmaInitPalette / PlasmaInitPolys / PlasmaInit /
# iPlasmaHotspot; SF3 has the same order and sizes (0x800C49BC 76, 0x800C4A08 1288, PlasmaInitPalette 0x800C4F10).
# Not PsyQ: no masked match in the 4.4 libraries (LIBPRESS has DecDCTvlcBuild/DecDCTvlc but no "3" variants).
# Caller: MOVIE.OVL +0xE6C (jal 0x800C49BC).
#
# Judged hand-written assembly: trapping neg/addi x4 (0x800C49D8 neg, 0x800C49F0/0x800C49F4/0x800C49FC addi;
# gcc emits only negu/addiu), no prologue, t-registers only, v0/v1 never used.
# Builds the VLC lookup table in the scratchpad (0x1F800000) from the byte pair table at 0x80119C3C: 108 iterations,
# each storing (hi << 10) | lo and (hi << 10) | (-lo & 0x3FF).
# Machine-converted from the retail disassembly (main-a dis2s.py); per-instruction commentary pending.
	.set	noreorder
	.set	noat
	.text
	.globl	DecDCTvlcBuild3
	.ent	DecDCTvlcBuild3
DecDCTvlcBuild3:
	lui	$a0, 0x1f80
	lui	$a1, 0x8012
	addiu	$a1, $a1, -25540
	ori	$t0, $zero, 0xd6
.LDecDCTvlcBuild3_49CC:
	lbu	$t1, 0($a1)
	lbu	$t2, 1($a1)
	sll	$t1, $t1, 0xa
	neg	$t3, $t2
	andi	$t3, $t3, 0x3ff
	or	$t2, $t1, $t2
	sh	$t2, 0($a0)
	or	$t3, $t1, $t3
	sh	$t3, 2($a0)
	addi	$a1, $a1, 2
	addi	$a0, $a0, 4
	bgez	$t0, .LDecDCTvlcBuild3_49CC
	addi	$t0, $t0, -2
	jr	$ra
	nop
	.end	DecDCTvlcBuild3
