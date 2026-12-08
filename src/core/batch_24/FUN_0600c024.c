/* ROM 0x0600C024 */
// @func 0x0600C024 DECOMPILED
#include "sh2.h"

extern void FUN_0600bfd6(u32 *out0, u32 *out1, u32 a, u32 b, u32 c);

/* Converts one record into two rounded 32-bit results and stores them through
 * the two pointers that arrived in r4/r5.
 *
 * Frame: `sts.l pr` + `add #-16,r15` leaves room for the two output slots
 * (+4 and +8) plus the r4/r5 spills at +12/+8; the fifth argument is fetched
 * from +20 and pushed, and the callee is then entered with
 *   r4 = &slot0, r5 = &slot1, r6 = argument 3, r7 = argument 4,
 *   stack = argument 5
 * i.e. FUN_0600bfd6's own five arguments are forwarded unchanged, so this
 * wrapper takes five too.  (FUN_0600BFD6 stores r6 through r4 and r7 through
 * r5 and reads a 5th stack argument.)
 *
 * The results come back in the frame slots and are widened with rounding:
 *   *dst1 = (slot0 + 0x8000) >> 16          (pool 0x0600C120 = 0x00008000,
 *   *dst2 = (slot1 + 0x8000) >> 16           then `shlr16`, plus `exts.w`
 *                                            on the first one only)
 * `mov.w` keeps only the low halfword, so the `exts.w` difference is moot. */
void FUN_0600c024(u16 *dst1, u16 *dst2, u32 a, u32 b, u32 c)
{
    u32 v0;
    u32 v1;

    FUN_0600bfd6(&v0, &v1, a, b, c);

    *dst1 = (u16)((v0 + 0x8000) >> 16);
    *dst2 = (u16)((v1 + 0x8000) >> 16);
}
