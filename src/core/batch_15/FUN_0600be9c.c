/* ROM 0x0600BE9C */
// @func 0x0600BE9C DECOMPILED
#include "sh2.h"

/* Rectangle-ish range test, four 16-bit cells against two global limits:
 *   if ((s16)c < 0)         return 0;   (`exts.w r6` / `cmp/pz` / bt)
 *   if ((s16)a > 0x0140)    return 0;   (`cmp/gt` vs pool word 0x0600C004)
 *   if ((s16)d < 0)         return 0;   (`exts.w r7` / `cmp/pz`)
 *   if ((s16)b > 0x00E0)    return 0;   (`cmp/gt` vs pool word 0x0600C006)
 *   return 1;
 * The negative exits are `rts` with `mov #0,r0` in the delay slot, the
 * success path is `mov #1,r0` / `rts` / `nop`.
 *
 * NOTE ON THE TABLE SIZE: the branch at 0x0600BEA0 jumps over an inline
 * literal pool (0x0600BEA8..0x0600BEC2 holds the longwords 0x0000FFFF,
 * 0x060B0940, 0x060A1444, 0x06056AF0, 0x060B1B94, 0x00010000, 0x00008000) to
 * the continuation at 0x0600BEC4, which ends with `rts` / `nop` just before
 * the next table entry, FUN_0600beec at 0x0600BEEC. symbols.txt stops this
 * entry at the *first* `rts` (size 0x32, end 0x0600BECE), 0x1E bytes short,
 * and therefore splits the routine in the middle. The C below is the whole
 * routine. */
s32 FUN_0600be9c(s32 a, s32 b, s32 c, s32 d)
{
    if ((s16)c < 0)
        return 0;
    if ((s16)a > 0x0140)
        return 0;
    if ((s16)d < 0)
        return 0;
    if ((s16)b > 0x00e0)
        return 0;
    return 1;
}
