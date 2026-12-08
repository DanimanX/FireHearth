/* ROM 0x060B8010 */
// @func 0x060b8010 DECOMPILED
#include "sh2.h"

/* Clamps a counter and reports three values through the caller's pointers.
 *
 *   p = *(u32 *)arg1 + 52;                  -- `mov.l @r4,r4` / `add #52,r4`
 *   if (p[80] >= p[92] && p[4] >= 3)        -- `cmp/hs r2,r3` / `cmp/ge r3,r2`
 *       p[80] -= p[100];
 *   v = p[100] + p[76] - p[72];             -- `mov #100/#76/#72` immediates
 *   *r7 = v;                                -- stored in the bt/s delay slot
 *   if ((s32)v > 0) {                       -- `cmp/pl r3`
 *       if (p[80] >= p[84])
 *           *r6 = p[92] - p[80];
 *       else
 *           *r6 = *r7;
 *       *r5 = p[80];
 *   } else {
 *       *r6 = 0;
 *       *r5 = 0;
 *   }
 * (In the negative branch *r7 keeps the value stored by the delay slot; only
 * r6 and r5 are zeroed, `mov #0,r3` / `mov #0,r2`.)  Nothing is returned. */
void FUN_060b8010(u32 arg1, u32 *out5, u32 *out6, u32 *out7)
{
    u8 *p = (u8 *)(*(volatile u32 *)arg1) + 52;
    u32 v;

    if (*(volatile u32 *)(p + 80) >= *(volatile u32 *)(p + 92) &&
        *(volatile u32 *)(p + 4) >= 3)
        *(volatile u32 *)(p + 80) -= *(volatile u32 *)(p + 100);

    v = *(volatile u32 *)(p + 100) + *(volatile u32 *)(p + 76)
        - *(volatile u32 *)(p + 72);

    *out7 = v;
    if ((s32)v > 0) {
        if (*(volatile u32 *)(p + 80) >= *(volatile u32 *)(p + 84))
            *out6 = *(volatile u32 *)(p + 92) - *(volatile u32 *)(p + 80);
        else
            *out6 = v;
        *out5 = *(volatile u32 *)(p + 80);
    } else {
        *out6 = 0;
        *out5 = 0;
    }
}
