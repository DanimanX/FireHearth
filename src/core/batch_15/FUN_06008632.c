/* ROM 0x06008632 */
// @func 0x06008632 DECOMPILED
#include "sh2.h"

/* Walks up to five entries and returns the first hit:
 *   for (i = 0; i < 5; i++) { r = FUN_060085f6(obj, i); if (r) return r; }
 *   return 0;
 * r14 counts (0..4), r13 holds 5, and the object pointer is spilled to the
 * frame and reloaded every iteration (`mov.l r4,@r15` / `mov.l @r15,r4`).
 * FUN_060085f6 takes the index in r5 as a signed char, so it is passed as an
 * s32 that truncates to the same byte. */
extern u32 FUN_060085f6(u32 obj, s32 index);

u32 FUN_06008632(u32 obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        u32 hit = FUN_060085f6(obj, i);

        if (hit != 0)
            return hit;
    }
    return 0;
}
