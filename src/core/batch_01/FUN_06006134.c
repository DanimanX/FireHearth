/* ROM 0x06006134 */
// @func 0x06006134 DECOMPILED
#include "sh2.h"

/* Trampoline: r0 = &G_06083F2C, r3 = *r0, `jmp @r3` (arguments in r4-r7 pass
 * through untouched). Same shape as FUN_0600612c one slot further on. */
#define G_06083F2C (*(volatile u32 *)0x06083F2C)

void FUN_06006134(void)
{
    ((void (*)(void))G_06083F2C)();
}
