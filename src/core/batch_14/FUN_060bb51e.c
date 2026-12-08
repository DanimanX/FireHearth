/* ROM 0x060BB51E */
// @func 0x060BB51E DECOMPILED
#include "sh2.h"

extern s32 FUN_060bbcc4(u8 *, u32);

/* Stores the time limit at +0x54, asks FUN_060bbcc4(obj, 0x7FFFFFFF) for the
 * remaining time, clamps a negative answer to 0 (cmp/pz / bt) and keeps
 * "remaining - already spent (+0x40)" at +0x58.
 * r5 carries 0x7FFFFFFF from the pool (not encodable as a `mov #imm`); r6 is
 * zeroed but never used, so the call has two arguments. */
void FUN_060bb51e(u8 *obj, u32 limit)
{
    s32 r;

    *(volatile u32 *)(obj + 0x54) = limit;
    r = FUN_060bbcc4(obj, 0x7fffffff);
    if (r < 0)
        r = 0;
    *(volatile s32 *)(obj + 0x58) = r - *(volatile s32 *)(obj + 0x40);
}
