/* ROM 0x0600BF82 */
// @func 0x0600BF82 DECOMPILED
#include "sh2.h"

extern void FUN_0600bf1c(u32, u32, u32);

/* Runs FUN_0600bf1c with the +8 word of the third argument temporarily
 * cleared, then restores it. The saved value is kept on the stack (the
 * original spills it with `mov.l r3,@r15`), so it survives the call. */
void FUN_0600bf82(u32 a, u32 b, u32 p)
{
    u32 saved = *(volatile u32 *)(p + 8);

    *(volatile u32 *)(p + 8) = 0;
    FUN_0600bf1c(a, b, p);
    *(volatile u32 *)(p + 8) = saved;
}
