/* Translation unit tu_0603049c (0x0603049C..0x060304D0, 52 bytes)
 *
 * BSS bounds getters, unlisted BSS size helper (0x060304A8), and BSS
 * zero-fill loop sharing a 2-word literal pool (0x060BFBB4, 0x060C0C70)
 * at 0x060304C8..0x060304D0.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0603049c (6B): CLOSE 100% (identical insns and pool word; pool
 *     displacement is 4B shorter because SHC folds constant BSS bounds in
 *     FUN_060304a8/FUN_060304b0)
 *   - FUN_060304a2 (6B): CLOSE 100% (same 4B pool shift)
 *   - FUN_060304b0 (22B): PARTIAL 70% (SHC eliminates the initial cmp/hs
 *     guard because 0x060BFBB4 < 0x060C0C70 is known at compile time)
 */
#include "sh2.h"

#define BSS_START ((u32 *)0x060BFBB4)
#define BSS_END   ((u32 *)0x060C0C70)

/* ROM 0x0603049C */
// @func 0x0603049C DECOMPILED
u32 FUN_0603049c(void)
{
    return (u32)BSS_START;
}

/* ROM 0x060304A2 */
// @func 0x060304A2 DECOMPILED
u32 FUN_060304a2(void)
{
    return (u32)BSS_END;
}

/* ROM 0x060304A8 (unlisted in symbols.txt; BSS size helper) */
u32 FUN_060304a8(void)
{
    return FUN_060304a2() - FUN_0603049c();
}

/* ROM 0x060304B0 */
// @func 0x060304B0 DECOMPILED
void FUN_060304b0(void)
{
    volatile u32 *p;

    for (p = (volatile u32 *)BSS_START;
         p < (volatile u32 *)BSS_END;
         p++)
        *p = 0;
}
