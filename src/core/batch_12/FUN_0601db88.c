/* ROM 0x0601DB88 */
// @func 0x0601DB88 DECOMPILED
#include "sh2.h"

/* Clears bit (idx & 7) of byte (idx >> 3) of the bitmap at 0x060BFC6A.
 *   extu.w r4,r5 ; mov r5,r3 ; shar/sh ar/sh ar -> idx >> 3 ; add base
 *   mov #7,r1 ; and r5,r1                       -> bit index
 *   jsr @FUN_06055db0 ; mov #1,r0               -> mask = 1 << bit
 *   not r0,r0 ; and r0,r2 ; mov.b r2,@r3
 * FUN_06055db0 is the ROM's shared left-shift helper; it takes the value to
 * shift in r0 (preloaded in the jsr delay slot) and the shift count in r1.
 * That calling convention cannot be written in C, so the shift is spelled
 * out inline - the resulting value is identical. */
void FUN_0601db88(u16 idx)
{
    volatile u8 *p = (volatile u8 *)(0x060BFC6A + (idx >> 3));

    *p &= (u8)~(1u << (idx & 7));
}
