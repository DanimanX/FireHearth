/* ROM 0x060563CC */
// @func 0x060563CC DECOMPILED
#include "sh2.h"

/* Bit-field insert helper.
 *
 * IMPORTANT, and the reason this file cannot verify byte-for-byte: the
 * original is an assembly-style helper whose inputs do not live in the
 * argument registers.  It reads r0 (the value), r1 (the field description)
 * and r2 (the destination pointer) without ever writing them first, saves
 * r1/r3/r4/r5/r6 and restores them at the end.  A C function cannot take
 * arguments in r0/r1/r2, so they are declared here in that order and the
 * arithmetic is transcribed exactly; only the register assignment differs.
 *
 * The listing, as instructions:
 *
 *   060563D0  swap.b r1,r3 / extu.b r1,r1 / extu.b r3,r3
 *             -> a = r1 & 0xFF (bits to insert), b = (r1 >> 8) & 0xFF
 *   060563E0  r5 = 0, r6 = -1, r4 = a
 *   060563E2  do { r5 = (r5 << 1) + 1;      -- low-a-bits mask
 *                  r6 <<= 1;                 -- ~0 shifted by a
 *                  r4--; } while (r4 > 0);
 *   060563FA  r0 &= r5                      -- value & mask  (the value this
 *                                             routine leaves in r0)
 *   060563FC  r4 = 32 - a - b                -- shift distance
 *   06056402  r5 = r0
 *   06056408  do { r6 = (r6 << 1) + 1;      -- keep-low mask for the result
 *                  r5 <<= 1;                 -- field moved into place
 *                  r4--; } while (r4 > 0);
 *   06056420  r4 = *r2; r6 &= r4; r5 |= r6; *r2 = r5
 *
 * so for a = 8, b = 8 the destination keeps everything but bits 16..23 and
 * those are replaced by the low 8 bits of the value.  Both loops are do-while
 * in the listing (the counter is decremented before it is tested, and the
 * second loop is entered through a `tst`), which matters when a is 0. */
u32 FUN_060563cc(u32 value, u32 counts, volatile u32 *dst)
{
    s32 a = (s32)(counts & 0xFFu);
    s32 b = (s32)((counts >> 8) & 0xFFu);
    s32 cnt;
    s32 n;
    u32 field;
    u32 mask;
    u32 r0;

    field = 0;
    mask = 0xFFFFFFFFu;
    cnt = a;
    do {
        field = (field << 1) + 1;
        mask <<= 1;
        cnt--;
    } while (cnt > 0);
    r0 = value & field;
    field = r0;
    n = 32 - a - b;
    if (n != 0) {
        do {
            mask = (mask << 1) + 1;
            field <<= 1;
            n--;
        } while (n > 0);
    }
    *dst = (*dst & mask) | field;
    return r0;
}
