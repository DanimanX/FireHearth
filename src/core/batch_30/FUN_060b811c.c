/* ROM 0x060B811C */
// @func 0x060B811C DECOMPILED
#include "sh2.h"

/* Adds a delta to two counters of a block and wraps the second one.
 *   p = *(u32 *)arg1 + 52;              (`mov.l @r4,r4` / `add #52,r4`)
 *   *(u32 *)(p+76) += arg2;             (`mov #76,r0` / `mov.l @(r0,r4),r3`)
 *   *(u32 *)(p+84) += arg2;             (the +84 value is read again for the
 *                                        compare, not the previous result)
 *   if (*(u32 *)(p+84) >= *(u32 *)(p+92))       (`cmp/hs` is unsigned)
 *       *(u32 *)(p+84) = *(u32 *)(p+84) - *(u32 *)(p+100);
 * All the literals are immediate offsets (76, 84, 92, 100) in the @(R0,Rn)
 * form, which is not scaled.  `rts` with a `nop` delay slot. */
void FUN_060b811c(u32 a, u32 b)
{
    u32 p;
    u32 v;

    p = *(u32 *)a + 52;

    v = *(u32 *)(p + 76);
    *(u32 *)(p + 76) = v + b;

    v = *(u32 *)(p + 84);
    *(u32 *)(p + 84) = v + b;

    if (*(u32 *)(p + 84) >= *(u32 *)(p + 92)) {
        v = *(u32 *)(p + 84);
        *(u32 *)(p + 84) = v - *(u32 *)(p + 100);
    }
}
