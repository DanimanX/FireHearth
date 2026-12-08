/* ROM 0x060B1B94 */
// @func 0x060B1B94 DECOMPILED
#include "sh2.h"

/* Middle 32 bits of the signed 64-bit product:
 *   dmuls.l r4,r5  -> MACH:MACL
 *   xtrct r3,r0    -> (MACH << 16) | (MACL >> 16) == product >> 16
 * Note that the routine also saves and restores MACH/MACL, so the DSP
 * accumulator state of the caller is preserved; C cannot express that, but a
 * normal 64-bit multiply leaves the same value behind for the return.
 * sh2.h only defines 8/16/32-bit types, hence the plain `long long` operands. */
u32 FUN_060b1b94(s32 a, s32 b)
{
    return (u32)(((long long)a * (long long)b) >> 16);
}
