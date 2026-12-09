/* ROM 0x060B8BE4 */
// @func 0x060B8BE4 DECOMPILED
#include "sh2.h"

/* Byte offsets (held in RAM) used to reach the fields of the state block. */
#define G_060B8C8A (*(u16 *)0x060B8C8A)   /* offset of the tracked maximum   */
#define G_060B8C8C (*(u16 *)0x060B8C8C)   /* offset of the countdown counter */
#define G_060B8C8E (*(u16 *)0x060B8C8E)   /* offset of the summed value      */

/*
 * ctx    : state block whose fields are updated.
 * amount : value compared against the tracked maximum.
 *
 * If the tracked maximum is smaller than (amount - base), it is raised to
 * (amount - base) and the countdown counter is decremented.  Afterwards the
 * summed value is recomputed, the pending value is copied over the active
 * slot, the "active" flag is set and the pending flag is cleared.
 */
void FUN_060b8be4(u8 *ctx, u32 amount)
{
    u32 base;
    u32 remaining;
    u32 tracked;

    base      = *(u32 *)(ctx + 0x24);
    remaining = amount - base;
    tracked   = *(u32 *)(ctx + G_060B8C8A);

    if (tracked < remaining) {
        *(u32 *)(ctx + G_060B8C8A) = remaining;
        *(u32 *)(ctx + G_060B8C8C) = *(u32 *)(ctx + 0x10) - 1;
    }

    *(u32 *)(ctx + G_060B8C8E) = *(u32 *)(ctx + 0x24) + *(u32 *)(ctx + 0x28);
    *(u32 *)(ctx + 0x18)       = *(u32 *)(ctx + 0x1C);
    *(u32 *)(ctx + 0x08)       = 1;
    *(u32 *)(ctx + 0x20)       = 0;
}
