/* ROM 0x06054838 */
// @func 0x06054838 DECOMPILED
#include "sh2.h"

/* Bounds check of a 2-D offset against the origin stored at 0x060A1458.
 *   r3 = *(u32 *)0x060A1458 (pool 0x06054880)
 *   dx = *(s32 *)(arg + 8) - r3;      (`mov.l @(8,r4),r5` / `sub r3,r5`)
 *   `cmp/pz` -> negative means 0 (`rts` with `mov #0,r0`);
 *   `cmp/gt r2,r5` with pool 0x06054884 = 0x01400000 -> dx > that means 0.
 *   dy = *(s32 *)(arg + 12) - *(s32 *)(0x060A1458 + 4);  (`mov.l @(4,r6),r3`)
 *   same two tests with pool 0x06054888 = 0x00E00000.
 *   Returns 1 when both differences are inside [0, bound]. */
u32 FUN_06054838(u32 a)
{
    s32 dx, dy;

    dx = *(s32 *)(a + 8) - *(s32 *)0x060A1458;
    if (dx < 0)
        return 0;
    if (dx > 0x01400000)
        return 0;

    dy = *(s32 *)(a + 12) - *(s32 *)(0x060A1458 + 4);
    if (dy < 0)
        return 0;
    if (dy > 0x00E00000)
        return 0;

    return 1;
}
