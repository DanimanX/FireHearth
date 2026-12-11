/* SH-2 (SH7604) control-register helpers for freestanding builds.
 *
 * Hitachi SHC has no GCC inline-assembly syntax, so routines that read or
 * write SR / VBR call these C89-compatible extern helpers instead.
 */
	.section .text
	.align 2

	.global _get_sr
	.global _sh2_get_sr
	.global _read_sr
	.global ___get_sr
	.global ___sts_sr
_get_sr:
_sh2_get_sr:
_read_sr:
___get_sr:
___sts_sr:
	rts
	stc	sr, r0

	.global _set_sr
	.global _sh2_set_sr
	.global _write_sr
	.global ___set_sr
	.global ___ldc_sr
_set_sr:
_sh2_set_sr:
_write_sr:
___set_sr:
___ldc_sr:
	ldc	r4, sr
	rts
	nop

	.global _get_vbr
_get_vbr:
	rts
	stc	vbr, r0

	.global _get_imask
	.global __builtin_get_imask
_get_imask:
__builtin_get_imask:
	stc	sr, r0
	shlr2	r0
	shlr2	r0
	rts
	and	#0x0f, r0

	.global _set_imask
	.global __builtin_set_imask
_set_imask:
__builtin_set_imask:
	stc	sr, r0
	mov	#0xf0, r1
	extu.b	r1, r1
	not	r1, r2
	and	r2, r0
	shll2	r4
	shll2	r4
	and	r1, r4
	or	r4, r0
	ldc	r0, sr
	rts
	nop

/* Freestanding memcpy (r4 = dst, r5 = src, r6 = n; returns dst in r0)
 * required by GCC -ffreestanding for implicit large struct copies. */
	.global _memcpy
_memcpy:
	mov	r4, r0
	tst	r6, r6
	bt	.Lmemcpy_done
.Lmemcpy_loop:
	mov.b	@r5+, r1
	dt	r6
	mov.b	r1, @r4
	bf/s	.Lmemcpy_loop
	add	#1, r4
.Lmemcpy_done:
	rts
	nop

/* Slave SH-2 boot entry stub (retail 0x060A998C, registered via vector 0x94). */
	.align 2
	.global _slave_sh2_entry_060a998c
_slave_sh2_entry_060a998c:
	stc	sr, r0
	or	#0xf0, r0
	ldc	r0, sr
	mov	#0, r0
	mov.l	.Lslave_ffee2, r1
	mov.w	r0, @r1
	mov.l	.Lslave_ffe60, r1
	mov.w	r0, @r1
	mov	#1, r0
	mov.l	.Lslave_ffe10, r1
	mov.b	r0, @r1
	mov.l	.Lslave_ffe92, r1
	mov	#0x10, r0
	mov.b	r0, @r1
	mov	#0x09, r0
	mov.b	r0, @r1
	mov.l	.Lslave_sp, r15
	mov.l	.Lslave_init, r0
	jsr	@r0
	nop
	mov.l	.Lslave_main, r0
	jmp	@r0
	nop
	.align 2
.Lslave_ffee2:
	.long	0xfffffee2
.Lslave_ffe60:
	.long	0xfffffe60
.Lslave_ffe10:
	.long	0xfffffe10
.Lslave_ffe92:
	.long	0xfffffe92
.Lslave_sp:
	.long	0xc0000800
.Lslave_init:
	.long	_FUN_0602cde0
.Lslave_main:
	.long	.Lslave_idle
.Lslave_idle:
	bra	.Lslave_idle
	nop
