/* ROM 0x060BADF0 */
// @func 0x060BADF0 DECOMPILED
#include "sh2.h"

/* Clamps a frame budget and (re)opens a stream descriptor.
 *   f = arg1 + 108 (`add #108,r14`) is the working record.
 *   t = min(*(u32 *)(f+24) - *(u32 *)(f+28), *(u32 *)(f+20))  (signed:
 *       `cmp/ge r5,r4`).
 *   if ((s32)*(u32 *)(f+44) > 1) {        (`cmp/gt` with r3 = 1)
 *       if (*(u32 *)(f+12) != 0)
 *           t = FUN_06055958(divisor = *(u32 *)(f+44),
 *                            dividend = *(u32 *)(*(u32 *)(f+12)+8)
 *                                       - *(u32 *)(f+32));
 *       q = FUN_06055958(divisor = *(u32 *)(f+44),
 *                        dividend = FUN_060BB338(f));
 *       if ((s32)t >= (s32)q) t = q;
 *   }
 * FUN_06055958 is the signed divide helper: it reads the divisor in r0 and
 * the dividend in r1 (see src/core/batch_22/FUN_060088ea.c), which matches
 * the `mov.l @(44,r14),r0` / `mov r0,r1` setup around each `jsr`.
 *   if (*(u32 *)(f+12) == 0) {
 *       r = FUN_060BAA84(arg1, t);       (`mov r13,r5`, `mov.l @r15,r4`)
 *       *(u32 *)(f+12) = r;
 *       if (r != 0) *(u32 *)(f+32) = 0;
 *   }
 * The frame slot at sp holds arg1 for that call; the routine returns
 * nothing. */
extern s32 FUN_06055958(s32 divisor, s32 dividend);
extern u32 FUN_060bb338(u32 p);
extern u32 FUN_060baa84(u32 p, u32 t);

void FUN_060badf0(u32 p)
{
    u32 f = p + 108;
    u32 t, q, div;

    t = *(u32 *)(f + 24) - *(u32 *)(f + 28);
    if ((s32)t >= (s32)*(u32 *)(f + 20))
        t = *(u32 *)(f + 20);

    if ((s32)*(u32 *)(f + 44) > 1) {
        if (*(u32 *)(f + 12) != 0) {
            div = *(u32 *)(f + 44);
            t = (u32)FUN_06055958((s32)div,
                                  (s32)(*(u32 *)(*(u32 *)(f + 12) + 8)
                                        - *(u32 *)(f + 32)));
        }
        div = *(u32 *)(f + 44);
        q = (u32)FUN_06055958((s32)div, (s32)FUN_060bb338(f));
        if ((s32)t >= (s32)q)
            t = q;
    }

    if (*(u32 *)(f + 12) == 0) {
        q = FUN_060baa84(p, t);
        *(u32 *)(f + 12) = q;
        if (q != 0)
            *(u32 *)(f + 32) = 0;
    }
}
