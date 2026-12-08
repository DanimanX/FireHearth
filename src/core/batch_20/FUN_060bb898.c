/* ROM 0x060BB898 */
// @func 0x060BB898 DECOMPILED
#include "sh2.h"

/* The two calls in the listing are the SH-2 millicode division routines,
 * not ordinary functions: both take the dividend in r1 and the divisor in r0
 * and leave the quotient in r0.
 *   0x06055958: `tst r0,r0` guard, then the plain div0s/div1 loop, ending
 *               `addc r2,r1; mov r1,r0` -- unsigned division.
 *   0x06055AB4: the same loop wrapped in sign handling (`div0s r2,r1`,
 *               `movt r4`, `subc`), ending `mov r3,r0` -- signed division.
 * They are therefore written here as `/` on unsigned and on signed operands,
 * which is what the compiler expands them from. */

/* Divides by the record's byte at +12 and mixes the result with the byte at
 * +13.
 *
 *   n = *(u8 *)(p + 12);                    (`mov.b @(12,r4),r0`, extu.b
 *                                            into r6)
 *   if (n == 0) return v;                   (`tst r3,r3; bf` before the
 *                                            divisor is set up; the return
 *                                            is `mov r5,r0`)
 *   q1 = (u32)v / (u32)n;                   (divisor r0 = extu.b(n) is
 *                                            placed in the jsr delay slot)
 *   m  = *(u8 *)(p + 13);                   (`mov #13,r2; add r4,r2;
 *                                            mov.b @r2,r2`, extu.b)
 *   prod = q1 * (n + m);                    (`add r2,r3` then
 *                                            `mul.l r3,r0`, `sts macl,r0`
 *                                            -- the low 32 bits of the
 *                                            signed product, same value)
 *   q2 = v / (s32)n;                        (dividend r1 = r5 restored just
 *                                            before the second call)
 *   return q2 + prod;                       (`add r3,r0`)
 *
 * The first two arguments are the record pointer (r4) and the value to scale
 * (r5); only r5 is used as data. */
s32 FUN_060bb898(u8 *p, s32 v)
{
    s32 n;
    u32 q1;
    s32 prod;
    s32 q2;

    n = (s32)*(volatile u8 *)(p + 12);
    if (n == 0)
        return v;

    q1 = (u32)v / (u32)n;
    prod = (s32)(q1 * (u32)(n + (s32)*(volatile u8 *)(p + 13)));
    q2 = v / n;

    return q2 + prod;
}
