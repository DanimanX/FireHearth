/* ROM 0x060B8BE4 */
// @func 0x060B8BE4 DECOMPILED
#include "sh2.h"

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
    if (*(u32 *)(ctx + 0x104) < amount - *(u32 *)(ctx + 0x24)) {
        *(u32 *)(ctx + 0x104) = amount - *(u32 *)(ctx + 0x24);
        *(u32 *)(ctx + 0x108) = *(u32 *)(ctx + 0x10) - 1;
    }

    *(u32 *)(ctx + 0xE8) = *(u32 *)(ctx + 0x24) + *(u32 *)(ctx + 0x28);
    *(u32 *)(ctx + 0x18) = *(u32 *)(ctx + 0x1C);
    *(u32 *)(ctx + 0x08) = 1;
    *(u32 *)(ctx + 0x20) = 0;
}
