/* ROM 0x060BC384 */
// @func 0x060BC384 DECOMPILED
#include "sh2.h"

/* Bounds-checked flag clear in a 24-entry byte table at
 * `*(u32 *)0x060C47F8 + 24`:
 *   if (i < 0)      return -6;              (`cmp/pz` / bf, signed)
 *   if (i >= 24)    return -6;              (`mov #24,r2` / `cmp/ge` / bf)
 *   b = (u8 *)*(u32 *)0x060C47F8;
 *   if (b[24 + i] != 1) return -7;          (`mov.b @(r0,r4)` / `cmp/eq #1`)
 *   b[24 + i] = 0;
 *   return 0;
 * The index register is reused as the pointer (`add r3,r4`) for the store.
 * The table base cell and the -6/-7 codes have no confirmed meaning. */
#define G_060C47F8 (*(volatile u32 *)0x060C47F8)

s32 FUN_060bc384(s32 i)
{
    u8 *base;

    if (i < 0)
        return -6;
    if (i >= 24)
        return -6;
    base = (u8 *)G_060C47F8;
    if (*(volatile u8 *)(base + 24 + i) != 1)
        return -7;
    *(volatile u8 *)(base + 24 + i) = 0;
    return 0;
}
