# PAL layout. Adapted from src/asm/particle_update_glass.s, with offsets from PAL GP.
# ParticleUpdateGlass - SF3 retail SCUS_946.40 0x800784A4, 80-byte head and 16-byte return.
#
# Judged hand-written assembly: 8-byte frame with ra at 0(sp) around a jal (gcc 2.7.2 always reserves the 16-byte
# outgoing argument area), a dead 'lw t4' that is immediately overwritten, and it ends by jumping into the epilogue
# stored at the end of the ParticleTransformWorldToScreen code slot (0x80078554) instead of returning itself.
# Self-modifying: on first use it copies 24 instruction words of EGSDisplayTransformWorldToScreen into the 96-byte
# zero code slot at ParticleTransformWorldToScreen (EGSMiscMemcpy, word count), stores the slot address in the
# routine pointer at gp+1372 and sets the flag byte at gp+1376. The 96-byte slot itself is runtime-filled data
# inside .text and is excluded from code credit. Slot and return layout adapted from
# MIT SF2 round 193 (2f5565d0); see LICENSE.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
# SYMS: EGSDisplayTransformWorldToScreen=0x800107B4 EGSMiscMemcpy=0x80010750

	.set	noreorder
	.set	noat
	.text
	.globl	ParticleUpdateGlass
	.ent	ParticleUpdateGlass
ParticleUpdateGlass:
	lbu	$v0, 1376($gp)		# code slot already filled?
	addiu	$sp, $sp, -8		# 8-byte frame: no outgoing argument area (gcc always reserves 16)
	bne	$v0, $zero, .Ldone
	sw	$ra, 0($sp)
	lui	$a0, %hi(ParticleTransformWorldToScreen)
	addiu	$a0, $a0, %lo(ParticleTransformWorldToScreen)
	lui	$a1, %hi(EGSDisplayTransformWorldToScreen)
	addiu	$a1, $a1, %lo(EGSDisplayTransformWorldToScreen)
	addiu	$a2, $zero, 24
	jal	EGSMiscMemcpy		# copy 24 instruction words into the empty code slot
	nop
	lui	$t0, %hi(ParticleTransformWorldToScreen)
	addiu	$t0, $t0, %lo(ParticleTransformWorldToScreen)
	lw	$t4, 1372($gp)		# dead load (overwritten next) - not compiler output
	addu	$t4, $t0, $zero
	addiu	$v0, $zero, 1
	sw	$t4, 1372($gp)		# routine pointer = patched slot
	sb	$v0, 1376($gp)		# slot filled
.Ldone:
	j	.Lreturn
	nop
	.end	ParticleUpdateGlass
	.globl	ParticleTransformWorldToScreen
	.type	ParticleTransformWorldToScreen, @object
ParticleTransformWorldToScreen:
	.space	96
	.size	ParticleTransformWorldToScreen, .-ParticleTransformWorldToScreen
	.globl	ParticleUpdateGlassReturn
	.ent	ParticleUpdateGlassReturn
ParticleUpdateGlassReturn:
.Lreturn:
	lw	$ra, 0($sp)
	addiu	$sp, $sp, 8
	jr	$ra
	nop
	.end	ParticleUpdateGlassReturn
