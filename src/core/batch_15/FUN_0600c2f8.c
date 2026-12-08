/* ROM 0x0600C2F8 */
// @func 0x0600C2F8 DECOMPILED
#include "sh2.h"

/* Re-selects an animation/frame index and rebuilds the derived record:
 *   if (*(s16 *)(p + 0x3E) == (s16)idx) return;     (`mov.w @(r0,r14)` with
 *                                                    r0 = 62, `exts.w` on idx)
 *   *(s32 *)(p + 0x44) = FUN_0600afe0(*(s32 *)(p + 0x30), idx);
 *   *(s16 *)(p + 0x3E) = (s16)idx;
 *   *(s32 *)(p + 0x34) = 0;
 * The derived pointer is written through `mov #68,r1; add r14,r1; mov.l
 * r0,@r1` (offset 0x44) and the element size is 4 bytes inside FUN_0600afe0
 * (`shll2`), so the +0x30 field is a table base and +0x3E a cached index.
 * Nothing is returned. */
extern s32 FUN_0600afe0(s32 base, s16 idx);

void FUN_0600c2f8(u8 *p, s32 idx)
{
    if (*(volatile s16 *)(p + 0x3e) != (s16)idx) {
        *(volatile s32 *)(p + 0x44) = FUN_0600afe0(*(volatile s32 *)(p + 0x30), (s16)idx);
        *(volatile u16 *)(p + 0x3e) = (u16)idx;
        *(volatile s32 *)(p + 0x34) = 0;
    }
}
