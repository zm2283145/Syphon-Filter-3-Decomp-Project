# EGSDeviceProtectedCall / EGSDeviceProtectReturn / _patch1Array / _Patch1 - SF3 retail SCUS_946.40 0x800111B0..0x80011383
# (212 + 120 + 48 + 88 bytes; all four names and sizes from the SF2 prototype SYPHON.MAP, same order and sizes in SF2).
#
# Judged hand-written assembly: EGSDeviceProtectedCall saves every s-register plus fp AND its argument registers a0-a3,
# stores sp/ra into globals through $at so EGSDeviceProtectReturn can unwind from anywhere (it reloads sp from a global
# and restores the saved registers - a setjmp/longjmp pair), calls through jalr t0; _Patch1 takes its inputs in
# t0/t5-t8 (non-ABI), uses the trapping add and li into $at, and writes into the 48-byte _patch1Array buffer that lives
# in .text (12 zero words, kept here as .word 0).
# Globals are left as numeric addresses (no confirmed names): 0x80121AE0 (read), 0x80121AF0/AF4/AF8/AFC (saved
# state, sp, ra, a2), bytes 0x80121B02/B03/B04.
#
# void EGSDeviceProtectedCall(void (*fn)(void *) /*a0*/, uint8_t flag /*a1*/, int a2, void *arg /*a3*/): calls fn(arg)
# with the protect-return context armed, then clears it. EGSDeviceProtectReturn: abandons the protected call.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).

	.set	noreorder
	.set	noat
	.text
	.globl	EGSDeviceProtectedCall
	.ent	EGSDeviceProtectedCall
EGSDeviceProtectedCall:
	addiu	$sp, $sp, -80
	sw	$s0, 24($sp)
	sw	$s1, 28($sp)
	sw	$s2, 32($sp)
	sw	$s3, 36($sp)
	sw	$s4, 40($sp)
	sw	$s5, 44($sp)
	sw	$s6, 48($sp)
	sw	$s7, 52($sp)
	sw	$fp, 56($sp)
	sw	$a0, 60($sp)
	sw	$a1, 64($sp)
	sw	$a2, 68($sp)
	sw	$a3, 72($sp)
	sw	$ra, 76($sp)
	lui	$t0, 0x8012
	lw	$t0, 6880($t0)
	lui	$at, 0x8012
	sw	$sp, 6900($at)
	lui	$at, 0x8012
	sw	$ra, 6904($at)
	lui	$at, 0x8012
	sw	$t0, 6896($at)
	lui	$at, 0x8012
	sb	$a1, 6916($at)
	lui	$at, 0x8012
	sw	$a2, 6908($at)
	addu	$t0, $a0, $zero
	jalr	$t0
	addu	$a0, $a3, $zero
	lw	$ra, 76($sp)
	lw	$s0, 24($sp)
	lw	$s1, 28($sp)
	lw	$s2, 32($sp)
	lw	$s3, 36($sp)
	lw	$s4, 40($sp)
	lw	$s5, 44($sp)
	lw	$s6, 48($sp)
	lw	$s7, 52($sp)
	lw	$fp, 56($sp)
	lw	$a0, 60($sp)
	lw	$a1, 64($sp)
	lw	$a2, 68($sp)
	lw	$a3, 72($sp)
	addiu	$sp, $sp, 80
	lui	$at, 0x8012
	sw	$zero, 6900($at)
	lui	$at, 0x8012
	sw	$zero, 6904($at)
	lui	$at, 0x8012
	sw	$zero, 6896($at)
	jr	$ra
	nop
	.end	EGSDeviceProtectedCall

	.globl	EGSDeviceProtectReturn
	.ent	EGSDeviceProtectReturn
EGSDeviceProtectReturn:
	lui	$sp, 0x8012
	lw	$sp, 6900($sp)
	nop
	lw	$s0, 24($sp)
	lw	$s1, 28($sp)
	lw	$s2, 32($sp)
	lw	$s3, 36($sp)
	lw	$s4, 40($sp)
	lw	$s5, 44($sp)
	lw	$s6, 48($sp)
	lw	$s7, 52($sp)
	lw	$fp, 56($sp)
	lw	$a0, 60($sp)
	lw	$a1, 64($sp)
	lw	$a2, 68($sp)
	lw	$a3, 72($sp)
	addiu	$sp, $sp, 80
	lui	$at, 0x8012
	sw	$zero, 6900($at)
	lui	$at, 0x8012
	sw	$zero, 6904($at)
	lui	$at, 0x8012
	sw	$zero, 6896($at)
	lui	$at, 0x8012
	sb	$zero, 6914($at)
	addiu	$t0, $zero, 60
	lui	$at, 0x8012
	sb	$t0, 6915($at)
	jr	$ra
	nop
	.end	EGSDeviceProtectReturn

	.globl	_patch1Array
	.ent	_patch1Array
_patch1Array:
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.word	0
	.end	_patch1Array

	.globl	_Patch1
	.ent	_Patch1
_Patch1:
	lui	$t1, %hi(_patch1Array)
	addiu	$t1, $t1, %lo(_patch1Array)
	sll	$t6, $t6, 0x2
	add	$t6, $t6, $t1
	lw	$t1, 0($t5)
	lw	$t3, 0($t7)
	sw	$t5, 0($t6)
	sw	$t1, 4($t6)
	addiu	$at, $zero, 1
	bne	$t8, $at, .Lother_half
	lui	$t4, 0xffff
	and	$t3, $t3, $t4
	andi	$t4, $t1, 0xffff
	or	$t3, $t3, $t4
.Lstore:
	sw	$zero, -8($t0)
	jr	$t0
	sw	$t3, 8($t6)
.Lother_half:
	beq	$t8, $zero, .Lstore
	and	$t1, $t1, $t4
	andi	$t4, $t3, 0xffff
	j	.Lstore
	or	$t3, $t1, $t4
	.end	_Patch1
