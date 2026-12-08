/* ROM 0x060B5A1A */
// @func 0x060B5A1A DECOMPILED
#include "sh2.h"

/* Field offsets 0x1c/0x50/0x54/0x58 are all 32-bit (`mov.l @r4`, `mov.l
 * r[35],@(r0,r14)` with r0 = 80/84/88).
 *   if (p->0x1c == 0) FUN_060bb51e(p, v);   (r5 is not reloaded: the caller's
 *                                            second argument is forwarded)
 *   else { p->0x54 = v; p->0x58 = 0; }
 *   p->0x50 = 0;                            (runs on both paths)
 * FUN_060bb51e also stores its 2nd argument at +0x54, so the two paths agree
 * on that field. */
extern void FUN_060bb51e(u8 *p, u32 v);

void FUN_060b5a1a(u8 *p, u32 v)
{
    if (*(volatile u32 *)(p + 0x1c) == 0) {
        FUN_060bb51e(p, v);
    } else {
        *(volatile u32 *)(p + 0x54) = v;
        *(volatile u32 *)(p + 0x58) = 0;
    }
    *(volatile u32 *)(p + 0x50) = 0;
}
