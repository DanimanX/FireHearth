/* ROM 0x0600B2AC */
// @func 0x0600B2AC DECOMPILED
#include "sh2.h"

extern u32 FUN_060b1bbc(u32 value);
extern u32 FUN_060b1b94(s32 a, s32 b);

/* Linear interpolation between two 16-bit values, weighted by a 16.16
 * fraction.
 *
 * Frame: 8 bytes, with the two values narrowed to halfwords on entry
 * (`mov.w r0,@(4,r15)` for r4 and `mov.w r5,@r15` for r5); they are re-read
 * with `mov.w`, which sign-extends, i.e. the pairs are (s16) values.
 *   t == 0                    -> returns the second value (mov.w @r15,r0 at
 *                                0x0600B2F6, sign-extended by `mov.w`).
 *   otherwise, with r14 = t:
 *     r8 = FUN_060b1b94(FUN_060b1bbc((s16)v2), t)
 *        -- FUN_060b1bbc is `value << 16`, FUN_060b1b94 is the signed 32x32
 *           product's middle 32 bits, i.e. (v2 << 16) * t >> 16 == v2 * t;
 *     r0 = FUN_060b1b94(FUN_060b1bbc((s16)v1), 0x00010000 - t)
 *     r0 = r0 + r8 + 0x00008000   (`add r8,r0`, pool 0x00008000)
 *     r0 = r0 >> 16               (`shlr16`, logical)
 *     r0 = (s16)r0                (`exts.w` in the `bra` delay slot).
 * The 5th argument slot of the second FUN_060b1b94 call is not used: the
 * dividend is the only stacked word (`mov.l r5,@-r15`, popped with
 * `mov.l @r15+,r5` in the delay slot of `jsr`).
 * Three arguments are read (r4, r5, r6) and r0 is the result, hence
 * (u16, u16, u32) -> s16. */
s16 FUN_0600b2ac(u16 v1, u16 v2, u32 t)
{
    u32 sum;

    if (t == 0u)                            /* tst r14,r14 / bt */
        return (s16)v2;                     /* mov.w @r15,r0    */

    sum = FUN_060b1b94((s32)FUN_060b1bbc((u32)(s32)(s16)v2), (s32)t);
    sum = sum + FUN_060b1b94((s32)FUN_060b1bbc((u32)(s32)(s16)v1),
                             0x00010000 - (s32)t);
    sum = (sum + 0x00008000u) >> 16;
    return (s16)sum;
}
