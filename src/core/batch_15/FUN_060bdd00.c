/* ROM 0x060BDD00 */
// @func 0x060BDD00 DECOMPILED
#include "sh2.h"

extern void FUN_060b780e(void);
extern void FUN_060b7a5a(void);

/* Pads the pad port before dispatching an action:
 *   v = FUN_060b780e();            (no argument set: that getter reads a fixed
 *                                   hardware cell)
 *   if ((v & 0x40) == 0) return -1;   (`extu.w` then `tst #64`)
 *   return FUN_060b7a5a(0, arg1, arg2);  (jsr @r3 with r4 = 0)
 * Both incoming registers are saved on the frame before the first call
 * (`mov.l r4,@(4,r15)` / `mov.l r5,@r15`) precisely because they are needed
 * afterwards, so both are parameters. */
s32 FUN_060bdd00(u32 a, u32 b)
{
    u16 v = ((u16 (*)(void))(void *)FUN_060b780e)();

    if ((v & 0x40) == 0)
        return -1;
    {
        s32 r = ((s32 (*)(s32, u32, u32))(void *)FUN_060b7a5a)(0, a, b);
        return r;
    }
}
