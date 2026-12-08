/* ROM 0x06019A8C */
// @func 0x06019A8C DECOMPILED
#include "sh2.h"

extern u32 FUN_0600b07c(u32 p, u32 a, u32 b, u32 c, u32 d);

/* Object pointer kept in High Work RAM. */
#define P_060A481C (*(volatile u32 *)0x060A481C)

/* Calls FUN_0600b07c() on the +0x14 field of that object with mode 1 and a
 * fixed High Work RAM address as the fifth (stack) argument.  The routine does
 * not touch r0 afterwards, so the callee's result is passed through. */
u32 FUN_06019a8c(void)
{
    return FUN_0600b07c(P_060A481C + 0x14, 1, 0, 0, 0x0605A6F6);
}
