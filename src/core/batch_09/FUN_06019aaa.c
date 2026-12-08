/* ROM 0x06019AAA */
// @func 0x06019AAA DECOMPILED
#include "sh2.h"

extern u32 FUN_0600b07c(u32 p, u32 a, u32 b, u32 c, u32 d);

/* Object pointer kept in High Work RAM. */
#define P_060A481C (*(volatile u32 *)0x060A481C)

/* Same call as FUN_06019a8c but with a zero fifth (stack) argument: r3 is
 * cleared once and reused for r6, r7 and the pushed word. */
u32 FUN_06019aaa(void)
{
    return FUN_0600b07c(P_060A481C + 0x14, 1, 0, 0, 0);
}
