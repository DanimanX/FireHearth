/* ROM 0x0601DBAE */
// @func 0x0601DBAE DECOMPILED
#include "sh2.h"

/* Reports whether bit (idx & 7) of byte (idx >> 3) of the bitmap at
 * 0x060BFC6A is set:
 *   extu.w r4,r5 ; mov r5,r0 ; shar*3 ; mov.b @(r0,r1),r0 ; extu.b -> byte
 *   mov #7,r1 ; and r5,r1                                  -> bit index
 *   jsr @FUN_06055db0 ; mov #1,r0                          -> 1 << bit
 *   and r2,r0 ; tst r0,r0 ; movt r0 ; xor #1,r0            -> boolean
 * FUN_06055db0 is the ROM's left-shift helper (value in r0, count in r1);
 * its calling convention cannot be expressed in C, so the shift is inline. */
u32 FUN_0601dbae(u16 idx)
{
    u8 b = *(volatile u8 *)(0x060BFC6A + (idx >> 3));

    return (b & (1u << (idx & 7))) != 0;
}
