/* ROM 0x06006144 */
// @func 0x06006144 DECOMPILED
#include "sh2.h"

/* Trampoline: r3 = &G_06083F34, r0 = *r3, `jmp @r0` (arguments in r4-r7 pass
 * through untouched). Same shape as FUN_0600612c, last of the four slots. */
#define G_06083F34 (*(volatile u32 *)0x06083F34)

void FUN_06006144(void)
{
    ((void (*)(void))G_06083F34)();
}
