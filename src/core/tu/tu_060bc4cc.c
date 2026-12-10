/* Translation unit tu_060bc4cc (0x060BC4CC..0x060BC518, 76 bytes)
 *
 * Handle release and active-handle predicate sharing the 1-word literal pool
 * (0x060C47F8) at 0x060BC514..0x060BC518.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060bc4cc (38B): DECOMPILED (83%; exact size & shared pool, SHC 5.0
 *     allocates r2 instead of r0 for `mov.l @(48,r3)` and reorders final zeroing).
 *   - FUN_060bc4f2 (32B): DECOMPILED (60%; SHC 5.0 merges both return-0 paths
 *     and emits `rts; mov #1,r0` instead of retail's `bra; mov #1,r0`).
 */
#include "sh2.h"

#define G_060C47F8 (*(u32 * volatile *)0x060C47F8)

/* ROM 0x060BC4CC */
// @func 0x060BC4CC DECOMPILED
s32 FUN_060bc4cc(u32 h)
{
    if (G_060C47F8[0x30 / 4] == 0)
        return -7;
    if (G_060C47F8[0x38 / 4] != h)
        return -9;
    G_060C47F8[0x30 / 4] = 0;
    return 0;
}

/* ROM 0x060BC4F2 */
// @func 0x060BC4F2 DECOMPILED
s32 FUN_060bc4f2(u32 id)
{
    if (G_060C47F8[0x30 / 4] == 0)
        return 0;
    return G_060C47F8[0x38 / 4] == id;
}
