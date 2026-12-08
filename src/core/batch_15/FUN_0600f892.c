/* ROM 0x0600F892 */
// @func 0x0600F892 DECOMPILED
#include "sh2.h"

/* Projects a point and hands the 16.16 screen coordinate to the next stage:
 *   t1 = FUN_060b1b94(c, c);        (r4 = r6, r5 = r6; r6 saved in r14)
 *   t2 = FUN_060b1b94(b, c);        (r4 = the saved second argument)
 *   FUN_060b1ba8((u32)(a - t2) << 1, t1);  (tail call: `jmp @r3` with
 *                                    `shll r4` in
 *                                    the delay slot, so the shift runs before
 *                                    the callee does)
 * `mov.l r4,@(4,r15)` / `mov.l r5,@r15` spill the first two arguments because
 * both are read after a call; all three are parameters.
 * FUN_060b1b94's Ghidra body is a 16x16->32 multiply whose result is left
 * in mach/macl style halves, i.e. a fixed-point multiply; the scale is not
 * confirmed here. */
extern u32 FUN_060b1b94(s32 a, s32 b);
extern void FUN_060b1ba8(u32 a, u32 b);

void FUN_0600f892(s32 a, s32 b, s32 c)
{
    u32 t1 = FUN_060b1b94(c, c);
    s32 t2 = (s32)FUN_060b1b94(b, c);

    /* `shll` is a logical left shift, so the shift is done on u32. */
    FUN_060b1ba8((u32)(a - t2) << 1, t1);
}
